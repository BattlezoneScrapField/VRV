<# Compiles and runs EditorPath unit tests. #>
[CmdletBinding()]
param([string]$SourceRoot, [switch]$HostOnly)
$ErrorActionPreference = 'Stop'
$repo = if ($SourceRoot) { (Resolve-Path -LiteralPath $SourceRoot).Path } else { Split-Path $PSScriptRoot -Parent }
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-editor-path-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars = $env:VCVARS
    if (-not $vcvars) {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $exe = Join-Path $work 'path_test.exe'
    $runner = Join-Path $work 'build.cmd'
    $shared = Join-Path $repo 'src/shared'
    $fixtureShared = Join-Path (Split-Path $PSScriptRoot -Parent) 'src/shared'
    # Compile the actual host body, replacing only SDK/rendering boundaries.
    # Same extraction pattern as the native Satellite Logout fixture.
    $hostSource = [IO.File]::ReadAllText((Join-Path $shared 'EditorPathHost.cpp'))
    $hostSource = [regex]::Replace($hostSource, '(?m)^#include "(?:EngineApi|EngineCommandMarker|VrvLog|ScriptUtils)\.h"\r?\n', '')
    [IO.File]::WriteAllText((Join-Path $work 'editor_path_host_impl.inc'), $hostSource, [Text.UTF8Encoding]::new($false))
    $fixtures = @('EditorPathHostTests.cpp')
    if (-not $HostOnly) { $fixtures = @('EditorPathTests.cpp') + $fixtures }

    foreach ($fixtureName in $fixtures) {
    $fixture = Join-Path $PSScriptRoot "tests/$fixtureName"
    foreach ($opt in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
        Write-Output "Testing EditorPath ($opt)..."
        $script = "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /wd4505 /utf-8 /std:c++17 $opt /I`"$shared`" /I`"$fixtureShared`" /I`"$work`" /Fe:`"$exe`" /Fo:`"$work\test.obj`" `"$fixture`"`r`n"
        [IO.File]::WriteAllText($runner, $script, [Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if ($LASTEXITCODE -ne 0) { throw "EditorPath fixture compilation failed ($opt)." }
        & $exe
        if ($LASTEXITCODE -ne 0) { throw "EditorPath test execution failed ($opt)." }
    }
    }
    if (-not $HostOnly) {
        $generated = Join-Path $work 'cfg'
        & (Join-Path $PSScriptRoot 'New-EditorPaths.ps1') -OutDir $generated | Out-Null
        $cfg = [IO.File]::ReadAllText((Join-Path $repo 'mod/Data/Config/Editor/bzeditor_path.cfg'))
        $fresh = [IO.File]::ReadAllText((Join-Path $generated 'bzeditor_path.cfg'))
        if ($cfg -cne $fresh) { throw 'FAIL: path cfg differs from its generator.' }
        foreach ($i in 0..13) {
            if ($cfg -notmatch "OnEvent\(`"Preset$i`"\) \{ Cmd\(`"vrv\.editor\.path\.preset $i`"\); Cmd\(`"vrv\.editor\.path\.action 1`"\);") {
                throw "FAIL: preset $i has no reachable selection button."
            }
        }
        foreach ($i in 0..6) {
            if ($cfg -notmatch "OnEvent\(`"Help$i`"\)[^\r\n]*path\.action 14") { throw "FAIL: guide $i must use the read-only action." }
        }
        if ($cfg -notmatch 'VrvPathVars2' -or $cfg -notmatch 'VrvPathDelete' -or $cfg -notmatch 'action 15') {
            throw 'FAIL: path cfg needs its variable marker and delete confirmation.'
        }
        if ($cfg -notmatch 'VrvPathList' -or $cfg -notmatch 'action 16' -or $cfg -notmatch 'help_line7') { throw 'FAIL: full list, Undo and wrapped help must be reachable.' }
        $enter = [IO.File]::ReadAllText((Join-Path $repo 'mod/Data/Config/Editor/bzeditor_enter.cfg'))
        $keys = [IO.File]::ReadAllText((Join-Path $repo 'mod/Data/Config/Editor/vrv_editor_keys.cfg'))
        $exit = [IO.File]::ReadAllText((Join-Path $repo 'mod/Data/Config/Editor/bzeditor_exit.cfg'))
        if ($enter -notmatch 'ConfigureControl\("EditMenu.Path"\) \{ Value\(17\); \}' -or $keys -notmatch '\+ctrl Z", "vrv.editor.path.action 16' -or $exit -match '\+ctrl Z') {
            throw 'FAIL: isolated path page and scoped Ctrl+Z binding must be installed, and the exit must not rebind the game undo.'
        }
        Write-Output 'PASS: generated path UI, 14 preset buttons, 7 read-only guides and delete confirmation.'
    }
    Write-Output "Test-EditorPath: ALL PASS"
} finally {
    if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-editor-path-*') {
        throw 'Unexpected cleanup path.'
    }
    Remove-Item -LiteralPath $work -Recurse -Force
}
