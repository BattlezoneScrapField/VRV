<# Wave E (T-540, SRC-470:R005): Original ISDF Laser-Guided Rocket Launcher verification suite.
   Tests parameter scaling vs Shadow baseline, guidance lifecycle, raycast terrain math,
   active-guidance-only laser dot mesh, ODF syntax & Armory slot integration, and header hygiene. #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
function Assert([bool]$Ok, [string]$Text) { if (-not $Ok) { throw "FAIL: $Text" }; $script:checks++ }
$checks = 0

$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-laserrocket-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars = $env:VCVARS
    if (-not $vcvars) {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared = Join-Path $repo 'src/shared'
    $fixture = Join-Path $PSScriptRoot 'tests/LaserRocketTests.cpp'

    foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
        $exe = Join-Path $work 'laserrocket.exe'
        $runner = Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/laserrocket.obj`" `"$fixture`"`r`n", [Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner | Out-Host
        if ($LASTEXITCODE) { throw "LaserRocketTests did not compile ($flags)." }
        & $exe $repo 2>&1 | Out-Host
        if ($LASTEXITCODE) { throw "LaserRocketTests failed ($flags)." }
        $checks++
        $nativeFixture = Join-Path $PSScriptRoot 'tests/LaserRocketNativeTests.cpp'
        [IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/laserrocket.obj`" `"$nativeFixture`"`r`n", [Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner | Out-Host
        if ($LASTEXITCODE) { throw "LaserRocketNativeTests did not compile ($flags)." }
        & $exe 2>&1 | Out-Host
        if ($LASTEXITCODE) { throw "LaserRocketNativeTests failed ($flags)." }
    }
} finally {
    if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-laserrocket-*') { throw 'Unexpected fixture cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}

# Header hygiene: LaserRocket.h must not include windows.h directly.
$hdrText = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/LaserRocket.h'))
Assert (-not ($hdrText -match '(?i)#include\s*<windows\.h>')) 'LaserRocket.h must not include <windows.h>.'
Assert ($hdrText.Contains('RaycastTerrain')) 'LaserRocket.h defines RaycastTerrain.'
Assert ($hdrText.Contains('BuildLaserDotMesh')) 'LaserRocket.h defines BuildLaserDotMesh.'
Assert ($hdrText.Contains('GuidanceState')) 'LaserRocket.h defines GuidanceState.'

# Check ODF files exist
Assert (Test-Path (Join-Path $repo 'mod/Data/Weapons/vrv_lmsl.odf')) 'vrv_lmsl.odf exists.'
Assert (Test-Path (Join-Path $repo 'mod/Data/Weapons/vrv_glmsl.odf')) 'vrv_glmsl.odf exists.'
Assert (Test-Path (Join-Path $repo 'mod/Data/Weapons/vrv_aplmsl.odf')) 'vrv_aplmsl.odf exists.'
Assert (Test-Path (Join-Path $repo 'mod/Data/Config/ibarmo.odf')) 'ibarmo.odf exists.'

Write-Host 'PASS: Original ISDF laser-guided rocket launcher verification suite.'
