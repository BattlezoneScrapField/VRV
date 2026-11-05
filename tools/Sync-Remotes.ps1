<#
.SYNOPSIS
Pushes main to GitLab and its private mirror to GitHub, both fast-forward.

.DESCRIPTION
VRV keeps one branch, main, on both remotes (owner, 05.11.2026, T-665/T-667):
- gitlab (gitlab.com/vacuum34/vrv, public): local main exactly as committed.
- origin (github.com/vacterro/vacuum_recycler_variant, private): a mirror
  commit whose tree is main's plus the files listed in the "Source-only
  GitLab checkpoint" section of .gitignore (the owner's recordings, which
  the public copy leaves out). Its parents are main and the previous GitHub
  tip, so both remotes only ever fast-forward.
Both pushes go through the pre-push hook (tools/Test-Publishable.ps1).
Commit to main first; uncommitted changes are not pushed. -DryRun builds
the mirror commit and prints what would be pushed without pushing.
#>
[CmdletBinding()]
Param([switch]$DryRun)
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
# The executable by path: PowerShell names are case-insensitive, so "& git" inside a function named Git calls itself.
$gitExe = (Get-Command git -CommandType Application -ErrorAction Stop | Select-Object -First 1).Source
function Git { & $gitExe -C $repo @args; if ($LASTEXITCODE) { throw "git $($args -join ' ') failed ($LASTEXITCODE)" } }

if ((Git rev-parse --abbrev-ref HEAD) -ne 'main') { throw 'Check out main first.' }
if ((Git config core.hooksPath) -ne '.githooks') { throw 'The publishable hooks are off: git config core.hooksPath .githooks' }
$dirty = @(Git status --porcelain --untracked-files=no)
if ($dirty.Count) { Write-Warning "$($dirty.Count) uncommitted change(s) stay local; only committed main is pushed." }
Git fetch -q gitlab
Git fetch -q origin
$main = Git rev-parse main

# GitLab: main as committed.
& $gitExe -C $repo merge-base --is-ancestor gitlab/main $main
if ($LASTEXITCODE) { throw 'gitlab/main is not in local main: merge it first (no force pushes).' }
if ((Git rev-parse gitlab/main) -eq $main) { Write-Host "gitlab: main already at $($main.Substring(0, 7))" }
elseif ($DryRun) { Write-Host "gitlab: would push $($main.Substring(0, 7)) to main" }
else { Git push gitlab "${main}:refs/heads/main" }

# GitHub: main's tree plus the private audio listed in .gitignore.
$lines = [IO.File]::ReadAllLines((Join-Path $repo '.gitignore'))
$first = [Array]::FindIndex($lines, [Predicate[string]] { param($l) $l -like '# Source-only GitLab checkpoint*' })
if ($first -lt 0) { throw '.gitignore has no "Source-only GitLab checkpoint" section.' }
$last = $first
while ($last + 1 -lt $lines.Count -and $lines[$last + 1].Trim()) { $last++ }
# Only the section's own patterns are listed (build/ and dist/ hold thousands of ignored files).
$specs = @($lines[($first + 1)..$last] | Where-Object { $_.Trim() -and -not $_.StartsWith('#') } | ForEach-Object { ':(glob)' + $_.Trim().TrimStart('/') })
$ignored = @(if ($specs.Count) { Git ls-files --others --ignored --exclude-standard -- @specs })
$private = @()
# Paths go as arguments, in chunks: PowerShell pipes CRLF lines, and "--stdin" then reads "x.wav`r".
for ($at = 0; $at -lt $ignored.Count; $at += 100) {
	$chunk = $ignored[$at..([Math]::Min($at + 99, $ignored.Count - 1))]
	# "<source>:<line>:<pattern><TAB><path>"; keep what the section itself ignores (exit 1 = none matched).
	$hits = @(& $gitExe -C $repo check-ignore -v --no-index -- @chunk)
	if ($LASTEXITCODE -gt 1) { throw "git check-ignore failed ($LASTEXITCODE)" }
	foreach ($hit in $hits) {
		if ($hit -match '^\.gitignore:(\d+):[^\t]*\t(.+)$' -and [int]$Matches[1] -gt $first + 1 -and [int]$Matches[1] -le $last + 1) {
			$private += $Matches[2]
		}
	}
}
$index = Join-Path ([IO.Path]::GetTempPath()) ('vrv-mirror-' + [guid]::NewGuid().ToString('N') + '.idx')
$env:GIT_INDEX_FILE = $index
try {
	Git read-tree $main
	for ($at = 0; $at -lt $private.Count; $at += 100) {
		$chunk = $private[$at..([Math]::Min($at + 99, $private.Count - 1))]
		Git update-index --add -- @chunk
	}
	$tree = Git write-tree
} finally {
	Remove-Item Env:GIT_INDEX_FILE
	Remove-Item -LiteralPath $index -Force -ErrorAction SilentlyContinue
}
$tip = Git rev-parse origin/main
& $gitExe -C $repo merge-base --is-ancestor $main $tip
$mainInTip = -not $LASTEXITCODE
if ($mainInTip -and (Git rev-parse "${tip}^{tree}") -eq $tree) { Write-Host "origin: mirror already at $($tip.Substring(0, 7))"; exit 0 }
$message = "mirror: main $($main.Substring(0, 7)) with $($private.Count) private recording(s)`n`nPrivate GitHub mirror of GitLab main (tools/Sync-Remotes.ps1)."
$mirror = Git commit-tree $tree -p $main -p $tip -m $message
if ($DryRun) { Write-Host "origin: would push mirror $($mirror.Substring(0, 7)) (main + $($private.Count) recordings) to main"; exit 0 }
Git push origin "${mirror}:refs/heads/main"
Write-Host "origin: main -> $($mirror.Substring(0, 7)) (main + $($private.Count) recordings)"
