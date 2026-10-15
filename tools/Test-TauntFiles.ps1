<#
.SYNOPSIS
Checks that every taunt category in src/shared/Taunts.cpp has a file to load:
the game's own Taunts<suffix>.otf (bz2r_loc\bz2r_en) or one in mod\Data.
#>
[CmdletBinding()]
Param(
	[string]$BzDir = "V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R",
	[string]$Source
)

$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
if (-not $Source) { $Source = Join-Path $repo 'src\shared\Taunts.cpp' }
$text = [IO.File]::ReadAllText($Source)
$block = [regex]::Match($text, '(?s)TauntHeaders\[\]\s*=\s*\{(.*?)\};')
if (-not $block.Success) { throw "TauntHeaders not found in $Source." }
$suffixes = @([regex]::Matches($block.Groups[1].Value, '"([^"]+)"') | ForEach-Object { $_.Groups[1].Value })
if ($suffixes.Count -eq 0) { throw 'TauntHeaders is empty.' }

$places = @((Join-Path $BzDir 'bz2r_loc\bz2r_en'), (Join-Path $repo 'mod\Data'))
$missing = @()
foreach ($s in $suffixes) {
	$name = "Taunts$s"
	$found = $places | Where-Object { @(Get-ChildItem -LiteralPath $_ -Recurse -File -Filter $name -ErrorAction SilentlyContinue).Count -gt 0 }
	if (-not $found) { $missing += $name }
}
if ($missing.Count -gt 0) { throw "No file for taunt categories: $($missing -join ', ')." }
Write-Host "PASS: $($suffixes.Count) taunt categories have files."
