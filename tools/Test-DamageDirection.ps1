<# Exercise local-space bearing, edge lifetimes and native HUD asset generation. #>
[CmdletBinding()]
param([string]$CoreSource,[string]$HostSource,[string]$ArtifactDir)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-damage-direction-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    if($CoreSource) {Copy-Item -LiteralPath $CoreSource -Destination (Join-Path $work 'DamageDirection.h')}
    if(-not $HostSource) {$HostSource=Join-Path $repo 'src/shared/DamageDirectionHost.cpp'}
    $hostText=[IO.File]::ReadAllText($HostSource)
    $hostText=[regex]::Replace($hostText,'(?m)^#include[^\r\n]*','')
    [IO.File]::WriteAllText((Join-Path $work 'damage_host_impl.inc'),$hostText,[Text.UTF8Encoding]::new($false))
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    foreach($fixtureName in @('DamageDirectionTests.cpp','DamageDirectionHostTests.cpp')) {
    $fixture=Join-Path $PSScriptRoot "tests/$fixtureName"
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        $exe=Join-Path $work 'damage.exe';$runner=Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$work`" /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/damage.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Incoming damage fixture did not compile.'}
        if($ArtifactDir -and $fixtureName -eq 'DamageDirectionTests.cpp') {& $exe ([IO.Path]::GetFullPath($ArtifactDir))} else {& $exe}
        if($LASTEXITCODE) {throw 'Incoming damage fixture failed.'}
    }
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-damage-direction-*') {throw 'Unexpected incoming damage fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
