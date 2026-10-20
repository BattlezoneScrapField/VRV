<#
.SYNOPSIS
Puts a local map pack's geometry where the multiplayer map list can see it.

.DESCRIPTION
The engine builds the multiplayer map list from BZN files found under
Missions\Multiplayer. New-SkirmishMaps.ps1 writes only a <map>.inf
description there, which names the listing entry but is not itself listed;
VSR's own maps appear because their BZN files already sit under
Missions\Multiplayer in the VSR folders. A map pack that lives in Maps\ has
no BZN on that path, so its MPI descriptions were written and never shown.

This script copies <map>.bzn from the pack beside each matching <map>.inf in
the MPI folder. The bytes are not modified: the multiplayer game runs the
map's own Strategy02.dll, unlike the Instant Action copy whose DLL is
rewritten to Instant.dll. The pack itself is never changed: nothing is
deleted, and the copy runs only one way.

Only local maps are handled, one folder at a time, so no third-party map is
copied into a package or install. A published Workshop item must keep using
the BZN files of the VSR dependency.

.PARAMETER MapsDir
The pack root: one folder per map, each holding the map's files.

.PARAMETER MpiDir
The multiplayer listing folder, usually
VRV\Core\Missions\Multiplayer\VRV MPI or the profile addon equivalent.

.OUTPUTS
The number of BZN files written or refreshed.
#>
[CmdletBinding()]
Param(
	[Parameter(Mandatory)] [string]$MapsDir,
	[Parameter(Mandatory)] [string]$MpiDir
)

$ErrorActionPreference = 'Stop'
if (-not (Test-Path -LiteralPath $MapsDir -PathType Container)) { throw "Map pack not found: $MapsDir" }
if (-not (Test-Path -LiteralPath $MpiDir -PathType Container)) { throw "Multiplayer folder not found: $MpiDir" }
foreach ($path in @($MapsDir, $MpiDir)) {
	$entry = Get-Item -LiteralPath $path -Force
	if ($entry.Attributes -band [IO.FileAttributes]::ReparsePoint) { throw "Refusing to copy through a link: $path" }
}

# The INF names the entry; Windows file names are case-insensitive, but the
# destination must use the exact spelling of the file already there so the
# pair stays together on a case-sensitive copy of the folder.
$infByBase = @{}
foreach ($inf in Get-ChildItem -LiteralPath $MpiDir -Filter *.inf -File) {
	$infByBase[$inf.BaseName.ToLowerInvariant()] = $inf.BaseName
}

$written = 0
foreach ($bzn in Get-ChildItem -LiteralPath $MapsDir -Recurse -Filter *.bzn -File) {
	$base = [IO.Path]::GetFileNameWithoutExtension($bzn.Name)
	if ($base -like '*_vrv') { continue } # Instant Action copy, not a multiplayer map
	$key = $base.ToLowerInvariant()
	if (-not $infByBase.ContainsKey($key)) { continue } # no MPI description: not listed
	$dest = Join-Path $MpiDir ($infByBase[$key] + '.bzn')
	if ((Test-Path -LiteralPath $dest -PathType Leaf) -and
		((Get-Item -LiteralPath $dest).Length -eq $bzn.Length) -and
		((Get-FileHash -LiteralPath $dest -Algorithm SHA256).Hash -eq (Get-FileHash -LiteralPath $bzn.FullName -Algorithm SHA256).Hash)) { continue }
	Copy-Item -LiteralPath $bzn.FullName -Destination $dest -Force
	$written++
}

return $written
