<# The map editor's Sun and Light & Fog windows (T-460): vrv_editor_env.cfg is what
New-EditorEnvironment.ps1 writes from EditorEnvironment.h, every variable a control or a
preset uses is made there in its setting's range, the editor's enter and exit files open
and close it, and the package carries it. The DLL's side runs in Test-Preferences. #>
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
Assert ($ranges.Count -eq 15) "EditorEnvironment.h names 15 variables (found $($ranges.Count))."

# Made in the cfg, in range, and nothing else made.
$made = @{}
foreach ($m in [regex]::Matches($cfg, 'CreateInteger\("([^"]+)", (-?\d+)\);\s*SetIntegerRange\("([^"]+)", (-?\d+), (-?\d+)\);')) {
	$v = $m.Groups[1].Value
	Assert ($m.Groups[3].Value -eq $v) "$v gets its own range."
	Assert ($ranges.ContainsKey($v)) "$v is a variable the DLL reads."
	Assert ([int]$m.Groups[4].Value -eq $ranges[$v][0] -and [int]$m.Groups[5].Value -eq $ranges[$v][1]) "$v has the DLL's range."
	Assert ([int]$m.Groups[2].Value -ge $ranges[$v][0] -and [int]$m.Groups[2].Value -le $ranges[$v][1]) "$v starts inside its range."
	$made[$v] = 1
}
foreach ($v in $ranges.Keys) { Assert $made.ContainsKey($v) "the cfg makes $v." }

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

# The tabs: radio buttons on the editor's page, 11 and 12 as the DLL expects; each hides
# the stock windows and the other VRV window.
Assert ($header.Contains('kSUN_PAGE = 11, kAIR_PAGE = 12')) 'the DLL keeps Sun on page 11 and Light & Fog on 12.'
Assert ($cfg -match 'Value\(11\); UseVar\("editor\.page"\); NotifyParent\("Button::Select", "Sun"\)') 'the Sun tab sets page 11.'
Assert ($cfg -match 'Value\(12\); UseVar\("editor\.page"\); NotifyParent\("Button::Select", "Air"\)') 'the Light & Fog tab sets page 12.'
foreach ($tab in @(@('Sun', 'VrvEditorSun', 'VrvEditorAir'), @('Air', 'VrvEditorAir', 'VrvEditorSun'))) {
	$body = [regex]::Match($cfg, '(?s)OnEvent\("' + $tab[0] + '"\)\s*\{(.*?)\}').Groups[1].Value
	foreach ($w in 'EditSaveGame', 'EditHeight', 'EditColor', 'EditTexture', 'EditWater', 'EditEnviron', 'EditObject', 'EditPath', 'EditFog', 'EditSky', 'EditStars', 'EditRain', $tab[2]) {
		Assert ($body.Contains("Deactivate(`"|$w`");")) "the $($tab[0]) tab hides $w."
	}
	Assert ($body.Contains("Activate(`"|$($tab[1])`");")) "the $($tab[0]) tab shows $($tab[1])."
	Assert ($cfg.Contains("CreateControl(`"$($tab[1])`", `"WINDOW`")")) "$($tab[1]) is made."
}

# The editor opens and closes them; the package carries the file.
$enter = [IO.File]::ReadAllText((Join-Path $editor 'bzeditor_enter.cfg'))
$exit = [IO.File]::ReadAllText((Join-Path $editor 'bzeditor_exit.cfg'))
Assert ($enter.Contains('Exec("vrv_editor_env.cfg");') -and $enter.Contains('Cmd("iface.activate VrvEditorTabs");')) 'opening the editor makes and shows the tabs.'
Assert ($enter.IndexOf('Exec("vrv_editor_env.cfg");') -lt $enter.IndexOf('Cmd("iface.activate VrvEditorTabs");')) 'the tabs are made before they are shown.'
foreach ($w in 'VrvEditorSun', 'VrvEditorAir', 'VrvEditorTabs') { Assert ($exit.Contains("Cmd(`"iface.deactivate $w`");")) "closing the editor hides $w." }
$package = [IO.File]::ReadAllText((Join-Path $PSScriptRoot 'Get-PackageData.ps1'))
Assert ($package.Contains("'Data/Config/Editor/vrv_editor_env.cfg'")) 'the package carries vrv_editor_env.cfg.'
Write-Host "PASS: $checks editor Sun and Light & Fog checks."
