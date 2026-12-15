<#
.SYNOPSIS
T-1096: starting units never land on a hill, a ridge or a cliff top beside
their recycler. Slices the production placement out of src\shared\MapUtils.h
and runs it against tests\StartGroundTests.cpp.

.PARAMETER MapSource
Another MapUtils.h to test (a red control on the pre-fix file).
#>
[CmdletBinding()]
param([string]$MapSource)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-startground-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $mapPath=if($MapSource) { (Resolve-Path -LiteralPath $MapSource).Path } else { Join-Path $repo 'src\shared\MapUtils.h' }
    $map=[IO.File]::ReadAllText($mapPath)
    function Method([string]$Signature,[switch]$Optional) {
        $body=[regex]::Match($map,'(?s)'+[regex]::Escape($Signature)+'.*?\n\}').Value
        if(-not $body) { if($Optional) { return '' } throw "Production function missing: $Signature" }
        return $body+"`n"
    }
    $impl=''
    foreach($constant in [regex]::Matches($map,'(?m)^const float (kfSPAWN_HEIGHT|kSTART_MAX_\w+) = [^;]+;')) { $impl+=$constant.Value+"`n" }
    $impl+=Method 'inline float DistanceXZ('
    $impl+=Method 'inline Vector GroundNear('
    $impl+=Method 'inline bool IsFlatGround('
    $impl+=Method 'inline bool OnStartGround(' -Optional
    $impl+=Method 'inline Vector StartGroundNear(' -Optional
    $impl+=Method 'inline float BuildingFootprintDelta('
    $impl+=Method 'inline bool TryBuildingGroundNear('
    $impl+=Method 'inline Vector GroundNearForODF('
    [IO.File]::WriteAllText((Join-Path $work 'start_ground_impl.inc'),$impl,[Text.Encoding]::ASCII)
    $fixture=Join-Path $PSScriptRoot 'tests\StartGroundTests.cpp'
    $exe=Join-Path $work 'startground.exe';$runner=Join-Path $work 'build.cmd'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /std:c++17 /MT /I`"$work`" /Fe:`"$exe`" /Fo:`"$work\startground.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) { throw 'Start ground fixture failed to compile.' }
    & $exe
    if($LASTEXITCODE) { throw 'Start ground fixture failed.' }
    # Every starting-unit spawn goes through the start-ground placement.
    $startKit=[IO.File]::ReadAllText((Join-Path $repo 'src\shared\StartKit.cpp'))
    $cpu=[IO.File]::ReadAllText((Join-Path $repo 'src\shared\CpuDirector.cpp'))
    $mpi=[IO.File]::ReadAllText((Join-Path $repo 'src\mpinstant\MPInstant.cpp'))
    if((-not $startKit.Contains('OnStartGround(Where')) -or $cpu.Contains('spawnPos = GroundNear(Base') -or
       (-not $mpi.Contains('StartGroundNear(near'))) {
        throw 'A starting-unit spawn bypasses the start-ground placement.'
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-startground-*') { throw 'Unexpected fixture cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
