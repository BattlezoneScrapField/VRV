<# T-972 / SRC-852: an extractor mends 1% every 30 s after 90 s without
   attacks; T-980: an upgraded extractor (provideName
   virtual_class_extractor_upgraded) heals itself 2% every 30 s from the
   first turn and restores 2% hull and ammo per 30 s to allied objects
   around it, buildings included: full rate to 100 m, linear falloff to
   nothing at 500 m. The host runs against a fake engine, debug and release
   flags, and the wiring in CpuDirector, both missions, and the DLL build
   lists is checked (AddObject, PreDamage, Execute, save tail). #>
[CmdletBinding()]
param([string]$HostSource,[string]$HostHeader,[string]$DirectorSource,[string]$InstantSource,[string]$StrategySource,[string]$BuildScript)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$shared=Join-Path $repo 'src/shared'
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-extractor-regen-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
function Assert([bool]$Ok,[string]$What) {if(-not $Ok) {throw "FAIL: $What"}; Write-Host "PASS: $What"}
function Body([string]$Text,[string]$Start) {
    $m=[regex]::Match($Text,'(?ms)^'+[regex]::Escape($Start)+'.*?^\}')
    if(-not $m.Success) {throw "Missing $Start"}
    $m.Value
}
try {
    if(-not $HostSource) {$HostSource=Join-Path $shared 'ExtractorRegenHost.cpp'}
    if(-not $HostHeader) {$HostHeader=Join-Path $shared 'ExtractorRegenHost.h'}
    if(-not $DirectorSource) {$DirectorSource=Join-Path $shared 'CpuDirector.cpp'}
    if(-not $InstantSource) {$InstantSource=Join-Path $repo 'src/instant/InstantMission.cpp'}
    if(-not $StrategySource) {$StrategySource=Join-Path $repo 'src/strategy/VRVStrat.cpp'}
    if(-not $BuildScript) {$BuildScript=Join-Path $repo 'build.cmd'}
    $strip={param($t) [regex]::Replace([regex]::Replace($t,'(?m)^#include[^\r\n]*',''),'(?m)^#pragma once[^\r\n]*','')}
    $impl=@(
        (& $strip ([IO.File]::ReadAllText($HostHeader))),
        (& $strip ([IO.File]::ReadAllText($HostSource)))
    ) -join "`r`n"
    [IO.File]::WriteAllText((Join-Path $work 'extractor_regen_impl.inc'),$impl,[Text.UTF8Encoding]::new($false))

    $header=[IO.File]::ReadAllText((Join-Path $shared 'CpuDirector.h'))
    $cpu=[IO.File]::ReadAllText($DirectorSource)
    Assert ($header -match '#include "ExtractorRegenHost\.h"' -and $header -match 'ExtractorRegenHost m_Regen;') 'CpuDirector owns an ExtractorRegenHost'
    $add=Body $cpu 'bool CpuDirector::AddObject(Handle h, const char *ObjClass, const char *ODFName, float RandomNum)'
    Assert ($add -match 'IsClass\(ObjClass, "CLASS_EXTRACTOR"\)' -and $add -match 'm_Regen\.AddObject\(h, ODFName\)') 'only CLASS_EXTRACTOR objects are tracked'
    $execute=Body $cpu 'bool CpuDirector::Execute(int TPS)'
    Assert ($execute -match 'if\(!IsNetworkOn\(\) \|\| GetCurWorld\(\)==0\)\r?\n\s*m_Regen\.Execute\(TPS\);') 'the regen runs every turn in the lockstep world'
    $observe=Body $cpu 'void CpuDirector::ObserveExtractorDamage(Handle h, int TPS)'
    Assert ($observe -match 'm_Regen\.ObserveDamage\(h, TPS\)') 'the damage observer reaches the host'
    $save=Body $cpu 'bool CpuDirector::SaveTail(bool missionSave)'
    Assert ($save.IndexOf('m_Tactics.Save()') -ge 0 -and $save.IndexOf('m_Regen.Save(true)') -gt $save.IndexOf('m_Tactics.Save()')) 'regen is saved after the tactics'
    # T-1105: "REX3" says the explored map radar follows; read only after it.
    Assert ($save.IndexOf('vrv::mapfog::SaveBlock()') -gt $save.IndexOf('m_Regen.Save(true)')) 'the explored map radar is saved after regen'
    $load=Body $cpu 'bool CpuDirector::LoadTail(bool missionSave)'
    Assert ($load -match 'm_RegenLoaded = m_Regen\.Load\(\);') 'the regen block is read when the tactics were read'
    Assert ($load -match 'if\(m_RegenLoaded && m_Regen\.More\(\) && !vrv::mapfog::LoadBlock\(\)\)') 'the explored map radar is read only after a REX3 regen block'
    $post=Body $cpu 'bool CpuDirector::PostLoadTail(bool missionSave)'
    Assert ($post -match 'if\(m_RegenLoaded\)\r?\n\s*m_Regen\.PostLoad\(\);') 'loaded handles are converted'
    $hostText=[IO.File]::ReadAllText($HostSource)
    Assert ($hostText -match 'max / 100') '1% of the plain extractor maximum is added'
    Assert ($hostText -match '90 \* TPS' -and $hostText -match '30 \* TPS') '90-second wait and 30-second cadence are in turns'
    Assert ($hostText -match 'virtual_class_extractor_upgraded') 'an upgraded extractor is recognized by its provided class'
    Assert ($hostText -match 'kAURA_FULL_M = 100\.0f' -and $hostText -match 'kAURA_RANGE_M = 500\.0f') 'the aura reaches 100 m at full rate and 500 m at none'
    Assert ($hostText -match 'kSELF_RATE = 2000' -and $hostText -match 'kAURA_RATE = 2000') 'the self heal and the aura restore 2% per step'
    Assert ($hostText -match 'AddAmmo\(') 'the aura also restores ammunition'
    Assert ($hostText -match 'IsTeamAllied\(') 'the aura covers allied teams, not only its own'
    Assert ($hostText -match 'm_Turn % TPS' -and $hostText -match 'OwedAmount') 'the aura drips every second through the window phase'

    foreach($pair in @(@($InstantSource,'void instantMission::PreDamage(const int curWorld, Handle h, const char* pContext, DAMAGE &dmg)'),@($StrategySource,'void Strategy02::PreDamage(const int curWorld, Handle h, const char* pContext, DAMAGE &dmg)'))) {
        $mission=[IO.File]::ReadAllText($pair[0])
        $pre=Body $mission $pair[1]
        Assert ($pre -match 'curWorld==0 && dmg\.value > 0\.0f' -and $pre -match 'm_Cpu\.ObserveExtractorDamage\(h, m_GameTPS\)') "$($pair[1]) notes real world-0 damage for the regen"
    }

    $build=[IO.File]::ReadAllText($BuildScript)
    Assert ([regex]::Matches($build,'(?m)^set "SRC_Strategy02=[^\r\n]*shared\\ExtractorRegenHost\.cpp').Count -eq 1 -and [regex]::Matches($build,'(?m)^set "SRC_Instant=[^\r\n]*shared\\ExtractorRegenHost\.cpp').Count -eq 1) 'Strategy02 (MPI) and Instant (IA) both build the regen host'

    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $fixture=Join-Path $PSScriptRoot 'tests/ExtractorRegenHostTests.cpp'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        $exe=Join-Path $work 'regen.exe';$runner=Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/regen.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw "Extractor regen fixture did not compile ($flags)."}
        & $exe
        if($LASTEXITCODE) {throw "Extractor regen fixture failed ($flags)."}
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-extractor-regen-*') {throw 'Unexpected extractor regen fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
