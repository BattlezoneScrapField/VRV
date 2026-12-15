<# T-1089 (SRC-955): executes the render store accelerator fixture.
   T-1094: the fixture is also the patch-transaction failure oracle. It is built
   and run in Debug and Release; with the local public185 capture it also runs
   the install/remove lifecycle on the reviewed loops. -Preimage <header>
   builds the oracle against an older EngineRenderStores.h and passes only if
   that header FAILS the oracle (the T-1089 header must). T-1100: with
   -PreimageLevel t1094 the T-1094 header must fail the foreign-writer checks
   of BZEA audit V. T-1106: with -PreimageLevel t1100 the T-1100 header must
   fail the stale-ledger reproduction of BZEA audit VI. #>
[CmdletBinding()]
param([string]$SourceRoot,[string]$Preimage,[ValidateSet('t1089','t1094','t1100')][string]$PreimageLevel='t1089')
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-render-stores-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared=Join-Path $repo 'src/shared'
    $fixture=Join-Path $PSScriptRoot 'tests/RenderStoreTests.cpp'
    $capture=Join-Path (Split-Path $repo -Parent) '.freebuff/public-port-185/public-2.0.185-live.exe'
    function Build-Fixture([string]$name,[string]$flags,[string]$includes) {
        $exe=Join-Path $work "$name.exe"
        $runner=Join-Path $work "$name.cmd"
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags $includes /Fe:`"$exe`" /Fo:`"$work\$name.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner | Out-Host
        if($LASTEXITCODE) {throw "RenderStoreTests ($name) did not compile."}
        $exe
    }
    if($Preimage) {
        # The fixture includes "EngineRenderStores.h" from its own folder first,
        # so both are copied next to each other.
        $pre=Join-Path $work 'pre'
        New-Item -ItemType Directory -Path $pre | Out-Null
        Copy-Item -LiteralPath (Resolve-Path -LiteralPath $Preimage).Path -Destination (Join-Path $pre 'EngineRenderStores.h')
        Copy-Item -LiteralPath $fixture -Destination (Join-Path $pre 'RenderStoreTests.cpp')
        $fixture=Join-Path $pre 'RenderStoreTests.cpp'
        $level=switch($PreimageLevel) {'t1100' {'/DVRV_RENDERSTORES_T1100'} 't1094' {'/DVRV_RENDERSTORES_T1094'} default {'/DVRV_RENDERSTORES_PREIMAGE'}}
        $exe=Build-Fixture 'preimage' "/MT /O2 $level" "/I`"$pre`" /I`"$shared`""
        # The T-1100 reproduction runs on the captured public185 loops.
        if(Test-Path -LiteralPath $capture) {& $exe $capture} else {& $exe}
        if(-not $LASTEXITCODE) {throw "The failure oracle passed the $PreimageLevel preimage: it no longer detects that header's transaction defects."}
        Write-Host "PASS: the failure oracle rejects the $PreimageLevel preimage header."
        return
    }
    $hasCapture=Test-Path -LiteralPath $capture
    foreach($mode in @(@{Name='release';Flags='/MT /O2'},@{Name='debug';Flags='/MTd /Od /D_DEBUG'})) {
        $exe=Build-Fixture $mode.Name $mode.Flags "/I`"$shared`""
        if($hasCapture) {& $exe $capture} else {& $exe}
        if($LASTEXITCODE) {throw "RenderStoreTests ($($mode.Name)) failed."}
    }
    $lifecycle=if($hasCapture) {'; install/remove lifecycle ran on the captured public185 loops'} else {'; public185 capture absent, lifecycle on reviewed loops skipped'}
    Write-Host "PASS: the render store patch is a transaction in Debug and Release: exact bytes and protection, retried debts, no rollback into a protected page or over a foreign writer, conflicts kept, ledger taken over across mission DLLs$lifecycle."
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-render-stores-*') {throw 'Unexpected render store fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
