<#
.SYNOPSIS
Imports the owner's current VRV settings as the Workshop first-start defaults.

.DESCRIPTION
Reads the active profile in My Games\Battlezone Combat Commander\VRV and writes
its settings into mod\Data as vrv_defaults.list and flat vrv_defaults_NNNN.bin
files. The package builder ships those files at the item root; NewUserDefaults.h
copies them into a profile on its first start.

This is the whole settings set, not only VRV's own rows:
  - every VRV-*.txt (orders, HUD layouts, fonts, crosshair, extras, hitmarkers,
    Betty, BZ2 path, preferences);
  - UserPrefs and addon\LocalPrefs.ini (the game's own settings);
  - the VRV Menu values and Play/MPI presets and map pools;
  - addon\VRV Crosshair, VRV Radar, VRV Extras and VRV Boxes (the selected
    files, not only the switches);
  - Announcer and Killfeed settings (their WAV files already travel with VRV);
  - Runtime\Colours, including the applied font files, and vrv_colours.cfg;
  - data\binData (the selected VRV Extras pictures).

Maps, saves, pilots, logs, screenshots and caches are not settings and are
never imported. Your normal profile is only read, never changed.

Run this, then build.cmd native and New-WorkshopRelease.ps1 as usual.
#>
[CmdletBinding()]
param(
    [string]$Profile = (Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'My Games\Battlezone Combat Commander\VRV'),
    [string]$OutDir = (Join-Path (Split-Path $PSScriptRoot -Parent) 'mod\Data')
)

$ErrorActionPreference = 'Stop'
$profileRoot = [IO.Path]::GetFullPath($Profile).TrimEnd('\')
$outRoot = [IO.Path]::GetFullPath($OutDir).TrimEnd('\')
if (-not (Test-Path -LiteralPath $profileRoot -PathType Container)) {
    throw "VRV profile not found: $profileRoot"
}

$targets = [System.Collections.Generic.List[string]]::new()
function Add-Leaf([string]$Relative) {
    $path = Join-Path $profileRoot $Relative
    if (Test-Path -LiteralPath $path -PathType Leaf) {
        $targets.Add($Relative.Replace('/', '\'))
    }
}
function Add-Tree([string]$Relative, [string]$Filter = '*') {
    $path = Join-Path $profileRoot $Relative
    if (-not (Test-Path -LiteralPath $path -PathType Container)) { return }
    foreach ($file in @(Get-ChildItem -LiteralPath $path -Recurse -File -Force -Filter $Filter | Sort-Object FullName)) {
        $relative = $file.FullName.Substring($profileRoot.Length + 1)
        if ($relative -match '(?i)\.(tmp|bak|log|dmp|vrvundo)$' -or $relative -match '(?i)\.parked-by-harness$') { continue }
        $targets.Add($relative.Replace('/', '\'))
    }
}

# VRV's own settings, including the HUD layouts (VRV-hud-1.txt and on).
foreach ($file in @(Get-ChildItem -LiteralPath $profileRoot -File -Filter 'VRV-*.txt' -ErrorAction SilentlyContinue | Sort-Object Name)) {
    if ($file.Name -ieq 'vrv-defaults-applied.txt') { continue }
    $targets.Add($file.Name)
}
# The game's own player settings and the start-up file VRV writes for it.
Add-Leaf 'UserPrefs'
Add-Tree 'addon' 'LocalPrefs.ini'

# Main-menu settings, Play Presets, MPI NOW presets and their map pools.
foreach ($name in @('vrv_menu_values.cfg', 'vrv_shell_prefs.cfg', 'vrv_play_values.cfg',
                    'vrv_mpi_values.cfg', 'vrv_play_pools.txt')) {
    Add-Leaf (Join-Path 'addon\VRV Menu' $name)
}
# The selected copies behind the Extras, crosshair, radar and box switches.
Add-Tree 'addon\VRV Crosshair'
Add-Tree 'addon\VRV Radar'
Add-Tree 'addon\VRV Extras'
Add-Tree 'addon\VRV Boxes'
# Announcer and Killfeed settings. Their voices and pictures already travel
# with the package, so only the text settings are defaults.
Add-Tree 'Announcer' '*.txt'
Add-Tree 'Killfeed' '*.txt'
# HUD colours and the applied font files.
Add-Leaf 'Runtime\vrv_colours.cfg'
Add-Tree 'Runtime\Colours'
# The selected VRV Extras pictures (cursor, icons, backgrounds).
Add-Tree 'data\binData'

$targets = @($targets | Sort-Object -Unique)
New-Item -ItemType Directory -Force -Path $outRoot | Out-Null
Get-ChildItem -LiteralPath $outRoot -File -Filter 'vrv_defaults*' -ErrorAction SilentlyContinue | Remove-Item -Force

$manifest = [System.Collections.Generic.List[string]]::new()
$manifest.Add('# VRV first-start defaults, imported from the owner''s profile.')
$manifest.Add('# source|target; the first start copies every listed setting, then writes a marker.')
$index = 0
foreach ($relative in $targets) {
    $source = Join-Path $profileRoot $relative
    if (-not (Test-Path -LiteralPath $source -PathType Leaf)) { continue }
    $index++
    $name = 'vrv_defaults_{0:D4}.bin' -f $index
    Copy-Item -LiteralPath $source -Destination (Join-Path $outRoot $name) -Force
    $manifest.Add(('{0}|{1}' -f $name, $relative.Replace('/', '\')))
    Write-Verbose "$relative -> $name"
}
if ($index -eq 0) { throw "No VRV settings found in $profileRoot" }
[IO.File]::WriteAllLines((Join-Path $outRoot 'vrv_defaults.list'), $manifest, [Text.Encoding]::ASCII)
$bytes = (Get-ChildItem -LiteralPath $outRoot -File -Filter 'vrv_defaults_*.bin' | Measure-Object -Sum Length).Sum
Write-Host "Imported $index settings files ($([math]::Round($bytes / 1KB)) KB) from $profileRoot"
Write-Host "Defaults: $outRoot\vrv_defaults.list"
