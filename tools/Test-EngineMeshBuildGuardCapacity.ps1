<# VRV-801: completion-table capacity exhaustion. Builds 16385 distinct roots
   (one past the old fixed 16384 table), faults a new root, and requires the
   growable table to rebuild it instead of trusting an unrecorded array. #>
[CmdletBinding()]
param([string]$Preimage)
$ErrorActionPreference='Stop'
$params=@{FixtureDefine='VRV_MESHBUILD_CAPACITY_TEST';FixtureArgs='--capacity-only'}
if($Preimage){$params.Preimage=$Preimage}
& (Join-Path $PSScriptRoot 'Test-EngineMeshBuildGuard.ps1') @params
if($LASTEXITCODE){throw "Capacity-exhaustion oracle failed ($LASTEXITCODE)."}
