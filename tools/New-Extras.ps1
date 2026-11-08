<#
.SYNOPSIS
Builds the extras' copies and their list (T-497) from their sources.

.DESCRIPTION
Each of vacuum34's small Workshop mods that VRV offers as a switch
(src\shared\Extras.h kSWITCHES) keeps its sources in extras\<mod>, the files
as the owner published them (extras\SOURCES.md). They become VRV's copies
under names of their own, vac34_ex_<tag>_<the game's name>, so the item
carries them without taking the game's place; the DLL copies a switch's
choice under the game's names (ExtrasHost.cpp), by the list vrv_extras.txt:

  <switch> <choice> <the game's name> <the copy's name>
  <switch> <choice> <the game's name> silent <channels> <rate> <bits> <bytes>

BZ1 User Interface (extras\bzui, tools\Import-BZui.py) comes first, every
file of its folders as it is: a name twice goes to the list's later line
(Extras.h Wanted), so a small mod's choice takes the place of BZui's file.
Mirrored UI (extras\mirrored, tools\Import-Mirrored.py, the same switch's
third choice) comes last: its weapon panel wins Horizontal Gauge's.
Most files go as they are. Old Icons' TGAs become DDS (the game asks for
icon_<unit>.dds), each mip a box of four, the pixels as they were
(R8G8B8A8_UNORM). Basic Cursor was made for the game's 2.0.206 files
(bzgame_init_cursor.cfg); the 2.0.185 game reads cursor.tga, which its
cursor.dds answers, a 4 x 4 sheet of 32 x 32 frames with the hotspot at 5, 10
(bzgame_init.cfg ConfigureCursors): each frame is the owner's arrow moved so
its tip is on the hotspot. Less Sound's silent sounds (less_sound\silent.txt)
are not carried, the DLL writes them.

Output: mod\Data\Extras\vac34_ex_*.* and vrv_extras.txt.
#>
[CmdletBinding()]
Param([string]$OutDir)
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
if (-not $OutDir) { $OutDir = Join-Path $repo 'mod\Data\Extras' }

# The mods: the switch and choice that picks each, its sources, its copies' tag
# (Whole: the folder's subfolders too, every file as it is).
$Sets = @(
	[pscustomobject]@{ Switch = 'bzui'; Choice = 1; Folder = 'bzui'; Tag = 'bzui'; Whole = $true }
	[pscustomobject]@{ Switch = 'lesssound'; Choice = 1; Folder = 'less_sound'; Tag = 'sound' }
	[pscustomobject]@{ Switch = 'blackout'; Choice = 1; Folder = 'blackout'; Tag = 'black' }
	[pscustomobject]@{ Switch = 'cursor'; Choice = 1; Folder = 'cursor'; Tag = 'cursor' }
	[pscustomobject]@{ Switch = 'icons'; Choice = 1; Folder = 'grey_icons'; Tag = 'grey' }
	[pscustomobject]@{ Switch = 'icons'; Choice = 2; Folder = 'old_icons'; Tag = 'old' }
	[pscustomobject]@{ Switch = 'icons'; Choice = 3; Folder = 'old_icons_grey'; Tag = 'oldgrey' }
	[pscustomobject]@{ Switch = 'gauge'; Choice = 1; Folder = 'gauge'; Tag = 'gauge' }
	[pscustomobject]@{ Switch = 'bzui'; Choice = 2; Folder = 'mirrored'; Tag = 'mirror'; Whole = $true }
)
# The 2.0.185 game's cursor (bzgame_init.cfg): its frames and hotspot.
$CursorFrame = 32; $CursorSheet = 4; $CursorHotX = 5; $CursorHotY = 10

