[CmdletBinding()]
param(
    [string] $ArmGccRoot
)

$ErrorActionPreference = "Stop"
$ProjectDirectory = $PSScriptRoot
$BuildDirectory = Join-Path $ProjectDirectory "build"
$BundledArmGccRoot = "C:\Renesas\Synergy\e2studio_v2025-01_ssp_v2.7.0\toolchains\gcc_arm\gcc-arm-none-eabi-10.3-2021.10\bin"

function Test-ArmCompiler([string] $Root) {
    if ([string]::IsNullOrWhiteSpace($Root)) {
        return $false
    }
    return Test-Path -LiteralPath (Join-Path $Root "arm-none-eabi-gcc.exe") -PathType Leaf
}

if (-not (Test-ArmCompiler $ArmGccRoot)) {
    if (Test-ArmCompiler $BundledArmGccRoot) {
        $ArmGccRoot = $BundledArmGccRoot
    }
    elseif (Test-ArmCompiler $env:GCC_ARM_PATH) {
        $ArmGccRoot = $env:GCC_ARM_PATH
    }
    else {
        $Compiler = Get-Command arm-none-eabi-gcc.exe -ErrorAction SilentlyContinue
        if ($null -eq $Compiler) {
            throw "Arm GNU compiler not found. Install SSP/e2 studio GCC 10.3, set GCC_ARM_PATH, or pass -ArmGccRoot."
        }
        $ArmGccRoot = Split-Path -Parent $Compiler.Source
    }
}

Write-Host "Using Arm GCC: $ArmGccRoot"
cmake --fresh `
    -S $ProjectDirectory `
    -B $BuildDirectory `
    -G Ninja `
    "-DARM_GCC_ROOT=$ArmGccRoot"

if ($LASTEXITCODE -ne 0) {
    throw "CMake configuration failed."
}

cmake --build $BuildDirectory
if ($LASTEXITCODE -ne 0) {
    throw "Build failed."
}

Write-Host "Firmware images:"
Get-ChildItem -LiteralPath (Join-Path $BuildDirectory "output") -File |
    Where-Object { $_.BaseName -eq "s5d5_blinky" -and $_.Extension -in ".elf", ".hex", ".srec" } |
    Sort-Object Name |
    Select-Object Name, Length, FullName