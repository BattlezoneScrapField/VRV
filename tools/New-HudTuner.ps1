<#
.SYNOPSIS
Writes the HUD layout panel (vrv_hud_tuner.cfg) that Ctrl+. opens in play.

.DESCRIPTION
The panel shows the game's own placement of the map radar, the cockpit
radar, the target camera view, the editor's radar, the score histogram and
the cockpit timer (gameprefs.* variables, src\shared\HudTuner.h kROWS) and
changes each by -100 to +100 at a press. Each value is the engine's variable
itself (UseVar), so the panel shows what the game uses; each button sends
one number to vrv.hud.press (row * 10 + step + 1, a group's Reset 10000 +
its first row) and the mission DLL's UI timer changes the variable, keeps it
in range and stores it in the profile (VRV-hud.txt). The bottom line keeps
three layouts aside (Save and Load, 20000 and 20100 + the slot) and the
tabs of the pages (40000 + the page, T-494: the others are the settings
panel the mission DLL makes, src\shared\GamePrefs.h). The panel's
keys do the buttons' work too: the step buttons are radio buttons of
vrv.hud.cell, lit as the arrows pick them.

The mission DLL runs this file, at the HUD's scale, when Ctrl+. first
opens the panel in a mission; made again harmlessly.

Output: mod\Data\Config\Escape\vrv_hud_tuner.cfg.
#>
[CmdletBinding()]
Param([string]$OutDir)
$ErrorActionPreference = 'Stop'
if (-not $OutDir) { $OutDir = Join-Path $PSScriptRoot '..\mod\Data\Config\Escape' }
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null

# The rows, steps and names as the DLL has them.
$header = [IO.File]::ReadAllText((Join-Path $PSScriptRoot '..\src\shared\HudTuner.h'))
$rows = @(foreach ($m in [regex]::Matches($header, '\{ "([^"]+)", "([^"]+)", "(gameprefs\.[A-Za-z_]+)", (true|false), (-?[\d.]+)f, (-?[\d.]+)f \}')) {
	[pscustomobject]@{ Group = $m.Groups[1].Value; Label = $m.Groups[2].Value; Var = $m.Groups[3].Value; Integer = $m.Groups[4].Value -eq 'true' }
})
if ($rows.Count -ne 31) { throw "HudTuner.h: expected 31 rows in kROWS, found $($rows.Count)." }
$steps = @([regex]::Matches([regex]::Match($header, 'kSTEPS\[kSTEP_COUNT\] = \{([^}]*)\}').Groups[1].Value, '(-?[\d.]+)f') | ForEach-Object { [double]$_.Groups[1].Value })
if ($steps.Count -ne 10) { throw 'HudTuner.h: expected 10 steps.' }
$press = [regex]::Match($header, 'kPRESS_VAR = "([^"]+)"').Groups[1].Value
$status = [regex]::Match($header, 'kSTATUS_VAR = "([^"]+)"').Groups[1].Value
$cellVar = [regex]::Match($header, 'kCELL_VAR = "([^"]+)"').Groups[1].Value
$window = [regex]::Match($header, 'kWINDOW = "\|([^"]+)"').Groups[1].Value
$resetBase = [int][regex]::Match($header, 'kRESET_BASE = (\d+)').Groups[1].Value
$pageVar = [regex]::Match($header, 'kPAGE_VAR = "([^"]+)"').Groups[1].Value
$pages = @([regex]::Matches([regex]::Match($header, 'kPAGE_LABELS\[kPAGES\] = \{([^}]*)\}').Groups[1].Value, '"([^"]+)"') | ForEach-Object { $_.Groups[1].Value })
if (-not $pageVar -or $pages.Count -lt 2) { throw 'HudTuner.h: the pages and their variable are needed.' }
if (-not $press -or -not $status -or -not $cellVar -or -not $window -or -not $resetBase) { throw 'HudTuner.h: the press, status and cell variables, the window and the Reset base are needed.' }
# The cockpit radar's styles (T-500): a line of them under its Blue row.
$styles = @(foreach ($m in [regex]::Matches($header, '\{ "([^"]+)", "([^"]+)", (\d+), (\d+), (\d+), (?:nullptr|"[^"]+") \}')) {
	[pscustomobject]@{ Name = $m.Groups[1].Value; Label = $m.Groups[2].Value }
})
$styleBase = [int][regex]::Match($header, 'kSTYLE_BASE = (\d+)').Groups[1].Value
$styleVar = [regex]::Match($header, 'kSTYLE_VAR = "([^"]+)"').Groups[1].Value
$styleAfter = [regex]::Match($header, 'kSTYLE_COLOURS\[3\] = \{ "[^"]+", "[^"]+", "([^"]+)" \}').Groups[1].Value
if ($styles.Count -lt 2 -or $styles.Count -gt $steps.Count -or -not $styleBase -or -not $styleVar -or -not ($rows | Where-Object Var -eq $styleAfter)) { throw 'HudTuner.h: the styles, their base, variable and row are needed.' }

