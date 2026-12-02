<#
.SYNOPSIS
Builds VRV skirmish entries for Instant Action from installed multiplayer strat maps.

.DESCRIPTION
For every multiplayer strategy map found under -Source (a .bzn that names
strategy02.dll and has an .inf with [NetVars]), writes into -OutDir:

  <map>\<map>_vrv.bzn   copy of the map whose dllName is Instant.dll, VRV's
                        skirmish engine (text and binary .bzn both handled).
  <map>\<map>_vrv.inf   Instant Action description using VRV's IA option
                        pages (AIP set, CPU 1-14 races, alliance groups, MPI
                        rules). Both layouts use VrvDefaults.psd1 for their
                        starting preset, including the AIP and recycler list.
  <MpiOutDir>/<map>.inf multiplayer description with the same preset. The
                        original map and its layout remain unchanged.

Map geometry stays on the user's machine. Native catalogue output contains
only VRV metadata and original listing markers, never rewritten geometry.

.PARAMETER ReuseSourceMap
Experimental build-time catalogue. Writes an original-name IA INF;
the BZN is loaded from the subscribed map pack. Requires a Strategy02.dll
built with VRV_DIRECT_SOURCE_MAPS=1. IA/MP INF name coexistence still needs
engine verification; do not use this mode in a published package yet.

.PARAMETER CatalogueOutDir
For ReuseSourceMap: a separate root for original VRV listing markers. Mount it
AFTER every subscribed map source. The engine lists BZN files, but the earlier
subscribed BZN supplies the geometry. Each native INF contains IA options and
MPI NetVars together, avoiding a same-name description collision.

.OUTPUTS
The number of maps written.
#>
[CmdletBinding()]
Param(
	[Parameter(Mandatory)] [string[]]$Source,
	[Parameter(Mandatory)] [string]$OutDir,
	[string]$MpiOutDir,
	# Build-time catalogue: own IA metadata points at the subscribed original
	# map. Strategy02.dll chooses VRV's IA mission when networking is off.
	[switch]$ReuseSourceMap,
	[string]$CatalogueOutDir
)

