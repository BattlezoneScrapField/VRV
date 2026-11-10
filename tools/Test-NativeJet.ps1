<# Executes the actual MPI player-jet callback with native weapon/fuel fixtures. #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-native-jet-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $source=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/UnitOrders.cpp'))
    $callback=[regex]::Match($source,'(?s)void UnitOrders::NativePlayerJets\(.*?\n\}').Value
    if(-not $callback) {throw 'Production native MPI jet callback missing.'}
    if($callback -match 'SetVelocity|SetPosition|SetVectorPosition|SetControls|JetKeyState|ImServer|CountPlayers') {throw 'MPI jet must rely on native predicted weapon input and physics on every peer.'}
    $dispatch=[regex]::Match($source,'(?s)void UnitOrders::PlayerJets\(.*?\n\}').Value
    if(-not $dispatch.Contains('if(network) { NativePlayerJets(TPS); return; }')) {throw 'MPI must return before scripted local thrust.'}
    $name=[regex]::Match($source,'(?s)static bool NativeJetName\(.*?\n\}').Value
    $nodes=[regex]::Match($source,'(?s)static void NativeJetNodes\(.*?\n\}').Value
    if(-not $nodes) {throw 'Production native MPI jet node probe missing.'}
    $stub="namespace vrv { namespace physics { bool CraftSlotNodes(int,void* (&)[5]); } }"
    [IO.File]::WriteAllText((Join-Path $work 'native_jet.inc'),$stub+"`n"+$name.Replace("static bool NativeJetName","[[maybe_unused]] static bool NativeJetName")+"`n"+$nodes.Replace("static void NativeJetNodes","[[maybe_unused]] static void NativeJetNodes")+"`n"+$callback,[Text.UTF8Encoding]::new($false))
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $fixture=Join-Path $PSScriptRoot 'tests/NativeJetTests.cpp';$shared=Join-Path $repo 'src/shared'
    $exe=Join-Path $work 'jet.exe';$runner=Join-Path $work 'build.cmd'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /MT /I`"$shared`" /I`"$work`" /Fe:`"$exe`" /Fo:`"$work\jet.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) {throw 'Native MPI jet fixture did not compile.'}
    & $exe
    if($LASTEXITCODE) {throw 'Native MPI jet fixture failed.'}
    $abilities=''
    foreach($signature in @('static bool JetCraft(', 'static const Shield::Rules &ShieldRules(', 'Shield::State &UnitOrders::ShieldOf(', 'Shield::State &UnitOrders::VisualShieldOf(', 'float UnitOrders::ShieldDamage(')) {
        $body=[regex]::Match($source,'(?s)'+[regex]::Escape($signature)+'.*?\n\}').Value
        if(-not $body) {throw "Production pilot ability method missing: $signature"}
        $abilities+=$body+"`n"
    }
    [IO.File]::WriteAllText((Join-Path $work 'pilot_abilities.inc'),$abilities,[Text.UTF8Encoding]::new($false))
    $fixture=Join-Path $PSScriptRoot 'tests/PilotAbilitiesTests.cpp'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /I`"$work`" /Fe:`"$exe`" /Fo:`"$work\pilot.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Pilot ability fixture did not compile.'}
        & $exe
        if($LASTEXITCODE) {throw 'Pilot ability checks failed.'}
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-native-jet-*') {throw 'Unexpected native jet fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
