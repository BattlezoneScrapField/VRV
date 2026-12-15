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
  F           Follow Me for the owned selectable craft under the reticle

Number keys stay on the native mode_select input path, including individual
unit selection within a squad. Command-panel events route 4/6/7/8/9 to VRV's
selection-aware AutoDeploy, Hunt, Defend, Secure Pools and Auto Pod adapter.

Producer and submenu entries keep the engine's commands. Custom tactical
orders support local games and a sole MPI host. With remote peers, aimed F
uses native selection and Follow Me dispatch rather than custom transport.

Ctrl with Go To Nav (line 2) needs no binding: a binding never sees Ctrl
with a number key (tried: "+ctrl 2", "+ctrl -shift 2" and "LeftCtrl" set
nothing), so the mission DLL reads Ctrl itself in local games.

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
	# Video HUD owns Shift+F5; retain all other native bindings.
	if($l -match '(?i)^\s*Bind\("\+shift F5",\s*"view\.interface"\)') { continue }
	$lines.Add($l)
}
while (($lines.Count -gt 0) -and ($lines[$lines.Count - 1].Trim() -eq "")) { $lines.RemoveAt($lines.Count - 1) }

$lines.Add("")
$lines.Add("// VRV key bindings, added by New-KeyBindings.ps1 at install to $($found.Name).")
$lines.Add("// Ctrl+Space: forced Go To (the units drive on even when shot at), then the usual Space order.")
$lines.Add("Bind(`"+ctrl Space`", `"options.instant.bool31 1;control.command.action.trigger`");")
# Global digit bindings consume mode_select before the engine can select a
# squad member. Route tactical orders only through PressCommand events below.
$lines.Add('Bind("-shift -ctrl -alt F", "script.vrv.tactical.followaimed");')
# T-698: the generated file replaces the game's own key file, so it must keep
# Jump bound. Without this line Controls showed Jump as empty in a new profile.
$lines.Add('BindDiscrete("jump", "E");')


New-Item -ItemType Directory -Force $OutDir | Out-Null
$out = Join-Path $OutDir "bzgame_keys.cfg"
[System.IO.File]::WriteAllBytes($out, $latin1.GetBytes(($lines -join "`r`n") + "`r`n"))
Write-Host "Key bindings: $out (from $($found.FullName))"

