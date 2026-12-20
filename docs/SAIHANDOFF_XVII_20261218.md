# SAIHANDOFF XVII — VRV 0.5.2

Portable Maps completion, cross-mod compatibility, sustained benchmark
qualification, accumulation investigation, BatchPool live budgets, endurance
and release qualification. Source tree: `vrv` at `77ea725f82a7-dirty`,
version `0.5.2`. No Steam Workshop publication was performed.

## Wave I — Portable Maps: user integration

- The exporter is now native C++ inside the mission DLL:
  `src/shared/PortableMap.h`, `PortableMapJson.h`, `PortableMapHost.h/.cpp`
  (same resolver/status/conflict/transactional rules as `tools/vrv_portable.py`).
  No Python, PowerShell or terminal is launched by the game.
- **Map Editor**: new `Portable` tab (page 19, window `VrvEditorPortable`) with
  `Export portable map...` button, compatibility status, detail, output path
  and six missing-dependency lines (`vrv.editor.portable.*`). Opening the tab
  analyzes the saved map on disk; pressing Export writes a new package under
  `<profile>\Portable Exports\<stem>` (never overwrites; `-2`, `-3` suffixes).
  The source map folder is never changed. Built by
  `tools/New-EditorEnvironment.ps1` (`mod/Data/Config/Editor/vrv_editor_env.cfg`).
- **My Maps**: `My maps` page now has an `Export portable map` button next to
  Open. `MapPreparation.cpp` handles menu trip 13 (`kEXPORT_TRIP`), resolves
  the picked row from the pre-publish table/list snapshot, runs
  `ExportForMenu`, writes the status cfg (`vrv_mymaps_export.cfg`) and returns
  to Map Creator; the list window shows status and two dependency lines
  (`vrv.maps.portable.status/dep1/dep2`). `MyMaps.h` adds `kEXPORT_TRIP=13`.
  `New-MainMenu.ps1` generates the button/event/status controls and placeholder.
- **Normal Save**: unchanged stock-clean behaviour (Addendum A): `.bzn` keeps
  stock DLL/craft names, `.inf` is stock-clean, VRV sandbox/ride/extraOptions
  live in `.vrvmeta`. Verified again by the live editor save (below).
- **Statuses** remain `STOCK COMPATIBLE`, `PORTABLE WITH INCLUDED ASSETS`,
  `MOD DEPENDENCY REQUIRED`, `VRV RUNTIME REQUIRED`, `UNVERIFIED`; the UI never
  claims confirmation in game (the tab says status needs in-game confirmation).
- **Conflict/permission rules**: map-local + project-owned VRV assets are copied
  transitively under `assets/` with preserved relative paths; conflicts are
  namespaced `vrvpm_<sha8>_<name>` and text/BZN references rewritten; VSR and
  third-party packs are never copied without explicit permission; whole mods
  are never copied; global resources are never overwritten; output is a new
  folder and self-verified before atomic commit.