$ErrorActionPreference = "Stop"
$latin1 = [System.Text.Encoding]::GetEncoding(28591)
$catalogueMarker="// VRV catalogue marker. Load geometry from higher-priority subscribed originals.`r`n"
$catalogueHeader='// VRV native map description (generated).'
if($CatalogueOutDir) {
	if(-not $ReuseSourceMap -or $MpiOutDir) {throw 'CatalogueOutDir requires ReuseSourceMap and one combined description; omit MpiOutDir.'}
	$CatalogueOutDir=[IO.Path]::GetFullPath($CatalogueOutDir).TrimEnd('\')
	$metadataRoot=[IO.Path]::GetFullPath($OutDir).TrimEnd('\')
	foreach($inputRoot in @($Source | ForEach-Object {[IO.Path]::GetFullPath($_).TrimEnd('\')})) {
		if($metadataRoot -ieq $inputRoot -or $metadataRoot.StartsWith($inputRoot+'\',[StringComparison]::OrdinalIgnoreCase) -or $inputRoot.StartsWith($metadataRoot+'\',[StringComparison]::OrdinalIgnoreCase)) {throw 'Native metadata must be separate from source roots.'}
	}
	foreach($other in @($metadataRoot)+@($Source | ForEach-Object {[IO.Path]::GetFullPath($_).TrimEnd('\')})) {
		if($CatalogueOutDir -ieq $other -or $CatalogueOutDir.StartsWith($other+'\',[StringComparison]::OrdinalIgnoreCase) -or $other.StartsWith($CatalogueOutDir+'\',[StringComparison]::OrdinalIgnoreCase)) {throw 'Catalogue markers must be separate from source and metadata roots.'}
	}
	foreach($outputRoot in @($CatalogueOutDir,$metadataRoot)) {
	$check=$outputRoot
	while($check) {
		$exists = $false
		try { $exists = Test-Path -LiteralPath $check -ErrorAction Stop } catch [UnauthorizedAccessException] { break }
		if($exists) {
			$entry=Get-Item -LiteralPath $check -Force
			if($entry.Attributes -band [IO.FileAttributes]::ReparsePoint) {throw "Catalogue path contains a link: $check"}
		}
		$parent=Split-Path $check -Parent
		if($parent -eq $check) {break}; $check=$parent
	}
	}
}
# Read literal data without module auto-loading: a Windows PowerShell child
# of pwsh can inherit module paths that hide Import-PowerShellDataFile.
$presetAst = [scriptblock]::Create([IO.File]::ReadAllText((Join-Path $PSScriptRoot 'VrvDefaults.psd1'))).Ast
if ($presetAst.EndBlock.Statements.Count -ne 1) { throw 'VrvDefaults.psd1 must contain one literal hashtable.' }
$preset = $presetAst.EndBlock.Statements[0].PipelineElements[0].Expression.SafeGetValue()

# Preserve the map's metadata and unrelated variables. Only this section's
# preset keys are replaced; a key in another section is never touched.
function Set-InfSection([string[]]$Lines, [string]$Section, $Values) {
	$result = [System.Collections.Generic.List[string]]::new()
	$current = ''; $seenSection = $false; $remaining = @{}
	foreach ($key in $Values.Keys) { $remaining[$key] = $Values[$key] }
	foreach ($line in $Lines) {
		if ($line -match '^\s*\[([^\]]+)\]') {
			if ($current -eq $Section) {
				foreach ($key in @($remaining.Keys | Sort-Object)) { $result.Add("$key = $($remaining[$key])"); $remaining.Remove($key) }
			}
			$current = $Matches[1]
			if ($current -eq $Section) { $seenSection = $true }
		}
		if (($current -eq $Section) -and ($line -match '^\s*([^=\s]+)\s*=')) {
			$key = $Matches[1]
			if ($Values.Contains($key)) {
				if ($remaining.ContainsKey($key)) { $result.Add("$key = $($remaining[$key])"); $remaining.Remove($key) }
				continue
			}
		}
		$result.Add($line)
	}
	if (-not $seenSection) { $result.Add("[$Section]") }
	foreach ($key in @($remaining.Keys | Sort-Object)) { $result.Add("$key = $($remaining[$key])") }
	return $result.ToArray()
}

# An MPI netvar of the map, clamped to Min..Max, or Default when the map has none.
function Get-NetVar([string[]]$Lines, [string]$Key, [int]$Default, [int]$Min, [int]$Max) {
	$text = Get-InfValue $Lines $Key 'NetVars'
	$value = 0
	if (-not $text -or -not [int]::TryParse($text, [ref]$value)) { return $Default }
	return [Math]::Max($Min, [Math]::Min($Max, $value))
}

function Get-InfValue([string[]]$Lines, [string]$Key, [string]$Section = 'DESCRIPTION') {
	$current = ''
	foreach ($line in $Lines) {
		if ($line -match '^\s*\[([^\]]+)\]') { $current = $Matches[1]; continue }
		if ($current -ine $Section) { continue }
		if ($line -match ('^\s*' + [regex]::Escape($Key) + '\s*=\s*(?:"(?<value>[^"]*)"|(?<value>[^/;]*?))\s*(?://.*|;.*)?$')) {
			return $Matches['value'].Trim()
		}
	}
	return $null
}

# The map's number for the Play Presets pool editor: the shell's Instant
# Action selection does not reach VRV's menu trip, so selecting a map applies
# this .inf's options_instant_float30, which the trip reads (PlayRoll.h MapId,
# FNV-1a of the lower-case file name, 24 bits plus one: exact in a float).
function Get-MapId([string]$File) {
	# Whole numbers below 2^56 throughout: a long holds every product exactly
	# (0xFFFFFFFF would be -1 here).
	[long]$h = 2166136261
	foreach ($b in [Text.Encoding]::ASCII.GetBytes($File.ToLowerInvariant())) { $h = (($h -bxor $b) * 16777619) % 4294967296 }
	return [int](($h % 16777216) + 1)
}
New-Item -ItemType Directory -Force $OutDir | Out-Null
$written = 0
$seen = @{}
$mapIds = @{}
# Maps the owner took out of VRV's lists (T-657); VSR's item still has its own copy.
$removedMaps = @('vsrterrace2')

foreach ($root in $Source) {
	if (-not (Test-Path -LiteralPath $root)) { continue }
	foreach ($bzn in Get-ChildItem -LiteralPath $root -Recurse -Filter *.bzn -File) {
		$base = [System.IO.Path]::GetFileNameWithoutExtension($bzn.Name)
		if ($base -like "*_vrv") { continue }
		if ($removedMaps -contains $base.ToLowerInvariant()) { continue }
		$inf = Join-Path $bzn.DirectoryName "$base.inf"
		if (-not (Test-Path -LiteralPath $inf)) { continue }
		$infLines = Get-Content -LiteralPath $inf
		if (-not ($infLines -match '^\s*\[NetVars\]')) { continue } # not a multiplayer map

		$bytes = [System.IO.File]::ReadAllBytes($bzn.FullName)
		$text = $latin1.GetString($bytes)
		if ($text -notmatch '(?i)strategy02\.dll') { continue } # deathmatch or other DLL

		$key = $base.ToLowerInvariant()
		if ($seen.ContainsKey($key)) { continue } # the first pack listed wins, as in the game
		$seen[$key] = $true

		$name = Get-InfValue $infLines "missionName"
		if (-not $name) { $name = $base }
		$tga = Get-InfValue $infLines "mapTga"
		$des = Get-InfValue $infLines "mapDesc"
		# FFA maps use player starts as well as MPI's Enemy_<n> starts.
		# Count each usable team once; team 1 belongs to the human. Other
		# strategy maps keep their existing Enemy_6..15 computer layout.
		$isFfa = (Get-NetVar $infLines "ivar3" 1 0 1) -eq 0
		$minTeam = if ($isFfa) { 2 } else { 6 }
		$pathPattern = if ($isFfa) { '(?i)(?:enemy|player)_(\d+)\b' } else { '(?i)enemy_(\d+)\b' }
		$bases = @([regex]::Matches($text, $pathPattern) |
			ForEach-Object { [int]$_.Groups[1].Value } |
			Where-Object { $_ -ge $minTeam -and $_ -le 15 } |
			Sort-Object -Unique).Count
		if ($isFfa) {
			# VSR FFA maps also place Enemy_11..15 MPI aliases 18..161 m inside
			# Player_2..10 bases (T-532). When AiPath coordinates are present,
			# count only distinct bases >= 180 m from Player_1 and each other.
			$coordMatches = [regex]::Matches($text, '(?i)label\s*=\s*((?:player|enemy)_(\d+))\s*\r?\npointCount\s*\[\d+\]\s*=\s*\d+\s*\r?\npoints\s*\[\d+\]\s*=\s*\r?\n\s*x\s*\[\d+\]\s*=\s*([-\d.eE+]+)\s*\r?\n\s*z\s*\[\d+\]\s*=\s*([-\d.eE+]+)')
			if ($coordMatches.Count -gt 0) {
				$ordered = @($coordMatches | ForEach-Object {
					[pscustomobject]@{
						IsEnemy = $_.Groups[1].Value.StartsWith('e', [StringComparison]::OrdinalIgnoreCase)
						Team = [int]$_.Groups[2].Value
						X = [double]::Parse($_.Groups[3].Value, [Globalization.CultureInfo]::InvariantCulture)
						Z = [double]::Parse($_.Groups[4].Value, [Globalization.CultureInfo]::InvariantCulture)
					}
				} | Where-Object { $_.Team -ge 1 -and $_.Team -le 15 } | Sort-Object IsEnemy, Team)
				$kept = @()
				$usedTeams = @{}
				foreach ($pt in $ordered) {
					if ($usedTeams.ContainsKey($pt.Team)) { continue }
					$tooClose = $false
					foreach ($k in $kept) {
						$dx = $pt.X - $k.X; $dz = $pt.Z - $k.Z
						if (($dx * $dx + $dz * $dz) -lt (180.0 * 180.0)) { $tooClose = $true; break }
					}
					if (-not $tooClose) {
						$kept += $pt
						$usedTeams[$pt.Team] = $true
					}
				}
				$bases = @($kept | Where-Object { $_.Team -ge 2 }).Count
			}
		}
		$bases = [Math]::Max(1, [Math]::Min(14, $bases))
		$cycle = @(105, 101, 99, 102) # ISDF, Hadean, Cerberi, Scion
		if ($MpiOutDir -or $CatalogueOutDir) {
			$net = @{}
			if($CatalogueOutDir) {
				# Preserve unrelated map NetVars as values, without copying its
				# source file/header. Own defaults below replace only their keys.
				$current=''
				foreach($line in $infLines) {
					if($line -match '^\s*\[([^\]]+)\]') {$current=$Matches[1];continue}
					if($current -ine 'NetVars' -or $line -notmatch '^\s*([A-Za-z_][A-Za-z0-9_.]*)\s*=\s*(.*)$') {continue}
					$key=$Matches[1]; $value=$Matches[2]; $quoted=$false
					for($i=0;$i -lt $value.Length;$i++) {
						if($value[$i] -eq '"') {$quoted=-not $quoted;continue}
						if(-not $quoted -and ($value[$i] -eq ';' -or ($value[$i] -eq '/' -and $i+1 -lt $value.Length -and $value[$i+1] -eq '/'))) {$value=$value.Substring(0,$i);break}
					}
					$net[$key]=$value.Trim()
				}
			}
			foreach ($key in $preset.NetVars.Keys) {
				$value = $preset.NetVars[$key]
				$net[$key] = if ($key -like 'svar*') { '"' + $value + '"' } else { $value }
			}
			# Strategy maps become MPI here: their stock ST asset check omits
			# the CPU units and virtual classes. Keep map-specific asset lists.
			$assetCheck = Get-InfValue $infLines 'svar8' 'NetVars'
			if (-not $assetCheck -or $assetCheck -imatch '^STvsrcheck(?:\.odf)?$') {
				$net.svar8 = '"MPIVSRCheck.odf"'
			}
			# FFA retains its map layout and player slots; both layouts use MPI.
			$net.ivar3 = [int](-not $isFfa)
			$net.ivar2 = $preset.NetVars.ivar2
			# Match IA's race cycle and clear CPUs beyond this map's capacity;
			# never inherit stale computer choices from the source description.
			foreach ($cpu in 2..10) {
				$net["ivar$(94 + $cpu)"] = if ($cpu -le $bases) { $cycle[($cpu - 2) % $cycle.Count] } else { 0 }
			}
			$extra = if ($isFfa) { 'VSRffampi' } else { 'VSRstmpi' }
			$net.svar7 = '"' + $extra + '"'
			if($MpiOutDir) {
				$mpi = Set-InfSection $infLines 'DESCRIPTION' @{ missionName = '"[VRV MPI] ' + $name + '"' }
				$mpi = Set-InfSection $mpi 'NetVars' $net
				New-Item -ItemType Directory -Force $MpiOutDir | Out-Null
				[IO.File]::WriteAllBytes((Join-Path $MpiOutDir "$base.inf"), $latin1.GetBytes(($mpi -join "`r`n") + "`r`n"))
			}
		}
		$pages = if ($bases -le 1) { "VRV" } else { "VRVffa$bases" }

		# Computers #2..#14 beyond the map's bases are cleared,
		# so a choice made on a bigger map does not carry over. On an FFA map
		# every computer plays, each in its own alliance group.
		$cpuLines = @()
		foreach ($c in 2..14) {
			$race = if ($c -le $bases) { $cycle[($c - 2) % $cycle.Count] } else { 0 }
			# Radio buttons need integers; keep in step with New-InstantPages.ps1.
			$raceVar = if ($c -ge 11) { "int$(@(4, 6, 27, 31)[$c - 11])" } else { "int$(5 + $c)" }
			$cpuLines += "options_instant_$raceVar = $race  // computer #$c race"
		}
		$cpuLines += "options_instant_int16 = 1  // your alliance group"
		foreach ($c in 1..14) {
			$group = if ($bases -le 1) { 2 } else { $c + 1 }
			$groupIndex = if ($c -ge 11) { $c - 11 } else { 16 + $c }
			$cpuLines += "options_instant_int$groupIndex = $group  // computer #$c alliance group"
		}

		$dir = Join-Path $OutDir $base
		if($CatalogueOutDir -and (Test-Path -LiteralPath $dir) -and ((Get-Item -LiteralPath $dir -Force).Attributes -band [IO.FileAttributes]::ReparsePoint)) {throw 'Native metadata directory is a link.'}
		$newBzn = Join-Path $dir "${base}_vrv.bzn"

		# The copy runs Instant.dll, VRV's skirmish engine.
		$isText = $text.Substring(0, [Math]::Min(400, $text.Length)) -match 'binarySave \[1\] =\s*false'
		if ($isText) {
			$patched = [regex]::Replace($text, '(?im)^(\s*dllName\s*=\s*)strategy02\.dll', '${1}Instant.dll')
			$patched = [regex]::Replace($patched, '(?im)^(\s*msn_filename\s*=\s*)\S+', "`${1}${base}_vrv.bzn")
		} else {
			# Binary maps store a string as 02 01 00 <len> 02 <len> 00 <bytes>.
			$from = [string][char]2 + [char]1 + [char]0 + [char]14 + [char]2 + [char]14 + [char]0 + 'strategy02.dll'
			$to = [string][char]2 + [char]1 + [char]0 + [char]11 + [char]2 + [char]11 + [char]0 + 'Instant.dll'
			$at = $text.IndexOf($from, [System.StringComparison]::OrdinalIgnoreCase)
			$patched = if ($at -ge 0) { $text.Substring(0, $at) + $to + $text.Substring($at + $from.Length) } else { $text }
		}
		if ($patched -notmatch '(?i)Instant\.dll') {
			continue # unknown layout; leave this map out rather than ship a broken copy
		}
		New-Item -ItemType Directory -Force $dir | Out-Null
		if (-not $ReuseSourceMap) {
			[System.IO.File]::WriteAllBytes($newBzn, $latin1.GetBytes($patched))
		}

		$infOut = @(
			"[DESCRIPTION]",
			"missionName = `"[VRV] $name`"",
			"mapTga = `"$tga`"",
			"mapDesc = `"$des`"",
			"Aware_v13 = true",
			"RaceHuman = 105 // 105 = ascii 'i' for ISDF, 102 = 'f' for Scion",
			"RaceCPU = 102",
			"// VRV's Instant Action option pages ($bases computer base(s) on this map).",
			"ExtraOptions = `"$pages`"",
			"options_instant_bool1 = 1  // VRV option pages in use",
			"options_instant_bool2 = $([int]$isFfa)  // FFA: player starts can host computers",
			"options_instant_float0 = $bases.0  // maximum computers on this map",
			# Hover aces, page 2: keep equal to $HoverOptions in New-InstantPages.ps1.
			"options_instant_bool4 = 1  // hover aces of the hostile computers: 0 off, 1 on (ivar105 = 1 is off)",
			"options_instant_bool5 = 30  // hover aces: percent of the computers' hover craft (ivar106)",
			"options_instant_bool6 = 12  // hover aces: height in metres (ivar107)",
			"options_instant_bool7 = 2  // hover aces: bob in metres (ivar108)",
			"options_instant_bool8 = 11  // hover aces: seconds in the air (ivar109)",
			"options_instant_bool9 = 4  // hover aces: seconds down between hovers (ivar110)",
			"options_instant_bool10 = 220  // hover aces: enemy range in metres (ivar111)",
			"options_instant_bool11 = 6  // hover aces: lift in metres per second (ivar112)",
			"options_instant_bool12 = 1  // ally hover aces (your side, allied computers): 0 off, 1 on (ivar113 = 1 is off)",
			"options_instant_bool13 = 30  // ally hover aces: percent of hover craft (ivar114)",
			"options_instant_bool14 = 12  // ally hover aces: height in metres",
			"options_instant_bool15 = 2  // ally hover aces: bob in metres",
			"options_instant_bool16 = 11  // ally hover aces: seconds in the air",
			"options_instant_bool17 = 4  // ally hover aces: seconds down between hovers",
			"options_instant_bool18 = 220  // ally hover aces: enemy range in metres",
			"options_instant_bool19 = 6  // ally hover aces: lift in metres per second"
		) + $cpuLines
		$instantDefaults = @{}
		foreach ($setting in $preset.Instant.Keys) {
			$value = $preset.Instant[$setting]
			$instantDefaults[$setting] = if ($setting -like '*_string*') { '"' + $value + '"' } else { $value }
		}
		$infOut = Set-InfSection $infOut 'DESCRIPTION' $instantDefaults
		if($CatalogueOutDir) {
			$infOut=Set-InfSection $infOut 'NetVars' $net
			$infOut=@($catalogueHeader)+$infOut
			if($base -eq '.' -or $base -eq '..' -or $base.EndsWith('.') -or $base.EndsWith(' ')) {throw 'Invalid catalogue basename.'}
			$markerDir=Join-Path $CatalogueOutDir $base
			if((Test-Path -LiteralPath $markerDir) -and ((Get-Item -LiteralPath $markerDir -Force).Attributes -band [IO.FileAttributes]::ReparsePoint)) {throw 'Catalogue marker directory is a link.'}
			New-Item -ItemType Directory -Force $markerDir | Out-Null
			$markerFile=Join-Path $markerDir "$base.bzn"
			if(Test-Path -LiteralPath $markerFile) {
				$entry=Get-Item -LiteralPath $markerFile -Force
				if($entry.Attributes -band [IO.FileAttributes]::ReparsePoint -or [IO.File]::ReadAllText($markerFile) -cne $catalogueMarker) {throw 'Refusing to overwrite a foreign catalogue file.'}
			} else {[IO.File]::WriteAllText($markerFile,$catalogueMarker,[Text.Encoding]::ASCII)}
		}
		$infName = if ($ReuseSourceMap) { "$base.inf" } else { "${base}_vrv.inf" }
		$listed = [IO.Path]::ChangeExtension($infName, '.bzn').ToLowerInvariant()
		$mapId = Get-MapId $listed
		if ($mapIds.ContainsKey($mapId) -and $mapIds[$mapId] -ne $listed) { throw "Map number $mapId of $listed is $($mapIds[$mapId])'s too: change Get-MapId and PlayRoll.h MapId together." }
		$mapIds[$mapId] = $listed
		$infOut = Set-InfSection $infOut 'DESCRIPTION' @{ options_instant_float30 = "$mapId.0  // this map's number for VRV's pool editor (PlayRoll.h MapId)" }
		if($CatalogueOutDir -and (Test-Path -LiteralPath (Join-Path $dir $infName))) {
			$entry=Get-Item -LiteralPath (Join-Path $dir $infName) -Force
			if($entry.Attributes -band [IO.FileAttributes]::ReparsePoint -or -not [IO.File]::ReadAllText($entry.FullName).StartsWith($catalogueHeader)) {throw 'Refusing to overwrite foreign native metadata.'}
		}
		$infOut | Out-File -Encoding ascii -LiteralPath (Join-Path $dir $infName)
		$written++
	}
}

return $written
