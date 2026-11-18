<# Executes the production scrap absorb helper with a deterministic object world. #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) { (Resolve-Path -LiteralPath $SourceRoot).Path } else { Split-Path $PSScriptRoot -Parent }
$vcvars=$env:VCVARS
if(-not $vcvars) {
    $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
    if($vs) { $vcvars=Join-Path $vs 'VC\Auxiliary\Build\vcvars32.bat' }
}
if(-not $vcvars -or -not(Test-Path -LiteralPath $vcvars)) { throw 'MSVC Build Tools are required.' }
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-absorb-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $shim=@'
#pragma once
#include <stddef.h>
typedef int Handle;
enum { MAX_TEAMS=16 };
enum { Get_GOClass, Get_CFG, Get_EntityType };
struct Vector { float x,y,z; Vector(float X=0,float Y=0,float Z=0):x(X),y(Y),z(Z){} };
'@
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'),$shim,[Text.Encoding]::ASCII)
    $fixture=Join-Path $PSScriptRoot 'tests/ScrapAbsorbTests.cpp'; $shared=Join-Path $repo 'src/shared'
    $exe=Join-Path $work 'absorb.exe'; $runner=Join-Path $work 'build.cmd'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /std:c++17 /MT /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\absorb.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) { throw 'Scrap absorb fixture did not compile.' }
    & $exe
    if($LASTEXITCODE) { throw 'Scrap absorb fixture failed.' }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-absorb-*') { throw 'Unexpected fixture cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
