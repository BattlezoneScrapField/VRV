<# Executes production autonomous pool selection and deployment. #>
[CmdletBinding()]
param([string]$SourceRoot)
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
$work=Join-Path $tempRoot ('VRV-scavenger-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $source=[IO.File]::ReadAllText((Join-Path $repo 'src\shared\UnitOrders.cpp'))
    function Method([string]$Signature) {
        $body=[regex]::Match($source,'(?s)'+[regex]::Escape($Signature)+'.*?\n\}').Value
        if(-not $body) { throw "Production method missing: $Signature" }; return $body+"`n"
    }
    $impl=([regex]::Matches($source.Substring(0,$source.IndexOf('UnitOrders::UnitOrders')), '(?ms)^static const .*?;') | ForEach-Object Value) -join "`n"
    $impl+="`nenum { SCAV_NONE, SCAV_POOL, SCAV_REPAIR };`nenum { IDLE_SCAVENGE, IDLE_SCAVENGED, IDLE_HOME };`n"
    if($source.Contains('static int CompareOrderPlace(')) { $impl+=Method 'static int CompareOrderPlace(' }
    foreach($sig in @('static bool IsClass(', 'void UnitOrders::ResetTail(', 'bool UnitOrders::PoolTaken(',
        'int UnitOrders::FindPool(', 'void UnitOrders::SendToPool(', 'void UnitOrders::AssignPools(', 'void UnitOrders::UpdateScav(', 'void UnitOrders::ScavAutonomy(',
        'bool UnitOrders::NeedScrapKeeper(', 'int UnitOrders::KeepScrapNearBase(', 'bool UnitOrders::ScavRepair(', 'void UnitOrders::ScavResume(')) { $impl+=Method $sig }
    [IO.File]::WriteAllText((Join-Path $work 'scavenger_impl.inc'),$impl,[Text.UTF8Encoding]::new($false))
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'),@'
#pragma once
typedef int Handle;
enum { MAX_TEAMS=16 };
struct Vector { float x,y,z; Vector(float X=0,float Y=0,float Z=0):x(X),y(Y),z(Z){} };
'@,[Text.Encoding]::ASCII)
    $shared=Join-Path (Split-Path $PSScriptRoot -Parent) 'src\shared'
    $fixture=Join-Path $PSScriptRoot 'tests\ScavengerTests.cpp'
    $runner=Join-Path $work 'build.cmd'; $exe=Join-Path $work 'scavenger.exe'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W3 /std:c++17 /MT /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\scavenger.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) { throw 'Scavenger fixture did not compile.' }; & $exe
    if($LASTEXITCODE) { throw 'Scavenger fixture failed.' }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-scavenger-*') { throw 'Unexpected fixture cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
