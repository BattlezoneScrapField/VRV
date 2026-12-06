<# Executes the production computer tactics (src/shared/CpuTactics.cpp) against a
   world fixture: Computer Scrap income, flank raids, retreat and recall, patrols,
   ambushes, tower building with and without power, Easy/Hard profiles, save/load
   and lockstep determinism. #>
[CmdletBinding()]
param([string]$SourceRoot,[string]$TacticsSource)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) { (Resolve-Path -LiteralPath $SourceRoot).Path } else { Split-Path $PSScriptRoot -Parent }
$vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$vcvars=$env:VCVARS
if(-not $vcvars) { $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath; $vcvars=Join-Path $vs 'VC\Auxiliary\Build\vcvars32.bat' }
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-tactics-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $tacticsPath=if($TacticsSource) {(Resolve-Path -LiteralPath $TacticsSource).Path} else {Join-Path $repo 'src/shared/CpuTactics.cpp'}
    $impl=[IO.File]::ReadAllText($tacticsPath)
    $impl=[regex]::Replace($impl,'(?m)^#include [<"][^>"\r\n]+[>"]\r?\n','')
    [IO.File]::WriteAllText((Join-Path $work 'tactics_impl.inc'),$impl,[Text.UTF8Encoding]::new($false))
    [IO.File]::Copy((Join-Path $repo 'src/shared/CpuTactics.h'),(Join-Path $work 'CpuTactics.h'))
    [IO.File]::Copy((Join-Path $repo 'src/shared/TacticsGoto.h'),(Join-Path $work 'TacticsGoto.h'))
    [IO.File]::Copy((Join-Path $repo 'src/shared/ServiceTrip.h'),(Join-Path $work 'ServiceTrip.h'))
    # The pocket service charges (T-911), damage witness, and retreat boost registry.
    foreach($header in @('PocketService.h','CombatEvents.h','CombatSource.h','Hitmarker.h','HitmarkerStyle.h','HitmarkerSound.h','RetreatBoost.h','WorldObjectIndex.h')) {
        [IO.File]::Copy((Join-Path $repo "src/shared/$header"),(Join-Path $work $header))
    }
    $shim=@'
#pragma once
#include <stddef.h>
typedef int Handle;
typedef float Time;
enum { MAX_TEAMS=16 };
struct Vector { float x,y,z; Vector(float X=0,float Y=0,float Z=0):x(X),y(Y),z(Z){} };
'@
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'),$shim,[Text.Encoding]::ASCII)
    $fixture=Join-Path $PSScriptRoot 'tests/TacticsTests.cpp'
    $exe=Join-Path $work 'tactics.exe'; $runner=Join-Path $work 'build.cmd'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /std:c++17 /MT /I`"$work`" /Fe:`"$exe`" /Fo:`"$work\tactics.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) { throw 'Tactics fixture did not compile.' }
    & $exe
    if($LASTEXITCODE) { throw 'Tactics fixture failed.' }
    # The ODF cache the tactics take a constructor's towers from (MapUtils.h).
    $utils=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/MapUtils.h'))
    $parts=foreach($pattern in @('(?s)inline void CleanODFName\(char \*Name\)\r?\n\{.*?\r?\n\}',
        '(?s)inline bool GetODFStringInherited\(.*?\r?\n\}', '(?s)struct CachedODFInfo\r?\n\{.*?\r?\n\};',
        '(?s)inline bool IsBuildingClassLabelName\(.*?\r?\n\}',
        '(?s)inline std::map<std::string, CachedODFInfo> &CachedODFStore\(\)\r?\n\{.*?\r?\n\}',
        '(?s)inline void ClearCachedODFInfo\(\)\r?\n\{.*?\r?\n\}',
        '(?s)inline const CachedODFInfo \*GetCachedODFInfo\(.*?\r?\n\}')) {
        $m=[regex]::Match($utils,$pattern)
        if(-not $m.Success) { throw "MapUtils.h no longer matches $pattern" }
        $m.Value
    }
    [IO.File]::WriteAllText((Join-Path $work 'odf_cache.inc'),($parts -join "`r`n`r`n"),[Text.UTF8Encoding]::new($false))
    $odfFixture=Join-Path $PSScriptRoot 'tests/OdfCacheTests.cpp'
    $odfExe=Join-Path $work 'odfcache.exe'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /std:c++17 /MT /I`"$work`" /Fe:`"$odfExe`" /Fo:`"$work\odfcache.obj`" `"$odfFixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) { throw 'ODF cache fixture did not compile.' }
    & $odfExe
    if($LASTEXITCODE) { throw 'ODF cache fixture failed.' }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-tactics-*') { throw 'Unexpected fixture cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
