<#
.SYNOPSIS
Checks New-KeyBindings.ps1: the game's key file is kept and VRV's
Ctrl+Space is added exactly once and native numeric selection is preserved, also
when run on its own output. Custom rows are inactive independent roots.
#>
[CmdletBinding()]
Param([string]$BindingsSource)

$ErrorActionPreference = 'Stop'
$generator = if($BindingsSource) { (Resolve-Path -LiteralPath $BindingsSource).Path } else { Join-Path $PSScriptRoot 'New-KeyBindings.ps1' }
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
$bindDefend = 'Bind("-shift -ctrl 7", "options.instant.bool30 1");'
$bindSecure = 'Bind("-shift -ctrl 8", "options.instant.bool29 1");'
$bindPods = 'Bind("-shift -ctrl 9", "options.instant.bool23 1");'
try {
	$stock = "// Game keys`r`nBind(`"+shift F5`", `"view.interface`");`r`nBind(`"+ctrl E`", `"mission.edit`");`r`nBind(`"-ctrl ;`", `"network.chateditline '/chatall';network.chatline.entered`");`r`n"
	[IO.File]::WriteAllText((Join-Path $game 'bzgame_keys.cfg'), $stock, [Text.Encoding]::ASCII)
	$nativePanel = @'
// Fixture native panel, including a production command that must survive.
CreateControl("CommandPanel", "WINDOW")
{
	OnEvent("PressCommand4") { Cmd("control.command.item4.trigger"); }
	OnEvent("PressCommand5") { Cmd("control.command.item5.trigger"); }
	OnEvent("PressCommand6") { Cmd("control.command.item6.trigger"); }
	OnEvent("PressCommand7") { Cmd("control.command.item7.trigger"); }
	OnEvent("PressCommand8") { Cmd("control.command.item8.trigger"); }
	OnEvent("PressCommand9") { Cmd("control.command.item9.trigger"); }
	OnEvent("PressCommand0")
	{
		Cmd("control.command.item0.trigger");
	}
}
'@
	[IO.File]::WriteAllText((Join-Path $game 'bzgame_command.cfg'), $nativePanel, [Text.Encoding]::ASCII)

	& $generator -Source @($game) -OutDir $out | Out-Null
	$text = [IO.File]::ReadAllText((Join-Path $out 'bzgame_keys.cfg'))
	Assert (-not $text.Contains('view.interface')) 'Shift+F5 must reach the selective Video HUD profile without native blanket hiding.'
	Assert ($text.Contains('Bind("+ctrl E", "mission.edit");')) 'The game key bindings must stay.'
	Assert (([regex]::Matches($text,[regex]::Escape('Bind("-shift -ctrl -alt F", "script.vrv.tactical.followaimed");'))).Count -eq 1) 'F binds the aimed Follow adapter exactly once without replacing modifier bindings.'
	Assert ($text.Contains("network.chateditline '/chatall'")) 'The game key bindings must stay unchanged.'
	# T-698: Jump must stay visible in Controls in a profile made from defaults.
	Assert (([regex]::Matches($text, [regex]::Escape('BindDiscrete("jump", "E");'))).Count -eq 1) 'Jump must stay bound to E once.'
	Assert (([regex]::Matches($text, [regex]::Escape($bind))).Count -eq 1) 'Ctrl+Space must be bound once to the force flag and the Space order.'
	foreach($key in 0..9) {
		Assert (-not [regex]::IsMatch($text, 'Bind\("[^"\r\n]*\b'+$key+'"')) "Key $key must reach the native mode_select input for individual squad selection."
	}
	Assert (-not $text.Contains('Bind("+shift -ctrl p"')) 'Auto Pod uses the requested recycler row 9.'
	# A binding never sees Ctrl with a number key: Ctrl with Go To Nav is
	# read by the DLL, nothing is bound for it.
	Assert (-not [regex]::IsMatch($text, 'Bind\("[^"]*\+ctrl[^"]*\b[0-9]"')) 'No Ctrl+number binding: the game never runs it.'
	$panel = [IO.File]::ReadAllText((Join-Path $out 'bzgame_command.cfg'))
	foreach ($key in @(4, 6, 7, 8, 9)) {
		Assert ([regex]::Matches($panel, 'CreateControl\("VrvCommand' + $key + '"').Count -eq 1) "Custom row $key must occur once."
		$pos = $panel.IndexOf('CreateControl("VrvCommand' + $key + '"')
		$prefix = [regex]::Replace($panel.Substring(0, $pos), '//[^\r\n]*|"[^"\r\n]*"', '')
		Assert (([regex]::Matches($prefix, '\{')).Count -eq ([regex]::Matches($prefix, '\}')).Count) "Custom row $key must be a root, outside the engine-owned CommandPanel."
	}
	Assert ([regex]::Matches($panel, 'CreateControl\("VrvCommand9On"').Count -eq 1) "Custom row 9 [ON] must occur once."
	# T-1091: a service truck's native 5 is Pick Me Up; the medic rows are 6, 7 and 8.
	Assert (-not $panel.Contains('VrvCommand5Medic') -and -not $panel.Contains('Pos(10, 194);')) 'No VRV row covers native slot 5 (Pick Me Up).'
	Assert ($panel.Contains('Pos(10, 228);') -and $panel.Contains('CreateControl("VrvCommand7Medic", "STATIC")') -and $panel.Contains('Text("Defend medics");')) 'Medic row 7 (Defend medics) matches native slot 7.'
	$baseMedic = [regex]::Match($panel, '(?s)CreateControl\("VrvCommand8Medic", "STATIC"\)\s*\{\s*Pos\(10, (\d+)\);.*?Text\("([^"]+)"\);.*?OnEvent\("Press"\) \{ Cmd\("([^"]+)"\); \}')
	Assert ($baseMedic.Success -and $baseMedic.Groups[1].Value -eq '245' -and $baseMedic.Groups[2].Value -eq '8' -and $baseMedic.Groups[3].Value -eq 'script.vrv.tactical.key8') 'Medic row 8 (Base medics) sits on native slot 8 and sends key8.'
	Assert ($panel.Contains('Text("Base medics");')) 'Medic row 8 is captioned Base medics.'
	Assert ($panel.Contains('Pos(10, 177);') -and $panel.Contains('Text("AutoDeploy");')) 'AutoDeploy is a visible row in native slot 4.'
	Assert (!$panel.Contains('VrvCommand4Satellite') -and !$panel.Contains('Text("Satellite View");')) 'Satellite belongs on the base bar.'
	$iconPath = Join-Path (Split-Path $PSScriptRoot -Parent) 'mod\Data\vrv_bzcsat64.dds'
	Assert (Test-Path -LiteralPath $iconPath) 'The satellite icon file is missing.'
	$icon = [IO.File]::ReadAllBytes($iconPath)
	Assert ([Text.Encoding]::ASCII.GetString($icon, 0, 4) -eq 'DDS ' -and [BitConverter]::ToInt32($icon, 12) -eq 64 -and [BitConverter]::ToInt32($icon, 16) -eq 64) 'The satellite icon must be a 64 x 64 DDS.'
	Assert ($panel.Contains('Pos(10, 245);')) 'Custom row 8 matches native slot 8.'
	Assert ($panel.Contains('Pos(10, 262);')) 'Custom row 9 matches native slot 9.'
	Assert (-not [regex]::IsMatch($panel, '(?m)^\s*Activate\("\|?VrvCommand')) 'Independent roots start inactive until the mission validates selection and menu.'
	Assert ([regex]::Matches($panel, 'Style\([^)]*"NORENDERMENU"\)').Count -eq 21) 'Every root must hide during Escape/menu rendering.'
	$scoutBlock = [regex]::Match($panel, '(?s)CreateControl\("VrvCommand6Scout", "STATIC"\).*?OnEvent\("Press"\) \{ Cmd\("([^"]+)"\); \}').Groups[1].Value
	Assert ($panel.Contains('CreateControl("VrvCommand6Scout", "STATIC")') -and
		$panel.Contains('Text("Build Empty Scout 20");') -and
		$scoutBlock -eq 'script.vrv.tactical.key6') 'Constructor Scout row uses the script key6 adapter so a click builds.'
	$pickupBlock = [regex]::Match($panel, '(?s)CreateControl\("VrvCommand8Pickup", "STATIC"\).*?OnEvent\("Press"\) \{ Cmd\("([^"]+)"\); \}').Groups[1].Value
	Assert ($panel.Contains('Text("Pick Me Up");') -and $pickupBlock -eq 'script.vrv.tactical.key8') 'T-1081: constructor Pick Me Up row 8 uses the script key8 adapter so a click sends it.'
	$repairBlock = [regex]::Match($panel, '(?s)CreateControl\("VrvCommand7Repair", "STATIC"\).*?OnEvent\("Press"\) \{ Cmd\("([^"]+)"\); \}').Groups[1].Value
	Assert ($panel.Contains('Text("Repair");') -and $repairBlock -eq 'script.vrv.tactical.key7') 'T-1081: constructor Repair row 7 uses the script key7 adapter so a click sends it.'
	Assert ($panel.Contains('VrvCommand0Pod') -and $panel.Contains('VrvCommand0PodOn') -and ([regex]::Matches($panel, 'OnEvent\("Press"\)\s*\{\s*Cmd\("script\.vrv\.tactical\.autopod"\);\s*\}')).Count -eq 2) 'Slot 0 AutoPod fallback states must exist with their dedicated autopod click adapter.'
	Assert ($panel.Contains('VrvCommand0Off') -and $panel.Contains('VrvCommand0On')) 'Both producer AutoBuild toggle states must exist on slot 0.'
	Assert ($panel.Contains('VrvCommandFOff') -and $panel.Contains('VrvCommandFOn') -and $panel.Contains('Pos(10, 296);') -and $panel.Contains('Text("F");')) 'Both Hadean AutoBuild toggle states must exist on slot 11 (F).'
	Assert (([regex]::Matches($panel, 'OnEvent\("Press"\)\s*\{\s*Cmd\("script\.vrv\.tactical\.key0"\);\s*\}')).Count -eq 4) 'All AutoBuild buttons must use their own adapter without the native command hook.'
	Assert (-not [regex]::IsMatch($panel, 'OnEvent\("Button::Press"\)')) 'A control never handles Button::Press itself: the press is raised to its parent.'
	Assert (([regex]::Matches($panel, 'NotifyParent\("Button::Press", "Press"\);')).Count -eq 21) 'Every added row button raises its press to the row container.'
	foreach($role in @(@{Name='Turret';Text='Defend Pools'},@{Name='Medic';Text='Medics'},@{Name='Scavenger';Text='Find Pool'},@{Name='Apc';Text='Air Raid'})) {
		Assert ($panel.Contains('CreateControl("VrvCommand6'+$role.Name+'", "STATIC")') -and $panel.Contains('Text("'+$role.Text+'");')) 'Network role6 control is missing its dedicated caption.'
	}
	foreach($key in @(5,6,7,8,9)) {
		Assert ($panel.Contains('OnEvent("PressCommand'+$key+'") { Cmd("script.vrv.tactical.key'+$key+'"); }')) 'Native number keys must call the synchronous command adapter.'
		Assert ($panel.Contains('Cmd("script.vrv.tactical.key'+$key+'");')) 'Custom button and native key must use the same adapter.'
	}
	$withoutRows = [regex]::Replace($panel, '(?ms)\r?\n// VRV COMMAND ROOTS BEGIN\r?\n.*?^// VRV COMMAND ROOTS END\r?\n', '')
	$expectedPanel=$nativePanel
	foreach($key in @(4,5,6,7,8,9)) {$expectedPanel=$expectedPanel.Replace('control.command.item'+$key+'.trigger','script.vrv.tactical.key'+$key)}
	Assert ($withoutRows.Replace("`r`n", "`n") -eq $expectedPanel.Replace("`r`n", "`n")) 'Keep native panel bytes apart from the six routed key events.'

	# Its own output first in the search order: still one VRV block.
	& $generator -Source @($out, $game) -OutDir $out | Out-Null
	$again = [IO.File]::ReadAllText((Join-Path $out 'bzgame_keys.cfg'))
	Assert (([regex]::Matches($again, [regex]::Escape($bind))).Count -eq 1) 'A second run must not add the binding twice.'
	Assert ($again -eq $text) 'A second run must write the same file.'
	Assert ([IO.File]::ReadAllText((Join-Path $out 'bzgame_command.cfg')) -eq $panel) 'A second run must not duplicate or move custom command rows.'

	# The DLL reads the variable the binding sets.
	$src = Join-Path (Split-Path $PSScriptRoot -Parent) 'src'
	$orders = [IO.File]::ReadAllText((Join-Path $src 'shared\UnitOrders.cpp'))
	Assert ($orders.Contains('"options.instant.bool31"')) 'UnitOrders.cpp must read options.instant.bool31.'
	Assert ($orders.Contains('"options.instant.bool30"')) 'UnitOrders.cpp must read options.instant.bool30.'
	Assert ($orders.Contains('"options.instant.bool29"')) 'UnitOrders.cpp must read options.instant.bool29.'
	Assert ($orders.Contains('"options.instant.bool23"')) 'UnitOrders.cpp must read options.instant.bool23.'
	Assert ($orders.Contains('GetAsyncKeyState(')) 'UnitOrders.cpp must read Ctrl for a forced Go To Nav.'
	# A root loaded by IFace_ExecScaled is active but not drawn until an
	# Activate call; UpdateCommandPanel activates only a row that reads as
	# inactive. So the runtime UI deactivates every added row right after
	# loading it: AutoDeploy (row 4) was left out and never showed (T-438).
	$bootstrap = [IO.File]::ReadAllText((Join-Path $src 'shared\WorkshopBootstrap.cpp'))
	$ensure = [regex]::Match($bootstrap, '(?s)void EnsureWorkshopRuntimeUi\(\).*?IFace_Deactivate\(name\);').Value
	Assert ($ensure -ne '') 'EnsureWorkshopRuntimeUi deactivation list not found.'
	foreach ($root in @([regex]::Matches($panel, 'CreateControl\("(VrvCommand\w+)", "STATIC"\)') | ForEach-Object { $_.Groups[1].Value })) {
		Assert ($ensure.Contains('"' + $root + '"')) "Row $root must be deactivated after the runtime UI loads, or its first activation is skipped."
	}
	# The game clears the selection when it gives the order, so the forced
	# mark goes on the Go To order itself (its start or new destination).
	$fighter = [regex]::Match($orders, '(?s)void UnitOrders::UpdateFighter\(.*?\n\}').Value
	Assert ($fighter -ne '') 'UpdateFighter not found.'
	Assert (-not $fighter.Contains('IsSelected(')) 'Forced Go To must not depend on the selection.'
	Assert ($fighter.Contains('GetCurrentCommandWhere(')) 'Forced Go To must spot a new Go To by its destination.'
	# Secure Pools (8) captures both combat craft and turrets through the
	# shared API. Test-MpiRules executes both complete-selection paths; do
	# not require their backend calls to live in this local-input wrapper.
	Assert ($orders.Contains('options.instant.bool29')) 'UnitOrders.cpp must read options.instant.bool29 (Secure Pools).'
	Assert (-not $orders.Contains("GetAsyncKeyState('7')")) 'Key 7 must not be intercepted: it is the game''s / Scions''.'
	# AutoBuild: with no live scavenger the recycler builds one before the
	# usual scrap-cap build.
	$autoBuild = [regex]::Match($orders, '(?s)void UnitOrders::AutoBuildStep\(.*?\n\}').Value
	Assert ($autoBuild -ne '') 'AutoBuildStep not found.'
	$scavAt = $autoBuild.IndexOf('!HasLiveScavenger(team)')
	$capAt = $autoBuild.IndexOf('curScrap < maxScrap')
	Assert (($scavAt -ge 0) -and ($capAt -gt $scavAt)) 'AutoBuildStep must queue a scavenger with none alive before the scrap-cap check.'
	# Interface names outlive mission and DLL instances. Only the paused
	# Escape callback may register them, behind its persistent VarSys guard.
	# The production constructor is also executed twice by Test-Preferences.
	$sources = @(Get-ChildItem -LiteralPath $src -Recurse -File -Filter '*.cpp' | Where-Object { $_.Name -ne 'cintools.cpp' })
	Assert ($sources.Count -gt 10) 'Mission sources not found.'
	foreach ($file in $sources) {
		$code = [regex]::Replace([IO.File]::ReadAllText($file.FullName), '(?s)/\*.*?\*/|//[^\r\n]*', '')
		if($file.Name -eq 'UnitOrders.cpp') {
			foreach($guardName in @('script.vrv.escape.ready','script.vrv.escape.refreshready','script.vrv.escape.pages.ready','script.vrv.tactical.ready','script.vrv.tactical.keys.ready','script.vrv.jet.ready','script.vrv.pocket.ready')) {
			$guard=[regex]::Match($code,'if\(IFace_GetInteger\("'+[regex]::Escape($guardName)+'"\)\s*!=\s*1\)\s*\{')
			Assert $guard.Success 'Paused Escape command registration needs a persistent engine guard.'
			$begin=$guard.Index; $end=$begin+$guard.Length; $depth=1
			while($end -lt $code.Length -and $depth) { if($code[$end] -eq '{') { $depth++ }; if($code[$end] -eq '}') { $depth-- }; $end++ }
			Assert ($depth -eq 0) 'Escape registration guard must have a complete scope.'
			$guarded=$code.Substring($begin,$end-$begin)
			Assert ([regex]::IsMatch($guarded,'IFace_(?:Create|Set)Integer\("'+[regex]::Escape($guardName)+'",\s*1\);')) 'Registration guard must be stored in engine VarSys rather than DLL static state.'
			$code=$code.Remove($begin,$end-$begin)
			}
		}
		Assert (-not [regex]::IsMatch($code, '\bIFace_Create(Command|Integer|Float|String)\s*\(')) "$($file.Name) creates an interface name."
	}

	Write-Host "PASS: $script:checks checks; native numeric selection, tactical panel callbacks, independent root rows, native production preserved, AutoBuild scavenger."
} finally {
	Remove-Item -Recurse -Force $work -ErrorAction SilentlyContinue
}