function Q([string]$s) { if ($s -match '["\\]') { throw "Quote or backslash in panel text: $s" }; return '"' + $s + '"' }
$lines = New-Object System.Collections.Generic.List[string]
function Add([string[]]$Text) { foreach ($t in $Text) { $lines.Add($t) } }
function StepText([double]$s) { return $(if ($s -lt 0) { '-' } else { '+' }) + ([math]::Abs($s)).ToString([Globalization.CultureInfo]::InvariantCulture) }
# A step button is a radio button of the picked cell ($Cell its number): the
# one the panel's keys picked is lit. X, Y and W give the frame the game
# draws (HudTuner.h Buttons); it draws the border outside the Size.
function Button([string]$Name, [int]$X, [int]$Y, [int]$W, [string]$Text, [string[]]$Commands, [int]$Cell = 0, [string]$Var = $null) {
	$isRadio = [bool]($Var -or $Cell)
	$style = if ($Var) { "Style(`"ROLLOVER`", `"RADIO`", `"OUTLINE`"); UseVar($(Q $Var)); Value($Cell);" }
		elseif ($Cell) { "Style(`"ROLLOVER`", `"RADIO`", `"OUTLINE`"); UseVar($(Q $cellVar)); Value($Cell);" } else { "Style(`"ROLLOVER`", `"OUTLINE`");" }
	$notify = if ($isRadio) { "NotifyParent(`"Button::Press`", $(Q $Name)); NotifyParent(`"Button::Select`", $(Q $Name));" }
		else { "NotifyParent(`"Button::Press`", $(Q $Name));" }
	$b = $script:border
	Add "`tCreateControl($(Q $Name), `"BUTTON`") { Position($($X + $b), $($Y + $b)); Size($($W - 2 * $b), $($script:buttonH - 2 * $b)); BorderSize($b); BevelSize(2); Font(`"TINY`"); Text($(Q $Text)); $style Cursor(`"Highlight`"); $notify }"
	Add "`tOnEvent($(Q $Name))", "`t{"
	foreach ($c in $Commands) { Add "`t`t$c" }
	Add "`t}"
}
function Static([string]$Name, [int]$X, [int]$Y, [int]$W, [string]$Text, [string]$Var = $null, [string]$Justify = 'LEFT') {
	$use = if ($Var) { " UseVar($(Q $Var));" } else { '' }
	Add "`tCreateControl($(Q $Name), `"STATIC`") { Position($X, $Y); Size($W, 10); Font(`"TINY`"); Text($(Q $Text));$use JustifyText(`"$Justify`"); Style(`"TRANSPARENT`"); }"
}

Add '// ===================', '// BATTLEZONE HUD PANEL', '// ===================', '//',
	'// VRV: the HUD layout panel Ctrl+. opens in play (T-468).',
	'// Generated by vrv\tools\New-HudTuner.ps1 - edit that script (and',
	'// src\shared\HudTuner.h for the rows), not this file.', '//',
	'// Each value shows the game''s own variable; a button sends its number to',
	"// $press and the mission DLL changes the variable."
Add 'ConfigureVarSys()', '{', "`tCreateInteger($(Q $press), 0);", "`tCreateInteger($(Q $cellVar), 0);", "`tCreateInteger($(Q $pageVar), 0);", "`tCreateString($(Q $status), `"`");", "`tCreateString($(Q $styleVar), `"`");", '}'
foreach ($leaf in @('help0','help1','defaults')) { Add "ConfigureVarSys() { CreateString($(Q "vrv.hud.$leaf"), `"`"); }" }
Add "Cmd($(Q "$press 0"));"
# The layout as the DLL finds its buttons (HudTuner.h kPANEL_W and the
# rest). A unit is hudScale pixels. Public185 bounds that scale against an
# 854x480 logical canvas; the panel leaves room for its native frame/title.
function Layout([string]$Name) {
	$m = [regex]::Match($header, '\b' + $Name + ' = (-?\d+)')
	if (-not $m.Success) { throw "HudTuner.h: no $Name." }
	return [int]$m.Groups[1].Value
}
$width = Layout 'kPANEL_W'; $height = Layout 'kPANEL_H'; $border = Layout 'kBORDER'; $buttonH = Layout 'kBUTTON_H'
Add "CreateControl($(Q $window), `"WINDOW`")", '{', "`tGeometry(`"HCENTRE`", `"VCENTRE`");", "`tPosition(0, 0);", "`tSize($width, $height);",
	"`tBorderSize(10);", "`tBevelSize(5);", "`tStyle(`"OUTLINE`");", "`tTitle(`"VRV HUD layout`");", "`tTitleFont(`"MEDIUM`");"

# Two columns of groups, the first kLEFT_GROUPS on the left. A group: its
# title and Reset, then a row a line: its name, its value, then the ten
# steps in their columns (an integer row has no column for a fraction).
$groups = @($rows | ForEach-Object Group | Select-Object -Unique)
$left = Layout 'kLEFT_GROUPS'
$columns = @(, @($groups[0..($left - 1)])) + @(, @($groups[$left..($groups.Count - 1)]))
$label = Layout 'kLABEL_W'; $value = Layout 'kVALUE_W'; $stepX = Layout 'kSTEP_X'; $pitch = Layout 'kSTEP_PITCH'; $button = Layout 'kSTEP_W'
$line = Layout 'kLINE'; $gap = Layout 'kGROUP_GAP'
for ($c = 0; $c -lt 2; $c++) {
	$x0 = (Layout 'kCOLUMN_X') * $c
	$y = Layout 'kTOP'
	foreach ($group in $columns[$c]) {
		$first = -1
		for ($i = 0; $i -lt $rows.Count; $i++) { if ($rows[$i].Group -eq $group -and $first -lt 0) { $first = $i } }
		if ($first -lt 0) { throw "No rows for $group." }
		$tag = ($group -replace '[^A-Za-z]', '')
		Static "$($tag)Title" $x0 $y 200 $group
		Button "$($tag)Reset" ($x0 + (Layout 'kRESET_X')) $y (Layout 'kRESET_W') 'Reset' @("Cmd($(Q "$press $($resetBase + $first)"));")
		$y += $line
		for ($i = $first; $i -lt $rows.Count -and $rows[$i].Group -eq $group; $i++) {
			$r = $rows[$i]
			Static "R$($i)Label" $x0 $y $label $r.Label
			Static "R$($i)Value" ($x0 + $label) $y $value $(if ($r.Integer) { '%d' } else { '%.2f' }) $r.Var 'RIGHT'
			for ($s = 0; $s -lt $steps.Count; $s++) {
				if ($r.Integer -and [math]::Abs($steps[$s]) -lt 1) { continue }
				$code = $i * $steps.Count + $s + 1
				Button "P$code" ($x0 + $stepX + $pitch * $s) $y $button (StepText $steps[$s]) @("Cmd($(Q "$press $code"));") $code
			}
			$y += $line
			if ($r.Var -ne $styleAfter) { continue }
			# The styles' line: its name, the style the colours are now, a style a column.
			# 'Style' is short and a style's name long: the value has the label's spare half, or a wide Tiny font clips it (T-692).
			$styleLabel = [int]($label / 2)
			Static 'StyleLabel' $x0 $y $styleLabel 'Style'
			Static 'StyleValue' ($x0 + $styleLabel) $y ($label - $styleLabel + $value) '%s' $styleVar 'RIGHT'
			for ($s = 0; $s -lt $styles.Count; $s++) {
				$code = $styleBase + $s
				Button "S$s" ($x0 + $stepX + $pitch * $s) $y $button $styles[$s].Label @("Cmd($(Q "$press $code"));") $code
			}
			$y += $line
		}
		$y += $gap
	}
}
$noteY = Layout 'kNOTE_Y'; $noteW = Layout 'kNOTE_W'
Static 'Status' 0 (Layout 'kSTATUS_Y') $width '%s' $status
Static 'Help0' 0 (Layout 'kHELP_Y') $width '%s' 'vrv.hud.help0'
Static 'Help1' 0 ((Layout 'kHELP_Y') + $line) $width '%s' 'vrv.hud.help1'
Static 'Defaults' 0 (Layout 'kDEFAULT_Y') $width '%s' 'vrv.hud.defaults'
Static 'Note1' 0 $noteY 640 'Arrows select; Enter edits; Backspace resets group; PgUp/PgDn changes page.'
Button 'HotkeyGuide' 650 $noteY 170 'Hotkeys by mode >>' @("Cmd($(Q "$press 52003"));")
# The bottom line: the player's layouts kept aside (HudTuner.h kSLOTS), then Close.
$slotY = Layout 'kSLOT_Y'; $slotPitch = Layout 'kSLOT_PITCH'; $slotLabel = Layout 'kSLOT_LABEL_W'; $slotW = Layout 'kSLOT_W'
$slotSave = Layout 'kSLOT_SAVE'; $slotLoad = Layout 'kSLOT_LOAD'
for ($s = 1; $s -le (Layout 'kSLOTS'); $s++) {
	$x0 = ($s - 1) * $slotPitch
	Static "Slot$($s)Label" $x0 $slotY $slotLabel "Layout $s"
	Button "Save$s" ($x0 + $slotLabel) $slotY $slotW 'Save' @("Cmd($(Q "$press $($slotSave + $s)"));")
	Button "Load$s" ($x0 + $slotLabel + $slotW + 2) $slotY $slotW 'Load' @("Cmd($(Q "$press $($slotLoad + $s)"));")
}
# The pages' tabs (HudTuner.h kPAGES): two rows left of Close; this is Layout, the page shown is lit.
$tabX = Layout 'kTAB_X'; $tabPitch = Layout 'kTAB_PITCH'; $tabW = Layout 'kTAB_W'; $tabBase = Layout 'kTAB_BASE'
$tabTopY = Layout 'kTAB_TOP_Y'; $tabRowPitch = Layout 'kTAB_ROW_PITCH'; $tabsPerRow = Layout 'kTABS_PER_ROW'
for ($p = 0; $p -lt $pages.Count; $p++) {
	$row = [int][math]::Floor($p / $tabsPerRow)
	$col = $p % $tabsPerRow
	Button "T$p" ($tabX + $tabPitch * $col) ($tabTopY + $tabRowPitch * $row) $tabW $pages[$p] @("Cmd($(Q "$press $($tabBase + $p)"));") $p $pageVar
}
Button 'Close' (Layout 'kCLOSE_X') (Layout 'kCLOSE_Y') (Layout 'kCLOSE_W') 'Close' @("Deactivate($(Q "|$window"));")
Add '}'

$text = ($lines -join "`r`n") + "`r`n"
foreach ($ch in $text.ToCharArray()) { if ([int]$ch -gt 126) { throw 'vrv_hud_tuner.cfg has a non-ASCII character: the game reads ANSI.' } }
$open = ([regex]::Matches($text, '\{')).Count; $close = ([regex]::Matches($text, '\}')).Count
if ($open -ne $close) { throw "vrv_hud_tuner.cfg has unbalanced braces ($open/$close)." }
[IO.File]::WriteAllText((Join-Path $OutDir 'vrv_hud_tuner.cfg'), $text, [Text.Encoding]::ASCII)
Write-Host "HUD layout panel written to $OutDir"
