<#
.SYNOPSIS
Writes the map editor's Sun and Light & Fog windows (vrv_editor_env.cfg).

.DESCRIPTION
The 2.0.185 editor has no sun panel, and its Sky and Fog panels only offer
fixed colours and ranges. VRV adds two tabs beside the editor's top bar
(VrvEditorTabs, right of the Shortcuts button) that open a window each in the
stock panels' place:

  Sun          angle, size, day length, colour, presets, texture
  Light & Fog  ambient (shadow) colour, fog colour, fog range, visibility, presets

The 185 engine takes these settings only as commands (sun.angle 40, ...), so
the sliders move VRV's own integer variables and the mission DLL's UI timer
sends each change as its command (src/shared/EditorEnvironment.h). The
variables and their ranges come from that header's kSETTINGS, so the window
and the DLL cannot disagree. Presets set the same variables;
texture buttons send the stock sun.textureName command directly.

VRV's bzeditor_enter.cfg runs this file each time the editor opens
(New-MainMenu.ps1), bzeditor_exit.cfg hides its windows.

Output: mod\Data\Config\Editor\vrv_editor_env.cfg.
#>
[CmdletBinding()]
Param([string]$OutDir)
$ErrorActionPreference = 'Stop'
if (-not $OutDir) { $OutDir = Join-Path $PSScriptRoot '..\mod\Data\Config\Editor' }
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null

# The settings as the DLL sends them (EditorEnvironment.h kSETTINGS).
$header = [IO.File]::ReadAllText((Join-Path $PSScriptRoot '..\src\shared\EditorEnvironment.h'))
$settings = @{}
foreach ($m in [regex]::Matches($header, '\{ "([a-zA-Z.]+)", \{ ([^}]*) \}, (\d+), (\d+), k[A-Z]+ \}')) {
	$vars = @([regex]::Matches($m.Groups[2].Value, '"([^"]+)"') | ForEach-Object { $_.Groups[1].Value })
	$settings[$m.Groups[1].Value] = [pscustomobject]@{ Vars = $vars; Low = [int]$m.Groups[3].Value; High = [int]$m.Groups[4].Value }
}
if ($settings.Count -ne 8) { throw "EditorEnvironment.h: expected 8 settings in kSETTINGS, found $($settings.Count)." }
function Var([string]$Command, [int]$Index = 0) { return $settings[$Command].Vars[$Index] }
# The sliders when the editor opens for the first time in a session (nothing
# is sent until one moves): a sun of 6 degrees moving 15 degrees an hour
# (a day of 24 real hours, barely moving in a game).
$initial = @{
	'vrv.editor.sun.angle' = 180; 'vrv.editor.sun.size' = 6; 'vrv.editor.sun.speed' = 15
	'vrv.editor.sun.red' = 255; 'vrv.editor.sun.green' = 250; 'vrv.editor.sun.blue' = 235
	'vrv.editor.ambient.red' = 110; 'vrv.editor.ambient.green' = 110; 'vrv.editor.ambient.blue' = 120
	'vrv.editor.fog.red' = 170; 'vrv.editor.fog.green' = 190; 'vrv.editor.fog.blue' = 210
	'vrv.editor.fog.start' = 400; 'vrv.editor.fog.end' = 1000; 'vrv.editor.visibility' = 1000
}

function Q([string]$s) { if ($s -match '["\\]') { throw "Quote or backslash in editor text: $s" }; return '"' + $s + '"' }
$lines = New-Object System.Collections.Generic.List[string]
function Add([string[]]$Text) { foreach ($t in $Text) { $lines.Add($t) } }

# The stock windows a VRV tab hides, as the stock tabs hide each other
# (bzeditor.cfg); EditCamera and EditVisRange stay.
$stock = 'EditSaveGame', 'EditHeight', 'EditColor', 'EditTexture', 'EditWater', 'EditEnviron', 'EditObject', 'EditPath', 'EditFog', 'EditSky', 'EditStars', 'EditRain'

