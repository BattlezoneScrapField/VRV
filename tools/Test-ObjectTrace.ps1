<# Execute the production reference observer at its native x86 boundary. #>
[CmdletBinding()]
param()
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-object-trace-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shim=@'
#pragma once
using Handle=int;
enum {Get_CFG,Get_GOClass};
int GetCurWorld();
bool DoesFileExist(const char*);
bool IsAround(Handle);
void GetObjInfo(Handle,int,char*);
'@
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'),$shim,[Text.Encoding]::ASCII)
    $exe=Join-Path $work 'objects.exe';$runner=Join-Path $work 'build.cmd'
    $shared=Join-Path $repo 'src/shared';$fixture=Join-Path $PSScriptRoot 'tests/ObjectTraceTests.cpp'
    foreach($optimization in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $optimization /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\objects.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Object observer fixture did not compile.'}
        & $exe
        if($LASTEXITCODE) {throw "Object observer fixture failed ($optimization)."}
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-object-trace-*') {throw 'Unexpected object observer cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
