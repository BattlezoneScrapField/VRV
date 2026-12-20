# SAIHANDOFF XV — VRV performance and acceptance (17 December 2026)

Preserved from the night-shift-2 handoff (VRV 0.5.2, source vrv_17.12.26-T13-34-48.zip;
mode autonomous / quality > time). Previous unfinished product acceptance
requirements remain active. Local builds, isolated launches, profiling, stress
and multiplayer tests are authorized; publishing to Steam Workshop is not.

## Audit verdict carried forward

Independent external audit: 16/16 Python tests passed, all seven measurement
tool SHA256 identities matched the archive, four earlier critical findings
remained unresolved, two additional critical acceptance defects were reproduced
(Quarry smoke campaign: zero qualified pairs; measured build differed from the
final candidate; archived TPS values invalid; no global FPS gain established).

## Wave I — acceptance defects

- **XV-P0-01 cross-campaign aggregation.** Controlled aggregation is now keyed
  by `(campaignId, map, scenarioIdentity, baselineManifestSha256,
  candidateManifestSha256, measurementToolVersion, measurementToolSha256,
  control)`. Independent campaigns, candidates, protocols and A/A controls are
  never pooled. Duplicate run identities are detected globally and reject the
  pair; acceptance is blocked. Negative control: 3 campaigns x 2 pairs never
  becomes one 6-pair scenario; protocol/control split does not pool.
- **XV-P0-02 terminal evidence.** Explicit semantics: NORMAL_COMPLETION
  (`completed.txt` + valid `exit=0`), INTENTIONAL_HARNESS_STOP (documented
  `termination-receipt.json`: authorized=true, kind=HARNESS_STOP, exitCode,
  reason, timestamp), UNEXPECTED_EXIT (`exit!=0`), TIMEOUT (`timeout.txt`),
  CRASH (crash log), MISSING_EXIT / MALFORMED_EXIT. Completion markers never
  override missing, malformed, contradictory or non-zero exit evidence.
- **XV-P0-03 evidence completeness.** Independent `evidence_findings`,
  `evidence_complete` and `evidence_resolved` states; environmental
  contamination stays in `external_findings`. An unresolved evidence defect
  blocks candidate/release acceptance unless a valid `disposition.json`
  (EXCLUDED_ENVIRONMENTAL or EXCLUDED_PROTOCOL with reason and timestamp)
  explicitly disposes of it.
- **XV-P0-04 campaign reconciliation.** `Run-Abba.ps1` writes one unique
  campaign directory per campaign and an immutable `campaign-*.json` plan.
  Every planned launch gets an `attempts/<runId>.attempt-N.start.json` receipt
  BEFORE the probe is launched and a `...result.json` receipt carrying the
  child probe's actual `$LASTEXITCODE`. Adaptive stopping writes
  `adaptive-termination.json` (completedBlocks, settled, planSha256). The
  summariser reconciles planned runs to started/completed/rejected/missing/
  retried/skipped, validates every run field, exact arm hashes, manifests,
  probe SHA/version and control flag against the plan, rejects duplicate run
  identities, excludes foreign/old campaign runs, and reports plan errors.
  Adaptive summaries run on the current campaign directory only.
- **XV-P0-05 simulation telemetry.** Root cause found in the producer:
  `DLLAPI Update()` called `vrv::video::ArmPerformance()` every mission turn;
  `CaptureHost::ArmPerformance()` unconditionally called
  `PresentTrace::ResetTelemetry()` -> `frameWindow.Reset()`. The FrameWindow
  was therefore cleared ~20 times per second, leaving 1–7 frames and a
  0.01–0.04 s window while `windowTurns` accumulated a 10 s count (e.g. 40650
  TPS). Fixed: `PresentTrace::Arm()` resets telemetry only on its
  Configured -> Recording CAS transition; `CaptureHost::ArmPerformance()` only
  calls Arm(). `FrameWindowTests` now covers repeated Arm (311 checks, Debug
  and Release). Mission DLLs log `Mission TPS: <n>` at runtime (Strategy02
  and Instant Mission); the engine-documented rates are 10/15/20/30/60 with
  default 20 (API-REFERENCE EnableHighTPS; MISSION-ABI BZCC_DEFAULT_TPS).
  The parser now rejects windows outside 8–12.5 s, impossible class/foreground
  time budgets, logged TPS that disagrees with turns/duration, foreground TPS
  away from an allowed engine rate, inconsistent nominal rates, insufficient
  Perf-window coverage of the measured gameplay interval, present-count
  coverage below 50 % of capture rows, and fps mismatch to capture (0.5–2x).
  `MAX_PLAUSIBLE_TPS` is derived from the 60 TPS engine cap, not 100000.
  Archived raw log values (CAND-2: 8 windows, 1626 turns, wall 0.04 s, fg
  0.10 s) are preserved in `tools/tests/fixtures/archived-cand2-perf-windows.txt`
  and reproduced as a rejected regression fixture.
