<# Execute the native mesh build guard (T-1101) in debug and production release.
   -StockControl removes the guard and runs the same oracle on the stock call:
   two threads then build or draw a new mesh at once and the fixture fails.
   T-1106: the fixture also injects refused page unlocks, flushes, protection
   returns and pins on PAGE_EXECUTE_READ pages. -Preimage <header> builds it
   against an older EngineMeshBuildGuard.h and passes only if that header FAILS
   both ways: with the fault cases (the T-1101 header leaves a replacement
   unowned after a refused flush) and without them (--no-faults: a bit lost to
   a stale stock store of the flags makes the T-1101 guard rebuild). #>
[CmdletBinding()]
param([string]$SourceRoot,[switch]$StockControl,[string]$Preimage,[string[]]$FixtureDefine,[string[]]$FixtureArgs)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-mesh-build-guard-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=if(Test-Path -LiteralPath $vswhere) {& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath}
        $vcvars=if($vs) {Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'} else {'S:\VSBuildTools\VC\Auxiliary\Build\vcvars32.bat'}
    }
    $exe=Join-Path $work 'meshbuild.exe';$runner=Join-Path $work 'build.cmd'
    $shared=Join-Path $repo 'src/shared';$fixture=Join-Path $PSScriptRoot 'tests/EngineMeshBuildGuardTests.cpp'
    $includes="/I`"$shared`"";$define=''
    if($Preimage) {
        # The fixture includes "EngineMeshBuildGuard.h" from its own folder
        # first, so both are copied next to each other.
        $pre=Join-Path $work 'pre'
        New-Item -ItemType Directory -Path $pre | Out-Null
        Copy-Item -LiteralPath (Resolve-Path -LiteralPath $Preimage).Path -Destination (Join-Path $pre 'EngineMeshBuildGuard.h')
        Copy-Item -LiteralPath $fixture -Destination (Join-Path $pre 'EngineMeshBuildGuardTests.cpp')
        $fixture=Join-Path $pre 'EngineMeshBuildGuardTests.cpp'
        $includes="/I`"$pre`" /I`"$shared`"";$define='/D VRV_MESHBUILD_PREIMAGE'
    }
    foreach($name in $FixtureDefine) {if($name -notmatch '^[A-Z0-9_]+(=[0-9]+)?$') {throw "Unexpected define: $name"};$define+=" /D $name"}
    foreach($optimization in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        Write-Output "Mesh build guard: $optimization"
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $optimization $define $includes /Fe:`"$exe`" /Fo:`"$work\meshbuild.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Mesh build guard fixture did not compile.'}
        if($Preimage) {
            # Both the fault cases and, without them, the stale-store case
            # (a lost bit must not rebuild) must reject the older header.
            & $exe @FixtureArgs
            if(-not $LASTEXITCODE) {throw "The fault oracle passed the preimage header ($optimization): it no longer detects that header's transaction defects."}
            & $exe --no-faults @FixtureArgs
            if(-not $LASTEXITCODE) {throw "The stale-store oracle passed the preimage header ($optimization): it no longer detects a rebuild after a lost bit."}
            Write-Output "PASS: the fault and stale-store oracles reject the preimage header ($optimization)."
            continue
        }
        if($StockControl) {& $exe --stock-control @FixtureArgs} else {& $exe @FixtureArgs}
        if($LASTEXITCODE) {throw "Mesh build guard fixture failed ($optimization)."}
    }
    # The preimage failing is this run's success.
    if($Preimage) {$global:LASTEXITCODE=0}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-mesh-build-guard-*') {throw 'Unexpected mesh build guard cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
