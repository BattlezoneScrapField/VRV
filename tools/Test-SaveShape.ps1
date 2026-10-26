<#
.SYNOPSIS
Checks the size of every record a VRV save writes (tools/tests/SaveShapeTests.cpp)
against tools/tests/SaveShape.expected.
.DESCRIPTION
The game reads a save record by record and refuses a record of another size,
and everything of VRV after it is lost. A member added inside a saved range
or to a struct saved raw changes a record's size: give the save a new tail
tag, read the older layout under the older tags (as UnitDefense::LoadTail and
HealAll::LoadTail do), then update SaveShape.expected (-Update).
Needs the BZCC SDK headers (BZCC_DIR, as build.cmd); without them it skips.
#>
[CmdletBinding()]
param([string]$SourceRoot, [switch]$Update)
$ErrorActionPreference = 'Stop'
$repo = if($SourceRoot) { (Resolve-Path -LiteralPath $SourceRoot).Path } else { Split-Path $PSScriptRoot -Parent }
$sdk = if($env:BZCC_DIR) { $env:BZCC_DIR } else { 'V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R' }
if(-not (Test-Path -LiteralPath (Join-Path $sdk 'ScriptUtils.h'))) {
    Write-Output 'SKIP: save shape checks need the BZCC SDK headers (set BZCC_DIR).'
    return
}
$vcvars = $env:VCVARS
if(-not $vcvars) {
    $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
    if($vs) { $vcvars = Join-Path $vs 'VC\Auxiliary\Build\vcvars32.bat' }
}
if(-not $vcvars -or -not (Test-Path -LiteralPath $vcvars)) { throw 'MSVC Build Tools are required.' }
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-saveshape-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $src = Join-Path $repo 'src'
    $fixture = Join-Path $PSScriptRoot 'tests\SaveShapeTests.cpp'
    $exe = Join-Path $work 'shape.exe'; $obj = Join-Path $work 'shape.obj'; $runner = Join-Path $work 'build.cmd'
    $compat = '/D VRV_PUBLIC_185 /FI"' + (Join-Path $src 'shared/EngineApi.h') + '"'
    # Only offsets and sizes are asked for: nothing of the engine is linked.
    [IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /c /EHsc /std:c++17 /permissive /MT /D WIN32 /D _CRT_SECURE_NO_WARNINGS $compat /D VRV_VERSION_STR=\`"shape\`" /I`"$sdk`" /I`"$src`" /I`"$src\shared`" /Fo:`"$obj`" `"$fixture`" || exit /b 1`r`nlink /nologo /OUT:`"$exe`" `"$obj`" /FORCE:UNRESOLVED >nul 2>nul`r`nif not exist `"$exe`" exit /b 1`r`n", [Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE -and -not (Test-Path -LiteralPath $exe)) { throw 'Save shape fixture did not build.' }
    $actual = @(& $exe | ForEach-Object { $_.TrimEnd() } | Where-Object { $_ })
    $expectedPath = Join-Path $PSScriptRoot 'tests\SaveShape.expected'
    if($Update) {
        [IO.File]::WriteAllLines($expectedPath, $actual)
        Write-Output "Updated: $($actual.Count) save records."
        return
    }
    $expected = @(Get-Content -LiteralPath $expectedPath | ForEach-Object { $_.TrimEnd() } | Where-Object { $_ })
    $diff = @(Compare-Object $expected $actual)
    if($diff.Count) {
        foreach($d in $diff) { Write-Output ("{0} {1}" -f $(if($d.SideIndicator -eq '=>') { 'now:' } else { 'was:' }), $d.InputObject) }
        throw 'A saved record changed size: give the save a new tail tag, read the older layout under the older tags, then run Test-SaveShape.ps1 -Update.'
    }
    Write-Output "PASS: $($actual.Count) save records keep their size."
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-saveshape-*') { throw 'Unexpected fixture cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
