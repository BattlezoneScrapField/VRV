[CmdletBinding()]
param()
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
Add-Type -AssemblyName System.Drawing
# Both main screens are the owner's pictures: the VRV one (T-792) and the
# Blackout one (T-796), converted pixel for pixel.
# SHA256.HashData is absent on Windows PowerShell 5.1 (the declared suite's
# runner); Create/ComputeHash works on 5.1 and 7 alike.
function Hash-Bytes([byte[]]$Bytes) {
    $sha=[Security.Cryptography.SHA256]::Create()
    try { [BitConverter]::ToString($sha.ComputeHash($Bytes)).Replace('-','').ToLowerInvariant() } finally { $sha.Dispose() }
}
function Test-Wallpaper([string]$Source,[string]$Asset,[string]$Hash,[string]$Label) {
    $source=Join-Path $repo $Source
    if((Get-FileHash -LiteralPath $source).Hash -ine $Hash){throw "Supplied $Label source image changed"}
    $bitmap=[Drawing.Bitmap]::FromFile($source)
    try {
        $rect=[Drawing.Rectangle]::new(0,0,$bitmap.Width,$bitmap.Height)
        $locked=$bitmap.LockBits($rect,[Drawing.Imaging.ImageLockMode]::ReadOnly,[Drawing.Imaging.PixelFormat]::Format32bppArgb)
        try {
            if($locked.Stride -ne $bitmap.Width*4){throw 'Unexpected source stride'}
            $expected=[byte[]]::new($bitmap.Width*$bitmap.Height*4)
            [Runtime.InteropServices.Marshal]::Copy($locked.Scan0,$expected,0,$expected.Length)
        } finally {$bitmap.UnlockBits($locked)}
        $tga=[IO.File]::ReadAllBytes((Join-Path $repo $Asset))
        if($tga.Length -ne 18+$expected.Length -or $tga[2] -ne 2 -or $tga[16] -ne 32 -or $tga[17] -ne 40 -or
           [BitConverter]::ToUInt16($tga,12) -ne $bitmap.Width -or [BitConverter]::ToUInt16($tga,14) -ne $bitmap.Height){throw "$Label TGA format or dimensions changed"}
        $pixels=[byte[]]::new($expected.Length);[Array]::Copy($tga,18,$pixels,0,$pixels.Length)
        $wanted=Hash-Bytes $expected
        if((Hash-Bytes $pixels) -ne $wanted){throw "$Label pixels differ from supplied image"}
        $pixels[0]=$pixels[0] -bxor 1
        if((Hash-Bytes $pixels) -eq $wanted){throw 'Changed-pixel red control was not detected'}
    } finally {$bitmap.Dispose()}
}
Test-Wallpaper 'media/SAIPELION_DUET3.png' 'mod/Data/UI/vrv_ui_main.tga' '6917c03c6b0e8db67e5e07518b38c3f97b091933957a84e3dc241ff7187ee554' 'VRV main-menu'
Test-Wallpaper 'media/SAIPELION_DUET2.png' 'mod/Data/UI/vrv_ui_black.tga' 'b6d26f7192df81af45101edb7e96b827d06d4990760b6ac67441f8a5e912a003' 'Blackout main-menu'
$plain=[IO.File]::ReadAllBytes((Join-Path $repo 'mod/Data/UI/vrv_ui_plain.tga'))
if($plain.Length -ne 18+64*64*4 -or $plain[2] -ne 2 -or $plain[16] -ne 32 -or $plain[17] -ne 40){throw 'Ordinary background format changed'}
for($i=18;$i -lt $plain.Length;$i+=4) {
    if($plain[$i] -ne 31 -or $plain[$i+1] -ne 50 -or $plain[$i+2] -ne 67 -or $plain[$i+3] -ne 255){throw 'Ordinary background is not solid #43321F'}
}
$fixture=Join-Path ([IO.Path]::GetTempPath()) ('VRV-ui-alias-'+[guid]::NewGuid().ToString('N'))
try {
    $native=Join-Path $fixture 'native';$output=Join-Path $fixture 'output'
    New-Item -ItemType Directory -Path $native,$output -Force | Out-Null
    [IO.File]::WriteAllText((Join-Path $native 'login.cfg'),'Cmd("shell.background login.tga");')
    [IO.File]::WriteAllText((Join-Path $native 'options.cfg'),'Cmd("shell.background options.tga stars.tga");')
    # Both main screens arrive from the reviewed inventory, as the item builder
    # does when it runs without a media folder.
    foreach($kept in 'vrv_ui_main.tga','vrv_ui_black.tga') {
        Copy-Item -LiteralPath (Join-Path $repo "mod/Data/UI/$kept") -Destination $output
    }
    & (Join-Path $PSScriptRoot 'New-UiAssets.ps1') -OutDir $output -Source $native -KeepMain | Out-Null
    $flatHash=(Get-FileHash -LiteralPath (Join-Path $output 'vrv_ui_plain.tga')).Hash
    foreach($kept in 'vrv_ui_main.tga','vrv_ui_black.tga') {
        if((Get-FileHash -LiteralPath (Join-Path $output $kept)).Hash -ne (Get-FileHash -LiteralPath (Join-Path $repo "mod/Data/UI/$kept")).Hash){throw "Reviewed $kept was rewritten while it was kept"}
    }
    $missing=Join-Path $fixture 'missing';New-Item -ItemType Directory -Path $missing -Force | Out-Null
    Copy-Item -LiteralPath (Join-Path $repo 'mod/Data/UI/vrv_ui_main.tga') -Destination $missing
    $refused=$false
    try {& (Join-Path $PSScriptRoot 'New-UiAssets.ps1') -OutDir $missing -KeepMain | Out-Null} catch {$refused=$true}
    if(-not $refused){throw 'Kept main images without the Blackout asset were accepted'}
    foreach($alias in 'login.tga','options.tga','stars.tga') {
        if(-not(Test-Path -LiteralPath (Join-Path $output $alias))){throw "Native background alias missing: $alias"}
        if((Get-FileHash -LiteralPath (Join-Path $output $alias)).Hash -ne $flatHash){throw "Native background alias is not solid: $alias"}
    }
} finally {
    $safe=[IO.Path]::GetFullPath($fixture)
    if((Split-Path $safe -Parent) -ine ([IO.Path]::GetTempPath().TrimEnd('\')) -or (Split-Path $safe -Leaf) -notlike 'VRV-ui-alias-*'){throw 'Unexpected UI fixture cleanup path'}
    if(Test-Path -LiteralPath $safe){Remove-Item -LiteralPath $safe -Recurse -Force}
}
Write-Output 'PASS: exact pixels of both supplied main-menu images, 4096 #43321F pixels, native TGA headers, changed-pixel red control, single/dual native background aliases, kept main screens and the refused missing Blackout asset.'
