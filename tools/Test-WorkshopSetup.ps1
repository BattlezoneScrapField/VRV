<#
.SYNOPSIS
Tests that retired setup entrypoints are inert by default, and that the
explicit developer compatibility mode writes only its generated profile data.
#>
[CmdletBinding()]
Param()

$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$kit = Join-Path $repo 'workshop'
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot "VRV-workshop-$([guid]::NewGuid().ToString('N'))"
$script:checks = 0

function Assert([bool]$Condition, [string]$Message) {
	$script:checks++
	if (-not $Condition) { throw $Message }
}

function Write-Fixture([string]$Path, [string]$Text) {
	New-Item -ItemType Directory -Path (Split-Path $Path -Parent) -Force | Out-Null
	[IO.File]::WriteAllText($Path, $Text, [Text.Encoding]::ASCII)
}

# The kit's files agree with each other.
$cfg = Get-Content -LiteralPath (Join-Path $kit 'item\Mod.cfg') -Raw
$ini = Get-Content -LiteralPath (Join-Path $kit 'item\Mod.ini') -Raw
$setupText = Get-Content -LiteralPath (Join-Path $kit 'setup\VRV-Setup.ps1') -Raw
Assert ($ini -match '(?m)^modType\s*=\s*"config"') 'Mod.ini must be a config mod.'
$iniIds = @(([regex]::Match($ini, '(?m)^assetDependencies\s*=\s*"([^"]*)"').Groups[1].Value -split ',\s*') | Where-Object { $_ })
$setupIds = @([regex]::Matches([regex]::Match($setupText, '\$AssetIds = @\(([^)]*)\)').Groups[1].Value, '"(\d+)"') | ForEach-Object { $_.Groups[1].Value })
Assert ($iniIds.Count -eq 8) 'Mod.ini must list the eight VSR asset packs.'
Assert (($iniIds -join ',') -eq ($setupIds -join ',')) 'Mod.ini and VRV-Setup.ps1 list different asset packs.'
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
$order = @('AppendToMyDocs("VRV")', 'AddDirRecurse("@mydocsdir\addon")', 'AddDirRecurse("@mydocsdir\Generated")', 'AddLocalWorkshopDirRecurse("VRV")', 'AddDirRecurse("@workshop\1325933293\VSR")', 'AddGlobalConfigMod()', 'AddDirRecurse("@rootdir\bz2r_res")')
$last = -1
foreach ($call in $order) {
	$at = $cfg.IndexOf($call)
	Assert ($at -gt $last) "Mod.cfg: '$call' missing or out of order."
	$last = $at
}