if (-not ('VrvExtrasImages' -as [type])) {
	Add-Type -TypeDefinition @'
using System;
using System.IO;
public static class VrvExtrasImages
{
	// An uncompressed 32-bit TGA as RGBA rows from the top.
	public static byte[] Tga(string path, out int width, out int height)
	{
		byte[] file = File.ReadAllBytes(path);
		if (file[1] != 0 || file[2] != 2 || file[16] != 32) throw new InvalidDataException(path + ": not an uncompressed 32-bit TGA");
		width = file[12] | file[13] << 8; height = file[14] | file[15] << 8;
		bool top = (file[17] & 0x20) != 0, right = (file[17] & 0x10) != 0;
		int at = 18 + file[0];
		byte[] rgba = new byte[width * height * 4];
		for (int y = 0; y < height; ++y)
			for (int x = 0; x < width; ++x)
			{
				int from = at + ((top ? y : height - 1 - y) * width + (right ? width - 1 - x : x)) * 4, to = (y * width + x) * 4;
				rgba[to] = file[from + 2]; rgba[to + 1] = file[from + 1]; rgba[to + 2] = file[from]; rgba[to + 3] = file[from + 3];
			}
		return rgba;
	}
	// RGBA pixels as a DDS (DX10, R8G8B8A8_UNORM) with every mip, each pixel
	// of a mip the mean of the four under it.
	public static void Dds(byte[] rgba, int width, int height, string output)
	{
		int levels = 1;
		while ((Math.Max(width, height) >> levels) > 0) ++levels;
		using (BinaryWriter w = new BinaryWriter(File.Create(output)))
		{
			w.Write(0x20534444); w.Write(124); w.Write(0x2100F); w.Write(height); w.Write(width); w.Write(width * 4); w.Write(0); w.Write(levels);
			for (int i = 0; i < 11; ++i) w.Write(0);
			w.Write(32); w.Write(4); w.Write(0x30315844); for (int i = 0; i < 5; ++i) w.Write(0);
			w.Write(levels > 1 ? 0x401008 : 0x1000); w.Write(0); w.Write(0); w.Write(0); w.Write(0);
			w.Write(28); w.Write(3); w.Write(0); w.Write(1); w.Write(0);
			byte[] level = rgba; int lw = width, lh = height;
			for (int l = 0; l < levels; ++l)
			{
				w.Write(level, 0, lw * lh * 4);
				if (l + 1 == levels) break;
				int nw = Math.Max(1, lw / 2), nh = Math.Max(1, lh / 2);
				byte[] next = new byte[nw * nh * 4];
				for (int y = 0; y < nh; ++y)
					for (int x = 0; x < nw; ++x)
						for (int c = 0; c < 4; ++c)
						{
							int x0 = Math.Min(2 * x, lw - 1), x1 = Math.Min(2 * x + 1, lw - 1), y0 = Math.Min(2 * y, lh - 1), y1 = Math.Min(2 * y + 1, lh - 1);
							int sum = level[(y0 * lw + x0) * 4 + c] + level[(y0 * lw + x1) * 4 + c] + level[(y1 * lw + x0) * 4 + c] + level[(y1 * lw + x1) * 4 + c];
							next[(y * nw + x) * 4 + c] = (byte)((sum + 2) / 4);
						}
				level = next; lw = nw; lh = nh;
			}
		}
	}
}
'@
}

