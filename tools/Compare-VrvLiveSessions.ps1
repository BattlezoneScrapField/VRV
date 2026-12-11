<#
.SYNOPSIS
P0-02 (Recursive Audit VI): Offline analysis and A/B comparison tool for
owner-run live VRV performance captures (VRV.log + native Battlezone*.log +
VRV-performance-*.csv / DXGI-frames.csv + optional Measure-VrvMission report JSON).

.DESCRIPTION
Read-only analysis and comparison of live owner-run sessions without launching
battlezone2.exe. Strictly separates:
  - Threshold-filtered slow-frame log records (VRV legacy/current `Frame:` lines
    and native `Program took Nms for 1.0f render cycle` warnings) — NEVER
    represented as a complete FPS distribution.
  - Complete DXGI/Present CSV frame distributions (`elapsed_us,frame_us,present_us`)
    with strict schema and numeric validation; malformed or incomplete CSVs are
    explicitly rejected instead of silently returning zero.
  - Diagnostic comparisons vs acceptance-grade A/B verdicts: an accepted A/B
    verdict is ONLY emitted when both sessions have valid CSVs, verified build
    provenance (`LOADED_BUILD_MATCH`), matched capture duration, matched map,
    matched graphics settings, and matched scenarios.

Exit codes:
  0 - Success (Diagnostic or Acceptance verdict emitted cleanly)
  2 - Malformed or incomplete input (invalid CSV, unreadable log, invalid JSON)
  3 - Acceptance-grade comparison blocked (`-Mode Acceptance` with failed gate)
#>
[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)][string]$CandidateLog,
    [string]$CandidateNativeLog,
    [string]$CandidateCsv,
    [string]$CandidateReport,
    [string]$CandidateMap,
    [string]$CandidateGraphics,
    [string]$CandidateScenario,
    [string]$ExpectedCandidateBuildId,

    [string]$BaselineLog,
    [string]$BaselineNativeLog,
    [string]$BaselineCsv,
    [string]$BaselineReport,
    [string]$BaselineMap,
    [string]$BaselineGraphics,
    [string]$BaselineScenario,
    [string]$ExpectedBaselineBuildId,

    [ValidateSet('Auto', 'Diagnostic', 'Acceptance')]
    [string]$Mode = 'Auto',
    [double]$MaxDurationDiffPercent = 10.0,
    [double]$MaxDurationDiffSeconds = 5.0,
    [int]$MinAcceptanceSamples = 10,
    [switch]$Json
)

$ErrorActionPreference = 'Stop'
$InvariantCulture = [Globalization.CultureInfo]::InvariantCulture

function Get-Percentile([double[]]$Sorted, [double]$P) {
    if (-not $Sorted -or $Sorted.Count -eq 0) { return $null }
    $idx = [Math]::Max(0, [Math]::Min($Sorted.Count - 1, [int][Math]::Ceiling($Sorted.Count * $P) - 1))
    return [Math]::Round($Sorted[$idx], 2)
}

function Get-Median([double[]]$Values) {
    if (-not $Values -or $Values.Count -eq 0) { return $null }
    $sorted = [double[]]@($Values)
    [Array]::Sort($sorted)
    $n = $sorted.Count
    $mid = [int][Math]::Floor($n / 2)
    if (($n % 2) -eq 1) {
        return [Math]::Round($sorted[$mid], 2)
    }
    return [Math]::Round(($sorted[$mid - 1] + $sorted[$mid]) / 2.0, 2)
}

function Summarize-Durations([double[]]$Values) {
    if (-not $Values -or $Values.Count -eq 0) {
        return [ordered]@{
            Count    = 0
            MinMs    = $null
            MedianMs = $null
            MaxMs    = $null
        }
    }
    $sorted = [double[]]@($Values)
    [Array]::Sort($sorted)
    return [ordered]@{
        Count    = $sorted.Count
        MinMs    = [Math]::Round($sorted[0], 2)
        MedianMs = Get-Median $sorted
        MaxMs    = [Math]::Round($sorted[-1], 2)
    }
}

function Parse-StrictNonNegDouble([string]$Token, [ref]$OutVal) {
    if ($null -eq $Token) { return $false }
    $t = $Token.Trim()
    if ($t.Length -eq 0) { return $false }
    if ($t -notmatch '^\d+(?:\.\d+)?$') { return $false }
    $val = 0.0
    if (-not [double]::TryParse($t, [Globalization.NumberStyles]::Float, $InvariantCulture, [ref]$val)) { return $false }
    if ([double]::IsNaN($val) -or [double]::IsInfinity($val) -or $val -lt 0.0) { return $false }
    $OutVal.Value = $val
    return $true
}

