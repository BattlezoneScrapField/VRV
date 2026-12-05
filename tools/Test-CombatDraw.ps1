[CmdletBinding()]
param([string]$LegacySource,[string]$DrawSource)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-combat-draw-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars){
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared=Join-Path $repo 'src/shared'
    $source=[IO.File]::ReadAllText($(if($DrawSource){$DrawSource}else{Join-Path $shared 'CombatVisualsHost.h'}))
    $draw=[regex]::Match($source,'(?ms)^inline void __cdecl Draw\(\).*?^\}').Value
    if(-not $draw){throw 'Production combat Draw body missing.'}
    [IO.File]::WriteAllText((Join-Path $work 'CombatDrawImpl.inc'),$draw,[Text.UTF8Encoding]::new($false))
    # The checked-in oracle is the exact Draw body before these optimizations.
    $legacy=if($LegacySource){[IO.File]::ReadAllText($LegacySource)}else{[IO.File]::ReadAllText((Join-Path $PSScriptRoot 'tests/CombatDrawLegacy.inc'))}
    $legacy=[regex]::Match($legacy,'(?ms)^inline void __cdecl (?:LegacyDraw|Draw)\(\).*?^\}').Value
    if(-not $legacy){throw 'Legacy combat Draw body missing.'}
    $legacy=$legacy.Replace('void __cdecl Draw()','void __cdecl LegacyDraw()')
    [IO.File]::WriteAllText((Join-Path $work 'CombatDrawLegacy.inc'),$legacy,[Text.UTF8Encoding]::new($false))
    $runner=Join-Path $work 'build.cmd';$exe=Join-Path $work 'draw.exe'
    foreach($flags in '/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG'){
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /D VRV_TEST_HOOKS /I`"$work`" /I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/draw.obj`" `"$PSScriptRoot/tests/CombatDrawTests.cpp`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw 'Combat Draw fixture did not compile.'}
        & $exe
        if($LASTEXITCODE){throw 'Combat Draw fixture failed.'}
    }
}finally{
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-combat-draw-*'){throw 'Unexpected combat Draw cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
