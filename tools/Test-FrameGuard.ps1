<# Executes the slow-frame guard that holds optional presentation rebuilds while the game's frames are late. #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-frame-guard-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared=Join-Path $repo 'src/shared'
    $runner=Join-Path $work 'build.cmd'
    $fixture=Join-Path $PSScriptRoot 'tests/FrameGuardTests.cpp'
    $exe=Join-Path $work 'FrameGuardTests.exe'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /MT /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\FrameGuardTests.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) {throw 'FrameGuardTests did not compile.'}
    & $exe
    if($LASTEXITCODE) {throw 'FrameGuardTests failed.'}
    Write-Host 'PASS: the guard arms on a late frame, holds through a partially recovered one and releases the presentation rebuilds under 80 ms.'
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-frame-guard-*') {throw 'Unexpected frame guard fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
