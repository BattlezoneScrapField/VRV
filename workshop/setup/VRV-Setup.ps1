<#
.SYNOPSIS
VRV Setup for the Steam Workshop item: makes VRV's data from the files
already installed on this computer. Runs from any folder.

.DESCRIPTION
Run it once after subscribing to VRV, and again after VRV, VSR or one of
VSR's asset packs updates. It finds Steam, the game, the Workshop folder and
VRV's Workshop item by itself, and writes into the VRV profile folder,
Documents\My Games\Battlezone Combat Commander\VRV\Generated:

  AI\                             AI overrides: patched copies of your own
                                  unit ODFs (Hunt, Find Pool, Heal All,
                                  Defend Pools, sharper AI) and the AI
                                  Commander craft (tools\New-AiOverrides.ps1)
  Config\Game\bzgame_keys.cfg     the game's key file with VRV's keys
                                  (Ctrl+Space, F, 6, 7, 8, 9)
  Config\Escape\bzescape.cfg      the game's Esc menu with VRV's hover aces block
  Missions\Instant\VRV Skirmish\  an Instant Action copy of every installed
                                  multiplayer strat map
  Missions\LuaMission.dll         a copy of the stock one, which exports the
                                  Lua C API that ExtraUtilities2 needs
  VERSION                         VRV version and what was generated

The VRV config mod (Mod.cfg) searches Generated first. Nothing in the game
folder or in any workshop folder is changed, and none of this is uploaded:
it stays on this computer.

Start it with VRV-Setup.cmd, or with a right click on VRV-Setup.ps1 > Run
with PowerShell.

.PARAMETER ItemDir
VRV's item folder (the one with VRV\Missions\Instant.dll). Default: the item
this script sits in or next to, else VRV's subscribed Workshop item.

.PARAMETER WorkshopDir
The BZCC workshop folder (...\steamapps\workshop\content\624970). Default:
the folder that holds the item, else the one in the game's Steam library,
else any Steam library's one that has VSR.

.PARAMETER BzDir
The BZCC install folder (the one holding battlezone2.exe). Default: the game
in the same Steam library as the workshop folder, else the one Steam reports.

.PARAMETER ProfileDir
The VRV profile folder. Default:
Documents\My Games\Battlezone Combat Commander\VRV.

.PARAMETER KeepVsrLuaMission
Do not copy the stock LuaMission.dll; VSR's own one is used.

.PARAMETER Remove
Delete the Generated folder and stop.
#>
[CmdletBinding()]
Param(
	[string]$ItemDir,
	[string]$WorkshopDir,
	[string]$BzDir,
	[string]$ProfileDir,
	[switch]$KeepVsrLuaMission,
	[switch]$Remove
)

$ErrorActionPreference = "Stop"
$SteamAppId = "624970"
$Tools = Join-Path $PSScriptRoot "tools"

# Started from Explorer (right click > Run with PowerShell) the window closes
# when the script ends: keep it open so the result can be read.
$PauseAtExit = $false
try {
	$self = Get-CimInstance Win32_Process -Filter "ProcessId=$PID" -ErrorAction Stop
	$parent = Get-Process -Id $self.ParentProcessId -ErrorAction Stop
	$PauseAtExit = ($parent.ProcessName -ieq "explorer") -and ([string]$self.CommandLine).IndexOf($PSCommandPath, [StringComparison]::OrdinalIgnoreCase) -ge 0
} catch {}
trap {
	if ($PauseAtExit) {
		Write-Host ""
		Write-Host "VRV Setup FAILED: $($_.Exception.Message)" -ForegroundColor Red
		[void](Read-Host "Press Enter to close")
	}
	break
}

# VSR config mod plus its asset packs, in the order VSR's 1325933293.ini lists them.
$VsrId = "1325933293"
$AssetIds = @("3532748119", "1329659846", "2785557433", "2785542655", "2814914461", "2049956570", "3493379153", "2467249743")
$VrvModName = "VRV - Vacuum Recycler Variant"

