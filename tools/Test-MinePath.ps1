<#
T-709: the mine belt goes on the enemy's way to our base, not along a random
route, and never inside our own base. The geometry behind AiDispatch's choice
(MinePath.h) runs here without the engine, in the debug and release build.
#>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$vcvars = $env:VCVARS
if(-not $vcvars) {
	$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
	$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
	$vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
}
if(-not(Test-Path -LiteralPath $vcvars)) { throw 'MSVC Build Tools are required.' }
$work = Join-Path ([IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')) ('VRV-minepath-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
	$fixture = Join-Path $PSScriptRoot 'tests/MinePathTests.cpp'
	foreach($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
		$exe = Join-Path $work 'minepath.exe'
		$runner = Join-Path $work 'build.cmd'
		$shared = Join-Path $repo 'src/shared'
		[IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/minepath.obj`" `"$fixture`"`r`n", [Text.Encoding]::ASCII)
		& $env:ComSpec /d /c $runner | Out-Host
		if($LASTEXITCODE) { throw 'Mine path fixture did not compile.' }
		& $exe 2>&1 | Out-Host
		if($LASTEXITCODE) { throw 'Mine path fixture failed.' }
	}
} finally {
	Remove-Item -LiteralPath $work -Recurse -Force -ErrorAction SilentlyContinue
}
