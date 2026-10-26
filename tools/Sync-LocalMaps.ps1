<#
.SYNOPSIS
Copies the owner's local map pack into mod\Data\Maps for a VRV install.

.DESCRIPTION
Git never tracks maps (docs/PROVENANCE.md). The owner's own pack lives outside
the repository and is copied here so install.ps1 picks it up: every child of
mod\Data\Maps is copied into VRV\Core, and every strategy map in it becomes an
Instant Action and MPI entry. The native Workshop builder reads the ten maps
listed by Get-PackageData.ps1 -OwnedMaps from here too.

The copy is additive and idempotent: files already present with the same SHA-256
are left alone, so a re-run after adding one map only copies the new one.
Nothing is deleted; use -Force to overwrite files that differ.

.PARAMETER Source
The pack to copy. Default: ..\vac34_maps beside the vrv folder, which is where
the BZDECOMP workspace keeps it.

.PARAMETER Force
Overwrite files whose content differs from the source.

.PARAMETER Verify
Run tools\Test-LocalMaps.ps1 afterwards.
#>
[CmdletBinding()]
Param(
	[string]$Source,
	[switch]$Force,
	[switch]$Verify
)

$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
if (-not $Source) { $Source = Join-Path (Split-Path $repo -Parent) 'vac34_maps' }
if (-not (Test-Path -LiteralPath $Source -PathType Container)) {
	throw "Map pack not found: $Source"
}
$Source = (Resolve-Path -LiteralPath $Source).Path
$target = Join-Path $repo 'mod\Data\Maps'
New-Item -ItemType Directory -Force $target | Out-Null

$copied = 0
$skipped = 0
foreach ($folder in Get-ChildItem -LiteralPath $Source -Directory) {
	$destFolder = Join-Path $target $folder.Name
	New-Item -ItemType Directory -Force $destFolder | Out-Null
	foreach ($file in Get-ChildItem -LiteralPath $folder.FullName -File -Recurse) {
		$rel = $file.FullName.Substring($folder.FullName.Length).TrimStart('\')
		$dest = Join-Path $destFolder $rel
		$destDir = Split-Path $dest -Parent
		if (-not (Test-Path -LiteralPath $destDir)) { New-Item -ItemType Directory -Force $destDir | Out-Null }
		$exists = Test-Path -LiteralPath $dest -PathType Leaf
		if ($exists) {
			if((Get-FileHash -LiteralPath $dest -Algorithm SHA256).Hash -eq (Get-FileHash -LiteralPath $file.FullName -Algorithm SHA256).Hash) {
				++$skipped
				continue
			}
			if(-not $Force) {throw "Local map input differs: $dest. Use -Force to replace it from the preserved source."}
		}
		Copy-Item -LiteralPath $file.FullName -Destination $dest -Force
		++$copied
	}
}
$folders = @(Get-ChildItem -LiteralPath $Source -Directory).Count
Write-Host "Local maps: $folders folder(s), $copied file(s) copied, $skipped already in place."

if ($Verify) {
	& (Join-Path $PSScriptRoot 'Test-LocalMaps.ps1')
}
