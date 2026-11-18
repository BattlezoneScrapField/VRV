<#
.SYNOPSIS
Checks map-specific FFA capacity, option bindings and generated page geometry.
#>
[CmdletBinding()]
Param()

$ErrorActionPreference = 'Stop'
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd('\')
$work = Join-Path $tempRoot "VRV-capacity-$([guid]::NewGuid().ToString('N'))"
$source = Join-Path $work 'source'
$maps = Join-Path $work 'maps'
$pages = Join-Path $work 'pages'
New-Item -ItemType Directory -Force $source | Out-Null

# A failed run must not leave VRV-capacity-* behind in TEMP (T-940);
# same guard shape as Test-EngineGroupCapacity.ps1.
try {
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

	# Hover aces: options.instant.bool<4 + n> (hostile computers) and
	# bool<12 + n> (allies) with the ranges and defaults of kOPTION in
	# HoverAces.cpp; the pages and the map .inf must agree with it.
	$aces = [IO.File]::ReadAllText((Join-Path (Split-Path $PSScriptRoot -Parent) 'src\shared\HoverAces.cpp'))
	$table = [regex]::Match($aces, '(?s)kOPTION\[NUM_OPTIONS\] = \{(.*?)\};')
	$hoverOptions = @([regex]::Matches($table.Groups[1].Value, '\{\s*(-?\d+),\s*(-?\d+),\s*(-?\d+)\s*\}') | ForEach-Object {
		@{ Min = [int]$_.Groups[1].Value; Max = [int]$_.Groups[2].Value; Default = [int]$_.Groups[3].Value } })
	$firstHoverBool = [int][regex]::Match($aces, 'kFIRST_INSTANT_BOOL = (\d+);').Groups[1].Value
	$hoverVars = @(0..(2 * $hoverOptions.Count - 1) | ForEach-Object { "options.instant.bool$($firstHoverBool + $_)" })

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
	# T-532: ground4-style FFA map with 4 real corners (Player_1..4) plus 3 MPI
	# Enemy_11..13 aliases 65..74 m inside those same bases must count 3, not 6.
	$ground4Coords = @(
		@{ Label = 'Player_1'; X = '6.95000000e+02'; Z = '-7.22000000e+02' },
		@{ Label = 'Player_2'; X = '7.18000000e+02'; Z = '7.09000000e+02' },
		@{ Label = 'Player_3'; X = '-7.23000000e+02'; Z = '6.81000000e+02' },
		@{ Label = 'Player_4'; X = '-7.69000000e+02'; Z = '-7.20000000e+02' },
		@{ Label = 'Enemy_11'; X = '-7.15000000e+02'; Z = '-7.70000000e+02' },
		@{ Label = 'Enemy_12'; X = '6.98000000e+02'; Z = '6.41000000e+02' },
		@{ Label = 'Enemy_13'; X = '-6.80000000e+02'; Z = '7.30000000e+02' }
	)
	[IO.File]::WriteAllText((Join-Path $source 'ground4alias.inf'), "[DESCRIPTION]`r`nmissionName = `"FFA: Ground Four`"`r`n[NetVars]`r`nivar3 = 0`r`n", [Text.Encoding]::ASCII)
	$g4Blocks = ($ground4Coords | ForEach-Object {
		"pathType = 00000000`r`nname = AiPath`r`nsize [1] =`r`n8`r`nlabel = $($_.Label)`r`npointCount [1] =`r`n1`r`npoints [1] =`r`n  x [1] =`r`n$($_.X)`r`n  z [1] =`r`n$($_.Z)"
	}) -join "`r`n"
	[IO.File]::WriteAllText((Join-Path $source 'ground4alias.bzn'), "binarySave [1] = false`r`ndllName = strategy02.dll`r`nmsn_filename = ground4alias.bzn`r`n$g4Blocks`r`n", [Text.Encoding]::ASCII)
	$cases += @{ Name = 'ground4alias'; Paths = @(); Ffa = $true; Count = 3 }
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
		for ($i = 0; $i -lt $hoverVars.Count; $i++) {
			$key = $hoverVars[$i].Replace('.', '_')
			Assert ($settings[$key] -eq $hoverOptions[$i % 8].Default) "$($case.Name): $key is not the HoverAces.cpp default."
		}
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

	$catalogue = Join-Path $work 'catalogue'
	$catalogueCount = & (Join-Path $PSScriptRoot 'New-SkirmishMaps.ps1') -Source $source -OutDir $catalogue -ReuseSourceMap
	Assert ($catalogueCount -eq $cases.Count) 'Direct-source catalogue must retain every supported map.'
	Assert (@(Get-ChildItem -LiteralPath $catalogue -Recurse -Filter '*.bzn' -File).Count -eq 0) 'Direct-source catalogue must not contain copied map geometry.'
	foreach ($case in $cases) {
		$directInf = Join-Path (Join-Path $catalogue $case.Name) "$($case.Name).inf"
		$legacyInf = Join-Path (Join-Path $maps $case.Name) "$($case.Name)_vrv.inf"
		Assert (Test-Path -LiteralPath $directInf -PathType Leaf) "$($case.Name): catalogue must retain the subscribed BZN basename."
		# Apart from the pool editor's map number, which is the listed file's own
		# (PlayRoll.h MapId: <name>.bzn and <name>_vrv.bzn are two maps).
		$number = '(?m)^options_instant_float30 = [1-9][0-9]*\.0  // .*\r?\n'
		$direct = [IO.File]::ReadAllText($directInf); $legacy = [IO.File]::ReadAllText($legacyInf)
		Assert ([regex]::Matches($direct, $number).Count -eq 1 -and [regex]::Matches($legacy, $number).Count -eq 1) "$($case.Name): each listed map needs one pool number."
		Assert (($direct -replace $number, '') -eq ($legacy -replace $number, '')) "$($case.Name): catalogue must retain the same IA options and capacity."
	}

	& (Join-Path $PSScriptRoot 'New-InstantPages.ps1') -OutDir $pages
	$allPages = @(Get-ChildItem -LiteralPath $pages -Filter 'bzshell_instant*.cfg')
	Assert ($allPages.Count -eq 15) 'Expected the main screen, one-base and 2..14-base pages.'
	# Beside them, VRV's settings for the main menu's Options.
	Assert ((@(Get-ChildItem -LiteralPath $pages -Filter '*.cfg').Count -eq 16) -and (Test-Path -LiteralPath (Join-Path $pages 'vrv_shell_options.cfg'))) 'Expected vrv_shell_options.cfg beside the Instant Action pages.'
	foreach ($file in $allPages) {
		$cfg = [IO.File]::ReadAllText($file.FullName)
		# The shell aborts on Value(0.0): "'integer' argument expected (pos 1) but found type 'floating point'".
		Assert (-not [regex]::IsMatch($cfg, 'Value\(\s*-?\d*\.\d*\s*\)')) "$($file.Name): button Value() must be an integer."
		Assert (-not $cfg.Contains('UseVar("options.instant.float')) "$($file.Name): controls must not bind float variables."
	}
	Assert ($hoverOptions.Count -eq 8 -and $firstHoverBool -eq 4) 'HoverAces.cpp: option table not found.'
	$hoverTop = 0
	foreach ($count in 1..14) {
		$name = if ($count -eq 1) { 'bzshell_instant_xo_VRV.cfg' } else { "bzshell_instant_xo_VRVffa$count.cfg" }
		$cfg = [IO.File]::ReadAllText((Join-Path $pages $name))
		for ($i = 0; $i -lt $hoverVars.Count; $i++) {
			$o = $hoverOptions[$i % 8]
			Assert ($cfg.Contains("SetIntegerRange(`"$($hoverVars[$i])`", $($o.Min), $($o.Max));")) "${name}: wrong range for $($hoverVars[$i])."
		}
		foreach ($b in @(@{ Name = 'HoverOff'; Var = 0; Value = 0 }, @{ Name = 'HoverOn'; Var = 0; Value = 1 },
				@{ Name = 'AllyOff'; Var = 8; Value = 0 }, @{ Name = 'AllyOn'; Var = 8; Value = 1 })) {
			$m = [regex]::Match($cfg, "(?s)CreateControl\(`"$($b.Name)`".*?UseVar\(`"([^`"]+)`"\);\s*Value\((\d+)\);")
			Assert ($m.Success -and $m.Groups[1].Value -eq $hoverVars[$b.Var] -and [int]$m.Groups[2].Value -eq $b.Value) "${name}: $($b.Name) must set $($hoverVars[$b.Var]) to $($b.Value)."
		}
		$sliders = @([regex]::Matches($cfg, '(?s)CreateControl\("(?:Hover|Ally)\w+Slider", "SLIDER"\).*?UseVar\("([^"]+)"\)') | ForEach-Object { $_.Groups[1].Value })
		Assert (($sliders -join ',') -eq ((@($hoverVars[1..7]) + @($hoverVars[9..15])) -join ',')) "${name}: hover sliders must bind the enemy then the ally settings in order."
		$rows = @([regex]::Matches($cfg, '(?s)CreateControl\("(?:Hover|Ally)\w+", "(?:STATIC|SLIDER)"\)\s*\{\s*(?:ColorGroup\("\w+"\);\s*)?Geometry\("LEFT", "TOP"\);\s*Position\(\d+, (\d+)\)') |
			ForEach-Object { [int]$_.Groups[1].Value } | Sort-Object -Unique)
		Assert ($rows.Count -eq 4 -and ($rows[3] + 18 -lt 360)) "${name}: hover rows overlap the back button."
		for ($r = 1; $r -lt $rows.Count; $r++) { Assert ($rows[$r] - $rows[$r - 1] -ge 18) "${name}: hover rows overlap each other." }
		$presetChances = @()
		foreach ($preset in @('Light', 'Medium', 'Flying', 'Vets')) {
			$button = [regex]::Match($cfg, "(?s)CreateControl\(`"Preset$preset`", `"BUTTON`"\).*?Position\((\d+), 0\);\s*Size\((\d+),")
			Assert ($button.Success -and ([int]$button.Groups[1].Value + [int]$button.Groups[2].Value -le 770) -and ([int]$button.Groups[1].Value -gt 210)) "${name}: preset $preset is not in the bottom row beside the back button."
			$block = [regex]::Match($cfg, "(?s)OnEvent\(`"SetPreset$preset`"\)\s*\{(.*?)\}")
			Assert $block.Success "${name}: preset $preset has no event."
			$set = @{}
			foreach ($c in [regex]::Matches($block.Groups[1].Value, 'Cmd\("(options\.instant\.bool\d+) (\d+)"\);')) { $set[$c.Groups[1].Value] = [int]$c.Groups[2].Value }
			Assert ($set.Count -eq $hoverVars.Count) "${name}: preset $preset must set every hover variable."
			for ($i = 0; $i -lt $hoverVars.Count; $i++) {
				$o = $hoverOptions[$i % 8]
				$v = $set[$hoverVars[$i]]
				Assert ($null -ne $v -and $v -ge $o.Min -and $v -le $o.Max) "${name}: preset $preset puts $($hoverVars[$i]) out of range."
				if ($preset -eq 'Flying') { Assert ($v -eq $o.Default) "${name}: Flying must equal the HoverAces.cpp defaults ($($hoverVars[$i]))." }
			}
			Assert ($set[$hoverVars[1]] -eq $set[$hoverVars[9]]) "${name}: preset $preset must set both sides alike."
			$presetChances += $set[$hoverVars[1]]
		}
		Assert (($presetChances -join ',') -eq '5,12,30,60') "${name}: preset chances must be 5, 12, 30, 60 %."
		$hoverTop = $rows[0]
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
		Assert ($last.Success -and ([int]$last.Groups[1].Value + 18 -lt $hoverTop)) "Page ${count}: last row overlaps the hover aces."
		Assert (-not [regex]::IsMatch($cfg, 'options\.instant\.(?:int|float)(?:3[2-9]|[4-9]\d)\b')) "Page ${count}: out-of-range option binding."
	}
	# Main screen: AI Commander Off/On on options.instant.bool3, and the last row
	# (Aware12Items) still inside the window (389 units since T-791's concurrent
	# extractors row).
	$main = [IO.File]::ReadAllText((Join-Path $pages 'bzshell_instant.cfg'))
	function Test-MainRadioFrames([string]$Text) {
	    $frames=@()
	    foreach($control in [regex]::Matches($Text,'(?s)CreateControl\("([^"]+)", "BUTTON"\)\s*\{([^{}]*)\}')) {
	        if($control.Groups[1].Value -notmatch '^(Easy|Medium|Hard|CPU(?:Small|Medium|Large|Scrap\w+)|Player(?:Small|Medium|Large)|Mode\w+|Aip[0-6]|Sniper\w+|Respawn\w+|Scrap[0-3]|ConcurrentExtractor\w+|AiCommander\w+|EnhanceAiWeapons\w+)$'){continue}
	        $body=$control.Groups[2].Value
	        $rect=[regex]::Match($body,'Position\((\d+), (\d+)\);\s*Size\((\d+), (\d+)\);\s*BorderSize\((\d+)\)')
	        if(-not $rect.Success){return $false}
	        $border=[int]$rect.Groups[5].Value
	        $frame=@{X=[int]$rect.Groups[1].Value-$border;Y=[int]$rect.Groups[2].Value-$border;W=[int]$rect.Groups[3].Value+2*$border;H=[int]$rect.Groups[4].Value+2*$border}
	        if($frame.H -ne 12 -or $frame.W -le 6){return $false}
	        $frames+=$frame
	    }
	    if($frames.Count -ne 40){return $false}
	    for($i=0;$i -lt $frames.Count;$i++){for($j=$i+1;$j -lt $frames.Count;$j++){
	        $a=$frames[$i];$b=$frames[$j]
	        if(-not($a.X+$a.W+2 -le $b.X -or $b.X+$b.W+2 -le $a.X -or $a.Y+$a.H+2 -le $b.Y -or $b.Y+$b.H+2 -le $a.Y)){return $false}
	    }}
	    return $true
	}
	Assert (Test-MainRadioFrames $main) 'Every IA radio outer frame must be on the same height grid, with a visible gap and no overlap.'
	$brokenFrames=[regex]::Replace($main,'(?s)(CreateControl\("Easy", "BUTTON"\).*?Size\(\d+, )6(\);)','${1}12${2}')
	Assert ($brokenFrames -cne $main -and -not(Test-MainRadioFrames $brokenFrames)) 'The frame oracle must reject the old border-expanded row height.'
	foreach ($b in @(@{ Name = 'AiCommanderOff'; Value = 0 }, @{ Name = 'AiCommanderOn'; Value = 1 })) {
		$m = [regex]::Match($main, "(?s)CreateControl\(`"$($b.Name)`".*?UseVar\(`"([^`"]+)`"\);\s*Value\((\d+)\);")
		Assert ($m.Success -and $m.Groups[1].Value -eq 'options.instant.bool3' -and [int]$m.Groups[2].Value -eq $b.Value) "Main screen: $($b.Name) must set options.instant.bool3 to $($b.Value)."
	}
	$panel = [regex]::Match($main, 'CreateControl\("ShellInstant", "WINDOW"\)\s*\{(?s).*?Size\(790, (\d+)\);')
	$aware = [regex]::Match($main, '(?s)CreateControl\("Aware12Items".*?Position\(\d+, (\d+)\)')
	Assert ($panel.Success -and [int]$panel.Groups[1].Value -eq 389) 'Main screen: the window is not the T-791 height.'
	Assert ($aware.Success -and ([int]$aware.Groups[1].Value + 12 -le [int]$panel.Groups[1].Value)) 'Main screen: the last row overflows the window.'
	foreach ($b in @(@{ Name = 'ConcurrentExtractorOff'; Value = 0 }, @{ Name = 'ConcurrentExtractorOn'; Value = 1 })) {
		$m = [regex]::Match($main, "(?s)CreateControl\(`"$($b.Name)`".*?UseVar\(`"([^`"]+)`"\);\s*Value\((\d+)\);")
		Assert ($m.Success -and $m.Groups[1].Value -eq 'vrv.match.concurrentextractor' -and [int]$m.Groups[2].Value -eq $b.Value) "Main screen: $($b.Name) must set vrv.match.concurrentextractor to $($b.Value)."
	}
	Assert ($main.Contains('CreateInteger("vrv.match.concurrentextractor", 0);') -and $main.Contains('SetIntegerRange("vrv.match.concurrentextractor", 0, 1);')) 'Main screen: the concurrent extractors switch is not created Off by default.'
	# T-788 (the owner's "korayvo" screenshot): a new row sits on the page's own
	# grid, title at 286 x 118 and its buttons at 406 and 528 like the rows above.
	$extTitle = [regex]::Match($main, '(?s)CreateControl\("ConcurrentExtractorTitle".*?Position\((\d+), (\d+)\);\s*Size\((\d+), \d+\);')
	Assert ($extTitle.Success -and $extTitle.Groups[1].Value -eq '286' -and $extTitle.Groups[3].Value -eq '118') 'Main screen: the concurrent extractors title left the column.'
	foreach ($b in @(@{ Name = 'ConcurrentExtractorOff'; X = '406' }, @{ Name = 'ConcurrentExtractorOn'; X = '528' })) {
		$m = [regex]::Match($main, "(?s)CreateControl\(`"$($b.Name)`".*?Position\((\d+), \d+\);\s*Size\((\d+), \d+\);\s*BorderSize\((\d+)\)")
		Assert ($m.Success -and ([int]$m.Groups[1].Value - [int]$m.Groups[3].Value) -eq [int]$b.X -and ([int]$m.Groups[2].Value + 2*[int]$m.Groups[3].Value) -eq 108) "Main screen: $($b.Name) is off the rendered outer-frame grid."
	}
	# T-791: the health and ammo multipliers are 100..200% sliders that share the
	# same grid: the title prints the value (tens of percent) and the slider that
	# moves it starts at the buttons' column and ends level with them.
	foreach ($stat in @(@{ Key = 'doublehp'; Title = 'DoubleHPTitle'; Slider = 'DoubleHPSlider'; Text = 'Health: %d0%%' },
			@{ Key = 'doubleammo'; Title = 'DoubleAmmoTitle'; Slider = 'DoubleAmmoSlider'; Text = 'Ammo: %d0%%' })) {
		$t = [regex]::Match($main, "(?s)CreateControl\(`"$($stat.Title)`".*?Position\((\d+), (\d+)\);\s*Size\((\d+), \d+\);.*?Text\(`"$([regex]::Escape($stat.Text))`"\);\s*UseVar\(`"vrv\.match\.$($stat.Key)`"\)")
		Assert ($t.Success -and $t.Groups[1].Value -eq '286' -and $t.Groups[3].Value -eq '118') "Main screen: the $($stat.Key) title left the column or lost its percentage text."
		$s = [regex]::Match($main, "(?s)CreateControl\(`"$($stat.Slider)`", `"SLIDER`"\).*?Position\((\d+), \d+\);\s*Size\((\d+), \d+\);.*?UseVar\(`"vrv\.match\.$($stat.Key)`"\)")
		Assert ($s.Success -and $s.Groups[1].Value -eq '406' -and [int]$s.Groups[2].Value -ge 200) "Main screen: the $($stat.Key) slider is off the page's grid."
		Assert ($main.Contains("CreateInteger(`"vrv.match.$($stat.Key)`", 10);") -and $main.Contains("SetIntegerRange(`"vrv.match.$($stat.Key)`", 10, 20);")) "Main screen: the $($stat.Key) slider is not 100% by default over 100..200%."
	}
	# T-739: Enhance AI weapons, Off/On on vrv.match.enhanceaiweapons, created Off,
	# on the page's grid in the row under AI Commander, still inside the window.
	foreach ($b in @(@{ Name = 'EnhanceAiWeaponsOff'; Value = 0; X = '406' }, @{ Name = 'EnhanceAiWeaponsOn'; Value = 1; X = '528' })) {
		$m = [regex]::Match($main, "(?s)CreateControl\(`"$($b.Name)`".*?Position\((\d+), \d+\);\s*Size\((\d+), \d+\);\s*BorderSize\((\d+)\).*?UseVar\(`"([^`"]+)`"\);\s*Value\((\d+)\);")
		Assert ($m.Success -and $m.Groups[4].Value -eq 'vrv.match.enhanceaiweapons' -and [int]$m.Groups[5].Value -eq $b.Value) "Main screen: $($b.Name) must set vrv.match.enhanceaiweapons to $($b.Value)."
		Assert ($m.Success -and ([int]$m.Groups[1].Value - [int]$m.Groups[3].Value) -eq [int]$b.X -and ([int]$m.Groups[2].Value + 2*[int]$m.Groups[3].Value) -eq 108) "Main screen: $($b.Name) is off the rendered outer-frame grid."
	}
	Assert ($main.Contains('CreateInteger("vrv.match.enhanceaiweapons", 0);') -and $main.Contains('SetIntegerRange("vrv.match.enhanceaiweapons", 0, 1);')) 'Main screen: Enhance AI weapons is not created Off by default.'
	$weaponsTitle = [regex]::Match($main, '(?s)CreateControl\("EnhanceAiWeaponsTitle".*?Position\((\d+), (\d+)\);\s*Size\((\d+), \d+\);.*?Text\("Enhance AI weapons:"\)')
	$commanderTitle = [regex]::Match($main, '(?s)CreateControl\("AiCommanderTitle".*?Position\(286, (\d+)\)')
	Assert ($weaponsTitle.Success -and $weaponsTitle.Groups[1].Value -eq '286' -and $weaponsTitle.Groups[3].Value -eq '118') 'Main screen: the Enhance AI weapons title left the column.'
	Assert ($commanderTitle.Success -and $weaponsTitle.Success -and [int]$weaponsTitle.Groups[2].Value -eq [int]$commanderTitle.Groups[1].Value + 17) 'Main screen: Enhance AI weapons is not the row under AI Commander.'
	Assert ($weaponsTitle.Success -and $aware.Success -and [int]$weaponsTitle.Groups[2].Value -lt [int]$aware.Groups[1].Value) 'Main screen: Enhance AI weapons is not above the last row.'
	$hpTitle = [regex]::Match($main, '(?s)CreateControl\("DoubleHPTitle".*?Position\(286, (\d+)\)')
	$ammoTitle = [regex]::Match($main, '(?s)CreateControl\("DoubleAmmoTitle".*?Position\(286, (\d+)\)')
	Assert ($hpTitle.Success -and $ammoTitle.Success -and [int]$ammoTitle.Groups[1].Value -eq [int]$hpTitle.Groups[1].Value + 17) 'Main screen: the two stat sliders are not one row apart.'

	# Every side's race and group, and every main-screen setting, has its own variable.
	$mainVars = @([regex]::Matches([IO.File]::ReadAllText((Join-Path $pages 'bzshell_instant.cfg')), 'UseVar\("(options\.instant\.[^"]+)"\)') |
		ForEach-Object { $_.Groups[1].Value } | Sort-Object -Unique)
	$sideVars = @(2..14 | ForEach-Object { if ($_ -ge 11) { "options.instant.int$($extraRaceInts[$_ - 11])" } else { "options.instant.int$(5 + $_)" } }) +
		@(0..14 | ForEach-Object { if ($_ -ge 11) { "options.instant.int$($_ - 11)" } else { "options.instant.int$(16 + $_)" } })
	Assert (@($sideVars | Sort-Object -Unique).Count -eq $sideVars.Count) 'Two side settings share a variable.'
	foreach ($v in $sideVars) { Assert ($mainVars -notcontains $v) "$v is also a main-screen setting." }
	foreach ($v in $hoverVars) {
		Assert ($sideVars -notcontains $v -and $mainVars -notcontains $v) "$v is also used by another setting."
	}

	foreach ($hash in $before) {
		Assert ((Get-Digest $hash.Path) -eq $hash.Hash) 'Source map files must remain unchanged.'
	}

	Write-Host "PASS: $script:checks checks; $($cases.Count) map fixtures; FFA pages 2..14."

} finally {
	$resolved = [IO.Path]::GetFullPath($work)
	if ((Split-Path $resolved -Parent) -ine $tempRoot -or (Split-Path $resolved -Leaf) -notlike 'VRV-capacity-*') { throw 'Unexpected capacity fixture cleanup path.' }
	Remove-Item -LiteralPath $resolved -Recurse -Force
}
