<# The crosshair packs (T-499): src/shared/Crosshair.h executed without the
game in the debug and the release build; each pack's sources in crosshair\
build into exactly the files the item carries (tools/New-CrosshairPack.ps1)
and crosshair\SOURCES.md records each one; the package lists them; the Esc
menu's VRV Crosshair page, opened from VRV Screen, picks a pack and shows
the reticles; the DLL carries the page and the packs into the profile. #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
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
		& $exe 2>&1 | Out-Host
		if ($LASTEXITCODE) { throw 'Crosshair fixture failed.' }
		$list = @(& $exe list)
	}

	$reticles = @($list | Where-Object { $_ -like 'reticle *' } | ForEach-Object { $_.Substring(8) })
	$packs = @($list | Where-Object { $_ -like 'pack *' } | ForEach-Object { $p = $_.Split(' '); [pscustomobject]@{ Name = $p[1]; Prefix = $p[2] } })
	Assert ($reticles.Count -eq 10 -and $packs.Count -ge 1) "the DLL lists its reticles and packs ($($reticles.Count), $($packs.Count))."

	# The sources build into exactly the item's files.
	$built = Join-Path $work 'built'
	& (Join-Path $PSScriptRoot 'New-CrosshairPack.ps1') -OutDir $built | Out-Host
	$data = Join-Path $repo 'mod\Data\Crosshair'
	$sources = [IO.File]::ReadAllText((Join-Path $repo 'crosshair\SOURCES.md'))
	foreach ($pack in $packs) {
		Assert ($sources.Contains("## $($pack.Name)")) "crosshair\SOURCES.md records $($pack.Name)."
		foreach ($reticle in $reticles) {
			$png = Join-Path $repo "crosshair\$($pack.Name)\$reticle.png"
			Assert (Test-Path -LiteralPath $png) "$($pack.Name) has its source $reticle.png."
			$head = [IO.File]::ReadAllBytes($png)
			$pngWidth = [int]$head[16] * 16777216 + [int]$head[17] * 65536 + [int]$head[18] * 256 + [int]$head[19]
			$pngHeight = [int]$head[20] * 16777216 + [int]$head[21] * 65536 + [int]$head[22] * 256 + [int]$head[23]
			Assert ($head[1] -eq 0x50 -and $pngWidth -eq 512 -and $pngHeight -eq 512) "$reticle.png is a 512 x 512 PNG, as the game's sheet."
			$file = "$($pack.Prefix)$reticle.dds"
			$item = Join-Path $data $file
			Assert (Test-Path -LiteralPath $item) "the item carries $file."
			$hash = (Get-FileHash -LiteralPath $item -Algorithm SHA256).Hash.ToLowerInvariant()
			Assert ($hash -eq (Get-FileHash -LiteralPath (Join-Path $built $file) -Algorithm SHA256).Hash.ToLowerInvariant()) "$file is what its source builds."
			$bytes = [IO.File]::ReadAllBytes($item)
			Assert ([Text.Encoding]::ASCII.GetString($bytes, 0, 4) -eq 'DDS ' -and [BitConverter]::ToInt32($bytes, 12) -eq 512 -and [BitConverter]::ToInt32($bytes, 16) -eq 512) "$file is a 512 x 512 DDS."
			Assert ([regex]::IsMatch($sources, "(?m)^\| $reticle \|[^\r\n]*\| ``$($hash.Substring(0, 12))``")) "crosshair\SOURCES.md records $reticle as built ($($hash.Substring(0, 12)))."
		}
	}
	Assert (@(Get-ChildItem -LiteralPath $data -File).Count -eq 10 * $packs.Count) 'mod\Data\Crosshair holds the packs'' files only.'
	$package = @(& (Join-Path $PSScriptRoot 'Get-PackageData.ps1') | ForEach-Object { $_.Relative })
	foreach ($f in Get-ChildItem -LiteralPath $data -File) { Assert ($package -contains "Data/Crosshair/$($f.Name)") "the package carries $($f.Name)." }
	Assert ($package -contains 'Data/Config/Escape/vrv_escape_crosshair.cfg') 'the package carries the VRV Crosshair page.'
} finally {
	if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-crosshair-test-*') { throw 'Unexpected fixture cleanup path.' }
	Remove-Item -LiteralPath $work -Recurse -Force
}

# The page: a radio a pack, the reticles as the game shows them now and each
# pack's, back to VRV Screen and Play; VRV Screen opens it, the main menu's
# copy of VRV Screen has no mission DLL to open it.
$escape = Join-Path $repo 'mod\Data\Config\Escape'
$page = [IO.File]::ReadAllText((Join-Path $escape 'vrv_escape_crosshair.cfg'))
Assert ($page.Contains('CreateControl("VrvEscapeCrosshair", "WINDOW")') -and $page.Contains('Title("VRV Crosshair");') -and $page.Contains('CreateControl("Crosshair", "WINDOW")')) 'the page is VrvEscapeCrosshair, VRV Crosshair.'
$all = @([pscustomobject]@{ Name = 'Standard'; Prefix = '' }) + $packs
for ($p = 0; $p -lt $all.Count; $p++) {
	Assert ([regex]::IsMatch($page, '(?s)CreateControl\("Pack' + $p + '", "BUTTON"\)\s*\{[^{}]*"RADIO"[^{}]*UseVar\("vrv\.crosshair\.pack"\);\s*Value\(' + $p + '\);')) "the page's Pack$p picks pack $p."
}
for ($r = 0; $r -lt $reticles.Count; $r++) {
	Assert ($page.Contains("CreateControl(`"Now$r`", `"STATIC`") { Position($(66 * $r), 48); Size(60, 60); Image(`"$($reticles[$r]).dds`", 0, 0, 512, 512);")) "the page shows the game's $($reticles[$r]) now."
	for ($p = 1; $p -lt $all.Count; $p++) {
		Assert ($page.Contains("CreateControl(`"Pack$($p)Sheet$r`", `"STATIC`")") -and $page.Contains("Image(`"$($all[$p].Prefix)$($reticles[$r]).dds`", 0, 0, 512, 512);")) "the page shows $($all[$p].Name)'s $($reticles[$r])."
	}
}
Assert ($page.Contains('OnEvent("BackToScreen") { Cmd("script.vrv.escape.openscreen"); }') -and $page.Contains('OnEvent("BackToGame") { Cmd("script.vrv.escape.opengame"); }')) 'the page goes back to VRV Screen and to Play.'
Assert ($page.Contains('from the next start of the game')) 'the page says a pack counts from the next start.'
foreach ($m in [regex]::Matches($page, 'Position\((\d+), (\d+)\); Size\((\d+), (\d+)\);')) {
	Assert ([int]$m.Groups[1].Value + [int]$m.Groups[3].Value -le 660 -and [int]$m.Groups[2].Value + [int]$m.Groups[4].Value -le 272) 'the sheets stay inside the page, above its buttons.'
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
foreach ($reticle in $reticles) { Assert ($stray.Groups[1].Value.Contains("L`"$reticle.dds`"") -and $stray.Groups[1].Value.Contains("L`"$reticle.dds.tmp`"")) "the bootstrap knows VRV's $reticle.dds." }
$hostCode = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\CrosshairHost.cpp'))
Assert ($hostCode.Contains('fs::remove(folder, error); // only while empty') -and $hostCode.Contains('half a pack is no pack')) 'the game''s own pack takes VRV''s copies away; half a pack is none.'
Write-Host "PASS: crosshair packs ($checks checks)."
