<# Executes production AutoBuild, Auto Pod and IA mirror-color decisions. #>
[CmdletBinding()]
param([string[]]$AipSource,[string]$OrdersSource,[string]$RestoreSource,[string]$CpuSource)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$vcvars=$env:VCVARS
if(-not $vcvars) {
    $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
    if($vs) { $vcvars=Join-Path $vs 'VC\Auxiliary\Build\vcvars32.bat' }
}
if(-not $vcvars -or -not(Test-Path -LiteralPath $vcvars)) {throw 'MSVC Build Tools are required.'}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-automation-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    function Method([string]$Text,[string]$Signature) {
        $body=[regex]::Match($Text,'(?s)'+[regex]::Escape($Signature)+'.*?\n\}').Value
        if(-not $body) {throw "Production method missing: $Signature"}
        return $body+"`n"
    }
    $ordersPath=if($OrdersSource) {(Resolve-Path -LiteralPath $OrdersSource).Path} else {Join-Path $repo 'src/shared/UnitOrders.cpp'}
    $orders=[IO.File]::ReadAllText($ordersPath)
    $impl=([regex]::Matches($orders.Substring(0,$orders.IndexOf('UnitOrders::UnitOrders')), '(?ms)^static const .*?;') | ForEach-Object Value) -join "`n"
    if($orders.Contains('static const char *AutoBuildItem(')) { $impl+="`n"+(Method $orders 'static const char *AutoBuildItem(') }
    foreach($signature in @('static bool IsClass(', 'void UnitOrders::ResetTail(', 'Handle UnitOrders::BuildProducer(',
        'int UnitOrders::CountScavengers(',
        'static bool ProductionMenuWait(', 'static bool ProductionDoneWait(', 'static bool ProducerIdle(', 'void UnitOrders::AutoBuildStep(', 'void UnitOrders::AutoBuildDone(', 'void UnitOrders::UpdateBaseNav(',
        'void UnitOrders::AutoPods(', 'void UnitOrders::AutoPodDone(', 'void UnitOrders::ToggleAutoPods(',
        'void UnitOrders::ExchangeAutomation(', 'void UnitOrders::NetworkAutomationStep(')) {
        $impl+="`n"+(Method $orders $signature)
    }
    [IO.File]::WriteAllText((Join-Path $work 'automation_impl.inc'),$impl,[Text.UTF8Encoding]::new($false))
    $cpuPath=if($CpuSource) {(Resolve-Path -LiteralPath $CpuSource).Path} else {Join-Path $repo 'src/shared/CpuDirector.cpp'}
    $cpu=[IO.File]::ReadAllText($cpuPath)
    [IO.File]::WriteAllText((Join-Path $work 'team_colors_impl.inc'),(Method $cpu 'void CpuDirector::ApplyInstantTeamColors('),[Text.UTF8Encoding]::new($false))
    $restorePath=if($RestoreSource) {(Resolve-Path -LiteralPath $RestoreSource).Path} else {Join-Path $repo 'src/shared/PlayerRestore.cpp'}
    $restore=[IO.File]::ReadAllText($restorePath)
    [IO.File]::WriteAllText((Join-Path $work 'player_restore_impl.inc'),(Method $restore 'Handle PlayerRestore::Restore('),[Text.UTF8Encoding]::new($false))
    $targeting=[regex]::Match($orders,'(?s)struct RadarJammer\s*\{.*?\};').Value+"`n"
    foreach($signature in @('static bool IsClass(', 'static bool IsFighterClass(', 'static bool JammerTeamFilter(',
        'static std::vector<RadarJammer> TargetJammers(', 'static bool JammerBlocksTarget(',
        'static int CompareOrderPlace(', 'static int CompareScoutPlace(',
        'void UnitOrders::UpdateAutoTarget(', 'void UnitOrders::UpdateScoutPaint(')) {$targeting+=Method $orders $signature}
    [IO.File]::WriteAllText((Join-Path $work 'targeting_impl.inc'),$targeting,[Text.UTF8Encoding]::new($false))
    [IO.File]::WriteAllText((Join-Path $work 'free_pods_impl.inc'),(Method $orders 'static bool IsClass(')+(Method $orders 'void UnitOrders::FreeServicePods('),[Text.UTF8Encoding]::new($false))
    [IO.File]::WriteAllText((Join-Path $work 'armory_scouts_impl.inc'),(Method $orders 'static bool IsClass(')+(Method $orders 'void UnitOrders::FreeArmoryScouts('),[Text.UTF8Encoding]::new($false))
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'),@'
#pragma once
typedef int Handle;
enum { MAX_TEAMS=16 };
struct Vector {float x,y,z;Vector(float X=0,float Y=0,float Z=0):x(X),y(Y),z(Z){}};
struct Matrix {Vector right;float rightw;Vector up;float upw;Vector front;float frontw;Vector posit;float positw;};
'@,[Text.Encoding]::ASCII)
    foreach($name in @('AutomationTests','TeamColorTests','TargetingTests','BaseLayoutTests','PlayerRestoreTests','FreeServicePodsTests','ArmoryScoutsTests','PocketServiceTests','ScrapRestoreTests','UntouchableTests')) {
        $fixture=Join-Path $PSScriptRoot "tests/$name.cpp"
        $shared=Join-Path $repo 'src/shared'
        $exe=Join-Path $work "$name.exe"
        $runner=Join-Path $work 'build.cmd'
        $optimizations=if($name -eq 'TeamColorTests') {@('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')} elseif($name -eq 'BaseLayoutTests') {@('/O2 /MT')} else {@('/MT')}
        foreach($optimization in $optimizations) {
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W3 /std:c++17 $optimization /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/$name.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw "$name did not compile."}
        if($name -eq 'BaseLayoutTests' -and $AipSource) { & $exe @AipSource } else { & $exe }
        if($LASTEXITCODE) {throw "$name failed."}
        }
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-automation-*') {throw 'Unexpected fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
