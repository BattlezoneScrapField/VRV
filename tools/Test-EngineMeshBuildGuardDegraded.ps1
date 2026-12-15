<# VRV-801/VRV-812: completion table with growth refused (initial 8 slots).
   A completed build the table cannot record is kept in the bounded journal,
   publishes its bit and is not rebuilt before every draw; a lost bit is
   repaired from the journal; a build that faults leaves no journal entry, so
   the next draw rebuilds the partly filled mesh; a recycled root's stale
   Completed record is overwritten by InProgress; eight concurrent readers of
   one degraded mesh still see exactly one build. #>
[CmdletBinding()]
param([string]$Preimage)
$ErrorActionPreference='Stop'
$params=@{FixtureDefine=@('VRV_MESHBUILD_TEST_GROWTH_FAIL','VRV_MESHBUILD_TEST_INITIAL_SLOTS=8');FixtureArgs='--degraded-only'}
if($Preimage){$params.Preimage=$Preimage}
& (Join-Path $PSScriptRoot 'Test-EngineMeshBuildGuard.ps1') @params
if($LASTEXITCODE){throw "Degraded-capacity oracle failed ($LASTEXITCODE)."}