function Analyze-Csv([string]$Path) {
    if (-not $Path) {
        return [ordered]@{
            Supplied = $false
            Valid    = $false
            Path     = $null
            Errors   = @('csv_not_supplied')
            Samples  = 0
        }
    }
    if (-not (Test-Path -LiteralPath $Path -PathType Leaf)) {
        return [ordered]@{
            Supplied = $true
            Valid    = $false
            Path     = $Path
            Errors   = @("csv_file_missing: $Path")
            Samples  = 0
        }
    }

    $rawLines = @(Get-Content -LiteralPath $Path)
    $nonBlank = [System.Collections.Generic.List[object]]::new()
    for ($i = 0; $i -lt $rawLines.Count; $i++) {
        $line = $rawLines[$i]
        if ($null -ne $line -and $line.Trim().Length -gt 0) {
            $nonBlank.Add([pscustomobject]@{ LineNo = ($i + 1); Text = $line })
        }
    }

    if ($nonBlank.Count -eq 0) {
        return [ordered]@{
            Supplied = $true
            Valid    = $false
            Path     = $Path
            Errors   = @('csv_empty')
            Samples  = 0
        }
    }

    $headerRaw = $nonBlank[0].Text.Trim()
    if ($headerRaw.Length -gt 0 -and [int][char]$headerRaw[0] -eq 0xFEFF) {
        $headerRaw = $headerRaw.Substring(1)
    }
    $cols = @($headerRaw -split ',' | ForEach-Object { $_.Trim().Trim('"') })
    $colIndex = @{}
    $errors = [System.Collections.Generic.List[string]]::new()
    for ($c = 0; $c -lt $cols.Count; $c++) {
        $name = $cols[$c]
        if ($colIndex.ContainsKey($name)) {
            $errors.Add("csv_duplicate_column: $name")
        } else {
            $colIndex[$name] = $c
        }
    }
    foreach ($req in @('elapsed_us', 'frame_us', 'present_us')) {
        if (-not $colIndex.ContainsKey($req)) {
            $errors.Add("csv_missing_column: $req")
        }
    }
    if ($errors.Count -gt 0) {
        return [ordered]@{
            Supplied = $true
            Valid    = $false
            Path     = $Path
            Errors   = @($errors)
            Samples  = 0
        }
    }

    if ($nonBlank.Count -lt 2) {
        return [ordered]@{
            Supplied = $true
            Valid    = $false
            Path     = $Path
            Errors   = @('csv_no_data_rows')
            Samples  = 0
        }
    }

    $idxElapsed = $colIndex['elapsed_us']
    $idxFrame   = $colIndex['frame_us']
    $idxPresent = $colIndex['present_us']
    $expectedCols = $cols.Count

    $frameMsList = [System.Collections.Generic.List[double]]::new()
    $presMsList  = [System.Collections.Generic.List[double]]::new()
    $prevElapsed = -1.0
    $firstElapsed = $null
    $lastElapsed  = $null

    for ($r = 1; $r -lt $nonBlank.Count; $r++) {
        $entry = $nonBlank[$r]
        $fields = @($entry.Text -split ',' | ForEach-Object { $_.Trim().Trim('"') })
        if ($fields.Count -ne $expectedCols) {
            $errors.Add("csv_row_column_count_mismatch: line $($entry.LineNo) expected $expectedCols got $($fields.Count)")
            if ($errors.Count -ge 10) { break }
            continue
        }
        $eVal = 0.0; $fVal = 0.0; $pVal = 0.0
        $okE = Parse-StrictNonNegDouble $fields[$idxElapsed] ([ref]$eVal)
        $okF = Parse-StrictNonNegDouble $fields[$idxFrame]   ([ref]$fVal)
        $okP = Parse-StrictNonNegDouble $fields[$idxPresent] ([ref]$pVal)
        if (-not $okE -or -not $okF -or -not $okP) {
            $errors.Add("csv_invalid_numeric: line $($entry.LineNo)")
            if ($errors.Count -ge 10) { break }
            continue
        }
        if ($fVal -le 0.0) {
            $errors.Add("csv_nonpositive_frame_us: line $($entry.LineNo)")
            if ($errors.Count -ge 10) { break }
            continue
        }
        if ($prevElapsed -ge 0.0 -and $eVal -lt $prevElapsed) {
            $errors.Add("csv_nonmonotonic_elapsed_us: line $($entry.LineNo)")
            if ($errors.Count -ge 10) { break }
            continue
        }
        if ($null -eq $firstElapsed) { $firstElapsed = $eVal }
        $lastElapsed = $eVal
        $prevElapsed = $eVal
        $frameMsList.Add($fVal / 1000.0)
        $presMsList.Add($pVal / 1000.0)
    }

    if ($errors.Count -gt 0 -or $frameMsList.Count -eq 0) {
        if ($errors.Count -eq 0) { $errors.Add('csv_no_valid_samples') }
        return [ordered]@{
            Supplied = $true
            Valid    = $false
            Path     = $Path
            Errors   = @($errors)
            Samples  = 0
        }
    }

    $frameMs = [double[]]$frameMsList.ToArray()
    $presMs  = [double[]]$presMsList.ToArray()
    [Array]::Sort($frameMs)
    [Array]::Sort($presMs)

    $sumMs = 0.0
    foreach ($v in $frameMs) { $sumMs += $v }
    $durationSec = [Math]::Round($sumMs / 1000.0, 3)
    $spanSec = if ($null -ne $firstElapsed -and $null -ne $lastElapsed) { [Math]::Round(($lastElapsed - $firstElapsed) / 1000000.0, 3) } else { $durationSec }
    $over100 = 0
    foreach ($v in $frameMs) { if ($v -ge 100.0) { $over100++ } }

    return [ordered]@{
        Supplied     = $true
        Valid        = $true
        Path         = $Path
        Errors       = @()
        Samples      = $frameMs.Count
        DurationSec  = $durationSec
        SpanSec      = $spanSec
        Fps          = [Math]::Round($frameMs.Count * 1000.0 / $sumMs, 2)
        P50Ms        = Get-Percentile $frameMs 0.50
        P95Ms        = Get-Percentile $frameMs 0.95
        P99Ms        = Get-Percentile $frameMs 0.99
        MaxMs        = [Math]::Round($frameMs[-1], 2)
        PresentP50Ms = Get-Percentile $presMs 0.50
        PresentP95Ms = Get-Percentile $presMs 0.95
        PresentMaxMs = [Math]::Round($presMs[-1], 2)
        Over100Ms    = $over100
    }
}

function Parse-ProvenanceLine([string]$Line) {
    $info = [ordered]@{
        Raw        = $Line
        Version    = $null
        BuildId    = $null
        Rev        = $null
        Config     = $null
        Arch       = $null
        Sha256     = $null
        Status     = $null
        Loaded     = $null
        Manifest   = $null
        Deploy     = $null
        Mismatched = @()
        Missing    = @()
    }
    if ($Line -match '\bversion=([^\s]+)') { $info.Version = $Matches[1] }
    if ($Line -match '\bbuild=([^\s]+)')   { $info.BuildId = $Matches[1] }
    if ($Line -match '\brev=([^\s]+)')     { $info.Rev     = $Matches[1] }
    if ($Line -match '\bcfg=([^\s]+)')     { $info.Config  = $Matches[1] }
    if ($Line -match '\barch=([^\s]+)')    { $info.Arch    = $Matches[1] }
    if ($Line -match '\bsha256=([0-9a-fA-F]{64})') { $info.Sha256 = $Matches[1].ToLowerInvariant() }
    if ($Line -match '\bstatus=([A-Z0-9_]+)')   { $info.Status   = $Matches[1] }
    if ($Line -match '\bloaded=([A-Z0-9_]+)')   { $info.Loaded   = $Matches[1] }
    if ($Line -match '\bmanifest=([A-Z0-9_]+)') { $info.Manifest = $Matches[1] }
    if ($Line -match '\bdeploy=([A-Z0-9_]+)')   { $info.Deploy   = $Matches[1] }
    if ($Line -match '\bmismatched=([^\s]+)')   { $info.Mismatched = @($Matches[1] -split ',' | Where-Object { $_ }) }
    if ($Line -match '\bmissing=([^\s]+)')      { $info.Missing    = @($Matches[1] -split ',' | Where-Object { $_ }) }
    return $info
}

