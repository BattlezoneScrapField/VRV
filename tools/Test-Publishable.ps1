<#
.SYNOPSIS
Fails when the repository (or a release folder) holds something VRV must
never publish.

.DESCRIPTION
Blocked everywhere:
  - names of the studios and publishers behind Battlezone II and BZCC, as
    found in the copyright headers of the 1.3 template and the game files;
  - decompiler output: pseudo-code tokens (undefinedN types, unaff_/in_stack_/
    extraout_ names) everywhere; Ghidra-style FUN_/DAT_/LAB_/PTR_ address
    labels everywhere except the engine research notes docs/engine/ and
    docs/iface/, which name addresses with them (owner, 05.11.2026, T-665:
    the engine documentation is published with the source);
  - SDK, study and binary paths (ScriptUtils.h, AiCmds.h, *.lib, *.pdb,
    *.dll, *.exe, reference/, vsr_study/, decompiled/, Ghidra projects).
Blocked in src/: any copyright notice. VRV's own source carries none.

Modes:
  (default)    tracked files in the working tree
  -Staged      the index (pre-commit hook)
  -Revisions   every commit reachable from these revisions that is not on
               -Remote yet (pre-push hook)
  -Path        every file in a folder, binaries included (release package)

Exit code 0 when clean, 1 with one line per finding otherwise.
.\tools\Test-Publishable.ps1 -SelfTest checks the rules against fixtures.
#>
[CmdletBinding(DefaultParameterSetName = "Tree")]
Param(
	[Parameter(ParameterSetName = "Staged")][switch]$Staged,
	[Parameter(ParameterSetName = "Push", Mandatory = $true)][string]$Revisions,
	[Parameter(ParameterSetName = "Push")][string]$Remote = "origin",
	[Parameter(ParameterSetName = "Path", Mandatory = $true)][string]$Path,
	[Parameter(ParameterSetName = "Path")][switch]$NativeWorkshop,
	[Parameter(ParameterSetName = "SelfTest")][switch]$SelfTest
)

$ErrorActionPreference = "Stop"
$repo = Split-Path $PSScriptRoot -Parent

# The names are split so that this file never matches itself.
$names = @(("Pan" + "demic"), ("Activi" + "sion"), ("Rebellion" + " Developments"), ("Big Boat" + " Interactive"))
$namePattern = "(" + (($names | ForEach-Object { [regex]::Escape($_) -replace '\\ ', '\s+' }) -join "|") + ")"
$decompLabelPattern = '\b(FUN|DAT|LAB|PTR)_[0-9A-Fa-f]{6,16}\b'
$decompCodePattern = '\bundefined[1248]\b|\b(unaff|in_stack|extraout)_[A-Za-z0-9]+'
# Research notes that name engine addresses by their labels; never src/ or tools/.
$researchNotes = '^docs/(engine|iface)/'
$noticePattern = 'copyright|\(c\)\s*(19|20)\d\d|©'
$pathPattern = '(^|/)(reference|vsr_study|decompiled|_work|amx_ultrakill|sound/hitmark)/|(^|/)vrv_(?:ann|hit_mark|hit_crit|hit_kill)_[0-9a-f]+_pcm16m_v1\.wav$|\.(pdb|lib|exp|idb|ilk|dll|exe|gpr|gzf)$|(^|/)(ScriptUtils|AiCmds)\.h$|\.rep/'
$localInputPattern = '(^|/)(?:(?:mod/)?Data|VRV)/Maps/|(^|/)(?:(?:mod/)?Data|VRV)/Config/Shell/bzshell_multi(?!_warn_unit\.cfg$)[^/]*\.cfg$'
$localVoicesPattern = '(^|/)amx_ultrakill/|(^|/)vrv_(?:ann|hit_mark|hit_crit|hit_kill)_[0-9a-f]+_pcm16m_v1\.wav$'

$rules = @(
	@{ Name = "studio name"; Pattern = $namePattern; Where = '.' },
	@{ Name = "decompiler output"; Pattern = $decompLabelPattern; Where = '.'; Except = $researchNotes },
	@{ Name = "decompiler output"; Pattern = $decompCodePattern; Where = '.' },
	@{ Name = "copyright notice in source"; Pattern = $noticePattern; Where = '^src/' }
)

