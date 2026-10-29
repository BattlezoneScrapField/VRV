<# The objective box's and the scoreboard's switches (T-501): src/shared/HudBoxes.h
executed without the game in the debug and the release build, on the game's
own bzgame_stats.cfg when the game is installed (VRV's copies for the next
start: every part of the StatsPanel under one switch, moved off the screen);
the Esc menu's VRV Screen page and the network game's page switch the
variables the DLL reads and say when it counts; the main menu only names
them; the UI timer and both mission DLLs carry the switches. #>
[CmdletBinding()]
param([string]$Game = $(if ($env:BZCC_DIR) { $env:BZCC_DIR } else { 'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R' }))
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
function Assert([bool]$Ok, [string]$Text) { if (-not $Ok) { throw "FAIL: $Text" }; $script:checks++ }
$checks = 0
$config = Join-Path $Game 'bz2r_res\config\game'
$stockStats = Join-Path $config 'bzgame_stats.cfg'
$haveGame = Test-Path -LiteralPath $stockStats
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-hudboxes-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
	$vcvars = $env:VCVARS
	if (-not $vcvars) {
		$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
		$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
		$vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
	}
	$shared = Join-Path $repo 'src/shared'
	$fixture = Join-Path $PSScriptRoot 'tests/HudBoxesTests.cpp'
	foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
		$exe = Join-Path $work 'hudboxes.exe'; $runner = Join-Path $work 'build.cmd'
		[IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/hudboxes.obj`" `"$fixture`"`r`n", [Text.Encoding]::ASCII)
		& $env:ComSpec /d /c $runner | Out-Host
		if ($LASTEXITCODE) { throw 'HUD boxes fixture did not compile.' }
		if ($haveGame) { & $exe $stockStats 2>&1 | Out-Host } else { & $exe 2>&1 | Out-Host }
		if ($LASTEXITCODE) { throw 'HUD boxes fixture failed.' }
		$parts = @(& $exe parts)
	}
} finally {
	if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-hudboxes-*') { throw 'Unexpected fixture cleanup path.' }
	Remove-Item -LiteralPath $work -Recurse -Force
}
Assert ($parts.Count -eq 21) "the DLL lists its 21 parts ($($parts.Count))."