function Analyze-LogFile([string]$Path, [System.Collections.Generic.List[object]]$Records, [hashtable]$Meta) {
    if (-not (Test-Path -LiteralPath $Path -PathType Leaf)) {
        throw "Log not found: $Path"
    }
    $lines = @(Get-Content -LiteralPath $Path)

    # Track Escape state strictly from explicit Escape / run-code transitions,
    # NEVER inferred from turns=0. Starts 'Unknown' until mission active or
    # explicit state transition is observed.
    # Also track explicit window/focus transition evidence so transition frames
    # are separated from steady-state gameplay/escape/background frames.
    $state = 'Unknown'
    $lastExplicitFocus = $null
    $pendingWindowTransition = $false
    $vrvRegex = '^Frame:\s+(\d+(?:\.\d+)?)\s*ms,\s*(-?\d+|unknown|\?)\s*turn\(s\),\s*the DLL''s own\s+(\d+(?:\.\d+)?)\s*ms in\s+(\d+)\s*call\(s\)\s*\(max\s+(\d+(?:\.\d+)?)\s*ms\),\s*the UI tick\s+(\d+(?:\.\d+)?)\s*ms,\s*world\s+(-?\d+),\s*(\d+)\s*object\(s\)(.*)$'
    $nativeRegex = 'Program took\s+(\d+(?:\.\d+)?)\s*ms for\s+([0-9.]+f?)\s+render cycle'
    $windowTransitionRegex = 'DXGI_STATUS_OCCLUDED|Present\s+occluded|occluded\s+invalidation|WM_ACTIVATE|WM_ACTIVATEAPP|ResizeBuffers|SetFullscreenState|Alt[- ]?Tab|Window\s+transition|focus\s+(?:lost|gained|changed)|fullscreen\s+(?:restore|restoration|enter|leave|transition)'
    $cpuThreadBucketNames = @('cpu', 'offthr', 'async', 'cputhread')

    foreach ($line in $lines) {
        if ($null -eq $line) { continue }

        # Metadata & banners
        if ($line -match 'VRV provenance:') {
            $Meta.ProvenanceLines.Add($line)
            $Meta.ProvenanceParsed.Add((Parse-ProvenanceLine $line))
        }
        if ($line -match 'Native runtime cache:') {
            $Meta.CacheLines.Add($line)
            if ($line -match 'Native runtime cache:\s*HIT\b') { $Meta.CacheMode = 'warm' }
            elseif ($line -match 'Native runtime cache:\s*MISS\b') { $Meta.CacheMode = 'cold' }
        } elseif ($line -match '^Native runtime timing \(ms\):' -and -not $Meta.CacheMode) {
            $Meta.CacheMode = 'cold'
        }
        if ($line -match 'Killfeed: mounted|Presentation \(killfeed') {
            $Meta.KillfeedLines.Add($line)
        }

        # Audit XI P1-04: new per-window records carry per-class durations and
        # counts; legacy 'Perf 10s:' records stay readable (Legacy = $true).
        if ($line -match '^Perf window: wall ([\d.]+)s \(fg ([\d.]+)s esc ([\d.]+)s bg ([\d.]+)s trans ([\d.]+)s load ([\d.]+)s unknown ([\d.]+)s\), presents fg (\d+) esc (\d+) bg (\d+) trans (\d+) load (\d+) unknown (\d+), fg fps ([\d.]+), p50 ([\d.]+), p95 ([\d.]+), p99 ([\d.]+), p99\.9 ([\d.]+) ms') {
            $Meta.PerfWindows.Add([ordered]@{
                Legacy = $false
                WallS = [double]$Matches[1]
                FgS = [double]$Matches[2]; EscS = [double]$Matches[3]; BgS = [double]$Matches[4]
                TransS = [double]$Matches[5]; LoadS = [double]$Matches[6]; UnknownS = [double]$Matches[7]
                FgPresents = [int]$Matches[8]; EscPresents = [int]$Matches[9]; BgPresents = [int]$Matches[10]
                TransPresents = [int]$Matches[11]; LoadPresents = [int]$Matches[12]; UnknownPresents = [int]$Matches[13]
                FgFps = [double]$Matches[14]
                P50Ms = [double]$Matches[15]; P95Ms = [double]$Matches[16]; P99Ms = [double]$Matches[17]; P999Ms = [double]$Matches[18]
            })
        } elseif ($line -match '^Perf 10s: (\d+) present\(s\), ([\d.]+) fps') {
            $Meta.PerfWindows.Add([ordered]@{ Legacy = $true; FgPresents = [int]$Matches[1]; FgFps = [double]$Matches[2] })
        }

        # Map identity
        if ($line -match 'Instant Action:.*\bmap\s+([A-Za-z0-9_.-]+\.bzn)\b') {
            $Meta.Map = $Matches[1]
        } elseif ($line -match 'Loaded from file\s+([A-Za-z0-9_.-]+\.bzn)\b') {
            $mName = $Matches[1]
            if ($mName -ine 'vrv_prepare.bzn' -or -not $Meta.Map) {
                $Meta.Map = $mName
            }
        }

        # Graphics / rendering settings
        if ($line -match 'Active Resolution\s+(.+?)\s+(\d+)\s*\*\s*(\d+).*?MSAA\s+(\d+)') {
            $Meta.Resolution = "$($Matches[2])x$($Matches[3])"
            $Meta.Msaa = [int]$Matches[4]
        } elseif ($line -match 'in a\s+(\d+)\s*x\s*(\d+)\s+window;\s*UI scale\s+([0-9.]+)') {
            if (-not $Meta.Resolution) { $Meta.Resolution = "$($Matches[1])x$($Matches[2])" }
            $Meta.UiScale = $Matches[3]
        }
        if ($line -match '^LOD models:\s*(.+)$') {
            if ($Matches[1] -match 'off in the player''s settings|off for a test') { $Meta.Lod = 'off' }
            else { $Meta.Lod = 'on' }
        }
        if ($line -match '^Killfeed settings:\s*master=(\d)') {
            $Meta.KillfeedMaster = if ($Matches[1] -eq '1') { 'on' } else { 'off' }
        }
        if ($line -match 'Updated\s+(\d+)\s+turns at once') {
            $Meta.NativeCatchupCount++
        }

        # State transitions (VRV Escape events + Native runcodes)
        if ($line -match '^Escape:\s*enter\b|^Escape UI:\s*open\s+1\b|\[Mission\] Entering run code \[ESCAPE\]') {
            $state = 'Escape'
            continue
        }
        if ($line -match '^Escape:\s*leave\b|^Escape UI:\s*open\s+0\b|\[Mission\] Entering run code \[RUN\]') {
            $state = 'Gameplay'
            continue
        }
        if ($line -match '\[Mission\] Entering run code \[ABORT\]|\[Main\] Entering run code \[(?:SHELL|INIT|CLEANUP)\]') {
            $state = 'Unknown'
            continue
        }
        if ($state -eq 'Unknown' -and $line -match '^(?:VRV\s+[^:]+:\s*mission DLL active|Mission start timing|Mission route:|Native runtime data:|Native runtime cache:|Public 2\.0\.185 event adapters:\s*active)') {
            $state = 'Gameplay'
        }
        if ($line -match $windowTransitionRegex) {
            $pendingWindowTransition = $true
        }

        # VRV Frame record (legacy or current)
        if ($line -match $vrvRegex) {
            $frameMs   = [double]::Parse($Matches[1], $InvariantCulture)
            $turnsRaw  = $Matches[2]
            $dllMs     = [double]::Parse($Matches[3], $InvariantCulture)
            $dllCalls  = [int]$Matches[4]
            $dllMaxMs  = [double]::Parse($Matches[5], $InvariantCulture)
            $uiMs      = [double]::Parse($Matches[6], $InvariantCulture)
            $world     = [int]$Matches[7]
            $objects   = [int]$Matches[8]
            $tail      = $Matches[9]
            $turns     = if ($turnsRaw -match '^-?\d+$') { [int]$turnsRaw } else { $null }

            $objIdxHit = $null; $objIdxBuild = $null; $objIdxInv = $null
            $hasCurrent = $false
            if ($tail -match 'objIdx\s+hit=(\d+)\s+build=(\d+)\s+inv=(\d+)') {
                $objIdxHit   = [long]$Matches[1]
                $objIdxBuild = [long]$Matches[2]
                $objIdxInv   = [long]$Matches[3]
                $hasCurrent  = $true
            }

            # Explicit current-frame focus and escape state (preferred over inferred event state).
            # NEVER silently treat missing focus as foreground!
            $explicitFocus = $null
            $focusState = 'Unknown'
            if ($tail -match '\bfocus=([01])\b') {
                $explicitFocus = [int]$Matches[1]
                $focusState = if ($explicitFocus -eq 1) { 'Foreground' } else { 'Background' }
                $hasCurrent = $true
            }

            $explicitEsc = $null
            $effectiveState = $state
            $stateSource = 'inferred'
            if ($tail -match '\besc=([01])\b') {
                $explicitEsc = [int]$Matches[1]
                $effectiveState = if ($explicitEsc -eq 1) { 'Escape' } else { 'Gameplay' }
                $stateSource = 'explicit'
                $hasCurrent = $true
            }

            $focusFlipped = ($null -ne $explicitFocus -and $null -ne $lastExplicitFocus -and $explicitFocus -ne $lastExplicitFocus)
            if ($null -ne $explicitFocus) {
                $lastExplicitFocus = $explicitFocus
            }
            $isWindowTransition = $pendingWindowTransition -or $focusFlipped
            $pendingWindowTransition = $false

            $classification = if ($isWindowTransition) {
                'WindowTransition'
            } elseif ($focusState -eq 'Background') {
                'BackgroundInactive'
            } elseif ($focusState -eq 'Foreground') {
                if ($effectiveState -eq 'Escape') { 'ForegroundEscape' }
                elseif ($effectiveState -eq 'Gameplay') { 'ForegroundGameplay' }
                else { 'UnknownFocus' }
            } else {
                'UnknownFocus'
            }

            $excl = [ordered]@{}
            $cpuTotals = [ordered]@{}
            if ($tail -match 'excl\(ms\):(.*)$') {
                $hasCurrent = $true
                $bucketMatches = [regex]::Matches($Matches[1], '([A-Za-z][A-Za-z0-9_]*)=([0-9]+(?:\.[0-9]+)?)')
                foreach ($bm in $bucketMatches) {
                    $bName = $bm.Groups[1].Value
                    $bVal  = [double]::Parse($bm.Groups[2].Value, $InvariantCulture)
                    if ($cpuThreadBucketNames -contains $bName.ToLowerInvariant()) {
                        $cpuTotals[$bName] = $bVal
                    } else {
                        $excl[$bName] = $bVal
                    }
                }
            }

            $Records.Add([ordered]@{
                Origin           = 'VRV'
                Schema           = if ($hasCurrent) { 'vrv_current' } else { 'vrv_legacy' }
                State            = $effectiveState
                StateSource      = $stateSource
                Focus            = $focusState
                ExplicitFocus    = $explicitFocus
                ExplicitEsc      = $explicitEsc
                WindowTransition = $isWindowTransition
                Classification   = $classification
                FrameMs          = $frameMs
                Turns            = $turns
                DllMs            = $dllMs
                DllCalls         = $dllCalls
                DllMaxMs         = $dllMaxMs
                UiMs             = $uiMs
                World            = $world
                Objects          = $objects
                ObjIdxHit        = $objIdxHit
                ObjIdxBuild      = $objIdxBuild
                ObjIdxInv        = $objIdxInv
                ExclMs           = $excl
                CpuMs            = $cpuTotals
            })
            continue
        }

        # Native engine slow render cycle warning
        if ($line -match $nativeRegex) {
            $frameMs = [double]::Parse($Matches[1], $InvariantCulture)
            $isWindowTransition = $pendingWindowTransition
            $pendingWindowTransition = $false
            $Records.Add([ordered]@{
                Origin           = 'Native'
                Schema           = 'native_vidrend'
                State            = $state
                StateSource      = 'inferred'
                Focus            = 'Unknown'
                ExplicitFocus    = $null
                ExplicitEsc      = $null
                WindowTransition = $isWindowTransition
                Classification   = if ($isWindowTransition) { 'WindowTransition' } else { 'UnknownFocus' }
                FrameMs          = $frameMs
                Turns            = $null
                DllMs            = $null
                DllCalls         = $null
                DllMaxMs         = $null
                UiMs             = $null
                World            = $null
                Objects          = $null
                ObjIdxHit        = $null
                ObjIdxBuild      = $null
                ObjIdxInv        = $null
                ExclMs           = [ordered]@{}
                CpuMs            = [ordered]@{}
            })
            continue
        }
    }
}

