<#
.SYNOPSIS
Installs the owner's local map pack into the VRV profile for the Workshop route.

.DESCRIPTION
Since 0.3.9 the native Workshop item carries the owner's ten maps itself, so
this overlay is only for an older item or a map not yet released; remove an
old overlay with -Remove, or multiplayer lists those maps twice. Both VRV
configs mount the profile addon folder first:

  Documents\My Games\Battlezone Combat Commander\VRV\addon

This script fills that folder from the local pack, so the maps appear in
Instant Action and multiplayer when the game is started through Steam with the
Workshop item, exactly as they do in a local VRV.bat install:

  addon\Maps\<folder>\                  the map's own files (geometry, terrain,
                                        description)
  addon\Missions\Instant\VRV Skirmish\  <map>\<map>_vrv.bzn and .inf
  addon\Missions\Multiplayer\VRV MPI\   <map>.inf

Nothing is written into the game folder, the Workshop item or any Steam-owned
path. A manifest (addon\VRV-LocalMaps.json) records what this script owns, so a
re-run replaces only those files and -Remove takes them away again.

.PARAMETER Source
The pack. Default: ..\vac34_maps beside the vrv folder, where the BZDECOMP
workspace keeps it.

.PARAMETER ProfileDir
The VRV profile. Default: Documents\My Games\Battlezone Combat Commander\VRV.

.PARAMETER Remove
Delete the entries this script installed (from the manifest) and stop.

.PARAMETER Verify
Run tools\Test-LocalMaps.ps1 against the installed overlay afterwards.
#>
[CmdletBinding()]
Param(
	[string]$Source,
	[string]$ProfileDir,
	[switch]$Remove,
	[switch]$Verify
)

