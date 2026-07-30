[CmdletBinding()]
param(
    [switch] $NoBuild,

    [ValidateSet("Debug", "Release")]
    [string] $Configuration = "Release",

    [string] $FirmwarePath,

    [ValidateRange(1, 50000)]
    [int] $SwdSpeed = 1000,

    [string] $JLinkPath = $env:JLINK_EXE
)

$ErrorActionPreference = "Stop"
$ProjectDirectory = $PSScriptRoot
$CommandFile = $null
$Preset = $Configuration.ToLowerInvariant()

if ([string]::IsNullOrWhiteSpace($FirmwarePath)) {
    $FirmwarePath = Join-Path $ProjectDirectory "build\$Preset\output\s5d5_blinky.hex"
}
elseif (-not [System.IO.Path]::IsPathRooted($FirmwarePath)) {
    $FirmwarePath = Join-Path $ProjectDirectory $FirmwarePath
}

if (-not $NoBuild) {
    & (Join-Path $ProjectDirectory "build.ps1") -Configuration $Configuration
}

if (-not (Test-Path -LiteralPath $FirmwarePath -PathType Leaf)) {
    throw "Firmware not found: $FirmwarePath. Build the $Configuration configuration first."
}

if ([string]::IsNullOrWhiteSpace($JLinkPath)) {
    $JLinkCommand = Get-Command JLink.exe -ErrorAction SilentlyContinue
    if ($null -ne $JLinkCommand) {
        $JLinkPath = $JLinkCommand.Source
    }
}

if ([string]::IsNullOrWhiteSpace($JLinkPath)) {
    $SearchRoots = @(
        (Join-Path $env:ProgramFiles "SEGGER"),
        (Join-Path ${env:ProgramFiles(x86)} "SEGGER")
    ) | Where-Object { -not [string]::IsNullOrWhiteSpace($_) -and (Test-Path -LiteralPath $_) }

    $JLinkPath = $SearchRoots |
        ForEach-Object {
            Get-ChildItem -LiteralPath $_ -Filter "JLink.exe" -File -Recurse -ErrorAction SilentlyContinue
        } |
        Sort-Object FullName -Descending |
        Select-Object -First 1 -ExpandProperty FullName
}

if ([string]::IsNullOrWhiteSpace($JLinkPath) -or
    -not (Test-Path -LiteralPath $JLinkPath -PathType Leaf)) {
    throw "JLink.exe was not found. Set JLINK_EXE, add it to PATH, or pass -JLinkPath."
}

try {
    $CommandFile = New-TemporaryFile
    @(
        "r"
        "h"
        "erase"
        "loadfile `"$FirmwarePath`""
        "r"
        "g"
        "exit"
    ) | Set-Content -LiteralPath $CommandFile.FullName -Encoding Ascii

    Write-Host "Flashing $Configuration image $FirmwarePath to the TB-S5D5..."
    & $JLinkPath `
        -Device R7FS5D57C `
        -If SWD `
        -Speed $SwdSpeed `
        -AutoConnect 1 `
        -ExitOnError 1 `
        -NoGui 1 `
        -CommandFile $CommandFile.FullName

    if ($LASTEXITCODE -ne 0) {
        throw "J-Link flashing failed with exit code $LASTEXITCODE."
    }
}
finally {
    if ($null -ne $CommandFile -and
        (Test-Path -LiteralPath $CommandFile.FullName -PathType Leaf)) {
        Remove-Item -LiteralPath $CommandFile.FullName -Force
    }
}