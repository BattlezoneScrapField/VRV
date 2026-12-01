<# VRV Tactical Avionics M2 (T-812): APD states, track alert, bearing, banner, tone and HUD files, ATR contacts, IFF relations and the local TAD designation. #>
[CmdletBinding()]
param([string]$CoreSource)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-avionics-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    if($CoreSource) {Copy-Item -LiteralPath $CoreSource -Destination (Join-Path $work 'Avionics.h')}
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $fixture=Join-Path $PSScriptRoot 'tests/AvionicsTests.cpp'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        $exe=Join-Path $work 'avionics.exe';$runner=Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$work`" /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/avionics.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Avionics fixture did not compile.'}
        & $exe
        if($LASTEXITCODE) {throw 'Avionics fixture failed.'}
    }
    # The host stays wired into the UI tick, the mission lifecycle and the build.
    $orders=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/UnitOrders.cpp'))
    foreach($call in 'vrv::avionics::Begin();','vrv::avionics::Update([this](int target) { return TargetShieldFraction(target); });','vrv::avionics::Release();') {
        if(-not $orders.Contains($call)) {throw "UnitOrders.cpp lacks $call"}
    }
    $build=[IO.File]::ReadAllText((Join-Path $repo 'build.cmd'))
    if(([regex]::Matches($build,'shared\\AvionicsHost\.cpp')).Count -ne 2) {throw 'build.cmd must compile AvionicsHost.cpp into Strategy02 and Instant.'}
    $boot=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/WorkshopBootstrap.cpp'))
    if(-not $boot.Contains('DropAvionics();')) {throw 'WorkshopBootstrap.cpp must drop the avionics stream at mission release.'}
    # M2: the host classifies from team relations, scans once per sample, and
    # reads the TAD keys without consuming them. M3: the same sample feeds the
    # missile picture; CMS spends a charge then verifies the engine's answer;
    # the failure test is local and bounded.
    $hostText=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/AvionicsHost.cpp'))
    foreach($needle in 'GetTeamRelationship(ship,h)','ReadContacts(ship,team,s.settings.mws!=0,s.settings.rwr!=0)','s.contacts.Observe(now,scan.seen)',
        'GetLookFront(bt.handle)','DrawAimHeading2D(','TadArrowName(',
        'local selection only, no emission','GetAsyncKeyState(key)','GetForegroundWindow()',
        's.missiles.Observe(now,scan.missiles)','SetTarget(static_cast<Handle>(t.handle),0)',
        'GetTarget(static_cast<Handle>(t.handle))!=ship','TryCountermeasure(','IsNetworkOn()',
        'CMS_EFFECT_CONFIRMED','CMS_EFFECT_FAILED','SUBSYSTEM_FAILED','kFAIL_RESTART',
        'Play(s.tone,false)','Play(s.missileTone,true)') {
        if(-not $hostText.Contains($needle)) {throw "AvionicsHost.cpp lacks $needle"}
    }
    # Resolve names only for visible contact rows. The native T target also
    # gets a bracket when the avionics suite is disabled.
    foreach($needle in 'ContactUnitName(contact->handle)','GetODFStringInherited(odf,"GameObjectClass","unitName",name,sizeof(name))',
        'names.emplace(odf,','IFace_SetString(kTAD_VAR[row]','FitContactLabel(*contact,name',
        'const Handle engineTarget=GetUserTarget();','if(!s.radarActive) return;') {
        if(-not $hostText.Contains($needle)) {throw "AvionicsHost.cpp lacks $needle"}
    }
    $avionics=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/Avionics.h'))
    foreach($needle in 'FitContactLabel(','at->unitName=c.unitName','TadBgName(const std::string& tadRoot,int row)') {
        if(-not $avionics.Contains($needle)) {throw "Avionics.h lacks $needle"}
    }
    Write-Host 'PASS: avionics host wiring (UnitOrders, build, mission release)'
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-avionics-*') {throw 'Unexpected avionics fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
