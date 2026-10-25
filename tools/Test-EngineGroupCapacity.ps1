<# Execute the production engine group-choice fallback with human, reservation and FFA cases. #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$vcvars=$env:VCVARS
if(-not $vcvars) {
    $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
    $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
    if($vs) {$vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'}
}
if(-not $vcvars -or -not(Test-Path -LiteralPath $vcvars)) {throw 'MSVC Build Tools are required.'}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-group-capacity-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $shim=@'
#pragma once
typedef int Handle;
#define MAX_TEAMS 16
Handle GetPlayerHandle(int Team);
bool IsTeamplayOn();
'@
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'),$shim,[Text.Encoding]::ASCII)
    $exe=Join-Path $work 'capacity.exe'
    $runner=Join-Path $work 'build.cmd'
    $fixture=Join-Path $PSScriptRoot 'tests/EngineGroupCapacityTests.cpp'
    $shared=Join-Path $repo 'src/shared'
    $commands="@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /MT /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/capacity.obj`" `"$fixture`"`r`n"
    [IO.File]::WriteAllText($runner,$commands,[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) {throw 'Native group-capacity fixture did not compile.'}
    & $exe
    if($LASTEXITCODE) {throw 'Native group-capacity fixture failed.'}
} finally {
    $resolved=[IO.Path]::GetFullPath($work)
    if((Split-Path $resolved -Parent) -ine $tempRoot -or (Split-Path $resolved -Leaf) -notlike 'VRV-group-capacity-*') {throw 'Unexpected fixture cleanup path.'}
    Remove-Item -LiteralPath $resolved -Recurse -Force
}
