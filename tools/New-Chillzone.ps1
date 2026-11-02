<#
.SYNOPSIS
Builds Chillzone's data (T-493) from chillzone\, or takes the owner's files
into chillzone\ first (-Import).

.DESCRIPTION
Chillzone is vacuum34's training and showcase ground (chillzone\SOURCES.md).
Its map files are a local input like the other owned maps (vac34_maps\Chillzone,
Get-PackageData.ps1 -OwnedMaps); this script makes the rest, into
mod\Data\Chillzone:

  vrvcz_<name>.odf      the owner's brighter weapons (chillzone\source\weapons)
                        under VRV names, their own references renamed with
                        them, so the game's weapons stay as they are elsewhere
  vrvcz_spawn.odf       the owner's spawner (spawned units come piloted); the
                        map's spawners are renamed to it (tools\chillzone_bzn.py)
  vrv_chillzone.txt     the recipe the startup (src\shared\Chillzone.h) makes
                        the map's "_vsr_n" kinds by from the installed VSR files:
                        "odf <kind> <parent> <flags>" and "weapon <game> <map>"
  vrvcz_vehicles.odf    the three craft MPI offers (chillzone\vrvcz_vehicles.odf)
  Chillzone_1.inf/.des  the map's listing and description, Instant Action and
                        MPI in one (chillzone\)

