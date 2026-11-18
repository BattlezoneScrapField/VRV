<# Executes production PreloadAssets against complete projected asset inventories. #>
[CmdletBinding()]
param([string]$SourceRoot, [string]$BootstrapSource)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-preload-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $source=[IO.File]::ReadAllText($(if($BootstrapSource) {(Resolve-Path -LiteralPath $BootstrapSource).Path} else {Join-Path $repo 'src/shared/WorkshopBootstrap.cpp'}))
    $implementation=[regex]::Match($source,'(?s)void PreloadAssets\(\).*?\n\}').Value
    if(-not $implementation) {throw 'Production PreloadAssets missing.'}
    $localObjects=[regex]::Match($source,'(?s)void PreloadLocalObjects\(\).*?\n\}').Value
    if($localObjects) {$implementation=$localObjects+"`n"+$implementation}
    [IO.File]::WriteAllText((Join-Path $work 'preload.inc'),$implementation,[Text.UTF8Encoding]::new($false))
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $fixture=Join-Path $PSScriptRoot 'tests/WorkshopPreloadTests.cpp';$shared=Join-Path $repo 'src/shared'
    $exe=Join-Path $work 'preload.exe';$runner=Join-Path $work 'build.cmd'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /MT /I`"$shared`" /I`"$work`" /Fe:`"$exe`" /Fo:`"$work\preload.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) {throw 'Production preload fixture did not compile.'}
    & $exe
    if($LASTEXITCODE) {throw 'Production preload fixture failed.'}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-preload-*') {throw 'Unsafe preload fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