if (-not $ProfileDir) {
	$ProfileDir = Join-Path ([Environment]::GetFolderPath("MyDocuments")) "My Games\Battlezone Combat Commander\VRV"
}
$ProfileDir = [IO.Path]::GetFullPath($ProfileDir).TrimEnd('\')
$Generated = Join-Path $ProfileDir "Generated"

# Never recurse through a junction; only ever delete inside Generated.
function Remove-Generated([string]$Path) {
	$full = [IO.Path]::GetFullPath($Path).TrimEnd('\')
	if (($full -ine $Generated) -and -not $full.StartsWith($Generated + '\', [StringComparison]::OrdinalIgnoreCase)) {
		throw "Refusing to remove a path outside $Generated : $full"
	}
	$entry = Get-Item -LiteralPath $full -Force -ErrorAction SilentlyContinue
	if (-not $entry) { return }
	if ($entry.PSIsContainer) {
		if (-not ($entry.Attributes -band [IO.FileAttributes]::ReparsePoint)) {
			foreach ($child in Get-ChildItem -LiteralPath $full -Force) { Remove-Generated $child.FullName }
		}
		[IO.Directory]::Delete($full)
	} else {
		Remove-Item -LiteralPath $full -Force
	}
}

function Get-InstallDir([string]$SteamApps) {
	$manifest = Join-Path $SteamApps "appmanifest_$SteamAppId.acf"
	if (-not (Test-Path -LiteralPath $manifest)) { return $null }
	$dir = [regex]::Match((Get-Content -LiteralPath $manifest -Raw), '"installdir"\s+"([^"]+)"').Groups[1].Value
	if (-not $dir) { return $null }
	$candidate = Join-Path $SteamApps "common\$dir"
	if (Test-Path -LiteralPath (Join-Path $candidate "battlezone2.exe") -PathType Leaf) { return (Resolve-Path -LiteralPath $candidate).Path }
	return $null
}

# Every Steam library: the Steam folder from the registry plus the libraries
# listed in its steamapps\libraryfolders.vdf.
function Get-SteamLibraries {
	$steam = $null
	foreach ($key in @("HKCU:\Software\Valve\Steam", "HKLM:\SOFTWARE\WOW6432Node\Valve\Steam", "HKLM:\SOFTWARE\Valve\Steam")) {
		$entry = Get-ItemProperty -Path $key -ErrorAction SilentlyContinue
		if ($entry -and $entry.SteamPath) { $steam = $entry.SteamPath; break }
		if ($entry -and $entry.InstallPath) { $steam = $entry.InstallPath; break }
	}
	if (-not $steam) { return @() }
	$libraries = @([IO.Path]::GetFullPath($steam).TrimEnd('\'))
	$vdf = Join-Path $steam "steamapps\libraryfolders.vdf"
	if (Test-Path -LiteralPath $vdf) {
		foreach ($m in [regex]::Matches((Get-Content -LiteralPath $vdf -Raw), '"path"\s+"([^"]+)"')) {
			$libraries += [IO.Path]::GetFullPath(($m.Groups[1].Value -replace '\\\\', '\')).TrimEnd('\')
		}
	}
	return @($libraries | Select-Object -Unique)
}

# An item folder holds VRV's data: VRV\Missions\Instant.dll.
function Test-Item([string]$Dir) {
	return [bool]($Dir -and (Test-Path -LiteralPath (Join-Path $Dir "VRV\Missions\Instant.dll") -PathType Leaf))
}

function Test-WorkshopDir([string]$Dir) {
	return [bool]($Dir -and (Test-Path -LiteralPath (Join-Path $Dir "$VsrId\VSR") -PathType Container))
}

# VRV's subscribed item: a workshop item with VRV's data whose .ini names VRV.
function Find-SubscribedItem([string]$Workshop) {
	if (-not (Test-Path -LiteralPath $Workshop -PathType Container)) { return $null }
	$found = @(Get-ChildItem -LiteralPath $Workshop -Directory | Where-Object {
		(Test-Item $_.FullName) -and @(Get-ChildItem -LiteralPath $_.FullName -Filter "*.ini" -File | Where-Object {
			(Get-Content -LiteralPath $_.FullName -Raw) -match ('(?m)^\s*modName\s*=\s*"' + [regex]::Escape($VrvModName) + '"')
		}).Count
	} | Sort-Object { (Get-Item -LiteralPath (Join-Path $_.FullName "VRV\Missions\Instant.dll")).LastWriteTime } -Descending)
	if ($found.Count -gt 1) { Write-Warning "More than one VRV item in $Workshop; using the newest: $($found[0].Name). Pass -ItemDir to choose." }
	if ($found.Count) { return $found[0].FullName }
	return $null
}

if ($Remove) {
	Remove-Generated $Generated
	Write-Host "VRV Setup: removed $Generated"
	if ($PauseAtExit) { [void](Read-Host "Press Enter to close") }
	return
}

# VRV's data: the given item, the item this script sits in (VRV Setup\ inside
# the item) or next to (a VRV Setup folder beside the item folder), else the
# subscribed item, found once the workshop folder is known.
if ($ItemDir) {
	if (-not (Test-Item $ItemDir)) { throw "VRV's data was not found in '$ItemDir' (no VRV\Missions\Instant.dll). Pass VRV's item folder as -ItemDir." }
} else {
	foreach ($candidate in @((Split-Path $PSScriptRoot -Parent), (Join-Path (Split-Path $PSScriptRoot -Parent) "VRV"))) {
		if (Test-Item $candidate) { $ItemDir = $candidate; break }
	}
}
if ($ItemDir) { $ItemDir = (Resolve-Path -LiteralPath $ItemDir).Path }

$libraries = $null
if ($WorkshopDir) {
	$WorkshopDir = [IO.Path]::GetFullPath($WorkshopDir).TrimEnd('\')
} elseif ($ItemDir -and (Test-WorkshopDir (Split-Path $ItemDir -Parent))) {
	$WorkshopDir = Split-Path $ItemDir -Parent
}

if (-not $BzDir) {
	# ...\steamapps\workshop\content\624970 -> ...\steamapps
	if ($WorkshopDir) { $BzDir = Get-InstallDir (Split-Path (Split-Path (Split-Path $WorkshopDir -Parent) -Parent) -Parent) }
	if (-not $BzDir) {
		$libraries = @(Get-SteamLibraries)
		foreach ($lib in $libraries) {
			$BzDir = Get-InstallDir (Join-Path $lib "steamapps")
			if ($BzDir) { break }
		}
	}
	if (-not $BzDir) {
		throw "Battlezone Combat Commander was not found through Steam. Run again with -BzDir `"<folder with battlezone2.exe>`"."
	}
}
if (-not (Test-Path -LiteralPath (Join-Path $BzDir "battlezone2.exe") -PathType Leaf)) {
	throw "battlezone2.exe not found in '$BzDir'. Pass -BzDir."
}
$BzDir = (Resolve-Path -LiteralPath $BzDir).Path
Write-Host "Battlezone Combat Commander: $BzDir"

# Steam keeps a game's Workshop items in the game's own library; look there
# first, then in every other library.
if (-not $WorkshopDir) {
	if ($null -eq $libraries) { $libraries = @(Get-SteamLibraries) }
	$candidates = @(Join-Path (Split-Path (Split-Path $BzDir -Parent) -Parent) "workshop\content\$SteamAppId")
	$candidates += @($libraries | ForEach-Object { Join-Path $_ "steamapps\workshop\content\$SteamAppId" })
	$WorkshopDir = @($candidates | Where-Object { Test-WorkshopDir $_ }) + @($candidates) | Select-Object -First 1
	$WorkshopDir = [IO.Path]::GetFullPath($WorkshopDir).TrimEnd('\')
}
Write-Host "Workshop folder: $WorkshopDir"

if (-not $ItemDir) { $ItemDir = Find-SubscribedItem $WorkshopDir }
if (-not $ItemDir) {
	throw "VRV's Workshop item was not found in $WorkshopDir. Subscribe to VRV, start BZCC once so Steam downloads it, then run VRV Setup again, or pass the item folder as -ItemDir."
}
Write-Host "VRV: $ItemDir"
$VrvData = Join-Path $ItemDir "VRV"

$exe = (Resolve-Path -LiteralPath (Join-Path $BzDir "battlezone2.exe")).Path
$running = @(Get-Process battlezone2 -ErrorAction SilentlyContinue | Where-Object {
	(-not $_.Path) -or ($_.Path -ieq $exe)
})
if ($running.Count -gt 0) {
	throw "Battlezone Combat Commander is running. Close the game, then run VRV Setup again."
}

foreach ($t in @("New-AiOverrides.ps1", "New-KeyBindings.ps1", "New-EscapeMenu.ps1", "New-SkirmishMaps.ps1", "VrvDefaults.psd1")) {
	if (-not (Test-Path -LiteralPath (Join-Path $Tools $t) -PathType Leaf)) { throw "VRV Setup file missing: tools\$t. Get VRV Setup again (unsubscribe and subscribe, or extract the complete VRV Setup download)." }
}

$sources = [ordered]@{ "VSR ($VsrId)" = Join-Path $WorkshopDir "$VsrId\VSR" }
foreach ($id in $AssetIds) { $sources[$id] = Join-Path $WorkshopDir $id }
$missing = @($sources.GetEnumerator() | Where-Object { -not (Test-Path -LiteralPath $_.Value -PathType Container) } | ForEach-Object { $_.Key })
if ($missing.Count) {
	throw "Workshop items not installed: $($missing -join ', ') (looked in $WorkshopDir). Subscribe to Vet Strat Recycler Variant (VSR) and its required items, start BZCC once so Steam downloads them, then run VRV Setup again."
}
$stockData = Join-Path $BzDir "bz2r_res"
$luaMission = Join-Path $BzDir "Missions\LuaMission.dll"
if (-not $KeepVsrLuaMission -and -not (Test-Path -LiteralPath $luaMission -PathType Leaf)) {
	throw "Stock Missions\LuaMission.dll is missing. Verify the game files in Steam, then run VRV Setup again."
}

# The setup's version and the item's should match: the generators make data
# for the DLLs of the same version.
$versionFile = Join-Path $PSScriptRoot "VERSION"
$version = if (Test-Path -LiteralPath $versionFile) { (Get-Content -LiteralPath $versionFile -TotalCount 1).Trim() } else { "unknown" }
$itemVersionFile = Join-Path $ItemDir "VRV Documents\VERSION"
if (Test-Path -LiteralPath $itemVersionFile) {
	$itemVersion = (Get-Content -LiteralPath $itemVersionFile -TotalCount 1).Trim()
	if ($itemVersion -ne $version) { Write-Warning "VRV Setup is version $version but the VRV item is $itemVersion. Get the VRV Setup of the same version." }
}

Remove-Generated $Generated
New-Item -ItemType Directory -Force (Join-Path $Generated "Missions") | Out-Null

# The game's search order: VRV, VSR, its asset packs, the stock data.
$dataSources = @($VrvData) + @($sources.Values) + @($stockData)
$aiCount = & (Join-Path $Tools "New-AiOverrides.ps1") -Source $dataSources -OutDir (Join-Path $Generated "AI")
$null = & (Join-Path $Tools "New-KeyBindings.ps1") -Source $dataSources -OutDir (Join-Path $Generated "Config\Game")
$escape = & (Join-Path $Tools "New-EscapeMenu.ps1") -Source $dataSources -OutDir (Join-Path $Generated "Config\Escape")
$mapSources = @(Join-Path $VrvData "Maps") + @($sources.Values)
$mapCount = & (Join-Path $Tools "New-SkirmishMaps.ps1") -Source $mapSources -OutDir (Join-Path $Generated "Missions\Instant\VRV Skirmish") -MpiOutDir (Join-Path $Generated 'Missions\Multiplayer\VRV MPI')
if (-not $KeepVsrLuaMission) {
	Copy-Item -LiteralPath $luaMission -Destination (Join-Path $Generated "Missions")
}

$escapeNote = if ($escape) { "yes" } else { "no (the game's Esc menu was not recognised)" }
@(
	"VRV $version",
	"Generated $([DateTime]::Now.ToString('yyyy-MM-dd HH:mm')) by VRV Setup from:",
	"  $ItemDir",
	"  $WorkshopDir",
	"  $stockData",
	"Skirmish maps: $mapCount",
	"Patched unit ODFs: $aiCount",
	"Esc menu hover aces: $escapeNote"
) | Out-File -Encoding ascii -LiteralPath (Join-Path $Generated "VERSION")

Write-Host "Skirmish maps for Instant Action: $mapCount"
Write-Host "VRV $version data written to $Generated"
Write-Host "Start the game, open Mods and select VRV. Instant Action lists the [VRV] maps."
if ($PauseAtExit) { [void](Read-Host "Press Enter to close") }