-Import <folder> reads the owner's Chillzone_Assets folder: its weapons and
spawner are copied as they are into chillzone\source, and each of its
"_vsr_n" kinds becomes one recipe line in chillzone\source\kinds.txt (the
kind, its parent, which of the owner's lines it adds). The kinds themselves,
VSR's files with the owner's lines, are never copied.
#>
[CmdletBinding()]
Param([string]$Import, [string]$OutDir)
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$own = Join-Path $repo 'chillzone'
$source = Join-Path $own 'source'
if (-not $OutDir) { $OutDir = Join-Path $repo 'mod\Data\Chillzone' }
$latin1 = [Text.Encoding]::GetEncoding(28591)

# The owner's weapons the map's units fire; their ordnance comes with them.
$Weapons = @('gchain_a', 'gchain_c', 'gminigun_a', 'gminigun_c', 'giongn_c')
$Ordnance = @('chain_a', 'chain_c', 'minigun_a', 'minigun_c', 'ionize_c')

function Get-OdfKeys([string]$Text) {
	$keys = @{}; $section = ''
	foreach ($line in $Text -split "`r?`n") {
		$t = ($line -replace '//.*$', '').Trim()
		if ($t -match '^\[([^\]]+)\]') { $section = $Matches[1].ToLowerInvariant(); continue }
		if ($t -match '^([A-Za-z0-9_]+)\s*=') { $keys["$section.$($Matches[1].ToLowerInvariant())"] = $true }
	}
	$keys
}

if ($Import) {
	$assets = (Resolve-Path -LiteralPath $Import).Path
	$weaponDir = Join-Path $source 'weapons'
	New-Item -ItemType Directory -Force -Path $weaponDir | Out-Null
	foreach ($name in $Weapons + $Ordnance) {
		Copy-Item -LiteralPath (Join-Path $assets "vac_Weapons\$name.odf") -Destination (Join-Path $weaponDir "$name.odf") -Force
	}
	Copy-Item -LiteralPath (Join-Path $assets 'noscrap_Vsr_odf\spawn.odf') -Destination (Join-Path $source 'spawn.odf') -Force
	$lines = @('// Chillzone''s kinds (tools\New-Chillzone.ps1 -Import, from the owner''s Chillzone_Assets\noscrap_Vsr_odf):',
		'// <kind> <parent> <flags>: g no scrap and no scorch, c a craft that keeps its pilot and leaves no scorch, - nothing.')
	foreach ($file in Get-ChildItem -LiteralPath (Join-Path $assets 'noscrap_Vsr_odf') -File | Where-Object { $_.Name -match '(?i)^([a-z0-9_]+)_vsr_n\.odf$' } | Sort-Object Name) {
		$kind = $file.BaseName.ToLowerInvariant()
		$parent = if ($kind -eq 'apmdmg_vsr_n') { 'apmdmg' } else { $kind -replace '_n$', '' }
		$keys = Get-OdfKeys ($latin1.GetString([IO.File]::ReadAllBytes($file.FullName)))
		$flags = ''
		if ($keys.ContainsKey('gameobjectclass.candropscrap')) { $flags += 'g' }
		if ($keys.ContainsKey('craftclass.canaieject')) { $flags += 'c' }
		if (-not $flags) { $flags = '-' }
		$lines += "$kind $parent $flags"
	}
	[IO.File]::WriteAllText((Join-Path $source 'kinds.txt'), ($lines -join "`r`n") + "`r`n", [Text.Encoding]::ASCII)
	Write-Host "Chillzone sources taken from $assets ($($lines.Count - 2) kinds)."
}

# The build: everything from chillzone\.
if (Test-Path -LiteralPath $OutDir) {
	Get-ChildItem -LiteralPath $OutDir -File | Remove-Item -Force
} else { New-Item -ItemType Directory -Force -Path $OutDir | Out-Null }
$renamed = @{}
foreach ($name in $Weapons + $Ordnance) { $renamed[$name] = "vrvcz_$name" }
# A name of the set in quotes, alone or before its section (".render"); a
# file of the game's (fireSound = "gchain_a.wav") keeps its name.
$pattern = '(?i)"(' + (($Weapons + $Ordnance | ForEach-Object { [regex]::Escape($_) }) -join '|') + ')(\.(?!(?:wav|tga|dds|xsi|fbx|msh|odf)")[A-Za-z0-9_]+)?"'
foreach ($name in $Weapons + $Ordnance) {
	$text = $latin1.GetString([IO.File]::ReadAllBytes((Join-Path $source "weapons\$name.odf")))
	$text = [regex]::Replace($text, $pattern, { param($m) '"' + $renamed[$m.Groups[1].Value.ToLowerInvariant()] + $m.Groups[2].Value + '"' })
	$text = "// VRV: vacuum34's $name for Chillzone (chillzone\SOURCES.md), under its own name.`r`n" + $text
	[IO.File]::WriteAllBytes((Join-Path $OutDir "vrvcz_$name.odf"), $latin1.GetBytes($text))
}
$spawn = $latin1.GetString([IO.File]::ReadAllBytes((Join-Path $source 'spawn.odf')))
[IO.File]::WriteAllBytes((Join-Path $OutDir 'vrvcz_spawn.odf'), $latin1.GetBytes("// VRV: vacuum34's spawner for Chillzone (chillzone\SOURCES.md): its units come piloted.`r`n" + $spawn))

$recipe = @('// VRV: Chillzone''s kinds and weapons (tools\New-Chillzone.ps1, src\shared\Chillzone.h).')
foreach ($line in [IO.File]::ReadAllLines((Join-Path $source 'kinds.txt'))) {
	$t = ($line -replace '//.*$', '').Trim()
	if ($t) { $recipe += "odf $t" }
}
foreach ($name in $Weapons) { $recipe += "weapon $name vrvcz_$name" }
[IO.File]::WriteAllText((Join-Path $OutDir 'vrv_chillzone.txt'), ($recipe -join "`r`n") + "`r`n", [Text.Encoding]::ASCII)
foreach ($name in 'vrvcz_vehicles.odf', 'Chillzone_1.inf', 'Chillzone_1.des') {
	Copy-Item -LiteralPath (Join-Path $own $name) -Destination (Join-Path $OutDir $name)
}
$count = @(Get-ChildItem -LiteralPath $OutDir -File).Count
Write-Host "Chillzone data: $count files in $OutDir"
