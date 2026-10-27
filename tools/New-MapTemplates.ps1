<#
.SYNOPSIS
Writes Map Creator's starter maps (mod\Data\Templates) from vacuum34's own
template: a flat map whose every path a strategy map needs is already
placed, so a new map maker only moves them (Shift+F9) and builds the land.

.DESCRIPTION
The source is the owner's _TEMPLATE1 (addon_vac34\_TEMPLATE1 in his
profile): TEMPLATE1.bzn with edge_path, Player_1, Enemy_11, hold1-4,
11Patrol1-4, 11MLay1-4, attack1-3 and Capturegoal1-5, the player's scout and
no other object, on a flat 2048 m terrain (.trn, .ter, .sky, .wat; the .ter sets the size, its .trn [Size] says 4096).

Each starter keeps those bytes and changes three strings of the binary BZN
(version 1196): its own name, its terrain's name and its mission DLL.
Instant.dll plays the blank as a sandbox with VRV's jet, shields and HUD
(src/shared/MapCreatorHost.h knows it by name; the maps made from it by their
.inf); the source's empty.dll is not a file the game has. A binary BZN keeps a string as the records
02 01 00 <length> and 02 <length> 00 <bytes>, the terrain name as one
100-byte record (02 64 00), and no offsets, so a string may change length.
#>
[CmdletBinding()]
Param(
	[string]$Source = (Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'My Games\Battlezone Combat Commander\addon_vac34\_TEMPLATE1'),
	[string]$OutDir
)
$ErrorActionPreference = 'Stop'
if (-not $OutDir) { $OutDir = Join-Path $PSScriptRoot '..\mod\Data\Templates' }
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null

# Byte helpers return through Write-Output -NoEnumerate: a plain return of a
# byte[] reaches the caller as object[].
function Find-Bytes([byte[]]$Data, [byte[]]$Pattern) {
	$found = New-Object System.Collections.Generic.List[int]
	for ($i = 0; $i -le $Data.Length - $Pattern.Length; $i++) {
		$match = $true
		for ($j = 0; $j -lt $Pattern.Length; $j++) { if ($Data[$i + $j] -ne $Pattern[$j]) { $match = $false; break } }
		if ($match) { $found.Add($i) }
	}
	Write-Output -NoEnumerate $found
}
function Join-Bytes([byte[][]]$Parts) {
	$stream = New-Object IO.MemoryStream
	foreach ($part in $Parts) { $stream.Write($part, 0, $part.Length) }
	Write-Output -NoEnumerate $stream.ToArray()
}
function String-Record([string]$Value) {
	$text = [Text.Encoding]::ASCII.GetBytes($Value)
	if ($text.Length -lt 1 -or $text.Length -gt 255) { throw "BZN string length out of range: $Value" }
	Write-Output -NoEnumerate (Join-Bytes @([byte[]](2, 1, 0, $text.Length, 2, $text.Length, 0), $text))
}
# Replaces the one string record holding $From.
function Set-String([byte[]]$Data, [string]$From, [string]$To) {
	$was = String-Record $From
	$at = Find-Bytes $Data $was
	if ($at.Count -ne 1) { throw "BZN string '$From' found $($at.Count) times, expected once." }
	$before = [byte[]]::new($at[0]); [Array]::Copy($Data, 0, $before, 0, $at[0])
	$rest = $Data.Length - $at[0] - $was.Length
	$after = [byte[]]::new($rest); [Array]::Copy($Data, $at[0] + $was.Length, $after, 0, $rest)
	Write-Output -NoEnumerate (Join-Bytes @($before, (String-Record $To), $after))
}
# The terrain name: one fixed 100-byte record, zero padded (the source has
# TEMPLATE1, a zero, then bzn).
function Set-Terrain([byte[]]$Data, [string]$From, [string]$To) {
	$head = Join-Bytes @([byte[]](2, 100, 0), [Text.Encoding]::ASCII.GetBytes($From), [byte[]](0))
	$at = Find-Bytes $Data $head
	if ($at.Count -ne 1) { throw "BZN terrain '$From' found $($at.Count) times, expected once." }
	$text = [Text.Encoding]::ASCII.GetBytes($To)
	if ($text.Length -ge 100) { throw "Terrain name too long: $To" }
	$copy = [byte[]]$Data.Clone()
	for ($i = 0; $i -lt 100; $i++) { $copy[$at[0] + 3 + $i] = if ($i -lt $text.Length) { $text[$i] } else { 0 } }
	Write-Output -NoEnumerate $copy
}

$sourceName = 'TEMPLATE1'
$bzn = [IO.File]::ReadAllBytes((Join-Path $Source "$sourceName.bzn"))
$header = [Text.Encoding]::ASCII.GetString($bzn, 0, [Math]::Min(64, $bzn.Length))
if ($header -notmatch 'version \[1\] =\r?\n1196' -or $header -notmatch 'binarySave \[1\] =\r?\ntrue') { throw 'The template is not a 2.0.185 binary BZN (version 1196).' }
# A path name is the records 04 04 00 <int32 length> and 02 <length> 00 <bytes>.
foreach ($path in @('edge_path', 'Player_1', 'Enemy_11', 'hold1', '11Patrol1', '11MLay1', 'attack1', 'Capturegoal1')) {
	$text = [Text.Encoding]::ASCII.GetBytes($path)
	$record = Join-Bytes @([byte[]](4, 4, 0), [BitConverter]::GetBytes([int]$text.Length), [byte[]](2, $text.Length, 0), $text)
	if ((Find-Bytes $bzn $record).Count -ne 1) { throw "The template lacks the path $path." }
}

$starters = @(@{ Name = 'vrv_new_blank' })
foreach ($starter in $starters) {
	$name = $starter.Name
	$data = Set-String $bzn "$sourceName.bzn" "$name.bzn"
	$data = Set-Terrain $data $sourceName $name
	$data = Set-String $data 'empty.dll' 'Instant.dll'
	# The source's craft record is the newer layout that the public 2.0.185
	# loader rejects ("SAVEGAME CORRUPT ... SeqNo 1"); bzn_compat.py writes the
	# 2.0.185 layout, as New-WorkshopItem.ps1 does for the owned map pack.
	$work = Join-Path ([IO.Path]::GetTempPath()) ('vrv-template-' + [guid]::NewGuid().ToString('N'))
	New-Item -ItemType Directory -Path (Join-Path $work 'in'), (Join-Path $work 'out') | Out-Null
	try {
		[IO.File]::WriteAllBytes((Join-Path $work "in\$name.bzn"), $data)
		& python -I (Join-Path $PSScriptRoot 'bzn_compat.py') convert (Join-Path $work "in\$name.bzn") --to 185 --output-dir (Join-Path $work 'out') | Out-Null
		if ($LASTEXITCODE) { throw "bzn_compat.py could not convert $name.bzn to 2.0.185." }
		Copy-Item -LiteralPath (Join-Path $work "out\$name.bzn") -Destination (Join-Path $OutDir "$name.bzn") -Force
	} finally { Remove-Item -LiteralPath $work -Recurse -Force -ErrorAction SilentlyContinue }
	foreach ($ext in @('trn', 'ter', 'sky', 'wat')) {
		$from = Get-ChildItem -LiteralPath $Source -File | Where-Object { $_.Name -ieq "$sourceName.$ext" } | Select-Object -First 1
		if (-not $from) { throw "The template lacks $sourceName.$ext." }
		Copy-Item -LiteralPath $from.FullName -Destination (Join-Path $OutDir "$name.$ext") -Force
	}
	Write-Host "Map template $name -> $OutDir"
}
