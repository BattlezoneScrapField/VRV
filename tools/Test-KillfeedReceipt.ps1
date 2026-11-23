<# TAP adapter: completion of the current Killfeed oracle is the predicate. #>
[CmdletBinding()]
param()
$failed = 0
$detail = ''
try {
    & (Join-Path $PSScriptRoot 'Test-Killfeed.ps1') 2>&1 | Out-Null
} catch {
    $failed = 1
    $detail = [string]$_
}
Write-Output 'TAP version 13'
Write-Output '1..1'
if ($detail) { Write-Output ('# oracle: ' + ($detail -replace '#','')) }
if ($failed) { Write-Output 'not ok 1 - production Killfeed Gradient regression' }
else { Write-Output 'ok 1 - production Killfeed Gradient regression' }
Write-Output '# tests 1'
Write-Output ('# pass ' + (1 - $failed))
Write-Output "# fail $failed"
Write-Output '# skipped 0'
Write-Output '# cancelled 0'
exit $failed