# Every part of the game's StatsPanel is under one switch: the chat's list and
# its Say: line under the objective box's, the rest the scoreboard.
if ($haveGame) {
	$stats = [IO.File]::ReadAllText($stockStats)
	$panelEnd = $stats.IndexOf('// BATTLEZONE SHELL')
	Assert ($stats.Contains('CreateControl("StatsPanel", "WINDOW")') -and $panelEnd -gt 0) 'bzgame_stats.cfg opens with the StatsPanel.'
	$names = @([regex]::Matches($stats.Substring(0, $panelEnd), '(?m)^\tCreateControl\("(\w+)",') | ForEach-Object { $_.Groups[1].Value })
	Assert ($names.Count -eq $parts.Count) "the StatsPanel has the DLL's $($parts.Count) parts ($($names.Count))."
	foreach ($name in $names) {
		$kind = if ($name -in @('Messages', 'ChatLineIdentifier', 'GameChatEdit')) { 'chat' } else { 'scores' }
		Assert ($parts -contains "$kind $name") "StatsPanel's $name is under the $kind switch."
	}
} else {
	Write-Host "HUD boxes: no game at $Game, the game's own file not compared."
}
# The pages: the variables made, the Screen page's and the network page's
# switches, the main menu's note.
$escape = Join-Path $repo 'mod\Data\Config\Escape'
$heal = [IO.File]::ReadAllText((Join-Path $escape 'vrv_heal_vars.cfg'))
foreach ($var in 'vrv.boxes.objective', 'vrv.boxes.stats') {
	Assert ($heal.Contains("CreateInteger(`"$var`", 1);") -and $heal.Contains("SetIntegerRange(`"$var`", 0, 1);")) "vrv_heal_vars.cfg makes $var, shown by default."
}
$header = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\HudBoxes.h'))
Assert ($header.Contains('kOBJECTIVE_VAR = "vrv.boxes.objective"') -and $header.Contains('kSTATS_VAR = "vrv.boxes.stats"')) 'the DLL reads the pages'' variables.'
$screen = [IO.File]::ReadAllText((Join-Path $escape 'vrv_escape_screen.cfg'))
$aces = [IO.File]::ReadAllText((Join-Path $escape 'vrv_escape_aces.cfg'))
$network = $aces.Substring($aces.IndexOf('CreateControl("VrvEscapeNetwork", "WINDOW")'))
$network = $network.Substring(0, $network.IndexOf('CreateControl("VrvEscapeHover"'))
foreach ($page in @(@{ Name = 'Screen'; Text = $screen; Off = @('ObjectiveOff', 'ScoresOff'); On = @('ObjectiveOn', 'ScoresOn') },
		@{ Name = 'network'; Text = $network; Off = @('ChatOff', 'ScoresOff'); On = @('ChatOn', 'ScoresOn') })) {
	for ($i = 0; $i -lt 2; $i++) {
		$var = @('vrv\.boxes\.objective', 'vrv\.boxes\.stats')[$i]
		foreach ($b in @(@($page.Off[$i], 0), @($page.On[$i], 1))) {
			Assert ([regex]::IsMatch($page.Text, '(?s)CreateControl\("' + $b[0] + '", "BUTTON"\)\s*\{[^{}]*"RADIO"[^{}]*UseVar\("' + $var + '"\);\s*Value\(' + $b[1] + '\);')) "the $($page.Name) page's $($b[0]) sets $var to $($b[1])."
		}
	}
}
# The network page's row: in the gap below the chat list (ends y 141) and
# above the player table (starts y 160), left of Betty, inside the page.
$row = [regex]::Match($network, '(?s)CreateControl\("Boxes", "WINDOW"\)\s*\{\s*(?://[^\r\n]*\r?\n\s*)*Position\((\d+), (\d+)\);\s*Size\((\d+), (\d+)\);')
$betty = [regex]::Match($network, '(?s)CreateControl\("Betty", "WINDOW"\)\s*\{\s*(?://[^\r\n]*\r?\n\s*)*Position\((\d+), (\d+)\);')
Assert ($row.Success -and $betty.Success) 'the network page has the boxes'' row and Betty''s.'
$rowX = [int]$row.Groups[1].Value; $rowY = [int]$row.Groups[2].Value; $rowW = [int]$row.Groups[3].Value
Assert ($rowX -ge 10 -and $rowX + $rowW -le [int]$betty.Groups[1].Value) 'the boxes'' row stays left of Betty, inside the page.'
$rowText = $network.Substring($row.Index)
$rowText = $rowText.Substring(0, $rowText.IndexOf("`n`t}") + 3)
$frames = @()
foreach ($m in [regex]::Matches($rowText, 'CreateControl\("(\w+)", "(STATIC|BUTTON)"\) \{ Position\((\d+), (\d+)\); Size\((\d+), (\d+)\);(?: BorderSize\((\d+)\);)?')) {
	$border = if ($m.Groups[7].Success) { [int]$m.Groups[7].Value } else { 0 }
	$x = [int]$m.Groups[3].Value - $border; $y = $rowY + [int]$m.Groups[4].Value - $border
	$w = [int]$m.Groups[5].Value + 2 * $border; $h = [int]$m.Groups[6].Value + 2 * $border
	Assert ($y -ge 141 -and $y + $h -le 160 -and $x -ge 0 -and $x + $w -le $rowW) "$($m.Groups[1].Value) sits in the gap, inside its row."
	foreach ($f in $frames) {
		Assert ($x -ge $f[0] + $f[2] -or $x + $w -le $f[0]) "$($m.Groups[1].Value) and $($f[3]) are side by side."
	}
	$frames += , @($x, $y, $w, $m.Groups[1].Value)
}
Assert ($frames.Count -eq 6) "the row: two titles, four buttons ($($frames.Count))."
$shell = [IO.File]::ReadAllText((Join-Path $repo 'mod\Data\Config\Shell\vrv_shell_options.cfg'))
$shellScreen = $shell.Substring($shell.IndexOf('CreateControl("VrvShellScreen", "WINDOW")'))
$shellScreen = $shellScreen.Substring(0, $shellScreen.IndexOf('CreateControl("VrvShellJet", "WINDOW")'))
Assert (-not $shellScreen.Contains('vrv.boxes.') -and $shellScreen.Contains('CreateControl("BoxesNote", "STATIC")') -and $shellScreen.Contains('(next start)') -and
	-not $shellScreen.Contains('"BoxesWhen"')) 'the main menu names the switches only (the next mission sets them from the profile).'
Assert ([regex]::IsMatch($screen, 'CreateControl\("BoxesWhen", "STATIC"\) \{ Position\(220, 272\);[^\r\n]*from the next start of the game')) 'the Screen page says the switches count from the next start of the game.'

# The DLL: Begin at a mission's start, Update at every UI tick, both DLLs.
$orders = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\UnitOrders.cpp'))
$refresh = $orders.Substring($orders.IndexOf('void UnitOrders::RefreshEscape(void)'))
$refresh = $refresh.Substring(0, $refresh.IndexOf("`n}") + 2)
$init = $orders.Substring($orders.IndexOf('void UnitOrders::Init(void)'))
Assert ($refresh.Contains('vrv::hudboxes::Update();') -and $refresh.IndexOf('vrv::hudboxes::Update();') -lt $refresh.IndexOf('if(!open) return;')) 'the UI tick takes the switches, the Esc menu shut or open.'
Assert ($init.Substring(0, $init.IndexOf("`n}")).Contains('vrv::hudboxes::Begin();')) 'a mission reads the switches again.'
$build = [IO.File]::ReadAllText((Join-Path $repo 'build.cmd'))
foreach ($dll in 'Strategy02', 'Instant') {
	Assert ([regex]::IsMatch($build, '(?m)^set "SRC_' + $dll + '=%SRC_' + $dll + '%[^"\r\n]*shared\\HudBoxesHost\.cpp')) "$dll.dll builds the switches."
}
Write-Host "PASS: HUD boxes ($checks checks)."
