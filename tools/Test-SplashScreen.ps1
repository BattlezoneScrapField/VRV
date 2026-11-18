<# Executes the production splash screen rotation (src/shared/SplashScreen.cpp):
   a random splash screen, never the last one, a JPEG of the item made the
   BC7 DDS addon\Splash\intro.dds and addon\VRV Splash\intro.dds whole. With
   built splash screens
   (build\splash, from New-SplashScreens.ps1) also checks them, 1920x1080
   JPEGs, one each, and intro.dds BC7 sRGB, and compares the DLL's BC7 of the
   first with the picture through texconv's decoder (PSNR). #>
[CmdletBinding()]
param([string]$SourceRoot)
$ErrorActionPreference='Stop'
$repo=if($SourceRoot) { (Resolve-Path -LiteralPath $SourceRoot).Path } else { Split-Path $PSScriptRoot -Parent }
$vswhere=Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$vcvars=$env:VCVARS
if(-not $vcvars) { $vs=& $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath; $vcvars=Join-Path $vs 'VC\Auxiliary\Build\vcvars32.bat' }
$tempRoot=[IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work=Join-Path $tempRoot ('VRV-splash-'+[guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
Add-Type -AssemblyName System.Drawing
Add-Type -TypeDefinition @'
public static class VrvSplashCompare {
    // PSNR of two 32-bit BGRA pictures of one size over red, green and blue.
    public static double Psnr(byte[] A, byte[] B) {
        double sum = 0; long n = 0;
        for (int i = 0; i + 3 < A.Length; i += 4) for (int c = 0; c < 3; ++c) { double d = A[i + c] - B[i + c]; sum += d * d; ++n; }
        return sum == 0 ? 99.0 : 10.0 * System.Math.Log10(255.0 * 255.0 * n / sum);
    }
}
'@
function Read-Pixels([string]$Path) {
    $bitmap=New-Object Drawing.Bitmap $Path
    try {
        $data=$bitmap.LockBits((New-Object Drawing.Rectangle 0,0,$bitmap.Width,$bitmap.Height),[Drawing.Imaging.ImageLockMode]::ReadOnly,[Drawing.Imaging.PixelFormat]::Format32bppArgb)
        try { $bytes=New-Object byte[] ($data.Stride*$data.Height); [Runtime.InteropServices.Marshal]::Copy($data.Scan0,$bytes,0,$bytes.Length); return ,$bytes }
        finally { $bitmap.UnlockBits($data) }
    } finally { $bitmap.Dispose() }
}
try {
    foreach($name in 'SplashScreen.cpp','SplashScreen.h','ProfilePath.h','EditorLoad.h','AutoStart.h') { Copy-Item -LiteralPath (Join-Path $repo "src/shared/$name") -Destination $work }
    # The engine and the log are the fixture's own.
    foreach($name in 'ScriptUtils.h','VrvLog.h') { [IO.File]::WriteAllText((Join-Path $work $name),"#pragma once`r`n",[Text.Encoding]::ASCII) }
    # The fixture's pictures: 16x8 JPEGs, red, green and blue.
    $pictures=Join-Path $work 'pictures'; New-Item -ItemType Directory -Path $pictures | Out-Null
    $colours=@([Drawing.Color]::FromArgb(220,30,30),[Drawing.Color]::FromArgb(30,220,30),[Drawing.Color]::FromArgb(30,30,220))
    for($n=1; $n -le 3; $n++) {
        $bitmap=New-Object Drawing.Bitmap 16,8
        try {
            $graphics=[Drawing.Graphics]::FromImage($bitmap); $graphics.Clear($colours[$n-1]); $graphics.Dispose()
            $bitmap.Save((Join-Path $pictures ('vrv_splash{0:D2}.jpg' -f $n)),[Drawing.Imaging.ImageFormat]::Jpeg)
        } finally { $bitmap.Dispose() }
    }
    $fixture=Join-Path $PSScriptRoot 'tests/SplashScreenTests.cpp'
    $exe=Join-Path $work 'splash.exe'; $runner=Join-Path $work 'build.cmd'
    [IO.File]::WriteAllText($runner,"@echo off`r`ncall `"$vcvars`" >nul || exit /b 1`r`ncl /nologo /EHsc /W4 /WX /O2 /std:c++17 /MT /I`"$work`" /Fe:`"$exe`" /Fo:`"$work\splash.obj`" `"$fixture`"`r`n",[Text.Encoding]::ASCII)
    & $env:ComSpec /d /c $runner
    if($LASTEXITCODE) { throw 'Splash screen fixture did not compile.' }
    & $exe $pictures
    if($LASTEXITCODE) { throw 'Splash screen fixture failed.' }
    # Every DLL rotates it once at mission start, the startup preparation too.
    $base=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/DllBase.cpp'))
    if(-not $base.Contains('splash=std::make_unique<SplashRotation>();') -or -not $base.Contains('missionStart.FirstTurn();')) { throw 'DllBase.cpp no longer rotates the splash screen at mission start.' }
    $prepare=[IO.File]::ReadAllText((Join-Path $repo 'src/shared/MapPreparation.cpp'))
    if(-not $prepare.Contains('SplashRotation splash;')) { throw 'The startup preparation no longer rotates the splash screen.' }
    $build=[IO.File]::ReadAllText((Join-Path $repo 'build.cmd'))
    if(([regex]::Matches($build,'shared\\DllBase\.cpp shared\\SplashScreen\.cpp')).Count -ne 5) { throw 'Every DLL must build SplashScreen.cpp beside DllBase.cpp.' }
    # The hot folder (T-652, Import-SplashScreens.ps1): new art of any name and
    # size becomes SplashScreenN.jpg within 1920x1080, the original goes to
    # _originals with its SOURCES.md line; finished pictures stay as they are.
    $hot=Join-Path $work 'hot'; New-Item -ItemType Directory -Path $hot | Out-Null
    function New-Art([string]$Path,[int]$W,[int]$H,$Format) {
        $bitmap=New-Object Drawing.Bitmap $W,$H
        try {
            $graphics=[Drawing.Graphics]::FromImage($bitmap)
            $brush=New-Object Drawing.Drawing2D.LinearGradientBrush ((New-Object Drawing.Rectangle 0,0,$W,$H),[Drawing.Color]::FromArgb(20,40,120),[Drawing.Color]::FromArgb(230,180,60),30.0)
            $graphics.FillRectangle($brush,0,0,$W,$H); $brush.Dispose(); $graphics.Dispose()
            $bitmap.Save($Path,$Format)
        } finally { $bitmap.Dispose() }
    }
    New-Art (Join-Path $hot 'big.png') 2400 1200 ([Drawing.Imaging.ImageFormat]::Png)
    New-Art (Join-Path $hot 'odd name.jpg') 800 450 ([Drawing.Imaging.ImageFormat]::Jpeg)
    New-Art (Join-Path $hot 'SplashScreen3.jpg') 640 360 ([Drawing.Imaging.ImageFormat]::Jpeg)
    New-Art (Join-Path $hot 'SplashScreen5.png') 100 50 ([Drawing.Imaging.ImageFormat]::Png)
    [IO.File]::WriteAllBytes((Join-Path $hot 'broken.png'),[byte[]](1..64))
    $past=[DateTime]::UtcNow.AddMinutes(-1)
    Get-ChildItem -LiteralPath $hot -File | ForEach-Object { $_.LastWriteTimeUtc=$past }
    New-Art (Join-Path $hot 'fresh.png') 300 200 ([Drawing.Imaging.ImageFormat]::Png)
    $kept=(Get-FileHash -LiteralPath (Join-Path $hot 'SplashScreen3.jpg')).Hash
    $renamed=(Get-FileHash -LiteralPath (Join-Path $hot 'odd name.jpg')).Hash
    $import=Join-Path $PSScriptRoot 'Import-SplashScreens.ps1'
    $done=@(& $import -Root $hot -WarningVariable warned 3>$null)
    $got=($done | Sort-Object Output | ForEach-Object { '{0}>{1}:{2}x{3}:{4}' -f $_.Source,$_.Output,$_.Width,$_.Height,$_.Action }) -join ' '
    if($got -ne 'SplashScreen3.jpg>SplashScreen3.jpg:640x360:listed SplashScreen5.png>SplashScreen5.jpg:100x50:made big.png>SplashScreen6.jpg:1920x960:made odd name.jpg>SplashScreen7.jpg:800x450:renamed') { throw "The hot folder imported: $got" }
    if(-not ($warned -match 'broken\.png')) { throw 'The hot folder did not report broken.png.' }
    if((Get-FileHash -LiteralPath (Join-Path $hot 'SplashScreen3.jpg')).Hash -ne $kept) { throw 'The hot folder changed a finished SplashScreen3.jpg.' }
    if((Get-FileHash -LiteralPath (Join-Path $hot 'SplashScreen7.jpg')).Hash -ne $renamed) { throw 'The hot folder re-encoded a JPEG it only had to rename.' }
    foreach($name in 'big.png','odd name.jpg','SplashScreen5.png') { if(-not (Test-Path -LiteralPath (Join-Path $hot "_originals/$name"))) { throw "The original $name is not in _originals." } }
    foreach($name in 'fresh.png','broken.png') { if(-not (Test-Path -LiteralPath (Join-Path $hot $name))) { throw "The hot folder took $name." } }
    $notes=[IO.File]::ReadAllText((Join-Path $hot 'SOURCES.md'))
    $want='- `SplashScreen3.jpg` (640x360): SplashScreen3.jpg','- `SplashScreen5.jpg` (100x50): SplashScreen5.png','- `SplashScreen6.jpg` (1920x960): big.png','- `SplashScreen7.jpg` (800x450): odd name.jpg'
    if($notes -ne (($want -join "`n")+"`n")) { throw "SOURCES.md of the hot folder: $notes" }
    # Visually lossless: the JPEG against the same scaling kept in memory.
    $art=[Drawing.Image]::FromFile((Join-Path $hot '_originals/big.png'))
    try {
        $reference=New-Object Drawing.Bitmap 1920,960,([Drawing.Imaging.PixelFormat]::Format24bppRgb)
        $graphics=[Drawing.Graphics]::FromImage($reference)
        $graphics.InterpolationMode=[Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
        $graphics.PixelOffsetMode=[Drawing.Drawing2D.PixelOffsetMode]::HighQuality
        $edges=New-Object Drawing.Imaging.ImageAttributes; $edges.SetWrapMode([Drawing.Drawing2D.WrapMode]::TileFlipXY)
        $graphics.DrawImage($art,(New-Object Drawing.Rectangle 0,0,1920,960),0,0,$art.Width,$art.Height,[Drawing.GraphicsUnit]::Pixel,$edges); $graphics.Dispose()
        $reference.Save((Join-Path $work 'reference.png'),[Drawing.Imaging.ImageFormat]::Png); $reference.Dispose()
    } finally { $art.Dispose() }
    $quality=[VrvSplashCompare]::Psnr((Read-Pixels (Join-Path $work 'reference.png')),(Read-Pixels (Join-Path $hot 'SplashScreen6.jpg')))
    if($quality -lt 40.0) { throw ('The hot folder JPEG is {0:N1} dB against its scaling.' -f $quality) }
    # Again, with every file settled: nothing more to do.
    Remove-Item -LiteralPath (Join-Path $hot 'fresh.png')
    Get-ChildItem -LiteralPath $hot -File | ForEach-Object { $_.LastWriteTimeUtc=$past }
    $again=@(& $import -Root $hot 3>$null)
    if($again.Count) { throw "A second hot folder run imported $(@($again.Source) -join ', ') again." }
    Write-Host ('PASS: the splash hot folder makes new art SplashScreenN.jpg ({0:N1} dB), renames, keeps finished ones, waits for fresh and broken files.' -f $quality)
    $built=Join-Path $repo 'build/splash'
    if(Test-Path -LiteralPath (Join-Path $built 'intro.dds')) {
        $files=@(Get-ChildItem -LiteralPath $built -File -Filter 'vrv_splash*.jpg')
        $sources=@(Get-ChildItem -LiteralPath (Join-Path $repo 'splashscreen') -File | Where-Object { $_.Name -match '^SplashScreen\d+\.jpg$' })
        if($files.Count -ne $sources.Count) { throw "build\splash has $($files.Count) JPEGs for $($sources.Count) splash screens: run tools\New-SplashScreens.ps1." }
        foreach($file in $files) {
            $image=[Drawing.Image]::FromFile($file.FullName)
            try { if($image.Width -ne 1920 -or $image.Height -ne 1080) { throw "$($file.Name) is not 1920x1080." } } finally { $image.Dispose() }
        }
        $bytes=[IO.File]::ReadAllBytes((Join-Path $built 'intro.dds'))
        if($bytes.Length -ne 2073748 -or [BitConverter]::ToUInt32($bytes,128) -ne 99 -or [BitConverter]::ToUInt32($bytes,16) -ne 1920 -or [BitConverter]::ToUInt32($bytes,12) -ne 1080) {
            throw 'intro.dds is not a 1920x1080 BC7 sRGB splash screen.'
        }
        $texconv=Join-Path $repo 'tools\DirectXTex\texconv.exe'
        if(Test-Path -LiteralPath $texconv) {
            # The DLL's BC7 and texconv's, each read back by texconv.
            $first=Join-Path $built 'vrv_splash01.jpg'
            $timer=[Diagnostics.Stopwatch]::StartNew()
            & $exe --encode $first (Join-Path $work 'dll.dds')
            if($LASTEXITCODE) { throw 'The DLL made no DDS of vrv_splash01.jpg.' }
            $made=$timer.Elapsed.TotalMilliseconds
            & $texconv -nologo -y -ft png -f R8G8B8A8_UNORM_SRGB -o $work (Join-Path $work 'dll.dds') | Out-Null
            Copy-Item -LiteralPath $first -Destination (Join-Path $work 'texconv.jpg')
            & $texconv -nologo -y -f BC7_UNORM_SRGB -srgb -m 1 -o $work (Join-Path $work 'texconv.jpg') | Out-Null
            & $texconv -nologo -y -ft png -f R8G8B8A8_UNORM_SRGB -o $work (Join-Path $work 'texconv.dds') | Out-Null
            $source=Read-Pixels $first
            $ours=[VrvSplashCompare]::Psnr($source,(Read-Pixels (Join-Path $work 'dll.png')))
            $theirs=[VrvSplashCompare]::Psnr($source,(Read-Pixels (Join-Path $work 'texconv.png')))
            if($ours -lt 38.0) { throw ('The DLL''s BC7 of vrv_splash01.jpg is {0:N1} dB against the picture (texconv {1:N1} dB).' -f $ours,$theirs) }
            Write-Host ('PASS: the DLL''s BC7 of vrv_splash01.jpg: {0:N1} dB (texconv {1:N1} dB), made in {2:N0} ms.' -f $ours,$theirs,$made)
        }
        Write-Host "PASS: $($files.Count) built splash screens are 1920x1080 JPEGs, intro.dds BC7 sRGB."
    }
} finally {
    if((Split-Path $work -Parent) -ine $tempRoot -or (Split-Path $work -Leaf) -notlike 'VRV-splash-*') { throw 'Unexpected fixture cleanup path.' }
    Remove-Item -LiteralPath $work -Recurse -Force
}
