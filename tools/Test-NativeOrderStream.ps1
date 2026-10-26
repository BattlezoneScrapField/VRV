<# Execute actual native archive/history bridges and the production stream. #>
[CmdletBinding()]
param([string]$SourceRoot,[string]$OrdersSource)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-native-orders-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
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
    [IO.File]::WriteAllText((Join-Path $work 'native_order_observers.inc'),$observers,[Text.UTF8Encoding]::new($false))
    $fixture=Join-Path $PSScriptRoot 'tests/NativeOrderStreamTests.cpp'
    $shared=Join-Path $repo 'src/shared'
    $exe=Join-Path $work 'orders.exe';$runner=Join-Path $work 'build.cmd'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /I`"$work`" /Fe:`"$exe`" /Fo:`"$work/orders.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Native order stream fixture did not compile.'}
        & $exe
        if($LASTEXITCODE) {throw "Native order stream fixture failed ($flags)."}
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-native-orders-*') {throw 'Unexpected native order fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