- **XV-P0-06 performance vs reliability.** `release-status.json` reports
  independent `evidence_complete`, `reliability_acceptable`,
  `performance_acceptable` (+ `performance_status`), `gameplay_parity` and
  `release_acceptable` (`candidate_acceptable` and `candidate_acceptance_scope`
  remain reliability/evidence-only). Pre-measurement tolerances:
  mean FPS -2 %, 1 % low -5 %, 0.1 % low -8 %, P99 +5 %, P99.9 +8 %,
  TPS fg/wall -2 %, peak working set/private/virtual +10 %, product failures
  0. A 95 % CI wholly beyond the line is REGRESSION; a CI crossing the line
  is INCONCLUSIVE (never equivalence because p > 0.05). Negative control:
  BASE=100 / CAND=50 FPS gives mean -50 %, CI [-50,-50], WORSE/REGRESSION;
  reliability may still be acceptable but release_acceptable is false and
  performance_acceptable is false. Gameplay parity remains UNVERIFIED until a
  separate gameplay oracle is run.

## Waves IV–VIII — open acceptance work (not claimed complete)

- Real clean A/A control and final-candidate ABBA campaign (>= 6 qualified
  pairs/map, Quarry + six-map campaign) with final packaged binaries.
- Actual fixed-telemetry game probe and A/A variance measurement.
- Wave V optimization: StaticDecalCache::Emit (6.4 % exclusive), then
  TerrainCellCache / Marks::Nearby, then engine hotspots with correctness
  oracles and independently measured benefit.
- BatchPool Flush/overflow review and thread-local ownership audit; Fog of War
  manual/live matrix.
- Full 300 s Hunt scenarios 20v20..120v120, 30/60-minute endurance, repeated
  missions, save/load, multis, two-machine MPI, historical customer 1–2 FPS
  incident remain open.
- Audit evidence packaging (include VRV.log and Battlezone logs), stale doc
  discrepancies (CommandMarker 624660 vs 624800, provenance 56 vs 60, Python
  tests 15 vs 16, tactical suite 506.3 vs 282.7 s), final local package.

## Verification receipts in this working tree (17 December 2026)

- `tools/tests/test_summarize_perf.py`: 16/16 pass.
- `tools/tests/test_handoff_xv.py`: 10/10 pass (P0-01..06 exact negative
  controls, including 3-campaign split, exit=7 with completed.txt, missing
  candidate capture, campaign plan/receipts/foreign/duplicate/adaptive skip,
  archived CAND-2 fixture, exact 10000/5000 TPS synthetic reproduction,
  -50 % FPS REGRESSION and uncertainty handling).
- `tools/tests/Test-PerfIdentity.ps1`: 46 checks pass.
- `tools/Test-FrameWindow.ps1`: 311 checks pass in Debug and Release
  (including repeated Arm() must not clear FrameWindow).
- `build.cmd native` completed successfully (all pre-build tests passed);
  rebuilt DLLs and manifest:
  `0.5.2+native.77ea725f82a7-dirty.20261217T124654Z`.
  Evidence: `docs/evidence/SAIHANDOFF-XV/`.
- Real isolated Quarry probe on the rebuilt DLLs (60 s, BASE):
  `docs/evidence/SAIHANDOFF-XV/real-probe-quarry-60s/README.md`.
  `Mission TPS: 20`; 6 Perf windows of 10.00–10.02 s; 1223 turns over 60.06 s;
  `pw_tps_fg = 20.00`, `pw_tps_wall = 20.36` (previously 6666..40650);
  COMPLETE, exit=0, provenance OK, qualification OK. One 1074 ms startup frame
  in the first window remains a product finding `LONG_STALL(pw_long=1,
  max_ms=32.1)`. This is a telemetry validation run, not an A/A or ABBA
  acceptance result.

## Independent statuses at hand-off

- OFFLINE_VERIFIED: YES (Python 26/26, identity 46, FrameWindow 311 x2,
  native build and pre-build suite passed).
- BENCHMARK_PROTOCOL_VERIFIED: P0 code paths repaired and tested; NOT yet
  verified by a clean A/A control campaign.
- CAMPAIGN_ISOLATION_VERIFIED: P0-04 unit/reconciliation tests pass; no live
  multi-campaign Run-Abba campaign has been run yet.
- SIMULATION_TELEMETRY_VERIFIED: producer/parser repaired and confirmed by the
  real Quarry probe above; simulation parity acceptance still needs the clean
  campaign.
