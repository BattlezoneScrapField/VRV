<#
.SYNOPSIS
Writes VRV's in-game escape screen: the player's own bzescape.cfg, which also
shows VRV's hover aces block on the Play page and VRV's own page, VRV Orders.

.DESCRIPTION
VRV ships no copy of the game's escape screen. This script takes the first
bzescape.cfg in the given data folders (the game's search order) and adds:

  Exec("vrv_escape_aces.cfg")   VRV's block (mod\Data\Config\Escape, written
                                by New-InstantPages.ps1): the hover aces
                                presets and each side's on/off and chance
  Exec("vrv_escape_orders.cfg") the VRV Orders page (same folder), opened by
                                a button in the block
  Exec("vrv_escape_heal.cfg")   the Heal All page (same folder), opened by a
                                button on the VRV Orders page
  Activate / Deactivate         the block with the escape screen itself (the
                                pages are only deactivated)
  FadeIn / FadeOut              the block with the Play tab (in) and the other
                                tabs (out); the pages out with every tab

each last in its event, so the block is drawn over the Play page.

The block is a window of its own over the Play page, so the Play page file,
which the main menu's options screen shares, stays the game's. The
multiplayer escape screen (bznopause.cfg) is left alone: the settings are
Instant Action's.

When the file does not have the expected events (another version or mod),
nothing is written and the game's escape screen stays as it is.

.PARAMETER Source
Data folders in the game's search order (highest priority first).

.PARAMETER OutDir
Folder for the written bzescape.cfg.

.OUTPUTS
The written file, or nothing when the escape screen was left alone.
#>
[CmdletBinding()]
Param(
	[Parameter(Mandatory)] [string[]]$Source,
	[Parameter(Mandatory)] [string]$OutDir
)

$ErrorActionPreference = "Stop"
$latin1 = [System.Text.Encoding]::GetEncoding(28591)
$window = "|VrvEscapeAces"
$pages = @("|VrvEscapeOrders", "|VrvEscapeHeal", "|VrvEscapeScreen", "|VrvEscapeJet", "|VrvEscapeKeys", "|VrvEscapeCrosshair", "|VrvEscapeExtras", "|VrvEscapeHover")
$execs = @(
	'Exec("vrv_escape_aces.cfg"); // VRV hover aces, added by New-EscapeMenu.ps1',
	'Exec("vrv_escape_orders.cfg"); // VRV Orders page, added by New-EscapeMenu.ps1',
	'Exec("vrv_escape_heal.cfg"); // Heal All page, added by New-EscapeMenu.ps1',
	'Exec("vrv_escape_screen.cfg"); // VRV Screen page, added by New-EscapeMenu.ps1',
	'Exec("vrv_escape_jet.cfg"); // VRV Alt Jet page, added by New-EscapeMenu.ps1',
	'Exec("vrv_escape_keys.cfg"); // VRV Hotkeys page, added by New-EscapeMenu.ps1',
	'Exec("vrv_escape_crosshair.cfg"); // VRV Crosshair page, added by New-EscapeMenu.ps1',
	'Exec("vrv_escape_extras.cfg"); // VRV Extras page, added by New-EscapeMenu.ps1',
	'Exec("vrv_escape_graphic.cfg"); // VRV LOD models switch, added by New-EscapeMenu.ps1'
)

