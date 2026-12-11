<#
.SYNOPSIS
Builds the latest local VRV Workshop payload in one run.

.DESCRIPTION
For art changes (crosshair sources in crosshair\, Extras sources in extras\,
radar rims in radar\, splash pictures in splashscreen\) and code changes:

  1. regenerates the art copies in mod\Data;
  2. runs build.cmd native when a source, VERSION or build.cmd is newer than
     the built DLLs (use -ForceDll to rebuild anyway);
  3. packs the single current upload folder dist\workshop\VRV and
     dist\VRV.zip, with the publisher handoff in dist\releases\VRV.

The installed VSR item, its asset packs and bz2r_res are read-only package
sources. No game or Workshop item is modified, so the owner can review and
upload the result with the BZ2 Uploader.

.PARAMETER GameDir
The BZCC install folder. Default: BZCC_DIR, then the owner's Steam library.

.PARAMETER ForceDll
Rebuild the native DLLs even when they are newer than every source.

.PARAMETER SkipArt
Do not regenerate the art copies (useful for a DLL-only build).

.PARAMETER NoPackage
Stop after the native DLLs; do not touch dist.
#>
[CmdletBinding()]
param(
    [string]$GameDir,
    [switch]$ForceDll,
    [switch]$SkipArt,
    [switch]$NoPackage
)

$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
if (-not $GameDir) {
    $GameDir = if ($env:BZCC_DIR) { $env:BZCC_DIR } else { 'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R' }
}
$GameDir = [IO.Path]::GetFullPath($GameDir).TrimEnd('\')
$exe = Join-Path $GameDir 'battlezone2.exe'
$resources = Join-Path $GameDir 'bz2r_res'
if (-not (Test-Path -LiteralPath $exe -PathType Leaf)) { throw "Battlezone not found: $exe" }
if (-not (Test-Path -LiteralPath $resources -PathType Container)) { throw "Stock resources not found: $resources" }

function Write-Step([string]$Text) {
    Write-Host ''
    Write-Host "=== $Text ==="
}

# The eight installed asset packs in the order VSR's Mod.ini mounts them.
$steamApps = Split-Path (Split-Path $GameDir -Parent) -Parent
$workshop = Join-Path $steamApps 'workshop\content\624970'
$sourceIds = @('1325933293', '3532748119', '1329659846', '2785557433',
    '2785542655', '2814914461', '2049956570', '3493379153', '2467249743')
$sources = @()
foreach ($id in $sourceIds) {
    $path = Join-Path $workshop $id
    if (-not (Test-Path -LiteralPath $path -PathType Container)) {
        throw "Workshop dependency $id is not installed: $path"
    }
    $sources += $path
}
$sources += $resources

# VRV must not leave its own garbage behind (T-940): every build starts by
# sweeping the VRV-* fixture directories a killed test run left in TEMP, the
# per-ticket logs a previous build left under build\, and the throwaway game
# profiles an interrupted probe left in Documents\My Games (Remove-TestProfiles
# lists what would go and removes only its probe patterns).
Write-Step 'Sweeping VRV work directories'
& (Join-Path $PSScriptRoot 'Sweep-WorkDirectories.ps1')
& (Join-Path $PSScriptRoot 'Remove-TestProfiles.ps1') -Apply | Out-Null

if (-not $SkipArt) {
    Write-Step 'Art: crosshair packs'
    & (Join-Path $PSScriptRoot 'New-CrosshairPack.ps1')
    Write-Step 'Art: Extras (backgrounds, icons, cursor, BZ1 UI)'
    & (Join-Path $PSScriptRoot 'New-Extras.ps1')
    Write-Step 'Art: radar rims'
    & (Join-Path $PSScriptRoot 'New-RadarRims.ps1')
    Write-Step 'Art: HUD colour ramp and its scaling family'
    & (Join-Path $PSScriptRoot 'New-HudColorize.ps1') | Out-Null
    Write-Step 'Art: main-menu screens and the solid background'
    & (Join-Path $PSScriptRoot 'New-UiAssets.ps1') | Out-Null
}

# The native DLLs are the slowest part. Art-only changes leave them alone, so
# a background or reticle update reaches the upload folder in a couple of
# minutes instead of a full rebuild. A changed source, build.cmd or VERSION
# makes them again; -ForceDll does it always.
$build = Join-Path $repo 'build\native'
$dllNames = @('Strategy02', 'Instant', 'deathmatch01', 'mpinstant', 'StratCTF', 'VrvPrepare')
$dlls = @($dllNames | ForEach-Object { Join-Path $build "$_.dll" })
$needBuild = $ForceDll
if (-not $needBuild) {
    foreach ($dll in $dlls) {
        if (-not (Test-Path -LiteralPath $dll -PathType Leaf)) { $needBuild = $true; break }
    }
    if (-not (Test-Path -LiteralPath (Join-Path $build 'vrv-build-manifest.json') -PathType Leaf)) { $needBuild = $true }
}
if (-not $needBuild) {
    $oldest = ($dlls | ForEach-Object { (Get-Item -LiteralPath $_).LastWriteTimeUtc } | Measure-Object -Minimum).Minimum
    $inputs = @(Get-ChildItem -LiteralPath (Join-Path $repo 'src') -Recurse -File |
        Where-Object { $_.Extension -in '.c', '.cpp', '.h', '.hpp' })
    $versionInputs = @((Join-Path $repo 'build.cmd'), (Join-Path $repo 'VERSION')) |
        Where-Object { Test-Path -LiteralPath $_ } |
        ForEach-Object { Get-Item -LiteralPath $_ }
    $inputs += $versionInputs
    $newest = ($inputs | Measure-Object -Property LastWriteTimeUtc -Maximum).Maximum
    if ($newest -gt $oldest) { $needBuild = $true }
}
if ($needBuild) {
    Write-Step 'Native DLLs'
    $env:BZCC_DIR = $GameDir
    & cmd.exe /c "`"$(Join-Path $repo 'build.cmd')`" native"
    if ($LASTEXITCODE) { throw "build.cmd native failed ($LASTEXITCODE)." }
} else {
    Write-Host 'Native DLLs are newer than every source; skipping build.cmd native (use full to force).'
}

if ($NoPackage) {
    Write-Host 'NoPackage: stopping before the Workshop package.'
    return
}

Write-Step 'Workshop package'
$releaseJson = & (Join-Path $PSScriptRoot 'New-WorkshopRelease.ps1') -Source $sources
$release = ($releaseJson | Select-Object -Last 1) | ConvertFrom-Json
$version = (Get-Content -LiteralPath (Join-Path $repo 'VERSION') -TotalCount 1).Trim()

Write-Host ''
Write-Host 'Ready to upload:'
Write-Host "  version: $version"
Write-Host "  item:    $($release.item)"
Write-Host "  zip:     $($release.zip)"
Write-Host "  sha256:  $($release.sha256)"
Write-Host "  files:   $($release.files)"
Write-Host ''
Write-Host 'In the BZ2 Uploader choose item 3820486276 and the item folder above.'
Write-Host 'The previous upload folder and ZIP are kept in dist\archive.'
