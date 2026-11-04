<# The HUD layout panel (T-468): src/shared/HudTuner.h executed without the
game in the debug and the release build, and vrv_hud_tuner.cfg is what
New-HudTuner.ps1 writes from it: every row shows its own variable, every
button's number is a step its row takes or a group's Reset, each group has
its Reset, and the package carries the file. #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
function Assert([bool]$Ok, [string]$Text) { if (-not $Ok) { throw "FAIL: $Text" }; $script:checks++ }
$checks = 0
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-hudtuner-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
	$vcvars = $env:VCVARS
	if (-not $vcvars) {
		$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
		$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
		$vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
	}
	$shared = Join-Path $repo 'src/shared'
	$fixture = Join-Path $PSScriptRoot 'tests/HudTunerTests.cpp'
	foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
		$exe = Join-Path $work 'hudtuner.exe'; $runner = Join-Path $work 'build.cmd'
		[IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/hudtuner.obj`" `"$fixture`"`r`n", [Text.Encoding]::ASCII)
		& $env:ComSpec /d /c $runner | Out-Host
		if ($LASTEXITCODE) { throw 'HUD layout fixture did not compile.' }
		& $exe 2>&1 | Out-Host
		if ($LASTEXITCODE) { throw 'HUD layout fixture failed.' }
		$dllBoxes = @(& $exe boxes)
	}
	& (Join-Path $PSScriptRoot 'New-HudTuner.ps1') -OutDir $work 6>$null | Out-Null
	$fresh = [IO.File]::ReadAllText((Join-Path $work 'vrv_hud_tuner.cfg'))
} finally {
	if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-hudtuner-*') { throw 'Unexpected fixture cleanup path.' }
	Remove-Item -LiteralPath $work -Recurse -Force
}
$cfg = [IO.File]::ReadAllText((Join-Path $repo 'mod\Data\Config\Escape\vrv_hud_tuner.cfg'))
Assert ($cfg -ceq $fresh) 'vrv_hud_tuner.cfg is what New-HudTuner.ps1 writes (run it after changing the script or HudTuner.h).'

$header = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\HudTuner.h'))
$rows = @([regex]::Matches($header, '\{ "([^"]+)", "([^"]+)", "(gameprefs\.[A-Za-z_]+)", (true|false), (-?[\d.]+)f, (-?[\d.]+)f \}') | ForEach-Object {
	[pscustomobject]@{ Group = $_.Groups[1].Value; Var = $_.Groups[3].Value; Integer = $_.Groups[4].Value -eq 'true' } })
$steps = @([regex]::Matches([regex]::Match($header, 'kSTEPS\[kSTEP_COUNT\] = \{([^}]*)\}').Groups[1].Value, '(-?[\d.]+)f') | ForEach-Object { [double]$_.Groups[1].Value })
$reset = [int][regex]::Match($header, 'kRESET_BASE = (\d+)').Groups[1].Value
Assert ($rows.Count -eq 31 -and $steps.Count -eq 10 -and $reset -gt 0) 'HudTuner.h has its rows, steps and Reset base.'
# The game's own variables, as the catalogue of public185 has them.
$catalogue = [IO.File]::ReadAllText((Join-Path $repo 'docs\iface\CATALOGUE.md'))
foreach ($r in $rows) {
	$type = if ($r.Integer) { 'integer' } else { 'float' }
	Assert ($catalogue.Contains("| ``$($r.Var)`` | $type |")) "$($r.Var) is a $type of the game."
	Assert ([regex]::IsMatch($cfg, 'Text\("' + $(if ($r.Integer) { '%d' } else { '%\.2f' }) + '"\); UseVar\("' + [regex]::Escape($r.Var) + '"\)')) "the panel shows $($r.Var) as the game keeps it."
}
# Every press is a step its row takes, sent by its own button.
$codes = [regex]::Matches($cfg, 'OnEvent\("([A-Za-z0-9]+)"\)\s*\{\s*Cmd\("vrv\.hud\.press (\d+)"\);\s*\}')
$groups = @{}
# The layouts kept aside: Save1..N and Load1..N (HudTuner.h kSLOTS).
$slotCount = [int][regex]::Match($header, 'kSLOTS = (\d+)').Groups[1].Value
$slotSave = [int][regex]::Match($header, 'kSLOT_SAVE = (\d+)').Groups[1].Value
$slotLoad = [int][regex]::Match($header, 'kSLOT_LOAD = (\d+)').Groups[1].Value
Assert ($slotCount -ge 1 -and $slotSave -gt $reset -and $slotLoad -gt $slotSave + $slotCount) 'HudTuner.h has its slots past the Resets.'
$slots = @{}
# The cockpit radar's styles (T-500): S0..N, each its code past the slots,
# lit as the keys pick it, its rim in the package.
$styles = @([regex]::Matches($header, '\{ "([^"]+)", "([^"]+)", (\d+), (\d+), (\d+), (nullptr|"([^"]+)") \}') | ForEach-Object {
	[pscustomobject]@{ Name = $_.Groups[1].Value; Label = $_.Groups[2].Value; Rim = $_.Groups[7].Value } })
