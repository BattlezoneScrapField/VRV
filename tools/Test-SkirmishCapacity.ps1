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
	foreach ($m in [regex]::Matches($inf, '(?m)^(options_instant_(int|float|bool)(\d+))\s*=\s*(-?\d+)')) {
		Assert (-not $settings.ContainsKey($m.Groups[1].Value)) "$($case.Name): duplicate option key."
		Assert ([int]$m.Groups[3].Value -le 31) "$($case.Name): option index exceeds the engine namespace."
		$settings[$m.Groups[1].Value] = [int]$m.Groups[4].Value
	}
	Assert ($settings.options_instant_int31 -eq $case.Count) "$($case.Name): wrong capacity."
	Assert ($settings.options_instant_bool2 -eq [int]$case.Ffa) "$($case.Name): wrong base-layout flag."
	$page = if ($case.Count -eq 1) { 'VRV' } else { "VRVffa$($case.Count)" }
	Assert ($inf.Contains("ExtraOptions = `"$page`"")) "$($case.Name): wrong teams page."
	foreach ($cpu in 2..14) {
		$key = if ($cpu -ge 11) { "options_instant_float$($cpu - 11)" } else { "options_instant_int$(5 + $cpu)" }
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
Assert (@(Get-ChildItem -LiteralPath $pages -Filter '*.cfg').Count -eq 15) 'Expected main, one-base and 2..14-base pages.'
foreach ($count in 2..14) {
	$cfg = [IO.File]::ReadAllText((Join-Path $pages "bzshell_instant_xo_VRVffa$count.cfg"))
	Assert ([regex]::Matches($cfg, 'CreateControl\("Row\d+Label"').Count -eq $count + 1) "Page ${count}: wrong number of sides."
	Assert (-not $cfg.Contains("Row$($count + 1)Label")) "Page ${count}: extra side is visible."
	foreach ($row in 0..$count) {
		$group = if ($row -ge 11) { "options.instant.int$($row - 11)" } else { "options.instant.int$(16 + $row)" }
		Assert ($cfg.Contains("SetIntegerRange(`"$group`", 1, $($count + 1));")) "Page ${count}: wrong group range for side $row."
		if ($row -ge 11) {
			Assert ($cfg.Contains("UseVar(`"options.instant.float$($row - 11)`");")) "Page ${count}: missing extended race binding."
			Assert ($cfg.Contains('Value(105.0);')) "Page ${count}: float race needs a float button value."
		}
	}
	$last = [regex]::Match($cfg, "(?s)CreateControl\(`"Row${count}Label`".*?Position\(0, (\d+)\)")
	Assert ($last.Success -and ([int]$last.Groups[1].Value + 18 -lt 350)) "Page ${count}: last row overlaps the back button."
	Assert (-not [regex]::IsMatch($cfg, 'options\.instant\.(?:int|float)(?:3[2-9]|[4-9]\d)\b')) "Page ${count}: out-of-range option binding."
}
foreach ($hash in $before) {
	Assert ((Get-Digest $hash.Path) -eq $hash.Hash) 'Source map files must remain unchanged.'
}

Write-Host "PASS: $script:checks checks; $($cases.Count) map fixtures; FFA pages 2..14."
