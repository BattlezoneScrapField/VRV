<# Execute local Betty persistence and production log rotation across twelve fresh processes. #>
[CmdletBinding()]
param([string]$SourceRoot,[string]$LogSource)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-local-settings-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $logPath=if($LogSource) {(Resolve-Path -LiteralPath $LogSource).Path} else {Join-Path $repo 'src/shared/VrvLog.cpp'}
    Copy-Item -LiteralPath $logPath -Destination (Join-Path $work 'logger_impl.inc')
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'),"#pragma once`n#include <stddef.h>`nbool GetOutputPath(size_t&,wchar_t*);`n",[Text.Encoding]::ASCII)
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $exe=Join-Path $work 'messages.exe'; $runner=Join-Path $work 'build.cmd'
    $shared=Join-Path $repo 'src/shared'; $fixture=Join-Path $PSScriptRoot 'tests/LocalSettingsTests.cpp'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /MT /I`"$shared`" /I`"$work`" /Fe:`"$exe`" /Fo:`"$work\messages.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) {throw 'Local settings fixture did not compile.'}
    $profile=Join-Path $work 'Profile';New-Item -ItemType Directory -Path $profile | Out-Null
    [IO.File]::WriteAllText((Join-Path $profile 'VRV-not-our-archive.log'),'keep',[Text.Encoding]::ASCII)
    foreach($session in 0..11) {
        & $exe $profile $session
        if($LASTEXITCODE) {throw 'Local settings session failed.'}
    }
    # SRC-842: one verbose session proves the four-megabyte rollover.
    & $exe $profile 12
    if($LASTEXITCODE) {throw 'Local settings log rollover session failed.'}
    if($LASTEXITCODE) {throw 'Local settings fixture failed.'}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-local-settings-*') {throw 'Unexpected local settings fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
