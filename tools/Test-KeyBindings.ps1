<#
.SYNOPSIS
Checks New-KeyBindings.ps1: the game's key file is kept and VRV's
Ctrl+Space binding is added exactly once, also when run on its own output.
#>
[CmdletBinding()]
Param()

$ErrorActionPreference = 'Stop'
$work = Join-Path ([IO.Path]::GetTempPath()) "VRV-keys-$([guid]::NewGuid().ToString('N'))"
$game = Join-Path $work 'game'
$out = Join-Path $work 'out'
New-Item -ItemType Directory -Force $game | Out-Null
$script:checks = 0

function Assert([bool]$Condition, [string]$Message) {
	$script:checks++
	if (-not $Condition) { throw $Message }
}

$bind = 'Bind("+ctrl Space", "vrv.forcegoto;control.command.action.trigger");'
try {
	$stock = "// Game keys`r`nBind(`"+ctrl E`", `"mission.edit`");`r`nBind(`"-ctrl ;`", `"network.chateditline '/chatall';network.chatline.entered`");`r`n"
	[IO.File]::WriteAllText((Join-Path $game 'bzgame_keys.cfg'), $stock, [Text.Encoding]::ASCII)

	& (Join-Path $PSScriptRoot 'New-KeyBindings.ps1') -Source @($game) -OutDir $out | Out-Null
	$text = [IO.File]::ReadAllText((Join-Path $out 'bzgame_keys.cfg'))
	Assert ($text.Contains('Bind("+ctrl E", "mission.edit");')) 'The game key bindings must stay.'
	Assert ($text.Contains("network.chateditline '/chatall'")) 'The game key bindings must stay unchanged.'
	Assert (([regex]::Matches($text, [regex]::Escape($bind))).Count -eq 1) 'Ctrl+Space must be bound once to vrv.forcegoto and the Space order.'

	# Its own output first in the search order: still one VRV block.
	& (Join-Path $PSScriptRoot 'New-KeyBindings.ps1') -Source @($out, $game) -OutDir $out | Out-Null
	$again = [IO.File]::ReadAllText((Join-Path $out 'bzgame_keys.cfg'))
	Assert (([regex]::Matches($again, [regex]::Escape($bind))).Count -eq 1) 'A second run must not add the binding twice.'
	Assert ($again -eq $text) 'A second run must write the same file.'

	# The DLL creates the command the binding runs.
	$orders = [IO.File]::ReadAllText((Join-Path (Split-Path $PSScriptRoot -Parent) 'src\shared\UnitOrders.cpp'))
	Assert ($orders.Contains('"vrv.forcegoto"')) 'UnitOrders.cpp must create vrv.forcegoto.'

	Write-Host "PASS: $script:checks checks; Ctrl+Space forced Go To binding."
} finally {
	Remove-Item -Recurse -Force $work -ErrorAction SilentlyContinue
}
