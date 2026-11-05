<#
.SYNOPSIS
Checks New-AiOverrides.ps1 on a small set of fixture ODFs: the AI Commander
craft per scout variant, the service truck's "Heal All", the turret
"Defend Pools" (Hunt), the stock Pick Me Up and morph commands, the silent
attack and kill reports and the flying APC's trail.
#>
[CmdletBinding()]
Param()

$ErrorActionPreference = 'Stop'
$work = Join-Path ([IO.Path]::GetTempPath()) "VRV-aioverrides-$([guid]::NewGuid().ToString('N'))"
$source = Join-Path $work 'source'
$out = Join-Path $work 'out'
New-Item -ItemType Directory -Force $source | Out-Null
$script:checks = 0

function Assert([bool]$Condition, [string]$Message) {
	$script:checks++
	if (-not $Condition) { throw $Message }
}

function Write-Odf([string]$Name, [string]$Text) {
	[IO.File]::WriteAllText((Join-Path $source "$Name.odf"), $Text, [Text.Encoding]::ASCII)
}

try {
	Write-Odf 'ivscout' "[GameObjectClass]`r`nclassLabel = `"wingman`"`r`naiName = `"ScoutFriend`"`r`n[CraftClass]`r`n"
	Write-Odf 'ivscout_vsr' "[GameObjectClass]`r`nclassLabel = `"ivscout`"`r`n"
	Write-Odf 'fvscout12smartvsr' "[GameObjectClass]`r`nclassLabel = `"wingman`"`r`n"
	Write-Odf 'ivserv' "[GameObjectClass]`r`nclassLabel = `"service`"`r`n[CraftClass]`r`n"
	Write-Odf 'ivturr' "[GameObjectClass]`r`nclassLabel = `"turrettank`"`r`n"
	Write-Odf 'fvtank' "[GameObjectClass]`r`nclassLabel = `"morphtank`"`r`n[CraftClass]`r`n"
	Write-Odf 'ivtank' "[GameObjectClass]`r`nclassLabel = `"wingman`"`r`n[CraftClass]`r`nselectAttackMsg = `"ivtank02.wav`"`r`ngoMsg = `"ivtank04.wav`"`r`nattackMsg = `"ivtank06.wav`"`r`nkilledMsg = `"ivtank07.wav`"`r`n"
	Write-Odf 'ivscav' "[GameObjectClass]`r`nclassLabel = `"scavenger`"`r`n[CraftClass]`r`nuser1Msg = `"ivscav01.wav`"`r`n"
	Write-Odf 'ivtank_vsr' "[GameObjectClass]`r`nclassLabel = `"ivtank`"`r`n[CraftClass]`r`nkilledMsg = `"ivtank07.wav`"`r`n"
	Write-Odf 'ivtank_plain' "[GameObjectClass]`r`nclassLabel = `"ivtank`"`r`n[CraftClass]`r`n"
	Write-Odf 'ivartl' "[GameObjectClass]`r`nclassLabel = `"artillery`"`r`n[CraftClass]`r`nattackMsg = `"ivartl06.wav`"`r`n"
	# Other races: a Scion truck of its own class, a variant with its own report.
	Write-Odf 'fvserv' "[GameObjectClass]`r`nclassLabel = `"serviceh`"`r`n[CraftClass]`r`notherMsg = `"fvserv14.wav`"`r`n"
	Write-Odf 'fvserv_vsr' "[GameObjectClass]`r`nclassLabel = `"fvserv`"`r`n[CraftClass]`r`notherMsg = `"fvserv14.wav`"`r`n"
	Write-Odf 'ivwalk' "[GameObjectClass]`r`nclassLabel = `"iv_walker`"`r`n[CraftClass]`r`ngoMsg = `"ivwalk05.wav`"`r`nattackMsg = `"ivwalk06.wav`"`r`n"
	Write-Odf 'fvwalk' "[GameObjectClass]`r`nclassLabel = `"fv_walker`"`r`n[CraftClass]`r`ngoMsg = `"fvwalk05.wav`"`r`nattackMsg = `"fvwalk06.wav`"`r`n"
	# Stock APC: a thin contrail on both dust hardpoints, switched off while
	# the craft is undeployed (in the air) by the flag mask.
	Write-Odf 'ivapc' "[GameObjectClass]`r`nclassLabel = `"apc`"`r`neffectHard1 = `"hp_dust_1`"`r`neffectName1 = `"emit_contrail2`"`r`neffectFlags1 = 2147483639`r`neffectHard2 = `"hp_dust_2`"`r`neffectName2 = `"emit_contrail2`"`r`neffectFlags2 = 2147483639`r`n[CraftClass]`r`n"
	Write-Odf 'ivapc_vsr' "[GameObjectClass]`r`nclassLabel = `"ivapc`"`r`n[CraftClass]`r`n"

	& (Join-Path $PSScriptRoot 'New-AiOverrides.ps1') -Source @($source) -OutDir $out | Out-Null

	foreach ($pair in @(@{ Cmdr = 'ivcmdr'; Scout = 'ivscout' }, @{ Cmdr = 'ivcmdr_vsr'; Scout = 'ivscout_vsr' })) {
		$file = Join-Path $out "$($pair.Cmdr).odf"
		Assert (Test-Path $file) "$($pair.Cmdr).odf was not written."
		$text = [IO.File]::ReadAllText($file)
		Assert ($text -match "(?m)^classLabel = `"$($pair.Scout)`"") "$($pair.Cmdr) must inherit $($pair.Scout)."
		Assert ($text -match '(?m)^unitName = "Commander"') "$($pair.Cmdr) must be named Commander."
		foreach ($key in @('CanAIPForceIdle = false', 'DoIdleDispatch = false', 'OffensiveProcessIsTenaciousAITeam = true')) {
			Assert ($text.Contains($key)) "$($pair.Cmdr) lacks '$key'."
		}
		Assert ($text.IndexOf('[CraftClass]') -lt $text.IndexOf('CanAIPForceIdle')) "$($pair.Cmdr): AI keys must be in [CraftClass]."
	}
	Assert (-not (Test-Path (Join-Path $out 'fvcmdr12smartvsr.odf'))) 'Only <r>vscout<_variant> names get a commander.'
	$turr = Join-Path $out 'ivturr.odf'
	Assert (Test-Path $turr) 'The turret got no override.'
	$text = [IO.File]::ReadAllText($turr)
	Assert ($text -match '(?m)^canHunt = 1') 'The turret needs the Hunt command.'
	Assert ($text -match '(?m)^modeText11 = "Defend Pools"') 'The turret Hunt command must read "Defend Pools".'
	Assert ($text -notmatch 'AttachWingman') 'Turrets keep their own AI process.'
	Assert ($text -match '(?m)^UseSelectWeapon = false') 'Turrets fire the weapon mask the mission DLL picks (T-648).'

	$scout = [IO.File]::ReadAllText((Join-Path $out 'ivscout.odf'))
	Assert ($scout -notmatch 'modeText7|canRescue') 'Pick Me Up (slot 5) stays the stock command.'
	Assert ($scout -match '(?m)^aiName = "AttachWingman"') 'Scouts get AttachWingman so ScoutProcess never spams UserTarget.'

	$morph = [IO.File]::ReadAllText((Join-Path $out 'fvtank.odf'))
	Assert ($morph -match '(?m)^canHunt = 1') 'Morph craft get the combat profile.'
	Assert ($morph -match '(?m)^UseSelectWeapon = false') 'Combat craft fire the weapon mask the mission DLL picks (T-648).'
	Assert ($morph -notmatch 'modeText2[89]|modeText30') 'The Scion morph commands (slots 7, 8) stay the stock ones.'

	$serv = Join-Path $out 'ivserv.odf'
	Assert (Test-Path $serv) 'The service truck got no override.'
	$text = [IO.File]::ReadAllText($serv)
	Assert ($text -match '(?m)^canHunt = 1') 'The service truck needs the Hunt command.'
	Assert ($text -match '(?m)^modeText11 = "Heal All"') 'The service truck Hunt command must read "Heal All".'

	$quiet = Join-Path $out 'vrv_quiet.wav'
	Assert (Test-Path $quiet) 'The silent report sound was not written.'
	$bytes = [IO.File]::ReadAllBytes($quiet)
	Assert (([Text.Encoding]::ASCII.GetString($bytes, 0, 4) -eq 'RIFF') -and ([BitConverter]::ToInt32($bytes, 4) -eq $bytes.Length - 8)) 'vrv_quiet.wav is not a valid RIFF file.'
	Assert ([BitConverter]::ToInt32($bytes, 40) -eq $bytes.Length - 44) 'vrv_quiet.wav: the data size is wrong.'
	$tank = [IO.File]::ReadAllText((Join-Path $out 'ivtank.odf'))
	Assert (($tank -match '(?m)^attackMsg = "vrv_quiet.wav"') -and ($tank -match '(?m)^killedMsg = "vrv_quiet.wav"')) 'Combat craft must report attacks and kills silently.'
	Assert ($tank -match '(?m)^goMsg = "vrv_quiet.wav"') 'Every order report of combat craft is silent.'
	Assert ($tank -match '(?m)^selectAttackMsg = "ivtank02.wav"') 'The selection lines stay the stock ones.'
	$radio = [regex]::Match($tank, '(?s)\[VrvRadio\](.*)$').Groups[1].Value
	Assert (($radio -match '(?m)^goMsg = "ivtank04.wav"') -and ($radio -match '(?m)^killedMsg = "ivtank07.wav"')) 'The game''s reports must be kept in [VrvRadio] for the DLL.'
	Assert ($radio -notmatch 'vrv_quiet|selectAttackMsg') '[VrvRadio] holds only the game''s order reports.'
	$variant = [IO.File]::ReadAllText((Join-Path $out 'ivtank_vsr.odf'))
	Assert ($variant -match '(?m)^killedMsg = "vrv_quiet.wav"') 'A variant with its own kill report must be silenced too.'
	Assert ($variant -match '(?m)^attackMsg = "vrv_quiet.wav"') 'Variants explicitly silence inherited reports even when MPI cached the original base.'
	Assert ($variant -match '(?m)^UseSelectWeapon = false') 'Variants explicitly fire the DLL''s weapon mask even when MPI cached the original base (T-648).'
	Assert ([IO.File]::ReadAllText((Join-Path $out 'ivcmdr.odf')) -match '(?m)^UseSelectWeapon = false') 'The AI Commander fires the DLL''s weapon mask (T-648).'
	Assert (Test-Path (Join-Path $out 'ivtank_plain.odf')) 'Variants without direct voice fields still need explicit MPI quiet overrides.'
	$artl = [IO.File]::ReadAllText((Join-Path $out 'ivartl.odf'))
	Assert ($artl -match '(?m)^attackMsg = "vrv_quiet.wav"') 'Artillery (Defend) must report attacks silently.'
	Assert ($artl -notmatch 'canHunt') 'Artillery gets no Hunt command.'
	foreach ($key in @('goMsg', 'goObjectMsg', 'attackMsg', 'user1Msg', 'otherMsg', 'followMsg', 'holdMsg')) {
		Assert ($text -match "(?m)^$key = `"vrv_quiet.wav`"") "Service trucks must play $key silently (Heal All)."
	}
	$scav = Join-Path $out 'ivscav.odf'
	Assert ((Test-Path $scav) -and ([IO.File]::ReadAllText($scav) -match '(?m)^user1Msg = "vrv_quiet.wav"')) 'Scavengers (autonomy) must report silently.'
	foreach ($name in @('fvserv', 'fvserv_vsr')) {
		$file = Join-Path $out "$name.odf"
		Assert ((Test-Path $file) -and ([IO.File]::ReadAllText($file) -match '(?m)^otherMsg = "vrv_quiet.wav"')) "$name (Scion) must say 'Repair engaged' silently."
	}
	foreach ($name in @('ivwalk', 'fvwalk')) {
		$file = Join-Path $out "$name.odf"
		Assert (Test-Path $file) "$name got no override."
		$wtxt = [IO.File]::ReadAllText($file)
		Assert (($wtxt -match '(?m)^canHunt = 1') -and ($wtxt -match '(?m)^goMsg = "vrv_quiet.wav"') -and ($wtxt -match '(?m)^attackMsg = "vrv_quiet.wav"')) "$name must get Hunt and silent reports."
	}
	Assert ($tank -match '(?m)^otherMsg = "vrv_quiet.wav"') 'Combat craft must take VRV''s Hunt orders silently (otherMsg).'

	# The APC hover trail: the stock effect stays, its gates now allow the
	# flying (undeployed, moving) craft. Both hardpoints, root and variant.
	$apc = [IO.File]::ReadAllText((Join-Path $out 'ivapc.odf'))
	foreach ($n in @(1, 2)) {
		Assert ($apc -match "(?m)^effectName$n = `"emit_contrail2`"") "APC effect $n must keep the stock contrail."
		Assert ($apc -match "(?m)^effectFlags$n = 2147483647") "APC effect $n must be enabled in flight (flags)."
		Assert ($apc -match "(?m)^effectMinAltitude$n = 25\.0") "APC effect $n must start at 25 m."
		Assert ($apc -match "(?m)^effectMaxAltitude$n = 1e6") "APC effect $n must reach any altitude."
		Assert ($apc -match "(?m)^effectMinVelocity$n = 1\.0") "APC effect $n must need motion."
	}
	$apcVariant = [IO.File]::ReadAllText((Join-Path $out 'ivapc_vsr.odf'))
	Assert ($apcVariant -match '(?m)^effectFlags1 = 2147483647') 'An APC variant must get the trail even when it sets no effect fields.'
	Assert ($tank -notmatch 'effectFlags1 = 2147483647') 'The APC trail must not leak into other craft.'

	Write-Host "PASS: $script:checks checks; commander craft, Heal All, Defend Pools, stock slots kept, silent attack reports."
} finally {
	Remove-Item -Recurse -Force $work -ErrorAction SilentlyContinue
}
