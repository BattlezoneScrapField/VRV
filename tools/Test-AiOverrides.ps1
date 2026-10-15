<#
.SYNOPSIS
Checks New-AiOverrides.ps1 on a small set of fixture ODFs: the AI Commander
craft per scout variant and the service truck's "Heal All" command.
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
	Assert (-not (Test-Path (Join-Path $out 'ivturr.odf'))) 'Turrets get no override.'

	$serv = Join-Path $out 'ivserv.odf'
	Assert (Test-Path $serv) 'The service truck got no override.'
	$text = [IO.File]::ReadAllText($serv)
	Assert ($text -match '(?m)^canHunt = 1') 'The service truck needs the Hunt command.'
	Assert ($text -match '(?m)^modeText11 = "Heal All"') 'The service truck Hunt command must read "Heal All".'

	Write-Host "PASS: $script:checks checks; commander craft and Heal All."
} finally {
	Remove-Item -Recurse -Force $work -ErrorAction SilentlyContinue
}