function Test-Text([string]$File, [string]$Text, [string]$Label = $File) {
	$found = @()
	foreach ($rule in $rules) {
		if ($File.Replace('\', '/') -notmatch $rule.Where) { continue }
		if ($rule.Except -and $File.Replace('\', '/') -match $rule.Except) { continue }
		$m = [regex]::Match($Text, $rule.Pattern, "IgnoreCase")
		if ($m.Success) {
			$line = ($Text.Substring(0, $m.Index) -split "`n").Count
			$found += "${Label}:${line}: $($rule.Name): '$($m.Value)'"
		}
	}
	return $found
}

function Test-FileName([string]$File, [string]$Label = $File) {
	if ($File.Replace('\', '/') -match $pathPattern -or $File.Replace('\', '/') -match $localInputPattern) { return "${Label}: blocked path" }
}

# Reads blob text through git so the index and old commits work the same.
function Get-GitText([string]$Spec) {
	$bytes = & git -C $repo cat-file blob $Spec 2>$null
	if ($LASTEXITCODE -ne 0) { return "" }
	return ($bytes -join "`n")
}

function Get-Findings {
	$findings = @()
	switch ($mode) {
		"Tree" {
			foreach ($f in @(& git -C $repo ls-files)) {
				$findings += Test-FileName $f
				$full = Join-Path $repo $f
				if (Test-Path -LiteralPath $full -PathType Leaf) {
					$findings += Test-Text $f ([IO.File]::ReadAllText($full))
				}
			}
		}
		"Staged" {
			foreach ($f in @(& git -C $repo diff --cached --name-only --diff-filter=ACMR)) {
				$findings += Test-FileName $f
				$findings += Test-Text $f (Get-GitText ":$f")
			}
		}
		"Push" {
			$tips = @($Revisions -split '[,\s]+' | Where-Object { $_ })
			$commits = @(& git -C $repo rev-list @tips --not "--remotes=$Remote")
			if ($LASTEXITCODE -ne 0) { throw "git rev-list failed for: $Revisions" }
			$seen = @{}
			foreach ($c in $commits) {
				foreach ($entry in @(& git -C $repo ls-tree -r $c)) {
					# "<mode> blob <sha>\t<path>"
					$meta, $f = $entry -split "`t", 2
					$sha = ($meta -split ' ')[2]
					if ($seen.ContainsKey("$sha $f")) { continue }
					$seen["$sha $f"] = $true
					$short = $c.Substring(0, 7)
					$findings += Test-FileName $f "${short}:$f"
					$findings += Test-Text $f (Get-GitText $sha) "${short}:$f"
				}
			}
		}
		"Path" {
			$root = (Resolve-Path -LiteralPath $Path).Path
			foreach ($item in Get-ChildItem -LiteralPath $root -Recurse -File -Force) {
				$rel = $item.FullName.Substring($root.Length).TrimStart('\')
				if ($NativeWorkshop -and ($item.Extension -match '^\.(ps1|psm1|psd1|cmd|bat|exe|com|msi|vbs|js|wsf|wsh|hta|scr|py|sh|lnk)$' -or
					$rel.Replace('\','/') -match '(^|/)VRV Setup(/|$)')) {
					$findings += "${rel}: external setup or executable script is forbidden in the native Workshop payload"
				}
				if ($rel.Replace('\', '/') -match $localInputPattern) { $findings += "${rel}: local imported data is not a package input" }
				if ($rel.Replace('\', '/') -match $localVoicesPattern) { $findings += "${rel}: local announcer voices are not redistributable package inputs" }
				$bytes = [IO.File]::ReadAllBytes($item.FullName)
				# Binaries too: ASCII and UTF-16 strings, names only.
				$text = [Text.Encoding]::ASCII.GetString($bytes) + "`n" + [Text.Encoding]::Unicode.GetString($bytes)
				$m = [regex]::Match($text, $namePattern, "IgnoreCase")
				if ($m.Success) { $findings += "${rel}: studio name: '$($m.Value)'" }
				if ($item.Extension -notin @(".dll", ".exe", ".otf", ".zip")) { $findings += Test-Text $rel ([IO.File]::ReadAllText($item.FullName)) }
			}
		}
	}
	return @($findings | Where-Object { $_ })
}

if ($SelfTest) {
	$bad = @(
		@("src/a.cpp", "// Copyright 1998 $($names[0]) Studios, LLC"),
		@("docs/a.md", "by $($names[1]) Blizzard"),
		@("src/b.cpp", ("int x = FUN_" + "1000a2b4(1);")),
		@("src/c.cpp", ("undefined" + "4 local_8;")),
		@("src/d.h", "// (c) 2005 someone"),
		@("docs/a.md", ("see FUN_" + "1000a2b4")),
		@("tools/x.ps1", ("DAT_" + "00e30040")),
		@("docs/engine/a.md", ("undefined" + "4 local_8;")),
		@("docs/iface/a.md", ("unaff" + "_EBX = 0;")),
		@("src/engine/a.cpp", ("FUN_" + "00e30040();"))
	)
	$good = @(
		@("docs/engine/a.md", ("| ``0x50040`` | ``FUN_" + "00e30040`` | 65 |")),
		@("docs/iface/b.md", ("DAT_" + "0145d730 holds the editor brush")),
		@("src/e.cpp", "`"Question Rebellion`", // taunt"),
		@("docs/f.md", "Copyright terms of EXU2 are LGPL-3.0."),
		@("src/g.cpp", "UpdateCarrier(c);")
	)
	$fail = 0
	foreach ($t in $bad) { if (-not (Test-Text $t[0] $t[1])) { Write-Host "SELFTEST FAIL: not blocked: $($t[1])"; $fail++ } }
	foreach ($t in $good) { $r = Test-Text $t[0] $t[1]; if ($r) { Write-Host "SELFTEST FAIL: false positive: $r"; $fail++ } }
	foreach ($p in @("reference/x.cpp", "vsr_study/decompiled/a.c", "x/ScriptUtils.h", "build/a.pdb", "Missions/a.dll", "mod/Data/Maps/local.bzn", "mod/Data/Config/Shell/bzshell_multi_VSRst2.cfg")) { if (-not (Test-FileName $p)) { Write-Host "SELFTEST FAIL: path not blocked: $p"; $fail++ } }
	if (Test-FileName "src/shared/ScriptUtilsExtention.h") { Write-Host "SELFTEST FAIL: path false positive"; $fail++ }
	foreach($p in @('sound/amx_ultrakill/voice.wav','Data/vrv_ann_123abc_pcm16m_v1.wav')) {
		if($p -notmatch $localVoicesPattern -or -not (Test-FileName $p)){Write-Host "SELFTEST FAIL: local voice path not blocked: $p";$fail++}
	}
	if ($fail) { exit 1 }
	Write-Host "Test-Publishable self-test: PASS"
	exit 0
}

$mode = $PSCmdlet.ParameterSetName
$findings = Get-Findings
if ($findings.Count) {
	$findings | ForEach-Object { Write-Host "BLOCKED $_" }
	Write-Host "Not publishable: $($findings.Count) finding(s). See docs/PROVENANCE.md."
	exit 1
}
Write-Host "Publishable: no blocked content ($mode)."
exit 0
