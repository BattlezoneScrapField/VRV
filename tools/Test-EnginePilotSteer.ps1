<# Execute production pilot input bridges and captured public185 yaw/clamp instructions. #>
[CmdletBinding()]
param([switch]$Embedded)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-pilot-steer-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars=Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $capture=Join-Path (Split-Path $repo -Parent) '.freebuff/public-port-185/public-2.0.185-live.exe'
    if($Embedded -or -not (Test-Path -LiteralPath $capture)) {$capture='embedded'}
    if($capture -ne 'embedded') {
        $captureStream=[IO.File]::OpenRead($capture)
        $captureHasher=[Security.Cryptography.SHA256]::Create()
        try {$captureHash=[BitConverter]::ToString($captureHasher.ComputeHash($captureStream)).Replace('-','')}
        finally {$captureHasher.Dispose();$captureStream.Dispose()}
        if($captureHash -ne 'B3F07E6CA3D6A53F2DCDB2B2B2D9875D75CC3C30E25A36E921E78D23D06EE2C7') {
            throw 'Unexpected public185 capture identity.'
        }
    }
    foreach($flags in @('/Od /MTd /D _DEBUG','/O2 /Oy- /MT /D NDEBUG')) {
        $exe=Join-Path $work 'pilot.exe';$runner=Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/pilot.obj`" `"$PSScriptRoot/tests/EnginePilotSteerTests.cpp`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw "Native pilot fixture compile failed ($flags)."}
        $redOutput=& $exe $capture red 2>&1
        if($LASTEXITCODE -ne 1 -or ($redOutput -join "`n") -notmatch 'FAIL: fast flick passes original turn cap at unchanged gain'){
            throw 'Native preimage must fail the unchanged flick oracle.'
        }
        $redScaleOutput=& $exe $capture red-scale 2>&1
        if($LASTEXITCODE -ne 1 -or ($redScaleOutput -join "`n") -notmatch 'FAIL: pilot uniform FPS look sensitivity equalizes 40/70 to 40/40'){
            throw 'Native preimage must fail the unchanged uniform pilot scale oracle.'
        }
        Write-Host 'Preimage controls rejected by the same flick and uniform-scale oracles.'
        & $exe $capture
        if($LASTEXITCODE){throw "Native pilot fixture failed ($flags)."}
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-pilot-steer-*'){throw 'Unexpected pilot fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
