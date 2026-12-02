<# The extras (T-497): src/shared/Extras.h executed without the game in the
debug and the release build; the mods' sources in extras\ build into exactly
the files the item carries and their list (tools/New-Extras.ps1), and
extras\SOURCES.md records each source; the DLL reads the list; Basic Cursor's
arrow sits on the 2.0.185 cursor's hotspot in every frame, Old Icons keep
their pixels; the package lists them; the Esc menu's VRV Extras page, opened
from VRV Screen, has a row of radio buttons a switch and resets to the game's
own; the DLL carries the page and the copies into the profile. #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
& (Join-Path $PSScriptRoot 'Test-MonoSounds.ps1') -SourceRoot $repo
function Assert([bool]$Ok, [string]$Text) { if (-not $Ok) { throw "FAIL: $Text" }; $script:checks++ }
$checks = 0
$data = Join-Path $repo 'mod\Data\Extras'
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-extras-test-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
	$vcvars = $env:VCVARS
	if (-not $vcvars) {
		$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
		$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
		$vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
	}
	$shared = Join-Path $repo 'src/shared'
	$fixture = Join-Path $PSScriptRoot 'tests/ExtrasTests.cpp'
	foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
		$exe = Join-Path $work 'extras.exe'; $runner = Join-Path $work 'build.cmd'
		[IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/extras.obj`" `"$fixture`"`r`n", [Text.Encoding]::ASCII)
		& $env:ComSpec /d /c $runner | Out-Host
		if ($LASTEXITCODE) { throw 'Extras fixture did not compile.' }
		& $exe 2>&1 | Out-Host
		if ($LASTEXITCODE) { throw 'Extras fixture failed.' }
		$list = @(& $exe list (Join-Path $data 'vrv_extras.txt'))
		if ($LASTEXITCODE) { throw 'The DLL does not read VRV''s list.' }
	}
	$switches = @($list | Where-Object { $_ -like 'switch *' } | ForEach-Object { $p = $_.Split(' '); [pscustomobject]@{ Name = $p[1]; Choices = [int]$p[2] } })
	$files = @($list | Where-Object { $_ -like 'file *' } | ForEach-Object { $p = $_.Split(' '); [pscustomobject]@{ Switch = $p[1]; Choice = [int]$p[2]; Game = $p[3]; Item = $p[4]; Size = [long]$p[5] } })
	Assert ($switches.Count -eq 7 -and $files.Count -gt 0) "the DLL lists its switches and reads VRV's list ($($switches.Count), $($files.Count))."
	$listText = [IO.File]::ReadAllText((Join-Path $data 'vrv_extras.txt'))
	Assert ($files.Count -eq ($listText.Split("`n").Count - 2)) 'the DLL reads every line of VRV''s list.'

	# The sources build into exactly the item's files.
	$built = Join-Path $work 'built'
	& (Join-Path $PSScriptRoot 'New-Extras.ps1') -OutDir $built | Out-Host
	$items = @(Get-ChildItem -LiteralPath $data -File)
	Assert ($items.Count -eq @(Get-ChildItem -LiteralPath $built -File).Count) 'the sources build the item''s files, no other.'
	foreach ($item in $items) {
		$other = Join-Path $built $item.Name
		Assert ((Test-Path -LiteralPath $other) -and (Get-FileHash -LiteralPath $item.FullName).Hash -eq (Get-FileHash -LiteralPath $other).Hash) "$($item.Name) is what its source builds."
	}
	$copies = @($files | Where-Object { $_.Item -ne 'silent' })
	Assert ($items.Count -eq $copies.Count + 1) 'mod\Data\Extras holds the list and its copies only.'
	foreach ($f in $copies) {
		Assert ($f.Item -cmatch '^vac34_ex_[a-z]+_[A-Za-z0-9_.-]+$' -and (Test-Path -LiteralPath (Join-Path $data $f.Item))) "the item carries $($f.Item), under a name of its own."
	}
	foreach ($s in $switches) {
		$seen = @{}
		for ($c = 1; $c -lt $s.Choices; $c++) {
			$mine = @($files | Where-Object { $_.Switch -eq $s.Name -and $_.Choice -eq $c })
			# BZ2 Effects (T-663) copies nothing: a mission start projects it (Bz2ClassicHost.cpp).
			Assert ($mine.Count -gt 0 -or $s.Name -eq 'classicfx') "$($s.Name) $c has files."
			foreach ($f in $mine) {
				Assert (-not $seen.ContainsKey("$c $($f.Game.ToLowerInvariant())")) "$($s.Name) $c names $($f.Game) once."
				$seen["$c $($f.Game.ToLowerInvariant())"] = $true
			}
		}
	}
	Assert (@($files | Where-Object { $_.Switch -notin $switches.Name }).Count -eq 0) 'the list names the DLL''s switches only.'

	# Less Sound: preserve duration/rate/bit depth, with mono channel layout.
	$silent = @(Get-Content -LiteralPath (Join-Path $repo 'extras\less_sound\silent.txt') | Where-Object { $_ -and $_ -notmatch '^#' })
	$written = @($files | Where-Object { $_.Item -eq 'silent' })
	Assert ($silent.Count -eq 477 -and $written.Count -eq 477) "Less Sound's 477 silent sounds are VRV's to write ($($written.Count))."
	foreach ($line in $silent) {
		$p = $line.Split(' ')
		$f = $written | Where-Object { $_.Game -ceq $p[0] }
		Assert ($f -and $f.Size -eq 44 + [long]$p[4] -and $listText.Contains("lesssound 1 $($p[0]) silent $($p[1]) $($p[2]) $($p[3]) $($p[4])`n")) "VRV writes $($p[0]) as published: $($p[1]) channel(s), $($p[2]) Hz, $($p[3]) bits, $($p[4]) bytes."
	}
	Assert (@($files | Where-Object { $_.Switch -eq 'lesssound' -and $_.Item -ne 'silent' }).Count -eq 35) 'Less Sound carries its 35 sounds with sound in them.'

	# Basic Cursor: 4 x 4 frames of 32 x 32, the arrow's tip on the hotspot 5, 10.
	$cursor = [IO.File]::ReadAllBytes((Join-Path $data 'vac34_ex_cursor_cursor.dds'))
	Assert ([BitConverter]::ToInt32($cursor, 12) -eq 128 -and [BitConverter]::ToInt32($cursor, 16) -eq 128 -and [Text.Encoding]::ASCII.GetString($cursor, 84, 4) -eq 'DX10' -and [BitConverter]::ToInt32($cursor, 128) -eq 28) 'the cursor is a 128 x 128 R8G8B8A8_UNORM sheet, as the game''s cursor.dds.'
	function Alpha([int]$X, [int]$Y) { $cursor[148 + ($Y * 128 + $X) * 4 + 3] }
	for ($cell = 0; $cell -lt 16; $cell++) {
		$x = ($cell % 4) * 32; $y = [math]::Floor($cell / 4) * 32
		Assert ((Alpha ($x + 5) ($y + 10)) -gt 0 -and (Alpha ($x + 4) ($y + 10)) -eq 0 -and (Alpha ($x + 5) ($y + 9)) -eq 0 -and (Alpha ($x + 4) ($y + 9)) -eq 0) "the arrow's tip is on the hotspot in frame $cell."
	}
	Assert (@($files | Where-Object { $_.Switch -eq 'cursor' -and $_.Game -ceq 'cursor.dds' }).Count -eq 1) 'Basic Cursor takes the place of the game''s cursor.dds.'

	# Old Icons: as DDS under the game's names, each pixel as the TGA has it.
	$tga = [IO.File]::ReadAllBytes((Join-Path $repo 'extras\old_icons\icon_ivtank.tga'))
	$dds = [IO.File]::ReadAllBytes((Join-Path $data 'vac34_ex_old_icon_ivtank.dds'))
	$width = $tga[12] + 256 * $tga[13]; $height = $tga[14] + 256 * $tga[15]
	Assert ([BitConverter]::ToInt32($dds, 12) -eq $height -and [BitConverter]::ToInt32($dds, 16) -eq $width -and [BitConverter]::ToInt32($dds, 128) -eq 28 -and [BitConverter]::ToInt32($dds, 28) -eq 7) 'the old icon is a 64 x 64 R8G8B8A8_UNORM DDS with every mip.'
	$top = ($tga[17] -band 0x20) -ne 0
	$same = $true
	for ($y = 0; $y -lt $height -and $same; $y++) {
		for ($x = 0; $x -lt $width; $x++) {
			$from = 18 + $tga[0] + ((($(if ($top) { $y } else { $height - 1 - $y })) * $width) + $x) * 4; $to = 148 + ($y * $width + $x) * 4
			if ($dds[$to] -ne $tga[$from + 2] -or $dds[$to + 1] -ne $tga[$from + 1] -or $dds[$to + 2] -ne $tga[$from] -or $dds[$to + 3] -ne $tga[$from + 3]) { $same = $false; break }
		}
	}
	Assert $same 'the old icon keeps the TGA''s pixels.'
	foreach ($c in 1..3) { Assert (@($files | Where-Object { $_.Switch -eq 'icons' -and $_.Choice -eq $c -and $_.Game -cmatch '^icon_[a-z0-9_]+\.dds$' }).Count -eq @($files | Where-Object { $_.Switch -eq 'icons' -and $_.Choice -eq $c }).Count) "icons $c take the game's icon_<unit>.dds names." }

	# BZ1 User Interface (T-496): every file of extras\bzui recorded in
	# extras\bzui.tsv, as published or as fixed for 2.0.185; first in the list,
	# so a small switch's file of the same name takes its place.
	$bzui = Join-Path $repo 'extras\bzui'
	$record = @(Get-Content -LiteralPath (Join-Path $repo 'extras\bzui.tsv') | Select-Object -Skip 1 | ForEach-Object { $p = $_.Split("`t"); [pscustomobject]@{ Path = $p[0]; Published = $p[1]; Carried = $p[2]; How = $p[3] } })
	$carried = @(Get-ChildItem -LiteralPath $bzui -File -Recurse)
	Assert ($record.Count -eq 595 -and $carried.Count -eq @($record | Where-Object { $_.Carried -ne '-' }).Count) "extras\bzui.tsv records BZui's 595 published files, $($carried.Count) of them carried."
	foreach ($file in $carried) {
		$rel = $file.FullName.Substring($bzui.Length + 1).Replace('\', '/')
		$r = $record | Where-Object { $_.Path -ceq $rel }
		Assert ($r -and $r.Carried -eq (Get-FileHash -LiteralPath $file.FullName -Algorithm SHA256).Hash.ToLowerInvariant()) "extras\bzui.tsv records $rel as carried."
		if ($r -and $r.How -eq 'as published') { Assert ($r.Carried -eq $r.Published) "$rel is as published." }
	}
	foreach ($r in $record | Where-Object { $_.Carried -eq '-' }) { Assert ($r.How -like 'left out: *' -and -not (Test-Path -LiteralPath (Join-Path $bzui $r.Path))) "$($r.Path): $($r.How)." }
	$bzuiCfg = @($carried | Where-Object Extension -eq '.cfg')
	foreach ($file in $bzuiCfg) {
		$t = [IO.File]::ReadAllText($file.FullName)
		Assert (-not $t.Contains('control.base.health')) "$($file.Name) uses no 2.0.206 base health variable (Internal exception in 2.0.185)."
		Assert (-not [regex]::IsMatch($t, '(?m)^\s*KeyName\(')) "$($file.Name) runs no KeyName() (2.0.206 only)."
	}
	$init = [IO.File]::ReadAllText((Join-Path $bzui 'config\bzgame_init.cfg'))
	Assert (-not [regex]::IsMatch($init, '(?m)^Cmd\("gameprefs\.(Play_CockpitRadar(Dist|Near|Far|FOV|Angle|CameraWidth|CameraHeight)|TargetViewXDiff 1428)')) 'BZui''s bzgame_init.cfg sets no 2.0.206 radar camera and no target view off the screen.'
	Assert ($init.Contains('Exec("bzgame_init_color.cfg");') -and (Test-Path -LiteralPath (Join-Path $bzui 'config\bzgame_init_color.cfg'))) 'BZui''s bzgame_init.cfg runs its own colours, which VRV carries.'
	$keys = [IO.File]::ReadAllText((Join-Path $bzui 'config\bzgame_keys.cfg'))
	Assert ($keys.Contains('Bind("+ctrl R", "playback.restart");') -and $keys.Contains('Bind("+ctrl P", "playback.stop");')) 'BZui''s keys keep 2.0.185''s playback keys.'
	# BZui changed 2.0.185's multiplayer game pages in comments only: the
	# game reads its own, and the item holds no studio header (T-496).
	$st = $record | Where-Object { $_.Path -ceq 'config/bzshell_multi_st.cfg' }
	Assert ($st -and $st.How -ceq 'left out: the game''s own but for comments and blank lines') 'BZui''s strategy page is the game''s own: left to it.'
	& (Join-Path $PSScriptRoot 'Test-Publishable.ps1') -Path $bzui | Out-Null
	Assert ($LASTEXITCODE -eq 0) 'extras\bzui holds nothing VRV may not publish.'
	# BZui's command panel keeps VRV's rows: its own rows sit at fixed
	# places, which RuntimeData.h ProjectCommand puts VRV's on.
	$command = [IO.File]::ReadAllText((Join-Path $bzui 'config\bzgame_command.cfg'))
	Assert ([regex]::IsMatch($command, 'DefineControlType\("CommandPanelButton", "BUTTON"\)\s*\{\s*Size\(\d+, \d+\);') -and $command.Contains('DefineControlType("CommandPanelItemBG_RightCap"')) 'BZui''s command panel has the row size and right cap VRV''s rows take.'
	foreach ($key in 0..9) { Assert ([regex]::IsMatch($command, "CreateControl\(`"Command$key`", `"CommandPanelButton`"\)\s*\{\s*Pos\(\d+, \d+\);")) "BZui's command row $key sits at a fixed place." }
	$option = [IO.File]::ReadAllText((Join-Path $bzui 'config\bzshell_multi_option.cfg'))
	Assert ($option.Contains('ColorGroup("UIPANELBUTTON");') -and -not $option.Contains('"ChatTeam"')) 'BZui''s multiplayer options: BZui''s colours on 2.0.185''s page (no team chat).'
	foreach ($own in 'bzshell.cfg', 'bzshell_instant.cfg', 'bzshell_multi_warn_unit.cfg', 'bzshell_option.cfg') {
		Assert (@($files | Where-Object { $_.Game -ieq $own }).Count -eq 0) "no switch takes the place of VRV's own $own."
	}
	Assert ($files[0].Switch -eq 'bzui' -and $files[0].Choice -eq 1 -and @($files | Where-Object { $_.Switch -eq 'bzui' -and $_.Choice -eq 1 }).Count -eq $carried.Count) 'BZ1 User Interface comes first in the list, every carried file.'
	$firstOther = [array]::FindIndex([object[]]$files, [Predicate[object]]{ param($f) -not ($f.Switch -eq 'bzui' -and $f.Choice -eq 1) })
	Assert (@($files | Select-Object -Skip $firstOther | Where-Object { $_.Switch -eq 'bzui' -and $_.Choice -eq 1 }).Count -eq 0) 'no BZui file after a small switch''s: theirs win a name.'

	# Mirrored UI (T-504): the BZ1 User Interface switch's third choice, every
	# published file recorded in extras\mirrored.tsv and carried, as published
	# or fixed for 2.0.185; last in the list, so its weapon panel wins
	# Horizontal Gauge's.
	$mirrored = Join-Path $repo 'extras\mirrored'
	$mirrorRecord = @(Get-Content -LiteralPath (Join-Path $repo 'extras\mirrored.tsv') | Select-Object -Skip 1 | ForEach-Object { $p = $_.Split("`t"); [pscustomobject]@{ Path = $p[0]; Published = $p[1]; Carried = $p[2]; How = $p[3] } })
	$mirrorCarried = @(Get-ChildItem -LiteralPath $mirrored -File -Recurse)
	Assert ($mirrorRecord.Count -eq 10 -and $mirrorCarried.Count -eq 10) "extras\mirrored.tsv records Mirrored UI's 10 published files, all carried ($($mirrorCarried.Count))."
	foreach ($file in $mirrorCarried) {
		$rel = $file.FullName.Substring($mirrored.Length + 1).Replace('\', '/')
		$r = $mirrorRecord | Where-Object { $_.Path -ceq $rel }
		Assert ($r -and $r.Carried -eq (Get-FileHash -LiteralPath $file.FullName -Algorithm SHA256).Hash.ToLowerInvariant()) "extras\mirrored.tsv records $rel as carried."
		if ($r -and $r.How -eq 'as published') { Assert ($r.Carried -eq $r.Published) "$rel is as published." }
		if ($file.Extension -eq '.cfg') {
			$t = [IO.File]::ReadAllText($file.FullName)
			Assert (-not $t.Contains('control.base.health') -and -not [regex]::IsMatch($t, 'Exec\("bzgame_init_')) "Mirrored UI's $($file.Name) uses no 2.0.206 base health variable and runs no 2.0.206 init file."
		}
	}
	$mirrorInit = [IO.File]::ReadAllText((Join-Path $mirrored 'config\bzgame_init.cfg'))
	foreach ($radar in 'Play_MapRadar', 'Play_CockpitRadar') { Assert ($mirrorInit.Contains("Cmd(`"gameprefs.$($radar)XMult 1.0`");")) "Mirrored UI's $radar stands at the right edge at every HUD scale." }
	Assert (-not [regex]::IsMatch($mirrorInit, 'Cmd\("gameprefs\.\w+XDiff 930"\);') -and $mirrorInit.Contains('ConfigureCursors()') -and $mirrorInit.Contains('CreateFontRedux("TINY", "ds");')) 'Mirrored UI''s bzgame_init.cfg is 2.0.185''s own (its cursors and fonts), its radars not at XDiff 930.'
	$mirrorCommand = [IO.File]::ReadAllText((Join-Path $mirrored 'config\bzgame_command.cfg'))
	Assert ([regex]::IsMatch($mirrorCommand, 'CreateControl\("CommandPanel", "STATIC"\)\s*\{\s*Pos\(0, 86\);\s*Geom\("RIGHT"\);') -and $mirrorCommand.Contains('OnEvent("PressCommand0")')) 'Mirrored UI''s command menu is the game''s at the right edge, where RuntimeData.h RightRows puts VRV''s rows.'
	$mirrorWeapon = [IO.File]::ReadAllText((Join-Path $mirrored 'config\bzgame_weapon.cfg'))
	Assert ($mirrorWeapon.Contains('Geom("HCENTRE", "BOTTOM");') -and $mirrorWeapon.Contains('Size(-128, 5);') -and $mirrorWeapon.Contains('Size(128, 5);')) 'Mirrored UI''s hull and ammo lie at the bottom''s middle, where GaugeHud.h puts VRV''s bands.'
	& (Join-Path $PSScriptRoot 'Test-Publishable.ps1') -Path $mirrored | Out-Null
	Assert ($LASTEXITCODE -eq 0) 'extras\mirrored holds nothing VRV may not publish.'
	$mine = @($files | Where-Object { $_.Switch -eq 'bzui' -and $_.Choice -eq 2 })
	Assert ($mine.Count -eq 10 -and [array]::FindIndex([object[]]$files, [Predicate[object]]{ param($f) $f.Switch -eq 'bzui' -and $f.Choice -eq 2 }) -eq $files.Count - 10) 'Mirrored UI comes last in the list, every carried file.'

	# The carried sources and their original publication (extras\SOURCES.md).
	$sources = [IO.File]::ReadAllText((Join-Path $repo 'extras\SOURCES.md')).Replace("`r`n", "`n")
	# A folder a mod; previews holds the page's cards' pictures (FOLDER.md).
	foreach ($folder in Get-ChildItem -LiteralPath (Join-Path $repo 'extras') -Directory | Where-Object { $_.Name -cne 'previews' }) {
		$at = $sources.IndexOf("`n## $($folder.Name)`n")
		Assert ($at -ge 0) "extras\SOURCES.md records $($folder.Name)."
		$section = $sources.Substring($at + 1)
		$next = $section.IndexOf("`n## ")
		if ($next -ge 0) { $section = $section.Substring(0, $next) }
		Assert ([regex]::IsMatch($section, 'Workshop \d{10}\.')) "extras\SOURCES.md names $($folder.Name)'s Workshop item."
		foreach ($file in Get-ChildItem -LiteralPath $folder.FullName -File | Where-Object { $_.Name -cne 'silent.txt' }) {
			$hash = (Get-FileHash -LiteralPath $file.FullName -Algorithm SHA256).Hash.ToLowerInvariant().Substring(0, 12)
			Assert ([regex]::IsMatch($section, "(?m)^\| $([regex]::Escape($file.Name)) \| ``[^``]+`` \| ``$hash`` \| $($file.Length) \|$")) "extras\SOURCES.md records $($folder.Name)\$($file.Name) as carried ($hash)."
		}
	}
	foreach ($not in 'Color Scheme Ash Protocol', 'Mirrored UI No Chat No Stats', 'NO CHAT', 'Grey Radar', 'BZui') { Assert ($sources.Contains($not)) "extras\SOURCES.md says why $not is not offered." }

	$package = @(& (Join-Path $PSScriptRoot 'Get-PackageData.ps1') | ForEach-Object { $_.Relative })
	foreach ($f in $items) { Assert ($package -contains "Data/Extras/$($f.Name)") "the package carries $($f.Name)." }
	Assert ($package -contains 'Data/Config/Escape/vrv_escape_extras.cfg') 'the package carries the VRV Extras page.'
} finally {
	if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-extras-test-*') { throw 'Unexpected fixture cleanup path.' }
	Remove-Item -LiteralPath $work -Recurse -Force
}

# The page (T-495): cards with the mods' Workshop pictures on pages a tab
# each, a card's radio buttons a choice of a switch (every choice has its
# card), the radar styles' and the boxes' cards, the crosshair page's;
# Reset to default, back to VRV Screen and Play; VRV Screen opens it, the
# main menu's copy of VRV Screen has no mission DLL to open it.
$escape = Join-Path $repo 'mod\Data\Config\Escape'
$page = [IO.File]::ReadAllText((Join-Path $escape 'vrv_escape_extras.cfg'))
Assert ($page.Contains('CreateControl("VrvEscapeExtras", "WINDOW")') -and $page.Contains('Title("VRV Extras");') -and $page.Contains('CreateControl("Extras", "WINDOW")')) 'the page is VrvEscapeExtras, VRV Extras.'
$extrasHeader = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\Extras.h'))
$pageCount = [int][regex]::Match($extrasHeader, 'kPAGE_COUNT = (\d+);').Groups[1].Value
Assert ($pageCount -ge 2 -and $extrasHeader.Contains('kPAGE_VAR = "vrv.extras.page"')) 'Extras.h names the pages and their variable.'
for ($p = 0; $p -lt $pageCount; $p++) {
	Assert ([regex]::IsMatch($page, '(?s)CreateControl\("Tab' + $p + '", "BUTTON"\)\s*\{[^{}]*"RADIO"[^{}]*UseVar\("vrv\.extras\.page"\);\s*Value\(' + $p + '\);')) "the tab $p shows page $p."
	Assert ($page.Contains("CreateControl(`"Page$p`", `"WINDOW`")") -and $page.Contains("} // Page$p")) "the page has its cards' page $p."
}
Assert (-not $page.Contains("CreateControl(`"Page$pageCount`"")) 'no page without its tab.'
# A card's On or Off: its variable and value, on one line.
function CardPicks([string]$Var, [int]$Value) { [regex]::IsMatch($page, '(?m)CreateControl\("Card\d+(On|Off)", "BUTTON"\) \{[^\r\n]*"RADIO"[^\r\n]*UseVar\("' + [regex]::Escape($Var) + '"\); Value\(' + $Value + '\);') }
foreach ($s in $switches) {
	Assert (CardPicks "vrv.extras.$($s.Name)" 0) "a card puts $($s.Name) back to the game's own."
	for ($c = 1; $c -lt $s.Choices; $c++) { Assert (CardPicks "vrv.extras.$($s.Name)" $c) "a card picks $($s.Name) $c." }
}
$hudTuner = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\HudTuner.h'))
$styles = @([regex]::Matches([regex]::Match($hudTuner, '(?s)kSTYLES\[\] = \{(.*?)\n\};').Groups[1].Value, '\{ "([A-Za-z0-9]+)", ') | ForEach-Object { $_.Groups[1].Value })
Assert ($hudTuner.Contains('kPICK_VAR = "vrv.extras.radar"') -and $styles[1] -eq 'Grey' -and $styles[2] -eq 'BZ1') 'the radar cards pick HudTuner.h''s Grey and BZ1 styles.'
foreach ($v in 0, 1, 2) { Assert (CardPicks 'vrv.extras.radar' $v) "a radar card picks style $v ($($styles[$v]))." }
Assert ((CardPicks 'vrv.boxes.objective' 0) -and (CardPicks 'vrv.boxes.objective' 1) -and (CardPicks 'vrv.boxes.stats' 0) -and (CardPicks 'vrv.boxes.stats' 1)) 'NO CHAT and NO CHAT&STATS switch the boxes, 1 shown.'
$stats = [regex]::Match($page, '(?m)CreateControl\("(Card\d+)On", "BUTTON"\) \{[^\r\n]*UseVar\("vrv\.boxes\.stats"\); Value\(0\); NotifyParent\("Button::Select", "(Card\d+Also)"\); \}')
Assert ($stats.Success -and $page.Contains("OnEvent(`"$($stats.Groups[2].Value)`") { Cmd(`"vrv.boxes.objective 0`"); }")) 'NO CHAT&STATS On hides the chat box too, as the mod.'
Assert ($page.Contains('Cmd("script.vrv.escape.opencrosshair");') -and $page.Contains('Text("Crosshair >>");')) 'the crosshair card opens VRV Crosshair.'
$reset = 'OnEvent("Reset") { ' + ((@($switches | ForEach-Object { "Cmd(`"vrv.extras.$($_.Name) 0`");" }) + 'Cmd("vrv.extras.radar 0");', 'Cmd("vrv.boxes.objective 1");', 'Cmd("vrv.boxes.stats 1");') -join ' ') + ' }'
Assert ($page.Contains($reset) -and $page.Contains('Text("Reset to default");')) 'Reset to default puts the game''s own back for every card.'
Assert ($page.Contains('OnEvent("BackToScreen") { Cmd("script.vrv.escape.openscreen"); }') -and $page.Contains('OnEvent("BackToGame") { Cmd("script.vrv.escape.opengame"); }')) 'the page goes back to VRV Screen and to Play.'
Assert ($page.Contains('counts from the next start of the game')) 'the page says a choice counts from the next start.'
$inner = [int][regex]::Match($page, 'CreateControl\("Extras", "WINDOW"\)\s*\{\s*Position\(\d+, \d+\);\s*Size\(660, (\d+)\);').Groups[1].Value
Assert ($inner -gt 0 -and $inner + 45 -le 365) 'the page is no taller than VRV Crosshair.'
# Every control in its window: the page's own in the page, a card's in its
# cards' page (a button's frame 4 units outside its size).
$cardsAt = [regex]::Match($page, '(?s)CreateControl\("Page0", "WINDOW"\)\s*\{\s*Position\(0, (\d+)\);\s*Size\(660, (\d+)\);')
Assert ($cardsAt.Success -and [int]$cardsAt.Groups[1].Value + [int]$cardsAt.Groups[2].Value -le $inner) 'the cards'' pages stay inside the page.'
$cardsH = [int]$cardsAt.Groups[2].Value
foreach ($m in [regex]::Matches($page, '(?m)CreateControl\("Card\d+\w+", "(\w+)"\) \{[^\r\n]*?Position\((\d+), (\d+)\); Size\((\d+), (\d+)\);(?:[^\r\n]*BorderSize\((\d+)\))?')) {
	$b = if ($m.Groups[6].Success) { [int]$m.Groups[6].Value } else { 0 }
	Assert ([int]$m.Groups[2].Value - $b -ge 0 -and [int]$m.Groups[2].Value + [int]$m.Groups[4].Value + $b -le 660 -and [int]$m.Groups[3].Value - $b -ge 0 -and [int]$m.Groups[3].Value + [int]$m.Groups[5].Value + $b -le $cardsH) 'every card''s control stays inside its page.'
}
$head = $page.Substring($page.IndexOf('CreateControl("ExtrasTitle"'), $page.IndexOf('CreateControl("Page0"') - $page.IndexOf('CreateControl("ExtrasTitle"'))
foreach ($m in [regex]::Matches($head + $page.Substring($page.IndexOf('} // Page' + ($pageCount - 1))), '(?s)Position\((\d+), (\d+)\);\s*Size\((\d+), (\d+)\);')) {
	Assert ([int]$m.Groups[1].Value + [int]$m.Groups[3].Value -le 660 -and [int]$m.Groups[2].Value + [int]$m.Groups[4].Value -le $inner) 'every control stays inside the page.'
}
# The cards' pictures: vacuum34's own Workshop previews (New-ModPreviews.ps1),
# a kept 256 x 256 PNG each, the item's DDS BC7 sRGB with every mip, and the
# folder holds the cards' only.
$pictures = @([regex]::Matches($page, 'Image\("vrv_preview_([a-z0-9_]+)\.dds", 0, 0, 256, 256\); ColorGroup\("VRVPICTURE"\);') | ForEach-Object { $_.Groups[1].Value })
# T-802: white VRVPICTURE, defined before the cards; GROUPICON takes the HUD look.
$defined = $page.IndexOf('DefineColorGroup("VRVPICTURE")')
Assert ($defined -ge 0 -and $defined -lt $page.IndexOf('ColorGroup("VRVPICTURE")') -and -not $page.Contains('ColorGroup("GROUPICON")')) 'the page defines VRVPICTURE before its pictures and draws none in GROUPICON.'
Assert ($pictures.Count -ge 14 -and @($pictures | Select-Object -Unique).Count -eq $pictures.Count) "every card has a picture of its own ($($pictures.Count))."
$previews = Join-Path $repo 'mod\Data\Previews'
Assert (@(Get-ChildItem -LiteralPath $previews -File).Count -eq $pictures.Count) 'mod\Data\Previews holds the cards'' pictures only.'
Add-Type -AssemblyName System.Drawing
foreach ($key in $pictures) {
	$dds = [IO.File]::ReadAllBytes((Join-Path $previews "vrv_preview_$key.dds"))
	Assert ([BitConverter]::ToInt32($dds, 12) -eq 256 -and [BitConverter]::ToInt32($dds, 16) -eq 256 -and [BitConverter]::ToInt32($dds, 28) -eq 9 -and [Text.Encoding]::ASCII.GetString($dds, 84, 4) -eq 'DX10' -and [BitConverter]::ToInt32($dds, 128) -eq 99) "the picture $key is 256 x 256 BC7 sRGB with every mip."
	$png = Join-Path $repo "extras\previews\$key.png"
	Assert (Test-Path -LiteralPath $png) "the picture $key is kept as its PNG."
	$image = [Drawing.Image]::FromFile($png)
	try { Assert ($image.Width -eq 256 -and $image.Height -eq 256) "the kept $key.png is 256 x 256." } finally { $image.Dispose() }
}
Assert (@(Get-ChildItem -LiteralPath (Join-Path $repo 'extras\previews') -File).Count -eq $pictures.Count) 'extras\previews keeps the cards'' pictures only.'
$package = @(& (Join-Path $PSScriptRoot 'Get-PackageData.ps1') | ForEach-Object { $_.Relative })
foreach ($key in $pictures) { Assert ($package -contains "Data/Previews/vrv_preview_$key.dds") "the package carries the picture $key." }
# The owner's folder, entry by entry (extras\FOLDER.md): every entry has its
# line, and where it is in VRV; a card each mod VRV carries.
$folderText = [IO.File]::ReadAllText((Join-Path $repo 'extras\FOLDER.md')).Replace("`r`n", "`n")
$owner = 'V:\___VAC\_BATTLEZONE\___vacuum34'
$ownerReadable = $false
try { $ownerReadable = Test-Path -LiteralPath $owner -ErrorAction Stop } catch [UnauthorizedAccessException] { $ownerReadable = $false }
if ($ownerReadable) {
	foreach ($entry in Get-ChildItem -LiteralPath $owner -Force) {
		Assert ([regex]::IsMatch($folderText, "(?m)^\| ``$([regex]::Escape($entry.Name))`` \| [^|]+ \| [^|]+ \|$")) "extras\FOLDER.md has $($entry.Name)."
	}
}
foreach ($m in [regex]::Matches($page, '(?m)CreateControl\("Card\d+Name", "STATIC"\) \{[^\r\n]*Text\("([^"]+)"\)')) {
	Assert ($folderText.Contains("Extras card $($m.Groups[1].Value)")) "extras\FOLDER.md names the card $($m.Groups[1].Value)."
}
$screen = [IO.File]::ReadAllText((Join-Path $escape 'vrv_escape_screen.cfg'))
Assert ($screen.Contains('Text("Extras >>");') -and $screen.Contains('OnEvent("OpenExtras") { Cmd("script.vrv.escape.openextras"); }')) 'VRV Screen opens VRV Extras.'
$extrasButton = [regex]::Match($screen, '(?s)CreateControl\("Extras", "BUTTON"\)\s*\{[^{}]*?Position\((\d+), (\d+)\);\s*Size\((\d+), 4\);\s*BorderSize\((\d+)\);')
$boxesWhen = [regex]::Match($screen, 'CreateControl\("BoxesWhen", "STATIC"\) \{ Position\((\d+), (\d+)\);')
Assert ($extrasButton.Success -and $boxesWhen.Success -and [int]$extrasButton.Groups[1].Value + [int]$extrasButton.Groups[3].Value + [int]$extrasButton.Groups[4].Value -le [int]$boxesWhen.Groups[1].Value) 'Extras >> leaves room for the boxes'' note beside it.'
$shell = [IO.File]::ReadAllText((Join-Path $repo 'mod\Data\Config\Shell\vrv_shell_options.cfg'))
Assert (-not $shell.Contains('OpenExtras') -and -not $shell.Contains('script.vrv.escape.openextras')) 'the main menu''s VRV Screen has no Extras button (no mission DLL there).'
foreach ($cfg in 'vrv_heal_vars.cfg', 'vrv_escape_orders.cfg') {
	$text = [IO.File]::ReadAllText((Join-Path $escape $cfg))
	foreach ($s in $switches) {
		Assert ($text.Contains("CreateInteger(`"vrv.extras.$($s.Name)`", 0);") -and $text.Contains("SetIntegerRange(`"vrv.extras.$($s.Name)`", 0, $($s.Choices - 1));")) "$cfg makes vrv.extras.$($s.Name) for each choice, the game's own by default."
	}
	Assert ($text.Contains('CreateInteger("vrv.extras.page", 0);') -and $text.Contains("SetIntegerRange(`"vrv.extras.page`", 0, $($pageCount - 1));")) "$cfg makes the page's tab."
	Assert ($text.Contains('CreateInteger("vrv.extras.radar", 0);') -and $text.Contains("SetIntegerRange(`"vrv.extras.radar`", 0, $($styles.Count));")) "$cfg makes the radar cards' style, one past the styles for none."
}
$extrasHost = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\ExtrasHost.cpp'))
$update = $extrasHost.Substring($extrasHost.IndexOf("`nvoid Update()"))
Assert ($update.Substring(0, $update.IndexOf("`n}")).Contains('ShowPage();') -and $extrasHost.Contains('sprintf_s(name, "VrvEscapeExtras.Extras.Page%d", p);')) 'each UI tick shows the tab''s cards, the other page''s hidden.'
$tunerHost = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\HudTunerHost.cpp'))
$tunerUpdate = $tunerHost.Substring($tunerHost.IndexOf("`nvoid Update(const Keys &keys)"))
$tunerUpdate = $tunerUpdate.Substring(0, $tunerUpdate.IndexOf("`n}"))
Assert ($tunerUpdate.Contains('PickFromPage(s);') -and $tunerUpdate.IndexOf('PickFromPage(s);') -lt $tunerUpdate.IndexOf('if(!s.made && !s.inEscape) return;')) 'the radar cards work before the HUD panel''s first Ctrl+.'
Assert ($tunerHost.Contains('if(s.made) Say(line);') -and
	$tunerHost.Contains('void Say(const char *text) { IFace_SetString(kSTATUS_VAR, vrv::iface::Fit(text).c_str()); }')) 'a card''s style writes no panel variable before the panel''s file ran, through the bounded status helper.'

# The DLL: the page's command and its place among the pages, Begin at a
# mission's start, Update at every UI tick, both DLLs, the escape screen runs
# the page, VRV's copies are its own in the profile's addon.
$orders = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\UnitOrders.cpp'))
Assert ($orders.Contains('"script.vrv.escape.openextras"') -and $orders.Contains('if(CRC==CalcCRC("script.vrv.escape.openextras")) page=8;') -and $orders.Contains('IFace_Activate("|VrvEscapeExtras");') -and $orders.Contains('page!=8 &&')) 'UnitOrders.cpp makes and opens the page, in network games too.'
Assert (([regex]::Matches($orders, '"\|VrvEscapeCrosshair","\|VrvEscapeExtras"')).Count -eq 4 -and $orders.Contains('IFace_Deactivate("|VrvEscapeExtras");')) 'every page change shuts VRV Extras too.'
$refresh = $orders.Substring($orders.IndexOf('void UnitOrders::RefreshEscape(void)'))
$refresh = $refresh.Substring(0, $refresh.IndexOf("`n}") + 2)
$init = $orders.Substring($orders.IndexOf('void UnitOrders::Init(void)'))
Assert ($refresh.Contains('vrv::extras::Update();') -and $refresh.IndexOf('vrv::extras::Update();') -lt $refresh.IndexOf('if(!open) return;')) 'the UI tick takes the choices, the Esc menu shut or open.'
Assert ($init.Substring(0, $init.IndexOf("`n}")).Contains('vrv::extras::Begin();')) 'a mission reads the choices again.'
$build = [IO.File]::ReadAllText((Join-Path $repo 'build.cmd'))
foreach ($dll in 'Strategy02', 'Instant') {
	Assert ([regex]::IsMatch($build, '(?m)^set "SRC_' + $dll + '=%SRC_' + $dll + '%[^"\r\n]*shared\\ExtrasHost\.cpp')) "$dll.dll builds the extras."
}
$runtime = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\RuntimeData.h'))
Assert ($runtime.Contains('Exec(\"vrv_escape_extras.cfg\"); // VRV') -and $runtime.Contains('pageAction+"(\"|VrvEscapeExtras\"); // VRV\r\n"')) 'the escape screen runs the page and shuts it with the others.'
$bootstrap = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\WorkshopBootstrap.cpp'))
Assert ($bootstrap.Contains('"VrvEscapeCrosshair","VrvEscapeExtras","VrvEscapeNetwork"')) 'the page starts inactive.'
$hostCode = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\ExtrasHost.cpp'))
Assert ($hostCode.Contains('half a mod is no mod') -and $hostCode.Contains('fs::remove(folder, error); // only while empty') -and $hostCode.Contains('if(!wanted.count(Lower(Narrow(entry.path().filename().wstring())))) others.push_back(entry.path());')) 'a choice with a copy missing is the game''s own; what is not wanted leaves VRV''s folder; an empty folder goes.'
Write-Host "PASS: extras ($checks checks)."