$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
if (-not $Source) { $Source = Join-Path (Split-Path $repo -Parent) 'vac34_maps' }
if (-not $ProfileDir) {
	$ProfileDir = Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'My Games\Battlezone Combat Commander\VRV'
}
$ProfileDir = [IO.Path]::GetFullPath($ProfileDir).TrimEnd('\')
$addon = Join-Path $ProfileDir 'addon'
$manifestPath = Join-Path $addon 'VRV-LocalMaps.json'
$mapsRoot = Join-Path $addon 'Maps'
$instantDir = Join-Path $addon 'Missions\Instant\VRV Skirmish'
$multiDir = Join-Path $addon 'Missions\Multiplayer\VRV MPI'

# Never follow a link out of the profile, and never delete outside the two
# folders this tool manages.
function Remove-Managed([string]$Path) {
	$full = [IO.Path]::GetFullPath($Path)
	$allowed = @($mapsRoot, $instantDir, $multiDir)
	if (-not ($allowed | Where-Object { $full -ieq $_ -or $full.StartsWith($_ + '\', [StringComparison]::OrdinalIgnoreCase) })) {
		throw "Refusing to remove a path outside the managed addon folders: $full"
	}
	if (-not (Test-Path -LiteralPath $full)) { return }
	$entry = Get-Item -LiteralPath $full -Force
	if ($entry.Attributes -band [IO.FileAttributes]::ReparsePoint) {
		throw "Refusing to remove a link: $full"
	}
	Remove-Item -LiteralPath $full -Recurse -Force
}

$previous = $null
if (Test-Path -LiteralPath $manifestPath -PathType Leaf) {
	$previous = Get-Content -LiteralPath $manifestPath -Raw | ConvertFrom-Json
}
if ($Remove) {
	if ($previous) {
		foreach ($folder in @($previous.folders)) { Remove-Managed (Join-Path $mapsRoot $folder) }
		foreach ($name in @($previous.maps)) {
			Remove-Managed (Join-Path $instantDir $name)
			Remove-Managed (Join-Path $multiDir "$name.inf")
			Remove-Managed (Join-Path $multiDir "$name.bzn")
		}
		Remove-Item -LiteralPath $manifestPath -Force
	}
	Write-Host "Local maps: removed the profile overlay."
	return
}

if (-not (Test-Path -LiteralPath $Source -PathType Container)) {
	throw "Map pack not found: $Source"
}
$Source = (Resolve-Path -LiteralPath $Source).Path
$folders = @(Get-ChildItem -LiteralPath $Source -Directory | Sort-Object Name)
if (-not $folders.Count) { throw "No map folder in $Source" }

# What the previous run installed. Gone from the pack means gone from the
# overlay, so a removed map does not linger in the list.
$keepFolders = @($folders.Name)
$keepMaps = @()
foreach ($folder in $folders) {
	$inf = @(Get-ChildItem -LiteralPath $folder.FullName -Filter *.inf -File)
	if (-not $inf.Count) { throw "Map folder '$($folder.Name)' has no .inf." }
	$chosen = $inf | Where-Object { Test-Path -LiteralPath (Join-Path $folder.FullName ([IO.Path]::GetFileNameWithoutExtension($_.Name) + '.bzn')) } | Select-Object -First 1
	if (-not $chosen) { $chosen = $inf[0] }
	$name = [IO.Path]::GetFileNameWithoutExtension($chosen.Name)
	if (-not (Test-Path -LiteralPath (Join-Path $folder.FullName "$name.bzn"))) {
		throw "Map '$name' in '$($folder.Name)' has no .bzn."
	}
	$keepMaps += $name
}
$keepMaps = @($keepMaps | Sort-Object -Unique)

if ($previous) {
	foreach ($folder in @($previous.folders)) {
		if ($keepFolders -notcontains $folder) { Remove-Managed (Join-Path $mapsRoot $folder) }
	}
	foreach ($name in @($previous.maps)) {
			if ($keepMaps -notcontains $name) {
				Remove-Managed (Join-Path $instantDir $name)
				Remove-Managed (Join-Path $multiDir "$name.inf")
				Remove-Managed (Join-Path $multiDir "$name.bzn")
			}
	}
}

New-Item -ItemType Directory -Force $mapsRoot, $instantDir, $multiDir | Out-Null

# Copy the map's own files. Same-size files are left alone, so a re-run after
# adding one map only copies the new one.
$copied = 0
foreach ($folder in $folders) {
	$destFolder = Join-Path $mapsRoot $folder.Name
	New-Item -ItemType Directory -Force $destFolder | Out-Null
	foreach ($file in Get-ChildItem -LiteralPath $folder.FullName -File -Recurse) {
		$rel = $file.FullName.Substring($folder.FullName.Length).TrimStart('\')
		$dest = Join-Path $destFolder $rel
		$destDir = Split-Path $dest -Parent
		if (-not (Test-Path -LiteralPath $destDir)) { New-Item -ItemType Directory -Force $destDir | Out-Null }
		if ((Test-Path -LiteralPath $dest -PathType Leaf) -and ((Get-Item -LiteralPath $dest).Length -eq $file.Length)) { continue }
		Copy-Item -LiteralPath $file.FullName -Destination $dest -Force
		++$copied
	}
}

# Build the same Instant Action and MPI entries install.ps1 builds into a local
# install, but inside the profile addon that both configs mount first.
$count = & (Join-Path $PSScriptRoot 'New-SkirmishMaps.ps1') -Source @($mapsRoot) -OutDir $instantDir -MpiOutDir $multiDir
if ($count -ne $keepMaps.Count) {
	throw "Expected $($keepMaps.Count) map entries, the generator wrote $count."
}
# The engine lists BZN files, not INF descriptions, so the multiplayer list
# needs the map itself beside its description.
$mapFiles = & (Join-Path $PSScriptRoot 'Add-MpiMapFiles.ps1') -MapsDir $mapsRoot -MpiDir $multiDir

$manifest = [ordered]@{
	comment = 'Installed by tools\Install-LocalMaps.ps1; safe to delete with -Remove.'
	version = (Get-Content -LiteralPath (Join-Path $repo 'VERSION') -TotalCount 1).Trim()
	folders = $keepFolders
	maps = $keepMaps
}
[IO.File]::WriteAllText($manifestPath, ($manifest | ConvertTo-Json -Depth 3), [Text.UTF8Encoding]::new($false))

Write-Host "Local maps: $($keepMaps.Count) map(s) in $addon ($copied file(s) copied this run)."

if ($Verify) {
	& (Join-Path $PSScriptRoot 'Test-LocalMaps.ps1') -AddonDir $addon
}