function Patch-MenuFile([string]$FileName, [System.Collections.IDictionary]$EventMap) {
	$target = $null
	foreach ($dir in $Source) {
		if (-not (Test-Path -LiteralPath $dir)) { continue }
		$target = Get-ChildItem -LiteralPath $dir -Recurse -File -Filter $FileName -ErrorAction SilentlyContinue | Select-Object -First 1
		if ($target) { break }
	}
	if (-not $target) { return $null }

	$text = $latin1.GetString([System.IO.File]::ReadAllBytes($target.FullName))
	$lines = [System.Collections.Generic.List[string]]::new()
	foreach ($l in ($text -split "`r?`n")) {
		# A file written earlier: drop VRV's lines, keep the game's.
		if ($l.Contains("VrvEscape") -or $l.Contains("vrv_escape_")) { continue }
		$lines.Add($l)
	}

	$inserts = @()
	$pageExecs = @()
	for ($i = 0; $i -lt $lines.Count; $i++) {
		if ($lines[$i] -match '^\s*Exec\("bzescape_[^"]+\.cfg"\);') { $pageExecs += $i }
	}
	if ($pageExecs.Count -eq 0) {
		Write-Warning "Escape screen ${target}: no page Exec lines; hover aces stay out of the Esc menu."
		return $null
	}
	$inserts += ,@(($pageExecs[$pageExecs.Count - 1] + 1), ($execs -join "`r`n"))

	foreach ($e in $EventMap.GetEnumerator()) {
		$at = @()
		for ($i = 0; $i -lt $lines.Count; $i++) {
			if ($lines[$i] -match "^\s*OnEvent\(`"$([regex]::Escape($e.Key))`"\)\s*$") { $at += $i }
		}
		if (($at.Count -ne 1) -or ($at[0] + 1 -ge $lines.Count) -or ($lines[$at[0] + 1].Trim() -ne "{")) {
			Write-Warning "Escape screen ${target}: event '$($e.Key)' not found once; hover aces stay out of the Esc menu."
			return $null
		}
		$open = $lines[$at[0] + 1]
		$indent = ([regex]::Match($open, '^\s*')).Value
		$close = -1
		for ($i = $at[0] + 2; $i -lt $lines.Count; $i++) {
			if ($lines[$i] -eq "$indent}") { $close = $i; break }
		}
		if ($close -lt 0) {
			Write-Warning "Escape screen ${target}: event '$($e.Key)' has no closing brace; hover aces stay out of the Esc menu."
			return $null
		}
		# T-705: |VrvEscapeGraphic is not touched here: the VRV UI timer shows
		# it by the tab the menu is on (UnitOrders::RefreshEscape).
		$insText = "$indent`t$($e.Value[0])(`"$window`");"
		if ($e.Value[1]) { foreach ($page in $pages) { $insText += "`r`n$indent`t$($e.Value[1])(`"$page`");" } }
		if($e.Key -eq 'Control::ActivateSelf') { $insText += "`r`n$indent`tCmd(`"script.vrv.escape.enter`"); // VrvEscape landing" }
		if($e.Key -eq 'Control::DeactivateSelf') { $insText += "`r`n$indent`tCmd(`"script.vrv.escape.leave`"); // VrvEscape paused preferences" }
		$navAction=if($e.Key -eq 'Control::ActivateSelf' -and $FileName -eq 'bznopause.cfg') {'Activate'} elseif($e.Key -in @('Control::ActivateSelf','Control::DeactivateSelf')) {'Deactivate'} elseif($FileName -eq 'bznopause.cfg' -and $e.Key -eq 'Game') {'FadeIn'} else {'FadeOut'}
		$insText += "`r`n$indent`t$navAction(`"|VrvEscapeNetwork`"); // VrvEscape MPI navigation"
		$inserts += ,@($close, $insText)
	}
	foreach ($ins in ($inserts | Sort-Object { $_[0] } -Descending)) {
		$lines.Insert($ins[0], $ins[1])
	}

	New-Item -ItemType Directory -Force $OutDir | Out-Null
	$out = Join-Path $OutDir $FileName
	[System.IO.File]::WriteAllBytes($out, $latin1.GetBytes(($lines -join "`r`n")))
	Write-Host "Escape screen: $out (from $($target.FullName))"
	return $out
}

$events = [ordered]@{
	"Control::ActivateSelf" = @("Activate", $null)
	"Control::DeactivateSelf" = @("Deactivate", "Deactivate")
	"Play" = @("FadeIn", "FadeOut")
	"Graphic" = @("FadeOut", "FadeOut")
	"Sound" = @("FadeOut", "FadeOut")
	"Load" = @("FadeOut", "FadeOut")
	"Input" = @("FadeOut", "FadeOut")
}

$nopauseEvents = [ordered]@{
	"Control::ActivateSelf" = @("Deactivate", "Deactivate")
	"Control::DeactivateSelf" = @("Deactivate", "Deactivate")
	"Play" = @("FadeIn", "FadeOut")
	"Graphic" = @("FadeOut", "FadeOut")
	"Sound" = @("FadeOut", "FadeOut")
	"Input" = @("FadeOut", "FadeOut")
	"Game" = @("FadeOut", "FadeOut")
}

$resEscape = Patch-MenuFile "bzescape.cfg" $events
if ($null -ne $resEscape) {
	$null = Patch-MenuFile "bznopause.cfg" $nopauseEvents
	return $resEscape
}
return $null
