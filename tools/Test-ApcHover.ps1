<# Executes the production APC hover orbit and air assault against a world
   fixture: circling, shared rings, untouched craft, anchor reset, assault
   from every side and lockstep determinism. #>
[CmdletBinding()]
param([string]$SourceRoot, [string]$AiSource)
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
$work=Join-Path $tempRoot ('VRV-apchover-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $ai=[IO.File]::ReadAllText($(if($AiSource) {(Resolve-Path -LiteralPath $AiSource).Path} else {Join-Path $repo 'src\shared\AiDispatch.cpp'}))
    function Method([string]$Text,[string]$Signature) {
        $body=[regex]::Match($Text,'(?s)'+[regex]::Escape($Signature)+'.*?\n\}').Value
        if(-not $body) { throw "Production method missing: $Signature" }
        return $body+"`n"
    }
    # The orbit constants and the production controller, nothing re-declared.
    $start=$ai.IndexOf('static const float kAPC_ORBIT_RADIUS')
    $end=$ai.IndexOf('kAPC_CIRCLE_GAP = 16.0f;')
    if($start -lt 0 -or $end -lt 0) { throw 'Production APC orbit constants are missing.' }
    $impl=$ai.Substring($start,$end-$start+('kAPC_CIRCLE_GAP = 16.0f;').Length)+"`n"
    # Constants the controller reads that the orbit block does not carry.
    foreach($name in @('kAPC_ENGAGE_RANGE','kOUT_OF_AMMO','kAPC_BLOCK_RAID','kAPC_BLOCK_WAIT','kAPC_BLOCK_LEAD','kAPC_BLOCK_TACT','kAPC_BLOCK_MORPH','kAPC_BLOCK_WEAPONS','kAPC_BLOCK_OPTION','kAPC_BLOCK_MINES','kAPC_GOTO_RIDES','kESCORT_REPAIR_HEALTH','kESCORT_RELOAD_AMMO','kESCORTS_PER_ASSAULT','kUNSTICK_SECONDS','kUNSTICK_DISTANCE','kREACT_RANGE','kFALLBACK_HEALTH','kHOME_DISTANCE','kSTALL_SPEED','kSTALL_REACH','kSTALL_RESTART_SECONDS','kSPIN_OMEGA','kSERVICE_BAY_REACH')) {
        if($impl.Contains("float $name =")) { continue }
        $m=[regex]::Match($ai,'static const (float|int) '+$name+' = [^;]+;')
        if(-not $m.Success) { throw "Production APC constant is missing: $name" }
        $impl+=$m.Value+"`n"
    }
    $impl+=Method $ai 'void AiDispatch::MoveApc('
    $impl+=Method $ai 'static float ApcWrap('
    $impl+=Method $ai 'static void DropApc('
    $impl+=Method $ai 'Vector AiDispatch::ApcStation('
    $impl+=Method $ai 'void AiDispatch::LiftApc('
    $impl+=Method $ai 'void AiDispatch::StartApcAttack('
    $impl+=Method $ai 'void AiDispatch::FlankApc('
    $impl+=Method $ai 'static bool IsClass('
    # The playable-area bound is a small struct (one terrain/path read per
    # target pick); its closing brace ends the declaration with a semicolon.
    $bounds=[regex]::Match($ai,'(?s)struct RaidBounds\s*\{.*?\n\};').Value
    if(-not $bounds) { throw 'Production raid bounds are missing.' }
    $impl+=$bounds+"`n"
    $impl+=Method $ai 'int AiDispatch::RaidTargetCount('
    $impl+=Method $ai 'int AiDispatch::RaidClaims('
    $impl+=Method $ai 'Handle AiDispatch::PickRaidTarget('
    $impl+=Method $ai 'bool AiDispatch::RaidNext('
    $impl+=Method $ai 'void AiDispatch::StartRaids('
    $impl+=Method $ai 'int AiDispatch::RequestAirRaid('
    $impl+=Method $ai 'int AiDispatch::FindUnit('
    $impl+=Method $ai 'int AiDispatch::AddUnit('
    $impl+=Method $ai 'static Vector ApcGotoPoint('
    $impl+=Method $ai 'void AiDispatch::ApplyWeaponPolicy('
    $impl+=Method $ai 'void AiDispatch::SetApcWaitSeconds('
    $impl+=Method $ai 'void AiDispatch::MoveApcs('
    foreach($name in @('PublishApcOrbit','FlyApcOrbit','PredictNativeApcs','CopyNativeApcs')) {
        if($ai.Contains("void AiDispatch::$name(")) { $impl+=Method $ai "void AiDispatch::$name(" }
        elseif($name -eq 'PredictNativeApcs' -or $name -eq 'CopyNativeApcs') {
            # The old implementation has no prediction entry. Execute that
            # absence with this same trajectory oracle, rather than a text test.
            $impl+="void AiDispatch::$name(int,int) {}`n"
        }
    }
    $impl+=Method $ai ("template<class T>`nstatic bool TransferApcField(")
    foreach($name in @('TransferApcs','SaveApcs','TransferLeads','TransferTurretFights','LoadApcs','OwnsApcOrder')) { $impl+=Method $ai "bool AiDispatch::$name(" }
    # The escort's service choice (AiDispatch::Escort) and what it counts.
    $impl+=Method $ai 'int AiDispatch::CountRole('
    $impl+=Method $ai 'int AiDispatch::CountGuards('
    # A low escort falls back to its base when the team has no service bay.
    $impl+=Method $ai 'bool AiDispatch::FallBack('
    $impl+=Method $ai 'void AiDispatch::Escort('
    # A computer craft stuck on a slope (AiDispatch::Unstick).
    $impl+=Method $ai 'void AiDispatch::Unstick('
    $impl+=Method $ai 'bool AiDispatch::RestartStalledFight('
    [IO.File]::WriteAllText((Join-Path $work 'apc_orbit.inc'),$impl,[Text.UTF8Encoding]::new($false))
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'),@'
#pragma once
#include <stddef.h>
typedef int Handle;
enum { MAX_TEAMS=16 };
struct Vector { float x,y,z; Vector(float X=0,float Y=0,float Z=0):x(X),y(Y),z(Z){} };
enum AiCommand { CMD_NONE, CMD_SELECT, CMD_STOP, CMD_GO, CMD_ATTACK, CMD_FOLLOW, CMD_FORMATION,
    CMD_PICKUP, CMD_DROPOFF, CMD_UNDEPLOY, CMD_DEPLOY, CMD_NO_DEPLOY, CMD_GET_REPAIR, CMD_GET_RELOAD, CMD_HUNT, CMD_DEFEND, CMD_BUILD,
    CMD_LOOK_AT };
enum { DLL_TEAM_SLOT_RECYCLER, DLL_TEAM_SLOT_FACTORY, DLL_TEAM_SLOT_ARMORY, DLL_TEAM_SLOT_SERVICE };
enum { Get_GOClass = 1, Get_CFG = 2 };
AiCommand GetCurrentCommand(Handle h);
Vector GetCurrentCommandWhere(Handle h);
Handle GetCurrentWho(Handle h);
void Stop(Handle h, int priority);
void Goto(Handle h, const Vector &pos, int priority);
void Deploy(Handle h);
void SetCommand(Handle me, int cmd, int priority);
bool IsSelected(Handle h);
float GetAmmo(Handle h);
bool IsAlive2(Handle h);
Handle GetNearestEnemy(Handle h, bool a, bool b, float range);
'@,[Text.Encoding]::ASCII)
    $shared=Join-Path $repo 'src\shared'
    $fixture=Join-Path $PSScriptRoot 'tests\ApcPatrolTests.cpp'
    $runner=Join-Path $work 'build.cmd'
    $exe=Join-Path $work 'apchover.exe'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /std:c++17 /MT /F33554432 /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\apchover.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) { throw 'APC hover fixture did not compile.' }
    & $exe
    if($LASTEXITCODE) { throw 'APC hover fixture failed.' }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-apchover-*') { throw 'Unexpected fixture cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