# Audit XI P1-04: validate the new Perf window records. Structural checks only:
# the primary metric is the inclusive foreground distribution, so a foreground
# count with zero present count, non-monotonic percentiles, or a negative wall
# interval is a malformed record. Legacy 10 s records are accepted read-only.
function Get-PerfWindowProblems($Records) {
    $problems = @()
    foreach ($r in $Records) {
        if ($r.Legacy) { continue }
        if ($r.WallS -lt 0) { $problems += 'perf_window_negative_wall' }
        $total = $r.FgPresents + $r.EscPresents + $r.BgPresents + $r.TransPresents + $r.LoadPresents + $r.UnknownPresents
        if ($total -le 0) { $problems += 'perf_window_no_presents' }
        if ($r.FgPresents -le 0 -and $r.FgFps -gt 0) { $problems += 'perf_window_fps_without_foreground_frames' }
        if ($r.FgPresents -gt 0 -and $r.FgFps -le 0) { $problems += 'perf_window_foreground_frames_without_fps' }
        if (-not ($r.P50Ms -le $r.P95Ms -and $r.P95Ms -le $r.P99Ms -and $r.P99Ms -le $r.P999Ms)) {
            $problems += 'perf_window_percentiles_not_monotonic'
        }
        if ($r.EscPresents -lt 0 -or $r.BgPresents -lt 0 -or $r.TransPresents -lt 0) { $problems += 'perf_window_negative_count' }
    }
    return $problems
}

