<#
.SYNOPSIS
Executes the production WorldRules Load/Save against legacy typed records.
Optionally reads an unchanged real save at its recorded handle-block offset.
#>
[CmdletBinding()]
param([string]$SourceRoot, [string]$SavePath, [int]$HandleRecordOffset)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) { (Resolve-Path -LiteralPath $SourceRoot).Path } else { Split-Path $PSScriptRoot -Parent }
$vcvars=$env:VCVARS
if(-not $vcvars) {
    $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
    if($vs) { $vcvars=Join-Path $vs 'VC\Auxiliary\Build\vcvars32.bat' }
}
if(-not $vcvars -or -not(Test-Path -LiteralPath $vcvars)) { throw 'MSVC Build Tools are required.' }
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-save-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $code=[IO.File]::ReadAllText((Join-Path $repo 'src\shared\WorldRules.cpp'))
    $implementation=''
    foreach($name in @('Save','Load','PostLoad')) {
        $method=[regex]::Match($code,'(?s)bool WorldRules::'+$name+'\(.*?\n\}').Value
        if(-not $method) { throw "WorldRules::$name was not found." }
        $implementation+=$method+"`n"
    }
    [IO.File]::WriteAllText((Join-Path $work 'world_save_impl.inc'),$implementation,[Text.UTF8Encoding]::new($false))
    $shim=@'
#pragma once
typedef int Handle;
bool Read(bool *,int); bool Read(float *,int); bool Read(int *,int);
bool Write(bool *,int); bool Write(float *,int); bool Write(int *,int);
void ConvertHandles(Handle *,int);
'@
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'),$shim,[Text.Encoding]::ASCII)
    $shared=Join-Path $repo 'src\shared'
    $fixture=Join-Path $PSScriptRoot 'tests\WorldSaveTests.cpp'
    $exe=Join-Path $work 'world.exe'; $obj=Join-Path $work 'world.obj'
    $runner=Join-Path $work 'build.cmd'
    $commands="@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /std:c++17 /MT /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$obj`" `"$fixture`"`r`n"
    [IO.File]::WriteAllText($runner,$commands,[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) { throw 'Save compatibility fixture did not compile.' }
    if($SavePath) {
        & $exe (Resolve-Path -LiteralPath $SavePath).Path $HandleRecordOffset
    } else { & $exe }
    if($LASTEXITCODE) { throw 'Legacy save compatibility fixture failed.' }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-save-*') { throw 'Unexpected fixture cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
