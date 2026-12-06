<#
.SYNOPSIS
Regression test suite for tools/Compare-VrvLiveSessions.ps1 (P0-02 Audit VI).
Verifies historical Wireless VRV & Native logs, current Frame: format with
objIdx + excl(ms), independent Escape vs zero-turn classification, Unknown-state
handling, strict CSV schema validation, and acceptance-vs-diagnostic A/B gates.
#>
$ErrorActionPreference = 'Stop'
$script = Join-Path $PSScriptRoot 'Compare-VrvLiveSessions.ps1'
$fixturesDir = Join-Path $PSScriptRoot 'tests\fixtures'
$histVrv = Join-Path $fixturesDir 'historical-vrv-wireless.log'
$histNat = Join-Path $fixturesDir 'historical-native-wireless.log'

$script:checks = 0
function Check([bool]$Cond, [string]$Why) {
    $script:checks++
    if (-not $Cond) {
        throw "FAIL Test-CompareLiveSessions: $Why"
    }
}

function Invoke-Compare([string[]]$ArgList) {
    $out = & powershell.exe -NoProfile -ExecutionPolicy Bypass -File $script @ArgList 2>&1
    $code = $LASTEXITCODE
    $text = ($out | Out-String).Trim()
    return [pscustomobject]@{ ExitCode = $code; Text = $text }
}

$tmp = Join-Path ([IO.Path]::GetTempPath()) ("VRV-compare-test-" + [guid]::NewGuid().ToString('N').Substring(0,8))
New-Item -ItemType Directory -Force -Path $tmp | Out-Null

