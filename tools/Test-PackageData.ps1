<#
.SYNOPSIS
Runs both package builders on disposable inputs containing local imports.
#>
[CmdletBinding()]
Param(
	[string]$BuilderRoot,
	[ValidateSet('all', 'release', 'native')][string]$Builder = 'all'
)

$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
if (-not $BuilderRoot) { $BuilderRoot = $repo }
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot ('VRV-package-data-' + [guid]::NewGuid().ToString('N'))
$script:checks = 0
function Assert([bool]$Condition, [string]$Message) {
	$script:checks++
	if (-not $Condition) { throw $Message }
}
function Write-Fixture([string]$Path, [string]$Text) {
	New-Item -ItemType Directory -Force -Path (Split-Path $Path -Parent) | Out-Null
	[IO.File]::WriteAllText($Path, $Text, [Text.Encoding]::ASCII)
}

try {
	New-Item -ItemType Directory -Path $work | Out-Null
	foreach ($dir in @('tools', 'docs')) { Copy-Item -LiteralPath (Join-Path $repo $dir) -Destination $work -Recurse }
	foreach ($name in @('New-Release.ps1', 'New-WorkshopItem.ps1')) {
		Copy-Item -LiteralPath (Join-Path $BuilderRoot "tools/$name") -Destination (Join-Path $work "tools/$name")
	}
	foreach ($name in @('install.ps1', 'install.cmd', 'uninstall.cmd', 'VERSION', 'CHANGELOG.md', 'CREDITS.md')) {
		Copy-Item -LiteralPath (Join-Path $repo $name) -Destination $work
	}
	foreach ($dir in @('item', 'steam')) {
		New-Item -ItemType Directory -Force -Path (Join-Path $work 'workshop') | Out-Null
		Copy-Item -LiteralPath (Join-Path $repo "workshop/$dir") -Destination (Join-Path $work 'workshop') -Recurse
	}
	foreach ($name in @('PLAYING.md', 'PLAYING.ru.md','PLAYING.native.md','PLAYING.native.ru.md')) {
		Copy-Item -LiteralPath (Join-Path $repo "workshop/$name") -Destination (Join-Path $work 'workshop')
	}
	$owned = @(& (Join-Path $repo 'tools/Get-PackageData.ps1'))
	Assert (@($owned.Relative) -contains 'Data/Config/vrv_killfeed_icons.txt') 'Killfeed native icon registry missing from reviewed package inventory.'
	foreach ($entry in $owned) {
		$destination = Join-Path $work ('mod/' + $entry.Relative)
		New-Item -ItemType Directory -Force -Path (Split-Path $destination -Parent) | Out-Null
		Copy-Item -LiteralPath $entry.Source -Destination $destination
	}
	foreach ($dll in @('Strategy02', 'Instant', 'deathmatch01', 'mpinstant', 'StratCTF')) {
		Write-Fixture (Join-Path $work "build/release/$dll.dll") 'VRV fixture mission binary'
		Write-Fixture (Join-Path $work "build/native/$dll.dll") 'VRV fixture mission binary: Mission route: native router'
	}
	Write-Fixture (Join-Path $work 'build/native/VrvPrepare.dll') 'VRV map preparation fixture binary'
	foreach($relative in @('Data/Preparation/bzshell_init.native.cfg','Data/Config/Runtime/vrv_map_loader.cfg')) {
		$destination=Join-Path $work "mod/$relative"
		New-Item -ItemType Directory -Force -Path (Split-Path $destination -Parent) | Out-Null
		Copy-Item -LiteralPath (Join-Path $repo "mod/$relative") -Destination $destination
	}
	$source=Join-Path $work 'installed originals'
	Write-Fixture (Join-Path $source 'ivscout.odf') "// PRIVATE SOURCE SENTINEL`r`n[GameObjectClass]`r`nclassLabel=wingman`r`n[CraftClass]`r`n"
	Write-Fixture (Join-Path $source 'bzgame_keys.cfg') '// PRIVATE SOURCE SENTINEL'
	Write-Fixture (Join-Path $source 'bzgame_command.cfg') "// PRIVATE SOURCE SENTINEL`r`nCreateControl(`"CommandPanel`",`"WINDOW`")`r`n{`r`nOnEvent(`"PressCommand0`") {Cmd(`"control.command.item0.trigger`");}`r`n}`r`n"
	Write-Fixture (Join-Path $source 'native.bzn') "binarySave [1] = false`r`ndllName = strategy02.dll`r`nmsn_filename = native.bzn`r`nPlayer_1 Enemy_2`r`n"
	Write-Fixture (Join-Path $source 'native.inf') "// PRIVATE SOURCE SENTINEL`r`n[DESCRIPTION]`r`nmissionName = `"Native`"`r`n[NetVars]`r`nivar3 = 1`r`n"
	# Stand-ins for vacuum34's own maps, which the native item publishes; a
	# stale copy under an old name beside them must stay local.
	$ownedList = & (Join-Path $repo 'tools/Get-PackageData.ps1') -OwnedMapNames
	foreach ($folder in $ownedList.Maps.Keys) {
		$name = $ownedList.Maps[$folder]
		foreach ($suffix in $ownedList.Files) {
			$text = switch ($suffix) {
				'.bzn' { "version [1] =`r`n1196`r`nsaveType [1] =`r`n0`r`nbinarySave [1] =`r`nfalse`r`ndllName = strategy02.dll`r`nmsn_filename = $name.bzn`r`nPlayer_1 Enemy_2`r`n[GameObject]`r`nobjClass = testcraft`r`nseqno [1] =`r`n800001`r`ncurPilot = testpilot`r`nejectRatio [1] =`r`n3.00000012e-01`r`nillumination [1] =`r`n1.00000000e+00`r`n" }
				'.inf' { "[DESCRIPTION]`r`nmissionName = `"$name`"`r`n[NetVars]`r`nivar3 = 1`r`n" }
				default { "VRV own map fixture $name$suffix" }
			}
			Write-Fixture (Join-Path $work "mod/Data/Maps/$folder/$name$suffix") $text
		}
	}
	# Chillzone (T-493): a binary stand-in tools\chillzone_bzn.py takes.
	foreach ($folder in $ownedList.Chillzone.Keys) {
		$name = $ownedList.Chillzone[$folder]
		foreach ($suffix in $ownedList.ChillzoneFiles) {
			$path = Join-Path $work "mod/Data/Maps/$folder/$name$suffix"
			if ($suffix -eq '.bzn') {
				$pyCmd = Get-Command python -ErrorAction SilentlyContinue; $pyExe = if ($pyCmd) { $pyCmd.Source } elseif (Test-Path 'C:\ProgramData\SAI\SAIPEN\python\3.11.9-64\python.exe') { 'C:\ProgramData\SAI\SAIPEN\python\3.11.9-64\python.exe' } else { 'python' }
				& $pyExe -I (Join-Path $repo 'tools/tests/chillzone_fixture.py') $path
				Assert ($LASTEXITCODE -eq 0) 'Chillzone map fixture was not written.'
			} else { Write-Fixture $path "VRV Chillzone fixture $name$suffix" }
		}
	}
	$ownedMaps = @(& (Join-Path $work 'tools/Get-PackageData.ps1') -OwnedMaps)
	Assert ($ownedMaps.Count -eq $ownedList.Maps.Count * $ownedList.Files.Count + $ownedList.Chillzone.Count * $ownedList.ChillzoneFiles.Count) 'Own map inventory is incomplete.'
	$imports = @('Data/Maps/Local [map]/local.bzn', 'Data/Maps/Hard/hard3.TRN', 'Data/Config/Shell/bzshell_multi_VSRst2.cfg', 'Data/Config/Escape/local-copy.cfg', 'Data/unknown-import.txt')
	$originalHashes = @{}
	foreach ($relative in $imports) {
		$path = Join-Path $work ('mod/' + $relative)
		Write-Fixture $path 'LOCAL IMPORT - never package'
		$originalHashes[$relative] = (Get-FileHash -LiteralPath $path).Hash
	}
	$preview = Join-Path $work 'preview.dds'
	Write-Fixture $preview 'DDS fixture preview'
	$version = (Get-Content -LiteralPath (Join-Path $work 'VERSION') -Raw).Trim()
	$cases = if ($Builder -eq 'all') { @('release', 'native') } else { @($Builder) }
	foreach ($case in $cases) {
		if ($case -eq 'release') {
			& (Join-Path $work 'tools/New-Release.ps1') | Out-Null
			$outputRoot = Join-Path $work "dist/VRV-$version"
			$dataRoot = Join-Path $outputRoot 'mod'
			$expected = $owned
			$zip = Join-Path $work "dist/VRV-$version.zip"
			Expand-Archive -LiteralPath $zip -DestinationPath (Join-Path $work 'unzipped')
			Assert (-not (Test-Path -LiteralPath (Join-Path $work "unzipped/VRV-$version/mod/Data/Maps"))) 'Archive must exclude local maps.'
		} else {
			$outputRoot = Join-Path $work 'dist/workshop/fixture'
			& (Join-Path $work 'tools/New-WorkshopItem.ps1') -ItemId '1234567890' -Preview $preview -OutDir $outputRoot -Source @($source) | Out-Null
			$dataRoot = Join-Path $outputRoot 'VRV'
			$expected = @($owned | Where-Object { $_.Relative -ne 'VRV.cfg' })
			Assert (Test-Path -LiteralPath (Join-Path $outputRoot '1234567890.dds')) 'Workshop preview must be retained.'
			if($case -eq 'native') {
				$menu=[IO.File]::ReadAllText((Join-Path $dataRoot 'Config/Shell/vrv_shell_build_label.cfg'))
				Assert ($menu.Contains('Text("VRV '+$version+'")')) 'Main-menu label must use the packaged version.'
				Assert (-not $menu.Contains('Text("TEST ')) 'A normal package must not display a TEST marker.'
				$menu=Join-Path $dataRoot 'Config/Shell/bzshell.cfg'
				$ownedMenu=Join-Path $repo 'mod/Data/Config/Shell/bzshell.cfg'
				Assert ((Test-Path -LiteralPath $menu) -and (Get-FileHash -LiteralPath $menu).Hash -eq (Get-FileHash -LiteralPath $ownedMenu).Hash) 'Packaged main menu must be the VRV-owned menu, never an installed original.'
				$tagged=Join-Path $work 'tagged-menu'
				& (Join-Path $work 'tools/New-ShellBuildLabel.ps1') -Version $version -ItemId '1234567890' -DataDir $tagged -TestTag 'MPI-123'
				Assert ([IO.File]::ReadAllText((Join-Path $tagged 'Config/Shell/vrv_shell_build_label.cfg')).Contains('Text("TEST MPI-123")')) 'A test package must display its exact test identifier.'
				$invalid=Join-Path $work 'invalid-menu';$rejected=$false
				try { & (Join-Path $work 'tools/New-ShellBuildLabel.ps1') -Version $version -ItemId '1234567890' -DataDir $invalid -TestTag 'bad";Cmd("quit");' } catch {$rejected=$true}
				Assert ($rejected -and -not (Test-Path -LiteralPath $invalid)) 'Unsafe test metadata must be rejected before creating output.'
				Assert (-not(Test-Path -LiteralPath (Join-Path $outputRoot 'VRV Setup'))) 'Native item retained an external setup.'
				# One scan of the real item with all four planted (T-651: it was four
				# scans): each must be reported by name.
				$suffixes=@('.ps1','.cmd','.bat','.exe')
				$injected=@(foreach($suffix in $suffixes) { $at=Join-Path $outputRoot ('VRV Documents/unwanted'+$suffix); Write-Fixture $at 'fixture unwanted setup file'; $at })
				try {
					$report=& (Join-Path $work 'tools/Test-Publishable.ps1') -Path $outputRoot -NativeWorkshop *>&1 | Out-String
					Assert ($LASTEXITCODE -eq 1) 'Native content validation accepted external setup files.'
					foreach($suffix in $suffixes) {
						Assert ($report.Contains('unwanted'+$suffix+': external setup or executable script is forbidden')) "Native content validation accepted an external $suffix file."
					}
				} finally {foreach($at in $injected) {Remove-Item -LiteralPath $at}}
				Assert (@(Get-ChildItem -LiteralPath $outputRoot -Recurse -File | Where-Object Extension -in @('.cmd','.ps1','.exe')).Count -eq 0) 'Native item contains executable setup/generator files.'
				$startupMaps=@(Get-ChildItem -LiteralPath $dataRoot -Recurse -File -Filter '*.bzn')
				# Owned missions only: the empty startup and menu-trip missions and Map Creator's
				# blank (vacuum34's own template, New-MapTemplates.ps1), each under a vrv_ name.
				$ownedMissions=@((Join-Path $dataRoot 'Preparation/vrv_prepare.bzn'),(Join-Path $dataRoot 'Preparation/vrv_trip.bzn'),(Join-Path $dataRoot 'Templates/vrv_new_blank.bzn'))
				Assert ($startupMaps.Count -eq 3 -and @($startupMaps | Where-Object { $_.FullName -notin $ownedMissions }).Count -eq 0) 'Native high-priority data must contain only the owned startup, menu-trip and Map Creator blank missions.'
				$markers=@(Get-ChildItem -LiteralPath (Join-Path $outputRoot 'Catalogue') -Recurse -File -Filter '*.bzn')
				Assert ($markers.Count -eq 1 + $ownedList.Maps.Count + $ownedList.Chillzone.Count -and @($markers | Where-Object Length -ge 128).Count -eq 0) 'Native catalogue marker missing or includes source geometry.'
				# Chillzone: its own listing in Instant Action, never a skirmish or PLAY NOW map.
				Assert ((Test-Path -LiteralPath (Join-Path $outputRoot 'Catalogue/Missions/Instant/Chillzone/Chillzone_1.bzn')) -and (Test-Path -LiteralPath (Join-Path $dataRoot 'Chillzone/Chillzone_1.inf'))) 'Chillzone has no Instant Action listing.'
				Assert (-not (Test-Path -LiteralPath (Join-Path $outputRoot 'Catalogue/Missions/Instant/VRV Skirmish/Chillzone_1')) -and -not ([IO.File]::ReadAllText((Join-Path $dataRoot 'Config/Shell/vrv_playnow_maps.txt')) -match '(?i)chillzone')) 'Chillzone is listed as a skirmish or PLAY NOW map.'
				foreach ($entry in $ownedMaps) {
					$shipped = Join-Path $outputRoot ('Maps/Missions/Multiplayer/vacuum34/' + $entry.Relative.Substring('Data/Maps/'.Length))
					if ($entry.Relative -like 'Data/Maps/Chillzone/*.bzn') {
						$proof=[IO.File]::ReadAllText((Join-Path $outputRoot 'VRV Documents/MapCompatibility/Chillzone/Chillzone_1.bzn.chillzone.json')) | ConvertFrom-Json
						Assert ($proof.spawners -eq 1 -and $proof.source_sha256 -eq (Get-FileHash -LiteralPath $entry.Source).Hash.ToLowerInvariant() -and $proof.target_sha256 -eq (Get-FileHash -LiteralPath $shipped).Hash.ToLowerInvariant()) 'Chillzone proof is not bound to the actual source and shipped map.'
					} elseif ($entry.Source -like '*.inf') {
						# Only the name changes: "(vac34) <name>" heads both map lists.
						$sourceText = [IO.File]::ReadAllText($entry.Source)
						$expectedText = [regex]::Replace($sourceText, '(?im)^(\s*missionName\s*=\s*")([^"]*)"', '${1}(vac34) ${2}"')
						Assert ((Test-Path -LiteralPath $shipped) -and ([IO.File]::ReadAllText($shipped) -ceq $expectedText)) "Own map description is not the source with its (vac34) name: $($entry.Relative)"
					} elseif($entry.Source -like '*.bzn') {
						$expectedMap=[IO.File]::ReadAllText($entry.Source).Replace("ejectRatio [1] =`r`n3.00000012e-01`r`n",'')
						Assert ([IO.File]::ReadAllText($shipped) -ceq $expectedMap) "Public185 conversion changed unrelated map bytes: $($entry.Relative)"
						$proofFile=Join-Path $outputRoot ('VRV Documents/MapCompatibility/'+(Split-Path (Split-Path $entry.Source -Parent) -Leaf)+'/'+(Split-Path $entry.Source -Leaf)+'.compat.json')
						$proof=[IO.File]::ReadAllText($proofFile) | ConvertFrom-Json
						Assert ($proof.source_sha256 -eq (Get-FileHash -LiteralPath $entry.Source).Hash.ToLowerInvariant() -and $proof.target_sha256 -eq (Get-FileHash -LiteralPath $shipped).Hash.ToLowerInvariant()) 'Map compatibility proof is not bound to the actual source and shipped map.'
					} else {
						Assert ((Test-Path -LiteralPath $shipped) -and (Get-FileHash -LiteralPath $shipped).Hash -eq (Get-FileHash -LiteralPath $entry.Source).Hash) "Native item lost or changed own map file: $($entry.Relative)"
					}
				}
				$ownNames = @(Get-ChildItem -LiteralPath (Join-Path $outputRoot 'VRV/Missions/Instant/VRV Skirmish') -Recurse -Filter '*.inf' |
					ForEach-Object { [regex]::Match([IO.File]::ReadAllText($_.FullName), 'missionName\s*=\s*"([^"]*)"').Groups[1].Value } |
					Where-Object { $_ -like '*(vac34)*' })
				Assert ($ownNames.Count -eq $ownedList.Maps.Count -and @($ownNames | Where-Object { $_ -notlike '`[VRV`] (vac34) *' }).Count -eq 0) 'Own maps are not named "[VRV] (vac34) ..." in the Instant Action catalogue.'
				Assert (@(Get-ChildItem -LiteralPath (Join-Path $outputRoot 'Maps') -Recurse -File).Count -eq $ownedMaps.Count) 'Native item copied map files outside the own map inventory.'
				$config=[IO.File]::ReadAllText((Join-Path $outputRoot '1234567890.cfg'))
				$catalogue=$config.IndexOf('AddLocalWorkshopDirRecurse("Catalogue")')
				Assert ($catalogue -gt $config.IndexOf('AddDirRecurse("@rootdir\bz2r_res")')) 'Catalogue precedes stock map originals.'
				$mapsMount=$config.IndexOf('AddLocalWorkshopDirRecurse("Maps")')
				Assert ($mapsMount -gt $config.IndexOf('AddDirRecurse("@rootdir\bz2r_res")') -and $mapsMount -lt $catalogue) 'Own maps are not mounted between stock originals and their markers.'
				Assert ($config -notmatch 'AddGlobalConfigMod\(|Generated|VRV_NATIVE_DEPENDENCIES') 'Native mount recurses the whole item or retains the external setup path.'
				$ids=@('1325933293\VSR','3532748119','1329659846','2785557433','2785542655','2814914461','2049956570','3493379153','2467249743')
				foreach($id in $ids) {$at=$config.IndexOf('AddDirRecurse("@workshop\'+$id+'")');Assert ($at -ge 0 -and $at -lt $catalogue) "Native dependency $id is absent or below markers."}
				Assert (Test-Path -LiteralPath (Join-Path $dataRoot 'RuntimeRecipes/vrv_ai_policy.ini')) 'Native runtime policy missing.'
				Assert (Test-Path -LiteralPath (Join-Path $dataRoot 'Missions/VrvPrepare.dll')) 'Native map preparation binary missing.'
				$prepare=[IO.File]::ReadAllBytes((Join-Path $dataRoot 'Preparation/vrv_prepare.bzn'))
				Assert ($prepare.Length -gt 8000 -and [Text.Encoding]::ASCII.GetString($prepare).Contains('VrvPrepare.dll')) 'Owned empty startup mission is missing or malformed.'
				Assert ($config.IndexOf('AddStream("vrv_map_overlay")') -lt $config.IndexOf('AddDirRecurse("@mydocsdir\addon")')) 'Map preparation overlay loses priority to originals.'
				foreach($file in Get-ChildItem -LiteralPath $outputRoot -Recurse -File | Where-Object Extension -ne '.dll') {
					Assert (-not [IO.File]::ReadAllText($file.FullName).Contains('PRIVATE SOURCE SENTINEL')) 'Native package copied upstream source.'
				}
				$description=[IO.File]::ReadAllText((Join-Path $outputRoot '1234567890.des'))
				Assert (-not $description.Contains('VRV-Setup.cmd')) 'Native in-game description requires a setup script.'
				$nativeBinary=Join-Path $work 'build/native/Strategy02.dll'
				$nativeBytes=[IO.File]::ReadAllBytes($nativeBinary)
				$packageHash=(Get-FileHash -LiteralPath (Join-Path $outputRoot '1234567890.cfg')).Hash
				try {
					Write-Fixture $nativeBinary 'ordinary Strategy fixture without native factory'
					$failure=$null
					try {& (Join-Path $work 'tools/New-WorkshopItem.ps1') -Native -Source @($source) -OutDir $outputRoot | Out-Null} catch {$failure=$_.Exception.Message}
					Assert ($null -ne $failure -and $failure.Contains('Native Strategy02 build missing')) 'Native package accepted an ordinary mission binary.'
					Assert ((Get-FileHash -LiteralPath (Join-Path $outputRoot '1234567890.cfg')).Hash -eq $packageHash) 'Wrong native binary replaced the existing package.'
				} finally {[IO.File]::WriteAllBytes($nativeBinary,$nativeBytes)}
				$failure=$null
				try {& (Join-Path $work 'tools/New-WorkshopItem.ps1') -Native -OutDir $outputRoot | Out-Null} catch {$failure=$_.Exception.Message}
				Assert ($null -ne $failure -and $failure.Contains('requires ordered installed -Source')) 'Native builder guessed missing source roots.'
				Assert ((Get-FileHash -LiteralPath (Join-Path $outputRoot '1234567890.cfg')).Hash -eq $packageHash) 'Missing native sources replaced the existing package.'
			}
		}
		foreach ($entry in $expected) {
			$relative = if ($case -eq 'release') { $entry.Relative } else { $entry.Relative.Substring('Data/'.Length) }
			if($case -eq 'native' -and $relative -eq 'Config/Shell/vrv_shell_build.cfg') {
				$buildVars=[IO.File]::ReadAllText((Join-Path $dataRoot $relative))
				Assert ($buildVars.Contains('CreateString("vrv.build.caption", "VRV '+$version+'");') -and $buildVars.Contains('CreateString("vrv.ui.text", "");')) 'Native main-menu variables must carry the stamped version and stable text-list binding.'
				continue
			}
			# The map list's keys (T-658): the package writes the steps from its own
			# PLAY NOW list (New-ShellKeys.py maps), Down from the first, Up from the last.
			if($case -eq 'native' -and $relative -eq 'Config/Shell/Keys/vrv_kb_maplist.cfg') {
				$keysDir=Join-Path $dataRoot 'Config/Shell/Keys'
				$steps=@(Get-ChildItem -LiteralPath $keysDir -Filter 'vrv_kb_map_*.cfg' | Where-Object Name -match '^vrv_kb_map_\d+\.cfg$').Count
				$list=[IO.File]::ReadAllText((Join-Path $dataRoot $relative))
				Assert ($steps -gt 0 -and $list.Contains('Exec("vrv_kb_map_0.cfg");') -and $list.Contains('Exec("vrv_kb_map_'+($steps-1)+'.cfg");') -and -not (Test-Path -LiteralPath (Join-Path $keysDir "vrv_kb_map_$steps.cfg"))) 'Native map list keys must step through the package''s own map list.'
				continue
			}
			Assert ((Get-FileHash -LiteralPath (Join-Path $dataRoot $relative)).Hash -eq (Get-FileHash -LiteralPath $entry.Source).Hash) "$case lost or changed owned data: $relative"
		}
		foreach ($relative in $imports) {
			$packaged = if ($case -eq 'release') { $relative } else { $relative.Substring('Data/'.Length) }
			Assert (-not (Test-Path -LiteralPath (Join-Path $dataRoot $packaged))) "$case included local import: $relative"
			Assert ((Get-FileHash -LiteralPath (Join-Path $work ('mod/' + $relative))).Hash -eq $originalHashes[$relative]) "$case modified local import: $relative"
		}
		# Missing reviewed input must refuse before replacing the last package.
		$sentinel = Join-Path $outputRoot 'keep-existing.txt'
		Write-Fixture $sentinel 'keep previous output'
		$missing = Join-Path $work 'mod/Data/Config/Escape/vrv_escape_heal.cfg'
		Move-Item -LiteralPath $missing -Destination ($missing + '.held')
		try {
			$failure = $null
			try {
				if ($case -eq 'release') { & (Join-Path $work 'tools/New-Release.ps1') | Out-Null }
				else { & (Join-Path $work 'tools/New-WorkshopItem.ps1') -Preview $preview -OutDir $outputRoot -Source @($source) | Out-Null }
			} catch { $failure = $_.Exception.Message }
			Assert ($null -ne $failure -and $failure.Contains('Package data missing:')) "$case must report missing reviewed data."
			Assert (Test-Path -LiteralPath $sentinel) "$case replaced an existing package before validating inputs."
		} finally { Move-Item -LiteralPath ($missing + '.held') -Destination $missing }
	}
	# Reparse-point inputs are never followed, even inside an approved directory.
	$escape = Join-Path $work 'mod/Data/Config/Escape'
	$held = Join-Path $work 'held-escape'
	Move-Item -LiteralPath $escape -Destination $held
	try {
		New-Item -ItemType Junction -Path $escape -Target $held | Out-Null
		$failure = $null
		try { & (Join-Path $work 'tools/Get-PackageData.ps1') | Out-Null } catch { $failure = $_.Exception.Message }
		Assert ($null -ne $failure -and $failure.Contains('contains a link:')) 'Reviewed paths must reject a linked parent.'
	} finally {
		if ((Get-Item -LiteralPath $escape -Force -ErrorAction SilentlyContinue).Attributes -band [IO.FileAttributes]::ReparsePoint) { [IO.Directory]::Delete($escape) }
		Move-Item -LiteralPath $held -Destination $escape
	}
	Write-Host "PASS: $script:checks package-data checks; actual builders exclude imports, preserve owned bytes and previous output, reject linked inputs."
} finally {
	$full = [IO.Path]::GetFullPath($work)
	if ((Split-Path $full -Parent) -ine $tempRoot -or [IO.Path]::GetFileName($full) -notlike 'VRV-package-data-*') { throw 'Unsafe fixture cleanup path.' }
	if (Test-Path -LiteralPath $full) { Remove-Item -LiteralPath $full -Recurse -Force }
}
