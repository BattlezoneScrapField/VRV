<# Execute the production x86 text filter against a relocated synthetic PE. #>
[CmdletBinding()]
param([string]$SourceRoot, [string]$WorldSource)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-engine-messages-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $exe=Join-Path $work 'messages.exe'; $runner=Join-Path $work 'build.cmd'
    $shared=Join-Path $repo 'src/shared'; $fixture=Join-Path $PSScriptRoot 'tests/EngineMessagesTests.cpp'
    $worldPath=if($WorldSource) {(Resolve-Path -LiteralPath $WorldSource).Path} else {Join-Path $shared 'WorldRules.cpp'}
    $world=[IO.File]::ReadAllText($worldPath)
    $comms=[regex]::Match($world,'(?s)void WorldRules::UpdateComms\(.*?\n\}').Value
    if(-not $comms) {throw 'Production satellite audio method missing.'}
    [IO.File]::WriteAllText((Join-Path $work 'world_betty_impl.inc'),$comms,[Text.UTF8Encoding]::new($false))
    foreach($optimization in @('/Od','/O2 /Oy- /D NDEBUG')) {
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /MT $optimization /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\messages.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Engine text filter fixture did not compile.'}
        & $exe
        if($LASTEXITCODE) {throw "Engine text filter fixture failed ($optimization)."}
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-engine-messages-*') {throw 'Unexpected engine filter fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
