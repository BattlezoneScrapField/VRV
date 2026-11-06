<#
.SYNOPSIS
Builds the pictures of the VRV Extras page's cards (T-495) from vacuum34's
own Workshop previews.

.DESCRIPTION
The page shows each of vacuum34's mods VRV carries as a card with its
picture: the preview the owner made for the mod's Workshop page (the
item's prev1.png, mod.png or thumbnail), from the owner's folder
___vacuum34 (extras\FOLDER.md). Each becomes extras\previews\<key>.png,
256 x 256 (a part of it cut out first where the card wants one, on black
where it is not square), kept as the source of VRV's copy, and
mod\Data\Previews\vrv_preview_<key>.dds for the page: BC7 sRGB with every
mip (texconv from tools\DirectXTex), the game draws it at about 90 units.
Without the owner's folder the kept PNGs make the DDS again.

Output: extras\previews\<key>.png, mod\Data\Previews\vrv_preview_<key>.dds.
#>
[CmdletBinding()]
Param([string]$From = 'V:\___VAC\_BATTLEZONE\___vacuum34', [string]$OutDir, [string]$TexConv)
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
if (-not $OutDir) { $OutDir = Join-Path $repo 'mod\Data\Previews' }
if (-not $TexConv) { $TexConv = Join-Path $PSScriptRoot 'DirectXTex\texconv.exe' }
if (-not (Test-Path -LiteralPath $TexConv)) { throw "texconv not found: $TexConv" }
$kept = Join-Path $repo 'extras\previews'
$Size = 256

# The cards' pictures: the key (vrv_preview_<key>.dds), the preview in the
# owner's folder, and the part of it the card shows (x, y, width, height;
# none: the whole picture).
$Previews = @(
	[pscustomobject]@{ Key = 'bzui'; Source = 'BZ1 User Interface\mod.png' }
	[pscustomobject]@{ Key = 'mirrored'; Source = 'Mirrored UI\prev1.png' }
	[pscustomobject]@{ Key = 'gauge'; Source = 'Horizontal Gauge\prev1.png' }
	[pscustomobject]@{ Key = 'cursor'; Source = 'Basic Cursor\prev1.png' }
	[pscustomobject]@{ Key = 'blackout'; Source = 'Blackout Background\prev1.png' }
	[pscustomobject]@{ Key = 'grey_icons'; Source = 'Grey Group Icons\prev1.png' }
	[pscustomobject]@{ Key = 'old_icons'; Source = 'Old Icons\prev1.png' }
	[pscustomobject]@{ Key = 'old_icons_grey'; Source = 'Old Icons Grey\prev1.png' }
	[pscustomobject]@{ Key = 'less_sound'; Source = 'Less Sound\thumbnail.png' }
	[pscustomobject]@{ Key = 'grey_radar'; Source = 'Grey Radar\prev1.png' }
	[pscustomobject]@{ Key = 'bz1_radar'; Source = 'BZ1 Radar\mod.png' }
	[pscustomobject]@{ Key = 'no_chat'; Source = 'NO CHAT\thumb_web.png' }
	[pscustomobject]@{ Key = 'no_chat_stats'; Source = 'NO CHAT&STATS\thumb_lossy.png' }
	# The crosshair pack's sheet of reticles, its first six columns.
	[pscustomobject]@{ Key = 'crosshair'; Source = '_CROSHAIRING\crosshairs\preview.png'; Part = @(0, 0, 577, 577) }
	# The map pack's first two maps of each row, with their names.
	[pscustomobject]@{ Key = 'maps'; Source = '_MAPPACK1\mappack_v1.png'; Part = @(0, 0, 512, 600) }
	# VRV's own drawing (tools\New-Bz2EffectsPreview.py, T-663): the kept PNG is the source.
	[pscustomobject]@{ Key = 'bz2_effects'; Own = $true }
)

Add-Type -AssemblyName System.Drawing
New-Item -ItemType Directory -Force -Path $kept, $OutDir | Out-Null
$work = Join-Path ([IO.Path]::GetTempPath()) ("vrv-previews-" + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Force -Path $work | Out-Null
try {
	$haveFolder = Test-Path -LiteralPath $From
	foreach ($p in $Previews) {
		$png = Join-Path $kept "$($p.Key).png"
		if ($haveFolder -and -not $p.Own) {
			$source = Join-Path $From $p.Source
			if (-not (Test-Path -LiteralPath $source)) { throw "preview not found: $source" }
			$image = [Drawing.Image]::FromFile($source)
			try {
				$part = if ($p.Part) { $p.Part } else { @(0, 0, $image.Width, $image.Height) }
				if ($part[0] + $part[2] -gt $image.Width -or $part[1] + $part[3] -gt $image.Height) { throw "$($p.Source): the part is outside the picture" }
				# The part fitted into the square, on black.
				$scale = $Size / [math]::Max($part[2], $part[3])
				$w = [int][math]::Round($part[2] * $scale); $h = [int][math]::Round($part[3] * $scale)
				$square = [Drawing.Bitmap]::new($Size, $Size, [Drawing.Imaging.PixelFormat]::Format32bppArgb)
				$g = [Drawing.Graphics]::FromImage($square)
				try {
					$g.Clear([Drawing.Color]::Black)
					$g.InterpolationMode = [Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
					$g.PixelOffsetMode = [Drawing.Drawing2D.PixelOffsetMode]::HighQuality
					$g.CompositingQuality = [Drawing.Drawing2D.CompositingQuality]::HighQuality
					$attributes = [Drawing.Imaging.ImageAttributes]::new()
					$attributes.SetWrapMode([Drawing.Drawing2D.WrapMode]::TileFlipXY)
					$to = [Drawing.Rectangle]::new([int](($Size - $w) / 2), [int](($Size - $h) / 2), $w, $h)
					$g.DrawImage($image, $to, $part[0], $part[1], $part[2], $part[3], [Drawing.GraphicsUnit]::Pixel, $attributes)
				} finally { $g.Dispose() }
				$square.Save($png, [Drawing.Imaging.ImageFormat]::Png)
				$square.Dispose()
			} finally { $image.Dispose() }
		} elseif (-not (Test-Path -LiteralPath $png)) { throw "neither $From nor $png" }
		# The PNG's bytes are sRGB, the DDS keeps them so (-srgb: no conversion).
		Copy-Item -LiteralPath $png -Destination (Join-Path $work "vrv_preview_$($p.Key).png") -Force
		& $TexConv -nologo -y -ft dds -f BC7_UNORM_SRGB -srgb -m 0 -o $work (Join-Path $work "vrv_preview_$($p.Key).png") | Out-Null
		if ($LASTEXITCODE) { throw "texconv failed on $($p.Key)" }
		Copy-Item -LiteralPath (Join-Path $work "vrv_preview_$($p.Key).dds") -Destination (Join-Path $OutDir "vrv_preview_$($p.Key).dds") -Force
	}
	# Only the cards' pictures stay in the folder.
	$keys = @($Previews | ForEach-Object { "vrv_preview_$($_.Key).dds" })
	Get-ChildItem -LiteralPath $OutDir -File | Where-Object { $keys -notcontains $_.Name } | Remove-Item
	Get-ChildItem -LiteralPath $kept -File | Where-Object { @($Previews | ForEach-Object { "$($_.Key).png" }) -notcontains $_.Name } | Remove-Item
	"Previews: $($Previews.Count) in $OutDir ($(if ($haveFolder) { 'from ' + $From } else { 'from the kept PNGs' }))"
} finally {
	Remove-Item -LiteralPath $work -Recurse -Force -ErrorAction SilentlyContinue
}
