<# Verifies AI veteran diagonal strafe-jump nose-down retreat boost: pure math,
   closed-loop BZCC 2.0.185 HoverCraft::Simulate physics, real x86 native hook ABI
   in both Debug and Release builds, and live executable signature bytes. #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference = 'Stop'
$repo = if($SourceRoot) { (Resolve-Path -LiteralPath $SourceRoot).Path } else { Split-Path $PSScriptRoot -Parent }
$vcvars = $env:VCVARS
if(-not $vcvars) {
    $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
    $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
    if($vs) { $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat' }
}
if(-not $vcvars -or -not (Test-Path -LiteralPath $vcvars)) { throw 'MSVC Build Tools are required.' }

$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-retreat-boost-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $shared = Join-Path $repo 'src/shared'
    $fixture = Join-Path $PSScriptRoot 'tests/RetreatBoostTests.cpp'
    $runner = Join-Path $work 'build.cmd'
    $liveExe = Join-Path (Split-Path $repo -Parent) '.freebuff\public-port-185\public-2.0.185-live.exe'
    if(-not (Test-Path -LiteralPath $liveExe)) { $liveExe = '' }

    foreach($cfg in @(
        @{ Name = 'Debug';   Flags = '/Od /MTd /D _DEBUG' },
        @{ Name = 'Release'; Flags = '/O2 /Oy- /MT /D NDEBUG' }
    )) {
        $exe = Join-Path $work ("retreat_boost_$($cfg.Name).exe")
        $obj = Join-Path $work ("retreat_boost_$($cfg.Name).obj")
        [IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /fp:precise $($cfg.Flags) /I`"$shared`" /Fe:`"$exe`" /Fo:`"$obj`" `"$fixture`"`r`n", [Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE) { throw "RetreatBoostTests ($($cfg.Name)) did not compile." }
        if($liveExe) { & $exe $liveExe } else { & $exe }
        if($LASTEXITCODE) { throw "RetreatBoostTests ($($cfg.Name)) failed." }
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-retreat-boost-*') {
        throw 'Unexpected retreat boost fixture cleanup path.'
    }
    Remove-Item -LiteralPath $work -Recurse -Force
}
