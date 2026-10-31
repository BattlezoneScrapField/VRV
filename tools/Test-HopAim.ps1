<# The hop-out aim state (T-492): src/shared/HopAim.h executed without the game
in the debug and the release build, and the host wiring checked in the sources
the mission DLLs build. #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
function Assert([bool]$Ok, [string]$Text) { if (-not $Ok) { throw "FAIL: $Text" }; $script:checks++ }
$checks = 0
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-hopaim-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
	$vcvars = $env:VCVARS
	if (-not $vcvars) {
		$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
		$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
		$vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
	}
	$shared = Join-Path $repo 'src/shared'
	$fixture = Join-Path $PSScriptRoot 'tests/HopAimTests.cpp'
	foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
		$exe = Join-Path $work 'hopaim.exe'; $runner = Join-Path $work 'build.cmd'
		[IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/hopaim.obj`" `"$fixture`"`r`n", [Text.Encoding]::ASCII)
		& $env:ComSpec /d /c $runner | Out-Host
		if ($LASTEXITCODE) { throw 'Hop-out aim fixture did not compile.' }
		& $exe 2>&1 | Out-Host
		if ($LASTEXITCODE) { throw 'Hop-out aim fixture failed.' }
	}
} finally {
	if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-hopaim-*') { throw 'Unexpected fixture cleanup path.' }
	Remove-Item -LiteralPath $work -Recurse -Force
}
$dll = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/DllBase.cpp'))
Assert ($dll -match [regex]::Escape('#include "HopAim.h"')) 'DllBase includes the hop-out aim state.'
Assert (([regex]::Matches($dll, [regex]::Escape('vrv::hopaim::Arm('))).Count -eq 1) 'The view is armed in exactly one place.'
Assert (([regex]::Matches($dll, [regex]::Escape('vrv::hopaim::Due('))).Count -eq 1) 'The hop applies in exactly one place.'
Assert ($dll -match [regex]::Escape('SetPosition(me, m)')) 'The pilot gets the remembered facing.'
$build = [IO.File]::ReadAllText((Join-Path $repo 'build.cmd'))
foreach ($name in 'SRC_Strategy02', 'SRC_Instant', 'SRC_deathmatch01', 'SRC_mpinstant', 'SRC_StratCTF') {
	Assert ($build -match [regex]::Escape("$name=") -and $build -match [regex]::Escape('shared\DllBase.cpp')) "$name builds DllBase, so the hop-out aim is in every mission."
}
Write-Output "PASS: $checks hop-out aim wiring checks"
