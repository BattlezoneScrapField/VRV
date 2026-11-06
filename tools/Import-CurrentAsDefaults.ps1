<#
.SYNOPSIS
Imports the owner's current VRV settings as the Workshop first-start defaults.

.DESCRIPTION
Reads the active profile in My Games\Battlezone Combat Commander\VRV and writes
only its settings (not pilots, saves, logs, caches or screenshots) into
mod\Data as vrv_defaults.list and flat vrv_defaults_NNNN.bin files. The package
builder ships those files at the item root; NewUserDefaults.h copies each one
into a profile that does not have it yet, once. Your normal profile is only
read, never changed.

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

# Settings files only. The same names are used by the DLLs in the profile.
$targets = [System.Collections.Generic.List[string]]::new()
foreach ($name in @('VRV-preferences.txt', 'VRV-prefs.txt', 'VRV-crosshair.txt', 'VRV-betty.txt',
                    'VRV-hitmarkers.txt', 'VRV-extras.txt', 'VRV-fonts.txt', 'VRV-bz2.txt')) {
    $targets.Add($name)
}
foreach ($file in @(Get-ChildItem -LiteralPath $profileRoot -File -Filter 'VRV-hud*.txt' -ErrorAction SilentlyContinue | Sort-Object Name)) {
    $targets.Add($file.Name)
}
foreach ($relative in @('addon\LocalPrefs.ini', 'addon\VRV Menu\vrv_menu_values.cfg',
                         'addon\VRV Menu\vrv_shell_prefs.cfg', 'Announcer\settings.txt', 'Killfeed\settings.txt')) {
    $targets.Add($relative)
}
$colours = Join-Path $profileRoot 'Runtime\Colours'
if (Test-Path -LiteralPath $colours -PathType Container) {
    foreach ($file in @(Get-ChildItem -LiteralPath $colours -Recurse -File -ErrorAction SilentlyContinue | Sort-Object FullName)) {
        $targets.Add(($file.FullName.Substring($profileRoot.Length + 1)))
    }
}

$targets = @($targets | Sort-Object -Unique)
New-Item -ItemType Directory -Force -Path $outRoot | Out-Null
Get-ChildItem -LiteralPath $outRoot -File -Filter 'vrv_defaults*' -ErrorAction SilentlyContinue | Remove-Item -Force

$manifest = [System.Collections.Generic.List[string]]::new()
$manifest.Add('# VRV first-start defaults, imported from the owner''s profile.')
$manifest.Add('# source|target; NewUserDefaults.h copies target only when the profile has none.')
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
