[CmdletBinding()]
param(
    [ValidateSet("Debug", "Release")]
    [string] $Configuration = "Debug",

    [string] $ArmGccRoot = $env:ARM_GCC_ROOT
)

$ErrorActionPreference = "Stop"
$ProjectDirectory = $PSScriptRoot
$Preset = $Configuration.ToLowerInvariant()
$ConfigureArguments = @("--preset", $Preset, "--fresh")

if (-not [string]::IsNullOrWhiteSpace($ArmGccRoot)) {
    $ConfigureArguments += "-DARM_GCC_ROOT=$ArmGccRoot"
}

Push-Location $ProjectDirectory
try {
    & cmake @ConfigureArguments
    if ($LASTEXITCODE -ne 0) {
        throw "CMake $Configuration configuration failed."
    }

    & cmake --build --preset $Preset
    if ($LASTEXITCODE -ne 0) {
        throw "$Configuration build failed."
    }
}
finally {
    Pop-Location
}

$OutputDirectory = Join-Path $ProjectDirectory "build\$Preset\output"
Write-Host "$Configuration firmware images:"
Get-ChildItem -LiteralPath $OutputDirectory -File |
    Where-Object { $_.BaseName -eq "s5d5_blinky" -and $_.Extension -in ".elf", ".hex", ".srec" } |
    Sort-Object Name |
    Select-Object Name, Length, FullName