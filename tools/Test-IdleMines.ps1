<# T-335: idle craft with combat mines lay a few where the enemy drives. Pure
   rules (IdleMinesTests.cpp) and the engine side against a fake world
   (IdleMinesHostTests.cpp), each in debug and the release flags, plus the
   call in CpuDirector::Execute, the save chain ("TG" tag) and the build lists. #>
[CmdletBinding()]
param([string]$CoreSource,[string]$HostSource,[string]$HostHeader,[string]$DirectorSource,[string]$DispatchSource,[string]$BuildScript)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$shared=Join-Path $repo 'src/shared'
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-idle-mines-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
function Assert([bool]$Ok,[string]$What) {if(-not $Ok) {throw "FAIL: $What"}; Write-Host "PASS: $What"}
function Body([string]$Text,[string]$Start) {
    $m=[regex]::Match($Text,'(?ms)^'+[regex]::Escape($Start)+'.*?^\}')
    if(-not $m.Success) {throw "Missing $Start"}
    $m.Value
}
try {
    if($CoreSource) {Copy-Item -LiteralPath $CoreSource -Destination (Join-Path $work 'IdleMines.h')}
    if(-not $HostSource) {$HostSource=Join-Path $shared 'IdleMinesHost.cpp'}
    if(-not $HostHeader) {$HostHeader=Join-Path $shared 'IdleMinesHost.h'}
    $strip={param($t) [regex]::Replace([regex]::Replace($t,'(?m)^#include[^\r\n]*',''),'(?m)^#pragma once[^\r\n]*','')}
    $impl=@(
        (& $strip ([IO.File]::ReadAllText((Join-Path $shared 'WeaponChoiceHost.h')))),
        (& $strip ([IO.File]::ReadAllText((Join-Path $shared 'WeaponChoiceHost.cpp')))),
        (& $strip ([IO.File]::ReadAllText($HostHeader))),
        (& $strip ([IO.File]::ReadAllText($HostSource)))
    ) -join "`r`n"
    [IO.File]::WriteAllText((Join-Path $work 'idle_host_impl.inc'),$impl,[Text.UTF8Encoding]::new($false))
    $map=[IO.File]::ReadAllText((Join-Path $shared 'MapUtils.h'))
    $odf=(Body $map 'inline void CleanODFName(')+"`r`n"+(Body $map 'inline bool GetODFStringInherited(')
    [IO.File]::WriteAllText((Join-Path $work 'maputils_odf.inc'),$odf,[Text.UTF8Encoding]::new($false))

    # The call: every turn of the director, in the lockstep world; the planner
    # keeps its own half-second rhythm on the saved turn counter.
    if(-not $DirectorSource) {$DirectorSource=Join-Path $shared 'CpuDirector.cpp'}
    if(-not $DispatchSource) {$DispatchSource=Join-Path $shared 'AiDispatch.cpp'}
    if(-not $BuildScript) {$BuildScript=Join-Path $repo 'build.cmd'}
    $cpu=[IO.File]::ReadAllText($DirectorSource)
    $cpuHeader=[IO.File]::ReadAllText((Join-Path $shared 'CpuDirector.h'))
    $execute=Body $cpu 'bool CpuDirector::Execute(int TPS)'
    Assert ($cpuHeader -match '#include "IdleMinesHost\.h"' -and $cpuHeader -match 'IdleMinesHost m_Mines;') 'CpuDirector owns an IdleMinesHost'
    Assert ($execute -match 'if\(!IsNetworkOn\(\) \|\| GetCurWorld\(\)==0\)\r?\n\s*m_Mines\.Execute\(m_TurnCounter, TPS, &WeaponCapOf, &m_Ai\);') 'CpuDirector::Execute runs the planner in the lockstep world, on its saved turn counter, with the difficulty cap'
    Assert ($execute.IndexOf('m_Orders.Execute(TPS);') -lt $execute.IndexOf('m_Mines.Execute(')) 'after the orders of the turn'
    Assert ($cpu -match 'm_Mines\.SetBusy\(MinesBusy, this\);') 'busy craft are asked of the director'
    $busy=Body $cpu 'bool CpuDirector::MineCraftBusy(Handle h) const'
    Assert ($busy -match 'm_Tactics\.Owns\(h\)' -and $busy -match 'IsUnassigned\(h\)' -and $busy -match 'IsMinelayer\(h\)' -and $busy -match 'HasDefendJob\(h\)' -and $busy -match 'IsAutonomousOrder\(h') 'a craft of the tactics, a dispatcher role (but the minelayer), Defend or another VRV order is busy'
    Assert ($busy -match 'IsAutonomousOrder\(h, CMD_NONE, 0, false\)') 'the busy query excludes the external owner callback, which includes the planner itself'
    $owns=Body $cpu 'bool CpuDirector::OwnsAutonomousOrder(Handle h, int Cmd, Handle Who) const'
    Assert ($owns -match 'm_Mines\.OwnsOrder\(h, Cmd\)') "the planner's Go To counts as VRV's own order (UnitRadio keeps it quiet)"

    # The save: the APC block's "TG" tag, the planner's block, then the tactics.
    $save=Body $cpu 'bool CpuDirector::SaveTail(bool missionSave)'
    $iApc=$save.IndexOf('m_Ai.SaveApcs()');$iMines=$save.IndexOf('m_Mines.Save()');$iTactics=$save.IndexOf('m_Tactics.Save()')
    Assert ($iApc -ge 0 -and $iApc -lt $iMines -and $iMines -lt $iTactics) 'saved after the APC block, before the tactics'
    $load=Body $cpu 'bool CpuDirector::LoadTail(bool missionSave)'
    Assert ($load -match 'if\(ret && m_ApcLoaded && m_Ai\.MinesFollow\(\)\)\r?\n\s*ret = m_MinesLoaded = m_Mines\.Load\(\);') 'loaded only when the APC block says "TG"'
    $lApc=$load.IndexOf('m_Ai.LoadApcs()');$lMines=$load.IndexOf('m_Mines.Load()');$lTactics=$load.IndexOf('m_Tactics.Load()')
    Assert ($lApc -lt $lMines -and $lMines -lt $lTactics) 'loaded in the order it was saved'
    Assert ($load.IndexOf('m_Mines.Init();') -ge 0 -and $load.IndexOf('m_Mines.Init();') -lt $lApc) 'an older save starts the planner empty'
    $post=Body $cpu 'bool CpuDirector::PostLoadTail(bool missionSave)'
    Assert ($post -match 'if\(m_MinesLoaded\)\r?\n\s*m_Mines\.PostLoad\(\);') 'the loaded handles are converted'
    $ai=[IO.File]::ReadAllText($DispatchSource)
    Assert ($ai -match 'static const int kAPC_BLOCK_MINES = 0x47540000;') 'the "TG" tag'
    $saveApcs=Body $ai 'bool AiDispatch::SaveApcs(void)'
    Assert ($saveApcs -match 'int count = MAX_UNITS \+ kAPC_BLOCK_MINES;') 'the APC block is written with "TG"'
    $loadApcs=Body $ai 'bool AiDispatch::LoadApcs(void)'
    Assert ($loadApcs -match '\(count != MAX_UNITS \+ kAPC_BLOCK_OPTION\)' -and $loadApcs -match '\(count != MAX_UNITS \+ kAPC_BLOCK_MINES\)') 'saves of "TF" and "TG" both load'
    Assert ($loadApcs -match 'm_MinesFollow = count == MAX_UNITS \+ kAPC_BLOCK_MINES;' -and $loadApcs -match 'const bool option = count == MAX_UNITS \+ kAPC_BLOCK_OPTION \|\| m_MinesFollow;') '"TG" is "TF" plus the planner'

    # Both mission DLLs (IA and MPI) build it.
    $build=[IO.File]::ReadAllText($BuildScript)
    Assert ([regex]::Matches($build,'(?m)^set "SRC_Strategy02=[^\r\n]*shared\\IdleMinesHost\.cpp').Count -eq 1 -and [regex]::Matches($build,'(?m)^set "SRC_Instant=[^\r\n]*shared\\IdleMinesHost\.cpp').Count -eq 1) 'Strategy02 (MPI) and Instant (IA) both build the planner'

    $hostText=[IO.File]::ReadAllText($HostSource)
    $core=[IO.File]::ReadAllText($(if($CoreSource) {$CoreSource} else {Join-Path $shared 'IdleMines.h'}))
    Assert (($hostText+$core) -notmatch 'GetRandomFloat|rand\(|GetTime\(|GetAsyncKeyState|IFace_|GetLocalPlayer|GetPlayerHandle|std::unordered') 'the planner reads no local, random or hash-ordered input'
    Assert ($hostText -match 'std::sort\(s_Craft\.begin\(\), s_Craft\.end\(\), Before\)' -and (Body $hostText 'bool Before(const Craft &a, const Craft &b) {') -notmatch '\.h\b') 'the craft are visited by position, never by handle value'

    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    foreach($fixtureName in @('IdleMinesTests.cpp','IdleMinesHostTests.cpp')) {
        $fixture=Join-Path $PSScriptRoot "tests/$fixtureName"
        foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
            $exe=Join-Path $work 'mines.exe';$runner=Join-Path $work 'build.cmd'
            [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/mines.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
            & $env:ComSpec /d /c $runner
            if($LASTEXITCODE) {throw "Idle mines fixture $fixtureName did not compile ($flags)."}
            & $exe
            if($LASTEXITCODE) {throw "Idle mines fixture $fixtureName failed ($flags)."}
        }
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-idle-mines-*') {throw 'Unexpected idle mines fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
