<# Executes production enemy searches with different peer enumerations and handles. #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference = 'Stop'
$repo = if ($SourceRoot) { (Resolve-Path -LiteralPath $SourceRoot).Path } else { Split-Path $PSScriptRoot -Parent }
$vcvars = $env:VCVARS
if (-not $vcvars) {
    $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
    if ($vs) { $vcvars = Join-Path $vs 'VC\Auxiliary\Build\vcvars32.bat' }
}
if (-not $vcvars -or -not (Test-Path -LiteralPath $vcvars)) { throw 'MSVC Build Tools are required.' }
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-object-scan-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'), @'
#pragma once
#include <stddef.h>
typedef int Handle;
struct Vector { float x,y,z; Vector(float X=0,float Y=0,float Z=0):x(X),y(Y),z(Z){} };
'@, [Text.Encoding]::ASCII)
    $shared = Join-Path $repo 'src/shared'
    $fixture = Join-Path $PSScriptRoot 'tests/ObjectScanTests.cpp'
    $exe = Join-Path $work 'scan.exe'
    $runner = Join-Path $work 'build.cmd'
    [IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /MT /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\scan.obj`" `"$fixture`"`r`n", [Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if ($LASTEXITCODE) { throw 'Object-scan fixture did not compile.' }
    & $exe
    if ($LASTEXITCODE) { throw 'Object-scan fixture failed.' }
} finally {
    $full = [IO.Path]::GetFullPath($work)
    if ((Split-Path $full -Parent) -ine $tempRoot -or (Split-Path $full -Leaf) -notlike 'VRV-object-scan-*') { throw 'Unexpected fixture cleanup path.' }
    if (Test-Path -LiteralPath $full) { Remove-Item -LiteralPath $full -Recurse -Force }
}
