<#
.SYNOPSIS
Checks the hover aces block of the in-game Esc menu: New-EscapeMenu.ps1 adds
it to the game's escape screen exactly once (also when run on its own
output) and leaves a file without the expected events alone; the block
(vrv_escape_aces.cfg from New-InstantPages.ps1) binds the hover aces
variables and its presets match page 2's; the VRV Orders page
(vrv_escape_orders.cfg) is run, opened from the block, faded out with every
tab, and binds the variables UnitOrders.cpp reads, with its ranges; so does
the Heal All page (vrv_escape_heal.cfg, opened from VRV Orders), whose own
variables vrv_heal_vars.cfg makes with HealAll.cpp's defaults and ranges.
#>
[CmdletBinding()]
Param([string]$SourceRoot)

$ErrorActionPreference = 'Stop'
$repo=if($SourceRoot) { (Resolve-Path -LiteralPath $SourceRoot).Path } else { Split-Path $PSScriptRoot -Parent }
$work = Join-Path ([IO.Path]::GetTempPath()) "VRV-escape-$([guid]::NewGuid().ToString('N'))"
$game = Join-Path $work 'game'
$out = Join-Path $work 'out'
$pages = Join-Path $work 'Shell'
New-Item -ItemType Directory -Force $game | Out-Null
$script:checks = 0

function Assert([bool]$Condition, [string]$Message) {
	$script:checks++
	if (-not $Condition) { throw $Message }
}

function Count([string]$Text, [string]$Literal) { return ([regex]::Matches($Text, [regex]::Escape($Literal))).Count }

