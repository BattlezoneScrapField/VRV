<# T-1086: buildings of a driven constructor never share a 32 m square and never
   cover the rig. Compiles tests/BuildSiteTests.cpp against the production
   BuildSite.h, and checks that DrivableCraft.h picks its sites through it. #>
[CmdletBinding()]
param()
$ErrorActionPreference='Stop'
$shared=[IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../src/shared'))
$craft=[IO.File]::ReadAllText((Join-Path $shared 'DrivableCraft.h'))
$rig=[IO.File]::ReadAllText((Join-Path $shared 'EngineRigBuild.h'))
if($craft -notmatch 'buildsite::Pick\(' -or $craft -notmatch 'rigbuild::Taken\(s\)' -or $craft -notmatch 'rigbuild::UnderWay\('){throw 'FAIL: FindSite does not ask for free squares.'}
if($craft -match 'kBUILDING_CLEAR|kSITE_NEAR'){throw 'FAIL: the distance rule that let buildings overlap is back.'}
if($rig -notmatch '\{0xe09d,' -or $rig -notmatch '\{0x13a3ff,'){throw 'FAIL: the engine calls for squares are not verified before use.'}
$vcvars=$env:VCVARS
if(-not $vcvars){
    $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
    $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
    $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
}
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-build-site-'+[guid]::NewGuid().ToString('N'));New-Item -ItemType Directory -Path $work | Out-Null
try{
    $exe=Join-Path $work 'buildsite.exe';$runner=Join-Path $work 'build.cmd';$fixture=Join-Path $PSScriptRoot 'tests/BuildSiteTests.cpp'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')){
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 /fp:precise $flags /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/buildsite.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw 'Build site fixture did not compile.'}
        & $exe
        if($LASTEXITCODE){throw 'Build site fixture failed.'}
    }
}finally{
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-build-site-*'){throw 'Unexpected build site fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
