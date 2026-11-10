<# TAP adapter for the existing Debug/Release DoubleStats oracle. #>
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
Write-Output 'TAP version 13'
Write-Output '1..1'
$failed = 0
try {
    & (Join-Path $PSScriptRoot 'Test-DoubleStats.ps1') | ForEach-Object { Write-Output "# $_" }
    Write-Output 'ok 1 - production DoubleStats Debug and Release regression'
} catch {
    Write-Output "# $($_.Exception.Message)"
    Write-Output 'not ok 1 - production DoubleStats Debug and Release regression'
    $failed = 1
}
Write-Output '# tests 1'
Write-Output ('# pass ' + (1 - $failed))
Write-Output "# fail $failed"
Write-Output '# skipped 0'
Write-Output '# cancelled 0'
exit $failed