try {
    # -------------------------------------------------------------------------
    # 1. Historical VRV.log regression fixture (exact Audit VI ground truth!)
    #    47 VRV Frame records, 29 zero-turn, Gameplay median 264.5 ms, Escape median 348 ms
    # -------------------------------------------------------------------------
    Check (Test-Path -LiteralPath $histVrv -PathType Leaf) 'historical VRV fixture exists'
    Check (Test-Path -LiteralPath $histNat -PathType Leaf) 'historical native fixture exists'

    $rHist = Invoke-Compare @('-CandidateLog', $histVrv, '-Json')
    Check ($rHist.ExitCode -eq 0) "historical VRV run exits 0 (got $($rHist.ExitCode))"
    $jHist = $rHist.Text | ConvertFrom-Json
    Check ($jHist.Verdict -eq 'DIAGNOSTIC_ONLY') 'single historical log is DIAGNOSTIC_ONLY'
    Check ($jHist.Candidate.SlowFrameLog.ThresholdFilteredOnly -eq $true) 'marked threshold-filtered only'
    Check ($jHist.Candidate.SlowFrameLog.Total.Count -eq 47) "historical total=47 (got $($jHist.Candidate.SlowFrameLog.Total.Count))"
    Check ($jHist.Candidate.SlowFrameLog.ByOrigin.VRV.Count -eq 47) 'historical VRV origin count=47'
    Check ($jHist.Candidate.SlowFrameLog.ByOrigin.VrvLegacy -eq 47) 'historical legacy format count=47'
    Check ($jHist.Candidate.SlowFrameLog.ByOrigin.Native.Count -eq 0) 'historical native origin count=0'
    Check ($jHist.Candidate.SlowFrameLog.ZeroTurn.Count -eq 29) "historical zero-turn=29 (got $($jHist.Candidate.SlowFrameLog.ZeroTurn.Count))"
    Check ($jHist.Candidate.SlowFrameLog.ByState.Gameplay.Count -eq 18) "historical gameplay count=18 (got $($jHist.Candidate.SlowFrameLog.ByState.Gameplay.Count))"
    Check ($jHist.Candidate.SlowFrameLog.ByState.Gameplay.MedianMs -eq 264.5) "historical gameplay median=264.5 (got $($jHist.Candidate.SlowFrameLog.ByState.Gameplay.MedianMs))"
    Check ($jHist.Candidate.SlowFrameLog.ByState.Escape.Count -eq 29) "historical escape count=29 (got $($jHist.Candidate.SlowFrameLog.ByState.Escape.Count))"
    Check ($jHist.Candidate.SlowFrameLog.ByState.Escape.MedianMs -eq 348) "historical escape median=348 (got $($jHist.Candidate.SlowFrameLog.ByState.Escape.MedianMs))"
    Check ($jHist.Candidate.SlowFrameLog.ByState.Unknown.Count -eq 0) 'historical unknown count=0'
    Check ($jHist.Candidate.Metadata.Map -eq 'Wireless.bzn') 'historical map extracted'

    # Paired VRV + Native historical log verifies Native vs VRV origin separation
    $rPair = Invoke-Compare @('-CandidateLog', $histVrv, '-CandidateNativeLog', $histNat, '-Json')
    Check ($rPair.ExitCode -eq 0) 'paired historical VRV+Native exits 0'
    $jPair = $rPair.Text | ConvertFrom-Json
    Check ($jPair.Candidate.SlowFrameLog.ByOrigin.VRV.Count -eq 47) 'paired VRV count=47'
    Check ($jPair.Candidate.SlowFrameLog.ByOrigin.Native.Count -gt 0) "paired Native count > 0 (got $($jPair.Candidate.SlowFrameLog.ByOrigin.Native.Count))"
    Check ($jPair.Candidate.Metadata.Msaa -eq 1) 'native MSAA extracted'
    Check ($jPair.Candidate.Metadata.Resolution -eq '1914x1055') 'native resolution extracted'

    # -------------------------------------------------------------------------
    # 2. Current Frame: format (objIdx + excl(ms)), zero-turn during gameplay
    #    (NOT Escape!), and Unknown-state truncated snippet
    # -------------------------------------------------------------------------
    $curLog = Join-Path $tmp 'current-vrv.log'
    @(
        "Frame: 210 ms, 0 turn(s), the DLL's own 0 ms in 0 call(s) (max 0 ms), the UI tick 0 ms, world 0, 50 object(s)"
        "VRV provenance: version=0.4.9b build=0.4.9b+native.abc-clean.20261206T160000Z rev=abc cfg=native arch=x86 module=C:\Games\Strategy02.dll sha256=0112bbd16a0328ec567a42207a8f6b8d5c1b6b508841a36db356bf7904d1fc61 status=LOADED_BUILD_MATCH loaded=LOADED_MODULE_MATCH manifest=MANIFEST_VALID deploy=DEPLOY_MATCH"
        "Instant Action: these settings are remembered for the screen (vrv_instant_values.cfg): map whiteassnow.bzn (launch), difficulty 2, forces 0/0"
        "Native HUD: jet and shield bands by the game's ring, target view at 1516 740, 211 x 116, in a 1920 x 1080 window; UI scale 2.00 (launch.ini 2.00, gameuiscale 0)"
        "LOD models: 857 classes, 245 models, drawn at every detail setting"
        "Killfeed settings: master=1 service=1 humanAI=1 aiAI=1 network=0 trace=0"
        "Native runtime cache: HIT (5755 files reused, 96.7 MB cached)"
        "VRV 0.4.9b: mission DLL active"
        # Zero-turn frame while NOT in Escape -> MUST count as Gameplay AND ZeroTurn, NOT Escape!
        "Frame: 315 ms, 0 turn(s), the DLL's own 1 ms in 0 call(s) (max 0 ms), the UI tick 2 ms, world 0, 120 object(s), objIdx hit=400 build=2 inv=1 | excl(ms): dll=1.0 msn=0.5 nav=0.2 rig=0.0 prep=0.3 hook=0.1 vfs=0.0 presWait=5.0 unattr=307.9 ovlp=0.0"
        "Frame: 285 ms, 8 turn(s), the DLL's own 4 ms in 8 call(s) (max 1 ms), the UI tick 3 ms, world 0, 122 object(s), objIdx hit=500 build=1 inv=0 | excl(ms): dll=4.0 msn=2.0 nav=0.8 rig=0.1 prep=0.5 hook=0.2 vfs=0.0 presWait=3.0 unattr=274.4 ovlp=0.0"
        "Escape: enter (landing 1, tab 0, custom -1, entered 1)"
        "Frame: 410 ms, 0 turn(s), the DLL's own 0 ms in 0 call(s) (max 0 ms), the UI tick 0 ms, world 0, 122 object(s), objIdx hit=500 build=1 inv=0 | excl(ms): dll=0.0 msn=0.0 nav=0.0 rig=0.0 prep=0.0 hook=0.0 vfs=0.0 presWait=2.0 unattr=408.0 ovlp=0.0"
        "Escape: leave (entered 0, page 0, custom 1)"
    ) | Set-Content -LiteralPath $curLog -Encoding UTF8

    $rCur = Invoke-Compare @('-CandidateLog', $curLog, '-Json')
    Check ($rCur.ExitCode -eq 0) 'current log run exits 0'
    $jCur = $rCur.Text | ConvertFrom-Json
    Check ($jCur.Candidate.SlowFrameLog.Total.Count -eq 4) 'current log total=4'
    Check ($jCur.Candidate.SlowFrameLog.ByOrigin.VrvLegacy -eq 1) 'current log legacy=1'
    Check ($jCur.Candidate.SlowFrameLog.ByOrigin.VrvCurrent -eq 3) 'current log current=3'
    Check ($jCur.Candidate.SlowFrameLog.ByState.Unknown.Count -eq 1) 'frame before mission header is Unknown state'
    Check ($jCur.Candidate.SlowFrameLog.ByState.Gameplay.Count -eq 2) 'zero-turn gameplay frame stays Gameplay (not Escape!)'
    Check ($jCur.Candidate.SlowFrameLog.ByState.Escape.Count -eq 1) 'only post-Escape-enter frame is Escape'
    Check ($jCur.Candidate.SlowFrameLog.ZeroTurn.Count -eq 3) 'zero-turn count=3 (unknown + gameplay + escape)'
    Check ($jCur.Candidate.SlowFrameLog.AttributionExclMs.unattr.Count -eq 3) 'attribution excl(ms) buckets parsed'
    Check ($jCur.Candidate.SlowFrameLog.AttributionExclMs.unattr.MedianMs -eq 307.9) 'attribution unattr median=307.9'
    Check ($jCur.Candidate.Provenance.Valid -eq $true) 'provenance validated'

    # -------------------------------------------------------------------------
    # 3. Strict CSV validation: malformed, missing col, non-numeric, non-monotonic,
    #    empty CSV -> MUST reject with exit code 2 (never silently report zero!)
    # -------------------------------------------------------------------------
    $validCsvA = Join-Path $tmp 'valid-a.csv'
    $csvRowsA = @('elapsed_us,frame_us,present_us')
    for ($i = 1; $i -le 120; $i++) { $csvRowsA += "$($i * 10000),10000,1200" }
    $csvRowsA | Set-Content -LiteralPath $validCsvA -Encoding ASCII

    $validCsvB = Join-Path $tmp 'valid-b.csv'
    $csvRowsB = @('elapsed_us,frame_us,present_us')
    for ($i = 1; $i -le 120; $i++) { $csvRowsB += "$($i * 10000),10000,1500" }
    $csvRowsB | Set-Content -LiteralPath $validCsvB -Encoding ASCII

    $badSchemaCsv = Join-Path $tmp 'bad-schema.csv'
    @('elapsed_us,frame_ms,present_us', '10000,10,1') | Set-Content -LiteralPath $badSchemaCsv -Encoding ASCII
    $rBad1 = Invoke-Compare @('-CandidateLog', $curLog, '-CandidateCsv', $badSchemaCsv, '-Json')
    Check ($rBad1.ExitCode -eq 2) "malformed CSV schema exits 2 (got $($rBad1.ExitCode))"
    Check (($rBad1.Text | ConvertFrom-Json).Verdict -eq 'REJECTED_MALFORMED') 'malformed CSV schema verdict=REJECTED_MALFORMED'

    $badNumCsv = Join-Path $tmp 'bad-num.csv'
    @('elapsed_us,frame_us,present_us', '10000,NaN,500') | Set-Content -LiteralPath $badNumCsv -Encoding ASCII
    $rBad2 = Invoke-Compare @('-CandidateLog', $curLog, '-CandidateCsv', $badNumCsv, '-Json')
    Check ($rBad2.ExitCode -eq 2) 'NaN numeric CSV exits 2'

    $badMonoCsv = Join-Path $tmp 'bad-mono.csv'
    @('elapsed_us,frame_us,present_us', '20000,10000,500', '10000,10000,500') | Set-Content -LiteralPath $badMonoCsv -Encoding ASCII
    $rBad3 = Invoke-Compare @('-CandidateLog', $curLog, '-CandidateCsv', $badMonoCsv, '-Json')
    Check ($rBad3.ExitCode -eq 2) 'non-monotonic elapsed_us exits 2'

    $emptyCsv = Join-Path $tmp 'empty.csv'
    @('elapsed_us,frame_us,present_us') | Set-Content -LiteralPath $emptyCsv -Encoding ASCII
    $rBad4 = Invoke-Compare @('-CandidateLog', $curLog, '-CandidateCsv', $emptyCsv, '-Json')
    Check ($rBad4.ExitCode -eq 2) 'header-only CSV exits 2'

    # -------------------------------------------------------------------------
    # 4. Acceptance-grade A/B comparison gates vs Diagnostic-only
    # -------------------------------------------------------------------------
    # 4a. Fully matching A/B passes Acceptance!
    $rPass = Invoke-Compare @(
        '-CandidateLog', $curLog, '-CandidateCsv', $validCsvA, '-CandidateScenario', 'warm-idle',
        '-BaselineLog',  $curLog, '-BaselineCsv',  $validCsvB, '-BaselineScenario',  'warm-idle',
        '-Mode', 'Acceptance', '-Json'
    )
    Check ($rPass.ExitCode -eq 0) "valid matched A/B acceptance exits 0 (got $($rPass.ExitCode): $($rPass.Text))"
    $jPass = $rPass.Text | ConvertFrom-Json
    Check ($jPass.Verdict -eq 'ACCEPTANCE_VERIFIED' -and $jPass.ComparisonGrade -eq 'ACCEPTANCE') 'matched A/B verdict=ACCEPTANCE_VERIFIED'

    # 4b. Missing build identity (historical log without provenance) blocks Acceptance!
    $rNoProv = Invoke-Compare @(
        '-CandidateLog', $curLog,  '-CandidateCsv', $validCsvA, '-CandidateScenario', 'warm-idle',
        '-BaselineLog',  $histVrv, '-BaselineCsv',  $validCsvB, '-BaselineScenario',  'warm-idle',
        '-Mode', 'Acceptance', '-Json'
    )
    Check ($rNoProv.ExitCode -eq 3) 'missing provenance blocks acceptance (exit 3)'
    $jNoProv = $rNoProv.Text | ConvertFrom-Json
    Check ($jNoProv.Verdict -eq 'ACCEPTANCE_BLOCKED') 'missing provenance verdict=ACCEPTANCE_BLOCKED'

    # 4c. Wrong expected build identity blocks Acceptance!
    $rWrongBuild = Invoke-Compare @(
        '-CandidateLog', $curLog, '-CandidateCsv', $validCsvA, '-CandidateScenario', 'warm-idle', '-ExpectedCandidateBuildId', 'wrong-build',
        '-BaselineLog',  $curLog, '-BaselineCsv',  $validCsvB, '-BaselineScenario',  'warm-idle',
        '-Mode', 'Acceptance', '-Json'
    )
    Check ($rWrongBuild.ExitCode -eq 3) 'wrong expected build ID blocks acceptance'

    # 4d. Material capture duration mismatch blocks Acceptance!
    $longCsv = Join-Path $tmp 'long.csv'
    $longRows = @('elapsed_us,frame_us,present_us')
    for ($i = 1; $i -le 1000; $i++) { $longRows += "$($i * 10000),10000,1200" } # 10s vs 1.2s
    $longRows | Set-Content -LiteralPath $longCsv -Encoding ASCII
    $rDur = Invoke-Compare @(
        '-CandidateLog', $curLog, '-CandidateCsv', $longCsv,   '-CandidateScenario', 'warm-idle',
        '-BaselineLog',  $curLog, '-BaselineCsv',  $validCsvB, '-BaselineScenario',  'warm-idle',
        '-Mode', 'Acceptance', '-Json'
    )
    Check ($rDur.ExitCode -eq 3) 'capture duration mismatch blocks acceptance'

    # 4e. Map mismatch blocks Acceptance!
    $rMap = Invoke-Compare @(
        '-CandidateLog', $curLog, '-CandidateCsv', $validCsvA, '-CandidateMap', 'chilli.bzn',      '-CandidateScenario', 'warm-idle',
        '-BaselineLog',  $curLog, '-BaselineCsv',  $validCsvB, '-BaselineMap',  'whiteassnow.bzn', '-BaselineScenario',  'warm-idle',
        '-Mode', 'Acceptance', '-Json'
    )
    Check ($rMap.ExitCode -eq 3) 'map mismatch blocks acceptance'

    # 4f. Graphics mismatch blocks Acceptance!
    $rGfx = Invoke-Compare @(
        '-CandidateLog', $curLog, '-CandidateCsv', $validCsvA, '-CandidateGraphics', 'res=1920x1080;msaa=4', '-CandidateScenario', 'warm-idle',
        '-BaselineLog',  $curLog, '-BaselineCsv',  $validCsvB, '-BaselineGraphics',  'res=1920x1080;msaa=1', '-BaselineScenario',  'warm-idle',
        '-Mode', 'Acceptance', '-Json'
    )
    Check ($rGfx.ExitCode -eq 3) 'graphics mismatch blocks acceptance'

    # 4g. Scenario mismatch blocks Acceptance!
    $rScen = Invoke-Compare @(
        '-CandidateLog', $curLog, '-CandidateCsv', $validCsvA, '-CandidateScenario', 'warm-construction',
        '-BaselineLog',  $curLog, '-BaselineCsv',  $validCsvB, '-BaselineScenario',  'warm-idle',
        '-Mode', 'Acceptance', '-Json'
    )
    Check ($rScen.ExitCode -eq 3) 'scenario mismatch blocks acceptance'

    # 4h. Missing CSV blocks Acceptance (and in Auto mode downgrades cleanly to DIAGNOSTIC_ONLY, never ACCEPTANCE)!
    $rNoCsvAcc = Invoke-Compare @(
        '-CandidateLog', $curLog, '-CandidateScenario', 'warm-idle',
        '-BaselineLog',  $curLog, '-BaselineScenario',  'warm-idle',
        '-Mode', 'Acceptance', '-Json'
    )
    Check ($rNoCsvAcc.ExitCode -eq 3) 'missing CSV blocks Acceptance mode'
    $rNoCsvAuto = Invoke-Compare @(
        '-CandidateLog', $curLog, '-CandidateScenario', 'warm-idle',
        '-BaselineLog',  $curLog, '-BaselineScenario',  'warm-idle',
        '-Mode', 'Auto', '-Json'
    )
    Check ($rNoCsvAuto.ExitCode -eq 0) 'missing CSV in Auto mode exits 0 as DIAGNOSTIC_ONLY'
    $jAuto = $rNoCsvAuto.Text | ConvertFrom-Json
    Check ($jAuto.Verdict -eq 'DIAGNOSTIC_ONLY' -and $jAuto.ComparisonGrade -eq 'DIAGNOSTIC_ONLY') 'Auto mode without CSV emits DIAGNOSTIC_ONLY, never acceptance verdict'

    Write-Host "PASS Test-CompareLiveSessions ($($script:checks) checks)"
} finally {
    Remove-Item -LiteralPath $tmp -Recurse -Force -ErrorAction SilentlyContinue
}