- EVIDENCE_COMPLETE: only for the probe and test receipts; full audit evidence
  packaging (all logs, final campaign plan/receipts) remains open.
- PERFORMANCE_VERIFIED: NO (no clean >=6-pair ABBA, no established global FPS
  gain; archived TPS values invalid and not reused).
- RELIABILITY_VERIFIED: NO (reliability report now separate; only one probe run
  with a startup long stall).
- MEMORY_BUDGET_VERIFIED: offline budget data retained; live 30/60-minute
  measurement open.
- FULL_HUNT_VERIFIED: NO (20v20–120v120 300 s scenarios not run).
- ENDURANCE_VERIFIED: NO (30/60-minute runs not run).
- GAMEPLAY_PARITY: UNVERIFIED (no gameplay oracle in this delta).
- MPI_VERIFIED: NO (two-machine MPI not run).
- CUSTOMER_INCIDENT_STATUS: OPEN (historical 1–2 FPS incident not reproduced
  or resolved).
- RELEASE_CANDIDATE_STATUS: NOT_RELEASED — P0 repairs are in place, but clean
  A/A + final-candidate campaign, final packaging verification, Wave IV–VIII
  validation and audit remain open.

## Campaign results and final local candidate (17 December 2026, later run)

- Final local candidate rebuilt and packaged:
  `0.5.2+native.77ea725f82a7-dirty.20261217T162945Z`
  (`dist/VRV.zip` sha256 `5c6485b2f3245f92738c2991da576d2a6c06ffd2565e9631c5aa3bbdb4601c6a`;
  all six packaged DLL hashes verified equal to `build/native`).
  `Test-WorkshopSetup` 44 checks and `Test-WorkshopOutputs` 13 checks PASS.
- Clean **A/A control campaign** (`campaign-20261217T173435Z-68be29cd`,
  final arm both sides, Quarry, 3 blocks x 2 pairs = 6 pairs, 90 s):
  12/12 runs completed and qualified, plan reconciliation 12/12, 0
  missing/foreign/duplicate/rejected, forensics with external CPU attribution
  and foreground lock. Statistics: mean FPS delta +3.0 %, CI95
  [-42.1, +48.1] %, INCONCLUSIVE; the machine's own A/A spread is therefore
  the noise floor. `evidence_complete=true`, `reliability_acceptable=true`,
  `performance_status=CONTROL_ONLY`.
- Clean **baseline-vs-final ABBA campaign** (`campaign-20261217T180814Z-fb508baf`,
  baseline-equivalent arm `...20261217T133017Z` vs final
  `...20261217T162945Z`, Quarry, 6 pairs, 90 s): 12/12 qualified, plan
  reconciliation 12/12. Mean FPS relative mean +1.80 %, CI95
  [-26.21, +29.80] %, NO_SIGNIFICANT_EFFECT / INCONCLUSIVE; 1% low -6.91 %
  CI95 [-34.93, +21.11]; 0.1% low -9.32 %; P99 +14.85 %; P99.9 +22.09 %;
  TPS fg +0.007 % and wall -0.185 % (both ACCEPTABLE); memory +0.55/0.75/-
  0.23 % (all within 10 % tolerance). `evidence_complete=true`,
  `reliability_acceptable=true` (0 product failures, 0 catchups, 0 long
  stalls), `performance_acceptable=false`, `gameplay_parity=UNVERIFIED`,
  `release_acceptable=false`.
- Baseline-equivalent arm note: the older `base-052` bytes were no longer on
  disk. The baseline was rebuilt from the pre-optimization source with the
  corrected telemetry producer (otherwise the strict P0-05 parser would reject
  its windows) and without the Wave V writer optimization or Mission TPS log;
  its manifest is `...20261217T133017Z`. It is a production-equivalent arm,
  not a recovery of the lost `base-052` bytes.
- Wave V offline optimization (`CombatBatch.h` 16-byte colour block write) is
  byte-identical under `CombatDraw` 136,597 checks and gave a controlled
  fixture cached/legacy median ratio 0.235 -> 0.214 (~9 %, cached median
  276.6 -> 241.8 us/frame); live ABBA is inconclusive, so no FPS gain is
  claimed. Empty `Batch::Flush` now clears `overflowUsed`; `CommandMarkerTests`
  624,941 checks Debug+Release PASS.
- Evidence: `docs/evidence/SAIHANDOFF-XV/campaigns/` holds compressed
  originals (logs, CSV, plans, attempt receipts, full reports) and top-level
  JSON summarised receipts; old contaminated attempts stay under
  `build/performance/campaigns/` (not deleted).
