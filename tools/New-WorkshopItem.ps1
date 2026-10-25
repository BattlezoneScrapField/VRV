<#
.SYNOPSIS
Builds the Steam Workshop item folder for the BZ2 Uploader:
an isolated preview under dist\staging; New-WorkshopRelease.ps1 prepares the
single upload folder dist\workshop\VRV.
Native packaging is the default and requires ordered -Source roots.
Retired installer output is available only through -LegacySetup for developers.

.DESCRIPTION
Lays out a BZCC config mod as the uploader's ExampleConfig describes it:
only the item files at the top level, everything else in sub folders.

  Mod.cfg, Mod.ini, Mod.des   native config, dependencies and in-game description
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
Explicit alias for the default native preview in dist/staging/VRV-native-preview, using DLLs
from build.cmd native and ordered installed -Source roots. No player setup
scripts or copied map geometry are included. Steam acceptance remains separate.

.PARAMETER LegacySetup
Developer compatibility output only. Never upload this retired installer layout.

.OUTPUTS
The item folder.
#>
[CmdletBinding()]
Param(
	[string]$ItemId,
	[string]$Preview,
	[string]$OutDir,
	[switch]$Native,
	[switch]$LegacySetup,
	[ValidatePattern('^(?:[A-Za-z0-9][A-Za-z0-9._-]{0,19})?$')][string]$TestTag,
	[string[]]$Source
)

$ErrorActionPreference = "Stop"
if($Native -and $LegacySetup) {throw '-Native and -LegacySetup are mutually exclusive.'}
# The normal Workshop builder must never silently emit the retired installer.
if(-not $LegacySetup) {$Native=$true}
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
$tools = @("New-AiOverrides.ps1", "New-SkirmishMaps.ps1", "New-KeyBindings.ps1", "New-EscapeMenu.ps1", "VrvDefaults.psd1", "Start-VrvMpi.ps1")
$docs = [ordered]@{
	"README.md" = "workshop\PLAYING.md"
	"README.ru.md" = "workshop\PLAYING.ru.md"
	"CHANGELOG.md" = "CHANGELOG.md"
	"CONTROLS.md" = "docs\CONTROLS.md"
	"CREDITS.md" = "CREDITS.md"
	"LICENSING.md" = "docs\LICENSING.md"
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
$configFile=if($Native) {'item/Mod.native.cfg'} else {'item/Mod.cfg'}
$descriptionFile=if($Native) {'item/Mod.native.des'} else {'item/Mod.des'}
$required = @($configFile, "item\Mod.ini", $descriptionFile) | ForEach-Object { Join-Path $workshop $_ }
if($Native) {
	$required+=@('New-RuntimeData.ps1','New-AiOverrides.ps1','New-KeyBindings.ps1','New-SkirmishMaps.ps1','VrvDefaults.psd1' | ForEach-Object {Join-Path $repo "tools/$_"})
} else {
	$required+=@("setup\VRV-Setup.cmd", "setup\VRV-Setup.ps1" | ForEach-Object {Join-Path $workshop $_})
	$required += @($tools | ForEach-Object { Join-Path $repo "tools\$_" })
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
# another each time (src/shared/SplashScreen.cpp).
$packageData += @(& (Join-Path $PSScriptRoot 'New-SplashScreens.ps1') -SourceRoot $repo | ForEach-Object {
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
if (-not $OutDir) { $OutDir = Join-Path $dist $(if($Native){'staging/VRV-native-preview'}else{'staging/VRV-legacy-preview'}) }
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
$setup = Join-Path $OutDir "VRV Setup"
$documents = Join-Path $OutDir "VRV Documents"
New-Item -ItemType Directory -Force (Join-Path $data "Missions"), $documents | Out-Null
if(-not $Native) {New-Item -ItemType Directory -Force (Join-Path $setup 'tools') | Out-Null}

foreach ($ext in @("cfg", "ini", "des")) {
	if($Native -and $ext -eq 'cfg') {[IO.File]::WriteAllText((Join-Path $OutDir "$stem.cfg"),$nativeConfig,[Text.Encoding]::ASCII)}
	elseif($Native -and $ext -eq 'des') {Copy-Item -LiteralPath (Join-Path $workshop $descriptionFile) -Destination (Join-Path $OutDir "$stem.des")}
	else {Copy-Item -LiteralPath (Join-Path $workshop "item\Mod.$ext") -Destination (Join-Path $OutDir "$stem.$ext")}
}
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
	& (Join-Path $PSScriptRoot 'New-RuntimeData.ps1') -Source $Source -OutDir (Join-Path $data 'RuntimeRecipes') | Out-Null
	# Maps is mounted after every dependency, so it is the last source root.
	# The engine lists multiplayer maps from BZN files under
	# missions\multiplayer, so each map folder sits there, as in Gravey's pack.
	$mapsDir=Join-Path $OutDir 'Maps'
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
		} else {
			Copy-Item -LiteralPath $entry.Source -Destination $destination
		}
	}
	$catalogue=Join-Path $OutDir 'Catalogue/Missions/Instant/VRV Skirmish'
	$count=& (Join-Path $PSScriptRoot 'New-SkirmishMaps.ps1') -Source (@($Source)+@($mapsDir)) -OutDir (Join-Path $data 'Missions/Instant/VRV Skirmish') -ReuseSourceMap -CatalogueOutDir $catalogue
	if(-not $count) {throw 'Native Workshop catalogue is empty.'}
	foreach($map in @($ownedMaps | Where-Object {$_.Relative -like '*.bzn'})) {
		$name=[IO.Path]::GetFileNameWithoutExtension($map.Source)
		if(-not(Test-Path -LiteralPath (Join-Path $catalogue "$name/$name.bzn"))) {throw "Own map $name is missing from the native catalogue."}
	}
	[IO.File]::WriteAllText((Join-Path $documents 'BUILD_MODE'),'Native preview; local verification candidate, not proof of Steam subscription acceptance.',[Text.Encoding]::ASCII)
} else {
	Copy-Item -LiteralPath (Join-Path $workshop "setup\VRV-Setup.cmd") -Destination $setup
	Copy-Item -LiteralPath (Join-Path $workshop "setup\VRV-Setup.ps1") -Destination $setup
	foreach ($t in $tools) { Copy-Item -LiteralPath (Join-Path $repo "tools\$t") -Destination (Join-Path $setup "tools") }
	[IO.File]::WriteAllText((Join-Path $setup "VERSION"), "$version`r`n", [Text.Encoding]::ASCII)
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
