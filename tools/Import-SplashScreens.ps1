<# The splash screen hot folder (T-652). A picture dropped into splashscreen\
   under any name (png, jpg, jpeg, bmp, gif, tif, tiff) becomes a
   SplashScreenN.jpg like the others, following SOURCES.md:
   - at most 1920x1080, scaled down to fit (never up), aspect kept;
   - JPEG quality 95;
   - the original is moved to the Git-ignored splashscreen\_originals\, and
     its line goes into SOURCES.md.
   A picture already in that form stays as it is: a SplashScreenN.jpg within
   1920x1080 of at most 1.5 MB (one SOURCES.md does not list yet gets its
   line, the file itself as the source). A JPEG of another name, within 1920x1080 and
   at most 1.5 MB, is only renamed, its bytes kept. N keeps the number of a
   SplashScreenN name, otherwise it is the next free one. A file written in
   the last -SettleSeconds, or one that does not open, waits for the next
   run. New-SplashScreens.ps1 runs this first, so every build takes in new
   art. Returns one object for each picture imported. #>
[CmdletBinding()]
param(
	[string]$Root,
	[int]$SettleSeconds = 10
)
$ErrorActionPreference = 'Stop'
if (-not $Root) { $Root = Join-Path (Split-Path $PSScriptRoot -Parent) 'splashscreen' }
if (-not (Test-Path -LiteralPath $Root -PathType Container)) { return }
$Root = (Resolve-Path -LiteralPath $Root).Path
$maxWidth = 1920; $maxHeight = 1080; $quality = 95; $keepBytes = 1.5MB
$originals = Join-Path $Root '_originals'
$sourcesMd = Join-Path $Root 'SOURCES.md'
Add-Type -AssemblyName System.Drawing

