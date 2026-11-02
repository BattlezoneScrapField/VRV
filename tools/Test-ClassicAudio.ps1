<# Execute native spatial-channel restoration policy under debug and release. #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference = 'Stop'
$repo = if ($SourceRoot) { (Resolve-Path -LiteralPath $SourceRoot).Path } else { Split-Path $PSScriptRoot -Parent }
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-classic-audio-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars = $env:VCVARS
    if (-not $vcvars) {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared = Join-Path $repo 'src/shared'
    $fixture = Join-Path $PSScriptRoot 'tests/ClassicAudioTests.cpp'
    foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
        $exe = Join-Path $work 'audio.exe'
        $runner = Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/audio.obj`" `"$fixture`"`r`n", [Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner | Out-Host
        if ($LASTEXITCODE) { throw 'Classic audio fixture did not compile.' }
        & $exe | Out-Host
        if ($LASTEXITCODE) { throw 'Classic audio fixture failed.' }
    }
} finally {
    if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-classic-audio-*') { throw 'Unexpected classic audio fixture path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
