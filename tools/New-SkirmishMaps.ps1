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
                        rules); the MPI settings start at the map's own
                        [NetVars] values (ivar17/18/21/22/24/26).

The maps stay on the user's machine; nothing here is redistributed.

.OUTPUTS
The number of maps written.
#>
[CmdletBinding()]
Param(
	[Parameter(Mandatory)] [string[]]$Source,
	[Parameter(Mandatory)] [string]$OutDir
)

$ErrorActionPreference = "Stop"
$latin1 = [System.Text.Encoding]::GetEncoding(28591)

# An MPI netvar of the map, clamped to Min..Max, or Default when the map has none.
function Get-NetVar([string[]]$Lines, [string]$Key, [int]$Default, [int]$Min, [int]$Max) {
	$text = Get-InfValue $Lines $Key
	$value = 0
	if (-not $text -or -not [int]::TryParse($text, [ref]$value)) { return $Default }
	return [Math]::Max($Min, [Math]::Min($Max, $value))
}

function Get-InfValue([string[]]$Lines, [string]$Key) {
	foreach ($line in $Lines) {
		if ($line -match "^\s*$([regex]::Escape($Key))\s*=\s*`"?([^`"/]*?)`"?\s*(//.*)?$") {
			return $Matches[1].Trim()
		}
	}
	return $null
}

New-Item -ItemType Directory -Force $OutDir | Out-Null
$written = 0
$seen = @{}

foreach ($root in $Source) {
	if (-not (Test-Path $root)) { continue }
	foreach ($bzn in Get-ChildItem -Path $root -Recurse -Filter *.bzn -File) {
		$base = [System.IO.Path]::GetFileNameWithoutExtension($bzn.Name)
		if ($base -like "*_vrv") { continue }
		$inf = Join-Path $bzn.DirectoryName "$base.inf"
		if (-not (Test-Path $inf)) { continue }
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
		$humanRecy = Get-InfValue $infLines "svar5"
		if (-not $humanRecy) { $humanRecy = "ivrecy_vsr" }
		$startList = Get-InfValue $infLines "svar6"
		if (-not $startList) { $startList = "stratstartingvsr.odf" }

		# MPI settings, defaults as in VSR's vsr-netvars.txt. ivar23 is the
		# FFA alliance on strat maps, so the human scrap cheat starts at 0;
		# ivar26 only means "first AIP switch" on maps made for MPI (ivar12 = 1).
		$aiScrap = Get-NetVar $infLines "ivar24" 2 0 3
		$isMpi = (Get-NetVar $infLines "ivar12" 0 0 1) -eq 1
		$firstSwitch = if ($isMpi) { Get-NetVar $infLines "ivar26" 0 -1 900 } else { 0 }
		$sniper = Get-NetVar $infLines "ivar16" 1 0 2
		$mode = switch -regex ($humanRecy) { '12svsr' { 1 } '12xvsr' { 2 } '_vsr' { 0 } default { 3 } }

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
		$bases = [Math]::Max(1, [Math]::Min(14, $bases))
		$pages = if ($bases -le 1) { "VRV" } else { "VRVffa$bases" }

		# Computers #2..#14 beyond the map's bases are cleared,
		# so a choice made on a bigger map does not carry over. On an FFA map
		# every computer plays, each in its own alliance group.
		$cpuLines = @()
		$cycle = @(105, 101, 99, 102) # ISDF, Hadean, Cerberi, Scion
		foreach ($c in 2..14) {
			$race = if ($c -le $bases) { $cycle[($c - 2) % $cycle.Count] } else { 0 }
			$raceVar = if ($c -ge 11) { "float$($c - 11)" } else { "int$(5 + $c)" }
			$cpuLines += "options_instant_$raceVar = $race  // computer #$c race"
		}
		$cpuLines += "options_instant_int16 = 1  // your alliance group"
		foreach ($c in 1..14) {
			$group = if ($bases -le 1) { 2 } else { $c + 1 }
			$groupIndex = if ($c -ge 11) { $c - 11 } else { 16 + $c }
			$cpuLines += "options_instant_int$groupIndex = $group  // computer #$c alliance group"
		}

		$dir = Join-Path $OutDir $base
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
		[System.IO.File]::WriteAllBytes($newBzn, $latin1.GetBytes($patched))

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
			"options_instant_string0 = `"VSR_`"  // AIP base name",
			"options_instant_string1 = `"$humanRecy`"  // human starting recycler",
			"options_instant_string2 = `"ivrecycpu`"  // CPU starting recycler",
			"options_instant_bool1 = 1  // VRV option pages in use",
			"options_instant_bool2 = $([int]$isFfa)  // FFA: player starts can host computers",
			"options_instant_int31 = $bases  // maximum computers on this map",
			"options_instant_int4 = $aiScrap  // AI scrap cheat (ivar24)",
			"options_instant_int5 = 0  // human scrap cheat (ivar23)",
			"options_instant_int6 = $firstSwitch  // seconds before the AI leaves AIP 0; 0 = 180, -1 = never (ivar26)",
			"options_instant_int27 = 3  // starting force: 0 none, 3 small, 51 large, -1 huge (ivar7)",
			"options_instant_int28 = $sniper  // sniper: 0 start only, 1 start and respawn, 2 off (ivar16)",
			"options_instant_int29 = $mode  // VSR mode: 0 Standard, 1 Plus, 2 Experimental, 3 Stock (ivar127)",
			"options_instant_string3 = `"$startList`"  // starting list (svar6)"
		) + $cpuLines
		$infOut | Out-File -Encoding ascii (Join-Path $dir "${base}_vrv.inf")
		$written++
	}
}

return $written
