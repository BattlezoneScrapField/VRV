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
The BZCC install folder (the one holding battlezone2.exe). Found through
Steam when left out: the Steam folder from the registry, its library list
(steamapps\libraryfolders.vdf) and the game's appmanifest_624970.acf.

.PARAMETER Config
Which build to install from a source checkout: release or debug. A release
package has its DLLs in Missions\ next to this script and uses those.

.PARAMETER KeepVsrLuaMission
Use the LuaMission.dll that ships with VSR instead of the stock BZCC one.
The stock one exports the Lua C API, which ExtraUtilities2 needs.

.PARAMETER Uninstall
Remove VRV.cfg, VRV.bat and the VRV folder from the BZCC folder.
#>
[CmdletBinding()]
Param(
	[string]$BzDir,
	[ValidateSet("release", "debug")]
	[string]$Config = "release",
	[switch]$KeepVsrLuaMission,
	[switch]$Uninstall
)

$ErrorActionPreference = "Stop"
$Repo = $PSScriptRoot
$SteamAppId = "624970"

# The BZCC folder from Steam: every library in libraryfolders.vdf that has
# the game's appmanifest, then the manifest's installdir under common\.
function Find-BzDir {
	$steam = $null
	foreach ($key in @("HKCU:\Software\Valve\Steam", "HKLM:\SOFTWARE\WOW6432Node\Valve\Steam", "HKLM:\SOFTWARE\Valve\Steam")) {
		$item = Get-ItemProperty -Path $key -ErrorAction SilentlyContinue
		if ($item -and $item.SteamPath) { $steam = $item.SteamPath; break }
		if ($item -and $item.InstallPath) { $steam = $item.InstallPath; break }
	}
	if (-not $steam) { return $null }
	$libraries = @($steam)
	$vdf = Join-Path $steam "steamapps\libraryfolders.vdf"
	if (Test-Path -LiteralPath $vdf) {
		foreach ($m in [regex]::Matches((Get-Content -LiteralPath $vdf -Raw), '"path"\s+"([^"]+)"')) {
			$libraries += $m.Groups[1].Value -replace '\\\\', '\'
		}
	}
	foreach ($lib in $libraries) {
		$manifest = Join-Path $lib "steamapps\appmanifest_$SteamAppId.acf"
		if (-not (Test-Path -LiteralPath $manifest)) { continue }
		$dir = [regex]::Match((Get-Content -LiteralPath $manifest -Raw), '"installdir"\s+"([^"]+)"').Groups[1].Value
		if (-not $dir) { continue }
		$candidate = Join-Path $lib "steamapps\common\$dir"
		if (Test-Path -LiteralPath (Join-Path $candidate "battlezone2.exe") -PathType Leaf) { return (Resolve-Path -LiteralPath $candidate).Path }
	}
	return $null
}

