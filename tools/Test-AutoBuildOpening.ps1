<# AutoBuild at Cap: scavengers before capped units (T-660), Debug and exact release flags. No game. #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
# UnitOrders asks the opening first, by the game clock, and only the Cap switch turns it on.
$orders = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/UnitOrders.cpp'))
if ($orders -notmatch 'vrv::autobuild::OpeningStep\(static_cast<int>\(GetTime\(\)\)') { throw 'AutoBuildStep must decide the opening by the game clock.' }
if ($orders -notmatch '(?s)if\(m_Build\.producer != AUTOBUILD_OFF\)\s*\{\s*const Handle recy.{0,2200}?OpeningStep') { throw 'The opening belongs under the Cap switch.' }
$work = Join-Path $tempRoot ('VRV-buildopen-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars = $env:VCVARS
    if (-not $vcvars) {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
        $exe = Join-Path $work 'buildopen.exe'
        $runner = Join-Path $work 'build.cmd'
        $source = Join-Path $repo 'tools/tests/AutoBuildOpeningTests.cpp'
        $include = Join-Path $repo 'src/shared'
        [IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$include`" /Fe:`"$exe`" /Fo:`"$work/`" `"$source`"`r`n")
        & $env:ComSpec /d /c $runner | Out-Null
        if ($LASTEXITCODE) { throw 'AutoBuild opening fixture did not compile.' }
        & $exe
        if ($LASTEXITCODE) { throw 'AutoBuild opening fixture failed.' }
    }
} finally {
    $resolved = [IO.Path]::GetFullPath($work)
    if ((Split-Path $resolved -Parent) -ine $tempRoot -or (Split-Path $resolved -Leaf) -notlike 'VRV-buildopen-*') { throw 'Unexpected fixture cleanup path.' }
    Remove-Item -LiteralPath $resolved -Recurse -Force
}
