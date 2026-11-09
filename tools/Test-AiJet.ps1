[CmdletBinding()]
param([string]$JetSource, [string]$HostSource)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-aijet-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared=Join-Path $repo 'src/shared';$fixture=Join-Path $PSScriptRoot 'tests/AiJetTests.cpp'
    # Keep quoted transitive includes in the same tree as an overridden header.
    # Otherwise JetPhysics.h finds a second AiJet.h beside itself.
    if($JetSource -or $HostSource) {Get-ChildItem -LiteralPath $shared -Filter '*.h' -File | Copy-Item -Destination $work}
    if($JetSource) {Copy-Item -LiteralPath $JetSource -Destination (Join-Path $work 'AiJet.h')}
    if($HostSource) {Copy-Item -LiteralPath $HostSource -Destination (Join-Path $work 'AiJetHost.h')}
    $exe=Join-Path $work 'aijet.exe';$runner=Join-Path $work 'build.cmd'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /fp:precise $flags /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/aijet.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'AI Jet fixture failed to compile.'}
        & $exe
        if($LASTEXITCODE) {throw 'AI Jet fixture failed.'}
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-aijet-*') {throw 'Unexpected AI Jet fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
