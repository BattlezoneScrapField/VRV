<# Audit III: Offline Release Benchmark Campaign (/O2 /Oy- /MT /D NDEBUG). #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-perf-bench-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    Copy-Item -LiteralPath (Join-Path $repo 'src/shared/VrvLog.cpp') -Destination (Join-Path $work 'logger_impl.inc')
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'), "#pragma once`n#include <stddef.h>`nbool GetOutputPath(size_t&,wchar_t*);`n", [Text.Encoding]::ASCII)
    $vcvars = $env:VCVARS
    if (-not $vcvars) {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared = Join-Path $repo 'src/shared'
    $fixture = Join-Path $PSScriptRoot 'tests/PerformanceBenchmarks.cpp'
    $exe = Join-Path $work 'bench.exe'
    $runner = Join-Path $work 'build.cmd'
    [IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W3 /O2 /Oy- /MT /D NDEBUG /D _CRT_SECURE_NO_WARNINGS /std:c++17 /I`"$shared`" /I`"$work`" /Fe:`"$exe`" /Fo:`"$work/bench.obj`" `"$fixture`"`r`n", [Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner | Out-Host
    if ($LASTEXITCODE) { throw 'PerformanceBenchmarks did not compile.' }
    & $exe 2>&1 | Out-Host
    if ($LASTEXITCODE) { throw 'PerformanceBenchmarks failed.' }
} finally {
    if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-perf-bench-*') { throw 'Unexpected cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
