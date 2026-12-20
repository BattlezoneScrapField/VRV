<#
.SYNOPSIS
Writes the map editor's Sun, Light & Fog, Weather, Mirror and Shape windows (vrv_editor_env.cfg).

.DESCRIPTION
The 2.0.185 editor has no sun panel, and its Sky and Fog panels only offer
fixed colours and ranges. VRV adds tabs beside the editor's top bar
(VrvEditorTabs, right of the Shortcuts button) that open a window each in the
stock panels' place:

  Sun          angle, size, day length, colour, presets, texture
  Light & Fog  ambient (shadow) colour, fog colour, fog range, visibility, presets
  Weather      rain band and colour, ground splats, dome light, reflection,
               sky sprites, stars, sky tiling
  Mirror       symmetry of the saved map round its centre (mirror lines or
               turned copies, 1..32), presets, what it copies, Undo
  Shape        Smooth, Rough + and -, Relief + and - for the whole saved map
  Sounds       sound points: any sound the game finds, placed at the view's
               centre with volume, range, interval, random, pitch and full-
               volume part (src\shared\SoundPoints.h, T-838)

The 185 engine takes these settings only as commands (sun.angle 40, ...), so
the sliders move VRV's own integer variables and the mission DLL's UI timer
sends each change as its command (src/shared/EditorEnvironment.h). The
variables and their ranges come from that header's kSETTINGS, so the window
and the DLL cannot disagree. Presets set the same variables;
texture buttons send the stock sun.textureName command directly.

The engine cannot change the ground of a running map, so the Mirror and
Shape buttons set vrv.editor.terrain.action and the DLL changes the map's
saved .ter and restarts it (src\shared\EditorTerrain.h, whose kVARS give
these windows' variables and ranges).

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
foreach ($m in [regex]::Matches($header, '\{ "([a-zA-Z.]+)", \{ ([^}]*) \}, (\d+), (\d+), k[A-Z]+ \}')) {	$vars = @([regex]::Matches($m.Groups[2].Value, '"([^"]+)"') | ForEach-Object { $_.Groups[1].Value })
	$settings[$m.Groups[1].Value] = [pscustomobject]@{ Vars = $vars; Low = [int]$m.Groups[3].Value; High = [int]$m.Groups[4].Value }
}
if ($settings.Count -ne 20) { throw "EditorEnvironment.h: expected 20 settings in kSETTINGS, found $($settings.Count)." }
# The Portable tab's page and vars (PortableMapHost.h).
$portableHeader = [IO.File]::ReadAllText((Join-Path $PSScriptRoot '..\src\shared\PortableMapHost.h'))
$portablePage = [int][regex]::Match($portableHeader, 'kPORTABLE_PAGE = (\d+);').Groups[1].Value
if (-not $portablePage) { throw 'PortableMapHost.h: kPORTABLE_PAGE not found.' }
# The Mirror and Shape windows' variables (EditorTerrain.h kVARS) and texts.
$terrainHeader = [IO.File]::ReadAllText((Join-Path $PSScriptRoot '..\src\shared\EditorTerrain.h'))
$terrain = [ordered]@{}
foreach ($m in [regex]::Matches($terrainHeader, '\{ "(vrv\.editor\.[a-z.]+)", (\d+), (\d+), (\d+) \}')) {
	$terrain[$m.Groups[1].Value] = [pscustomobject]@{ Low = [int]$m.Groups[2].Value; High = [int]$m.Groups[3].Value; Initial = [int]$m.Groups[4].Value }
}
if ($terrain.Count -ne 16) { throw "EditorTerrain.h: expected 16 variables in kVARS, found $($terrain.Count)." }
# T-838: the Sounds tab's sliders (SoundPoints.h: low, high, first value).
$soundHeader = [IO.File]::ReadAllText((Join-Path $PSScriptRoot '..\src\shared\SoundPoints.h'))
$sound = @{}
foreach ($m in [regex]::Matches($soundHeader, 'static const Range k([A-Z]+) = \{ (\d+), (\d+), (\d+) \};')) {
	$sound[$m.Groups[1].Value] = [pscustomobject]@{ Low = [int]$m.Groups[2].Value; High = [int]$m.Groups[3].Value; Initial = [int]$m.Groups[4].Value }
}
if ($sound.Count -ne 6) { throw "SoundPoints.h: expected 6 ranges, found $($sound.Count)." }
$soundVars = [ordered]@{ 'vrv.editor.snd.volume' = 'VOLUME'; 'vrv.editor.snd.range' = 'RANGE'; 'vrv.editor.snd.interval' = 'INTERVAL'; 'vrv.editor.snd.jitter' = 'JITTER'; 'vrv.editor.snd.pitch' = 'PITCH'; 'vrv.editor.snd.near' = 'NEAR' }
$soundRows = [regex]::Match($soundHeader, 'static const int kROWS = (\d+);').Groups[1].Value
if ($soundRows -ne '8') { throw 'SoundPoints.h: the Sounds list has 8 rows.' }
$actions = @{}
$actionList = [regex]::Match($terrainHeader, 'enum Action \{ ([^}]*) \}').Groups[1].Value -split ',\s*'
for ($i = 0; $i -lt $actionList.Count; $i++) { $actions[$actionList[$i].Trim()] = $i }
if ($actionList.Count - 1 -ne $terrain['vrv.editor.terrain.action'].High) { throw 'EditorTerrain.h: the action variable must hold every Action.' }
$terrainStrings = @([regex]::Matches([regex]::Match($terrainHeader, 'kSTATUS_VARS\[2\] = \{([^}]*)\}').Groups[1].Value, '"([^"]+)"') | ForEach-Object { $_.Groups[1].Value })
$terrainStrings += [regex]::Match($terrainHeader, 'kSOURCE_VAR = "([^"]+)"').Groups[1].Value
$liveVar = [regex]::Match($terrainHeader, 'kLIVE_VAR = "([^"]+)"').Groups[1].Value
$terrainStrings += $liveVar
if (@($terrainStrings | Where-Object { $_ }).Count -ne 4) { throw 'EditorTerrain.h: expected two status lines, the source line and the live brush line.' }
if ([regex]::Match($terrainHeader, 'kLIVE_WINDOW = "\|([^"]+)"').Groups[1].Value -ne 'VrvEditorLive') { throw 'EditorTerrain.h: the live brush line is VrvEditorLive.' }
function TVar([string]$Name) { if (-not $terrain.Contains($Name)) { throw "EditorTerrain.h has no variable $Name." }; return $Name }
function Act([string]$Name) { if (-not $actions.ContainsKey($Name)) { throw "EditorTerrain.h has no action $Name." }; return "vrv.editor.terrain.action $($actions[$Name])" }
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
	# The Weather window (T-453): the stock 2.0.185 far rain's own numbers, and
	# the stock splat colours, so a slider moved from these does not surprise.
	'vrv.editor.rain.cut' = 400; 'vrv.editor.rain.min' = 50
	'vrv.editor.rain.red' = 190; 'vrv.editor.rain.green' = 200; 'vrv.editor.rain.blue' = 215
	'vrv.editor.splat.ground.red' = 180; 'vrv.editor.splat.ground.green' = 160; 'vrv.editor.splat.ground.blue' = 130
	'vrv.editor.dome.red' = 110; 'vrv.editor.dome.green' = 110; 'vrv.editor.dome.blue' = 120
	'vrv.editor.chrome.red' = 255; 'vrv.editor.chrome.green' = 255; 'vrv.editor.chrome.blue' = 255; 'vrv.editor.chrome.alpha' = 255
	'vrv.editor.sprites.azim' = 0; 'vrv.editor.sprites.elev' = 30
	'vrv.editor.sprites.distance' = 1000; 'vrv.editor.sprites.height' = 200
	'vrv.editor.stars.distance' = 2000; 'vrv.editor.sky.tilesize' = 4
}