# Only the extras' own files go from the output folder.
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
Get-ChildItem -LiteralPath $OutDir -File | Where-Object { $_.Name -cmatch '^vac34_ex_' -or $_.Name -ceq 'vrv_extras.txt' } | Remove-Item
$lines = [Collections.Generic.List[string]]::new()
$games = @{}
foreach ($set in $Sets) {
	$folder = Join-Path $repo "extras\$($set.Folder)"
	if (-not (Test-Path -LiteralPath $folder)) { throw "Extras source missing: $folder" }
	$entries = [Collections.Generic.List[object]]::new()
	$sourceFiles = [IO.FileInfo[]]@(Get-ChildItem -LiteralPath $folder -File -Recurse:([bool]$set.Whole))
	[Array]::Sort($sourceFiles, [Comparison[IO.FileInfo]]{ param($left, $right) [StringComparer]::OrdinalIgnoreCase.Compare($left.Name, $right.Name) })
	# Less Sound's silent.txt names a sound and its silence; the original WAV
	# in the same folder is there to prove the duration, not to be copied (the
	# DLL writes the silence). Read the list first, or a name that sorts before
	# silent.txt would also be copied and fail the duplicate check.
	$silent = Join-Path $folder 'silent.txt'
	$silentNames = @{}
	if (Test-Path -LiteralPath $silent) {
		foreach ($line in Get-Content -LiteralPath $silent) {
			if ($line -match '^#' -or -not $line) { continue }
			$f = $line -split ' '
			if ($f.Count -ne 7 -or $f[0] -notmatch '^[A-Za-z0-9_.-]+\.wav$') { throw "less_sound\silent.txt: bad line '$line'" }
			$silentNames[$f[0]] = $true
			$entries.Add([pscustomobject]@{ Game = $f[0]; Item = "silent $($f[1]) $($f[2]) $($f[3]) $($f[4])" })
		}
	}
	foreach ($file in $sourceFiles) {
		if ($file.Name -ceq 'silent.txt' -or $silentNames.ContainsKey($file.Name)) { continue }
		if ($file.Name -notmatch '^[A-Za-z0-9_.-]+$') { throw "Extras source with an unexpected name: $($file.FullName)" }
		if (-not $set.Whole -and $set.Tag -eq 'cursor') {
			if ($file.Name -cne 'cursorHD.png') { throw "Basic Cursor: unexpected source $($file.Name)" }
			Add-Type -AssemblyName System.Drawing
			$arrow = [Drawing.Bitmap]::new($file.FullName)
			try {
				$size = $CursorFrame * $CursorSheet
				$rgba = [byte[]]::new($size * $size * 4)
				for ($y = 0; $y -lt $arrow.Height; $y++) {
					for ($x = 0; $x -lt $arrow.Width; $x++) {
						$c = $arrow.GetPixel($x, $y)
						if ($c.A -eq 0) { continue }
						if ($x + $CursorHotX -ge $CursorFrame -or $y + $CursorHotY -ge $CursorFrame) { throw "Basic Cursor: the arrow does not fit a $CursorFrame-pixel frame at the hotspot." }
						for ($cell = 0; $cell -lt $CursorSheet * $CursorSheet; $cell++) {
							$at = ((($cell -shr 2) * $CursorFrame + $y + $CursorHotY) * $size + ($cell % $CursorSheet) * $CursorFrame + $x + $CursorHotX) * 4
							$rgba[$at] = $c.R; $rgba[$at + 1] = $c.G; $rgba[$at + 2] = $c.B; $rgba[$at + 3] = $c.A
						}
					}
				}
			} finally { $arrow.Dispose() }
			$item = "vac34_ex_cursor_cursor.dds"
			[VrvExtrasImages]::Dds($rgba, $size, $size, (Join-Path $OutDir $item))
			$entries.Add([pscustomobject]@{ Game = 'cursor.dds'; Item = $item })
			continue
		}
		if (-not $set.Whole -and $file.Extension -eq '.tga') {
			$game = [IO.Path]::ChangeExtension($file.Name, '.dds')
			$item = "vac34_ex_$($set.Tag)_$game"
			$width = 0; $height = 0
			$rgba = [VrvExtrasImages]::Tga($file.FullName, [ref]$width, [ref]$height)
			[VrvExtrasImages]::Dds($rgba, $width, $height, (Join-Path $OutDir $item))
			$entries.Add([pscustomobject]@{ Game = $game; Item = $item })
			continue
		}
		$item = "vac34_ex_$($set.Tag)_$($file.Name)"
		Copy-Item -LiteralPath $file.FullName -Destination (Join-Path $OutDir $item)
		$entries.Add([pscustomobject]@{ Game = $file.Name; Item = $item })
	}
	# The manifest is shipped byte for byte; punctuation order must not
	# depend on the generator machine's current culture.
	$entries.Sort([Comparison[object]]{ param($left, $right) [StringComparer]::OrdinalIgnoreCase.Compare($left.Game, $right.Game) })
	foreach ($e in $entries) {
		$key = "$($set.Switch) $($set.Choice) $($e.Game.ToLowerInvariant())"
		if ($games.ContainsKey($key)) { throw "Extras: $($e.Game) twice in $($set.Switch) $($set.Choice)" }
		$games[$key] = $true
		$lines.Add("$($set.Switch) $($set.Choice) $($e.Game) $($e.Item)")
	}
	Write-Host "Extras: $($set.Folder) ($($set.Switch) $($set.Choice)), $($entries.Count) files"
}
$text = "VRV-extras-files 1`n" + (($lines | ForEach-Object { "$_`n" }) -join '')
[IO.File]::WriteAllText((Join-Path $OutDir 'vrv_extras.txt'), $text, [Text.Encoding]::ASCII)
