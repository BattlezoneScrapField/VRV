<# Makes VRV's splash screens (splashscreen\SplashScreenN.jpg, vacuum34's art;
   the folder is a hot folder: Import-SplashScreens.ps1 first makes any new
   picture there one of them, T-652) into the pictures the game shows while
   it starts: build\splash\
   vrv_splash01.jpg and on, in the order of the number in each source name,
   and intro.dds, the first one, for testing the encoder and the layout.
   src/shared/SplashScreen.cpp makes one of the JPEGs the DDS of the next
   start at random (BC7 sRGB, as here). The item ships only the JPEGs:
   intro.dds is written in the player's profile at game start (T-377).

   Each is 1920x1080 like the stock intro.dds (art cut wider for the cinema
   keeps all of it, with black bars; smaller art scaled up); the game
   stretches it to the screen, 4K too. A JPEG at quality 92 takes about half
   a megabyte where the BC7 DDS takes 2 MB: 155 splash screens as DDS would
   have added 320 MB to the item. intro.dds is BC7 sRGB without mips (2 MB):
   the stock BC1 takes 1 MB but loses faint stars, thin lines and gradients
   (38-43 dB against the source, BC7 46-52 dB); 1600x900 BC7 blurs the text
   (40-43 dB); uncompressed 1920x1080 takes 8 MB.

   texconv (Microsoft DirectXTex) encodes intro.dds. The first run fetches it
   into tools\DirectXTex and keeps it only with a valid Microsoft signature.
   Outputs are made again only when a source changes. Returns the outputs. #>
[CmdletBinding()]
param(
	[string]$SourceRoot,
	[string]$OutDir,
	[string]$TexConv
)
$ErrorActionPreference = 'Stop'
$repo = if ($SourceRoot) { [IO.Path]::GetFullPath($SourceRoot) } else { Split-Path $PSScriptRoot -Parent }
$sources = Join-Path $repo 'splashscreen'
if (-not $OutDir) { $OutDir = Join-Path $repo 'build\splash' }
if (-not $TexConv) { $TexConv = Join-Path $repo 'tools\DirectXTex\texconv.exe' }
$width = 1920; $height = 1080; $quality = 92
# DX10 header, DXGI_FORMAT_BC7_UNORM_SRGB, one mip: 16 bytes for each 4x4 block.
$ddsLength = 148 + ($width / 4) * ($height / 4) * 16
if (-not (Test-Path -LiteralPath $sources -PathType Container)) { return @() }

# The hot folder first (T-652): new art of any name and size becomes a
# SplashScreenN.jpg (Import-SplashScreens.ps1). One still being written waits.
foreach ($done in @(& (Join-Path $PSScriptRoot 'Import-SplashScreens.ps1') -Root $sources)) {
	Write-Host ('Splash hot folder: {0} -> {1} ({2}x{3}, {4:n0} KB -> {5:n0} KB, {6})' -f $done.Source, $done.Output, $done.Width, $done.Height, ($done.BytesBefore / 1KB), ($done.BytesAfter / 1KB), $done.Action)
}
$files = @(Get-ChildItem -LiteralPath $sources -File | Where-Object { $_.Extension -match '^\.(png|jpe?g|bmp|gif|tiff?)$' } | Where-Object {
	if ($_.Name -match '^SplashScreen\d+\.jpg$') { return $true }
	Write-Warning "Splash screen $($_.Name) is not imported yet; this build leaves it out."
	$false
})
$numbered = @($files | ForEach-Object {
	$m = [regex]::Match($_.BaseName, '\d+')
	if (-not $m.Success) { throw "Splash screen without a number in its name: $($_.Name)" }
	[pscustomobject]@{ Number = [int]$m.Value; File = $_ }
} | Sort-Object Number)
if (-not $numbered.Count) { return @() }
if ($numbered.Count -gt 999) { throw 'More than 999 splash screens (vrv_splash01..999).' }
$dup = $numbered | Group-Object Number | Where-Object Count -gt 1 | Select-Object -First 1
if ($dup) { throw "Two splash screens share number $($dup.Name): $(@($dup.Group.File.Name) -join ', ')" }

