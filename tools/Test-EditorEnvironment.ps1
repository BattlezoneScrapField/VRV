<# The map editor's Sun, Light & Fog (T-460), Weather (T-453), Mirror and Shape (T-469) windows:
vrv_editor_env.cfg is what New-EditorEnvironment.ps1 writes from EditorEnvironment.h and
EditorTerrain.h, every variable a control or a preset uses is made there in its setting's
range, every terrain action has its button, the editor's enter and exit files open and
close it, and the package carries it. The DLL's side runs in Test-Preferences and
Test-Terrain. #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$editor = Join-Path $repo 'mod\Data\Config\Editor'
function Assert([bool]$Ok, [string]$Text) { if (-not $Ok) { throw "FAIL: $Text" }; $script:checks++ }
$checks = 0

$work = Join-Path ([IO.Path]::GetTempPath()) ('VRV-editor-env-' + [guid]::NewGuid().ToString('N'))
try {
	& (Join-Path $PSScriptRoot 'New-EditorEnvironment.ps1') -OutDir $work 6>$null | Out-Null
	$fresh = [IO.File]::ReadAllText((Join-Path $work 'vrv_editor_env.cfg'))
} finally { if (Test-Path -LiteralPath $work) { Remove-Item -LiteralPath $work -Recurse -Force } }
$cfg = [IO.File]::ReadAllText((Join-Path $editor 'vrv_editor_env.cfg'))
Assert ($cfg -ceq $fresh) 'vrv_editor_env.cfg is what New-EditorEnvironment.ps1 writes (run it after changing the script or EditorEnvironment.h).'

# The settings the DLL sends, as the header has them.
$header = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\EditorEnvironment.h'))
$ranges = @{}
foreach ($m in [regex]::Matches($header, '\{ "([a-zA-Z.]+)", \{ ([^}]*) \}, (\d+), (\d+), k[A-Z]+ \}')) {
	foreach ($v in [regex]::Matches($m.Groups[2].Value, '"([^"]+)"')) { $ranges[$v.Groups[1].Value] = @([int]$m.Groups[3].Value, [int]$m.Groups[4].Value) }
}
Assert ($ranges.Count -eq 36) "EditorEnvironment.h names 36 variables (found $($ranges.Count))."
# The Mirror and Shape tabs' variables (EditorTerrain.h kVARS), each with its first value,
# and the text lines the DLL writes.
$terrain = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\EditorTerrain.h'))
$initial = @{}
foreach ($m in [regex]::Matches($terrain, '\{ "(vrv\.editor\.[a-z.]+)", (-?\d+), (-?\d+), (-?\d+) \}')) {
	$v = $m.Groups[1].Value
	Assert (-not $ranges.ContainsKey($v)) "$v is named once."
	$ranges[$v] = @([int]$m.Groups[2].Value, [int]$m.Groups[3].Value)
	$initial[$v] = [int]$m.Groups[4].Value
}
Assert ($initial.Count -eq 16) "EditorTerrain.h names 16 variables (found $($initial.Count))."
Assert ($cfg -match 'UseVar\("vrv\.editor\.sym\.live"\)') 'the Mirror window turns the live brush on and off.'
Assert ($cfg -match 'UseVar\("vrv\.editor\.autosave\.on"\)' -and $cfg -match 'UseVar\("vrv\.editor\.autosave\.minutes"\)' -and $cfg -match 'UseVar\("vrv\.editor\.autosave\.keep"\)') 'the AutoSave window binds on, minutes and keep.'
# SAIHANDOFF XVII: the Portable tab, its export press and its status lines.
$portableHeader = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\PortableMapHost.h'))
$portablePage = [int][regex]::Match($portableHeader, 'kPORTABLE_PAGE = (\d+);').Groups[1].Value
Assert ($portablePage -eq 19) "PortableMapHost.h gives the Portable tab page 19 (found $portablePage)."
Assert ($cfg -match 'CreateControl\("Portable", "BUTTON"\)') 'the editor tab bar has a Portable tab.'
Assert ($cfg -match ('Value\(' + $portablePage + '\); UseVar\("editor\.page"\); NotifyParent\("Button::Select", "Portable"\)')) 'the Portable tab selects its page.'
Assert ($cfg -match 'Activate\("\|VrvEditorPortable"\);') 'the Portable tab shows its window.'
foreach ($v in @('vrv.editor.portable.status', 'vrv.editor.portable.detail', 'vrv.editor.portable.output') + @(1..6 | ForEach-Object { "vrv.editor.portable.dep$_" })) { Assert ($cfg -match ('UseVar\("' + [regex]::Escape($v) + '"\)')) "the Portable window shows $v." }
Assert ($cfg.Contains('OnEvent("PortExport")') -and $cfg.Contains('Cmd("vrv.editor.portable.press 1");')) 'the Portable button presses the export action.'
Assert ($cfg.Contains('Cmd("vrv.editor.portable.press 0");')) 'the cfg puts the export press back to 0.' 
$strings = @([regex]::Match($terrain, 'kSTATUS_VARS\[2\] = \{ "([^"]+)", "([^"]+)" \}').Groups[1, 2].Value) + [regex]::Match($terrain, 'kSOURCE_VAR = "([^"]+)"').Groups[1].Value +
	[regex]::Match($terrain, 'kLIVE_VAR = "([^"]+)"').Groups[1].Value
