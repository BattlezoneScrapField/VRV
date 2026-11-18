<#
.SYNOPSIS
Writes the map editor's Hadean, Cerberi and VSR objects
(mod\Data\Config\Editor\vrv_editor_objects.txt).

.DESCRIPTION
The game's Object tool lists the stock races only. VRV puts the Hadean and
Cerberi objects and the VSR craft and buildings VRV plays with into the game's
own lists: units at the end of Vehicle, buildings at the end of Building,
powerups at the end of PowerUp. The map preparation at game start projects the
game's bzeditor_object1.cfg with them (src/shared/RuntimeData.h
ProjectEditorObjects), so no copy of the game's file ships. One line per
object: "<list>|<odf>|<label>", list 1 Vehicle, 2 Building, 4 PowerUp, the
label "<Race>_<unitName>" as the game's lists name theirs ("VSR_<Race>_..."
for VSR's). Names come from the installed packs: the FE:R Hadean and Cerberi
asset packs (Workshop 2785542655 and 2814914461) and VSR's recycler variants
(Workshop 3532748119 Standard, 1325933293 Experimental and Plus). Only the ODF
names and their unitName are read, no file of theirs ships. FE:R craft ODFs
start with <race>v, buildings with <race>b, powerups with ap or <race>p; VSR's
are the <race>v / <race>b ODFs ending in "vsr" (CPU-only copies left out). An
ODF without its own unitName takes the one it inherits through classLabel
(VSR, FE:R or the game's bz2r_res ODFs).
#>
[CmdletBinding()]
Param([string]$Workshop, [string]$GameRes, [string]$OutDir)
$ErrorActionPreference = 'Stop'
if (-not $OutDir) { $OutDir = Join-Path $PSScriptRoot '..\mod\Data\Config\Editor' }
$steam = (Get-ItemProperty 'HKCU:\Software\Valve\Steam' -ErrorAction SilentlyContinue).SteamPath
if (-not $Workshop) {
	$Workshop = @("$steam/steamapps/workshop/content/624970", 'V:\__STORE_V\_SOFT\Steam\steamapps\workshop\content\624970') | Where-Object { $_ -and (Test-Path $_) } | Select-Object -First 1
}
if (-not $Workshop -or -not (Test-Path $Workshop)) { throw 'Workshop content folder 624970 not found; pass -Workshop.' }
if (-not $GameRes) {
	$GameRes = @("$steam/steamapps/common/BZ2R/bz2r_res", 'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R\bz2r_res') | Where-Object { $_ -and (Test-Path $_) } | Select-Object -First 1
}
if (-not $GameRes -or -not (Test-Path $GameRes)) { throw 'The game''s bz2r_res folder not found; pass -GameRes.' }

function Read-Odfs([string]$Root) {
	if (-not (Test-Path -LiteralPath $Root)) { throw "Pack folder $Root is not installed." }
	foreach ($odf in Get-ChildItem -LiteralPath $Root -Recurse -Filter '*.odf' | Sort-Object Name) {
		$name = [IO.Path]::GetFileNameWithoutExtension($odf.Name).ToLower()
		if ($name -notmatch '^[a-z0-9_]{2,31}$') { continue }
		$text = [IO.File]::ReadAllText($odf.FullName)
		$unit = if ($text -match '(?mi)^\s*unitName\s*=\s*"([^"]{1,40})"') { $Matches[1] } else { '' }
		$parent = if ($text -match '(?mi)^\s*classLabel\s*=\s*"?([A-Za-z0-9_]{2,31})') { $Matches[1].ToLower() } else { '' }
		[pscustomobject]@{ Name = $name; Unit = $unit; Parent = $parent }
	}
}
# Names an ODF can inherit: the first ODF of a name wins, as in the mount order.
$byName = @{}
function Add-Known($Odfs) { foreach ($o in $Odfs) { if (-not $byName.ContainsKey($o.Name)) { $byName[$o.Name] = $o } } }
function Get-UnitName([string]$Name) {
	$n = $Name
	for ($depth = 0; $n -and $depth -lt 8; $depth++) {
		$o = $byName[$n]; if (-not $o) { break }
		if ($o.Unit) { return $o.Unit }
		if ($o.Parent -eq $n) { break }
		$n = $o.Parent
	}
	return ''
}
function Get-Unit([string]$Name) {
	$unit = ((Get-UnitName $Name) -replace '[^\x20-\x7E]', '' -replace '["\\|]', '').Trim()
	if (-not $unit) { $unit = $Name }
	return $unit
}
# The editor's list shows about 36 characters (seen in game). A VSR row that
# tells its ODF apart names it without the "vsr" every VSR ODF ends in (the
# Config box shows the whole name once picked); a row still too wide shortens
# the unit name, whole words first.
function Get-FittedRow([string]$Prefix, [string]$Unit, [string]$Tag) {
	$tail = " ($Tag)"; $room = 36 - $Prefix.Length - 1 - $tail.Length
	$words = @($Unit -split ' ')
	while ($words.Count -gt 1 -and ($words -join ' ').Length -gt $room) { $words = @($words[0..($words.Count - 2)]) }
	$text = $words -join ' '
	if ($text.Length -gt $room) { $text = $text.Substring(0, [Math]::Max(1, $room)).TrimEnd() }
	return "${Prefix}_$text$tail"
}

$fer = @(
	@{ Pack = '2785542655'; Race = 'e'; Name = 'Hadean' },
	@{ Pack = '2814914461'; Race = 'c'; Name = 'Cerberi' }
)
$vsrRoots = @((Join-Path $Workshop '3532748119\Recycler_Variants'), (Join-Path $Workshop '1325933293\VSR\Recycler Variants'))
$vsrRace = @{ i = 'ISDF'; f = 'Scion'; e = 'Hadean'; h = 'Hadean'; c = 'Cerberi' }

$vsrOdfs = @(foreach ($root in $vsrRoots) { Read-Odfs $root })
$cameraRoot = Join-Path $Workshop '1325933293/VSR/Extras/Camera Pods'
$cameraOdfs = @(if (Test-Path -LiteralPath $cameraRoot) { Read-Odfs $cameraRoot })
$ferOdfs = @{}
foreach ($race in $fer) { $ferOdfs[$race.Pack] = @(Read-Odfs (Join-Path $Workshop $race.Pack)) }
Add-Known $vsrOdfs
Add-Known $cameraOdfs
foreach ($race in $fer) { Add-Known $ferOdfs[$race.Pack] }
Add-Known @(Read-Odfs $GameRes)

$groups = New-Object System.Collections.Generic.List[object]
foreach ($race in $fer) {
	$seen = @{}
	$objects = @(foreach ($o in $ferOdfs[$race.Pack]) {
		if ($seen.ContainsKey($o.Name)) { continue }
		$list = if ($o.Name -match "^$($race.Race)v") { 1 } elseif ($o.Name -match "^$($race.Race)b") { 2 } elseif ($o.Name -match "^(ap|$($race.Race)p)") { 4 } else { 0 }
		if (-not $list) { continue }
		$seen[$o.Name] = $true
		# FE:R rows keep the ODF's own unitName, as before VSR's were added.
		$label = ($o.Unit -replace '[^\x20-\x7E]', '' -replace '["\\|]', '').Trim()
		if (-not $label) { $label = $o.Name }
		[pscustomobject]@{ List = $list; Odf = $o.Name; Label = "$($race.Name)_$label" }
	})
	$groups.Add(@{ Name = $race.Name; Objects = $objects; Lists = @(1, 2, 4) })
}
$seen = @{}
$vsr = @(foreach ($o in $vsrOdfs) {
	if ($seen.ContainsKey($o.Name) -or $o.Name -notmatch '^([ifehc])([vb])[a-z0-9_]*vsr$' -or $o.Name -match 'cpu') { continue }
	$race = $vsrRace[$Matches[1]]; $list = if ($Matches[2] -eq 'v') { 1 } else { 2 }
	$seen[$o.Name] = $true
	$unit = Get-Unit $o.Name
	[pscustomobject]@{ List = $list; Odf = $o.Name; Prefix = "VSR_$race"; Unit = $unit; Label = "VSR_${race}_$unit"; Tag = ($o.Name -replace '_?vsr$', '') }
})
# Visible editor aliases keep VSR's Blink and SITE Camera equipment. RuntimeFx
# creates the definitions; EditorCameraPodsHost empties newly placed local pods.
$vsr += @(foreach ($race in 'i','f','e') {
    $parent = "${race}vcamr_vsr"
    if (-not ($cameraOdfs | Where-Object Name -eq $parent)) { continue }
    [pscustomobject]@{ List=1; Odf="${race}vrv_cam_pod"; Prefix="VSR_$($vsrRace[$race])"; Unit='Camera Pod (empty)'; Label="VSR_$($vsrRace[$race])_Camera Pod (empty)"; Tag="${race}vrv_cam_pod" }
})
# Two ODFs that differ only in "_vsr" against "vsr" keep their whole names.
foreach ($same in @($vsr | Group-Object Tag | Where-Object Count -gt 1)) { foreach ($o in $same.Group) { $o.Tag = $o.Odf } }
$groups.Add(@{ Name = 'VSR'; Objects = $vsr; Lists = @(1, 2) })

$out = New-Object System.Collections.Generic.List[string]
$out.Add('// VRV: Hadean, Cerberi and VSR objects for the editor''s Vehicle (1), Building (2) and PowerUp (4) lists.')
$out.Add('// Generated by vrv\tools\New-EditorObjects.ps1 - edit that script, not this file. list|odf|label')
$counts = @{}
foreach ($group in $groups) {
	foreach ($list in $group.Lists) {
		$items = @($group.Objects | Where-Object { $_.List -eq $list } | Sort-Object Label, Odf)
		if (-not $items.Count) { throw "No $($group.Name) objects for list $list." }
		# A name two ODFs share gets the ODF beside it, so each row is told apart.
		$shared = @($items | Group-Object Label | Where-Object Count -gt 1 | ForEach-Object Name)
		foreach ($it in $items) {
			$label = if ($shared -notcontains $it.Label) { $it.Label }
				elseif ($it.PSObject.Properties['Prefix']) { Get-FittedRow $it.Prefix $it.Unit $it.Tag }
				else { "$($it.Label) ($($it.Odf))" }
			if ($label.Length -gt 48) { $label = $label.Substring(0, 48).TrimEnd() }
			$out.Add("$list|$($it.Odf)|$label")
		}
		$counts["$($group.Name) $list"] = $items.Count
	}
}
$text = ($out -join "`r`n") + "`r`n"
foreach ($c in $text.ToCharArray()) { if ([int]$c -gt 126) { throw 'Non-ASCII text in the object lists.' } }
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
[IO.File]::WriteAllText((Join-Path $OutDir 'vrv_editor_objects.txt'), $text, [Text.Encoding]::ASCII)
$old = Join-Path $OutDir 'vrv_editor_objects.cfg'
if (Test-Path -LiteralPath $old) { Remove-Item -LiteralPath $old }
$fe = ($counts.GetEnumerator() | Where-Object { $_.Key -notlike 'VSR *' } | Measure-Object Value -Sum).Sum
$vs = ($counts.GetEnumerator() | Where-Object { $_.Key -like 'VSR *' } | Measure-Object Value -Sum).Sum
Write-Host "Editor objects: $fe Hadean and Cerberi and $vs VSR objects for the Vehicle, Building and PowerUp lists"
