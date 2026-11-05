<#
.SYNOPSIS
Checks the menu keys (T-658, New-ShellKeys.py): the files are the generators'
output, every key file is there, and the links seen in game still hold.

.DESCRIPTION
The shell aborts the game on a bad line and says nothing about a missing
control, so the menu keys are checked as text:
- a fresh New-InstantPages.ps1 + New-MainMenu.ps1 writes the same key files
  and page lines as Config\Shell holds (they are generated, never edited);
- ASCII only, balanced braces;
- the 161 focus states (vrv_kb_0..160.cfg) reach their page's nav and press
  controls and never Bind (a bind made while its key is handled runs again:
  Right went PlayNow, Instant Action, Load in one press, keys1);
- the arrows and Enter are bound once, to VrvKbCur;
- every Exec("vrv_kb_*.cfg") has its file; every page has its entry control
  as the root's last child and frames numbered 1..n; no race list is framed
  (Cmd cannot set their variables, probes 15-20);
- a preset slot shown by a button or restored by its open_N view brings that
  slot's presses (pressing slot 2 kept slot 1's: keys5), and each press file
  sets only its own slot's variables;
- the links walked in game with keys only (.saipen\evidence\T-658 keys2-8)
  and the two the layout rules were fixed for;
- the map list steps (New-ShellKeys.py maps) on a small catalogue: list
  order, ends that leave the list, the first step from either end.
