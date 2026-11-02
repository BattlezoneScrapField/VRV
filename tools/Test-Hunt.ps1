<# Executes the production Hunt controller with deterministic world/order/save fixtures. #>
[CmdletBinding()]
param([string]$SourceRoot, [string]$HuntSource)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) { (Resolve-Path -LiteralPath $SourceRoot).Path } else { Split-Path $PSScriptRoot -Parent }
$vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$vcvars=$env:VCVARS
if(-not $vcvars) { $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath; $vcvars=Join-Path $vs 'VC\Auxiliary\Build\vcvars32.bat' }
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-hunt-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $impl=[IO.File]::ReadAllText($(if($HuntSource) {(Resolve-Path -LiteralPath $HuntSource).Path} else {Join-Path $repo 'src/shared/HuntTactics.cpp'}))
    $impl=[regex]::Replace($impl,'(?m)^#include "[^"\r\n]+"\r?\n','')
    $impl=$impl.Replace('#include <AiCmds.h>','')
    [IO.File]::WriteAllText((Join-Path $work 'hunt_impl.inc'),$impl,[Text.UTF8Encoding]::new($false))
    $shim=@'
#pragma once
#include <stddef.h>
typedef int Handle;
enum { MAX_TEAMS=16 };
struct Vector { float x,y,z; Vector(float X=0,float Y=0,float Z=0):x(X),y(Y),z(Z){} };
static void GetFront(Handle,Vector&);
'@
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'),$shim,[Text.Encoding]::ASCII)
    $fixture=Join-Path $PSScriptRoot 'tests/HuntTests.cpp'; $shared=Join-Path $repo 'src/shared'
    $exe=Join-Path $work 'hunt.exe'; $runner=Join-Path $work 'build.cmd'
    $fixtureFailed=$false
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /std:c++17 $flags /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\hunt.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) { throw 'Hunt fixture did not compile.' }
        & $exe
        if($LASTEXITCODE) { $fixtureFailed=$true }
    }
    if($fixtureFailed) {throw 'Hunt fixture failed.'}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-hunt-*') { throw 'Unexpected fixture cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
