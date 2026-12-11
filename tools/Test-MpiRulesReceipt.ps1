<# TAP adapter: the production command-panel/MPI Air Raid pair oracle is the predicate. #>
[CmdletBinding()]
param([string]$SourceRoot)
$failed = 0
$detail = ''
try {
    & (Join-Path $PSScriptRoot 'Test-MpiRules.ps1') -SourceRoot $SourceRoot 2>&1 | Out-Null
    if($LASTEXITCODE) { $failed = 1; $detail = "mpi rules fixture exit $LASTEXITCODE" }
} catch {
    $failed = 1
    $detail = [string]$_
}
Write-Output 'TAP version 13'
Write-Output '1..1'
if ($detail) { Write-Output ('# oracle: ' + ($detail -replace '#','')) }
if ($failed) { Write-Output 'not ok 1 - production command-panel and MPI Air Raid checks' }
else { Write-Output 'ok 1 - production command-panel and MPI Air Raid checks' }
Write-Output '# tests 1'
Write-Output ('# pass ' + (1 - $failed))
Write-Output "# fail $failed"
Write-Output '# skipped 0'
Write-Output '# cancelled 0'
exit $failed
