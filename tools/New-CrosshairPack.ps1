<#
.SYNOPSIS
Builds the crosshair packs' reticles (T-499, T-498) from their editable sources.

.DESCRIPTION
A pack (src\shared\Crosshair.h kPACKS) keeps its sources in
crosshair\<pack>\<reticle>.png, one PNG for each of the game's reticles it
carries (kRETICLES, but those it leaves to the game), as the owner edits them
(crosshair\SOURCES.md). Each is encoded as the owner's own png_to_dds.py v2.2
does it: BC1 without mipmaps (texconv, tools\DirectXTex). In BC7 with all
their mipmaps, as the owner made those: the reticles pack 0.6 keeps from the
owner's older sets ($Bc7Sets below), and in the other packs each sheet with
soft edges (alpha between none and full, which BC1 cannot keep). The files take the pack's prefix, so
the item carries them without taking the game's place; the DLL copies them
under the game's names (CrosshairHost.cpp).

Each pack also gets its preview for the VRV Crosshair page: each reticle's
whole sheet made 128 x 128, in a row, 1280 x 128, a reticle left to the game
blank, BC7 without mipmaps.

Output: mod\Data\Crosshair\<prefix><reticle>.dds and <prefix>preview.dds.
#>
[CmdletBinding()]
Param([string]$OutDir, [string]$TexConv)
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
if (-not $OutDir) { $OutDir = Join-Path $repo 'mod\Data\Crosshair' }
if (-not $TexConv) { $TexConv = Join-Path $PSScriptRoot 'DirectXTex\texconv.exe' }
if (-not (Test-Path -LiteralPath $TexConv)) { throw "texconv not found: $TexConv" }

$header = [IO.File]::ReadAllText((Join-Path $repo 'src\shared\Crosshair.h'))
$list = [regex]::Match($header, 'kRETICLES\[\] = \{([^}]+)\}')
if (-not $list.Success) { throw 'Crosshair.h: no kRETICLES.' }
$reticles = @([regex]::Matches($list.Groups[1].Value, '"([a-z_]+)"') | ForEach-Object { $_.Groups[1].Value })
$packs = @(foreach ($m in [regex]::Matches($header, '\{ "([^"]+)", "([^"]+)", "([a-z0-9_]+)"(?:, "([a-z_ ]+)")? \}')) {
	$without = @($m.Groups[4].Value -split ' ' | Where-Object { $_ })
	[pscustomobject]@{ Name = $m.Groups[1].Value; Prefix = $m.Groups[3].Value; Reticles = @($reticles | Where-Object { $without -notcontains $_ }) }
})
if ($reticles.Count -ne 10 -or $packs.Count -lt 1) { throw 'Crosshair.h: unexpected reticles or packs.' }
# A pack's reticles kept in BC7 with mipmaps, as the owner made them.
$Bc7Sets = @{ 'vac34_crosshair_pack_0.6' = @('ir_mag', 'ir_mort', 'sr_mort', 'sr_rcksp') }

