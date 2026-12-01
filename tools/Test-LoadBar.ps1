<# The load bar (T-800): src/shared/LoadBar.cpp's thunks called as the engine
calls its rectangle and its text, in the debug and the exact release flags, the
placing and the colours, and its code sites against the recorded 2.0.185 image
when that is here. Then that the startup mission installs it and builds it. #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-loadbar-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $source = Join-Path $PSScriptRoot 'tests/LoadBarTests.cpp'
    $capture = Join-Path (Split-Path $repo -Parent) '.freebuff/public-port-185/public-2.0.185-live.exe'
    $haveCapture = Test-Path -LiteralPath $capture
    if (-not $haveCapture) { Write-Output 'NOT RUN: the code sites against the recorded image (capture absent)' }
    $atlas = Join-Path $repo 'mod/Data/UI/vrv_load_saipelion.dds'
    [IO.File]::WriteAllText((Join-Path $work 'ScriptUtils.h'), "#include <cstddef>`ninline bool DoesFileExist(const char*) { return false; }`ninline bool LoadFile(const char*, void*, size_t&) { return false; }`n")
    $vcvars = $env:VCVARS
    if (-not $vcvars) {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        if (Test-Path -LiteralPath $vswhere) {
            $vs = & $vswhere -latest -products * -property installationPath
            if ($vs) { $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat' }
        }
        if (-not $vcvars -or -not (Test-Path -LiteralPath $vcvars)) { $vcvars = 'S:\VSBuildTools\VC\Auxiliary\Build\vcvars32.bat' }
    }
    foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
        $exe = Join-Path $work 'loadbar.exe'
        $runner = Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner, "@echo off`r`ncd /d `"$work`"`r`ncall `"$vcvars`" >nul 2>nul`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$work`" /I`"$repo\src\shared`" `"$source`" /Fe:`"$exe`" >cl.log 2>&1 || (type cl.log & exit /b 1)`r`n")
        & $env:ComSpec /d /c $runner
        if ($LASTEXITCODE) { throw "The load bar test did not compile with $flags." }
        if ($haveCapture) { & $exe $atlas $capture } else { & $exe $atlas }
        if ($LASTEXITCODE) { throw "The load bar test failed with $flags." }
    }
    $prepare = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/MapPreparation.cpp'))
    if (-not $prepare.Contains('vrv::loadbar::Install(GetModuleHandleW(nullptr),&LoadBarColour)')) { throw 'MapPreparation.cpp does not install the load bar.' }
    $build = [IO.File]::ReadAllText((Join-Path $repo 'build.cmd'))
    if ($build -notmatch 'SRC_VrvPrepare=[^\r\n]*shared\\LoadBar\.cpp') { throw 'build.cmd does not build the load bar into VrvPrepare.' }
    Write-Output 'PASS: the load bar'
} finally {
    if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-loadbar-*') { throw 'Unexpected test folder.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