$styleBase = [int][regex]::Match($header, 'kSTYLE_BASE = (\d+)').Groups[1].Value
Assert ($styles.Count -ge 2 -and $styleBase -gt $slotLoad + $slotCount) 'HudTuner.h has its radar styles past the slots.'
$styleCodes = @{}
# The pages' tabs (T-494): Layout is this panel, the others the settings panel.
$tabBase = [int][regex]::Match($header, 'kTAB_BASE = (\d+)').Groups[1].Value
$pageCount = [int][regex]::Match($header, 'kPAGES = (\d+)').Groups[1].Value
Assert ($pageCount -ge 2 -and $tabBase -gt $styleBase + $styles.Count) 'HudTuner.h has its pages'' tabs past the styles.'
$tabs = @{}
foreach ($m in $codes) {
	$code = [int]$m.Groups[2].Value
	if ($code -eq 52003) {
		Assert ($m.Groups[1].Value -ceq 'HotkeyGuide') 'the mode guide has its own button code.'
		continue
	}
	if ($code -ge $tabBase -and $code -lt $tabBase + $pageCount) {
		$p = $code - $tabBase
		Assert ($m.Groups[1].Value -ceq "T$p") "tab code $code comes from its own button."
		Assert ([regex]::IsMatch($cfg, "CreateControl\(`"T$p`", `"BUTTON`"\) \{[^}]*UseVar\(`"vrv\.prefs\.page`"\); Value\($p\);")) "tab $p lights on its page."
		$tabs[$code] = 1
		continue
	}
	if ($code -ge $styleBase -and $code -lt $styleBase + $styles.Count) {
		$i = $code - $styleBase
		Assert ($m.Groups[1].Value -ceq "S$i") "style code $code comes from its own button."
		Assert ([regex]::IsMatch($cfg, "CreateControl\(`"S$i`", `"BUTTON`"\) \{[^}]*Text\(`"$([regex]::Escape($styles[$i].Label))`"\);[^}]*UseVar\(`"vrv\.hud\.cell`"\); Value\($code\);")) "style $($styles[$i].Name) shows its label and lights when the keys pick it."
		$styleCodes[$code] = 1
		continue
	}
	foreach ($kind in @(@('Save', $slotSave), @('Load', $slotLoad))) {
		if ($code -gt $kind[1] -and $code -le $kind[1] + $slotCount) {
			Assert ($m.Groups[1].Value -ceq "$($kind[0])$($code - $kind[1])") "slot code $code comes from its own $($kind[0]) button."
			$slots[$code] = 1
		}
	}
	if ($slots.ContainsKey($code)) { continue }
	if ($code -ge $reset) {
		$first = $code - $reset
		Assert ($first -lt $rows.Count -and ($first -eq 0 -or $rows[$first - 1].Group -ne $rows[$first].Group)) "Reset $code names a group's first row."
		$groups[$rows[$first].Group] = 1
		continue
	}
	$row = [math]::Floor(($code - 1) / 10); $step = ($code - 1) % 10
	Assert ($row -lt $rows.Count -and (-not $rows[$row].Integer -or [math]::Abs($steps[$step]) -ge 1)) "press $code is a step its row takes."
	Assert ($m.Groups[1].Value -eq "P$code") "press $code comes from its own button."
	Assert ($cfg.Contains("NotifyParent(`"Button::Press`", `"P$code`")")) "button P$code tells the panel."
	Assert ([regex]::IsMatch($cfg, "CreateControl\(`"P$code`", `"BUTTON`"\) \{[^}]*`"RADIO`"[^}]*UseVar\(`"vrv\.hud\.cell`"\); Value\($code\);")) "button P$code lights when the keys pick it."
}
$expected = 0; foreach ($r in $rows) { $expected += if ($r.Integer) { 6 } else { 10 } }
Assert (@($codes | Where-Object { [int]$_.Groups[2].Value -eq 52003 }).Count -eq 1) 'the mode guide has exactly one button.'
Assert ($codes.Count - $groups.Count - $slots.Count - $styleCodes.Count - $tabs.Count - 1 -eq $expected) "every row has its buttons ($($codes.Count - $groups.Count - $slots.Count - $styleCodes.Count - $tabs.Count - 1) of $expected)."
Assert ($tabs.Count -eq $pageCount -and $cfg.Contains('CreateInteger("vrv.prefs.page", 0);')) "every page has its tab ($($tabs.Count) of $pageCount)."
Assert ($styleCodes.Count -eq $styles.Count) "every radar style has its button ($($styleCodes.Count) of $($styles.Count))."
Assert ($cfg.Contains('CreateString("vrv.hud.radarstyle", "");') -and $cfg.Contains('Text("%s"); UseVar("vrv.hud.radarstyle");')) 'the panel shows the style the radar is now.'
$packageText = [IO.File]::ReadAllText((Join-Path $PSScriptRoot 'Get-PackageData.ps1'))
foreach ($s in $styles | Where-Object Rim) {
	$rim = Join-Path $repo "mod\Data\Radar\$($s.Rim)"
	Assert ((Test-Path -LiteralPath $rim) -and $packageText.Contains("'Data/Radar/$($s.Rim)'")) "the package carries $($s.Name)'s rim $($s.Rim)."
	$b = [IO.File]::ReadAllBytes($rim)
	# As the game's own ihrad00.dds: DX10 header, BC1 sRGB (72), 512 x 512, all mipmaps.
	Assert ([Text.Encoding]::ASCII.GetString($b, 0, 4) -eq 'DDS ' -and [Text.Encoding]::ASCII.GetString($b, 84, 4) -eq 'DX10' -and [BitConverter]::ToInt32($b, 128) -eq 72 -and
		[BitConverter]::ToInt32($b, 12) -eq 512 -and [BitConverter]::ToInt32($b, 16) -eq 512 -and [BitConverter]::ToInt32($b, 28) -eq 10) "$($s.Rim) is a rim as the game's own (BC1 sRGB, 512, mipmaps)."
}
$hostCode = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\HudTunerHost.cpp'))
Assert ($hostCode.Contains('fs::path(profile) / L"addon" / kRIM_FOLDER') -and $hostCode.Contains('if(radar) { ProjectRim(nullptr); vrv::gameprefs::ForgetRadarColours(); }') -and $hostCode.Contains('vrv::gameprefs::UseRadarStyle(style);')) 'legacy style picks and Reset keep the HUD-colour radar settings consistent with their projected rim.'
$bootstrap = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\WorkshopBootstrap.cpp'))
Assert ($bootstrap.Contains('{L"VRV Radar",{L"ihrad00.dds",L"ihrad00.dds.tmp"}}')) 'a rim written into the main profile is taken away as a stray file.'
Assert ($slots.Count -eq 2 * $slotCount) "every slot has its Save and Load ($($slots.Count) of $(2 * $slotCount))."
foreach ($g in ($rows | ForEach-Object Group | Select-Object -Unique)) { Assert $groups.ContainsKey($g) "$g has a Reset." }
Assert ($cfg.Contains('CreateInteger("vrv.hud.press", 0);') -and $cfg.Contains('CreateInteger("vrv.hud.cell", 0);') -and $cfg.Contains('CreateString("vrv.hud.status", "");')) 'the panel makes the variables the DLL reads.'
Assert ($cfg.Contains('Deactivate("|VrvHudTuner");')) 'Close hides the panel.'
# At the HUD's scale a unit is hudScale pixels: no wider than a 1920-pixel
# screen at hudScale 2.5 (the first panel, 990 wide, left it at 2), and no
# two controls on one another.
$size = [regex]::Match($cfg, '(?m)^\tSize\((\d+), (\d+)\);')
$w = [int]$size.Groups[1].Value; $h = [int]$size.Groups[2].Value
Assert ($w + 20 -le 854 -and $h + 40 -le 480) "the panel plus border/title fits the native 854 x 480 scale-clamp canvas ($w x $h)."
# A button's box is the frame the game draws, its border outside its Size
# (seen in play: BorderSize 3 laid the steps on one another).
$boxes = @([regex]::Matches($cfg, 'CreateControl\("([^"]+)", "(BUTTON|STATIC)"\) \{ Position\((-?\d+), (-?\d+)\); Size\((\d+), (\d+)\);(?: BorderSize\((\d+)\);)?') | ForEach-Object {
	$b = if ($_.Groups[7].Success) { [int]$_.Groups[7].Value } else { 0 }
	Assert ($_.Groups[2].Value -eq 'STATIC' -or $_.Groups[7].Success) "$($_.Groups[1].Value) gives its border."
	[pscustomobject]@{ Name = $_.Groups[1].Value; Button = $_.Groups[2].Value -eq 'BUTTON'; X = [int]$_.Groups[3].Value - $b; Y = [int]$_.Groups[4].Value - $b; W = [int]$_.Groups[5].Value + 2 * $b; H = [int]$_.Groups[6].Value + 2 * $b } })
Assert ($boxes.Count -gt 300) "the panel's controls are read ($($boxes.Count))."
foreach ($b in $boxes) { Assert ($b.X -ge 0 -and $b.Y -ge 0 -and $b.X + $b.W -le $w -and $b.Y + $b.H -le $h) "$($b.Name) lies inside the panel." }
# The DLL finds a click's button in HudTuner.h's layout: every button of
# the file stands where the DLL looks for it, and no other.
$named = @{}
foreach ($m in $codes) { $named[$m.Groups[1].Value] = [int]$m.Groups[2].Value }
$fileBoxes = @($boxes | Where-Object { $_.Name -eq 'Close' -or $named.ContainsKey($_.Name) } | ForEach-Object {
	$code = if ($_.Name -eq 'Close') { -1 } else { $named[$_.Name] }
	"$code $($_.X) $($_.Y) $($_.W) $($_.H)" } | Sort-Object)
Assert ($dllBoxes.Count -gt 0 -and (($dllBoxes | Sort-Object) -join ';') -ceq ($fileBoxes -join ';')) "the DLL's buttons are the file's ($($dllBoxes.Count) and $($fileBoxes.Count))."
for ($i = 0; $i -lt $boxes.Count; $i++) {
	for ($j = $i + 1; $j -lt $boxes.Count; $j++) {
		$a = $boxes[$i]; $b = $boxes[$j]
		# Two buttons' frames keep a unit between them.
		$gap = if ($a.Button -and $b.Button) { 1 } else { 0 }
		$apart = $a.X + $a.W + $gap -le $b.X -or $b.X + $b.W + $gap -le $a.X -or $a.Y + $a.H + $gap -le $b.Y -or $b.Y + $b.H + $gap -le $a.Y
		if (-not $apart) { Assert $false "$($a.Name) and $($b.Name) overlap." }
	}
}
$package = [IO.File]::ReadAllText((Join-Path $PSScriptRoot 'Get-PackageData.ps1'))
Assert ($package.Contains("'Data/Config/Escape/vrv_hud_tuner.cfg'")) 'the package carries vrv_hud_tuner.cfg.'
Write-Host "PASS: $checks HUD layout panel checks."
& (Join-Path $PSScriptRoot 'Test-SettingsFont.ps1')
