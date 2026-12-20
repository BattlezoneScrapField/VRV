# VRV-815 (T-1112): oracle for Read-ProvenanceModules in Measure-VrvMission.ps1.
# Loads only that function from the script's AST, then reads fixture VRV.log
# files: paths with spaces, missing and truncated banners, banners bound to
# another process, a reused profile (old unbound banner) and a fresh one.
# Exit code 0 only when every check passes.
[CmdletBinding()]
param([string]$Script)
$ErrorActionPreference='Stop'
if(!$Script){$Script=Join-Path $PSScriptRoot 'Measure-VrvMission.ps1'}
$ast=[Management.Automation.Language.Parser]::ParseFile($Script,[ref]$null,[ref]$null)
$fn=$ast.Find({param($n) $n -is [Management.Automation.Language.FunctionDefinitionAst] -and $n.Name -eq 'Read-ProvenanceModules'},$true)
if(!$fn){Write-Host 'FAIL: Read-ProvenanceModules not found';exit 1}
. ([scriptblock]::Create($fn.Extent.Text))

$dir=Join-Path ([IO.Path]::GetTempPath()) ('vrv-prov-'+[guid]::NewGuid().ToString('N').Substring(0,8))
New-Item -ItemType Directory -Path $dir | Out-Null
$h1='695f883455dd2149a063393562c9451ed56eeba935bb436584747b36cf158eb3'
$h2='a'*64
$spaced='C:\Program Files (x86)\Steam\steamapps\workshop\content\624970\3820486276\VRV\missions\strategy02.dll'
function Banner([string]$path,[string]$hash,[string]$tail){"VRV provenance: version=0.5.1 build=0.5.1+native.x rev=x cfg=native arch=x86 module=$path sha256=$hash state=ok$tail"}
$failed=0;$checks=0
function Check([string]$name,[bool]$ok){$script:checks++;if(!$ok){$script:failed++;Write-Host "FAIL: $name"}}
function Log([string]$name,[string[]]$lines){$p=Join-Path $dir $name;[IO.File]::WriteAllLines($p,$lines);$p}
try {
    # 1. Path with spaces, bound to this pid.
    $r=@(Read-ProvenanceModules (Log 'spaced.log' @('other line',(Banner $spaced $h1 ' pid=4242'))) 4242 $false)
    Check 'spaced path read whole' ($r.Count -eq 1 -and $r[0].path -eq $spaced -and $r[0].leaf -eq 'strategy02.dll')
    Check 'hash upper-cased' ($r[0].sha256 -ceq $h1.ToUpperInvariant())
    Check 'source is pid' ($r[0].source -eq 'provenance-pid')
    # 2. Missing log and missing banner.
    Check 'missing log gives nothing' (@(Read-ProvenanceModules (Join-Path $dir 'none.log') 1 $true).Count -eq 0)
    Check 'no banner gives nothing' (@(Read-ProvenanceModules (Log 'empty.log' @('VRV: hello','Mission start')) 1 $true).Count -eq 0)
    # 3. Truncated banner (no hash, short hash, cut after the hash).
    $trunc=Log 'trunc.log' @(
        "VRV provenance: version=0.5.1 module=$spaced",
        "VRV provenance: version=0.5.1 module=$spaced sha256=1234",
        "VRV provenance: version=0.5.1 module=$spaced sha256=$h1")
    Check 'truncated banners rejected' (@(Read-ProvenanceModules $trunc 7 $true).Count -eq 0)
    # 4. Banner bound to another process (old run in a reused profile).
    $other=Log 'other.log' @((Banner $spaced $h2 ' pid=1111'))
    Check 'other pid rejected (fresh)' (@(Read-ProvenanceModules $other 2222 $true).Count -eq 0)
    Check 'other pid rejected (reused)' (@(Read-ProvenanceModules $other 2222 $false).Count -eq 0)
    # 5. Old unbound banner (pre-T-1112 build) in a reused profile: unverifiable.
    $old=Log 'old.log' @((Banner $spaced $h2 ''))
    Check 'unbound rejected for reused profile' (@(Read-ProvenanceModules $old 5 $false).Count -eq 0)
    $fresh=@(Read-ProvenanceModules $old 5 $true)
    Check 'unbound accepted for fresh profile' ($fresh.Count -eq 1 -and $fresh[0].source -eq 'provenance-fresh-profile')
    # 6. Old then fresh: an earlier run's banners and this run's; only this pid counts.
    $mixed=Log 'mixed.log' @((Banner $spaced $h2 ' pid=1111'),(Banner $spaced $h2 ''),(Banner $spaced $h1 ' pid=3333'),
        (Banner 'D:\g\VRV\missions\vrvprepare.dll' $h2 ' pid=3333'))
    $m=@(Read-ProvenanceModules $mixed 3333 $true)
    Check 'bound entries win over unbound' ($m.Count -eq 2 -and @($m | Where-Object source -ne 'provenance-pid').Count -eq 0)
    Check 'this run hash kept' (@($m | Where-Object { $_.leaf -eq 'strategy02.dll' -and $_.sha256 -eq $h1.ToUpperInvariant() }).Count -eq 1)
    Check 'wrong hash of old run not kept' (@($m | Where-Object { $_.sha256 -eq $h2.ToUpperInvariant() -and $_.leaf -eq 'strategy02.dll' }).Count -eq 0)
    # 7. Wrong module: a banner for another DLL is reported under its own leaf.
    $wm=@(Read-ProvenanceModules (Log 'wm.log' @((Banner 'D:\x\Instant.dll' $h1 ' pid=9'))) 9 $false)
    Check 'other module keeps its leaf' ($wm.Count -eq 1 -and $wm[0].leaf -eq 'Instant.dll')
    # 8. Trailing CR or spaces after the pid still bind.
    $cr=@(Read-ProvenanceModules (Log 'cr.log' @((Banner $spaced $h1 ' pid=77  '))) 77 $false)
    Check 'trailing blanks bind' ($cr.Count -eq 1)
    # 9. Banner not at line start (quoted in another message) is ignored.
    Check 'quoted banner ignored' (@(Read-ProvenanceModules (Log 'q.log' @(('note: '+(Banner $spaced $h1 ' pid=5')))) 5 $true).Count -eq 0)

    # ---- P0-01 (T-1114): the complete mission provenance acceptance decision ----
    # The decision is exercised, not only the parser: a run is accepted only
    # when the scenario mission DLL of the map's BZN is evidenced at the arm's
    # expected hash. Red-first: the pre-P0-01 tools accepted any one
    # recognized module.
    . (Join-Path $PSScriptRoot 'VrvMissionProvenance.ps1')
    $hM = 'a' * 64; $hA = 'b' * 64; $hOld = 'c' * 64
    $arm = @{ 'strategy02.dll' = $hM; 'vrvprepare.dll' = $hA }
    $th = { param($l, $s) @{ leaf = $l; sha256 = $s; pid = 4242; session = 'vr-this-profile' } }
    $prov = { param($l, $s, $src = 'provenance-pid', $p = 4242) $e = @{ leaf = $l; sha256 = $s; source = $src; session = 'vr-this-profile' }; if ($src -ne 'provenance-fresh-profile') { $e.pid = $p }; $e }
    $std = @{ MissionPid = 4242; Session = 'vr-this-profile' }

    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Toolhelp @((& $th 'strategy02.dll' $hM), (& $th 'vrvprepare.dll' $hA)) @std
    Check 'mission + auxiliary accepted' ($d.ok -and $d.code -eq 'OK')

    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Provenance @((& $prov 'strategy02.dll' $hM)) @std
    Check 'mission DLL from pid-bound provenance accepted' ($d.ok)

    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Toolhelp @((& $th 'vrvprepare.dll' $hA)) @std
    Check 'correct auxiliary without mission DLL rejected' (-not $d.ok -and $d.code -eq 'MISSION_DLL_MISSING')

    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Toolhelp @((& $th 'vrvprepare.dll' $hA), (& $th 'strategy02.dll' $hOld)) @std
    Check 'wrong mission DLL with correct auxiliary rejected' (-not $d.ok -and $d.code -eq 'WRONG_MISSION_HASH')

    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Toolhelp @((& $th 'strategy02.dll' $hM), (& $th 'vrvprepare.dll' $hOld)) @std
    Check 'stale candidate hash of auxiliary rejected' (-not $d.ok -and $d.code -eq 'STALE_ARM_HASH')

    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Toolhelp @((& $th 'vrvprepare.dll' $hA)) -EnumerationComplete $false @std
    Check 'partial module enumeration alone rejected' (-not $d.ok -and $d.code -eq 'MISSION_DLL_MISSING')

    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Toolhelp @((& $th 'vrvprepare.dll' $hA)) -EnumerationComplete $false -Provenance @((& $prov 'strategy02.dll' $hM)) @std
    Check 'partial enumeration + mission provenance accepted' ($d.ok)

    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Provenance @(
        (& $prov 'strategy02.dll' $hM), (& $prov 'strategy02.dll' $hOld)) @std
    Check 'conflicting provenance records rejected' (-not $d.ok -and $d.code -eq 'PROVENANCE_CONFLICT')

    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Toolhelp @((& $th 'strategy02.dll' $hM)) -Provenance @((& $prov 'strategy02.dll' $hOld)) @std
    Check 'toolhelp and provenance conflict rejected' (-not $d.ok -and $d.code -eq 'PROVENANCE_CONFLICT')

    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Provenance @(
        (& $prov 'strategy02.dll' $hM), (& $prov 'strategy02.dll' $hM)) @std
    Check 'multiple identical records for one module accepted and counted' ($d.ok -and $d.identicalDuplicates -eq 1)

    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Provenance @((& $prov 'strategy02.dll' $hM 'provenance-pid' 1111)) @std
    Check 'pid mismatch rejected' (-not $d.ok -and $d.code -eq 'PID_MISMATCH')

    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Toolhelp @(@{ leaf = 'strategy02.dll'; sha256 = $hM; pid = 4242; session = 'other-profile' }) @std
    Check 'session mismatch rejected' (-not $d.ok -and $d.code -eq 'SESSION_MISMATCH')

    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Provenance @((& $prov 'strategy02.dll' $hM 'provenance-fresh-profile')) -FreshProfile $true -Session 'vr-this-profile'
    Check 'legacy provenance accepted in a genuinely fresh profile' ($d.ok)

    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Provenance @((& $prov 'strategy02.dll' $hM 'provenance-fresh-profile')) -FreshProfile $false -Session 'vr-this-profile'
    Check 'legacy provenance rejected in a reused profile' (-not $d.ok -and $d.code -eq 'NOT_FRESH_PROFILE')
    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Provenance @(@{ leaf = 'strategy02.dll'; sha256 = $hM; source = 'provenance-fresh-profile'; pid = 4242; session = 'vr-this-profile' }) -FreshProfile $true -Session 'vr-this-profile'
    Check 'fresh-profile provenance with a positive foreign pid but no mission pid rejected' (-not $d.ok -and $d.code -eq 'MISSION_PID_MISSING')
    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Provenance @(@{ leaf = 'strategy02.dll'; sha256 = $hM; source = 'provenance-foreign'; pid = 9999; session = 'vr-this-profile' }) -MissionPid 4242 -Session 'vr-this-profile'
    Check 'foreign-process provenance record rejected' (-not $d.ok -and $d.code -eq 'PID_MISMATCH')

    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Toolhelp @((& $th 'strategy02.dll' $hM)) -Completed $false @std
    Check 'incomplete capture rejected' (-not $d.ok -and $d.code -eq 'CAPTURE_INCOMPLETE')

    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Toolhelp @((& $th 'strategy02.dll' $hM)) -ExpectedMap 'chilli.bzn' -LoadedMap 'st_dunes.bzn' @std
    Check 'loaded map differing from the scenario rejected' (-not $d.ok -and $d.code -eq 'SCENARIO_MAP_MISMATCH')

    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Toolhelp @((& $th 'strategy02.dll' $hM)) -ExpectedMap 'quarry.bzn' @std
    Check 'unverified loaded map rejected' (-not $d.ok -and $d.code -eq 'SCENARIO_MAP_UNVERIFIED')

    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Toolhelp @((& $th 'strategy02.dll' $hM)) -ExpectedMap 'quarry.bzn' -LoadedMap 'Quarry.bzn' @std
    Check 'loaded map matched case-insensitively' ($d.ok)

    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Toolhelp @((& $th 'strategy02.dll' $hM)) -CaptureComplete $false @std
    Check 'incomplete timing capture rejected' (-not $d.ok -and $d.code -eq 'CAPTURE_INCOMPLETE')

    $d = Get-MissionProvenanceDecision -MapDll 'unknown.dll' -ArmHashes $arm -Toolhelp @((& $th 'strategy02.dll' $hM)) @std
    Check 'unknown map mission DLL rejected' (-not $d.ok -and $d.code -eq 'MAP_DLL_UNKNOWN')

    $d = Get-MissionProvenanceDecision -MapDll 'instant.dll' -ArmHashes $arm -Toolhelp @((& $th 'strategy02.dll' $hM)) @std
    Check 'instant map needs instant.dll not strategy02' (-not $d.ok -and $d.code -eq 'ARM_HASH_MISSING')

    $d = Get-MissionProvenanceDecision -MapDll 'instant.dll' -ArmHashes @{ 'strategy02.dll' = $hM; 'instant.dll' = $hA; 'vrvprepare.dll' = $hOld } -Toolhelp @((& $th 'instant.dll' $hA), (& $th 'vrvprepare.dll' $hOld)) @std
    Check 'instant map accepts instant.dll arm' ($d.ok)

    # Wave III audit: missing session/PID information, unexpected process
    # records, source completeness and duplicate/conflict rules.
    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Toolhelp @(@{ leaf = 'strategy02.dll'; sha256 = $hM; session = 'vr-this-profile' }) @std
    Check 'Toolhelp record without pid rejected' (-not $d.ok -and $d.code -eq 'TOOLHELP_PID_MISSING')
    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Toolhelp @(@{ leaf = 'strategy02.dll'; sha256 = $hM; pid = 9999; session = 'vr-this-profile' }) @std
    Check 'Toolhelp record from unexpected process rejected' (-not $d.ok -and $d.code -eq 'PID_MISMATCH')
    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Toolhelp @(@{ leaf = 'strategy02.dll'; sha256 = $hM; pid = 4242 }) @std
    Check 'Toolhelp record without session rejected' (-not $d.ok -and $d.code -eq 'TOOLHELP_SESSION_MISSING')
    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Toolhelp @(@{ leaf = 'strategy02.dll'; sha256 = 'not-a-sha'; pid = 4242; session = 'vr-this-profile' }) @std
    Check 'Toolhelp record with malformed hash rejected' (-not $d.ok -and $d.code -eq 'EVIDENCE_MALFORMED')
    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Provenance @(@{ leaf = 'strategy02.dll'; sha256 = $hM; source = 'provenance-pid'; session = 'vr-this-profile' }) @std
    Check 'pid-bound provenance without pid rejected' (-not $d.ok -and $d.code -eq 'PROVENANCE_PID_MISSING')
    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Provenance @(@{ leaf = 'strategy02.dll'; sha256 = $hM; source = 'provenance-pid'; pid = 4242 }) @std
    Check 'provenance without session rejected' (-not $d.ok -and $d.code -eq 'PROVENANCE_SESSION_MISSING')
    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Provenance @(@{ leaf = 'strategy02.dll'; sha256 = $hM; source = 'provenance-pid'; pid = 4242; session = 'other-profile' }) @std
    Check 'provenance session mismatch rejected' (-not $d.ok -and $d.code -eq 'SESSION_MISMATCH')
    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Provenance @(@{ leaf = 'strategy02.dll'; sha256 = $hM; source = 'mystery'; pid = 4242; session = 'vr-this-profile' }) @std
    Check 'unknown evidence source rejected' (-not $d.ok -and $d.code -eq 'EVIDENCE_SOURCE_UNKNOWN')
    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Provenance @((& $prov 'strategy02.dll' $hM)) -Session 'vr-this-profile'
    Check 'pid-bound provenance without expected mission pid rejected' (-not $d.ok -and $d.code -eq 'MISSION_PID_MISSING')
    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes @{ 'strategy02.dll' = 'bad'; 'vrvprepare.dll' = $hA } -Toolhelp @((& $th 'strategy02.dll' $hM)) @std
    Check 'malformed arm hash rejected' (-not $d.ok -and $d.code -eq 'ARM_HASH_MALFORMED')
    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Toolhelp @((& $th 'strategy02.dll' $hM)) -Provenance @((& $prov 'strategy02.dll' $hM)) @std
    Check 'identical Toolhelp + provenance evidence accepted and deduplicated' ($d.ok -and $d.identicalDuplicates -eq 1)

    # P0-03 scenario identity: the map the engine actually loaded must be the
    # requested one (T-1112 'chilli.bzn' PLAY NOW runs loaded four other maps).
    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Toolhelp @((& $th 'strategy02.dll' $hM)) -ExpectedMap 'quarry.bzn' -LoadedMap 'quarry.bzn' @std
    Check 'loaded map matching the requested map accepted' ($d.ok)
    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Toolhelp @((& $th 'strategy02.dll' $hM)) -ExpectedMap 'chilli.bzn' -LoadedMap 'st_dunes.bzn' @std
    Check 'loaded map mismatch rejected' (-not $d.ok -and $d.code -eq 'SCENARIO_MAP_MISMATCH')
    $d = Get-MissionProvenanceDecision -MapDll 'strategy02.dll' -ArmHashes $arm -Toolhelp @((& $th 'strategy02.dll' $hM)) -ExpectedMap 'quarry.bzn' -LoadedMap '' @std
    Check 'missing loaded map evidence rejected' (-not $d.ok -and $d.code -eq 'SCENARIO_MAP_UNVERIFIED')

    # Wave VIII review: the reader keeps a foreign-pid banner as foreign
    # evidence, and a banner with trailing text after pid= is not accepted as
    # unbound fresh-profile evidence.
    $fLog = Join-Path $dir 'foreign-record.log'
    $hMlower = $hM.ToLowerInvariant()
    [IO.File]::WriteAllLines($fLog, @(
        "VRV provenance: version=0.5.2 build=0.5.2 module=C:/VRV/missions/strategy02.dll sha256=$hMlower status=LOADED_BUILD_MATCH pid=9999",
        "VRV provenance: version=0.5.2 build=0.5.2 module=C:/VRV/missions/strategy02.dll sha256=$hMlower status=LOADED_BUILD_MATCH pid=4242 trailing"))
    $fr = @(Read-VrvProvenanceRecords -LogPath $fLog -ProcessId 4242 -FreshProfile $true -Session 'vr-this-profile')
    Check 'reader keeps foreign-pid banner as foreign evidence' ($fr.Count -eq 1 -and $fr[0].source -eq 'provenance-foreign' -and $fr[0].pid -eq 9999)
    Check 'reader rejects malformed trailing pid= as unbound' (@(Read-VrvProvenanceRecords -LogPath (Log 'malformedpid.log' @("VRV provenance: version=0.5.2 build=0.5.2 module=C:/VRV/missions/strategy02.dll sha256=$hMlower status=LOADED_BUILD_MATCH pid=4242 trailing")) -ProcessId 4242 -FreshProfile $true -Session 'vr-this-profile').Count -eq 0)

    $bzn = Join-Path $dir 'strategy.bzn'
    [IO.File]::WriteAllBytes($bzn, [byte[]](@(0, 0, 0, 2, 1, 0, 14, 2, 14, 0) + [Text.Encoding]::ASCII.GetBytes('strategy02.dll')))
    Check 'bzn mission dll read' ((Get-BznMissionDll $bzn) -ceq 'strategy02.dll')
    $empty = Join-Path $dir 'nodll.bzn'
    [IO.File]::WriteAllText($empty, 'VRV catalogue marker only')
    Check 'bzn without a dll name gives null' ($null -eq (Get-BznMissionDll $empty))

    $mtext = [IO.File]::ReadAllText($Script)
    Check 'Measure-VrvMission uses the complete decision' ($mtext -match 'Get-MissionProvenanceDecision' -and $mtext -match 'Get-BznMissionDll' -and $mtext -notmatch 'Could not verify the loaded mission DLL')
    $ltext = [IO.File]::ReadAllText((Join-Path $PSScriptRoot 'Measure-Map-Perf.ps1'))
    Check 'Measure-Map-Perf uses the complete decision + scenario map' ($ltext -match 'Get-MissionProvenanceDecision' -and $ltext -match 'ExpectedMap' -and $ltext -match 'Read-VrvProvenanceRecords')
} finally {
    Remove-Item -LiteralPath $dir -Recurse -Force -ErrorAction SilentlyContinue
}
if($failed){Write-Host "FAIL: $failed of $checks provenance checks";exit 1}
Write-Host "PASS: $checks provenance checks"
exit 0
