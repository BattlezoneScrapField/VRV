<# Execute the guarded native crash branch with real x86 register/FP state. #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-engine-wreck-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $exe=Join-Path $work 'wreck.exe';$runner=Join-Path $work 'build.cmd'
    $fixture=Join-Path $PSScriptRoot 'tests/EngineWreckTests.cpp';$shared=Join-Path $repo 'src/shared'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /MT /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\wreck.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) {throw 'Native wreck ABI fixture did not compile.'}
    & $exe
    if($LASTEXITCODE) {throw 'Native wreck ABI fixture failed.'}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-engine-wreck-*') {throw 'Unsafe wreck ABI fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
