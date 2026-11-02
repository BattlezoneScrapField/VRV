<# Wave B (T-537, SRC-470:R002): Com Bunker on Key 4 verification suite.
   Tests Com Bunker / Satellite View enter/exit toggle logic, command panel
   slot-4 ownership preservation, RTS group priority matrix, and header hygiene. #>
[CmdletBinding()]
param([string]$HeaderSource)
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
function Assert([bool]$Ok, [string]$Text) { if (-not $Ok) { throw "FAIL: $Text" }; $script:checks++ }
$checks = 0

$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-combunker-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $subject=if($HeaderSource){(Resolve-Path -LiteralPath $HeaderSource).Path}else{Join-Path $repo 'src/shared/ComBunkerToggle.h'}
    Copy-Item -LiteralPath $subject -Destination (Join-Path $work 'ComBunkerToggle.h')
    $vcvars = $env:VCVARS
    if (-not $vcvars) {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared = Join-Path $repo 'src/shared'
    $fixture = Join-Path $PSScriptRoot 'tests/ComBunkerTests.cpp'
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'), @'
#pragma once
#include <stddef.h>
typedef int Handle;
enum { Get_CFG = 0, Get_GOClass = 1 };
bool GetAllGameObjectHandles(size_t &count, Handle *out);
bool IsAround(Handle h);
bool IsAlive2(Handle h);
bool IsPowered(Handle h);
int GetTeamNum(Handle h);
bool GetObjInfo(Handle h, int type, char *out);
'@, [Text.Encoding]::ASCII)

    foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
        $exe = Join-Path $work 'combunker.exe'
        $runner = Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/combunker.obj`" `"$fixture`"`r`n", [Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner | Out-Host
        if ($LASTEXITCODE) { throw "ComBunkerTests did not compile ($flags)." }
        & $exe 2>&1 | Out-Host
        if ($LASTEXITCODE) { throw "ComBunkerTests failed ($flags)." }
        $checks++
    }
} finally {
    if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-combunker-*') { throw 'Unexpected fixture cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}

# Header hygiene: ComBunkerToggle.h must not include windows.h directly.
$hdrText = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/ComBunkerToggle.h'))
Assert (-not ($hdrText -match '(?i)#include\s*<windows\.h>')) 'ComBunkerToggle.h must not include <windows.h>.'
Assert ($hdrText.Contains('ShouldToggleComBunker')) 'ComBunkerToggle.h defines ShouldToggleComBunker.'
Assert ($hdrText.Contains('FindFriendlyPoweredCommTerminal')) 'ComBunkerToggle.h defines FindFriendlyPoweredCommTerminal.'

Write-Host 'PASS: Com Bunker verification suite.'
