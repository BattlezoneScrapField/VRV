<#
.SYNOPSIS
Checks that the Workshop kit is consistent, native-only and free of setup
entrypoints: the mod configuration, dependency list, Steam texts, the paste
sheet and the item's mount order.
#>
[CmdletBinding()]
Param()

$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$kit = Join-Path $repo 'workshop'
$script:checks = 0

function Assert([bool]$Condition, [string]$Message) {
	$script:checks++
	if (-not $Condition) { throw $Message }
}

$orders=[IO.File]::ReadAllText((Join-Path $repo 'mod/Data/Config/Escape/vrv_escape_orders.cfg'))
$ordersVersion=(Get-Content -LiteralPath (Join-Path $repo 'VERSION') -TotalCount 1).Trim()
Assert ($orders.Contains('Title("VRV Orders '+$ordersVersion+'");')) 'In-game VRV Orders title does not match the packaged VERSION.'

# The kit's files agree with each other.
$cfg = Get-Content -LiteralPath (Join-Path $kit 'item\Mod.native.cfg') -Raw
$ini = Get-Content -LiteralPath (Join-Path $kit 'item\Mod.ini') -Raw
Assert ($ini -match '(?m)^modType\s*=\s*"config"') 'Mod.ini must be a config mod.'
$iniIds = @(([regex]::Match($ini, '(?m)^assetDependencies\s*=\s*"([^"]*)"').Groups[1].Value -split ',\s*') | Where-Object { $_ })
Assert ($iniIds.Count -eq 8) 'Mod.ini must list the eight VSR asset packs.'
# The retired installer is gone, and nothing player-facing may ask for it.
foreach ($gone in @('setup', 'item\Mod.cfg', 'item\Mod.des')) {
	Assert (-not (Test-Path -LiteralPath (Join-Path $kit $gone))) "workshop\$gone must stay deleted: only the native item and its setup were published."
}
$scripts = @(Get-ChildItem -LiteralPath $kit -Recurse -File |
	Where-Object { $_.Extension -in @('.ps1', '.cmd', '.bat', '.exe') } |
	ForEach-Object { $_.FullName.Substring($kit.Length + 1) })
