<#
.SYNOPSIS
Writes the PLAY NOW map list (vrv_playnow_maps.txt) from VRV's Instant
Action catalogue.

.DESCRIPTION
One line per map: "<map>.bzn|<computer bases>|<1 for vacuum34's own>". The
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
	"$name.bzn|$bases|$(if ($own.ContainsKey($name.ToLower())) { 1 } else { 0 })"
}
if (-not $lines) { throw "No Instant Action maps under $Catalogue" }
$header = "// VRV: PLAY NOW's map list (tools/New-PlayNowMaps.ps1): file|computer bases|own map"
[IO.File]::WriteAllText($OutFile, (@($header) + $lines -join "`r`n") + "`r`n", [Text.Encoding]::ASCII)
Write-Host "PLAY NOW map list: $(@($lines).Count) maps, $(@($lines | Where-Object { $_ -notmatch '\|1\|' }).Count) FFA"
