<# Sound points (src/shared/SoundPoints.h, T-838): the label that carries a
point's settings, the volume and pan VRV plays it with, the file's rate, the
pauses and the Sounds list, without the game, in debug and release builds.
Then the files around it: the shipped ODF, the package line, the build lists
and the mission's hooks. The game's side (SoundPointsHost.cpp) is built by
build.cmd and checked in play. #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-sound-points-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
$checks = 0
function Assert([bool]$Ok, [string]$What) { if (-not $Ok) { throw "FAIL: $What" }; $script:checks++ }
try {
	$vcvars = $env:VCVARS
	if (-not $vcvars) {
		$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
		$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
		$vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
	}
	foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
		$exe = Join-Path $work 'soundpoints.exe'
		$runner = Join-Path $work 'build.cmd'
		[IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/soundpoints.obj`" `"$PSScriptRoot/tests/SoundPointsTests.cpp`"`r`n", [Text.Encoding]::ASCII)
		& $env:ComSpec /d /c $runner
		if ($LASTEXITCODE) { throw 'Sound points fixture did not compile.' }
		& $exe
		if ($LASTEXITCODE) { throw 'Sound points fixture failed.' }
	}

	# The point's ODF: an ObjectSpawn that spawns nothing, hidden and without collision.
	$odfPath = Join-Path $repo 'mod/Data/Editor/vrv_sndpoint.odf'
	$odf = [IO.File]::ReadAllText($odfPath)
	$header = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/SoundPoints.h'))
	Assert ($header.Contains('kODF = "vrv_sndpoint"')) 'the DLL names the shipped ODF.'
	Assert ($odf -match '(?m)^classLabel = "objectspawn"') 'the point is an ObjectSpawn (hidden outside the editor).'
	Assert ($odf -match '(?m)^\[ObjectSpawnClass\]') 'the ODF has its ObjectSpawn section.'
	Assert ($odf -notmatch '(?m)^spawnName\s*=\s*"\S') 'the point spawns nothing.'
	Assert ($odf -notmatch '(?m)^soundAmbient') 'the point has no ambient sound of its own (the DLL plays it).'
	Assert ($odf -match '(?m)^canCollide = false') 'nothing collides with the point.'
	Assert ($odf -match '(?m)^collisionRadius = 0') 'the point has no collision radius.'
	Assert (@([IO.File]::ReadAllBytes($odfPath) | Where-Object { $_ -gt 126 }).Count -eq 0) 'the ODF is ASCII.'

	# The package carries it; the build has the host; the mission runs it.
	$package = [IO.File]::ReadAllText((Join-Path $PSScriptRoot 'Get-PackageData.ps1'))
	Assert ($package.Contains("'Data/Editor/vrv_sndpoint.odf'")) 'the package carries vrv_sndpoint.odf.'
	$build = [IO.File]::ReadAllText((Join-Path $repo 'build.cmd'))
	Assert (([regex]::Matches($build, [regex]::Escape('shared\SoundPointsHost.cpp'))).Count -eq 2) 'Strategy02 and Instant build the sound points host.'
	$orders = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/UnitOrders.cpp'))
	Assert ($orders.Contains('vrv::soundpoints::Begin();')) 'a mission start finds the points again.'
	Assert ($orders.Contains('vrv::soundpoints::Update(editing, open);')) 'the UI tick plays them and runs the tab.'
	Assert ($orders.Contains('vrv::soundpoints::Release();')) 'the mission end stops their sounds.'
	$refresh = $orders.IndexOf('void UnitOrders::RefreshEscape')
	$update = $orders.IndexOf('vrv::soundpoints::Update(editing, open);')
	$leave = $orders.IndexOf('if(!open) return;', $refresh)
	Assert ($refresh -ge 0 -and $update -gt $refresh -and $update -lt $leave) 'the points play before the tick leaves a closed menu.'
	$fixture = [IO.File]::ReadAllText((Join-Path $PSScriptRoot 'tests/PreferencesTests.cpp'))
	Assert ($fixture.Contains('namespace soundpoints')) 'the preferences fixture stubs the sound points.'

	# The host keeps to the tab's names and to local sound.
	$hostText = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/SoundPointsHost.cpp'))
	Assert (-not $hostText.Contains('GetRandomFloat')) 'the points never draw from the game''s random numbers (lockstep state).'
	Assert (-not $hostText.Contains('StartSoundEffect')) 'the points play as local 2D audio, not game sounds.'
	Assert (-not (Test-Path -LiteralPath (Join-Path $repo 'src/shared/EditorSoundLoop.h'))) 'T-716''s sound loop ODF writer is gone.'
	Write-Host "PASS: sound point fixture (debug and release) and $checks file checks."
} finally {
	if (Test-Path -LiteralPath $work) { Remove-Item -LiteralPath $work -Recurse -Force }
}
