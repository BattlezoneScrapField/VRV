<# Executes the production wreck callbacks with inertial flight and terrain fixtures. #>
[CmdletBinding()]
param([string]$SourceRoot,[string]$WiringRoot,[string]$PhysicsSubject)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}

# T-1018 (SRC-891): Death ragdoll is now wired into production builds behind the
# Experimental (IA Only) Play settings toggle (vrv.exp.ragdoll, default Off,
# IA-only via !IsNetworkOn()). Verify every production binding is ungated and
# strictly gated at runtime by !IsNetworkOn() and vrv.exp.ragdoll.
$cases=@(
    @{file='CombatVisualsHost.h';needle='#include "DeathRagdollHost.h"'},
    @{file='CombatVisualsHost.h';needle='ragdoll::Turn('},
    @{file='CombatVisualsHost.h';needle='ragdoll::Reset();'},
    @{file='CombatVisualsHost.h';needle='ragdoll::Remove();'},
    @{file='CombatVisualsHost.h';needle='inline bool LoadRagdollSkin'},
    @{file='CombatVisuals.h';needle='pilotRagdoll'},
    @{file='DllBase.cpp';needle='vrv::ragdoll::ObserveDeath(h, 0);'},
    @{file='DllBase.cpp';needle='vrv::ragdoll::ObserveDeath(DeadObjectHandle, KillersHandle);'},
    @{file='EngineApi.h';needle='void Vrv185SetRagdollDeathCallback(VrvRagdollDeathCallback);'},
    @{file='EngineApi.cpp';needle='VrvRagdollDeathCallback ragdollDeath=nullptr;'},
    @{file='EngineApi.cpp';needle='if(ragdollDeath) ragdollDeath(victim,killer,craft);'},
    @{file='WorkshopBootstrap.cpp';needle='ProjectDeathBodies(originals,projected,'},
    @{file='SceneSaveAssets.h';needle='ProjectDeathBodies(originals,projected,present,mixed);'}
)
$ragdollWiring=if($WiringRoot) {(Resolve-Path -LiteralPath $WiringRoot).Path} else {Join-Path $repo 'src/shared'}
function Test-Ungated {
    param([string[]]$Lines)
    $stack=New-Object 'System.Collections.Generic.List[string]'
    foreach($line in $Lines) {
        if($line -match '^\s*#\s*ifndef\s+VRV_TEST_HOOKS\b' -or ($line -match '^\s*#\s*if\b' -and $line -notmatch '^\s*#\s*ifdef\s+VRV_TEST_HOOKS\b')) {$stack.Add('OTHER');continue}
        if($line -match '^\s*#\s*ifdef\s+VRV_TEST_HOOKS\b') {$stack.Add('VRV');continue}
        if($line -match '^\s*#\s*if\b') {$stack.Add('OTHER');continue}
        if($line -match '^\s*#\s*else\b') {if($stack.Count -gt 0 -and $stack[$stack.Count-1] -eq 'VRV') {$stack[$stack.Count-1]='OTHER'};continue}
        if($line -match '^\s*#\s*endif\b') {if($stack.Count -gt 0){$stack.RemoveAt($stack.Count-1)};continue}
    }
    foreach($region in $stack) {if($region -eq 'VRV') {return $false}}
    return $true
}
foreach($case in $cases) {
    $path=Join-Path $ragdollWiring $case.file
    if(-not(Test-Path -LiteralPath $path)) {throw "Ragdoll wiring file missing: $($case.file)"}
    $lines=Get-Content -LiteralPath $path
    $at=-1
    for($i=0;$i -lt $lines.Count;++$i) {if($lines[$i].Contains($case.needle)) {$at=$i;break}}
    if($at -lt 0) {throw "Ragdoll binding missing: $($case.file): $($case.needle)"}
    if(-not(Test-Ungated $lines[0..$at])) {throw "Ragdoll binding is still trapped inside VRV_TEST_HOOKS (T-1018 enables it via Play settings): $($case.file): $($case.needle)"}
}
$cvHost=[IO.File]::ReadAllText((Join-Path $ragdollWiring 'CombatVisualsHost.h'))
if(-not($cvHost.Contains('!IsNetworkOn()') -and $cvHost.Contains('"vrv.exp.ragdoll"'))) {
    throw 'Ragdoll production activation must enforce IA-only (!IsNetworkOn()) and vrv.exp.ragdoll.'
}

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
    # A physics subject override lands the pre-fix DeathRagdoll.h in front
    # of the shared include path, so the red half proves the old behaviour.
    if($PhysicsSubject) {
        if(-not(Test-Path -LiteralPath $PhysicsSubject)) {throw "Physics subject missing: $PhysicsSubject"}
        Copy-Item -LiteralPath $PhysicsSubject -Destination (Join-Path $work 'DeathRagdoll.h')
    }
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
