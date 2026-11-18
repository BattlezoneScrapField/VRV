<# The map radar's heading stick (src/shared/EngineMapHeading.h; T-837, T-845,
T-847): its length as a share of the radar's width (default 15 %), and with
Stick = radar the player's craft's rangeScan at the map's scale. The callers
must feed it: GamePrefsHost sets the switch before the patch and reads the
player's rangeScan, HudTunerHost follows it every UI tick. #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-map-heading-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
	$vcvars = $env:VCVARS
	if (-not $vcvars) {
		$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
		$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
		$vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
	}
	foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
		$exe = Join-Path $work 'mapheading.exe'
		$runner = Join-Path $work 'build.cmd'
		[IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/mapheading.obj`" `"$PSScriptRoot/tests/MapHeadingTests.cpp`"`r`n", [Text.Encoding]::ASCII)
		& $env:ComSpec /d /c $runner
		if ($LASTEXITCODE) { throw 'Map heading fixture did not compile.' }
		& $exe
		if ($LASTEXITCODE) { throw 'Map heading fixture failed.' }
	}
	$strip = { param($path) ([IO.File]::ReadAllLines((Join-Path $repo $path)) | ForEach-Object { ($_ -split '//', 2)[0] }) -join "`n" }
	$host_ = & $strip 'src/shared/GamePrefsHost.cpp'
	if (-not ($host_ -match 'stick\.Reach\(\s*reach\s*\)\s*;\s*\n?\s*s\.stickError\s*=\s*vrv::mapheading::stick\.Set\(')) { throw 'GamePrefsHost must give the stick its reach switch before Set (Set with share 0 would remove the patch).' }
	if (-not $host_.Contains('"rangeScan"') -or -not $host_.Contains('stick.Range(')) { throw "GamePrefsHost must read the player's rangeScan for Stick = radar." }
	$tuner = & $strip 'src/shared/HudTunerHost.cpp'
	if (-not $tuner.Contains('FollowMapStick()')) { throw 'HudTunerHost must follow the stick every UI tick.' }
	$prefs = & $strip 'src/shared/GamePrefs.h'
	if (-not ($prefs -match '"radar\.map\.stick",\s*kNUMBER,\s*kRADAR_GRID,\s*8,\s*1,\s*5,\s*SET_PERCENT,\s*0,\s*100,\s*15\s*\}')) { throw 'Map stick % defaults to 15 (T-845).' }
	if (-not ($prefs -match '"radar\.map\.reach",\s*kSWITCH,\s*kRADAR_GRID,\s*8,\s*1,\s*6,\s*SET_SWITCH,\s*0,\s*1,\s*0\s*\}')) { throw 'Stick = radar is a switch under Map stick %, off by default (T-847).' }
	Write-Host 'PASS: map radar heading stick, its share and radar reach.'
} finally {
	if (Test-Path -LiteralPath $work) { Remove-Item -LiteralPath $work -Recurse -Force }
}
