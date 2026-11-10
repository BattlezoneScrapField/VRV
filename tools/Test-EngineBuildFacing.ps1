<# Execute the production building-preview facing hook against the public 2.0.185
   call sites: the live capture when present (proved byte-identical to the
   frozen profile), otherwise the embedded profile, so clean checkouts build. #>
[CmdletBinding()]
param([switch]$Embedded)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-build-facing-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    $vcvars=$env:VCVARS
    if(-not $vcvars) {
        $vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
        $vs=& $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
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
        $exe=Join-Path $work 'scrap.exe';$runner=Join-Path $work 'build.cmd'
        [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /std:c++17 $flags /Fe:`"$exe`" /Fo:`"$work/scrap.obj`" `"$PSScriptRoot/tests/EngineBuildFacingTests.cpp`"`r`n",[Text.Encoding]::ASCII)
        & $env:ComSpec /d /c $runner
        if($LASTEXITCODE){throw "Native building-facing fixture compile failed ($flags)."}
        # With a capture, the frozen profile is exercised as well, so a clean
        # checkout runs exactly what this machine has proven.
        foreach($source in @($capture,'embedded' | Select-Object -Unique)) {
            & $exe $source
            if($LASTEXITCODE){throw "Native building-facing fixture failed ($flags, $(if($source -eq 'embedded'){'embedded'}else{'capture'}))."}
        }
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-build-facing-*'){throw 'Unexpected fixture cleanup path.'}
    Remove-Item -LiteralPath $work -Recurse -Force
}
