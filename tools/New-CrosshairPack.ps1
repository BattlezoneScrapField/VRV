<#
.SYNOPSIS
Builds the crosshair packs' reticles (T-499) from their editable sources.

.DESCRIPTION
A pack (src\shared\Crosshair.h kPACKS) keeps its sources in
crosshair\<pack>\<reticle>.png, one PNG for each of the game's ten reticles
(kRETICLES), as the owner edits them (crosshair\SOURCES.md). Each is encoded
as the owner's own png_to_dds.py v2.2 does it: BC1 without mipmaps (texconv,
tools\DirectXTex); a reticle the pack keeps from an older set of the owner's
in BC7 with all its mipmaps ($Bc7Sets below) stays so. The files take the pack's
prefix, so the item carries them without taking the game's place; the DLL
copies them under the game's names (CrosshairHost.cpp).

Output: mod\Data\Crosshair\<prefix><reticle>.dds.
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
$packs = @(foreach ($m in [regex]::Matches($header, '\{ "([^"]+)", "([^"]+)", "([a-z0-9_]+)" \}')) {
	[pscustomobject]@{ Name = $m.Groups[1].Value; Prefix = $m.Groups[3].Value }
})
if ($reticles.Count -ne 10 -or $packs.Count -lt 1) { throw 'Crosshair.h: unexpected reticles or packs.' }
# A pack's reticles kept in BC7 with mipmaps, as the owner made them.
$Bc7Sets = @{ 'vac34_crosshair_pack_0.6' = @('ir_mag', 'ir_mort', 'sr_mort', 'sr_rcksp') }

New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
$work = Join-Path ([IO.Path]::GetTempPath()) ('VRV-crosshair-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null
try {
	foreach ($pack in $packs) {
		if ($pack.Prefix -notmatch '^vac34_xh\d\d_$') { throw "Unexpected pack prefix: $($pack.Prefix)" }
		foreach ($reticle in $reticles) {
			$png = Join-Path $repo "crosshair\$($pack.Name)\$reticle.png"
			if (-not (Test-Path -LiteralPath $png)) { throw "Crosshair source missing: $png" }
			$keepBc7 = $Bc7Sets.ContainsKey($pack.Name) -and $Bc7Sets[$pack.Name] -contains $reticle
			if ($keepBc7) { & $TexConv -nologo -y -ft dds -f BC7_UNORM -m 0 -o $work $png | Out-Null }
			else { & $TexConv -nologo -y -ft dds -f BC1_UNORM -m 1 -o $work $png | Out-Null }
			if ($LASTEXITCODE) { throw "texconv failed on $png" }
			$dds = Join-Path $work "$reticle.dds"
			Copy-Item -LiteralPath $dds -Destination (Join-Path $OutDir "$($pack.Prefix)$reticle.dds") -Force
			Remove-Item -LiteralPath $dds
		}
		Write-Host "Crosshair pack: $($pack.Name), $($reticles.Count) reticles ($($pack.Prefix)*.dds)"
	}
} finally {
	Remove-Item -LiteralPath $work -Recurse -Force
}
