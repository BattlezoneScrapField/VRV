<# T-955 (SRC-835): the mortar ladder's ballistic arithmetic
   (MortarBallisticsTests.cpp), in debug and the release flags. The pure
   function is also compiled into every mission DLL; the live rung positions
   are checked in the game by the mortarladder scenario. #>
[CmdletBinding()]
param()
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-mortar-ballistics-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars){
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        if(Test-Path -LiteralPath $vswhere){$vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath;if($vs){$vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'}}
        if(-not $vcvars){$vcvars='S:\VSBuildTools\VC\Auxiliary\Build\vcvars32.bat'}
    }
    foreach($flags in '/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG'){
        $exe=Join-Path $work 'mortar_ballistics.exe';$runner=Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/mortar_ballistics.obj`" `"$PSScriptRoot/tests/MortarBallisticsTests.cpp`" || exit /b 1`r`n")
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw 'MortarBallistics fixture compile failed'}
        & $exe
        if($LASTEXITCODE){throw 'MortarBallistics fixture failed'}
    }
    Write-Output 'PASS: mortar ladder ballistics in Debug and Release.'
}finally{
    $resolved=[IO.Path]::GetFullPath($work)
    if((Split-Path $resolved -Parent) -ine $tempRoot -or (Split-Path $resolved -Leaf) -notlike 'VRV-mortar-ballistics-*'){throw 'Unexpected MortarBallistics fixture cleanup path.'}
    Remove-Item -LiteralPath $resolved -Recurse -Force
}
