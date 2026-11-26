<# TAP adapter: the Destroy fourth-mode Hunt oracle is the predicate.
   Compiles tools/tests/HuntDestroyTests.cpp against src/shared and reports one
   TAP test; exits 1 when the fixture fails to compile or fails. #>
[CmdletBinding()]
param([string]$SourceRoot, [string]$HuntSource)
$failed = 0
$detail = ''
try {
    $ErrorActionPreference='Stop'
    $repo=if($SourceRoot) { (Resolve-Path -LiteralPath $SourceRoot).Path } else { Split-Path $PSScriptRoot -Parent }
    $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    $vcvars=$env:VCVARS
    if(-not $vcvars) { $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath; $vcvars=Join-Path $vs 'VC\Auxiliary\Build\vcvars32.bat' }
    $tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
    $work=Join-Path $tempRoot ('VRV-huntdestroy-'+[guid]::NewGuid().ToString('N'))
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
        $fixture=Join-Path $PSScriptRoot 'tests/HuntDestroyTests.cpp'; $shared=Join-Path $repo 'src/shared'
        $exe=Join-Path $work 'huntdestroy.exe'; $runner=Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /std:c++17 /O2 /Oy- /MT /D NDEBUG /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\huntdestroy.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner | Out-Null
        if($LASTEXITCODE) { throw 'HuntDestroy fixture did not compile.' }
        & $exe | Out-Null
        if($LASTEXITCODE) { throw 'HuntDestroy fixture failed.' }
    } finally {
        if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-huntdestroy-*') { throw 'Unexpected HuntDestroy fixture cleanup path.' }
        Remove-Item -LiteralPath $work -Recurse -Force
    }
} catch {
    $failed = 1
    $detail = [string]$_
}
Write-Output 'TAP version 13'
Write-Output '1..1'
if ($detail) { Write-Output ('# oracle: ' + ($detail -replace '#','')) }
if ($failed) { Write-Output 'not ok 1 - production Hunt Destroy fourth mode accepts all craft' }
else { Write-Output 'ok 1 - production Hunt Destroy fourth mode accepts all craft' }
Write-Output '# tests 1'
Write-Output ('# pass ' + (1 - $failed))
Write-Output "# fail $failed"
Write-Output '# skipped 0'
Write-Output '# cancelled 0'
exit $failed
