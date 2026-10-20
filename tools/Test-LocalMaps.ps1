<#
.SYNOPSIS
Verifies that the local vacuum34 map pack is intact and reaches a VRV install.

.DESCRIPTION
The map pack lives in mod\Data\Maps and is never part of the published
package (docs/PROVENANCE.md): the maps are the owner's own work and stay on
his machine. That makes it easy to lose silently, so this check reads the
pack, then the installed VRV if one is named:

  source   every map folder holds a .bzn and an .inf;
  install  every map folder is in VRV\Core\Maps, every strategy map in it is
           listed for Instant Action (Missions\Instant\VRV Skirmish with a
           <map>_vrv.bzn and <map>_vrv.inf) and for multiplayer
           (Missions\Multiplayer\VRV MPI\<map>.inf beside <map>.bzn, the
           file the engine actually lists).

Map folder names are the owner's labels; the files inside are the map's own
name, which is what the engine lists. Without a map pack the check reports
that there is nothing to verify instead of failing: a fresh clone has none.

.PARAMETER MapsDir
The pack. Default: mod\Data\Maps in this repository.

.PARAMETER BzDir
The BZCC install. When left out, the VRV folder is looked for through the
registry and the Steam library list, like install.ps1 does; with no install
the source checks alone run.

.PARAMETER AddonDir
The profile addon folder written by tools\Install-LocalMaps.ps1. When given,
every map must also have its Instant Action and multiplayer entries there, as
the Steam Workshop route reads the profile instead of the local install.
#>
[CmdletBinding()]
Param(
	[string]$MapsDir,
	[string]$BzDir,
	[string]$AddonDir
)

$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
if (-not $MapsDir) { $MapsDir = Join-Path $repo 'mod\Data\Maps' }
$script:checks = 0

function Assert([bool]$Condition, [string]$Message) {
	$script:checks++
	if (-not $Condition) { throw $Message }
}

function Find-VrvCore {
	if ($BzDir) { return (Join-Path $BzDir 'VRV\Core') }
	$steam = $null
	foreach ($key in @('HKCU:\Software\Valve\Steam', 'HKLM:\SOFTWARE\WOW6432Node\Valve\Steam', 'HKLM:\SOFTWARE\Valve\Steam')) {
		$item = Get-ItemProperty -Path $key -ErrorAction SilentlyContinue
		if ($item -and $item.SteamPath) { $steam = $item.SteamPath; break }
		if ($item -and $item.InstallPath) { $steam = $item.InstallPath; break }
	}
	if (-not $steam) { return $null }
	$libraries = @($steam)
	$vdf = Join-Path $steam 'steamapps\libraryfolders.vdf'
	if (Test-Path -LiteralPath $vdf) {
		foreach ($m in [regex]::Matches((Get-Content -LiteralPath $vdf -Raw), '"path"\s+"([^"]+)"')) {
			$libraries += $m.Groups[1].Value -replace '\\\\', '\'
		}
	}
	foreach ($lib in $libraries) {
		$manifest = Join-Path $lib 'steamapps\appmanifest_624970.acf'
		if (-not (Test-Path -LiteralPath $manifest)) { continue }
		$dir = [regex]::Match((Get-Content -LiteralPath $manifest -Raw), '"installdir"\s+"([^"]+)"').Groups[1].Value
		if (-not $dir) { continue }
		$candidate = Join-Path $lib "steamapps\common\$dir\VRV\Core"
		if (Test-Path -LiteralPath $candidate -PathType Container) { return $candidate }
	}
	return $null
}

if (-not (Test-Path -LiteralPath $MapsDir -PathType Container)) {
	Write-Host "Local map pack: none at $MapsDir (nothing to verify)."
	return
}
$folders = @(Get-ChildItem -LiteralPath $MapsDir -Directory | Sort-Object Name)
Assert ($folders.Count -gt 0) "No map folder in $MapsDir."

