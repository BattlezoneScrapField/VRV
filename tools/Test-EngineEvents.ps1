<# Execute public-engine event adapters and x86 register preservation. #>
[CmdletBinding()]
param([string]$SourceRoot,[string]$ApiSource)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-engine-events-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $apiPath=if($ApiSource) {(Resolve-Path -LiteralPath $ApiSource).Path} else {Join-Path $repo 'src/shared/EngineApi.cpp'}
    $source=[IO.File]::ReadAllText($apiPath)
    $implementation=foreach($name in @('DamageEvent','UnpilotedDeathEvent','TurnBullet','BulletEvent','PickupEvent','ChatTeamAt','ChatSenderTeam','ChatSendEvent','ChatReceiveEvent','BuildingCanSelect','LockVtableSlot','PatchRecyclerCanSelect','RestoreRecyclerCanSelect','NavBeacon','ReticleEvent','ReticleDrawEvent','Vrv185GetEntityOdf','Vrv185IFaceSetPosition','Vrv185SetReticleDrawCallback','Vrv185GetReticleScreenPosition')) {
        $match=[regex]::Match($source,'(?s)(?:void __cdecl|void|int|bool __fastcall|bool) '+$name+'\([^\r\n]*?\)\s*(?:\{[^\r\n]*\}|\{.*?\n\})')
        if(-not $match.Success) {throw "Production event observer missing: $name"}
        $match.Value
    }
    [IO.File]::WriteAllText((Join-Path $work 'events_impl.inc'),($implementation -join "`n"),[Text.UTF8Encoding]::new($false))
    $base=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/DllBase.cpp'))
    $bail=[regex]::Match($base,'(?s)EjectKillRetCodes DLLAPI PlayerEjected\(.*?\n\}').Value
    if(-not $bail){throw 'Missing production bailout callback'}
    [IO.File]::WriteAllText((Join-Path $work 'bail_impl.inc'),$bail,[Text.UTF8Encoding]::new($false))
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared=Join-Path $repo 'src/shared';$fixture=Join-Path $PSScriptRoot 'tests/EngineEventsTests.cpp'
    $runner=Join-Path $work 'build.cmd';$exe=Join-Path $work 'events.exe'
    foreach($optimization in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /D VRV_TEST_HOOKS $optimization /I`"$shared`" /I`"$work`" /Fe:`"$exe`" /Fo:`"$work\events.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Public-engine event fixture did not compile.'}
        & $exe
        if($LASTEXITCODE) {throw "Public-engine event fixture failed ($LASTEXITCODE): $optimization"}
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-engine-events-*') {throw 'Unexpected event fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