Assert (@($strings | Where-Object { $_ -like 'vrv.editor.*' }).Count -eq 4) "EditorTerrain.h names 4 text lines ($($strings -join ', '))."
# The Save dialog's own lines and presses (EditorSaveHost.cpp).
$saveStrings = @('vrv.editor.save.name', 'vrv.editor.save.desc', 'vrv.editor.save.author', 'vrv.editor.save.stats', 'vrv.editor.save.status')
$savePresses = @('vrv.editor.save.press', 'vrv.editor.clear.press')
$extraRanges = @{
	'vrv.editor.save.final' = @(0, 1)
	'vrv.editor.pool.press' = @(0, 1)
	'editor.texture.index' = @(0, 63)
	'vrv.editor.snd.hear' = @(0, 1)
	'vrv.editor.snd.press' = @(0, 18)
	'vrv.editor.projects.press' = @(0, 10)
	'vrv.editor.projects.refresh' = @(0, 1)
	'vrv.editor.projects.prev' = @(0, 1)
	'vrv.editor.projects.next' = @(0, 1)
	'vrv.editor.portable.press' = @(0, 1)
}
# T-838: the Sounds tab's sliders, each with SoundPoints.h's range and first value.
$soundHeader = [IO.File]::ReadAllText((Join-Path $PSScriptRoot '..\src\shared\SoundPoints.h'))
$soundNames = @{ VOLUME = 'volume'; RANGE = 'range'; INTERVAL = 'interval'; JITTER = 'jitter'; PITCH = 'pitch'; NEAR = 'near' }
$soundSeen = 0
foreach ($m in [regex]::Matches($soundHeader, 'static const Range k([A-Z]+) = \{ (\d+), (\d+), (\d+) \};')) {
	$v = 'vrv.editor.snd.' + $soundNames[$m.Groups[1].Value]
	$extraRanges[$v] = @([int]$m.Groups[2].Value, [int]$m.Groups[3].Value)
	$initial[$v] = [int]$m.Groups[4].Value
	$soundSeen++
}
Assert ($soundSeen -eq 6) "SoundPoints.h gives the Sounds tab's 6 sliders ($soundSeen)."
$initial['vrv.editor.snd.hear'] = 1
foreach ($k in $extraRanges.Keys) { Assert (-not $ranges.ContainsKey($k)) "$k is an extra editor variable."; $ranges[$k] = $extraRanges[$k] }
$extraStrings = @('vrv.editor.snd.file', 'vrv.editor.snd.status', 'vrv.editor.snd.pageinfo', 'vrv.editor.projects.pageinfo') + @(1..10 | ForEach-Object { "vrv.editor.projects.row$_" }) + @(1..8 | ForEach-Object { "vrv.editor.snd.row$_" }) +
	@('vrv.editor.portable.status', 'vrv.editor.portable.detail', 'vrv.editor.portable.output') + @(1..6 | ForEach-Object { "vrv.editor.portable.dep$_" })
$saveStrings += $extraStrings

