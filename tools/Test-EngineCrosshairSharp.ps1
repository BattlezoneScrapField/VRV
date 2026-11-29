<# Execute production crosshair/cursor sharp sampler and integer quad snap hooks
   against captured public 2.0.185 bytes in x86 Debug and Release builds. #>
[CmdletBinding()]
param([switch]$Embedded, [string]$CoreSource)
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-crosshair-sharp-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    if ($CoreSource) {
        Copy-Item -LiteralPath $CoreSource -Destination (Join-Path $work 'EngineCrosshairSharp.h')
    }
    $vcvars = $env:VCVARS
    if (-not $vcvars) {
        $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        $vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars32.bat'
    }
    $capture = Join-Path (Split-Path $repo -Parent) '.freebuff/public-port-185/public-2.0.185-live.exe'
    if ($Embedded -or -not (Test-Path -LiteralPath $capture)) { $capture = 'embedded' }
    if ($capture -ne 'embedded') {
        $captureStream = [IO.File]::OpenRead($capture)
        $captureHasher = [Security.Cryptography.SHA256]::Create()
        try { $captureHash = [BitConverter]::ToString($captureHasher.ComputeHash($captureStream)).Replace('-', '') }
        finally { $captureHasher.Dispose(); $captureStream.Dispose() }
        if ($captureHash -ne 'B3F07E6CA3D6A53F2DCDB2B2B2D9875D75CC3C30E25A36E921E78D23D06EE2C7') {
            throw 'Unexpected public185 capture identity.'
        }
    }
    foreach ($flags in @('/Od /MTd /D _DEBUG', '/O2 /Oy- /MT /D NDEBUG')) {
        $exe = Join-Path $work 'crosshair_sharp.exe'
        $runner = Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner, "@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /I`"$work`" /I`"$repo/src/shared`" /Fe:`"$exe`" /Fo:`"$work/crosshair_sharp.obj`" `"$PSScriptRoot/tests/EngineCrosshairSharpTests.cpp`"`r`n", [Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if ($LASTEXITCODE) { throw "Native crosshair sharp fixture compile failed ($flags)." }
        $redSampler = & $exe $capture red-sampler 2>&1
        if ($LASTEXITCODE -ne 1 -or ($redSampler -join "`n") -notmatch 'FAIL: reticle draw binds POINT/CLAMP/MaxLOD=0 sampler') {
            throw 'Native preimage must fail the sharp POINT sampler oracle.'
        }
        $redSnap = & $exe $capture red-snap 2>&1
        if ($LASTEXITCODE -ne 1 -or ($redSnap -join "`n") -notmatch 'FAIL: reticle quad snaps fractional projected coordinates to exact integer pixels') {
            throw 'Native preimage must fail the integer reticle snap oracle.'
        }
        Write-Host 'Preimage controls rejected by the same sharp sampler and integer snap oracles.'
        & $exe $capture
        if ($LASTEXITCODE) { throw "Native crosshair sharp fixture failed ($flags)." }
    }
} finally {
    if ((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-crosshair-sharp-*') {
        throw 'Unexpected crosshair sharp fixture cleanup path.'
    }
    Remove-Item -LiteralPath $work -Recurse -Force
}
