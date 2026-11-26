<# The settings pages of Ctrl+. (T-494): src/shared/GamePrefs.h executed
without the game in the debug and the release build against 2.0.185's own
bzgame_init.cfg (reference\BZCC-2.0.185 next to vrv, else the game's), the
host wired as the HUD layout panel's pages, the inventory of GamePrefs
written from the game's file, and the build carrying the host. #>
[CmdletBinding()]
param([string]$CoreSource)
$ErrorActionPreference = 'Stop'
& (Join-Path $PSScriptRoot 'Test-CameraPreferences.ps1')
$repo = Split-Path $PSScriptRoot -Parent
function Assert([bool]$Ok, [string]$Text) { if (-not $Ok) { throw "FAIL: $Text" }; $script:checks++ }
$checks = 0
$init = Join-Path $repo '..\reference\BZCC-2.0.185\bz2r_res\config\game\bzgame_init.cfg'
if (-not (Test-Path -LiteralPath $init) -and $env:BZCC_DIR) { $init = Join-Path $env:BZCC_DIR 'bz2r_res\config\game\bzgame_init.cfg' }
Assert (Test-Path -LiteralPath $init) "2.0.185's bzgame_init.cfg is there ($init)."
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-gameprefs-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
	$vcvars = $env:VCVARS
	if (-not $vcvars) {
		$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
		$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
		$vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
	}
	$shared = Join-Path $repo 'src/shared'
	$subjectIncludes = "/I`"$shared`""
	if ($CoreSource) {
		$subject = Join-Path $work 'subject'
		New-Item -ItemType Directory -Path $subject | Out-Null
		Copy-Item -LiteralPath $CoreSource -Destination (Join-Path $subject 'GamePrefs.h')
		$subjectIncludes = "/I`"$subject`" $subjectIncludes"
	}
	foreach($fixtureName in @('GamePrefsNativeIncludeTests.cpp','GamePrefsTests.cpp')) {
	$fixture = Join-Path $PSScriptRoot ('tests/'+$fixtureName)
	foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
		$exe = Join-Path $work 'gameprefs.exe'; $runner = Join-Path $work 'build.cmd'
		[IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags $subjectIncludes /Fe:`"$exe`" /Fo:`"$work/gameprefs.obj`" `"$fixture`"`r`n", [Text.Encoding]::ASCII)
		& $env:ComSpec /d /c $runner | Out-Host
		if ($LASTEXITCODE) { throw 'Settings pages fixture did not compile.' }
		& $exe $init (Join-Path $repo 'mod/Data/Config/Shell/vrv_shell_prefs.cfg') (Join-Path (Split-Path $init -Parent) 'bzgame_scrap.cfg') (Join-Path $repo 'mod/Data/Config/Shell/vrv_shell_colors.cfg') 2>&1 | Out-Host
		if ($LASTEXITCODE) { throw 'Settings pages fixture failed.' }
	}
	}
} finally {
	if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-gameprefs-*') { throw 'Unexpected fixture cleanup path.' }
	Remove-Item -LiteralPath $work -Recurse -Force
}
$build = [IO.File]::ReadAllText((Join-Path $repo 'build.cmd'))
Assert (([regex]::Matches($build, [regex]::Escape('shared\HudTunerHost.cpp shared\GamePrefsHost.cpp'))).Count -eq 2) 'Strategy02 and Instant build the settings pages.'
$tuner = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\HudTunerHost.cpp'))
Assert ($tuner.Contains('vrv::gameprefs::Restore();') -and $tuner.Contains('vrv::gameprefs::Show(page)') -and $tuner.Contains('Go(s, vrv::gameprefs::Tick());') -and
	$tuner.Contains('if(const int tab = TabOf(code); tab >= 0)')) 'the HUD layout panel shows the pages, its tabs ask for them and the pages restore the player''s settings.'
$prefsHost = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\GamePrefsHost.cpp'))
Assert ($prefsHost.Contains('ApplyRaceProfiles(s);') -and $prefsHost.Contains('RenderRaceReticlePreview(') -and
	$prefsHost.Contains('RenderRaceCursorPreview(') -and $prefsHost.Contains('RenderRaceFontPreview(') -and
	$prefsHost.Contains('CopyCurrentFontsToRace(race)') -and $prefsHost.Contains('s.mine[ValueKey(s.mine, kLINES[line].key)] = value;')) 'Races host wires live previews, per-race radar routing, crosshair/cursor, extras and fonts.'
foreach ($panel in @($prefsHost, $tuner)) {
	# T-513: a status text of 128 characters ended the game; one place sets it, through Fit.
	Assert (([regex]::Matches($panel, [regex]::Escape('IFace_SetString(kSTATUS_VAR,'))).Count -eq 1 -and
		$panel.Contains('IFace_SetString(kSTATUS_VAR, vrv::iface::Fit(text).c_str());')) 'a panel''s status line is set in one place, as IFaceText.h fits it.'
}
$boot = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\WorkshopBootstrap.cpp'))
Assert ($boot.Contains('projected.emplace(vrv::gameprefs::kPANEL_FILE,vrv::gameprefs::PanelCfg({},{},vrv::fonttool::OwnFont()));') -and $boot.Contains('projected.emplace(kPREFS_MOUNT,')) 'the mission''s runtime files carry the panel (in the Font Tool''s readable font, T-629) and its preview''s mount file.'
Assert ($boot.Contains('text=std::string(vrv::gameprefs::kCOLOUR_STREAM)+" // VRV\r\n"+text;') -and $boot.Contains('MountColours();')) 'the main menu and a mission''s end make the colour stream for the next mission.'
$extras = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\ExtrasHost.cpp'))
Assert (([regex]::Matches($extras, [regex]::Escape('vrv::gameprefs::Refresh();'))).Count -eq 3) 'a change of the Extras makes the colours'' file again over the next start''s game file.'
$orders = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\UnitOrders.cpp'))
Assert ($orders.Contains('keys.pageUp = held(kVK_PRIOR);') -and $orders.Contains('keys.pageDown = held(kVK_NEXT);')) 'Page Up and Page Down reach the panel.'
# The inventory: every setting of the game's GamePrefs.ini, what VRV offers.
$ini = Join-Path (Split-Path $init -Parent) '..\GamePrefs.ini'
$doc = Join-Path $repo 'docs\iface\GAMEPREFS.md'
$before = [IO.File]::ReadAllText($doc)
& python -I (Join-Path $PSScriptRoot 'Get-GamePrefs.py') $ini $repo | Out-Host
if ($LASTEXITCODE) { throw 'Get-GamePrefs.py failed.' }
$after = [IO.File]::ReadAllText($doc)
Assert ($before -ceq $after) 'docs\iface\GAMEPREFS.md is what Get-GamePrefs.py writes (run it after changing GamePrefs.h).'
Assert ($after.Contains('**248 settings**') -and $after.Contains('| `ShowFPS` | `false` | bool |  | Ctrl+. Show FPS, from the next start |') -and
	$after.Contains('| `MaxVisibility` | `99999.0` | float | `gameprefs.MaxVisibility` | Ctrl+. Visibility m, at once |')) 'the inventory names the settings VRV offers and how.'
Write-Host "PASS: $checks settings pages checks."
