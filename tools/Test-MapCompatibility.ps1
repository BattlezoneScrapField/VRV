<# Execute wire-format, corruption, source preservation and real owned-map round trips. #>
[CmdletBinding()]
param()
$ErrorActionPreference='Stop'
$pyCmd = Get-Command python -ErrorAction SilentlyContinue
$pyExe = if ($pyCmd) { $pyCmd.Source } elseif (Test-Path 'C:\ProgramData\SAI\SAIPEN\python\3.11.9-64\python.exe') { 'C:\ProgramData\SAI\SAIPEN\python\3.11.9-64\python.exe' } else { 'python' }
& $pyExe -m unittest discover -s (Join-Path $PSScriptRoot 'tests') -p test_bzn_compat.py -v
if($LASTEXITCODE) {throw 'BZN compatibility tests failed.'}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-map-sync-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path (Join-Path $work 'repo/tools'),(Join-Path $work 'input/Map') -Force | Out-Null
try {
    $sync=Join-Path $work 'repo/tools/Sync-LocalMaps.ps1'
    Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'Sync-LocalMaps.ps1') -Destination $sync
    $source=Join-Path $work 'input/Map/test.bzn'
    $target=Join-Path $work 'repo/mod/Data/Maps/Map/test.bzn'
    # The fixture uses plain bytes, not BZN records, so it tests copy semantics
    # with the embedded-name gate off (that gate has its own test).
    [IO.File]::WriteAllText($source,'original')
    & $sync -Source (Join-Path $work 'input') -SkipNameCheck | Out-Null
    & $sync -Source (Join-Path $work 'input') -SkipNameCheck | Out-Null
    if([IO.File]::ReadAllText($target) -cne 'original') {throw 'Map sync did not retain the source bytes.'}
    [IO.File]::WriteAllText($source,'changed!') # Same size; a size-only freshness check misses it.
    $refused=$false
    try {& $sync -Source (Join-Path $work 'input') -SkipNameCheck | Out-Null} catch {$refused=$true}
    if(-not $refused -or [IO.File]::ReadAllText($target) -cne 'original') {throw 'Map sync silently replaced a different local map.'}
    & $sync -Source (Join-Path $work 'input') -Force -SkipNameCheck | Out-Null
    if([IO.File]::ReadAllText($target) -cne 'changed!' -or [IO.File]::ReadAllText($source) -cne 'changed!') {throw 'Forced map sync lost content or modified the source.'}
    Write-Host 'PASS: map synchronization detects equal-size changes and preserves conflicting local input.'
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared=Join-Path (Split-Path $PSScriptRoot -Parent) 'src/shared'
    $fixture=Join-Path $PSScriptRoot 'tests/MapCompatibilityTests.cpp'
    $runner=Join-Path $work 'build.cmd';$exe=Join-Path $work 'maps.exe'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /O2 /MT /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\maps.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) {throw 'Native map-converter fixture did not compile.'}
    & $exe
    if($LASTEXITCODE) {throw 'Native map-converter fixture failed.'}
    $fixture=Join-Path $PSScriptRoot 'tests/PreparationShellTests.cpp'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /O2 /MT /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\shell.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) {throw 'Preparation shell fixture did not compile.'}
    & $exe
    if($LASTEXITCODE) {throw 'Preparation shell fixture failed.'}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-map-sync-*') {throw 'Unexpected map-sync fixture path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
