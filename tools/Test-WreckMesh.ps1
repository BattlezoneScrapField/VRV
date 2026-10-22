<# Builds and runs the wreck piece mesh checks (WreckMesh.h); with BZCC_DIR set, the game's ivscout00.msh too. #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-wreck-mesh-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $shared=Join-Path $repo 'src/shared'
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $fixture=Join-Path $PSScriptRoot 'tests/WreckMeshTests.cpp'
    $exe=Join-Path $work 'mesh.exe';$runner=Join-Path $work 'build.cmd'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /std:c++17 /MT /fp:precise /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\mesh.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) {throw 'Wreck mesh fixture did not compile.'}
    & $exe
    if($LASTEXITCODE) {throw 'Wreck mesh checks failed.'}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-wreck-mesh-*') {throw 'Unexpected wreck mesh fixture path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
