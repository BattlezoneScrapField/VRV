<#
.SYNOPSIS
Installs a local VRV test build into Battlezone Combat Commander.

.DESCRIPTION
Creates, inside the BZCC folder:
  VRV.cfg            core config that loads VRV first, then the VSR data
  VRV\Core\          VRV data overrides copied from mod\Data, AI overrides and
                     the key file (tools\New-AiOverrides.ps1, New-KeyBindings.ps1), and
  VRV\Core\Missions\ VRV mission DLLs copied from build\<Config>
  VRV\deps\...       directory junctions to the installed VSR workshop items
  VRV.bat            launcher (starts battlezone2.exe with /config VRV.cfg)
  steam_appid.txt     only if missing; stops the exe from relaunching itself
                      through Steam, which would append the Steam launch options

Nothing that Steam owns is modified. Run with -Uninstall to remove all of it.

.PARAMETER BzDir
The BZCC install folder (the one holding battlezone2.exe).

.PARAMETER Config
Which build to install: release or debug.

.PARAMETER KeepVsrLuaMission
Use the LuaMission.dll that ships with VSR instead of the stock BZCC one.
The stock one exports the Lua C API, which ExtraUtilities2 needs.

.PARAMETER Uninstall
Remove VRV.cfg, VRV.bat and the VRV folder from the BZCC folder.
#>
[CmdletBinding()]
Param(
	[string]$BzDir = "V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R",
	[ValidateSet("release", "debug")]
	[string]$Config = "release",
	[switch]$KeepVsrLuaMission,
	[switch]$Uninstall
)

$ErrorActionPreference = "Stop"
$Repo = $PSScriptRoot
$Target = Join-Path $BzDir "VRV"

# VSR config mod plus its asset packs, in the order VSR's 1325933293.ini lists them.
$VsrId = "1325933293"
$AssetIds = @("3532748119", "1329659846", "2785557433", "2785542655", "2814914461", "2049956570", "3493379153", "2467249743")

function Remove-VRV {
	if (Test-Path $Target) {
		# Remove junctions first so the delete never follows them into the workshop folders.
		$deps = Join-Path $Target "deps"
		if (Test-Path $deps) {
			Get-ChildItem $deps -Force | ForEach-Object { cmd /c rmdir "$($_.FullName)" | Out-Null }
		}
		Remove-Item -Recurse -Force $Target
	}
	foreach ($f in @("VRV.cfg", "VRV.bat")) {
		$p = Join-Path $BzDir $f
		if (Test-Path $p) { Remove-Item -Force $p }
	}
	# steam_appid.txt is removed only when this script created it.
	$marker = Join-Path $BzDir "VRV.steam_appid.created"
	if (Test-Path $marker) {
		Remove-Item -Force (Join-Path $BzDir "steam_appid.txt") -ErrorAction SilentlyContinue
		Remove-Item -Force $marker
	}
}

if (-not (Test-Path (Join-Path $BzDir "battlezone2.exe"))) {
	throw "battlezone2.exe not found in '$BzDir'. Pass -BzDir."
}
# Reinstalling removes the VRV folder first: with the game running that
# deletes the data junctions under it and then stops at the locked DLLs.
if (Get-Process battlezone2 -ErrorAction SilentlyContinue) {
	throw "Battlezone Combat Commander is running. Close the game, then run this again."
}

if ($Uninstall) {
	Remove-VRV
	Write-Host "VRV removed from $BzDir"
	return
}

$Build = Join-Path $Repo "build\$Config"
$Dlls = @("Strategy02", "Instant", "deathmatch01", "mpinstant", "StratCTF")
foreach ($d in $Dlls) {
	if (-not (Test-Path (Join-Path $Build "$d.dll"))) {
		throw "$d.dll missing in $Build. Run build.cmd $Config first."
	}
}

$Workshop = Join-Path (Split-Path (Split-Path $BzDir -Parent) -Parent) "workshop\content\624970"
$sources = [ordered]@{ "VSR" = Join-Path $Workshop "$VsrId\VSR" }
foreach ($id in $AssetIds) { $sources[$id] = Join-Path $Workshop $id }
$missing = $sources.GetEnumerator() | Where-Object { -not (Test-Path $_.Value) }
if ($missing) {
	$list = ($missing | ForEach-Object { $_.Key }) -join ", "
	throw "Workshop items not installed: $list. Subscribe to VSR on Steam and let it download."
}

Remove-VRV
$Core = Join-Path $Target "Core"
# The game looks mission DLLs up as "missions\<name>.dll" under an added directory.
$Missions = Join-Path $Core "Missions"
New-Item -ItemType Directory -Force $Missions | Out-Null
New-Item -ItemType Directory -Force (Join-Path $Target "deps") | Out-Null

$data = Join-Path $Repo "mod\Data"
if (Test-Path $data) {
	Copy-Item -Recurse -Force (Join-Path $data "*") $Core
}

foreach ($d in $Dlls) {
	Copy-Item (Join-Path $Build "$d.dll") $Missions
	Copy-Item (Join-Path $Build "$d.pdb") $Missions
}
if (-not $KeepVsrLuaMission) {
	Copy-Item (Join-Path $BzDir "Missions\LuaMission.dll") $Missions
}

foreach ($s in $sources.GetEnumerator()) {
	$link = Join-Path $Target "deps\$($s.Key)"
	cmd /c mklink /J "$link" "$($s.Value)" | Out-Null
	if (-not (Test-Path $link)) { throw "Could not create junction $link" }
}

# VRV's AI overrides: patched copies of the player's own unit ODFs (Hunt
# command, smarter AI), searched before VSR and the stock data.
$aiSources = @($Core) + @($sources.Keys | ForEach-Object { Join-Path $Target "deps\$_" }) + @(Join-Path $BzDir "bz2r_res")
$aiCount = & (Join-Path $Repo "tools\New-AiOverrides.ps1") -Source $aiSources -OutDir (Join-Path $Core "AI")

# Key bindings: the game's key file plus VRV's keys (Ctrl+Space: forced Go To).
$null = & (Join-Path $Repo "tools\New-KeyBindings.ps1") -Source $aiSources -OutDir (Join-Path $Core "Config\Game")

# Every multiplayer strat map also becomes an Instant Action skirmish.
$skirmishDir = Join-Path $Core "Missions\Instant\VRV Skirmish"
$mapSources = @($sources.Values)
$count = & (Join-Path $Repo "tools\New-SkirmishMaps.ps1") -Source $mapSources -OutDir $skirmishDir
Write-Host "Skirmish maps for Instant Action: $count"

Copy-Item (Join-Path $Repo "mod\VRV.cfg") (Join-Path $BzDir "VRV.cfg")

# Without steam_appid.txt the exe restarts itself through Steam, and Steam then
# appends the user's launch options (for example an /edit map), which override ours.
$appid = Join-Path $BzDir "steam_appid.txt"
if (-not (Test-Path $appid)) {
	"624970" | Out-File -Encoding ascii -NoNewline $appid
	New-Item -ItemType File -Force (Join-Path $BzDir "VRV.steam_appid.created") | Out-Null
}

$bat = @(
	"@echo off",
	"rem Starts BZCC with the VRV core config. Steam must be running.",
	"rem Extra arguments are passed on, e.g.: VRV.bat /win",
	"cd /d `"%~dp0`"",
	"start `"`" battlezone2.exe /nointro /config VRV.cfg %*"
)
$bat | Out-File -Encoding ascii (Join-Path $BzDir "VRV.bat")

Write-Host "VRV ($Config) installed into $Target"
Write-Host "Start it with: $(Join-Path $BzDir 'VRV.bat')"