function Analyze-Session(
    [string]$LogPath,
    [string]$NativeLogPath,
    [string]$CsvPath,
    [string]$ReportPath,
    [string]$MapOverride,
    [string]$GraphicsOverride,
    [string]$ScenarioOverride)
{
    $records = [System.Collections.Generic.List[object]]::new()
    $meta = @{
        ProvenanceLines    = [System.Collections.Generic.List[string]]::new()
        ProvenanceParsed   = [System.Collections.Generic.List[object]]::new()
        CacheLines         = [System.Collections.Generic.List[string]]::new()
        KillfeedLines      = [System.Collections.Generic.List[string]]::new()
        PerfWindows        = [System.Collections.Generic.List[object]]::new()
        PerfProblems       = [System.Collections.Generic.List[string]]::new()
        Map                = $null
        Resolution         = $null
        Msaa               = $null
        UiScale            = $null
        Lod                = $null
        KillfeedMaster     = $null
        CacheMode          = $null
        NativeCatchupCount = 0
        ReportErrors       = [System.Collections.Generic.List[string]]::new()
    }

    Analyze-LogFile -Path $LogPath -Records $records -Meta $meta
    if ($NativeLogPath) {
        Analyze-LogFile -Path $NativeLogPath -Records $records -Meta $meta
    }
    foreach ($problem in (Get-PerfWindowProblems $meta.PerfWindows)) { $meta.PerfProblems.Add($problem) }

    # Optional Measure-VrvMission report JSON enrichment
    if ($ReportPath) {
        if (-not (Test-Path -LiteralPath $ReportPath -PathType Leaf)) {
            $meta.ReportErrors.Add("report_missing: $ReportPath")
        } else {
            try {
                $rep = Get-Content -LiteralPath $ReportPath -Raw | ConvertFrom-Json
                if ($rep.map -and -not $meta.Map) { $meta.Map = [string]$rep.map }
                if ($rep.display -and -not $meta.Resolution) { $meta.Resolution = [string]$rep.display }
                if ($null -ne $rep.msaa -and $null -eq $meta.Msaa) { $meta.Msaa = [int]$rep.msaa }
            } catch {
                $meta.ReportErrors.Add("report_malformed_json: $($_.Exception.Message)")
            }
        }
    }

    if ($MapOverride) { $meta.Map = $MapOverride }

    $graphicsParts = [System.Collections.Generic.List[string]]::new()
    if ($GraphicsOverride) {
        $graphicsParts.Add($GraphicsOverride.Trim())
    } else {
        if ($meta.Resolution)     { $graphicsParts.Add("res=$($meta.Resolution)") }
        if ($null -ne $meta.Msaa) { $graphicsParts.Add("msaa=$($meta.Msaa)") }
        if ($meta.UiScale)        { $graphicsParts.Add("uiScale=$($meta.UiScale)") }
        if ($meta.Lod)            { $graphicsParts.Add("lod=$($meta.Lod)") }
        if ($meta.KillfeedMaster) { $graphicsParts.Add("kf=$($meta.KillfeedMaster)") }
    }
    $graphicsSig = if ($graphicsParts.Count -gt 0) { ($graphicsParts -join ';') } else { $null }
    $scenarioSig = if ($ScenarioOverride) { $ScenarioOverride.Trim() } elseif ($meta.CacheMode) { "cache=$($meta.CacheMode)" } else { $null }

    # Aggregate slow-frame records (strictly threshold-filtered, NEVER FPS!)
    $allMs      = [System.Collections.Generic.List[double]]::new()
    $vrvMs      = [System.Collections.Generic.List[double]]::new()
    $nativeMs   = [System.Collections.Generic.List[double]]::new()
    $gameplayMs = [System.Collections.Generic.List[double]]::new()
    $escapeMs   = [System.Collections.Generic.List[double]]::new()
    $unknownMs  = [System.Collections.Generic.List[double]]::new()
    $fgGameMs   = [System.Collections.Generic.List[double]]::new()
    $fgEscMs    = [System.Collections.Generic.List[double]]::new()
    $bgInactMs  = [System.Collections.Generic.List[double]]::new()
    $unkFocusMs = [System.Collections.Generic.List[double]]::new()
    $winTransMs = [System.Collections.Generic.List[double]]::new()
    $zeroTurnMs = [System.Collections.Generic.List[double]]::new()
    $negTurnMs  = [System.Collections.Generic.List[double]]::new()
    $unkTurnMs  = [System.Collections.Generic.List[double]]::new()
    $bucketValues = @{}
    $cpuBucketValues = @{}

    $vrvLegacyCount = 0
    $vrvCurrentCount = 0

    foreach ($rec in $records) {
        $ms = [double]$rec.FrameMs
        $allMs.Add($ms)
        if ($rec.Origin -eq 'VRV') {
            $vrvMs.Add($ms)
            if ($rec.Schema -eq 'vrv_current') { $vrvCurrentCount++ } else { $vrvLegacyCount++ }
        } else {
            $nativeMs.Add($ms)
        }
        switch ($rec.State) {
            'Gameplay' { $gameplayMs.Add($ms) }
            'Escape'   { $escapeMs.Add($ms) }
            default    { $unknownMs.Add($ms) }
        }
        switch ($rec.Classification) {
            'ForegroundGameplay' { $fgGameMs.Add($ms) }
            'ForegroundEscape'   { $fgEscMs.Add($ms) }
            'BackgroundInactive' { $bgInactMs.Add($ms) }
            'WindowTransition'   { $winTransMs.Add($ms) }
            default              { $unkFocusMs.Add($ms) }
        }
        if ($rec.Origin -eq 'VRV') {
            if ($null -eq $rec.Turns) {
                $unkTurnMs.Add($ms)
            } elseif ($rec.Turns -eq 0) {
                $zeroTurnMs.Add($ms)
            } elseif ($rec.Turns -lt 0) {
                $negTurnMs.Add($ms)
            }
        }
        foreach ($bk in $rec.ExclMs.Keys) {
            if (-not $bucketValues.ContainsKey($bk)) {
                $bucketValues[$bk] = [System.Collections.Generic.List[double]]::new()
            }
            $bucketValues[$bk].Add([double]$rec.ExclMs[$bk])
        }
        foreach ($ck in $rec.CpuMs.Keys) {
            if (-not $cpuBucketValues.ContainsKey($ck)) {
                $cpuBucketValues[$ck] = [System.Collections.Generic.List[double]]::new()
            }
            $cpuBucketValues[$ck].Add([double]$rec.CpuMs[$ck])
        }
    }

    $exclSummary = [ordered]@{}
    foreach ($bk in ($bucketValues.Keys | Sort-Object)) {
        $exclSummary[$bk] = Summarize-Durations ($bucketValues[$bk].ToArray())
    }
    $cpuSummary = [ordered]@{}
    foreach ($ck in ($cpuBucketValues.Keys | Sort-Object)) {
        $cpuSummary[$ck] = Summarize-Durations ($cpuBucketValues[$ck].ToArray())
    }

    # Build provenance verification summary
    $provList = @($meta.ProvenanceParsed)
    $provBuildId = $null
    $provValid = $false
    $provIssues = [System.Collections.Generic.List[string]]::new()
    if ($provList.Count -eq 0) {
        $provIssues.Add('missing_build_provenance')
    } else {
        $uniqueBuilds = @($provList | ForEach-Object { $_.BuildId } | Where-Object { $_ } | Sort-Object -Unique)
        if ($uniqueBuilds.Count -eq 0) {
            $provIssues.Add('missing_build_id')
        } elseif ($uniqueBuilds.Count -gt 1) {
            $provIssues.Add("mixed_build_ids: $($uniqueBuilds -join ',')")
        } else {
            $provBuildId = $uniqueBuilds[0]
        }
        $badBanner = $false
        foreach ($p in $provList) {
            if ($p.Status -ne 'LOADED_BUILD_MATCH') {
                $provIssues.Add("provenance_status_not_match: $($p.Status)")
                $badBanner = $true
            }
            if ($p.Mismatched.Count -gt 0) {
                $provIssues.Add("provenance_mismatched_siblings: $($p.Mismatched -join ',')")
                $badBanner = $true
            }
            if ($p.Missing.Count -gt 0) {
                $provIssues.Add("provenance_missing_siblings: $($p.Missing -join ',')")
                $badBanner = $true
            }
        }
        if (-not $badBanner -and $provBuildId -and $provIssues.Count -eq 0) {
            $provValid = $true
        }
    }

    $csvInfo = Analyze-Csv -Path $CsvPath

    return [ordered]@{
        LogPath               = $LogPath
        NativeLogPath         = $NativeLogPath
        ReportPath            = $ReportPath
        ReportErrors          = @($meta.ReportErrors)
        Provenance            = [ordered]@{
            Present = ($provList.Count -gt 0)
            Valid   = $provValid
            BuildId = $provBuildId
            Issues  = @($provIssues)
            Lines   = @($meta.ProvenanceLines)
            Parsed  = $provList
        }
        Metadata              = [ordered]@{
            Map        = $meta.Map
            Resolution = $meta.Resolution
            Msaa       = $meta.Msaa
            UiScale    = $meta.UiScale
            Lod        = $meta.Lod
            Killfeed   = $meta.KillfeedMaster
            CacheMode  = $meta.CacheMode
            Graphics   = $graphicsSig
            Scenario   = $scenarioSig
        }
        CacheLines            = @($meta.CacheLines)
        KillfeedLines         = @($meta.KillfeedLines)
        SlowFrameLog          = [ordered]@{
            ThresholdFilteredOnly = $true
            Note                  = 'Threshold-filtered slow-frame log records ONLY; NOT a complete FPS distribution.'
            Total                 = Summarize-Durations ($allMs.ToArray())
            ByOrigin              = [ordered]@{
                VRV        = Summarize-Durations ($vrvMs.ToArray())
                VrvLegacy  = $vrvLegacyCount
                VrvCurrent = $vrvCurrentCount
                Native     = Summarize-Durations ($nativeMs.ToArray())
            }
            ByState               = [ordered]@{
                Gameplay = Summarize-Durations ($gameplayMs.ToArray())
                Escape   = Summarize-Durations ($escapeMs.ToArray())
                Unknown  = Summarize-Durations ($unknownMs.ToArray())
            }
            ByClassification      = [ordered]@{
                ForegroundGameplay = Summarize-Durations ($fgGameMs.ToArray())
                ForegroundEscape   = Summarize-Durations ($fgEscMs.ToArray())
                BackgroundInactive = Summarize-Durations ($bgInactMs.ToArray())
                UnknownFocus       = Summarize-Durations ($unkFocusMs.ToArray())
                WindowTransition   = Summarize-Durations ($winTransMs.ToArray())
            }
            ZeroTurn              = Summarize-Durations ($zeroTurnMs.ToArray())
            NegativeTurn          = Summarize-Durations ($negTurnMs.ToArray())
            UnknownTurn           = Summarize-Durations ($unkTurnMs.ToArray())
            NativeCatchupCount    = $meta.NativeCatchupCount
            AttributionExclMs     = $exclSummary
            AttributionCpuMs      = $cpuSummary
            Records               = @($records)
        }
        Csv                   = $csvInfo
        PerfWindows           = @($meta.PerfWindows)
        PerfProblems          = @($meta.PerfProblems)
    }
}

