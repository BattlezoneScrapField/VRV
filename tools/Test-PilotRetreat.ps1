[CmdletBinding()]
param([string]$HeaderRoot)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-pilot-retreat-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try{
    $vcvars=$env:VCVARS
    if(-not $vcvars){
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $shared=Join-Path $repo 'src/shared';$fixture=Join-Path $PSScriptRoot 'tests/PilotRetreatTests.cpp'
    $headerInclude=if($HeaderRoot){'/I"'+(Resolve-Path -LiteralPath $HeaderRoot).Path+'" '}else{''}
    $runner=Join-Path $work 'build.cmd';$exe=Join-Path $work 'pilot.exe'
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')){
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags $headerInclude/I`"$shared`" /Fe:`"$exe`" /Fo:`"$work/pilot.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw 'Pilot retreat fixture did not compile.'}
        # Windows PowerShell treats redirected native stderr as a terminating
        # error under Stop. Capture it in cmd so the expected red reaches the
        # same explicit exit-code and assertion checks on both hosts.
        foreach($control in @('red','wrong-sign')){
            $redLog=Join-Path $work 'red.log'
            [IO.File]::WriteAllText($runner,"@echo off`r`n`"$exe`" $control >`"$redLog`" 2>&1`r`nexit /b %errorlevel%`r`n",[Text.Encoding]::ASCII)
            & $env:ComSpec /d /c $runner
            $redCode=$LASTEXITCODE;$red=[IO.File]::ReadAllText($redLog)
            if($redCode -ne 1 -or $red -notmatch 'FAIL: native Sim sees enemy-facing steering before consuming input') {throw "Known-bad $control input must fail the same aiming oracle."}
            Write-Host "Known-bad $control input rejected by the same aiming oracle."
        }
        & $exe
        if($LASTEXITCODE){throw 'Pilot retreat fixture failed.'}
    }
}finally{
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-pilot-retreat-*'){throw 'Unexpected pilot retreat cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
