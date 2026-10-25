<# Executes the production ace controller with network interpolation/physics fixtures. #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-hover-motion-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $source=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/HoverAces.cpp'))
    $constants=$source.Substring($source.IndexOf('enum'),$source.IndexOf('static bool IsClass(')-$source.IndexOf('enum'))
    $method=[regex]::Match($source,'(?s)void HoverAces::Execute\(.*?\n\}').Value
    if(-not $method) {throw 'Ace controller not found.'}
    $attitude=[regex]::Match($source,'(?s)static void ApplyHoverAttitude\(.*?\n\}').Value
    $prediction=[regex]::Match($source,'(?s)void HoverAces::PredictNative\(.*?\n\}').Value
    $snapshot=[regex]::Match($source,'(?s)void HoverAces::CopyNativePrediction\(.*?\n\}').Value
    [IO.File]::WriteAllText((Join-Path $work 'hover_motion.inc'),$constants+"`n"+$attitude+"`n"+$method+"`n"+$prediction+"`n"+$snapshot,[Text.UTF8Encoding]::new($false))
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'),@'
#pragma once
typedef int Handle;
enum { MAX_TEAMS=16 };
struct Vector { float x,y,z; Vector(float X=0,float Y=0,float Z=0):x(X),y(Y),z(Z){} };
struct Matrix { Vector right,up,front,posit; Matrix():right(1,0,0),up(0,1,0),front(0,0,1){} };
struct VehicleControls {float braccel,steer,pitch,strafe; char jump,deploy,eject,abandon,fire,next,prev,special;};
'@,[Text.Encoding]::ASCII)
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        if($vs) {$vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'}
    }
    if(-not $vcvars -or -not(Test-Path -LiteralPath $vcvars)) {throw 'MSVC Build Tools are required.'}
    $fixture=Join-Path $PSScriptRoot 'tests/HoverMotionTests.cpp'
    $shared=Join-Path $repo 'src/shared'; $exe=Join-Path $work 'hover.exe'; $runner=Join-Path $work 'build.cmd'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W3 /std:c++17 /MT /fp:precise /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\hover.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) {throw 'Ace motion fixture did not compile.'}
    & $exe
    if($LASTEXITCODE) {throw 'Ace motion fixture failed.'}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-hover-motion-*') {throw 'Unexpected ace fixture path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
