<# Executes the production bounded local movement observer, without game writes. #>
[CmdletBinding()]
param([string]$SourceRoot, [string]$DllSource)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-motion-trace-'+[guid]::NewGuid().ToString('N'))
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
using Handle=int;
struct Vector {float x,y,z;Vector(float X=0,float Y=0,float Z=0):x(X),y(Y),z(Z){}};
struct Matrix {Vector right,up,front,posit;};
bool DoesFileExist(const char*);
Handle GetHandle(int);
bool IsAround(Handle);
bool IsAlive2(Handle);
void GetPosition(Handle,Vector&);
void GetPosition(Handle,Matrix&);
Vector GetVelocity(Handle);
Vector GetOmega(Handle);
Handle GetTarget(Handle);
Vector GetCurrentCommandWhere(Handle);
int GetCurrentCommand(Handle);
Handle GetCurrentWho(Handle);
int GetCurWorld();
bool IFace_IsActive(const char*);
int IFace_GetInteger(const char*);
bool GetAllGameObjectHandles(size_t&,Handle*);
bool IsCraftOrPerson(Handle);
int GetTeamNum(Handle);
float GetHealth(Handle);
float GetAmmo(Handle);
long GetMaxAmmo(Handle);
long GetWeaponMask(Handle);
float TerrainFindFloor(float,float);
constexpr int Get_CFG=0;
bool GetObjInfo(Handle,int,char*);
'@,[Text.Encoding]::ASCII)
    $shared=Join-Path $repo 'src/shared';$runner=Join-Path $work 'build.cmd'
    $dllPath=if($DllSource) {$DllSource} else {Join-Path $shared 'DllBase.cpp'}
    $boundary=[regex]::Match([IO.File]::ReadAllText($dllPath),'(?ms)^void NativeWorldMotion\(\)\r?\n\{.*?^\}').Value
    if(-not $boundary) {throw 'Production world-motion boundary missing.'}
    [IO.File]::WriteAllText((Join-Path $work 'sync_boundary_impl.inc'),$boundary,[Text.Encoding]::ASCII)
    foreach($name in @('MotionTraceTests','MotionProbeTests','SyncTraceTests')) {
        $fixture=Join-Path $PSScriptRoot ('tests/'+$name+'.cpp');$exe=Join-Path $work ($name+'.exe')
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /MT /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\$name.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw "$name did not compile."}
        & $exe
        if($LASTEXITCODE) {throw "$name failed."}
    }
    $log=Join-Path $work 'motion-fixture.log'
    [IO.File]::WriteAllText($log,@'
MotionTrace start v=1 utc=2026-10-24T10:00:00Z metadata=1
MotionTrace request tMs=100 request=1 stage=captured world=1 controllerTurn=0 team=1 key=6 count=6 mode=1 firstSeq=7
MotionTrace request tMs=2600 request=1 stage=apply_begin world=0 controllerTurn=50 team=1 key=6 count=6 mode=1 firstSeq=7
MotionTrace request tMs=2700 request=1 stage=hunt_start world=0 controllerTurn=50 team=1 key=6 count=6 mode=1 firstSeq=7
MotionTrace order tMs=2800 request=1 controllerTurn=50 seq=7 cohort=1 mode=1 kind=0 goalStep=30.000
MotionTrace request tMs=2900 request=1 stage=applied world=0 controllerTurn=50 team=1 key=6 count=6 mode=1 firstSeq=7
MotionTrace order tMs=3800 request=0 controllerTurn=70 seq=7 cohort=1 mode=1 kind=0 goalStep=35.000
MotionTrace timing tMs=4000 phase=hunt_start calls=1 totalUs=300000 maxUs=300000
MotionTrace world_delta tMs=4000 nativeTurn=70 seq=7 world=1 posError=0.500 velError=1.000 goalError=30.000
MotionTrace display_delta tMs=4010 seq=7 extrapolatedError=0.400
MotionTrace summary tMs=4020 dropped=2
'@,[Text.Encoding]::ASCII)
    $summary=& (Join-Path $PSScriptRoot 'Read-MotionTrace.ps1') -LogPath $log
    if($summary.Requests.Count -ne 1 -or $summary.Requests[0].QueueMs -ne 2500 -or
        $summary.Requests[0].FirstOrderAfterApplyMs -ne 200 -or $summary.Requests[0].CaptureToFirstOrderMs -ne 2700) {throw 'Motion request latency summary is incorrect.'}
    if($summary.UnitOrders[0].ObservedRatePerSecond -ne 1 -or $summary.UnitOrders[0].MaxGoalStep -ne 35 -or
        $summary.MaxGoalError -ne 30 -or $summary.Dropped -ne 2 -or $summary.PhaseTiming[0].MaximumMs -ne 300) {throw 'Motion order/world/timing summary is incorrect.'}
    [IO.File]::AppendAllText($log,"`r`nMotionTrace start v=1 utc=2026-10-24T11:00:00Z metadata=1`r`nMotionTrace request tMs=1 request=2 stage=captured world=1 controllerTurn=0 team=1 key=6 count=1 mode=1 firstSeq=7`r`n")
    $summary=& (Join-Path $PSScriptRoot 'Read-MotionTrace.ps1') -LogPath $log
    if($summary.Requests.Count -ne 1 -or $summary.Requests[0].Request -ne 2 -or $null -ne $summary.Requests[0].QueueMs) {throw 'Motion capture boundaries or missing-stage handling are incorrect.'}
    $archive=Join-Path $work 'archive'
    $first=& (Join-Path $PSScriptRoot 'Save-MotionTrace.ps1') -LogPath $log -OutDir $archive
    $second=& (Join-Path $PSScriptRoot 'Save-MotionTrace.ps1') -LogPath $log -OutDir $archive
    if($first.Log -ne $second.Log -or @(Get-ChildItem -LiteralPath $archive -Filter '*.log' -File).Count -ne 1 -or
        (Get-FileHash -LiteralPath $log).Hash -ne (Get-FileHash -LiteralPath $first.Log).Hash) {throw 'Closed motion archive is not byte-preserving and idempotent.'}
    Write-Host 'PASS: request latency, order cadence, capture boundaries, unknown stages and preserved archive reports.'
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-motion-trace-*') {throw 'Unexpected motion fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
