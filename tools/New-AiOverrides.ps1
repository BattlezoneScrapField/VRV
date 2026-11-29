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
  AI settings of $CombatProfile: evasion, strafing and better aim, and
  UseSelectWeapon off, so the AI fires the weapon mask the mission DLL
  picks for each target (T-648; turrets too).
- Turrets (root class turrettank): the Hunt command, labelled
  "Defend Pools"; the mission DLL turns it into "deploy at a deployed pool,
  on the enemy's side".
- Scavengers (root class scavenger, scavengerh): the Hunt command, labelled
  "Find Pool"; the mission DLL turns that order into "find a free pool and
  deploy on it".
- Service trucks (root class service, serviceh): the Hunt command, labelled
  "Heal All"; the mission DLL turns it into "medic of the combat craft, or
  repair the base" (src/shared/HealAll.cpp).
- Quiet radio, every race: the units VRV gives orders to (combat craft,
  turrets, artillery, service trucks, scavengers, APCs) play $QuietWav, a short
  silence this script writes next to the ODFs, for every order report
  ($QuietMsgs: "On my way", "No mercy", "Target down", "Repair engaged",
  "Scavenger here"...). The mission DLL gives these units orders of its own
  all the time (Hunt, Defend, Defend Pools, Heal All, Find Pool, the
  scavengers' autonomy, reactive Go To) at priority 0, so that they stay
  the player's, and at priority 0 a unit says the report as if the player
  had ordered it; SetVerbose only silences priority 1 (GBD's LUA.md, AI
  Orders), and an ODF cannot change during a game. The game's reports go
  to [VrvRadio] of the same ODF, where the mission DLL finds them and plays
  them for the player's own orders (src/shared/UnitRadio.cpp), and for
  VRV's with "More orders" on. The lines a unit says when it is selected
  (select*Msg) stay, and so does diedMsg.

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
	[Parameter(Mandatory)] [string]$OutDir,
	# Ship only VRV edits; the native mission applies them to local originals.
	[switch]$RecipeOnly,
	# Developer bundle: export only VRV policy and silence; no source subjects.
	[switch]$PolicyOnly
)

$ErrorActionPreference = "Stop"
$latin1 = [System.Text.Encoding]::GetEncoding(28591)