- **Verification**:
  - `PortableMapTests.cpp`: 72 checks PASS (/Od//O2, /W4 /WX); Python
    `test_vrv_portable.py`: 12 tests PASS.
  - `Test-PortableMapCore.ps1`: PASS; real `Gram` map export byte-identical to
    the Python oracle (13 files; manifest/report/metadata/file hashes).
  - In-game host (`VRV_SCENARIO=portableexport`, hidden isolated profile):
    `vac1_1` -> `STOCK COMPATIBLE` and conflict source ->
    `PORTABLE WITH INCLUDED ASSETS`; both source folders unchanged;
    `check_portable_parity.py` reports packages identical to Python (11 and 12
    files). Test DLL `4e362dfe...`/`197ad39a...`; fresh package host path
    exercised in `portable-ingame/`.
  - `Test-EditorEnvironment.ps1` 8536 checks PASS; `Test-MyMaps.ps1` 36 checks
    + wiring PASS; `Test-MainMenu.ps1` 134 files PASS; `Test-EditorSave.ps1`
    73 checks PASS.
- **Honest gap**: a physical mouse click on the editor tab / My Maps button was
  not automated; the cfg wiring is checked statically and the same host
  functions (`AnalyzeForMenu`/`ExportForMenu`) were exercised live in the game.

## Wave II — Cross-Mod Compatibility

Clean stock environment (created at `vrv/build/xvii-clean-stock`, removed
after the receipts; recreate with `bzea/lab/New-CleanStockEnv.ps1`) was made
without modifying the owner install: 37 hardlinked stock root binaries, stock
`Missions` DLLs (VrvPrepare excluded), junctions to read-only stock
`bz2r_res`, `maps`, `bz2r_loc`, `Data`, `movies`. No VRV/VSR files in it.

| Scenario | Result | Evidence |
|---|---|---|
| VRV saved map -> portable export -> clean stock mission | PASS | `stock-mission-t954_test_map-20261218T074605`, `...080130` |
| VRV map (vac1, stock-compatible) -> clean stock mission | PASS | `stock-mission-vac1_1-20261218T074531`, `...075117` |
| Conflict-isolated package -> clean stock mission | PASS | `stock-mission-vac1_1-20261218T075117` |
| Stock chilli -> portable export -> clean stock mission | PASS | `stock-mission-chilli-20261218T075526` |
| VSR + clean stock mission | PASS | `vsr-mission-t954_test_map-20261218T075134` |
| VRV mission (fresh native package) | PASS | `vrv-mission-t954_test_map-20261218T082000`, `vrv-mission-vac1_1-20261218T082203` |
| VRV editor open/save/reload | PASS | `editorsave-20261218T072643-75d7a7c1`, `...075728-8096a396` |
| Stock -> VRV -> Save -> Stock | PASS | chilli saved in VRV editor -> export -> clean stock mission (`stock-mission-t954_test_map-20261218T080130`) |
| VRV -> Save -> VRV | PASS (save + game.load reload) | `editorsave-...072643-75d7a7c1`; `gameLoaded=true`, 0 errors; test-hook reload line absent because game.load does not reattach DLL |
| Stock / VSR editor save round trips, VRV -> Stock -> Save -> VRV, VSR -> VRV -> Save -> VSR, other mods | UNVERIFIED | public 2.0.185 `/edit` did not produce editor run code (`UNVERIFIED_EDITOR_NOT_CONFIRMED`); stock/VSR editor save is not scriptable without bundled editor hooks; no second clean machine |

Live VRV editor save proof: saved project has `t954_test_map.bzn/ter/trn/sky/wat/inf/des/vrvmeta` +
preview `.dds`, the `.inf` has no `[VRV]`/`ExtraOptions`, `.vrvmeta` has
`sandbox = 1`, source folder hashes unchanged; reloading `t954_test_map`
entered `[RUN]` with 0 load errors. VSR/other mods' assets are not copied
without permission; `MOD DEPENDENCY REQUIRED` is the honest default.

## Wave III — Sustained Benchmark Qualification

Campaign: `vrv/docs/evidence/SAIHANDOFF-XVII/sustained-campaign`
(plan, records, logs, frame traces, summaries, analysis). 5 sizes x (A/A pair +
ABBA block A=previous test build `d87233ff...`, B=current candidate
`ecee53f3...`), 40 s (10 s warm-up) hidden isolated profiles. 25/30 initial
runs valid; 5 lost foreground (<90% gameplay windows) and were rerun once
(`20-abba-B2`, `40-aa-1`, `60-abba-B1`, `80-abba-A1`, `120-abba-B2`).
All final cells are valid by the strict foreground/escape/count gates
(`analysis.json`).

| Size | A/A FPS (delta) | ABBA A FPS | ABBA B FPS | ABBA delta | A/B drift | Private max A/B MB |
|---|---|---|---|---|---|---|
| 20 | 89.07 / 88.70 (-0.415%) | 57.77, 55.53 | 57.13, 54.20 | -1.739% | -3.88% / -5.13% | 773-778 / 763-782 |
| 40 | 31.43 / 32.33 (+2.864%) | 31.93, 35.53 | 40.57, 38.23 | +16.81% | +11.28% / -5.77% | 776-802 / 775-779 |
| 60 | 25.80 / 25.30 (-1.938%) | 25.27, 25.63 | 29.47, 26.47 | +9.902% | +1.43% / -10.18% | 817-851 / 807-821 |
| 80 | 29.07 / 30.03 (+3.302%) | 22.53, 22.17 | 31.33, 22.60 | +20.649% | -1.60% / -27.87% | 823-850 / 837-845 |
| 120 | 20.07 / 15.37 (-23.418%) | 21.00, 16.00 | 16.37, 12.87 | -20.973% | -23.81% / -21.38% | 894-898 / 876 |

The machine was shared (~480-540 processes, CPU near 100%), and both same-DLL
A/A and ABBA drift exceed any plausible effect. **Performance status:
INCONCLUSIVE / NOT_VERIFIED; no FPS gain is claimed.** Control telemetry
(foreground fraction, escape windows, camera fixed anchor, settings/CPU/GPU
clock/background process manifests, TPS/frames/p50/p95/p99, private bytes,
working set, virtual address space, objects, holes) is recorded in each
`manifest.json`/`system.csv`/`summary.json`.

**40v40 anomaly investigation**: the XVI 40v40 high result was invalid. Its
`Perf window` lines show `esc 10.02s` (escape menu open) and `fg fps 0.0` for
three windows (`foreground_fraction 0.145`); the summary counted paused/menu
frames from the frame CSV. In this campaign's valid 40v40 runs FPS sits between
20v20 and 60v60 (31-40 FPS) and shows no anomaly. The summarizer now marks such
runs invalid (`validity.contaminated`), and old summaries were regenerated.

## Wave IV — Accumulation Investigation

Telemetry run: hidden sustained 120v120, 10 s warm-up + 40 s record
(`telemetry-120v120/VRV.log`, `accumulation-analysis.json`). Living craft
240 (+ player). Object handles grew 241 -> 571 (+330); decal marks 0 -> 8403
(attached 2760, ground 5643).

Findings (independent code analysis + telemetry):
- **Stock scrap `npscr1/2/3`**: 87+80+77 = 244 of the +330. Created by stock
  craft death (`ScrapClass1..3`), `lifeTime 180 s` (+variance); fixture has no
  scavengers/recyclers. VRV `WorldRules::CleanUpScrap` caps loose scrap at
  1024 and removes the oldest down to 960 (proven in longer logs); 40 s is
  below the cap. Normal stock/test-workload debris, not a VRV leak.
- **Pilots `ispilo`/`fspilo`**: 25+37 = 62; stock 30% ejection on craft death.
  VRV sets `ivar28 = 0` in defaults/skirmish/MPI maps ("Pilot lifespan
  unlimited", vs stock default 120 s), so with no recycler/boarding target
  they persist; normal in 40 s Instant too, but `ivar28=0` is a real VRV
  configuration deviation worth owner review.
- **Classic wrecks `vrv_wreck_*`** (4-10 live) and **ragdoll bodies
  `vrv_body_*`** (3-10 live): bounded by 4/4.5 s and 4/6 s engine lifespans;
  ragdolls have `MaxBodies=24` + eviction; no leak.
- **Structures growing**: engine object registry (scrap/pilots/wrecks),
  `CombatVisuals::Marks` slots/attached refs/parent groups/spatial regions
  (8403 slots, 11 regions, 167 parent groups at t=40), draw traversal and
  bounds recomputes. `Marks::Push` evictions call `FlushDirty` per eviction;
  ranges recompute per dirty cell.
- **Correlation**: holes vs hole draw ms r=0.959; hole ms/frame vs holes
  r=0.993; objects vs hole ms/frame r=0.992; frames vs holes r=-0.858 (more
  marks and object discovery coincide with longer frames). Hole drawing is a
  real scaling cost, but it is the persistent decal feature (effective sparse
  cap 16,384) at `decalLife=1600 s` in this profile; no gameplay/visual removal
  was applied. The only candidate optimization noted (batched dirty-bounds
  recompute instead of per-eviction `FlushDirty`) was **not applied** because
  the shared machine could not verify a non-regressive effect and the task
  forbids speculative changes. No objects, effects or gameplay data were
  deleted for FPS.

## Wave V — Native Rendering Optimization (BatchPool)

Offline CommandMarker suite PASS 627,574 checks (incl. 64/96/128 MiB budget
tests, overflow/writer/ordering parity). Live 60v60 runs with test-only
`VRV_BATCHPOOL_BUDGET_MIB` (64/96/128) in `batchpool-live*`:

| Budget | Applied bytes | Peak retained | Acquire failures | Budget evictions | Oversize releases | Valid foreground |
|---|---|---|---|---|---|---|
| 64 MiB | 67,108,864 | 1,271,592 B | 0 | 0 | 0 | yes (28.13 FPS) |
| 96 MiB | 100,663,296 | 717,600 B | 0 | 0 | 0 | yes retry (31.53 FPS) |
| 128 MiB | 134,217,728 | 717,600 B | 0 | 0 | 0 | no (focus lost; stats valid) |

No overflow, no uncontrolled growth (private bytes ~796-871 MB across arms),
no 32-bit address-space exhaustion (VA max ~1.5-1.6 GB), identical output
checks from CommandMarker, rollback/release safety via existing tests. Live
FPS comparison is not qualified because 128 MiB lost foreground and the
64/96 FPS difference is external-load noise. Status: `MEMORY_BUDGET_VERIFIED
PARTIAL` (offline + live retention/statistics safe; live FPS comparison not
usable).

## Wave VI — Endurance & Gameplay Parity

Real sustained runs (hidden isolated profiles, test build `197ad39a...`,
`VRV_TEST_HOOKS` only; exact fixture population counts maintained every
recorded second):
- **30-minute 40v40** (`endurance/30min-40v40/`): done at 1800 s (10 s
  warm-up), 1791 recorded samples, counts exact all samples, spawns 4247,
  objects 106 -> 1222 (max 1345), holes 595 -> 16384 (max 16398, effective
  16k clamp), mean frames/s 20.6, slowest recorded second 1680 ms, exit 0.
  Private bytes 184 -> max 905 -> 855 MB, working set max 802 MB, virtual
  max 1739 MB. The harness kept the fixture running to ~2100 s while waiting
  for its foreground-gated capture budget (frame capture is not used for any
  FPS claim); log rotation copied both `VRV-*.log` and `VRV.log`.
- **60-minute 20v20** (`endurance/60min-20v20/`): done at 3600 s, 3591
  recorded samples, counts exact all samples, spawns 6082, objects 45 ->
  1002 (max 1073), holes 568 -> 16386 (max 16397), mean frames/s 18.3,
  slowest recorded second 1740 ms, exit 0. Private bytes 196 -> max 885 ->
  787 MB, working set max 786 MB, virtual max 1677 MB.
- Foreground fractions were 0.19 (30 min) and 0.013 (60 min) because the
  machine was in use by other sessions; the runs are valid for stability,
  population, bounded memory/VA and cleanup behaviour, but their frame rates
  are NOT used for performance claims. No crash, no unbounded object/hole
  growth, no memory runaway.
- Repeated Save/Load, Satellite RTS transitions, Fog of War live matrix, mode
  switches and full restart loops were not automated in this pass; the live
  editor save/reload (Wave II) and offline Fog/WorldRules/Shape/checksum tests
  are the available alternatives. `ENDURANCE_VERIFIED = PARTIAL` and
  `GAMEPLAY_PARITY = UNVERIFIED` (no seedable RNG/canonical gameplay oracle).

- Offline lifecycle/parity checks PASS: `Test-MapFog.ps1` (81 fog + 26
  save-tail + wiring), `Test-EngineDyndataGuard.ps1` 35 checks,
  `Test-FrameAttribution.ps1` 160 checks, `Test-FrameWindow.ps1` 311 checks,
  `Test-ChecksumTrace.ps1` 22, `Test-SaveCompatibility.ps1` 6 executed legacy
  save checks, `Test-SaveShape.ps1` 50.
- `iface.dyndata`: guard active in every mission log (keeps only the control's
  own item, protects NODELETE/foreign keys); live run logs show "Control
  teardown guard: active" with zero wrong deletions; native tests cover
  own/leaf/foreign/NODELETE and unreadable names.
- `PresentTrace` limits: bounded at `kMaxSamples = 262144` samples (CSV
  `complete=false`, `capped=true` once reached). At 60 FPS that is ~72.8 min,
  at 100 FPS ~43.7 min, at 20 FPS ~218 min; 30/60-min runs at the low FPS of
  the shared machine stay below the cap, but a fast machine can cap a 60-min
  recording; readers must treat `complete=false` as bounded/partial. Frame
  loss/occlusion resets cadence without fabricating a spike.
- Live repeated Save/Load, Satellite RTS/Fog matrix, mode-switch and
  restart loops beyond the editor save/reload test are not automated in this
  pass: `GAMEPLAY_PARITY = UNVERIFIED` (engine AI RNG is not seedable; no
  canonical-hash oracle). Real editor save/reload is verified; offline save
  serialization (Fog/WorldRules/Shape) is verified; absence of crashes is not
  treated as parity.

## Wave VII — Independent Review / Orchestration

Two read-only independent agents reviewed (1) the portable exporter and UI
wiring and (2) accumulation lifecycle/source. Findings fixed before the final
native build:
- strict file reads (no silent empty/oversize dependency, hash cache not
  poisoned); shared self-verification before commit; absolute-path/unsafe-path
  checks; 20-char `VRV-only mission DLL` prefix; total-size bound for all
  outputs; UTF-8-safe JSON escaping/surrogate parsing; line-anchored
  missionName/[DESCRIPTION]; exact local lookup; first-stock-entry parity;
  text-BZN validations; README ASCII; no map copy on write;
- My Maps export no longer rejects shell-unsafe names, reads the pre-publish
  list snapshot (no wrong-row export after `Publish`), removes racing disk
  reads; shell status separator fixed; editor tab hides on native page change;
  host root discovery prefers repo package over local stale VRV when running a
  test overlay inside the repo;
- build rules: forward declaration/definition order fixes; `build.cmd` guard
  added for `Test-PortableMapCore.ps1`.
No conflicting files were edited by agents (read-only); benchmarks were serial.

## Wave VIII — Release Qualification

- Final stable native build of all six DLLs from the current source tree
  (18 December, evening): build id
  `0.5.2+native.77ea725f82a7-dirty.20261218T173816Z`, timestamp
  `2026-12-18T17:38:16Z` (`build/native/vrv-build-manifest.json`,
  `GeneratedBuildIdentity.h`). All `build.cmd` pre-build guards passed. Source
  is the same tree as the earlier 060446Z candidate; only the generated build
  identity changed after `UnitOrders.cpp` was restored.
- Fresh Workshop payload `dist/workshop/VRV` + `dist/VRV.zip`
  sha256 `56ba52f18c366086d3fa2cdaadd89c7f302179049e010c68e65e454a14b08f23`
  (259,988,394 bytes, 7,456 files); each packaged DLL hash equals the
  manifest (`strategy02`, `instant`, `deathmatch01`, `mpinstant`, `stratctf`,
  `vrvprepare` all MATCH). No test-hook markers (`VRV_TEST_HOOKS` scenarios,
  `TEST sustained:`, `VRV_SCENARIO`, `TEST editorsave`, `VRV_PORTABLE_TEST_BZN`)
  are present in the packaged Instant.dll. Package contains the Portable editor
  tab, My Maps Export button, export cfg exec, fresh UI configs and the
  updated CHANGELOG and Steam texts.
- `Test-WorkshopSetup.ps1` 44 checks PASS; `Test-WorkshopOutputs.ps1` 13
  checks PASS; `Test-PackageData.ps1` 20,497 checks PASS; `Test-BuildProvenance`
  43 + 16 checks PASS.
- Earlier Wave II live receipts were produced with the 060446Z candidate
  package (the same source tree; only the generated build identity differs):
  they prove `LOADED_BUILD_MATCH`, `manifest=COMPLETE_6`, `deploy=COMPLETE_MATCH`
  for that build; stock/VSR/clean-stock receipts use the shipped packages.
- Source pack: `New-VrvSourcePack.ps1 -Force` PACK-PASS, 20,858 files
  (source 894.63 MiB, archive 548.91 MiB, sha256
  `afddd44a525a99fd9f9dbae34e7e7ae13f3d960b71b9408fff12122440d5938a`); receipt
  in `docs/evidence/SAIHANDOFF-XVII/source-pack-verify.txt` (archive
  `vrv/build/audit-source-verify.zip`).

## Independent statuses (this pass)

- `OFFLINE_VERIFIED`: PASS (72 portable native, 12 Python portable, 8536
  EditorEnvironment, 36 MyMaps, 134 MainMenu, 73 EditorSave, 1249 MapCreator,
  17/20/12 MapCompatibility, 81/26 Fog, 627574 CommandMarker, 35 dyndata, 160
  FrameAttribution, 311 FrameWindow, 22 ChecksumTrace, 6/50 save, 43+16
  provenance, 44+13 Workshop, 20497 PackageData, 13 parity).
- `PORTABLE_EXPORT_VERIFIED`: PASS (native C++ + in-game host + Python oracle
  parity; source unchanged).
- `UI_INTEGRATION_VERIFIED`: PASS for cfg wiring + host functions exercised
  in-game; physical click path not automated.
- `STOCK_MAP_LOAD_VERIFIED`: PASS in clean stock env (vac1, conflict, saved
  map, chilli, VSR).
- `STOCK_MAP_PLAY_VERIFIED`: PASS (bounded direct launch to RUN; not manual
  long play).
- `CLEAN_MACHINE_VERIFIED`: PARTIAL (clean stock directory, not second OS/host).
- `STOCK_ROUNDTRIP_VERIFIED`: UNVERIFIED (stock editor save unavailable).
- `VSR_COMPATIBILITY_VERIFIED`: PARTIAL (mission load PASS; editor/save not
  automated).
- `OTHER_MOD_COMPATIBILITY_VERIFIED`: UNVERIFIED.
- `VRV_ASSET_PORTABILITY_VERIFIED`: PARTIAL (map-local/conflict inclusion
  verified live; VSR/third-party default dependency without permission).
- `ASSET_CONFLICT_ISOLATION_VERIFIED`: PASS (unit + live in-game export +
  clean stock load).
- `MAP_SEMANTIC_PARITY_VERIFIED`: PARTIAL (lossless schema round trip and
  canonical semantics; stock/VSR editor save round trips absent).
- `BENCHMARK_PROTOCOL_VERIFIED`: PASS (strict foreground/escape/count gates,
  serial runs, plan/records; prior XV protocol retained).
- `WORKLOAD_REPRODUCIBILITY_VERIFIED`: PARTIAL (fixture counts exact; AI RNG
  unseeded; shared-machine background load recorded).
- `PERFORMANCE_VERIFIED`: NOT_VERIFIED (Wave III INCONCLUSIVE; no FPS gain).
- `MEMORY_BUDGET_VERIFIED`: PARTIAL (offline budgets + live retention/stat
  safety; 128 MiB FPS run focus-invalid).
- `ENDURANCE_VERIFIED`: PARTIAL (continuous sustained battle;
  full repeated save/RTS/Fog/mode matrix not automated).
- `GAMEPLAY_PARITY`: UNVERIFIED.
- `FULL_HUNT_WORKLOAD_VERIFIED`: PASS (prior XV 5/5 300 s hunts; unchanged).
- `MPI_VERIFIED`: UNVERIFIED (no second Steam account/machine).
- `CUSTOMER_INCIDENT_STATUS`: OPEN (no customer logs/build/hardware).
- `EVIDENCE_COMPLETE`: PASS for bounded plain files under
  `docs/evidence/SAIHANDOFF-XVII/` (no archives, <8 MiB each; 601 files in the verified source pack).
- `RELEASE_CANDIDATE_STATUS`: LOCAL_CANDIDATE_BUILT_AND_VERIFIED,
  NOT_PUBLISHED; full acceptance not claimed because PERFORMANCE,
  GAMEPLAY_PARITY, full ENDURANCE, clean-machine and MPI remain unverified.

## Remaining risks / exact next actions

1. Run benchmark campaign on a quiet machine (foreground-locked, no external
   CPU load) for all five sizes; repeat A/A and ABBA until CI < target; do not
   reuse these noisy results for FPS claims.
2. Automate stock/VSR editor save round trips or document manual steps; clean
   machine needs a second installation/OS.
3. Live repeated Save/Load, Satellite RTS/Fog matrix, mode switches and
   restart endurance around the 30/60-min runs.
4. Seedable gameplay oracle or invariant comparator; currently only unit and
   scenario invariants.
5. MPI needs second Steam account B and second machine (manual UAC/login).
6. Customer 1-2 FPS incident needs customer logs/build/hardware.
