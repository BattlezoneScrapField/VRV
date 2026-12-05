[CmdletBinding()]
param([string]$OrdersSource,[string]$HeaderSource,
    [ValidateSet('Both','Debug','Release')][string]$Mode='Both')
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
if(-not $OrdersSource){$OrdersSource=Join-Path $repo 'src/shared/UnitOrders.cpp'}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-satellite-orders-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work|Out-Null
try {
    function Extract([string]$source,[string]$signature) {
        $lexical=[regex]::Replace($source,'(?s)/\*.*?\*/|//[^\r\n]*|"(?:\\.|[^"\\])*"|''(?:\\.|[^''\\])*''',
            [Text.RegularExpressions.MatchEvaluator]{param($m) ' '*$m.Length})
        $start=$source.IndexOf($signature);if($start-lt0){throw "Missing production body: $signature"}
        $open=$lexical.IndexOf('{',$start);$depth=1;$end=$open+1
        while($end-lt$source.Length-and$depth-gt0){if($lexical[$end]-eq'{'){$depth++};if($lexical[$end]-eq'}'){$depth--};$end++}
        if($depth){throw "Unclosed production body: $signature"}
        $source.Substring($start,$end-$start)
    }
    $source=[IO.File]::ReadAllText($OrdersSource)
    $apply=Extract $source 'void UnitOrders::ApplyWaypointNetPacket('
    $process=Extract $source 'void UnitOrders::ProcessSatelliteWaypoints('
    $simulation=Extract $process 'if(!IsNetworkOn() || GetCurWorld() == 0)'
    if($source.Contains('void UnitOrders::ApplyFormationOrder(')){
        $apply+="`n"+(Extract $source 'void UnitOrders::ApplyFormationOrder(')
        $apply="#define VRV_TEST_FORMATION_ORDERS`n"+$apply
    }
    $body=$apply+"`nvoid UnitOrders::Run(int TPS){`nconst int localTeam=GetLocalPlayerTeamNumber();`n"+$simulation+"`n}`n"
    if($source.Contains('void UnitOrders::PublishOrderVisuals(')){
        $body="#define VRV_TEST_POOL_VISUALS`n"+$body+"`n"+(Extract $source 'void UnitOrders::PublishOrderVisuals(')
    }
    if($apply.Contains('marker::NoteGroundOrder')){$body="#define VRV_TEST_GROUND_ORDER_PACKET`n"+$body}
    [IO.File]::WriteAllText((Join-Path $work 'satellite_orders_impl.inc'),$body,[Text.UTF8Encoding]::new($false))
    if($HeaderSource){
        Copy-Item -LiteralPath $HeaderSource -Destination (Join-Path $work 'SatelliteRts.h')
        Copy-Item -LiteralPath (Join-Path $repo 'src/shared/OrderFormation.h') -Destination $work
    }
    $vcvars=$env:VCVARS
    if(-not $vcvars){
        $vswhere=Join-Path ([Environment]::GetFolderPath('ProgramFilesX86')) 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $failed=$false
    foreach($build in @(@{Name='Debug';Flags='/Od /MTd /D _DEBUG'},@{Name='Release';Flags='/O2 /Oy- /MT /D NDEBUG'})){
        if($Mode-ne'Both'-and$Mode-ne$build.Name){continue}
        Write-Output ($build.Name+': production Satellite order simulation')
        $exe=Join-Path $work 'orders.exe';$runner=Join-Path $work 'build.cmd'
        $lines=@('@echo off',('call "{0}" >nul || exit /b 1'-f$vcvars),
            ('cl /nologo /EHsc /W4 /WX /std:c++17 {0} /I"{1}" /I"{2}/src/shared" /Fe:"{3}" /Fo:"{1}/orders.obj" "{4}/tests/SatelliteOrdersTests.cpp"'-f$build.Flags,$work,$repo,$exe,$PSScriptRoot))
        [IO.File]::WriteAllText($runner,($lines-join"`r`n")+"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw 'Satellite order fixture did not compile.'}
        & $exe
        if($LASTEXITCODE){$failed=$true}
    }
    if($failed){throw 'Production Satellite order behavior failed.'}
} finally {
    if((Split-Path $work -Parent)-ine$tempRoot-or(Split-Path $work -Leaf)-notlike'VRV-satellite-orders-*'){throw 'Unexpected order fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
