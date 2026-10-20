<# Executes the pure identity, wire-format and complete-selection journal core. No game or SDK required. #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference = 'Stop'
$repo = if ($SourceRoot) { (Resolve-Path -LiteralPath $SourceRoot).Path } else { Split-Path $PSScriptRoot -Parent }
$vcvars = $env:VCVARS
if (-not $vcvars) {
	$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
	$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
	$vcvars = Join-Path $vs 'VC\Auxiliary\Build\vcvars32.bat'
}
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-mpi-intent-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
	$shared = Join-Path $repo 'src/shared'
	$fixture = Join-Path $PSScriptRoot 'tests/MpiIntentTests.cpp'
	$exe = Join-Path $work 'intent.exe'
	$runner = Join-Path $work 'build.cmd'
	$commands = "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /MT /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\intent.obj`" `"$fixture`"`r`n"
	[IO.File]::WriteAllText($runner, $commands, [Text.Encoding]::ASCII)
	& $env:ComSpec /d /c $runner
	if ($LASTEXITCODE) { throw 'MPI intent fixture did not compile.' }
	& $exe
	if ($LASTEXITCODE) { throw 'MPI intent fixture failed.' }
} finally {
	$full = [IO.Path]::GetFullPath($work)
	if ((Split-Path $full -Parent) -ine $tempRoot -or (Split-Path $full -Leaf) -notlike 'VRV-mpi-intent-*') { throw 'Unexpected fixture cleanup path.' }
	if (Test-Path -LiteralPath $full) { Remove-Item -LiteralPath $full -Recurse -Force }
}
