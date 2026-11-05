<#
.SYNOPSIS
Builds the Steam Workshop item folder for the BZ2 Uploader:
an isolated preview under dist\staging; New-WorkshopRelease.ps1 prepares the
single upload folder dist\workshop\VRV.
Native packaging requires ordered -Source roots. The retired installer
layout no longer exists: there is no setup script, generator copy or
VRV Setup folder in the item.

.DESCRIPTION
Lays out a BZCC config mod as the uploader's ExampleConfig describes it:
only the item files at the top level, everything else in sub folders.

  <stem>.cfg/.ini/.des        native config, dependencies and in-game description
  Mod.dds                     in-game preview, from workshop\media\Mod.dds
                              or -Preview; left out with a warning when missing
  VRV\                        mission DLLs from build\native, owned data and
                              native runtime policies/templates
  Catalogue\                  original map-listing markers
  Maps\                       vacuum34's reviewed own maps
  VRV Documents\              player guides, changelog, controls, credits,
                              licensing notes, VERSION

After the first upload the uploader renames the top-level files to the
item's workshop ID and expects those names on every update. Put the ID in
workshop\ITEM_ID (or pass -ItemId) and this script writes <id>.cfg,
<id>.ini, <id>.des and <id>.dds instead of Mod.*.

VSR and stock data remain in installed dependencies. The mission DLL prepares
VRV's runtime edits in the game; no external setup scripts are included.
Test-Publishable.ps1 enforces the native payload contract.
Build first: build.cmd native.

.PARAMETER ItemId
The item's workshop ID, once it has one. Default: workshop\ITEM_ID.

.PARAMETER Preview
A .dds image for the in-game Mods screen. Default: workshop\media\Mod.dds.

.PARAMETER OutDir
The preview folder to write. Default: dist\staging\VRV-native-preview.

.PARAMETER Native
Explicit alias for the only output, the native preview in
dist/staging/VRV-native-preview: DLLs from build.cmd native and ordered
installed -Source roots. No player setup scripts or copied map geometry are
included. Steam acceptance remains separate.

.OUTPUTS
The item folder.
#>
[CmdletBinding()]
Param(
	[string]$ItemId,
	[string]$Preview,
	[string]$OutDir,
	[switch]$Native,
	[ValidatePattern('^(?:[A-Za-z0-9][A-Za-z0-9._-]{0,19})?$')][string]$TestTag,
	[string[]]$Source
)

$ErrorActionPreference = "Stop"
# The item is native only: the retired installer layout was deleted with its
# setup scripts, so -Native is kept as the accepted name of the sole mode.
$Native = $true
$repo = Split-Path $PSScriptRoot -Parent
$version = (Get-Content -LiteralPath (Join-Path $repo "VERSION") -TotalCount 1).Trim()
if ($version -notmatch '^\d+\.\d+\.\d+(?:-[0-9A-Za-z.-]+)?(?:\+[0-9A-Za-z.-]+)?$') { throw "Invalid release version: $version" }
$build = Join-Path $repo "build\release"
if($Native) {
	$build=Join-Path $repo 'build/native'
	if(-not $Source -or -not $Source.Count) {throw 'Native Workshop packaging requires ordered installed -Source roots, including the stock resources. Build with build.cmd native first.'}
	foreach($root in $Source) {if(-not(Test-Path -LiteralPath $root -PathType Container)) {throw "Native source directory missing: $root"}}
} elseif($Source) {throw '-Source applies to -Native packaging only.'}
$workshop = Join-Path $repo "workshop"
$dlls = @("Strategy02", "Instant", "deathmatch01", "mpinstant", "StratCTF")
if($Native) {$dlls+='VrvPrepare'}
$docs = [ordered]@{
	"README.md" = "workshop\PLAYING.md"
	"README.ru.md" = "workshop\PLAYING.ru.md"
	"CHANGELOG.md" = "CHANGELOG.md"
	"CONTROLS.md" = "docs\CONTROLS.md"
	"ANNOUNCER.md" = "docs\ANNOUNCER.md"
	"HITMARKER.md" = "docs\HITMARKER.md"
	"KILLFEED.md" = "docs\KILLFEED.md"
	"BOMBER_MORTAR.md" = "docs\BOMBER_MORTAR.md"
	"CREDITS.md" = "CREDITS.md"
	"LICENSING.md" = "docs\LICENSING.md"
	"BZN_COMPAT_SPEC.md" = "docs\BZN_COMPAT_SPEC.md"
	"GBD_PUBLIC185_PORT.md" = "docs\GBD_PUBLIC185_PORT.md"
	"PORT_2.0.185.md" = "docs\PORT_2.0.185.md"
}
if($Native) {
	$docs['README.md']='workshop/PLAYING.native.md'
	$docs['README.ru.md']='workshop/PLAYING.native.ru.md'
}

