[CmdletBinding()]
param([string]$OrdersSource)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-manual-attack-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try{
    $vcvars=$env:VCVARS
    if(-not $vcvars){$vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe';$vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath;$vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'}
    $source=[IO.File]::ReadAllText($(if($OrdersSource){$OrdersSource}else{Join-Path $repo 'src/shared/UnitOrders.cpp'}))
    $body=[regex]::Match($source,'(?ms)^void UnitOrders::UpdateHunter\(.*?^\}').Value
    $resupply=[regex]::Match($source,'(?ms)^bool UnitOrders::UpdateFighterResupply\(.*?^\}').Value
    if(-not $body -or -not $resupply){throw 'Production fighter update missing.'}
    $body=$resupply+"`n"+$body
    $constants=''
    foreach($m in [regex]::Matches($source.Substring(0,$source.IndexOf('UnitOrders::UnitOrders')),'(?ms)^static const \S+ (\w+).*?;')){
        if($body -match ('\b'+[regex]::Escape($m.Groups[1].Value)+'\b')){$constants+=$m.Value+"`n"}
    }
    [IO.File]::WriteAllText((Join-Path $work 'ManualAttackImpl.inc'),$constants+"`n"+$body,[Text.UTF8Encoding]::new($false))
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'),"#pragma once`n#include <stddef.h>`ntypedef int Handle;`nenum { MAX_TEAMS=16 };`nstruct Vector {float x,y,z;Vector(float X=0,float Y=0,float Z=0):x(X),y(Y),z(Z){}};`nstruct Matrix {Vector right;float rightw;Vector up;float upw;Vector front;float frontw;Vector posit;float positw;};`n",[Text.Encoding]::ASCII)
    $exe=Join-Path $work 'attack.exe';$runner=Join-Path $work 'build.cmd'
    foreach($flags in '/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG'){
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$work`" /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/attack.obj`" `"$PSScriptRoot/tests/ManualAttackTests.cpp`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw 'Manual Attack fixture did not compile.'}
        & $exe
        if($LASTEXITCODE){throw 'Manual Attack fixture failed.'}
    }
}finally{
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-manual-attack-*'){throw 'Unexpected manual Attack cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