$pictures = @(Get-ChildItem -LiteralPath $Root -File | Where-Object { $_.Extension -match '^\.(png|jpe?g|bmp|gif|tiff?)$' })
$taken = @{}
foreach ($p in $pictures) { if ($p.BaseName -match '^SplashScreen(\d+)$') { $taken[[int]$Matches[1]] = $true } }
$next = 1 + ($taken.Keys | Measure-Object -Maximum).Maximum
function Get-Free {
	while ($taken.ContainsKey($script:next)) { $script:next++ }
	$n = $script:next; $taken[$n] = $true; $script:next++; $n
}
function Read-Picture([string]$Path) {
	# Through a copy in memory: the file stays free to move.
	$bytes = [IO.File]::ReadAllBytes($Path)
	$stream = [IO.MemoryStream]::new($bytes)
	$image = [Drawing.Image]::FromStream($stream, $true, $true)
	# A camera's turn (EXIF 0x0112) as the picture is seen.
	if ($image.PropertyIdList -contains 0x0112) {
		$turn = @{ 3 = 'Rotate180FlipNone'; 6 = 'Rotate90FlipNone'; 8 = 'Rotate270FlipNone'; 2 = 'RotateNoneFlipX'; 4 = 'Rotate180FlipX'; 5 = 'Rotate90FlipX'; 7 = 'Rotate270FlipX' }[[int]$image.GetPropertyItem(0x0112).Value[0]]
		if ($turn) { $image.RotateFlip([Drawing.RotateFlipType]$turn) }
	}
	[pscustomobject]@{ Image = $image; Stream = $stream; Bytes = $bytes.Length; Jpeg = $image.RawFormat.Guid -eq [Drawing.Imaging.ImageFormat]::Jpeg.Guid }
}
function Save-Jpeg($image, [string]$Path) {
	$scale = [Math]::Min(1.0, [Math]::Min($maxWidth / $image.Width, $maxHeight / $image.Height))
	$w = [Math]::Max(1, [int][Math]::Round($image.Width * $scale)); $h = [Math]::Max(1, [int][Math]::Round($image.Height * $scale))
	$bitmap = [Drawing.Bitmap]::new($w, $h, [Drawing.Imaging.PixelFormat]::Format24bppRgb)
	try {
		$g = [Drawing.Graphics]::FromImage($bitmap)
		try {
			$g.Clear([Drawing.Color]::Black)
			$g.InterpolationMode = [Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
			$g.PixelOffsetMode = [Drawing.Drawing2D.PixelOffsetMode]::HighQuality
			$g.CompositingQuality = [Drawing.Drawing2D.CompositingQuality]::HighQuality
			$g.SmoothingMode = [Drawing.Drawing2D.SmoothingMode]::HighQuality
			$edges = [Drawing.Imaging.ImageAttributes]::new()
			$edges.SetWrapMode([Drawing.Drawing2D.WrapMode]::TileFlipXY)
			$g.DrawImage($image, [Drawing.Rectangle]::new(0, 0, $w, $h), 0, 0, $image.Width, $image.Height, [Drawing.GraphicsUnit]::Pixel, $edges)
			$edges.Dispose()
		} finally { $g.Dispose() }
		$codec = [Drawing.Imaging.ImageCodecInfo]::GetImageEncoders() | Where-Object MimeType -eq 'image/jpeg'
		$params = [Drawing.Imaging.EncoderParameters]::new(1)
		$params.Param[0] = [Drawing.Imaging.EncoderParameter]::new([Drawing.Imaging.Encoder]::Quality, [long]$quality)
		$temp = $Path + '.part'
		$bitmap.Save($temp, $codec, $params)
		Move-Item -LiteralPath $temp -Destination $Path -Force
	} finally { $bitmap.Dispose() }
	@($w, $h)
}
function Set-SourceLine([string]$Output, [int]$W, [int]$H, [string]$Original) {
	$line = '- `{0}` ({1}x{2}): {3}' -f $Output, $W, $H, $Original
	$lines = [Collections.Generic.List[string]]::new()
	$newline = "`n"
	if (Test-Path -LiteralPath $sourcesMd) {
		$text = [IO.File]::ReadAllText($sourcesMd)
		# The file keeps its own line ends.
		if ($text.Contains("`r`n")) { $newline = "`r`n" }
		$lines.AddRange([string[]]($text -split "`r?`n"))
		if ($lines.Count -and $lines[$lines.Count - 1] -eq '') { $lines.RemoveAt($lines.Count - 1) }
	}
	$at = -1
	for ($i = 0; $i -lt $lines.Count; $i++) { if ($lines[$i].StartsWith('- `' + $Output + '` ')) { $at = $i; break } }
	if ($at -ge 0) { $lines[$at] = $line }
	else {
		# In the order of the numbers.
		$n = [int]([regex]::Match($Output, '\d+').Value)
		$at = $lines.Count
		for ($i = 0; $i -lt $lines.Count; $i++) {
			$m = [regex]::Match($lines[$i], '^- `SplashScreen(\d+)\.jpg` ')
			if ($m.Success -and [int]$m.Groups[1].Value -gt $n) { $at = $i; break }
		}
		$lines.Insert($at, $line)
	}
	[IO.File]::WriteAllText($sourcesMd, ($lines -join $newline) + $newline, [Text.UTF8Encoding]::new($false))
}
function Move-Original([string]$Path) {
	New-Item -ItemType Directory -Force -Path $originals | Out-Null
	$name = [IO.Path]::GetFileName($Path)
	$target = Join-Path $originals $name
	$k = 2
	while (Test-Path -LiteralPath $target) {
		if ((Get-FileHash -LiteralPath $target).Hash -eq (Get-FileHash -LiteralPath $Path).Hash) { Remove-Item -LiteralPath $Path; return $name }
		$target = Join-Path $originals ('{0}_{1}{2}' -f [IO.Path]::GetFileNameWithoutExtension($name), $k++, [IO.Path]::GetExtension($name))
	}
	Move-Item -LiteralPath $Path -Destination $target
	[IO.Path]::GetFileName($target)
}

$settled = [DateTime]::UtcNow.AddSeconds(-$SettleSeconds)
foreach ($file in ($pictures | Sort-Object Name)) {
	$numbered = $file.BaseName -match '^SplashScreen(\d+)$'
	$number = if ($numbered) { [int]$Matches[1] } else { 0 }
	if ($file.LastWriteTimeUtc -gt $settled) { Write-Verbose "Splash hot folder: $($file.Name) is still being written"; continue }
	try { $picture = Read-Picture $file.FullName } catch { Write-Warning "Splash hot folder: $($file.Name) does not open as a picture; left as it is"; continue }
	try {
		$image = $picture.Image
		$inBounds = $image.Width -le $maxWidth -and $image.Height -le $maxHeight
		$keep = $picture.Jpeg -and $inBounds -and $picture.Bytes -le $keepBytes
		if ($numbered -and $file.Extension -eq '.jpg' -and $keep) {
				# Finished; only a missing SOURCES.md line is added (as delivered).
				$listed = (Test-Path -LiteralPath $sourcesMd) -and ([IO.File]::ReadAllText($sourcesMd).Contains('- `' + $file.Name + '` '))
				if (-not $listed) {
					Set-SourceLine $file.Name $image.Width $image.Height $file.Name
					[pscustomobject]@{ Source = $file.Name; Original = $file.Name; Output = $file.Name; Width = $image.Width; Height = $image.Height; BytesBefore = $picture.Bytes; BytesAfter = $picture.Bytes; Action = 'listed' }
				}
				continue
			}
		if (-not $numbered -or $file.Extension -ne '.jpg') {
			$out = 'SplashScreen{0}.jpg' -f $number
			if (-not $numbered -or (Test-Path -LiteralPath (Join-Path $Root $out))) { $number = Get-Free }
		}
		$output = 'SplashScreen{0}.jpg' -f $number
		$target = Join-Path $Root $output
		$before = $picture.Bytes
		if ($keep) {
			$w = $image.Width; $h = $image.Height
			$image.Dispose(); $picture.Stream.Dispose(); $image = $null
			Copy-Item -LiteralPath $file.FullName -Destination $target
			$action = 'renamed'
		} else {
			$staged = Join-Path $Root ('.import-' + [guid]::NewGuid().ToString('N') + '.jpg')
			$size = Save-Jpeg $image $staged
			$w = $size[0]; $h = $size[1]
			$image.Dispose(); $picture.Stream.Dispose(); $image = $null
			$original = Move-Original $file.FullName
			Move-Item -LiteralPath $staged -Destination $target -Force
			$action = 'made'
		}
		if ($action -eq 'renamed') { $original = Move-Original $file.FullName }
		Set-SourceLine $output $w $h $original
		[pscustomobject]@{ Source = $file.Name; Original = $original; Output = $output; Width = $w; Height = $h; BytesBefore = $before; BytesAfter = (Get-Item -LiteralPath $target).Length; Action = $action }
	} finally {
		if ($image) { $image.Dispose(); $picture.Stream.Dispose() }
	}
}
