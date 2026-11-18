<# T-936: one service pod credits one refresh to one craft, once. The engine
   repeats PrePickupPowerup every frame a craft stands on a pod it keeps
   allowing, so ServiceRefresh.h PrePickedUp must credit (craft, pod) once
   and queue no effect for repeats. The credit path runs against stubbed
   engine headers (ScriptUtils.h, MapUtils.h, VrvLog.h written into the work
   dir, shadowing the real ones the way Test-Automation.ps1 stubs its engine
   side); the pocket and the trip rules are the real engine-free headers the
   mission DLL compiles. #>
[CmdletBinding()]
param([string]$CoreSource,[string]$PocketSource,[string]$TripSource)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$shared=Join-Path $repo 'src/shared'
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-service-refresh-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
function Assert([bool]$Ok,[string]$What) {if(-not $Ok) {throw "FAIL: $What"}; Write-Host "PASS: $What"}
try {
    # The header under test always lands in the work dir: its quoted includes
    # (MapUtils.h, VrvLog.h) then resolve to the stubs below, while
    # ServiceTrip.h and PocketService.h fall through to the real engine-free
    # headers in src/shared.
    Copy-Item -LiteralPath $(if($CoreSource) {$CoreSource} else {Join-Path $shared 'ServiceRefresh.h'}) -Destination (Join-Path $work 'ServiceRefresh.h')
    if($PocketSource) {Copy-Item -LiteralPath $PocketSource -Destination (Join-Path $work 'PocketService.h')}
    if($TripSource) {Copy-Item -LiteralPath $TripSource -Destination (Join-Path $work 'ServiceTrip.h')}

    # The engine's types and names (ScriptUtils.h), stubbed the way
    # Test-Automation.ps1 stubs them.
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'),@'
#pragma once
typedef int Handle;
struct Vector {float x,y,z;Vector(float X=0,float Y=0,float Z=0):x(X),y(Y),z(Z){}};
struct Matrix {Vector right;float rightw;Vector up;float upw;Vector front;float frontw;Vector posit;float positw;};
enum ObjectInfoType {Get_CFG,Get_GOClass};
'@,[Text.Encoding]::ASCII)
    # The ODF helpers of MapUtils.h: the class route of ServicePod needs none
    # of them (GetObjInfo answers CLASS_POWERUP_SERVICE), and the ODF walk
    # must find nothing behind the stub.
    [IO.File]::WriteAllText((Join-Path $work 'MapUtils.h'),@'
#pragma once
#include <string.h>
inline void CleanODFName(char *Name)
{
    if(Name == NULL) return;
    if(char *colon = strchr(Name, ':')) *colon = '\0';
    const size_t len = strlen(Name);
    if((len >= 4) && (_stricmp(Name + len - 4, ".odf") == 0)) Name[len - 4] = '\0';
}
inline bool OpenODF(const char *) {return false;}
inline int GetODFString(const char *, const char *, const char *, size_t, char *value, const char *) {if(value) value[0] = '\0'; return 0;}
inline bool CloseODF(const char *) {return true;}
'@,[Text.Encoding]::ASCII)
    [IO.File]::WriteAllText((Join-Path $work 'VrvLog.h'),@'
#pragma once
void VrvLog(const char *format, ...);
'@,[Text.Encoding]::ASCII)

    # The mission DLLs route the engine's callback through the shared helper,
    # and drain the queued effects on every turn.
    foreach($dll in @('src/instant/InstantMission.cpp','src/strategy/VRVStrat.cpp')) {
        $text=[IO.File]::ReadAllText((Join-Path $repo $dll))
        Assert ($text -match 'vrv::servicefx::PrePickedUp\(curWorld, me, powerupHandle\);') "$dll routes PrePickupPowerup through the shared credit helper"
        Assert ($text -match 'vrv::servicefx::Flush\(\);') "$dll drains the queued refreshes on its turn"
    }

    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        if($vs) {$vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'}
    }
    if(-not $vcvars -or -not(Test-Path -LiteralPath $vcvars)) {throw 'MSVC Build Tools are required.'}

    foreach($optimization in @('/MT','/Od /MTd /D _DEBUG')) {
        $exe=Join-Path $work 'ServiceRefreshTests.exe'
        $fixture=Join-Path $PSScriptRoot 'tests/ServiceRefreshTests.cpp'
        $runner=Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W3 /std:c++17 $optimization /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/tests.obj`" `"$fixture`"",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'ServiceRefreshTests did not compile.'}
        & $exe
        if($LASTEXITCODE) {throw 'ServiceRefreshTests failed.'}
    }
    Write-Host 'PASS: service refresh credit checks in debug and release.'
} finally {
    $resolved=[IO.Path]::GetFullPath($work)
    if((Split-Path $resolved -Parent) -ine $tempRoot -or (Split-Path $resolved -Leaf) -notlike 'VRV-service-refresh-*'){throw 'Unexpected service refresh fixture cleanup path.'}
    Remove-Item -LiteralPath $resolved -Recurse -Force
}
