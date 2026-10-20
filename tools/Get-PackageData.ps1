<#
.SYNOPSIS
Lists the reviewed VRV data files for both package builders.
.DESCRIPTION
Local imports are not release inputs. New owned data must be added here after
its origin is reviewed. This list works from a source archive without Git.
#>
[CmdletBinding()]
Param(
	[string]$SourceRoot = (Split-Path $PSScriptRoot -Parent),
	[switch]$DataOnly
)

$ErrorActionPreference = 'Stop'
$root = [IO.Path]::GetFullPath((Join-Path $SourceRoot 'mod'))
$relativePaths = @(
	'VRV.cfg',
	'Data/Config/Escape/vrv_escape_aces.cfg',
	'Data/Config/Escape/vrv_escape_heal.cfg',
	'Data/Config/Escape/vrv_escape_orders.cfg',
	'Data/Config/Escape/vrv_heal_vars.cfg',
	'Data/Config/Shell/bzshell_instant.cfg',
	'Data/Config/Shell/bzshell_instant_xo_VRV.cfg'
) + @(2..14 | ForEach-Object { "Data/Config/Shell/bzshell_instant_xo_VRVffa$_.cfg" }) + @(
	'Data/Taunts/CREDITS.txt',
	'Data/Taunts/Taunts_attack.otf'
)

# Validate the complete selected inventory before emitting anything. Reject
# links in every input component, including mod itself, before copying bytes.
$result = foreach ($relative in $relativePaths) {
	if ($DataOnly -and $relative -eq 'VRV.cfg') { continue }
	$path = $root
	foreach ($part in @('') + @($relative -split '/')) {
		if ($part) { $path = Join-Path $path $part }
		$item = Get-Item -LiteralPath $path -Force -ErrorAction SilentlyContinue
		if (-not $item) { throw "Package data missing: $relative ($path)" }
		if ($item.Attributes -band [IO.FileAttributes]::ReparsePoint) { throw "Package data contains a link: $path" }
	}
	if ($item.PSIsContainer) { throw "Package data is not a file: $relative" }
	[pscustomobject]@{ Relative = $relative; Source = $path }
}
$result