function Evaluate-Acceptance($Cand, $Base, [string]$ExpCandBuild, [string]$ExpBaseBuild, [double]$MaxDiffPct, [double]$MaxDiffSec, [int]$MinSamples) {
    $blockers = [System.Collections.Generic.List[string]]::new()

    if ($Cand.ReportErrors.Count -gt 0) { $blockers.Add("candidate_report_error: $($Cand.ReportErrors -join '; ')") }
    if ($Base.ReportErrors.Count -gt 0) { $blockers.Add("baseline_report_error: $($Base.ReportErrors -join '; ')") }
    foreach ($p in @($Cand.PerfProblems)) { $blockers.Add("candidate_perf_window_invalid: $p") }
    foreach ($p in @($Base.PerfProblems)) { $blockers.Add("baseline_perf_window_invalid: $p") }

    if (-not $Cand.Csv.Supplied) { $blockers.Add('candidate_csv_missing') }
    elseif (-not $Cand.Csv.Valid) { $blockers.Add("candidate_csv_invalid: $($Cand.Csv.Errors -join '; ')") }
    elseif ($Cand.Csv.Samples -lt $MinSamples) { $blockers.Add("candidate_csv_incomplete_samples: $($Cand.Csv.Samples) < $MinSamples") }

    if (-not $Base.Csv.Supplied) { $blockers.Add('baseline_csv_missing') }
    elseif (-not $Base.Csv.Valid) { $blockers.Add("baseline_csv_invalid: $($Base.Csv.Errors -join '; ')") }
    elseif ($Base.Csv.Samples -lt $MinSamples) { $blockers.Add("baseline_csv_incomplete_samples: $($Base.Csv.Samples) < $MinSamples") }

    if (-not $Cand.Provenance.Valid) {
        $blockers.Add("candidate_build_identity_invalid: $($Cand.Provenance.Issues -join '; ')")
    } elseif ($ExpCandBuild -and $Cand.Provenance.BuildId -ne $ExpCandBuild) {
        $blockers.Add("candidate_build_id_mismatch: expected '$ExpCandBuild' got '$($Cand.Provenance.BuildId)'")
    }

    if (-not $Base.Provenance.Valid) {
        $blockers.Add("baseline_build_identity_invalid: $($Base.Provenance.Issues -join '; ')")
    } elseif ($ExpBaseBuild -and $Base.Provenance.BuildId -ne $ExpBaseBuild) {
        $blockers.Add("baseline_build_id_mismatch: expected '$ExpBaseBuild' got '$($Base.Provenance.BuildId)'")
    }

    if ($Cand.Csv.Valid -and $Base.Csv.Valid) {
        $d1 = [double]$Cand.Csv.DurationSec
        $d2 = [double]$Base.Csv.DurationSec
        $absDiff = [Math]::Abs($d1 - $d2)
        $maxDur = [Math]::Max($d1, $d2)
        $pctDiff = if ($maxDur -gt 0.0) { ($absDiff / $maxDur) * 100.0 } else { 0.0 }
        if ($absDiff -gt $MaxDiffSec -and $pctDiff -gt $MaxDiffPct) {
            $blockers.Add(("capture_duration_mismatch: candidate={0}s baseline={1}s diff={2}s ({3}%)" -f $d1, $d2, [Math]::Round($absDiff, 2), [Math]::Round($pctDiff, 1)))
        }
    }

    if (-not $Cand.Metadata.Map -or -not $Base.Metadata.Map) {
        $blockers.Add("map_identity_missing: candidate='$($Cand.Metadata.Map)' baseline='$($Base.Metadata.Map)'")
    } elseif ($Cand.Metadata.Map -ine $Base.Metadata.Map) {
        $blockers.Add("map_mismatch: candidate='$($Cand.Metadata.Map)' baseline='$($Base.Metadata.Map)'")
    }

    if (-not $Cand.Metadata.Graphics -or -not $Base.Metadata.Graphics) {
        $blockers.Add("graphics_settings_missing: candidate='$($Cand.Metadata.Graphics)' baseline='$($Base.Metadata.Graphics)'")
    } elseif ($Cand.Metadata.Graphics -ine $Base.Metadata.Graphics) {
        $blockers.Add("graphics_settings_mismatch: candidate='$($Cand.Metadata.Graphics)' baseline='$($Base.Metadata.Graphics)'")
    }

    if ($Cand.Metadata.Scenario -or $Base.Metadata.Scenario) {
        if (-not $Cand.Metadata.Scenario -or -not $Base.Metadata.Scenario) {
            $blockers.Add("scenario_missing: candidate='$($Cand.Metadata.Scenario)' baseline='$($Base.Metadata.Scenario)'")
        } elseif ($Cand.Metadata.Scenario -ine $Base.Metadata.Scenario) {
            $blockers.Add("scenario_mismatch: candidate='$($Cand.Metadata.Scenario)' baseline='$($Base.Metadata.Scenario)'")
        }
    } else {
        $blockers.Add('scenario_unspecified')
    }

    return @($blockers)
}

