<# Writes the first-launch main-menu settings from the same C++ tables as Ctrl+.
   Run after changing GamePrefs.h. The mission writes the player's copy later. #>
[CmdletBinding()]
param([string]$OutDir)
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
if (-not $OutDir) { $OutDir = Join-Path $repo 'mod/Data/Config/Shell' }
$vcvars = $env:VCVARS
if (-not $vcvars) {
    $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
    $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
    $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
}
if (-not (Test-Path -LiteralPath $vcvars)) { throw 'MSVC Build Tools are required.' }
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-gameprefs-cfg-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work -Force | Out-Null
try {
    $source = Join-Path $work 'menu.cpp'
    $exe = Join-Path $work 'menu.exe'
    $runner = Join-Path $work 'build.cmd'
    $shared = Join-Path $repo 'src/shared'
    [IO.File]::WriteAllText($source, @'
#include <fstream>
#include "GamePrefs.h"
int main(int argc, char **argv)
{
    using namespace vrv::gameprefs;
    if(argc != 2) return 1;
    float game[kLINE_COUNT];
    for(int i = 0; i < kLINE_COUNT; ++i) game[i] = kLINES[i].game;
    const std::string text = MenuCfg(game, game, 0);
    std::ofstream out(argv[1], std::ios::binary | std::ios::trunc);
    out.write(text.data(), static_cast<std::streamsize>(text.size()));
    out.close();
    return out ? 0 : 1;
}
'@, [Text.Encoding]::ASCII)
    [IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /O2 /MT /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/menu.obj`" `"$source`"`r`n", [Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner | Out-Host
    if ($LASTEXITCODE) { throw 'Settings menu generator did not compile.' }
    $generated = Join-Path $work 'vrv_shell_prefs.cfg'
    & $exe $generated
    if ($LASTEXITCODE) { throw 'Settings menu generator failed.' }
    New-Item -ItemType Directory -Path $OutDir -Force | Out-Null
    Copy-Item -LiteralPath $generated -Destination (Join-Path $OutDir 'vrv_shell_prefs.cfg')
} finally {
    if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-gameprefs-cfg-*') { throw 'Unexpected generator cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
