<# Exercise DoubleStats rules, team-wide coverage, damaged object ratio preservation, and savegame post-load handling. #>
[CmdletBinding()]
param([string]$SourceFile)
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-doublestats-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    if ($SourceFile) {
        Copy-Item -LiteralPath $SourceFile -Destination (Join-Path $work 'DoubleStats.h')
    } else {
        Copy-Item -LiteralPath (Join-Path $repo 'src/shared/DoubleStats.h') -Destination (Join-Path $work 'DoubleStats.h')
    }
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'), "#pragma once`r`n", [Text.Encoding]::ASCII)
    $vcvars = $env:VCVARS
    if (-not $vcvars) {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $fixture = Join-Path $PSScriptRoot 'tests/DoubleStatsTests.cpp'
    foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
        $exe = Join-Path $work 'doublestats.exe'; $runner = Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$work`" /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/doublestats.obj`" `"$fixture`"`r`n", [Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if ($LASTEXITCODE) { throw 'DoubleStats fixture did not compile.' }
        & $exe
        if ($LASTEXITCODE) { throw 'DoubleStats fixture failed.' }
    }
} finally {
    if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-doublestats-*') {
        throw 'Unexpected fixture cleanup path.'
    }
    Remove-Item -LiteralPath $work -Recurse -Force
}