Add-Type -AssemblyName System.Drawing
function Test-Picture([string]$Path) {
	if (-not (Test-Path -LiteralPath $Path -PathType Leaf)) { return $false }
	$stream = [IO.File]::OpenRead($Path)
	try {
		$image = [Drawing.Image]::FromStream($stream, $false, $false)
		try { return ($image.RawFormat.Guid -eq [Drawing.Imaging.ImageFormat]::Jpeg.Guid) -and ($image.Width -eq $width) -and ($image.Height -eq $height) }
		finally { $image.Dispose() }
	} catch { return $false } finally { $stream.Dispose() }
}
function Test-Splash([string]$Path) {
	if (-not (Test-Path -LiteralPath $Path -PathType Leaf)) { return $false }
	$bytes = [IO.File]::ReadAllBytes($Path)
	return ($bytes.Length -eq $ddsLength) -and ([Text.Encoding]::ASCII.GetString($bytes, 0, 4) -eq 'DDS ') -and
		([Text.Encoding]::ASCII.GetString($bytes, 84, 4) -eq 'DX10') -and ([BitConverter]::ToUInt32($bytes, 12) -eq $height) -and
		([BitConverter]::ToUInt32($bytes, 16) -eq $width) -and ([BitConverter]::ToUInt32($bytes, 128) -eq 99) -and
		([BitConverter]::ToUInt32($bytes, 28) -le 1)
}

$outputs = @()
for ($i = 0; $i -lt $numbered.Count; $i++) { $outputs += Join-Path $OutDir ('vrv_splash{0:D2}.jpg' -f ($i + 1)) }
$intro = Join-Path $OutDir 'intro.dds'
# The sources and this script: a new layout rule makes them all again.
$stamp = (@((Get-FileHash -LiteralPath $PSCommandPath).Hash) + @($numbered | ForEach-Object { '{0}|{1}|{2}' -f $_.File.Name, $_.File.Length, $_.File.LastWriteTimeUtc.Ticks })) -join "`n"
$stampFile = Join-Path $OutDir 'sources.txt'
$current = (Test-Path -LiteralPath $stampFile) -and ([IO.File]::ReadAllText($stampFile) -eq $stamp) -and (Test-Splash $intro) -and
	-not @($outputs | Where-Object { -not (Test-Picture $_) }).Count
