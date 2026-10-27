<# TAP adapter for the executed production-method defense fixture. #>
[CmdletBinding()]
param()
$ErrorActionPreference='Stop'
$repo=Split-Path $PSScriptRoot -Parent
$powershell=(Get-Process -Id $PID).Path
$output=@(& $powershell -NoProfile -ExecutionPolicy Bypass -File (Join-Path $PSScriptRoot 'Test-Defense.ps1') `
    -DefenseSource (Join-Path $repo 'src/shared/UnitDefense.cpp') 2>&1)
$code=$LASTEXITCODE
foreach($item in $output) {foreach($line in ([string]$item -split '\r?\n')) {Write-Output ('# '+$line)}}
$result=[regex]::Match(($output -join "`n"),'(?m)^(PASS|FAIL): ([1-9][0-9]*) defense movement and Secure Pools checks, ([0-9]+) failures\.')
if(-not $result.Success) {Write-Output 'Bail out! Native defense verifier did not finish its checks.';exit 2}
Write-Output '1..1'
if($code -ne 0 -or $result.Groups[1].Value -ne 'PASS' -or $result.Groups[3].Value -ne '0') {
    Write-Output 'not ok 1 - production defense movement, weapon cache and continuation controls'
    Write-Output '# tests 1';Write-Output '# pass 0';Write-Output '# fail 1';Write-Output '# skipped 0';Write-Output '# cancelled 0'
    exit 1
}
Write-Output 'ok 1 - production defense movement, weapon cache and continuation controls'
Write-Output '# tests 1';Write-Output '# pass 1';Write-Output '# fail 0';Write-Output '# skipped 0';Write-Output '# cancelled 0'
