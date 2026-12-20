<# Wave II (T-1115): compile and run the production BatchPool budget benchmark.
# Workload: 6 frames, 11 simultaneous passes per frame (5 large 80,000-quad
# passes + 6 small passes) across 16/32/64/128 MiB retention budgets. Reports
# allocations, reallocations, copied bytes, CPU time, retained/peak capacity,
# working set, private bytes, largest free virtual range and slot overflow.
#>
[CmdletBinding()]
param([string]$SourceRoot,[string]$OutFile)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) {(Resolve-Path -LiteralPath $SourceRoot).Path} else {Split-Path $PSScriptRoot -Parent}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-batchpool-budget-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $exe=Join-Path $work 'marker.exe';$runner=Join-Path $work 'build.cmd'
    $shared=Join-Path $repo 'src/shared';$fixture=Join-Path $PSScriptRoot 'tests/CommandMarkerTests.cpp'
    $overlay=[IO.File]::ReadAllText((Join-Path $shared 'SatelliteRtsHost.cpp'))
    $append=[regex]::Match($overlay,'(?ms)^void AppendTerrainQuad\(.*?^\}').Value
    if(-not $append){throw 'Production terrain overlay batching body missing.'}
    [IO.File]::WriteAllText((Join-Path $work 'TerrainQuadImpl.inc'),$append,[Text.UTF8Encoding]::new($false))
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /O2 /Oy- /MT /D NDEBUG /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work\marker.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) {throw 'BatchPool budget fixture did not compile.'}
    $output=@(& $exe --budget-bench)
    if($LASTEXITCODE) {throw "BatchPool budget benchmark failed ($LASTEXITCODE)."}
    $output | ForEach-Object { Write-Output $_ }
    if($OutFile){$output | Set-Content -LiteralPath $OutFile -Encoding utf8}
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-batchpool-budget-*') {throw 'Unexpected batch pool benchmark cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
