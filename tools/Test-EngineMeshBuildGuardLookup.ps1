<# VRV-802/VRV-811: completion lookup cost per draw. Reports the occupancy
   actually reached next to the requested fill target (the table grows around
   70%, so a 95% target does not stay 95%), per-draw percentiles for the hot
   record and for a random working set, the no-record build+record path, table
   growth latency, probe-length clustering and memory, and concurrent first
   draws. #>
[CmdletBinding()]
param()
$ErrorActionPreference='Stop'
$out=& (Join-Path $PSScriptRoot 'Test-EngineMeshBuildGuard.ps1') -FixtureArgs '--measure-lookups' 2>&1
$out | Write-Output
if(-not ($out | Select-String -Quiet 'PASS: lookup cost measured')){throw 'Lookup cost measurement did not finish.'}
