<# Executes both production MPI boarding callbacks against visual/world-zero fixtures. #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot){(Resolve-Path -LiteralPath $SourceRoot).Path}else{Split-Path $PSScriptRoot -Parent}
$strategy=[IO.File]::ReadAllText((Join-Path $repo 'src/strategy/VRVStrat.cpp'))
$instant=[IO.File]::ReadAllText((Join-Path $repo 'src/mpinstant/StratInstant.cpp'))
$methodA=[regex]::Match($strategy,'(?s)PreGetInReturnCodes Strategy02::PreGetIn\(.*?\n\}').Value
$methodB=[regex]::Match($instant,'(?s)PreGetInReturnCodes StratInstant::PreGetIn\(.*?\n\}').Value
# T-785: Instant Action notes boardings for regrouping too.
$ia=[IO.File]::ReadAllText((Join-Path $repo 'src/instant/InstantMission.cpp'))
$methodC=[regex]::Match($ia,'(?s)PreGetInReturnCodes instantMission::PreGetIn\(.*?\n\}').Value
if(-not $methodA -or -not $methodB -or -not $methodC){throw 'Production boarding callback missing.'}
$methodB+="`n"+$methodC
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-boarding-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    [IO.File]::WriteAllText((Join-Path $work 'boarding_impl.inc'),$methodA+"`n"+$methodB,[Text.UTF8Encoding]::new($false))
    $vcvars=$env:VCVARS
    if(-not $vcvars){
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    if(-not(Test-Path -LiteralPath $vcvars)){throw 'MSVC Build Tools not found.'}
    $fixture=Join-Path $PSScriptRoot 'tests/BoardingTests.cpp'
    $exe=Join-Path $work 'boarding.exe';$runner=Join-Path $work 'build.cmd'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /wd4100 /std:c++17 /MT /I`"$work`" /Fe:`"$exe`" /Fo:`"$work\boarding.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE){throw 'Boarding fixture did not compile.'}
    & $exe
    if($LASTEXITCODE){throw 'Boarding fixture failed.'}
} finally {
    $full=[IO.Path]::GetFullPath($work).TrimEnd('\')
    if(-not $full.StartsWith($tempRoot+'\',[StringComparison]::OrdinalIgnoreCase) -or
        (Split-Path $full -Leaf) -notlike 'VRV-boarding-*'){throw 'Unexpected boarding fixture cleanup path.'}
    Remove-Item -LiteralPath $full -Recurse -Force
}
