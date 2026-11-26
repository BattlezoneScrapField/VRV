<# Builds and runs the target HUD checks (TargetHud.h): the target's bars along its camera view. #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-target-hud-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $shared=Join-Path $repo 'src/shared'
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $fixture=Join-Path $PSScriptRoot 'tests/TargetHudTests.cpp'
    $exe=Join-Path $work 'target.exe';$runner=Join-Path $work 'build.cmd'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /MT /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\target.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) {throw 'Target HUD fixture did not compile.'}
    & $exe
    if($LASTEXITCODE) {throw 'Target HUD checks failed.'}
    $fixture=Join-Path $PSScriptRoot 'tests/EngineHudTests.cpp'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /MT /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/engine-hud.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) {throw 'Native HUD scale fixture did not compile.'}
    & $exe
    if($LASTEXITCODE) {throw 'Native HUD scale fixture failed.'}
    # T-1013: BZCC executes bzgame_weapon.cfg before BuildMission, so
    # GrowWeaponPanel must be projected pre-mission (MapPreparation +
    # GamePrefsHost) as well as idempotently in WorkshopBootstrap.
    $strip = { param($rel) ([IO.File]::ReadAllLines((Join-Path $repo $rel)) | ForEach-Object { ($_ -split '//', 2)[0] }) -join "`n" }
    foreach ($rel in @('src/shared/MapPreparation.cpp', 'src/shared/GamePrefsHost.cpp', 'src/shared/WorkshopBootstrap.cpp')) {
        $src = & $strip $rel
        if ($src -notmatch 'GrowWeaponPanel\(' -or $src -notmatch 'bzgame_weapon\.cfg') {
            throw "T-1013: $rel must project GrowWeaponPanel for bzgame_weapon.cfg."
        }
    }
    Write-Host 'PASS: pre-mission bzgame_weapon.cfg GrowWeaponPanel wiring (MapPreparation, GamePrefsHost, WorkshopBootstrap).'
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-target-hud-*') {throw 'Unexpected target HUD fixture path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
