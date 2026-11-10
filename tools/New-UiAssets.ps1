<# Convert the supplied main-menu images without changing their pixels and
   make the owner's solid ordinary background. The VRV main screen shows
   media/SAIPELION_DUET3.png (#43321F with the wordmark); Blackout Background
   shows media/SAIPELION_DUET2.png (the same art on black). Stock assets are
   never copied. #>
[CmdletBinding()]
param([string]$OutDir, [string[]]$Source, [switch]$KeepMain)
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
if(-not $OutDir){$OutDir=Join-Path $repo 'mod/Data/UI'}
New-Item -ItemType Directory -Path $OutDir -Force | Out-Null
Add-Type -AssemblyName System.Drawing
function Write-Tga([Drawing.Bitmap]$Bitmap,[string]$Path) {
    $rect=[Drawing.Rectangle]::new(0,0,$Bitmap.Width,$Bitmap.Height)
    $pixels=$Bitmap.LockBits($rect,[Drawing.Imaging.ImageLockMode]::ReadOnly,[Drawing.Imaging.PixelFormat]::Format32bppArgb)
    $file=[IO.File]::Create($Path)
    try {
        $header=[byte[]]::new(18);$header[2]=2;$header[16]=32;$header[17]=40
        [BitConverter]::GetBytes([uint16]$Bitmap.Width).CopyTo($header,12)
        [BitConverter]::GetBytes([uint16]$Bitmap.Height).CopyTo($header,14)
        $file.Write($header,0,18)
        $row=[byte[]]::new($Bitmap.Width*4)
        for($y=0;$y -lt $Bitmap.Height;$y++) {
            [Runtime.InteropServices.Marshal]::Copy([IntPtr]::Add($pixels.Scan0,$y*$pixels.Stride),$row,0,$row.Length)
            $file.Write($row,0,$row.Length)
        }
    } finally {$file.Dispose();$Bitmap.UnlockBits($pixels)}
}
$mainPath=Join-Path $OutDir 'vrv_ui_main.tga'
if(-not $KeepMain) {
    $original=[Drawing.Bitmap]::FromFile((Join-Path $repo 'media/SAIPELION_DUET3.png'))
    try {Write-Tga $original $mainPath} finally {$original.Dispose()}
} elseif(-not (Test-Path -LiteralPath $mainPath -PathType Leaf)) {throw 'Reviewed main-menu asset is missing'}
# Blackout Background's main screen (VrvExtras, UiStyle.h): the same art on
# black. -KeepMain ships the reviewed copy from the inventory like the VRV
# main image, so a builder fixture needs no media folder; otherwise it is
# converted from media every run and the packaged copy cannot drift.
$blackPath=Join-Path $OutDir 'vrv_ui_black.tga'
if($KeepMain) {
    if(-not (Test-Path -LiteralPath $blackPath -PathType Leaf)) {throw 'Reviewed Blackout main-menu asset is missing'}
} else {
    $black=[Drawing.Bitmap]::FromFile((Join-Path $repo 'media/SAIPELION_DUET2.png'))
    try {Write-Tga $black $blackPath} finally {$black.Dispose()}
}
$plain=[Drawing.Bitmap]::new(64,64,[Drawing.Imaging.PixelFormat]::Format32bppArgb)
$paint=[Drawing.Graphics]::FromImage($plain)
try {
    $paint.Clear([Drawing.Color]::FromArgb(255,67,50,31))
    Write-Tga $plain (Join-Path $OutDir 'vrv_ui_plain.tga')
} finally {$paint.Dispose();$plain.Dispose()}
if($Source) {
    # Background commands in native pages can run before the startup mission.
    # Their old names also resolve to our solid colour from the first frame.
    $names=[Collections.Generic.HashSet[string]]::new([StringComparer]::OrdinalIgnoreCase)
    foreach($root in $Source) {foreach($cfg in Get-ChildItem -LiteralPath $root -Recurse -File -Filter '*.cfg') {
        foreach($m in [regex]::Matches([IO.File]::ReadAllText($cfg.FullName),'shell\.background[ \t]+([a-zA-Z0-9_.-]+\.tga)(?:[ \t]+([a-zA-Z0-9_.-]+\.tga))?')) {
            foreach($i in 1,2){if($m.Groups[$i].Success){[void]$names.Add($m.Groups[$i].Value)}}
        }
    }}
    foreach($name in $names) {
        if($name -in @('vrv_ui_main.tga','vrv_ui_plain.tga')){continue}
        Copy-Item -LiteralPath (Join-Path $OutDir 'vrv_ui_plain.tga') -Destination (Join-Path $OutDir $name)
    }
}
Write-Output 'UI assets: supplied main images (VRV, Blackout) and solid #43321F backgrounds.'