-Control runs the checks on broken copies and expects each to fail.
#>
[CmdletBinding()]
Param([switch]$Control, [string]$Shell)
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
if (-not $Shell) { $Shell = Join-Path $repo 'mod\Data\Config\Shell' }
$Shell = (Resolve-Path -LiteralPath $Shell).Path
$tool = Join-Path $PSScriptRoot 'New-ShellKeys.py'
$tag = '// vrv-keys'
$work = Join-Path ([IO.Path]::GetTempPath()) ('vrv-shellkeys-' + [guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $work | Out-Null

function Read-Tree([string]$Dir) {
	$files = @{}
	foreach ($f in Get-ChildItem -LiteralPath $Dir -Recurse -File -Filter '*.cfg') {
		$files[$f.FullName.Substring($Dir.Length).TrimStart('\')] = [IO.File]::ReadAllText($f.FullName)
	}
	$files
}

# Frame number -> button name, from the frames (VrvKbF<button>) of one page;
# a preset slot's twins share Edit1's numbers.
function Get-Names([string]$Text) {
	$names = @{}
	foreach ($m in [regex]::Matches($Text, 'CreateControl\("VrvKbF([^"]+)", "BUTTON"\)[^\r\n]*?Value\((\d+)\)')) {
		$v = [int]$m.Groups[2].Value
		if (-not $names.ContainsKey($v)) { $names[$v] = $m.Groups[1].Value }
	}
	$names
}

function Get-Links([string]$Page, [string]$Nav) {
	$names = Get-Names $Page
	$links = @{}
	foreach ($m in [regex]::Matches($Nav, 'CreateControl\("([UDLR])(\d+)", "WINDOW"\)[^\r\n]*?Exec\("vrv_kb_(\d+)\.cfg"\)')) {
		$links[$names[[int]$m.Groups[2].Value] + '.' + $m.Groups[1].Value] = $names[[int]$m.Groups[3].Value]
	}
	$links
}

function Test-Files($files) {
	$err = New-Object System.Collections.Generic.List[string]
	$keys = @{}
	foreach ($n in $files.Keys) { if ($n -like 'Keys\*') { $keys[$n.Substring(5)] = $files[$n] } }

	foreach ($n in @($files.Keys | Where-Object { $_ -like 'Keys\*' -or $_ -eq 'vrv_shell_keys.cfg' -or $files[$_].Contains($tag) })) {
		$t = $files[$n]
		if ($t -match '[^\x09\x0a\x0d\x20-\x7e]') { $err.Add("$n has a non-ASCII character") }
		$depth = 0
		foreach ($c in [regex]::Replace($t, '"[^"\r\n]*"|//[^\r\n]*', '').ToCharArray()) {
			if ($c -eq '{') { $depth++ } elseif ($c -eq '}') { $depth--; if ($depth -lt 0) { break } }
		}
		if ($depth -ne 0) { $err.Add("$n has unbalanced braces") }
	}

	for ($i = 0; $i -le 160; $i++) {
		$s = $keys["vrv_kb_$i.cfg"]
		if ($null -eq $s) { $err.Add("Keys\vrv_kb_$i.cfg is missing"); continue }
		if (-not $s.Contains("Cmd(`"vrv.kb.focus $i`");") -or $s -notmatch 'CreateControl\("VrvKbCur", "WINDOW"\)') { $err.Add("vrv_kb_$i.cfg does not set its focus and VrvKbCur") }
		if ($i) {
			foreach ($p in @("|VrvKbNav.U$i", "|VrvKbNav.D$i", "|VrvKbNav.L$i", "|VrvKbNav.R$i", "|VrvKbPress.E$i")) {
				if (-not $s.Contains("Activate(`"$p`")")) { $err.Add("vrv_kb_$i.cfg does not reach $p") }
			}
		}
		elseif ($s -match 'VrvKbNav|VrvKbPress') { $err.Add('vrv_kb_0.cfg (pages VRV does not cover) has keys') }
		if ($s -match 'Bind\(') { $err.Add("vrv_kb_$i.cfg binds a key: a bind made while its key is handled runs again") }
	}

	$want = [ordered]@{ UpArrow = 'U'; DownArrow = 'D'; LeftArrow = 'L'; RightArrow = 'R'; Enter = 'E'; NumpadEnter = 'E' }
	$b = $keys['vrv_kb_binds.cfg']
	if ($null -eq $b) { $err.Add('Keys\vrv_kb_binds.cfg is missing') }
	else {
		$got = @{}
		foreach ($m in [regex]::Matches($b, 'Bind\("([^"]+)", "iface\.deactivate \|VrvKbCur\.([A-Z]);iface\.activate \|VrvKbCur\.([A-Z])"\);')) {
			if ($m.Groups[2].Value -ne $m.Groups[3].Value) { $err.Add("$($m.Groups[1].Value) deactivates one control and activates another") }
			$got[$m.Groups[1].Value] = $m.Groups[3].Value
		}
		foreach ($k in $want.Keys) { if ($got[$k] -ne $want[$k]) { $err.Add("$k is not bound to VrvKbCur.$($want[$k])") } }
		if ([regex]::Matches($b, 'Bind\(').Count -ne $want.Count) { $err.Add('vrv_kb_binds.cfg binds other keys too') }
	}

	foreach ($n in $files.Keys) {
		foreach ($m in [regex]::Matches($files[$n], 'Exec\("(vrv_kb_[a-z0-9_]+\.cfg)"\)')) {
			if (-not $keys.ContainsKey($m.Groups[1].Value)) { $err.Add("$n runs $($m.Groups[1].Value), which is missing") }
		}
	}

	$sk = $files['vrv_shell_keys.cfg']
	if ($null -eq $sk) { $err.Add('vrv_shell_keys.cfg is missing') }
	else {
		foreach ($need in @('CreateInteger("vrv.kb.focus", 0);', 'DefineColorGroup("VRVKBFOCUS"', 'Exec("vrv_kb_binds.cfg");', 'Exec("vrv_kb_maplist.cfg");')) {
			if (-not $sk.Contains($need)) { $err.Add("vrv_shell_keys.cfg lacks $need") }
		}
	}
	$main = $files['bzshell.cfg']
	if ($null -ne $main) {
		$at = $main.IndexOf('Exec("vrv_shell_keys.cfg");'); $first = $main.IndexOf('CreateControl(')
		if ($at -lt 0 -or ($first -ge 0 -and $at -gt $first)) { $err.Add('bzshell.cfg does not run vrv_shell_keys.cfg before its first control (a colour group colours only later controls)') }
	}

	$pages = @('bzshell.cfg', 'bzshell_instant.cfg', 'vrv_shell_maps.cfg', 'vrv_shell_play.cfg', 'vrv_shell_mpi.cfg') + @($files.Keys | Where-Object { $_ -like 'bzshell_instant_xo_*.cfg' } | Sort-Object)
	foreach ($p in $pages) {
		$t = $files[$p]
		if ($null -eq $t) { $err.Add("$p is missing"); continue }
		if ($t -notmatch 'CreateControl\("VrvKbEnter", "WINDOW"\)[^\r\n]*\r?\n\}') { $err.Add("$p has no VrvKbEnter as its root's last child") }
		$vals = @((Get-Names $t).Keys | Sort-Object)
		if (-not $vals.Count -or $vals[0] -ne 1 -or $vals[-1] -ne $vals.Count) { $err.Add("$p frames are not numbered 1..n") }
		if ($t -match 'VrvKbF(MyRaceList|CPURaceList)"') { $err.Add("$p frames a race list (Cmd cannot set its variable)") }
	}

	foreach ($pp in @(@('vrv_shell_play.cfg', 'play', 'ShellVrvPlay'), @('vrv_shell_mpi.cfg', 'mpi', 'ShellVrvMpi'))) {
		$t = $files[$pp[0]]
		if ($null -eq $t) { continue }
		$names = Get-Names $t
		foreach ($m in [regex]::Matches($t, 'OnEvent\("[^"]+"\)\s*\{([^{}]*)\}')) {
			foreach ($a in [regex]::Matches($m.Groups[1].Value, 'Activate\("\|' + $pp[2] + '\.Panel\.Edit(\d+)"\)')) {
				if (-not $m.Groups[1].Value.Contains('Exec("vrv_kb_press_' + $pp[1] + '_' + $a.Groups[1].Value + '.cfg");')) {
					$err.Add("$($pp[0]): a handler shows slot $($a.Groups[1].Value) without its presses")
				}
			}
		}
		for ($s = 1; $s -le 10; $s++) {
			$v = $files["Views\vrv_$($pp[1])_open_$s.cfg"]
			$id = @($names.Keys | Where-Object { $names[$_] -eq "Slot$s" })[0]
			if ($null -eq $v -or $null -eq $id -or -not $v.Contains("Exec(`"vrv_kb_press_$($pp[1])_$s.cfg`");") -or -not $v.Contains("Exec(`"vrv_kb_$id.cfg`");")) {
				$err.Add("vrv_$($pp[1])_open_$s.cfg does not give slot $s its presses and frame")
			}
			$press = $keys["vrv_kb_press_$($pp[1])_$s.cfg"]
			if ($null -ne $press) {
				$other = @([regex]::Matches($press, 'vrv\.' + $pp[1] + '\.(\d+)\.') | Where-Object { [int]$_.Groups[1].Value -ne $s })
				if ($other.Count -or $press -notmatch ('vrv\.' + $pp[1] + '\.' + $s + '\.')) { $err.Add("vrv_kb_press_$($pp[1])_$s.cfg does not press slot $s's own buttons") }
			}
		}
	}

	# Links walked in game with the keys only (evidence T-658 keys2-8) and the
	# two the layout rules were changed for (ExtraOptions.D, Open.D: Down went
	# to the list or the tab beside); the rest of each table follows the rules.
	$seen = @(
		@('bzshell.cfg', 'vrv_kb_nav_main.cfg', 'PlayNow.R', 'Instant'),
		@('bzshell.cfg', 'vrv_kb_nav_main.cfg', 'PlayNow.U', 'Single'),
		@('bzshell.cfg', 'vrv_kb_nav_main.cfg', 'PlayNow.L', 'Presets'),
		@('bzshell.cfg', 'vrv_kb_nav_main.cfg', 'Single.L', 'Maps'),
		@('bzshell.cfg', 'vrv_kb_nav_main.cfg', 'Single.R', 'Multi'),
		@('bzshell.cfg', 'vrv_kb_nav_main.cfg', 'MpiNow.R', 'MpiSetup'),
		@('bzshell_instant.cfg', 'vrv_kb_nav_ia.cfg', 'List.R', 'CPUScrapNone'),
		@('bzshell_instant.cfg', 'vrv_kb_nav_ia.cfg', 'CPUSmall.U', 'Easy'),
		@('bzshell_instant.cfg', 'vrv_kb_nav_ia.cfg', 'Easy.U', 'ExtraOptions'),
		@('bzshell_instant.cfg', 'vrv_kb_nav_ia.cfg', 'ExtraOptions.D', 'Medium'),
		@('bzshell_instant.cfg', 'vrv_kb_nav_ia.cfg', 'Launch.L', 'Back'),
		@('bzshell_instant_xo_VRV.cfg', 'vrv_kb_nav_xo_vrv.cfg', 'AllyOff.D', 'CloseExtraOptions'),
		@('vrv_shell_maps.cfg', 'vrv_kb_nav_maps_start.cfg', 'TabFix.R', 'Open'),
		@('vrv_shell_maps.cfg', 'vrv_kb_nav_maps_start.cfg', 'Open.D', 'Tbig'),
		@('vrv_shell_maps.cfg', 'vrv_kb_nav_maps_start.cfg', 'TabStart.U', 'Back'),
		@('vrv_shell_play.cfg', 'vrv_kb_nav_play_map0_2.cfg', 'Slot2.R', 'myrace0'),
		@('vrv_shell_mpi.cfg', 'vrv_kb_nav_mpi.cfg', 'Slot2.R', 'players0')
	)
	$tables = @{}
	foreach ($l in $seen) {
		$k = $l[0] + '|' + $l[1]
		if (-not $tables.ContainsKey($k)) {
			$tables[$k] = if ($null -ne $files[$l[0]] -and $null -ne $keys[$l[1]]) { Get-Links $files[$l[0]] $keys[$l[1]] } else { @{} }
		}
		$to = $tables[$k][$l[2]]
		if ($to -ne $l[3]) { $err.Add("$($l[1]): $($l[2]) goes to $(if ($to) { $to } else { 'nothing' }), it should go to $($l[3])") }
	}
	$err
}

try {
	# The generators, fresh: the key files and the lines they add to the pages
	# must be what Config\Shell holds.
	$fresh = Join-Path $work 'Config'
	# Chillzone's second page is written by hand; the generators key it too.
	New-Item -ItemType Directory -Path (Join-Path $fresh 'Shell') -Force | Out-Null
	Copy-Item -LiteralPath (Join-Path $Shell 'bzshell_instant_xo_Chillzone.cfg') -Destination (Join-Path $fresh 'Shell')
	& (Join-Path $PSScriptRoot 'New-InstantPages.ps1') -OutDir (Join-Path $fresh 'Shell') -EscapeOutDir (Join-Path $fresh 'Escape') 6>$null | Out-Null
	& (Join-Path $PSScriptRoot 'New-MainMenu.ps1') -OutDir $fresh 6>$null | Out-Null
	$new = Read-Tree (Join-Path $fresh 'Shell')
	$have = Read-Tree $Shell
	$stale = New-Object System.Collections.Generic.List[string]
	$owned = { param($files, $n) $n -like 'Keys\*' -or $n -eq 'vrv_shell_keys.cfg' -or $files[$n].Contains($tag) }
	foreach ($n in $new.Keys) { if ((& $owned $new $n) -and $have[$n] -cne $new[$n]) { $stale.Add($n) } }
	foreach ($n in $have.Keys) { if ((& $owned $have $n) -and -not $new.ContainsKey($n) -and $n -notmatch '^Keys\\vrv_kb_map_\d+\.cfg$') { $stale.Add($n) } }
	if ($stale.Count) {
		$stale | Sort-Object | Select-Object -First 20 | ForEach-Object { Write-Host "STALE: $_" }
		Write-Host "FAIL: $($stale.Count) menu key files differ from New-InstantPages.ps1 + New-MainMenu.ps1 (run both)."
		exit 1
	}

	$errors = @(Test-Files $have)

	# The map list steps on a small catalogue (the package's is the player's maps).
	$maps = Join-Path $work 'Maps'
	New-Item -ItemType Directory -Path (Join-Path $maps 'Keys') -Force | Out-Null
	[IO.File]::WriteAllText((Join-Path $maps 'list.txt'), "// test`r`nb_map.bzn|1|0|[VRV] beta|b.dds`r`nA_map.bzn|1|0|[VRV] Alpha|a.dds`r`nc_map.bzn|1|1|[VRV] Gamma|c.dds`r`n", [Text.Encoding]::ASCII)
	[IO.File]::WriteAllText((Join-Path $maps 'Zero_1.inf'), "[DESCRIPTION]`r`nmissionName = `"[VRV] (Zero) Start`"`r`n", [Text.Encoding]::ASCII)
	& python -I $tool maps $maps (Join-Path $maps 'list.txt') (Join-Path $maps 'Zero_1.inf') | Out-Null
	if ($LASTEXITCODE) { $errors += 'New-ShellKeys.py maps failed' }
	else {
		$order = @('Zero_1.bzn', 'A_map.bzn', 'b_map.bzn', 'c_map.bzn')
		for ($i = 0; $i -lt $order.Count; $i++) {
			$f = Join-Path $maps "Keys\vrv_kb_map_$i.cfg"
			if (-not (Test-Path -LiteralPath $f)) { $errors += "map step $i missing"; continue }
			$t = [IO.File]::ReadAllText($f)
			if (-not $t.Contains("Cmd(`"shell.instant.name '$($order[$i])'`");`r`nCmd(`"shell.instant.loadDataSelChanged`");")) { $errors += "map step $i does not select $($order[$i])" }
			$up = if ($i) { "Exec(`"vrv_kb_map_$($i - 1).cfg`");" } else { 'Activate("|VrvKbNav.ListUp");' }
			$down = if ($i -lt $order.Count - 1) { "Exec(`"vrv_kb_map_$($i + 1).cfg`");" } else { 'Activate("|VrvKbNav.ListDown");' }
			if ($t -notmatch ('CreateControl\("Up"[^\r\n]*' + [regex]::Escape($up)) -or $t -notmatch ('CreateControl\("Down"[^\r\n]*' + [regex]::Escape($down))) { $errors += "map step $i does not step to its neighbours" }
		}
		$init = [IO.File]::ReadAllText((Join-Path $maps 'Keys\vrv_kb_maplist.cfg'))
		if ($init -notmatch 'CreateControl\("Up"[^\r\n]*Exec\("vrv_kb_map_3\.cfg"\)' -or $init -notmatch 'CreateControl\("Down"[^\r\n]*Exec\("vrv_kb_map_0\.cfg"\)') { $errors += 'the map list does not start at its ends' }
		if (Test-Path -LiteralPath (Join-Path $maps "Keys\vrv_kb_map_4.cfg")) { $errors += 'a map step past the list' }
	}

	if ($errors.Count) {
		$errors | ForEach-Object { Write-Host "FAIL: $_" }
		exit 1
	}
	$states = @($have.Keys | Where-Object { $_ -match '^Keys\\vrv_kb_\d+\.cfg$' }).Count
	Write-Host "PASS: menu keys up to date, $states focus states, every key file present, links seen in game hold, map list steps in order."

	if ($Control) {
		$bad = [ordered]@{
			'state file missing' = { param($f) $f.Remove('Keys\vrv_kb_7.cfg') }
			'state binds its key' = { param($f) $f['Keys\vrv_kb_9.cfg'] += 'Bind("RightArrow", "iface.activate |VrvKbCur.R");' }
			'Enter bound to an arrow' = { param($f) $f['Keys\vrv_kb_binds.cfg'] = $f['Keys\vrv_kb_binds.cfg'].Replace('Bind("Enter", "iface.deactivate |VrvKbCur.E;iface.activate |VrvKbCur.E");', 'Bind("Enter", "iface.deactivate |VrvKbCur.U;iface.activate |VrvKbCur.U");') }
			'nav file missing' = { param($f) $f.Remove('Keys\vrv_kb_nav_ia.cfg') }
			'slot shown without its presses' = { param($f) $f['vrv_shell_play.cfg'] = ([regex]'\s*Exec\("vrv_kb_press_play_2\.cfg"\); // vrv-keys').Replace($f['vrv_shell_play.cfg'], '', 1) }
			'open view without its frame' = { param($f) $f['Views\vrv_mpi_open_4.cfg'] = ([regex]'\s*Exec\("vrv_kb_\d+\.cfg"\); // vrv-keys').Replace($f['Views\vrv_mpi_open_4.cfg'], '', 1) }
			'press file of another slot' = { param($f) $f['Keys\vrv_kb_press_play_3.cfg'] = $f['Keys\vrv_kb_press_play_3.cfg'].Replace('vrv.play.3.myrace', 'vrv.play.1.myrace') }
			'link changed' = { param($f) $f['Keys\vrv_kb_nav_main.cfg'] = [regex]::Replace($f['Keys\vrv_kb_nav_main.cfg'], '(CreateControl\("R' + @((Get-Names $f['bzshell.cfg']).GetEnumerator() | Where-Object { $_.Value -eq 'PlayNow' })[0].Key + '"[^\r\n]*Exec\("vrv_kb_)\d+', '${1}1') }
			'race list framed' = { param($f) $f['bzshell_instant.cfg'] = $f['bzshell_instant.cfg'].Replace('CreateControl("MyRaceList", "LISTBOX")', 'CreateControl("VrvKbFMyRaceList", "BUTTON") { Value(1); } // vrv-keys' + "`r`n" + 'CreateControl("MyRaceList", "LISTBOX")') }
			'entry not last' = { param($f) $f['vrv_shell_maps.cfg'] = [regex]::Replace($f['vrv_shell_maps.cfg'], '(CreateControl\("VrvKbEnter"[^\r\n]*\r?\n)\}', '$1	CreateControl("Late", "WINDOW") { }' + "`r`n}") }
			'keys after the controls' = { param($f) $f['bzshell.cfg'] = $f['bzshell.cfg'].Replace('Exec("vrv_shell_keys.cfg");', '') + "`r`nExec(`"vrv_shell_keys.cfg`");" }
			'unbalanced brace' = { param($f) $f['Keys\vrv_kb_12.cfg'] += '{' }
			'non-ASCII' = { param($f) $f['Keys\vrv_kb_nav_maps_start.cfg'] += [string][char]0x2014 }
		}
		$red = 0
		foreach ($k in $bad.Keys) {
			$copy = @{}; foreach ($n in $have.Keys) { $copy[$n] = $have[$n] }
			& $bad[$k] $copy
			if (@(Test-Files $copy).Count) { $red++ } else { Write-Host "CONTROL FAIL: '$k' was not detected" }
		}
		if ($red -ne $bad.Count) { exit 1 }
		Write-Host "PASS: $red of $($bad.Count) broken copies detected."
	}
} finally { Remove-Item -LiteralPath $work -Recurse -Force -ErrorAction SilentlyContinue }
