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
foreach ($m in $codes) {
	$code = [int]$m.Groups[2].Value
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
Assert ($codes.Count - $groups.Count - $slots.Count -eq $expected) "every row has its buttons ($($codes.Count - $groups.Count - $slots.Count) of $expected)."
Assert ($slots.Count -eq 2 * $slotCount) "every slot has its Save and Load ($($slots.Count) of $(2 * $slotCount))."
foreach ($g in ($rows | ForEach-Object Group | Select-Object -Unique)) { Assert $groups.ContainsKey($g) "$g has a Reset." }
Assert ($cfg.Contains('CreateInteger("vrv.hud.press", 0);') -and $cfg.Contains('CreateInteger("vrv.hud.cell", 0);') -and $cfg.Contains('CreateString("vrv.hud.status", "");')) 'the panel makes the variables the DLL reads.'
Assert ($cfg.Contains('Deactivate("|VrvHudTuner");')) 'Close hides the panel.'
# At the HUD's scale a unit is hudScale pixels: no wider than a 1920-pixel
# screen at hudScale 2.5 (the first panel, 990 wide, left it at 2), and no
# two controls on one another.
$size = [regex]::Match($cfg, '(?m)^\tSize\((\d+), (\d+)\);')
$w = [int]$size.Groups[1].Value; $h = [int]$size.Groups[2].Value
Assert ($w -le 760 -and $h -le 345) "the panel fits a 1920 x 1080 screen at hudScale 2.5 ($w x $h)."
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