Add-Type -AssemblyName System.Drawing
if (-not ('VrvCrosshairSheets' -as [type])) {
	# System.Drawing and the assemblies its types come from in this .NET.
	$drawing = @(@([Drawing.Bitmap].Assembly, [Drawing.Rectangle].Assembly) + @([Drawing.Bitmap].Assembly.GetReferencedAssemblies() |
		Where-Object { $_.Name -match '^System\.(Drawing|Private\.Windows)' } | ForEach-Object { [Reflection.Assembly]::Load($_) }) |
		ForEach-Object { $_.Location } | Sort-Object -Unique)
	Add-Type -ReferencedAssemblies $drawing -TypeDefinition @'
using System;
using System.Drawing;
using System.Drawing.Imaging;
using System.Runtime.InteropServices;
public static class VrvCrosshairSheets
{
	static byte[] Pixels(Bitmap image, out int stride)
	{
		BitmapData data = image.LockBits(new Rectangle(0, 0, image.Width, image.Height), ImageLockMode.ReadOnly, PixelFormat.Format32bppArgb);
		try { stride = data.Stride; byte[] bytes = new byte[stride * image.Height]; Marshal.Copy(data.Scan0, bytes, 0, bytes.Length); return bytes; }
		finally { image.UnlockBits(data); }
	}
	// Any pixel neither clear nor solid.
	public static bool SoftEdges(string png)
	{
		using (Bitmap image = new Bitmap(png))
		{
			int stride;
			byte[] bytes = Pixels(image, out stride);
			for (int y = 0; y < image.Height; ++y)
				for (int x = 0; x < image.Width; ++x)
				{
					byte a = bytes[y * stride + x * 4 + 3];
					if (a != 0 && a != 255) return true;
				}
			return false;
		}
	}
	// Each sheet (none: blank) made Cell x Cell, side by side. A square of the
	// sheet gives a pixel its most solid alpha, so thin lines stay seen, and
	// the colour of its pixels weighed by their alpha.
	public static void Preview(string[] pngs, int cell, string output)
	{
		using (Bitmap row = new Bitmap(cell * pngs.Length, cell, PixelFormat.Format32bppArgb))
		{
			BitmapData target = row.LockBits(new Rectangle(0, 0, row.Width, row.Height), ImageLockMode.WriteOnly, PixelFormat.Format32bppArgb);
			byte[] bytes = new byte[target.Stride * row.Height];
			for (int i = 0; i < pngs.Length; ++i)
			{
				if (string.IsNullOrEmpty(pngs[i])) continue;
				using (Bitmap sheet = new Bitmap(pngs[i]))
				{
					int step = sheet.Width / cell;
					if (step < 1 || sheet.Width != step * cell || sheet.Height != step * cell) throw new InvalidOperationException(pngs[i] + ": not a square sheet of whole cells");
					int stride;
					byte[] source = Pixels(sheet, out stride);
					for (int y = 0; y < cell; ++y)
						for (int x = 0; x < cell; ++x)
						{
							int alpha = 0;
							long weight = 0, b = 0, g = 0, r = 0;
							for (int v = 0; v < step; ++v)
								for (int u = 0; u < step; ++u)
								{
									int at = (y * step + v) * stride + (x * step + u) * 4;
									int a = source[at + 3];
									alpha = Math.Max(alpha, a);
									weight += a; b += source[at] * a; g += source[at + 1] * a; r += source[at + 2] * a;
								}
							int to = y * target.Stride + (i * cell + x) * 4;
							if (weight > 0) { bytes[to] = (byte)(b / weight); bytes[to + 1] = (byte)(g / weight); bytes[to + 2] = (byte)(r / weight); }
							bytes[to + 3] = (byte)alpha;
						}
				}
			}
			Marshal.Copy(bytes, 0, target.Scan0, bytes.Length);
			row.UnlockBits(target);
			row.Save(output, ImageFormat.Png);
		}
	}
}
'@
}

New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
$work = Join-Path ([IO.Path]::GetTempPath()) ('VRV-crosshair-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
	foreach ($pack in $packs) {
		if ($pack.Prefix -notmatch '^vac34_x[hm]\d\d_$') { throw "Unexpected pack prefix: $($pack.Prefix)" }
		$folder = Join-Path $repo "crosshair\$($pack.Name)"
		foreach ($reticle in $reticles) {
			$png = Join-Path $folder "$reticle.png"
			if ($pack.Reticles -notcontains $reticle) {
				if (Test-Path -LiteralPath $png) { throw "Crosshair source of a reticle the pack leaves to the game: $png" }
				continue
			}
			if (-not (Test-Path -LiteralPath $png)) { throw "Crosshair source missing: $png" }
			# Lossless source for the runtime nearest-neighbour size control.
			Copy-Item -LiteralPath $png -Destination (Join-Path $OutDir "$($pack.Prefix)$reticle.png") -Force
			$keepBc7 = if ($Bc7Sets.ContainsKey($pack.Name)) { $Bc7Sets[$pack.Name] -contains $reticle } else { [VrvCrosshairSheets]::SoftEdges($png) }
			if ($keepBc7) { & $TexConv -nologo -y -ft dds -f BC7_UNORM -m 0 -o $work $png | Out-Null }
			else { & $TexConv -nologo -y -ft dds -f BC1_UNORM -m 1 -o $work $png | Out-Null }
			if ($LASTEXITCODE) { throw "texconv failed on $png" }
			$dds = Join-Path $work "$reticle.dds"
			Copy-Item -LiteralPath $dds -Destination (Join-Path $OutDir "$($pack.Prefix)$reticle.dds") -Force
			Remove-Item -LiteralPath $dds
		}
		$cells = [string[]]@(foreach ($reticle in $reticles) { if ($pack.Reticles -contains $reticle) { Join-Path $folder "$reticle.png" } else { $null } })
		$row = Join-Path $work 'preview.png'
		[VrvCrosshairSheets]::Preview($cells, 128, $row)
		& $TexConv -nologo -y -ft dds -f BC7_UNORM -m 1 -o $work $row | Out-Null
		if ($LASTEXITCODE) { throw "texconv failed on the preview of $($pack.Name)" }
		Copy-Item -LiteralPath (Join-Path $work 'preview.dds') -Destination (Join-Path $OutDir "$($pack.Prefix)preview.dds") -Force
		Remove-Item -LiteralPath (Join-Path $work 'preview.dds'), $row
		Write-Host "Crosshair pack: $($pack.Name), $($pack.Reticles.Count) reticles ($($pack.Prefix)*.dds) and its preview"
	}
} finally {
	Remove-Item -LiteralPath $work -Recurse -Force
}