# One map per folder: the folder's .inf names the map. A folder may hold
# legacy aliases (hard3, white) beside the current files; the .bzn/.inf pair
# that shares a base name is the map the installer lists.
$maps = @{}
foreach ($folder in $folders) {
	$inf = @(Get-ChildItem -LiteralPath $folder.FullName -Filter *.inf -File)
	Assert ($inf.Count -ge 1) "Map folder '$($folder.Name)' has no .inf."
	$chosen = $inf | Where-Object { Test-Path -LiteralPath (Join-Path $folder.FullName ([IO.Path]::GetFileNameWithoutExtension($_.Name) + '.bzn')) } | Select-Object -First 1
	if (-not $chosen) { $chosen = $inf[0] }
	$name = [IO.Path]::GetFileNameWithoutExtension($chosen.Name)
	Assert (Test-Path -LiteralPath (Join-Path $folder.FullName "$name.bzn")) "Map '$name' in '$($folder.Name)' has no .bzn."
	$maps[$folder.Name] = $name
}

# A listing root is a folder that holds Maps\ plus the generated Instant Action
# and MPI descriptions: VRV\Core for a local install, the profile addon for the
# Workshop route. Both are mounted first and have the same layout.
function Test-LocalListing([string]$Root, [string]$Label) {
	$installedMaps = Join-Path $Root 'Maps'
	$instantDir = Join-Path $Root 'Missions\Instant\VRV Skirmish'
	$multiDir = Join-Path $Root 'Missions\Multiplayer\VRV MPI'
	foreach ($folder in $folders) {
		Assert (Test-Path -LiteralPath (Join-Path $installedMaps $folder.Name) -PathType Container) "Map '$($folder.Name)' is missing from $Label\Maps."
	}
	foreach ($name in @($maps.Values | Sort-Object -Unique)) {
		# Instant Action entries are one subdirectory per map: <name>\<name>_vrv.*
		$entryDir = Join-Path $instantDir $name
		Assert (Test-Path -LiteralPath (Join-Path $entryDir "$($name)_vrv.bzn") -PathType Leaf) "Map '$name' is not in Instant Action in $Label (no $name\$name`_vrv.bzn)."
		Assert (Test-Path -LiteralPath (Join-Path $entryDir "$($name)_vrv.inf") -PathType Leaf) "Map '$name' is not in Instant Action in $Label (no $name\$name`_vrv.inf)."
		Assert (Test-Path -LiteralPath (Join-Path $multiDir "$($name).inf") -PathType Leaf) "Map '$name' has no multiplayer description in $Label."
		# The list is built from BZN files: an INF alone names an entry but
		# never appears in it.
		Assert (Test-Path -LiteralPath (Join-Path $multiDir "$($name).bzn") -PathType Leaf) "Map '$name' is not listed in multiplayer in $Label (no $name.bzn beside its .inf)."
		# The engine resolves the description inside the multiplayer subtree,
		# so one name must have exactly one description there; a second copy
		# would make which options are used depend on enumeration order.
		$sameName = @(Get-ChildItem -LiteralPath (Join-Path $Root 'Missions\Multiplayer') -Recurse -Filter "$($name).inf" -File -ErrorAction SilentlyContinue)
		Assert ($sameName.Count -eq 1) "Map '$name' has $($sameName.Count) descriptions under $Label\Missions\Multiplayer; exactly one is required."
		$mission = (Get-Content -LiteralPath $sameName[0].FullName -TotalCount 3 | Where-Object { $_ -match '^\s*missionName\s*=' }) -join ''
		Assert ($mission -match '\[VRV MPI\]') "Map '$name' in $Label is described as a non-MPI map: $mission"
	}
}

$core = Find-VrvCore
$checked = @()
if ($core -and (Test-Path -LiteralPath $core -PathType Container)) {
	Test-LocalListing $core 'the installed Core'
	$checked += 'Core'
}
if ($AddonDir) {
	if (-not (Test-Path -LiteralPath $AddonDir -PathType Container)) {
		throw "Profile addon folder not found: $AddonDir. Run tools\Install-LocalMaps.ps1 first."
	}
	Test-LocalListing $AddonDir 'the profile addon'
	$checked += 'addon'
}
if (-not $checked.Count) {
	Write-Host "Local map pack: $($folders.Count) folder(s) intact; no VRV install found, install checks skipped."
	return
}

Write-Host "PASS: $($folders.Count) local map(s) intact and listed for Instant Action and multiplayer ($($checked -join ', '))."
