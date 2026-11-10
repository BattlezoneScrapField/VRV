<# Exercise the concurrent extractors projection (src/shared/ParallelScrap.h):
   RunParallel = true in every scrap-making ODF section, nothing else touched,
   in the debug and the release flags the shipped DLLs are built with. #>
[CmdletBinding()]
param([string]$SourceFile)
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-parallelscrap-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    if ($SourceFile) {
        Copy-Item -LiteralPath $SourceFile -Destination (Join-Path $work 'ParallelScrap.h')
    } else {
        Copy-Item -LiteralPath (Join-Path $repo 'src/shared/ParallelScrap.h') -Destination (Join-Path $work 'ParallelScrap.h')
        Copy-Item -LiteralPath (Join-Path $repo 'src/shared/RuntimeData.h') -Destination (Join-Path $work 'RuntimeData.h')
        Copy-Item -LiteralPath (Join-Path $repo 'src/shared/HudTuner.h') -Destination (Join-Path $work 'HudTuner.h')
    }
    $vcvars = $env:VCVARS
    if (-not $vcvars) {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $fixture = Join-Path $PSScriptRoot 'tests/ParallelScrapTests.cpp'
    foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
        $exe = Join-Path $work 'parallelscrap.exe'; $runner = Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$work`" /Fe:`"$exe`" /Fo:`"$work/parallelscrap.obj`" `"$fixture`"`r`n", [Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if ($LASTEXITCODE) { throw 'ParallelScrap fixture did not compile.' }
        & $exe
        if ($LASTEXITCODE) { throw 'ParallelScrap fixture failed.' }
    }
} finally {
    if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-parallelscrap-*') {
        throw 'Unexpected fixture cleanup path.'
    }
    Remove-Item -LiteralPath $work -Recurse -Force
}