try {
	$library = Join-Path $work 'Library [VRV] & test'
	$game = Join-Path $library 'steamapps\common\BZ2R'
	$workshop = Join-Path $library 'steamapps\workshop\content\624970'
	$item = Join-Path $workshop '3750000000'
	$vsr = Join-Path $workshop '1325933293\VSR'
	$profileDir = Join-Path $work ('Profile ' + [char]0x0442 + '\VRV')
	Write-Fixture (Join-Path $library 'steamapps\appmanifest_624970.acf') '"AppState" { "installdir" "BZ2R" }'
	Write-Fixture (Join-Path $game 'battlezone2.exe') 'fixture game executable'
	Write-Fixture (Join-Path $game 'Missions\LuaMission.dll') 'fixture stock LuaMission'
	Write-Fixture (Join-Path $game 'bz2r_res\bzgame_keys.cfg') 'Bind("+ctrl E", "mission.edit");'
	Write-Fixture (Join-Path $game 'bz2r_res\bzgame_command.cfg') "CreateControl(`"CommandPanel`", `"STATIC`")`r`n{`r`n`tCreateControl(`"Command7`", `"CommandPanelButton`")`r`n`t{`r`n`t}`r`n`tOnEvent(`"PressCommand0`")`r`n`t{`r`n`t`tCmd(`"control.command.item0.trigger`");`r`n`t}`r`n}`r`n"
	Write-Fixture (Join-Path $game 'bz2r_res\bzescape.cfg') "CreateControl(`"Escape`", `"WINDOW`")`r`n{`r`n}`r`n"
	Write-Fixture (Join-Path $vsr 'ivscout.odf') "[GameObjectClass]`r`nclassLabel = `"wingman`"`r`naiName = `"ScoutFriend`"`r`n[CraftClass]`r`n"
	Write-Fixture (Join-Path $vsr 'ivserv.odf') "[GameObjectClass]`r`nclassLabel = `"service`"`r`n[CraftClass]`r`n"
	Write-Fixture (Join-Path $vsr 'test.bzn') "binarySave [1] = false`r`ndllName = strategy02.dll`r`npathName = Player_1`r`npathName = Enemy_2`r`n"
	Write-Fixture (Join-Path $vsr 'test.inf') "[DESCRIPTION]`r`nmissionName = `"Test map`"`r`n[NetVars]`r`nivar3 = 0`r`n"
	foreach ($id in $iniIds) { Write-Fixture (Join-Path $workshop "$id\sentinel.txt") $id }

	# The item as New-WorkshopItem.ps1 lays it out, after the upload renamed Mod.ini.
	Write-Fixture (Join-Path $item 'VRV\Missions\Instant.dll') 'fixture VRV DLL'
	Write-Fixture (Join-Path $item '3750000000.ini') "[WORKSHOP]`r`nmodName = `"VRV - Vacuum Recycler Variant`"`r`nmodType = `"config`"`r`n"
	Write-Fixture (Join-Path $item 'VRV Documents\VERSION') "9.9.9`r`n"
	# Another config mod with a VRV folder is not VRV.
	Write-Fixture (Join-Path $workshop '3760000000\VRV\Missions\Instant.dll') 'other mod'
	Write-Fixture (Join-Path $workshop '3760000000\3760000000.ini') "[WORKSHOP]`r`nmodName = `"Other`"`r`n"
	function New-SetupKit([string]$Dir, [string]$Version) {
		New-Item -ItemType Directory -Force (Join-Path $Dir 'tools') | Out-Null
		Copy-Item -LiteralPath (Join-Path $kit 'setup\VRV-Setup.ps1') -Destination $Dir
		foreach ($t in @('New-AiOverrides.ps1', 'New-KeyBindings.ps1', 'New-EscapeMenu.ps1', 'New-SkirmishMaps.ps1', 'VrvDefaults.psd1')) {
			Copy-Item -LiteralPath (Join-Path $PSScriptRoot $t) -Destination (Join-Path $Dir 'tools')
		}
		Write-Fixture (Join-Path $Dir 'VERSION') "$Version`r`n"
		return (Join-Path $Dir 'VRV-Setup.ps1')
	}
	$setup = New-SetupKit (Join-Path $item 'VRV Setup') '9.9.9'
	$protected = @(Get-ChildItem -LiteralPath $library -Recurse -File | ForEach-Object { [pscustomobject]@{ Path = $_.FullName; Hash = (Get-FileHash -LiteralPath $_.FullName).Hash } })
	# The old public entrypoint is inert even with a supplied removal target.
	$sentinel=Join-Path $profileDir 'Generated/keep.txt'
	Write-Fixture $sentinel 'keep user data'
	& $setup -ProfileDir $profileDir -Remove 3>$null | Out-Null
	Assert ((Get-Content -LiteralPath $sentinel -Raw) -eq 'keep user data') 'Retired setup changed files without explicit developer opt-in.'
	Assert (-not(Test-Path -LiteralPath (Join-Path $profileDir 'Generated/VERSION'))) 'Retired setup generated content by default.'
	& (Join-Path $kit 'setup/VRV-Setup.cmd') -Remove -ProfileDir $profileDir | Out-Null
	Assert ($LASTEXITCODE -eq 0 -and (Get-Content -LiteralPath $sentinel -Raw) -eq 'keep user data') 'Retired CMD entrypoint changed the generated cache.'
	# Retained legacy compatibility cases explicitly opt in as developers.

	# No -WorkshopDir, no -BzDir: the item's own library is used.
	& $setup -LegacyDeveloperSetup -ProfileDir $profileDir 3>$null 6>$null | Out-Null
	$generated = Join-Path $profileDir 'Generated'
	Assert (Test-Path -LiteralPath (Join-Path $generated 'AI\ivscout.odf')) 'AI overrides were not generated.'
	Assert (Test-Path -LiteralPath (Join-Path $generated 'AI\ivcmdr.odf')) 'AI Commander ODF was not generated.'
	Assert (Test-Path -LiteralPath (Join-Path $generated 'Config\Game\bzgame_keys.cfg')) 'Key bindings were not generated.'
	Assert (Test-Path -LiteralPath (Join-Path $generated 'Missions\Instant\VRV Skirmish\test\test_vrv.bzn')) 'Skirmish map was not generated.'
	Assert ((Get-Content -LiteralPath (Join-Path $generated 'Missions\LuaMission.dll') -Raw) -eq 'fixture stock LuaMission') 'Stock LuaMission was not copied.'
	Assert (-not (Test-Path -LiteralPath (Join-Path $generated 'Config\Escape\bzescape.cfg'))) 'An unknown escape screen must stay the game''s.'
	$version = Get-Content -LiteralPath (Join-Path $generated 'VERSION')
	Assert ($version[0] -eq 'VRV 9.9.9') 'Generated\VERSION names the wrong version.'
	Assert (($version -match '^Skirmish maps: 1$').Count -eq 1) 'Generated\VERSION has no map count.'
	foreach ($f in $protected) {
		Assert ((Get-FileHash -LiteralPath $f.Path).Hash -eq $f.Hash) "VRV Setup changed a game or workshop file: $($f.Path)"
	}
	Assert (@(Get-ChildItem -LiteralPath $library -Recurse -File).Count -eq $protected.Count) 'VRV Setup wrote into the game or workshop folders.'

	Assert (($version -match [regex]::Escape("  $item")).Count -eq 1) 'Generated\VERSION does not name the item.'

	# A second run replaces the old data.
	Write-Fixture (Join-Path $generated 'stale.txt') 'stale'
	& $setup -LegacyDeveloperSetup -ProfileDir $profileDir 3>$null 6>$null | Out-Null
	Assert (-not (Test-Path -LiteralPath (Join-Path $generated 'stale.txt'))) 'A rerun must replace Generated.'

	# A copy of VRV Setup in any folder finds the subscribed item (by its
	# .ini, not the other mod's VRV folder) and warns about a version mismatch.
	$download = New-SetupKit (Join-Path $work 'Downloads\VRV-Setup') '9.9.8'
	Remove-Item -LiteralPath (Join-Path $generated 'AI') -Recurse -Force
	$warnings = @(& $download -LegacyDeveloperSetup -WorkshopDir $workshop -ProfileDir $profileDir 3>&1 6>$null | Where-Object { $_ -is [Management.Automation.WarningRecord] })
	Assert (Test-Path -LiteralPath (Join-Path $generated 'AI\ivscout.odf')) 'The download did not generate the AI overrides.'
	Assert ((Get-Content -LiteralPath (Join-Path $generated 'VERSION')) -contains "  $item") 'The download did not use the subscribed item.'
	Assert (($warnings | Where-Object { "$_" -match '9\.9\.8.*9\.9\.9' }).Count -eq 1) 'No warning for a VRV Setup of another version.'

	# A setup folder beside an item folder uses that item.
	$beside = Join-Path $work 'Build'
	Write-Fixture (Join-Path $beside 'VRV\VRV\Missions\Instant.dll') 'fixture local build'
	$besideSetup = New-SetupKit (Join-Path $beside 'VRV-Setup') '9.9.9'
	& $besideSetup -LegacyDeveloperSetup -WorkshopDir $workshop -ProfileDir $profileDir 3>$null 6>$null | Out-Null
	Assert ((Get-Content -LiteralPath (Join-Path $generated 'VERSION')) -contains "  $(Join-Path $beside 'VRV')") 'A setup beside the item did not use it.'

	# No VRV item anywhere: a clear error.
	$failure = $null
	try { & $download -LegacyDeveloperSetup -WorkshopDir (Join-Path $library 'steamapps\workshop\content\624970\1325933293') -BzDir $game -ProfileDir $profileDir 3>$null 6>$null | Out-Null } catch { $failure = $_.Exception.Message }
	Assert ($null -ne $failure -and $failure.Contains("VRV's Workshop item was not found")) "Missing VRV item not reported: '$failure'"

	# A missing pack stops VRV Setup before it touches Generated.
	$pack = Join-Path $workshop "$($iniIds[3])\sentinel.txt"
	Remove-Item -LiteralPath (Split-Path $pack -Parent) -Recurse
	$failure = $null
	try { & $setup -LegacyDeveloperSetup -ProfileDir $profileDir 3>$null 6>$null | Out-Null } catch { $failure = $_.Exception.Message }
	Assert ($null -ne $failure -and $failure.Contains($iniIds[3])) "Missing pack not reported: '$failure'"
	Assert (Test-Path -LiteralPath (Join-Path $generated 'AI\ivscout.odf')) 'A failed run must keep the previous data.'
	Write-Fixture $pack $iniIds[3]

	# -Remove deletes Generated only.
	Write-Fixture (Join-Path $profileDir 'VRV.log') 'log'
	& $setup -LegacyDeveloperSetup -ProfileDir $profileDir -Remove 6>$null | Out-Null
	Assert (-not (Test-Path -LiteralPath $generated)) '-Remove left Generated.'
	Assert (Test-Path -LiteralPath (Join-Path $profileDir 'VRV.log')) '-Remove must keep the rest of the profile.'
} finally {
	if((Split-Path ([IO.Path]::GetFullPath($work)) -Parent) -ine $tempRoot -or
		(Split-Path $work -Leaf) -notlike 'VRV-workshop-*') {throw 'Unsafe Workshop fixture cleanup path.'}
	if (Test-Path -LiteralPath $work) { Remove-Item -LiteralPath $work -Recurse -Force }
}

Write-Host "PASS: $script:checks checks; retired PS1/CMD inert by default; explicit legacy developer generation, protected game/workshop files, rerun, discovery, missing dependencies and cache-only removal."
