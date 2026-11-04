<# Execute the production radar-grid operand, ASLR and lifecycle guards.
An explicit captured -NativeImage additionally exercises the real public185
body's identity, private copies, install/remove and foreign-patch refusal.
No game process or desktop input is used. #>
[CmdletBinding()]
param([string]$NativeImage,[string]$CoreSource)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-radar-grid-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars){
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    if($NativeImage){$NativeImage=(Resolve-Path -LiteralPath $NativeImage).Path}
    $includes='/I"'+(Join-Path $repo 'src/shared')+'"'
    if($CoreSource){
        $subject=Join-Path $work 'subject';New-Item -ItemType Directory -Path $subject | Out-Null
        Copy-Item -LiteralPath $CoreSource -Destination (Join-Path $subject 'EngineRadarGrid.h')
        $includes='/I"'+$subject+'" '+$includes
    }
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')){
        $exe=Join-Path $work 'radar.exe';$runner=Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags $includes /Fe:`"$exe`" /Fo:`"$work/radar.obj`" `"$PSScriptRoot/tests/RadarGridTests.cpp`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw 'Radar grid fixture did not compile.'}
        if($NativeImage){& $exe $NativeImage}else{& $exe}
        if($LASTEXITCODE){throw 'Radar grid fixture failed.'}
    }
} finally {
    $resolved=[IO.Path]::GetFullPath($work)
    if((Split-Path $resolved -Parent) -ine $tempRoot -or (Split-Path $resolved -Leaf) -notlike 'VRV-radar-grid-*'){throw 'Unexpected radar fixture cleanup path.'}
    Remove-Item -LiteralPath $resolved -Recurse -Force
}
