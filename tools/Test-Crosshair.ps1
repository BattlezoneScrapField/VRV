<# The crosshair packs (T-499, T-498): src/shared/Crosshair.h executed
without the game in the debug and the release build; each pack's sources in
crosshair\ build into exactly the files the item carries, its preview too
(tools/New-CrosshairPack.ps1), and crosshair\SOURCES.md records each one;
each reticle's art stays in its sprite rectangle of the game's sprite table;
the colours of the reticles and the cursor (T-508) on the page's second tab;
the package lists them; the Esc menu's VRV Crosshair page, opened from VRV
Screen, picks a pack, shows the reticles now and the picked pack's, and
resets to the game's own; the DLL carries the page and the packs into the
profile. #>
[CmdletBinding()]
param([string]$Game = $(if ($env:BZCC_DIR) { $env:BZCC_DIR } else { 'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R' }))
$ErrorActionPreference = 'Stop'
& (Join-Path $PSScriptRoot 'Test-CrosshairSource.ps1')
& (Join-Path $PSScriptRoot 'Test-EngineCrosshairSharp.ps1')
$repo = Split-Path $PSScriptRoot -Parent
function Assert([bool]$Ok, [string]$Text) { if (-not $Ok) { throw "FAIL: $Text" }; $script:checks++ }
$checks = 0
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-crosshair-test-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
	$vcvars = $env:VCVARS
	if (-not $vcvars) {
		$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
		$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
		$vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
	}
	$shared = Join-Path $repo 'src/shared'
	$fixture = Join-Path $PSScriptRoot 'tests/CrosshairTests.cpp'
	foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
		$exe = Join-Path $work 'crosshair.exe'; $runner = Join-Path $work 'build.cmd'
		[IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/crosshair.obj`" `"$fixture`"`r`n", [Text.Encoding]::ASCII)
		& $env:ComSpec /d /c $runner | Out-Host
		if ($LASTEXITCODE) { throw 'Crosshair fixture did not compile.' }
		& $exe (Join-Path $repo 'mod\Data\UI\vrv_cursor.cur') 2>&1 | Out-Host
		if ($LASTEXITCODE) { throw 'Crosshair fixture failed.' }
		$list = @(& $exe list)
	}

	$reticles = @($list | Where-Object { $_ -like 'reticle *' } | ForEach-Object { $_.Substring(8) })
	$packs = @($list | Where-Object { $_ -like 'pack *' } | ForEach-Object { $p = $_.Split(' '); [pscustomobject]@{ Name = $p[1]; Prefix = $p[2]; Reticles = @($p | Select-Object -Skip 3) } })
	Assert ($reticles.Count -eq 10 -and $packs.Count -ge 1) "the DLL lists its reticles and packs ($($reticles.Count), $($packs.Count))."

	# The game draws a reticle from its sprite rectangle of the sheet
	# (interface\sprite.stb): art a few texels past it shows in the
	# neighbouring reticle (T-511: gplstab's tip in AT-Stab's edge) or is cut
	# off. Deeper crossings are designs (two-cell reticles, crosses meeting at
	# a border).
	$table = Join-Path $Game 'bz2r_res\interface\sprite.stb'
	if (Test-Path -LiteralPath $table) {
		$bytes = [IO.File]::ReadAllBytes($table)
		$sprites = @(for ($at = 0; $at + 56 -le $bytes.Length; $at += 56) {
			$sheet = [Text.Encoding]::ASCII.GetString($bytes, $at + 32, 8).Split([char]0)[0]
			$u, $v, $w, $h, $tw = 40, 42, 44, 46, 48 | ForEach-Object { [int][BitConverter]::ToUInt16($bytes, $at + $_) }
			if ($reticles -notcontains $sheet -or $w -lt 16 -or $h -lt 16) { continue } # dot, sight: inside another's cell
			$k = 512 / $tw
			[pscustomobject]@{ Sheet = $sheet; Name = [Text.Encoding]::ASCII.GetString($bytes, $at, 32).Split([char]0)[0]
				Box = @([Math]::Floor($u * $k), [Math]::Floor($v * $k), ([Math]::Floor(($u + $w) * $k) - 1), ([Math]::Floor(($v + $h) * $k) - 1)) }
		})
		Assert (@($reticles | Where-Object { $sprites.Sheet -notcontains $_ }).Count -eq 0) 'sprite.stb has every reticle''s sprites.'
		Add-Type -AssemblyName System.Drawing
		if (-not ('ReticleBleed' -as [type])) {
			Add-Type -TypeDefinition @'
public static class ReticleBleed {
	// Pieces of art (alpha > 0, 8-connected) mostly in one sprite's
	// rectangle (or outside all) that stand at most Depth texels past it. P:
	// BGRA rows of a Side x Side sheet; Boxes: x0, y0, x1, y1 a sprite,
	// inclusive.
	public static string[] Find(byte[] p, int side, int[] boxes, string[] names, int depth) {
		int n = side * side, count = boxes.Length / 4;
		int[] owner = new int[n], label = new int[n], queue = new int[n];
		for (int i = 0; i < n; i++) owner[i] = -1;
		for (int s = 0; s < count; s++)
			for (int y = boxes[4 * s + 1]; y <= boxes[4 * s + 3]; y++)
				for (int x = boxes[4 * s]; x <= boxes[4 * s + 2]; x++) owner[y * side + x] = s;
		var found = new System.Collections.Generic.List<string>();
		int piece = 0;
		for (int start = 0; start < n; start++) {
			if (p[4 * start + 3] == 0 || label[start] != 0) continue;
			int head = 0, tail = 0;
			label[start] = ++piece; queue[tail++] = start;
			while (head < tail) {
				int at = queue[head++], cx = at % side, cy = at / side;
				for (int y = System.Math.Max(0, cy - 1); y <= System.Math.Min(side - 1, cy + 1); y++)
					for (int x = System.Math.Max(0, cx - 1); x <= System.Math.Min(side - 1, cx + 1); x++) {
						int k = y * side + x;
						if (p[4 * k + 3] != 0 && label[k] == 0) { label[k] = piece; queue[tail++] = k; }
					}
			}
			int[] votes = new int[count + 1];
			for (int i = 0; i < tail; i++) votes[owner[queue[i]] + 1]++;
			int keep = 0;
			for (int o = 1; o <= count; o++) if (votes[o] > votes[keep]) keep = o;
			// Index 0 counts texels outside every sprite: a reticle's art there
			// is cut off at its edge.
			for (int o = 0; o <= count; o++) {
				if (o == keep || votes[o] == 0) continue;
				int x0 = side, y0 = side, x1 = -1, y1 = -1;
				for (int i = 0; i < tail; i++) {
					if (owner[queue[i]] != o - 1) continue;
					int x = queue[i] % side, y = queue[i] / side;
					x0 = System.Math.Min(x0, x); x1 = System.Math.Max(x1, x); y0 = System.Math.Min(y0, y); y1 = System.Math.Max(y1, y);
				}
				if (System.Math.Min(x1 - x0, y1 - y0) + 1 <= depth)
					found.Add((keep > 0 ? names[keep - 1] : "art outside the sprites") + (o > 0 ? " stands in " + names[o - 1] : " is cut off") + " at x " + x0 + ".." + x1 + " y " + y0 + ".." + y1);
			}
		}
		return found.ToArray();
	}
}
'@
		}
		foreach ($pack in $packs) {
			foreach ($reticle in $pack.Reticles) {
				$bitmap = New-Object System.Drawing.Bitmap (Join-Path $repo "crosshair\$($pack.Name)\$reticle.png")
				try {
					$data = $bitmap.LockBits((New-Object System.Drawing.Rectangle 0, 0, $bitmap.Width, $bitmap.Height), [System.Drawing.Imaging.ImageLockMode]::ReadOnly, [System.Drawing.Imaging.PixelFormat]::Format32bppArgb)
					$pixels = New-Object byte[] ($data.Stride * $bitmap.Height)
					[Runtime.InteropServices.Marshal]::Copy($data.Scan0, $pixels, 0, $pixels.Length)
					$bitmap.UnlockBits($data)
					Assert ($bitmap.Width -eq 512 -and $bitmap.Height -eq 512 -and $data.Stride -eq 2048) "$($pack.Name)'s $reticle.png is a 512 x 512 sheet."
				} finally { $bitmap.Dispose() }
				$mine = @($sprites | Where-Object { $_.Sheet -eq $reticle })
				$found = [ReticleBleed]::Find($pixels, 512, [int[]]@($mine | ForEach-Object { $_.Box }), [string[]]@($mine | ForEach-Object { $_.Name }), 4)
				Assert ($found.Count -eq 0) "$($pack.Name)'s $reticle keeps every reticle in its sprite ($($found -join '; '))."
			}
		}
	} else { Write-Host "Crosshair: no game at $Game, the reticles' art not checked against its sprite table." }

	# The sources build into exactly the item's files.
	$built = Join-Path $work 'built'
	& (Join-Path $PSScriptRoot 'New-CrosshairPack.ps1') -OutDir $built | Out-Host
	$data = Join-Path $repo 'mod\Data\Crosshair'
	$sources = [IO.File]::ReadAllText((Join-Path $repo 'crosshair\SOURCES.md'))
	$sources = $sources.Replace("`r`n", "`n")
	$files = 0
	foreach ($pack in $packs) {
		$at = $sources.IndexOf("`n## $($pack.Name)`n")
		Assert ($at -ge 0) "crosshair\SOURCES.md records $($pack.Name)."
		$section = $sources.Substring($at + 1)
		$next = $section.IndexOf("`n## ")
		if ($next -ge 0) { $section = $section.Substring(0, $next) }
		foreach ($reticle in $reticles) {
			$png = Join-Path $repo "crosshair\$($pack.Name)\$reticle.png"
			if ($pack.Reticles -notcontains $reticle) {
				Assert (-not (Test-Path -LiteralPath $png) -and -not (Test-Path -LiteralPath (Join-Path $data "$($pack.Prefix)$reticle.dds"))) "$($pack.Name) leaves $reticle to the game: no source, no copy."
				continue
			}
			$files++
			Assert (Test-Path -LiteralPath $png) "$($pack.Name) has its source $reticle.png."
			$head = [IO.File]::ReadAllBytes($png)
			$pngWidth = [int]$head[16] * 16777216 + [int]$head[17] * 65536 + [int]$head[18] * 256 + [int]$head[19]
			$pngHeight = [int]$head[20] * 16777216 + [int]$head[21] * 65536 + [int]$head[22] * 256 + [int]$head[23]
			Assert ($head[1] -eq 0x50 -and $pngWidth -eq 512 -and $pngHeight -eq 512) "$reticle.png is a 512 x 512 PNG, as the game's sheet."
			$file = "$($pack.Prefix)$reticle.dds"
			$sourceCopy = Join-Path $data "$($pack.Prefix)$reticle.png"
			Assert ((Test-Path -LiteralPath $sourceCopy) -and (Get-FileHash -LiteralPath $png).Hash -eq (Get-FileHash -LiteralPath $sourceCopy).Hash) 'runtime resizing receives the exact lossless source PNG.'
			Assert ((Get-FileHash -LiteralPath $sourceCopy).Hash -eq (Get-FileHash -LiteralPath (Join-Path $built "$($pack.Prefix)$reticle.png")).Hash) 'the generated lossless source is reproducible.'
			$files++
			$item = Join-Path $data $file
			Assert (Test-Path -LiteralPath $item) "the item carries $file."
			$hash = (Get-FileHash -LiteralPath $item -Algorithm SHA256).Hash.ToLowerInvariant()
			Assert ($hash -eq (Get-FileHash -LiteralPath (Join-Path $built $file) -Algorithm SHA256).Hash.ToLowerInvariant()) "$file is what its source builds."
			$bytes = [IO.File]::ReadAllBytes($item)
			Assert ([Text.Encoding]::ASCII.GetString($bytes, 0, 4) -eq 'DDS ' -and [BitConverter]::ToInt32($bytes, 12) -eq 512 -and [BitConverter]::ToInt32($bytes, 16) -eq 512) "$file is a 512 x 512 DDS."
			Assert ([regex]::IsMatch($section, "(?m)^\| $reticle \|[^\n]*\| ``$($hash.Substring(0, 12))``")) "crosshair\SOURCES.md records $($pack.Name)'s $reticle as built ($($hash.Substring(0, 12)))."
		}
		$file = "$($pack.Prefix)preview.dds"
		$item = Join-Path $data $file
		Assert (Test-Path -LiteralPath $item) "the item carries $file."
		Assert ((Get-FileHash -LiteralPath $item).Hash -eq (Get-FileHash -LiteralPath (Join-Path $built $file)).Hash) "$file is what the pack's sources build."
		$bytes = [IO.File]::ReadAllBytes($item)
		Assert ([BitConverter]::ToInt32($bytes, 12) -eq 128 -and [BitConverter]::ToInt32($bytes, 16) -eq 1280) "$file is a row of ten 128 x 128 sheets."
		$files++
	}
	Assert (@(Get-ChildItem -LiteralPath $data -File).Count -eq $files) 'mod\Data\Crosshair holds the packs'' files only.'
	Assert (@(Get-ChildItem -LiteralPath $built -File).Count -eq $files) 'the sources build no other file.'
	$package = @(& (Join-Path $PSScriptRoot 'Get-PackageData.ps1') | ForEach-Object { $_.Relative })
	foreach ($f in Get-ChildItem -LiteralPath $data -File) { Assert ($package -contains "Data/Crosshair/$($f.Name)") "the package carries $($f.Name)." }
	Assert ($package -contains 'Data/Config/Escape/vrv_escape_crosshair.cfg') 'the package carries the VRV Crosshair page.'
	Assert ($package -contains 'Data/UI/vrv_cursor.cur' -and $package -contains 'Data/UI/vrv_cursor_32.dds') 'the package carries the default VRV cursor asset and 32px fallback DDS.'
} finally {
	if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-crosshair-test-*') { throw 'Unexpected fixture cleanup path.' }
	Remove-Item -LiteralPath $work -Recurse -Force
}