function Q([string]$s) { if ($s -match '["\\]') { throw "Quote or backslash in editor text: $s" }; return '"' + $s + '"' }
$lines = New-Object System.Collections.Generic.List[string]
function Add([string[]]$Text) { foreach ($t in $Text) { $lines.Add($t) } }

# The stock windows a VRV tab hides, as the stock tabs hide each other
# (bzeditor.cfg); EditCamera and EditVisRange stay.
$stock = 'EditSaveGame', 'VrvEditorMapSave', 'VrvEditorClear', 'EditHeight', 'EditColor', 'EditTexture', 'EditWater', 'EditEnviron', 'EditObject', 'EditPath', 'EditFog', 'EditSky', 'EditStars', 'EditRain'

# A control's place as the frame the game draws. The engine draws a border
# outside the Size (seen in play: Size 72 x 8 with BorderSize 3 drew 78 x 14,
# and the buttons and tabs lay on one another), so the Size is the frame less
# the border a side. Frames: two columns, 4..79 and 81..156, or 4..156, 10
# high on a line of 12.
function Frame([int]$X, [int]$Y, [int]$W, [int]$H, [int]$Border = 2) {
	return "Pos($($X + $Border), $($Y + $Border)); Size($($W - 2 * $Border), $($H - 2 * $Border)); BorderSize($Border); BevelSize($Border);"
}
function Column([int]$i) { if ($i % 2) { 81 } else { 4 } }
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
	Add "`tCreateControl($(Q ($Name + 'Slider')), `"SLIDER`") { ColorGroup(`"LISTBOX`"); $(Frame 81 $script:y 75 10) Style(`"ROLLOVER`"); Cursor(`"Highlight`"); UseVar($(Q $Var)); }"
	$script:y += 12
}
# Buttons two to a row; each runs its commands on a press.
function Buttons([object[]]$Items) {
	for ($i = 0; $i -lt $Items.Count; $i++) {
		$b = $Items[$i]
		Add "`tCreateControl($(Q $b.Name), `"BUTTON`") { $(Frame (Column $i) $script:y 75 10) Font(`"TINY`"); Text($(Q $b.Text)); Style(`"ROLLOVER`", `"OUTLINE`"); Cursor(`"Highlight`"); NotifyParent(`"Button::Press`", $(Q $b.Name)); }"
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
	$h = if ($Name -eq 'VrvEditorWeather') { 525 } elseif ($Name -eq 'VrvEditorSave' -or $Name -eq 'VrvEditorSounds') { 475 } else { 425 }
	Add "CreateControl($(Q $Name), `"WINDOW`")", '{', "`tPos(0, 65);", "`tSize(160, $h);", "`tColorGroup(`"BACKGROUND`");"
	$script:y = 4
}

Add '// ==================', '// BATTLEZONE EDITOR', '// ==================', '//',
	'// VRV: the map editor''s Sun, Light & Fog, Weather, Mirror and Shape windows and their tabs.',
	'// Generated by vrv\tools\New-EditorEnvironment.ps1 - edit that script (and',
	'// src\shared\EditorEnvironment.h for the settings), not this file.', '//',
	'// The sliders move VRV''s variables; the mission DLL sends each change to the',
	'// engine as its command (sun.angle, sky.fogColor, ...). Made again harmlessly',
	'// each time the editor opens.'