if (-not $current) {
	if (-not (Test-Path -LiteralPath $TexConv -PathType Leaf)) {
		$download = Join-Path ([IO.Path]::GetTempPath()) ('VRV-texconv-' + [guid]::NewGuid().ToString('N'))
		New-Item -ItemType Directory -Path $download | Out-Null
		try {
			$exe = Join-Path $download 'texconv.exe'
			[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12
			Invoke-WebRequest -UseBasicParsing -Uri 'https://github.com/microsoft/DirectXTex/releases/latest/download/texconv.exe' -OutFile $exe
			$signature = Get-AuthenticodeSignature -LiteralPath $exe
			if ($signature.Status -ne 'Valid' -or $signature.SignerCertificate.Subject -notmatch 'O=Microsoft Corporation') {
				throw "texconv.exe from GitHub is not signed by Microsoft ($($signature.Status))."
			}
			New-Item -ItemType Directory -Force -Path (Split-Path $TexConv -Parent) | Out-Null
			Move-Item -LiteralPath $exe -Destination $TexConv
		} finally {
			Remove-Item -LiteralPath $download -Recurse -Force -ErrorAction SilentlyContinue
		}
	}
	$jpeg = [Drawing.Imaging.ImageCodecInfo]::GetImageEncoders() | Where-Object { $_.FormatID -eq [Drawing.Imaging.ImageFormat]::Jpeg.Guid }
	$parameters = New-Object Drawing.Imaging.EncoderParameters 1
	$parameters.Param[0] = New-Object Drawing.Imaging.EncoderParameter ([Drawing.Imaging.Encoder]::Quality), ([long]$quality)
	$work = Join-Path ([IO.Path]::GetTempPath()) ('VRV-splash-' + [guid]::NewGuid().ToString('N'))
	New-Item -ItemType Directory -Path $work | Out-Null
	try {
		for ($i = 0; $i -lt $numbered.Count; $i++) {
			$image = [Drawing.Image]::FromFile($numbered[$i].File.FullName)
			try {
				# The whole picture on 16:9 black: art cut for the cinema (wider)
				# gets bars above and below, narrower art at the sides. One within
				# 2 % of 16:9 (1360x768) fills the frame.
				$aspect = ($image.Width / $image.Height) / ($width / $height)
				$place = if ([Math]::Abs($aspect - 1.0) -le 0.02) { New-Object Drawing.Rectangle 0, 0, $width, $height }
					elseif ($aspect -gt 1.0) { $h = [int][Math]::Round($height / $aspect); New-Object Drawing.Rectangle 0, ([int](($height - $h) / 2)), $width, $h }
					else { $w = [int][Math]::Round($width * $aspect); New-Object Drawing.Rectangle ([int](($width - $w) / 2)), 0, $w, $height }
				$bitmap = New-Object Drawing.Bitmap $width, $height, ([Drawing.Imaging.PixelFormat]::Format24bppRgb)
				try {
					$graphics = [Drawing.Graphics]::FromImage($bitmap)
					try {
						$graphics.Clear([Drawing.Color]::Black)
						$graphics.InterpolationMode = [Drawing.Drawing2D.InterpolationMode]::HighQualityBicubic
						$graphics.PixelOffsetMode = [Drawing.Drawing2D.PixelOffsetMode]::HighQuality
						$graphics.SmoothingMode = [Drawing.Drawing2D.SmoothingMode]::HighQuality
						$attributes = New-Object Drawing.Imaging.ImageAttributes
						$attributes.SetWrapMode([Drawing.Drawing2D.WrapMode]::TileFlipXY) # no dark seam at the edges
						$graphics.DrawImage($image, $place, 0, 0, $image.Width, $image.Height, [Drawing.GraphicsUnit]::Pixel, $attributes)
					} finally { $graphics.Dispose() }
					if ($i -eq 0) { $bitmap.Save((Join-Path $work 'intro.png'), [Drawing.Imaging.ImageFormat]::Png) }
					$bitmap.Save((Join-Path $work ('vrv_splash{0:D2}.jpg' -f ($i + 1))), $jpeg, $parameters)
				} finally { $bitmap.Dispose() }
			} finally { $image.Dispose() }
		}
		& $TexConv -nologo -y -f BC7_UNORM_SRGB -srgb -m 1 -o $work (Join-Path $work 'intro.png') | Out-Null
		if ($LASTEXITCODE) { throw "texconv failed ($LASTEXITCODE)." }
		if (-not (Test-Splash (Join-Path $work 'intro.dds'))) { throw "texconv made no 1920x1080 BC7 sRGB DDS for $($numbered[0].File.Name)." }
		New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
		Get-ChildItem -LiteralPath $OutDir -File | Where-Object { $_.Name -like 'vrv_splash*' } | Remove-Item -Force
		for ($i = 0; $i -lt $numbered.Count; $i++) {
			$made = Join-Path $work ('vrv_splash{0:D2}.jpg' -f ($i + 1))
			if (-not (Test-Picture $made)) { throw "No 1920x1080 JPEG made for $($numbered[$i].File.Name)." }
			Copy-Item -LiteralPath $made -Destination $outputs[$i]
		}
		Copy-Item -LiteralPath (Join-Path $work 'intro.dds') -Destination $intro -Force
		[IO.File]::WriteAllText($stampFile, $stamp)
	} finally {
		Remove-Item -LiteralPath $work -Recurse -Force -ErrorAction SilentlyContinue
	}
}
($outputs + $intro) | ForEach-Object { Get-Item -LiteralPath $_ }
