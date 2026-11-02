<# Executes the production wreck callbacks with inertial flight and terrain fixtures. #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-wreck-motion-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $shared=Join-Path $repo 'src/shared'
    Copy-Item -LiteralPath (Join-Path $shared 'ClassicWrecks.cpp') -Destination (Join-Path $work 'wreck_impl.inc')
    $motion=[IO.File]::ReadAllText((Join-Path $shared 'ClassicWrecks.cpp'))
    $hasPrediction=if($motion.Contains('void UpdatePredictedClassicWrecks(')) {'1'} else {'0'}
    [IO.File]::WriteAllText((Join-Path $work 'wreck_prediction.inc'),"#define VRV_HAS_PREDICTED_WRECKS $hasPrediction`r`n",[Text.Encoding]::ASCII)
    $base=[IO.File]::ReadAllText((Join-Path $shared 'DllBase.cpp'))
    $load=[regex]::Match($base,'(?s)bool DLLAPI Load\(bool misnSave\).*?\n\}').Value.Replace('DLLAPI ','')
    if(-not $load) {throw 'Production Load callback missing.'}
    [IO.File]::WriteAllText((Join-Path $work 'wreck_load.inc'),$load,[Text.UTF8Encoding]::new($false))
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'),@'
#pragma once
using Handle=int;
typedef int DLLAudioHandle;
struct Vector {float x,y,z;Vector(float X=0,float Y=0,float Z=0):x(X),y(Y),z(Z){}};
struct Matrix {Vector right,up,front,posit;Matrix():right(1,0,0),up(0,1,0),front(0,0,1){} Matrix(Vector r,Vector u,Vector f,Vector p):right(r),up(u),front(f),posit(p){}};
enum {Get_CFG,Get_EntityType};
'@,[Text.Encoding]::ASCII)
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $fixture=Join-Path $PSScriptRoot 'tests/ClassicWrecksTests.cpp'
    $exe=Join-Path $work 'wreck.exe';$runner=Join-Path $work 'build.cmd'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /std:c++17 /MT /fp:precise /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\wreck.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) {throw 'Wreck fixture did not compile.'}
    & $exe
    if($LASTEXITCODE) {throw 'Wreck motion fixture failed.'}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-wreck-motion-*') {throw 'Unexpected wreck fixture path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
