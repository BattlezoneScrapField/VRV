<#
.SYNOPSIS
Checks map-specific FFA capacity, option bindings and generated page geometry.
#>
[CmdletBinding()]
Param()

$ErrorActionPreference = 'Stop'
$work = Join-Path ([IO.Path]::GetTempPath()) "VRV-capacity-$([guid]::NewGuid().ToString('N'))"
$source = Join-Path $work 'source'
$maps = Join-Path $work 'maps'
$pages = Join-Path $work 'pages'
New-Item -ItemType Directory -Force $source | Out-Null
$script:checks = 0

function Assert([bool]$Condition, [string]$Message) {
	$script:checks++
	if (-not $Condition) { throw $Message }
}

function Get-Digest([string]$Path) {
	$sha = [Security.Cryptography.SHA256]::Create()
	try {
		return [BitConverter]::ToString($sha.ComputeHash([IO.File]::ReadAllBytes($Path))).Replace('-', '')
	} finally { $sha.Dispose() }
}

# Race variables of computers #11..#14 (integer slots; radio buttons need them).
$extraRaceInts = @(4, 6, 27, 31)

function Write-Fixture([string]$Name, [string[]]$Paths, [bool]$Ffa, [bool]$Binary = $false) {
	$teamplay = if ($Ffa) { 0 } else { 1 }
	[IO.File]::WriteAllText((Join-Path $source "$Name.inf"), @"
[DESCRIPTION]
missionName = "$Name"
[NetVars]
ivar3 = $teamplay
"@, [Text.Encoding]::ASCII)
	if ($Binary) {
		$bytes = [byte[]]@(2, 1, 0, 14, 2, 14, 0) +
			[Text.Encoding]::ASCII.GetBytes('strategy02.dll') + [byte]0 +
			[Text.Encoding]::ASCII.GetBytes(($Paths -join [char]0))
		[IO.File]::WriteAllBytes((Join-Path $source "$Name.bzn"), $bytes)
	} else {
		$text = "binarySave [1] = false`ndllName = strategy02.dll`nmsn_filename = $Name.bzn`n" +
			(($Paths | ForEach-Object { "pathName = $_" }) -join "`n")
		[IO.File]::WriteAllText((Join-Path $source "$Name.bzn"), $text, [Text.Encoding]::ASCII)
	}
}

$icePaths = @('Player_1') + @(2..10 | ForEach-Object { "Player_$_" }) +
	@(11..15 | ForEach-Object { "Enemy_$_" })
$cases = @(
	@{ Name = 'strategy'; Paths = @('Player_1', 'Player_2', 'Player_3', 'Enemy_11'); Ffa = $false; Count = 1 },
	@{ Name = 'ffa2'; Paths = @('Player_1', 'Player_2', 'Enemy_11'); Ffa = $true; Count = 2 },
	@{ Name = 'ffa5'; Paths = @('Player_1') + @(11..15 | ForEach-Object { "Enemy_$_" }); Ffa = $true; Count = 5 },
	@{ Name = 'ffa10'; Paths = @(1..10 | ForEach-Object { "Player_$_" }) + @('Enemy_11'); Ffa = $true; Count = 10 },
	@{ Name = 'ice14'; Paths = $icePaths; Ffa = $true; Count = 14 },
	@{ Name = 'ice14binary'; Paths = $icePaths; Ffa = $true; Count = 14; Binary = $true },
	@{ Name = 'duplicates'; Paths = @('Player_1', 'Player_2', 'Enemy_2', 'player_2', 'Enemy_0', 'Enemy_1', 'Enemy_16', 'Player_99', 'Enemy_3suffix'); Ffa = $true; Count = 1 },
	@{ Name = 'empty'; Paths = @(); Ffa = $true; Count = 1 }
)
foreach ($case in $cases) { Write-Fixture $case.Name $case.Paths $case.Ffa ([bool]$case.Binary) }
$before = @(Get-ChildItem -LiteralPath $source -File | ForEach-Object {
	[pscustomobject]@{ Path = $_.FullName; Hash = (Get-Digest $_.FullName) }
})
$written = & (Join-Path $PSScriptRoot 'New-SkirmishMaps.ps1') -Source $source -OutDir $maps
Assert ($written -eq $cases.Count) 'Every supported text/binary fixture must produce a wrapper.'

foreach ($case in $cases) {
	$stem = Join-Path (Join-Path $maps $case.Name) "$($case.Name)_vrv"
	$inf = [IO.File]::ReadAllText("$stem.inf")
	$settings = @{}
	foreach ($m in [regex]::Matches($inf, '(?m)^(options_instant_(int|float|bool)(\d+))\s*=\s*(-?\d+(?:\.\d+)?)\s')) {
		Assert (-not $settings.ContainsKey($m.Groups[1].Value)) "$($case.Name): duplicate option key."
		Assert ([int]$m.Groups[3].Value -le 31) "$($case.Name): option index exceeds the engine namespace."
		$isFloatValue = $m.Groups[4].Value.Contains('.')
		Assert ($isFloatValue -eq ($m.Groups[2].Value -eq 'float')) "$($case.Name): $($m.Groups[1].Value) value type does not match the variable."
		$settings[$m.Groups[1].Value] = [double]$m.Groups[4].Value
	}
	Assert ($settings.options_instant_float0 -eq $case.Count) "$($case.Name): wrong capacity."
	Assert ($settings.options_instant_bool2 -eq [int]$case.Ffa) "$($case.Name): wrong base-layout flag."
	$page = if ($case.Count -eq 1) { 'VRV' } else { "VRVffa$($case.Count)" }
	Assert ($inf.Contains("ExtraOptions = `"$page`"")) "$($case.Name): wrong teams page."
	foreach ($cpu in 2..14) {
		$key = if ($cpu -ge 11) { "options_instant_int$($extraRaceInts[$cpu - 11])" } else { "options_instant_int$(5 + $cpu)" }
		Assert ($settings.ContainsKey($key)) "$($case.Name): missing race/reset for computer $cpu."
		Assert (($settings[$key] -ne 0) -eq ($cpu -le $case.Count)) "$($case.Name): hidden or missing computer $cpu."
	}
	foreach ($cpu in 1..14) {
		$key = if ($cpu -ge 11) { "options_instant_int$($cpu - 11)" } else { "options_instant_int$(16 + $cpu)" }
		$group = if ($case.Count -eq 1) { 2 } else { $cpu + 1 }
		Assert ($settings[$key] -eq $group) "$($case.Name): wrong alliance for computer $cpu."
	}
	$bzn = [Text.Encoding]::GetEncoding(28591).GetString([IO.File]::ReadAllBytes("$stem.bzn"))
	Assert ($bzn -match 'Instant\.dll' -and $bzn -notmatch 'strategy02\.dll') "$($case.Name): mission DLL was not patched."
}

& (Join-Path $PSScriptRoot 'New-InstantPages.ps1') -OutDir $pages
$allPages = @(Get-ChildItem -LiteralPath $pages -Filter '*.cfg')
Assert ($allPages.Count -eq 15) 'Expected the main screen, one-base and 2..14-base pages.'
foreach ($file in $allPages) {
	$cfg = [IO.File]::ReadAllText($file.FullName)
	# The shell aborts on Value(0.0): "'integer' argument expected (pos 1) but found type 'floating point'".
	Assert (-not [regex]::IsMatch($cfg, 'Value\(\s*-?\d*\.\d*\s*\)')) "$($file.Name): button Value() must be an integer."
	Assert (-not $cfg.Contains('UseVar("options.instant.float')) "$($file.Name): controls must not bind float variables."
}
foreach ($count in 2..14) {
	$cfg = [IO.File]::ReadAllText((Join-Path $pages "bzshell_instant_xo_VRVffa$count.cfg"))
	Assert ([regex]::Matches($cfg, 'CreateControl\("Row\d+Label"').Count -eq $count + 1) "Page ${count}: wrong number of sides."
	Assert (-not $cfg.Contains("Row$($count + 1)Label")) "Page ${count}: extra side is visible."
	foreach ($row in 0..$count) {
		$group = if ($row -ge 11) { "options.instant.int$($row - 11)" } else { "options.instant.int$(16 + $row)" }
		Assert ($cfg.Contains("SetIntegerRange(`"$group`", 1, $($count + 1));")) "Page ${count}: wrong group range for side $row."
		if ($row -ge 2) {
			$race = if ($row -ge 11) { "options.instant.int$($extraRaceInts[$row - 11])" } else { "options.instant.int$(5 + $row)" }
			$binding = [regex]::Match($cfg, "(?s)CreateControl\(`"Row${row}RaceISDF`".*?UseVar\(`"([^`"]+)`"\);\s*Value\((\d+)\);")
			Assert ($binding.Success -and $binding.Groups[1].Value -eq $race -and $binding.Groups[2].Value -eq '105') "Page ${count}: wrong race binding for side $row."
			Assert ($race -ne $group) "Page ${count}: race and group of side $row share a variable."
		}
	}
	$last = [regex]::Match($cfg, "(?s)CreateControl\(`"Row${count}Label`".*?Position\(0, (\d+)\)")
	Assert ($last.Success -and ([int]$last.Groups[1].Value + 18 -lt 350)) "Page ${count}: last row overlaps the back button."
	Assert (-not [regex]::IsMatch($cfg, 'options\.instant\.(?:int|float)(?:3[2-9]|[4-9]\d)\b')) "Page ${count}: out-of-range option binding."
}
# Main screen: AI Commander Off/On on options.instant.bool3, and the last row
# (Aware12Items) still inside the 372-unit window.
$main = [IO.File]::ReadAllText((Join-Path $pages 'bzshell_instant.cfg'))
foreach ($b in @(@{ Name = 'AiCommanderOff'; Value = 0 }, @{ Name = 'AiCommanderOn'; Value = 1 })) {
	$m = [regex]::Match($main, "(?s)CreateControl\(`"$($b.Name)`".*?UseVar\(`"([^`"]+)`"\);\s*Value\((\d+)\);")
	Assert ($m.Success -and $m.Groups[1].Value -eq 'options.instant.bool3' -and [int]$m.Groups[2].Value -eq $b.Value) "Main screen: $($b.Name) must set options.instant.bool3 to $($b.Value)."
}
$aware = [regex]::Match($main, '(?s)CreateControl\("Aware12Items".*?Position\(\d+, (\d+)\)')
Assert ($aware.Success -and ([int]$aware.Groups[1].Value + 12 -le 372)) 'Main screen: the last row overflows the window.'

# Every side's race and group, and every main-screen setting, has its own variable.
$mainVars = @([regex]::Matches([IO.File]::ReadAllText((Join-Path $pages 'bzshell_instant.cfg')), 'UseVar\("(options\.instant\.[^"]+)"\)') |
	ForEach-Object { $_.Groups[1].Value } | Sort-Object -Unique)
$sideVars = @(2..14 | ForEach-Object { if ($_ -ge 11) { "options.instant.int$($extraRaceInts[$_ - 11])" } else { "options.instant.int$(5 + $_)" } }) +
	@(0..14 | ForEach-Object { if ($_ -ge 11) { "options.instant.int$($_ - 11)" } else { "options.instant.int$(16 + $_)" } })
Assert (@($sideVars | Sort-Object -Unique).Count -eq $sideVars.Count) 'Two side settings share a variable.'
foreach ($v in $sideVars) { Assert ($mainVars -notcontains $v) "$v is also a main-screen setting." }

foreach ($hash in $before) {
	Assert ((Get-Digest $hash.Path) -eq $hash.Hash) 'Source map files must remain unchanged.'
}

Write-Host "PASS: $script:checks checks; $($cases.Count) map fixtures; FFA pages 2..14."
