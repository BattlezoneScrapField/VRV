<# The test cheats' state (src/shared/EngineCheats.h, T-837): the six cheat
bytes the 2.0.185 exe keeps behind its game.cheat handlers, and VRV sending a
command only to a cheat in the other state, so a reload does not switch the
player's cheats off. The callers must use it: UnitOrders::TestCheats and the
Map Creator host (MapPreparation.cpp) never loop the raw commands again, and a
map opened for editing plays as a sandbox (WorkshopBootstrap MapEditing). #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-engine-cheats-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
	$vcvars = $env:VCVARS
	if (-not $vcvars) {
		$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
		$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
		$vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
	}
	foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
		$exe = Join-Path $work 'enginecheats.exe'
		$runner = Join-Path $work 'build.cmd'
		[IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/enginecheats.obj`" `"$PSScriptRoot/tests/EngineCheatsTests.cpp`"`r`n", [Text.Encoding]::ASCII)
		& $env:ComSpec /d /c $runner
		if ($LASTEXITCODE) { throw 'Engine cheats fixture did not compile.' }
		& $exe
		if ($LASTEXITCODE) { throw 'Engine cheats fixture failed.' }
	}
	$strip = { param($path) ([IO.File]::ReadAllLines((Join-Path $repo $path)) | ForEach-Object { ($_ -split '//', 2)[0] }) -join "`n" }
	$orders = & $strip 'src/shared/UnitOrders.cpp'
	$prep = & $strip 'src/shared/MapPreparation.cpp'
	foreach ($code in @(@{ Name = 'UnitOrders.cpp'; Text = $orders }, @{ Name = 'MapPreparation.cpp'; Text = $prep })) {
		if ($code.Text -match 'for\s*\(\s*const\s+auto\s*\*\s*\w+\s*:\s*k(TEST|EDITOR)_CHEATS\s*\)\s*IFace_ConsoleCmd') {
			throw "$($code.Name) sends every test cheat command again; a local reload keeps the cheats and that switches them off (T-837)."
		}
		if (-not $code.Text.Contains('vrv::cheats::')) { throw "$($code.Name) does not read the cheats' state (EngineCheats.h)." }
	}
	$boot = & $strip 'src/shared/WorkshopBootstrap.cpp'
	if (-not $boot.Contains('vrv::editorload::Pending()') -or -not $boot.Contains('bool MapEditing()')) { throw 'A map loaded with the editor open must be an editing session (WorkshopBootstrap MapEditing).' }
	$instant = & $strip 'src/instant/InstantMission.cpp'
	if (-not ($instant -match 'm_Sandbox\s*=\s*m_Chill\s*\|\|\s*m_Editing')) { throw 'Instant must play an editing session as a sandbox (no strategy, no recycler built into the map).' }
	Write-Host 'PASS: engine cheats, idempotent test cheats and editing sandbox.'
} finally {
	if (Test-Path -LiteralPath $work) { Remove-Item -LiteralPath $work -Recurse -Force }
}
