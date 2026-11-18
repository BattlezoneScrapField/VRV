<#
.SYNOPSIS
Removes VRV's own leftover work directories from TEMP and stale per-ticket logs from build.

.DESCRIPTION
VRV's test scripts create VRV-* work directories in the system TEMP root and
Build-Latest writes per-ticket logs under build\. A run that is killed halfway
leaves them behind (T-940: 30 directories, ~20 MB). This sweep removes exactly
what VRV itself creates and nothing else:

  - TEMP\VRV-* directories whose names match the prefixes the tools use
    (capacity, group-capacity, suite, package-data, killfeed, engine-events,
    damage-direction, camera-prefs, build-progress, build-progress-ui, keys,
    satellite-orders, satellite-settings, satellite-logout, satellite-rts,
    idle-mines, tactical-orders). A live test names its directory with a fresh
    GUID, so a directory being written right now is still VRV's; the sweep is
    meant to run before a build, not during a test pass.
  - build\ entries that are per-ticket artifacts: T-* / t* dirs, *.log,
    *-suite.json, *.exit files. The fixed outputs (native, release, decals,
    holes, splash, syntax, test, test-suite, VrvPrepare) stay.

.EXAMPLE
pwsh -NoProfile -File tools/Sweep-WorkDirectories.ps1
#>
[CmdletBinding()]
param(
    [switch]$WhatIfOnly
)

$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$build = Join-Path $repo 'build'

$prefixes = @(
    'VRV-capacity-', 'VRV-group-capacity-', 'VRV-suite-', 'VRV-package-data-',
    'VRV-killfeed-', 'VRV-engine-events-', 'VRV-damage-direction-',
    'VRV-camera-prefs-', 'VRV-build-progress-', 'VRV-build-progress-ui-',
    'VRV-keys-', 'VRV-satellite-orders-', 'VRV-satellite-settings-',
    'VRV-satellite-logout-', 'VRV-satellite-rts-', 'VRV-idle-mines-',
    'VRV-tactical-orders-'
)

$removed = 0
$bytes = 0

function Add-Bytes([string]$Path) {
    if (-not (Test-Path -LiteralPath $Path)) { return }
    $item = Get-Item -LiteralPath $Path -Force
    if ($item.PSIsContainer) {
        Get-ChildItem -LiteralPath $Path -Recurse -Force -ErrorAction SilentlyContinue |
            ForEach-Object { if (-not $_.PSIsContainer) { $script:bytes += $_.Length } }
    } else {
        $script:bytes += $item.Length
    }
}

foreach ($p in $prefixes) {
    Get-ChildItem -LiteralPath $tempRoot -Directory -Filter ($p + '*') -ErrorAction SilentlyContinue |
    ForEach-Object {
        # Only VRV's own GUID-shaped work directories; never anything else
        # that happens to start with the prefix.
        if ($_.Name -notmatch ('^' + [regex]::Escape($p) + '[0-9a-f]{32}$')) { return }
        Add-Bytes $_.FullName
        if (-not $WhatIfOnly) { Remove-Item -LiteralPath $_.FullName -Recurse -Force -ErrorAction SilentlyContinue }
        $script:removed++
    }
}

$buildRemoved = 0
if (Test-Path -LiteralPath $build -PathType Container) {
    $keep = @('native', 'release', 'decals', 'holes', 'splash', 'syntax', 'test', 'test-suite', 'VrvPrepare')
    Get-ChildItem -LiteralPath $build -Force | ForEach-Object {
        $name = $_.Name
        $isDebris = $false
        if ($_.PSIsContainer) {
            $isDebris = ($name -match '^T-?\d+') -or ($name -match '^T\d+') -or ($name -match '^T\d+-preimage-')
        } else {
            $isDebris = ($name -like '*.log') -or ($name -like '*-suite.json') -or ($name -like '*.exit') -or ($name -match '^T-?\d+')
        }
        if (-not $isDebris) { return }
        Add-Bytes $_.FullName
        if (-not $WhatIfOnly) { Remove-Item -LiteralPath $_.FullName -Recurse -Force -ErrorAction SilentlyContinue }
        $script:removed++
        $buildRemoved++
    }
}

Write-Host ("Swept {0} VRV work entr{1} ({2:N1} MB): {3} TEMP fixture dir(s), {4} build artifact(s)." -f `
    $removed, $(if ($removed -eq 1) { 'y' } else { 'ies' }), ($bytes / 1MB), `
    ($removed - $buildRemoved), $buildRemoved)