# A window's controls, one per line, from the top down ($script:y).
function Title([string]$Name, [string]$Text) {
	Add "`tCreateControl($(Q $Name), `"STATIC`") { Pos(5, $script:y); Size(150, 9); Font(`"TINY`"); Text($(Q $Text)); JustifyText(`"CENTRE`"); Style(`"TRANSPARENT`"); }"
	$script:y += 12
}
function Note([string]$Name, [string]$Text) {
	Add "`tCreateControl($(Q $Name), `"STATIC`") { Pos(5, $script:y); Size(150, 9); Font(`"TINY`"); Text($(Q $Text)); Style(`"TRANSPARENT`"); }"
	$script:y += 10
}
function Slider([string]$Name, [string]$Text, [string]$Var) {
	Add "`tCreateControl($(Q ($Name + 'Label')), `"STATIC`") { Pos(5, $script:y); Size(75, 9); Font(`"TINY`"); Text($(Q $Text)); UseVar($(Q $Var)); Style(`"TRANSPARENT`"); }"
	Add "`tCreateControl($(Q ($Name + 'Slider')), `"SLIDER`") { ColorGroup(`"LISTBOX`"); Pos(82, $($script:y + 2)); Size(72, 6); BorderSize(3); BevelSize(3); Style(`"ROLLOVER`"); Cursor(`"Highlight`"); UseVar($(Q $Var)); }"
	$script:y += 12
}
# Buttons two to a row; each runs its commands on a press.
function Buttons([object[]]$Items) {
	for ($i = 0; $i -lt $Items.Count; $i++) {
		$x = if ($i % 2) { 82 } else { 5 }
		$b = $Items[$i]
		Add "`tCreateControl($(Q $b.Name), `"BUTTON`") { Pos($x, $script:y); Size(72, 8); BorderSize(3); BevelSize(3); Font(`"TINY`"); Text($(Q $b.Text)); Style(`"ROLLOVER`", `"OUTLINE`"); Cursor(`"Highlight`"); NotifyParent(`"Button::Press`", $(Q $b.Name)); }"
		if ($i % 2) { $script:y += 12 }
	}
	if ($Items.Count % 2) { $script:y += 12 }
	foreach ($b in $Items) {
		Add "`tOnEvent($(Q $b.Name))", "`t{"
		foreach ($c in $b.Commands) { Add "`t`tCmd($(Q $c));" }
		Add "`t}"
	}
}
function Item([string]$Name, [string]$Text, [string[]]$Commands) { return [pscustomobject]@{ Name = $Name; Text = $Text; Commands = $Commands } }
# A preset: the settings it sets, as "command value value ..." in kSETTINGS' variables.
function Preset([string]$Name, [string]$Text, [hashtable]$Values) {
	$commands = foreach ($k in $Values.Keys | Sort-Object) {
		$s = $settings[$k]; $v = @($Values[$k])
		if ($v.Count -ne $s.Vars.Count) { throw "Preset $Name gives $k $($v.Count) numbers, it takes $($s.Vars.Count)." }
		for ($i = 0; $i -lt $v.Count; $i++) {
			if ($v[$i] -lt $s.Low -or $v[$i] -gt $s.High) { throw "Preset $Name puts $($s.Vars[$i]) at $($v[$i]), outside $($s.Low)..$($s.High)." }
			"$($s.Vars[$i]) $($v[$i])"
		}
	}
	return Item $Name $Text $commands
}
function Window([string]$Name) {
	Add "CreateControl($(Q $Name), `"WINDOW`")", '{', "`tPos(0, 65);", "`tSize(160, 425);", "`tColorGroup(`"BACKGROUND`");"
	$script:y = 4
}

Add '// ==================', '// BATTLEZONE EDITOR', '// ==================', '//',
	'// VRV: the map editor''s Sun and Light & Fog windows and their tabs.',
	'// Generated by vrv\tools\New-EditorEnvironment.ps1 - edit that script (and',
	'// src\shared\EditorEnvironment.h for the settings), not this file.', '//',
	'// The sliders move VRV''s variables; the mission DLL sends each change to the',
	'// engine as its command (sun.angle, sky.fogColor, ...). Made again harmlessly',
	'// each time the editor opens.'
Add 'ConfigureVarSys()', '{'
foreach ($k in $settings.Keys | Sort-Object) {
	$s = $settings[$k]
	foreach ($v in $s.Vars) {
		if (-not $initial.ContainsKey($v)) { throw "No first value for $v." }
		if ($initial[$v] -lt $s.Low -or $initial[$v] -gt $s.High) { throw "The first value of $v is outside $($s.Low)..$($s.High)." }
		Add "`tCreateInteger($(Q $v), $($initial[$v]));", "`tSetIntegerRange($(Q $v), $($s.Low), $($s.High));"
	}
}
Add '}'

# The tabs: right of the Shortcuts button (VrvEditorKeys, 684, 50, 80 x 15),
# under the right end of the top bar (EditMenu, 160..874).
Add 'CreateControl("VrvEditorTabs", "WINDOW")', '{', "`tPos(764, 50);", "`tSize(110, 15);", "`tColorGroup(`"BACKGROUND`");"
Add "`tCreateControl(`"Sun`", `"BUTTON`") { Pos(5, 3); Size(46, 8); BorderSize(5); BevelSize(5); Font(`"TINY`"); Text(`"Sun`"); Style(`"ROLLOVER`", `"RADIO`", `"OUTLINE`"); Cursor(`"Highlight`"); Value(11); UseVar(`"editor.page`"); NotifyParent(`"Button::Select`", `"Sun`"); }"
Add "`tCreateControl(`"Air`", `"BUTTON`") { Pos(58, 3); Size(46, 8); BorderSize(5); BevelSize(5); Font(`"TINY`"); Text(`"Light/Fog`"); Style(`"ROLLOVER`", `"RADIO`", `"OUTLINE`"); Cursor(`"Highlight`"); Value(12); UseVar(`"editor.page`"); NotifyParent(`"Button::Select`", `"Air`"); }"
foreach ($tab in @(@('Sun', 'VrvEditorSun', 'VrvEditorAir'), @('Air', 'VrvEditorAir', 'VrvEditorSun'))) {
	Add "`tOnEvent($(Q $tab[0]))", "`t{"
	foreach ($w in $stock) { Add "`t`tDeactivate(`"|$w`");" }
	Add "`t`tDeactivate(`"|$($tab[2])`");", "`t`tActivate(`"|$($tab[1])`");", "`t}"
}
Add '}'

Window 'VrvEditorSun'
Title 'SunTitle' 'SUN (VRV)'
Slider 'Angle' 'Angle %d deg' (Var 'sun.angle')
Slider 'Size' 'Size %d deg' (Var 'sun.size')
Slider 'Period' 'Speed %d/h' (Var 'sun.period')
$script:y += 4
Title 'ColorTitle' 'Sun colour'
Slider 'Red' 'Red %d' (Var 'sun.color' 0)
Slider 'Green' 'Green %d' (Var 'sun.color' 1)
Slider 'Blue' 'Blue %d' (Var 'sun.color' 2)
$script:y += 4
# Light presets. The angle is the sun's place on its day (90 rises, 180 noon,
# 270 sets: seen in play, T-466); moonlight is a dim blue sun high up, since
# a sun under the horizon lights nothing. Red star and Alien keep the angle.
Title 'PresetTitle' 'Sun light presets'
Buttons @(
	(Preset 'Dawn' 'Dawn' @{ 'sun.angle' = 100; 'sun.size' = 8; 'sun.color' = 255, 160, 110 }),
	(Preset 'Morning' 'Morning' @{ 'sun.angle' = 130; 'sun.size' = 6; 'sun.color' = 255, 225, 185 }),
	(Preset 'Noon' 'Noon' @{ 'sun.angle' = 180; 'sun.size' = 5; 'sun.color' = 255, 250, 235 }),
	(Preset 'Evening' 'Evening' @{ 'sun.angle' = 230; 'sun.size' = 7; 'sun.color' = 255, 190, 120 }),
	(Preset 'Dusk' 'Dusk' @{ 'sun.angle' = 260; 'sun.size' = 9; 'sun.color' = 230, 100, 60 }),
	(Preset 'Moon' 'Moonlight' @{ 'sun.angle' = 160; 'sun.size' = 4; 'sun.color' = 110, 130, 190 }),
	(Preset 'RedStar' 'Red star' @{ 'sun.size' = 16; 'sun.color' = 255, 90, 50 }),
	(Preset 'Alien' 'Alien' @{ 'sun.size' = 3; 'sun.color' = 150, 255, 170 })
)
$script:y += 4
Title 'TextureTitle' 'Sun texture'
Buttons @(
	(Item 'Core' 'Core' @('sun.textureName coresun.tga')),
	(Item 'Dune' 'Dune' @('sun.textureName dunesun.tga')),
	(Item 'Bane' 'Bane' @('sun.textureName banesun.tga')),
	(Item 'Mire' 'Mire' @('sun.textureName miresun.tga')),
	(Item 'Mire2' 'Mire 2' @('sun.textureName miresun2.tga')),
	(Item 'Rend' 'Rend' @('sun.textureName rendsun.tga')),
	(Item 'Titan' 'Titan' @('sun.textureName titansun.tga')),
	(Item 'Glow' 'Glow' @('sun.textureName godlight1.tga'))
)
$script:y += 4
Note 'Note1' 'A slider or preset changes the map'
Note 'Note2' 'at once. Sliders start at VRV''s'
Note 'Note3' 'values, not the map''s own.'
Note 'Note4' 'Angle: the whole slider is one day;'
Note 'Note5' '90 rises, 180 noon, 270 sets.'
Note 'Note6' 'Speed: degrees an hour, 0 stands,'
Note 'Note7' '360 = a day of one hour.'
Add '}'

Window 'VrvEditorAir'
Title 'AirTitle' 'LIGHT & FOG (VRV)'
Title 'AmbientTitle' 'Ambient light (shadows)'
Slider 'AmbientRed' 'Red %d' (Var 'sky.ambientColor' 0)
Slider 'AmbientGreen' 'Green %d' (Var 'sky.ambientColor' 1)
Slider 'AmbientBlue' 'Blue %d' (Var 'sky.ambientColor' 2)
$script:y += 4
Title 'FogTitle' 'Fog colour'
Slider 'FogRed' 'Red %d' (Var 'sky.fogColor' 0)
Slider 'FogGreen' 'Green %d' (Var 'sky.fogColor' 1)
Slider 'FogBlue' 'Blue %d' (Var 'sky.fogColor' 2)
$script:y += 4
Title 'RangeTitle' 'Distance'
Slider 'FogStart' 'Fog from %d m' (Var 'sky.fogRange' 0)
Slider 'FogEnd' 'Fog to %d m' (Var 'sky.fogRange' 1)
Slider 'Visibility' 'View %d m' (Var 'sky.visibilityRange')
$script:y += 4
Title 'AirPresetTitle' 'Presets'
Buttons @(
	(Preset 'Clear' 'Clear' @{ 'sky.ambientColor' = 110, 110, 120; 'sky.fogColor' = 170, 190, 210; 'sky.fogRange' = 400, 1000; 'sky.visibilityRange' = 1000 }),
	(Preset 'Haze' 'Haze' @{ 'sky.ambientColor' = 120, 115, 105; 'sky.fogColor' = 190, 180, 160; 'sky.fogRange' = 100, 600; 'sky.visibilityRange' = 700 }),
	(Preset 'Sunset' 'Sunset' @{ 'sky.ambientColor' = 90, 65, 70; 'sky.fogColor' = 170, 100, 75; 'sky.fogRange' = 150, 700; 'sky.visibilityRange' = 800 }),
	(Preset 'Night' 'Night' @{ 'sky.ambientColor' = 30, 35, 60; 'sky.fogColor' = 15, 20, 40; 'sky.fogRange' = 100, 500; 'sky.visibilityRange' = 600 }),
	(Preset 'Toxic' 'Toxic' @{ 'sky.ambientColor' = 70, 100, 50; 'sky.fogColor' = 90, 140, 40; 'sky.fogRange' = 50, 400; 'sky.visibilityRange' = 500 }),
	(Preset 'Dust' 'Red dust' @{ 'sky.ambientColor' = 120, 80, 60; 'sky.fogColor' = 170, 100, 60; 'sky.fogRange' = 80, 500; 'sky.visibilityRange' = 600 }),
	(Preset 'Storm' 'Storm' @{ 'sky.ambientColor' = 60, 65, 75; 'sky.fogColor' = 80, 85, 95; 'sky.fogRange' = 60, 450; 'sky.visibilityRange' = 550 }),
	(Preset 'Ice' 'Ice' @{ 'sky.ambientColor' = 120, 130, 150; 'sky.fogColor' = 200, 215, 235; 'sky.fogRange' = 150, 800; 'sky.visibilityRange' = 900 })
)
$script:y += 4
Note 'AirNote1' 'Ambient tints the shadowed side.'
Note 'AirNote2' 'Fog past View is not drawn.'
Note 'AirNote3' 'Sliders start at VRV''s values.'
Add '}'

$text = ($lines -join "`r`n") + "`r`n"
foreach ($c in $text.ToCharArray()) { if ([int]$c -gt 126) { throw "vrv_editor_env.cfg has a non-ASCII character: the game reads ANSI." } }
$open = ([regex]::Matches($text, '\{')).Count; $close = ([regex]::Matches($text, '\}')).Count
if ($open -ne $close) { throw "vrv_editor_env.cfg has unbalanced braces ($open/$close)." }
[IO.File]::WriteAllText((Join-Path $OutDir 'vrv_editor_env.cfg'), $text, [Text.Encoding]::ASCII)
Write-Host "Editor Sun and Light & Fog windows written to $OutDir"
