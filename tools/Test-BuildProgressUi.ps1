<# Execute command-row fill rendering against captured public185 bodies. #>
[CmdletBinding()]
param([string]$SourceRoot,[switch]$StockControl)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-build-progress-ui-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $exe=Join-Path $work 'progress.exe';$runner=Join-Path $work 'build.cmd'
    $shared=Join-Path $repo 'src/shared';$fixture=Join-Path $PSScriptRoot 'tests/BuildProgressUiTests.cpp'
    foreach($optimization in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        Write-Output "Native command-row progress: $optimization"
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $optimization /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\progress.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Build progress UI fixture did not compile.'}
        if($StockControl) {& $exe --stock-control} else {& $exe}
        if($LASTEXITCODE) {throw "Build progress UI fixture failed ($optimization)."}
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-build-progress-ui-*') {throw 'Unexpected progress UI cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
