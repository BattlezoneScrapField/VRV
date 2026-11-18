<#
.SYNOPSIS
  Removes the throwaway game profiles that probes and in-game tests leave in
  Documents\My Games\Battlezone Combat Commander (owner, 13.11.2026: they pile
  up; whoever makes one removes it when the run ends).

.DESCRIPTION
  Only folders whose names match the probe patterns below are touched. The
  player's own profiles (VRV, VRVNewUser, VSR2, addon, addon_vac34, screenshots,
  GameStats ...) never match. Without -Apply the script only lists. It refuses
  while battlezone2.exe runs (the game may hold one of them) and skips a folder
  that contains a link, so nothing outside the profile can be deleted.

.EXAMPLE
  .\Remove-TestProfiles.ps1            # list what would go
  .\Remove-TestProfiles.ps1 -Apply     # delete it
#>
param(
    [switch]$Apply,
    [string]$Root = (Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'My Games\Battlezone Combat Commander')
)
$ErrorActionPreference = 'Stop'

# Names probes and tests have used. Keep this list in step with new probes.
$patterns = @(
    '^VRV-T\d+',            # VRV-T849-<hash>, VRV-T303-Mpi-<hash>, VRV-T514
    '^VRVT\d+',             # VRVT686, VRVT629FontProbe, VRVT788QA
    '^VRV185',              # VRV185Damage-<hash>, VRV185PackagedDamage-<hash>, VRV185Final
    '^VRVMpiSmoke_',
    '^VRVMPI\d+Probe-',
    '^VRV-MineProbe-',
    '^VRV-SHELL-',
    '^VRVPerf\d+',
    '^VRVProbe-',           # the name new probes should use: VRVProbe-<ticket>-<hash>
    '^VRVCatalogue_',
    '^VRVDirectProbe_',
    '^VRVServiceProbe$',
    '^VRVPublic185Test$',
    '^VRVsat$',
    '^VrvAiEvidence$'
)
$keep = @('VRV', 'VRVNewUser')

if (-not (Test-Path -LiteralPath $Root -PathType Container)) { Write-Host "No profile root: $Root"; exit 0 }
if ($Apply -and (Get-Process battlezone2 -ErrorAction SilentlyContinue)) {
    throw 'battlezone2.exe is running; close the game first.'
}

$found = foreach ($dir in Get-ChildItem -LiteralPath $Root -Directory -Force) {
    if ($keep -contains $dir.Name) { continue }
    if (-not ($patterns | Where-Object { $dir.Name -match $_ })) { continue }
    $dir
}
if (-not $found) { Write-Host 'No test profiles.'; exit 0 }

$total = 0L; $removed = 0; $skipped = 0
foreach ($dir in $found) {
    if ($dir.Attributes -band [IO.FileAttributes]::ReparsePoint) { Write-Host "skip (link): $($dir.Name)"; $skipped++; continue }
    $items = Get-ChildItem -LiteralPath $dir.FullName -Recurse -Force -ErrorAction SilentlyContinue
    if ($items | Where-Object { $_.Attributes -band [IO.FileAttributes]::ReparsePoint }) { Write-Host "skip (contains a link): $($dir.Name)"; $skipped++; continue }
    $size = ($items | Where-Object { -not $_.PSIsContainer } | Measure-Object Length -Sum).Sum
    if (-not $size) { $size = 0 }
    $total += $size
    if ($Apply) {
        try { Remove-Item -LiteralPath $dir.FullName -Recurse -Force; $removed++ }
        catch { Write-Host "FAILED: $($dir.Name): $($_.Exception.Message)"; $skipped++ }
    } else {
        Write-Host ('{0,10:N1} MB  {1}' -f ($size / 1MB), $dir.Name)
    }
}
$verb = if ($Apply) { "Removed $removed" } else { "Would remove $($found.Count)" }
Write-Host ('{0} test profile(s), {1:N1} MB; skipped {2}.' -f $verb, ($total / 1MB), $skipped)
if ($Apply -and $skipped) { exit 1 }
