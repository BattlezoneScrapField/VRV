<#
.SYNOPSIS
Writes VRV's game key bindings: the player's own bzgame_keys.cfg with VRV's
bindings added, into VRV's data folder (searched before the game's).

.DESCRIPTION
VRV ships no copy of the game's key file. This script takes the first
bzgame_keys.cfg in the given data folders (the game's search order) and adds:

  Ctrl+Space  options.instant.bool31 1 (the mission DLL reads it and marks
              the selected units' Go To as forced, src/shared/UnitOrders.cpp),
              then the usual Space order (control.command.action.trigger)

Bind() runs console commands; several are separated by ';' (the game's own
file does this for the chat keys).

.PARAMETER Source
Data folders in the game's search order (highest priority first).

.PARAMETER OutDir
Folder for the written bzgame_keys.cfg.
#>
[CmdletBinding()]
Param(
	[Parameter(Mandatory)] [string[]]$Source,
	[Parameter(Mandatory)] [string]$OutDir
)

$ErrorActionPreference = "Stop"
$latin1 = [System.Text.Encoding]::GetEncoding(28591)

$found = $null
foreach ($dir in $Source) {
	if (-not (Test-Path -LiteralPath $dir)) { continue }
	$found = Get-ChildItem -LiteralPath $dir -Recurse -File -Filter "bzgame_keys.cfg" -ErrorAction SilentlyContinue | Select-Object -First 1
	if ($found) { break }
}
if (-not $found) { throw "bzgame_keys.cfg not found in the game data." }

$text = $latin1.GetString([System.IO.File]::ReadAllBytes($found.FullName))
$lines = [System.Collections.Generic.List[string]]::new()
foreach ($l in ($text -split "`r?`n")) {
	# A key file written earlier: keep the game's part only.
	if ($l -like "// VRV key bindings*") { break }
	$lines.Add($l)
}
while (($lines.Count -gt 0) -and ($lines[$lines.Count - 1].Trim() -eq "")) { $lines.RemoveAt($lines.Count - 1) }

$lines.Add("")
$lines.Add("// VRV key bindings, added by New-KeyBindings.ps1 at install to $($found.Name).")
$lines.Add("// Ctrl+Space: forced Go To (the units drive on even when shot at), then the usual Space order.")
$lines.Add("Bind(`"+ctrl Space`", `"options.instant.bool31 1;control.command.action.trigger`");")

New-Item -ItemType Directory -Force $OutDir | Out-Null
$out = Join-Path $OutDir "bzgame_keys.cfg"
[System.IO.File]::WriteAllBytes($out, $latin1.GetBytes(($lines -join "`r`n") + "`r`n"))
Write-Host "Key bindings: $out (from $($found.FullName))"
return $out