if (-not $ItemId) {
	$idFile = Join-Path $workshop "ITEM_ID"
	if (Test-Path -LiteralPath $idFile) { $ItemId = ((Get-Content -LiteralPath $idFile -Raw) -replace '\s', '') }
}
if ($ItemId -and $ItemId -notmatch '^\d{6,12}$') { throw "Invalid workshop item ID: '$ItemId'" }
$stem = if ($ItemId) { $ItemId } else { "Mod" }

foreach ($d in $dlls) {
	if (-not (Test-Path -LiteralPath (Join-Path $build "$d.dll") -PathType Leaf)) { throw "$d.dll missing in $build. Run build.cmd release first." }
}
$configFile = 'item/Mod.native.cfg'
$descriptionFile = 'item/Mod.native.des'
$required = @($configFile, "item\Mod.ini", $descriptionFile) | ForEach-Object { Join-Path $workshop $_ }
$required+=@('New-RuntimeData.ps1','New-AiOverrides.ps1','New-KeyBindings.ps1','New-SkirmishMaps.ps1','New-PlayNowMaps.ps1','VrvDefaults.psd1','bzn_compat.py','New-ShellKeys.py' | ForEach-Object {Join-Path $repo "tools/$_"})
if($Native) {
	$required+=@((Join-Path $PSScriptRoot 'New-MapPreparation.ps1'),
		(Join-Path $repo 'mod/Data/Preparation/bzshell_init.native.cfg'),(Join-Path $repo 'mod/Data/Config/Runtime/vrv_map_loader.cfg'))
}
$required += @($docs.Values | ForEach-Object { Join-Path $repo $_ })
foreach ($f in $required) {
	if (-not (Test-Path -LiteralPath $f -PathType Leaf)) { throw "Workshop item file missing: $f" }
}
# The uploader sends the name and description in the ANSI code page; Steam
# refuses a non-ASCII character such as an em dash with Invalid Parameter
# ("Something went wrong when finalizing the settings. Error number: 8").
foreach ($f in @("steam\title.txt", "steam\description.en.bbcode")) {
	$text = [IO.File]::ReadAllText((Join-Path $workshop $f), [Text.Encoding]::UTF8)
	$bad = [regex]::Match($text, '[^\x00-\x7F]')
	if ($bad.Success) { throw "workshop\$f has a non-ASCII character '$($bad.Value)' (U+$('{0:X4}' -f [int][char]$bad.Value)); the uploader cannot send it (Steam error 8)." }
}
if (-not $Preview) { $Preview = Join-Path $workshop "media\Mod.dds" }
$hasPreview = Test-Path -LiteralPath $Preview -PathType Leaf
$packageData = @(& (Join-Path $PSScriptRoot 'Get-PackageData.ps1') -SourceRoot $repo -DataOnly)
# vacuum34's own sound pack replaces the game's sounds of the same names (VRV\Sound).
$packageData += @(& (Join-Path $PSScriptRoot 'Get-PackageData.ps1') -SourceRoot $repo -OwnedSounds)
# vacuum34's splash screens (VRV\Splash): the game shows one as it starts,
# another each time (src/shared/SplashScreen.cpp). intro.dds itself stays out
# of the item: the profile's addon Splash folder is the copy the engine reads,
# and the mission DLL rewrites that file every game start (T-377).
$packageData += @(& (Join-Path $PSScriptRoot 'New-SplashScreens.ps1') -SourceRoot $repo |
	Where-Object { $_.Name -ne 'intro.dds' } | ForEach-Object {
	[pscustomobject]@{ Relative = "Data/Splash/$($_.Name)"; Source = $_.FullName }
})
if($Native) {
	# vacuum34's own maps ship with their geometry in the item's Maps folder.
	$ownedMaps=@(& (Join-Path $PSScriptRoot 'Get-PackageData.ps1') -SourceRoot $repo -OwnedMaps)
	# Distinct native output prevents a regular release DLL from silently
	# becoming an IA catalogue with the wrong factory/save implementation.
	$binary=[Text.Encoding]::ASCII.GetString([IO.File]::ReadAllBytes((Join-Path $build 'Strategy02.dll')))
	if(-not $binary.Contains('Mission route: native router')) {throw 'Native Strategy02 build missing; run build.cmd native.'}
	$ini=[IO.File]::ReadAllText((Join-Path $workshop 'item/Mod.ini'))
	$assets=[regex]::Match($ini,'(?m)^assetDependencies\s*=\s*"([0-9, ]+)"').Groups[1].Value
	if(-not $assets) {throw 'Native Workshop dependency inventory missing.'}
	$mounts=@($assets -split ',\s*' | ForEach-Object {'        AddDirRecurse("@workshop\'+$_.Trim()+'");'})
	$nativeConfig=[IO.File]::ReadAllText((Join-Path $workshop $configFile))
	$placeholder='        // VRV_NATIVE_DEPENDENCIES'
	if([regex]::Matches($nativeConfig,[regex]::Escape($placeholder)).Count -ne 1) {throw 'Native dependency mount insertion is ambiguous.'}
	$nativeConfig=$nativeConfig.Replace($placeholder,($mounts -join "`r`n"))
}

$dist = [IO.Path]::GetFullPath((Join-Path $repo "dist"))
if (-not $OutDir) { $OutDir = Join-Path $dist 'staging/VRV-native-preview' }
$OutDir = [IO.Path]::GetFullPath($OutDir).TrimEnd('\')
if (-not $OutDir.StartsWith($dist + '\', [StringComparison]::OrdinalIgnoreCase)) { throw "Workshop output must be inside $dist : $OutDir" }

# Reject links anywhere in an old item folder so deletion stays inside dist.
function Assert-RegularTree([string]$Path) {
	$entry = Get-Item -LiteralPath $Path -Force
	if ($entry.Attributes -band [IO.FileAttributes]::ReparsePoint) { throw "Workshop output contains a link: $Path" }
	if ($entry.PSIsContainer) {
		foreach ($child in Get-ChildItem -LiteralPath $Path -Force) { Assert-RegularTree $child.FullName }
	}
}
if (Test-Path -LiteralPath $OutDir) {
	Assert-RegularTree $OutDir
	Remove-Item -LiteralPath $OutDir -Recurse -Force
}
$data = Join-Path $OutDir "VRV"
$documents = Join-Path $OutDir "VRV Documents"
New-Item -ItemType Directory -Force (Join-Path $data "Missions"), $documents | Out-Null

[IO.File]::WriteAllText((Join-Path $OutDir "$stem.cfg"),$nativeConfig,[Text.Encoding]::ASCII)
Copy-Item -LiteralPath (Join-Path $workshop "item\Mod.ini") -Destination (Join-Path $OutDir "$stem.ini")
Copy-Item -LiteralPath (Join-Path $workshop $descriptionFile) -Destination (Join-Path $OutDir "$stem.des")
if ($hasPreview) {
	Copy-Item -LiteralPath $Preview -Destination (Join-Path $OutDir "$stem.dds")
} else {
	Write-Warning "No in-game preview: put a .dds at workshop\media\Mod.dds or pass -Preview. The item is built without $stem.dds."
}

foreach ($d in $dlls) { Copy-Item -LiteralPath (Join-Path $build "$d.dll") -Destination (Join-Path $data "Missions") }
foreach ($entry in $packageData) {
	$destination = Join-Path $data $entry.Relative.Substring('Data/'.Length)
	New-Item -ItemType Directory -Force -Path (Split-Path $destination -Parent) | Out-Null
	Copy-Item -LiteralPath $entry.Source -Destination $destination
}

if($Native) {
	& (Join-Path $PSScriptRoot 'New-ShellBuildLabel.ps1') -Version $version -ItemId $ItemId -DataDir $data -TestTag $TestTag
	$preparation=Join-Path $data 'Preparation'
	& (Join-Path $PSScriptRoot 'New-MapPreparation.ps1') -OutDir $preparation
	Copy-Item -LiteralPath (Join-Path $repo 'mod/Data/Preparation/bzshell_init.native.cfg') -Destination (Join-Path $preparation 'bzshell_init.cfg')
	Copy-Item -LiteralPath (Join-Path $repo 'mod/Data/Config/Runtime/vrv_map_loader.cfg') -Destination $preparation
	& (Join-Path $PSScriptRoot 'New-RuntimeData.ps1') -Source $Source -OutDir (Join-Path $data 'RuntimeRecipes') | Out-Null
	# Maps is mounted after every dependency, so it is the last source root.
	# The engine lists multiplayer maps from BZN files under
	# missions\multiplayer, so each map folder sits there, as in Gravey's pack.
	$mapsDir=Join-Path $OutDir 'Maps'
	$mapProofs=Join-Path $documents 'MapCompatibility'
	foreach($entry in $ownedMaps) {
		$destination=Join-Path $mapsDir ('Missions/Multiplayer/vacuum34/'+$entry.Relative.Substring('Data/Maps/'.Length))
		New-Item -ItemType Directory -Force -Path (Split-Path $destination -Parent) | Out-Null
		if($entry.Source -like '*.inf') {
			# The pack heads both map lists (the owner's wish): "(vac34) <name>"
			# sorts before every "VSR: ..." and "[VRV] ..." name, and the Instant
			# Action catalogue takes the name from here ("[VRV] (vac34) ...").
			$latin1=[Text.Encoding]::GetEncoding(28591)
			$text=$latin1.GetString([IO.File]::ReadAllBytes($entry.Source))
			$text=[regex]::Replace($text,'(?im)^(\s*missionName\s*=\s*")(?!\(vac34\))(?:VSR:\s*)?([^"]*)"','${1}(vac34) ${2}"')
			[IO.File]::WriteAllBytes($destination,$latin1.GetBytes($text))
		} elseif($entry.Relative -like 'Data/Maps/Chillzone/*.bzn') {
			# Chillzone (T-493): VRV's mission and the owner's spawner, then
			# 2.0.185's layout (tools\chillzone_bzn.py, chillzone\SOURCES.md).
			$proofDir=Join-Path $mapProofs 'Chillzone'
			& python -I (Join-Path $PSScriptRoot 'chillzone_bzn.py') $entry.Source --output-dir (Split-Path $destination -Parent) --proof-dir $proofDir | Out-Null
			if($LASTEXITCODE) {throw "Chillzone map preparation failed: $($entry.Source)"}
		} elseif($entry.Source -like '*.bzn') {
			# Convert a build copy, never the local input or subscribed originals.
			# Python is a developer tool only; players load the finished BZN.
			& python (Join-Path $PSScriptRoot 'bzn_compat.py') convert $entry.Source --to 185 --output-dir (Split-Path $destination -Parent) | Out-Null
			if($LASTEXITCODE) {throw "Public185 map conversion failed: $($entry.Source)"}
			$proofDir=Join-Path $mapProofs (Split-Path (Split-Path $destination -Parent) -Leaf)
			New-Item -ItemType Directory -Force -Path $proofDir | Out-Null
			Move-Item -LiteralPath ($destination+'.compat.json') -Destination $proofDir
		} else {
			Copy-Item -LiteralPath $entry.Source -Destination $destination
		}
	}
	$catalogue=Join-Path $OutDir 'Catalogue/Missions/Instant/VRV Skirmish'
	$count=& (Join-Path $PSScriptRoot 'New-SkirmishMaps.ps1') -Source (@($Source)+@($mapsDir)) -OutDir (Join-Path $data 'Missions/Instant/VRV Skirmish') -ReuseSourceMap -CatalogueOutDir $catalogue
	if(-not $count) {throw 'Native Workshop catalogue is empty.'}
	# Chillzone has a listing of its own (VRV\Chillzone\Chillzone_1.inf): its
	# marker puts it in Instant Action, outside the skirmish catalogue and
	# PLAY NOW, whose maps have computers to play.
	$chillMarker=Join-Path $OutDir 'Catalogue/Missions/Instant/Chillzone/Chillzone_1.bzn'
	New-Item -ItemType Directory -Force -Path (Split-Path $chillMarker -Parent) | Out-Null
	[IO.File]::WriteAllText($chillMarker,"// VRV catalogue marker. Load geometry from higher-priority subscribed originals.`r`n",[Text.Encoding]::ASCII)
	$ownedMaps=@($ownedMaps | Where-Object {$_.Relative -notlike 'Data/Maps/Chillzone/*'})
	foreach($map in @($ownedMaps | Where-Object {$_.Relative -like '*.bzn'})) {
		$name=[IO.Path]::GetFileNameWithoutExtension($map.Source)
		if(-not(Test-Path -LiteralPath (Join-Path $catalogue "$name/$name.bzn"))) {throw "Own map $name is missing from the native catalogue."}
	}
	# PLAY NOW draws its games from this list (src/shared/PlayRoll.h).
	$ownNames=@($ownedMaps | Where-Object {$_.Relative -like '*.bzn'} | ForEach-Object {[IO.Path]::GetFileNameWithoutExtension($_.Source)})
	& (Join-Path $PSScriptRoot 'New-PlayNowMaps.ps1') -Catalogue (Join-Path $data 'Missions/Instant/VRV Skirmish') -OutFile (Join-Path $data 'Config/Shell/vrv_playnow_maps.txt') -Owned $ownNames | Out-Null
	# The menu keys' steps through the Instant Action list, in the list's own
	# order (New-ShellKeys.py maps, T-658): Up and Down select the next map.
	& python -I (Join-Path $PSScriptRoot 'New-ShellKeys.py') maps (Join-Path $data 'Config/Shell') (Join-Path $data 'Config/Shell/vrv_playnow_maps.txt') (Join-Path $data 'Chillzone/Chillzone_1.inf') | Out-Null
	if ($LASTEXITCODE) { throw "New-ShellKeys.py maps failed ($LASTEXITCODE)" }
	[IO.File]::WriteAllText((Join-Path $documents 'BUILD_MODE'),'Native preview; local verification candidate, not proof of Steam subscription acceptance.',[Text.Encoding]::ASCII)
}

foreach ($d in $docs.GetEnumerator()) {
	Copy-Item -LiteralPath (Join-Path $repo $d.Value) -Destination (Join-Path $documents $d.Key)
}
[IO.File]::WriteAllText((Join-Path $documents "VERSION"), "$version`r`n", [Text.Encoding]::ASCII)

# Only the item files may sit at the top level (the uploader's rule).
$top = @(Get-ChildItem -LiteralPath $OutDir -File | ForEach-Object { $_.Name })
foreach ($name in $top) {
	if ($name -notmatch "^$([regex]::Escape($stem))\.(cfg|ini|des|dds)$") { throw "Unexpected top-level file in the item: $name" }
}

& (Join-Path $PSScriptRoot "Test-Publishable.ps1") -Path $OutDir -NativeWorkshop:$Native
if ($LASTEXITCODE) { throw "Workshop item holds unpublishable content: $OutDir" }

$fileCount = @(Get-ChildItem -LiteralPath $OutDir -Recurse -File).Count
$size = (Get-ChildItem -LiteralPath $OutDir -Recurse -File | Measure-Object -Sum Length).Sum
$label = if ($ItemId) { "item $ItemId" } else { "new item (no workshop ID yet)" }
Write-Host "VRV $version workshop folder, $label : $fileCount files, $([math]::Round($size / 1KB)) KB -> $OutDir"
return $OutDir
