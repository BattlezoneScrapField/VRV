<#
.SYNOPSIS
Writes VRV's AI overrides: patched copies of the player's own installed unit
ODFs, made at install time.

.DESCRIPTION
VRV ships no unit data of VSR or of the stock game. This script reads the
ODFs the player already has (VSR, its asset packs, the stock game), in the
game's own search order, and writes changed copies under the same names into
VRV's data folder, which the game searches first:

- Combat craft (root class wingman, morphtank, walker, assaulttank,
  assaulthover): the Hunt command (canHunt), the AttachWingman AI process in
  place of the plain tank/wingman/scout processes (it can hunt, strafes when
  hit, turns on whoever shoots it and jumps when it cannot hit), and the
  AI settings of $CombatProfile: evasion, strafing and better aim.
- Scavengers (root class scavenger, scavengerh): the Hunt command, labelled
  "Find Pool"; the mission DLL turns that order into "find a free pool and
  deploy on it".
- Service trucks (root class service, serviceh): the Hunt command, labelled
  "Heal All"; the mission DLL turns it into "repair the base, then whatever
  else needs it" (src/shared/UnitOrders.cpp).

New ODFs for the AI Commander (AI_Unit's BZCC Stock Expansion, ivcmdr_s.odf):
for every scout "<r>vscout<variant>" the game has, "<r>vcmdr<variant>"
inherits it as unitName "Commander" with AI_Unit's commander AI settings:
the AIP cannot take it over or send it away, and it keeps after its target.

Only root ODFs (whose classLabel is a class, not another ODF) get the
profile; their variants inherit it through ODF inheritance unless they set a
value themselves. A variant is copied only when it names a plain process in
aiName/aiName2 or turns canHunt off itself.

Every value comes from the BZCC ODF documentation (GBD's ODF.md); the numbers
are VRV's own.

.PARAMETER Source
Data folders in the game's search order (highest priority first).

.PARAMETER OutDir
Folder for the patched ODFs (inside VRV's data, searched before Source).
#>
[CmdletBinding()]
Param(
	[Parameter(Mandatory)] [string[]]$Source,
	[Parameter(Mandatory)] [string]$OutDir
)

$ErrorActionPreference = "Stop"
$latin1 = [System.Text.Encoding]::GetEncoding(28591)

# Root classes that get the combat profile / the scavenger "Find Pool".
$CombatClasses = @("wingman", "morphtank", "walker", "assaulttank", "assaulthover")
$ScavClasses = @("scavenger", "scavengerh")
$ServiceClasses = @("service", "serviceh")

# Plain AI processes replaced by AttachWingman (lower case).
$PlainProcesses = @("tankfriend", "tankenemy", "wingmanfriend", "wingmanenemy", "scoutfriend", "scoutenemy")

# VRV's AI profile for combat craft. Skill-indexed keys are 0..3.
$CombatProfile = [ordered]@{
	"CraftClass" = [ordered]@{
		"canHunt" = "1"
		"RetargetOnStrafe" = "true"
		"ClosestEnemyGoodEyes" = "true"
		"SitAttackAllowCounterattack" = "true"
		"omegaScale" = "0.75"
		"alphaScale" = "0.4"
		"StrafeTimeBase0" = "1.0"; "StrafeTimeBase1" = "1.5"; "StrafeTimeBase2" = "3.0"; "StrafeTimeBase3" = "4.0"
		"AttackTaskStrafeAfterFlee0" = "true"; "AttackTaskStrafeAfterFlee1" = "true"
		"AttackTaskStrafeAfterFlee2" = "true"; "AttackTaskStrafeAfterFlee3" = "true"
		"AttackTaskStrafeToFleeTimeout0" = "25.0"; "AttackTaskStrafeToFleeTimeout1" = "40.0"
		"AttackTaskStrafeToFleeTimeout2" = "60.0"; "AttackTaskStrafeToFleeTimeout3" = "75.0"
		"evadeRandomFactor0" = "5.0"; "evadeRandomFactor1" = "10.0"; "evadeRandomFactor2" = "15.0"; "evadeRandomFactor3" = "20.0"
		"evadeSightFactor0" = "10.0"; "evadeSightFactor1" = "15.0"; "evadeSightFactor2" = "20.0"; "evadeSightFactor3" = "25.0"
		"evadeOrdnanceFactor0" = "5.0"; "evadeOrdnanceFactor1" = "10.0"; "evadeOrdnanceFactor2" = "15.0"; "evadeOrdnanceFactor3" = "25.0"
	}
}
$ScavProfile = [ordered]@{
	"CraftClass" = [ordered]@{
		"canHunt" = "1"
		"modeText11" = "`"Find Pool`""
	}
}
$ServiceProfile = [ordered]@{
	"CraftClass" = [ordered]@{
		"canHunt" = "1"
		"modeText11" = "`"Heal All`""
	}
}
# The AI Commander's craft settings (AI_Unit, ivcmdr_s.odf).
$CommanderProfile = [ordered]@{
	"CanAIPForceIdle" = "false"
	"DoIdleDispatch" = "false"
	"ClosestEnemyGoodEyes" = "true"
	"SitAttackAllowCounterattack" = "true"
	"SitAttackAllowIndependence" = "true"
	"OffensiveProcessIsTenaciousAITeam" = "true"
	"RetargetOnStrafe" = "true"
	"engageRange" = "175"
}

# --------------------------------------------------------------------------
# ODF text helpers

function Get-OdfValue([string[]]$Lines, [string]$Section, [string]$Key) {
	$current = ""
	$value = $null
	foreach ($line in $Lines) {
		$t = $line.Trim()
		if ($t -match '^\[([^\]]+)\]') { $current = $Matches[1].Trim(); continue }
		if ($current -ne $Section) { continue }
		if ($t -match "^(?i)$([regex]::Escape($Key))\s*=\s*(.*)$") {
			$v = $Matches[1] -replace '\s*(//|;).*$', ''
			$value = $v.Trim().Trim('"')
		}
	}
	return $value
}

# Sets Key = Value in Section: replaces the line when the key is there, else
# adds it at the end of the section (the section is added when missing).
function Set-OdfValues([System.Collections.Generic.List[string]]$Lines, [string]$Section, $Values) {
	foreach ($key in $Values.Keys) {
		$newLine = "$key = $($Values[$key]) // VRV"
		$current = ""
		$sectionEnd = -1
		$found = $false
		for ($i = 0; $i -lt $Lines.Count; $i++) {
			$t = $Lines[$i].Trim()
			if ($t -match '^\[([^\]]+)\]') {
				if ($current -eq $Section) { $sectionEnd = $i }
				$current = $Matches[1].Trim()
				continue
			}
			if (($current -eq $Section) -and ($t -match "^(?i)$([regex]::Escape($key))\s*=")) {
				$Lines[$i] = $newLine
				$found = $true
			}
		}
		if ($found) { continue }
		if ($current -eq $Section) { $sectionEnd = $Lines.Count }
		if ($sectionEnd -lt 0) {
			$Lines.Add("")
			$Lines.Add("[$Section]")
			$Lines.Add($newLine)
		} else {
			# Before the blank lines that end the section.
			$at = $sectionEnd
			while (($at -gt 0) -and ($Lines[$at - 1].Trim() -eq "")) { $at-- }
			$Lines.Insert($at, $newLine)
		}
	}
}

# --------------------------------------------------------------------------
# Index of every ODF the game can see, first in search order wins.

$index = @{}
foreach ($dir in $Source) {
	if (-not (Test-Path -LiteralPath $dir)) { continue }
	Get-ChildItem -LiteralPath $dir -Recurse -File -Filter "*.odf" -ErrorAction SilentlyContinue | ForEach-Object {
		$name = $_.BaseName.ToLowerInvariant()
		if (-not $index.ContainsKey($name)) { $index[$name] = $_.FullName }
	}
}

$linesCache = @{}
function Get-Lines([string]$Name) {
	if (-not $linesCache.ContainsKey($Name)) {
		$linesCache[$Name] = [string[]]($latin1.GetString([System.IO.File]::ReadAllBytes($index[$Name])) -split "`r?`n")
	}
	return $linesCache[$Name]
}

# Root class of an ODF: follow classLabel through ODF names.
function Get-RootClass([string]$Name) {
	$seen = @{}
	$n = $Name
	for ($depth = 0; $depth -lt 8; $depth++) {
		if ($seen.ContainsKey($n)) { return $null }
		$seen[$n] = $true
		$label = Get-OdfValue (Get-Lines $n) "GameObjectClass" "classLabel"
		if (-not $label) { return $null }
		$l = $label.ToLowerInvariant()
		if (-not $index.ContainsKey($l)) { return $l }
		$n = $l
	}
	return $null
}

# --------------------------------------------------------------------------

if (Test-Path -LiteralPath $OutDir) { Remove-Item -LiteralPath $OutDir -Recurse -Force }
New-Item -ItemType Directory -Force $OutDir | Out-Null

$written = 0
$roots = 0
foreach ($name in @($index.Keys | Sort-Object)) {
	$lines = Get-Lines $name
	$label = Get-OdfValue $lines "GameObjectClass" "classLabel"
	if (-not $label) { continue }
	$rootClass = Get-RootClass $name
	$isCombat = $CombatClasses -contains $rootClass
	$isScav = $ScavClasses -contains $rootClass
	$isService = $ServiceClasses -contains $rootClass
	if (-not ($isCombat -or $isScav -or $isService)) { continue }
	$isRoot = -not $index.ContainsKey($label.ToLowerInvariant())

	$changes = [ordered]@{}
	$gameObject = [ordered]@{}
	if ($isRoot) {
		$prof = if ($isCombat) { $CombatProfile } elseif ($isScav) { $ScavProfile } else { $ServiceProfile }
		foreach ($k in $prof["CraftClass"].Keys) { $changes[$k] = $prof["CraftClass"][$k] }
	} else {
		$hunt = Get-OdfValue $lines "CraftClass" "canHunt"
		if ($hunt -and ($hunt -match '^(?i)(0|f|n)')) { $changes["canHunt"] = "1" }
	}
	if ($isCombat) {
		foreach ($k in @("aiName", "aiName2")) {
			$v = Get-OdfValue $lines "GameObjectClass" $k
			if ($v -and ($PlainProcesses -contains $v.ToLowerInvariant())) { $gameObject[$k] = "`"AttachWingman`"" }
		}
	}
	if (($changes.Count -eq 0) -and ($gameObject.Count -eq 0)) { continue }

	$list = [System.Collections.Generic.List[string]]::new()
	$list.Add("// VRV AI override of $([System.IO.Path]::GetFileName($index[$name])), written by New-AiOverrides.ps1 at install.")
	foreach ($l in $lines) { $list.Add($l) }
	if ($gameObject.Count -gt 0) { Set-OdfValues $list "GameObjectClass" $gameObject }
	if ($changes.Count -gt 0) { Set-OdfValues $list "CraftClass" $changes }

	$out = Join-Path $OutDir ([System.IO.Path]::GetFileName($index[$name]))
	[System.IO.File]::WriteAllBytes($out, $latin1.GetBytes(($list -join "`r`n")))
	$written++
	if ($isRoot) { $roots++ }
}

# AI Commander craft: one per scout and variant (ivscout_vsr -> ivcmdr_vsr).
$commanders = 0
foreach ($name in @($index.Keys | Sort-Object)) {
	if ($name -notmatch '^([a-z])vscout(_[a-z0-9]+)?$') { continue }
	$cmdr = "$($Matches[1])vcmdr$($Matches[2])" # before Get-RootClass, which reuses $Matches
	if ((Get-RootClass $name) -notin $CombatClasses) { continue }
	if ($index.ContainsKey($cmdr)) { continue } # the game has one of its own
	$list = [System.Collections.Generic.List[string]]::new()
	$list.Add("// VRV AI Commander craft, written by New-AiOverrides.ps1 at install from $name.")
	$list.Add("// Idea and AI settings: AI_Unit's BZCC Stock Expansion (ivcmdr_s.odf).")
	$list.Add("[GameObjectClass]")
	$list.Add("classLabel = `"$name`"")
	$list.Add("unitName = `"Commander`"")
	$list.Add("")
	$list.Add("[CraftClass]")
	foreach ($k in $CommanderProfile.Keys) { $list.Add("$k = $($CommanderProfile[$k])") }
	[System.IO.File]::WriteAllBytes((Join-Path $OutDir "$cmdr.odf"), $latin1.GetBytes(($list -join "`r`n") + "`r`n"))
	$commanders++
}

Write-Host "AI overrides: $written ODF(s), $roots root(s); $commanders commander ODF(s)"
return $written
