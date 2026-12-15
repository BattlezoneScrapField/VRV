<# Executes production defense movement and Secure Pools decisions against terrain/combat fixtures. #>
[CmdletBinding()]
param([string]$SourceRoot, [switch]$LegacyCapacityOnly, [switch]$NoPlanCache, [string]$DefenseSource, [string]$DirectorSource, [string]$DefenseHeader, [string]$AiSource, [switch]$Trace, [string]$TraceOut)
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
$work=Join-Path $tempRoot ('VRV-defense-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $source=[IO.File]::ReadAllText($(if($DefenseSource) {(Resolve-Path -LiteralPath $DefenseSource).Path} else {Join-Path $repo 'src\shared\UnitDefense.cpp'}))
    if($DefenseHeader) { Copy-Item -LiteralPath $DefenseHeader -Destination (Join-Path $work 'UnitDefense.h') }
    $map=[IO.File]::ReadAllText((Join-Path (Split-Path $PSScriptRoot -Parent) 'src\shared\MapUtils.h'))
    function Method([string]$Text,[string]$Signature) {
        $body=[regex]::Match($Text,'(?s)'+[regex]::Escape($Signature)+'.*?\n\}').Value
        if(-not $body) { throw "Production method missing: $Signature" }
        return $body+"`n"
    }
    $impl=(Method $map 'inline float DistanceXZ(')+(Method $map 'inline bool IsFlatGround(')+
        (Method $map 'inline Vector SafeGroundNear(const Vector &')+(Method $map 'inline Vector SafeGroundNear(float ')
    $impl+=Method $map 'inline void CleanODFName('
    $impl+=Method $map 'inline float BuildingFootprintDelta('
    $start=$source.IndexOf('// Orders to a player')
    $impl+=$source.Substring($start,$source.IndexOf('UnitDefense::UnitDefense(void)')-$start)
    $impl+=Method $source 'static bool IsEnemyOf('
    # Every team-slot read goes through LiveSlot, which sits below the
    # constructor and so is not carried by the slice itself.
    $impl+=Method $source 'static Handle LiveSlot('
    # Canonical craft order: role ties and the patrol spread count from it, not
    # from the registration index.
    if($source.Contains('static int CompareCraftPlace(')) { $impl+=Method $source 'static int CompareCraftPlace(' }
    if($source.Contains('static int CompareGroundPlace(')) { $impl+=Method $source 'static int CompareGroundPlace(' }
    # SecurePoolSafe (inside the production slice) leans on this helper, which
    # sits below the constructor and so is not carried by the slice itself.
    if($source.Contains('static bool SecureEscapeLeg(')) { $impl+=Method $source 'static bool SecureEscapeLeg(' }
    # Carry the production timers with their instrumented methods.
    $subStart=$source.IndexOf('enum SubSlot ')
    if($subStart -ge 0) {
        $subEnd=$source.IndexOf('#include <map>', $subStart)
        $impl="#include <chrono>`n"+$source.Substring($subStart,$subEnd-$subStart)+$impl
    }
    if($source.Contains('struct DefWatch')) { $impl+=(Method $source 'struct DefWatch')+";`n" }
    $impl+=Method $source 'bool UnitDefense::UpdateRepair('
    foreach($signature in @('bool UnitDefense::PlaceBaseTurret(', 'void UnitDefense::ForgetSecure(',
        'void UnitDefense::RememberSecure(', 'void UnitDefense::RememberSecureTurrets(', 'void UnitDefense::RetrySecure(')) {
        if($source.Contains($signature)) { $impl+=Method $source $signature }
    }
    $impl+=Method $source 'bool UnitDefense::FormationPlace('
    foreach($name in @('Init','BeginDefend','GiveGoto','GiveAttack','GiveDefend','Patrol','UpdateSecureUnit','UpdateBaseUnit','UpdateUnit',
        'UpdateTurret','StartTurrets','AssignRoles','AssignPosts')) { $impl+=Method $source "void UnitDefense::$name(" }
    foreach($name in @('StartSecureUnits','StartSecureTurrets','StartRingTurrets','PostIndex','RoamerIndex','CollectPosts','BaseFortifications')) { $impl+=Method $source "int UnitDefense::$name(" }
    if($source.Contains('int UnitDefense::PoolFortifications(')) { $impl+=Method $source 'int UnitDefense::PoolFortifications(' }	foreach($name in @('EnemyNear','NearEnemyBase','PathDangerous','CheckOrders','EngineAttackStep','EngineStepNear','IsAutonomousOrder','TurretGotoIsJobs','TurretDigInWhenShot','StartBaseTurret','CanHelpPost')) { $impl+=Method $source "bool UnitDefense::$name(" }
    if($source.Contains('bool UnitDefense::UnitGotoIsJobs(')) { $impl+=Method $source 'bool UnitDefense::UnitGotoIsJobs(' }
    if($source.Contains('bool UnitDefense::HoldDefendDistance(')) { $impl+=Method $source 'bool UnitDefense::HoldDefendDistance(' }
    if($source.Contains('bool UnitDefense::PoolsSecured(')) { $impl+=Method $source 'bool UnitDefense::PoolsSecured(' }
    foreach($signature in @('bool UnitDefense::ScrapNear(', 'bool UnitDefense::UnblockLineOfFire(', 'bool UnitDefense::LocalAdvantage(', 'Handle UnitDefense::NearbyDefendTarget(',
        'bool UnitDefense::ClearFireLane(', 'void UnitDefense::GateTurretFire(', 'Handle UnitDefense::ClearMoveTarget(', 'void UnitDefense::HeavyMoveFire(',
        'Handle UnitDefense::RetaliationTarget(', 'void UnitDefense::StationFire(',
        'bool UnitDefense::HasIncomingServiceTruck(', 'void UnitDefense::UpdateFreeTurretReload(', 'bool UnitDefense::RelocateIdleTurret(')) {
        if($source.Contains($signature)) {$impl+=Method $source $signature}
    }
    $impl+=(Method $source 'void UnitDefense::Scan(').Replace('UnitDefense::Scan','ScanFixture::ScanNow')
    $impl+=Method $source 'void UnitDefense::Execute('
    $impl+=Method $source 'void UnitDefense::DefendBase('
    # Spare turrets at a pool that already has a tower move on (StartTurrets).
    foreach($signature in @('bool UnitDefense::SendToPoolPlace(', 'void UnitDefense::RebalancePoolTurrets(')) {
        if($source.Contains($signature)) { $impl+=Method $source $signature }
    }
    if($source.Contains('bool UnitDefense::SecureRoute(')) { $impl+=Method $source 'bool UnitDefense::SecureRoute(' }
    if($source.Contains('bool UnitDefense::SecureStation(')) { $impl+=Method $source 'bool UnitDefense::SecureStation(' }
    $impl+=Method $source 'Handle UnitDefense::NearestEnemy('
    if($source.Contains('Handle UnitDefense::PriorityTarget(')) { $impl+=Method $source 'Handle UnitDefense::PriorityTarget(' }
    $impl+=Method $source 'Handle UnitDefense::ThreatNear('
    if($source.Contains('Handle UnitDefense::SoftEnemyNear(')) { $impl+=Method $source 'Handle UnitDefense::SoftEnemyNear(' }
    if($source.Contains('bool UnitDefense::HoldTurretDefend(')) { $impl+=Method $source 'bool UnitDefense::HoldTurretDefend(' }
    $transferStart=$source.IndexOf('// Counts and raw records')
    $impl+=$source.Substring($transferStart,$source.IndexOf('bool UnitDefense::SaveTail(')-$transferStart)
    foreach($signature in @('bool UnitDefense::SaveTail(', 'bool UnitDefense::LoadTail(', 'bool UnitDefense::PostLoadTail(')) {
        $impl+=Method $source $signature
    }
    foreach($name in @('PicketPlace','Home','EnemySide')) { $impl+=Method $source "Vector UnitDefense::$name(" }
    $impl+=Method $source 'Handle UnitDefense::EnemyBase('
    foreach($sig in @('int UnitDefense::SecureNavTier(', 'bool UnitDefense::BetterSecureNav(',
        'Vector UnitDefense::SecureUnitCenter(', 'bool UnitDefense::BeginSecureUnit(',
        'int UnitDefense::StartSecureNav(', 'int UnitDefense::StartRingUnits(')) { $impl+=Method $source $sig }
    foreach($signature in @('bool UnitDefense::SecurePoolSafe(', 'void UnitDefense::ResumeDefend(', 'void UnitDefense::ResumeTurretDefend(')) {
        if($source.Contains($signature)) { $impl+=Method $source $signature }
    }
    foreach($signature in @('int UnitDefense::Register(', 'void UnitDefense::AddObject(', 'void UnitDefense::Cancel(', 'bool UnitDefense::StartDefend(', 'bool UnitDefense::StartBaseReturn(', 'bool UnitDefense::ReturningToBase(', 'bool UnitDefense::HasJob(',
        'bool UnitDefense::CanAcceptOrder(', 'bool UnitDefense::PrepareOrder(')) {
        if($source.Contains($signature)) { $impl+=Method $source $signature }
    }
    # The base anchor fallback and the post alarm, with the sweep that uses them.
    foreach($signature in @('void UnitDefense::BuildView(', 'void UnitDefense::HelpPosts(',
        'void UnitDefense::AssignStrikes(', 'bool UnitDefense::Defended(')) {
        if($source.Contains($signature)) { $impl+=Method $source $signature }
    }
    if($source.Contains('Handle UnitDefense::RepairSpot(')) { $impl+=Method $source 'Handle UnitDefense::RepairSpot(' }
    # Defend base sends a hurt, undeployed turret for repair first.
    if($source.Contains('void UnitDefense::SendForRepair(')) { $impl+=Method $source 'void UnitDefense::SendForRepair(' }
    foreach($signature in @('Handle UnitDefense::BaseAnchor(', 'Handle UnitDefense::PostAlarm(', 'bool UnitDefense::IsBaseClass(')) {
        if($source.Contains($signature)) { $impl+=Method $source $signature }
    }
    $ai=[IO.File]::ReadAllText($(if($AiSource){(Resolve-Path -LiteralPath $AiSource).Path}else{Join-Path $repo 'src/shared/AiDispatch.cpp'}))
    $impl+=Method $ai 'bool AiDispatch::LeaderManeuver('
    $impl+="`n"+[regex]::Match($ai,'(?m)^static const float kENEMY_POOL_DISTANCE[^\r\n]+;').Value+"`n"
    # The constants of a turret's fight on its way (AiDispatch::TurretUnderFire).
    $impl+="`n"+(([regex]::Matches($ai,'(?m)^static const (?:float|int) kTURRET_(?:STOP_RANGE|GUN_REACH|LEAVE_RANGE|QUIET_SECONDS|FIGHT_MAX_SECONDS) = [^;]+;') | ForEach-Object Value) -join "`n")+"`n"
    # T-737: a dry computer craft leaves the fight for its base's edge.
    $impl+="`n"+(([regex]::Matches($ai,'(?m)^static const (?:float|int) (?:kOUT_OF_AMMO|kHOME_DISTANCE) = [^;]+;') | ForEach-Object Value) -join "`n")+"`n"
    if($ai.Contains('static bool WithdrawDry(')) { $impl+=Method $ai 'static bool WithdrawDry(' }
    foreach($signature in @('bool AiDispatch::PoolForTurret(', 'bool AiDispatch::GotoTurret(', 'void AiDispatch::MoveTurret(',
        'void AiDispatch::CheckTurretTerrain(', 'int AiDispatch::SafePools(', 'bool AiDispatch::TurretUnderFire(')) { $impl+=Method $ai $signature }
    # T-1104: a computer hunter drives beside its scrap, never at the piece itself.
    $impl+="`n"+(([regex]::Matches($ai,'(?m)^static const float kHUNT_SCRAP_(?:MIN|MAX) = [^;]+;') | ForEach-Object Value) -join "`n")+"`n"
    $impl+=Method $ai 'void AiDispatch::Hunt('
    # T-866: a leader's label comes back after a morph renamed the craft.
    if($ai.Contains('void AiDispatch::KeepLeaderLabels(')) {
        $names=[regex]::Match($ai,'(?s)static const char \*kLeaderNames\[\].*?static const int kNUM_LEADER_NAMES[^;]+;').Value
        if(-not $names) { throw 'Production leader names missing.' }
        $impl+="`n#define VRV_LEADER_LABELS 1`n"+$names+"`n"
        foreach($signature in @('const char *AiDispatch::TeamName(', 'void AiDispatch::LeaderLabel(', 'void AiDispatch::KeepLeaderLabels(')) { $impl+=Method $ai $signature }
    }
    $cpu=[IO.File]::ReadAllText($(if($DirectorSource) {(Resolve-Path -LiteralPath $DirectorSource).Path} else {Join-Path $repo 'src/shared/CpuDirector.cpp'}))
    foreach($signature in @('Vector CpuDirector::BaseFront(', 'bool CpuDirector::PrepareBaseLayout(')) {
        $impl+=(Method $cpu $signature).Replace('CpuDirector::','CpuLayoutFixture::')
    }
    [IO.File]::WriteAllText((Join-Path $work 'defense_impl.inc'),$impl,[Text.UTF8Encoding]::new($false))
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'),@'
#pragma once
typedef int Handle;
enum { MAX_TEAMS=16 };
struct Vector { float x,y,z; Vector(float X=0,float Y=0,float Z=0):x(X),y(Y),z(Z){} };
'@,[Text.Encoding]::ASCII)
    $shared=Join-Path $repo 'src\shared'
    $fixture=Join-Path $PSScriptRoot 'tests\DefenseTests.cpp'
    $runner=Join-Path $work 'build.cmd'
    $exe=Join-Path $work 'defense.exe'
    # -NoPlanCache builds the same source with the Audit X planning cache inert:
    # the differential harness compares its ordered decisions and query counts.
    $defineList=@()
    if($LegacyCapacityOnly) { $defineList+='/DVRV_LEGACY_CAPACITY_ONLY' }
    if($NoPlanCache) { $defineList+='/DVRV_DEFENSE_NO_PLAN_CACHE' }
    if($Trace) { $defineList+='/DVRV_DEFENSE_TRACE' }
    # A legacy -DefenseHeader lacks the newer API, so fixture checks that use
    # it compile out (the differential run only compares ordered commands).
    if($DefenseHeader) { $defineList+='/DVRV_LEGACY_DEFENSE_SOURCE' }
    $defines=$defineList -join ' '
    $flagSets=if($Trace) { @('/O2 /Oy- /MT /D NDEBUG /fp:precise') } else { @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG /fp:precise') }
    foreach($flags in $flagSets) {
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /std:c++17 $flags $defines /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\defense.obj`" `"$fixture`" /link /STACK:0x400000`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) { throw "Defense fixture did not compile ($flags)." }
        if($Trace) {
            if(-not $TraceOut) { throw '-Trace requires -TraceOut.' }
            & $exe *> $TraceOut
        } else {
            & $exe
        }
        if($LASTEXITCODE) { throw "Defense fixture failed ($flags)." }
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-defense-*') { throw 'Unexpected fixture cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
