<#
.SYNOPSIS
Executes production grouping methods with startup, manual move and overflow fixtures.
#>
[CmdletBinding()]
param([string]$SourceRoot, [string]$MapSource)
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
$work=Join-Path $tempRoot ('VRV-groups-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $orders=[IO.File]::ReadAllText((Join-Path $repo 'src\shared\UnitOrders.cpp'))
    $map=[IO.File]::ReadAllText($(if($MapSource) {(Resolve-Path -LiteralPath $MapSource).Path} else {Join-Path $repo 'src\shared\MapUtils.h'}))
    function Method([string]$Text,[string]$Signature) {
        $method=[regex]::Match($Text,'(?s)'+[regex]::Escape($Signature)+'.*?\n\}').Value
        if(-not $method) { throw "Grouping method was not found: $Signature" }
        return $method+"`n"
    }
    $implementation=(Method $orders 'static bool IsClass(')+(Method $orders 'static bool IsBaseCraft(')+
        (Method $orders 'static bool IsSquadCraft(')+(Method $orders 'static int MaxVisibleSquadGroup(')
    if($map.Contains('inline int SetAutomaticSquadGroup(')) {
        $start=$map.IndexOf('// Spawn-time grouping.')
        $implementation+="#define VRV_STARTING_GROUPS 1`n"+$map.Substring($start,$map.IndexOf('#endif // MAP_UTILS_H__',$start)-$start)
    } else {
        $implementation+="#define VRV_STARTING_GROUPS 0`n"+(Method $orders 'static void UnitGroupRoleKey(')
    }
    $implementation+=(Method $orders 'void UnitOrders::StackIntoSameGroup(')+(Method $orders 'void UnitOrders::ConsolidateGroups(')
    # T-785: a boarded craft goes back to its group (NoteBoarding, RegroupBoarded).
    if($orders.Contains('void UnitOrders::RegroupBoarded(')) {
        $implementation+="#define VRV_BOARDED_GROUPS 1`n"+[regex]::Match($orders,'(?m)^static const int kBOARDED_BASE[^\r\n]+;').Value+"`n"+
            (Method $orders 'static bool IsHumanTeam(')+(Method $orders 'void UnitOrders::NoteBoarding(')+(Method $orders 'void UnitOrders::RegroupBoarded(')
    } else { $implementation+="#define VRV_BOARDED_GROUPS 0`n" }
    [IO.File]::WriteAllText((Join-Path $work 'group_orders_impl.inc'),$implementation,[Text.UTF8Encoding]::new($false))
    $shim=@'
#pragma once
typedef int Handle;
enum { MAX_TEAMS = 16 };
struct Vector { float x,y,z; Vector(float X=0,float Y=0,float Z=0):x(X),y(Y),z(Z) {} };
'@
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'),$shim,[Text.Encoding]::ASCII)
    $shared=Join-Path $repo 'src\shared'
    $sharedFallback=Join-Path (Split-Path $PSScriptRoot -Parent) 'src\shared'
    $fixture=Join-Path $PSScriptRoot 'tests\GroupOrdersTests.cpp'
    $exe=Join-Path $work 'groups.exe'; $obj=Join-Path $work 'groups.obj'
    $runner=Join-Path $work 'build.cmd'
    $commands="@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /std:c++17 /MT /I`"$work`" /I`"$shared`" /I`"$sharedFallback`" /Fe:`"$exe`" /Fo:`"$obj`" `"$fixture`"`r`n"
    [IO.File]::WriteAllText($runner,$commands,[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) { throw 'Group orders fixture did not compile.' }
    & $exe
    if($LASTEXITCODE) { throw 'Group orders fixture failed.' }
    $startKit=[IO.File]::ReadAllText((Join-Path $repo 'src\shared\StartKit.cpp'))
    $instant=[IO.File]::ReadAllText((Join-Path $repo 'src\instant\InstantMission.cpp'))
    if([regex]::Matches($startKit,'SetStartingSquadGroups\(built\)').Count -ne 2 -or
       -not $instant.Contains('SetStartingSquadGroups(startingUnits)')) { throw 'Initial grouping must be wired into both MPI formations and IA.' }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-groups-*') { throw 'Unexpected fixture cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