# The page: a radio a pack, the reticles as the game shows them now, a
# preview a pack (the DLL shows the picked one), Reset to default, back to
# VRV Screen and Play; VRV Screen opens it, the main menu's copy of VRV
# Screen has no mission DLL to open it.
$escape = Join-Path $repo 'mod\Data\Config\Escape'
$page = [IO.File]::ReadAllText((Join-Path $escape 'vrv_escape_crosshair.cfg'))
Assert ($page.Contains('CreateControl("VrvEscapeCrosshair", "WINDOW")') -and $page.Contains('Title("VRV Crosshair");') -and $page.Contains('CreateControl("Crosshair", "WINDOW")')) 'the page is VrvEscapeCrosshair, VRV Crosshair.'
$all = @([pscustomobject]@{ Name = 'Standard'; Prefix = '' }) + $packs
for ($p = 0; $p -lt $all.Count; $p++) {
	Assert ([regex]::IsMatch($page, '(?s)CreateControl\("Pack' + $p + '", "BUTTON"\)\s*\{[^{}]*"RADIO"[^{}]*UseVar\("vrv\.crosshair\.pack"\);\s*Value\(' + $p + '\);')) "the page's Pack$p picks pack $p."
}
for ($r = 0; $r -lt $reticles.Count; $r++) {
	Assert ([regex]::IsMatch($page, "CreateControl\(`"Now$r`", `"STATIC`"\) \{ Position\($(33 * $r), \d+\); Size\(30, 30\); Image\(`"$($reticles[$r])\.dds`", 0, 0, 512, 512\); ColorGroup\(`"VRVPICTURE`"\);")) "the page shows the game's $($reticles[$r]) now."
}
# T-802: the pictures take the white VRVPICTURE group, defined before its first use;
# GROUPICON is tinted with the player's HUD look.
$defined = $page.IndexOf('DefineColorGroup("VRVPICTURE")'); $used = $page.IndexOf('ColorGroup("VRVPICTURE")')
Assert ($defined -ge 0 -and $used -gt $defined -and -not $page.Contains('ColorGroup("GROUPICON")')) 'the page defines VRVPICTURE before its pictures and draws none in GROUPICON.'
$page = $page.Replace("`r`n", "`n")
for ($p = 0; $p -lt $all.Count; $p++) {
	$pick = [regex]::Match($page, '(?s)CreateControl\("Pick' + $p + '", "WINDOW"\)\s*\{(.*?)\n\t\t\} // Pick' + $p + '\n')
	Assert $pick.Success "the page has the preview Pick$p."
	if ($p -gt 0) { Assert ($pick.Groups[1].Value.Contains("Image(`"$($all[$p].Prefix)preview.dds`", 0, 0, 1280, 128); ColorGroup(`"VRVPICTURE`");")) "Pick$p shows $($all[$p].Name)'s preview." }
	else { Assert (-not $pick.Groups[1].Value.Contains('Image(')) 'Pick0, the game''s own, names it, no copies to show.' }
}
# The colours (T-508, CrosshairColour.h): each of its variables made with
# its range and default, a row of Off / Hue / Colorize and three sliders
# with their values, Reset puts the defaults back.
$colourCode = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\CrosshairColour.h'))
$tintArrays = @{}
foreach ($name in 'MIN', 'MAX', 'DEFAULT') {
	$m = [regex]::Match($colourCode, "kTINT_$name\[4\] = \{ ([^}]+) \}")
	Assert $m.Success "CrosshairColour.h has kTINT_$name."
	$tintArrays[$name] = @($m.Groups[1].Value.Split(',') | ForEach-Object { $v = $_.Trim(); if ($v -eq 'kTINT_OFF') { 0 } elseif ($v -eq 'kTINT_MODES - 1') { 2 } else { [int]$v } })
}
$tintNames = @([regex]::Match($colourCode, 'kTINT_NAMES\[kTINT_TARGETS\] = \{ "([a-z]+)", "([a-z]+)", "([a-z]+)" \}').Groups | Select-Object -Skip 1 | ForEach-Object { $_.Value })
$visibleTintNames = @($tintNames | Where-Object { $_ -ne 'radar' })
$tintFields = @([regex]::Match($colourCode, 'kTINT_FIELDS\[4\] = \{ "([a-z]+)", "([a-z]+)", "([a-z]+)", "([a-z]+)" \}').Groups | Select-Object -Skip 1 | ForEach-Object { $_.Value })
Assert ($tintNames.Count -eq 3 -and $tintFields.Count -eq 4 -and $tintArrays.MAX[0] -eq 2 -and $tintArrays.MAX[1] -eq 359) 'CrosshairColour.h names the three colours, four fields, three modes and 360 hues.'
$resetCmds = @('Cmd("vrv.crosshair.pack 0");', 'Cmd("vrv.crosshair.size 4");', 'Cmd("vrv.crosshair.cursor.size 4");')
$heal = [IO.File]::ReadAllText((Join-Path $escape 'vrv_heal_vars.cfg')); $ordersCfg = [IO.File]::ReadAllText((Join-Path $escape 'vrv_escape_orders.cfg'))
foreach ($t in $tintNames) {
	$modeMax = if ($t -eq 'radar') { 2 } else { 3 }
	$modeDef = if ($t -eq 'cursor') { 3 } else { 0 }
	for ($m = 0; $m -le $modeMax; $m++) {
		$hasMode = [regex]::IsMatch($page, '(?s)CreateControl\("' + $t + 'Mode' + $m + '", "BUTTON"\)\s*\{[^{}]*"RADIO"[^{}]*UseVar\("vrv\.crosshair\.' + $t + '\.mode"\);\s*Value\(' + $m + '\);')
		Assert ($hasMode -eq ($t -ne 'radar')) "the page's $t mode button $m follows its current owner (radar is in HUD colours)."
	}
	for ($f = 0; $f -lt 4; $f++) {
		$var = "vrv.crosshair.$t.$($tintFields[$f])"
		$fMax = if ($f -eq 0) { $modeMax } else { $tintArrays.MAX[$f] }
		$fDef = if ($f -eq 0) { $modeDef } else { $tintArrays.DEFAULT[$f] }
		foreach ($cfg in $heal, $ordersCfg) { Assert ($cfg.Contains("CreateInteger(`"$var`", $fDef);") -and $cfg.Contains("SetIntegerRange(`"$var`", $($tintArrays.MIN[$f]), $fMax);")) "$var made with CrosshairColour.h's range and default." }
		if ($f -and $t -ne 'radar') { Assert ($page.Contains("CreateControl(`"$t$($tintFields[$f])Slider`", `"SLIDER`")") -and [regex]::IsMatch($page, 'CreateControl\("' + $t + $tintFields[$f] + 'Value", "STATIC"\)[^\n]*Text\("[^"]*%d[^"]*"\); UseVar\("' + [regex]::Escape($var) + '"\);') -and [regex]::IsMatch($page, 'CreateControl\("' + $t + $tintFields[$f] + 'Slider", "SLIDER"\)[^\n]*UseVar\("' + [regex]::Escape($var) + '"\);')) "the page's $var slider and its value." }
		if ($f -and $t -eq 'radar') { Assert (-not $page.Contains("CreateControl(`"$t$($tintFields[$f])Slider`", `"SLIDER`")")) 'radar sliders no longer occupy the Crosshair page.' }
		$resetCmds += "Cmd(`"$var $fDef`");"
	}
}
foreach ($cfg in $heal, $ordersCfg) { Assert ($cfg.Contains('CreateInteger("vrv.crosshair.cursor.size", 4);') -and $cfg.Contains('SetIntegerRange("vrv.crosshair.cursor.size", 1, 12);')) 'vrv.crosshair.cursor.size made with 1..12 and default 4 (100%).' }
for ($s = 1; $s -le 12; $s++) {
	Assert ([regex]::IsMatch($page, '(?s)CreateControl\("CursorSize' + $s + '", "BUTTON"\)\s*\{[^{}]*"RADIO"[^{}]*Text\("' + ($s * 25) + '%"\);[^{}]*UseVar\("vrv\.crosshair\.cursor\.size"\);\s*Value\(' + $s + '\);')) "cursor size button $s selects $($s * 25) percent."
}
Assert ($page.Contains('OnEvent("Reset") { ' + ($resetCmds -join ' ') + ' }') -and $page.Contains('Text("Reset to default");')) 'Reset to default puts the game''s own reticles back at 100 percent and the cursor back to Theme at 100 percent.'
# Two tabs over the same place: the packs and the size, or the colours.
$packsTab = [regex]::Match($page, '(?s)CreateControl\("Packs", "WINDOW"\)(.*?)\} // Packs\n')
$coloursTab = [regex]::Match($page, '(?s)CreateControl\("Colours", "WINDOW"\)(.*?)\} // Colours\n')
Assert ($packsTab.Success -and $packsTab.Groups[1].Value.Contains('CreateControl("Pack0", "BUTTON")') -and $packsTab.Groups[1].Value.Contains('CreateControl("Size12", "BUTTON")') -and -not $packsTab.Groups[1].Value.Contains('Mode0')) 'the first tab holds the packs and the sizes.'
Assert ($coloursTab.Success -and @($visibleTintNames | Where-Object { -not $coloursTab.Groups[1].Value.Contains("CreateControl(`"$($_)Mode0`", `"BUTTON`")") -or -not $coloursTab.Groups[1].Value.Contains("CreateControl(`"$($_)lightSlider`", `"SLIDER`")") }).Count -eq 0 -and -not $coloursTab.Groups[1].Value.Contains('Pack0')) 'the second tab holds both reticle and cursor colours.'
Assert ($page.Contains('Radar colours moved to Ctrl+. > HUD colours > Radar colours >> (lines and full sprite).')) 'the old radar location directs the player to the new HUD colour controls.'
Assert ([regex]::IsMatch($page, '(?s)CreateControl\("TabPacks", "BUTTON"\)\s*\{[^{}]*"RADIO"[^{}]*UseVar\("vrv\.crosshair\.tab"\);\s*Value\(0\);') -and [regex]::IsMatch($page, '(?s)CreateControl\("TabColours", "BUTTON"\)\s*\{[^{}]*"RADIO"[^{}]*UseVar\("vrv\.crosshair\.tab"\);\s*Value\(1\);')) 'the tabs'' radio buttons.'
foreach ($cfg in $heal, $ordersCfg) { Assert ($cfg.Contains('CreateInteger("vrv.crosshair.tab", 0);') -and $cfg.Contains('SetIntegerRange("vrv.crosshair.tab", 0, 1);')) 'vrv.crosshair.tab made, the packs first.' }
# Nothing on a tab overlaps (owner, T-508): each control's frame (its size
# and BorderSize all round) clear of the others'.
foreach ($tab in $packsTab, $coloursTab) {
	$frames = @(foreach ($m in [regex]::Matches($tab.Groups[1].Value, '(?s)CreateControl\("([^"]+)", "(BUTTON|STATIC|SLIDER)"\)\s*\{(.*?)\}')) {
		$body = $m.Groups[3].Value
		$at = [regex]::Match($body, 'Position\((\d+), (\d+)\)'); $size = [regex]::Match($body, 'Size\((\d+), (\d+)\)'); $border = [regex]::Match($body, 'BorderSize\((\d+)\)')
		$e = if ($border.Success) { [int]$border.Groups[1].Value } else { 0 }
		[pscustomobject]@{ Name = $m.Groups[1].Value; X0 = [int]$at.Groups[1].Value - $e; Y0 = [int]$at.Groups[2].Value - $e; X1 = [int]$at.Groups[1].Value + [int]$size.Groups[1].Value + $e; Y1 = [int]$at.Groups[2].Value + [int]$size.Groups[2].Value + $e }
	})
	Assert ($frames.Count -ge 10) 'the tab''s controls found.'
	for ($i = 0; $i -lt $frames.Count; $i++) {
		for ($j = $i + 1; $j -lt $frames.Count; $j++) {
			$a = $frames[$i]; $b = $frames[$j]
			Assert (-not ($a.X0 -lt $b.X1 -and $b.X0 -lt $a.X1 -and $a.Y0 -lt $b.Y1 -and $b.Y0 -lt $a.Y1)) "$($a.Name) and $($b.Name) do not overlap."
		}
	}
}
# The page as low as VRV Orders (373): at 395 its title touched the Esc
# menu's Play tab (owner's screenshot 2026-10-29).
$ordersHeight = [int][regex]::Match($ordersCfg, 'CreateControl\("VrvEscapeOrders", "WINDOW"\)\s*\{[^{}]*?Size\(760, (\d+)\);').Groups[1].Value
$pageHeight = [int][regex]::Match($page, 'CreateControl\("VrvEscapeCrosshair", "WINDOW"\)\s*\{[^{}]*?Size\(760, (\d+)\);').Groups[1].Value
Assert ($ordersHeight -gt 0 -and $pageHeight -gt 0 -and $pageHeight -le $ordersHeight) "VRV Crosshair ($pageHeight) no taller than VRV Orders ($ordersHeight): its title clear of the Esc menu's tabs."
for ($s = 1; $s -le 12; $s++) {
	Assert ([regex]::IsMatch($page, '(?s)CreateControl\("Size' + $s + '", "BUTTON"\)\s*\{[^{}]*"RADIO"[^{}]*Text\("' + ($s * 25) + '%"\);[^{}]*UseVar\("vrv\.crosshair\.size"\);\s*Value\(' + $s + '\);')) "size button $s selects $($s * 25) percent."
}
Assert ($page.Contains('OnEvent("BackToScreen") { Cmd("script.vrv.escape.openscreen"); }') -and $page.Contains('OnEvent("BackToGame") { Cmd("script.vrv.escape.opengame"); }')) 'the page goes back to VRV Screen and to Play.'
Assert ($page.Contains('from the next start of the game')) 'the page says a pack counts from the next start.'
$buttons = [int][regex]::Match($page, '(?s)CreateControl\("Reset", "BUTTON"\)\s*\{[^{}]*?Position\(\d+, (\d+)\);').Groups[1].Value
$inner = [int][regex]::Match($page, 'CreateControl\("Crosshair", "WINDOW"\)\s*\{\s*Position\(\d+, \d+\);\s*Size\(660, (\d+)\);').Groups[1].Value
Assert ($buttons -gt 0 -and $buttons + 8 -le $inner) 'the buttons stay inside the page.'
foreach ($m in [regex]::Matches($page, 'Position\((\d+), (\d+)\); Size\((\d+), (\d+)\);')) {
	Assert ([int]$m.Groups[1].Value + [int]$m.Groups[3].Value -le 660 -and [int]$m.Groups[2].Value + [int]$m.Groups[4].Value -le $buttons - 4) 'the sheets stay inside the page, above its buttons.'
}
$screen = [IO.File]::ReadAllText((Join-Path $escape 'vrv_escape_screen.cfg'))
Assert ($screen.Contains('Text("Crosshair >>");') -and $screen.Contains('OnEvent("OpenCrosshair") { Cmd("script.vrv.escape.opencrosshair"); }')) 'VRV Screen opens VRV Crosshair.'
$shell = [IO.File]::ReadAllText((Join-Path $repo 'mod\Data\Config\Shell\vrv_shell_options.cfg'))
Assert (-not $shell.Contains('OpenCrosshair') -and -not $shell.Contains('script.vrv.escape.opencrosshair')) 'the main menu''s VRV Screen has no Crosshair button (no mission DLL there).'
foreach ($cfg in 'vrv_heal_vars.cfg', 'vrv_escape_orders.cfg') {
	$text = [IO.File]::ReadAllText((Join-Path $escape $cfg))
	Assert ($text.Contains('CreateInteger("vrv.crosshair.pack", 0);') -and $text.Contains("SetIntegerRange(`"vrv.crosshair.pack`", 0, $($all.Count - 1));")) "$cfg makes vrv.crosshair.pack for every pack, the game's own by default."
}

# The DLL: the page's command and its place among the pages, Begin at a
# mission's start, Update at every UI tick, both DLLs, the escape screen runs
# the page, VRV's copies are its own in the profile's addon.
$orders = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\UnitOrders.cpp'))
Assert ($orders.Contains('"script.vrv.escape.opencrosshair"') -and $orders.Contains('IFace_Activate("|VrvEscapeCrosshair");')) 'UnitOrders.cpp makes and opens the page.'
Assert (([regex]::Matches($orders, '"\|VrvEscapeKeys","\|VrvEscapeCrosshair"')).Count -eq 4 -and $orders.Contains('IFace_Deactivate("|VrvEscapeCrosshair");')) 'every page change shuts VRV Crosshair too.'
$refresh = $orders.Substring($orders.IndexOf('void UnitOrders::RefreshEscape(void)'))
$refresh = $refresh.Substring(0, $refresh.IndexOf("`n}") + 2)
$init = $orders.Substring($orders.IndexOf('void UnitOrders::Init(void)'))
Assert ($refresh.Contains('vrv::crosshair::Update();') -and $refresh.IndexOf('vrv::crosshair::Update();') -lt $refresh.IndexOf('if(!open) return;')) 'the UI tick takes the pack, the Esc menu shut or open.'
Assert ($init.Substring(0, $init.IndexOf("`n}")).Contains('vrv::crosshair::Begin();')) 'a mission reads the pack again.'
$build = [IO.File]::ReadAllText((Join-Path $repo 'build.cmd'))
foreach ($dll in 'Strategy02', 'Instant') {
	Assert ([regex]::IsMatch($build, '(?m)^set "SRC_' + $dll + '=%SRC_' + $dll + '%[^"\r\n]*shared\\CrosshairHost\.cpp')) "$dll.dll builds the packs."
}
$runtime = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\RuntimeData.h'))
Assert ($runtime.Contains('Exec(\"vrv_escape_crosshair.cfg\"); // VRV') -and $runtime.Contains('pageAction+"(\"|VrvEscapeCrosshair\"); // VRV\r\n"')) 'the escape screen runs the page and shuts it with the others.'
$bootstrap = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\WorkshopBootstrap.cpp'))
$stray = [regex]::Match($bootstrap, '(?s)\{L"VRV Crosshair",\{(.*?)\}\}')
Assert $stray.Success 'the bootstrap owns addon\VRV Crosshair.'
foreach ($name in @($reticles | ForEach-Object { "$_.dds" }) + @('cursor.dds', 'vrv_cursor.dds', 'vrv_cursor_32.dds')) { Assert ($stray.Groups[1].Value.Contains("L`"$name`"") -and $stray.Groups[1].Value.Contains("L`"$name.tmp`"")) "the bootstrap knows VRV's $name." }
$hostCode = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\CrosshairHost.cpp'))
Assert ($hostCode.Contains('if(!whole || (!resized && !Carries(pack, r)))') -and $hostCode.Contains('const bool resized = Resized(size, tint);') -and $hostCode.Contains('if(size == kSIZE_OWN) { fs::remove(table, error);')) '100 percent as drawn restores the original sprite table and unmodified pack files.'
Assert ($hostCode.Contains('"VrvEscapeCrosshair.Crosshair.Pick%d"') -and $hostCode.Contains('ShowPick(now);') -and $hostCode.Contains('ShowSize(now, size, cursorSize, tint, cursorSource);')) 'both live previews update while the page is up.'
Assert ($hostCode.Contains('Picture sheet = Sized(source, hud, size);') -and $hostCode.Contains('Colour(sheet, tint);') -and $hostCode.Contains('bytes[r] = PictureDds(sheet);') -and $hostCode.Contains('Minigun(source, hud,')) 'runtime reticles and minigun preview use the same nearest sampler at the game HUD scale, then the colour.'
# The cursor (T-508, T-996): default VRV arrow (vrv_cursor.cur -> vrv_cursor.dds,
# white outline + theme/custom interior fill, sized 25%..300%) or Basic Cursor.
Assert ($hostCode.Contains('vrv::extras::ParseList(ItemBytes(vrv::extras::kLIST), files)') -and $hostCode.Contains('DefaultCursorPicture(cursorSize, tint, themeRgb, cursor)') -and $hostCode.Contains('TintCursorMask(out, fillR, fillG, fillB);') -and $hostCode.Contains('SetThemeCursorRgb(') -and $hostCode.Contains('ActiveCursorPixels()')) 'default VRV arrow cursor tints interior with white outline preserved and supports Basic Cursor.'
Assert ($hostCode.Contains('s.settle >= kSETTLE_TICKS ? s.seen : s.tint') -and $hostCode.Contains('Store(now, size, cursorSize, s.tint);')) 'the colours and cursor size count once settled, and persist.'
Assert ($hostCode.Contains('{ "VrvEscapeCrosshair.Crosshair.Packs", "VrvEscapeCrosshair.Crosshair.Colours" }') -and $hostCode.Contains('const char *const kTAB_VAR = "vrv.crosshair.tab";') -and [regex]::IsMatch($hostCode, 'ShowTab\(\);\r?\n\tShowPick\(now\);')) 'the DLL shows the picked tab on every tick of the page.'
# The Esc menu is menu-scaled: the page made again and the Minigun's window
# both so (HUD-scaled windows are drawn hudScale times bigger again there).
Assert ($hostCode.Contains('IFace_ExecScaled(kPAGE_CFG, true);') -and $hostCode.Contains('IFace_ExecScaled(kPREVIEW_CFG, true);') -and -not $hostCode.Contains('IFace_ExecScaled(kPREVIEW_CFG, false)')) 'the page and the Minigun preview are made menu-scaled, as bzescape.cfg makes the page.'
Assert ($hostCode.Contains('!UsePreviewStream(kPAGE_CFG)) return;') -and $hostCode.Contains('!UsePreviewStream(kPREVIEW_CFG)) return false;') -and $hostCode.Contains('SetActiveStream(\"" + s.previewStream + "\"); }') -and $hostCode.Contains('|| !DoesFileExist(name))')) 'the preview stream is made active again, and its cfg found, before each Exec of its cfgs (T-653: a later stream hid them, Exec aborted the game).'
Assert ($page.Contains('CreateControl("SizePreview", "WINDOW")') -and $page.Contains('UseVar("vrv.crosshair.nowlabel");') -and $page.Contains('UseVar("vrv.crosshair.afterlabel");')) 'the menu owns the two preview containers and their labels.'
# CrosshairSize.h places the Minigun's window over the page's boxes by the
# page's numbers: they must be the page's.
$sizeCode = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\CrosshairSize.h'))
$k = @{}; foreach ($m in [regex]::Matches($sizeCode, '\b(k(?:BOXES|BOX|PAGE)_[A-Z]+) = (\d+)')) { $k[$m.Groups[1].Value] = [int]$m.Groups[2].Value }
$crosshairAt = [regex]::Match($page, 'CreateControl\("Crosshair", "WINDOW"\)\s*\{\s*Position\((\d+), (\d+)\);')
$boxesAt = [regex]::Match($page, 'CreateControl\("SizePreview", "WINDOW"\) \{ Position\((\d+), (\d+)\); Size\((\d+), (\d+)\);')
Assert ($page.Contains("Size($($k.kPAGE_W), $($k.kPAGE_H));") -and $crosshairAt.Success -and $boxesAt.Success -and
	[int]$crosshairAt.Groups[1].Value + [int]$boxesAt.Groups[1].Value -eq $k.kBOXES_X -and [int]$crosshairAt.Groups[2].Value + [int]$boxesAt.Groups[2].Value -eq $k.kBOXES_Y -and
	[int]$boxesAt.Groups[3].Value -eq $k.kBOXES_W -and [int]$boxesAt.Groups[4].Value -eq $k.kBOXES_H) 'CrosshairSize.h has the page''s size and its SizePreview boxes'' place.'
Assert ($page.Contains("CreateControl(`"Now`", `"WINDOW`") { Position(0, $($k.kBOX_TOP)); Size($($k.kBOX_W), $($k.kBOX_H));") -and $page.Contains("CreateControl(`"After`", `"WINDOW`") { Position($($k.kBOX_W), $($k.kBOX_TOP)); Size($($k.kBOX_W), $($k.kBOX_H));")) 'CrosshairSize.h has the Now and After boxes.'
Assert ($bootstrap.Contains('vrv::crosshair::ReleasePreview();') -and $hostCode.Contains('session->RetainFiles();') -and $hostCode.Contains('s.preview->RemoveFilesOnRelease();')) 'preview stream is released before its owned files are collected.'
# T-996: GamePrefsHost and MapPreparation wire HUD theme colour and cursor size into ConfigureCursors(),
# and Import-CurrentAsDefaults.ps1 captures all cursor settings and generated files.
$prefsHost = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\GamePrefsHost.cpp'))
Assert ($prefsHost.Contains('vrv::crosshair::ThemeCursorRgb(') -and $prefsHost.Contains('vrv::crosshair::SetThemeCursorRgb(') -and $prefsHost.Contains('vrv::crosshair::PatchCursorConfig(') -and $prefsHost.Contains('vrv::crosshair::ActiveCursorAsset(')) 'GamePrefsHost updates default cursor colour from HUD theme and co-writes size-scoped cursor DDS with ConfigureCursors().'
$mapPrep = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\MapPreparation.cpp'))
Assert ($mapPrep.Contains('vrv::crosshair::PatchCursorConfig(') -and $mapPrep.Contains('vrv::crosshair::TintCursorMask(') -and $mapPrep.Contains('vrv::crosshair::CursorDdsName(')) 'MapPreparation projects size-scoped default VRV cursor before the shell opens.'
$importScript = [IO.File]::ReadAllText((Join-Path $PSScriptRoot 'Import-CurrentAsDefaults.ps1'))
Assert ($importScript.Contains("Add-Tree 'addon\VRV Crosshair'") -and $importScript.Contains("Add-Tree 'Runtime\Colours'") -and $importScript.Contains("VRV-*.txt")) 'Import-CurrentAsDefaults.ps1 captures VRV-crosshair.txt, addon\VRV Crosshair\vrv_cursor.dds, and Runtime\Colours\bzgame_init*.cfg.'
$dllBase = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\DllBase.cpp'))
Assert ($dllBase.Contains('#include "EngineCrosshairSharp.h"') -and $dllBase.Contains('vrv::crosshairsharp::adapter.Install(') -and $dllBase.Contains('vrv::crosshairsharp::adapter.Remove()') -and ([regex]::Matches($dllBase, 'PrepareCrosshairSharp\(\);')).Count -eq 2) 'DllBase.cpp installs crosshair/cursor sharp sampler on InitialSetup and Load, and removes it on PostRun.'
Assert ($build.Contains('Test-EngineCrosshairSharp.ps1')) 'build.cmd guards native crosshair/cursor sharp hooks in Debug and Release.'
Write-Host "PASS: crosshair packs ($checks checks)."