# Root classes that get the combat profile / the scavenger "Find Pool".
$CombatClasses = @("wingman", "morphtank", "walker", "iv_walker", "fv_walker", "assaulttank", "assaulthover", "hover")
$ScavClasses = @("scavenger", "scavengerh")
$ServiceClasses = @("service", "serviceh")
$TurretClasses = @("turrettank")
# APCs get a hover trail in the air (see $ApcProfile).
$ApcClasses = @("apc")
# Root classes whose order reports are silent (see above), and the reports:
# every [CraftClass] *Msg of GBD's ODF.md that answers an order or tells of
# its end.
# APCs too: their hover holds and assault legs are orders of the mission DLL.
$QuietClasses = $CombatClasses + $TurretClasses + @("artillery") + $ServiceClasses + $ScavClasses + $ApcClasses
$QuietWav = "vrv_quiet.wav"
$QuietMsgs = [ordered]@{}
foreach ($k in @("goMsg", "goObjectMsg", "followMsg", "followMeMsg", "attackMsg", "repairMsg", "reloadMsg", "rescueMsg",
		"recycleMsg", "holdMsg", "stopMsg", "user1Msg", "user2Msg", "otherMsg", "deployedMsg", "packedMsg", "killedMsg")) {
	$QuietMsgs[$k] = "`"$QuietWav`""
}

# Plain AI processes replaced by AttachWingman (lower case).
$PlainProcesses = @("tankfriend", "tankenemy", "wingmanfriend", "wingmanenemy", "scoutfriend", "scoutenemy", "rockettankfriend", "rockettankenemy")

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
		# T-648: the AI fires the weapon mask the mission DLL picks per target
		# (src/shared/WeaponChoice.h). With the default (true) the engine's own
		# SelectWeapon resets the mask every turn: an ivtank fires its cannon only.
		"UseSelectWeapon" = "false"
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
$TurretProfile = [ordered]@{
	"CraftClass" = [ordered]@{
		"canHunt" = "1"
		"modeText11" = "`"Defend Pools`""
		"UseSelectWeapon" = "false"
	}
}
# APCs: Hunt (command 6) is VRV's Air Raid (AiDispatch.cpp).
$ApcOrdersProfile = [ordered]@{
	"CraftClass" = [ordered]@{
		"canHunt" = "1"
		"modeText11" = "`"Air Raid`""
	}
}
# The flying APC's light trail. The stock APC already has a thin
# emit_contrail2 on both dust hardpoints (hp_dust_1/2), but its flag mask
# switches it off while the craft is undeployed, i.e. in the air. The mask
# is widened and the effect kept to 25 m and up, moving: the trail follows
# the hover circle and the deployed APC on the ground stays clean.
$ApcProfile = [ordered]@{
	"effectMinAltitude1" = "25.0"
	"effectMaxAltitude1" = "1e6"
	"effectMinVelocity1" = "1.0"
	"effectMaxVelocity1" = "1e6"
	"effectFlags1" = "2147483647"
	"effectMinAltitude2" = "25.0"
	"effectMaxAltitude2" = "1e6"
	"effectMinVelocity2" = "1.0"
	"effectMaxVelocity2" = "1e6"
	"effectFlags2" = "2147483647"
}
# The AI Commander's craft settings (AI_Unit, ivcmdr_s.odf) plus elite combat evasion.
$CommanderProfile = [ordered]@{
	"CanAIPForceIdle" = "false"
	"DoIdleDispatch" = "false"
	"ClosestEnemyGoodEyes" = "true"
	"SitAttackAllowCounterattack" = "true"
	"SitAttackAllowIndependence" = "true"
	"OffensiveProcessIsTenaciousAITeam" = "true"
	"RetargetOnStrafe" = "true"
	"engageRange" = "175"
	"omegaScale" = "0.9"
	"alphaScale" = "0.6"
	"StrafeTimeBase3" = "4.5"
	"AttackTaskStrafeAfterFlee3" = "true"
	"AttackTaskStrafeToFleeTimeout3" = "85.0"
	"evadeRandomFactor3" = "25.0"
	"evadeSightFactor3" = "30.0"
	"evadeOrdnanceFactor3" = "35.0"
	"UseSelectWeapon" = "false"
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
	if($PolicyOnly) { break }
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

function Get-InheritedValue([string]$Name, [string]$Section, [string]$Key) {
	$seen=@{}
	for($depth=0;$depth -lt 8 -and $index.ContainsKey($Name);$depth++) {
		if($seen.ContainsKey($Name)) {return $null}; $seen[$Name]=$true
		$lines=Get-Lines $Name
		$value=Get-OdfValue $lines $Section $Key
		if($null -ne $value) {return $value}
		$parent=Get-OdfValue $lines 'GameObjectClass' 'classLabel'
		if(-not $parent) {return $null}; $Name=$parent.ToLowerInvariant()
	}
	return $null
}

# --------------------------------------------------------------------------

if (Test-Path -LiteralPath $OutDir) { Remove-Item -LiteralPath $OutDir -Recurse -Force }
New-Item -ItemType Directory -Force $OutDir | Out-Null

# $QuietWav: 50 ms of silence, PCM 22050 Hz mono 16-bit.
$samples = 1102
$wav = [System.IO.BinaryWriter]::new([System.IO.File]::Create((Join-Path $OutDir $QuietWav)))
try {
	$wav.Write([System.Text.Encoding]::ASCII.GetBytes("RIFF"))
	$wav.Write([int](36 + 2 * $samples))
	$wav.Write([System.Text.Encoding]::ASCII.GetBytes("WAVEfmt "))
	$wav.Write([int]16)
	$wav.Write([int16]1)     # PCM
	$wav.Write([int16]1)     # mono
	$wav.Write([int]22050)
	$wav.Write([int](22050 * 2))
	$wav.Write([int16]2)
	$wav.Write([int16]16)
	$wav.Write([System.Text.Encoding]::ASCII.GetBytes("data"))
	$wav.Write([int](2 * $samples))
	$wav.Write([byte[]]::new(2 * $samples))
} finally {
	$wav.Dispose()
}

if($RecipeOnly -or $PolicyOnly) {
	$policy=@('[VRVAiPolicy]', 'version = 1')
	foreach($entry in @(
		@('Class.combat',$CombatClasses), @('Class.scavenger',$ScavClasses),
		@('Class.service',$ServiceClasses), @('Class.turret',$TurretClasses),
		@('Class.apc',$ApcClasses),
		@('Class.quiet',$QuietClasses), @('PlainProcesses',$PlainProcesses))) {
		$policy+='['+$entry[0]+']'
		foreach($name in $entry[1]) { $policy+="$name = 1" }
	}
	foreach($entry in @(
		@('Craft.combat',$CombatProfile.CraftClass), @('Craft.scavenger',$ScavProfile.CraftClass),
		@('Craft.service',$ServiceProfile.CraftClass), @('Craft.turret',$TurretProfile.CraftClass),
		@('Craft.apc',$ApcProfile), @('Craft.apcorders',$ApcOrdersProfile.CraftClass),
		@('Quiet',$QuietMsgs), @('Commander',$CommanderProfile))) {
		$policy+='['+$entry[0]+']'
		foreach($key in $entry[1].Keys) { $policy+="$key = $($entry[1][$key])" }
	}
	[IO.File]::WriteAllBytes((Join-Path $OutDir 'vrv_ai_policy.ini'),$latin1.GetBytes(($policy -join "`r`n")+"`r`n"))
}
if($PolicyOnly) { Write-Host 'Native AI policy: own class rules, profiles and silence only.'; return }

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
	$isTurret = $TurretClasses -contains $rootClass
	$isApc = $ApcClasses -contains $rootClass
	$isQuiet = $QuietClasses -contains $rootClass
	$quiet = if ($isQuiet) { $QuietMsgs } else { $null }
	$hasHunt = $isCombat -or $isScav -or $isService -or $isTurret -or $isApc
	if (-not ($hasHunt -or $isQuiet -or $isApc)) { continue }
	$isRoot = -not $index.ContainsKey($label.ToLowerInvariant())

	$changes = [ordered]@{}
	$gameObject = [ordered]@{}
	# The game's reports this ODF sets itself, for the mission DLL (UnitRadio).
	$radio = [ordered]@{}
	if ($quiet) {
		foreach ($k in $quiet.Keys) {
			$v = Get-InheritedValue $name "CraftClass" $k
			if ($v) { $radio[$k] = "`"$v`"" }
		}
	}
	if ($isRoot) {
		$prof = if ($isCombat) { $CombatProfile } elseif ($isScav) { $ScavProfile } elseif ($isService) { $ServiceProfile }
			elseif ($isTurret) { $TurretProfile } elseif ($isApc) { $ApcOrdersProfile } else { $null }
		if ($prof) { foreach ($k in $prof["CraftClass"].Keys) { $changes[$k] = $prof["CraftClass"][$k] } }
		if ($quiet) { foreach ($k in $quiet.Keys) { $changes[$k] = $quiet[$k] } }
	} else {
		# A variant that turns the Hunt command back off itself.
		$hunt = Get-OdfValue $lines "CraftClass" "canHunt"
		if ($hasHunt -and $hunt -and ($hunt -match '^(?i)(0|f|n)')) { $changes["canHunt"] = "1" }
		# Explicit fields survive MPI's already-cached base prototypes.
		if ($quiet) {
			foreach ($k in $quiet.Keys) { $changes[$k] = $quiet[$k] }
		}
		# So does the weapon mask the mission DLL picks (T-648): a variant may
		# also set the key itself.
		if ($isCombat) { $changes["UseSelectWeapon"] = $CombatProfile["CraftClass"]["UseSelectWeapon"] }
		elseif ($isTurret) { $changes["UseSelectWeapon"] = $TurretProfile["CraftClass"]["UseSelectWeapon"] }
	}
	if ($isCombat) {
		$mortarTasks = @('MortarBikeAttack', 'MortarBikeSubAttack')
		if ((Get-InheritedValue $name 'CraftClass' 'attackTask') -in $mortarTasks -or
			(Get-InheritedValue $name 'CraftClass' 'subAttackTask') -in $mortarTasks) {
			$changes['UseSelectWeapon'] = 'true'
		}
		foreach ($k in @("aiName", "aiName2")) {
			$v = Get-OdfValue $lines "GameObjectClass" $k
			if ($v -and ($PlainProcesses -contains $v.ToLowerInvariant())) { $gameObject[$k] = "`"AttachWingman`"" }
		}
	}
	# The flying APC's own trail, on root and variants alike (effect fields
	# live in [GameObjectClass]; see $ApcProfile).
	if ($isApc) {
		foreach ($k in $ApcProfile.Keys) { $gameObject[$k] = $ApcProfile[$k] }
	}
	if (($changes.Count -eq 0) -and ($gameObject.Count -eq 0)) { continue }

	$list = [System.Collections.Generic.List[string]]::new()
	$list.Add("// VRV AI override of $([System.IO.Path]::GetFileName($index[$name])), written by New-AiOverrides.ps1 at install.")
	foreach ($l in $lines) { $list.Add($l) }
	if ($gameObject.Count -gt 0) { Set-OdfValues $list "GameObjectClass" $gameObject }
	if ($changes.Count -gt 0) { Set-OdfValues $list "CraftClass" $changes }
	if ($radio.Count -gt 0) { Set-OdfValues $list "VrvRadio" $radio }

	$out = Join-Path $OutDir ([System.IO.Path]::GetFileName($index[$name]))
	if ($RecipeOnly) {
		$recipe = @('[VRVRecipe]', "source = $name.odf", '[Set.GameObjectClass]')
		foreach ($key in $gameObject.Keys) { $recipe += "$key = $($gameObject[$key])" }
		$recipe += '[Set.CraftClass]'
		foreach ($key in $changes.Keys) { $recipe += "$key = $($changes[$key])" }
		$recipe += '[Remember.CraftClass]'
		if($isQuiet) { foreach ($key in $QuietMsgs.Keys) { $recipe += "$key = 1" } }
		[IO.File]::WriteAllBytes((Join-Path $OutDir "$name.vrvpatch"), $latin1.GetBytes(($recipe -join "`r`n") + "`r`n"))
	} else {
		[System.IO.File]::WriteAllBytes($out, $latin1.GetBytes(($list -join "`r`n")))
	}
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
	$list.Add("aiName = `"AttachWingman`"")
	$list.Add("aiName2 = `"AttachWingman`"")
	$list.Add("")
	$list.Add("[CraftClass]")
	foreach ($k in $CommanderProfile.Keys) { $list.Add("$k = $($CommanderProfile[$k])") }
	[System.IO.File]::WriteAllBytes((Join-Path $OutDir "$cmdr.odf"), $latin1.GetBytes(($list -join "`r`n") + "`r`n"))
	$commanders++
}

Write-Host "AI overrides: $written ODF(s), $roots root(s); $commanders commander ODF(s)"
return $written