Add 'ConfigureVarSys()', '{'
Add "`tSetIntegerRange($(Q 'editor.page'), 0, 31);"
foreach ($k in $settings.Keys | Sort-Object) {
	$s = $settings[$k]
	foreach ($v in $s.Vars) {
		if (-not $initial.ContainsKey($v)) { throw "No first value for $v." }
		if ($initial[$v] -lt $s.Low -or $initial[$v] -gt $s.High) { throw "The first value of $v is outside $($s.Low)..$($s.High)." }
		Add "`tCreateInteger($(Q $v), $($initial[$v]));", "`tSetIntegerRange($(Q $v), $($s.Low), $($s.High));"
	}
}
foreach ($k in $terrain.Keys) {
	$v = $terrain[$k]
	if ($v.Initial -lt $v.Low -or $v.Initial -gt $v.High) { throw "EditorTerrain.h: the first value of $k is outside $($v.Low)..$($v.High)." }
	Add "`tCreateInteger($(Q $k), $($v.Initial));", "`tSetIntegerRange($(Q $k), $($v.Low), $($v.High));"
}
foreach ($s in $terrainStrings) { Add "`tCreateString($(Q $s), `"`");" }
Add '}'
# A press left from an earlier visit would run as the editor opens.
Add "Cmd($(Q 'vrv.editor.terrain.action 0'));"

# The Save dialog's letters and numbers (EditorSaveHost.cpp). The marker
# window lets the DLL see that they exist before it reads one.
Add 'ConfigureVarSys()', '{'
foreach ($v in 'vrv.editor.save.name', 'vrv.editor.save.desc', 'vrv.editor.save.author', 'vrv.editor.save.stats', 'vrv.editor.save.status') {
	Add "`tCreateString($(Q $v), `"`");"
}
Add "`tCreateInteger($(Q 'vrv.editor.save.press'), 0);", "`tSetIntegerRange($(Q 'vrv.editor.save.press'), 0, 1);"
Add "`tCreateInteger($(Q 'vrv.editor.clear.press'), 0);", "`tSetIntegerRange($(Q 'vrv.editor.clear.press'), 0, 1);"
# T-718: Final makes a strategy map; Editing keeps a sandbox one.
Add "`tCreateInteger($(Q 'vrv.editor.save.final'), 0);", "`tSetIntegerRange($(Q 'vrv.editor.save.final'), 0, 1);"
# T-715: one press makes Pool_<texture>.odf for the Texture page's tile.
Add "`tCreateInteger($(Q 'vrv.editor.pool.press'), 0);", "`tSetIntegerRange($(Q 'vrv.editor.pool.press'), 0, 1);"
# T-715: the Texture page's tile. The stock page makes this variable only
# when its own cfg runs, and its cfg runs when the page is opened; VRV's
# cfg runs at every editor visit, so the pool button can always read it.
Add "`tCreateInteger(`"editor.texture.index`", 0);", "`tSetIntegerRange(`"editor.texture.index`", 0, 63);"
# T-838: the Sounds tab: the name, the point's settings, Hear in the editor,
# the presses (SoundPointsHost.cpp Press, 11..18 the list's rows), the list.
Add "`tCreateString($(Q 'vrv.editor.snd.file'), `"`");"
foreach ($v in $soundVars.Keys) {
	$r = $sound[$soundVars[$v]]
	Add "`tCreateInteger($(Q $v), $($r.Initial));", "`tSetIntegerRange($(Q $v), $($r.Low), $($r.High));"
}
Add "`tCreateInteger($(Q 'vrv.editor.snd.hear'), 1);", "`tSetIntegerRange($(Q 'vrv.editor.snd.hear'), 0, 1);"
Add "`tCreateInteger($(Q 'vrv.editor.snd.press'), 0);", "`tSetIntegerRange($(Q 'vrv.editor.snd.press'), 0, 18);"
Add "`tCreateString($(Q 'vrv.editor.snd.status'), `"`");", "`tCreateString($(Q 'vrv.editor.snd.pageinfo'), `"`");"
for ($i = 1; $i -le 8; $i++) { Add "`tCreateString($(Q ('vrv.editor.snd.row' + $i)), `"`");" }
# T-719: the Project list's ten rows and their Load buttons.
for ($i = 1; $i -le 10; $i++) { Add "`tCreateString($(Q ('vrv.editor.projects.row' + $i)), `"`");" }
Add "`tCreateInteger($(Q 'vrv.editor.projects.press'), 0);", "`tSetIntegerRange($(Q 'vrv.editor.projects.press'), 0, 10);"
Add "`tCreateInteger($(Q 'vrv.editor.projects.refresh'), 0);", "`tSetIntegerRange($(Q 'vrv.editor.projects.refresh'), 0, 1);"
# T-763: paging through all saved projects (ten rows per page).
Add "`tCreateInteger($(Q 'vrv.editor.projects.prev'), 0);", "`tSetIntegerRange($(Q 'vrv.editor.projects.prev'), 0, 1);"
Add "`tCreateInteger($(Q 'vrv.editor.projects.next'), 0);", "`tSetIntegerRange($(Q 'vrv.editor.projects.next'), 0, 1);"
Add "`tCreateString($(Q 'vrv.editor.projects.pageinfo'), `"`");"
# SAIHANDOFF XVII: the Portable tab's status, detail, output and dependency lines.
foreach ($v in 'vrv.editor.portable.status', 'vrv.editor.portable.detail', 'vrv.editor.portable.output') { Add "`tCreateString($(Q $v), `"`");" }
for ($i = 1; $i -le 6; $i++) { Add "`tCreateString($(Q ('vrv.editor.portable.dep' + $i)), `"`");" }
Add "`tCreateInteger($(Q 'vrv.editor.portable.press'), 0);", "`tSetIntegerRange($(Q 'vrv.editor.portable.press'), 0, 1);"
Add '}'
Add 'Cmd("vrv.editor.save.press 0");', 'Cmd("vrv.editor.clear.press 0");', 'Cmd("vrv.editor.projects.press 0");', 'Cmd("vrv.editor.projects.refresh 0");', 'Cmd("vrv.editor.snd.press 0");', 'Cmd("vrv.editor.portable.press 0");'

# The tabs: right of the Shortcuts button (VrvEditorKeys, 684, 50, 80 x 15,
# its frame to 764), under the right end of the top bar (EditMenu,
# 160..874), four rows of frames 52 x 11 (T-838: Sounds starts the fourth).
$tabs = @(
	[pscustomobject]@{ Name = 'Sun'; Text = 'Sun'; Page = 11; Window = 'VrvEditorSun'; X = 2; Y = 1 },
	[pscustomobject]@{ Name = 'Air'; Text = 'Light/Fog'; Page = 12; Window = 'VrvEditorAir'; X = 56; Y = 1 },
	[pscustomobject]@{ Name = 'Mirror'; Text = 'Mirror'; Page = 13; Window = 'VrvEditorMirror'; X = 2; Y = 14 },
	[pscustomobject]@{ Name = 'Shape'; Text = 'Shape'; Page = 14; Window = 'VrvEditorShape'; X = 56; Y = 14 },
	[pscustomobject]@{ Name = 'Weather'; Text = 'Weather'; Page = 15; Window = 'VrvEditorWeather'; X = 2; Y = 27 },
	[pscustomobject]@{ Name = 'Save'; Text = 'AutoSave'; Page = 16; Window = 'VrvEditorSave'; X = 56; Y = 27 },
	# T-838: page 18 (17 is the Path page's, EditorPathHost.cpp).
	[pscustomobject]@{ Name = 'Sounds'; Text = 'Sounds'; Page = 18; Window = 'VrvEditorSounds'; X = 2; Y = 40 },
	# SAIHANDOFF XVII: the Portable map export tab.
	[pscustomobject]@{ Name = 'Portable'; Text = 'Portable'; Page = $portablePage; Window = 'VrvEditorPortable'; X = 56; Y = 40 }
)
if (($tabs | Where-Object Name -eq 'Mirror').Page -ne [int][regex]::Match($terrainHeader, 'kMIRROR_PAGE = (\d+)').Groups[1].Value -or
	($tabs | Where-Object Name -eq 'Shape').Page -ne [int][regex]::Match($terrainHeader, 'kSHAPE_PAGE = (\d+)').Groups[1].Value -or
	($tabs | Where-Object Name -eq 'Save').Page -ne [int][regex]::Match($terrainHeader, 'kSAVE_PAGE = (\d+)').Groups[1].Value) { throw 'EditorTerrain.h: the Mirror, Shape and Save pages differ from the tabs.' }
if (($tabs | Where-Object Name -eq 'Weather').Page -ne [int][regex]::Match($header, 'kWEATHER_PAGE = (\d+)').Groups[1].Value) { throw 'EditorEnvironment.h: the Weather page differs from its tab.' }
if (($tabs | Where-Object Name -eq 'Portable').Page -ne $portablePage -or -not $portableHeader.Contains('kPORTABLE_WINDOW = "VrvEditorPortable"')) { throw 'PortableMapHost.h: the Portable page/window differs from its tab.' }
Add 'CreateControl("VrvEditorTabs", "WINDOW")', '{', "`tPos(764, 50);", "`tSize(110, 53);", "`tColorGroup(`"BACKGROUND`");"
foreach ($tab in $tabs) {
	Add "`tCreateControl($(Q $tab.Name), `"BUTTON`") { $(Frame $tab.X $tab.Y 52 11) Font(`"TINY`"); Text($(Q $tab.Text)); Style(`"ROLLOVER`", `"RADIO`", `"OUTLINE`"); Cursor(`"Highlight`"); Value($($tab.Page)); UseVar(`"editor.page`"); NotifyParent(`"Button::Select`", $(Q $tab.Name)); }"
}
foreach ($tab in $tabs) {
	Add "`tOnEvent($(Q $tab.Name))", "`t{"
	foreach ($w in $stock) { Add "`t`tDeactivate(`"|$w`");" }
	foreach ($other in $tabs | Where-Object Name -ne $tab.Name) { Add "`t`tDeactivate(`"|$($other.Window)`");" }
	Add "`t`tActivate(`"|$($tab.Window)`");", "`t}"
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

# The Weather window (T-453): what 2.0.206.10's rain, sprites and stars panels
# edit and 185 keeps behind console commands only. Every slider's command has
# its argument count measured in docs/iface/FUNCTIONS.md.
Window 'VrvEditorWeather'
Title 'WeatherTitle' 'WEATHER & SKY (VRV)'
Title 'RainTitle' 'Rain'
Slider 'RainCut' 'Far %d m' (Var 'rain.cutDist')
Slider 'RainMin' 'Near %d m' (Var 'rain.minDist')
Slider 'RainRed' 'Red %d' (Var 'rain.domeColor' 0)
Slider 'RainGreen' 'Green %d' (Var 'rain.domeColor' 1)
Slider 'RainBlue' 'Blue %d' (Var 'rain.domeColor' 2)
$script:y += 4
Title 'SplatTitle' 'Ground splats'
Slider 'SplatRed' 'Red %d' (Var 'splat.ground.color' 0)
Slider 'SplatGreen' 'Green %d' (Var 'splat.ground.color' 1)
Slider 'SplatBlue' 'Blue %d' (Var 'splat.ground.color' 2)
$script:y += 4
Title 'DomeTitle' 'Dome light'
Slider 'DomeRed' 'Red %d' (Var 'dome.ambient' 0)
Slider 'DomeGreen' 'Green %d' (Var 'dome.ambient' 1)
Slider 'DomeBlue' 'Blue %d' (Var 'dome.ambient' 2)
$script:y += 4
Title 'ChromeTitle' 'Reflection'
Slider 'ChromeRed' 'Red %d' (Var 'chrome.color' 0)
Slider 'ChromeGreen' 'Green %d' (Var 'chrome.color' 1)
Slider 'ChromeBlue' 'Blue %d' (Var 'chrome.color' 2)
Slider 'ChromeAlpha' 'Alpha %d' (Var 'chrome.color' 3)
$script:y += 4
Title 'SpritesTitle' 'Sky sprites'
Slider 'SpriteAzim' 'Turn %d deg' (Var 'sprites.azim')
Slider 'SpriteElev' 'Height %d deg' (Var 'sprites.elev')
Slider 'SpriteDist' 'Far %d m' (Var 'sprites.distance')
Slider 'SpriteSize' 'Size %d m' (Var 'sprites.height')
$script:y += 4
Title 'StarsTitle' 'Stars and sky'
Slider 'StarsDist' 'Stars %d m' (Var 'stars.distance')
Slider 'SkyTiles' 'Sky tiles %d' (Var 'sky.tileSize')
$script:y += 4
Note 'SndMoved' 'Sound points: the Sounds tab.'
$script:y += 4
Note 'WeatherNote1' 'Changes the map at once.'
Note 'WeatherNote2' 'Sliders start at VRV''s values,'
Note 'WeatherNote3' 'not the map''s own.'
Note 'WeatherNote4' 'Rain far/near: the band drawn.'
Note 'WeatherNote5' 'Sky tiles: texture repeats,'
Note 'WeatherNote6' '1 is one stretch a side.'
Add '}'

# The Mirror and Shape windows: their buttons set the action variable, the
# DLL changes the saved map and restarts it (EditorTerrain.h).
# A line of text the DLL writes (a string variable).
function Live([string]$Name, [string]$Var) {
	if ($terrainStrings -notcontains $Var) { throw "EditorTerrain.h has no string $Var." }
	Add "`tCreateControl($(Q $Name), `"STATIC`") { Pos(5, $script:y); Size(150, 9); Font(`"TINY`"); Text(`"%s`"); UseVar($(Q $Var)); Style(`"TRANSPARENT`"); }"
	$script:y += 10
}
# Buttons two to a row, each a radio (with a value) or a toggle of a variable.
function Choice([string]$Name, [string]$Text, [string]$Var, $Value = $null) { [pscustomobject]@{ Name = $Name; Text = $Text; Var = (TVar $Var); Value = $Value } }
function Choices([object[]]$Items) {
	for ($i = 0; $i -lt $Items.Count; $i++) {
		$c = $Items[$i]
		$kind = if ($null -ne $c.Value) { "Style(`"ROLLOVER`", `"RADIO`", `"OUTLINE`"); Value($($c.Value));" } else { "Style(`"ROLLOVER`", `"TOGGLE`", `"OUTLINE`");" }
		Add "`tCreateControl($(Q $c.Name), `"BUTTON`") { $(Frame (Column $i) $script:y 75 10) Font(`"TINY`"); Text($(Q $c.Text)); $kind Cursor(`"Highlight`"); UseVar($(Q $c.Var)); }"
		if ($i % 2) { $script:y += 12 }
	}
	if ($Items.Count % 2) { $script:y += 12 }
}
# One button the window's width.
function Wide([string]$Name, [string]$Text, [string[]]$Commands) {
	Add "`tCreateControl($(Q $Name), `"BUTTON`") { $(Frame 4 $script:y 152 10) Font(`"TINY`"); Text($(Q $Text)); Style(`"ROLLOVER`", `"OUTLINE`"); Cursor(`"Highlight`"); NotifyParent(`"Button::Press`", $(Q $Name)); }"
	Add "`tOnEvent($(Q $Name))", "`t{"
	foreach ($c in $Commands) { Add "`t`tCmd($(Q $c));" }
	Add "`t}"
	$script:y += 12
}
# A symmetry preset: mirror lines (1) or turned copies (0), their count and the seam.
function SymPreset([string]$Name, [string]$Text, [int]$Mirror, [int]$Count, [int]$Seam) {
	foreach ($pair in @(@('vrv.editor.sym.mirror', $Mirror), @('vrv.editor.sym.count', $Count), @('vrv.editor.sym.seam', $Seam))) {
		$v = $terrain[$pair[0]]
		if ($pair[1] -lt $v.Low -or $pair[1] -gt $v.High) { throw "Preset $Name puts $($pair[0]) at $($pair[1]), outside $($v.Low)..$($v.High)." }
	}
	return Item $Name $Text @("vrv.editor.sym.mirror $Mirror", "vrv.editor.sym.count $Count", "vrv.editor.sym.seam $Seam")
}

Window 'VrvEditorMirror'
Title 'MirrorTitle' 'MIRROR (VRV)'
Note 'MirrorNote1' 'Copies the slice under the camera'
Note 'MirrorNote2' 'round the saved map''s centre.'
$script:y += 2
Choices @((Choice 'Lines' 'Mirror lines' 'vrv.editor.sym.mirror' 1), (Choice 'Copies' 'Turned copies' 'vrv.editor.sym.mirror' 0))
Slider 'Count' 'Count %d' (TVar 'vrv.editor.sym.count')
Slider 'Seam' 'Seam at %d deg' (TVar 'vrv.editor.sym.seam')
Live 'Source' 'vrv.editor.sym.source'
$script:y += 4
# The editor's own height brush on every slice as it paints (EditorBrush.h).
Choices @((Choice 'LiveBrush' 'Live brush' 'vrv.editor.sym.live'))
Note 'LiveNote' 'Height brush: every slice at once.'
$script:y += 4
Title 'SymPresetTitle' 'Presets'
Buttons @(
	(SymPreset 'Half' '1/2 left-right' 1 1 0),
	(SymPreset 'HalfUp' '1/2 top-bottom' 1 1 90),
	(SymPreset 'HalfDiagonal' '1/2 diagonal' 1 1 45),
	(SymPreset 'HalfTurn' '1/2 turned' 0 2 0),
	(SymPreset 'Quarter' '1/4 mirrored' 1 2 0),
	(SymPreset 'QuarterTurn' '1/4 turned' 0 4 0),
	(SymPreset 'Third' '1/3 turned' 0 3 0),
	(SymPreset 'Sixth' '1/6 mandala' 1 3 0),
	(SymPreset 'Eighth' '1/8 mandala' 1 4 0),
	(SymPreset 'Sixteenth' '1/16 mandala' 1 8 0)
)
$script:y += 4
Title 'PartsTitle' 'Copy'
Choices @((Choice 'Heights' 'Ground' 'vrv.editor.sym.heights'), (Choice 'Colours' 'Colour' 'vrv.editor.sym.colours'), (Choice 'Textures' 'Textures' 'vrv.editor.sym.textures'))
$script:y += 4
Wide 'ApplyMirror' 'Mirror the saved map' @(Act 'kSYMMETRY')
Wide 'UndoMirror' 'Undo the last change' @(Act 'kUNDO')
Live 'Status1' 'vrv.editor.terrain.status1'
Live 'Status2' 'vrv.editor.terrain.status2'
$script:y += 4
# The objects change at once (ObjectSymmetry.h); the next Save keeps them.
Title 'ObjectsTitle' 'Objects, at once'
Wide 'MirrorObjects' 'Mirror the objects now' @(Act 'kOBJECTS')
Wide 'UndoObjects' 'Undo the objects' @(Act 'kUNDO_OBJECTS')
$script:y += 4
Note 'MirrorHow1' '1. Save with Resave Terrain Yes'
Note 'MirrorHow2' '   in the folder it opens (addon).'
Note 'MirrorHow3' '2. Camera over the part to keep.'
Note 'MirrorHow4' '3. Press: the map restarts.'
Note 'MirrorHow5' '4. Objects: they replace those in'
Note 'MirrorHow6' '   the other slices. Then Save.'
Note 'MirrorHow7' 'Lines: 1 halves, 2 quarters ...'
Note 'MirrorHow8' 'Copies: 2 point symmetry, 3 ...'
Note 'MirrorHow9' 'Seam 0 runs north of the centre.'
Note 'MirrorHow10' 'Paths and water are not copied.'
Add '}'

Window 'VrvEditorShape'
Title 'ShapeTitle' 'SHAPE (VRV)'
Note 'ShapeNote1' 'Changes the whole saved map.'
$script:y += 2
Slider 'Strength' 'Strength %d' (TVar 'vrv.editor.shape.strength')
Slider 'Grain' 'Grain %d m' (TVar 'vrv.editor.shape.grain')
Slider 'Contrast' 'Contrast %d' (TVar 'vrv.editor.shape.contrast')
Slider 'Softness' 'Softness %d' (TVar 'vrv.editor.shape.softness')
Choices @((Choice 'Keep' 'Keep Mirror' 'vrv.editor.shape.keep'))
$script:y += 4
Title 'ToolsTitle' 'Whole map'
Buttons @(
	(Item 'Smooth' 'Smooth' @(Act 'kSMOOTH')),
	(Item 'ShapeUndo' 'Undo' @(Act 'kUNDO')),
	(Item 'RoughUp' 'Rough +' @(Act 'kROUGH_UP')),
	(Item 'RoughDown' 'Rough -' @(Act 'kROUGH_DOWN')),
	(Item 'ReliefUp' 'Relief +' @(Act 'kRELIEF_UP')),
	(Item 'ReliefDown' 'Relief -' @(Act 'kRELIEF_DOWN'))
)
Live 'ShapeStatus1' 'vrv.editor.terrain.status1'
Live 'ShapeStatus2' 'vrv.editor.terrain.status2'
$script:y += 4
Note 'ShapeHow1' 'Smooth evens out bumps of Grain.'
Note 'ShapeHow2' 'Rough + adds bumps of Grain size,'
Note 'ShapeHow3' 'Grain/2 high at Strength 100;'
Note 'ShapeHow4' 'Rough - takes the same away.'
Note 'ShapeHow5' 'Contrast: flat tops, steep sides.'
Note 'ShapeHow6' 'Softness: 0 rocky, 100 rolling.'
Note 'ShapeHow7' 'Relief: a steeper or flatter map.'
Note 'ShapeHow8' 'Keep Mirror: Rough stays mirrored.'
Note 'ShapeHow9' 'Save first (Resave Terrain Yes).'
Add '}'

Window 'VrvEditorSave'
Title 'SaveTitle' 'AUTO SAVE & BACKUP (VRV)'
Note 'SaveNote1' 'Saves incremental copies in addon'
Note 'SaveNote2' 'without overwriting the main map.'
$script:y += 2
Choices @((Choice 'AutoSaveOn' 'Auto save On' 'vrv.editor.autosave.on' 1), (Choice 'AutoSaveOff' 'Auto save Off' 'vrv.editor.autosave.on' 0))
Slider 'SaveMinutes' 'Every %d min' (TVar 'vrv.editor.autosave.minutes')
Slider 'SaveKeep' 'Backups %d' (TVar 'vrv.editor.autosave.keep')
$script:y += 4
Wide 'BackupNow' 'Save backup now' @(Act 'kBACKUP_NOW')
$script:y += 4
Add "`tCreateControl(`"SaveMap`", `"BUTTON`") { $(Frame 4 $script:y 152 10) Font(`"TINY`"); Text(`"Save map (name, picture)...`"); Style(`"ROLLOVER`", `"OUTLINE`"); Cursor(`"Highlight`"); NotifyParent(`"Button::Press`", `"SaveMap`"); }"
$script:y += 12
Add "`tOnEvent(`"SaveMap`")", "`t{", "`t`tActivate(`"|VrvEditorMapSave`");", "`t}"
$script:y += 2
Add "`tCreateControl(`"ProjectsButton`", `"BUTTON`") { $(Frame 4 $script:y 152 10) Font(`"TINY`"); Text(`"Load a saved project...`"); Style(`"ROLLOVER`", `"OUTLINE`"); Cursor(`"Highlight`"); NotifyParent(`"Button::Press`", `"ProjectsButton`"); }"
$script:y += 12
Add "`tOnEvent(`"ProjectsButton`")", "`t{", "`t`tActivate(`"|VrvEditorProjects`");", "`t}"
$script:y += 12
Add "`tCreateControl(`"PoolButton`", `"BUTTON`") { $(Frame 4 $script:y 152 10) Font(`"TINY`"); Text(`"Make a pool from this tile`"); Style(`"ROLLOVER`", `"OUTLINE`"); Cursor(`"Highlight`"); NotifyParent(`"Button::Press`", `"PoolButton`"); }"
$script:y += 12
Add "`tOnEvent(`"PoolButton`")", "`t{", "`t`tCmd(`"vrv.editor.pool.press 1`");", "`t}"
Note 'PoolNote' 'Tile = Texture page; saved in the player addon.'
Live 'SaveStatus1' 'vrv.editor.terrain.status1'
Live 'SaveStatus2' 'vrv.editor.terrain.status2'
$script:y += 4
Title 'SaveIntervalTitle' 'Interval presets'
Buttons @(
	(Item 'Auto1m' '1 min' @('vrv.editor.autosave.on 1', 'vrv.editor.autosave.minutes 1')),
	(Item 'Auto3m' '3 min' @('vrv.editor.autosave.on 1', 'vrv.editor.autosave.minutes 3')),
	(Item 'Auto5m' '5 min' @('vrv.editor.autosave.on 1', 'vrv.editor.autosave.minutes 5')),
	(Item 'Auto10m' '10 min' @('vrv.editor.autosave.on 1', 'vrv.editor.autosave.minutes 10'))
)
$script:y += 4
Title 'SaveKeepTitle' 'Backup incrementals'
Buttons @(
	(Item 'Keep3' '3 versions' @('vrv.editor.autosave.keep 3')),
	(Item 'Keep5' '5 versions' @('vrv.editor.autosave.keep 5')),
	(Item 'Keep10' '10 versions' @('vrv.editor.autosave.keep 10')),
	(Item 'Keep20' '20 versions' @('vrv.editor.autosave.keep 20'))
)
$script:y += 4
Note 'SaveHow1' 'Writes <map>_autosave_01..20 in'
Note 'SaveHow2' 'your addon folder (.bzn, .ter,'
Note 'SaveHow3' '.trn, .sky, .wat, .inf).'
Note 'SaveHow4' 'Your original map files are never'
Note 'SaveHow5' 'overwritten by auto-save or'
Note 'SaveHow6' 'Save backup now.'
Note 'SaveHow7' 'When all slots fill, the oldest'
Note 'SaveHow8' 'incremental slot is reused next.'
$script:y += 4
Title 'SaveWhereTitle' 'WHERE TO SAVE & WHY'
Note 'SaveWhere1' 'Saved to profile addon:'
Note 'SaveWhere2' 'Documents/My Games/BZCC/'
Note 'SaveWhere3' 'VRV/addon/Maps/<map>/'
Note 'SaveWhere4' 'Engine only scans addon.'
Note 'SaveWhere5' 'Do NOT move outside addon'
Note 'SaveWhere6' 'or missing file error shows'
$script:y += 4
Title 'SaveFixTitle' 'HOW TO AVOID LOAD ERRORS'
Note 'SaveFix1' '1. Keep companions together'
Note 'SaveFix2' '   .bzn .ter .trn .sky .wat'
Note 'SaveFix3' '2. Resave Terrain: Yes'
Note 'SaveFix4' '3. Menus need <map>.inf'
Add '}'

# T-838: the Sounds tab: sound points, any sound the game finds by name
# (SoundPointsHost.cpp fills the list and the status lines, and reads presses).
function SndButton([string]$Name, [string]$Text, [int]$X, [int]$W, [int]$Press) {
	Add "`tCreateControl($(Q $Name), `"BUTTON`") { $(Frame $X $script:y $W 10) Font(`"TINY`"); Text($(Q $Text)); Style(`"ROLLOVER`", `"OUTLINE`"); Cursor(`"Highlight`"); NotifyParent(`"Button::Press`", $(Q $Name)); }"
	Add "`tOnEvent($(Q $Name))", "`t{", "`t`tCmd(`"vrv.editor.snd.press $Press`");", "`t}"
}
function SndLive([string]$Name, [string]$Var) {
	Add "`tCreateControl($(Q $Name), `"STATIC`") { Pos(5, $script:y); Size(150, 9); Font(`"TINY`"); Text(`"%s`"); UseVar($(Q $Var)); Style(`"TRANSPARENT`"); }"
	$script:y += 10
}
Window 'VrvEditorSounds'
Title 'SndTitle' 'SOUND POINTS (VRV)'
Note 'SndNote1' 'Type a name or pick one: stock,'
Note 'SndNote2' 'mods, addon, this map''s folder.'
Add "`tCreateControl(`"SndFile`", `"EDIT`") { ColorGroup(`"LISTBOX`"); $(Frame 4 $script:y 152 10) Font(`"TINY`"); Style(`"ROLLOVER`", `"OUTLINE`"); Cursor(`"Highlight`"); UseVar(`"vrv.editor.snd.file`"); MaxLength(48); }"
$script:y += 12
SndLive 'SndStatus' 'vrv.editor.snd.status'
for ($i = 1; $i -le 8; $i++) {
	Add "`tCreateControl(`"SndRow$i`", `"STATIC`") { Pos(5, $($script:y + 1)); Size(118, 9); Font(`"TINY`"); Text(`"%s`"); UseVar(`"vrv.editor.snd.row$i`"); Style(`"TRANSPARENT`"); }"
	SndButton "SndUse$i" 'Use' 124 32 (10 + $i)
	$script:y += 12
}
SndButton 'SndPrev' '< Prev' 4 36 7
Add "`tCreateControl(`"SndPage`", `"STATIC`") { Pos(42, $($script:y + 1)); Size(76, 9); Font(`"TINY`"); Text(`"%s`"); UseVar(`"vrv.editor.snd.pageinfo`"); JustifyText(`"CENTRE`"); Style(`"TRANSPARENT`"); }"
SndButton 'SndNext' 'Next >' 120 36 8
$script:y += 12
SndButton 'SndPlay' 'Play' 4 75 4
SndButton 'SndStop' 'Stop' 81 75 5
$script:y += 12
Slider 'SndVolume' 'Volume %d' 'vrv.editor.snd.volume'
Slider 'SndRange' 'Range %d m' 'vrv.editor.snd.range'
Slider 'SndInterval' 'Every %d s' 'vrv.editor.snd.interval'
Slider 'SndJitter' 'Random %d' 'vrv.editor.snd.jitter'
Slider 'SndPitch' 'Pitch %d' 'vrv.editor.snd.pitch'
Slider 'SndNear' 'Full vol %d' 'vrv.editor.snd.near'
Add "`tCreateControl(`"SndHearOn`", `"BUTTON`") { $(Frame 4 $script:y 75 10) Font(`"TINY`"); Text(`"Hear points On`"); Style(`"ROLLOVER`", `"RADIO`", `"OUTLINE`"); Cursor(`"Highlight`"); Value(1); UseVar(`"vrv.editor.snd.hear`"); NotifyParent(`"Button::Select`", `"SndHearOn`"); }"
Add "`tCreateControl(`"SndHearOff`", `"BUTTON`") { $(Frame 81 $script:y 75 10) Font(`"TINY`"); Text(`"Hear points Off`"); Style(`"ROLLOVER`", `"RADIO`", `"OUTLINE`"); Cursor(`"Highlight`"); Value(0); UseVar(`"vrv.editor.snd.hear`"); NotifyParent(`"Button::Select`", `"SndHearOff`"); }"
$script:y += 16
SndButton 'SndPlace' 'Place at view centre' 4 152 1
$script:y += 12
SndButton 'SndTake' 'Take nearest' 4 75 9
SndButton 'SndSet' 'Set nearest' 81 75 2
$script:y += 12
SndButton 'SndDelete' 'Delete nearest' 4 75 3
SndButton 'SndRescan' 'Rescan list' 81 75 6
$script:y += 16
Note 'SndHow1' 'Every 0 s: a seamless loop.'
Note 'SndHow2' 'Invisible in play, saved with map.'
Note 'SndHow3' 'New files: seen after a restart.'
Add '}'

# SAIHANDOFF XVII: the Portable map export tab. The button runs the native
# exporter (PortableMapHost.cpp); the lines show status and missing deps.
function PortLine([string]$Name, [string]$Var) {
	Add "`tCreateControl($(Q $Name), `"STATIC`") { Pos(5, $script:y); Size(150, 9); Font(`"TINY`"); Text(`"%s`"); UseVar($(Q $Var)); Style(`"TRANSPARENT`"); }"
	$script:y += 10
}
Window 'VrvEditorPortable'
Title 'PortTitle' 'PORTABLE MAP (VRV)'
Note 'PortNote1' 'Exports the saved map on disk.'
Note 'PortNote2' 'The project files are not changed.'
$script:y += 2
Wide 'PortExport' 'Export portable map...' @('vrv.editor.portable.press 1')
$script:y += 4
Title 'PortStatusTitle' 'Compatibility'
PortLine 'PortStatus' 'vrv.editor.portable.status'
PortLine 'PortDetail' 'vrv.editor.portable.detail'
PortLine 'PortOutput' 'vrv.editor.portable.output'
$script:y += 4
Title 'PortMissingTitle' 'Missing dependencies'
PortLine 'PortDep1' 'vrv.editor.portable.dep1'
PortLine 'PortDep2' 'vrv.editor.portable.dep2'
PortLine 'PortDep3' 'vrv.editor.portable.dep3'
PortLine 'PortDep4' 'vrv.editor.portable.dep4'
PortLine 'PortDep5' 'vrv.editor.portable.dep5'
PortLine 'PortDep6' 'vrv.editor.portable.dep6'
$script:y += 4
Note 'PortHow1' 'Stock BZN/INF is written; VRV data'
Note 'PortHow2' 'goes to a .vrvmeta sidecar.'
Note 'PortHow3' 'Map-local and VRV assets are copied'
Note 'PortHow4' 'under assets/ with relative paths.'
Note 'PortHow5' 'VSR and other mods are never copied'
Note 'PortHow6' 'without permission: see the report.'
Note 'PortHow7' 'Output: Portable Exports in profile.'
Note 'PortHow8' 'Status needs confirmation in game.'
Add '}'

# The Save dialog: the player's name, description and author, the numbers the
# map gives by itself, and the satellite picture taken on every save
# (EditorSaveHost.cpp). The stock Save window and this page's Save map button
# both open it.
Add 'CreateControl("VrvEditorMapSave", "WINDOW")', '{'
Add "`tColorGroup(`"BackGround`");", "`tGeom(`"HCENTRE`", `"VCENTRE`");", "`tPos(0, 0);", "`tSize(400, 215);", "`tBorderSize(10);", "`tBevelSize(5);", "`tTabSize(220, 10);", "`tTitle(`"Save Map (VRV)`");", "`tTitleFont(`"SMALL`");", "`tStyle(`"OUTLINE`");"
Add "`tCreateControl(`"NameTitle`", `"STATIC`") { Pos(20, 8); Size(90, 9); Font(`"TINY`"); Text(`"Map name:`"); JustifyText(`"RIGHT`"); Style(`"TRANSPARENT`"); }"
Add "`tCreateControl(`"Name`", `"EDIT`") { ColorGroup(`"LISTBOX`"); Position(120, 8); Size(250, 10); BorderSize(3); BevelSize(3); Font(`"TINY`"); Style(`"ROLLOVER`", `"OUTLINE`"); Cursor(`"Highlight`"); UseVar(`"vrv.editor.save.name`"); MaxLength(48); }"
Add "`tCreateControl(`"DescTitle`", `"STATIC`") { Pos(20, 30); Size(90, 9); Font(`"TINY`"); Text(`"Description:`"); JustifyText(`"RIGHT`"); Style(`"TRANSPARENT`"); }"
Add "`tCreateControl(`"Description`", `"EDIT`") { ColorGroup(`"LISTBOX`"); Position(120, 30); Size(250, 10); BorderSize(3); BevelSize(3); Font(`"TINY`"); Style(`"ROLLOVER`", `"OUTLINE`"); Cursor(`"Highlight`"); UseVar(`"vrv.editor.save.desc`"); MaxLength(120); }"
Add "`tCreateControl(`"AuthorTitle`", `"STATIC`") { Pos(20, 52); Size(90, 9); Font(`"TINY`"); Text(`"Author:`"); JustifyText(`"RIGHT`"); Style(`"TRANSPARENT`"); }"
Add "`tCreateControl(`"Author`", `"EDIT`") { ColorGroup(`"LISTBOX`"); Position(120, 52); Size(250, 10); BorderSize(3); BevelSize(3); Font(`"TINY`"); Style(`"ROLLOVER`", `"OUTLINE`"); Cursor(`"Highlight`"); UseVar(`"vrv.editor.save.author`"); MaxLength(40); }"
# T-718: the Final/Editing switch: Editing keeps the sandbox DLL, so the
# map loads without spawned units and can be edited again.
Add "`tCreateControl(`"SaveEditing`", `"BUTTON`") { Position(40, 64); Size(140, 8); BorderSize(3); BevelSize(3); Font(`"TINY`"); Text(`"Editing (no units)`"); Style(`"ROLLOVER`", `"RADIO`", `"OUTLINE`"); Value(0); UseVar(`"vrv.editor.save.final`"); NotifyParent(`"Button::Select`", `"SaveEditing`"); }"
Add "`tCreateControl(`"SaveFinal`", `"BUTTON`") { Position(200, 64); Size(140, 8); BorderSize(3); BevelSize(3); Font(`"TINY`"); Text(`"Final (Strategy02)`"); Style(`"ROLLOVER`", `"RADIO`", `"OUTLINE`"); Value(1); UseVar(`"vrv.editor.save.final`"); NotifyParent(`"Button::Select`", `"SaveFinal`"); }"
Add "`tCreateControl(`"Stats`", `"STATIC`") { Pos(15, 76); Size(370, 9); Font(`"TINY`"); Text(`"%s`"); UseVar(`"vrv.editor.save.stats`"); JustifyText(`"CENTRE`"); Style(`"TRANSPARENT`"); }"
Add "`tCreateControl(`"Status`", `"STATIC`") { Pos(15, 90); Size(370, 9); Font(`"TINY`"); Text(`"%s`"); UseVar(`"vrv.editor.save.status`"); JustifyText(`"CENTRE`"); Style(`"TRANSPARENT`"); }"
Add "`tCreateControl(`"Hint`", `"STATIC`") { Pos(15, 104); Size(370, 9); Font(`"TINY`"); Text(`"Saved to addon/Missions/Instant/VRV Skirmish/<name>.`"); JustifyText(`"CENTRE`"); Style(`"TRANSPARENT`"); }"
Add "`tCreateControl(`"Save`", `"BUTTON`") { Position(30, 150); Size(100, 8); BorderSize(5); BevelSize(5); Font(`"TINY`"); Text(`"Save map`"); Style(`"ROLLOVER`", `"OUTLINE`"); Cursor(`"Highlight`"); NotifyParent(`"Button::Press`", `"Save`"); }"
Add "`tCreateControl(`"Clear`", `"BUTTON`") { Position(145, 150); Size(100, 8); BorderSize(5); BevelSize(5); Font(`"TINY`"); Text(`"Clear all...`"); Style(`"ROLLOVER`", `"OUTLINE`"); Cursor(`"Highlight`"); NotifyParent(`"Button::Press`", `"Clear`"); }"
Add "`tCreateControl(`"Close`", `"BUTTON`") { Position(260, 150); Size(100, 8); BorderSize(5); BevelSize(5); Font(`"TINY`"); Text(`"Close`"); Style(`"ROLLOVER`", `"OUTLINE`"); Cursor(`"Highlight`"); NotifyParent(`"Button::Press`", `"Close`"); }"
Add "`tOnEvent(`"Save`")", "`t{", "`t`tCmd(`"vrv.editor.save.press 1`");", "`t}"
Add "`tOnEvent(`"Clear`")", "`t{", "`t`tActivate(`"|VrvEditorClear`");", "`t}"
Add "`tOnEvent(`"Close`")", "`t{", "`t`tDeactivate(`"|VrvEditorMapSave`");", "`t}"
Add '}'
Add 'CreateControl("VrvEditorClear", "WINDOW")', '{'
Add "`tColorGroup(`"BackGround`");", "`tGeom(`"HCENTRE`", `"VCENTRE`");", "`tPos(0, 0);", "`tSize(320, 90);", "`tBorderSize(10);", "`tBevelSize(5);", "`tTabSize(260, 10);", "`tTitle(`"Clear the map?`");", "`tTitleFont(`"SMALL`");", "`tStyle(`"OUTLINE`");"
Add "`tCreateControl(`"ClearAsk`", `"STATIC`") { Pos(15, 10); Size(290, 9); Font(`"TINY`"); Text(`"Delete every object on this map?`"); JustifyText(`"CENTRE`"); Style(`"TRANSPARENT`"); }"
Add "`tCreateControl(`"ClearNote`", `"STATIC`") { Pos(15, 22); Size(290, 9); Font(`"TINY`"); Text(`"Ground, textures and paths stay.`"); JustifyText(`"CENTRE`"); Style(`"TRANSPARENT`"); }"
Add "`tCreateControl(`"ClearYes`", `"BUTTON`") { Position(40, 50); Size(100, 8); BorderSize(5); BevelSize(5); Font(`"TINY`"); Text(`"Clear all`"); Style(`"ROLLOVER`", `"OUTLINE`"); Cursor(`"Highlight`"); NotifyParent(`"Button::Press`", `"ClearYes`"); }"
Add "`tCreateControl(`"ClearNo`", `"BUTTON`") { Position(180, 50); Size(100, 8); BorderSize(5); BevelSize(5); Font(`"TINY`"); Text(`"Cancel`"); Style(`"ROLLOVER`", `"OUTLINE`"); Cursor(`"Highlight`"); NotifyParent(`"Button::Press`", `"ClearNo`"); }"
Add "`tOnEvent(`"ClearYes`")", "`t{", "`t`tCmd(`"vrv.editor.clear.press 1`");", "`t`tDeactivate(`"|VrvEditorClear`");", "`t}"
Add "`tOnEvent(`"ClearNo`")", "`t{", "`t`tDeactivate(`"|VrvEditorClear`");", "`t}"
Add '}'

# The live brush's line, under the Height, Color or Texture page's window
# (0, 65, 160 x 425; Texture 140 wide) while the brush paints every slice;
# the DLL shows and hides it.
Add 'CreateControl("VrvEditorLive", "WINDOW")', '{', "`tPos(0, 492);", "`tSize(160, 13);", "`tColorGroup(`"BACKGROUND`");"
Add "`tCreateControl(`"LiveLine`", `"STATIC`") { Pos(5, 2); Size(150, 9); Font(`"TINY`"); Text(`"%s`"); UseVar($(Q $liveVar)); Style(`"TRANSPARENT`"); }"
Add '}'

# T-719: the saved maps under addon, newest first, one Load a row. The
# mission scans them and fills the rows (EditorSaveHost.cpp).
Add 'CreateControl("VrvEditorProjects", "WINDOW")', '{'
Add "`tColorGroup(`"BackGround`");", "`tGeom(`"HCENTRE`", `"VCENTRE`");", "`tPos(0, 0);", "`tSize(430, 196);", "`tBorderSize(10);", "`tBevelSize(5);", "`tTabSize(260, 10);", "`tTitle(`"Your saved maps (VRV)`");", "`tTitleFont(`"SMALL`");", "`tStyle(`"OUTLINE`");"
Add "`tCreateControl(`"ProjectsNote`", `"STATIC`") { Pos(10, 16); Size(410, 9); Font(`"TINY`"); Text(`"Newest first, from your addon folder.`"); JustifyText(`"CENTRE`"); Style(`"TRANSPARENT`"); }"
for ($i = 1; $i -le 10; $i++) {
	$y = 16 + $i * 13
	Add "`tCreateControl(`"ProjectLabel$i`", `"STATIC`") { Pos(14, $y); Size(330, 9); Font(`"TINY`"); Text(`"%s`"); UseVar(`"vrv.editor.projects.row$i`"); Style(`"TRANSPARENT`"); }"
	Add "`tCreateControl(`"ProjectLoad$i`", `"BUTTON`") { Position(350, $y); Size(54, 8); BorderSize(3); BevelSize(3); Font(`"TINY`"); Text(`"Load`"); Style(`"ROLLOVER`", `"OUTLINE`"); Cursor(`"Highlight`"); NotifyParent(`"Button::Press`", `"ProjectLoad$i`"); }"
	Add "`tOnEvent(`"ProjectLoad$i`")", "`t{", "`t`tCmd(`"vrv.editor.projects.press $i`");", "`t}"
}
Add "`tCreateControl(`"ProjectsRefresh`", `"BUTTON`") { Position(14, 172); Size(90, 8); BorderSize(3); BevelSize(3); Font(`"TINY`"); Text(`"Refresh`"); Style(`"ROLLOVER`", `"OUTLINE`"); Cursor(`"Highlight`"); NotifyParent(`"Button::Press`", `"ProjectsRefresh`"); }"
# T-763: paging controls, gap left between Refresh and Close.
Add "`tCreateControl(`"ProjectsPrev`", `"BUTTON`") { Position(108, 172); Size(55, 8); BorderSize(3); BevelSize(3); Font(`"TINY`"); Text(`"< Newer`"); Style(`"ROLLOVER`", `"OUTLINE`"); Cursor(`"Highlight`"); NotifyParent(`"Button::Press`", `"ProjectsPrev`"); }"
Add "`tCreateControl(`"ProjectsNext`", `"BUTTON`") { Position(168, 172); Size(55, 8); BorderSize(3); BevelSize(3); Font(`"TINY`"); Text(`"Older >`"); Style(`"ROLLOVER`", `"OUTLINE`"); Cursor(`"Highlight`"); NotifyParent(`"Button::Press`", `"ProjectsNext`"); }"
Add "`tCreateControl(`"ProjectsPage`", `"STATIC`") { Pos(228, 172); Size(100, 9); Font(`"TINY`"); Text(`"%s`"); UseVar(`"vrv.editor.projects.pageinfo`"); JustifyText(`"CENTRE`"); Style(`"TRANSPARENT`"); }"
Add "`tCreateControl(`"ProjectsClose`", `"BUTTON`") { Position(330, 172); Size(90, 8); BorderSize(3); BevelSize(3); Font(`"TINY`"); Text(`"Close`"); Style(`"ROLLOVER`", `"OUTLINE`"); Cursor(`"Highlight`"); NotifyParent(`"Button::Press`", `"ProjectsClose`"); }"
Add "`tOnEvent(`"ProjectsRefresh`")", "`t{", "`t`tCmd(`"vrv.editor.projects.refresh 1`");", "`t}"
Add "`tOnEvent(`"ProjectsPrev`")", "`t{", "`t`tCmd(`"vrv.editor.projects.prev 1`");", "`t}"
Add "`tOnEvent(`"ProjectsNext`")", "`t{", "`t`tCmd(`"vrv.editor.projects.next 1`");", "`t}"
Add "`tOnEvent(`"ProjectsClose`")", "`t{", "`t`tDeactivate(`"|VrvEditorProjects`");", "`t}"
Add '}'

$text = ($lines -join "`r`n") + "`r`n"
foreach ($c in $text.ToCharArray()) { if ([int]$c -gt 126) { throw "vrv_editor_env.cfg has a non-ASCII character: the game reads ANSI." } }
$open = ([regex]::Matches($text, '\{')).Count; $close = ([regex]::Matches($text, '\}')).Count
if ($open -ne $close) { throw "vrv_editor_env.cfg has unbalanced braces ($open/$close)." }
[IO.File]::WriteAllText((Join-Path $OutDir 'vrv_editor_env.cfg'), $text, [Text.Encoding]::ASCII)
Write-Host "Editor Sun, Light & Fog, Weather, Mirror and Shape windows written to $OutDir"