try {
	# The game's escape screen, cut down to what the script touches.
	$events = @('Control::ActivateSelf', 'Control::Activate', 'Control::DeactivateSelf', 'Play', 'Graphic', 'Sound', 'Load', 'Input', 'Quit')
	$stock = "// Escape`r`nExec(`"bzescape_play.cfg`");`r`nExec(`"bzescape_load.cfg`");`r`n`r`nCreateControl(`"EscapePanel`", `"WINDOW`")`r`n{`r`n" +
		(($events | ForEach-Object { "`tOnEvent(`"$_`")`r`n`t{`r`n`t`tCmd(`"x.$($_.Replace(':', ''))`");`r`n`t}`r`n" }) -join '') + "}`r`n"
	[IO.File]::WriteAllText((Join-Path $game 'bzescape.cfg'), $stock, [Text.Encoding]::ASCII)

	$written = & (Join-Path $repo 'tools/New-EscapeMenu.ps1') -Source @($game) -OutDir $out
	Assert ($null -ne $written) 'The escape screen must be written.'
	$text = [IO.File]::ReadAllText((Join-Path $out 'bzescape.cfg'))
	Assert ((Count $text 'Exec("vrv_escape_aces.cfg");') -eq 1) 'The block must be run once.'
	Assert ($text.IndexOf('Exec("vrv_escape_aces.cfg");') -gt $text.IndexOf('Exec("bzescape_load.cfg");')) 'The block runs after the game''s pages.'
	Assert ((Count $text 'Exec("vrv_escape_orders.cfg");') -eq 1) 'The VRV Orders page must be run once.'
	Assert ($text.IndexOf('Exec("vrv_escape_orders.cfg");') -gt $text.IndexOf('Exec("vrv_escape_aces.cfg");')) 'The page runs after the block.'
	Assert ((Count $text 'Exec("vrv_escape_heal.cfg");') -eq 1) 'The Heal All page must be run once.'
	Assert ($text.IndexOf('Exec("vrv_escape_heal.cfg");') -gt $text.IndexOf('Exec("vrv_escape_orders.cfg");')) 'The Heal All page runs after VRV Orders.'
	Assert ((Count $text 'Exec("vrv_escape_screen.cfg");') -eq 1) 'The VRV Screen page must be run once.'
	Assert ((Count $text 'Exec("vrv_escape_jet.cfg");') -eq 1) 'The VRV Alt Jet page must be run once.'
	Assert ((Count $text 'Exec("vrv_escape_keys.cfg");') -eq 1) 'The VRV Hotkeys page must be run once.'
	Assert ((Count $text 'Exec("vrv_escape_crosshair.cfg");') -eq 1) 'The VRV Crosshair page must be run once.'
	Assert ((Count $text 'Exec("vrv_escape_extras.cfg");') -eq 1) 'The VRV Extras page must be run once.'
	Assert ((Count $text 'Exec("vrv_escape_graphic.cfg");') -eq 1) 'The VRV LOD models switch must be run once.'
	Assert ($text.IndexOf('Exec("vrv_escape_graphic.cfg");') -gt $text.IndexOf('Exec("vrv_escape_extras.cfg");')) 'The LOD switch runs after the Extras page.'
	# Per event: the block's action, then the page's (none on ActivateSelf).
	$expect = @{ 'Control::ActivateSelf' = @('Activate', $null); 'Control::DeactivateSelf' = @('Deactivate', 'Deactivate')
		'Play' = @('FadeIn', 'FadeOut'); 'Graphic' = @('FadeOut', 'FadeOut'); 'Sound' = @('FadeOut', 'FadeOut')
		'Load' = @('FadeOut', 'FadeOut'); 'Input' = @('FadeOut', 'FadeOut') }
	foreach ($e in $expect.GetEnumerator()) {
		$pageAction = if ($e.Value[1]) { "\s*$($e.Value[1])\(`"\|VrvEscapeOrders`"\);\s*$($e.Value[1])\(`"\|VrvEscapeHeal`"\);\s*$($e.Value[1])\(`"\|VrvEscapeScreen`"\);\s*$($e.Value[1])\(`"\|VrvEscapeJet`"\);\s*$($e.Value[1])\(`"\|VrvEscapeKeys`"\);\s*$($e.Value[1])\(`"\|VrvEscapeCrosshair`"\);\s*$($e.Value[1])\(`"\|VrvEscapeExtras`"\);\s*$($e.Value[1])\(`"\|VrvEscapeHover`"\);" } else { '' }
		$callback=if($e.Key -eq 'Control::ActivateSelf') { '\s*Cmd\("script\.vrv\.escape\.enter"\);[^\r\n]*' } elseif($e.Key -eq 'Control::DeactivateSelf') { '\s*Cmd\("script\.vrv\.escape\.leave"\);[^\r\n]*' } else { '' }
		$navAction=if($e.Key -in @('Control::ActivateSelf','Control::DeactivateSelf')) {'Deactivate'} else {'FadeOut'}
		$m = [regex]::Match($text, "(?s)OnEvent\(`"$([regex]::Escape($e.Key))`"\)\s*\{\s*Cmd\([^;]*;\s*$($e.Value[0])\(`"\|VrvEscapeAces`"\);$pageAction$callback\s*$navAction\(`"\|VrvEscapeNetwork`"\);[^\r\n]*\s*\}")
		Assert $m.Success "Event $($e.Key) must run the game's commands, then $($e.Value[0]) the block and $($e.Value[1]) the pages last."
	}
	Assert ((Count $text '|VrvEscapeAces') -eq $expect.Count) 'No other event touches the block.'
	Assert ((Count $text '|VrvEscapeOrders') -eq ($expect.Count - 1)) 'No other event touches the page.'
	Assert ((Count $text '|VrvEscapeHeal') -eq ($expect.Count - 1)) 'No other event touches the Heal All page.'
	Assert ((Count $text '|VrvEscapeScreen') -eq ($expect.Count - 1)) 'No other event touches the VRV Screen page.'
	Assert ((Count $text '|VrvEscapeKeys') -eq ($expect.Count - 1)) 'No other event touches the VRV Hotkeys page.'
	Assert ((Count $text '|VrvEscapeCrosshair') -eq ($expect.Count - 1)) 'No other event touches the VRV Crosshair page.'
	Assert ((Count $text '|VrvEscapeExtras') -eq ($expect.Count - 1)) 'No other event touches the VRV Extras page.'
	Assert ((Count $text '|VrvEscapeGraphic') -eq 0) 'The LOD models switch is shown by the UI timer, not by these events.'
	foreach ($e in $events) { Assert ($text.Contains("Cmd(`"x.$($e.Replace(':', ''))`");")) "The game's $e commands must stay." }

	# Its own output first in the search order: the same file again.
	& (Join-Path $repo 'tools/New-EscapeMenu.ps1') -Source @($out, $game) -OutDir $out | Out-Null
	Assert ([IO.File]::ReadAllText((Join-Path $out 'bzescape.cfg')) -eq $text) 'A second run must write the same file.'

	# An escape screen without the Play event is left alone.
	$other = Join-Path $work 'other'
	New-Item -ItemType Directory -Force $other | Out-Null
	[IO.File]::WriteAllText((Join-Path $other 'bzescape.cfg'), $stock.Replace('OnEvent("Play")', 'OnEvent("Game")'), [Text.Encoding]::ASCII)
	$none = Join-Path $work 'none'
	$result = & (Join-Path $repo 'tools/New-EscapeMenu.ps1') -Source @($other) -OutDir $none -WarningAction SilentlyContinue
	Assert ($null -eq $result -and -not (Test-Path (Join-Path $none 'bzescape.cfg'))) 'An unknown escape screen must stay the game''s.'

	# The block itself.
	& (Join-Path $repo 'tools/New-InstantPages.ps1') -OutDir $pages | Out-Null
	$block = [IO.File]::ReadAllText((Join-Path $work 'Escape\vrv_escape_aces.cfg'))
	$page = [IO.File]::ReadAllText((Join-Path $pages 'bzshell_instant_xo_VRV.cfg'))
	Assert ($block.Contains('CreateControl("VrvEscapeAces", "WINDOW")')) 'The block window must be VrvEscapeAces.'
	Assert ($block.IndexOf('Exec("vrv_heal_vars.cfg");') -ge 0 -and $block.IndexOf('Exec("vrv_heal_vars.cfg");') -lt $block.IndexOf('CreateControl("VrvEscapeAces"')) 'Landing variables exist before the first page binds its radio controls.'
	Assert ($block.Contains('Size(760, 345);')) 'The block window must cover the Play page.'
	foreach ($b in @(@{ Name = 'HoverOff'; Var = 'bool4'; Value = 0 }, @{ Name = 'HoverOn'; Var = 'bool4'; Value = 1 },
			@{ Name = 'AllyOff'; Var = 'bool12'; Value = 0 }, @{ Name = 'AllyOn'; Var = 'bool12'; Value = 1 })) {
		$m = [regex]::Match($block, "(?s)CreateControl\(`"$($b.Name)`".*?UseVar\(`"options\.instant\.([a-z]+\d+)`"\);\s*Value\((\d+)\);")
		Assert ($m.Success -and $m.Groups[1].Value -eq $b.Var -and [int]$m.Groups[2].Value -eq $b.Value) "Esc menu: $($b.Name) must set $($b.Var) to $($b.Value)."
	}
	foreach ($s in @(@{ Name = 'HoverChanceSlider'; Var = 'bool5' }, @{ Name = 'AllyChanceSlider'; Var = 'bool13' })) {
		$m = [regex]::Match($block, "(?s)CreateControl\(`"$($s.Name)`", `"SLIDER`"\).*?UseVar\(`"options\.instant\.([a-z]+\d+)`"\)")
		Assert ($m.Success -and $m.Groups[1].Value -eq $s.Var) "Esc menu: $($s.Name) must bind $($s.Var)."
	}
	foreach ($v in 4..19) {
		$range = [regex]::Match($page, "SetIntegerRange\(`"options\.instant\.bool$v`", -?\d+, -?\d+\);").Value
		Assert ($range -and $block.Contains($range)) "Esc menu: bool$v must have page 2's range."
	}
	foreach ($preset in @('Light', 'Medium', 'Flying', 'Vets')) {
		$a = [regex]::Match($block, "(?s)OnEvent\(`"SetPreset$preset`"\)\s*\{(.*?)\}").Groups[1].Value
		$b = [regex]::Match($page, "(?s)OnEvent\(`"SetPreset$preset`"\)\s*\{(.*?)\}").Groups[1].Value
		foreach($slot in 4..19) {
			$pattern='Cmd\("options\.instant\.bool'+$slot+' (-?\d+)"\)'
			$quick=[regex]::Match($a,$pattern); $setup=[regex]::Match($b,$pattern)
			$expected=[int]$setup.Groups[1].Value
			Assert ($quick.Success -and $setup.Success -and [int]$quick.Groups[1].Value -eq $expected) "Esc $preset slot${slot}: live motion settings must match the moderate setup preset."
		}
		$expectedBob=@{Light=1;Medium=2;Flying=2;Vets=3}[$preset]
		$expectedLift=@{Light=4;Medium=5;Flying=6;Vets=8}[$preset]
		Assert ($b.Contains('Cmd("options.instant.bool7 '+$expectedBob+'");') -and $b.Contains('Cmd("options.instant.bool11 '+$expectedLift+'");')) 'Setup preset Bob/Lift use the requested moderate values.'
	}
	# The Play page's left column starts at x 50 and its right one at 390
	# (bzescape_play.cfg); its last left row ends near y 225.
	$aces = [regex]::Match($block, '(?s)CreateControl\("Aces", "WINDOW"\)\s*\{\s*Position\((\d+), (\d+)\);\s*Size\((\d+), (\d+)\);')
	Assert ($aces.Success -and [int]$aces.Groups[1].Value -eq 50 -and [int]$aces.Groups[2].Value -ge 228) 'Esc menu: the block starts under the left column.'
	$inner = [int]$aces.Groups[3].Value
	Assert ([int]$aces.Groups[1].Value + $inner -le 385) 'Esc menu: the block must stay left of the right column.'
	Assert ([int]$aces.Groups[2].Value + [int]$aces.Groups[4].Value -le 345) 'Esc menu: the block must end inside the Play page.'
	$navAt=$block.IndexOf('CreateControl("Navigation", "WINDOW")')
	Assert ($navAt -gt $aces.Index) 'Lower-right navigation must be separate from the hover settings column.'
	foreach ($m in [regex]::Matches($block.Substring($aces.Index + $aces.Length, $navAt-$aces.Index-$aces.Length), 'Position\((\d+), (\d+)\);\s*Size\((\d+), (\d+)\);')) {
		Assert ([int]$m.Groups[1].Value + [int]$m.Groups[3].Value -le $inner) 'Esc menu: a row is wider than the block.'
		Assert ([int]$m.Groups[2].Value + [int]$m.Groups[4].Value -le [int]$aces.Groups[4].Value) 'Esc menu: a row is below the block.'
	}
	$nav=$block.Substring($navAt)
	$ordersPage=[IO.File]::ReadAllText((Join-Path $work 'Escape/vrv_escape_orders.cfg'))
	$varsPage=[IO.File]::ReadAllText((Join-Path $work 'Escape/vrv_heal_vars.cfg'))
	Assert ($varsPage.Contains('CreateInteger("vrv.orders.autobasenav", 1);')) 'AutoBaseNav variable exists and defaults On.'
	foreach($toggle in @(@{Name='BaseNavOff';Value=0},@{Name='BaseNavOn';Value=1})) {
		$buttonBody=[regex]::Match($ordersPage,'(?s)CreateControl\("'+$toggle.Name+'", "BUTTON"\).*?UseVar\("vrv.orders.autobasenav"\);\s*Value\((\d+)\);')
		Assert ($buttonBody.Success -and [int]$buttonBody.Groups[1].Value -eq $toggle.Value) 'Base nav buttons bind their explicit On/Off values.'
	}
	# Every VRV button on the Play page sits on the stock grid: stock buttons
	# are Size(65, 4) with BorderSize(4), columns start at x 55 (left) and 395
	# (right) every 80 units, and button lines are 16 below a row title on the
	# 30-unit row rhythm (left 246/276/306/336, right 306/336 here).
	$window = { param([string]$Name) [regex]::Match($block, '(?s)CreateControl\("' + $Name + '", "WINDOW"\)\s*\{\s*Position\((\d+), (\d+)\);') }
	$origins = @{}
	foreach ($name in @('Aces', 'Navigation', 'Landing', 'Experimental')) {
		$w = & $window $name
		Assert $w.Success "Esc menu: window $name is missing."
		$origins[$name] = @([int]$w.Groups[1].Value, [int]$w.Groups[2].Value, $w.Index)
	}
	$order = @('Aces', 'Navigation', 'Landing', 'Experimental') | Sort-Object { $origins[$_][2] }
	for ($k = 0; $k -lt $order.Count; $k++) {
		$name = $order[$k]; $from = $origins[$name][2]
		$end = $block.IndexOf('CreateControl("VrvEscapeNetwork"')
		if ($end -lt 0) { $end = $block.Length }
		$to = if ($k + 1 -lt $order.Count) { $origins[$order[$k + 1]][2] } else { $end }
		foreach ($m in [regex]::Matches($block.Substring($from, $to - $from), '(?s)CreateControl\("(\w+)", "BUTTON"\)\s*\{[^{}]*?Position\((\d+), (\d+)\); ?\s*Size\((\d+), (\d+)\);\s*BorderSize\((\d+)\)')) {
			$x = $origins[$name][0] + [int]$m.Groups[2].Value; $y = $origins[$name][1] + [int]$m.Groups[3].Value
			$label = "$name/$($m.Groups[1].Value) at ($x, $y)"
			Assert ([int]$m.Groups[4].Value -eq 65 -and [int]$m.Groups[5].Value -eq 4 -and [int]$m.Groups[6].Value -eq 4) "Esc menu: $label is not a stock-size button."
			Assert ((($x - 55) % 80 -eq 0 -and $x -le 295) -or (($x - 395) % 80 -eq 0 -and $x -ge 395 -and $x -le 635)) "Esc menu: $label is off the column grid."
			Assert (($y - 246) % 30 -eq 0 -and $y -ge 246 -and $y -le 336) "Esc menu: $label is off the row lines."
		}
	}
	# T-1018 (SRC-891): Experimental (IA Only) Ragdoll and Tactical Radar toggles exist, default Off,
	# and appear on both Esc -> Play (VrvEscapeAces) and Main Menu -> Options -> Play (VrvShellPlay).
	Assert ($varsPage.Contains('CreateInteger("vrv.exp.ragdoll", 0);') -and $varsPage.Contains('CreateInteger("vrv.exp.radar", 0);')) 'Experimental switches exist and default Off.'
	Assert ($varsPage.Contains('CreateInteger("vrv.exp.markbatch", 0);') -and $varsPage.Contains('SetIntegerRange("vrv.exp.markbatch", 0, 1);')) 'Experimental batched dirty-bounds switch exists and defaults Off.'
	# Pixel-sharp HUD & Menu vs bilinear switch on Esc > Graphic (VrvEscapeGraphic) and Main Menu > Options > Graphic (VrvShellGraphic).
	Assert ($varsPage.Contains('CreateInteger("vrv.graphics.hudsharp", 1);') -and $varsPage.Contains('SetIntegerRange("vrv.graphics.hudsharp", 0, 1);')) 'HUD/MapRadar/Menu pixel-sharp variable exists and defaults On.'
	$graphicPage = [IO.File]::ReadAllText((Join-Path $work 'Escape/vrv_escape_graphic.cfg'))
	Assert ($graphicPage.Contains('CreateControl("VrvEscapeGraphic", "WINDOW")') -and
		(-not $graphicPage.Contains('VrvEscapeGraphic2')) -and
		$graphicPage.Contains('UseVar("vrv.graphics.hudsharp"); Value(0);') -and
		$graphicPage.Contains('UseVar("vrv.graphics.hudsharp"); Value(1);')) 'Esc > Graphic carries the pixel-sharp HUD & Menu Off/On switch directly.'
	$expBlock = $block.Substring($origins['Experimental'][2], $block.IndexOf('CreateControl("VrvEscapeNetwork"') - $origins['Experimental'][2])
	Assert ($expBlock.Contains('UseVar("vrv.exp.ragdoll"); Value(0);') -and $expBlock.Contains('UseVar("vrv.exp.ragdoll"); Value(1);')) 'Esc -> Play carries Experimental Ragdoll Off/On.'
	Assert ($expBlock.Contains('UseVar("vrv.exp.radar"); Value(0);') -and $expBlock.Contains('UseVar("vrv.exp.radar"); Value(1);')) 'Esc -> Play carries Experimental Tactical Radar Off/On.'
	Assert ($expBlock.Contains('Cmd("script.vrv.escape.openroll");') -and $expBlock.Contains('Cmd("script.vrv.escape.opentactical");')) 'Esc -> Play opens Air Roll and Tactical Radar directly.'
	$shellOpts = [IO.File]::ReadAllText((Join-Path $work 'Shell/vrv_shell_options.cfg'))
	Assert ($shellOpts.Contains('UseVar("vrv.exp.ragdoll"); Value(0);') -and $shellOpts.Contains('UseVar("vrv.exp.ragdoll"); Value(1);') -and
		$shellOpts.Contains('UseVar("vrv.exp.radar"); Value(0);') -and $shellOpts.Contains('UseVar("vrv.exp.radar"); Value(1);')) 'Main Menu -> Options -> Play carries Experimental Ragdoll and Tactical Radar Off/On.'
	Assert ($shellOpts -match 'OnEvent\("OpenRoll"\)[^\r\n]*iface\.activate \|VrvShellKeys\.Keys\.Page2' -and
		$shellOpts -match 'OnEvent\("OpenTactical"\)[^\r\n]*FadeIn\("\|VrvShellPrefs16"\)') 'Main Menu -> Options -> Play opens Air Roll and Tactical Radar directly.'
	# T-1057: the main menu's Play tab carries its own Air Roll door inside the
	# VRV settings block, beside Hotkeys, not only behind the Hotkeys page.
	Assert ($shellOpts.Contains('CreateControl("OpenRoll", "BUTTON")') -and $shellOpts.Contains('Position(85, 106); Size(65, 4);') -and
		[regex]::IsMatch($shellOpts, 'OnEvent\("OpenRoll"\)[^
]*FadeIn\("\|VrvShellKeys"\)')) 'Main Menu -> Options -> Play carries Air Roll in the VRV settings block.'
	# T-1019 (SRC-892) & T-1020 (SRC-893): Instant Action carries Random Map button and clears ShellMain on entry.
	$instantCfg = [IO.File]::ReadAllText((Join-Path $work 'Shell/bzshell_instant.cfg'))
	Assert ($instantCfg.Contains('CreateControl("RandomMap", "BUTTON")') -and $instantCfg.Contains('Text("Random Map");')) 'Instant Action screen carries Random Map button.'
	Assert ($instantCfg.Contains('Deactivate("|ShellMain");') -and $instantCfg.Contains('Deactivate("|InstantDeBrief");')) 'Instant Action deactivates ShellMain and InstantDeBrief on entry.'
	Assert ($origins['Navigation'][0] + 5 -eq 555 -and $origins['Navigation'][1] + 6 -eq 306) 'Orders and Heal buttons share the Mouse Acceleration line after its On button.'
	# The MPI chat page's Betty switch. The native page (bznopause_game.cfg)
	# ends its chat list at y 141 and starts the player-table headers at y 160;
	# the row belongs in that gap and must never cover the chat.
	$betty = [regex]::Match($block, '(?s)CreateControl\("Betty", "WINDOW"\)\s*\{\s*(?://[^\r\n]*\r?\n\s*)*Position\((\d+), (\d+)\);\s*Size\((\d+), (\d+)\);')
	Assert $betty.Success 'The MPI chat page must carry the Betty text switch.'
	$bettyX = [int]$betty.Groups[1].Value
	$bettyY = [int]$betty.Groups[2].Value
	Assert ($bettyX -ge 10 -and $bettyX + [int]$betty.Groups[3].Value -le 750) 'Betty: the row must stay inside the page.'
	$bettyBlock = $block.Substring($betty.Index, $block.IndexOf('CreateControl("VrvEscapeHover"') - $betty.Index)
	foreach ($m in [regex]::Matches($bettyBlock, '(?s)CreateControl\("(\w+)", "(?:STATIC|BUTTON)"\)\s*\{([^{}]*)\}')) {
		$name = $m.Groups[1].Value
		$pos = [regex]::Match($m.Groups[2].Value, 'Position\((\d+), (\d+)\)')
		$size = [regex]::Match($m.Groups[2].Value, 'Size\((\d+), (\d+)\)')
		$border = [regex]::Match($m.Groups[2].Value, 'BorderSize\((\d+)\)')
		$bevel = if ($border.Success) { [int]$border.Groups[1].Value } else { 0 }
		$top = $bettyY + [int]$pos.Groups[2].Value - $bevel
		$bottom = $bettyY + [int]$pos.Groups[2].Value + [int]$size.Groups[2].Value + $bevel
		Assert ($top -ge 141 -and $bottom -le 160) "Betty: $name must sit between the chat list (ends y 141) and the player-table headers (start y 160)."
	}
	Assert ([regex]::IsMatch($bettyBlock, 'UseVar\("vrv\.betty\.mpi"\);\s*Value\(0\);') -and
		[regex]::IsMatch($bettyBlock, 'UseVar\("vrv\.betty\.mpi"\);\s*Value\(1\);')) 'Betty: Off and On bind the MPI switch.'
	foreach($landing in @(@{Name='Play'; Value=0},@{Name='Orders'; Value=1},@{Name='Heal'; Value=2})) {
		$match=[regex]::Match($nav,'(?s)CreateControl\("Land'+$landing.Name+'".*?UseVar\("vrv\.escape\.landing"\); Value\((\d)\);')
		Assert ($match.Success -and [int]$match.Groups[1].Value -eq $landing.Value) "Exclusive landing radio missing: $($landing.Name)"
	}
	Assert ($nav.Contains('Cmd("script.vrv.escape.openheal");') -and $nav.Contains('Cmd("script.vrv.escape.openorders");')) 'Both lower-right buttons enter the exclusive page transition.'
	Assert ($block.Contains('Text("Advanced >>");') -and $block.Contains('Cmd("script.vrv.escape.openaces");')) 'Play Advanced opens the full Aces settings page.'
	# The VRV Orders page: opened from the block, back to the Play page, the
	# variables UnitOrders.cpp reads, with its ranges.
	$orders = [IO.File]::ReadAllText((Join-Path $work 'Escape\vrv_escape_orders.cfg'))
	$code = [IO.File]::ReadAllText((Join-Path (Split-Path $PSScriptRoot -Parent) 'src\shared\UnitOrders.cpp'))
	Assert ($orders.Contains('CreateControl("VrvEscapeOrders", "WINDOW")')) 'The page window must be VrvEscapeOrders.'
	Assert ($orders.Contains('Size(760, 373);')) 'The Orders page must reserve the two Nav setting rows.'
	foreach($nav in @(@{Name='Turrets';Var='secureturretnav'},@{Name='Units';Var='secureunitnav'})) {
		foreach($choice in @(@{Name='Off';Value=0},@{Name='Far';Value=1},@{Name='Near';Value=2})) {
			$pattern='(?s)CreateControl\("SecureNav'+$nav.Name+$choice.Name+'", "BUTTON"\)\s*\{[^{}]*UseVar\("vrv\.orders\.'+$nav.Var+'mode"\);\s*Value\('+$choice.Value+'\);'
			Assert ([regex]::IsMatch($orders,$pattern)) "Nav setting missing: $($nav.Name)/$($choice.Name)"
		}
		Assert (-not $orders.Contains('CreateControl("SecureNav'+$nav.Name+'On"')) 'Nav uses one exclusive Off / Far first / Near first row.'
	}
	$newPositions=@('NewOff','NewDefend','NewHunt','NewSecure') | ForEach-Object {
		[int][regex]::Match($orders,'(?s)CreateControl\("'+$_+'", "BUTTON"\)\s*\{[^{}]*Position\((\d+),').Groups[1].Value
	}
	Assert (($newPositions -join ',') -eq '5,85,165,245') 'New combat orders read Off / Defend / Hunt / Secure Pools without changing saved values.'
	$open = [regex]::Match($block, '(?s)OnEvent\("OpenOrders"\)\s*\{(.*?)\}').Groups[1].Value
	Assert ($block.Contains('NotifyParent("Button::Press", "OpenOrders");') -and $open.Contains('Cmd("script.vrv.escape.openorders");') -and
		$open -notmatch 'FadeIn|FadeOut') 'Orders button must use the exclusive controller, without queued fades.'
	$back = [regex]::Match($orders, '(?s)OnEvent\("BackToPlay"\)\s*\{(.*?)\}').Groups[1].Value
	Assert ($back.Contains('Cmd("script.vrv.escape.opengame");') -and $back -notmatch 'FadeIn|FadeOut') 'Back uses the controller to restore the native page and Aces block.'
	foreach ($b in @(@{ Name = 'ScavOff'; Var = 'bool20'; Value = 1 }, @{ Name = 'ScavOn'; Var = 'bool20'; Value = 0 },
			@{ Name = 'NewDefend'; Var = 'bool24'; Value = 0 }, @{ Name = 'NewHunt'; Var = 'bool24'; Value = 1 },
			@{ Name = 'NewOff'; Var = 'bool24'; Value = 2 }, @{ Name = 'NewSecure'; Var = 'bool24'; Value = 3 }, @{ Name = 'StackOff'; Var = 'bool25'; Value = 1 },
			@{ Name = 'StackOn'; Var = 'bool25'; Value = 0 }, @{ Name = 'TalkOff'; Var = 'bool27'; Value = 0 },
			@{ Name = 'TalkOn'; Var = 'bool27'; Value = 1 })) {
		$m = [regex]::Match($orders, "(?s)CreateControl\(`"$($b.Name)`".*?UseVar\(`"options\.instant\.([a-z]+\d+)`"\);\s*Value\((\d+)\);")
		Assert ($m.Success -and $m.Groups[1].Value -eq $b.Var -and [int]$m.Groups[2].Value -eq $b.Value) "VRV Orders: $($b.Name) must set $($b.Var) to $($b.Value)."
	}
	foreach ($s in @(@{ Name = 'RepairSlider'; Var = 'vrv.orders.repairpercent' }, @{ Name = 'PodSlider'; Var = 'vrv.orders.podseconds' })) {
		$m = [regex]::Match($orders, "(?s)CreateControl\(`"$($s.Name)`", `"SLIDER`"\).*?UseVar\(`"([^`"]+)`"\)")
		Assert ($m.Success -and $m.Groups[1].Value -eq $s.Var) "VRV Orders: $($s.Name) must bind $($s.Var)."
	}
	$m = [regex]::Match($orders, "(?s)CreateControl\(`"SecureTurretsSlider`", `"SLIDER`"\).*?UseVar\(`"vrv\.orders\.turretsecureshare`"\)")
	Assert $m.Success "VRV Orders: SecureTurretsSlider must bind vrv.orders.turretsecureshare."
	Assert ([regex]::IsMatch($orders,'(?s)CreateControl\("DefendTurretsSlider", "SLIDER"\).*?UseVar\("vrv\.orders\.turretdefendshare"\)')) 'Defend Pools exposes its independent turret share slider.'
	$depth=[regex]::Match($orders,'(?s)CreateControl\("DefendDepthSlider", "SLIDER"\).*?UseVar\("vrv\.orders\.defenddeepness"\)')
	Assert $depth.Success 'Turret Defend Deepness must expose its own slider.'
	Assert ($orders.Contains('Text("Next turret Defend Deepness: %d%%");')) 'The next-order Deepness must be visible beside its slider.'
	$depthVars=[IO.File]::ReadAllText((Join-Path $work 'Escape/vrv_heal_vars.cfg'))
	Assert ($orders.Contains('CreateInteger("options.instant.bool24", 3);') -and
		$depthVars.Contains('CreateInteger("options.instant.bool24", 3);') -and
		$orders.Contains('SetIntegerRange("options.instant.bool24", 0, 3);')) 'New combat units default to Secure Pools and retain all four choices.'
	Assert ($depthVars.Contains('SetIntegerRange("vrv.orders.defenddeepness", 10, 100);')) 'Deepness uses the requested10 to100 percent limits.'
	$apcPage=[IO.File]::ReadAllText((Join-Path $work 'Escape/vrv_escape_heal.cfg'))
	Assert ([regex]::IsMatch($apcPage,'(?s)CreateControl\("ApcWaitSlider", "SLIDER"\).*?UseVar\("vrv\.orders\.apcwait"\)')) 'The APC ground wait has its own slider.'
	Assert ([regex]::IsMatch($apcPage,'(?s)CreateControl\("ApcWaitTitle", "STATIC"\).*?%d s.*?UseVar\("vrv\.orders\.apcwait"\)')) 'The APC ground wait shows its seconds.'
	Assert ($depthVars.Contains('CreateInteger("vrv.orders.apcwait", 30);') -and $depthVars.Contains('SetIntegerRange("vrv.orders.apcwait", 10, 120);')) 'The APC ground wait is 30 s by default, 10 to 120 s.'
	Assert ([regex]::IsMatch($orders,'(?s)CreateControl\("BuildNote", "STATIC"\).*?%d s.*?UseVar\("vrv\.orders\.builddelay"\)')) 'The AutoBuild cap wait shows its seconds beside the capped rows.'
	Assert ([regex]::IsMatch($orders,'(?s)CreateControl\("BuildDelaySlider", "SLIDER"\).*?UseVar\("vrv\.orders\.builddelay"\)')) 'The AutoBuild cap wait has its own slider.'
	Assert ($depthVars.Contains('CreateInteger("vrv.orders.builddelay", 0);') -and $depthVars.Contains('SetIntegerRange("vrv.orders.builddelay", 0, 60);')) 'The AutoBuild cap wait is 0 by default, 0 to 60 s.'
	# New turrets: Defend, Defend Pools or Secure Pools (the default), on the
	# line of the new-units note, inside the right column and the page.
	foreach ($job in @(@{Name='NewTurretsDefend'; Value=0; Text='Defend'}, @{Name='NewTurretsPools'; Value=1; Text='Defend Pools'},
			@{Name='NewTurretsSecure'; Value=2; Text='Secure Pools'})) {
		$m=[regex]::Match($orders,'(?s)CreateControl\("'+$job.Name+'", "BUTTON"\)\s*\{\s*ColorGroup\("LISTBOX"\);\s*Position\((\d+), (\d+)\);\s*Size\((\d+), 4\);.*?Text\("([^"]+)"\);.*?UseVar\("vrv\.orders\.newturrets"\);\s*Value\((\d)\);')
		Assert ($m.Success -and [int]$m.Groups[5].Value -eq $job.Value -and $m.Groups[4].Value -eq $job.Text) "New turrets button missing or bound incorrectly: $($job.Name)"
		Assert ([int]$m.Groups[1].Value -ge 350 -and [int]$m.Groups[1].Value + [int]$m.Groups[3].Value + 4 -le 660 -and [int]$m.Groups[2].Value -eq 115) "New turrets: $($job.Name) must sit in the right column on the note's line."
	}
	Assert ($orders.Contains('CreateControl("NewTurretsLabel", "STATIC") { Position(285, 113); Size(65, 8);') -and $orders.Contains('Text("New turrets:");')) 'New turrets carries its label just left of the right column.'
	Assert ($orders.Contains('CreateInteger("vrv.orders.newturrets", 2);') -and $orders.Contains('SetIntegerRange("vrv.orders.newturrets", 0, 2);') -and
		$depthVars.Contains('CreateInteger("vrv.orders.newturrets", 2);')) 'New turrets is 0..2, Secure Pools by default, made with the other order variables.'
	Assert ([regex]::IsMatch($orders,'CreateControl\("NewNote", "STATIC"\) \{ Position\(0, 113\); Size\(280, 8\);') -and -not $orders.Contains('turrets Defend Pools; Off')) 'The new-units note ends before the turret label and no longer claims turrets always start Defend Pools.'
	Assert ($code.Contains('"vrv.orders.newturrets"') -and $code.Contains('m_Defense.StartBaseTurret(h, vrv::orders::TeamValue(team,17,m_DefendDeepness))')) 'UnitOrders reads the new-turret job and starts Defend with the next Deepness of that unit own team.'
	foreach ($mode in @(@{Name='SecureSide'; Value=0}, @{Name='SecureMid'; Value=1}, @{Name='SecureAggressive'; Value=2})) {
		$pattern='(?s)CreateControl\("'+$mode.Name+'".*?UseVar\("vrv\.orders\.securemode"\);\s*Value\('+$mode.Value+'\);'
		Assert ([regex]::IsMatch($orders,$pattern)) "Secure Pools mode button missing or bound incorrectly: $($mode.Name)"
	}
	foreach ($mode in @(@{Name='HuntChaos'; Value=0}, @{Name='HuntGroup'; Value=1}, @{Name='HuntAdaptive'; Value=2}, @{Name='HuntDestroy'; Value=3})) {
		$pattern='(?s)CreateControl\("'+$mode.Name+'".*?UseVar\("vrv\.orders\.huntmode"\);\s*Value\('+$mode.Value+'\);'
		Assert ([regex]::IsMatch($orders,$pattern)) "Hunt mode button missing or bound incorrectly: $($mode.Name)"
	}
	# Both pages follow the Play page grid: every choice and navigation button
	# is a stock Size(65, 4) button in a column of the left (x 5, 85, 165) or
	# right (x 355, 435, 515) half, and every row heading is left-justified.
	# The AutoBuild table (Build*) is a grid of its own.
	$healPage = [IO.File]::ReadAllText((Join-Path $work 'Escape/vrv_escape_heal.cfg'))
	foreach ($page in @(@{ Name = 'VRV Orders'; Text = $orders }, @{ Name = 'Heal All'; Text = $healPage })) {
		foreach ($m in [regex]::Matches($page.Text, '(?s)CreateControl\("(\w+)", "BUTTON"\)\s*\{[^{}]*?Position\((\d+), (\d+)\);\s*Size\((\d+), (\d+)\);')) {
			$name = $m.Groups[1].Value
			if ($name -like 'Build*' -or $name -in @('NewSecure', 'NewTurretsDefend', 'NewTurretsPools', 'NewTurretsSecure')) { continue }
			Assert ([int]$m.Groups[4].Value -eq 65 -and [int]$m.Groups[5].Value -eq 4) "$($page.Name): $name is not a stock-size button."
			Assert (@(5, 85, 165, 245, 355, 435, 515, 595) -contains [int]$m.Groups[2].Value) "$($page.Name): $name at x $($m.Groups[2].Value) is off the column grid."
		}
		foreach ($m in [regex]::Matches($page.Text, '(?s)CreateControl\("(\w+Title)", "STATIC"\)\s*\{([^{}]*)\}')) {
			Assert ($m.Groups[2].Value.Contains('JustifyText("LEFT")')) "$($page.Name): heading $($m.Groups[1].Value) is not left-justified."
		}
	}
	$buildOff = [regex]::Match($orders, '(?s)CreateControl\("BuildOff", "BUTTON"\)\s*\{[^{}]*?Position\((\d+), (\d+)\);')
	$buildFirst = [regex]::Match($orders, '(?s)CreateControl\("BuildFactoryFirst", "BUTTON"\)\s*\{[^{}]*?Position\((\d+), (\d+)\);')
	Assert ([int]$buildOff.Groups[1].Value -lt [int]$buildFirst.Groups[1].Value -and [int]$buildOff.Groups[2].Value -eq [int]$buildFirst.Groups[2].Value) 'AutoBuild Off / Recycler / Factory share one explicit producer-priority row.'
	foreach ($hint in @(
		@{Name='HuntTitle'; X=350; Y=256; Text='Hunt (6): tactics for new Hunt orders'},
		@{Name='HuntChaosNote'; X=349; Y=286; Text='Circle / cut'},
		@{Name='HuntGroupNote'; X=429; Y=286; Text='Formation'},
		@{Name='HuntAdaptiveNote'; X=509; Y=286; Text='Flank + heavy'},
		@{Name='HuntDestroyNote'; X=589; Y=286; Text='Rush base'}
	)) {
		$hintBlock=[regex]::Match($orders,'(?s)CreateControl\("'+$hint.Name+'", "STATIC"\)\s*\{([^}]+)\}').Groups[1].Value
		Assert ($hintBlock.Contains('Text("'+$hint.Text+'");')) "Hunt heading or mode explanation missing: $($hint.Name)"
		$rect=[regex]::Match($hintBlock,'Position\((\d+), (\d+)\);\s*Size\((\d+), (\d+)\);')
		Assert ($rect.Success -and [int]$rect.Groups[1].Value -eq $hint.X -and [int]$rect.Groups[2].Value -eq $hint.Y -and
			[int]$rect.Groups[1].Value+[int]$rect.Groups[3].Value -le 660 -and
			[int]$rect.Groups[2].Value+[int]$rect.Groups[4].Value -le 300) "Hunt explanation must fit beside navigation and above/below its buttons: $($hint.Name)"
	}
	foreach ($v in @('bool20', 'bool23', 'bool24', 'bool25', 'bool26', 'bool27', 'bool28')) {
		Assert ($code.Contains("`"options.instant.$v`"")) "UnitOrders.cpp must read options.instant.$v."
	}
	# AutoBuild's item names: the strings the DLL fills, shown as they are.
	foreach($choice in @(
		@{Name='BuildOff';Var='vrv.orders.buildpriority';Value=0},
		@{Name='BuildRecyclerFirst';Var='vrv.orders.buildpriority';Value=1},
		@{Name='BuildFactoryFirst';Var='vrv.orders.buildpriority';Value=2})) {
		$m=[regex]::Match($orders,'(?s)CreateControl\("'+$choice.Name+'".*?UseVar\("'+[regex]::Escape($choice.Var)+'"\);\s*Value\((\d+)\);')
		Assert ($m.Success -and [int]$m.Groups[1].Value -eq $choice.Value) "AutoBuild priority choice missing: $($choice.Name)"
	}
	foreach ($kind in @('Recycler', 'Factory')) {
		$list = [regex]::Match($code, "k$($kind.ToUpper())_NAME_STRINGS\[9\] = \{ ([0-9, ]+) \};")
		Assert $list.Success "UnitOrders.cpp: k$($kind.ToUpper())_NAME_STRINGS not found."
		$strings = @($list.Groups[1].Value -split ',\s*' | ForEach-Object { [int]$_ })
		Assert ($strings.Count -eq 9) "UnitOrders.cpp: k$($kind.ToUpper())_NAME_STRINGS must list 9 strings."
		$maxSlot = if ($kind -eq 'Factory') { 10 } else { 9 }
		for ($n = 1; $n -le $maxSlot; $n++) {
			$choice=[regex]::Match($orders,'(?s)CreateControl\("Build'+$kind+$n+'".*?UseVar\("vrv.orders.build'+$kind.ToLowerInvariant()+'item"\);\s*Value\((\d+)\);')
			Assert ($choice.Success -and [int]$choice.Groups[1].Value -eq $n) "Independent AutoBuild radio choice missing: $kind $n"
			$var = if ($n -le 9) { "options.instant.string$($strings[$n - 1])" } else { 'vrv.orders.buildfactoryname10' }
			$m = [regex]::Match($orders, "(?s)CreateControl\(`"Build$($kind)Name$n`", `"STATIC`"\).*?Text\(`"%s`"\);\s*UseVar\(`"$([regex]::Escape($var))`"\)")
			Assert $m.Success "VRV Orders: Build$($kind)Name$n must show $var."
		}
	}
	$ranges = @{ 'vrv.orders.repairpercent' = 'kREPAIR_PERCENT_MIN = (\d+), kREPAIR_PERCENT_MAX = (\d+)'; 'vrv.orders.podseconds' = 'kPOD_SECONDS_MIN = (\d+), kPOD_SECONDS_MAX = (\d+)' }
	foreach ($r in $ranges.GetEnumerator()) {
		$m = [regex]::Match($code, $r.Value)
		Assert $m.Success "UnitOrders.cpp: the range of $($r.Key) not found."
		Assert ($orders.Contains("SetIntegerRange(`"$($r.Key)`", $($m.Groups[1].Value), $($m.Groups[2].Value));")) "VRV Orders: $($r.Key) must have the DLL's range."
	}
	# The Heal All page: opened from VRV Orders and back, its variables made
	# by vrv_heal_vars.cfg (which the DLL runs) with HealAll.cpp's defaults
	# and ranges, and read by UnitOrders.cpp.
	$heal = [IO.File]::ReadAllText((Join-Path $work 'Escape\vrv_escape_heal.cfg'))
	$vars = [IO.File]::ReadAllText((Join-Path $work 'Escape\vrv_heal_vars.cfg'))
	$healCode = [IO.File]::ReadAllText((Join-Path (Split-Path $PSScriptRoot -Parent) 'src\shared\HealAll.cpp'))
	Assert ($heal.Contains('CreateControl("VrvEscapeHeal", "WINDOW")')) 'The Heal All window must be VrvEscapeHeal.'
	Assert ($heal.Contains('Size(760, 345);')) 'The Heal All page must be the size of the Play page.'
	Assert ($heal.Contains('Exec("vrv_heal_vars.cfg");')) 'The Heal All page must make its variables.'
	Assert ($code.Contains('kHEAL_VARS_CFG = "vrv_heal_vars.cfg"')) 'UnitOrders.cpp must run vrv_heal_vars.cfg.'
	$openHeal = [regex]::Match($orders, '(?s)OnEvent\("OpenHeal"\)\s*\{(.*?)\}').Groups[1].Value
	Assert ($orders.Contains('NotifyParent("Button::Press", "OpenHeal");') -and $openHeal.Contains('Cmd("script.vrv.escape.openheal");') -and
		$openHeal -notmatch 'FadeIn|FadeOut') 'Orders to Heal uses the exclusive controller.'
	$backHeal = [regex]::Match($heal, '(?s)OnEvent\("BackToOrders"\)\s*\{(.*?)\}').Groups[1].Value
	Assert ($backHeal.Contains('Cmd("script.vrv.escape.openorders");') -and $backHeal -notmatch 'FadeIn|FadeOut') 'Heal to Orders uses the exclusive controller.'
	foreach ($b in @(@{ Name = 'ModeMedics'; Value = 0 }, @{ Name = 'ModeDefend'; Value = 1 }, @{ Name = 'ModeBase'; Value = 2 })) {
		$m = [regex]::Match($heal, "(?s)CreateControl\(`"$($b.Name)`".*?UseVar\(`"vrv\.heal\.mode`"\);\s*Value\((\d+)\);")
		Assert ($m.Success -and [int]$m.Groups[1].Value -eq $b.Value) "Heal All: $($b.Name) must set vrv.heal.mode to $($b.Value)."
	}
	$healVars = @(
		@{ Var = 'mode'; Field = 'Mode'; Slider = $null; Const = 'kOPT_HEAL_MODE_VAR' },
		@{ Var = 'recycler'; Field = 'RecyclerPercent'; Slider = 'RecyclerSlider'; Const = 'kOPT_HEAL_RECYCLER_VAR' },
		@{ Var = 'factory'; Field = 'FactoryPercent'; Slider = 'FactorySlider'; Const = 'kOPT_HEAL_FACTORY_VAR' },
		@{ Var = 'buildings'; Field = 'BuildingsPercent'; Slider = 'BuildingsSlider'; Const = 'kOPT_HEAL_BUILDINGS_VAR' },
		@{ Var = 'share'; Field = 'BaseShare'; Slider = 'ShareSlider'; Const = 'kOPT_HEAL_SHARE_VAR' },
		@{ Var = 'patient'; Field = 'PatientPercent'; Slider = 'PatientSlider'; Const = 'kOPT_HEAL_PATIENT_VAR' })
	foreach ($h in $healVars) {
		$var = "vrv.heal.$($h.Var)"
		Assert ($code.Contains("$($h.Const) = `"$var`"")) "UnitOrders.cpp must read $var."
		$default = [regex]::Match($healCode, "S\.$($h.Field) = (\w+);")
		$range = [regex]::Match($healCode, "Range::Clamp\(S\.$($h.Field), ([^,]+), ([^,]+), d\.$($h.Field), ok\);")
		Assert ($default.Success -and $range.Success) "HealAll.cpp: the default or range of $($h.Field) not found."
		$min = $range.Groups[1].Value; $max = $range.Groups[2].Value
		if ($max -eq 'NUM_MODES - 1') { $max = '2' }
		$dv = $default.Groups[1].Value
		if ($dv -eq 'MODE_MEDICS') { $dv = '0' }
		if ($dv -eq 'MODE_DEFEND') { $dv = '1' }
		if ($dv -eq 'MODE_BASE') { $dv = '2' }
		Assert ($vars.Contains("CreateInteger(`"$var`", $dv);")) "vrv_heal_vars.cfg must make $var with HealAll's default $dv."
		Assert ($vars.Contains("SetIntegerRange(`"$var`", $min, $max);")) "vrv_heal_vars.cfg: $var must have HealAll's range $min..$max."
		if ($h.Slider) {
			$m = [regex]::Match($heal, "(?s)CreateControl\(`"$($h.Slider)`", `"SLIDER`"\).*?UseVar\(`"([^`"]+)`"\)")
			Assert ($m.Success -and $m.Groups[1].Value -eq $var) "Heal All: $($h.Slider) must bind $var."
		}
	}
	# The main menu's Options: the same pages, switched by the cfg itself (no
	# mission DLL there), every page it shows defined, all hidden at first.
	$shell = [IO.File]::ReadAllText((Join-Path $pages 'vrv_shell_options.cfg'))
	$prefsPageCount=[int][regex]::Match([IO.File]::ReadAllText((Join-Path $repo 'src/shared/HudTuner.h')), 'kPAGES = (\d+);').Groups[1].Value - 1
	$shellPrefsRoots=@(1..$prefsPageCount | ForEach-Object { "VrvShellPrefs$_" })
	Assert ($vars.Contains("SetIntegerRange(`"vrv.prefs.menu.page`", 1, $prefsPageCount);")) 'Main menu settings selection admits every declared settings page, including Radar.'
	foreach ($event in [regex]::Matches($shell, 'OnEvent\("[^"]+"\)\s*\{([^{}]*FadeIn\([^{}]*)\}')) {
		$shownRoots=@([regex]::Matches($event.Groups[1].Value, 'FadeIn\("\|(\w+)"\)') | ForEach-Object { $_.Groups[1].Value })
		foreach ($page in $shellPrefsRoots) {
			if ($shownRoots -contains $page) { continue }
			Assert ($event.Groups[1].Value.Contains("FadeOut(`"|$page`");")) "Main menu navigation must retire $page before showing another page."
		}
	}
	$prefsFile = Join-Path $repo 'mod/Data/Config/Shell/vrv_shell_prefs.cfg'
	$prefs = [IO.File]::ReadAllText($prefsFile)
	$shell += "`r`n" + $prefs
	Assert (-not $shell.Contains('script.vrv.')) 'Main menu Options must not call the mission DLL.'
	Assert ($shellOpts.Contains('CreateControl("VrvShellGraphic", "WINDOW")') -and
		$shellOpts.Contains('UseVar("vrv.graphics.hudsharp"); Value(0);') -and
		$shellOpts.Contains('UseVar("vrv.graphics.hudsharp"); Value(1);')) 'Main Menu -> Options -> Graphic carries the pixel-sharp HUD & Menu Off/On switch.'
	$shellRoots = @('VrvShellPlay', 'VrvShellGraphic', 'VrvShellOrders', 'VrvShellHeal', 'VrvShellScreen', 'VrvShellJet', 'VrvShellKeys') + $shellPrefsRoots
	foreach ($root in $shellRoots) {
		Assert ((Count $shell "CreateControl(`"$root`", `"WINDOW`")") -eq 1) "Main menu Options must define $root once."
		Assert ((Count $shell "Cmd(`"iface.deactivate $root`");") -eq 1) "Main menu Options must start with $root hidden."
	}
	foreach ($m in [regex]::Matches($shell, 'Fade(?:In|Out)\("\|(\w+)"\)')) {
		Assert (@('EscapePlay') + $shellRoots -contains $m.Groups[1].Value) "Main menu Options shows an unknown page $($m.Groups[1].Value)."
	}
	Assert ($shell.Contains('CreateControl("OpenPrefs", "BUTTON")') -and $shell.Contains('FadeIn("|VrvShellPrefs1");') -and $prefs.Contains('in play: Ctrl+.')) 'Main menu Options opens the settings pages and names their in-game hotkey.'
	$screen = [IO.File]::ReadAllText((Join-Path $work 'Escape/vrv_escape_screen.cfg'))
	Assert ($screen.Contains('Cmd("script.vrv.escape.openprefs");')) 'Esc Screen opens the same Ctrl+. panel.'
	Assert ([regex]::IsMatch($orders,'(?s)CreateControl\("MinScavengersTitle", "STATIC"\).*?%d.*?UseVar\("vrv\.orders\.minscavengers"\)')) 'VRV Orders shows the AutoBuild minimum mobile scavengers value.'
	Assert ([regex]::IsMatch($orders,'(?s)CreateControl\("MinScavengersSlider", "SLIDER"\).*?UseVar\("vrv\.orders\.minscavengers"\)')) 'VRV Orders exposes the AutoBuild minimum mobile scavengers slider.'
	Assert (-not $screen.Contains('MinScavengersSlider')) 'VRV Screen no longer carries MinScavengersSlider after moving to VRV Orders.'
	Assert ($depthVars.Contains('CreateInteger("vrv.orders.minscavengers", 1);') -and $depthVars.Contains('SetIntegerRange("vrv.orders.minscavengers", 0, 10);')) 'AutoBuild minimum scavengers defaults to 1, range 0 to 10.'
	foreach ($control in @('ScavOn', 'RecyclerSlider', 'HitSlider', 'PodTimeSlider', 'MinScavengersSlider', 'JetOn', 'ThrustSlider', 'BurnSlider', 'CooldownSlider', 'KeyName1', 'KeyName2', 'JetDefaults', 'OpenJet', 'OpenKeys', 'LandHeal', 'Defaults')) {
		Assert ($shell.Contains("CreateControl(`"$control`"")) "Main menu Options must carry $control."
	}
	Assert (-not $shell.Contains('CreateControl("KeyBind')) 'Main menu Options has no jet key Bind (no mission DLL there).'
	# The jet page: two key slots, Bind through the DLL's own commands, Clear
	# and Defaults through the variables.
	$jet = [IO.File]::ReadAllText((Join-Path $work 'Escape\vrv_escape_jet.cfg'))
	foreach ($k in 1, 2) {
		Assert ($jet.Contains("OnEvent(`"KeyBind$k`") { Cmd(`"script.vrv.jet.bind$k`"); }")) "Jet page: Bind $k must ask the DLL for a key."
		Assert ($code.Contains("`"script.vrv.jet.bind$k`"")) "UnitOrders.cpp must make script.vrv.jet.bind$k."
		Assert ($jet.Contains("OnEvent(`"KeyClear$k`") { Cmd(`"vrv.jet.key$k 0`"); }")) "Jet page: Clear $k must empty key $k."
		Assert ([regex]::IsMatch($jet, "(?s)CreateControl\(`"KeyName$k`", `"STATIC`"\).*?Text\(`"$($k): %s`"\); UseVar\(`"vrv\.jet\.name$k`"\)")) "Jet page: slot $k must show its key's name."
	}
	Assert ($jet.Contains('Cmd("vrv.jet.key1 18"); Cmd("vrv.jet.key2 0");')) 'Jet Defaults: Alt and no second key.'
	# The hotkeys page (one table in New-InstantPages.ps1): opened from the
	# Play page's block and the main menu's, back to Play, every row's key in
	# the Hotkeys section of docs/CONTROLS.md, the rows above the Back button.
	$keysPage = [IO.File]::ReadAllText((Join-Path $work 'Escape\vrv_escape_keys.cfg'))
	Assert ($keysPage.Contains('CreateControl("VrvEscapeKeys", "WINDOW")') -and $keysPage.Contains('Title("VRV Hotkeys");')) 'The hotkeys window must be VrvEscapeKeys, VRV Hotkeys.'
	Assert ($block.Contains('Text("Hotkeys >>");') -and $block.Contains('OnEvent("OpenKeys") { Cmd("script.vrv.escape.openkeys"); }')) 'Play Hotkeys opens the hotkeys page.'
	Assert ($code.Contains('"script.vrv.escape.openkeys"')) 'UnitOrders.cpp must make script.vrv.escape.openkeys.'
	Assert ($keysPage.Contains('OnEvent("BackToGame") { Cmd("script.vrv.escape.opengame"); }')) 'Hotkeys Back returns to Play.'
	Assert ($shell.Contains('CreateControl("OpenKeys", "BUTTON")') -and $shell.Contains('FadeIn("|VrvShellKeys");')) 'Main menu Options opens the hotkeys page.'
	$shellKeys = $shell.Substring($shell.IndexOf('CreateControl("VrvShellKeys", "WINDOW")'))
	foreach ($menu in @($keysPage, $shellKeys)) {
		$page0Start = $menu.IndexOf('CreateControl("Page0", "STATIC")')
		$page1Start = $menu.IndexOf('CreateControl("Page1", "STATIC")')
		$intro = 'Text("VRV''s keys and where they work.'
		$introPosition = $menu.IndexOf($intro)
		Assert ($page0Start -ge 0 -and $introPosition -gt $page0Start -and $introPosition -lt $page1Start -and
			(Count $menu $intro) -eq 1) 'The general Hotkeys heading belongs to Page0 and stays hidden while Air Roll is open.'
	}
	# The Portable Service Pod's key (CapsLock by default): the page's Bind
	# asks the mission DLL, Clear makes it none, and the page shows the saved
	# key's name. The main menu has no mission DLL: the name only.
	Assert ($keysPage.Contains('OnEvent("PocketBind") { Cmd("script.vrv.pocket.bind"); }')) 'Hotkeys: Bind for the pocket key must ask the DLL for a key.'
	Assert ($code.Contains('"script.vrv.pocket.bind"')) 'UnitOrders.cpp must make script.vrv.pocket.bind.'
	Assert ($keysPage.Contains('OnEvent("PocketClear") { Cmd("vrv.pocket.key 0"); }')) 'Hotkeys: Clear must make the pocket key none.'
	Assert ([regex]::IsMatch($keysPage, '(?s)CreateControl\("PocketName", "STATIC"\).*?UseVar\("vrv\.pocket\.name"\)')) 'Hotkeys: the pocket key must show its name.'
	Assert ($vars.Contains('CreateInteger("vrv.pocket.key", 20);') -and $vars.Contains('SetIntegerRange("vrv.pocket.key", 0, 255);') -and $vars.Contains('CreateString("vrv.pocket.name", "CAPSLOCK");') -and $vars.Contains('CreateInteger("script.vrv.pocket.ready", 0);')) 'Heal vars must default the Portable Service Pod to CapsLock.'
	Assert ($shell.Contains('CreateControl("PocketTitle"') -and $shell.Contains('UseVar("vrv.pocket.name")') -and -not $shell.Contains('CreateControl("PocketBind"')) 'Main menu Options must show the pocket key by name and offer no Bind (no mission DLL there).'
	Assert ($vars.Contains('CreateInteger("vrv.airroll.left", 81);') -and $vars.Contains('CreateInteger("vrv.airroll.right", 69);')) 'Air Roll defaults to Q and E.'
	foreach ($direction in @('Left', 'Right')) {
		$dir = $direction.ToLowerInvariant()
		Assert ($code.Contains("`"script.vrv.airroll.bind$dir`"") -and $keysPage.Contains("OnEvent(`"Roll${direction}Bind`") { Cmd(`"script.vrv.airroll.bind$dir`"); }")) "Air Roll must offer mission binding for $dir."
		Assert ($keysPage.Contains("OnEvent(`"Roll${direction}Clear`") { Cmd(`"vrv.airroll.$dir 0`"); }") -and -not $shell.Contains("Roll${direction}Bind")) "Air Roll must clear $dir and leave its main-menu binding read-only."
	}
	foreach ($setting in @('rate', 'acceleration', 'bank', 'continuous', 'level', 'enabled',
		'progressive', 'startheight', 'rampheight', 'response')) {
		Assert ($keysPage.Contains("UseVar(`"vrv.airroll.$setting`")") -and $shell.Contains("UseVar(`"vrv.airroll.$setting`")")) "Air Roll must expose $setting in both Options screens."
	}
	$controls = [IO.File]::ReadAllText((Join-Path $repo 'docs\CONTROLS.md'))
	$section = [regex]::Match($controls, '(?s)\n## Hotkeys\r?\n(.*?)(?:\n## |$)').Groups[1].Value
	Assert ($section.Length -gt 0) 'docs/CONTROLS.md must have a Hotkeys section.'
	$rows = @([regex]::Matches($keysPage, 'CreateControl\("Key(\d+)", "STATIC"\) \{ Position\((\d+), (\d+)\);[^}]*Text\("([^"]+)"\)'))
	Assert ($rows.Count -ge 10) 'The hotkeys page must list VRV''s keys.'
	foreach ($r in $rows) {
		$key = $r.Groups[4].Value
		Assert ($section.Contains("**$key**")) "docs/CONTROLS.md, Hotkeys: $key is missing."
		Assert ($keysPage.Contains("CreateControl(`"What$($r.Groups[1].Value)`"") -and $keysPage.Contains("CreateControl(`"Where$($r.Groups[1].Value)`"")) "Hotkeys: $key needs what it does and where."
		Assert ([int]$r.Groups[3].Value + 8 -le 328) "Hotkeys: $key is under the Back button."
	}
	foreach ($m in [regex]::Matches($section, '\|\s*\*\*([^*]+)\*\*\s*\|')) {
		Assert (@($rows | ForEach-Object { $_.Groups[4].Value }) -contains $m.Groups[1].Value) "docs/CONTROLS.md, Hotkeys: $($m.Groups[1].Value) is not on the page."
	}
	# Every VRV variable a page binds is made by vrv_heal_vars.cfg, which the
	# DLL and the pages run: a page bound to a variable nobody made stopped
	# the game with "Internal Exception" (vrv.jet.key, seen in play).
	$made = @([regex]::Matches($vars + $prefs, 'Create(?:Integer|String)\("([^"]+)"') | ForEach-Object { $_.Groups[1].Value })
	foreach ($file in @(Get-ChildItem (Join-Path $work 'Escape') -Filter '*.cfg') + @(Get-Item (Join-Path $pages 'vrv_shell_options.cfg')) + @(Get-Item -LiteralPath $prefsFile)) {
		$text = [IO.File]::ReadAllText($file.FullName)
		foreach ($m in [regex]::Matches($text, 'UseVar\("((?:script\.)?vrv\.[^"]+)"\)')) {
			Assert ($made -contains $m.Groups[1].Value) "$($file.Name) binds $($m.Groups[1].Value), which vrv_heal_vars.cfg does not make."
		}
	}
	$shellDefaults = [regex]::Match($shell, 'OnEvent\("Defaults"\) \{([^}]*)\}').Groups[1].Value
	Assert ($shellDefaults.Contains('Cmd("vrv.view.hitflash 70");') -and $shellDefaults.Contains('Cmd("vrv.view.hittime 6");') -and $shellDefaults.Contains('Cmd("vrv.view.podtime 1");') -and
		$shellDefaults.Contains('Cmd("vrv.orders.minscavengers 1");') -and
		-not $shellDefaults.Contains('inputbind.') -and -not $shellDefaults.Contains('options.instant.bool4 ')) 'Main menu Defaults must restore VRV''s settings only.'
	Write-Host "PASS: $script:checks checks; escape screen, idempotent rerun, unknown file, block bindings and presets, VRV Orders, Heal All and Hotkeys pages, main menu Options."
} finally {
	Remove-Item -Recurse -Force $work -ErrorAction SilentlyContinue
}