- Foreground lock: the probe now calls `LockSetForegroundWindow` while the
  game is foreground to stop background windows stealing focus; the first
  contaminated A/A/ABBA attempts and their `focus-log.txt` attribution remain
  in `build/performance/campaigns/`.

## Updated independent statuses

- OFFLINE_VERIFIED: **YES** (Python 16+11 tests, identity 49 checks,
  FrameWindow 311 x2, CommandMarker 624941 x2, CombatDraw 136597 x2,
  CombatVisuals 579809 x2, MapFog, GamePrefs 2,161,250, DrapedRoute 51 x2,
  native build and package checks).
- BENCHMARK_PROTOCOL_VERIFIED: **YES** (clean A/A and ABBA: 6/6 qualified
  pairs each; plan reconciliation 12/12; evidence schema complete).
- CAMPAIGN_ISOLATION_VERIFIED: **YES** (unique campaign dirs, immutable plans,
  attempt start/result receipts, reconciliation; foreground-locked runs).
- SIMULATION_TELEMETRY_VERIFIED: **YES** (real probe: Mission TPS 20, six
  10 s windows, TPS 20.00/20.36, valid windows across all 24 campaign runs).
- EVIDENCE_COMPLETE: **PARTIAL** (P0/campaign evidence archived; full audit
  bundle with Fog manual matrix/endurance/Hunt remains).
- PERFORMANCE_VERIFIED: **NO** (ABBA INCONCLUSIVE; no established FPS gain).
- RELIABILITY_VERIFIED: **YES for local Quarry campaigns** (0 product
  failures/catchups/long stalls; `reliability_acceptable=true`); full-scenario
  reliability still open with Hunt/endurance.
- MEMORY_BUDGET_VERIFIED: **PARTIAL** (offline budget + campaign peak memory
  data; 64/96/128 MiB live 30/60 min endurance not run).
- FULL_HUNT_VERIFIED: **NO** (20v20–120v120 300 s not run).
- ENDURANCE_VERIFIED: **NO** (30/60 min not run).
- GAMEPLAY_PARITY: **UNVERIFIED**.
- MPI_VERIFIED: **NO** (two-machine MPI needs account-B/manual Steam login;
  `.freebuff/vrv-mpi-lab` is absent and `VRV-MPI-Lab/Setup.cmd` needs UAC and
  a human login).
- CUSTOMER_INCIDENT_STATUS: **OPEN** (customer logs/build/hardware missing).
- RELEASE_CANDIDATE_STATUS: **NOT_RELEASED** (package is prepared locally,
  all hashes verified; performance inconclusive, gameplay parity/full
  Hunt/endurance/MPI open; Steam Workshop not touched).

## Full Hunt 300 s runs (Wave VII, 17 December 2026)

Test-hooks `build/test/Instant.dll` (sha256 f185255f...; built from current
source with VRV_TEST_HOOKS) run through `bzea/lab/Measure-Hunt.ps1 -Seconds
300 -Map vrv_new_blank.bzn -Foreground`; evidence
`docs/evidence/SAIHANDOFF-XV/hunt-300s/`.

- 20v20: 300.0 s capture, done at 300 s, enemy gone -1 s (ours 0, enemies
  remain), peak 160 objects / 2740 holes, mean 132.1 FPS, max 36.5 ms,
  slowest second 1011 ms, exit 0, guard 6/0/0/0.
- 40v40: 300.0 s, done 300 s, enemy gone -1 s, peak 275 / 5301, mean 92.5
  FPS, max 102.1 ms, slowest second 1026 ms, exit 0, guard 3/1/0/0.
- 60v60: 300.08 s, done 300 s, enemy gone -1 s, peak 442 / 10883, mean 50.9
  FPS, max 133.1 ms, slowest second 1101 ms, exit 0, guard 4/0/0/0.
- 80v80: 300.01 s, done 300 s, **enemy gone 135 s**, peak 579 / 15890, mean
  56.8 FPS, max 101.4 ms, slowest second 1041 ms, exit 0, guard 5/0/0/0.
- 120v120: 300.0 s, done 300 s, **enemy gone 153 s**, peak 737 / 16392, mean
  55.7 FPS, max 101.0 ms, slowest second 1030 ms, exit 0, guard 5/1/0/0.

All five wrote done.txt/completed.txt, kept near-real-time simulation, had 0
bad/lost bits and 0 catch-ups. 20/40/60 did not eliminate the enemy within
300 s (our force destroyed); 80/120 completed Hunt. FULL_HUNT_VERIFIED is
therefore PARTIAL (full workload 5/5, enemy eliminated 2/5).
30/60-minute endurance, Fog live matrix, repeated missions/save-load/map
changes/large selections/Satellite RTS/native model drawing and two-machine
MPI remain open.
