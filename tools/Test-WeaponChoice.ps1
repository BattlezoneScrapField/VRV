<# T-648: the weapon choice of computer-driven craft. Pure scoring
   (WeaponChoiceTests.cpp) and the engine side against fake ODFs and objects
   (WeaponChoiceHostTests.cpp), each in debug and the release flags, plus the
   call in CpuDirector::Execute and the difficulty cap in AiDispatch. #>
[CmdletBinding()]
param([string]$CoreSource,[string]$HostSource,[string]$HostHeader,[string]$DirectorSource,[string]$DispatchSource)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$shared=Join-Path $repo 'src/shared'
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-weapon-choice-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
function Assert([bool]$Ok,[string]$What) {if(-not $Ok) {throw "FAIL: $What"}; Write-Host "PASS: $What"}
function Body([string]$Text,[string]$Start) {
    $m=[regex]::Match($Text,'(?ms)^'+[regex]::Escape($Start)+'.*?^\}')
    if(-not $m.Success) {throw "Missing $Start"}
    $m.Value
}
try {
    if($CoreSource) {Copy-Item -LiteralPath $CoreSource -Destination (Join-Path $work 'WeaponChoice.h')}
    if(-not $HostSource) {$HostSource=Join-Path $shared 'WeaponChoiceHost.cpp'}
    if(-not $HostHeader) {$HostHeader=Join-Path $shared 'WeaponChoiceHost.h'}
    $strip={param($t) [regex]::Replace([regex]::Replace($t,'(?m)^#include[^\r\n]*',''),'(?m)^#pragma once[^\r\n]*','')}
    $impl=(& $strip ([IO.File]::ReadAllText($HostHeader)))+"`r`n"+(& $strip ([IO.File]::ReadAllText($HostSource)))
    [IO.File]::WriteAllText((Join-Path $work 'weapon_host_impl.inc'),$impl,[Text.UTF8Encoding]::new($false))
    $map=[IO.File]::ReadAllText((Join-Path $shared 'MapUtils.h'))
    $odf=(Body $map 'inline void CleanODFName(')+"`r`n"+(Body $map 'inline bool GetODFStringInherited(')
    [IO.File]::WriteAllText((Join-Path $work 'maputils_odf.inc'),$odf,[Text.UTF8Encoding]::new($false))

    # The call: once a second, in the lockstep world, with the difficulty cap.
    if(-not $DirectorSource) {$DirectorSource=Join-Path $shared 'CpuDirector.cpp'}
    if(-not $DispatchSource) {$DispatchSource=Join-Path $shared 'AiDispatch.cpp'}
    $cpu=[IO.File]::ReadAllText($DirectorSource)
    $execute=Body $cpu 'bool CpuDirector::Execute(int TPS)'
    Assert ($cpu -match '#include "WeaponChoiceHost\.h"') 'CpuDirector includes WeaponChoiceHost.h'
    Assert ($execute -match 'if\(TPS>0 && m_TurnCounter%TPS==\(2%TPS\) && \(!IsNetworkOn\(\) \|\| GetCurWorld\(\)==0\)\)\r?\n\s*vrv::weaponchoice::Update\(&WeaponCapOf, &m_Ai\);') 'CpuDirector::Execute chooses weapons once a second in the lockstep world'
    Assert ($execute.IndexOf('m_Orders.Execute(TPS);') -lt $execute.IndexOf('vrv::weaponchoice::Update(')) 'weapons are chosen after the orders of the turn'
    Assert ($execute -match 'if\(!IsNetworkOn\(\) \|\| GetCurWorld\(\)==0\)\r?\n\s*vrv::weaponchoice::Lob\(m_TurnCounter, TPS, &WeaponCapOf, &m_Ai\);') 'CpuDirector::Execute lobs on its saved turn counter, in the lockstep world'
    Assert ($cpu -match 'static int WeaponCapOf\(void \*Ai, Handle h\) \{ return static_cast<const AiDispatch \*>\(Ai\)->WeaponCap\(h\); \}') 'the cap comes from AiDispatch::WeaponCap'
    $cap=Body ([IO.File]::ReadAllText($DispatchSource)) 'int AiDispatch::WeaponCap(Handle h) const'
    Assert ($cap -match 'm_TeamDifficulty\[team\]' -and $cap -match 'WeaponSlot%d' -and $cap -match 'MinWeaponMask' -and $cap -match 'WeaponMask%d') 'the cap is the union of the difficulty masks'
    Assert ($cap -notmatch 'RandomIndex|GetRandomFloat|rand\(') 'the cap draws no random number'
    $hostText=[IO.File]::ReadAllText($HostSource)
    Assert ($hostText -notmatch 'GetRandomFloat|rand\(|GetTime\(|GetAsyncKeyState|IFace_|GetLocalPlayer') 'the choice reads no local or random input'

    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    foreach($fixtureName in @('WeaponChoiceTests.cpp','WeaponChoiceHostTests.cpp')) {
        $fixture=Join-Path $PSScriptRoot "tests/$fixtureName"
        foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
            $exe=Join-Path $work 'weapons.exe';$runner=Join-Path $work 'build.cmd'
            [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/weapons.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
            & $env:ComSpec /d /c $runner
            if($LASTEXITCODE) {throw "Weapon choice fixture $fixtureName did not compile ($flags)."}
            & $exe
            if($LASTEXITCODE) {throw "Weapon choice fixture $fixtureName failed ($flags)."}
        }
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-weapon-choice-*') {throw 'Unexpected weapon choice fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
