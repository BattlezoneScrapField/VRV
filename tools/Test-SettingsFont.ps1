[CmdletBinding()]
param([string]$LayoutSource)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-settings-font-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    if($LayoutSource){Copy-Item -LiteralPath $LayoutSource -Destination (Join-Path $work 'HudTuner.h')}
    $vcvars=$env:VCVARS
    if(-not $vcvars){
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $fonts=Join-Path $repo '../reference/BZCC-2.0.185/bz2r_res/interface/Fonts/DS'
    if(-not (Test-Path -LiteralPath $fonts) -and $env:BZCC_DIR){$fonts=Join-Path $env:BZCC_DIR 'bz2r_res/interface/Fonts/DS'}
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')){
        $runner=Join-Path $work 'build.cmd';$exe=Join-Path $work 'font.exe'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$work`" /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/font.obj`" `"$PSScriptRoot/tests/NativeButtonFontTests.cpp`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw 'Native font oracle did not compile.'}
        & $exe $fonts
        if($LASTEXITCODE){throw 'Native font oracle rejected clipped button text.'}
    }
}finally{
    $resolved=[IO.Path]::GetFullPath($work)
    if((Split-Path $resolved -Parent) -ine $tempRoot -or (Split-Path $resolved -Leaf) -notlike 'VRV-settings-font-*'){throw 'Unexpected font fixture cleanup path.'}
    Remove-Item -LiteralPath $resolved -Recurse -Force
}
