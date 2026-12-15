<# Execute actual native archive/history bridges and the production stream.
   T-1108: the fixture also injects refused page unlocks, flushes and
   protection returns on the PAGE_EXECUTE_READ site pages, at install and at
   removal. -Preimage <header> builds it against an older EngineOrderStream.h
   and passes only if that header FAILS both ways (the T-1107 header takes RWX
   for the original protection after a refused restore and forgets the site). #>
[CmdletBinding()]
param([string]$SourceRoot,[string]$OrdersSource,[string]$Preimage,[string[]]$FixtureDefine)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-native-orders-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=if(Test-Path -LiteralPath $vswhere) {& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath}
        $vcvars=if($vs) {Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'} else {'S:\VSBuildTools\VC\Auxiliary\Build\vcvars32.bat'}
    }
    $dll=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/DllBase.cpp'))
    $observers=''
    foreach($name in @('NativeArchiveOrders','NativeReplayOrders')) {
        $method=[regex]::Match($dll,'(?s)void '+$name+'\(.*?\n\}').Value
        if(-not $method) {throw "Missing actual engine observer: $name"}
        $observers+=$method+"`n"
    }
    $ordersPath=if($OrdersSource) {(Resolve-Path -LiteralPath $OrdersSource).Path} else {Join-Path $repo 'src/shared/UnitOrders.cpp'}
    $orders=[IO.File]::ReadAllText($ordersPath)
    $authority=[regex]::Match($orders,'(?s)static bool CanUseTacticalInput\(.*?\n\}').Value
    if(-not $authority) {throw 'Actual multiplayer input authority predicate missing.'}
    $observers+=$authority+"`n"
    # The T-1107 header has no observer counter.
    if($Preimage) {$observers=$observers -replace '(?m)^\s*vrv::orders::engineStream\.Observed\(\);\r?\n',''}
    [IO.File]::WriteAllText((Join-Path $work 'native_order_observers.inc'),$observers,[Text.UTF8Encoding]::new($false))
    $fixture=Join-Path $PSScriptRoot 'tests/NativeOrderStreamTests.cpp'
    $shared=Join-Path $repo 'src/shared'
    $includes="/I`"$shared`" /I`"$work`"";$define=''
    if($Preimage) {
        # The fixture includes "EngineOrderStream.h" from its own folder
        # first, so both are copied next to each other.
        $pre=Join-Path $work 'pre'
        New-Item -ItemType Directory -Path $pre | Out-Null
        Copy-Item -LiteralPath (Resolve-Path -LiteralPath $Preimage).Path -Destination (Join-Path $pre 'EngineOrderStream.h')
        Copy-Item -LiteralPath $fixture -Destination (Join-Path $pre 'NativeOrderStreamTests.cpp')
        $fixture=Join-Path $pre 'NativeOrderStreamTests.cpp'
        $includes="/I`"$pre`" /I`"$shared`" /I`"$work`"";$define='/D VRV_ORDERS_PREIMAGE'
    }
    # Extra fixture switches, e.g. -FixtureDefine VRV_ORDERS_STREAM_FIRST.
    foreach($name in $FixtureDefine) {if($name -notmatch '^[A-Z0-9_]+$') {throw "Unexpected define: $name"};$define+=" /D $name"}
    $exe=Join-Path $work 'orders.exe';$runner=Join-Path $work 'build.cmd'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        Write-Output "Native order stream: $flags"
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags $define $includes /Fe:`"$exe`" /Fo:`"$work/orders.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Native order stream fixture did not compile.'}
        & $exe
        if($Preimage) {
            if(-not $LASTEXITCODE) {throw "The fault oracle passed the preimage header ($flags): it no longer detects that header's transaction defects."}
            Write-Output "PASS: the fault oracle rejects the preimage header ($flags)."
            continue
        }
        if($LASTEXITCODE) {throw "Native order stream fixture failed ($flags)."}
    }
    # The preimage failing is this run's success.
    if($Preimage) {$global:LASTEXITCODE=0}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-native-orders-*') {throw 'Unexpected native order fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