# Patch the player's own command panel, just as for the key file. Never ship
# a copied game UI file in the mod or release. Independent VRV controls have
# constant captions; the engine can keep refreshing its native variables.
$nativePanel = $null
foreach ($dir in $Source) {
	if (-not (Test-Path -LiteralPath $dir)) { continue }
	$nativePanel = Get-ChildItem -LiteralPath $dir -Recurse -File -Filter 'bzgame_command.cfg' -ErrorAction SilentlyContinue | Select-Object -First 1
	if ($nativePanel) { break }
}
if ($nativePanel) {
	$panel = $latin1.GetString([IO.File]::ReadAllBytes($nativePanel.FullName))
	$panel = [regex]::Replace($panel, '(?ms)^[ \t]*// VRV COMMAND ROWS BEGIN\r?\n.*?^[ \t]*// VRV COMMAND ROWS END\r?\n', '')
	$panel = [regex]::Replace($panel, '(?ms)\r?\n// VRV COMMAND ROOTS BEGIN\r?\n.*?^// VRV COMMAND ROOTS END\r?\n', '')
	foreach ($row in @(@{ Key = 7; Var = 'bool30' }, @{ Key = 8; Var = 'bool29' }, @{ Key = 9; Var = 'bool23' })) {
		$panel = [regex]::Replace($panel, "(?m)^([ \t]*OnEvent\(`"PressCommand$($row.Key)`"\)\s*\{\s*)Cmd\(`"options\.instant\.$($row.Var) 1`"\);", "`$1Cmd(`"control.command.item$($row.Key).trigger`");")
	}
	foreach($key in @(4,5,6,7,8,9)) {
		$panel=[regex]::Replace($panel,'(OnEvent\("PressCommand'+$key+'"\)\s*\{\s*)Cmd\("(?:control\.command\.item'+$key+'\.trigger|script\.vrv\.tactical\.key'+$key+')"\);',('$1Cmd("script.vrv.tactical.key'+$key+'");'))
	}
	$anchor = [regex]::new('(?ms)(^[ \t]*OnEvent\("PressCommand0"\)\s*\{\s*Cmd\("control.command.item0.trigger"\);\s*\}\r?\n\s*^\}\r?\n?)')
	if ($anchor.Matches($panel).Count -ne 1) { throw 'Unsupported command panel: native PressCommand0 boundary was not found once.' }
	# Root controls start inactive. Children of CommandPanel are reactivated
	# by the engine whenever it opens a production/unit/submenu, causing the
	# old tactical rows to cover unrelated commands.
	# Shell resolution is 854x480. CommandPanel is at (10, 86).
	# Native slots within CommandPanel are:
	#   Slot 5: Y = 86 + 108 = 194
	#   Slot 7: Y = 86 + 142 = 228
	#   Slot 8: Y = 86 + 159 = 245
	#   Slot 9: Y = 86 + 176 = 262
	# Direct Pos(10, Y) matches the native geometry without relying on Align.
	$rows = "`r`n// VRV COMMAND ROOTS BEGIN`r`n"
	# T-1091: a service truck's native slot 5 is Pick Me Up (canRescue), so its
	# three medic orders take 6, 7 and 8.
	foreach ($row in @(@{ Key = 4; PosY = 177; Text = 'AutoDeploy'; Suffix = '' },
		@{ Key = 6; PosY = 211; Text = 'Hunt'; Var = 'hunttrigger'; Suffix = '' },
		@{ Key = 6; PosY = 211; Text = 'Defend Pools'; Var = 'hunttrigger'; Suffix = 'Turret' },
		@{ Key = 6; PosY = 211; Text = 'Medics'; Var = 'hunttrigger'; Suffix = 'Medic' },
		@{ Key = 6; PosY = 211; Text = 'Find Pool'; Var = 'hunttrigger'; Suffix = 'Scavenger' },
		@{ Key = 6; PosY = 211; Text = 'Air Raid'; Var = 'hunttrigger'; Suffix = 'Apc' },
		@{ Key = 6; PosY = 211; Text = 'Build Empty Scout 20'; Suffix = 'Scout' },
		@{ Key = 7; PosY = 228; Text = 'Defend'; Var = 'bool30'; Suffix = '' },
		@{ Key = 7; PosY = 228; Text = 'Defend medics'; Var = 'bool30'; Suffix = 'Medic' },
		@{ Key = 7; PosY = 228; Text = 'Repair'; Suffix = 'Repair' },
		@{ Key = 8; PosY = 245; Text = 'Secure Pools'; Var = 'bool29'; Suffix = '' },
		@{ Key = 8; PosY = 245; Text = 'Base medics'; Var = 'bool29'; Suffix = 'Medic' },
		@{ Key = 8; PosY = 245; Text = 'Pick Me Up'; Suffix = 'Pickup' },
		@{ Key = 9; PosY = 262; Text = 'Auto Pod'; Var = 'bool23'; Suffix = '' })) {
		$trigger = "script.vrv.tactical.key$($row.Key)"
		# A button never handles Button::Press itself: every control in this
		# game raises that event upward with NotifyParent and the parent's
		# OnEvent runs. The native rows and the escape pages both work that
		# way, and a row that attached OnEvent("Button::Press") directly was
		# active and visible yet never fired.
		$rows += @"
CreateControl("VrvCommand$($row.Key)$($row.Suffix)", "STATIC")
{
	Pos(10, $($row.PosY)); Size(230, 16);
	Style("TRANSPARENT", "NORENDERMENU");
	CreateControl("Row", "CommandPanelButton")
	{
		NotifyParent("Button::Press", "Press");
		CreateControl("Key", "CommandPanelKey") { Text("$($row.Key)"); }
		CreateControl("Item", "CommandPanelItem")
		{
			CreateControl("BG1", "CommandPanelItemBG1") {}
			CreateControl("BG2", "CommandPanelItemBG2") {}
			CreateControl("Text", "CommandPanelItemText") { Text("$($row.Text)"); }
		}
	}
	OnEvent("Press") { Cmd("$trigger"); }
}

"@
	}
	$rows += @"
CreateControl("VrvTacticalRefresh", "STATIC")
{
	Size(1,1); Style("TRANSPARENT","INERT");
	CreateControl("Poll", "Timer") { PollInterval(100); NotifyParent("Timer::Timeout","Refresh"); }
	OnEvent("Refresh") { Cmd("script.vrv.tactical.refresh"); }
}
Cmd("iface.activate VrvTacticalRefresh");

