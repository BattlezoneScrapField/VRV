<# Execute the native group capacity jump in a relocated synthetic public185
   image and inject refused page unlocks, flushes and protection returns on
   the PAGE_EXECUTE_READ site page, at install and at removal. -Preimage
   <header> builds it against an older EngineGroupCapacity.h and passes only
   if that header FAILS both ways (the T-1107 header takes RWX for the
   original protection after a refused restore, frees its bridge and forgets
   the site). #>
[CmdletBinding()]
param([string]$SourceRoot,[string]$Preimage,[string[]]$FixtureDefine)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-group-capacity-fault-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=if(Test-Path -LiteralPath $vswhere) {& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath}
        $vcvars=if($vs) {Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'} else {'S:\VSBuildTools\VC\Auxiliary\Build\vcvars32.bat'}
    }
    $shim=@'
#pragma once
typedef int Handle;
#define MAX_TEAMS 16
Handle GetPlayerHandle(int Team);
bool IsTeamplayOn();
'@
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'),$shim,[Text.Encoding]::ASCII)
    $fixture=Join-Path $PSScriptRoot 'tests/EngineGroupCapacityFaultTests.cpp'
    $shared=Join-Path $repo 'src/shared'
    $includes="/I`"$shared`" /I`"$work`"";$define=''
    if($Preimage) {
        # The fixture includes "EngineGroupCapacity.h" from its own folder
        # first, so both are copied next to each other.
        $pre=Join-Path $work 'pre'
        New-Item -ItemType Directory -Path $pre | Out-Null
        Copy-Item -LiteralPath (Resolve-Path -LiteralPath $Preimage).Path -Destination (Join-Path $pre 'EngineGroupCapacity.h')
        Copy-Item -LiteralPath $fixture -Destination (Join-Path $pre 'EngineGroupCapacityFaultTests.cpp')
        $fixture=Join-Path $pre 'EngineGroupCapacityFaultTests.cpp'
        $includes="/I`"$pre`" /I`"$shared`" /I`"$work`"";$define='/D VRV_GROUPCAP_PREIMAGE'
    }
    foreach($name in $FixtureDefine) {if($name -notmatch '^[A-Z0-9_]+$') {throw "Unexpected define: $name"};$define+=" /D $name"}
    $exe=Join-Path $work 'group-capacity.exe';$runner=Join-Path $work 'build.cmd'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        Write-Output "Native group capacity fault oracle: $flags"
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags $define $includes /Fe:`"$exe`" /Fo:`"$work/group-capacity.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Native group capacity fault fixture did not compile.'}
        & $exe
        if($Preimage) {
            if(-not $LASTEXITCODE) {throw "The fault oracle passed the preimage header ($flags): it no longer detects that header's transaction defects."}
            Write-Output "PASS: the fault oracle rejects the preimage header ($flags)."
            continue
        }
        if($LASTEXITCODE) {throw "Native group capacity fault fixture failed ($flags)."}
    }
    # The preimage failing is this run's success.
    if($Preimage) {$global:LASTEXITCODE=0}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-group-capacity-fault-*') {throw 'Unexpected group capacity fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