if (-not $BzDir) {
	$BzDir = Find-BzDir
	if (-not $BzDir) {
		throw "Battlezone Combat Commander was not found through Steam. Run again with -BzDir `"<folder with battlezone2.exe>`"."
	}
	Write-Host "Battlezone Combat Commander: $BzDir"
}
if (-not (Test-Path -LiteralPath (Join-Path $BzDir "battlezone2.exe") -PathType Leaf)) {
	throw "battlezone2.exe not found in '$BzDir'. Pass -BzDir."
}
$BzDir = (Resolve-Path -LiteralPath $BzDir).Path
$Target = Join-Path $BzDir "VRV"

# VSR config mod plus its asset packs, in the order VSR's 1325933293.ini lists them.
$VsrId = "1325933293"
$AssetIds = @("3532748119", "1329659846", "2785557433", "2785542655", "2814914461", "2049956570", "3493379153", "2467249743")

# Never recurse through a junction, including a broken one. Directory.Delete
# without recursion removes the link itself on Windows PowerShell 5.1 too.
function Remove-VrvTree([string]$Path) {
	$full = [IO.Path]::GetFullPath($Path).TrimEnd('\')
	$root = [IO.Path]::GetFullPath($Target).TrimEnd('\')
	if (($full -ine $root) -and -not $full.StartsWith($root + '\', [StringComparison]::OrdinalIgnoreCase)) {
		throw "Refusing to remove a path outside $Target : $full"
	}
	$item = Get-Item -LiteralPath $full -Force -ErrorAction SilentlyContinue
	if (-not $item) { return }
	if ($item.PSIsContainer) {
		if (-not ($item.Attributes -band [IO.FileAttributes]::ReparsePoint)) {
			foreach ($child in Get-ChildItem -LiteralPath $full -Force) { Remove-VrvTree $child.FullName }
		}
		[IO.Directory]::Delete($full)
	} else {
		Remove-Item -LiteralPath $full -Force
	}
}

function Remove-VRV {
	Remove-VrvTree $Target
	foreach ($f in @("VRV.cfg", "VRV.bat", "VRV-MPI.bat")) {
		$p = Join-Path $BzDir $f
		if (Test-Path -LiteralPath $p) { Remove-Item -LiteralPath $p -Force }
	}
	# steam_appid.txt is removed only when this script created it.
	$marker = Join-Path $BzDir "VRV.steam_appid.created"
	if (Test-Path -LiteralPath $marker) {
		$appid = Join-Path $BzDir "steam_appid.txt"
		if ((Test-Path -LiteralPath $appid) -and (([string](Get-Content -LiteralPath $appid -Raw)).Trim() -eq $SteamAppId)) {
			Remove-Item -LiteralPath $appid -Force
		}
		Remove-Item -LiteralPath $marker -Force
	}
}

# Reinstalling removes the VRV folder first: with the game running that
# deletes the data junctions under it and then stops at the locked DLLs.
# A game whose path cannot be read counts as this one.
$exe = (Resolve-Path -LiteralPath (Join-Path $BzDir "battlezone2.exe")).Path
$running = @(Get-Process battlezone2 -ErrorAction SilentlyContinue | Where-Object {
	(-not $_.Path) -or ($_.Path -ieq $exe)
})
if ($running.Count -gt 0) {
	throw "Battlezone Combat Commander is running. Close the game, then run this again."
}

if ($Uninstall) {
	Remove-VRV
	Write-Host "VRV removed from $BzDir"
	return
}
if (($Repo -ieq $Target) -or $Repo.StartsWith($Target + '\', [StringComparison]::OrdinalIgnoreCase)) {
	throw "Extract the release outside '$Target' before installing; that folder is replaced during reinstall."
}

# A release package carries the DLLs in Missions\; a source checkout builds
# them into build\<Config>.
$Build = Join-Path $Repo "Missions"
$packaged = Test-Path -LiteralPath $Build -PathType Container
if (-not $packaged) { $Build = Join-Path $Repo "build\$Config" }
$Dlls = @("Strategy02", "Instant", "deathmatch01", "mpinstant", "StratCTF")
foreach ($d in $Dlls) {
	if (-not (Test-Path -LiteralPath (Join-Path $Build "$d.dll") -PathType Leaf)) {
		$hint = if ($packaged) { "Extract the complete release archive, then run this again." } else { "Run build.cmd $Config first." }
		throw "$d.dll missing in $Build. $hint"
	}
}

$Workshop = Join-Path (Split-Path (Split-Path $BzDir -Parent) -Parent) "workshop\content\624970"
$sources = [ordered]@{ "VSR" = Join-Path $Workshop "$VsrId\VSR" }
foreach ($id in $AssetIds) { $sources[$id] = Join-Path $Workshop $id }
$missing = $sources.GetEnumerator() | Where-Object { -not (Test-Path -LiteralPath $_.Value -PathType Container) }
if ($missing) {
	$list = ($missing | ForEach-Object { if ($_.Key -eq 'VSR') { "VSR ($VsrId)" } else { $_.Key } }) -join ", "
	throw "Workshop items not installed: $list (looked in $Workshop). Subscribe to Vet Strat Recycler Variant (VSR) on the Steam Workshop with its required items, start BZCC once so Steam downloads them, then run this again."
}

# Check package and stock files before touching an existing VRV installation.
foreach ($file in @("mod\VRV.cfg", "tools\New-AiOverrides.ps1", "tools\New-KeyBindings.ps1", "tools\New-EscapeMenu.ps1", "tools\New-SkirmishMaps.ps1", "tools\VrvDefaults.psd1", "tools\Start-VrvMpi.ps1")) {
	if (-not (Test-Path -LiteralPath (Join-Path $Repo $file) -PathType Leaf)) { throw "Installer file missing: $file. Extract the complete archive, then run this again." }
}
$luaMission = Join-Path $BzDir "Missions\LuaMission.dll"
if (-not $KeepVsrLuaMission -and -not (Test-Path -LiteralPath $luaMission -PathType Leaf)) {
	throw "Stock Missions\LuaMission.dll is missing. Verify the game files in Steam, then run this again."
}

Remove-VRV
$Core = Join-Path $Target "Core"
# The game looks mission DLLs up as "missions\<name>.dll" under an added directory.
$Missions = Join-Path $Core "Missions"
New-Item -ItemType Directory -Force $Missions | Out-Null
New-Item -ItemType Directory -Force (Join-Path $Target "deps") | Out-Null

$data = Join-Path $Repo "mod\Data"
if (Test-Path -LiteralPath $data) {
	foreach ($child in Get-ChildItem -LiteralPath $data -Force) { Copy-Item -LiteralPath $child.FullName -Destination $Core -Recurse -Force }
}

foreach ($d in $Dlls) {
	Copy-Item -LiteralPath (Join-Path $Build "$d.dll") -Destination $Missions
	$pdb = Join-Path $Build "$d.pdb"
	if (Test-Path -LiteralPath $pdb) { Copy-Item -LiteralPath $pdb -Destination $Missions }
}
$prepDll = Join-Path $Build "VrvPrepare.dll"
if (Test-Path -LiteralPath $prepDll -PathType Leaf) { Copy-Item -LiteralPath $prepDll -Destination $Missions }
$manifestFile = Join-Path $Build "vrv-build-manifest.json"
if (Test-Path -LiteralPath $manifestFile -PathType Leaf) { Copy-Item -LiteralPath $manifestFile -Destination $Missions }
if (-not $KeepVsrLuaMission) {
	Copy-Item -LiteralPath $luaMission -Destination $Missions
}

foreach ($s in $sources.GetEnumerator()) {
	$link = Join-Path $Target "deps\$($s.Key)"
	# Windows PowerShell 5.1 resolves -Value as a wildcard; PowerShell 7 uses
	# the literal target and must not receive wildcard escapes.
	$junctionSource = if ($PSVersionTable.PSVersion.Major -le 5) { [WildcardPattern]::Escape($s.Value) } else { $s.Value }
	New-Item -ItemType Junction -Path $link -Value $junctionSource | Out-Null
}

# VRV's AI overrides: patched copies of the player's own unit ODFs (Hunt
# command, smarter AI), searched before VSR and the stock data.
$aiSources = @($Core) + @($sources.Keys | ForEach-Object { Join-Path $Target "deps\$_" }) + @(Join-Path $BzDir "bz2r_res")
$aiCount = & (Join-Path $Repo "tools\New-AiOverrides.ps1") -Source $aiSources -OutDir (Join-Path $Core "AI")

# Key bindings: the game's key file plus VRV's keys (Ctrl+Space: forced Go To).
$null = & (Join-Path $Repo "tools\New-KeyBindings.ps1") -Source $aiSources -OutDir (Join-Path $Core "Config\Game")


# Esc menu: the game's escape screen with VRV's hover aces block on the Play
# page (Instant Action; the block is mod\Data\Config\Escape\vrv_escape_aces.cfg).
$null = & (Join-Path $Repo "tools\New-EscapeMenu.ps1") -Source $aiSources -OutDir (Join-Path $Core "Config\Escape")

# Every multiplayer strat map also becomes an Instant Action skirmish.
$skirmishDir = Join-Path $Core "Missions\Instant\VRV Skirmish"
$mpiDir = Join-Path $Core 'Missions\Multiplayer\VRV MPI'
$mapSources = @(Join-Path $Core "Maps") + @($sources.Values)
$count = & (Join-Path $Repo "tools\New-SkirmishMaps.ps1") -Source $mapSources -OutDir $skirmishDir -MpiOutDir $mpiDir
Write-Host "Skirmish maps for Instant Action: $count"
# Those descriptions name entries but are not listed themselves: the list is
# built from BZN files under Missions\Multiplayer. VSR's maps already sit
# there; the owner's pack lives in Core\Maps, so its maps are copied beside
# their descriptions. A fresh clone has no pack, so this is skipped there.
if (Test-Path -LiteralPath (Join-Path $Core "Maps") -PathType Container) {
	$localMaps = & (Join-Path $Repo "tools\Add-MpiMapFiles.ps1") -MapsDir (Join-Path $Core "Maps") -MpiDir $mpiDir
	Write-Host "Local maps for multiplayer: $localMaps"
}

Copy-Item -LiteralPath (Join-Path $Repo "mod\VRV.cfg") -Destination (Join-Path $BzDir "VRV.cfg")
if (Test-Path -LiteralPath (Join-Path $Repo "VERSION")) {
	Copy-Item -LiteralPath (Join-Path $Repo "VERSION") -Destination (Join-Path $Target "VERSION")
}

# Without steam_appid.txt the exe restarts itself through Steam, and Steam then
# appends the user's launch options (for example an /edit map), which override ours.
$appid = Join-Path $BzDir "steam_appid.txt"
if (-not (Test-Path -LiteralPath $appid)) {
	"624970" | Out-File -Encoding ascii -NoNewline -LiteralPath $appid
	New-Item -ItemType File -Force (Join-Path $BzDir "VRV.steam_appid.created") | Out-Null
}

$version = Join-Path $Repo "VERSION"
$label = if (Test-Path -LiteralPath $version) { "VRV $((Get-Content -LiteralPath $version -TotalCount 1).Trim())" } else { "VRV" }
$bat = @(
	"@echo off",
	"rem Starts BZCC with the VRV core config. Steam must be running.",
	"rem Extra arguments are passed on, e.g.: VRV.bat /win",
	"cd /d `"%~dp0`"",
	"echo $label",
	"start `"`" battlezone2.exe /nointro /config VRV.cfg %*"
)
$bat | Out-File -Encoding ascii -LiteralPath (Join-Path $BzDir "VRV.bat")
Copy-Item -LiteralPath (Join-Path $Repo 'tools\Start-VrvMpi.ps1') -Destination $Target
@(
    '@echo off',
    'powershell.exe -NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File "%~dp0VRV\Start-VrvMpi.ps1" -BzDir "%~dp0." %*',
    'exit /b %errorlevel%'
) | Out-File -Encoding ascii -LiteralPath (Join-Path $BzDir 'VRV-MPI.bat')

Write-Host "$label installed into $Target"
Write-Host "Start it with: $(Join-Path $BzDir 'VRV.bat')"