CreateControl("VrvCommand9On", "STATIC")
{
	Pos(10, 262); Size(230, 16);
	Style("TRANSPARENT", "NORENDERMENU");
	CreateControl("Row", "CommandPanelButton")
	{
		ColorGroup("MAGENTA");
		NotifyParent("Button::Press", "Press");
		CreateControl("Key", "CommandPanelKey")
		{
			ColorGroup("MAGENTA");
			Text("9");
		}
		CreateControl("Item", "CommandPanelItem")
		{
			ColorGroup("MAGENTA");
			CreateControl("BG1", "CommandPanelItemBG1")
			{
				ColorGroup("MAGENTA");
			}
			CreateControl("BG2", "CommandPanelItemBG2")
			{
				ColorGroup("MAGENTA");
			}
			CreateControl("Text", "CommandPanelItemText")
			{
				ColorGroup("MAGENTA");
				Text("Auto Pod [ON]");
			}
		}
	}
	OnEvent("Press") { Cmd("script.vrv.tactical.key9"); }
}

CreateControl("VrvCommand0Pod", "STATIC")
{
	Pos(10, 279); Size(230, 16);
	Style("TRANSPARENT", "NORENDERMENU");
	CreateControl("Row", "CommandPanelButton")
	{
		NotifyParent("Button::Press", "Press");
		CreateControl("Key", "CommandPanelKey")
		{
			Text("0");
		}
		CreateControl("Item", "CommandPanelItem")
		{
			CreateControl("BG1", "CommandPanelItemBG1") {}
			CreateControl("BG2", "CommandPanelItemBG2") {}
			CreateControl("Text", "CommandPanelItemText")
			{
				Text("Auto Pod");
			}
		}
	}
	OnEvent("Press") { Cmd("script.vrv.tactical.autopod"); }
}

CreateControl("VrvCommand0PodOn", "STATIC")
{
	Pos(10, 279); Size(230, 16);
	Style("TRANSPARENT", "NORENDERMENU");
	CreateControl("Row", "CommandPanelButton")
	{
		ColorGroup("MAGENTA");
		NotifyParent("Button::Press", "Press");
		CreateControl("Key", "CommandPanelKey")
		{
			ColorGroup("MAGENTA");
			Text("0");
		}
		CreateControl("Item", "CommandPanelItem")
		{
			ColorGroup("MAGENTA");
			CreateControl("BG1", "CommandPanelItemBG1")
			{
				ColorGroup("MAGENTA");
			}
			CreateControl("BG2", "CommandPanelItemBG2")
			{
				ColorGroup("MAGENTA");
			}
			CreateControl("Text", "CommandPanelItemText")
			{
				ColorGroup("MAGENTA");
				Text("Auto Pod [ON]");
			}
		}
	}
	OnEvent("Press") { Cmd("script.vrv.tactical.autopod"); }
}

// VRV COMMAND ROOTS END`r`n
"@
	foreach($state in @(@{Name='Off';Text='AutoBuild [OFF]'},@{Name='On';Text='AutoBuild [ON]'})) {
		$rows=$rows.Replace('// VRV COMMAND ROOTS END',@"
CreateControl("VrvCommand0$($state.Name)", "STATIC")
{
	Pos(10, 279); Size(230, 16); Style("TRANSPARENT", "NORENDERMENU");
	CreateControl("Row", "CommandPanelButton")
	{
		NotifyParent("Button::Press", "Press");
		CreateControl("Key", "CommandPanelKey") {Text("0");}
		CreateControl("Item", "CommandPanelItem") {
			CreateControl("BG1", "CommandPanelItemBG1") {}
			CreateControl("BG2", "CommandPanelItemBG2") {}
			CreateControl("Text", "CommandPanelItemText") {Text("$($state.Text)");}
		}
	}
	OnEvent("Press") { Cmd("script.vrv.tactical.key0"); }
}
CreateControl("VrvCommandF$($state.Name)", "STATIC")
{
	Pos(10, 296); Size(230, 16); Style("TRANSPARENT", "NORENDERMENU");
	CreateControl("Row", "CommandPanelButton")
	{
		NotifyParent("Button::Press", "Press");
		CreateControl("Key", "CommandPanelKey") {Text("F");}
		CreateControl("Item", "CommandPanelItem") {
			CreateControl("BG1", "CommandPanelItemBG1") {}
			CreateControl("BG2", "CommandPanelItemBG2") {}
			CreateControl("Text", "CommandPanelItemText") {Text("$($state.Text)");}
		}
	}
	OnEvent("Press") { Cmd("script.vrv.tactical.key0"); }
}
// VRV COMMAND ROOTS END
"@)
	}
	$panel = $anchor.Replace($panel, [Text.RegularExpressions.MatchEvaluator]{ param($match) $match.Value + $rows })
	[IO.File]::WriteAllBytes((Join-Path $OutDir 'bzgame_command.cfg'), $latin1.GetBytes($panel))
}

return $out
