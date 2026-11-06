<# Execute the production all-race recycler controller without the game SDK, and the
   computer's recycler (T-686): CpuDirector::DeployRecycler from CpuDirector.cpp with
   DeployWatch.h against a small fake world (tests/DeployWatchTests.cpp). #>
[CmdletBinding()]
param([string]$DirectorSource,[string]$WatchHeader)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-recycler-deploy-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'),@'
#pragma once
#include <cstddef>
using Handle=int;
constexpr int MAX_TEAMS=16,Get_GOClass=1;
struct Vector {float x,y,z;Vector(float X=0,float Y=0,float Z=0):x(X),y(Y),z(Z){}};
struct Matrix {Vector right,up,front,posit;};
int GetCurWorld();bool GetAllGameObjectHandles(size_t&,Handle*);
bool IsAround(Handle);bool IsAlive2(Handle);bool IsPlayer(Handle);bool IsDeployed(Handle);
void GetObjInfo(Handle,int,char*);int GetTeamNum(Handle);int GetCurrentCommand(Handle);
void SetCommand(Handle,int,int);void GetPosition(Handle,Vector&);
float GetTerrainMinX();float GetTerrainMaxX();float GetTerrainMinZ();float GetTerrainMaxZ();
bool Vrv185SetDeployQuarter(Handle,int);
'@,[Text.Encoding]::ASCII)
    # Use the public command constants already recorded by the repository's
    # SDK-independent fixture instead of copying the installed SDK header.
    [IO.File]::WriteAllText((Join-Path $work 'AiCmds.h'),@'
#pragma once
enum {CMD_NONE,CMD_SELECT,CMD_STOP,CMD_GO,CMD_ATTACK,CMD_FOLLOW,CMD_FORMATION,
 CMD_PICKUP,CMD_DROPOFF,CMD_UNDEPLOY,CMD_DEPLOY,CMD_NO_DEPLOY,CMD_GET_REPAIR,
 CMD_GET_RELOAD,CMD_GET_WEAPON,CMD_GET_CAMERA,CMD_GET_BOMB,CMD_DEFEND,CMD_RESCUE,
 CMD_RECYCLE,CMD_SCAVENGE,CMD_HUNT,CMD_BUILD};
'@,[Text.Encoding]::ASCII)
    $fixture=Join-Path $PSScriptRoot 'tests/RecyclerDeployTests.cpp'
    $shared=Join-Path $repo 'src/shared';$exe=Join-Path $work 'recycler.exe';$runner=Join-Path $work 'build.cmd'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /D VRV_PUBLIC_185 /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/recycler.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Recycler deployment fixture did not compile.'}
        & $exe
        if($LASTEXITCODE) {throw 'Recycler deployment fixture failed.'}
    }

    # T-686: the production function, cut out of CpuDirector.cpp.
    if(-not $DirectorSource) {$DirectorSource=Join-Path $shared 'CpuDirector.cpp'}
    if($WatchHeader) {Copy-Item -LiteralPath $WatchHeader -Destination (Join-Path $work 'DeployWatch.h')}
    $director=[IO.File]::ReadAllText($DirectorSource)
    $body=[regex]::Match($director,'(?ms)^void CpuDirector::DeployRecycler\(int k\).*?^\}')
    if(-not $body.Success) {throw 'FAIL: CpuDirector::DeployRecycler not found.'}
    [IO.File]::WriteAllText((Join-Path $work 'deploy_body.inc'),$body.Value,[Text.UTF8Encoding]::new($false))
    if($director -notmatch '#include "DeployWatch\.h"') {throw 'FAIL: CpuDirector.cpp does not include DeployWatch.h.'}
    if($director -notmatch '\(m_TurnCounter % \(vrv::deploywatch::kCHECK_SECONDS \* TPS\)\) == 1') {throw 'FAIL: the deploy check does not run on kCHECK_SECONDS.'}
    if($body.Value -match 'GroundNear\(where, 20\.0f, 20\.0f \+') {throw 'FAIL: the relocation radius grows without a cap again.'}
    $fixture=Join-Path $PSScriptRoot 'tests/DeployWatchTests.cpp';$exe=Join-Path $work 'deploywatch.exe'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/deploywatch.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Computer recycler fixture did not compile.'}
        & $exe
        if($LASTEXITCODE) {throw 'Computer recycler fixture failed.'}
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-recycler-deploy-*') {throw 'Unexpected recycler fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
