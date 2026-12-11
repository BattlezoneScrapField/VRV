<# Executes the Audit XI FrameWindow distribution: nearest-rank percentiles, inclusive foreground stalls, lifecycle classes and coherent concurrent snapshots. #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-frame-window-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        if(Test-Path -LiteralPath $vswhere) {
            $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
            $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
        }
    }
    if(-not $vcvars -or -not (Test-Path -LiteralPath $vcvars)) {throw 'vcvars32 not found; set $env:VCVARS.'}
    $shared=Join-Path $repo 'src/shared'
    $fixture=Join-Path $PSScriptRoot 'tests/FrameWindowTests.cpp'
    foreach($config in @('Debug','Release')) {
        $exe=Join-Path $work "FrameWindowTests-$config.exe"
        $runner=Join-Path $work "build-$config.cmd"
        $flags=if($config -eq 'Debug') {'/Od /MTd /D _DEBUG'} else {'/O2 /Oy- /MT /D NDEBUG'}
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\FrameWindowTests-$config.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw "FrameWindowTests ($config) did not compile."}
        & $exe
        if($LASTEXITCODE) {throw "FrameWindowTests ($config) failed."}
        Write-Host "PASS: FrameWindowTests ($config)."
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-frame-window-*') {throw 'Unexpected frame window fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
