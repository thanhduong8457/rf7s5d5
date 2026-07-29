[CmdletBinding()]
param(
    [ValidateRange(0, 8)]
    [int] $LedPort = 0,

    [ValidateRange(0, 15)]
    [int] $LedPin = 3,

    [ValidateSet(0, 1)]
    [int] $LedActiveHigh = 1,

    [ValidateRange(1, 100000000)]
    [int] $DelayCycles = 2000000,

    [string] $ArmGccRoot = $env:GCC_ARM_PATH
)

$ErrorActionPreference = "Stop"
$ProjectDirectory = $PSScriptRoot
$BuildDirectory = Join-Path $ProjectDirectory "build"
$CompilerPath = if ([string]::IsNullOrWhiteSpace($ArmGccRoot)) {
    $null
} else {
    Join-Path $ArmGccRoot "arm-none-eabi-gcc.exe"
}

if ([string]::IsNullOrWhiteSpace($ArmGccRoot) -or
    -not (Test-Path -LiteralPath $CompilerPath -PathType Leaf)) {
    $Compiler = Get-Command arm-none-eabi-gcc.exe -ErrorAction SilentlyContinue
    if ($null -eq $Compiler) {
        throw "Arm GNU compiler not found. Set GCC_ARM_PATH or pass -ArmGccRoot."
    }

    $ArmGccRoot = Split-Path -Parent $Compiler.Source
}

cmake `
    -S $ProjectDirectory `
    -B $BuildDirectory `
    -G Ninja `
    "-DARM_GCC_ROOT=$ArmGccRoot" `
    "-DBLINK_LED_PORT=$LedPort" `
    "-DBLINK_LED_PIN=$LedPin" `
    "-DBLINK_LED_ACTIVE_HIGH=$LedActiveHigh" `
    "-DBLINK_DELAY_CYCLES=$DelayCycles"

if ($LASTEXITCODE -ne 0) {
    throw "CMake configuration failed."
}

cmake --build $BuildDirectory
if ($LASTEXITCODE -ne 0) {
    throw "Build failed."
}

Write-Host "Flash images:"
Get-ChildItem -LiteralPath (Join-Path $BuildDirectory "output") -File |
    Where-Object Extension -In ".elf", ".hex", ".bin" |
    Select-Object Name, Length, FullName
