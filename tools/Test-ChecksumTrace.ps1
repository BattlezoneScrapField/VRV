<# Execute the production checksum observer at the reviewed x86 stack boundaries. #>
[CmdletBinding()]
param()
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-checksum-trace-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'),"#pragma once`n bool DoesFileExist(const char*);`n",[Text.Encoding]::ASCII)
    $exe=Join-Path $work 'checksum.exe';$runner=Join-Path $work 'build.cmd'
    $shared=Join-Path $repo 'src/shared';$fixture=Join-Path $PSScriptRoot 'tests/ChecksumTraceTests.cpp'
    foreach($optimization in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $optimization /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\checksum.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) {throw 'Checksum observer fixture did not compile.'}
        & $exe
        if($LASTEXITCODE) {throw "Checksum observer fixture failed ($optimization)."}
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-checksum-trace-*') {throw 'Unexpected checksum observer cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
