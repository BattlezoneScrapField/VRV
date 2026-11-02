<#
.SYNOPSIS
Writes the cockpit radar's rims for the HUD panel's radar styles (T-500).

.DESCRIPTION
A style (src\shared\HudTuner.h kSTYLES) names its rim, the game's
ihrad00.dds with N E S W, that VRV puts into the profile's addon folder for
the next start. Grey and BZ1 are vacuum34's own Grey Radar and BZ1 Radar
(radar\grey.png and radar\bz1.png, radar\SOURCES.md); every other style's
rim is the grey one in the style's colour: a grey pixel's lightness times the
colour, 128 (the letters) giving the colour itself, and the coloured N kept.
Each is written as the game's own rim is: 512 x 512, BC1 sRGB, all mipmaps
(texconv, tools\DirectXTex).

Output: mod\Data\Radar\vrv_radar_<style>.dds.
#>
[CmdletBinding()]
Param([string]$OutDir, [string]$TexConv)
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
if (-not $OutDir) { $OutDir = Join-Path $repo 'mod\Data\Radar' }
if (-not $TexConv) { $TexConv = Join-Path $PSScriptRoot 'DirectXTex\texconv.exe' }
if (-not (Test-Path -LiteralPath $TexConv)) { throw "texconv not found: $TexConv" }
Add-Type -AssemblyName System.Drawing
if (-not ('RadarTint' -as [type])) {
	Add-Type -TypeDefinition @'
public static class RadarTint {
	// BGRA bytes: a grey pixel's lightness times the colour (128 gives the
	// colour itself); a coloured one (the N) as it is.
	public static void Apply(byte[] p, int r, int g, int b) {
		for (int i = 0; i < p.Length; i += 4) {
			int max = System.Math.Max(p[i], System.Math.Max(p[i + 1], p[i + 2]));
			int min = System.Math.Min(p[i], System.Math.Min(p[i + 1], p[i + 2]));
			if (max - min > 60) continue;
			double l = (p[i] + p[i + 1] + p[i + 2]) / 3.0;
			p[i] = Tint(l, b); p[i + 1] = Tint(l, g); p[i + 2] = Tint(l, r);
		}
	}
	static byte Tint(double l, int c) { return (byte)System.Math.Min(255, System.Math.Round(l * c / 128.0)); }
}
'@
}

$header = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\HudTuner.h'))
$styles = @(foreach ($m in [regex]::Matches($header, '\{ "([^"]+)", "([^"]+)", (\d+), (\d+), (\d+), (nullptr|"([^"]+)") \}')) {
	if ($m.Groups[6].Value -eq 'nullptr') { continue }
	[pscustomobject]@{ Name = $m.Groups[1].Value; R = [int]$m.Groups[3].Value; G = [int]$m.Groups[4].Value; B = [int]$m.Groups[5].Value; Rim = $m.Groups[7].Value }
})
if ($styles.Count -lt 2) { throw 'HudTuner.h: no radar styles with a rim.' }
$own = @{ 'vrv_radar_grey.dds' = 'grey.png'; 'vrv_radar_bz1.dds' = 'bz1.png' }

New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
$work = Join-Path ([IO.Path]::GetTempPath()) ('VRV-radar-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
	foreach ($s in $styles) {
		if ($s.Rim -notmatch '^vrv_radar_[a-z0-9]+\.dds$') { throw "Unexpected rim name: $($s.Rim)" }
		$png = Join-Path $work ([IO.Path]::ChangeExtension($s.Rim, '.png'))
		if ($own.ContainsKey($s.Rim)) {
			Copy-Item -LiteralPath (Join-Path $repo "radar\$($own[$s.Rim])") -Destination $png
		} else {
			$grey = New-Object System.Drawing.Bitmap (Join-Path $repo 'radar\grey.png')
			try {
				$rect = New-Object System.Drawing.Rectangle 0, 0, $grey.Width, $grey.Height
				$format = [System.Drawing.Imaging.PixelFormat]::Format32bppArgb
				$data = $grey.LockBits($rect, [System.Drawing.Imaging.ImageLockMode]::ReadOnly, $format)
				$bytes = New-Object byte[] ($data.Stride * $grey.Height)
				[Runtime.InteropServices.Marshal]::Copy($data.Scan0, $bytes, 0, $bytes.Length)
				$grey.UnlockBits($data)
				[RadarTint]::Apply($bytes, $s.R, $s.G, $s.B)
				$out = New-Object System.Drawing.Bitmap $grey.Width, $grey.Height, $format
				$data = $out.LockBits($rect, [System.Drawing.Imaging.ImageLockMode]::WriteOnly, $format)
				[Runtime.InteropServices.Marshal]::Copy($bytes, 0, $data.Scan0, $bytes.Length)
				$out.UnlockBits($data)
				$out.Save($png, [System.Drawing.Imaging.ImageFormat]::Png)
				$out.Dispose()
			} finally { $grey.Dispose() }
		}
		& $TexConv -nologo -y -f BC1_UNORM_SRGB -srgbi -m 0 -o $work $png | Out-Null
		if ($LASTEXITCODE) { throw "texconv failed on $png" }
		Copy-Item -LiteralPath ([IO.Path]::ChangeExtension($png, '.dds')) -Destination (Join-Path $OutDir $s.Rim) -Force
		Write-Host "Radar rim: $($s.Rim) ($($s.Name))"
	}
} finally {
	Remove-Item -LiteralPath $work -Recurse -Force
}