# Made in the cfg, in range, and nothing else made.
foreach ($v in $savePresses) { Assert (-not $ranges.ContainsKey($v)) "$v is the Save dialog's own press."; $ranges[$v] = @(0, 1) }
$made = @{}
foreach ($m in [regex]::Matches($cfg, 'CreateInteger\("([^"]+)", (-?\d+)\);\s*SetIntegerRange\("([^"]+)", (-?\d+), (-?\d+)\);')) {
	$v = $m.Groups[1].Value
	Assert ($m.Groups[3].Value -eq $v) "$v gets its own range."
	Assert ($ranges.ContainsKey($v)) "$v is a variable the DLL reads."
	Assert ([int]$m.Groups[4].Value -eq $ranges[$v][0] -and [int]$m.Groups[5].Value -eq $ranges[$v][1]) "$v has the DLL's range."
	Assert ([int]$m.Groups[2].Value -ge $ranges[$v][0] -and [int]$m.Groups[2].Value -le $ranges[$v][1]) "$v starts inside its range."
	if ($initial.ContainsKey($v)) { Assert ([int]$m.Groups[2].Value -eq $initial[$v]) "$v starts at the DLL's $($initial[$v])." }
	$made[$v] = 1
}
foreach ($v in $ranges.Keys) { Assert $made.ContainsKey($v) "the cfg makes $v." }
$texts = [regex]::Matches($cfg, 'CreateString\("([^"]+)", "[^"]*"\);')
Assert ($texts.Count -eq $strings.Count + $saveStrings.Count) "the cfg makes $($strings.Count + $saveStrings.Count) text lines ($($texts.Count))."
foreach ($m in $texts) {
	$v = $m.Groups[1].Value
	Assert (($strings + $saveStrings) -contains $v) "$v is a line the DLL writes."
	$made[$v] = 1
}
# A pressed button stays pressed until the DLL has run it: the file puts it back on each start.
Assert ($cfg.Contains("`nCmd(`"vrv.editor.terrain.action 0`");")) 'the cfg puts the terrain action back to 0.'

# Every variable a control shows or a preset sets is one the cfg made (or the editor's page).
foreach ($m in [regex]::Matches($cfg, 'UseVar\("([^"]+)"\)')) {
	$v = $m.Groups[1].Value
	Assert ($made.ContainsKey($v) -or $v -eq 'editor.page') "UseVar($v) is made here."
}
$presets = [regex]::Matches($cfg, 'Cmd\("(vrv\.editor\.[a-z.]+) (-?\d+)"\)')
Assert ($presets.Count -ge 60) "the presets set VRV's variables ($($presets.Count))."
foreach ($m in $presets) {
	$v = $m.Groups[1].Value; $n = [int]$m.Groups[2].Value
	Assert $made.ContainsKey($v) "a preset's $v is made here."
	Assert ($n -ge $ranges[$v][0] -and $n -le $ranges[$v][1]) "a preset puts $v inside its range ($n)."
}
# The other commands are the stock sun texture command only, with a texture the game has.
$textures = 'coresun', 'dunesun', 'banesun', 'miresun', 'miresun2', 'rendsun', 'titansun', 'godlight1'
foreach ($m in [regex]::Matches($cfg, 'Cmd\("([^"]+)"\)')) {
	$c = $m.Groups[1].Value
	if ($c.StartsWith('vrv.editor.')) { continue }
	Assert ($c -match '^sun\.textureName ([a-z0-9]+)\.tga$' -and $textures -contains $Matches[1]) "Cmd($c) is a known sun texture."
}

# Each terrain action (EditorTerrain.h Action, kNONE = 0 aside) has a button.
$actions = [regex]::Match($terrain, 'enum Action \{([^}]*)\}').Groups[1].Value -split ',' | ForEach-Object { $_.Trim() } | Where-Object { $_ }
Assert ($actions.Count -eq 11 -and $actions[0] -eq 'kNONE') "EditorTerrain.h has 11 actions ($($actions -join ', '))."
Assert ($ranges['vrv.editor.terrain.action'][1] -eq $actions.Count - 1) 'the action variable holds every action.'
$pressed = @{}
foreach ($m in [regex]::Matches($cfg, 'Cmd\("vrv\.editor\.terrain\.action (\d+)"\)')) { $pressed[[int]$m.Groups[1].Value] = 1 }
for ($a = 1; $a -lt $actions.Count; $a++) { Assert $pressed.ContainsKey($a) "a button runs $($actions[$a])." }

# The tabs: radio buttons on the editor's page, 11 to 16 as the DLL expects; each hides
# the stock windows and the other VRV windows.
Assert ($cfg.Contains("SetIntegerRange(`"editor.page`", 0, 31);")) 'the cfg expands editor.page range so tabs >= 15 are not clamped.'
Assert ($header.Contains('kSUN_PAGE = 11, kAIR_PAGE = 12')) 'the DLL keeps Sun on page 11 and Light & Fog on 12.'
Assert ($header.Contains('kWEATHER_PAGE = 15') -and $header.Contains('kWEATHER_WINDOW = "|VrvEditorWeather"')) 'the DLL keeps Weather on page 15 and names its window.'
Assert ($terrain.Contains('kMIRROR_PAGE = 13, kSHAPE_PAGE = 14, kSAVE_PAGE = 16')) 'the DLL keeps Mirror on page 13, Shape on 14 and Save on 16.'
Assert ($terrain.Contains('kMIRROR_WINDOW = "|VrvEditorMirror"') -and $terrain.Contains('kSHAPE_WINDOW = "|VrvEditorShape"') -and $terrain.Contains('kSAVE_WINDOW = "|VrvEditorSave"')) 'the DLL names the Mirror, Shape and Save windows.'
$tabs = @(@('Sun', 11, 'VrvEditorSun'), @('Air', 12, 'VrvEditorAir'), @('Mirror', 13, 'VrvEditorMirror'), @('Shape', 14, 'VrvEditorShape'), @('Weather', 15, 'VrvEditorWeather'), @('Save', 16, 'VrvEditorSave'), @('Sounds', 18, 'VrvEditorSounds'), @('Portable', 19, 'VrvEditorPortable'))
# T-838: the DLL's Sounds page and window (SoundPointsHost.cpp), every press a button.
$soundHost = [IO.File]::ReadAllText((Join-Path $PSScriptRoot '..\src\shared\SoundPointsHost.cpp'))
Assert ($soundHost.Contains('kPAGE = 18') -and $soundHost.Contains('kWINDOW = "VrvEditorSounds"')) 'the DLL keeps Sounds on page 18 and names its window.'
foreach ($n in @(1..9) + @(11..18)) { Assert ($cfg.Contains("Cmd(`"vrv.editor.snd.press $n`");")) "a Sounds button presses $n." }
Assert (-not $cfg.Contains('SndMake')) 'the old sound loop button (T-716) is gone.'
$windows = $tabs | ForEach-Object { $_[2] }
foreach ($tab in $tabs) {
	Assert ($cfg -match ('Value\(' + $tab[1] + '\); UseVar\("editor\.page"\); NotifyParent\("Button::Select", "' + $tab[0] + '"\)')) "the $($tab[0]) tab sets page $($tab[1])."
	$body = [regex]::Match($cfg, '(?s)OnEvent\("' + $tab[0] + '"\)\s*\{(.*?)\}').Groups[1].Value
	foreach ($w in @('EditSaveGame', 'EditHeight', 'EditColor', 'EditTexture', 'EditWater', 'EditEnviron', 'EditObject', 'EditPath', 'EditFog', 'EditSky', 'EditStars', 'EditRain') + @($windows | Where-Object { $_ -ne $tab[2] })) {
		Assert ($body.Contains("Deactivate(`"|$w`");")) "the $($tab[0]) tab hides $w."
	}
	Assert ($body.Contains("Activate(`"|$($tab[2])`");")) "the $($tab[0]) tab shows $($tab[2])."
	Assert ($cfg.Contains("CreateControl(`"$($tab[2])`", `"WINDOW`")")) "$($tab[2]) is made."
}

# Each window's controls lie inside it and apart. A button's or slider's box is
# the frame the game draws, its border outside its Size (seen in play: BorderSize
# 3 and 5 laid the buttons and the tabs on one another); two frames keep a unit
# between them.
$parts = [regex]::Split($cfg, '(?=CreateControl\("[^"]+", "WINDOW"\))')
$windowsSeen = 0
foreach ($part in $parts) {
	$win = [regex]::Match($part, '^CreateControl\("([^"]+)", "WINDOW"\)\s*\{\s*Pos\((\d+), (\d+)\);\s*Size\((\d+), (\d+)\);')
	if (-not $win.Success) { continue }
	$windowsSeen++
	$name = $win.Groups[1].Value; $w = [int]$win.Groups[4].Value; $h = [int]$win.Groups[5].Value
	$controls = @([regex]::Matches($part, 'CreateControl\("([^"]+)", "(BUTTON|STATIC|SLIDER)"\) \{ (?:ColorGroup\("[A-Z]+"\); )?Pos\((-?\d+), (-?\d+)\); Size\((\d+), (\d+)\);(?: BorderSize\((\d+)\);)?') | ForEach-Object {
		$b = if ($_.Groups[7].Success) { [int]$_.Groups[7].Value } else { 0 }
		Assert ($_.Groups[2].Value -eq 'STATIC' -or $_.Groups[7].Success) "$($_.Groups[1].Value) gives its border."
		[pscustomobject]@{ Name = $_.Groups[1].Value; Framed = $_.Groups[2].Value -ne 'STATIC'; X = [int]$_.Groups[3].Value - $b; Y = [int]$_.Groups[4].Value - $b; W = [int]$_.Groups[5].Value + 2 * $b; H = [int]$_.Groups[6].Value + 2 * $b } })
	Assert ($controls.Count -ge 4 -or ($name -eq 'VrvEditorLive' -and $controls.Count -eq 1)) "$name has its controls ($($controls.Count))."
	foreach ($c in $controls) { Assert ($c.X -ge 0 -and $c.Y -ge 0 -and $c.X + $c.W -le $w -and $c.Y + $c.H -le $h) "$($c.Name) lies inside $name." }
	for ($i = 0; $i -lt $controls.Count; $i++) {
		for ($j = $i + 1; $j -lt $controls.Count; $j++) {
			$a = $controls[$i]; $b = $controls[$j]
			$gap = if ($a.Framed -and $b.Framed) { 1 } else { 0 }
			$apart = $a.X + $a.W + $gap -le $b.X -or $b.X + $b.W + $gap -le $a.X -or $a.Y + $a.H + $gap -le $b.Y -or $b.Y + $b.H + $gap -le $a.Y
			Assert $apart "$($a.Name) and $($b.Name) in $name lie apart."
		}
	}
}
Assert ($windowsSeen -eq 10) "the tabs, eight windows and the live brush line are read ($windowsSeen)."
# The live brush's line lies under the Height page's window (0, 65, 160 x 425), the
# DLL shows it (EditorTerrain.h kLIVE_WINDOW).
$liveWindow = [regex]::Match($cfg, 'CreateControl\("VrvEditorLive", "WINDOW"\)\s*\{\s*Pos\((\d+), (\d+)\);\s*Size\((\d+), (\d+)\);')
Assert ($liveWindow.Success -and [int]$liveWindow.Groups[2].Value -ge 490) 'the live brush line lies under the Height window.'
Assert ($terrain.Contains('kLIVE_WINDOW = "|VrvEditorLive"')) 'the DLL names the live brush line.'

# The editor opens and closes them; the package carries the file.
$enter = [IO.File]::ReadAllText((Join-Path $editor 'bzeditor_enter.cfg'))
$exit = [IO.File]::ReadAllText((Join-Path $editor 'bzeditor_exit.cfg'))
Assert ($enter.Contains('Exec("vrv_editor_env.cfg");') -and $enter.Contains('Cmd("iface.activate VrvEditorTabs");')) 'opening the editor makes and shows the tabs.'
Assert ($enter.IndexOf('Exec("vrv_editor_env.cfg");') -lt $enter.IndexOf('Cmd("iface.activate VrvEditorTabs");')) 'the tabs are made before they are shown.'
foreach ($w in @($windows) + 'VrvEditorTabs', 'VrvEditorLive') { Assert ($exit.Contains("Cmd(`"iface.deactivate $w`");")) "closing the editor hides $w." }
$package = [IO.File]::ReadAllText((Join-Path $PSScriptRoot 'Get-PackageData.ps1'))
Assert ($package.Contains("'Data/Config/Editor/vrv_editor_env.cfg'")) 'the package carries vrv_editor_env.cfg.'
Write-Host "PASS: $checks editor Sun, Light & Fog, Weather, Mirror and Shape checks."
