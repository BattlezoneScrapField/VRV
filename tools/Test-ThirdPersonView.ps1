[CmdletBinding()]
param([switch]$Embedded,[string]$NativeSource)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-third-person-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $capture=Join-Path (Split-Path $repo -Parent) '.freebuff/public-port-185/public-2.0.185-live.exe'
    $shared=Join-Path $repo 'src/shared';$subjectIncludes="/I`"$shared`""
    if($NativeSource) {
        $subject=Join-Path $work 'subject';New-Item -ItemType Directory -Path $subject | Out-Null
        Copy-Item -LiteralPath $NativeSource -Destination (Join-Path $subject 'EngineThirdPerson.h')
        $subjectIncludes="/I`"$subject`" $subjectIncludes"
    }
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG','/Od /MTd /D _DEBUG /D VRV_TEST_HOOKS')) {
        $exe=Join-Path $work 'scrap.exe';$runner=Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags $subjectIncludes /Fe:`"$exe`" /Fo:`"$work/scrap.obj`" `"$PSScriptRoot/tests/ThirdPersonViewTests.cpp`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw "Third-person fixture compile failed ($flags)."}
        if(-not $Embedded -and (Test-Path -LiteralPath $capture)){& $exe $capture}else{& $exe}
        if($LASTEXITCODE){throw "Third-person fixture failed ($flags)."}
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-third-person-*'){throw 'Unexpected fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