Assert ($scripts.Count -eq 0) "The Workshop kit must contain no script or executable: $($scripts -join ', ')"
foreach ($f in @('steam\title.txt', 'steam\description.en.bbcode')) {
	$text = [IO.File]::ReadAllText((Join-Path $kit $f), [Text.Encoding]::UTF8)
	Assert ($text -notmatch '[^\x00-\x7F]') "workshop\$f must be ASCII: the uploader cannot send other characters (Steam error 8)."
}
foreach ($f in @('steam\description.en.bbcode', 'steam\description.ru.bbcode')) {
	$text = [IO.File]::ReadAllText((Join-Path $kit $f), [Text.Encoding]::UTF8)
	Assert ($text.Length -le 8000) "workshop\$f exceeds the Steam description limit of 8000 characters ($($text.Length))."
}
# The page describes VRV's own additions only. Stock keys stay out of it:
# key 4 (Hold) is the game's, and listing it was fixed once already (T-71, T-122).
foreach ($f in @('steam\description.en.bbcode', 'steam\description.ru.bbcode', 'STEAM_DESCRIPTION.md')) {
	$text = [IO.File]::ReadAllText((Join-Path $kit $f), [Text.Encoding]::UTF8)
	$stockKey = [regex]::Match($text, '(?i)(key\s*4\b|\[\/?b\]4\[\/?b\]|shift\+4|hold\s*\(stock\))')
	Assert (-not $stockKey.Success) "workshop\$f lists the stock key 4 / Hold as a VRV change (matched '$($stockKey.Value)')."
}
# The page must name the release it belongs to: title and a what-is-new block.
$version = ([IO.File]::ReadAllText((Join-Path $repo 'VERSION'), [Text.Encoding]::UTF8)).Trim()
Assert ($version -ne '') 'VERSION is empty; the Workshop texts cannot be checked against a release.'
$title = [IO.File]::ReadAllText((Join-Path $kit 'steam\title.txt'), [Text.Encoding]::UTF8)
Assert ($title -match [regex]::Escape($version)) "workshop\steam\title.txt does not name the release version $version."
$descEn = [IO.File]::ReadAllText((Join-Path $kit 'steam\description.en.bbcode'), [Text.Encoding]::UTF8)
Assert ($descEn -match ('(?m)^\[h2\]What is new in ' + [regex]::Escape($version) + '\[/h2\]')) `
	"workshop\steam\description.en.bbcode has no '[h2]What is new in $version[/h2]' block for the current release."
# The paste sheet is what the operator copies into the item page. A block that
# no longer matches the uploadable file is a silent mismatch, so hold both.
$sheet = [IO.File]::ReadAllText((Join-Path $kit 'STEAM_DESCRIPTION.md'), [Text.Encoding]::UTF8)
foreach ($f in @('steam\title.txt', 'steam\description.en.bbcode', 'steam\changenotes.en.bbcode')) {
	$text = [IO.File]::ReadAllText((Join-Path $kit $f), [Text.Encoding]::UTF8)
	Assert ($text -notmatch '[^\x00-\x7F]') "workshop\$f must be ASCII: the uploader cannot send other characters (Steam error 8)."
	Assert ($text.Length -le 8000) "workshop\$f exceeds the Steam limit of 8000 characters ($($text.Length))."
	Assert ($sheet.Replace("`r`n", "`n").Contains($text.Trim().Replace("`r`n", "`n"))) "workshop\STEAM_DESCRIPTION.md does not carry the current workshop\$f text; refresh the paste sheet."
}
$notes = [IO.File]::ReadAllText((Join-Path $kit 'steam\changenotes.en.bbcode'), [Text.Encoding]::UTF8)
Assert ($notes -match ('\A\[h2\]VRV ' + [regex]::Escape($version) + ' - ')) `
	"workshop\steam\changenotes.en.bbcode does not start with release $version."
Assert ($sheet -notmatch '[^\x00-\x7F]') 'workshop\STEAM_DESCRIPTION.md must be ASCII.'
$pasteBlocks = [regex]::Matches($sheet.Replace("`r`n", "`n"), '(?ms)^```\n(.*?)^```(?:\n|$)')
Assert ($pasteBlocks.Count -eq 6) 'workshop\STEAM_DESCRIPTION.md must have title, short description, description, change notes and two guide blocks.'
foreach ($block in $pasteBlocks) {
	Assert ($block.Groups[1].Value.Length -lt 8000) "workshop\STEAM_DESCRIPTION.md has a paste block at or above 8000 characters ($($block.Groups[1].Value.Length))."
}
# The engine mounts what this order names, so the listing markers follow every
# dependency and stock resource instead of recursing over the whole item.
$order = @('AppendToMyDocs("VRV")', 'AddDirRecurse("@mydocsdir\VRV Shell")', 'AddDirRecurse("@mydocsdir\addon")', 'AddLocalWorkshopDirRecurse("VRV")', 'AddDirRecurse("@workshop\1325933293\VSR")', 'AddDirRecurse("@rootdir\bz2r_res")', 'AddLocalWorkshopDirRecurse("Maps")', 'AddLocalWorkshopDirRecurse("Catalogue")')
$last = -1
foreach ($call in $order) {
	$at = $cfg.IndexOf($call)
	Assert ($at -gt $last) "Mod.native.cfg: '$call' missing or out of order."
	$last = $at
}
Assert ($cfg.Contains('// VRV_NATIVE_DEPENDENCIES')) 'Mod.native.cfg lost the dependency mount placeholder.'

Write-Host "PASS: $script:checks checks; native Workshop kit consistency, no setup scripts or executables, Steam texts and mount order."
