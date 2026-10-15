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

$bind = 'Bind("+ctrl Space", "options.instant.bool31 1;control.command.action.trigger");'
try {
	$stock = "// Game keys`r`nBind(`"+ctrl E`", `"mission.edit`");`r`nBind(`"-ctrl ;`", `"network.chateditline '/chatall';network.chatline.entered`");`r`n"
	[IO.File]::WriteAllText((Join-Path $game 'bzgame_keys.cfg'), $stock, [Text.Encoding]::ASCII)

	& (Join-Path $PSScriptRoot 'New-KeyBindings.ps1') -Source @($game) -OutDir $out | Out-Null
	$text = [IO.File]::ReadAllText((Join-Path $out 'bzgame_keys.cfg'))
	Assert ($text.Contains('Bind("+ctrl E", "mission.edit");')) 'The game key bindings must stay.'
	Assert ($text.Contains("network.chateditline '/chatall'")) 'The game key bindings must stay unchanged.'
	Assert (([regex]::Matches($text, [regex]::Escape($bind))).Count -eq 1) 'Ctrl+Space must be bound once to the force flag and the Space order.'

	# Its own output first in the search order: still one VRV block.
	& (Join-Path $PSScriptRoot 'New-KeyBindings.ps1') -Source @($out, $game) -OutDir $out | Out-Null
	$again = [IO.File]::ReadAllText((Join-Path $out 'bzgame_keys.cfg'))
	Assert (([regex]::Matches($again, [regex]::Escape($bind))).Count -eq 1) 'A second run must not add the binding twice.'
	Assert ($again -eq $text) 'A second run must write the same file.'

	# The DLL reads the variable the binding sets.
	$src = Join-Path (Split-Path $PSScriptRoot -Parent) 'src'
	$orders = [IO.File]::ReadAllText((Join-Path $src 'shared\UnitOrders.cpp'))
	Assert ($orders.Contains('"options.instant.bool31"')) 'UnitOrders.cpp must read options.instant.bool31.'
	# The game clears the selection when it gives the order, so the forced
	# mark goes on the Go To order itself (its start or new destination).
	$fighter = [regex]::Match($orders, '(?s)void UnitOrders::UpdateFighter\(.*?\n\}').Value
	Assert ($fighter -ne '') 'UpdateFighter not found.'
	Assert (-not $fighter.Contains('IsSelected(')) 'Forced Go To must not depend on the selection.'
	Assert ($fighter.Contains('GetCurrentCommandWhere(')) 'Forced Go To must spot a new Go To by its destination.'
	# No mission DLL makes interface names: they outlive the mission and the
	# next mission aborts with "Unable to create '<name>' since hash ... already exists".
	$sources = @(Get-ChildItem -LiteralPath $src -Recurse -File -Filter '*.cpp' | Where-Object { $_.Name -ne 'cintools.cpp' })
	Assert ($sources.Count -gt 10) 'Mission sources not found.'
	foreach ($file in $sources) {
		$code = [regex]::Replace([IO.File]::ReadAllText($file.FullName), '(?s)/\*.*?\*/|//[^\r\n]*', '')
		Assert (-not [regex]::IsMatch($code, '\bIFace_Create(Command|Integer|Float|String)\s*\(')) "$($file.Name) creates an interface name."
	}

	Write-Host "PASS: $script:checks checks; Ctrl+Space forced Go To binding."
} finally {
	Remove-Item -Recurse -Force $work -ErrorAction SilentlyContinue
}
