<# Build the SAIPELION loading atlas from the supplied PNG sequence.
   Fully transparent frames are skipped so the emblem does not flash out.
   The newest delivery is animate/SAIPELION_LOADING_*.png; the older
   SAIPEN2_PREV_*.png sequence is accepted as a fallback. A frame keeps its
   aspect ratio inside the rectangular tile, centred, so the portrait emblem
   with its caption is not squashed and no part of it is cropped. The tile is
   128 x 160 and the atlas 2048 x 2560, matching src/shared/LoadingAnimation.h. #>
[CmdletBinding()]
param()

$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing
$repo = Split-Path $PSScriptRoot -Parent
$source = Join-Path $repo 'media/saipelion/animate'
$output = Join-Path $repo 'mod/Data/UI'
$texconv = Join-Path $PSScriptRoot 'DirectXTex/texconv.exe'
$temp = Join-Path ([IO.Path]::GetTempPath()) ("vrv_load_saipelion_" + [guid]::NewGuid() + '.png')
$tileWidth = 128
$tileHeight = 160
$sideWidth = $tileWidth - 2
$sideHeight = $tileHeight - 2
$columns = 16
$frames = 244
$rows = [int][Math]::Ceiling($frames / $columns)

function Test-VisibleFrame([Drawing.Bitmap]$Frame) {
    if ($Frame.GetPixel($Frame.Width -shr 1, $Frame.Height -shr 1).A) { return $true }
    for ($y = 0; $y -lt $Frame.Height; $y++) {
        for ($x = 0; $x -lt $Frame.Width; $x++) {
            if ($Frame.GetPixel($x, $y).A) { return $true }
        }
    }
    return $false
}

$all = @()
foreach ($pattern in 'SAIPELION_LOADING_*.png', 'SAIPEN2_PREV_*.png') {
    $all = @(Get-ChildItem -LiteralPath $source -Filter $pattern -File | Sort-Object Name)
    if ($all.Count -ge $frames) { break }
}
if ($all.Count -lt $frames) { throw "Not enough loading frames in $source (found $($all.Count), need $frames visible frames)." }

$first = [Drawing.Image]::FromFile($all[0].FullName)
try { $sourceWidth = $first.Width; $sourceHeight = $first.Height } finally { $first.Dispose() }
$scale = [Math]::Min($sideWidth / $sourceWidth, $sideHeight / $sourceHeight)
$drawWidth = [int][Math]::Round($sourceWidth * $scale)
$drawHeight = [int][Math]::Round($sourceHeight * $scale)
$insetX = [int][Math]::Floor(($sideWidth - $drawWidth) / 2)
$insetY = [int][Math]::Floor(($sideHeight - $drawHeight) / 2)

$atlas = [Drawing.Bitmap]::new($columns * $tileWidth, $rows * $tileHeight, [Drawing.Imaging.PixelFormat]::Format32bppArgb)
try {
    $canvas = [Drawing.Graphics]::FromImage($atlas)
    try {
        $canvas.CompositingMode = [Drawing.Drawing2D.CompositingMode]::SourceCopy
        $canvas.InterpolationMode = [Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
        $canvas.PixelOffsetMode = [Drawing.Drawing2D.PixelOffsetMode]::HighQuality
        $i = 0
        foreach ($file in $all) {
            if ($i -eq $frames) { break }
            $frame = [Drawing.Bitmap]::new($file.FullName)
            try {
                if (-not (Test-VisibleFrame $frame)) { continue }
                $x = ($i % $columns) * $tileWidth + 1 + $insetX
                $y = [int][Math]::Floor($i / $columns) * $tileHeight + 1 + $insetY
                $canvas.DrawImage($frame, $x, $y, $drawWidth, $drawHeight)
                $i++
            } finally {
                $frame.Dispose()
            }
        }
        if ($i -ne $frames) { throw "Not enough visible frames in $source (found $i, need $frames)." }
    } finally {
        $canvas.Dispose()
    }
    $atlas.Save($temp, [Drawing.Imaging.ImageFormat]::Png)
    # Both the game and Windows Imaging Component can decode BC3 alpha.
    & $texconv -nologo -y -f BC3_UNORM -m 1 -o ([IO.Path]::GetTempPath()) $temp
    if ($LASTEXITCODE) { throw "texconv failed ($LASTEXITCODE)." }
    $dds = [IO.Path]::ChangeExtension($temp, '.dds')
    $bytes = [IO.File]::ReadAllBytes($dds)
    $magic = [Text.Encoding]::ASCII.GetString($bytes, 0, 4)
    $height = [BitConverter]::ToInt32($bytes, 12)
    $width = [BitConverter]::ToInt32($bytes, 16)
    $fourCC = [Text.Encoding]::ASCII.GetString($bytes, 84, 4)
    $expectedWidth = $columns * $tileWidth
    $expectedHeight = $rows * $tileHeight
    if ($magic -ne 'DDS ' -or $fourCC -ne 'DXT5' -or $width -ne $expectedWidth -or $height -ne $expectedHeight) {
        throw "Unexpected atlas $($magic.Trim()) ${width}x${height} $fourCC (expected DDS ${expectedWidth}x${expectedHeight} DXT5)."
    }
    Copy-Item -LiteralPath $dds -Destination (Join-Path $output 'vrv_load_saipelion.dds') -Force
} finally {
    $atlas.Dispose()
    foreach ($file in $temp, ([IO.Path]::ChangeExtension($temp, '.dds'))) {
        if (Test-Path -LiteralPath $file) { Remove-Item -LiteralPath $file }
    }
}
