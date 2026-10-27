<#
.SYNOPSIS
Writes the PLAY NOW map list (vrv_playnow_maps.txt) from VRV's Instant
Action catalogue.

.DESCRIPTION
One line per map: "<map>.bzn|<computer bases>|<1 for vacuum34's own>|<name>|<preview>",
the name being the .inf's missionName, as the Instant Action list shows it, and
the preview its mapTga picture (Play Presets shows the last map with it). The
mission DLL draws PLAY NOW games from it (src/shared/PlayRoll.h). Computer
bases come from the map's options_instant_float0 (New-SkirmishMaps.ps1);
maps with more than one are FFA maps. Lines are sorted so a seed keeps its
map between builds with the same catalogue.
#>
[CmdletBinding()]
Param(
	[Parameter(Mandatory)][string]$Catalogue,
	[Parameter(Mandatory)][string]$OutFile,
	[string[]]$Owned = @()
)
$ErrorActionPreference = 'Stop'
$own = @{}; foreach ($o in $Owned) { $own[$o.ToLower()] = $true }
$lines = foreach ($inf in Get-ChildItem -LiteralPath $Catalogue -Recurse -Filter '*.inf' | Sort-Object Name) {
	$name = [IO.Path]::GetFileNameWithoutExtension($inf.Name)
	if ($name -notmatch '^[A-Za-z0-9_.-]{1,59}$') { continue }
	$text = [IO.File]::ReadAllText($inf.FullName)
	$bases = 1
	if ($text -match '(?m)^\s*options_instant_float0\s*=\s*([0-9]+)') { $bases = [Math]::Max(1, [Math]::Min(14, [int]$Matches[1])) }
	# Printable ASCII only: the pool editor writes it into a shell cfg string.
	$title = ''
	if ($text -match '(?m)^\s*missionName\s*=\s*"([^"\r\n]*)"') { $title = ($Matches[1] -replace '[^\x20-\x7E]', '' -replace '[\\|]', '').Trim() }
	$preview = ''
	if ($text -match '(?m)^\s*mapTga\s*=\s*"([A-Za-z0-9_.-]{5,63})"') { $preview = $Matches[1] }
	# Play Presets hides the FFA rows for "VRV maps" (New-MainMenu.ps1): every
	# map of vacuum34's must be a duel.
	if ($own.ContainsKey($name.ToLower()) -and $bases -ne 1) { throw "$name is one of vacuum34's maps but has $bases computer bases: Play Presets treats VRV maps as duels." }
	"$name.bzn|$bases|$(if ($own.ContainsKey($name.ToLower())) { 1 } else { 0 })|$title|$preview"
}
if (-not $lines) { throw "No Instant Action maps under $Catalogue" }
$header = "// VRV: PLAY NOW's map list (tools/New-PlayNowMaps.ps1): file|computer bases|own map|name|preview"
[IO.File]::WriteAllText($OutFile, (@($header) + $lines -join "`r`n") + "`r`n", [Text.Encoding]::ASCII)
Write-Host "PLAY NOW map list: $(@($lines).Count) maps, $(@($lines | Where-Object { $_ -notmatch '^[^|]*\|1\|' }).Count) FFA"
