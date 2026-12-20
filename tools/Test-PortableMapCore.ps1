# Native portable exporter core + Python oracle parity (SAIHANDOFF XVII Wave I).
# Compiles tools/tests/PortableMapTests.cpp in debug and release (/W4 /WX),
# runs its fixture suite, runs tools/tests/test_vrv_portable.py, and compares a
# real map export (mod/Data/Maps/Gram) between the native CLI and the Python
# oracle byte-for-byte.
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-portable-core-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars = $env:VCVARS
    if (-not $vcvars) {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $exe = Join-Path $work 'portablemap.exe'
    foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
        $runner = Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/portablemap.obj`" `"$PSScriptRoot/tests/PortableMapTests.cpp`"`r`n", [Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if ($LASTEXITCODE) { throw 'PortableMapTests did not compile.' }
        & $exe
        if ($LASTEXITCODE) { throw 'PortableMapTests failed.' }
    }
    $py = (Get-Command python -ErrorAction Stop).Source
    & $py -m unittest discover -s (Join-Path $PSScriptRoot 'tests') -p test_vrv_portable.py
    if ($LASTEXITCODE) { throw 'test_vrv_portable.py failed.' }
    $game = if ($env:BZCC_DIR) { $env:BZCC_DIR } else { 'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R' }
    $workshop = Join-Path (Split-Path (Split-Path $game -Parent) -Parent) 'workshop\content\624970'
    $map = Join-Path $repo 'mod\Data\Maps\Gram\gram.bzn'
    $outCpp = Join-Path $work 'out-cpp'
    $outPy = Join-Path $work 'out-py'
    & $exe export $map $outCpp --repo $repo --game $game --workshop $workshop --vrv (Join-Path $repo 'dist\workshop\VRV\VRV')
    if ($LASTEXITCODE) { throw 'native CLI export failed.' }
    & $py (Join-Path $PSScriptRoot 'vrv_portable.py') --repo $repo --game-dir $game --workshop-dir $workshop export $map --output $outPy | Out-Null
    if ($LASTEXITCODE) { throw 'python oracle export failed.' }
    & $py (Join-Path $PSScriptRoot 'tests\check_portable_parity.py') $outCpp $outPy
    if ($LASTEXITCODE) { throw 'native export differs from the Python oracle.' }
    Write-Host 'PASS: native portable map exporter core and parity.'
} finally {
    if (Test-Path -LiteralPath $work) { Remove-Item -LiteralPath $work -Recurse -Force }
}