function Format-DurSummary($S) {
    if ($S.Count -eq 0) { return '0' }
    return "$($S.Count) (min=$($S.MinMs)ms median=$($S.MedianMs)ms max=$($S.MaxMs)ms)"
}

function Show-Session([string]$Label, $Sess) {
    Write-Output "=== $Label ==="
    Write-Output "Log: $($Sess.LogPath)"
    if ($Sess.NativeLogPath) { Write-Output "NativeLog: $($Sess.NativeLogPath)" }
    if ($Sess.Provenance.Present) {
        Write-Output "  Build provenance: valid=$($Sess.Provenance.Valid) build=$($Sess.Provenance.BuildId)"
        foreach ($p in $Sess.Provenance.Lines) { Write-Output "    $p" }
    } else {
        Write-Output '  Build provenance: MISSING (older build < 0.4.9b or unverified)'
    }
    Write-Output ("  Metadata: map={0} graphics={1} scenario={2}" -f `
        $(if ($Sess.Metadata.Map) { $Sess.Metadata.Map } else { '<unknown>' }),
        $(if ($Sess.Metadata.Graphics) { $Sess.Metadata.Graphics } else { '<unknown>' }),
        $(if ($Sess.Metadata.Scenario) { $Sess.Metadata.Scenario } else { '<unknown>' }))

    $sf = $Sess.SlowFrameLog
    Write-Output "  Slow-frame log records [threshold-filtered ONLY; NOT a complete FPS distribution]:"
    Write-Output "    Total: $(Format-DurSummary $sf.Total) [VRV=$($sf.ByOrigin.VRV.Count) (legacy=$($sf.ByOrigin.VrvLegacy), current=$($sf.ByOrigin.VrvCurrent)), Native=$($sf.ByOrigin.Native.Count)]"
    Write-Output "    Gameplay state: $(Format-DurSummary $sf.ByState.Gameplay)"
    Write-Output "    Escape state:   $(Format-DurSummary $sf.ByState.Escape)"
    Write-Output "    Unknown state:  $(Format-DurSummary $sf.ByState.Unknown)"
    Write-Output "    Classification: fgGame=$(Format-DurSummary $sf.ByClassification.ForegroundGameplay) | fgEsc=$(Format-DurSummary $sf.ByClassification.ForegroundEscape) | bg=$(Format-DurSummary $sf.ByClassification.BackgroundInactive) | unkFocus=$(Format-DurSummary $sf.ByClassification.UnknownFocus) | winTrans=$(Format-DurSummary $sf.ByClassification.WindowTransition)"
    Write-Output "    Zero-turn rows: $(Format-DurSummary $sf.ZeroTurn)"
    if ($sf.NegativeTurn.Count -gt 0 -or $sf.UnknownTurn.Count -gt 0) {
        Write-Output "    Non-standard turns: negative=$(Format-DurSummary $sf.NegativeTurn) unknown=$(Format-DurSummary $sf.UnknownTurn)"
    }
    if ($sf.NativeCatchupCount -gt 0) {
        Write-Output "    Native multi-turn catch-up warnings: $($sf.NativeCatchupCount)"
    }
    if ($sf.AttributionExclMs.Count -gt 0) {
        $parts = @($sf.AttributionExclMs.Keys | ForEach-Object {
            $b = $sf.AttributionExclMs[$_]
            "${_}:med=$($b.MedianMs)ms/max=$($b.MaxMs)ms"
        })
        Write-Output "    Attribution excl(ms): $($parts -join ' ')"
    }
    if ($sf.AttributionCpuMs.Count -gt 0) {
        $cparts = @($sf.AttributionCpuMs.Keys | ForEach-Object {
            $b = $sf.AttributionCpuMs[$_]
            "${_}:med=$($b.MedianMs)ms/max=$($b.MaxMs)ms"
        })
        Write-Output "    Attribution CPU thread(ms): $($cparts -join ' ')"
    }
    foreach ($c in $Sess.CacheLines) { Write-Output "  Cache: $c" }
    foreach ($k in $Sess.KillfeedLines) { Write-Output "  Killfeed: $k" }

    if ($Sess.PerfWindows.Count -gt 0) {
        $last = $Sess.PerfWindows[$Sess.PerfWindows.Count - 1]
        if (-not $last.Legacy) {
            Write-Output ("  Perf windows: {0} record(s); newest wall={1}s fg={2}s fg-fps={3} p99={4}ms counts fg={5} esc={6} bg={7} trans={8} load={9} unknown={10}" -f `
                $Sess.PerfWindows.Count, $last.WallS, $last.FgS, $last.FgFps, $last.P99Ms, $last.FgPresents, $last.EscPresents, $last.BgPresents, $last.TransPresents, $last.LoadPresents, $last.UnknownPresents)
        } else {
            Write-Output ("  Perf windows: {0} record(s) (legacy 10 s form); newest fg-fps={1} presents={2}" -f $Sess.PerfWindows.Count, $last.FgFps, $last.FgPresents)
        }
        if ($Sess.PerfProblems.Count -gt 0) {
            Write-Output ("  Perf window problems: " + ($Sess.PerfProblems -join '; '))
        }
    }
    if ($Sess.Csv.Supplied) {
        if ($Sess.Csv.Valid) {
            Write-Output ("  Present CSV ({0} samples, {1}s): FPS={2} p50={3}ms p95={4}ms p99={5}ms max={6}ms present_p95={7}ms >=100ms={8}" -f `
                $Sess.Csv.Samples, $Sess.Csv.DurationSec, $Sess.Csv.Fps, $Sess.Csv.P50Ms, $Sess.Csv.P95Ms, $Sess.Csv.P99Ms, $Sess.Csv.MaxMs, $Sess.Csv.PresentP95Ms, $Sess.Csv.Over100Ms)
        } else {
            Write-Output "  Present CSV: REJECTED_MALFORMED ($($Sess.Csv.Errors -join '; '))"
        }
    } else {
        Write-Output '  Present CSV: NOT SUPPLIED'
    }
}

$cand = Analyze-Session -LogPath $CandidateLog -NativeLogPath $CandidateNativeLog -CsvPath $CandidateCsv -ReportPath $CandidateReport `
    -MapOverride $CandidateMap -GraphicsOverride $CandidateGraphics -ScenarioOverride $CandidateScenario

$base = $null
if ($BaselineLog) {
    $base = Analyze-Session -LogPath $BaselineLog -NativeLogPath $BaselineNativeLog -CsvPath $BaselineCsv -ReportPath $BaselineReport `
        -MapOverride $BaselineMap -GraphicsOverride $BaselineGraphics -ScenarioOverride $BaselineScenario
}

$perfFatal = @('perf_window_no_presents','perf_window_percentiles_not_monotonic','perf_window_fps_without_foreground_frames','perf_window_foreground_frames_without_fps','perf_window_negative_count','perf_window_negative_wall')
$malformed = ($cand.Csv.Supplied -and -not $cand.Csv.Valid) -or ($cand.ReportErrors.Count -gt 0) -or (@($cand.PerfProblems | Where-Object { $perfFatal -contains $_ }).Count -gt 0)
if ($base) {
    $malformed = $malformed -or ($base.Csv.Supplied -and -not $base.Csv.Valid) -or ($base.ReportErrors.Count -gt 0) -or (@($base.PerfProblems | Where-Object { $perfFatal -contains $_ }).Count -gt 0)
}

$delta = $null
$blockers = @()
$comparisonGrade = 'DIAGNOSTIC_ONLY'
$verdict = 'DIAGNOSTIC_ONLY'
$exitCode = 0

if ($malformed) {
    $comparisonGrade = 'REJECTED'
    $verdict = 'REJECTED_MALFORMED'
    $exitCode = 2
} elseif ($base) {
    if ($cand.Csv.Valid -and $base.Csv.Valid) {
        $delta = [ordered]@{
            FpsDelta        = [Math]::Round($cand.Csv.Fps - $base.Csv.Fps, 2)
            P50MsDelta      = [Math]::Round($cand.Csv.P50Ms - $base.Csv.P50Ms, 2)
            P95MsDelta      = [Math]::Round($cand.Csv.P95Ms - $base.Csv.P95Ms, 2)
            P99MsDelta      = [Math]::Round($cand.Csv.P99Ms - $base.Csv.P99Ms, 2)
            Over100MsDelta  = ($cand.Csv.Over100Ms - $base.Csv.Over100Ms)
        }
    }
    $blockers = @(Evaluate-Acceptance -Cand $cand -Base $base `
        -ExpCandBuild $ExpectedCandidateBuildId -ExpBaseBuild $ExpectedBaselineBuildId `
        -MaxDiffPct $MaxDurationDiffPercent -MaxDiffSec $MaxDurationDiffSeconds -MinSamples $MinAcceptanceSamples)

    if ($Mode -eq 'Diagnostic') {
        $comparisonGrade = 'DIAGNOSTIC_ONLY'
        $verdict = 'DIAGNOSTIC_ONLY'
        $exitCode = 0
    } elseif ($blockers.Count -eq 0) {
        $comparisonGrade = 'ACCEPTANCE'
        $verdict = 'ACCEPTANCE_VERIFIED'
        $exitCode = 0
    } else {
        $comparisonGrade = 'DIAGNOSTIC_ONLY'
        if ($Mode -eq 'Acceptance') {
            $verdict = 'ACCEPTANCE_BLOCKED'
            $exitCode = 3
        } else {
            $verdict = 'DIAGNOSTIC_ONLY'
            $exitCode = 0
        }
    }
} elseif ($Mode -eq 'Acceptance') {
    $blockers = @('baseline_log_missing')
    $comparisonGrade = 'DIAGNOSTIC_ONLY'
    $verdict = 'ACCEPTANCE_BLOCKED'
    $exitCode = 3
}

$outputObj = [ordered]@{
    Verdict                  = $verdict
    ComparisonGrade          = $comparisonGrade
    AcceptanceBlockedReasons = $blockers
    Candidate                = $cand
    Baseline                 = $base
    Delta                    = $delta
}

if ($Json) {
    # Omit bulky per-record list only? Keep complete structured data for tests & automation.
    $outputObj | ConvertTo-Json -Depth 8
} else {
    Show-Session 'CANDIDATE' $cand
    if ($base) {
        Show-Session 'BASELINE' $base
        if ($delta) {
            Write-Output "=== DELTA (CANDIDATE - BASELINE) [$comparisonGrade] ==="
            Write-Output ("  FPS: {0} | p50: {1}ms | p95: {2}ms | p99: {3}ms | >=100ms frames: {4}" -f `
                $delta.FpsDelta, $delta.P50MsDelta, $delta.P95MsDelta, $delta.P99MsDelta, $delta.Over100MsDelta)
        }
    }
    Write-Output "=== VERDICT: $verdict (grade=$comparisonGrade) ==="
    if ($blockers.Count -gt 0) {
        Write-Output '  Acceptance gates NOT met (diagnostic only; not an accepted A/B verdict):'
        foreach ($b in $blockers) { Write-Output "    - $b" }
    }
}

exit $exitCode
