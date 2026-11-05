<# The camera pod's watch list and key logic, Debug and exact release flags. No game. #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
# With a camera up, Space runs the game flat out until CameraFinish: only Tick moves the
# camera, it looks at Space first, and it never calls CameraCancelled (CamPodWatchHost.h).
$host_ = [IO.File]::ReadAllText((Join-Path $repo 'src/shared/CamPodWatchHost.h'))
if ($host_ -match 'CameraCancelled\(') { throw 'CameraCancelled() reads Space: do not call it.' }
if ($host_ -notmatch 'GetAsyncKeyState\(VK_SPACE\) != 0') { throw 'Space must be tested with != 0: a tap has only the low bit.' }
$guarded = [regex]::Match($host_, 'if\(SpaceSeen\(\)\) return;[\s\S]{1,600}?SetCameraPosition\([\s\S]{1,200}?if\(SpaceSeen\(\)\) \{ CameraFinish\(\); CameraReady\(\); \}')
if (-not $guarded.Success) { throw 'SetCameraPosition must have the Space test before and after it.' }
$work = Join-Path $tempRoot ('VRV-campod-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars = $env:VCVARS
    if (-not $vcvars) {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
        $exe = Join-Path $work 'campod.exe'
        $runner = Join-Path $work 'build.cmd'
        $source = Join-Path $repo 'tools/tests/CamPodWatchTests.cpp'
        $include = Join-Path $repo 'src/shared'
        [IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$include`" /Fe:`"$exe`" /Fo:`"$work/`" `"$source`"`r`n")
        & $env:ComSpec /d /c $runner | Out-Null
        if ($LASTEXITCODE) { throw 'Camera pod fixture did not compile.' }
        & $exe
        if ($LASTEXITCODE) { throw 'Camera pod fixture failed.' }
    }
} finally {
    $resolved = [IO.Path]::GetFullPath($work)
    if ((Split-Path $resolved -Parent) -ine $tempRoot -or (Split-Path $resolved -Leaf) -notlike 'VRV-campod-*') { throw 'Unexpected fixture cleanup path.' }
    Remove-Item -LiteralPath $resolved -Recurse -Force
}
