<#
.SYNOPSIS
Builds VRV's HUD colorize texture and its whole scaling family.

.DESCRIPTION
The game's HUD and interface colour their bars with colorize.dds, a 128 x 128
ramp, and pick a bigger copy for a bigger interface: colorize_x1_5, _x2_0,
_x2_5, _x3_0, _x3_5, _x4_0, _x4_5, _x5_0 (128 x 1.5 ... 640, the names and
sizes of the stock baked\HUD files). The interface appends those suffixes to
whatever the HUD names (community beta patch note on the cursor).
media\colorize.tga is the owner's ramp: every one of the nine files is made
from it, the base at its own 128 x 128 and each scaled copy resized to the
size the game asks for there, so VRV's HUD colour is the same at every
interface scale (T-800).

BC3_UNORM_SRGB, the stock format, resized with nearest-neighbor (-if POINT) and
a single mip level (-m 1) so pixel-art radar blips (circlenum, cross.5, diamond)
and HUD borders stay pixel-perfect without FANT blur or mipmap softening.
Output: mod\Data\HUD (packaged by Get-PackageData.ps1 as Data/HUD).
#>
[CmdletBinding()]
Param([string]$OutDir, [string]$Source)
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
if (-not $OutDir) { $OutDir = Join-Path $repo 'mod/Data/HUD' }
if (-not $Source) { $Source = Join-Path $repo 'media/colorize.tga' }
$texconv = Join-Path $PSScriptRoot 'DirectXTex/texconv.exe'
if (-not (Test-Path -LiteralPath $texconv -PathType Leaf)) { throw "texconv is missing: $texconv" }
if (-not (Test-Path -LiteralPath $Source -PathType Leaf)) { throw "colorize source is missing: $Source" }
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null

# The stock family: file name and the interface scale that picks it.
$family = @(
    @{ Name = 'colorize';        Size = 128 },
    @{ Name = 'colorize_x1_5';   Size = 192 },
    @{ Name = 'colorize_x2_0';   Size = 256 },
    @{ Name = 'colorize_x2_5';   Size = 320 },
    @{ Name = 'colorize_x3_0';   Size = 384 },
    @{ Name = 'colorize_x3_5';   Size = 448 },
    @{ Name = 'colorize_x4_0';   Size = 512 },
    @{ Name = 'colorize_x4_5';   Size = 576 },
    @{ Name = 'colorize_x5_0';   Size = 640 }
)
$work = Join-Path ([IO.Path]::GetTempPath()) ('VRV-colorize-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
    foreach ($item in $family) {
        # texconv names its output after its input, so each copy is staged
        # under the name the game asks for.
        $staged = Join-Path $work ($item.Name + '.tga')
        Copy-Item -LiteralPath $Source -Destination $staged
        & $texconv -nologo -y -f BC3_UNORM_SRGB -srgbi -if POINT -m 1 -w $item.Size -h $item.Size -o $OutDir $staged | Out-Null
        if ($LASTEXITCODE) { throw "texconv failed for $($item.Name)" }
        $dds = Join-Path $OutDir ($item.Name + '.dds')
        if (-not (Test-Path -LiteralPath $dds -PathType Leaf)) { throw "texconv wrote no $($item.Name).dds" }
    }
} finally {
    $safe = [IO.Path]::GetFullPath($work)
    if ((Split-Path $safe -Leaf) -notlike 'VRV-colorize-*') { throw 'Unexpected colorize fixture path' }
    if (Test-Path -LiteralPath $safe) { Remove-Item -LiteralPath $safe -Recurse -Force }
}
Write-Output "HUD colorize: $(@($family).Count) files from $([IO.Path]::GetFileName($Source)) in $OutDir."
