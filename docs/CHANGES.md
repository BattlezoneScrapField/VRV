# Changes against the BZ2 1.3 public DLL source

## 0.5.2 — SAIHANDOFF XV–XVII: native portable map export, cross-mod runs, sustained campaign, BatchPool live budgets

- **`src/shared/PortableMap.h`, `PortableMapJson.h`, `PortableMapHost.h/.cpp`**
  (new): the portable map exporter is native C++ inside the mission DLL (no
  Python or PowerShell is started by the game), following the same resolver,
  status, conflict and transactional rules as `tools/vrv_portable.py`.
  Packages are written under `<profile>\Portable Exports\<stem>`; the source
  map folder is never changed and an existing package is never overwritten
  (`-2`, `-3` suffixes). Statuses: `STOCK COMPATIBLE`, `PORTABLE WITH INCLUDED
  ASSETS`, `MOD DEPENDENCY REQUIRED`, `VRV RUNTIME REQUIRED`, `UNVERIFIED`.
  Map-local and project-owned VRV assets are copied transitively under
  `assets/`; conflicting names are namespaced `vrvpm_<sha8>_<name>` and text
  and BZN references are rewritten; VSR and third-party packs are never copied
  without permission; whole mods and global resources are never copied or
  overwritten; the staged package is self-verified before the atomic commit.
  Strict file reads (no silent empty/oversize dependency), absolute/unsafe
  path checks, 20-char `VRV-only mission DLL` prefix, bounded total output
  size and UTF-8-safe JSON escaping/surrogate parsing.
- **`src/shared/MapCreator.h`, `MapCreatorHost.h`, `EditorTerrainHost.cpp`,
  `tools/New-EditorEnvironment.ps1`, `mod/Data/Config/Editor/vrv_editor_env.cfg`**:
  Map Editor **Portable** tab (page 19, window `VrvEditorPortable`) with an
  `Export portable map...` button, compatibility status, detail, output path
  and six missing-dependency lines (`vrv.editor.portable.*`). Opening the tab
  analyzes the saved map on disk; Export writes the package, and the tab hides
  when the native page changes. `MapSidecar` reads the map's `.vrvmeta` from
  the game's indexed files first, then the newest copy under the profile's
  addon folder.
- **`src/shared/MyMaps.h`, `MapPreparation.cpp`, `tools/New-MainMenu.ps1`,
  `mod/Data/Config/Shell/vrv_shell_maps.cfg`, `vrv_mymaps_list.cfg`**:
  `Export portable map` button next to Open; `kEXPORT_TRIP = 13`. The export
  resolves the picked row from the pre-publish `My maps` list snapshot (stem
  lookup via `RowFromSelection`/`RowStem`/`TableRowByStem`, so a Publish
  cannot shift the exported row), writes the status cfg
  `vrv_mymaps_export.cfg` and returns to Map Creator showing status and two
  dependency lines (`vrv.maps.portable.status/dep1/dep2`). The map extension
  table includes `.vrvmeta`.
- **`src/shared/EditorSave.h`, `EditorSaveHost.cpp`, `EditorTerrainHost.cpp`,
  `MapCompatibility.h`**: a normal editor Save writes stock-clean `.bzn` and
  `.inf` (no `[VRV]` section or `ExtraOptions`); VRV sandbox/ride/extraOptions
  metadata lives in the `.vrvmeta` sidecar beside the map; BZN version 1203 is
  accepted; the project copy carries `.vrvmeta`. Live editor save/reload:
  source folder unchanged, `.inf` stock-clean, `.vrvmeta` carries `sandbox = 1`,
  reload enters `[RUN]` with 0 load errors.
- **`src/shared/GamePrefs.h`, `GamePrefsHost.cpp`, `EngineMapFog.h`**: Fog of
  war settings and the `game.cheat bzradar` `Cheat fog off` switch (T-1116);
  regenerated `vrv_shell_prefs.cfg` and `docs/iface/GAMEPREFS.md`.
- **`src/shared/PerformanceCapture.h`, `CaptureHost.h` (SAIHANDOFF XV-P0-05)**:
  `PresentTrace::Arm()` resets telemetry only on its Configured → Recording
  transition; repeated arming from `Update()` no longer clears the FrameWindow
  every turn (1–3 frames, impossible TPS). `InstantMission.cpp` and
  `VRVStrat.cpp` log `Mission TPS: <n>` so the summarizer can bind Perf
  windows to the declared engine rate.
- **`src/shared/VrvTestHooks.h`**: test-only scenarios for the in-game
  portable export (`VRV_PORTABLE_TEST_BZN`) and live editor save (`editorsave`);
  compiled only with `build.cmd test`.
- **`tools/Test-PortableMapCore.ps1`, `Test-PortableMap.ps1`,
  `tools/tests/PortableMapTests.cpp`, `tools/tests/test_vrv_portable.py`,
  `tools/tests/check_portable_parity.py`, `tools/vrv_portable.py`**: 72 native
  checks (Debug and Release), 12 Python tests, and byte-identical package
  parity with the Python oracle (13-file Gram map; in-game exports 11 and 12
  files identical). `Test-PortableMapCore.ps1` is a `build.cmd` guard.
- **`tools/Test-EditorEnvironment.ps1`, `Test-MyMaps.ps1`,
  `Test-MapCompatibility.ps1`, `Test-EditorSave.ps1`, `Test-MainMenu.ps1`**:
  Portable tab wiring and analysis/export host coverage (8536 Editor
  Environment checks, 36 MyMaps + wiring, 20 MapCompatibility, 73 EditorSave,
  134 MainMenu files).
- **`tools/Summarize-Perf.py`, `Run-Abba.ps1`, `Measure-Map-Perf.ps1`,
  `Measure-VrvMission.ps1`, `VrvMissionProvenance.ps1`, `Test-SummarizePerf.ps1`,
  `VrvPerfIdentity.ps1`, `tests/test_summarize_perf.py`,
  `tests/Test-PerfIdentity.ps1`**: strict mission provenance and the promoted
  performance lab (T-1114); six-pair minimum, 95 % CI, 95 % t-CI and sign test,
  campaign/block/run/pair identities, protocol rejections, controlled vs
  reliability receipts. `Test-MeasureProvenance.ps1` 45 → 60 checks.
- **`tools/tests/CommandMarkerTests.cpp`, `tools/Test-BatchPoolBudget.ps1`**:
  BatchPool 64 MiB aggregate retention budget, LRU eviction, oversize release,
  workload hysteresis and the 16/32/64/128 MiB benchmark (VRV-819);
  CommandMarker 627,574 checks.
- **Build/package**: `build.cmd native` guards passed (all pre-build scripts)
  and built the six native DLLs `0.5.2+native.77ea725f82a7-dirty.20261218T173816Z`;
  revision prior build `0.5.2+native.77ea725f82a7-dirty.20261218T060446Z`
  recorded in `docs/evidence/SAIHANDOFF-XVII/`.

## 0.5.2 — SAIHANDOFF XVIII: experimental batched dirty-bounds recompute (20 December 2026)

- **`src/shared/CombatVisuals.h` (`Marks`)**: experimental batched dirty-bounds
  recompute, off by default. `SetDeferredBounds(true)` makes `Expire`, `Push`
  eviction, `Remove`, `DropParent` and `DropParentHandle` only mark dirty
  cells, regions and parent groups; `FlushDirty()` runs once at the start of
  the next `Nearby()` (or when batching is turned off, or `Clear()` discards
  pending work). Bounds handed to `acceptCell`/`acceptParent`, reject
  counters, visit order and early-exit budget cuts are identical to the eager
  path; only the number of recomputes drops. Region erasure timing can reorder
  `regions_` (and with it the `acceptCell` call order) but never the sorted
  `(distance, head)` ground visit order.
- **Switch**: `vrv.exp.markbatch` (created in
  `mod/Data/Config/Escape/vrv_heal_vars.cfg` and in the
  `tools/New-InstantPages.ps1` generator, default `0`, range `0..1`), read
  every `Turn()` by `CombatVisualsHost`. Test builds (`VRV_TEST_HOOKS`) also
  accept `VRV_MARK_BATCH=1` from the environment for same-DLL A/B probes.
  Off by default: no live FPS gain is claimed until a quiet-machine
  measurement confirms one.
- **Tests**: `tools/tests/CombatMarksBenchAndDiffTests.cpp` adds
  `RunBatchedBoundsSuite()` and `VerifyBatchedParity()` — dense single-cell
  capacity bursts, 500-step adversarial mixed workload (attached/ground,
  sparse, removes, expirations, parent drops, toggle off/on), group-radius
  dirtiness, `Clear()` with pending work, and exact acceptCell/acceptParent
  bound equality. **80,450 differential checks PASS**; microbenchmark (one
  dense 1024-mark cell, 60 evicting pushes + query per frame, 200 frames):
  eager 39.35 ms / 12,000 recomputes / 12,276,000 visited marks vs batched
  2.71 ms / 200 recomputes / 204,800 visited marks (captured in
  `docs/evidence/SAIHANDOFF-XVIII/offline-tests.txt`; an earlier run measured
  44.30 / 3.55 ms). `Test-EscapeMenu` asserts
  the switch exists and defaults Off.
- **Why the 40 s sustained campaign shows no effect**: the fixture's sparse
  mark cap is 16,384 and a 40 s 120v120 record reaches ~7,900 holes
  (`bounds(recomp=0)` in all 30 XVII campaign runs). The 30/60-minute XVI
  endurance logs did hit the cap: 30-min 40v40 `bounds(recomp=374701
  vis=186577830)`, 60-min 20v20 `bounds(recomp=549506 vis=406469503)`. The
  future quiet-machine probe therefore uses the same test DLL with
  `VRV_MARK_BATCH=1` and `bzea/lab/Run-MarkBatchCampaign.ps1` (default 120v120,
  240 s); arm identity is verified from each run's `VRV.log` (`deferred=on/off`).
- **Pre-build guard flake repaired**: `tools/tests/EngineMeshBuildGuardTests.cpp`
  could fail (~1/50 Release runs, observed twice in clean-worktree builds) at
  "an unrecorded non-null array is rebuilt before it is drawn" when `new
  FakeRoot` reused the address of an earlier freed root whose completed record
  was still in the guard's table. The unrecorded-array and pre-install
  subtests now call the idempotent `guard.Install(module)` (mission boundary,
  clears completion records) before allocating their roots. Result: 246 checks
  PASS Debug+Release; 0/200 standalone Release runs fail (was 1/50).
- **Build identity consistency**: `build.cmd` now passes the `GIT_REV` captured
  together with the compile-time header to `New-BuildIdentity.ps1 -Mode
  Manifest` (`-GitRev`), so a build from a clean commit reports the same clean
  revision in `GeneratedBuildIdentity.h` and in `vrv-build-manifest.json`
  instead of a `-dirty` manifest (the regenerated header itself made the tree
  look changed at manifest time).
- **Clean build and package**: buildId `0.5.2+native.acc9454e338b.20261220T052940Z`
  (rev `acc9454e338b` clean in header and manifest); `dist/VRV.zip` sha256
  `8264172fb1e42b8c1717a372bda3efce0c026fc6c600aac34f5dbbcea6ab1397` (258,359,199
  bytes, 7,456 files); packaged DLL hashes 6/6 MATCH the native manifest; no
  test-hook markers in the packaged `Instant.dll`; `vrv.exp.markbatch 0` in
  the packaged `Config/Escape/vrv_heal_vars.cfg`; WorkshopSetup 44,
  WorkshopOutputs 13, PackageData 20,497, BuildProvenance 43+16,
  DefaultsPackaged exit 0; test arm `build/test/Instant.dll`
  `0.5.2+test.b283c843bcc0.20261220T054754Z` (sha256 `a7f8e092...`). Evidence:
  `docs/evidence/SAIHANDOFF-XVIII/`.
- **P0 tree hygiene**: `vrv` source work of SAIHANDOFF XV–XVII and this
  experiment is committed; `docs/evidence/` (receipts, logs, traces) is ignored
  by git and shipped in the source pack; stale prunable worktrees were removed
  after preserving the only out-of-main commit (`bb2abd5c`, branch
  `preserve/t516-fresh`); a stray `vrv-metadata.json` moved into
  `docs/evidence/SAIHANDOFF-XVII/stray/`.

## 0.5.2 — night shift 3: strict mission provenance and the promoted performance lab (T-1114)

- **`src/shared/CombatBatch.h`** (VRV-819): `BatchPool::Release` keeps a pass
  buffer's capacity up to `kKeepCapacity` (1 << 20 vertices) instead of
  dropping any buffer over 65,536 vertices at every release. The next pass
  reuses it. `vector::_Resize_reallocate` was 1.7 % of the quarry main thread
  in the fresh T-1114 profile. Oracle `tools/tests/CommandMarkerTests.cpp`:
  a >65,536-vertex pass keeps its capacity and the next pass reuses it without
  reallocating; the pre-fix header fails at "a released pass buffer larger
  than 65,536 vertices keeps its capacity". Geometry bytes unchanged (576638
  checks, Debug and Release).

- **`tools/VrvMissionProvenance.ps1`** (new): shared mission provenance
  decision. Expected module set per mission type from the map BZN dll name
  (`strategy02.dll`, `instant.dll`, `deathmatch01.dll`, `mpinstant.dll`,
  `stratctf.dll`; `vrvprepare.dll` auxiliary): the scenario-specific mission
  DLL must be evidenced at the arm's expected SHA-256; an auxiliary module
  alone, a wrong/stale hash, a partial enumeration, conflicting or duplicate
  records, a pid/session mismatch or an incomplete capture are rejected with
  a named code. Also reads the loaded map identity (BZN geometry, mission
  DLL) and the VRV.log provenance records for the lab.
- **`tools/Measure-VrvMission.ps1`**: uses the complete decision (the old
  check passed when any one recognized module was present); records the map
  mission DLL and the decision in the report.
- **`tools/Measure-Map-Perf.ps1`, `tools/Run-Abba.ps1`,
  `tools/Summarize-Perf.py`, `tools/Summarize-Soak.py`,
  `tools/Get-EngineGlobals.py`, `tools/Sample-VrvThread.py`,
  `tools/Sample-VrvThreadStacks.py`**: promoted from the T-1112 evidence
  directory into maintained tooling. Monotonic Stopwatch timing and UTC
  timestamps; private/virtual memory columns; map identity and mission DLL
  in the manifest; complete provenance decision in `loaded.json`; the loaded
  map must equal the requested map (T-1112 `chilli.bzn` PLAY NOW runs loaded
  four other maps — `vrv_playnow_maps.txt` has no `chilli.bzn` entry);
  `-DirectMap` for maps outside the PLAY NOW catalogue. `Summarize-Perf.py`
  parses the engine `Perf window` records (foreground/background/transition
  classes, percentiles, 1 %/0.1 % low, TPS) and prints its definitions.
- **`tools/Test-MeasureProvenance.ps1`**: 16 → 45 checks (the complete
  acceptance decision, not only the banner parser).

## 0.5.1 — night shift 2: recycler teardown settlement, degraded completion journal, lookup benchmark (T-1111)

- **`src/shared/EngineApi.cpp`**: `RestoreRecyclerCanSelect` no longer mistakes
  its own half-finished teardown for a foreign write. When an earlier restore
  already wrote the recorded original and only the protection return was
  refused, the next restore retries the return alone and settles; a value this
  guard never wrote is preserved and the record settles instead of reporting
  the same conflict on every mission; a foreign value whose return is still
  owed keeps the record until the return succeeds. Oracle
  `tools/tests/EngineApiVtableFaultTests.cpp` (VRV-810): 78 checks Debug and
  Release, and the pre-fix `RestoreRecyclerCanSelect` fails at "the healed
  retry settles its own partial teardown".
- **`src/shared/EngineMeshBuildGuard.h`**: a refused completion-table growth
  no longer costs a rebuild before every draw. Completed builds are also kept
  in a bounded 256-entry journal inside the module (no allocation); a build
  start clears its entry, a completed build sets it, and the bit is published
  from the journal when the table has no record, including a bit later lost to
  a stale stock store. A build that never returned leaves no journal entry, so
  a partly filled mesh is still rebuilt before it is drawn. Oracles: the
  degraded fixture adds a 1000-draw steady-state check and eight concurrent
  readers (VRV-812, 187 checks), and the pre-journal header fails at "a
  completed degraded build publishes its bit from the journal".
- **`tools/tests/EngineMeshBuildGuardTests.cpp`**: the lookup benchmark
  (VRV-811) prints the occupancy the fill actually reached next to the
  requested target (the table grows at 0.7 load, so 95/100% targets land near
  50%), per-draw p50/p95/p99/p99.9/max for the hot record and a random working
  set, the no-record build+record path, the one draw that doubles the table,
  probe length, memory and four-thread first draws.
- **`tools/Measure-VrvMission.ps1`**: the loaded mission DLL is no longer
  verified only through `Process.Modules` (that enumeration comes back empty
  for the game process on this machine, so every run ended "Could not verify
  the loaded mission DLL"). When the module list is empty, the game's own
  `VRV provenance:` line in `VRV.log` (module path and sha256, written before
  RUN) is compared against the candidate; a wrong DLL still fails the hash
  comparison. Verified with a live `whiteassnow.bzn` run on the packaged
  candidate.

## 0.5.1 — audit VII: mesh build completion, save-tail oracle, EngineApi debt (T-1109)

- **`src/shared/EngineMeshBuildGuard.h`**: a non-null array pointer no longer
  proves a finished build. The stock builders store their pointers before they
  fill the arrays, so a fault during population left a partly initialized mesh
  that the T-1106 guard trusted and drew. Each `(MeshRoot, bit)` is now recorded
  as completed only when the builder returns; a non-null array without a record
  is rebuilt once under the lock, while a bit genuinely lost to a stale stock
  store is still set again without a rebuild. Builds are marked in progress
  before the call, so a recycled MeshRoot cannot inherit a completion. The
  completion table grows from 1024 slots at 0.7 load (no fixed-capacity
  overflow trust) and is cleared at every mission install, including the
  verified fast path. If the heap refuses growth, an unrecorded build is
  rebuilt and its bit is not published, so no reader can hold arrays a later
  rebuild frees. The mission-end line reports the rebuilds, table occupancy and
  degraded builds. Oracle
  `tools/tests/EngineMeshBuildGuardTests.cpp`: faults before allocation, after
  allocation and during population, same/unrelated mesh, valid build with a
  lost flag, address reuse and an install-boundary clear, and 8-thread first
  draws; 244 checks Debug and Release, and the pre-fix T-1106 header fails at
  "a partly initialized mesh is rebuilt on the next draw, not drawn".
- **`src/shared/EngineApi.cpp`**: the vtable patch stores the original
  protection and checks both the install and restore returns;
  `RestoreRecyclerCanSelect` keeps the slot and its original when the restore
  is refused, so the next mission retries instead of dropping the debt (audit
  D2/D3).
- **`src/shared/EngineEvents.h` and `src/shared/EngineVideoEditing.h`**:
  `EventHook` and video `Gate` moved to `PageTransaction<1,16>`. A refused
  flush or protection return stays owed and settles at the next Remove or
  Install; the dispatch trampoline is built once per object and never freed
  (D4; a changed callback/site builds a new one and keeps the old); a site
  another writer changed is a permanent `Conflict`. Oracle
  `EngineLifecycleFaultTests.cpp` / `Test-EngineLifecycleFault.ps1` (49 checks,
  15 refused calls, Debug and Release); the preimage pair fails at "EventHook
  settles with stock bytes and PAGE_EXECUTE_READ". `Test-EngineEvents` (1684)
  and `Test-VideoEditing` (2266 + 3401) stay green.
- **`src/shared/EngineApi.cpp` lifecycle**: `PatchRecyclerCanSelect` stores the
  original protection and retries the return three times; `RestoreRecyclerCanSelect`
  keeps the slot, original and protection when the return is refused or the
  saved slot is unreadable, instead of claiming a restore. Oracle
  `EngineApiVtableFaultTests.cpp` / `Test-EngineApiVtableFault.ps1` (31 checks,
  Debug and Release).
- **`src/shared/EngineLodGate.h` `Protector`**: the LOD gate byte and the
  editor brush lift now keep the first protection found and hold a refused
  return as a debt for the next write, so a failed restore cannot leave the page
  writable across calls or mistake the RWX for the original. Oracle
  `EngineLodGateDebtTests.cpp` / `Test-EngineLodGateDebt.ps1` (24 checks).
- **Mesh completion capacity/lookup**: the completion table grows from 1024
  slots at 0.7 load (no fixed-capacity trust); if the heap refuses growth, an
  unrecorded build is rebuilt and its bit is not published (degraded mode).
  Capacity oracle: 16385 distinct roots then a faulted new root, 182 checks
  (`Test-EngineMeshBuildGuardCapacity.ps1`); the fixed-16384 preimage fails at
  "capacity exhaustion still rebuilds a partly initialized mesh, never trusts
  it". Lookup cost: `Test-EngineMeshBuildGuardLookup.ps1`, ~30-67 ns per draw
  at 25-100% target occupancy (actual used/capacity printed), 12 bytes/slot, no per-frame scan.
- **`tools/tests/MapFogSaveTests.cpp`** (new, run by `Test-MapFog.ps1`): the
  `FOG1` explored-map tail round trip, empty block, wrong tag, negative and
  oversized counts, truncated payload, unusable dimensions, network (empty)
  block, a hardcoded known-byte layout and re-save byte identity; 26 checks
  Debug and Release. The team/size
  refusal in the field itself stays covered by `MapFogTests.cpp`.

## 0.5.1 — native MPI order stream and player group guard on the shared patch transaction (T-1108)

- **`src/shared/EngineOrderStream.h`**: the first per-mission writer moved
  to `nativepatch::PageTransaction`, per `docs/NATIVE_PATCH_AUDIT.md`. The
  player group disconnect guard is `<1,16>` (the 10 bytes at RVA 0x1c38fc,
  page 0x1c3000); the two MPI order boundaries are `<1,8>` each (archive, 6
  bytes at 0x1db934; replay, 5 bytes at 0x1dc677). D1, D2 and D3 are gone: a
  refused flush or protection return stays owed and the next `Remove()` or
  `Install()` settles it with the protection the first unlock found (the
  T-1107 header took `PAGE_EXECUTE_READWRITE` for it after a refused restore,
  forgot the site after a failed removal and ignored the boundary's flush
  result). D4: the guard and each trampoline are built once per object and
  never freed. A site another writer changed is a `Conflict`, never written
  again.
- `EngineStream::Remove()` now clears its image first, so both observers are
  inert after any removal, also one that could not take a jump out (the
  T-1107 stream kept its image, and so its live observers, unless both
  removals succeeded). `Install()` takes back a boundary left in place by
  such a removal: the fault oracle found that the old pre-check (stock bytes
  at both sites) refused it.
- The observers count their calls and those off the installing thread
  (`DllBase.cpp` logs "Native MPI order stream observations this process" at
  mission end); install and removal failures log each site's state.
- Oracle: `tools/tests/NativeOrderStreamTests.cpp` (`Test-NativeOrderStream.ps1
  -Preimage`, `-FixtureDefine VRV_ORDERS_STREAM_FIRST`) injects refused
  unlocks, flushes and protection returns on the three `PAGE_EXECUTE_READ`
  site pages: eight scenarios each, a 72-schedule sweep each (216), the
  inert-observer check, trampoline reuse, the off-thread counter and the
  Conflict tail; 3400 checks, 273 refused calls, PASS Debug and Release. The
  T-1107 header FAILS both ways at "player group guard: a refused protection
  at install is settled by the next removal", and with the stream first at
  "archive boundary: ..." as well.
- **`src/shared/EngineMessages.h`**: the Betty presentation text and radio
  trigger filters moved to `<1,EntrySize>` transactions. D1, D2, D3 and D4
  are gone: a refused flush or protection return stays owed until a healed
  `Remove()` settles it with the protection the first unlock found; a removal
  without write access leaves the jump pass-through and inert; the trampoline
  and its switch/counter page are built once and never freed; a site another
  writer changed is a `Conflict`, never written again. The filters count
  calls and those off the installing thread. Oracle:
  `tools/tests/EngineMessagesTests.cpp` / `Test-EngineMessages.ps1
  -Preimage`, 195 checks and 27 refused calls, PASS Debug and Release; the
  T-1107 header FAILS both ways at "a refused protection at install is
  settled by the next removal".
- **`src/shared/EngineDetour.h`** (new): the Satellite RTS host's
  `InlineDetour6` (camera and command hooks) and `MidFunctionObserver6`
  (the WASD gate observer) moved out of `SatelliteRtsHost.cpp` into one
  shared header on `PageTransaction<1,8>`. Defects D1, D2 and D4 are gone:
  debts are settled by a healed removal, a jump left by a removal without
  write access is taken back by the next install without writing, and the
  bridge/stub pages are built once and never freed. Both hooks count entries
  and those off the installing thread; `RemoveHooks()` logs all three at
  mission end ("SatelliteRTS native hooks this process: ..."). Oracle:
  `tools/tests/EngineDetourTests.cpp` / `Test-EngineDetour.ps1 -Preimage`,
  114 checks and 34 refused calls, PASS Debug and Release; the extracted
  T-1107 implementation FAILS both ways at "a refused protection at install
  is settled by the next removal". `Test-SatelliteRts.ps1` stays green
  (676 settings, 809 input, 58 native view and 81 order checks).
- **D3 single-byte writers**: `WorkshopBootstrap.cpp` (`ApplyLocalLodGate`'s
  LOD gate callback) and `EditorPreviewHost.cpp` (`Put`'s brush lift) now
  check the flush and protection-return results instead of always reporting
  success; a failed restore is reported to `lodgate::SetLimit`, which puts
  both bytes back. T-1109 added `lodgate::Protector`: it keeps the first
  protection found and holds a refused return as a debt for the next write, so
  the page cannot stay writable across calls; the EngineApi vtable slot likewise
  keeps its record when a restore is refused or the saved slot is unreadable.
  Oracles: `EngineLodGateDebtTests.cpp` (24 checks) and
  `EngineApiVtableFaultTests.cpp` (31 checks).
- **The other six audited writers** moved to `nativepatch::PageTransaction`,
  each with a fault-injection oracle whose pre-migration header FAILS both
  ways at "a refused protection at install is settled by the next removal":
  `EngineBuildQueue.h` (`<2,8>`, both producer-queue sites, 431 checks / 108
  refused calls), `EngineWorldMotion.h` (`<1,8>`, the 5-byte StepWorld CALL,
  525 / 108), `EngineRadarGrid.h` (`<1,8>`, the 5-byte grid CALL; the private
  render copies are never freed under a call site that can still reach them,
  85 / 33), `EngineGroupCapacity.h` (`<1,8>`, the 6-byte group-choice jump,
  85 / 36), `EngineCommandMarker.h` (`<1,8>`, the 5-byte terrain CALL, 177 /
  36) and `EngineEditorBrush.h` (`<1,8>` per page, the three 6-byte brush
  CALLs, 86 / 33). All keep their trampolines for the process lifetime (or
  allocate none), settle debts at the next healed removal and never write a
  `Conflict` site again. The functional fixtures stay green:
  `Test-EngineBuildQueue` 28, `Test-RadarGrid` 140 (270 with the captured
  public185 image), `Test-EngineGroupCapacity` 32, `Test-CommandMarker`
  368780, `Test-EditorPath` 1314 + 1620, `Test-EnginePhysics` 65844.

## 0.5.1 — native wreck crash, chunk bounce and command input hooks on the shared patch transaction (T-1107)

- **`src/shared/EngineWreck.h`**: the first legacy writer moved to
  `nativepatch::PageTransaction` (`<1,8>`, the 7 bytes at RVA 0x153046 on
  page 0x153000), per `docs/NATIVE_PATCH_AUDIT.md`. Defects D1 and D2 are
  gone: a refused flush or protection return at install or removal stays
  owed (`Pending`) and the next `Remove()`/`Install()` settles it with the
  protection the first unlock found; the T-1106 header took
  `PAGE_EXECUTE_READWRITE` for the original protection after a refused
  restore and forgot the site. A removal without write access keeps the
  verified hook with its callback off; the next mission's `Install()` arms it
  again without writing. D4: the trampoline is built once per process and
  never freed (the DLL is pinned), so it cannot be freed under a thread that
  runs the site. A site changed by another writer is a `Conflict` for the
  rest of the process and is never written again (the T-1106 fixture
  restored it).
- **`src/shared/EngineChunkBounce.h`**: the second one (`<1,8>`, the 8 entry
  bytes at RVA 0x1352f1 on page 0x135000, originals from the verified contact
  block). Same D1/D2/D4 repair and Conflict contract. `Contact` reads the rule
  once and counts contacts off the installing thread. `StartMission` now
  removes and then installs regardless of the removal: a verified hook that
  could not be taken out gets the new mission's settings without a write
  (the T-1106 `Remove() && Install()` left it unarmed). Oracle
  `tools/tests/EngineChunkBounceTests.cpp` / `Test-EngineChunkBounce.ps1
  -Preimage`: 204 checks, 37 refused calls, PASS Debug and Release; the T-1106
  header FAILS both ways at the same first check as the wreck hook.
- **`src/shared/EngineCommandInput.h`**: the third one (`<1,8>`, the 6 entry
  bytes of the `control.command` handler at RVA 0x19df30, page 0x19d000).
  Same repair and contract; since several `CommandHook` objects may exist, a
  hook gives up ownership once its site is stock and nothing is owed, and one
  that still owes something keeps it (no other hook installs over it). The
  destructor drops ownership after its removal; a hook left in place then
  dispatches to the engine. Oracle `tools/tests/EngineCommandInputTests.cpp` /
  `Test-EngineCommandInput.ps1 -Preimage`: 143 checks, 34 refused calls, PASS
  Debug and Release; the T-1106 header FAILS both ways at the same first check.
- **`src/shared/DllBase.cpp`**: the wreck, chunk and command hooks log their site state when they are
  unavailable or cannot be restored, and at mission end the number of crash
  decisions (contacts) in this process and how many came off the main thread
  (D4 evidence: "Native wreck crash decisions this process", "Native chunk
  bounce contacts this process", "Native command input dispatches this
  process").
- **Oracle** (`tools/tests/EngineWreckTests.cpp`, `tools/Test-EngineWreck.ps1`,
  now Debug and Release, `-Preimage <header>`): the site page is
  `PAGE_EXECUTE_READ`; refused unlocks, flushes and protection returns are
  injected at install and removal, transient and persistent (34 refused
  calls); 191 checks PASS both ways (839 with the VERIFY adversarial schedule below). Against the T-1106 header it FAILS both
  ways at "a refused protection at install is settled by the next removal".
  With `/O2` the inline-asm probe is inlined into `main`, which then returned
  EAX (printf's count, 51); `main` now returns 0 explicitly.
- **Verified**: `build.cmd native` exit 0 (buildId
  `0.5.1+native.c83144adb4a6-dirty.20261214T005959Z`), `Test-TacticalOrders
  -Affected` PASS (153 scripts), local package `Build-Latest.ps1 -SkipArt` (no
  upload) with DLLs hash-equal to `build/native`. Quarry smoke: all three
  hooks active at both installs, no restore failure; at mission end 18 wreck
  crash decisions and 434 chunk contacts, 0 of them off the main thread.
  Evidence: `.saipen/evidence/T-1107` (`smoke.md`).
- **Adversarial (VERIFY)**: each of the three fixtures now sweeps 72 fault
  schedules (unlock, protection return or flush refused from its 1st..6th
  call, for 1, 2, 3 or all later calls) across an install and a removal:
  the site is never half written, a hook in the image is always owned (for
  commands, no rival hook displaces it), the callback is live exactly when
  the install succeeded and off after any removal, and one Remove settles
  every schedule once it heals. 839 / 852 / 1007 checks PASS, Debug and
  Release; no product defect found. The command fixture's register probe
  moved into its own function: once `main` grew, `/O2` addressed its frame
  through EBX, which the probe loads (C4731).

## 0.5.1 — one native patch transaction; BZEA 4 journal; mesh build guard repair (T-1106, audit VI)

- **`src/shared/NativePatch.h`** (new): `nativepatch::PageTransaction<MaxSpans,
  SpanWide>`, the T-1094/T-1100 render store transaction made generic (spans
  of one 4 KiB page, states Inactive/Active/Pending/Conflict, protection and
  flush debts, `LivePage` backend with `query`). The spans and their
  original bytes are recorded before the first write. New for a ledger
  owner: generations, a write-ahead journal (`Opened`/`Recorded`/`TookOver`,
  `MayWrite`: with a ledger in use no byte is written unless this object's
  own journal is open), and a journal takeover in which the page bytes
  decide the state (replacement: Active with its debts; original: Pending;
  anything else: Conflict). An adopted pessimistic debt takes write access
  again before any write (`held`). If the protection a journal recorded is
  not the one the unlock finds, nothing is written.
- **`src/shared/EngineRenderStores.h`** (BZEA 4): the process ledger record
  carries a generation and a journal flag. A journal (both debts owed, the
  protection to restore) is written before every byte write, and a commit
  record after it. `Sync` keeps the local transaction when the ledger record
  has its own generation, so an older record can no longer overwrite a newer
  local debt. The audit VI repro (journal refused, `Pending` with protection
  0x40 owed, then a stale record) left `owed=0` with the page writable; it
  now ends `restored, inactive, owed=0, protection=20`. A refused commit no
  longer reverts: the journal stands for the next DLL. New result
  `Unsettled`: the replacement is in place, a debt is still owed and the
  rollback was refused.
- **`src/shared/EngineMeshBuildGuard.h`**: each site is a
  `PageTransaction<1,32>` (group page 0x2eb000, edge page 0x2ec000). The
  T-1101 `Write` left the replacement in place when the flush or the
  protection call failed, and it recorded ownership only after success, so
  `Active()` said false over patched bytes, and a failed removal could never
  be retried. Now the original bytes go back and the debt is retried. If the
  second site fails, the first is rolled back; a refused rollback stays
  `Partial`. `Active()` is true while any byte or debt of the guard remains.
  `Current()` names Inactive, Active, Partial, Pending or Conflict, and
  `Refused()` says why an install stopped (Engine, Signature, OtherGuard,
  Pin, Write, Held). The DLL is pinned once, before the first write. A site
  that holds another module's guard is left alone and named. A site another
  writer changed is never written again.
  Wave IV: other stock code writes `[root+0x328]` without a lock. These are
  the bit 0x20 build at 2ede04–2ede14 and 2ee2f5–2ee2fe (load, `or`, store;
  reached from collision and query code) and `or [edi+328h],10h` at 2e674a.
  (The xor-and-xor at 2e30a3/2e348e sets bit 2 on a MeshRoot the constructor
  has just made, before any draw.) Such a store can write back a value read
  before the guard set its bit, so the bit is lost and the next draw would
  rebuild, freeing the arrays under a reading thread. Only the builders, the
  constructor and the destructor store the array pointers
  (`[root+0x404]`/`[root+0x598]`), and only the two guarded sites call the
  builders (raw scan of the capture). So under the lock, a clear bit over a
  non-null array pointer is a lost bit: it is set again without a rebuild
  and counted (`lostBits`, logged at mission end and by `huntend`). The bit
  0x20 build itself (2ecce0) stays stock and unguarded. Whether its callers
  run at the same time as the render helper's draws is not measured.
- **`src/shared/DllBase.cpp`**: the guard's log lines name the refusal and
  the state. `VRV_MESHBUILD=0` also undoes what an earlier mission of the
  same DLL left.
- **Oracles**: `Test-RenderStores.ps1` passes 354 checks in Debug and
  Release. `-PreimageLevel t1100` must fail (it does: 6 of 316, the audit VI
  repro), and the t1094 and t1089 controls still fail. `Test-EngineMeshBuildGuard.ps1`
  passes 230 checks in Debug and Release on PAGE_EXECUTE_READ pages. They
  include 44 refused VirtualProtect, FlushInstructionCache and pin calls
  (first site, second site, rollback, removal, transient retry, an install
  after a failed one) and a stale-writer stress: a thread stores flags it
  read before the build, while four threads draw. Every mesh is built once,
  with 11–21 lost bits set again. `-Preimage <T-1101 header>` must fail both
  ways, and it does: with faults, a refused flush leaves an unowned
  replacement; with `--no-faults`, a lost bit is rebuilt (under the stress,
  one mesh was built 4 times). `-StockControl` still fails
  the race (11 overlapping builds, 161 + 80 early draws in the last run).
  Evidence: `.saipen/evidence/T-1106`.
- **Builder fault (VERIFY, adversarial)**: an access violation inside the
  stock builder (the 0x2ecc65 kind) unwound through `Build` with the lock
  held. If the engine catches such a fault and goes on, every later first
  draw of a mesh would have blocked for good. The lock is now released in a
  `__finally`. The faulted mesh is not built again: the arrays it stored make
  the next draw take the lost-bit path, as in stock, where the bit was already
  set. The new fixture case failed on the previous header ("a builder fault
  does not leave the lock held: another mesh still builds") and passes now
  (230 checks).
- Docs: the claim that the patch "never overwrites another mod's bytes" now
  states its limit. The bytes are compared before every write, but a writer
  on another thread between the comparison and the write is not excluded.
  The T-1101 entry now describes the race it closes; that the race caused
  the 0x2ecc65 crash is not proved. The ~70 % synthetic gain is no longer
  advertised; the real-map result (median +24.4 %, 13 of 15 pairs) stands.
- **Save format, REX3/FOG1 (wave XI)** — `src/shared/MapFogSave.h`. A
  network join receives the host's `Save(false)`, so the host's explored map
  (FOG1) reached every joining machine, and no joiner's team is the host's.
  In a network game the block is now written empty (`FOG1`, count 0). The
  layout stays, and the loader already takes 0 as "nothing to restore". Test:
  `Test-MapFog.ps1` (78 checks plus the new wiring check). Reviewed and left
  as they are:
  - REX2 saves end before the fog, and VRV 0.0.1 saves read no tail.
  - The fog never reaches the simulation, so the lockstep worlds cannot
    diverge on it.
  - `UnpackSeen`/`MergeSaved` refuse a block of the wrong size or team.
  - UNVERIFIED: a FOG1 head that does not read (wrong tag, count above
    `kSAVE_MAX`) leaves its ints unread. The block is last, so no other VRV
    block can misalign, but whether the engine refuses a save with unread
    DLL data is not proved. Raising `kMAX_SIDE` would make older builds stop
    at a newer save's larger block.
- **Native writers audit (wave III)** — `docs/NATIVE_PATCH_AUDIT.md`. Of 41
  files with 157 `VirtualProtect` calls, only BZEA and the mesh build guard
  use `NativePatch.h`. The legacy writers share four defect classes:
  - D1: a failed restore makes `Remove()` take RWX as the original
    protection (13 install paths read line by line).
  - D2: a failed removal drops its state.
  - D3: unchecked results.
  - D4: a trampoline is freed with no quiescence (thread per site UNVERIFIED).

  None is shown to cause a crash: no log has a refused `VirtualProtect` on an
  image page. Nothing was migrated in this ticket; the page sets the order,
  one hook at a time, each with a fault-injection fixture.
- Hygiene: stray `.pz.cpp`, `.pz.out`, `.tr.out` and an empty tracked `0` in
  the repository root removed; `.gitignore` and `AGENTS.md` (Scratch files)
  keep them out.

## 0.5.1 — computer hunters stop beside scrap (T-1104)

- **`src/shared/AiDispatch.cpp`** `Hunt`: a computer hunter (`ROLE_HUNT`)
  now drives to flat ground 25-45 m from a random piece of scrap
  (`SafeGroundNear`, `kHUNT_SCRAP_MIN`/`kHUNT_SCRAP_MAX`; no flat spot: the
  scrap's own place), no longer `Goto` on the scrap object. Traced on VSRPhazon (test `strategy02.dll`, scenario
  `scraptrace`, three runs of 360-480 s): besides scavengers, only these
  hunters (`ivscout_vsr`, `ivscout12smartvsr`, CMD_GO) had loose scrap
  (`npscr1`/`2`/`3`, `npscr1_b`) as the object of their order and went
  straight at single pieces; none of them fired on the way (ammo read every
  turn), and nothing targeted the invisible `magma` flare mines.
  After the fix (two runs, 450 s each): no craft but scavengers has scrap
  as its order or target; the scouts end their hunt Gotos 10-36 m from scrap.
- **`tools/Test-Defense.ps1`**, **`tools/tests/DefenseTests.cpp`**: `Hunt`
  is built into the defense fixture (stubs `PriorityEnemy` and the object
  `Goto` of the old code); check: a hunter's order never names the piece of
  scrap. Red control `.saipen/evidence/T-1104/red_control.py` (the old
  `Goto(h, scrap, 1)` fails it).
- **`src/shared/VrvTestHooks.h`** (test builds only): scenario `scraptrace`
  logs every craft whose target or order is scrap or a neutral object, and
  every shot of a craft on its way to scrap
  (`.saipen/evidence/T-1104/Run-ScrapTrace.ps1`, `Quick-TestStrategy02.ps1`).

## 0.5.1 — map fog in saves and under the cockpit radar (T-1105)

- **`src/shared/EngineMapFog.h`**: the bitmap's pixel under a world point
  now comes from the map's bounds (`kBOUNDS` RVA 483dd8: maxZ, minZ, maxX,
  minX): `MapRadar_Init` (1aa6fb) has the builder paint the square of side
  max(x span, z span) around their centre, row 0 north, and sets WorldToMap's
  scale to panel width / that side, so `BoundsFrame` is the panel's frame
  without the panel; the panel stays the fallback. `MapRadar_Init` frees the
  bitmap and makes a new one each run, so a new map picture of the same
  mission no longer forgets what was seen (only the mission's end does).
  `PackSeen`/`UnpackSeen`/`MergeSaved`: the explored map as team, size and
  a bit per pixel; `Fog::Snapshot`/`Restore`/`TakeRestore` carry it through a
  save, applied at the next repaint for the team it was seen for only.
- **`src/shared/MapFogSave.h`** (new): the `FOG1` block (tag, count, ints).
- **`src/shared/ExtractorRegenHost`**: `Save(true)` tags the block `REX3`, the
  same layout with another block after it; `Load` takes `REX2` and `REX3` and
  `More()` says which. **`CpuDirector::SaveTail`** writes regen with `REX3`
  and then the fog block; `LoadTail` reads it only after a `REX3` block, so
  older saves load as before.
- **`GamePrefsHost.cpp` `FollowMapFog`** names the local team, logs the
  restore; `VRV_FOG_TRACE=1` logs the fog every 5 s with the engine's 2D-map
  flag (`Fog::MapShown`, RVA 4a776f), `=panel` also frames from the panel
  only (the probe's control). **`DllBase.cpp`** logs repaints, map pictures
  and frame sources at the mission's end; `MapFogSave.h` logs each save.
- **`VrvTestHooks.h`**: test scenarios `fogsave` (four hops, then
  `game.quicksave`) and `fogload` (the seen count for 30 s after the load).
  Live: 3932 pixels saved, the same 3932 back in a new process. Quarry
  PLAY NOW, cockpit radar shown (engine flag 0) until R: the explored map
  grew 8629 -> 9440 px from the bounds and the 2D map showed it after R
  (`.saipen/evidence/T-1105/Probe-Cockpit.ps1`). The panel-only control
  also grew there, and R keeps the same bitmap, so neither explains what
  the T-1096 build did under the cockpit radar (not reproduced).
- **Tests**: `MapFogTests.cpp` 78 checks (bounds frame equals the panel's, a
  non-square map, pack/unpack, merge by team and size), `Test-MapFog.ps1`
  wiring, `ExtractorRegenHostTests.cpp` REX3 continuation, `Test-ExtractorRegen.ps1`.

## 0.5.1 — map fog by radar range (T-1103)

- **`src/shared/EngineMapFog.h`**: an `Eye` carries its radar's reach
  (`metres`); `Sight` clears that far, or Fog sight m when the eye has no
  radar, kept to 50..2000 m. `RadarRange(goClass, craft, deployed, read)`
  reads the reach as ODF.md describes: craft and pilots `[CraftClass]
  rangeScan` (200 when unset); a deployed morph tank its own `[MorphTankClass]
  rangeScan` first (not inherited); a comm vehicle the larger of that and
  `[CommVehicleClass]`/`[CommVehicleHClass]` (300 when unset); comm bunkers
  `[CommBunkerClass]` (300), comm towers `[CommTowerClass]`, motion sensors
  `[MotionSensorClass]` (500). Other buildings and a rangeScan of 0 have no
  radar.
- **`src/shared/GamePrefsHost.cpp` `FollowMapFog`**: reads each ODF's reach
  once (by `Get_CFG`, class from `Get_GOClass`, `GetODFStringInherited`
  through the classLabel chain), logs it to `VRV.log`, and passes it with
  every eye; a deployed morph tank (`IsDeployed`) uses its deployed reach.
- **`src/shared/GamePrefs.h`**: Fog sight m help names it the sight of units
  and buildings without a radar.
- **`tools/tests/MapFogTests.cpp`**, `Test-MapFog.ps1`: 58 checks (sight per
  eye, the class and ODF rules, inheritance, morph tank own block only) and
  the wiring.

## 0.5.1 — mesh build guard (T-1101)

- **`src/shared/EngineMeshBuildGuard.h`** (new): MeshRoot drawing (vtable
  slot 11, RVA 2eb860) runs on the main and the render helper thread, and
  its two lazy per-mesh builds set their bit in `[root+0x328]` before
  building, without a lock (2eb8f4 bit 0x40 -> 2ecb40, the per-group index
  arrays; 2ec570 bit 0x80 -> 2ec6f0). Both sites now call `Build`: the bit
  is tested again under one SRW lock and set with `_InterlockedOr` only
  after the stock builder returns. The group data the builder indexes is
  checked first (at most 32 groups, every face's group in range and within
  its index count); a bad mesh is counted and written to `VRV.log` at once.
  `VRV_MESHBUILD=0` keeps the stock code. Install checks the engine image,
  both sites and both builder prologues; PostRun logs the counters and puts
  the exact bytes back.
- **`src/shared/DllBase.cpp`**: `PrepareMeshBuildGuard` in `InitialSetup`
  and `Load`; counters and restore in `PostRun`.
- **`tools/tests/EngineMeshBuildGuardTests.cpp`**, `Test-EngineMeshBuildGuard.ps1`
  (also in `build.cmd` and the suite): 49 checks on a relocated fake image
  that runs the real site bytes; eight threads meet each new mesh. With
  `-StockControl` the stock sequence fails: 2 overlapping builds, 166 + 84
  draws before the build finished, one mesh built 3 times.
- **`src/shared/VrvTestHooks.h`**: `huntend` logs the guard's counters each
  second.

## 0.5.1 — AutoBuild fallback, start ground, turret road side, map fog (T-1096), pool mark (T-1093), Defend reach (T-1095)

- **`src/shared/GotoMarker.h` `MarksLeg`** (T-1093): the 3D mark's choice of
  route legs moved out of `SatelliteRtsHost.cpp` into a pure function. Move
  and Waypt now also mark a scavenger's pool trip (`PathPool`); All, unit
  targets and build sites are as before. A `static_assert` ties
  `OverlayUnitPath::PathKind` to `LegKind`. `SessionFixesTests.cpp`: 12 new
  checks; with the old rule the pool check fails.
- **`src/shared/DefendReach.h`** (new, T-1095): `Reach` gives a Defend
  turret's outer limit from the standing defences ahead of the base (within
  60 degrees of the front): with fewer than 6 of them inside mid-map + 150 m,
  or the farthest linked one (another within 220 m) short of 75 % of mid-map,
  it is mid-map; else the farthest linked one + 150 m, at most the enemy
  base's ground edge. `UnitDefense::PlaceBaseTurret` passes powered towers
  and deployed turrets on station, and uses the reach where it used the
  frontier. `UnitDefense::PoolsSecured` (no free pool, own and allied
  holders at least as many as the rest): `StartSecureTurrets` in Side and
  Mid then gives the turrets it cannot send to a pool `StartRingTurrets`
  before `ResumeTurretDefend`. `DefenseTests.cpp`: 22 new checks (pure
  reach, five versus six towers, ring when secured, no ring with a free
  unsafe pool or an enemy majority); without the rules 5 fail;
  `Test-DefenseDiff` still finds HEAD's 1703 commands.
- **`src/shared/UnitOrders.cpp` `AutoBuildStep`**: an unaffordable pick no
  longer holds the factory at once. The fallback walk skips every item the
  team cannot pay for now (in all modes) and remembers whether the pick, or
  any skipped item, fits the team's scrap limit; with no affordable fallback an
  Immediate factory waits only when that is so. `AutomationTests.cpp`: 166
  checks, 3 of them new.
- **`src/shared/MapUtils.h`**: `kSTART_MAX_RISE` 12 m, `kSTART_MAX_WALL` 20 m,
  `OnStartGround` (flat, within 12 m of the recycler's ground, no ridge on the
  way 20 m over the higher end), `StartGroundNear` (rings out from the spot,
  else the spot nearest the recycler's height); `TryBuildingGroundNear` and
  `GroundNearForODF` use them. `CpuDirector.cpp`, `MPInstant.cpp` and
  `StartKit.cpp` place start units through them. New
  `tools/tests/StartGroundTests.cpp` and `tools/Test-StartGround.ps1` (11
  checks).
- **`src/shared/UnitDefense.cpp` `PlaceBaseTurret`**: `DefenseEngineRoute`
  asks the engine for its path (`FindAiPath`, read through the AiPath image:
  count +0x8, XZ pairs +0xc, type +0x10, 3 = BAD_PATH; `FreeAiPath` after).
  `RoadBearing` turns the turret's direction to where that path crosses the
  defence ring (85 m, or the base's extent + 65 m, at most the turret's
  maximum). Candidates are ranked by score; the first of the best 12 whose
  engine route is not a detour (a point near the enemy base, over 1.5 times
  the straight length + 120 m, or farther out than the ring + 150 m) wins;
  all detours leave the turret's order as it was. No path or BAD_PATH keeps
  the old plan. `DefenseTests.cpp` scripts the engine path (`FixtureAiPath`);
  9 new checks, `Test-DefenseDiff` still finds the 1703 traced commands of
  HEAD.
- **`src/shared/EngineMapFog.h`** (new): fog of war on the map radar. The
  builder of the 128 x 128 map picture calls `Bitmap::EndEdit` at RVA
  `0x1a7530`; VRV's catcher keeps the finished map, then hands the call on.
  Twice a second the map is written back through the engine's own
  `BeginEdit`/`EndEdit` (`0x2c1fa0`/`0x2c20a0`) with ground never seen
  darkened by unseen % and ground seen before by seen %. The pixel under a
  world point comes from the map panel (`0x4aa0d8`) and WorldToMap
  (`0x828100`). A map built before VRV took the call is rebuilt by setting
  the byte `MapRadar_Draw` tests (`0x4aa0c2`). Every address and prologue is
  checked in the verified 2.0.185 image first; `Remove` gives the call back.
- **`src/shared/GamePrefs.h`**: Routes page rows 12-15: `rroute.fog`,
  `rroute.fogunseen`, `rroute.fogseen`, `rroute.fogsight`, with help.
  **`GamePrefsHost.cpp`** `FollowMapFog` reads them and gathers the local
  team's and allies' craft, pilots and buildings only when the map is
  repainted; **`HudTunerHost.cpp`** runs it every UI tick; **`DllBase.cpp`**
  removes it at the mission's end. New `tools/tests/MapFogTests.cpp` and
  `tools/Test-MapFog.ps1` (33 checks plus wiring).

## 0.5.1 — render store ownership and ledger, on by default (T-1100, BZEA audit V)

- **`src/shared/EngineRenderStores.h`** (BZEA 3): `Apply` compares the spans
  with the reviewed originals before and after the unlock and writes nothing
  if any of them changed (a conflict either way); `Restore`
  writes back only when every span still holds this patch's replacement,
  otherwise the state is `Conflict` and the debts stay. After every flush
  and protection call, failed or not, `Pending` spans are read again; a
  change makes it `Conflict`. The original span
  bytes are constants from the public185 capture (`kBeforeA`..`kBeforeD`),
  so a DLL that did not write the patch can still undo it. State and debts
  (state, saved protection, unlock and flush owed, installing thread) live in
  the process environment variable `VRV_BZEA_LEDGER`, stamped with the
  process id (a child process inherits the environment block; another
  process's ledger reads as none); every `Install` and
  `Remove` reads it first and the next mission's DLL takes over what an
  unloaded one left. A ledger this build cannot parse, or one for another
  page, is `ForeignLedger` and nothing is touched; so is an entry whose
  state no transaction leaves (Inactive or Active with a debt, an owed
  protection without the one it replaced). `Install` writes the ledger
  before the page and undoes its write when the ledger refuses the record
  after it (`LedgerFailed`); `Remove` takes the page from this process image,
  not from the ledger, and reports a refused record. `Remove` refuses
  (`WrongThread`) unless it runs on the engine main thread or on the thread
  that installed. `Install` with the request off undoes a live patch through
  the ledger and leaves no new obligation when nothing was there. `Pending`
  is reported as "original bytes back, unverified", never as native.
  `VRV_BZEA` accepts exactly `1`, `0`, `on`, `off` (case ignored); any other
  value is ignored and logged. `kDefaultRequested = true` (owner,
  13 December 2026).
- **`src/shared/DllBase.cpp`**: the install line logs the requested state
  and its source (`VRV_BZEA`, build default, or build default with the
  ignored value) apart from the result.
- **`tools/tests/RenderStoreTests.cpp`**: foreign writes injected during
  unlock, write, flush, protection restore and rollback; request parsing;
  ledger format, parse, rejection and a real environment round trip; the
  lifecycle across two simulated mission DLLs, a debt that outlives its DLL,
  request off, wrong thread, sticky conflict and a foreign ledger; a ledger
  inherited from another process reads as none; inconsistent ledgers, a
  remove for another page and a ledger that refuses writes. 305 checks
  in Debug and Release. The T-1094 header fails 16 of 174 checks
  (`Test-RenderStores.ps1 -Preimage <h> -PreimageLevel t1094`), the T-1089
  header 12 of 115.
- **Frame work found by a main-thread profile** (T-1100 Wave VIII; profile in
  `docs/PERFORMANCE.md`):
  - `src/shared/SatelliteRtsHost.cpp` `FocusedEdit`: reads the engine's UI
    focus reference (image+0xa891bc) under an access-violation guard, as
    MenuKeys `ControlAt` does, instead of three `messages::Readable`
    (`VirtualQuery`) calls twice a frame. `SatelliteInputHostTests.cpp`: an
    unreadable control or generation slot is no text input; with the guard
    answering true the first check fails.
  - `src/shared/EngineMeshPose.h` `ReadableRegions`: 32 cached regions
    instead of 8. `MeshSkinTests.cpp`: 20 regions visited three times cost
    20 queries (60 with 8 slots, which fails the check).
  - `src/shared/CombatBatch.h`: pass buffers use `PassVertices`, a vector
    whose growth default-initializes (no memset); `AppendCachedQuads` with no
    extra quads adds only the first quad. `CommandMarkerTests.cpp`: without
    that guard the check fails.
  - `src/shared/CombatVisuals.h` `FiniteValue` (float, double): exponent-bit
    test used by `Finite(Point)`, `DecalClip::Outside`/`OutsideBox`,
    `FadeFast` and `VisibilityFadeFast` instead of the CRT's `std::isfinite`.
    `CombatVisualsTests.cpp`: equal to `std::isfinite` on zero, denormals,
    extremes, infinities and NaNs; a wrong mask fails it.
  - `src/shared/EngineMeshPose.h` `BurstRegions` and
    `src/shared/DeathRagdollHost.h` `DrawRegions`: corpse draws in one render
    frame share one `ReadableRegions`, reset when `perf::RenderFrameEpoch()`
    moves, 1 ms after it was filled, or when the clock goes back.
    `ReadRig` takes the shared cache as an optional argument (death capture
    keeps its own). `MeshSkinTests.cpp`: removing any of the three resets
    fails a check.

## 0.5.1 — render store patch transaction (T-1094, BZEA audit III)

- **`src/shared/EngineRenderStores.h`**: `Patch` is a transaction with states
  `Inactive`, `Active`, `Pending` and `Conflict` (invariants next to the enum).
  The page backend is `unlock(page, previous)`, `lock(page, protection)` and
  `flush(page)`; the protection found by the unlock that opens a write is put
  back and never replaced by a retry; writes happen only while unlocked;
  flush is tried before the protection returns; a failure after the first
  write rolls the captured bytes back under write access; refusals are
  retried 3 times, then owed and retried by `Recover` on every later
  `Install`/`Remove`; bytes are read again after the protection returns; a
  span changed by someone else is a conflict for the rest of the process;
  `Clear` and `Add` refuse while anything is owed. `Install`/`Remove` return
  a `Result` with a log text; `InstallOn`/`RemoveOn` take the page backend.
  `Install` runs only when `VRV_BZEA=1`/`on` (`kDefaultRequested = false`)
  and only on the thread that owns the game window.
- **`src/shared/DllBase.cpp`**: one log line per install (BZEA version,
  request source, engine identity, result, state, owed protection and flush)
  and one per restore unless nothing was applied.
- **`tools/tests/RenderStoreTests.cpp`**: failure oracle on a real
  `VirtualAlloc` page (PAGE_EXECUTE_READ, also R and RWX) with injected
  transient and persistent unlock, protection and flush failures, racing
  writers, SEH-caught access violations, five lifecycles, partial tables,
  main-thread check, and the install/remove lifecycle on the captured
  public185 loops. 199 checks in Debug and Release; the T-1089 header fails
  12 of them (`Test-RenderStores.ps1 -Preimage`).
- **`tools/Test-RenderStores.ps1`**: builds and runs Debug and Release, passes
  the public185 capture when present, `-Preimage <header>` expects failure.

## 0.5.1 — render store accelerator (T-1089, SRC-955)

- **`src/shared/EngineRenderStores.h`** (new): the T-1088 experiment becomes a
  VRV adapter. Four spans in the two counted loops of the render-preparation
  routine at RVA `0x226368` clear 16 bytes of a render buffer through
  read-and-write-to-memory `AND` instructions. The reviewed spans clear the
  same bytes with direct zero stores: same length, same branches, no calls and
  no reference to DLL memory. `Install` verifies the image with
  `VerifiedApiImage`, hashes both loops (loop B with its five absolute operands
  normalized for the image base) and refuses a page that differs, so another
  build, a changed hook or a different version leaves the engine untouched.
  `Remove` restores the exact bytes it found. The patch is in memory only; no
  file on disk changes.
- **`src/shared/DllBase.cpp`**: installs the adapter after the runtime boost in
  `InitialSetup` and `Load`, logs `Render store accelerator: active` or the
  reason it is unavailable, and restores it in `PostRun`.
- **`tools/tests/RenderStoreTests.cpp`** (new) and
  **`tools/Test-RenderStores.ps1`** (new, wired into `build.cmd`): 61 checks
  that the spans add, apply, revert to the exact bytes, refuse overlap, refuse
  an out-of-range span, refuse a second page, refuse a page that changed under
  the patch, and that the 56 reviewed replacement bytes keep their digest.

## 0.5.1 — service truck rows 6-8 (T-1091)

- **`tools/New-KeyBindings.ps1`**: the medic rows are `VrvCommand6Medic`
  (Medics, 6), `VrvCommand7Medic` (Defend medics, 7) and `VrvCommand8Medic`
  (Base medics, 8, `Pos(10, 245)`); `VrvCommand5Medic` is gone, so nothing
  covers the native 5, which `canRescue = true` makes Pick Me Up on a service
  truck. Row count stays 21.
- **`src/shared/UnitOrders.cpp`**: a medic panel publishes keys 6, 7 and 8
  (5 is no longer published); keys 6/7/8 map to `MODE_MEDICS`, `MODE_DEFEND`,
  `MODE_BASE` in `UpdateCommandPanel`, `PollTacticalInput`, `PanelKey`; the
  Secure trigger (key 8) accepts the medic role (mask 18) and captures the
  trucks themselves (`CapturePanelCommand` skips the fighter filter for role
  16); key 8 with role 16 is a role order in the local and MPI paths. The
  native caption under row 8 is hidden while Base medics owns it; row 5's
  caption is never hidden.
- **`src/shared/DrivableCraft.h`**: `NeedsPickupRow` is constructors only; a
  service truck uses the native Pick Me Up.
- Fixtures: `CommandUiTests` (T-1002 block: 5 stays native, 6/7/8 by keyboard,
  click and MPI, one truck's 8 is Base medics and never a pickup),
  `RuntimeUiTests`, `Test-KeyBindings.ps1`.

## 0.5.1 — drivable support craft (T-1081, T-1082, T-1083)

- **ODF projection** (`src/shared/RuntimeFx.h` `ProjectDrivable`, called from
  `WorkshopBootstrap.cpp`): every non-CPU ODF whose root class is a
  construction rig, APC, bomber, artillery or service truck gets
  `[CraftClass] canRescue = true` and `AIOnly = false`; construction rigs and
  service trucks also get `[GameObjectClass] needPilot = true` (T-1082).
- **`src/shared/DrivableCraft.h`** (new): world-0 state for
  - VRV Pick Me Up (`StartPickup`, `UpdatePickups`, `Board`): the craft drives
    to the player's pilot; within 14 m across and 8 m up the pilot takes the
    seat (`SetPilotClass`, `SetAsUser`, `RemoveObject`). A native Pick Me Up
    that arrives without boarding ends the same way (`CompleteNativeRescue`).
    A native Pick Me Up of an APC, bomber or Archer within 60 m becomes a VRV
    one (`AdoptFlyerRescue`: Go To replaces CMD_RESCUE before the engine's crew
    bails out in the air); within 25 m a crewed flyer gets
    `SetCommand(CMD_DEPLOY, 1)` (a bare `Deploy` loses to the priority-1 Go
    To) and an empty one `Deploy`; the Go To is not refreshed for 2 s after
    that; a landed flyer boards from 32 m. Liveness of craft is `Intact` (`IsAlive2` is false for an empty
    craft that needs a pilot).
  - Rig builds from the seat (`Offers`, `FindSite`, `Start`, `UpdateJobs`):
    a ConstructionRig builds through the engine (`EngineRigBuild.h`
    `rigbuild::Begin`: `SetBuildClass` 0x13a75f, `SetBuildMatrix` 0x13aad8,
    `StartBuild` 0x13aab6, all RVAs signature-checked), so the engine pays,
    draws its own construction and places the building. `SetBuildMatrix`
    snaps the site X/Z to a 32 m terrain grid (0x270a63), up to 16 m on each
    axis, 22.6 m in all; `kSNAP_RANGE` is 24 m (16 m turned down about one
    order in five as `NO_ROOM`). `rigbuild::Preview` asks for the snapped
    place unpaid (`SetBuildMatrix` without `SetBuildClass`, read +0x990,
    `CancelBuild`) and for the squares the building takes (0x13a3ff, 16 engine
    units a 32 m square). `FindSite` tries the places whole squares around it
    (`BuildSite.h` `Pick`, no trigonometry, the same order on every machine):
    9-64 m from the rig to the squares' edge, ahead of it, nearest first, flat,
    no square with anything registered on it (0xe09d, what the commander's red
    outline 0x13920c -> 0x271ac0 asks), none under another constructor's build
    (T-1086; 24 m between middles let two 64 m Kilns overlap by half).
    `tools/Test-BuildSite.ps1` runs the pick.
    A row of the list that cannot be ordered is grey like the command panel's
    (T-1087): `EngineRowState.h` sets the disabled bit 4 in the flags (+0x118)
    of its key, item, backgrounds, text and cost, what the engine's 0x19f99c
    does, so the colours are state 4 of the player's own COMMANDTEXT group. The
    "(locked)" and "(too far)" texts are gone, a slot without an item has no
    row (`tools/Test-RigPanel.ps1`).
    The engine's posit stays the job site. Leaving the site or undeploying
    calls `CancelBuild`
    0x13a9b9, which refunds only `class+0x668` (ODF scrapReturn, without the key
    scrapValue `class+0x664`; T-1083 CRC check of the key hashes); VRV adds the
    rest of the price, and a refused or misplaced `Begin` returns everything
    the team lost. Other rigs:
    scrap paid at start; the building is placed after its `buildTime`; the
    rig leaving the site, undeploying or dying refunds.
  - Packing up (T-1085, `PackUp`, `StartPackUp`, `UpdatePackUps`): a finished
    building (not an upgrade) presses Deploy on the rig its player drives,
    `Vrv185PressDeploy` (`EngineApi.h`, native `SetControls` with
    `CTRL_DEPLOY` only) once an update in world 0 until it leaves the deployed
    state, at most 3 s; new work or the player's own undeploy ends it.
  - Repairs (`OrderRepair`, `BeginRepair`, `UpdateRepairs`, `RepairCost`,
    `PickRepairTarget`): cost `round(scrapCost * lack / maxHealth)`, at least
    1; health returns at `ceil(maxHealth / max(8, buildTime))` per second,
    computed from whole seconds since the start. Leaving 55 m, a new order or
    the player boarding stops the job and refunds the unrepaired share. The
    rig plays its `cons` animation. `rigbuild::Show` puts the engine's
    construction effect of the target's class over it unpaid (`SetBuildMatrix`
    + `StartBuild`), `Hold` keeps its clock at `share * (buildTime - 3 s)` so it
    never finishes, `Hide` cancels it; `SweepShows` drops an orphan once after
    a load.
  - Empty-craft landing (`StartLanding`, `UpdateLandings`): an APC, bomber
    or Artillery its player left, or any empty one found high every 2 s, is
    `Deploy`ed (their landed state in VSR), up to 3 tries, never while
    deployed or deploying, followed until 12 m when deployed, 30 s limit.
  - Driven service truck (T-1083, `TermsOf`, `ServiceNeed`,
    `UpdateDrivenService`): the engine's `ServiceProcess` does not run under a
    player, so for a team whose player drives a service truck VRV picks, once
    a second while it has none, the friendly patient within ODF
    `[ServiceTruck] supplyRange` (buildings +12 m) lacking the largest hull
    share (ammo counts half; `serviceCraft`/`serviceBuildings`/
    `servicePilots`/`serviceSTs`/`serviceAllies`), and each turn adds
    `(r*(k+1))/tps - (r*k)/tps` hull and ammo (r = `supplyRate`, else
    `healthRate`/`ammoRate`; k = turn mod tps) until it is full or 6 m past
    the range. Terms are cached per ODF.
  - Seat triggers (T-1083, `SampleTriggers`, `TakePress`, `DeployedLately`):
    `UnitOrders::Execute` samples `GetControls(player).fire` of a player in an
    APC or bomber every turn in world 0, before the `kCHECK_TURNS` gate; an
    edge is one press, a new seat waits for release, a press within 0.4 s
    (`GetTime`) of the last is the same click; the APC's `deploy` control time
    is kept for 2 s.
  - APC squads (`Squad`, `TrackSquad`, `SquadClick`, `ReleaseSquad`,
    `RecallSquad`, `UpdateSquads`): `[APCClass] soldierType`, `soldierCount`
    (≤ 16), `SoldierAltitude`, `maxUndeployTime`, `CanReloadAtRecycler`.
    Release builds the soldiers on a fixed 16-direction ring (no trig) 13 m
    out; recall `Retreat`s them, re-sent every 3 s, and boards each within
    8 m across and 10 m up; after `maxUndeployTime` all within 150 m board.
    `NoteNewPerson` (AddObject, world 0) queues persons; one of the APC's
    `soldierType` within 40 m is removed when the player pressed Deploy in
    the last 2 s, or the empty APC is in a VRV landing or pickup. A driven
    APC's ammunition is held at 0 (`InternalSoldiersAreAmmo`) and restored to
    full on hand-over to an AI crew when soldiers are aboard. Recycler
    replacement: one per 3 s, APC landed within 60 m.
  - Driven bomber (`BombTermsOf`, `DropBomb`, `UpdateBombLoads`):
    `[BomberClass] bombName`, `reloadTime`; drop needs full ammunition, not
    deployed, 20 m up; `BuildObject(bombName)` 6 m below the hull, ammo 0.
    Landed within 40 m of `GetObjectByTeamSlot(team, DLL_TEAM_SLOT_BOMBERBAY)`
    the ammunition returns in `reloadTime`, integer-exact per update.
    `UnitOrders::UpdateSeatFire` warns this machine's bomber pilot once when
    the team's Bomb Bay is at 25 % or less (`m_BayWarned`, reset above 50 %):
    the engine destroys the bomber with its bay, the player ejecting
    (probe baydeath-2).
  - `ScrapRestoreHost.h` `MaxAmmoOf` is 0 for `CLASS_BOMBER` and `CLASS_APC`:
    the pocket service and the scrap bonus leave their ammunition alone.
  - `TransferState`/`ConvertAll`/`Reset` for the HNU4/HNU5 save tail; HNU6
    (`kTAIL_TAG41`, T-1083) adds each team's truck, patient, next scan and
    totals after the demolitions, then the APC squads (count, then per squad
    apc, team, aboard, recall, refill, out and 16 soldier handles). HNU7
    (`kTAIL_TAG42`) adds the landings under way, the seat triggers, the rigs
    packing up, the soldiers born since the last check and, from
    `UnitOrders::TransferDrivable`, the craft each player drove last
    (`m_DrivenWas`), so a machine that joins during a landing acts like the rest.
- **`UnitOrders::PoseBuilders`** poses the rig's `cons` animation every turn
  of a build or repair (`SetAnimation` + `SetAnimationFrame`, about 15 frames
  a second): the walker controller turns back to idle within a second
  otherwise. (A VRV-drawn beam, `BuildBeam.h`, was dropped in T-1082 for the
  engine's own effect.)
- **`src/shared/UnitOrders.cpp`**: VRV order stream tags 11 (rig build), 12
  (Pick Me Up), 13 (repair), validated against sender team and the player's
  own craft; command rows 8 Pick Me Up (constructors on the root page) and
  7 Repair (AI constructor); `UpdateRigMenu` (the
  list shows while the rig is deploying or deployed, C toggles it only on a rig
  that drives, digits build while deployed, F repairs); one-line seat hints
  (`UpdateSeatFire`); race voice line
  `ivcons07.wav` / `fvcons06.wav` when a repair begins.
- **`mod/Data/Config/Escape/vrv_rigbuild.cfg`**: build list overlay with the
  F Repair row; `tools/New-KeyBindings.ps1`: row 7 Repair.
- **`src/shared/UnitDefense.cpp`** `RetrySecure`: a refused retry waits 30 s
  (was 10 s); at most one retry attempt per turn.
- **`src/shared/EngineThirdPerson.h`** `UprightEye`, called first in
  `CommitCockpit`: when the cockpit pose of the player's craft has both up and
  front against the rendered hull (dot < −0.1), up and front are negated
  (a 180° turn about the right axis). The Archer's `hp_eyepoint` sits under
  two −90° X turns (`hp_dummyroot_1`, `turret_y_1`) and faces backward and
  upside down in the folded pose. View only: `obj+0x728` and gameplay are
  untouched. `LevelEye` (`ThirdPersonCamera.h`, `foldingEyeCraft`) keeps the
  Archer's view on the hull from the first turn the deploy state moves until the
  eye has settled (about 3.6 degrees, at least 1 s), gliding over 0.5 s: the eye
  rides the folding gun and swung from -47 to +85 degrees.

## 0.5.0 — Recursive Audit X

- **Planning snapshot cache and decision telemetry** (`src/shared/UnitDefense.cpp`,
  `src/shared/UnitDefense.h`, `src/shared/UnitOrders.cpp`).
  - `PlanFloor`, `PlanFlat`, `PlanTravelGet/Put`, `PlanViewGet/Put`,
    `PlanInsideGet/Put`, `PlanLegGetEx/PutEx` are exact memoizations keyed by
    the IEEE-754 bits of every input coordinate. Tables are fixed-size and
    direct-mapped: `floor[8192]` (16 B), `flat[4096]`, `travel[1024]`,
    `view[1024]`, `inside[4096]`, `leg[1024]`; no allocation on the query path.
  - A `DefensePlanScope` opens a batch: the outer scope bumps the epoch,
    invalidating every slot lazily; nested scopes share it. Scopes are declared
    by `UnitDefense::Execute`, `PlaceBaseTurret`, `StartSecureTurrets`,
    `StartSecureUnits`, `RetrySecure`, `UnitOrders::StartDefendOrder` and
    `UnitOrders::StartSecureOrder`.
  - `DefenseAreaData` is built once per batch and shared by transient
    `DefenseArea()` objects; `InsideCached` reuses exact point results inside
    `LegInside`. `Init()` and `LoadTail()` call `PlanInvalidate()`.
  - `SecurePoolSafe` counts the threat checks it performs. `PlaceBaseTurret`
    evaluates the cheap exact filters (map bounds, enemy-base clearance,
    obstacle/spacing) before flatness and travel sampling; all filters are
    AND-ed, so the accepted set, order, scores, chosen post and issued commands
    are unchanged.
  - `PlanDecision` logs a bounded line for a top-level decision of 20 ms or
    more and a periodic median/P95/max line; nested decisions are included in
    the parent's deltas and never double counted.
  - The production source builds with `VRV_DEFENSE_NO_PLAN_CACHE` for
    `Test-Defense.ps1 -NoPlanCache`, which proves ordered-decision parity and
    measures the query reduction on identical fixtures.
- **Continuous 10 s flight recorder** (`src/shared/PerformanceCapture.h`,
  `src/shared/UnitOrders.cpp`).
  - `vrv::performance::FrameWindow` holds a 192-bin frame-interval histogram:
    0.5 ms bins under 32 ms, 2 ms under 128 ms, 8 ms under 384 ms, 32 ms under
    1408 ms, 128 ms under 3456 ms. The render thread `Record`s a successful
    Present interval with relaxed atomics; nothing allocates or blocks.
  - `FrameWindow::Take` exchanges the window and derives P50/P95/P99/P99.9
    (upper bin edge), average FPS from the sum of intervals, and 1%/0.1% lows
    as `1e6 / p99` and `1e6 / p99.9`.
  - Foreground gating is set by the mission UI tick
    (`focus && !escape && GetCurWorld() == 0`); background presents are counted
    as `bg`, and frames of 500 ms or more as `long`, and neither enters the
    histogram. The same tick logs turn count/TPS, focus, Escape, world, map file
    and `VRV_BUILD_ID_STR`. A second line averages the exclusive attribution
    buckets (`dll`, `msn`, `nav`, `rig`, `prep`, `hook`, `vfs`, `presWait`,
    `unattr`) and the per-turn DLL cost for the same window.
  - The 10 s/60 s report timers and the frame window reset on `WatchEpoch`
    change (mission transition) and on `PresentTrace::ResetTelemetry`.
- **Process memory telemetry** (`src/shared/UnitOrders.cpp`). Every 60 s:
  `NtQueryInformationProcess(ProcessVmCounters)` working set, private bytes,
  virtual size/peak, pagefile and page faults, plus the largest `MEM_FREE`
  region from a `VirtualQuery` walk (once a minute, not on a frame path).
- **Settings panel stage timings** (`src/shared/GamePrefsHost.cpp`).
  `Make` logs swatches CFG, radar preview, stream switch and native exec
  separately when the build exceeds 20 ms; `ShowScaled` logs make/page
  vars/children/values/pick for a page switch; `Remake` logs its two halves;
  `MakeRadarPreview` logs render, write, mount and release. `NowUs()` uses
  `steady_clock`; no behaviour changed.
- **Version** `0.5.0` in `VERSION` (canonical, consumed by `build.cmd` and
  `New-BuildIdentity.ps1`), changelog, performance record, release notes and
  Workshop description.

- **Frame guard on the Killfeed kill path** (`src/shared/KillfeedHost.cpp`,
  `tools/tests/KillfeedHostTests.cpp`). `OnKill` called `DrawKind`
  unconditionally, so the first kill of a kind with no icon file read the mesh
  and rasterized the picture (15–172 ms) even while `vrv::perf::Slow()` was
  armed — contradicting the guard's documented contract ("a generated Killfeed
  icon" waits for the frames). With the guard armed the kill now calls
  `MeetKind` for the victim and killer (the same bounded queue as `AddObject`)
  and leaves the generic building/craft glyph; `Prepare` draws the picture on
  the first idle UI tick after recovery and the next rebuild carries it. No
  change on healthy frames. `KillfeedHostTests` gains 5 checks: no mesh read,
  no icon entry and no mount on the lost frame; the picture once after
  recovery; the rebuilt feed contains `vrv_kfm_ibpgen00.dds`; the guard is
  released.

- **AI combat target ranking** (`src/shared/TurretPriority.h`,
  `src/shared/EngineTurretTarget.h`, `src/shared/ObjectScan.h`,
  `src/shared/AiDispatch.cpp`, `src/shared/UnitOrders.cpp`,
  `src/shared/CpuTactics.cpp`, `src/shared/UnitDefense.cpp`,
  `src/shared/WorldObjectIndex.h`).
  - `Tier` is now `Combat(0) > Service(1) > Building(2) > Pilot(3)`.
    `ClassifyTarget` keeps gun towers/spires, weapon mines and torpedoes in
    Combat, moves scavengers, constructors, service trucks, tugs, empty craft
    and deployables into Service, puts static structures into Building, and
    keeps pilots last. `ClassifyClassLabel` applies the same taxonomy to DLL
    `Get_GOClass` strings.
  - The native combat/turret hook (`EngineTurretTarget.h`) uses the new order
    for every engine scan it owns: the eight `FindNearestEnemy` sites, the Gech
    cone scan, the AssaultTank candidate list, the SAV pilot hunter, all
    retaliation substitutions and all locked-target preemptions.
  - `PriorityEnemyNear()` (`ObjectScan.h`) ranks hostile craft, persons and
    buildings by tier, then XZ distance, with a synchronized tie-break
    (team, place, class, shared object sequence) so MPI peers choose the same
    target. It reuses the per-turn `CraftOrPerson` spatial lane and a new
    `SpatialClass::Building` lane, so repeated picks do not rescan the world.
  - The ranked pick replaces nearest-any in the CPU commander and lieutenants,
    idle fighters (`ReactIdle`), guarded escorts (`WatchGuarded`), hunters
    (`HuntLook`, `Hunt`), Attack-Move and reactive Go To auto-target
    (`UnitOrders`), carrier waves (`Carriers`), raid threat response
    (`CpuTactics::NearestHostile`) and `UnitDefense::StationFire` (soft craft
    no longer compete in the combat tier; a building outranks a pilot).
  - `UnitDefense` stores the per-entry tier in a runtime-only parallel array,
    so the serialized `Soft` record keeps its byte shape and old saves load.
  - Tests: `SessionFixesTests` covers the 4-tier classifier and ordering,
    `ObjectScanTests` proves combat > service > building > pilot selection and
    the pilot opt-in; the declared 148-script tactical suite passes.

- **Busy-base turret fire pressure snapshot** (`src/shared/UnitDefense.cpp`,
  `tools/tests/DefenseTests.cpp`).
  - `StationFire` scored every candidate with "how many friendly turrets
    already fight it", and recomputed that count by rescanning all turrets
    inside the per-candidate loop: O(turrets × candidates × turrets) native
    reads per turret per turn.
  - The same counts are now collected once per call into a 2,048-slot
    open-addressed table (full-handle key, direct increment). No turret's
    `fight` changes between the snapshot and the candidate loop, so every score
    is bit-identical. If the table ever fills (more distinct concurrent turret
    targets than a base can hold), the code falls back to the exact
    per-candidate scan.
  - `DefenseTests` counts `IsAlive2` reads over 48 in-range candidates and 48
    other turrets: **2,352 on the previous source versus 143 now**, with the
    chosen target unchanged. Neither the fixture nor the production path adds
    an allocation; `Test-Defense` passes 1,663 checks in Debug and Release and
    `Test-DefenseDiff` still matches all 1,703 ordered native commands.

- **Defense safety snapshot** (`src/shared/UnitDefense.cpp`,
  `src/shared/UnitDefense.h`, `tools/tests/DefenseTests.cpp`).
  - The owner's 30 FPS scene log (`VRV-20261211-020557-804`, quarry.bzn,
    build `0.5.0+native...095351Z`) records `Defense plan: RetrySecure` at
    30.2-49.1 ms (p95 30.2-41.8 ms) with 80-93k threat checks per decision,
    matching the `turn max 42-53 ms` and the FPS dips to 18.6. The sustained
    ~30 FPS average is engine time: the UI-watch attributes only ~2 ms of the
    31.5-36.1 ms frame to VRV.
  - `SecurePoolSafe` replayed every pool candidate against every foe and gun,
    reading `IsAround`, `IsAlive2`, `IsBuilding`, `IsPowered`, `IsTeamAllied`,
    the base slots and `WeaponReach` for each pair. `Scan()` now publishes a
    per-turn snapshot: each foe/gun's building and power flags, each weapon
    reach, all 15 teams' recycler/factory handles, positions and armed keep-out
    radii, and the 15x15 alliance matrix.
  - `SecurePoolSafe`, `EnemyNear`, `PathDangerous` and `NearEnemyBase` read the
    snapshot while `m_ThreatSnapTurn == m_Turn` and fall back to the old live
    queries otherwise (test fixtures and direct calls). Handle liveness is
    deferred: a threat or base is checked with `IsAround`/`IsAlive2` only when
    it would otherwise veto the leg, so a dead entry never changes the result.
    `WeaponReach` returns its per-turn cache before opening the reach timer.
  - The snapshot is runtime only and never serialized; `Init()` and a load
    clear it (`m_ThreatSnapTurn = -1`), and `Soft` keeps its save record shape.
  - `DefenseTests` proves the reuse: 50 `SecurePoolSafe` replays with 24
    hostile craft add at most 4 native eligibility reads (bound check), and
    `Test-DefenseDiff` still matches all 1,703 ordered native commands
    (identical handles, order and IEEE float coordinates). `Test-Defense`
    passes 1,664 checks in Debug and Release.

## 0.4.9b

- **Pixel-sharp NO-AA HUD, MapRadar & UI fonts** (2026-12-06).
  Rebuilt `mod/Data/HUD/colorize*.dds` with `-if POINT -m 1` (`New-HudColorize.ps1`)
  and extended `EngineCrosshairSharp.h` (`D3D11_FILTER_MIN_MAG_MIP_POINT`, `CLAMP`,
  `MaxLOD=0` + `Sprite::Draw2D` integer quad snapping) to cover the MapRadar
  terrain bitmap (`*(image + 0x4aa0d4)`, checked directly on the zero-syscall
  fast path in `SetMaterialThunk` and `IsSharpBitmap` so mid-mission `MapRadar_Init`
  recreation takes effect immediately), `colorize*`/`bzone`/`blnkspot`/`sight`
  sprites, IFace scaled `colorize*.dds` sheets, and engine UI font atlases,
  leaving 3D world materials smoothly filtered (`Test-EngineCrosshairSharp.ps1`
  499 checks in Debug+Release).

- **T-1068 — recursive audit II, Wave 2 world object index & remaining waves** (2026-12-06).
  Resolved all eight Wave 1 audit findings (`P0-01`..`P0-08`), implemented Wave 2
  (`WorldObjectIndex.h`), and completed the remaining offline performance waves:
  shared per-route `RouteDemand` visibility policy (`SatelliteRtsHost.cpp`,
  9,216-tuple differential matrix in `SatelliteInputHostTests.cpp`); persistent
  starvation-free 512-slot `RouteScheduler` with O(1) lookup, O(log N) priority
  queue, 4-way 8,192-slot served history, coalescing, cancellation, adaptive
  4-tier `FrameGuard` budgets, and full per-stage + percentile accounting
  (`VisualRouteScheduler.h`); budgeted visual builder approach caching
  (`ApproachCache`) plus zero-overhead independent `EngineRigApproach::TakeStats()`
  telemetry (`EngineRigApproach.h`); overflow-safe monotonic clocks
  (`QpcToMicros`/`Trace::Now`); mission/save/world and local 96 m spatial
  building navigation invalidation (`DllBase.cpp`); exact target-average
  `PublishClock` (8.00 Hz at 20 and 10 TPS without burst); terrain-draped route
  geometry cache (`DrapedRouteCache.h`: 4,096-slot `TerrainCellCache`, 512-slot
  `RibbonGeometryCache`, `AppendMeshBatched`, `OverlayRenderStats`) and radar 2D
  segment cache (`EngineMapRoutes.h`); synchronously invalidated per-world
  `WorldObjectIndex.h` wired across 10 production subsystems; hidden-UI editor
  gating & `StatusPanel` caching (`UnitOrders.h/.cpp`); persistent shared Win32
  `VrvLog.cpp` append handle with in-memory 4 MB rollover; and restoration of 7
  runtime-contaminated `mod/Data/vrv_defaults_*.bin` blobs (retaining only
  intentional `vrv_defaults_0060.bin`). Added `Test-VisualRouteScheduler.ps1`
  (877), `Test-DrapedRouteCache.ps1` (41), and `Test-WorldObjectIndex.ps1` (123);
  `Test-TacticalOrders.ps1` passed **140/140** and `build.cmd native` built all
  6 DLLs (`LIVE_UNVERIFIED`; see `docs/PERFORMANCE.md`).
- **T-1067 Wave 1 — satellite visual-route scheduling** (2026-12-05).
  `SatelliteRtsHost.cpp` keeps a bounded, rotating visual-route work queue and
  a 512-slot hashed route cache. Native A* is issued only while Satellite view
  or a selected local craft can draw the overlay, at most eight calls and
  2.0 ms per publication; the cursor advances so later units cannot starve.
  Good routes are fresh for 2.5 s, drawable-but-stale for 15 s while their
  refresh waits, and negative results last 4 s; keys carry the navigation
  generation, and the builder near-side approach query is skipped while the
  overlay is hidden. `UnitOrders` now paces publication with `PathRefreshDue`'s
  exact wall-clock interval (`1e6 / path.rate`) instead of `TPS / rate` integer
  division, so command-triggered and periodic requests share one coalesced
  rate. Native A* calls, total and maximum duration, cache hits/stale/negative/
  misses and pending requests are logged separately at most once per 10 s.
  `Test-SatelliteRts.ps1` covers demand gating, exact 8/s intervals at 20 and
  10 TPS, turn-rewind reset and the fresh/stale/expired/moved-start cache
  lookups; the declared suite passed 137/137 and all six DLLs built.
- **VRV 0.4.9a — presentation guard for late frames** (2026-12-04). Added
  `FrameGuard.h`: the UI tick measures the frame it saw, arms the guard above
  200 ms and releases it under 80 ms. While it holds, `KillfeedHost::Prepare`
  generates no icon and rebuilds no layout, and `WorkshopBootstrap` writes and
  mounts no presentation stream (Killfeed, Damage Direction, Hitmarker, Target
  HUD, Avionics, hit sounds), so a late frame cannot be made later by a rebuild;
  callers keep their previous resources and retry after recovery. `DllBase.cpp
  Update()` is timed per turn and the `Frame:` line reports its total, worst turn
  and call count. Gameplay, orders and simulation state are untouched. The
  customer's 800 ms frames could not be attributed to a VRV timer, so this bounds
  VRV's own optional work instead of naming a cause. `Test-FrameGuard.ps1` (16
  checks) runs in `build.cmd` and the suite.
- A rebuild deferred by the guard is not a failure: `DamageDirectionHost`,
  `AvionicsHost` and `KillfeedHost::Render` skip the attempt while held (or
  keep the first build running) so a blocked mount no longer sets `failed`
  for the mission or drops the Killfeed layout cache.
- **VRV 0.4.9 — AutoBuild weapon loadouts, 3D Go To markers, radar routes & 16 gameplay fixes**
  (2026-12-02). Added `AutoBuildLoadout.h` to resolve native BZCC 2.0.185 `<odf>:%X` team
  loadout clones and live `customCost` (`[cls + 0x660]`) for Factory and Recycler AutoBuild,
  and unified AutoBuild on key `F` across all races/producers while preserving native slots
  `9`/`0`. Added deep customization for holographic 3D Go To markers (`GotoMarker.h`,
  dedicated `Ctrl+. > 3DMark` page 20 with 38 live `goto3d.*` settings: 8 outer ground
  shapes, 5 animations, 5 light-beam styles, 7 crosshairs, 7 pointers, 5 unit-icon modes,
  4 tints, F1..F10 labels, glow disc, distance scaling and per-layer colours), Map/Cockpit
  radar styled routes and 8 destination marker shapes (`EngineMapRoutes.h` verified against
  `WorldToMap+5` so it installs cleanly alongside `satmap`'s `0x1a91c1` wrapper,
  `EngineRadarGrid.h`, `Ctrl+. > Routes` page 19 with 26 `rroute.*` settings including
  separate Cockpit Radar opacity/marker colour and unpicked opacity), expanded `Paths`
  (page 18, 38 settings: 8 `BuildStyledOrderRing` target ring shapes/animations, `All rings`
  clarity, `Attack col`, fixed `Kind` end-colour fallback under attacked enemies plus
  independent 8-choice `Target end` & `Target end col`) and `Form` (page 17, 19 settings:
  formation slot mark shapes/colours and full ground click-pulse customization `pulse.*` via
  `CommandMarker.h`/`EngineCommandMarker.h`), bidirectional live sync (`SyncLinked`) for
  mirrored master toggles (`GamePrefs.h`/`GamePrefsHost.cpp`), a 2-row bottom tab bar
  (`HudTuner.h`, `New-HudTuner.ps1`, `GamePrefs.h` `MenuCfg`) fitting all 21 tabs cleanly,
  always-visible builder paths/rings with idle-rig ghost cleanup (`SatelliteRtsHost.cpp`),
  separated RTS `Shift+Click` waypoints from FPS `Shift+Space` ground Go/Attack (guarded
  against chat/closed command panel), and stabilized moving third-person reticles
  (`EngineThirdPerson.h`). Added combat-first turret targeting (`EngineTurretTarget.h`,
  `TurretPriority.h`), empty-turret dry-fire suppression and pocket-charge/bay-reload
  return, 5-minute safe-idle Auto-Defend (`IdleAutoDefend.h`) with deterministic MPI
  ordering and non-destructive `<= 60 m` turret relocation checks (`UnitDefense.cpp`),
  restored Recycler free service pods (`AutoPods`), full-hull low-ammo `CMD_GET_RELOAD`
  fighter routing, Scion Arc Cannon no-morph enforcement (`ArcNoMorph.h` wired into
  `UnitOrders.cpp` and `AiDispatch.cpp` `SonicMorph`, locking `CMD_MORPH_SETUNDEPLOYED` with
  `kPLAYER_PRIORITY = 0` on human teams and unlocking on weapon swap), upgraded critical-HP
  enemy AI retreat (`CpuTactics.cpp`/`CpuDirector.cpp`/`AiDispatch.cpp` with `IsRetreating`
  override protection, 38%/55% hysteresis, pod -> bay -> rear-home -> truck -> 220 m
  emergency disengage cascade, and retreat-boost publication), completed enemy ISDF gun
  towers (`CpuTactics.cpp`), AI veteran diagonal strafe-jump nose-down retreat boost
  (`RetreatBoost.h`, `EngineRetreatBoost.h` hooking `AiTask::ApplyMoveControls` `0xe5671`
  and `HoverCraft::Simulate` `0x15dbef` with closed-loop pitch/cross-track trim, Hover Ace
  lift suppression, and cross-world MPI lockstep trip publication across `UnitOrders`,
  `UnitDefense`, `HuntTactics`, `HealAll`, and `CpuTactics`), minigun FX refresh
  (`EngineWeaponRefresh.h`, `WeaponFx.h`), Recycler `buildTime` parity and direct-list/localized
  Constructor Empty Scout support, and no-boarding death ragdoll guard (`DeathRagdollHost.h`).

- **Ground path page, spreading Space orders, builder and pool routes** (2026-11-30, T-1063,
  SRC-933). Space now queues the formation itself instead of waiting for the native Go To
  to be observed, so a group no longer drives to the one clicked point when the watch
  misses it. A construction rig's page is recognised without looking for a "Build" caption
  (rigs list their build items directly), and the Build Empty Scout row now uses the same
  script key6 adapter as the other rows, so a mouse click builds as well as the key.
  Added a Paths settings page (Ctrl+. > Paths, mirrored in Options): show Off/Picked/Always,
  colour, saturation, opacity, width, Solid/Dashed/Dotted/Dash-dot, updates per second, end
  marker None/Diamond/Circle/Square and its size, per-role switches (combat, service,
  scavengers, builders), builder build-site routes, scavenger pool routes and the pool ring,
  and idle opacity. Overlay routes are cached only while their start stays within 6 m, and
  leading points behind the craft are dropped, so a moving unit no longer draws a ribbon
  back through its old position.

- **Fix flying Service Trucks & tracked vehicles under Untouchable** (2026-11-26, T-1016
  regression fix). Fixed three bugs in `Untouchable.h` and `UnitOrders.cpp` that lifted
  tracked Service Trucks (`ivserv`/`fvserv`/`evserv`/`cvserv`) into the air: (1) corrected
  exact BZCC `Get_GOClass` names (`CLASS_SERVICE`, `CLASS_SERVICEH`, `CLASS_HOVER`,
  `CLASS_TURRETTANK`), (2) restricted Untouchable's reduced-gravity impulse in
  `NativeJetPhysicsForImage` strictly to genuinely airborne `HoverCraft` above their hover
  cushion (`AirborneGlideEligible`, never `TrackedVehicle`, Walkers, or pad-parked craft),
  and (3) removed upward `vel.y` lift on non-Person `UnitKind::Other` craft in
  `UntouchableStep`. Covered in `UntouchableTests.cpp` (`Test-Automation.ps1`).

- **End-of-game & Main Menu overlap fix** (2026-11-26, T-1020, SRC-893). Restored
  `AutoStart::Entry(Page::Main)` to pure stock `bzgame_init.cfg` + `FadeIn ShellMain`
  (moving the menu-trip return cleanup to `Page::MapReturn`), added mutual `Deactivate`
  cleanup on `ShellMain` (`New-MainMenu.ps1`) and `ShellInstant` (`New-InstantPages.ps1`)
  across all debrief and sibling shell screens (`InstantDeBrief`, `SingleDeBrief`,
  `ShellMultiEnd`, etc.), and added a native `GuardShellOverlap()` watchdog in
  `MenuKeys.cpp` that automatically deactivates `ShellMain` (`kVT_DEACTIVATE = 0x38`) if it
  stays co-active with any full-screen debrief or sibling shell page for >= 150 ms. Covered
  in `PlayRollTests.cpp` and `MenuKeysTests.cpp`.

- **Instant Action `Random Map` button** (2026-11-26, T-1019, SRC-892). Added a `Random Map`
  button directly beneath the minimap preview on `ShellInstant` (`bzshell_instant.cfg` via
  `New-InstantPages.ps1`), handled natively in `MenuKeys.cpp` (`Action::kRANDOM_MAP`,
  mouse click and keyboard Enter) to pick a random map different from the current selection
  and drive `ICListBox`'s native selection handler so `shell.instant.name`, row highlight,
  scroll position, minimap preview, and `MapSpecs` update immediately. Covered in
  `Test-EscapeMenu.ps1` and `MenuKeysTests.cpp`.

- **Experimental (IA Only) Ragdoll and VRV Tactical Radar switches & playable completion**
  (2026-11-26, T-1018, SRC-891). Added `Experimental (IA Only): Ragdoll` and
  `Experimental (IA Only): Tactical Radar` Off/On switches (default Off, IA-only via
  `!IsNetworkOn()`, persisted in `VRV-experimental.txt` via `ExperimentalPrefs.h` with zero
  save-file shape changes) to both `Esc -> Play` (`VrvEscapeAces`) and
  `Main Menu -> Options -> Play` (`VrvShellPlay`). Ungated death ragdoll production bindings
  (`CombatVisualsHost.h`, `CombatVisuals.h`, `DllBase.cpp`, `EngineApi.h/.cpp`,
  `SceneSaveAssets.h`, `WorkshopBootstrap.cpp`) behind `vrv.exp.ragdoll`. Completed VRV
  Tactical Radar (`Avionics.h`, `AvionicsHost.cpp`, `GamePrefsHost.h/.cpp`) to playable
  in-game state when `vrv.exp.radar` is On: one-click activation with APD/RWR/MWS/IFF/TAD/CMS,
  `Ctrl+Alt+R` RLD mode switching (`DEM` / `TSM` / `THR`) driving live cockpit radar grid
  density overrides and threat-priority sorting, and live 3D world-to-screen target reticle
  brackets (`VrvAvionicsBox`) projected via `thirdperson::ViewCamera()` + `ProjectWith()`.
  Covered in `AvionicsTests.cpp`, `Test-EscapeMenu.ps1`, and `Test-ClassicWrecks.ps1`.

- **Mortar elevation ladder live weapon-selection fix & runtime projection** (2026-11-26,
  T-1017, SRC-890). Fixed `MortarLadder::HasSelectedMortar` by adding
  `Vrv185GetSelectedWeaponMask(Handle)` (`EngineApi.h/.cpp`), which reads the human player's
  live selected weapon bitmask from `*(uint32_t*)(*(void**)(object + 0x4b8) + 0x9c)`
  (BZCC 2.0.185 `WeaponPanel` RVA `0x1b85ff` / `WeaponHolder::SetWeaponMask` `0x13470b`)
  instead of the static AI/ODF `GetWeaponMask` (`craft + 0x820`). Also fixed ODF classLabel /
  `wpnLadder` detection and projected `vrv_mortar_ladder.cfg` and `vrv_mortar_mark.tga`
  directly in `WorkshopBootstrap.cpp` via `MortarBallistics.h` so rungs are ready on frame 1.
  Covered in `MortarBallisticsTests.cpp`.

- **Untouchable cumulative mobility buff and `#3932FF` inner ammo HUD bar** (2026-11-26,
  T-1016, SRC-889). Every mobile unit (combat and service: hover craft, tracked vehicles,
  walkers and pilots, excluding buildings and Video Editor Camera Pods) now accumulates the
  `Untouchable` bonus (`Untouchable.h`) while actively moving (`>= 1.25 m/s`, ignoring
  stationary hover jitter) without taking damage. Linear progression over 5 minutes (300 s)
  of movement grants up to **+25%** mobility and agility — multiplying per-instance
  `HoverParameters` (12 speed/thrust/brake/turn/steer/jump/damping fields) and
  `TrackedParameters` (6 spin/turn/steer/speed/thrust fields at `object+0x854..0x868` in
  `EnginePhysics.h`), assisting walkers/pilots bounded to `1.25x` base speed, and applying
  up to **25% weight/gravity reduction** via the native physics substep impulse so craft
  glide longer in the air. Any damage at all — including 100% shield-absorbed hits —
  resets the bonus immediately to 0, restores exact baseline physics, and enforces a 30 s
  lockout. Displayed as a 10-segment `#3932FF` band (`VrvUntouchableHud`,
  `vrv_untouchable_hud.cfg` in `GaugeHud.h`) hugging the inner edge of the ammo arc (and
  matching BZ1 UI / lying-bar HUDs). Covered by `UntouchableTests.cpp`
  (`Test-Automation.ps1`), `TargetHudTests.cpp` (`Test-TargetHud.ps1`), and
  `VideoEditingHost.cpp`.

- **Green build-zone placement: allow construction on every green tile** (2026-11-26,
  T-1015, SRC-888). Public BZCC 2.0.185 preview commands (`ConstructionRig`,
  `ConstructionRigT`, `DeployBuilding`, `DeployBuildingH`) validate cell occupancy, slope,
  team ownership and `buildSupport` via `CheckBuildCells` (`RVA 0x271ac0`), then also ran
  `CheckFlat` (`RVA 0x27191c`), which rejected any green build-zone tile bordering two
  existing flattened buildings whose ground pads differed by more than `0.02 m` (2 cm) —
  even though build execution (`0xb7895` / `0xbd065`) never calls `CheckFlat`.
  `vrv::buildfacing::InstallGreenBuildZones` (`EngineBuildFacing.cpp`, called from
  `MapPreparation.cpp`) verifies the exact 2.0.185 prologue and all 4 call sites and
  relaxes `CheckFlat` to return `true`, preserving every red-zone/slope/water/occupied
  rejection from `CheckBuildCells` while eliminating false `CAN'T DEPLOY` on green build
  zones. Covered in `EngineBuildFacingTests.cpp` (`Test-EngineBuildFacing.ps1`).

- **AutoBuild immediate mode: tech-locked fallback, `CMD_DROPOFF` idle & dual-producer
  fairness** (2026-11-26, T-1014, SRC-887). With immediate AutoBuild (`[ON]` on a Recycler
  or Factory) set to a unit whose tech prerequisites are not yet met (e.g. Hadean Mega
  Xenomator slot 3 `Xares FS` before `Believers Vat`), `UnitOrders::AutoBuildStep` now
  falls back to the highest-cost available combat unit ranked below the locked unit (e.g.
  slot 2 `Xares SGS`), waits for that fallback unit's scrap cost when short, resumes the
  configured unit once unlocked, and never falls back to non-combat units. Also fixed two
  live Mega Xenomator stalls: producers with a `Drop Off` rally point (`CMD_DROPOFF`) and
  `!IsBusy` are now treated as idle (`ProducerIdle`), and when both Recycler and Factory
  have immediate AutoBuild enabled, the active turn producer (`ci == 0`) holds scrap until
  its affordable-under-Cap cost is reached instead of letting a cheaper producer (e.g.
  50-scrap Recycler) starve a pricier Factory (60+ scrap) indefinitely. Covered in
  `AutomationTests.cpp` (`Test-Automation.ps1`).

- **Portable Service Pod: the weapon panel's own last row, a stock pod's healing and the new
  cooldowns** (2026-11-26, T-1013, SRC-886). The HUD's pocket discs, the SCRAP shard and the
  JET word and counter are gone. Before mission start (startup/trip overlay in
  `MapPreparation.cpp`, `Runtime\Colours` in `GamePrefsHost.cpp`, and idempotently in
  `WorkshopBootstrap.cpp`) VRV projects the active `bzgame_weapon.cfg` one row taller (18
  units, the weapon rows' own grid), so the four weapon rows rise and the Portable Service
  Pod row takes the free strip at the panel's bottom; the craft wireframe above the panel
  (`StatusIcon`) rises with it. The row keeps a weapon row's looks — the game's `colorize`
  band, a 16-unit icon and the two charges as cells (light blue when ready, grey while
  blocked by cooldown/hit, darker grey when spent; the left cell spends first); with both
  spent the cells go, the icon becomes the scrap icon and the row reads `use scrap`. The
  row is in the weapon rows' colours while a use is possible and grey while it is not, and
  its fill runs across the cells from right to left like a building row: cyan for the 60 s
  use cooldown (was 30 s), orange for the 15 s hit block, whitish for the scrap's 30 s cooldown and its
  30 s hit block (was 60/15). A charge now gives the stock service pod's `serviceUp` — 1500
  hull and 1500 ammo, clamped to the pools — instead of a whole hull and ammo bar, for the
  player and for the AI's own pocket use. The icons are the owner's `hp_service_pod.png` /
  `hp_use_scrap.png` as `Data/UI/vrv_psp_pod.dds` / `vrv_psp_scrap.dds`; the row's other
  textures are made at mission start (`GaugeHud.h`). `Test-TargetHud.ps1`,
  `Test-Automation.ps1` (pocket and scrap rules), `Test-EscapeMenu.ps1`,
  `Test-PackageData.ps1` and `build.cmd native` cover the change. Live check by the owner is
  still needed.

- **An editing session no longer spawns the map's computer base on every load**
  (2026-11-26, T-1012, SRC-885). `Strategy02` skipped the human team's recycler and
  starting units for a My maps editing open (T-1009), but the MPI tick (`ExecuteMpi`)
  still built the computers' bases and starting forces at every load — the log's
  `Skirmish (MPI rules): 1 computer(s) requested, 1 placed` and `Computer #1: 4 starting
  unit(s)` — and the editor's Save kept them, so the enemies came back after a reload and
  deleting them in the editor did not stick. The tick now returns at once while
  `EditingSession()`: the map on screen and in the file holds only what the player
  placed.

- **Map Creator's My maps: the list's selection is a row index, not a row number**
  (2026-11-26, T-1011, SRC-884). The shell binds `vrv.maps.open` to the My maps `LISTBOX`
  as an integer variable, and the engine stores a `LISTBOX` selection in an integer
  variable as the row's **0-based index** (a string variable takes the item's
  `AddTextItem` value). `MapPreparation::OpenMyMap` read it as a 1-based table row, so the
  first row failed with `row 0 of My maps is no saved map now` and every other row opened
  its neighbour. After saving a map in the editor the first row is the freshly saved map,
  which is what the owner picked, and the trip came back to Map Creator instead of
  opening it. New `vrv::mymaps::RowFromSelection` adds the one; `ShowMine` picks index 0
  and `vrv.maps.open` defaults to 0. `Test-MyMaps.ps1` checks the conversion and the
  generated defaults. The packaged build was checked live in the owner's profile: the
  trip logged `Map Creator: My maps row 1, ...Illuminate.bzn (7 files carried into the
  trip's overlay, editing, no strategy)` and the game log `Loaded from file
  illuminate.bzn` — the first row opened, where the old build logged `row 0 ... is no
  saved map now`.

- **Map Creator's My maps: an `Open as` switch, edit (no script) or play** (2026-11-26,
  T-1009). A My maps row set `vrv.maps.edit`, but only `InstantMission` read
  `MapEditing()`; `Strategy02` ignored it, so a strategy map opened from My maps ran its
  whole game — objective, recycler, enemy units — under the editor. `Strategy02` now sets
  no objective, builds no recycler or starting vehicles in `AddPlayer`, and skips the whole
  strategy tick while the mission is an editing session, so a My maps open is empty the way
  `/noscript` leaves it. The My maps section gained `Open as:` radios bound to
  `vrv.maps.editload` (1 = edit, no script, the default; 0 = play a test game);
  `MapPreparation::OpenMyMap` and `AutoStart::Entry` carry the choice to the launched map.
  Owner verification in the running game is still needed.

- **Move `Min scavengers` to VRV Orders and count only mobile field scavengers** (2026-11-25,
  T-994, SRC-871). Moved `MinScavengersTitle`/`Slider`/`Note` (`vrv.orders.minscavengers`,
  0..10) from VRV Screen to the bottom row of VRV Orders (and `VrvShellOrders` in
  Main Menu Options). Fixed `UnitOrders::CountScavengers()` to count only live,
  non-deployed mobile scavengers (`CLASS_SCAVENGER`/`CLASS_SCAVENGERH`, `!IsDeployed`)
  and exclude deployed extractors (`CLASS_EXTRACTOR`), so setting 2-3 builds and
  maintains that many controllable mobile field scavengers instead of stopping at 1.
  Live gameplay verification by the owner is still needed.

- **Hadean slot 11 (`F`) AutoBuild and save/load persistence for Concurrent Scrap & Min scavengers** (2026-11-25,
  T-993, SRC-870). Added `VrvCommandFOff` and `VrvCommandFOn` at slot 11
  (`Pos(10, 296)`, key `F`, with `FixedRows`/`RightRows` layout support)
  exclusively for Hadean producers (`cfg[0] == 'e'/'E'`) so 10-item factories
  keep key `0` native (`0 Krahanos`) while `F` and click toggle AutoBuild in IA
  and MPI (preserving `PublishedTacticalCommands()` across `control.command.cancel`
  while `AutoBuildToggleRequest()`/`PodToggleRequest()` is pending). Appended
  save-tail `HNTX` (`kTAIL_TAG33`) to persist Concurrent Scrap (`m_ParallelScrap`)
  and `Min scavengers` (`m_MinScavengers`) independently of menu/profile
  changes, with `EngineParallelScrap::ApplyLive` synchronizing live and newly
  built generator `Segment::parallel` flags across save/restart/load. Live
  gameplay verification by the owner is still needed.

- **AutoBuild minimum scavengers, Hadean bulletholes, VSR factory key-0 HUD overlap, weapon audio and deploy-zone projection** (2026-11-25,
  T-990/T-988/T-987/T-986, SRC-867/SRC-865/SRC-864/SRC-863). Added the 0-10
  `Min scavengers` slider (default 1) to VRV Screen (`vrv.orders.minscavengers`)
  so AutoBuild maintains the configured scavenger floor (or 0 to disable) while
  keeping MPI lockstep safe. Fixed a live self-deadlock in
  `CombatVisualsHost::Begin()` (`BindImpactClasses` under non-recursive
  `stateMutex`) and updated `WeaponFx::Roles()` / `ProjectDecalSources()` to
  resolve inherited `xpl*` explosions and `[ChargeGunClass]` `ordName1..10`
  for Hadean bulletholes. Extended `ProjectHadeanFactories()` to resolve
  inherited VSR Hadean factories (`ebfact*_vsr`) and `_vsr` upgrades while
  guarding visible native `Command0` in `UnitOrders::UpdateCommandPanel()` so
  `AutoBuild [OFF]` never overlaps a 10th build item, and guarded
  `HudTunerHost::Restore()` partial-layout backfill with `!s.mine.empty()`.
  Fixed `ProjectWeaponAudio()` (safe `AudioValue()` skip on `fireSound = NULL`,
  binary-safe `ReadRadioResource` for `.wav`, case-insensitive parent lookup,
  no double-prefixing or clobbering prior projections) and `ProjectDeployZone()`
  (case-insensitive `Set()`, `DoExtraBuildzoneCheck = false` for inherited
  `DeployBuildingClass`, `DeployBuildingHClass`, and `ConstructionRigClass`
  ODFs). Live gameplay verification by the owner is still needed.

- **Latest-build HUD overlap and Hadean weapons repaired** (2026-11-24,
  T-989, SRC-864/SRC-866). An old saved HUD layout could omit the target
  view's X/Y multiplier rows; filling missing rows from the game's values
  keeps that view clear of the build menu. Impact names discovered after a
  mission's start are now merged, not substituted, so a late Hadean pack
  still leaves bullet holes. Installed weapon `fireSound` files are copied
  into the runtime projection under VRV-owned names, so a dependency's
  `hadchain.wav` is no longer shadowed. Factory ODF names are matched
  case-insensitively. The full declared suite (129 scripts) and the release
  build pass. Live verification by the owner is still needed.

- **Test harness fix** (2026-11-24, T-989). `Test-UiAssets.ps1` used the
  .NET 7-only `SHA256.HashData` and `Convert.ToHexString`; it now uses
  `SHA256.Create().ComputeHash` and `BitConverter`, so the declared suite
  runs on Windows PowerShell 5.1 as well as PowerShell 7.

- **Hadean factory build submenus and a free AutoBuild key** (2026-11-24,
  T-985, SRC-862). The installed FE:R Hadean factory ODFs are projected at
  mission start with `[BuildGroup1..9]`: slots 6 and 7 are Hedoux submenus
  with the normal unit as 1 and the upgraded unit as 2, the old slot 9
  (Atlas MS) moves into the slot 7 group, and the old slot 10 unit (the
  engine's key 0) becomes slot 9. Top-level `buildItem10` is cleared so
  key 0 stays free for AutoBuild. `.vrvpatch` recipes may now append whole
  `[BuildGroup.*]` sections and any `set.<section>` target. The projection
  is deterministic from installed ODFs, so every network peer sees the
  same menu. Native runtime fixture 5618 PASS. Live menu/AutoBuild check
  by the owner is still needed.

- **Bullet holes from late-loaded guns and person hits** (2026-11-24,
  T-984, SRC-861). `CombatVisualsHost::Begin` used to bind each native
  `ExplosionClass` pointer once; a workshop pack whose class registers later
  (the Hadean Particle Gun's `xhcg*` blasts) was never observed, so its shots
  left no holes. Unresolved names are now retried from `Turn` and keep being
  retried until they resolve. `WeaponFx` also projects `xplPerson`, the
  explosion a round uses when it hits a pilot; it now gets the same weapon
  category, strength and decal profile as the round's other explosions
  instead of being invisible to the impact observer. Native runtime fixture
  5612 PASS, combat visuals 578955 PASS, `build.cmd release Strategy02`
  PASS with the ABI guards. Live gameplay still needs the owner's own test.

- **Upgraded extractors are a restoration aura** (2026-11-23, T-980, SRC-858).
  An upgraded extractor (an ODF that provides
  `virtual_class_extractor_upgraded`, the same identity the killfeed uses for
  its icon) mends its own hull 2% of its maximum every 30 s from the moment
  it stands, with no damage-silence wait. Around it, every allied object
  within 500 m, buildings included, regains hull and ammunition: 2% of the
  object's maximum per 30 s window, dripped continuously (the window's phase
  carries the rounding, so a slow object never jumps), at the full rate
  within 100 m and linearly down to nothing at 500 m. Overlapping auras do
  not stack: the strongest rate applies. The towers themselves are excluded
  from the scan and heal once, in their own step. Plain extractors keep the
  T-972 rule (1% every 30 s after 90 s without attacks). Lockstep-safe:
  world 0 only, all timers in turns, state saved with the mission tail. The
  host fixture (`Test-ExtractorRegen.ps1`, `ExtractorRegenHostTests.cpp`,
  54 checks) covers the trickle, the falloff (50 m, 300 m, 600 m), the
  allied/enemy split, the under-fire aura, and the save/load timers.

- **Death ragdolls are articulated** (2026-11-23, T-960, T-966).
  `DeathRagdoll.h` turns a pilot into a pelvis and a chest joined by a
  flexible spine: anatomical cones keep each segment in range, knees, elbows,
  ankles and arm hinges with a fixed bend direction were added, and the
  neck slumps under its own weight. A shot or blast calls a new
  `HitUpper` so the chest pitches over planted feet instead of sliding
  upright. Walker hulls get a full 3D gravity lever (`rx_/ry_/rz_`) instead
  of a one-axis roll that froze them propped on a gun pod, claw or head.
  Constraint solving no longer creates speed: ground clamping and link
  projection cap per-pass correction (a sliding body had gained 8 m/s
  upward and pole-vaulted), a one-sided knee snap is limited to 2 cm per
  pass, and a corpse is put to sleep only while lying down (an upright or
  kneeling pose had been frozen balanced on its head). The visible-vertex
  rig bind in `CombatVisualsHost.h` prefers drawn triangles over hidden
  collision or effect vertices, which could suspend the visible hull above
  the terrain. Covered by the production fixtures the ragdoll suite already
  runs; live acceptance stays separate.

- **Third-person cockpit camera is stabilized** (2026-11-23, T-959).
  `EngineThirdPerson.h` adds the cockpit commit RVAs (`0x11493c`,
  `0x114bbe`) as two more hooked call sites and a `CockpitFollow` state with
  a frame-time smoother, removing the rigid camera's endless micro-stutter
  (T-811) on the commit path while leaving the native pose the data describes
  (T-844). `ThirdPersonCamera.h` reads the same state.

- **Pilot landing keeps the held walk** (2026-11-23, T-968).
  `PilotLandingInput.h` mirrors a held physical W/S/A/D byte into the idle
  walk control immediately before `Person::Sim`: native `ClearThrust`
  zeroes walk controls on the mode switch and does not rebuild them while
  the key stays down, so a pilot landing with a key held stood still until
  it was released and pressed again.

- **Extractor aim and mortar ladder** (2026-11-23, SRC-855/T-975, T-964).
  `WeaponChoiceHost.cpp` treats a `CLASS_EXTRACTOR` as a static aim target
  when `IsBuilding` is false and raises the aim point by `kBUILDING_AIM`
  instead of firing at the ground beside the hull (regression:
  `WeaponChoiceHostTests.cpp:458-464`). `MortarLadder.h` keeps the mortar on
  the ladder when another weapon slot is selected and caches the inherited
  `wpnCategory` per mission instead of parsing the weapon ODF every turn.

- **Warning banner bearing as an arrow** (2026-11-20, T-864, SRC-746). The
  avionics warning line (`avionics.banner`, `Warn banner` in the preferences)
  is a three-value choice: 0 off, 1 the old `N O'CLOCK` text, 2 (default) a
  twelve-hour arrow left of the text, rotated to the contact's bearing and
  ignoring small jitter. The arrow follows a confirmed track through the same
  compass the RWR list uses (1 -> 12 -> 3 o'clock after a 90-degree turn). The
  live re-probe on the current tree exposed a regression: the TAD overlay root
  was generated and mounted but absent from the `Vrv185IFaceSetPosition`
  allowlist, so every avionics rebuild failed and the whole avionics HUD
  (APD, RWR list and banner) stayed off in every mission. `EngineApi.cpp` now
  accepts `|VrvAvionicsTad`, the video-editing overlay cache masks it too, and
  `EngineEventsTests` moves all three roots through the production adapter
  (763 checks). Live three-mode probe with screenshots:
  `.saipen/evidence/T-864/README.md`.

- **Hard, White as Snow and Greenyard load on a stock 2.0.206 install**
  (2026-11-20, T-865, SRC-747). The vacuum34 map pack's `.bzn` files embedded
  the maps' older internal names (`hard3.bzn`, `white.bzn`, `map1.bzn`), so a
  stock 2.0.206 engine resolved the terrain from files the pack does not ship
  and refused the map (`Map 'hard3.bzn' not found`). Only the `msn_filename`
  record and the 100-byte terrain base name change; every object byte stays.
  `tools/Fix-MapPackNames.py` checks or rewrites a pack (with a backup of the
  originals), `tools/Test-MapPackNames.ps1` and six unit checks cover the
  record parsing and idempotence, and `tools/Sync-LocalMaps.ps1` refuses to
  import a pack that still embeds another map's name. Verified on the genuine
  2.0.206.10 executable: each fixed map loads `<name>.TRN` and reaches the
  mission, while the pre-fix bytes still fail with the same error. The
  Workshop upload of item 3672472526 remains the owner's Steam action.

- **Mortar ladder and SRC-835's grouped fixes** (2026-11-20,
  T-953/T-954/T-955, SRC-834/SRC-835). The mortar's BZ1 range ladder is back:
  when a weapon in the `MORT` category or `mortar` class is selected, the local
  player's HUD gets two columns of green pips at 5-degree intervals from
  −30° to +30° around the world horizon. The engine projects them through
  the current view each frame, and the longer central pair marks level aim. The pips are generated STATIC
  controls (`vrv_mortar_ladder.cfg`) written into the profile's addon stream at
  first use, moved through the reviewed `Vrv185IFaceSetPosition` adapter and
  deactivated when the mortar is deselected or leaves world 0. The same
  grouped SRC-835 pass shortens the exhaust plumes, draws the cockpit reticle in
  the VRV third-person views, indexes a saved map and its assets on the spot,
  captures editor pictures with the interface hidden and maximum graphics,
  makes Blend Pressure 10x stronger, adds the Satellite entry to the command
  panel's slot 4 without hiding AutoDeploy, and turns new buildings and
  AutoDeploy toward the map centre facing the player.

- **Counter-Strike 1.6 hit-blood splatters (`BLOOD1..8`), team-colour blood,
  stacking switch, brightness control, and Bulletholes optimizations**
  (2026-11-19, T-946, SRC-827). `tools/New-DecalAtlas.py` now packs a 4 x 4
  (`1024 x 1024`) `BC3_UNORM` decal atlas (`mod/Data/vrv_decals.dds`) holding
  `SCORCH1..3`, `GARGSTOMP`, `BIGBLOOD1..2`, and `BLOOD1..8` (cells 6..13),
  with a pure-stdlib PNG/Lanczos-3 fallback when `numpy`/`Pillow` are absent.
  When a living mobile unit (`IsCraftButNotPerson` or `IsPerson`, excluding
  buildings) takes a weapon impact, `CombatVisualsHost::HitBlood` projects
  along the shot depth onto the terrain behind/under the victim and records a
  `kHIT_BLOOD_MARK` decal via `Marks::PushBlood`. Page 10 (`Ctrl+. >
  Bulletholes`) and the shell options add `holes.bloodstack` (`Stack blood`,
  default Off for CS 1.6 coalescing, On to overlay), `holes.bloodteam` (`Team
  blood`, colorizing blood by the victim's team RGB), and `holes.bloodbright`
  (`Blood bright %`, `10..200%`, default `100%`). `CombatVisuals::Marks`
  replaces `std::set<int> attached_` and `std::map<DensityKey, int> density_`
  with O(1) swap-remove `std::vector<int>` and `std::unordered_map`, and
  `CombatVisualsHost::AtlasTexture` caches per-mission native texture handles
  to avoid four `VirtualQuery` syscalls and four texture table lookups every
  rendered frame.

- **Turret Defend post placement on compact maps and inside crater rims, plus
  Scion scout autonomous attack and service-pod healing** (2026-11-19,
  T-947/T-948/T-949, SRC-828/SRC-829/SRC-830). On maps where the enemy base is
  only ~320 m away or the friendly base sits inside a steep crater,
  `UnitDefense::PlaceBaseTurret` and `UpdateTurret` previously required 400 m
  of enemy-base clearance and rejected every outer ring (`70..250 m`) across
  crater walls, printing `DEFEND: NO REACHABLE BASE POST FOUND; EXISTING
  ORDERS KEPT.` Clearance now scales with actual enemy-base distance (`140..400
  m`), `baseSafeMode` relaxes when bases are close, and a second pass searches
  inner rings down to 55 m. For mobile defenders (`fvscout_vsr`),
  `BuildView` excludes distant soft units and enemies on the enemy base's half
  of the map from `baseFoes`, `UnitGotoIsJobs` keeps `JOB_DEFEND` alive when
  the engine clips a `CMD_GO` destination along the ray toward `U.post` or
  `U.target`, `HoldDefendDistance` no longer freezes a craft when its target is
  out of range under an enemy gun tower, and `STATE_PATROL` engages nearby
  enemy fighters within self-defense range (`150 m`). `RepairSpot` and
  `UpdateRepair` now route hurt/low-ammo craft around the Recycler's collision
  footprint via a 1-waypoint local flank (`CraftGround`) to reach service pods
  and release Scion craft from a pod-less repair state once passive ammo
  regeneration lifts ammo above `kLOW_AMMO_RATIO`. `DefenseTests.cpp` adds
  regression checks for all three cases (1446 checks).

- **A network game no longer decides from one peer's player or object scan**
  (2026-11-18, T-945, SRC-826). The owner asked for the MPI mission code to be
  as free of desyncs as it can be. Five decisions still answered differently
  on each machine: the pocket charges' Q spent every peer's craft (the pod
  transport is not synchronized yet, so a network game now keeps that state
  local and writes no world state); the scrap bonus named its taker from
  `GetPlayerHandle()`; an MDM bomb's `isAi` came from the local player's team
  and distance and the bomb list also took prediction-world additions; the
  fighter slots in `UnitOrders::Execute` and the float sums in
  `HealAll::FightAround` followed `GetAllGameObjectHandles` order, which is
  per peer; and `CpuTactics`' scan and Secure Pools' coincident places had
  non-total tie-breaks (index order, `return false` on a tie) over an
  unstable sort. The taker now comes from the engine's named craft or the
  nearest human craft by shared sequence, `MdmDetonator::PlayerLaunched`
  reads synchronized craft state and `Add`/`Remove` stay in world 0, and
  every scan that feeds a decision is sorted by `(h & 0xfffff)` then the raw
  handle. Four `PreSnipe` overrides never ran (their `char*` did not match
  the engine's `const char*`); they now match and write only under
  `curWorld == 0`, as does `StratCTF::PreGetIn`. No save field and no random
  draw was added. `tools/tests/MdmDetonatorTests.cpp` and
  `ScrapAbsorbTests.cpp` pin the new rules under both scan orders;
  `Test-MpiRules.ps1` holds the static invariants; the full suite passes.

- **A mortar bike parked by the computer plan acts instead of standing**
  (2026-11-18, T-943, SRC-824). The owner watched a Scion Mortar Bike stand
  idle in a fight. The 2.0.185 log showed an `ivmbike_vsr` held on command 28
  (`CMD_LOOK_AT`) at an object 386 m off, under fire at 113 m, with no hits
  and no aims. The engine plan's look-at never moves the craft and never
  completes, and `IsIdle()` is false under any command, so `AiDispatch`'s
  role-`None` react path skipped the bike and `CpuTactics::FreeUnit` refused
  it as busy: no layer owned it, and its short native `MortarBikeAttack` had
  nobody to shoot. `AiDispatch::Unstick` now times a standing look-at as a
  stalled fight and never sends it on the slope detour: after 15 s it takes
  any hostile within 200 m (the call `ReactIdle` uses, seen or not), and a
  look whose object is gone is let go after 8 s (`Look at: ... let go`,
  first 96). `CpuTactics` treats `CMD_LOOK_AT` as free, so raids, patrols and
  ambushes can claim the bike. `tools/tests/ApcPatrolTests.cpp` pins the
  timing, the unseen enemy, the dead look and the slope case (835 checks);
  `tools/tests/TacticsTests.cpp` pins the free-unit rule and a raid that
  starts with a looker in the pool.

- **A new-user test no longer rebuilds the whole package for changed
  first-start defaults** (2026-11-18, T-942, SRC-823). After an import of the
  active profile's settings, `Test-DefaultsPackaged.ps1` reported exit 3 and
  `vrv_latest_new_user.bat` ran `Build-Latest.ps1`: art generators, the DLL
  check, a 512 MB staging copy and a 250 MB ZIP, minutes on every launch until
  a build completed. The full build is not what a test needs. The new
  `tools/Sync-NewUserDefaults.ps1` copies only the `mod\Data\vrv_defaults*`
  files over the mirrored installed item (hash compared, stale packaged
  defaults removed, links refused), so the reusable `VRVNewUser` profile is
  still seeded from the imported settings. The upload folder, its ZIP, the
  publisher handoff and the manifests stay untouched; the launcher says so and
  `vrv_latest_new_user.bat build` forces the full package build that an upload
  needs. The same script removes a `dist\staging\Publisher-*` folder an
  interrupted build left behind (the 18.11 attempt left 512 MB) while the
  release lock is free, and leaves it alone during a running build.
  `Test-NewUserLauncher.ps1` now checks the copy, stale-file removal, the
  unlisted file, the staging cleanup and the busy lock (103 checks).

- **A Hard computer attacks in two prongs, keeps its trap and pushes its
  turrets out** (2026-11-18, T-941, SRC-822). The owner watched an enemy
  computer ring its base with turrets and not push. Hard now thinks twice as
  often (6 s), starts at 75 s, raids 2-5 craft every 60 s (three raids, a
  fourth while ahead), and splits a raid of three or more into two prongs on
  opposite flanks; both prongs are the same raid and strike the same target. While
  ahead it starts its next raid before the usual rotation, its ambush waits
  130 m off the way in and springs at 240 m so a column is caught, and its
  constructor takes forward points at 45 % and 65 % of the way to the enemy,
  plus a flank 260 m off the line, inserted after the pool nearest home.
  Operations hold up to 70 % of the craft, but patrols leave the ambush its
  two craft once the ambush is due, so a Hard team runs a raid, a patrol and
  a trap together instead of filling the share with raids.
  `UnitDefense::PlaceBaseTurret` counted only fully covered gun lanes for its
  depth; with a line of towers but no filled lane, every turret stayed at the
  perimeter. Standing guns (up to five) now count as ground held, so each
  new station may stand further out, and the computer's Defend depth is
  40/70/90 % (was 40/60/75). `tools/tests/TacticsTests.cpp` pins the two-prong
  raid, the 70 % share and the trap room; `DefenseTests.cpp` pins the
  gun-line expansion. Also fixed `Test-WorkshopOutputs.ps1`, whose
  `[CmdletBinding()]` param default read an empty `$PSScriptRoot` under
  Windows PowerShell 5.1, and its junction cleanup, which throws
  `NullReferenceException` there.

- **An empty pocket shows one cooldown, the scrap one** (2026-11-18, T-935,
  SRC-816). With both service charges spent the owner still saw two rings side
  by side: the pocket's first disc carried the 30 s use cooldown (T-931) right
  next to the scrap indicator's own 60 s ring. `vrv::pocket::RingDisc` now
  returns `NextDisc(Charges)`, so an empty pocket names no disc at all (0) and
  `UnitOrders::PocketHud` lights no pocket arcs; the scrap ring is the single
  counter until a pod refills a charge, when the ring returns to the disc the
  next use spends. This supersedes T-931's first-disc ring. The generated HUD
  geometry is unchanged. `tools/tests/PocketServiceTests.cpp` pins
  `RingDisc(0) == 0`; `TargetHudTests.cpp` still checks the shared ring,
  shard and word places.

- **A Q absorb needs a loose scrap within 15 m** (2026-11-18, T-933, SRC-814).
  The owner's rule: the ground-scrap absorb is eating a scrap that lies on the
  ground, so the craft must be close to one — 15 m — or Q does nothing at all.
  `vrv::scrap::kABSORB_RANGE` holds the range; `vrv::scrap::NearestLoose`
  (`ScrapRestoreHost.h`) now offers the nearest live `CLASS_ID_SCRAP` /
  `CLASS_SCRAP` within it and removes nothing, and `ConsumeLoose` takes only
  the piece that was found. `UnitOrders::PocketServicePods` looks for the
  piece before `vrv::scrap::Take`, so a craft with nothing in reach gets no
  bonus and spends no cooldown, a refused take eats nothing, and the absorb
  logs "absorbs the scrap N". This supersedes SRC-805's "the bonus works with
  no piece near": at range the bonus heals, out of range it does not. The
  fixture `tools/tests/ScrapAbsorbTests.cpp` covers the nearest piece in
  reach, consumption, 15.1 m refused, 14.9 m accepted, no loose scrap, the
  presentation world and out-of-world handles (13 checks); ScrapRestoreTests
  pins the range at 15 m (55 checks).

- **The pocket cooldown has a ring in every moment, and the scrap timer keeps
  no digits** (2026-11-18, T-931, SRC-812/813). The owner spent both pocket
  charges and saw no cooldown anywhere: `vrv::pocket::NextDisc(0)` returned 0,
  so `UnitOrders::PocketHud` had no disc on which to draw the 30 s use
  cooldown, and the earlier numeric SCRAP countdown was not what he wanted —
  "визуально там не должно быть цифр". `vrv::pocket::RingDisc` keeps the ring
  on the disc the next use spends while a charge is carried, and with the
  pocket empty on the first disc a picked-up pod refills, so the wait after the
  last charge stays visible; the hit block shows there too. The scrap word is
  plain `SCRAP` again (no `UseVar`, no `IFace_SetString`, no `m_ScrapTimer`),
  the word and the shard/indicator stay up for the whole blocked time, and
  `vrv::scrap::RingArcs` fed by `BlockLeft` is the only timer on screen.
  `tools/tests/PocketServiceTests.cpp` covers `RingDisc` (62 checks) and
  `TargetHudTests.cpp` checks the pocket HUD follows no variable; the scrap
  ring and `BlockLeft` checks stay at 54.

- **The scrap indicator counts down the 15 s hit block** (2026-11-18, T-926,
  SRC-807). After an attack the ground-scrap bonus is blocked for 15 s, but
  `UnitOrders::PocketHud` drew the scrap ring only from the 60 s bonus
  cooldown and hid the whole indicator while a hit blocked it, so the owner saw
  no cooldown at all. `vrv::scrap::RingArcs` mirrors `vrv::pocket::RingArcs`:
  the 60 s cooldown or the 15 s hit block, whichever lasts longer, each against
  its own length, so the hit lights the scrap ring arc by arc. The indicator
  now stays up during the block while the craft has something missing
  (`vrv::scrap::HitBlocked` + `MissingOf`), grey until the block ends.
  `tools/tests/ScrapRestoreTests.cpp` covers the hit arcs, the cooldown arcs
  and the longer-timer rule (47 checks).

- **A Q absorb consumes the loose scrap it spends** (2026-11-18, T-927,
  SRC-808). The owner asked that the ground-scrap bonus take the scrap piece
  instead of leaving it lying there. `vrv::scrap::AbsorbNearest`
  (`ScrapRestoreHost.h`) finds the nearest live `CLASS_ID_SCRAP` / `CLASS_SCRAP`
  object to the player's craft through `GetAllGameObjectHandles`, removes it
  with `RemoveObject` (the call `AiDispatch::RemoveLooseScrap` already uses),
  and returns its handle for the log. (T-933, SRC-814 later made the piece
  mandatory and limited it to 15 m; the SRC-805 rule that the bonus works with
  no piece near is superseded.) The Q absorb in `UnitOrders::PocketServicePods`
  calls it after `vrv::scrap::Take` succeeds and logs "absorbs the scrap N".
  `tools/Test-ScrapAbsorb.ps1` compiles a new fixture,
  `tools/tests/ScrapAbsorbTests.cpp`, against the production header with a
  small object table: nearest-first removal, a second absorb, no loose scrap,
  the presentation world and out-of-world handles.

- **One picked-up service pod stocks one pocket charge** (2026-11-18, T-928,
  SRC-809). The owner drove over an ordinary Service pod and saw no refill at
  all. The pocket heard about a pod only from the native post-pickup hook
  (`EngineApi.cpp` `PickupEvent`, beside the powerup's virtual pickup call);
  that hook runs after the engine has applied the pickup, when the pod handle
  may already be out of the world, so `ServiceRefresh::ServicePod` rejected it
  and the handler returned before even logging. The engine's own
  `PrePickupPowerup` callback (subscribed by `DllBase` since the 1.3 SDK) runs
  before the craft takes the pod, with the pod alive, so `Strategy02` and
  `instantMission` now override it: `vrv::servicefx::PrePickedUp` checks the
  class there, stocks one charge (`vrv::pocket::StockOne`, replacing
  `StockAll`: one pod, one charge, capped at two), and logs
  "Pocket service: craft ..., charges N of 2" for the owner's next log. The
  green-blue refresh is now queued and built on the next `Execute`
  (`vrv::servicefx::Flush`) instead of inside the engine's collision test.
  `tools/tests/PocketServiceTests.cpp` checks one-pod-one-charge and the cap.

- **One pod owes one refresh, not one per engine callback** (2026-11-18,
  T-936, SRC-817). The owner's craft stood on a Service pod with both pocket
  charges already carried; VRV.log filled with 25 000 repeats of the same
  "Pocket service: craft ..." line while the pod stayed under the craft. The
  engine calls `PrePickupPowerup` every frame the craft overlaps a pod the
  callback keeps allowing (a full pocket never takes it, so the pod never
  leaves), and the handler re-credited the pair every call: another log line
  and another queued `vrv_service_refresh` each frame. `PrePickedUp` now
  keeps a credit table (`vrv::servicefx::Credited`) of (craft, pod) pairs and
  returns before the stock, log and queue on every repeat; the pair is
  credited once, the wash is built once on the next `Execute`, and the log
  states the pickup once. `tools/Test-ServiceRefresh.ps1` compiles
  `tools/tests/ServiceRefreshTests.cpp` against the production header with
  stubbed engine headers: a first callback stocks, logs and queues once; a
  thousand repeats do nothing; another craft or another pod gets its own
  credit; world 1 credits nothing; the flush emits one wash per credit.

- **AutoBuild no longer stops while a producer or constructor page is visible**
  (2026-11-18, T-929, SRC-810). The owner reported that AutoBuild, with both
  producers set and Immediate on, stopped making units. Automatic production
  paused on `CommandPanelOpen()`, which counts `IFace_IsVisible("|CommandPanel")`
  as well as the native command menu mode; a producer's or constructor's page
  stays visible with mode zero (the game's own note in `SatelliteRtsHost.cpp`),
  so selecting a constructor and leaving its page up silenced `AutoBuildStep`,
  `AutoBuildDone`, `AutoPods` and `AutoPodDone` for as long as the page stayed
  up. The owner's 0.4.3 log shows a constructor page (`Panel ivcons_vsr:1: ...`)
  right after the last full-scrap line, then no automatic production at all
  while Heal All kept running. `vrv::satrts::CommandMenuComposing()` returns the
  native menu mode alone, and the four steps now use it through
  `ProductionMenuWait`, which still waits up to 15 s for a menu the player is
  composing and then runs anyway, so a stuck menu cannot leave the recycler
  idle for the rest of the game. `tools/tests/AutomationTests.cpp` covers the
  hold and the 15 s resume.

- **The scrap bonus shares the right charge disc** (2026-11-18, T-925, SRC-806).
  The owner asked for no third circle: `GaugeHud.h` no longer makes `ScrapBack`,
  the green shard now stands in the right-hand charge disc (free whenever the
  bonus can show, since it needs both charges spent), the same disc carries the
  bonus's twelve-arc ring, and the word SCRAP is centred under the two discs
  with clamps to the box and the hull bar. `UnitOrders::PocketHud` no longer
  toggles `ScrapBack`; `tools/tests/TargetHudTests.cpp` checks both HUD
  layouts for the shard and ring place and the centred word.

- **The pocket HUD shows one cooldown ring, and the scrap block sits below the
  two discs** (2026-11-18, T-920/T-921/T-922/T-923). The owner's shot showed
  a ring outside both charge discs, a service pod that returned only one of the
  two charges, and the word SCRAP drawn over the main gauge. A use spends the
  highest carried charge, so `vrv::pocket::NextDisc` names that disc and
  `UnitOrders::PocketHud` activates the ring only there; both discs still go
  grey while the 30 s use cooldown or the 15 s after a hit blocks them.
  The bay refill is unchanged.
  `GaugeHud.h` places the scrap bonus's ring, shard and the word SCRAP below
  the two discs instead of above them, where the word crossed the gauge; the
  ring's twelve arcs and the shard/word states are unchanged. With the pocket
  empty and the SCRAP indicator up, Q now absorbs the ground scrap bonus on
  the spot through `vrv::scrap::Take` (same tenth of the missing hull and
  ammo, same 60 s cooldown and 15 s hit block) instead of doing nothing.
  `tools/tests/PocketServiceTests.cpp` checks the next-disc rule and the whole
  restock; `tools/tests/TargetHudTests.cpp` checks the scrap block below the
  discs by both HUD layouts.

- **Killfeed rows end at their text, not in dead black** (2026-11-18, T-919).
  The owner's screenshot again showed empty black blocks: auto-fit rounded the
  killer and victim character counts up to four-character buckets and reserved
  the SMALL face's 16 px per character, while the proportional bgmm_16 face
  draws PILOT 71 px and MISSILE SCOUT 193 px. Rows for 5/6 and 6/13
  characters therefore took 400 and 528 px with 89 and 95 px of dead black
  past the text. `Layout::Place` in `Killfeed.h` now uses the exact name
  lengths and rounds each fitted width up to `FitWidthStep` — two glyphs,
  widened only so one native configuration still carries at most 32 widths —
  so the same rows take 320 and 448 px; `FitWidths` in `KillfeedUi.h`
  enumerates every exact name pair. `docs/KILLFEED.md` describes the fitted
  width, and `tools/tests/KillfeedTests.cpp` checks the reported rows and the
  grid contract.

- **The pocket charge ring counts the hit block, and the discs stay off menus**
  (2026-11-17, T-918). The ring outside each charge disc now measures whichever
  timer blocks a use — the 30 s use cooldown or the 15 s after a hit — so a hit
  shows a visible countdown instead of only greying the disc. `vrv::pocket::
  RingArcs` in `PocketService.h` returns the lit arc count for the blocking
  timer; `UnitOrders::PocketHud` draws it and now leaves `|VrvPocketHud`
  deactivated while the game's options screen, the Esc pause menu or any VRV
  shell page (`VrvShellPlay`, the Orders/Heal/Screen/Jet/Keys pages and
  `VrvShellPrefs1..12`) is up, instead of drawing the two discs over the pause
  page. A local pause stops the simulation turn `PocketHud` runs on, so
  `UnitOrders::RefreshEscape` on the 30 ms UI timer also takes the discs down,
  beside the Jet, Shield and Target HUDs; the next simulation turn after
  unpause shows them again. Tested by the new `RingArcs` checks in
  `tools/tests/PocketServiceTests.cpp` (56 checks).

- **The pocket service charge's key is the player's own** (2026-11-17,
  T-917). Q stays the default, and Esc > Play > Hotkeys >> now carries a
  Pocket service charge row: **Bind** asks the mission DLL for the next key or
  mouse button (Esc keeps the old key), **Clear** makes it none, and the row
  shows the saved key's name. The key is the Personal `vrv.pocket.key`
  preference (a Windows key code, 0 none), saved with VRV's settings like the
  jet keys and never sent to other players. The main menu's Options page shows
  the name only, since no mission DLL runs there. `Test-EscapeMenu` checks the
  page, the DLL's command and the variables; `VrvPreferences.h` and
  `NativeOrderStream.h` carry the grown option table, `UnitOrders.cpp` the
  binder and the new `UnitOrders::PocketKey`.

- **Service pods keep the VRV pickup sound after a load** (2026-11-17,
  T-915). A save constructs its pods from the original ODF before the mission
  DLL's projections run, so a loaded pod fell back to the stock
  `pickup01.wav`. The startup scene-save overlay now carries the Service Pod
  definitions with the VRV recording (`vrv_servicepod_pickup.wav`);
  `ProjectServicePods` reports the original ODFs it changed and
  `ProjectSceneSaveAssets` keeps exactly those, leaving every other
  original-name ODF out of the overlay. `tools/tests/RuntimeDataTests.cpp`.

- **Killfeed: a picture for a craft the pack does not name** (2026-11-17,
  T-578). The owner's screenshot showed `vacuum34_1 ? ? ?  Harvester`: both
  craft had no catalog icon and no readable mesh, so the native `?`
  placeholder was drawn. `Capture` now falls back to `craft.generic`, backed
  by a neutral 32x32 craft glyph generated at runtime (`CraftPicture`,
  `vrv_kf_craft.dds`), and `DrawKind` still replaces it with the kind's own
  mesh picture when one exists. The empty-slot placeholder is a dash, and no
  row control emits `?`. ODF text lookups are cached per exact
  odf/section/key/inheritance/base and buffer size, failed lookups included,
  so a warmed burst performs no inherited reads while live player names are
  still captured per kill. Host checks recreate the owner's row and prove the
  generic DDS is shown in both craft slots and no `?` control is emitted;
  `tools/tests/KillfeedHostTests.cpp` and `tools/tests/KillfeedTests.cpp`.

- **Weapon modifications survive AutoBuild, cheaper bullet holes, a service
  pod's refresh** (2026-11-16, T-912). AutoBuild queues the configured ODF name
  itself — a variant is never normalized or replaced by its base — and the
  weapon slots of that name's `_config.odf` are applied when the craft joins
  the world, so a built unit keeps its weapons (`tools/tests/AutomationTests.cpp`
  checks the exact name reaches `Build`). `AiDispatch::RandomizeWeapons` now
  logs each modified unit's slots and mask in VRV.log, the owner's check that
  the configured weapons were applied. Bullet holes: the static geometry cache
  now covers every parent-less mark (flat decals, atlas, plain and metal holes,
  not just terrain grids), and the per-frame parent pose/bounds/bones cache is
  a reused table instead of a `std::map` allocation for every visible hull; the
  drawn vertices stay byte-identical to the pre-optimization oracle in
  `tools/tests/CombatDrawTests.cpp`. Service pods: picking one up, or spending
  a pocket service charge, plays `Data/Effects/vrv_service_refresh.odf` on the
  craft — a mint-green wash that cools to blue, a glow and rising motes, no
  damage and no sound (`ServiceRefresh.h`, `Strategy02`/`instantMission`
  `PostPickupPowerup`, `UnitOrders::PocketServicePods`); its preload carrier
  keeps a network game from late-loading it, and the package list ships it.

- **Capture format trade-offs measured** (2026-11-16, T-905). Capture keeps
  PNG BGRA8 for the displayed composite and RGBA32F ZIP16 EXR for ordered
  color/emission/transmission passes and depth. A scratch harness on the
  product WIC and EXR writers measured 1920x1080 frames: PNG encodes in 75 ms
  at 2.09 MB, uncompressed TIFF in 11 ms at 7.92 MB, TIFF-LZW in 64 ms at
  5.43 MB, and EXR ZIP16 in 382 ms on busy pixels but 123 ms at 0.23 MB on a
  mask. The installed After Effects 2024 imports PNG, TIFF, OpenEXR and DPX;
  PIX24 is an engine-only container. TIFF's only win is uncompressed output at
  3.8x the bytes, and the ordered EXRs, not PNG, are the writer cost center.
  The matrix, method and decision are in `docs/CAPTURE-FORMATS.md`; no image
  path changed.

- **Pocket service charges** (2026-11-16). Each craft carries two charges. **Q**
  spends one to set its hull and ammo to full at once, with a 30 s cooldown and
  a 15 s block after the craft was last hit; the player's stock refills only at
  a friendly service pod within 150 m while hull and ammo are already full.
  `PocketService.h` holds the rules (2 charges, 30 s, 15 s, 150 m bay range);
  `UnitOrders::PocketServicePods` applies them to the player, `CpuTactics::
  AiPocketService` and `PocketStock` to AI craft. A dark ring and a lit disc by
  the hull gauge (`vrv_pocket_hud.cfg`, `GaugeHud.h`) show each charge spent or
  carried. Tested by `tools/tests/PocketServiceTests.cpp` (37 checks) and the
  HUD geometry checks in `tools/tests/TargetHudTests.cpp`.

- **An Armory's empty scout leaves from its front bay** (2026-11-16, T-910).
  The free empty scout an Armory supplies every five minutes is set down at the
  building's front bay, 16 m ahead of its facing axis, the way its crates leave
  the building, instead of appearing in the open 25–50 m beside it. The engine
  has no Armory production path: it silently drops `Build()` orders on an
  Armory even for the Armory's own stock items (a deployed recycler building in
  the same probe does start production from the same order), so the craft is
  created empty at the bay and repositioned there. A crowded bay whose 14–18 m
  spawn fails still falls back to the nearby 25–50 m spawn, so the five-minute
  bonus is never swallowed. `UnitOrders::FreeArmoryScouts` in `UnitOrders.cpp`,
  alias in `RuntimeFx.h`; tested by the bay checks in
  `tools/tests/ArmoryScoutsTests.cpp`, the alias checks in
  `tools/tests/RuntimeDataTests.cpp`, and the in-game front-of-building oracle
  in `ArmoryMineProbe.h`.

- **A HUD palette for each race** (2026-11-16). A new **Races** page of Ctrl+.
  (and of the main menu's Options copy) keeps a palette for ISDF, Scion, Hadean
  and Cerberi: the HUD page edits the picked race's palette while the page's
  switch is on, each race has its own On/Off, and a mission's HUD is made with
  the palette of the race the player played last (`race.last`, learned at each
  mission's start). Copying the player's own palette into a race starts it in
  one click. The same page colours the reticle per race (Colorize, hue /
  saturation / light), taken by the reticle sheets at the next game start.
  Stored in VRV-prefs.txt (`race.*`), so a palette survives missions, restarts
  and the profile. Editor: Ctrl+Z no longer stacks one native undo per editor
  visit (Bind adds handlers instead of replacing them), so it undoes one action
  per press; the editor's fill-the-map shortcut moved from Alt+F (the game's
  framerate toggle) to Ctrl+Alt+F.

- **Independent free camera controls** (2026-11-14). Shift+F12 always uses
  Free/Lens settings, including when entered from a Camera Pod. Stock save,
  quicksave and gameplay shortcuts, plus VRV editor/cheat shortcuts, no longer
  fire during free-camera input. Menus, chat, console, view switches and the
  explicit Video/HUD settings entrances retain their keyboard ownership.
  Video settings add eight signed absolute increments for the selected row;
  the existing row controls retain fine fractional adjustment.
  Solo time controls now keep the native frame duration and inverse duration
  consistent with scaled simulation time; normal speed clears the director's
  pending clock correction without catching the world up to wall time.

- **Filming controls and scene reload** (2026-11-14). Ctrl+/ opens Video
  settings with solo cheats enabled; Enter Camera Pod boards a newly placed
  empty pod. Ctrl+F6 toggles VRV AI script decisions separately from world
  freeze. Z/X/C select three configurable normal camera speeds. Physics and
  Forces edit the existing Pod's native movement parameters and its gravity;
  defaults preserve native values and Reset restores owned fields. Freeview
  can automatically hide gameplay HUD, including Killfeed. Video buttons now
  share geometry with pointer routing, and navigation cancels shortcut capture.
  Persistent Camera Pod aliases are packaged before mission initialization;
  their absence previously caused the native save loader to reject scenes
  containing editor pods. Original save files are preserved.

- **Camera Pods can use Jet** (2026-11-14). Both native Camera Pod classes,
  including the editor's ISDF, Scion and Hadean variants, now use the existing
  Jet keys, settings and cooldown. Thrust follows the pod's own up direction;
  deployment blocks it and Blink/Special keeps its own input and weapon slot.
  Multiplayer uses the existing synchronized native Jet physics and clocks.

- **Bounded battle scars and faster impact surfaces** (2026-11-14). Battle
  captures identified repeated full skin builds during hits and Killfeed ODF
  reads during shots. Exact-pose surface reuse, shared vertices and cached ODF
  fields remove repeated work. Dense hits retain stable scars, capture bursts
  are sampled before tracing, and tiny/distant details fade smoothly. See
  `docs/BULLETHOLES_DEEP_PROFILE.md`; fixture timings are not live FPS claims.

- **Only trigger-operated mines live ten minutes** (2026-11-14). Shooting
  weapon mines and continuous flares keep their source lifetimes. This restores
  Solar Flare's 10 seconds, Arc Mine's 30 seconds and Hadean Flame Mine's
  180 seconds where those original definitions apply.

- **Visible empty Camera Pods in the editor** (2026-11-14). Vehicle lists add
  ISDF, Scion and Hadean variants inheriting VSR's SITE Camera and Blink. Own
  editor aliases are visible, interactive and initially undeployed. Newly
  placed local editor pods lose their native AI after construction so they can
  be boarded; an already boarded human is protected. Original spectator pods
  retain their existing behavior.

- **Stationed turrets repair and return** (2026-11-14). Defense repair used
  to cover transit only, leaving a deployed turret at 14% hull on its post
  despite a 25% repair threshold. All turret defense modes now seek repair
  after stationing too, retain their reserved post and return after recovery.
  Incoming fire during repair does not replace that post with a dig-in point.
  New player orders and repair Off still win. Destination searches reuse the
  staggered validation cadence. See `docs/TURRET_DEFEND_REPAIR.md`.

- **Killfeed auto-fit backgrounds follow each entry** (2026-11-14). Mirrored
  long/short killer and victim names were combined into a width no individual
  entry needed. Each row now fits its own content and retains the chosen screen
  anchor, using existing controls. No per-kill configuration rebuilds. Host
  regressions cover both anchors, HUD scales and reduced motion; the old host
  fails the same check. See `docs/KILLFEED_ROW_FIT.md`.

- **Cache static terrain decal grids** (2026-11-14). Warm terrain grids reuse
  their exact XYZ/UV while keeping live fade colours and materials. The cache
  holds at most 4096 entries, about 6 MiB, and is released at mission end.
  A 1024-grid CPU fixture measured 0.771 -> 0.568 ms, with no further grid
  builds after warming and byte-identical native triangle payloads. This is
  a fixture measurement; live game FPS remains to be checked after restart.

- **Scouts retain a direct Attack on gun towers** (2026-11-13). The legacy
  Hunt helper was replacing manual Attack with repeated two-second Go To
  flanks. Passive reads of the owner's Scout/Gun Spire confirmed that loop.
  Flanking now requires an owned Hunt target; new explicit Attack/Hold orders
  cancel a pending flank. Production regression tests pass at 10/20/30/60 TPS;
  new-DLL gameplay awaits restart. See `docs/SCOUT_ATTACK_PRIORITY.md`.

- **Cheaper bullethole rendering** (2026-11-13). Empty/disabled visuals skip
  native setup. Hull marks keep their captured handles, removing the per-frame
  world-object scan; hidden/dead holders are checked once, and inactive or
  expired profiles skip bone work. Bone snapshots reuse readable regions
  within that snapshot: 50 bones measured 103 -> 2 OS queries and 49.3 -> 4.6 us
  in a release microbenchmark. Mixed-pass native geometry remains byte-identical
  in Debug/Release. This is not a live-game FPS measurement. Details and checks:
  `docs/BULLETHOLES_PERFORMANCE.md`.

- **AI leaders keep their labels through a morph** (T-866). The engine's
  MorphTank (image+0x1664ec morph, +0x16614c unmorph) copies the class
  unitName (class+0x45d0 / +0x1c8c) over GameObject+4, the same field
  `SetObjectiveName` writes, so a Scion AI commander read `Commander` (the
  `fvcmdr` unitName) instead of `Cmd. <Team>`. `AiDispatch::LeaderLabel`
  builds the label once; `KeepLeaderLabels` runs in `Execute` on every world
  (a morph happens on the same turn everywhere), skips a captured leader
  (team changed) and logs the first 8 restores (`lost its name ... put
  back`). `tools/Test-Defense.ps1` slices both into `DefenseTests.cpp`
  (`VRV_LEADER_LABELS`): label text, no rewrite when unchanged, commander and
  lieutenant restored, non-leader untouched, captured leader untouched. The
  restore cases fail with an empty `KeepLeaderLabels`.
- **Empty command panel diagnostics** (T-866). The owner's game opened an
  empty command panel for every group key for minutes (VRV.log lines between
  two `did not start the pod (command 0)` Auto pod failures and the next good
  pod build). Cause UNVERIFIED. `UpdateCommandPanel` now logs, when the panel
  is visible with nothing selected and the panel signature changes, `Panel
  empty:` with `satrts::DescribeNativeSelection` (native menu mode, selected
  count, selected-group mask image+0x4a59f8, production keeper, local team's
  group sizes image+0x4a9b20), the `control.group.select1..10` vars and the
  Auto pod state. Read only; no behavior change.
- **New-user test profile follows imported defaults** (T-862). Imported
  bullethole settings never reached VRVNewUser: the package had not been
  rebuilt after `vrv_import_current_as_defaults.bat`, and the launcher seeded
  only a fresh profile. `vrv_latest_new_user.bat` now runs
  `tools/Test-DefaultsPackaged.ps1` (exit 3 when `mod/Data/vrv_defaults*`
  differ from the upload folder) and builds the package first.
  `Start-VrvNewUser.ps1` writes `vrv-newuser-seed.txt` (hash of the package
  list and files) and seeds every listed file again when it changes;
  `keep` / `-KeepSettings` keeps the profile's own settings. Fixture
  `tools/Test-NewUserLauncher.ps1` (92 checks: fresh, unchanged, changed,
  kept, no record, stale and leftover package defaults).
- **AI Jet clear-shot hops stop looping** (T-863). `aijet::Obstacle` gains
  `screen`; `FireClear` checks only screening objects, and the host sets it
  from `IsBuilding`: another craft is still a flight-collision hull but never
  a reason to hop, since the native attack run returns a craft to its firing
  spot (owner log: two scouts 2-4 m apart relaunched tactic 4 from one spot).
  `Choose` also requires the line from the predicted landing to be clear (the
  side hop lands ~30 m off the line; pre-fix it launched with a structure
  still screening the landing). Fixture `tools/Test-AiJet.ps1` 67 checks; the
  landing case fails against the pre-fix code.
- **Tactical Avionics M1, experimental, off by default** (T-812/T-860).
  `Avionics.h` is a pure core: the APD status row (TVL, IFF, TAD, RWR, CMS)
  with a reason for every state (TAD and CMS stay UNAVAILABLE: no designation
  yet and no proven missile interaction), a track table with hold, expiry and
  a priority order, the clock bearing from the camera basis, the warning text
  (`TRACKING HOSTILE 3 O'CLOCK 350 M`, then `THREAT CLEARED`), a tone gate
  and the generated IFace files (two windows, INERT, owned prefixes
  `VrvAvionicsApd`/`VrvAvionicsWarn` for `Vrv185IFaceSetPosition`).
  `AvionicsHost.cpp` samples twice a second: an enemy craft counts as a track
  only when its engine target is the player and the player's team sees it
  (`IsVisibleTo`); no position of an unseen enemy and no lock made up from
  distance. Each window shows only the cells it needs (activating the root
  activates all children, so the host deactivates them and keeps a cell
  cache). The APD sits right-aligned 168 units up, above the target panel.
  The track tone switches to the avionics file stream before it opens the
  WAV, as the killfeed does for its layout. `avionics.banner` is a choice
  (T-864): Off, Clock (the bearing as `3 O'CLOCK` in the text) or Arrow
  (default): a 16-unit box left of the centred text box shows one of twelve
  arrow textures (`ArrowPixels`: original head-and-shaft shape, amber with a
  dark rim, rasterized per HUD scale with `hitmarker::Dds`, controls
  `A1..A12` and `ABg` under the banner root). Old profiles' `1` stays Clock.
  Local presentation only: nothing is written to the world, so
  lockstep games are not affected. Settings: Combat HUD page rows 8-12
  (`avionics.*`, live through `LiveValue`). Fixture `tools/Test-Avionics.ps1`
  (558 checks per build type), probe scenario `VRV_SCENARIO=avionics`.
- **Tactical Avionics M3-M5: missile warning, CMS, local failure test**
  (T-834). `Avionics.h` adds the missile table: only a hostile guided
  projectile whose own engine target is the player is a targeter; "closing"
  is the line-of-sight range rate and the code says so instead of predicting
  an intercept. The warning banner (`MISSILE INBOUND` / `TARGETED`, cleared
  after 1.5 s) and the 1180 Hz missile tone follow that table; the range line
  falls as the missile closes. `TryCountermeasure` is the pure policy: refused
  in a network game, 3 charges, 8 s cooldown. The host clears the engine
  target with `SetTarget(..., 0)` and re-reads `GetTarget` instead of assuming
  success, logging `CMS_EFFECT_CONFIRMED` or `CMS_EFFECT_FAILED`. The local
  failure test (`avionics.testfail`) shows one subsystem FAILED for 6 s and
  makes one bounded restart (`SUBSYSTEM_FAILED`, `SUBSYSTEM_RESTARTED`);
  presentation diagnostics only, no world mutation. Settings: Combat HUD page
  rows 13-14 (`avionics.mws`, `avionics.cms`, `avionics.cmscharges`,
  `avionics.testfail`); the page's editor buttons move to y 280 and its notes
  and footer shift down like the Damage page's. Fixture
  `tools/Test-Avionics.ps1` (799 checks per build type); probe scenario
  `VRV_SCENARIO=avionicsmws`.

- **Bullet holes on animated skins: Scion craft and the ISDF Constructor**
  (T-852, T-851). A model with bones (`*_skel`) had no still surface, so
  every hit on it was refused. `MeshSkin.h` reads the skin weights from the
  `.msh` and binds each drawn triangle to its vertices; `EngineMeshPose.h`
  reads the object's live bone matrices from 2.0.185 (`MeshEnt+0x260/+0x268`,
  instance world `+0x90`, checked against three code signatures, else skins
  keep the old refusal). The hit is cast against the posed surface, brought
  into model space through bone 0 so the drawn and simulated bodies do not
  disagree; the mark keeps the triangle and barycentric coordinates and is
  drawn on the live bones, so it stays put through walking, morphing and
  deploying. Visual only: nothing is written to the world. Fixture
  `tools/Test-MeshSkin.ps1` (41 checks, every installed skinned mesh).
- **World sounds silent: the 3D mixer's gain** (T-854). The 3D mixer reads
  its own byte of the options record (`options+0x8c9`), not the
  `options.audio.mix3d` variable. After a pilot reload the byte was 0 while
  the variable read 100, so the old check, which read only the variable,
  saw nothing to repair: every world sound was silent and only 2D sounds
  played (engine, own shots, radio). `ClassicAudio.h MixerGain` finds the
  byte through the reviewed mixer and notification code. `RepairMixer` sets
  it back to 100 through the engine's own notification at mission start and
  once a second in play (`EnsureWorkshopRuntimeUi`), but only with VRV's 3D
  sound on and voices allocated, and leaves a player's own positive gain
  alone.
- **Instant Action remembers the map, difficulty and forces** (T-857). By the
  time the launched mission starts, the screen's own variables read "" and
  0, so T-836's memory saved every game as Easy, Small, Small, without a
  map. The engine keeps the launch: `InstantLaunch.h` reads the name that
  `shell.instant.launch` copied (2.0.185, buffer `image+0xa8b0d98`, used
  only when both reviewed routines name it). The difficulty and forces come
  from `GetInstantDifficulty`, `GetInstantCompForce` and
  `GetInstantMyForce`. The log line names what was remembered.
- **Radar page: texture preview beside the Map stick slider** (T-857). The
  preview covered the Map stick's slider. It now sits right of the slider,
  and the settings-page layout test counts sliders as controls.
- **Per-weapon decal profiles** (T-842). `DecalProfiles.h` defines 9 weapon
  categories by 5 decal kinds (hole, metal, scorch, crack, blood). Each
  profile has on, size, alpha, life, fade, range, tint and blend, stored as
  `decal.<cat>.<kind>.<field>` in VRV-prefs.txt. Unset values follow the
  shared `holes.*` lines within those lines' ranges. Gun scorch and crack
  are off by default. Blood has one profile, kept under Other. A mark stores
  its profile index, so edits reach existing marks. Hole size applies at
  draw, decal size at creation, and expiry and the draw walk use the largest
  life and range. A metal mark drawn plain uses its category's plain
  profile, and blend -1 follows `holes.metalblend`. The engine reports only
  the explosion class, and 23 of 174 installed explosions serve several
  categories (`xbulgnd`: guns, hand guns, rockets).
  `weaponfx::ProjectDecalSources` keeps such an explosion for the category
  with the most ordnance and projects `vrvd_<cat>_<name>.odf` copies for the
  others. It renames those categories' ordnance `xpl*` keys and registers
  the copies as impacts. Only installed ODFs decide, so lockstep peers
  project the same files. Ordnance fired by several categories goes to the
  first non-Other one; ordnance with no weapon is Other; a taken name is
  skipped. The GamePrefs page-10 editor works through two pickers
  (`SET_DECAL_STEP` `<`/`>` with wrap) and eight field lines
  (`decal.edit.*`). Those lines are live-only and excluded from the shell
  Prefs menu, because reading an IFace var that does not exist crashes the
  game. The menu was regenerated.
  Tests: GamePrefs (editor table, Text/Parse, Edited/Reset), CombatVisuals
  (profile defaults, shared follow, own values, blend, life/range) and
  RuntimeData (attribution, inherited xpl keys, ties, taken names,
  determinism, layering on projected ordnance).
- **Scaled mortar-bike wrecks** (T-307). The model-presence guard required
  `ivmbik00_1.10.msh` or its source FBX, while the installed game supplies
  only `ivmbik00.msh`. Three VSR bike variants therefore received no wreck
  link, confirmed in an isolated final-package runtime projection. When a
  scaled cache/source is missing but a valid unscaled bake exists, reuse
  MeshLod's full-resolution reader/writer to make a private static hull at
  the requested scale. Preserve every triangle/material, give the hull a
  fire attachment, and feed it through the existing dark-wreck path. Keep
  the living craft's mesh and scale; the wreck's scale is one because its
  size is baked. Missing/bad meshes keep the normal death behavior. The
  installed inventory also identified Toon World's scaled `ivsmileplt`;
  walkers still use their death animation and explicit crash opt-outs stay.
- **Scion service stalls and log-audit follow-up** (T-846/T-849). CPU tactics
  select friendly, allied or neutral repair/ammo pods by capability, then
  issue Go To; without a suitable pod they return home. Craft needing service
  leave their operation even when already home. Operation release retains
  the half-hull repair threshold. A stationary targetless native service
  order away from the team's bay is released after eight seconds. Production
  fixtures cover actual destinations, ownership, unsuitable/missing pods and
  scan-order independence; restored defects fail the same oracles.
  Bootstrap preloads the laser through `vrv_aplmsl`, never its weapon or
  ordnance leaves, which the engine rejected as invalid object classes. It
  also preloads the generated free service pod after projection mounting.
  MotionTrace separately measures `free_pods` and `hunter_update`, previously
  uncovered paths within Orders. Archived logs show 80–212 ms mission spikes
  and a 62.2 ms combat-visual draw maximum; stable FPS remains unverified.
- **Rigid camera locked behind** (T-844). The rigid view took the native
  camera pose's level distance and height to the craft, but the native camera
  is not fixed: Shift+F2 (0x115f00..0x116228) adds its configured offset
  (image+0x6d8494/98/9c: right, up, front) in the aim basis, which carries the
  look pitch (camera rows x offset at 0x11603a), and Shift+F3
  (0x1126dd..0x112b80) orbits the aim position (image+0x476f10) at the zoom
  image+0xa86311c; both shorten it to the ground. So the rigid camera rose and
  fell with the look and swung with the orbit. `ThirdPersonCamera.h
  NativeOffset` now reads the native offset in the native frame (F2: the
  pose's rows; F3: height and distance behind), `RestOffset` keeps the full
  length once a frame proved the native value (else a shorter parallel offset
  fades in over 1.5 s), and the camera stands at that offset in the rigid
  basis. `Heading` keeps the compass heading through a near-vertical nose
  (the level line of the craft's front-up plane fades in within ~20 degrees):
  a one-degree wobble nose down swung the old heading by over 0.4 rad.
  Tests: `Test-ThirdPersonView.ps1` 7050 checks; the old hook fails 6.
- **Deactivate no longer aborts the game** (T-848). The Mods screen's
  Deactivate restarts the game in its process (`[Main] Entering run code
  [RESTART]`, then `No global config mod active, using stock bzone.cfg`) with
  `@mydocsdir` still the VRV profile; the stock config mounts the profile's
  `addon`, whose `VRV Menu\bzshell_option.cfg` (VRV's Options page) Execs
  `vrv_shell_options.cfg` from the item: `Unable to execute a required file`,
  `abort()`. The page now lives in `<profile>\VRV Shell` (`ShellPages.h`),
  mounted only by `workshop/item/Mod.native.cfg`, after the map overlays and
  before `addon`. `WorkshopBootstrap WriteShellOptions` writes it there plus
  the marker `vrv_shell_ready.txt` after it; `DropOldShellOptions` removes the
  old addon copy only when `DoesFileExist("vrv_shell_ready.txt")` (this
  start's index holds the new page: a file opens by the path indexed at the
  start, so deleting the indexed copy would abort the next Options visit).
  `NewUserDefaults::Apply` and `Import-CurrentAsDefaults.ps1` skip game pages
  (`addon\VRV Menu\bzshell_*.cfg`). Tests: `Test-ShellPages.ps1`,
  `Test-WorkshopSetup.ps1` mount order.
- **Map stick: Stick = radar, shorter default** (T-847, T-845).
  `EngineMapHeading.h` reads WorldToMap's scale (floats sx, sy at image+0x828100,
  map pixels per metre; `x px = sx*x + ox`, `y px = oy - sy*z`, 0x1a91c1) and,
  with the switch `radar.map.reach` (Ctrl+. page 8, row 6), sets the stick's
  length to the player's `[CraftClass] rangeScan` (default 200, ODF.md) at that
  scale, clamped to the radar's width; unknown range or scale falls back to
  `radar.map.stick` %, whose default is now 15. `GamePrefsHost FollowMapStick`
  reads the player's rangeScan through ODF inheritance (cached per class).
  Tests: `Test-MapHeading.ps1` (new), `CameraPreferencesTests`, `GamePrefsTests`.

- **Holes on unfolded models: extractors** (T-843). A built building with a
  `deploy` animation is drawn at that animation's last frame (`fbext00`
  main_body z -15.5..-7.7 in the rest pose, 0.5..8.3 at the last frame), so
  extractors met no drawn surface. `MeshSurface.h Read` keeps deploy's
  last-frame key per node (every stock/pack deploy track has one) and builds
  `Shape::deployed`: the tree read again with those nodes posed (`Override`),
  moving where a deploy node has no last-frame key, another animation varies a
  node or holds it more than 5 cm (`kHOLD_PLACE`) from where it stands
  (`ibscav01`'s `loop` holds its body 3.2 cm above deploy's key; only its rods
  spin); a deploy-moved or moving bone gives no deployed shape.
  `CombatVisualsHost.h Showing` picks the shape: buildings unfolded, craft by
  `IsDeployed`; `HoleHolder.open`/`Refolded` drop one pose's holes when the
  object changes pose. VRV.log `Combat visuals: <odf> unfolds; its holes
  follow the deployed pose (...)`. Tests: `Test-MeshSurface.ps1` (deploy
  fixture; sweep checks `fbext00`, `ibscav01`), `CombatVisualsTests`.
- **Bullet holes on drawn surfaces; repairs clear them** (T-830, T-829).
  Craft never carried holes: ordnance meets a craft's collision *sphere*
  (blasts 5.2 m from an ivtank's centre, before its nose) and the scene trace
  0x271d6b only knows static objects. Buildings and props got holes on their
  collision mesh, in the air before the drawn walls. `MeshSurface.h` reads the
  baked `.msh` node tree (including the vertex-colour nodes `MeshIcon.h`
  refuses) into model-space triangles, leaves out hidden nodes, pads and holo
  materials, marks `turret`/`barrel` subtrees as turning and flags meshes with
  a `deploy` animation; `Meet` casts the round's flight from 2 m (craft) or
  4 m (walls) before the blast. `CombatVisualsHost` reads shapes in `Turn`
  (two a turn, by `geometryName`/`geometryScale` through ODF inheritance),
  lists craft twice a second and, for a blast in the air, puts the hole on the
  drawn hull of the craft around it; a building/prop hole moves onto the drawn
  wall or is dropped. A holder whose hull was below its maximum and is whole
  again (`Healed`), or that deployed, loses its holes. VRV.log: `Combat
  visuals: drawn surfaces of N models read ...`. Tests: `Test-MeshSurface.ps1`
  (synthetic and all 847 installed meshes), `CombatVisualsTests` heal rules;
  live probes `holeheal` and `holetargets`.
- **Pilot trigger release and vertical/airborne aim** (T-825, T-823).
  An inactive `EnginePilotRetreat::Apply` used to preserve its last native
  fire byte. Retreat refusals now own and clear that byte; human pilots and
  unrelated native orders retain their controls. Combat aim is separate
  from the checked ground-walking leg: airborne pilots can turn and aim
  while retaining native strafe/throttle. `Apply` inverts Person Sim's
  actual +714 pitch mapping through the class limits (+26e0/+26e4), and
  withholds a shot beyond those limits. The fixture executes the captured
  native pitch instructions as well as the yaw/throttle reads, including
  upward/downward targets, airborne movement, lost targets and obstructions.
- **Small idle combat-mine batches** (T-335, SRC-299). `IdleMines.h` scores
  bounded, decaying traffic cells from visible moving enemies (scavengers
  included), prefers crossings and the home perimeter, and places 2–5 mines
  across the route with a 30% ammo reserve. `IdleMinesHost` waits for 15 s idle,
  respects weapon caps and other controllers, cancels on takeover or danger,
  skips existing allied mines and returns the craft home. `CpuDirector` calls
  it in the synchronized world for IA and MPI. Its saved traffic/jobs block
  follows the APC block under the new TG tag; TF and earlier saves start with
  an empty planner and retain their previous tail order. Tests execute the
  pure rules and real host against a fake engine in debug and release, with
  reversed enumeration, changed handles, mid-batch save/load, ammo limits,
  takeover and live cap changes. The native dispenser probe independently
  demonstrates proximity/MITS hardpoint firing and ammo cost; physical
  gameplay acceptance remains separate from these automated checks.
- **Enhance AI weapons is a pre-game switch, off by default** (T-739). The
  random starting weapons of computer craft, turrets and leaders
  (`AiDispatch::RandomizeWeapons`) used to follow only the AIP's
  `[Start] EnhanceAIWeapons`; now `ApplyWeaponPolicy` gives a team the
  upgrades when the plan asks for them *or* the player switched them on.
  The switch is `vrv.match.enhanceaiweapons` (IA row under AI Commander,
  `New-InstantPages.ps1`; Play Presets/MPI NOW pair row beside Concurrent
  scrap, `New-MainMenu.ps1`, key `enhanceaiweapons` in `PlayRoll.h`, so the
  panel heights stay) and `network.session.ivar57` in MPI
  (`RuntimeData.h kMpiEnhanceWeaponsVar`, written by the MPI NOW roll, read
  by `VRVStrat.cpp`; 57 is free in stock, VSR, FE: Remastered and Stock
  Expansion per the T-821 scan). `CpuDirector::Settings::EnhanceAIWeapons`
  carries it to `AiDispatch::SetEnhanceWeaponsOption`. The APC block is now
  tagged TF (TE + the switch byte), so a save or a joiner keeps it; a TE block
  from 0.4.2 loads with the switch off. `UpgradeRoll` adds the key as Off to
  an older PLAY NOW roll. Tests: `ApcPatrolTests` (policy and TF/TE
  save), `PlayRollTests` (Off/On key, never rolled, reaches launch),
  `RuntimeDataTests` (the MPI roll writes ivar57 once, apart from the scrap
  switch and AI Commander), `Test-SkirmishCapacity.ps1` (IA row layout),
  `Test-MpiPreset.ps1` (reader = writer, free integer).

- **Concurrent scrap no longer switches AI Commander in MPI** (T-821). The
  MPI NOW roll wrote the switch to `network.session.ivar124`, which
  Strategy02 MPI reads as AI Commander (`VRVStrat.cpp`), so one choice
  turned both on or off. The switch is now `ivar56`
  (`RuntimeData.h kMpiConcurrentScrapVar`, read by `ParallelScrapWanted`):
  stock leaves 50-62 undefined, VSR reads 50, 53-55 and 60, and no installed
  VSR pack, FE: Remastered or Stock Expansion file names it (only Battlezone
  Classic's own shell does). The roll never writes AI Commander and drops a
  stale `ivar124` line from a roll projected earlier. `RuntimeDataTests`
  replays the roll over a session for both AI Commander values;
  `Test-MpiPreset.ps1` checks that the two readers use different integers.

- **Retreating AI pilots face their enemy while walking home** (T-822).
  `PilotRetreat.h` projects the clear home leg onto the current forward/right
  axes; `EnginePilotRetreat.h` applies it before Person::Sim reads controls,
  outside the API signature windows and the human pilot steer adapter.
  Fire waits for horizontal alignment. Obstructed legs, falling pilots,
  manual orders and the last 30 m to the recycler retain native movement.
  Geometry shares the existing four-turn decision interval; aiming follows
  the current pose on each substep without an extra object scan.
  The pilot turns in place (`pilotinput::Face`): the simulation rows
  (+0x50/+0x60/+0x70) and the physics quaternion (+0x310) take a pure yaw,
  at most 0.25 rad per write (literal cos/sin for lockstep), flags `|= 5`;
  position and the draw snapshot stay. `SetPosition` is not used: in 2.0.185
  it is a teleport (0x154fd3 commits the draw snapshot twice, so that turn is
  drawn without interpolation) and, within 125 m of the player, rewinds the
  prediction worlds (0x11de4d) - the owner saw that as frame stutter.

- **Blackout Background has its own main screen and a theme shade** (T-792,
  T-796). `media/SAIPELION_DUET2.png` becomes `Data/UI/vrv_ui_black.tga`
  (`New-UiAssets.ps1`, packaged); with `blackout 1` in `VRV-extras.txt`
  `UiStyle.h` mounts it as `vrv_ui_main.tga` and every other page gets
  `vrv_ui_plain.tga` filled with 40 % of `#43321F` instead of black. The read
  cap in `ReadOptional` is 16 MB: the wallpaper is a 1920x1080 32-bit TGA.
  `New-UiAssets.ps1 -KeepMain` (the item builder) ships the reviewed copies
  of both main screens from the inventory and refuses a missing Blackout one,
  so a builder without a media folder still produces the same images.

- **The HUD colour ramp is VRV's own by default** (T-800).
  `tools/New-HudColorize.ps1` makes the stock names `colorize.dds`,
  `colorize_x1_5` .. `colorize_x5_0` from `media/colorize.tga`, each at the
  size the interface asks for at that scale (128 .. 640), BC3_UNORM_SRGB like
  the baked stock files; they ship as `Data/HUD` and the package list carries
  them. `Test-HudColorize.ps1` checks the headers and rebuilds the family.

- **Instant Action and Play Presets share one option grid** (T-798). A control's
  border draws outside `Size`, so `New-MainMenu.ps1` now insets its radios,
  presses, sliders and edits by their 3-unit border (as `New-InstantPages.ps1`
  already did): every row's frame is exactly 12 units on a 17-unit grid. The
  AI plans rows use that pitch too (no 20 and no extra 6-unit gap), the race
  lists end above the "Computers, Alliances & Hover Aces" button, the stat
  sliders end on the option grid's right edge, the seed hint no longer reaches
  the map pool button, and the FFA alliance choices fit their buttons.

- **Concurrent extractors are a pre-game switch** (T-791). The engine can have
  every scrap maker pay its own share into the team's bar at the same time
  instead of taking turns in bar sequence: `RunParallel` in `[ExtractorClass]`,
  `[RecyclerClass]`, `[RecyclerVehicleClass]` and `[RecyclerVehicleHClass]`,
  false in every shipped ODF. VRV offers it as `Concurrent extractor` (Off by
  default) on Instant Action, on Play Presets and on the MPI NOW slots; the
  mission projects `RunParallel = true` into every ODF that has one of those
  sections (`ParallelScrap.h`, VRV.log `Parallel extractors: N ...`). MPI
  carries the switch as session integer `ivar56` (written with the 2x HP/ammo
  pair), so every machine projects the same files.

- **AI Jet physics caches obstacle hull radii** (T-786). The native physics
  callback repeatedly reopened nearby units' inherited ODFs, causing slow
  frames outside the mission Execute timings. Each hull definition, including
  a missing collision radius, now resolves once; obstacle positions stay live.

- **Defend keeps a craft sent off during its Attack** (T-742). A Defend job
  ended on any Go To that was not Defend's own (`CheckOrders`), so a scout
  sent with a target-less Go To mid-fight (owner's log on Imposter: 190-330 m
  behind the base, into the pit there) stood where it stopped for the rest
  of the game. `EngineAttackStep` keeps the job when the Go To has no target
  and the craft is not selected by the player (in a network game always);
  `EngineStepNear` lets a step of the engine's own Attack (23-31 m, probe
  `gotowhere`) run and answers a farther one with Defend's Attack at once,
  logging `Defend: unit N was sent M m off ...`. The `job off` line now
  names the order and what Defend gave. Fixture `Test-Defense` (1222, red
  controls in `.saipen/evidence/T-742/redcheck`); live A/B with
  `VRV_ADEF_YANK=1` (`adaptivedefend`): old rule 7 jobs off and 6 craft
  still idle behind the base 87 s later, new rule 0 off and all back in the
  fight within a second.

- **Computer tactics leave an arrived craft alone** (T-741).
  `CpuTactics::GoAll` (raid gather/flank/home, patrol, ambush move, tower
  escort; once a second) gave each craft a new Go To unless its command was
  a Go To within 15 m of its spot. The engine ends a reached Go To with
  command 0, so an arrived craft got the same Go To every second until its
  group moved on, and danced round the point (probe `patrolspin`, lanes
  400-800 m from the player: 1475 degrees and 162 m in 10 s, 150 orders in
  50 s; new rule as the one-Go-To control, 4 degrees and 0 orders).
  `TacticsGoto.h NextGo` keeps a craft within `kAT_SPOT` (20 m) with no order
  or a Stop. Holding it with `Stop(h, 1)` was tried and dropped: the engine
  leaves the command at 0 after it, so the Stop came every second. The
  fixture's `Stop` stub gives command 0 as the engine does (`Test-Tactics`
  139, red control in `.saipen/evidence/T-741/redcheck`).
  `AiDispatch::Unstick` logs `Turns in place:` (stood 8 s within 15 m,
  turning faster than `kSPIN_OMEGA` 1 rad/s; order, who, the order's point,
  whether the tactics run it), log only (`Test-ApcHover` 810).

- **Defend adapts to a protected base** (T-743). The picket share had no
  upper bound: with no far posts every spare unit became a picket, so 18 of
  20 craft doubled up on the base line's 7 places. `AssignPosts` now gives
  the base line `BaseLineNeed` = 2 per quarter of uncovered base demand
  (7 places at most, 0 with four guns); while `numBaseFoes` is 0 the other
  pickets take forward slots `kNUM_PICKET_SLOTS`.. (`PicketPlace`: the base
  line + `kFORWARD_STEP` 150 m, capped `kFORWARD_ENEMY_GAP` 450 m short of
  the nearest enemy base from `TeamView::enemyDistance`, never nearer than
  the base line). Escorts are already at `kESCORTS_PER_SCAV` whenever the
  base line is oversupplied. An enemy at the base returns every picket to
  the base line. VRV.log: `Defend: team N base line ..., forward line ...`
  when the split changes. Fixture `Test-Defense` (20 checks), live probe
  `.saipen/evidence/T-743/Run-AdaptiveDefend.ps1`.
  The ground check of a picket lane now starts `kPICKET_LEG_START` (40 m)
  out along the lane instead of the base centre: `TerrainFindFloor` there
  reads the recycler's collision mesh, and ibrecy's own structure (103.5 ->
  110-113 m within 8 m on bearings 30-150 degrees) closed every lane on that
  side, so all pickets stood on one side of the enemy axis. A base on a mesa
  of 60 m radius still sends no picket down its cliff (fixture terrain 15).

- **Morph captions no longer overlap tactical orders** (T-786). Native rows
  7 and 8 suppress their labels while Defend and Secure Pools own those rows.
  Native submenus and production restore their labels and progress fills.

- **Defend formation search avoids repeated hull file reads** (T-786).
  Crowded groups could spend seconds choosing their formation berths because
  every candidate reopened each neighbour's inherited hull definition.
  Collision radii, including missing values, now resolve once per hull type
  per mission. Each search snapshots live positions and reserved destinations
  once, preserving spacing and terrain checks as units move.

- **Defend reinforces mobile scavengers** (T-783). A threatened mobile
  scavenger now calls nearby available Defend craft through the same limited
  response used by extractors. Its own escorts and local fighters count
  toward that response; reinforcements keep their original assignment and
  return when the threat clears. Distant helpers keep approaching while
  the attacker remains near the scavenger.

- **Single-player combat diagnostics** (T-782). The optional SyncTrace
  observer now records Instant Action too, including weapon masks, ammo
  capacity and ground height alongside unit commands, targets and positions.
  This supplies evidence for non-firing and stranded-unit reports; it does
  not change orders or firing behavior.

- **First scavenger collects, second finds a pool** (T-778). New-unit
  autonomy starts the first live scavenger on Scavenge immediately, without
  waiting for scrap discovery. Later scavengers start Find Pool; manual
  orders keep priority. Existing out-of-scrap autonomy still applies later.

- **AI Commander starts enabled** (T-777). Random Play Presets, the Instant
  Action starter, the introductory game and the initial launch roll default
  to On. An explicit Off choice is still respected.

- **AI Jet leaves hills to ground navigation** (T-781). Go To, Follow and
  Formation no longer trigger automatic jumps. Combat Jet also refuses a
  raised terrain corridor, even when it predicts a safe landing on top;
  airborne counters and checked combat hops over flat terrain remain.

- **Quiet Jammer by default** (T-775). VRV replaces `sjam01.wav`, the Scion
  Jammer and Cerberi Excluder's continuous ambient loop, with original
  generated silence. Its jamming behavior and other sound files are unchanged.

- **Silent test-cheat toggles** (T-774). Ctrl+, keeps its five native cheat
  switches and text confirmation, while both enable and disable sounds are
  silent. Ten original PCM WAVs generated by `tools/New-QuietSounds.py` replace
  the native confirmations through VRV's ordinary resource priority; both
  package builders include them. No audio preference is changed.

- **Full path list and Ctrl+Z** (T-735). The Paths tool lists every map path,
  including custom names, plus 27 standard presets. Undo restores creation,
  deletion, coordinates, path types, native point drags and whole Auto-Setup
  transactions; other tools retain native undo. The guide uses explicit text
  rows, and the 3D tool occupies a neutral editor page to isolate its controls
  from the stock path tool's world-click behavior.

- **Path editor safety and integration** (T-734). Preset selection and guide buttons
  no longer create paths; every preset has its own button. Typed names select the
  path immediately, RoundTrip is available, and whole-path deletion confirms its
  target. The overlay unregisters on editor exit and avoids partial geometry on
  failed terrain reads. Placement follows the camera ray over sloped terrain.
  The checklist rejects unrelated names, duplicates and open boundaries, with
  scoring that reaches 100 only when all weighted categories are present.
  Generated UI and production host behavior now run in the normal CI suite.

- **A new player's first PLAY NOW is the introductory Imposter game** (T-699). While the
  profile has not played it yet and the slot's Map setting is Random, PLAY NOW draws
  `imposter.bzn` with deliberately gentle settings (ISDF against Scion, Easy, a small enemy
  force and no scrap bonus, sniper, respawn, aces or AI commander). The draw is marked as
  played only when that game starts (`addon\VRV Menu\vrv_play_intro.txt`), so redrawing the
  menu does not lose it; after that the slot's own random draw returns. The marker is not
  imported into a new profile's defaults.
- **Jump stays bound in a new profile** (T-698). The generated `bzgame_keys.cfg` replaces the
  game's key file and did not carry Jump, so Controls showed it empty; it now keeps
  `BindDiscrete("jump", "E")`.
- **Scavenger Scavenge answers as in the original** (T-702). Order 3 (Scavenge) played the
  generic "Whatever you say" line: the scavenger's ODF has no `user1Msg`, so VRV's radio fell
  back to `otherMsg`. Scavenge now reports the Go line ("Yes sir"), as the original game does.
- **Computers service their hurt and empty craft** (T-703). A computer craft below 30 % hull or
  10 % of its ammo leaves its operation for a service or ammo pod (its own or an ally's) or the
  team's service bay, and comes back to the AIP when it is whole; a plan that says nothing about
  `UnitsService` now gets the service. The computer's recycler builds its own Service Pod when
  fewer than two stand by its base and the team has the scrap, paid from the team's own scrap
  (Build, then CMD_DONE one look later, as the player's Auto Pods). Pods of another side serve
  only their owners. The tactics save block is "CTC3"; a block from an older build is read whole
  and dropped, so those operations start fresh.
- **AutoBuild at Cap can wait for its scrap** (T-704). The AutoBuild block on Esc > VRV Orders has a
  0-60 s slider: the wait runs from the tick the team's scrap first reached the cap, and the producer
  spends it only when the wait is up (0 s, the default, builds at once as before). A player can keep
  e.g. 60 scrap for an Armory with one extractor; spending below the cap starts the wait again, and
  Immediate AutoBuild is never delayed. The turn the scrap became full is saved with the mission (a
  new tail block), the choice in the profile (`vrv.orders.builddelay`).
- **LOD models have an Off switch on the Graphic Options page** (T-705). The game's Esc > Graphic
  tab carries a VRV block, "VRV LOD models (far objects)", with Off and On. Off writes no LOD lines
  into the mission's ODFs, so the game draws its full models at every distance; the choice lives in
  the profile (`vrv.lod`, on by default) and is read when the mission's LOD models are prepared, so
  it takes effect on the next mission or Restart. The block is shown by VRV's own UI timer for as
  long as the Graphic tab is up, so it is there also when the menu opens on that tab already.
  Local setting; no effect on other players.
- **Satellite fog Off now clears the whole view** (follow-up to T-615). The sky's fog was pushed out
  to the 700-2000 m sight range, but the Satellite camera draws up to 20 km (T-676), so a zoomed-out
  map still showed the map's wash beyond that range. Fog Off pushes it to 30000 m instead; the sight
  range still sets unit visibility, and leaving the view restores the map's own sky.
- **AutoBuild reads modified Factory and Recycler lists again.** The ODF cache survived a mission
  restart and could hold the stock build items while the menu showed the mod's ones. The cache is
  cleared at mission start, and the AutoBuild rows take their names from the same cached list that
  the build decision uses (both `[FactoryClass]` and `[ConstructionRigClass]`).
- **VRV's own pages followed the stock font** (T-629 follow-up). The Font Tool and the other
  VRV panels were pinned to `VRVFONTSAFE`, a stock `ds` copy, so their text stayed smooth while
  the HUD, the F1-F9 tabs and the preview took the chosen family. They now use the Tiny role;
  the legacy safe name is written as the same Tiny face at the current HUD scale and reloaded
  in both engine trees, so pages made by older versions follow the family in flight too.
- **Target names follow the chosen font too.** The engine's separate `bgmm_16` object
  (the red enemy names and the target list) is reloaded from the Small role's file at
  its own grid, at Apply and at mission start; Reset all restores the stock face.
- **First-start defaults are the owner's full settings.** `vrv_import_current_as_defaults.bat`
  imports every setting and appearance choice from the active profile: `UserPrefs` and
  `addon\LocalPrefs.ini`, every `VRV-*` file (orders, HUD layouts, fonts, crosshair and
  extras), the whole `addon\VRV Menu` folder (values, Play/MPI presets, map pools,
  generated pages and the last map), the selected Crosshair, Radar, Extras and Boxes
  files, Announcer and Killfeed text, `Runtime\Colours` with the applied font files and
  `data\binData`. Maps, saves, pilots, WAVs, logs and caches stay out. The startup mission
  (`VrvPrepare`) copies them, so even a menu-only first start fills the profile; a profile
  with no `VRV-prefs.txt`/`VRV-hud.txt` replaces the game's already written `UserPrefs`
  and `LocalPrefs.ini` too. `vrv_menu_values.cfg` is written by the startup as well, so
  it does not mark a profile as old. The current splash (`addon\Splash` and
  `addon\VRV Splash`) is part of the import too: 230 files, not 226. The `VRVNewUser`
  test profile is kept between runs; `vrv_flush_new_user.bat` deletes it. The first
  launch shows the imported splash; after that mission the game writes its next random
  one as usual. `UserPrefs` is copied byte for byte, and the engine clears only the
  player name (the new profile has no pilot), so sound and music settings stay.
  `vrv_build_latest.bat` rebuilds the art, the DLLs only when a source is newer, and
  the upload folder in one run (`full` forces the DLLs).
- **The editor's Save asks for the map's name, description and author, and makes its own picture.** The stock
  Save dialog is replaced by one window: Pools, Loose, Map size and Base to Base are counted from the map and only
  shown. The map is written directly under `<profile>\addon\Missions\Instant\VRV Skirmish\<name>` with its `.des`
  and `.inf` (the same details come back on the next save and on a cold load), then a screenshot is taken over the
  map's middle with the editor's windows off, fog out and a wide far plane, cut square to `<name>.dds` and 16:9 to
  `<name>_load.dds`. A second button removes every object on the map, keeping the player's craft.
- **The old Chillzone training ground is removed** from the mod, its maps and its shell page; the `[VRV] chill`
  mode hook stays for the new training map.
- **Laser Rocket follows the terrain dot, not an object centre** (T-696). The native `LaserMissile::Sim` traces the
  shooter's aim into the world, but its target scan then replaced the steering distance with the centre of the first
  object on the ray, so a rocket aimed at the ground could turn onto a craft or building. VRV keeps the surface trace
  distance and restores it just before steering; the dot, the flight path and the impact now use the same point.
  Collision and damage stay native. The weapon fires every 1.3 s (was 0.65), damage is 25 % lower (150/135/105),
  and the round lives 4.0 s, half the stock Shadow's 8.0 s.

## VRV 0.3.20: every kill has a picture

- **Secure Pools: turrets stand where they can hit the enemy extractor, and hit it** (T-655). An Attack order at first
  contact 150 m out stopped turrets in a column short of their places; the engine's AI holds fire with a friendly in the line,
  so the rear ones never fired, and after 60 s the fight limit took them off the job beside a live extractor (measured: guards
  174 and 277 m away, ammo 1.00). Now the place is chosen for the turret's own reach (120 m Cerberi, 150 m others, height
  counted, stopping margin taken off), with a view over the ground and no turret, tower or building in the line. The
  turret drives there, deploys, and fires without an order that could pack it up. A place that stops working (extractor
  built later, friend in the line) is replaced after 10 s unless it is under fire. Out of ammo it stays. In game: 9 Xyr Guards,
  places 29-104 m, every guard at a Drainer fired, the three 5000 hp Drainers gone 10-30 s after the first shot.
- **Font family goes on all the text at once and is in use at once** (T-694). The Family row changed the current role
  only and Apply wrote files for the next mission, so fonts arrived role by role, and a role left on an earlier pick looked
  like a font that did not apply. Now the row sets every role (each with its own face); **Family: one** beside it keeps the
  old single-role choice for the rest of the mission. There is no Apply: 300 ms after the last press the files are written and the
  engine's fonts read them in the running mission, both objects of each role, so HUD, Esc menu and panel change together with no
  Restart. Five roles: writing 92 files 190-750 ms, loading 0-47 ms. Also the Ctrl+. status says what is really in use.
- **Tank mortars hit the object** (T-668). Rounds came down short: the lob used gravity 11.4 where the engine's is 12.5 (read
  from the round's own fields each turn), 4 m short at 130 m, 8 m at 160 m, and at 180 m the pitch control ran out, 23 m short.
  A lob started with the nose still rising fell 30 m short. A round short of an extractor did 4 damage. Each round is now
  pointed as it leaves (`AimRound`), from its own place and speed, with the map's gravity and the target's motion.
  Measured results are in `docs/AI_TACTICS.md`. Player rounds, artillery and other guns stay as they were.
- **Wrecks keep the craft's motion and the killing blow pushes them** (T-669). `GetVelocity` and `GetOmega` read 0 for a
  craft in `ObjectKilled`, so no wreck ever inherited anything and every one tumbled on the spot (VRV.log, every wreck:
  `craft 0.0 m/s`); the fixture's engine returned the real speed, so its test passed. The wreck now takes velocity and turn from
  the craft's own fields (`Vrv185GetDyingMotion`) and gets 7 m/s away from its killer (half for heavy hulls, which also go over
  away from it when standing). Only the game's state goes in, so it stays the same on every machine. VRV.log: `Wreck throw:`.
  The explosion wave's Doppler (T-491) read the same 0 and now gets the same speed.
- **The announcer is on by default** (T-670), with the owner's saved Custom preset: a human losing a craft counts as a
  death, AI units count as targets (combat and service craft, not pilots), volume 75. Combo 10+ repeats at most every 5 minutes by default
  (the row goes to 600 s, was 120). A saved 30 or 120 moves to 300; other saved settings stay. Templates start OFF as before.
- **The computer's recycler took minutes to deploy** (T-686): a new deploy order came every 20 s whether it was driving
  or deploying, and a deployment alone takes 14-18 s, so any order with more than a few seconds of driving was replaced.
  From the third order on each went to a random place up to 210 m away, so it never caught up: one game 19 orders and
  7 minutes. Now the wait runs only while the recycler stands (40 s), with 120 s as the hard limit of an order, and a
  new place is at most 60 m away. VRV.log has a `deploy check` line for each check of the first orders.
- **Computer craft fired one gun of a pair** (T-688): `UseSelectWeapon = false` made a stock `weaponMask` of `00001`
  hold, so a Scion turret, sentry or walker fired one of its two guns, an ISDF scout one of its miniguns, and a Scion
  tank its plasma alone. Lab: a Scion turret 40 hits in 8 s before, 79 after. Every weapon that rates may fire now, and
  a pair fires together at any ammo: the ammo rule drops it as one.
- **Ctrl+. HUD colours showed "tANDARD"** under a wide Tiny font (T-693): every settings row's value now has the spare
  width its label leaves; values stay right-aligned where they always stood.
- **Ctrl+. threw the game out of fullscreen** (T-689): the panel's arrow was a small topmost window of its own, and a
  window over the game costs it exclusive fullscreen. The game's interface draws the arrow now, last in its paint, in
  the panel's own frame and without any window.
- **Turrets looked folded from afar** (T-690): LOD copies were made from a model's rest pose, which for anything with
  a `deploy` animation is the folded one. Those models now keep their own mesh at any range. `docs/LOD.md`.
- **Ctrl+. Style showed "ANDARD"** under a wide Tiny font (T-692): the value now has the label's spare width.
- **Applied fonts drew as solid blocks after Restart** (T-691): the engine reopens every font's file when a mission
  finishes loading, and the mission's stream could not see the files of a font applied in that session. It sees them
  now, and Apply over an earlier font shows the new one on Restart. `docs/FONTS.md`.
- **The game aborted on start after the new keyboard** (T-691): pages the old keyboard left in the profile's
  `addon\VRV Menu` are read before any DLL runs, and their frames need `vrv.kb.focus` ("Var is not an integer").
  `bzshell.cfg` now makes it; the startup mission cleans the pages.
- **The keyboard works in every menu** (T-680, `MenuKeys.cpp`). Rewritten natively: the keys now read the live control
  tree and press what the mouse could press, on every page, the Esc menu, pop-ups and other mods' pages included, with
  lists, sliders, check lists and text boxes. The generated cfg keyboard (`New-ShellKeys.py`, `Config\Shell\Keys`, its
  frames in the pages and the copies written to `addon\VRV Menu`) is gone.
- **Satellite shows the whole map** (T-676, `SatelliteRts.h SatelliteFarPlane`,
  `SatelliteRtsHost.cpp KeepObjectsInView`). Zoomed out or tilted, Satellite dropped
  craft and buildings 500 m from the camera while the ground stayed, far ones losing
  their lower parts first. The camera now draws out to the map's diagonal plus 2 km
  (3 to 20 km), and the view frame on the minimap stays inside its panel. The cockpit
  gets its own 650 m back on leaving Satellite.
- **Far models are simpler: more frames per second** (T-677 to T-683, `MeshLod.h`,
  `EngineLodGate.h`, meshoptimizer in `third_party/`). At the first mission VRV makes
  two coarser copies, about half and a quarter of the triangles, of every model of
  400 triangles or more that gets at least 20 % simpler, keeps them in the profile's
  `LodCache` (2.4 s once, 0.3 s after) and names them in the ODF's `[Lod1]`/`[Lod2]`.
  They show from 60 and 150 m, further for big models, three times as far for what
  walks. The game used such models only below Objects High; VRV lets it use them at
  every setting. With 1388 kinds on one map at High: Satellite over the whole map 23
  FPS instead of 15, the close view 19-20 ms a frame instead of 27-29, under 1 % of
  the picture changed. Wrecks get the copies of their craft. Nothing of other mods'
  models is shipped: the copies are made on the player's machine. The engine notes
  and a stand-alone maker for an official patch: `docs/LOD.md`,
  `tools/MeshLodTool.cpp`, `tools/New-GbdLodPackage.ps1` (T-684).

- **Armory on 4 builds in Satellite** (T-671, `SatelliteRts.h PanelRow4OwnsKey`). A bare 4
  was Logout whatever the open panel showed: on a constructor's Build page it left the view
  instead of choosing Armory. A row on 4 other than Hold now keeps the key, disabled too.
  With Hold or no panel, 4 still leaves.
- **Every hit throws tiny sparks, every shot is saturated and meaty** (T-673,
  `WeaponFx.h`, `docs/WEAPON_FX.md`). Small orange points and short streaks fly off
  whatever a shot hits, ground or hull, as after welding, then fall and bounce. Over
  BZ2 Effects too. Pale shots got strong colours and no shot is thin any more. About
  2 ms of frame time in a fight of 80 craft; damage and sounds stay.
- **The menus work from the keyboard** (T-658, `tools/New-ShellKeys.py`,
  `docs/CONTROLS.md` Menu keys). In the main menu, Instant Action and its second
  page, Map Creator, Play Presets and MPI NOW Settings a gold frame marks a button,
  the arrows move it and Enter presses it. Up and Down walk Instant Action's map list:
  the map is selected, scrolled to and loaded as with a click. Text boxes and sliders
  still need the mouse.
- **The menu's gold frame shows only while you use the keys** (T-672, `docs/CONTROLS.md`
  Menu keys). None with the mouse; the first key only brings it back and presses
  nothing; it goes 6 seconds after the last key. **Your Race and Computer #1 Race
  work from the keyboard**: the arrows stop on each list and Enter takes the next race.
- **BZ2 Effects** (T-663, `Bz2Classic.h`, `docs/BZ2_EFFECTS.md`): a VRV Extras card
  draws weapons as Battlezone II drew them, read from the player's own BZ2 (its folder
  in the profile's `VRV-bz2.txt`): BZ2's textures with their star cores, its muzzle
  flashes, shot trails and hit particles. Damage, speed and sounds stay the game's.
  BZ2's hair-thin minigun and chain gun trails get a fat tracer of their colour with a
  pale core. Nothing of BZ2's is shipped.
- **Weapon effects nearer BZ2** (T-661, `WeaponFx.h`, `docs/WEAPON_FX.md`): bigger
  muzzle flashes, wider trails, bigger hits (small ones most), brighter lights up to
  BZ2's 60 m, and hot embers flying off craft and buildings again, as BZ2's bullet
  hits threw them. Damage and sounds stay; no measurable frame-rate cost in a fight
  of 60 craft.
- **Play Presets shows the last map all the time** (T-659): a small preview with its
  name under it, under Last seed, whatever the slot's Map setting. It was there before,
  but only with Map: Same as last, and without a picture for a map with no preview.
- **Incoming damage cues show how much it hurt** (T-656, `docs/DAMAGE_DIRECTION.md`).
  Icons, arrows and the colour mask no longer light up in full for any scratch. A
  quarter of the hull in one hit is full strength, a small hit is faint, and hits from
  one side add up, so the side taking the most fire is the brightest.
- **AutoBuild at Cap: scavengers first** (T-660, `AutoBuildOpening.h`). With full scrap
  at the start the capped unit took all of it, and with no scavenger nothing brought
  more. While Cap is on, the first builds are now two scavengers, in the first ten
  minutes of a game, and later one whenever none is left, even with the scrap full.
- **Terrace 2 is out of VRV's map lists** (T-657): Instant Action and PLAY NOW. VSR's
  own multiplayer list comes from VSR's item, which VRV does not change.
- **Camera pod: watch other players** (T-571, `CamPodWatch.h`, `docs/CONTROLS.md`). The
  third ability after flying it and Satellite View. **P** and **Shift+P** step your view
  through allied players' craft in a network game and the craft on the map in a local
  one. Only your camera moves, your HUD is hidden while you watch, and a death, a new
  craft or a player leaving moves the view on by itself.
- **Cockpit radar: a line from you down to the ground while you are in the air**
  (T-570, `EngineRadarGrid.h`, `docs/CONTROLS.md`): Ctrl+. > Radar > Airborne line, on
  by default, live and saved. Four metres of air or more, in the radar's line colour.
  Drawn the way the grid draws, on the stock grid or any density.
- **Killfeed: every destroyable kind of every race has a picture** (T-647,
  `docs/KILLFEED.md`, `MeshIcon.h`). Hadean and Cerberi units use their packs'
  `icon_<baseName>`, which their ODFs do not name. The 41 meshes with no icon
  anywhere, every building of the four races and the VSR bombers, are drawn by the
  DLL from the player's own files as a kind first appears: nothing is shipped. A
  reader of the baked mesh format, worked out from the installed files.
- **Killfeed: buildings and armed craft that die with no pilot have a row**
  (`hitmarker::KillTarget`): their flags are gone at the callback, they fell into
  "other", off by default.
- **Killfeed: a death the game does not report has its row** (`PublishUnreported`):
  a building lost to a blast, with who last hit it. A killer gone from the world before
  its victim's callback still gets the row, from the same record of the hits.
- **Announcer: bombers and other blasts count** (T-610, T-613): such kills go to the
  counters too, once. The **Building** and **Service** target switches now work: a dead
  craft or building was always "other" to them. Both
  are still off until you turn them on.
- **Announcer and Killfeed settings: -100 and +100** (T-609) beside -50 -10 -5 - + +5
  +10 +50, on every row with a number.
- **Killfeed: Gun Spire rows** (T-612): spire's own picture and its weapon, stock and
  VSR, checked in play. **Team colours** (T-614): rows follow `game.teamcolors` live.
- **Killfeed: the Environment has a picture** (T-662): a pixel mountain, no
  smoothing, in place of `?`.
- Test scenario `killfeedicons` builds and kills all 245 reachable kinds on the
  empty map, then ten with a real tank's fire.

## VRV 0.3.19: native multiplayer commands

- **Announcer Humiliation** (T-641, `Announcer.h Humiliating`): a new event
  for the local player's craft or pilot shot down by another player (PvP,
  including that player's mines and towers) or lost to the environment (lava,
  map damage: no attacker, as the Killfeed's "Environment"). AI kills, allies,
  own weapons and bailing out do not count; a lost match stays the Defeat
  event. A hull and its pilot lost within 8 s are one incident, one line.
  On by default, priority 90 (a same-instant Death line is coalesced into it),
  and it plays the Defeat voice (`LOSE/humiliation.wav`) unless another sound
  is chosen; `Prepare-Announcer.py` maps a `humiliation` folder or clip to it.
  Checked in game (test scenario `humiliation`): ownerless damage destroying
  the player's craft spoke Humiliation, its pilot dying 2 s later did not
  speak again, and a tank lost to enemy AI fire stayed silent.
- **Announcer ship mode counts human hull losses** (T-644, `AnnouncerHost.cpp
  ObserveKill`): with Human kills count ships On (the folder setup default) a
  human's destroyed hull never counted, because at the death callback the
  engine reports a dying hull as not a craft (`IsCraftButNotPerson` 0, health
  -1234, seen in game for script and real AI-fire kills). A human-played
  object that is neither a person nor a building is now its hull, so Death,
  Shutdown, Revenge, Domination and streaks see human ship deaths again.
- **The editor lists VSR's ships and buildings** (T-642,
  `tools/New-EditorObjects.ps1`, `vrv_editor_objects.txt`): the Object tool's
  Vehicle and Building lists now end with VSR's recycler-variant craft and
  buildings (Standard, Plus and Experimental: 107 units, 79 buildings, e.g.
  `VSR_ISDF_Tank (ivtank)`, `VSR_Scion_Warrior`), after the Hadean and
  Cerberi rows. Labels are `VSR_<Race>_<unitName>`, the name inherited through
  `classLabel` when the ODF has none; a name two ODFs share adds the ODF less
  its `vsr`, fitted to the 36 characters the list shows (seen in game: wider
  rows were cut). CPU-only copies are left out. Only ODF
  names and unit names are read from the installed packs; no VSR file ships.
- **Satellite keeps ordered units selected; Shift+click no longer boxes**
  (T-643, `SatelliteRts.h ShiftClickGesture/SelectionKeeper`,
  `SatelliteRtsHost.cpp HookedCommandProcess`): the engine deselects units
  on the turn after a world order; in both modern profiles VRV puts the
  ordered selection back within 0.5 s (LMB, Space or a command-menu number;
  Tab, Esc, a box and RMB, the native Cancel, still change it). The native
  box (`Reticle::Process` 0x1b1927) records its start only on the press and
  opens past 100 px²: VRV consumed the Shift press, so the hold spanned from
  an earlier click's start and replaced the selection. A consumed press now
  closes the box; a Shift press decides on release: within **Drag start px**
  it queues its waypoint, a longer drag is the Shift box from the press point.
  New Satellite defaults: 45deg view, Smoothing Off, Sat. fog Off, Sat. range
  1000 m (saved values are kept). Minimap rotation for 45deg is T-645.
  Checked in game (two tanks, braveliltoaster): LMB, Space and a Shift+LMB
  with a 3 px slip kept both selected (the Shift click queued its waypoint),
  RMB deselected; Satellite opened at 45deg/45deg, fog off, range 1000 m.
- **Satellite fog Off clears the map's fog** (T-615, `SatelliteFog.h
  SkyCommands`, `SatelliteFogHost.cpp`): the switch and the range changed
  only the gameprefs fog and visibility limits, which the map's own fog (its
  sky: TRN `[NormalView]` or `.SKY`) stays inside, so Satellite looked the
  same with fog on and off. Entering the view now saves the map's sky
  (`sky.save vrvsatellite`, `addon\vrvsatellite.SKY`); fog Off pushes the fog
  out to the range (`sky.fogRange`), every setting sets the sight range
  (`sky.visibilityRange` 700-2000 m), and fog On or leaving loads the saved
  sky back. At mission end the next map loads its own sky. Checked in game
  (braveliltoaster, fog 500-600 m): fog Off with 1000 m showed the whole map
  clear, fog On kept the map's fog, and leaving gave the ordinary view its
  sky back.
- **The Satellite minimap turns with the camera** (T-645, `SatelliteMinimap.h`,
  `SatelliteMinimapHost.cpp`): in every Satellite view but Game the minimap
  turns so the camera's heading points up, as in AoE2 or Dawn of War (45deg
  shows the square map as a diamond), at the map's own size. Public 2.0.185
  hooks turn the terrain quad, every point the engine places on the map
  (`WorldToMap` 0x1a91c1: blips, the view frame) and the click back to the
  engine's own map point. A diamond tip that would leave the screen moves
  the whole map in until it touches the edge. **Sat. map frame** (Ctrl+. >
  Camera, On by default) turns the engine's black backdrop with the map as a
  thin diamond frame; Off hides it. A camera jump from a map click is now
  followed by VRV's own camera, which used to put the old focus back.
  Drawing and the camera only: no order, simulation or save state. The
  native map button is an ordinary square ICButton: while the map is turned,
  VRV fits its hit frame (+0xe0) to the diamond's box and the press gate
  (0x1a9858) checks the drawn diamond, so its tips and edges click and the
  empty box corners do nothing. Checked in game (braveliltoaster, 45deg):
  diamond with the view frame pointing up, frame tip on the bottom edge, a
  click on the turned map moved the camera to the clicked point (0.9 m),
  frame On and Off both drawn. T-645 follow-up (06.11.2026): a click at the
  diamond's left tip (client 31,888, left of the old square at x=60) moved the
  camera to the target (1.1 m apart); evidence `edge46`.
- **Computer craft pick their weapons and lob their mortars** (T-648,
  `WeaponChoice.h`, `WeaponChoiceHost.cpp`, `AiDispatch::WeaponCap`): once a
  second every craft not flown by a player, allied or enemy, gets the weapon
  mask that suits its target. Each hardpoint rates as damage per second on that
  target: the round's flight time against how fast and how much across the line
  of fire the target moves, the damage column of its armour or shield class, the
  weapon's scatter at that range, never more than the hit points it has left.
  Weapons rating at least a quarter of the best fire together (linked): in the
  weapon lab cannon and guns together beat either alone on every target that was
  not heavily armoured. Ammo lasts: a quarter of it (up to 45 % with enemies near)
  is kept back, and linked weapons that would empty the rest in under 20 s drop
  the weakest (lab: a full ivtank_vsr spends about 37 a second linked, at 27 % it
  goes to the cannon alone and its ammo stays level); a finishing shot is always
  fired. Out of every range, or with no target, the craft gets its ODF weaponMask
  back without the mortars.
  The mask needs `[CraftClass] UseSelectWeapon = false`, now in VRV's AI profile:
  with the default the engine resets the mask every turn and an ivtank fires its
  cannon alone. A kind the game made before VRV's files were mounted (objects of
  a save or of the .bzn, and their ODF ancestors) keeps the default.
  Mortars: the AI throws one flat, 38 m ahead of it whatever the target, so
  mortars left the mask and the DLL lobs them itself at a target that as good as
  stands (under 6 m/s) and 60 m or more off, with the nose on it, ammo above the
  reserve, none of its own within 30 m of the target, and when the round pays for
  its ammo (no blast of 5 on small heavy armour at long range). It sets the pitch
  control for the ballistic angle for 3 turns and fires that one hardpoint; the
  aim follows the control at once, the nose does not rise and the other weapons
  stay on the target. On the flat lab map the rounds leave within 0.1 degree of
  the wanted angle, 91 m delivers 3187 in 8 s with cannon, guns and mortar, a tank
  that drives 170 m in on a standing scout 3046, and at 160 m, past every other
  weapon, the blast hits 3 times in 4. Lockstep: the facts are the ODFs and the
  synchronized state of the turn, the choice and the lob run in world 0 on the
  director's saved turn counter and keep nothing between turns, so a loaded game
  or a joining player decides the same. The difficulty weapon masks of the VSR
  unit configs (`<Level>WeaponSlot<n>` `WeaponMask<n>`, `MinWeaponMask`) were a
  random mask per craft; they are now the cap the choice picks within (an Easy
  ivtank: cannon and guns, no mortar). VRV.log `Weapon choice:` and `Weapon lob:`
  list the first 60 of each.
- **Ctrl+. no longer ends in "Internal exception"** (T-653,
  `GamePrefsHost.cpp Make`, `CrosshairHost.cpp UsePreviewStream`): only one
  file stream is active, and every VRV layer mounted later (Killfeed,
  hitmarkers, target bars) makes its own the active one. Ctrl+. made again
  (a colour preset, a radar row) then ran its radar preview's panel by a
  name the game no longer found, and the game aborted. The radar and
  crosshair previews now make their stream active again and look for the
  file before each run; a radar preview whose files are gone falls back to
  the plain panel and is made again.
- **Announcer: three event systems, big steps** (T-649, `Announcer.h`,
  `AnnouncerHost.cpp`, `GamePrefs.h EditorRowCfg`): the Events page now picks
  a group, then an event of it: Multi-kill (Double..Penta, 2-5 quick kills),
  Spree (eight tiers at 10, 20, 30, 40, 50, 60, 75 and 90+ kills; combo 10+
  used to come at 10 kills) and Special (First Blood, Sniped, Humiliation,
  Last player alive, Ace, Shutdown, Revenge, Domination, Teamkiller, Suicide,
  Death, Victory, Defeat). Monster Kill and Killing Spree, Rampage,
  Unstoppable, Monster Spree and Godlike, which repeated the combo tiers, are
  gone. Teamkiller and Suicide are On by default; Shutdown needs a 10-kill
  spree. Settings save as `VRV-ANNOUNCER 2`; a version 1 file moves its values
  still at the old defaults. Every number in the Announcer and Killfeed
  settings has -50 -10 -5 - + +5 +10 +50 buttons (the six big ones only on
  number rows). Killfeed "Fade in seconds" (0..1 s) showed On/Off and jumped
  between 0 and 1; it is a number again.
- **Auto Target locks the enemy fighting most** (T-650, `AutoTargetPick.h`,
  `UnitOrders::UpdateAutoTarget`): it used to take the nearest enemy ahead,
  60 m closer for the player's last shooter however old that shot, support
  craft as good as tanks. Now a combat unit (fighter, artillery, turret tank,
  turret) that is fighting comes first, then any combat unit, then support
  craft (scavengers, service trucks, constructors, a moving recycler, other
  craft). Fighting is the engine's own memory of shots, nothing kept between
  turns: hitting the player within 4 s (6 points), each other object of the
  team or its allies it hit last within 4 s (2 points, four at most), aiming
  at one of ours (1), under enemy fire within 4 s (1). Inside a tier one
  point outweighs 60 m; then the nearest one in front. The menu line reads
  "Auto Target: lock the enemy fighting most". VRV.log names each pick.
- **The splash folder is a hot folder** (T-652, `tools/Import-SplashScreens.ps1`):
  every build (`New-SplashScreens.ps1`, so `New-WorkshopItem.ps1` too) first
  takes in new art dropped into `splashscreen/` under any name and size
  (png, jpg, bmp, gif, tif): scaled down to fit 1920x1080, JPEG quality 95,
  the next free `SplashScreenN.jpg` (or the number of a `SplashScreenN` name),
  the original moved to `_originals/` and its line added to `SOURCES.md` in
  number order. A JPEG within 1920x1080 and 1.5 MB of another name is only
  renamed; a finished `SplashScreenN.jpg` stays byte for byte; a file written
  in the last 10 s or one that does not open waits for the next build.
  Splash screens 155-166 (2752x1536, 2.0-2.8 MB each) became 1920x1072 at
  314-549 KB, 41.8-42.9 dB against the same scaling uncompressed; the folder
  went from 126.8 to 103.7 MB.

- **Satellite Shift+click, Q and G reach open ground** (T-616, `SatelliteRtsHost.cpp
  ReadCursorGroundOrTarget`): Satellite ground orders were gated on a cursor
  field (CurUser +0x70) that is 0 over open terrain, so Shift+LMB queues,
  Shift/Alt+RMB and grid Q (attack-move) / G fell through to the native Go To.
  The gate is now the UI hover check, and on the click turn, where the engine
  marks its terrain pick invalid, the pick seen on the hover turn is reused
  (same cursor, same camera, within 0.25 s). Verified in game: two Shift+clicks
  queued two waypoints shown as ribbons and diamonds, the tank drove to both;
  Q attack-move engaged an enemy on the way, killed it and went on to the point.
- **Killfeed rows appear and expire without hitches** (T-639, `KillfeedHost.cpp`,
  `KillfeedUi.h`, `Killfeed.h`): every new name width, team on screen or row
  count rebuilt and re-executed the whole Killfeed configuration (16-20 builds
  of 45-68 ms per match), and the HUD viewport search enumerated every desktop
  window on each tick (1-33 ms). Now one configuration per frame is made while
  the feed is still empty: it holds a background and outline for every fitted
  width, and the row moves inside it; each team 1-15 has a fixed name colour
  group; rows show and hide only the controls that changed; a team colour
  change is rebuilt once after the colours settle for 0.25 s;
  `WorkshopBootstrap.cpp GameClientSize` keeps the game window it found. Measured
  in game with production objects: configuration builds only at mission start,
  rows on screen cost at most 0.46 ms per UI tick (one 1.04 ms outlier), and a
  one-tick colour flicker that rebuilt twice (2 x 68 ms) no longer rebuilds.
- **No more "BZCC internal error" on quit or page change** (T-640,
  `EngineDyndataGuard.h`): stock 2.0.185 `ICControl::~ICControl` deletes the
  variable `iface.dyndata.<control address>` by its 32-bit key alone. When the
  address gives the key of another variable, that one is deleted instead, and a
  NODELETE one aborts the game ("trying to destroy a NODELETE variable"). All
  five logged aborts were such collisions with lobby session variables
  (`network.session.ivar147/164`, `svar75/117/157`), including one in the shell
  with no DLL and one before the Killfeed existed. The call is now guarded: a
  control deletes only an item with its own name that is not NODELETE; any
  other item is kept and noted in VRV.log. Installed by VrvPrepare at startup
  and by every gameplay DLL (pinned, shared counters). Verified: fixture with
  the captured bytes (stock call fails on the NODELETE item, guard passes),
  and in game a mission restart deleted 117 own items and kept none.

- **Satellite queue paths follow the real route** (T-618, `SatelliteRoute.h`,
  `SatelliteRtsHost.cpp EngineAiRoute`): every queued ground leg is drawn along the
  engine's own `FindAiPath` route (the path the unit will drive, around ridges and
  buildings), not a straight line between waypoints. Long routes are thinned to 12
  points; target legs and a missing path fall back to a straight line. Verified in
  game: two queued legs drawn around a ridge, the tank drove exactly that way.

- **Satellite Z patrol uses only the clicked points** (T-617, `SatelliteRts.h
  EnqueueGroup`): the first Z / Alt+RMB click is patrol point 1, later clicks
  append, and the unit loops through them in click order. The unit's own position
  is no longer added as a hidden first point; a single point holds there.
  Verified in game: a tank patrolled P1, P2, P1, P2... and never returned to its
  start.

- **Font Tool** (T-629, `FontTool.h`, `FontToolHost.cpp`, `tools/New-FontLibrary.py`):
  Ctrl+. > HUD colours > Fonts lets the player pick and edit the five interface
  fonts (Large, Medium, Small, Tiny, System) from the stock faces, the BZ1 UI fonts
  and 93 supplied bitmap families, with a pixel-exact preview at the current UI
  scale. Apply writes native BMF/BM2 files into the HUD colour projection; the
  engine loads them from the next mission or Restart. VRV's own panels keep a
  readable stock copy. Verified in game, both ways (applied and Reset all). See
  `FONTS.md`; the supplied families need a licence check before a public release.

- **Killfeed preview shows the unknown-weapon skull** (T-631, `KillfeedHost.cpp`):
  Advanced > Preview now adds a second sample row whose weapon is unknown. A row
  without weapon evidence shows the death skull where the weapon would be, never a
  dash. Verified in game.

- **Hitmarker studio and blocked turret fire**: `HitmarkerStyle.h` and
  `HitmarkerEditor.inc` add per-category/per-weapon inheritance, versioned
  profile storage, three editor sections and isolated previews. Eight frames
  animate every damage class; repeat hits advance the motion phase. Explicit
  child hiding after parent activation and content-specific texture names
  prevent red-frame overlap and stale colours. Damage intervals retain the
  actual source weapon where identifiable. `UnitDefense::ClearFireLane`
  includes allied craft; `StationFire` validates current targets before
  forced fire; `GateTurretFire` suppresses only the trigger through the SDK
  for deployed AI turrets, including manual Attack and no-job turrets.
  Geometry is a terrain/collision-radius proxy, not a native mesh raycast.
  Regression fixtures distinguish the old/fixed turret implementations;
  physical gameplay acceptance remains pending. See `HITMARKER.md`.

- **Local combat announcer test implementation** (T-560): Strategy/Instant
  gain an independent, default-OFF announcer under Ctrl+. > Hitmarks >
  Announcer. Confirmed kills feed configurable participant/target filters,
  per-actor multi/spree counters, special events and a bounded priority voice
  queue. Seven sections expose presets, rules, timing, local sound selection
  and isolated previews. User-owned WAV/MP3 preparation preserves originals
  and creates PCM16 mono cache files outside the package. No voices ship.
  Native playback, real IA/PvP acceptance and 5v5 remain unverified; see
  `ANNOUNCER.md` for supported routes, configuration and evidence limits.

- **HUD colour icon contrast and canonical scrap segments** (T-523, T-529,
  T-530, `src/shared/GamePrefs.h`, `tools/tests/GamePrefsTests.cpp`):
  `GROUPICON` and `COMMANDICON` multiply greyscale unit/weapon sprites by
  `Background`/`Gradient`, so scaling them by panel `Brightness %` crushed
  enabled unit (`F1..F10`, base, team) and weapon (`Slot1..4`) icons below stock
  disabled (`127`) and empty (`63`) slots in `Black`, `Dark`, and low-channel
  palettes. `LookGroup` now computes foreground icon tints (`IconTint`) with
  bright luminance floors, preserves proportional enabled > disabled > empty
  contrast and `GROUPICON` red under-attack alerts across all 14 presets and
  custom sliders, highlights selected weapon slots in `COMMANDTEXT`, and keeps
  `bzgame_scrap.cfg` `SEGMENT` in canonical green / yellow / red.

- **FFA skirmish and PLAY NOW base separation** (T-532,
  `src/shared/SkirmishLayout.h`, `src/shared/CpuDirector.cpp`,
  `tools/New-SkirmishMaps.ps1`): VSR FFA maps also author MPI `Enemy_11..15`
  aliases 18..161 m inside `Player_2..10` bases while real bases stand >= 228 m
  apart. Catalogue generation and `vrv_playnow_maps.txt` now deduplicate FFA
  `AiPath` coordinates within 180 m (`Player_1..15` first), and `CpuDirector`
  prefers `Player_<N>` on FFA maps, enforces `kDistinctBaseSeparation` (180 m),
  and prevents hostile alliance groups from sharing a base perimeter in
  fallback placement.

- **Loaded savegame Classic Wrecks** (T-531, T-533,
  `src/shared/ClassicWrecks.h`, `src/shared/ClassicWrecks.cpp`,
  `src/shared/DllBase.cpp`): when `nativeWreckCrash` is active in local Instant
  Action / loaded savegames, `ClassicWreckReplacesCrash` and `SpawnClassicWreck`
  suppress the cached pre-mounted stock crash chunk and spawn VRV's tumbling
  Classic Wreck for saved craft too, keeping the pre-mounted skip only as an
  unhooked fallback.

- **Classic destruction passage** (T-519, T-525, `ExplosionWave.h`,
  `ClassicWrecks.cpp`): the installed `ordin_a.wav` accompanies actual
  destruction as a delayed spatial passage, initially faster/higher then
  slower/lower with per-explosion base pitch and unclipped sinusoidal wah-wah
  modulation (`PassageSignature`, `PassageWah`, zero lockstep RNG), fading
  smoothly to silence (`PassageFade` + PCM raised-cosine tail) and releasing
  its voice as its packet moves away. Runtime projection builds 22050 Hz
  `vrv_classic_pass.wav` plus 24 playback aliases (`vrv_classic_pass_0.wav` ..
  `23`) so concurrent craft explosions stack polyphonically under `SetRate`'s
  44100 ceiling. Covers near craft deaths (first explosion only, T-522),
  preserves building pressure waves / far rumble layers and scrap exclusion, and
  stops active cues on reload. See `EXPLOSION_WAVE.md`.

- **Moving-source Doppler** (T-518, `ClassicAudioHost.h`,
  `docs/CLASSIC_AUDIO.md`): restore the native spatial allocator when a pilot
  profile's hidden 3D channel count or spatial master gain is zero. Approaching craft and ordnance
  sound higher and faster, receding ones lower and slower, through the
  engine's own Doppler calculation. Preparation enables the channels before
  playable objects create sounds; existing positive counts and gain are preserved.

- **Explosion sound wave** (T-491, `src/shared/ExplosionWave.h`,
  `docs/EXPLOSION_WAVE.md`): BZCC plays an explosion's sound at once and not
  at all past about 225 m (XAudio2/X3DAudio, `explosionMaxDist`); BZ2's
  DirectSound 3D on the hardware of its time put it on its side with a
  Doppler shift. A craft's death, a destroyed building and a wreck's end
  now send a front at the speed of sound: when it reaches the camera a
  pressure wave (40-225 m, after the game's own sound) or a deep rumble
  (225-1400 m) plays from the explosion's side, Doppler shifted by the
  source's and the camera's speed, and follows the camera's turns while it
  plays. The rumble before this came from the map's origin: `GetPosition`
  gives (0, 0, 0) in `DeleteObject`, `GetPosition2` is the SDK's call for
  objects that just blew up. Checked in the game with a recording of the
  speakers (`VRV_SCENARIO=wave`, `.saipen/evidence/T-491`). Only craft,
  buildings and wrecks send a wave, by the object's entity type: the game
  calls `ObjectKilled` for scrap picked up too, and `IsBuilding` lets scrap
  through (T-517).

- **IFace text limit** (T-513, `src/shared/IFaceText.h`): an
  `IFace_SetString` value of 128 characters or more ends the game with no
  line in its log and no Windows error report. Ctrl+. > HUD colours > Std
  after Light, Purple, Yellow or Orange wrote such a status line (128-129),
  after Gold (127) or Red (126) not; reproduced every time and gone with
  the fix (`.saipen/evidence/T-513`). The settings pages' texts are
  `GamePrefs.h` `*Said` functions, all of them checked for every line and
  value against `kTEXT_MAX` (`GamePrefsTests.cpp`, longest 123; the
  start-up line for "Restart notes" with a LocalPrefs.ini of the player's
  was 129 too). Both panels set their status line in one place through
  `Fit` (`Test-GamePrefs.ps1`); VRV's other string variables are written
  from buffers of 64 bytes at most.

- **Chillzone** (T-493, `src/shared/Chillzone.h`, `ChillzoneHost.h`,
  `chillzone/SOURCES.md`): vacuum34's map plays as it did in the owner's
  addon. Its "_vsr_n" kinds are made at startup (`MapPreparation.cpp`)
  from the installed VSR files plus the owner's lines (no scrap, no scorch,
  pilot stays, `[VrvWreck] odf = "none"`), by `vrv_chillzone.txt`; no VSR
  file travels with VRV. The owner's weapons and spawner are his own files
  under `vrvcz_` names: the kinds name them, `GiveWeapon` changes the rest
  (`RemapWeapons`, also after a powerup), and the map's spawners are
  renamed to `vrvcz_spawn` (`tools/chillzone_bzn.py`), so the game's
  weapons and spawner stay as they are on every other map. The engine makes
  a kind's class from the first object made, before the mission DLL
  mounts, so these files must be in VrvPrepare's startup projection.
  Instant Action (`instantMission::ChillStart`): the Race's scout, every
  craft of the map on Hold at the player's priority (at the computer's the
  player's craft stayed out of the command bar's groups), new units take
  no VRV job (`UnitOrders::SetLeaveNewUnits`; they still stack into
  groups), no scavenger autonomy, no cheats, no end. MPI (`Strategy02`):
  every team but the map's opponents (`[VRV] hostile`) allied after a load
  or a join too, friendly fire forced on (ivar32, ivar50), no recycler or
  starting force, the end check off, players start and respawn on a ring
  about `[VRV] spawnx/spawnz`. The .inf is one for both lists
  (`chillzone/Chillzone_1.inf`, `ExtraOptions = "Chillzone"`).
- **2.0.185 map conversion**: `bzn_compat.py` and `MapCompatibility.h`
  found the binary Craft prefix (abandoned, ammo, pilot) only at the body's
  start; craft classes that save their own fields first kept 2.0.200's
  ejectRatio. The prefix is now found where its physics follow it.
  Chillzone (version 1200) also has `scriptPowerOverride`, an int of
  1196+ maps' powered buildings that 2.0.185 does not read: 185 stopped at
  the first one ("SAVEGAME CORRUPT AT OFFSET 1885", "Damaged or invalid
  save file"). Binary maps do not name it; `chillzone_bzn.py` removes it
  from the reviewed classes (before saveClass in buildings, after it in
  the Scion spire) and refuses any other layout.

- **Crosshair size** (T-505): VRV Crosshair offers 25% to 300% in steps of
  25%, independently of the selected reticle pack. The Minigun comparison
  shows the size loaded at game start alongside the pending size; changing
  either the pack or size updates the comparison. Scaling samples the
  original pixels with nearest-neighbour sampling, without interpolation
  or added antialiasing. The pack and size take effect on the next game
  start. Reset restores the game's own pack and 100%.

- **Settings pages of Ctrl+.** (T-494): the HUD layout panel has tabs
  (*Layout*, *HUD colours*, *Teams, view*, *Start-up*; Page Up/Down too)
  in its bottom line. *HUD colours*: 14 presets (Standard, Dark, Black,
  Light, Grey, Gold, Yellow, Green, Red, Cyan, Orange, Purple, Ice, Invert),
  a hue shift or one hue for all, saturation, the backgrounds' brightness,
  a red, green and blue tint, and which parts take them (command panel,
  unit groups, gauges, chat and scores, menus), with a preview of each part
  now and after. The game copies a colour group into a control as it makes
  it and makes the HUD before the mission DLL (seen in play: a group
  defined again changed only controls made after it), so the HUD has the
  colours from the next mission, a restart too: VRV writes the game's
  `bzgame_init.cfg` with the player's groups after the game's into
  `<profile>\Runtime\Colours`, and a stream over the game's files (made by
  the main menu's Options screen and at a mission's end) gives it to the
  next mission (`GamePrefs.h`). *Teams, view*: the game's team colours
  (off, a colour a player, a colour a team; `game.teamcolors`) and the
  view's range (`gameprefs.VisibilityMult`, `MaxVisibility`, the fog's) at
  once and again at each mission's start; team A's and B's colours and the
  mixed free-for-all colours from the next start. *Start-up*: settings the
  game reads as it starts (FPS, version, Alt+Tab pause and sound, 3D sound,
  chat times, AI kill lines, histogram, scores, clearing chat, restart
  notes, the eight sound faders) into the profile's `addon\LocalPrefs.ini`
  under VRV's colour limit (`VrvPreferences.h` kSTART_MARK); DopplerScaler
  is left out, the game takes it only in private testing builds. Values in
  `VRV-prefs.txt`. `docs\iface\GAMEPREFS.md` (`tools\Get-GamePrefs.py`)
  lists all 248 settings of 2.0.185's `GamePrefs.ini` and which VRV offers.
- **Mirrored UI** (T-504): vacuum34's mirrored HUD (Workshop 3716234543)
  as the BZ1 User Interface switch's third choice, a card of its own on the
  VRV Extras page (tabs now *HUD and look*, *Sound, radar, more*): the base
  panel, the command menu and the radars at the right, the weapons, the
  objective box and the scoreboard at the left, hull and ammo in a bar at the
  bottom's middle. Made on the game's 2.0.206 files, it is carried fixed for
  2.0.185 (`tools\Import-Mirrored.py`, `extras\mirrored.tsv`): 2.0.185's own
  `bzgame_init.cfg` and base panel with Mirrored UI's layout (no 2.0.206
  init files, no control.base.health1-3), the radars at the right edge at
  every HUD scale (XMult 1; its XDiff 930 was the edge at scale 2 only),
  the other files merged onto 2.0.185's. VRV's command rows (AutoDeploy,
  Hunt...) follow the menu to the right edge (`RuntimeData.h` RightRows),
  and by lying hull and ammo bars at the bottom's middle (Mirrored UI's and
  Horizontal Gauge's) the jet's and shield's bands lie above them
  (`GaugeHud.h`) instead of by the corner, where Mirrored UI's radar is.
- **vacuum34's mods with pictures** (T-495): the VRV Extras page (Esc >
  Play > Screen >> > Extras >>) shows each of vacuum34's mods VRV carries as
  a card with the picture the owner made for its Workshop page, on two tabs:
  *Look and sound* (BZ1 User Interface, Horizontal Gauge, Basic Cursor,
  Blackout Background, the three group icon sets, Less Sound) and *Radar,
  boxes, more* (Grey Radar and BZ1 Radar pick the Ctrl+. radar styles, their
  colours at once; NO CHAT and NO CHAT&STATS the objective box and
  scoreboard switches; Crosshair Reticles opens VRV Crosshair; the Vacuum Map
  Pack's maps). `tools\New-ModPreviews.ps1` makes the pictures (BC7 sRGB,
  `Data\Previews`); `extras\FOLDER.md` has every entry of the owner's
  `___vacuum34` folder and where VRV has it. Mirrored UI (made on 2.0.206) is
  T-504's, Ash Protocol's colours T-494's.
- **BZ1 User Interface** (T-496): the first switch on the VRV Extras page,
  vacuum34's BZ1 look for the menus and the HUD (Workshop 3741883483), fixed
  for the 2.0.185 game. `tools\Import-BZui.py` makes `extras\bzui` from the
  published files and the game's 2.0.185 and 2.0.206 files and records what
  became of each in `extras\bzui.tsv`: 464 of 595 as published, 18 merged
  onto 2.0.185's screens (BZui's changes to 2.0.206 onto 2.0.185's own,
  `git merge-file`), 3 fixed, 110 left out (VRV's own screens, the game's own
  files, BZui's spare layouts, and 62 that differ from the game's only in
  comments, 2.0.185's multiplayer game pages among them). The fixes: the base
  panel's lights used 2.0.206's `control.base.health1-3` (F1 stopped the
  game with an Internal exception), now 2.0.185's STATIC Light; the cockpit
  radar's camera settings are 2.0.206's, so 2.0.185 drew a 550 x 550 box over
  a quarter of the screen: its box now gives BZ1's ellipse at the bottom
  left, in HUD units, and the target view (1428 units from the left, off the
  screen at HUD scale 2) sits at the screen's right edge; the key table's
  `KeyName()` lines (2.0.206) answered "Unknown command" and are commented
  out, 2.0.185's playback keys kept. BZui's command panel has its rows at
  fixed places: VRV's own rows (AutoDeploy, Hunt, AutoBuild...) now go onto
  them with BZui's key boxes (`RuntimeData.h` CommandRows; before, the panel
  stopped VRV's whole runtime projection, "unsupported command panel", and
  VRV's rows asked for a control class BZui does not have). Its status panel
  has bars of its own instead of the game's ring: VRV's jet and shield bands
  run straight beside them (`GaugeHud.h` StatusBars), JET under the panel.
  The switch's copies come first in VRV's list, so a small switch's file of
  the same name (a grey icon) takes BZui's place; VRV leaves a name another
  folder of `addon` holds to that folder (no "Duplicate files" box) and
  makes its copies again when those folders change. Seen in play at 1920 x
  1080 (HUD scale 1, 2 and 3) and 1280 x 720 (1 and 2): BZ1's menus, the
  ellipse radar, the panels, F1 and F7 with VRV's rows, the bands; the
  switch off took the 485 files away. In 2.0.185 the fonts do not follow the
  HUD scale (2.0.206's `CreateFontScaled`): at HUD scale 1 BZui's labels are
  larger than its boxes (Hull and Ammo touch).
- **VRV Extras** (T-497): a new Esc page (VRV Screen > Extras >>) with
  vacuum34's small Workshop mods as switches, each counting from the next
  start: **Less Sound** (477 of the game's sounds silent, 35 replaced),
  **Blackout Background** (the menus' 25 backgrounds black), **Basic
  Cursor** (a plain arrow), the **group icons** (the game's own, Grey, Old,
  Old Grey) and **Horizontal Gauge** (hull and ammo in a bar at the bottom
  centre; VRV's jet and shield bars stay by the corner). As with the
  crosshair packs, VRV puts a switch's copies under the game's names into
  the profile's `addon\VRV Extras` (the choices in `VRV-extras.txt`); the
  game's own takes them away, **Reset to default** sets every switch back.
  The item carries the copies under their own names (`vac34_ex_*`, 6.8 MB)
  with their list, `vrv_extras.txt`, built by `tools\New-Extras.ps1` from the
  published files in `extras\` (`extras\SOURCES.md`, every file's hash).
  Adapted for the 2.0.185 game: Basic Cursor was made for 2.0.206's
  `bzgame_init_cursor.cfg`, which 2.0.185 does not read; VRV draws the
  owner's arrow into each frame of the game's own `cursor.dds` (4 x 4 frames
  of 32 x 32), its tip on that cursor's hotspot. Old Icons' TGAs become DDS
  (the game asks for `icon_<unit>.dds`), their pixels unchanged. Less Sound's
  silent sounds are written by VRV, not carried; its 8-bit ones held 0 in
  every sample, a full offset rather than silence, VRV's hold 128. Not
  offered, with the reasons in `extras\SOURCES.md`: Color Scheme Ash Protocol
  (2.0.206 colour file; its `bzshell.cfg` would replace VRV's menu), Mirrored
  UI (against VRV's boxes and bars); NO CHAT, the radars and the reticles are
  in VRV already. Seen in play: every switch on, the next start showed a
  black main menu with the plain arrow, Old Grey group icons and the gauge's
  numbers at the bottom centre, with the 576 files in place; Reset took them
  all away, and the start after that was the game's own again.
- **Reticles one by one** (T-498): the VRV Crosshair page also offers each
  of vacuum34's 24 reticle mods on its own (Circle, Cross, Dynamic v1,
  Reticles 1 and 2, Incross, Outcross, Plane, Rotated, Static, T-Style, Dot,
  Target and their variants, No reticles): 26 buttons, five a row, and under
  the reticles in the game now the picked set's ten sheets as a preview (the
  DLL shows the picked one), with **Reset to default** for the game's own.
  The game loads its reticles as it starts, so a pick counts from the next
  start, as the page says. Sources: each published sheet's top level as a PNG
  in `crosshair\<set>` (`crosshair\SOURCES.md`, every file's hash), built by
  `tools\New-CrosshairPack.ps1` as the owner's png_to_dds.py does (BC1, no
  mipmaps), BC7 with mipmaps where a sheet has soft edges; *Reticles 1*
  leaves `ir_horn` to the game, as its mod did. The item grows by 39 MB.
  Seen in play: Dot picked, the next start flew with the dot reticle and
  showed its sheets on the page; Reset took VRV's copies away, the start
  after that flew with the stock reticle. The page's button says "Target
  Reticles": the game's string table turned "Target" into "Target:".
- **Crosshair packs** (T-499): a new Esc page, VRV Crosshair (VRV Screen >
  Crosshair >>), picks the reticles of every weapon: the game's own or
  vacuum34's crosshair pack 0.6 (`Crosshair.h` kPACKS). The game loads its
  ten reticles as it starts and keeps them, so the pick counts from the next
  start: VRV puts the pack's copies under the game's names into the
  profile's `addon\VRV Crosshair` (the player's pick in
  `VRV-crosshair.txt`), the game's own takes them away. The page shows the
  ten reticle sheets as the game shows them now and as each pack has them.
  Pack 0.6 is the newest of the owner's sets (`_VACUI\reticles`,
  `reticles_0.6.zip`, the BZ1 User Interface mod's, 14.05.2026); its
  sources are editable PNGs in `crosshair\vac34_crosshair_pack_0.6`, built
  by `tools\New-CrosshairPack.ps1` the way the owner's png_to_dds.py does
  (six files byte for byte the owner's, four BC7 ones pixel for pixel), and
  the item carries them under their own names (`vac34_xh06_*.dds`). Origins
  per file: `crosshair\SOURCES.md`. Seen in play: the pick made the next
  start fly with the pack's reticles, the game's own brought the stock
  ones back.

- **Radar styles** in the HUD layout panel (Ctrl+.), a line under the
  cockpit radar's Red, Green and Blue (`HudTuner.h` kSTYLES, T-500):
  Standard, Grey, BZ1, Gold, Red, Cyan and Ice. A style sets the radar's
  line colour at once, kept as the player's colours in `VRV-hud.txt`, and
  its rim (the ring with N E S W) from the next start of the game: the game
  loads `ihrad00.dds` as it starts and keeps it (a rim put into the
  mission's files changed nothing, the map loaded again neither; seen in
  play), so VRV puts the style's copy into the profile's `addon\VRV Radar`
  as vacuum34's own Grey Radar and BZ1 Radar mods do; Standard and the
  group's Reset take it away. Grey and BZ1 are those mods' rims, the others
  the grey one in their colour (`tools\New-RadarRims.ps1`,
  `radar\SOURCES.md`). Seen in play: Gold, Grey and BZ1 changed the lines
  at once, the next start showed BZ1's rim, Standard brought the game's back.

- Switches for the **objective box** (with the network game's chat box on
  the same spot) and the **scoreboard**, on the Esc menu's VRV Screen page
  and the network game's page, kept in the profile's `VRV-boxes.txt`
  (`HudBoxes.h`, T-501). The game shows both itself at every frame: a box
  deactivated from the DLL was back at the next UI tick, and a control made
  again under its name was not the one the game drew (seen in play). So a
  switch counts from the next start of the game, as the owner's NO CHAT and
  NO CHAT&STATS mods do it: VRV writes into the profile's `addon\VRV Boxes`
  an empty `bzgame_info.cfg` (no objective box) and the game's
  `bzgame_stats.cfg` with the chat list and its Say: line, or the
  scoreboard's 18 parts, at Position(999, 0), Size(1, 1); a switch back on
  removes them. Seen in play: switched off, the next start shows no
  objective box at a new objective and no scoreboard (its parts shown as a
  network game shows them); switched on, both are back after the next start.

- Undeployed recycler vehicles offer **AutoDeploy on command slot 4**. They
  remain mobile at game start until the player requests deployment. The order
  uses native placement at player priority, without repeated transform writes
  that could lift the vehicle and produce an elevated terrain foundation.
  Keyboard and mouse use the same captured selection and native MPI history;
  other units retain their normal Hold command.
- AutoDeploy builds the recycler facing the map middle (the quarter turn
  nearest the direction to the centre of the terrain bounds). A deploying
  recycler takes the quarter-turn pose the engine keeps at +0xa20 of the
  vehicle: its heading at creation, snapped, which neither turning it with
  SetPosition nor driving changes (measured, `VRV_SCENARIO=deploy`). VRV
  sets that pose before the native order. The team's Rotate Buildings (~)
  still adds its quarter turns on top.
- AutoDeploy on 4 closes the command panel and deploys (T-488). Closing the
  panel was fixed first (a captured row 4 keeps the panel's epoch), and then
  the recycler stopped answering: on the turn of the press the engine still
  settles the panel's own order for the selected recycler, and a deploy given
  then was gone at once (command 0 on every later turn, seen in play). The
  order now goes two turns after the press (command 10, CMD_DEPLOY, held) and
  the recycler answers with its own Deploy report (`[CraftClass] user1Msg`,
  "Deploying underway"). Seen in play on vsrnigeria: F1, 4, the panel shut
  and ivrecy_vsr became ibrecy_vsr.
- Row 4 AutoDeploy was missing in the owner's game: the stale local MPI
  candidate overlay (`T419-auto-deploy`, 27.10) in the profile's `addon`
  shadowed the item's `RuntimeRecipes`, `Config\Escape` and `Config\Shell`.
  Removed with `.freebuff\T374-CandidateOverlay.ps1 -Remove`.
- Map Creator works as one page. Its buttons sat in section windows while
  their handlers were one level up, and the shell delivers a button's event
  to its direct parent only, so "Choose a map in Instant Action" did nothing;
  `Test-MainMenu.ps1` now checks every event against the control's parent
  (the old global check passed the bug). The template and setting rows that
  did nothing yet are off the page until the starter templates open real
  maps. General BlackDragon's ten guides and the VSR page are buttons: the
  menu trip opens the page in the Steam overlay (Steam's browser, then the web
  browser, when the overlay is off) and returns to Map Creator
  (`GuideLinks.h`). VRV's pages use their own colour groups, soft text on dark
  plum, instead of the stock white on black.
- Play Presets: slot 2 is **Vacuum Map Pack**, a duel on one of vacuum34's
  ten maps (Map: VRV maps; medium computer, large own force, standard bases,
  VSR plans, medium aces, sniper at start, no respawn). Classic Duel moved to
  slot 3 and the other starter presets down one, to slot 7. A profile saved
  in the old order is moved once at game start (`MigratePresets`, marker
  `vrv.play.layout 2`): the player's slots 3..9 move with their values, the
  PLAY NOW slot follows its preset.
- Every Play Presets slot has its own **map pool**: "Map pool with previews"
  opens Instant Action with a pool panel over its settings. The player picks
  a map in the list (its preview shows as always) and adds or removes it,
  empties the pool (every map) or takes vacuum34's ten maps; each change is
  a short menu trip (the shell cannot copy a variable). PLAY NOW draws only
  from the slot's pool, and the Map setting picks within it. Pools live in
  `addon\VRV Menu\vrv_play_pools.txt`; Vacuum Map Pack starts with the ten
  vacuum34 maps.
- Map Creator: **New blank map** starts vacuum34's blank (from his
  _TEMPLATE1, `New-MapTemplates.ps1`): flat 2048 m, the player's scout, and
  every strategy path already placed (edge_path, Player_1, Enemy_11, hold,
  patrol, mine-lay, attack and capture points) to drag into place with
  Shift+F9. The BZN is converted to the 2.0.185 craft layout and names
  VrvPrepare.dll, which hosts the editor for any map but its own startup and
  trip missions: editor cheat on at the start, Ctrl+, for the test cheats,
  what to press on screen.
- Map Creator's Scion scout broke the new map's load ("SAVEGAME CORRUPT AT
  OFFSET 313", morphtank.odf): the blank's craft holds a wingman's saved
  fields, and a Scion scout is a morph tank. The map now starts in an ISDF
  scout and the editor's host puts the player into the Scion scout in its
  first turn (`[VRV] ride` in the map's .inf). The other four crafts are
  wingmen and stay in the .bzn.
- Leaving a map Map Creator opened, or a load that failed, came back to the
  campaign's page (briefing, planet movie) under Map Creator and later under
  the main screen: shell.single.launch selects the campaign page. The
  editor's host resets that page like the preparation does, and the menu's
  return closes the campaign page before it shows VRV's page.
- The mouse wheel zooms the editor's camera, as = and - do. Binding the
  wheel to the game's zoom actions did nothing in the editor (seen in play),
  so while the editor is open in a local game and the game has the focus,
  each notch taps = (up, nearer) or - (down, farther) four times (one tap
  was too slow) through a low-level
  mouse hook in a thread of its own (`EditorWheel.h`); the mission's end
  removes it. Maps made before with VrvPrepare.dll keep = and - only.
- **Ctrl+K** opens the editor in a local game at one press, and closes it.
  Ctrl+E opens it only while the game's editor cheat is on, and that cheat
  is a switch the DLL cannot read, so Ctrl+K sends the editor's command,
  and if the editor is still shut half a second later switches the cheat on
  and asks again; an editor that still does not open gets the cheat back
  as it was (`EditorKey.h`). Plain K stays the game's weapon link; Ctrl+K is
  read only while the game is in front (a browser's search). Ctrl+, then
  Ctrl+E works as before.
- The editor has a **Sun** and a **Light/Fog** tab (right of Shortcuts),
  the settings 2.0.206's editor shows, rebuilt on what the 2.0.185 engine
  has. 185 takes the sun and the fog only as commands, so VRV's sliders move
  variables of its own and the UI timer sends each change
  (`EditorEnvironment.h`, `vrv_editor_env.cfg` from
  `New-EditorEnvironment.ps1`): the sun's place in its day (the engine's
  angle is the hour of the day in the period's hours, so the slider is one
  day in degrees, 90 rises, 180 noon, 270 sets, sent again when the speed
  moves: a fast sun made the slider several days), size in degrees, speed
  in degrees an hour up to 360 (the engine's period of a whole turn is
  360 / speed: a period slider moved the sun ten times faster at one end
  than the other), colour, eight light presets (five set the time of day)
  and the eight sun textures. The sun keeps to one ring: 185 (and 206) have
  no command to tilt it. Light/Fog: ambient (shadow) colour, fog colour, fog
  start and end and the view distance, with eight weather presets. The map's own values cannot be
  read back, so sliders start at VRV's values and nothing changes until one
  moves. 206-only settings (separate colour channels, height and local fog,
  scrolling skies) stay out.
- The editor has a **Weather** tab (under Mirror and Shape), T-453: the rain,
  splat, dome-light, reflection, sprite, star and sky-tiling settings
  2.0.206.10's editor shows and 2.0.185 keeps behind console commands alone.
  The rain's drawn band (near and far distance) and its colour; the ground
  splat colour; the dome's ambient light; the reflection's colour and alpha
  (`chrome.color`, the four numbers 206 sends); a sky sprite's turn, height,
  distance and size; the stars' distance; the sky texture's tiling. Every one
  is an argument count measured in `docs/iface/FUNCTIONS.md` (handler
  `0x6c6a2`), and the same variables-and-UI-timer bridge carries them.
  Settings whose count is not measured stay out (`splat.water.color` shares a
  `!=` guard list; `fog.density` has no measured range), as do the names 185
  does not have at all (`EDITOR_MERGE_NOTES.md`).
- The editor has a **Mirror** and a **Shape** tab (under Sun and Light/Fog).
  2.0.185 has no command or SDK call that writes the ground, so both work on
  the saved map (`EditorTerrain.h`, `EditorTerrainHost.cpp`): the player
  saves, puts the camera over the part to keep and presses; VRV takes the
  newest `<map>.ter` under `<profile>\addon`, checks each point against the
  ground the game stands on (a change made after the save stops it: "Save
  the map first"), keeps the old file as `<map>.ter.vrvundo`, writes the new
  one and asks for the restart, which loads it and closes the editor.
  **Undo** swaps the two back. Mirror: mirror lines (kaleidoscope and
  mandala, 2N wedges) or 2..32 turned copies, the first seam's compass
  direction, ten presets, and which parts to copy (ground, colour,
  textures). The slice under the camera's ground point is the source, and
  the tab says which. The centre lies between the middle points, so halves
  and quarters are exact copies (1,048,576 points of a 2048 m map, none
  differs, 0.8 s); other angles take heights and colours between points and
  each block's textures from one source block. Shape changes the whole map:
  Smooth, Rough + and - (value noise: strength, grain in metres, contrast,
  softness; Keep Mirror keeps the symmetry) and Relief + and - (about the
  mean height). `TerrainFile.h` reads and writes the version 5 file; every
  .ter of the game and its Workshop items reads back byte for byte
  (`Test-Terrain.ps1`).
- **Mirror the objects now** copies the objects at once, no restart
  (`ObjectSymmetry.h`): each object in the camera's slice gets a copy in
  every other slice, turned or mirrored with it (a mirrored copy faces the
  mirrored way and keeps a right-handed frame), as high above the ground as
  the original, on its team; the objects that stood in the other slices go,
  the player's craft stays. A copy that falls off the map or onto the
  original (an object on a mirror line) is not built, and a press builds at
  most 4096. **Undo the objects** removes the copies and builds the removed
  objects again with their labels, until the map restarts. The editor's
  Save keeps the copies (seen in play: saved, restarted, all there). Paths
  and water are not copied.
- **Live brush** on the Mirror tab (`EditorBrush.h`, `EditorBrushHost.cpp`,
  `EngineEditorBrush.h`): while it is on, every touch of the editor's own
  height brush (Paint, Spray, Raise, Blend) is copied into the other slices
  of the tab's symmetry as the player paints. The 2.0.185 editor's height
  page calls its brush through one pointer each frame a mouse button is
  down; VRV calls the brush in that place and then copies the brushed cells
  with the editor's own calls: their old heights into the stroke's undo
  record, the heights, the rebuild of the ground round them and the world's
  refresh. So the copies show at once and the editor's Undo (Ctrl+Z) takes
  them back with the stroke. The slice under the brush's middle is the
  source and its points are never written, so a brush over a seam leaves a
  clean mirror there. Halves, quarters and quarter turns copy point for
  point; other angles take the height between four source points. Each
  slice is one turn or mirror (a 2 x 2 matrix), so planning a touch takes
  0.01 to 0.8 ms off the game, and `Test-Terrain.ps1` checks the plan
  against every point folded the slow way. In play the engine's rebuild is
  the larger part, about 0.18 ms a copy: 4 ms a touch for a 1/16 mandala
  (15 copies). Seen in play (test scenario `editorlive`, duel_map_9, 2048 m):
  one line moved 3021 points on each side, two lines 2227 in each quarter,
  eight lines 8806 in each quarter; every moved point stood as high as its
  mirror (0.000 m), and Undo put every point of the map back. The hook is in
  only while the editor is open with Live brush on.
- **Live brush** also copies the editor's **Color** and **Texture** brushes
  (T-486). Both pages call their brush the same way as Height, through
  their own pointer; VRV hooks all three while Live brush is on. A colour
  copy takes its source point's colour (between four points: channel by
  channel), a texture copy the weight of the stroke's texture layer, and
  each block of 16 cells a texture copy writes takes that layer's tile of
  its source block, as the brush gives its own blocks. The old values go
  into the stroke's own undo record first, so Ctrl+Z takes the copies back.
  The line "Live brush (VRV)" shows under all three pages. Seen in play
  (`editorlive`, `VRV_LIVE_PAGE=colour|texture`, duel_map_9): a magenta
  stroke and a layer 1 tile 7 stroke each moved the same points on both
  sides, every one equal to its mirror (0 of 255), no block with another
  tile than its mirror's, and Undo put them all back. 0.2-0.3 ms a touch.
- Shape's **Smooth** works three times as hard at the same Strength (T-490):
  one press pulls the ground toward its blur three times, so 100 % now
  takes the bumps out instead of only softening them.
- The editor's camera **zooms out without the engine's 500 m stop** (T-503):
  the EDITOR camera's limit load (RVA1155b8) points at VRV's own 32 km while
  the editor is open, and goes back to the stock value at the mission's end.
  Zoom in still stops at 10 m.
- Mirror and Shape restart the map **without the engine's "Are you sure you
  want to restart?"** (T-502): VRV calls the restart the engine itself makes
  when no question is needed (RVA11c3d8, "loading game no prompt"); on
  another engine the question stays.
- **Play Presets** and **MPI NOW Settings** open on a slot again (T-487): the
  page came up empty, and a picked slot showed its FFA rows over the seed
  rows. Checked in the game: radios announce only a click, and showing a
  window shows every window inside it again, so the old keepers never ran.
  A slot's view is now a root window made by a small file per value
  (`Config\Shell\Views`, `New-MainMenu.ps1 PresetViewFiles`): a Map (or
  Session, Who can join) radio runs the file of its value, and showing the
  slot shows that window, whose ActivateSelf hides what the value does not
  use. The values file VRV writes runs the files of the stored values and
  opens the page on the slot it was left on (`PlayRoll.h ViewLines`). Seen in
  play: slot 1 alone on entry, Vacuum Map Pack without FFA rows, FFA Brawl
  changed to Random 1v1 kept that view over a slot switch, Same as last with
  the last map and no pool, and the page came back on that slot after a
  trip; MPI NOW's Own name followed its slot the same way.
- **VRV Hotkeys** (`vrv_escape_keys.cfg`, `Write-EscapeKeys` in
  `New-InstantPages.ps1`): a page of the Esc menu, **Hotkeys >>** in the
  Play page's block next to Jet >>, page 6 of `UnitOrders::EscapeCommand`
  (`script.vrv.escape.openkeys`; it only shows text, so it opens without the
  command transport). The main menu's Options show the same page from
  **Hotkeys >>** under VRV settings (on the Play page's y 306 row, where the
  Esc menu has VRV Orders >>). Each row is a key, what it does and where
  (all games, local games, IA and MPI, network games, editor), from one
  table, `$Hotkeys`; the page is as tall as VRV Orders and the generator
  stops when the rows reach its Back button. `docs/CONTROLS.md` has the
  same table, and `Test-EscapeMenu.ps1` fails when a key is on one and not
  the other. A key VRV adds later gets its row in both (`AGENTS.md`). The
  game passes a control's text through its string table: "All games" came
  out "All Games" and "Special Weapon" "SPECIAL WEAPON:", so the page says
  "All Games" and "Spec. Weapon". Seen in play: a click on Hotkeys >> opens
  the page, << Play goes back.
- **Ctrl+.** shows the **HUD layout** panel in play (`HudTuner.h`,
  `vrv_hud_tuner.cfg` from `New-HudTuner.ps1`): the 31 variables the game
  has for the map radar, the cockpit radar (size, place, colour), the target
  view, the editor radar and the score and timer, each with -100 -10 -1
  -0.1 -0.01 +0.01 +0.1 +1 +10 +100 (whole-number rows have no fractions),
  and a Reset per group to the values the game set at its start. The game
  reads them every frame, so a press shows at once (seen in play: the
  cockpit radar grows, the target view moves); the changed ones stay in
  `VRV-hud.txt` in the profile and come back in every mission. The
  target's hull, shield and ammo bars follow the target view at once: they
  are files a mission's start made for one place and a control cannot
  move, so a third of a second after the view last moved VRV writes their
  files again in a runtime session of their own, mounts it as a stream over
  the mission's (through a file of the mission's own session written again
  at one size, since the engine finds only files its streams indexed) and
  shows the new window in the old one's place (`WorkshopBootstrap.cpp`
  FollowTargetView, 16 to 47 ms; seen in play: moved, reset, loaded, the
  bars always on the view). The mission's end drops that stream before its
  own. **Layout 1 to 3** on the panel's bottom line keep a layout aside:
  Save keeps every value as it is now (`VRV-hud-1.txt` ...), Load sets them
  all again. The arrows pick a button (it lights), Enter presses it (held:
  again), Backspace resets its group. In play the game's interface takes no
  clicks and its cursor comes only with the Esc menu, whose pause draws no
  HUD, so the panel brings a cursor of its own (`HudCursor.h`): the game
  reads the mouse as raw input, which a low-level hook does not stop (the
  craft still turned), so while the panel shows the game's raw mouse
  registration is off and comes back as it was when the panel hides or the
  mission ends; a hook keeps the mouse's messages from the game, moves the
  Windows cursor inside its window and hands each left click to the button
  under it, and an arrow in a small window that never takes the focus
  follows it (seen in play: the craft kept its heading while the mouse
  moved 600 pixels; +10 and Close worked). The Esc menu hides the panel and
  it comes back after. The panel is 760 x 312 HUD units (1520 x 624 pixels
  at hudScale 2) and fits a 1920 x 1080 screen up to hudScale 2.5. The
  arrow is a window: windowed and borderless show it, exclusive full screen
  may not.
- The HUD panel's and the editor's VRV buttons lay on one another: the
  engine draws a button's border outside its `Size` (Size 26 x 10 with
  BorderSize 3 drew 32 x 16 on a pitch of 27 x 12). The layouts now give the
  frame as drawn and the generators write the Size a border less a side: a
  unit between two steps, two between rows, the editor's tabs and columns
  apart (seen in play). A button's text keeps to its Size, so the steps keep
  24 units for "+0.01". `Test-HudTuner.ps1` and `Test-EditorEnvironment.ps1`
  check the drawn frames apart (the old editor file had 109 pairs too close);
  the test scenario `editorpages` screenshots the four editor tabs.
- A sandbox map saved under a new name in the editor played as a skirmish
  after its restart (bases, a recycler, computers): the new name has no
  .inf, and the game's file list does not see files saved in this game. The
  editor's host now writes `<new name>.inf` with the sandbox mark beside the
  saved map, and the map's .inf is read from `addon` when the file list
  lacks it.
- A new Map Creator map has VRV's jet, shields and HUD: it names Instant.dll,
  which plays a map marked `[VRV] sandbox = 1` in its .inf as a sandbox (the
  core in the director's turn, no computers, no base, no powerups, no end; a
  dead pilot comes back where the player was). Its first turn switches the
  test cheats on, puts the player into the chosen craft and resets the
  campaign page. Maps made before keep VrvPrepare.dll, which only hosts the
  editor.
- Map Creator's crafts drive like VSR's: the first turn puts the player into
  the chosen craft's VSR variant (`ivtank_vsr`, `ivscout_vsr`,
  `fvscout_vsr`, ...: VSR's hover physics, as Instant Action's starting
  craft) when the game has one, else the stock craft. The blank ("New blank
  map") and maps made before do the same with the craft the player sits in.
- Map Creator's worlds fill all 16 tile slots of the editor's Texture tool
  (0 to 15; the empty ones showed white). Each world keeps its own and gets
  the game's world textures of the same look, picked by eye: rend7-10 and
  rendlava for Lava, pluto ice for Ice, toxic moss for Mire, wasteland rock
  and sand for Desert and Mars, and so on.
- Row 4 AutoDeploy still did not appear for an undeployed recycler. VRV
  recognised the main menu only by a visible Go To Nav row, which the
  recycler greys; its own row 3, Deploy, now counts too. VRV.log's
  `Panel rows` line also changes with the selection and the offered roles,
  not only with the drawn rows, so a row that stays off shows why.
- The recycler's AutoDeploy row 4 shows: every added command row is
  deactivated after the runtime UI loads, so its first activation draws it.
  Guide buttons no longer crash (ISteamClient::GetISteamUtils takes the pipe
  and the version only). Trips back to Map Creator and the pool editor wait
  for the engine's own main-screen switch. Map Creator no longer sends the
  editor cheat (a switch); a map opened from it tells the player Ctrl+, then
  Ctrl+E.
- Map Creator **Start a map** makes a new map of the player's own: size
  (1024 to 4096 m), ground height, world (the textures, light and music of
  eight stock worlds) and craft, or one of five quick starts (Duel 1v1, Big
  strategy, Ice field, Lava arena, Moon base), plus a name. The menu trip
  (`vrv.play.trip 11`, `MapCreator.h`) writes the BZN, TRN and INF to
  `addon\VRV Maps\<name>` (a taken name gets a number) and opens the map at
  once with the test cheats on in the first turn, so Ctrl+E opens the editor.
  The map carries flat ground of its own (`.ter` version 5: the blank's flat
  record at the chosen height, bounds in two-metre cells) and the blank's
  `.sky`: without a `.ter` the game made the ground from `[Size]` and then
  refused the map (`Unable to load`), and the menu tried it again until the
  player quit. The menu's entry goes back to Map Creator's page five seconds
  after the map starts, so leaving the map (or a map that does not load) ends
  there.
  `Test-MapCreator.ps1` runs it in debug and release and reads every map back
  through `bzn_compat.py`.
- The editor's Object tool lists Hadean and Cerberi units, buildings and
  powerups in the stock Vehicle, Building and PowerUp lists (`Hadean_...`,
  `Cerberi_...`) instead of a VRV panel of its own: the startup projection
  adds them to `bzeditor_object1.cfg` (`ProjectEditorObjects`, data
  `vrv_editor_objects.txt`); without the stock file the editor keeps its own
  lists.
- The editor itself shows VRV's shortcuts: a **Shortcuts** button under its
  top bar (beside the visibility row) and **Alt+K** open Map Creator's hotkey
  guide over the editor, with Close. VRV's `bzeditor_enter.cfg` adds them and
  `bzeditor_exit.cfg` hides them; the game's editor files stay untouched.
- Guide links and the first map-pool trip no longer show the campaign's
  splash and voice: the menu trip mission has its own load picture and stops
  the shell's music before launching. The pool panel lists maps by their
  Instant Action names, only the maps that suit the slot's Map setting (FFA
  or 1v1), and Play Presets hides rows the Map setting does not use.
- Runtime cache collection preserves a running process's mounted files even
  after its mission DLL unloads. Returning through the PLAY NOW preset trip
  no longer deletes cfg files that the engine still has in its file index.
- Defense caches immutable weapon-definition ranges while continuing to read
  each actor's current equipment. Mission initialization and load clear the
  derived cache. Coincident same-class objects use their shared sequence as
  the final scan-order key, preventing peer-local enumeration from choosing
  different registry orders. Native-call budgets and reversed-enumeration
  controls execute the production methods against their failing preimages.
- `EngineBuildQueue` guards the two native production-queue class reads that
  fault when a saved or cancelled build left a null front class. The start path
  hands the invalid queue to the engine's own no-refund cancellation, the
  refund path skips an unknown cost, and a valid queue keeps the original read
  and power-cost path. Install is gated on the public185 image timestamp, size,
  seven instruction signatures and the exact original bytes; `PostRun` restores
  them and logs the cancelled count. `Test-EngineBuildQueue.ps1` runs the guard
  in debug and release, and the stock bytes remain a failing control.
- `PrepareBaseLayout` anchors armory sites to the team's live armory and
  preserves foundations targeted by an active constructor. Refreshing the
  layout no longer moves BaseBuildMinimums away from a completed Scion Dower
  or from an assigned foundation. Other free sites retain clearance checks.
- Hunt formation moves sample local terrain and use bounded contour steering
  with a shared deterministic side, including anchor and firing approaches.
  High ridge prey cannot repeatedly override reachable targets, and the foot
  of a cliff is excluded from OnWall recovery. Save records are unchanged.
- Combat Secure Pools tries existing safe perimeter assignments for every
  leftover unit even when the pool candidate list is nonempty. An allied
  extractor completing a pool triggers objective allocation again. The
  Defend Quiet early return excludes ROLE_SECURE, retaining active patrols
  without changing saved records, Nav priorities or terrain/threat gates.
- `CommandMarker` builds terrain-following 5x7 cell geometry for the local
  selection's F-slot, including 10. `EngineCommandMarker` replaces only the
  reviewed terrain call in public185's command-point renderer, preserves the
  command line, native color and depth flags, and samples a single white texel.
  Mixed/foreign/ungrouped selections and resource failures keep the native
  marker. The hook validates native signatures, preserves register/FP state
  and restores the call at mission end; it changes no synchronized state.
- Map preparation clears its temporary campaign return route in Setup,
  including when native server initialization exits before the first Update.
- Baseless Thug turrets anchor Defend at a living allied recycler/factory,
  after checking owned slots and scanned bases. Allied slots are verified
  against their current owner; hostile bases are excluded.
- Heal All includes allied combat patients and emergency base calls in both
  directions. Baseless medics return to an allied recycler, retaining the
  autonomous return order. Medic modes and patient ownership checks remain.
- Local MPI testing has a Start-Both launcher with candidate/engine parity
  checks and existing-window reuse, preserving window geometry; paired log capture
  includes the last launch record.
- `EngineGroupCapacity` retains native and same-category choices, then permits
  a mixed visible squad when all matching groups are full. Pending builds
  reserve seats; teamplay groups 6–9 remain unavailable to local production.
- `HoverAces::SetSettings` compares normalized values and announces each side
  once, then only changes. The diagnostic flags are absent from save records.
- Paired log evidence and remaining synchronization limits are recorded in
  [MPI_PERFORMANCE_20261026.md](MPI_PERFORMANCE_20261026.md).
- `NativeOrderStream` frames typed requests in inert zero-recipient native
  records, with bounded queues, integrity checks and full-selection reassembly.
- `EngineOrderStream` appends after native input encoding and admits requests
  only from world-zero history replay, using its sender and turn.
- `UnitOrders` applies validated remote selections, team-specific build/pod
  state and replicated selection guards. Shared live rules enter through the
  same stream; Auto Target changes only after its proposal arrives.
- HNTM appends team automation, shared rules and partial native transactions.
  The previous save prefix and HNTL-and-earlier readers retain their layouts.

## VRV 0.3.18: public185 compatibility

- `EngineApi` replaces unavailable imports with native public185 adapters;
  `EngineApiProfile` verifies reviewed instruction boundaries before use.
- `EngineEvents` preserves the complete register/flags/FP context at damage,
  firing, pickup and chat boundaries. Debug and production release fixtures
  execute the adapters, including AL-only pickup results and native stack ABI.
- `DllBase` subscribes optional callbacks on Load as well as InitialSetup.
  Saved-game and network loads forward through the selected native delegate.
- `bzn_compat.py` removes only reviewed newer records, preserves unrelated
  bytes, and binds exact restoration to input/output SHA-256 hashes.
  Workshop packaging converts owned maps; source and subscribed maps stay intact.
- Native hooks, map loads and two-client gameplay retain separate evidence.
- `MapPreparation` and an independently generated empty mission prepare local
  map overlays before any playable object load. `VrvPrepare.dll` preserves
  subscribed source bytes and returns to main menu or native pilot login.
  Native/Python conversion outputs match exactly on the newer dependencies.

## VRV 0.3.17: Adaptive Hunt, Base medics and forward pool coverage

- Hunt defaults to Adaptive; Heal All defaults to Base in controllers,
  preferences, generated menu variables and the Defaults action.
- Defend Pools prioritizes unfortified allied extractors. Live, powered
  towers count by actual weapon reach and terrain visibility; spare mobile
  turrets leave covered pools for unfortified ones unless their pool is under attack.
- Aggressive Secure Pools searches enemy perimeter sectors out to 700 m,
  outside fixed weapon coverage. Posts may watch an exit when terrain hides
  the recycler. Passing combat craft no longer veto initial aggressive dispatch.

## VRV 0.3.17: MPI tactical input, command ABI and perimeter defense

- `UnitOrders` and `PublishedTacticalCommands` reliably synchronize AutoBuild (slot 0)
  and Recycler Auto Service Pod (slot 9) in multiplayer across simulation and
  visual worlds. The pre-dispatch snapshot retains producer identities even after
  native selection changes.
- Deployed Defend turrets retreat to field service trucks or depots when damaged
  and return to their reserved posts once repaired.
- Score calculation rejects unpriced SDK scrap extrema, preventing the
  -2147483647 (`INT_MIN+1`) allied-kill score bug with ODF cache fallback.
- The Betty Off toggle in Instant Action and MPI silences spoken announcements
  and clears queued radio events.
- APC flight orbit and prediction snapshots in MPI synchronize across
  simulation and visual worlds without desync.

## VRV 0.3.17: Heal All defaults to Defend medics

- `HealAll::DefaultSettings` now starts in Defend medics (`MODE_DEFEND`), and
  the Escape page, the shell page defaults (`vrv_shell_options.cfg`) and
  `VrvPreferences` agree with it (`vrv.heal.mode` 1). Service trucks therefore
  keep to the units on Defend, the base and the scavengers until the player
  picks Medics (all combat craft) or Base. Stored profile values and saves
  keep their mode; Medics stays selectable. Fixture: `HealAllTests` (64
  checks, the Medics cases now set their mode explicitly instead of relying
  on the default) and `Test-EscapeMenu.ps1` (775 checks, default 1 on every
  generated page).

## VRV 0.3.17: release-only native keyboard regression

- `CommandHook` tested the whole EAX register after a C++ bool callback.
  Only AL is defined for that result. The actual production observer passed
  the former debug-only fixture yet swallowed native commands with production
  `/O2 /Oy- /MT /D NDEBUG` flags. The bridge now tests AL. The final fixture
  reproduces the broken production observer before the fix and passes 58
  checks per configuration after it, including dirty-upper-EAX false/true
  callbacks. `build.cmd` runs this gate before producing any DLL; the complete
  CI suite retains it. `AGENTS.md` and DEVELOPMENT document the invariant.

## VRV 0.3.17: MPI starting combat shares a battle group

- `SetStartingSquadGroups` now gives MPI mobile combat a common group before
  opening another, respecting ten seats including the player's craft.
  Turrets, service trucks and scavengers remain separate. Both StartKit
  formations use this shared helper. IA starting groups and subsequent
  production keep their existing type preference; visible manual groups are
  never consolidated. `Test-GroupOrders.ps1` executes all of these cases.

## VRV 0.3.17: Aggressive closes the enemy perimeter and is the default

- Aggressive is the default Secure Pools mode (`vrv.orders.securemode`,
  `UnitDefense::m_SecureMode`, the Escape and shell pages). On key 8 the
  turrets no longer visit forward pools: they ring every live enemy base,
  one turret per post, spread evenly all the way around, on a ring just
  outside that base's own guns (`WeaponReach` + 45 m, within 150..320 m).
  Sectors still inside a gun's reach are skipped. Both approach legs avoid
  enemy weapons; small orders fill opposite sectors and later orders keep
  existing reservations. The deployment percentage limits ring and pool
  assignments together, retaining valid deployed ring posts first.
  A post that cannot see the base is dropped, so a turret never blocks nothing,
  and a weapon upgrade that brings the post into the base's reach gives it up.
  The ring is filled first and the pools second: turrets left over after the
  posts go on to pools exactly as Side and Mid do (`StartRingTurrets`,
  `TURRET_RING_MOVING`/`TURRET_RING_ON_STATION`; the job survives a save).
  Fixture: `DefenseTests` (even spread, one per post, ring radius from the
  base's guns, surplus to the pools, a lost base ends the post, Side and Mid
  unchanged).

## VRV 0.3.17: narrow recovery for the reported extreme MPI score

- The 1:57 screenshot shows score -2147483647 (`INT_MIN+1`) for the player
  and its Dogs team total; Dinosaurs is zero. The original writer is still
  unconfirmed. `StratInstant::Execute` repairs only that observed score to
  zero in simulation world 0 and records each occurrence in `VRV.log`.
  Kills and deaths are retained, including legitimate -1 teamkill penalties.
  Other negative scores and kills are preserved regardless of magnitude.
  `Test-MpiRules.ps1` executes the production recovery helper against those
  cases, prediction worlds, repeated occurrences and empty slots.

## VRV 0.3.17: native command input compatibility

- Defend (7) and Secure Pools (8) answer their keys where the engine has no row
  of that number (`UnitOrders::PollTacticalInput`). `mode_select_7/8` reach the
  panel as `PressCommand7/8` only when the engine itself offers that command
  row; hover craft do not, so VRV's own rows were mouse-only while a combat
  group displayed them (T-332). The reader takes the press from Windows
  (`GetAsyncKeyState` through `JetKeyState`) only when the drawn row is VRV's
  own, the engine has no row of that number, the game window is in front, no
  menu is open and the session has tactical input authority. A native row, a
  production slot and a squad member selection keep their digits, and a press
  the engine's own dispatcher already queued is cleared so one press stays one
  order. Fixture: `CommandUiTests` (drawn row, held key, native row, producer,
  joined client).


- The command detour is installed in ordinary sessions again, and it no longer
  takes a command from the engine: the original dispatcher runs for every key.
  Suppressing a key is what left the command menu open and killed Tab, Space
  and the remaining digits (T-327). `VRV_NATIVE_COMMAND_PROBE=0` keeps the
  engine dispatcher untouched for a controlled comparison.
- The dispatch callback is observation only: it compares CRCs computed once
  when the hook is installed and queues a key. A nested `CalcCRC` or a log
  write inside the engine's own dispatch was enough to break the engine's own
  command handling — Tab stopped closing the command panel while the detour
  was installed, and with it every row press stayed open.
- A tactical row reached from the keyboard also closes the command panel: the
  order is given from inside the panel's own dispatch, where its cancel is
  dropped, so world zero repeats the close on the next turn.
- A package must be built with `build.cmd native` (and not `build.cmd release`):
  only the native configuration defines `VRV_DIRECT_SOURCE_MAPS`, which routes
  a new Instant Action to the instant mission. A release-built package started
  Instant Action as the strategy class with no base, i.e. "All players lost
  recyclers and factories" at once.

## VRV 0.3.17: separate combat and support overflow groups

- Automatic starting-force and new-unit grouping keeps exact roles when
  possible, then uses empty groups, then shares only the same combat/support
  category. Existing manual group assignments remain authoritative. Native
  producer reservations use the same category boundary and keep ten-member
  limits. Bomber can use any visible free seat when all groups are occupied;
  constructors and unknown native classes retain their engine allocation rules.

## VRV 0.3.17: local presentation and production options

- Betty HUD/chat text has independent saved IA and MPI switches, both Off by
  default. Live changes use a writable presentation flag without repeatedly
  rewriting native code; audio remains unchanged.
- Player and computer Scrap bonuses default to zero / None. IA player force
  no longer grants hidden bonus income, and native MPI CPU cheat zero also
  disables the legacy bonus/reinforcement income.
- The logger archives the previous complete log before starting a fresh one
  and retains nine timestamped archives plus the current `VRV.log`.
- Recycler and Factory command slot 0 toggles independent cost-based AutoBuild
  using their configured Cap-mode unit choices. The switches default Off and
  persist in the HNTL save tail; older saves load with both Off. Native mission
  routing forwards the keyboard adapter for the selected IA/MPI delegate.

## VRV 0.3.17: native tactical keyboard dispatch

- The engine's command dispatcher stays untouched in ordinary sessions. With
  the detour installed a session lost Tab, Space and the number keys: commands
  could not be issued at all (T-327). `VRV_NATIVE_COMMAND_PROBE=1` is the only
  way to install it, for a controlled diagnostic. Tactical orders reach VRV
  through the command panel rows and the Esc > VRV Orders buttons in every
  case.
- The detour itself no longer takes a key from the engine: it only queues the
  key for world zero and the original dispatcher runs as well, so the command
  menu still closes and the other keys keep their meaning.
- A tactical row press now also closes the command menu. The order is given
  from inside the panel's own dispatch, where its cancel is dropped and the
  menu stayed open; world zero repeats the close on the next turn. Number keys
  stay the engine's: rows 1..N still select squad members.

## VRV 0.3.17: individual squad selection on keys 6–9

- Removed VRV's global digit bindings, which intercepted the native
  `mode_select` input used to choose individual squad members. Keys 6–9 now
  follow the same native selection path as 1–5. Command-panel callbacks and
  VRV tactical buttons retain their Hunt, Defend, Secure Pools and Auto Pod
  adapter. Both installer output and native runtime projection are checked.

## VRV 0.3.17: native wreck model availability

- Native runtime projection checks each wreck's exact scaled `.msh` or its
  bakeable XSI/FBX source in the mounted game streams before replacing the
  craft's death with a VRV wreck. An installed asset pack may carry an ODF
  without the corresponding model; those craft keep the game's crash path.
  Empty or too-small baked meshes are also rejected. Valid scaled models keep
  their original `geometryScale`. This prevents
  missing-geometry errors during MPI preload without copying upstream assets
  into VRV.

## VRV 0.3.17: MPI boarding world guard

- Allied AI pilot boarding changes the pilot's team only in lockstep world 0.
  The prior `PreGetIn` callbacks also changed it in visual worlds 1/2; a
  production callback fixture reproduces the old violation and passes with
  the guard. The local MPI test package logs the next-turn `HasPilot` result
  for the reported disappearing pilot case.

## VRV 0.3.17: MPI wreck resource and crash ownership candidate

- The mounted runtime projection now supplies `vrv_runtime_preload.list`,
  containing every generated wreck and effect carrier. MPI validates the
  complete list before preloading any declared object; kinds absent from
  check lists or current factory menus are covered. Old bundles without the
  manifest retain their existing check/build traversal.
- The session ownership writer explicitly admits that one generated list,
  including cleanup. A real projection-to-session test catches rejection that
  would otherwise cancel the entire VRV runtime mount. Other list files and
  the ownership lease manifest remain rejected as outputs; refusal logs name
  the offending file.
- On BZCC 2.0.206.10, a guarded native death-visual decision suppresses the
  stock crash hull for MPI craft whose VRV wreck metadata/resource exists.
  It preserves other death effects, every register/flag and x87/SSE state;
  the shared cached class byte remains unchanged. IA keeps its old policy.
- Custom wreck creation now rejects repeated death/removal callbacks. The
  mission-local membership set retains large death bursts beyond the previous
  64-entry ring; removal-only deaths still pass through the same creation gate.
- Wreck physics now tracks hulls through creation/removal callbacks, discovers
  loaded hulls on the first update, and reconciles the world once per second.
  On a 20 TPS map without wrecks this reduces whole-world wreck searches from
  20 per second to one; each registered hull still receives physics every turn.
- Executed fixtures cover complete inventory use, malformed/missing names,
  repeated missions and the actual x86 crash branch. Actual duplicate-hull
  and late-loading acceptance still need MPI observation. Wreck motion still
  uses the world-zero contact solver; native prediction parity and the
  separate `vizovx55.fbx` issue remain unfinished.

## VRV 0.3.17: slot-free MPI jet candidate

- MPI Jet uses a per-craft component at native weapon physics. It needs no
  free weapon slot or model hardpoint, including when all five slots are full.
  Old saved VRV JetPacks are muted before weapon physics to prevent a second
  impulse. Ordinary weapons and Special abilities retain their native input.
- On guarded BZCC 2.0.206.10 boundaries, the configured Jet key travels in
  spare bit 0x20 of byte 9 in the native ten-byte input record. Native Jump
  and Special do not trigger Jet. Hardware keys are sampled only at encoding;
  each craft consumes its controller's current-world input history.
- Thrust uses the native own-up impulse operation with the exact physics
  Time supplied to WeaponList, after Generic recomputes its physical flag.
  Prediction snapshots copy the component clock along with the craft; repeated
  copies discard speculative burn/cooldown. Mission Execute mirrors HUD and
  trail state without applying thrust. Shared defaults are 60 thrust, a
  0.6-second held burn and proportional cooldown up to 10 seconds.
- HNTK retains the seven-int Jet record and marks microsecond clocks in its
  existing flags field. Save/join converts handles before restoring them;
  legacy turn clocks remain readable. Local configurable jets keep their path.
- MPI Aces approach their height through the engine's per-object suspension
  altitude, which native physics saves and predicts. The branch writes no
  velocity, position, angular velocity or interpolation endpoints. HVA5 stores
  original altitude/ownership and still reads HVA3/HVA4; takeover and disabling
  Aces restore the original suspension. IA keeps its existing controller.
- Executed fixtures cover occupied slots, proportional clocks, native x86
  input/physics/copy ABIs, tilted thrust, prediction rollback and save transfer.
  Actual MPI smoothness, two-client/late-join acceptance and native Aces still
  require observation in the game. Earlier smooth empty-Special probes do not
  verify this slot-free candidate.

## VRV 0.3.17: Betty notification text

- All five mission DLLs suppress every native Betty HUD/chat text event on
  BZCC 2.0.206.10, including under-attack and destroyed-unit reports.
  The native sound queue, weapon ammunition and AI are unchanged. The filter
  checks the loaded PE build and exact function signatures before patching,
  and restores the entry at mission end. Unknown builds retain stock behavior
  and log that the filter is unavailable.
- The x86 fixture executes the production trampoline, tests every event index
  from -1 through 32, version/signature conflicts, repeated missions and
  restoration. The owner confirmed the rendered fix in a private MPI game on
  2026-10-23; screenshots preserve the messages panel and depleted native jet.

## VRV 0.3.17: MPI journal persistence core

- `MpiIntent.h` can snapshot and atomically restore accepted sequences, future
  command turns and partial/complete/poisoned transactions. The bounded VMJ1
  format contains stable object keys and preserves replay/cancellation state.
  Malformed images leave the existing journal untouched.
- This remains a pure component. Native save-tail integration, synchronized
  transport, live joins and per-team settings/production are still pending;
  existing HNT/DEF records and gameplay input guards are unchanged.

## VRV 0.3.17: legacy source hygiene

- `StratInstant::ObjectSniped` no longer contains an empty allied-snipe branch
  and its stale spawn-kill placeholder. `DeadObject` still owns scoring and
  respawn; the world guard and dispatch are unchanged.
- Spawn-kill comments in Strategy, StratCTF and StratInstant use the actual
  seconds-to-turns convention. Constants and scoring behavior are unchanged.
- The deathmatch animal ODF keeps its historical 16-int string storage and
  save layout. `DllBase::SetWorld` still creates each world instance lazily;
  its comment now states the required callback ordering.

## VRV 0.3.16: network games

- Preload (`WorkshopBootstrap.cpp` `PreloadAssets`, the owner's sole-host
  MPI session of 2026-10-22): a network game loads, before it starts, the
  kinds its asset check list names (`network.session.svar8`, VSR's
  `MPIVSRCheck.odf`/`STVSRCheck.odf`) and their build trees; anything later
  logs "UHOH: MP late-loading" and stalls every machine (the jet's puff,
  the shield's glint, each wreck kind and its blast). After the runtime
  mount a network game walks that list, the session's recyclers (svar5 with
  each race's letter) and their `buildItem`s (`GetCachedODFInfo`), and calls
  `PreloadODF` for each `vrv_wreck_<kind>` there (its blast comes with it)
  and for the effect carriers: `RuntimeFx.h` `ProjectPreloadCarriers` makes
  `vrv_preload_<effect>`, a never-built copy of a wreck whose
  `explosionName` is the effect, since the engine loads an effect only with
  a GameObject naming it. The jets' sounds are `PreloadAudioMessage`d in
  every game.
- `VrvPreferences::StoreMenu` writes the jet keys' names in single quotes
  (`Cmd("vrv.jet.name2 '-'")`, as the game's own cfgs quote text):
  bare, "-" read as a number ("Error : (col 15) Numeric value required");
  `KeyName` drops quotes from names.
- Worlds: the mission DLL's `Update` runs in the lockstep world only (one
  `BuildMission` in an Internet MPI session whose UI events came in worlds
  1 and 2); the game simulates the visual worlds ahead without the DLL's
  changes (the stock deathmatch notes units "pop nastily" on orders given in
  the lockstep world). So the jet's push (`SetVelocity`, world 0) shows as a
  small jump of the player's own craft in a network game; the engine's own
  Jump (`accelJump`) would carry it in every world but makes AI craft jump
  too (left open). PreDamage does come in every world, on that world's
  handles: the visual worlds' shields are now copies of the lockstep
  world's (same 20-bit sequence), dropped every turn and never saved
  (`VisualShieldOf`); before, their entries sat in `m_Shields` and a
  joining player could get one converted onto another craft.
- Determinism with other players: Auto Target (`SetUserTarget`, set on one
  machine alone) runs only while `CanUseTacticalInput()`; HNTI (the orders
  tail) appends every team's Secure Pools mode (`UnitDefense::m_SecureMode`
  was set for the sole host's own team only and not part of the join).
  `Test-MpiRules` checks all four, `Test-Preferences` the quoted names and
  the HNTI/HNTH saves, `Test-RuntimeData` the carriers.

## VRV 0.3.15: the HUD at every HUD scale, VRV's own profile after a restart

- HUD bands made for the HUD scale (`GaugeHud.h`, the owner's shots at 1.0,
  2026-10-22): the jet's and shield's bands were static files from
  `tools/New-JetHud.py`, textures of two pixels a unit, scaled by the game at
  any other scale. The gauge is one shape in HUD units at every scale (the
  1.0 shot's outer edge lies within a pixel of the 2.0 measure scaled about
  the bottom right), so the measure moved into `GaugeHud.h` in units of the
  260 x 120 box, and the mission DLL writes `vrv_jet_hud.cfg`,
  `vrv_shield_hud.cfg` and their 60 textures into the runtime projection for
  `launch.ini` `hudScale`: each segment's control on even units (whole
  pixels at every scale the Options give, 1.0 to 5.0 in steps of 0.5), each
  texture as many pixels as the control, each pixel's alpha the segment's
  share of it (4 x 4 samples). At 2.0 the pixels are those of 0.3.14 (alpha
  within 1). The script, the static files and their package entries are gone.
- Target bars to the pixel (`TargetHud.h`): the view's edges are window
  pixels, the bars were rounded to whole units (half a unit off, 2.5 px at
  5.0). Each segment's control now lies on even units around its pixels and
  its texture is the segment where its pixels are, clear around them
  (`PartDds`, named by size and offset); bars `kTARGET_THICK` units thick in
  whole pixels. `Test-TargetHud` draws every control as the game does at
  every scale and window of its list and reads the textures back pixel by
  pixel: bars exactly on the view's edges, bands exactly 0.75 to 3.75 units
  out from the gauge's edge, their pixels adding up to the outline's area
  around its centre.
- VRV's profile after the game restarts itself (`ProfilePath.h`): a HUD
  scale or other video change in the Options restarts the game in its
  process (`[Main] Entering run code [RESTART]`); from then on `GetOutputPath`
  gave `My Games\Battlezone Combat Commander` while `@mydocsdir` stayed its
  `VRV` folder. VRV.log, the preferences, `addon\VRV Menu` and
  `addon\VRV Splash` went into the main profile, the AI discovery read the
  main profile's addon folder (`missing or oversized resource:
  apgun_500m.odf`, an addon of the owner's) and the runtime projection
  failed: no jet, shield or target HUD. Every VRV configuration appends
  `VRV`, so `vrv::profile::Folder` takes `GetOutputPath`'s `VRV` folder when
  it is not that folder itself and has one; `VrvLog`, `VrvPreferences`,
  `SplashScreen` and `WorkshopBootstrap` use it.
  `RemoveStrayProfileFiles` takes VRV's own files back out of the main
  profile's addon folder (`VRV Menu`, `VRV Splash`, a `LocalPrefs.ini`
  whose first line is VRV's), where every other game showed VRV's splash
  screen and an Options screen without VRV's files.

## VRV 0.3.14 (Jet & Shield Update): jets, shields, target bars, screen colours and main menu settings

- The jet seen and heard (the owner; `UnitOrders::JetTrail`, the lockstep
  world): a burn's start plays its race's sound from the craft
  (`StartAudio3D`, `sound/jet_isdf|scion|hadean|cerberi.wav`, placeholders
  synthesised by `tools/New-JetSounds.py`: soft rising whooshes with bass,
  a jetpack's hiss, an alien breath with a shimmer, a machine spinning up,
  a dark growl), and every other turn of the burn leaves a puff under the
  middle of the hull box (`BuildExplosion`, `Data/Effects/vrv_jet_<race>.odf`:
  a short flash and a little smoke, no damage), so the puffs make a trail.
  The race is the ODF's first letter; the colours follow each race's team
  colour mask and hulls (ISDF orange to blue, Scion gold to green, Hadean
  bronze to a cold blue with a crackle, Cerberi crimson to violet, dark smoke).
- The target's hull bar is a foe's bright red or an ally's bright green
  (`IsAlly`; the owner found the first red dim); an ally's hull sits a bar
  higher, its ammo (`GetAmmo`, the gauge's blue) on the view's edge, the
  owner's sketch). The game lifts these textures' colours as a 2.2 gamma,
  so their channels sit near 0 for pure colours.

- Alt jet (`UnitOrders::PlayerHover`, `JetBoost.h`): Alt
  (`GetAsyncKeyState(VK_MENU)`, local games only, as Ctrl) pressed within
  the start height over `TerrainFindFloor` lights a burn on a hover craft
  the player flies (`CLASS_HOVER`, `CLASS_WINGMAN`, `CLASS_MORPHTANK`, not
  deployed): each turn while Alt is held, at most the burn time, thrust/TPS
  is added to the vertical velocity (`GetVelocity` + `SetVelocity`, never a
  height aimed at or held); gravity and hover springs do the rest. One burn
  per press; the next needs Alt let go and the craft near the ground again.
  The first version held a scripted height every turn and felt wooden.
  A cooldown, counted from a burn's start, holds the next burn back.
  Settings `vrv.jet.on/thrust/burn/ground/cooldown` (1, 30 m/s2, 0.8 s, 4 m,
  3.0 s: about 13 m up) are preferences 43-47 (`JET`; landing, hover aces
  and graphics move up by five) on their own page, VRV Alt Jet
  (`vrv_escape_jet.cfg`, page 5, `script.vrv.escape.openjet`; "Alt Jet >>"
  on the Play page block), in the Esc menu and the main menu; loaded games
  take them from the profile. HUD: `vrv_jet_hud.cfg` and its textures from
  `tools/New-JetHud.py` (run at HUD scale by `EnsureWorkshopRuntimeUi`,
  which sets `vrv.jet.hud`), anchored like the game's StatusPanel. The
  game draws its hull and ammo gauge itself (`HUD/gauge.dds` is a white
  tile), so VRV draws its own band in the gauge's shape, measured in play
  (registered on a shot that also shows an earlier band of known units,
  since window screenshots differ in where the client area sits): ten
  segments just outside the ammo arc's outer edge, split where its
  separators are, dark until the cooldown lights them from the bottom up,
  and "JET <seconds>" / "JET" left of the arc's foot (`UnitOrders::JetHud`,
  only on change). It shows only while the game shows its own gauge
  (`StatusPanel`, also checked by the UI timer while paused): the editor,
  the bunker view and the Esc menu showed it over theirs. The game's Input >
  Control list holds its engine's actions only, so the page binds two jet
  keys of its own, as that list does: `vrv.jet.key1/key2` (Windows key
  codes, Alt and none by default; preferences 48-49, `JET_KEY`). Bind runs
  `script.vrv.jet.bind1/2` (`kJET_BIND_COMMANDS`, made once per session
  behind `script.vrv.jet.ready`); the escape UI timer (`RefreshEscape`,
  also while paused) then takes the next key or mouse button pressed
  (`JetBoost::BindPick` over `GetAsyncKeyState`, `UnitOrders::JetKeys`):
  any key (F13 to F24 too), never the click itself or a key already
  down, never the left mouse button or the Windows keys; left/right
  Shift/Ctrl/Alt bind as Shift/Ctrl/Alt; Esc or leaving the page gives up.
  Clear sets 0. Names (`VrvPreferences::KeyName`, ASCII whatever the
  keyboard layout) show in `vrv.jet.name1/2`, string variables
  `vrv_heal_vars.cfg` makes; the main menu shows them without Bind (no
  mission DLL there). The first chooser (eight fixed keys) bound its
  buttons to `vrv.jet.key`, which no cfg made: opening the page stopped the
  game with "Internal Exception" (`Var [vrv.jet.key] not found`, seen in
  play). `Test-EscapeMenu` now checks that every VRV variable a page binds
  is made by `vrv_heal_vars.cfg`. The page is VRV Jet ("Jet >>"). The
  band's edge is a cubic in the ellipse's angle, measured on two owner
  shots registered on the bands they show (a full-size one below 39
  degrees, a fourfold zoom of the top above): 1.008 of the reference
  ellipse at the bottom, 1.04 at 60-70 degrees, 1.01 at the top; the band
  runs 1.5-7.5 px out from it. A plain ellipse left the tip 3-4 px off the
  arc at the top (seen in play). While the cooldown runs the filled
  segments are a faint yellow (`vrv_jet_dim<N>`), all ten full yellow once
  the jet is ready, so readiness shows at a glance.
- Jets in network games (`UnitOrders::PlayerJets`, was `PlayerHover`): a key
  read from Windows on one machine is no lockstep input, so a network game
  with other players runs every player's jet (`GetPlayerHandle(team)`) in
  the lockstep world only (world 0), fired by the craft's synced controls
  (`GetControls(ship).special`, the game's Special Weapon key; `JetControl`)
  and on one set of rules for everybody (`JetBoost::NetworkRules`: the
  defaults, latched, so a press reported for one turn burns the whole burn
  time). A local game and a sole MPI host keep the player's own rules and
  keys, and take Special Weapon too. Per team: the ship, its burn and
  cooldown (`m_JetShip`, `m_Jets`); the orders tail is HNTF (HNTE, then
  `TransferJets`), so a joining player continues each burn and cooldown;
  `PostLoadTail` converts the ships. VRV.log names a team's first Special
  Weapon press and first burn. To change later: the trigger is
  `JetControl`, the network rules `JetBoost::NetworkRules` (e.g. host lobby
  values), the visual worlds stay untouched (prediction may be added there).
- Wrecks: the ISDF bomber and the hover scout variant (roots `bomber`,
  `aircraft`) were the only craft roots in the installed data without a
  wreck. A craft that dies without the game calling `ObjectKilled` gets its
  wreck from `DeleteObject` (dead: health 0 or less; one per death), and
  VRV.log says once per kind why a dead craft got none, or that one was built.
- The jet's cooldown is the burn's share of a whole one (the owner): held
  for the whole burn, the whole cooldown (the page's value); a tap of a
  quarter of it, a quarter (1 s burn and 30 s cooldown: a quarter second
  waits 7.5 s). It grows while the burn lasts (the HUD's seconds rise, its
  band is empty) and runs once the burn ends, no longer from the burn's
  start. `JetBoost::State` keeps the burn's length and use; the orders tail
  is HNTG (7 ints a jet; HNTF's 5 still load). Network jets are latched:
  each burn is whole, and so is its cooldown.
- Special Weapon fires the jet only on a craft with no special weapon
  fitted (`HasSpecialWeapon`: a weapon in slots 0-4 whose `wpnCategory`,
  through the ODFs it inherits from, is "SPEC": mines, flares, a blink, a
  switch). With one fitted the key is the weapon's alone, and the jet fires
  on the jet keys (local games; a network game has no other synced key for
  it). Remembered per weapon ODF.
- The jet is a thruster under the hull (the owner): a burn adds the thrust
  along the craft's own up (`GetPosition` matrix `up`), not the world's, and
  lights anywhere (`JetBoost::Rules::ground` 0, the page's Start slider
  gone; `vrv.jet.ground` stays in profiles, unused). Off level ground it
  still goes about 13 m up; on a wall, as a hover craft rides it, it pushes
  away from the wall; leaning in the air it speeds the craft the way it
  leans.
- Shields (the owner; `ShieldCore.h`, `UnitOrders::ShieldDamage`,
  `Shields`, `ShieldHud`, `ShieldShimmer`): every craft but a pilot carries
  a shield of 10 % of its hull (`GetMaxHealth`) that takes a hit before the
  hull does; every hit starts a 60 s recharge again, at its end the shield
  is whole. The missions' `PreDamage` (Instant and Strategy02 set
  `WantPreDamage`) passes the damage through; damage a script deals
  (`DAMAGE_TYPE_SCRIPT`) passes untouched. Every world keeps its own shields
  on the same calls, one set of rules for all (`DefaultRules`, no setting
  yet). Craft keep their names (the owner: a percentage in the name would
  read as the hull's).
- The shield seen: the game has no translucent material and no shell
  around a model, so a hit shows `vrv_shieldglint` (no damage; purple
  additive plasma puffs, 0.35 s) on 5 points of the craft's hull box (its
  mesh bounds, `ClassicWreckBox`, turned as the craft is, 0.1 s ahead) each
  time a quarter of the shield goes, on 14 when it breaks or comes back.
  Only the lockstep world builds them, as they are objects. HUD
  (`vrv_shield_hud.cfg`, `New-JetHud.py` `shield()`, on while
  `vrv.shield.hud` is 1 and the game shows `StatusPanel`): the player's
  shield as ten purple segments along the hull gauge's outer green arc
  (measured in 1:1 shots of a 1914 x 1055 client), as thick as the jet's
  band and split where the arc's own separators are (the game splits the
  hull arc as the ammo arc: 90 + the jet's angles), lit from the top down
  (the jet's from the bottom up), dim and filling while a broken one
  recharges. The target's (`GetUserTarget`) hull and shield are bars of 40
  along the game's target camera view (the owner's sketch; a bar under the
  reticle distracted): `TargetHud.h` places the view as the game does from
  `gameprefs.TargetView*` (`IFace_GetFloat`) in the game window's client
  area, and the runtime projection carries `vrv_target_hud.cfg` and its
  plain textures, each segment's own size, at HUD scale
  (`options.graphics.gameuiscale`; loaded unscaled they never showed); the
  runtime session takes `.dds` outputs (a name it refused took the whole
  projection down: no VRV pages, loud radio, no HUD); the hull red
  over the view's top edge, the shield under its bottom edge (a craft's,
  while shields are on).
- The player's shield back whole flashes the screen faintly
  (`vrv.view.shieldflash/time/red/green/blue`, preferences 43-47: 5 %,
  0.3 s, 170 60 255; jets, landing and the rest move up by five), a row on
  Esc > Play > Screen; local games only, as the other flashes.
- The orders tail is HNTH: HNTG followed by the shields hit so far (a
  count, then a handle and recharge, a capacity and points each). HNTG and
  older saves load with every shield whole; handles are converted after a
  load or a join.
- Wreck fire on a point the mesh has (`RuntimeFx.h` `ProjectWreckFire`,
  `MeshHardPoints`, `BurnPoint`; the owner: scavenger wrecks did not burn):
  110 of 478 wrecks had no `hp_` effect point in their ODF and never burned
  (constructors, recyclers, scavengers, Cerberi and FE:R craft), and
  tracked craft burned on a tread's dust point, under the hull where the
  flame was hidden. The wreck's mesh now gives its hard points (length-
  prefixed names, as its materials); a tracked wreck, and any without an
  ODF point, burns on `hp_smoke` (where the craft shows its own damage
  smoke), else `hp_com`, `hp_center`, then any point on the hull, the dust
  point and the cockpit's eye last. Hover wrecks keep their ODF point while
  the mesh has it. `[VrvWreck] burn` carries the craft's burning effect;
  runs before the dark copies rename the mesh. On the installed data: 108
  of the 110 burn now (two have no mesh to read), 149 tracked wrecks burn
  on `hp_smoke` or `hp_com`.
- Hunt off cliff walls (`HuntTactics::Execute`, `OnWall`): a hunter close
  to ground that rises more than 45 degrees over 8 m either way (seen in
  play: Hunt Chaos scouts 48 m up a canyon wall, drawn there by a native
  Attack on a target on the ridge) leaves its target, goes 40 m down the
  way the ground falls, and leaves that target alone (`Member::avoid`) while
  it stands 20 m or more above the hunter's ground; Pick and the near-threat
  check skip it too. Saved in the member block's spare int, converted on a
  load or a join. VRV.log: "on a cliff wall ... goes down".
- Test cheats on Ctrl+, (local games; `UnitOrders::TestCheats` on the
  escape UI timer, keys from Windows): `game.cheat bzbody`, `bztnt`,
  `bzfree`, `bzradar` and `bzeditor` at once, once per press; each is the
  game's own switch, so a second press turns them off. VRV.log and the
  message box say so.
- Build sparks: `mod/Data/Effects/sparker.odf`, VRV's own, found before
  the game's (`BuildSparkConfig` defaults to "sparker"; Hadean and Cerberi
  keep theirs). The game's are faint blue twirl puffs; VRV throws sparks as
  welding does (the owner): `sim_ember`, so they fall and bounce at half
  speed on the ground, slower (6 m/s up, 9 across) and living 4 s
  (`maxCount` 512, the game's own largest), cooling from white-blue to faint
  blue, a `plasma.tga` head and a 0.25 s `draw_trail` streak
  (`segmentTime`); around brighter, shorter puffs and a steady blue
  `draw_light` on the build, after the first Battlezone II. A `sim_spray`
  version (sparks landing on buildings too, `maxCount` 600) was the only
  change in a session where the game hung for good at 100 % of a core;
  the session before, with `sim_ember`, ran through.
- `vrv_watchdog.bat` runs the watchdog in 32-bit PowerShell and writes one
  hang dump (`MiniDumpWriteDump`: threads, stacks, modules) beside VRV.log
  once the game stops responding for 10 s, so a hang can be read after the
  game is closed. It watches VRV.log by size: reading the file while the
  game writes it lost the game's lines.
- Wrecks are named by the craft (Nielk1's advice): `ProjectWrecks` writes
  `[VrvWreck] odf = "vrv_wreck_<odf>"` into each craft ODF it turns the
  crash off for, and `SpawnClassicWreck` builds the wreck that line names
  (`GetODFString`) instead of guessing `vrv_wreck_<cfg>` from the name. A
  craft without the line (one VRV did not project, another mod's) keeps
  the game's own crash; the crash switch and the wreck sit in one file and
  cannot part. A craft that turns its own crash off gets an empty line when
  an ancestor has a wreck, so it inherits none. VRV.log: "has no wreck",
  "names a wreck that is not there".

- `UnitOrders.cpp` `MenuColour` builds the SDK's `0xAARRGGBB` itself.
  `VrvPreferences.h` includes `windows.h` after `ScriptUtils.h`, and
  `wingdi.h` redefines `RGB` as a `COLORREF` (`0x00BBGGRR`, warning C4005):
  the red when hit (255, 0, 0) reached `SetColorFade` as blue, and under
  fire the game's red and VRV's blue alternated (seen in play).
- VRV Screen defaults: hit 5 %, service pods 5 %, every length 0.1 s
  (`VrvPreferences.h`, `NormalizeMenuSliders`, `New-InstantPages.ps1`).
  Profiles are version 3; a version 1/2 profile's untouched 0.3.12 values
  (25 %, 10 %, 0.2 s) take the new ones once.
- First start: the item ships `VRV\Config\LocalPrefs.ini` with
  `MaxColorFade = 0.05`, found ahead of the game's empty one, until VRV
  writes the profile's `addon\LocalPrefs.ini`. `ScreenEffects` reads the
  start limit from the profile's file when it is older than the game, else
  from the one the game finds in its data (`FoundLimit`, `LoadFile`), and
  keeps it for the session's later missions in `vrv.view.startlimit`.
- Main menu Options: the mission DLL writes `addon\VRV Menu\bzshell_option.cfg`,
  the game's options screen with VRV's settings (`RuntimeData.h`
  `ProjectShellOptions`, every VRV line marked `// VRV`, so the file read
  back gives the same text), and `vrv_menu_values.cfg`, the profile's VRV
  settings (`VrvPreferences::StoreMenu`, rewritten by every `Store`). The
  game mounts addon as it starts: the menu has them from the next start.
  `vrv_shell_options.cfg` (`New-InstantPages.ps1` `Write-ShellOptions`) is
  the Esc pages VRV Orders, Heal All and VRV Screen with the cfg switching
  pages itself (no DLL runs there), and a block on the Play page. Opening
  the screen sets `vrv.menu.shown`; the next mission's `UnitOrders` takes the
  valid changes into the profile (`VrvPreferences::AdoptMenu`, not the
  game's input scales or the hover aces, which Instant Action sets per game).

## Unreleased death effects

- `DllBase.cpp` enables AI death callbacks on every `Load`, including new
  Instant Action missions and restored games. Without this, the engine's
  crash was disabled but `ObjectKilled` never created the replacement wreck
  for AI craft. Wrecks have `maxHealth = 0` (indestructible) so blast and
  weapon damage cannot remove them before their four-second lifespan ends.
- `RuntimeFx.h` `ProjectWrecks` (from `WorkshopBootstrap`, after the AI
  projection): every craft whose root class is a hover class and that
  makes a crash gets `vrv_wreck_<odf>.odf`, a `powerup` with its
  `geometryName`/`geometryScale`, `lifeSpan` 4, `explosionName` `xvchxpl`,
  `HitMask` 0, no lift or upright tracking; the craft (projected or not)
  gets `UseVehicleCrashOnDeath = false`. `ClassicWrecks.cpp`, from the
  exported `ObjectKilled` in `DllBase.cpp` (world 0 only): builds the wreck
  at `GetPosition2`, on the dead craft's team and with its orientation,
  `SetVelocity` (the craft's full velocity, 2-4 m/s up, up to 2 m/s
  sideways) and `SetOmega` (1.5-4.5 rad/s per axis) from lockstep random
  numbers. Wrecks enable native `canCollide`/`boxCollide` and preserve the
  craft's inherited `collisionName`, `collisionScale` and `mass` (see the
  [ODF model/collision settings](https://steamcommunity.com/sharedfiles/filedetails/?id=1423355866))
  and `ignoreMissingInf = true` (looking at a wreck printed "attempted to
  use info 'vrv_wreck_....inf' which does not exist").
  Native powerup damping is zero: `UpdateClassicWrecks` applies map gravity
  and resolves the box's 26 corner, edge and face points against the
  terrain plane under each point. Every point that would reach the ground
  this tick gets an accumulated normal impulse (bounce 0.3 above 1.5 m/s
  plus two ticks of gravity, otherwise rest) and Coulomb friction (0.55),
  through the unit-mass box inertia about the box centre (the engine moves
  the model origin; its velocity is converted to and from the centre's).
  The box is lifted out of the ground and out of where the next engine step
  would turn it in. There is no prescribed rolling spin. `GetOmega`/
  `SetOmega` hold the spin in model axes and the engine turns opposite to
  the right-hand rule (a positive x spin lifts the front; measured with
  `VRV_SCENARIO=wreck`, `VrvTestHooks.h`); the solver converts. Model
  boxes come from the player's baked DOCB v1 `.msh` root metadata, scaled
  using the collision or visual scale as appropriate (`WreckBox.h`); unknown
  or missing mesh metadata logs and uses a fallback box. This is a DLL box
  contact solver alongside native object collision, not an engine rigid-body
  API. It updates every wreck found in the world, including restored objects;
  engine-owned position, velocity and spin are the entire trajectory state.
  Deathmatch's gravity changes update the wreck controller as well. The
  first three wrecks log their lowest point's height, speed and spin twice
  a second.
- Wreck burning: `ProjectWrecks` gives each wreck `effectHard1`, the craft's
  own first `hp_dust*` effect hard point (else its first `hp_*` one; an
  effect does not render on a non-`hp_` piece such as the model root), and
  `effectName1`, the craft's `damageEffect4` ([CraftClass], then
  [GameObjectClass], `dmgvhcl4` by default; `NULL` burns nothing).
- Wreck end: `explosionName = "vrv_wreckxpl"`, projected by
  `ProjectWreckExplosion` from the player's `xvchxpl.odf` (its particles,
  damage, kick and sound kept; standalone on the stock numbers without it)
  plus, while `particleTypes` has room (16): a fireball (`draw_twirl`), a
  shock ring that always faces the viewer (`draw_sprite`, `ring.tga`, 3 to
  40 m in 0.7 s), a glowing ball (`draw_sphere`, `vsmoke.tga`, 2 to 18 m in
  0.5 s), a dust splash along the ground (`draw_planar`, `splash.tga`, 3 to
  30 m in 1.6 s) and 18 dust puffs thrown out along the ground. The solid
  `draw_wave` rings of the first version looked like flat bands.
- Wreck names: `ProjectWrecks` gives each wreck the craft's inherited
  `unitName` ("Wreck" only for a craft without one). The label's colour is
  the game's own (yellow over a wreck, seen in play); `SpawnClassicWreck`
  logs the wreck's team, the craft's and the perceived one to find why.
- Dark wrecks (`RuntimeFx.h` `ProjectDarkWrecks`, from `WorkshopBootstrap`
  after `ProjectWrecks`): each wreck's `geometryName` becomes a copy of the
  craft's baked mesh whose materials are burnt-out copies of the craft's
  (`DarkMaterial`: [solid] diffuse and ambient x 0.2, specular x 0.25,
  emissive 0, the [texture] emissive and teamColor maps dropped: the team's red stayed bright on a dark wreck). A `.material` is text;
  a DOCB mesh names each material as a 16-bit length (with the terminator),
  the name and a 0 after four bytes that are the same for every name (no
  hash); the header's uint32 at 48 is the length after its 52 bytes, so
  `MeshBytes` cuts LoadFile's terminator exactly. The copies keep the
  names' length (`DarkName`: letters by 13, digits by 5), so the mesh
  differs only in those bytes. Measured on the installed data: 257 of 320
  wrecks, 26 meshes and 75 materials, 10.4 MB of the runtime bundle; FE:R
  and Cerberi meshes keep their look (no `.material` names in them).
- Wreck weight classes (`RuntimeFx.h` `WreckTier`, `WreckWeight`):
  hover roots 1, tracked roots (`assaulttank`, `recyclervehicle`,
  `scavenger`, `service`; the engine's crash is on by default for them)
  2, walkers (`iv_walker`, `fv_walker`, `walker`) 3. A class-2 wreck
  carries `[VrvWreck] tier = 2`, lives 4.5 s and ends in `vrv_wreckxpl2`
  (effects x1.5 in size and count, x1.15 in length, damage and its radius
  x1.5, kick x1.3). `SpawnClassicWreck` throws it 3-5 m/s higher and 3 m/s
  on, and turns its top over (3-4.5 rad/s) toward where it drove, or onto
  a side when it moved slower than 3 m/s. Walkers make no wreck: they keep
  their death animation, and their `explosionName` becomes `vrv_walkerxpl`,
  the vehicle death (`xvehxpl.odf`) with VRV's effects x2.2, a light flash
  (`draw_light`, the stock craft death's), damage x2.5 in twice the radius
  and kick x1.6. On the installed data: 303 hover and 149 tracked wrecks,
  18 walkers.
- Wrecks do not stand on end (`MoveWreck`): a box whose longest half-extent
  is over 1.3 times the next one, on the ground with that axis within 35
  degrees of upright, gets 6 rad/s per second of spin tipping its top
  toward where it leans (seen in play: Scion wrecks stood like stakes).
  Deterministic, from the pose only.
- Secure Pools turrets (`UnitDefense::StartSecureTurrets`): a pool where
  `SecureStation` finds no place is left out for the rest of the order and
  the turret tries the next pool (`blocked`); before, it took Defend (or
  Defend Pools) at once and the next turret chose the same pool, so with
  Aggressive none went anywhere (seen in play). Aggressive `SecureStation`
  watches the nearest enemy base or gun from its reach edge only within
  `kOBSERVE_RANGE` (450 m) of the pool: a far one behind hills failed every
  place's `TerrainView`. Two `DefenseTests` scenarios (a ridge before a far
  base; a pool whose gun is behind a ridge) fail without either change.
- Craft deaths: `ProjectDeathExplosion` also adds `vrvsplash`, a dust
  splash over the ground (`draw_planar`, `splash.tga`, 2 to 20 m in 1.4 s),
  while `particleTypes` has room; a death explosion projected before it
  gets only the splash.
- Distant rumble: the exported `DeleteObject` passes every object to
  `NoteClassicWreckGone`; a wreck 120-1400 m from `GetCameraPosition`
  queues `vrv_far_boom1/2.wav` (VRV's own, `tools/New-DistantBoom.py`:
  falling low thump and rolling rumble, duller as it goes) at
  distance / 343 m/s, volume 0.35 down to 0.05, rate 44100 down to 82 %,
  panned by side; `UpdateClassicWrecks` plays it (`StartAudio2D2`, the SFX
  slider; at most one per 0.25 s). Local sound only, world 0, never saved.
- `Taunts.cpp` `InitTaunts` applies the Talkative AI preference
  (`VrvPreferences::ApplyTaunts`) before any taunt: the game-start taunt ran
  on the first `Execute`, before `UnitOrders` applied the profile, with the
  game's own `options.play.taunts` on by default.
- VRV Screen (`vrv_escape_screen.cfg`, `New-InstantPages.ps1`
  `Write-EscapeScreen`, opened by `script.vrv.escape.openscreen` from
  "Screen >>" in the Play page's aces block; `UnitOrders::EscapeCommand`
  page 4, `|VrvEscapeScreen` in every page list, `ProjectEscape`,
  `New-EscapeMenu.ps1`): 15 `vrv.view.*` variables, `VrvPreferences`
  `SCREEN..SCREEN_END` (kept in the profile; loaded and network games take
  them from the profile like the input scales). Defaults, as the owner set
  them in play: hit 25 % for 0.1 s (`vrv.view.hittime`, last in the block),
  service pod 10 % for 0.2 s, ammo pod 0 %; a profile without `hittime`
  gets them for its untouched old ones (hit 100 %, pods 60 %). `UnitOrders::ScreenEffects` (local games, every turn): a health
  drop sets, for this and the next turn, `SetColorFade(0, ln(L / 0.06) /
  length, colour)`, L the limit the game started with, 0 % `(0, 1000, 0)`.
  A jump of a tenth of the ship's health or ammo flashes `SetColorFade(s,
  ln(s / 0.06) / length, pod colour)`. Measured with `VRV_SCENARIO=hitflash`:
  SetColorFade raises the shown colour to at least `ratio`, sets the colour,
  and fades as e^(-rate t); a fast rate in red leaves a cyan after-image.
  The game paints its red where a hit lands, after the DLL's turn: under
  fire it came back every turn and 0 % still showed a red screen (seen in
  play). The strength is therefore the game's own limit, GamePrefs.ini
  `MaxColorFade` (2.0 by default; seconds and, up to 1, opacity), which the
  game reads as it starts from the profile's `addon\LocalPrefs.ini`
  (template in `bz2r_res\config`): `VrvPreferences::StoreLimit` writes the
  strongest of the three strengths / 100 there whenever it changes, while
  the file is VRV's (first line `// VRV: Esc > Play > VRV Screen`);
  `StartLimit` reads the limit of a file older than the game process.
- `RuntimeFx.h` `ProjectDeathFx`, from `WorkshopBootstrap` with the other
  runtime projections: the player's `xcarxpl.odf` and `xvehxpl.odf` (every
  race's `classCraft`/`classVehicle`) get two particle classes while
  `particleTypes` has room (16 at most): `iochnk01`/`iochnk03` meshes on
  `draw_geom` with `sim_chunk`, and `kickVeloc`/`kickOmega` times two. A
  file that already has them is left as it is.

## Unreleased starting force and computer base layout

- `vrv::layout::Candidate` (`BaseLayout.h`): a core building (factory, armory,
  tech, power, service, other) tries 28 spots behind the recycler in 60 m
  steps, ordered by lanes sideways plus steps deeper, before the flanks at
  30 m behind and on the recycler's line. `PrepareBaseLayout` runs every
  10 s and keeps each site 60 m from every building, so each copy of a
  building takes the next spot; the old order spent its rear spots on
  lanes up to 180 m to the side and then used the recycler's line.
- `CpuDirector::BaseFront`: enemy recyclers and factories first, an enemy
  player's craft only when no enemy has either.
- `CpuTactics::RingSite` takes `MaxSwing` (30-degree steps from `Toward`);
  below the whole ring it tries each direction at every radius before the
  next direction. `PlaceFor` keeps buildings that are not towers within
  `kREAR_SWING` (90 degrees) of the side away from the enemy: at home round
  `-V.dir`, in the field away from the enemy's home; towers keep the whole
  ring toward the enemy.
- `UnitOrders::QueueStartingUnit`, called from the start-up sweep of
  `UnitOrders::Execute` (every 3 s while `m_TurnCounter` is within
  `kNEW_UNIT_START_SECONDS`), puts a human team's idle (`CMD_NONE`) combat
  craft, artillery, turrets and service trucks without a Defend or Hunt job
  into the new-unit queue once, so `StartNewUnits` gives them their job.
  It replaces the sweep's direct `CMD_HUNT` for starting trucks. The player,
  scavengers (`ScavAutonomy`) and producers stay out; no saved state is
  added (the queue is already in the orders block).

## Unreleased splash screens, new turrets and computer towers

- `SplashScreen.cpp` (all five DLLs, from the exported `InitialSetup` in
  `DllBase.cpp`): once per DLL load it makes one of the resources
  `vrv_splash01.jpg`.. (read with `LoadFile`, decoded by WIC,
  `WICConvertBitmapSource` to 32bpp RGBA) the BC7 sRGB DDS
  `<profile>\addon\VRV Splash\intro.dds` (texconv's header, one mip) through
  a temporary file and `MoveFileExW`; `intro.txt` keeps the number so the
  next pick differs. The choice uses `std::random_device`, never the
  lockstep random numbers. The BC7 is mode 6 for every block: the colours'
  principal axis (power iteration), 7-bit endpoints with the low bit 1
  (alpha 255), the best of 16 steps for each pixel, up to four least-squares
  refits while the error falls, the first index's top bit cleared by
  swapping the ends. Measured (`Test-SplashScreen.ps1`, texconv as the
  decoder): 41.7 dB against the picture where texconv's own BC7 is 44.0 dB,
  0.2 s for a 1920x1080 picture. As JPEGs 154 splash screens take 43 MB of
  the item; as BC7 DDS they took 2 MB each (320 MB).
  `tools/New-SplashScreens.ps1` makes the resources from `splashscreen\*`
  (1920x1080 on black, JPEG quality 92) and `intro.dds` of the very first
  start with texconv. `splashscreen\SplashScreenN.jpg` are the art at most
  1920x1080, JPEG quality 95 (`splashscreen/SOURCES.md` names each source;
  the originals stay in the ignored `splashscreen/_originals/`).
- `UnitOrders::StartNewUnits`: a new turret starts `m_NewTurrets`
  (`vrv.orders.newturrets`): `StartBaseTurret(h, m_DefendDeepness)`,
  `StartSecureTurrets(team, &h, 1, m_Pool, m_NumPools, m_SecureMode)` or the Hunt
  command (Defend Pools), which also takes a turret the first two refuse.
  `SaveTail` writes tag HNTE: HNTD followed by `m_NewTurrets`.
- `CpuTactics::StartTower`: anchors are the team's pools by distance from
  its home, skipping ones nearer the enemy home, `Harassed` or with
  `HostileCombatNear(..., kTOWER_DANGER)`; the op takes escorts
  (`Candidates(OP_TOWER)`, Easy 1, else `kRIG_ESCORTS`) into `units`.
  `UpdateTower` keeps them 30 m behind the rig (`GoAll`) or on the nearest
  hostile (`AttackAll`); on `ST_MOVE`, more hostiles within `kRIG_DANGER`
  than escorts, or a hurt rig with hostiles near, calls `FailSite`,
  `Release` and a Go To home. A rig killed on an op fails its site too.
- `AiDispatch::Unstick` (each second, every computer craft but turrets, APCs,
  leaders and walkers): no `kUNSTICK_DISTANCE` of progress for
  `kUNSTICK_SECONDS` under a moving command on ground `IsFlatGround` refuses
  hops it toward `SafeGroundNear`; dispatcher roles get `OrderUnit`. It uses
  the leaders' anchor fields, so the APC block layout is unchanged.
- `UnitDefense::TurretGotoIsJobs`: one rule for `IsAutonomousOrder`,
  Secure Pools and `UpdateTurret`; a Go To within `kWAY_OUT_DISTANCE` of the
  turret within `kWAY_OUT_SECONDS` of the job's start is the factory's way
  out, not the player's.
- `MapUtils.h` `GetCachedODFInfo`: `buildItemN` falls back from
  `[FactoryClass]` to `[ConstructionRigClass]`, so `CpuTactics::TowerChoices`
  sees a constructor's towers.

## Unreleased APC Air Raid

- `AiDispatch::MoveApcs`: Hunt on an APC of a team without a plan (a human
  team) marks it `APC_RAID_JOIN`; `StartRaids` forms that turn's joiners of a
  team into squads (pairs when `RaidTargetCount` has a building per pair,
  else threes; up to three craft are one squad) and `RaidNext` sends each
  one through `StartApcAttack`. `PickRaidTarget` scores tiers (seen
  building, heavy or slow unit by `IsHeavyCraft`, any unit, unseen building)
  plus distance (extractors at half) and drops a target other squads hold
  (`RaidClaims`) behind every other choice; ties go by position, not handle.
  `IsVisibleTo` is skipped in a network game.
- A raider moves on when its target dies, sends itself `CMD_GET_RELOAD` when
  empty (repeated every 10 s while it waits), takes off again when refilled,
  and keeps the raid through its own stop, deploy, undeploy and refill;
  the player's Go To, Attack or other orders end it. `OwnsApcOrder` claims
  the refill and take-off.
- `SaveApcs` writes the block count as `MAX_UNITS + 0x52410000` and appends
  `m_ApcRaid`/`m_ApcSquad`; `LoadApcs` still accepts the plain `MAX_UNITS`
  block of older saves.
- `tools/New-AiOverrides.ps1` and `RuntimeAi.h`: APC roots get `canHunt = 1`
  and `modeText11 = "Air Raid"` (optional policy group `Craft.apcorders`).

## Unreleased map-listing fix

- The multiplayer map list is built from BZN files under `missions\multiplayer`
  (strings in `battlezone2.exe`: `\missions\multiplayer`, `\missions\instant`),
  while `New-SkirmishMaps.ps1` wrote only `<map>.inf` there. A map whose
  geometry lives in `Maps\` was therefore described but never listed.
  `tools/Add-MpiMapFiles.ps1` copies each such map beside its description,
  byte for byte, and both `install.ps1` and `tools/Install-LocalMaps.ps1` run
  it; the pack itself is never modified. VSR's own maps were unaffected
  because their BZN files already sit under `missions\multiplayer`.
  `tools/Test-LocalMaps.ps1` now also requires the BZN beside the INF, a
  single `<map>.inf` in the multiplayer subtree and a `[VRV MPI]` description.

## Unreleased defensive-controller fixes

- `HealAll::PlayerOrder`: a player's Go To no longer ends Heal All when it
  happens to be the command Heal All itself gave. `LookBase`'s home leg is
  recognized by its destination beside the team's recycler (within 45 m); a
  Go To anywhere else still ends the job, as does any other non-Hunt order.
  The recycler is also liveness-checked before it can define the home leg.
- `HealAll`: orders Heal All gives are stamped with `m_OrderTurn` (not
  saved). For `(TPS + 1) / 2` turns the engine may still report the previous
  command; `PlayerOrder` and the Hunt-start path ignore that stale command so
  a new job cannot be cancelled at birth and a running job cannot be ended by
  its own queued order. Resets cover dead trucks, job end, `AddObject`,
  `Import`, `LoadTail` and `PostLoadTail`. Save layout is unchanged.
- `HealAll::BaseCalls`, `FindPatients`, `HealTarget`, `LookBase`: recycler,
  factory, armory and enemy base slots are used only while the object is
  around, alive, and owned by the expected team. `HealTarget`'s unit
  fallback now applies `Safety::Check`, so Base mode honors its documented
  rule to leave alone damaged units with an enemy craft or enemy base near
  them.
- `UnitDefense::LiveSlot`: one liveness/ownership check for every engine team
  slot. Applied to `SecurePoolSafe`, `SecureStation`, `RepairSpot`,
  `BuildView`, `StartSecureTurrets`, `StartSecureUnits` and `Defended`, so a
  destroyed building that still answers its slot for a turn cannot anchor a
  station, repair trip or Secure exclusion.
- `UnitDefense::UpdateUnit` (`STATE_STRIKE`): every raider, not only a
  picket, comes home when `V.numBaseFoes > 0`, matching the documented "none
  while the base is attacked" rule. The log names the reason.
- `UnitDefense::AssignStrikes`: the per-target striker count and the raiding
  cap count only this team's non-Secure units from the match-wide registry.
  Another team's raiders or a Secure unit can no longer suppress a raid.
- `UnitDefense::UpdateTurret`: the at-station recovery no longer excludes
  deployed turrets. A deployed turret pushed more than `3 * kSTATION_OK`
  from its accepted place packs up for the Go To by itself and drives back,
  which is what the header documents.
- Tests: `Test-HealAll.ps1` + `tools/tests/HealAllTests.cpp` compile the
  production `HealAll.cpp` against order/world fixtures (player Go To versus
  home leg, handoff window, stale and foreign slot rejection, Base-mode
  safety, patient tiers). `Test-Defense.ps1` extracts `LiveSlot`,
  `AssignStrikes`, `Defended` and `RepairSpot`, and its fixture adds raid
  abort, cross-team raid accounting, deployed-turret recovery and dead-slot
  cases.

## Unreleased APC hold and attack spacing

- `AiDispatch::MoveApcs`: a `CMD_GO` no longer falls through to the native
  process to the end. The craft is flown natively and, within
  `kAPC_HOLD_STOP = 60 m` of the ordered point (one full turn at top speed),
  the mission DLL issues `Stop`, so the engine never begins its landing;
  `APC_HELD` de-duplicates that Stop until the engine reports the change,
  and the ordered point becomes the orbit anchor. The anchor is adopted only
  when the craft is that close, so a station left behind by a replaced order
  is ignored (`APC_HOLD` / `APC_HELD` / `APC_NATIVE` in `m_ApcMode`, plus
  `m_ApcStation`, reset in `Init`, `Load` and `AddUnit`).
- `AiDispatch::StartApcAttack` + `MoveApcs`: an attack is now approach plus
  drop. Each APC computes its own station on a `kAPC_DROP_RADIUS = 55 m` ring
  around the target at `u * kAPC_GOLDEN_ANGLE` (golden angle, so any number
  of APCs spreads evenly), issues `Goto` to it, and issues `Deploy` only
  within `kAPC_DROP_ARRIVE = 12 m` of that station; an APC already on
  station unloads at once. A finished approach off-station re-issues the
  Go To instead of landing where it drifted. A `CMD_ATTACK` handed to an APC
  by the player is converted to the same ring approach.
- `MoveApcs`: a deployed APC that unloaded through `m_ApcDropped` and has no
  soldiers left (`GetAmmo` at or below `kOUT_OF_AMMO`) is sent
  `CMD_UNDEPLOY` once idle, so the craft returns to circling; a deploy the
  player ordered is never undone. The engine lands a craft whose Go To
  finishes, so an APC found deployed in `APC_ATTACK` is recorded as having
  dropped for our attack too, even when the landing beat the DLL's `Deploy`.
  `IsPlayer` still means a craft a human is flying, so such an APC is neither
  moved nor ordered by the DLL.
- Tests: `tools/Test-ApcHover.ps1` extracts `MoveApc`, `StartApcAttack` and
  `MoveApcs` with the orbit constants and the `AiCommand` prototypes, and
  `tools/tests/ApcPatrolTests.cpp` covers the Go To hold point, no repeated
  Stop, the orbit radius, ring spacing above 60 m, station-only unloading,
  dead-target handling, empty APCs, take-off after a drop and player deploys.
  `tools/tests/DefenseTests.cpp` adds the Secure Pools turret-share loop
  (`(fresh * share + 50) / 100`, at least one) and the share clamps.

## VRV 0.3.7 gameplay fixes

- `UnitDefense`: turret Defend finds the base by scanning live friendly
  recycler/factory objects when the engine's team slot is still empty in the
  tick the recycler registers, so the first Defend of a match no longer
  refuses with "no live recycler/factory anchor". An attacked post is
  answered past the 150 m close band: an enemy inside its own weapon range
  of the post (up to 350 m) counts as a threat, the responder follows the
  attacker out to the shooter range instead of turning back at 250 m, and
  the help sweep also covers posts at the base when the base's own foe list
  is empty.
- `UnitDefense`: enemy-base bearings for turret fronts and combat pickets;
  bounded edge_path placement and full terrain approaches; revalidation of
  old patrol goals; accepted Secure mode encoded in the existing saved slot.
- `AiDispatch`: use the shared ground gate for CPU turret destinations and
  recover invalid native/AIP movement orders once per second.
- `UnitOrders`, `VrvPreferences`, menu generation: Auto Pod enabled in new
  games, 25% default repair, independent AutoBuild rows and first-producer
  priority, alternating Cap builds and concurrent native production. HNTA
  appends both selections and next producer; older layouts remain readable.
  Auto Target/scout painting honor active Jammer range and team filters.
- `CpuDirector`, `InstantMission`: native IA colors for opposing mirror
  races, grouped by alliances and restored from saved settings.
- `UnitRadio`: retain native constructor reports instead of synthesizing a
  second construction/upgrade acknowledgement.
- Production behavior covered by defense, automation, settings, command UI,
  and save/handle-conversion fixtures; live engine acceptance remains separate.

## Port to the BZCC SDK

- Headers come from the BZCC install (`#include <ScriptUtils.h>`); include
  paths normalised to `../shared/...`; sources converted to LF.
- ODF name getters return `const char *`, matching the BZCC API
  (`GetPlayerODF`, `MisnExport::GetNextRandomVehicleODF`).
- `DLLBase` ordnance callbacks take `const char *` ODF names, matching the
  BZCC callback typedefs.
- `DLLBase` gained the BZCC-only callbacks `PreDamage`, `PostBulletInit`,
  `PostPickupPowerup` and `ChatMessageSent`. A mission subscribes by setting
  `WantPreDamage` (and so on) in its constructor; nothing is subscribed by
  default, so stock behavior and performance are unchanged.
- Build: MSVC v143, x86, static CRT (`/MT`) so players do not need a newer
  VC++ redistributable, `/fp:precise` for lockstep-safe floating point.

## Replaced template modules

- The starting-vehicles reader is VRV's own `src/shared/StartKit.{h,cpp}`
  (`StartKit::ReadList/Spawn/SpawnInFormation/Save/Load`). Same lobby
  bitmask, placement and save layout (entry count, then 64 bytes per entry).
- The template's unused multiplayer vehicle-list module is removed.

## VRV skirmish engine (Instant.dll)

- Maps without the stock `RecyclerEnemy` path run as a skirmish. FFA maps
  (`ivar3 = 0`) expose up to 14 computers at `Player_2..15` / `Enemy_2..15`,
  one base per team, with `Enemy_` preferred. Ordinary strategy maps retain
  their `Enemy_6..15` layout; multiplayer MPI retains its 10-CPU settings.
- FFA always gives the human commander team 1, so a pilot-mode choice left
  over from an old IA map cannot consume a second team needed by a computer.
- Teams 2-5 can use the selected AIP set's team-6 template when their own
  and generic plan names are missing, so additional computers can use
  their race's selected AI set instead of falling back to stock or getting
  no plan. Existing plans for the actual team retain priority.
- Generated map descriptions select a Computers & Alliances page for the
  actual base count and set `options.instant.float0` to that capacity. All
  unused races are cleared on map selection. Ice Path now exposes all 14
  available computer bases instead of just its five `Enemy_` bases.
- The first ten CPUs retain their race/alliance variables. CPUs 11-14 use
  `options.instant.int4`, `int6`, `int27`, `int31` for races and `int0..3`
  for alliance groups; skills come from the main screen's Difficulty. All
  option indices stay within the engine's 0..31 range, and all 15 side rows
  fit the teams page.
- Fixed: opening Computers & Alliances on an FFA map with 11-14 bases
  aborted the game ("'integer' argument expected (pos 1) but found type
  'floating point'" at `Row11RaceNone`). Race buttons of CPUs 11-14 were
  bound to float variables with `Value(0.0)`; the shell accepts only integer
  button values. Those races now use integer slots; the map capacity and the
  first AIP switch, which only the map `.inf` sets, moved to `float0`/`float1`.
  The unused `.inf` keys `int4` (AI scrap, now Computer Force) and `int27`
  (starting force, now Player Force) are no longer written.
- CPU save arrays now hold 14 slots. Start a new game when upgrading from
  the earlier 10-slot build; its saves use a different mission-state layout.
- The computer teams run in `shared/CpuDirector.cpp` (placement, starting
  forces, alliances, AIP choice, scrap, siege/anti-assault/late-game switches,
  defeat, load/save), so Strategy02 can reuse it for MPI. Victory when all
  hostile computers lost their recycler and factory.
- A skirmish is single player MPI and always plays by the rules of the 1.3
  MPI DLL (`MPInstant.cpp`): AI and player turret/non-turret skills, AI and
  human scrap cheats, the MPI scrap bonus per human and +10 every 2000 turns,
  the bigger MPI starting force and 60 starting scrap, the first AIP switch
  after `float1` seconds (ivar26), and the human starting force from the
  starting list (`string3`, mask from Player Force, as ivar7/svar6). The settings come
  from VRV's option pages (`options.instant.bool1` set by the map `.inf`,
  `int5`, `float1`); without them the map page's Difficulty and Computer
  Force stand in. Stock IA maps keep the 1.3 IA rules.
- The computers' recycler and starting units take the starting variant of the
  human recycler (`[GameObjectClass] startingVariant`, else the name suffix:
  `ivrecy_vsr` gives `fvrecycpu_vsr`, whose VSR AIPs build `_vsr` units).
- Until a computer's recycler has deployed, it is ordered every 5 seconds to
  deploy near where it stands: VSR AIPs load with `IdleAllCraft = true`, which
  cancels any earlier order. The starting units stand 50-120 m away so the
  base has room.
- Sniper (`int28`, as ivar16): the player's starting pilot and respawn pilot
  carry the sniper rifle (`<race>spilo`) or not (`<race>suser_m`); ISDF's when
  the race has none. A human recycler that names its pilots
  (`PilotRespawnWithSniper` / `PilotRespawnWithOutSniper`) is used first.
- Starting units are built as the variant of the human recycler: the
  player's craft (`ivscout_vsr` with `ivrecy_vsr`, VSR's hover physics), the
  human starting units and, on stock IA maps, the computer's. A skirmish started without the shell uses
  `ivrecy_vsr`.
- Alliance groups only apply with two or more computers. A lone computer, or
  computers all grouped with the human, are enemies.
- Computer bases go to spawnpoints 150 m from the human base and each other,
  then 75 m, then 40 m, before the map is declared full.
- From MPI for both rule sets: a siege is also detected at the factory when the
  recycler is gone, the siege ends only once the late plan is taken, and
  anti-assault plans wait for the siege to end. A human recycler building that
  is already on the map skips AIP 0. A missing AIP type is remembered per
  computer instead of being looked up (and logged) every turn.
- VRV's own Instant Action screen (`mod/Data/Config/Shell/bzshell_instant.cfg`,
  generated by `tools/New-InstantPages.ps1`): every setting on one large
  screen, no Extra Options pages. The game's three rows keep their variables
  and get MPI meanings in a skirmish: Difficulty is the computers' AI skill
  (Easy 1, Medium 2, Hard 3), Computer Force their force and scrap cheat
  (Small 1 .. Large 3), Player Force the human starting force from the
  starting list (Small 2 turrets, Medium + 2 scavengers, Large everything,
  VSR's ivar7 3/51/-1); the human side's units play at skill 3. Below the
  races: VSR mode (starting recycler and list), AI plan set (VSR, Boxhead
  Easy/Medium/Hard, Aegeis 4/5, stock), sniper, respawn, your scrap bonus,
  and the races and alliance groups of computers #2..#10. Without choices a
  skirmish plays VSR's plans (`vsr_`) and VSR's starting list. The older
  option pages (`bzshell_instant_xo_VRV*.cfg`) are still written but no
  longer opened.

## VSR AIP extras for computer teams (`shared/AiDispatch.cpp`)

Written from VSR's public changelog (`BEHAVIOR_SPEC.md` section 5); used by
the skirmish and MPI computer teams:

- `[Start] Difficulty = 1..4`: new units get a random weapon per hardpoint and
  a random weapon mask from `<unit>_config.odf` (found by ODF name,
  `classLabel` or `baseName`).
- `[Start] UnitsService = true`: every 10 seconds, with the unit's
  `AIServiceChance`, damaged or empty units go to get repaired or reloaded
  (`CanAIRepair`, `CanAIReload`, `AIRepairHealthRatio` in the unit ODF).
- `[IdleDispatcher] MaxPatrolUnits` / `MaxHuntUnits`: new offensive units
  patrol a `<team>Patrol<n>` path or hunt (random scrap, else the nearest
  enemy) with their `AIPatrolChance` / `AIHuntChance`.
- Turrets idle for 30 seconds move, BZ1 style, to the base, a scrap field or
  near an enemy base.
- ODF-driven, for every team and game mode: `BZCClasslabel = "DLLPatrolship"`,
  `"DLLMinelayer"`, `"DLLHuntUnit"` (patrol `<team>Patrol<n>`, lay mines on
  `<team>MLay<n>`, hunt), `PerceivedTeam`, and `ReplaceOnDeath` /
  `ReplaceTeam` / `ReplaceHeight` (the replacement is built the turn after
  the object is destroyed).
- Portals (`shared/Portals.cpp`): objects with `BZCClasslabel = "portal"`
  move ships and pilots within `PortalTargetRange` to another portal on the
  same channel (own team first, then allied or team 0), with the
  `[TeleportalClass]` options of VSR's changelog: `CanEnter`, `CanExit`,
  `RandomDestination`, `RandomUsesChannels`, `ExitVelocity`,
  `ExitForwardOnly`, `ExitUsesCenter`, `ExitKickAI`, `TeleportFilter`,
  `PortalEffectIn/Out/Vehicle`, full-ammo delay, `channel_<n>` labels,
  `portswitch` objects and `CanTeleport = false`. A traveller that just came
  out waits 3 seconds before another portal takes it.
- Attached objects (`shared/Attachments.cpp`): `AttachedObject1..8` are built
  on the host's team and kept on it every turn at `AttachedOffset<n>` /
  `AttachedRotation<n>`, shown per `AttachedDeployState<n>`, attack the
  host's target (`AttachedIndependent<n>` lets them pick their own) and go
  with the host.
- VSR's base panel gauges: `script.dll.base1hull..base4hull` follow the hull
  of the local side's recycler, factory, armory and comm tower.
- `[IdleDispatcher] MaxEscortUnits` with the unit's `AIEscortChance`: new
  offensive units escort the team's newest constructor, else its recycler.
- `ReplaceExplode = false` (the default): the replacement is built on the
  turn the object is destroyed, and the object is taken away before its
  explosion; `true` keeps the old timing.
- Portals give AI ships the goto to the second tap only when their own order
  led into the entrance (within its range + 25 m).
- Attached objects: independent taps spread over the enemies in range
  (`AttachedCoordinateFire = false`) or share one target (`true`) while the
  host targets nothing.

## VSR world rules (`shared/WorldRules.cpp`, `shared/Carriers.cpp`)

For every team and game mode of Strategy02 and Instant:

- Morph tanks of human teams get the ivar121 order as soon as they are
  built (1 morphed, 2 unmorphed, 3 unlocked).
- Aircraft, APCs and bombers play their `deploy` animation when they deploy
  and undeploy.
- More than 1024 loose scrap pieces: the oldest are removed.
- `DLLAnchor` ordnance drags what it hits (`StickTime`, `accelDrag`,
  `TeamFilter`).
- `BZCClasslabel = "comm"` objects: `BZCloop` / `BZCoff` follow the team's
  power, with the satellite enabled / disabled voice for the local side.
- `BZCundepl<n>` turns base slot n back into its vehicle form.
- Cerberi Demon carriers (`"carrier"`) and their drones (`"drone"`): idle
  drones gather under the carrier, attack in waves of `minAttackForce`, go
  home when their target is gone, are recalled after `droneIdleTime` or
  when no enemy is within `controlRange`, rest beyond `maxDrones`, get
  repaired within `repairRange`, and join another carrier of their team when
  theirs dies (`canSwitchCarrier`).

## VSR ST options in Strategy02.dll

- Sniper (ivar16, VSR values): 2 off, 0 sniper rifle on the starting pilot
  only, 1 also on respawn. A race without its own pilot ODF gets ISDF's.
- ivar50 = 0 with friendly fire on: human players do not hurt their own or
  allied teams (PreDamage).
- ivar117 = 1: the map's loose starting scrap is removed.
- ivar118 > 0: players, recyclers and starting vehicles face the map center
  (`StartKit::Spawn` takes a facing flag).
- ivar120: a respawned pilot cannot be hurt for that many seconds, until
  they get into a ship or fire (PostBulletInit). A new empty ship cannot be
  hurt for as long, until someone gets in.
- The starting and respawn pilot come from the recycler's
  `PilotRespawnWithSniper` / `PilotRespawnWithOutSniper` (vehicle or
  building form) when it names them.
- The recycler stands on the spawn point; the commander starts beside it.
  Starting vehicles take the recycler's variant (`_vsr`) and are placed 5 m
  over the terrain. With ivar118 everything faces the map center in a fixed
  formation: commander 30 m ahead of the recycler, teammates beside the
  commander, starting vehicles in mirrored pairs behind the recycler.
- ivar55 = 0 keeps the 1.3 rule (an allied AI pilot joins the empty ship's
  team); other values let the ship go over to the pilot's team.
- ivar119: a player who rejoins (1 by name, 2 by slot) gets back their ship,
  position, weapons, local ammo, score and respawn protection
  (`shared/PlayerRestore.cpp`).
- `.trn [DLL] FriendlySpawnpointMaxAllyRange`, `FriendlySpawnpointMinEnemyRange`,
  `RandomSpawnpointMinEnemyRange` tune the safe spawnpoint search (also in
  deathmatch01).
- FFA and MPI: team N's base is the map's `Player_N` path when it has one
  (the human side of a teamplay MPI game at `Player_1`).
- Nav beacons placed outside the map are moved back inside.
- Bailing out of a camera pod (comm vehicle) does not cost score.
- MPI says so when the map had no room for every computer.

## VRV AI (own feature, not from VSR)

- `tools/New-AiOverrides.ps1` (run by `install.ps1`) writes patched copies of
  the player's own installed unit ODFs into `VRV\Core\AI`, which the game
  searches before VSR and the stock data. Nothing of VSR or the stock game is
  shipped. Values come from the BZCC ODF documentation; the numbers are
  VRV's own and meant to be tuned after playtests:
  - combat craft (root class wingman, morphtank, walker, assaulttank,
    assaulthover): `canHunt = 1` (the Hunt command in the command panel);
    the plain tank/wingman/scout AI processes become `AttachWingman` (it
    hunts, strafes when hit, turns on whoever shoots it, jumps when it cannot
    hit); `RetargetOnStrafe`, `ClosestEnemyGoodEyes`,
    `SitAttackAllowCounterattack`; strafing instead of standing after a flee
    at every skill, longer strafes, more evasion (random, sight, ordnance)
    and better leading (`omegaScale`, `alphaScale`);
  - scavengers: the Hunt command, labelled "Find Pool";
  - APCs: the stock `emit_contrail2` on both dust hardpoints becomes visible
    in the air (`effectFlags` widened to every flag, from 25 m up and moving),
    so a flying APC leaves a light trail over its hover circle.
- `shared/UnitOrders.cpp`: a scavenger given "Find Pool" drives to the
  nearest free scrap pool (one with no enemy near it first) and deploys on
  it; after 90 s without deploying it tries another pool, up to three.
  Scavengers ordered together each get their own pool.
- Computer teams, from AI_Unit's BZCC Stock Expansion (credit: AI_Unit; see
  `docs/IDEAS_StockExpansion.md`), on idle units so the AIP keeps priority:
  escorts guard assault units first (two each) and go for service when hurt
  or empty; service trucks follow assault units or repair gun towers and the
  main buildings; idle turrets may guard a pool away from enemy bases; idle
  fighters more than 450 m from base return to its edge; APCs fight what is
  near, else circle the spot where they stopped, in the air
  (`AiDispatch::MoveApcs`).
- More of AI_Unit's Stock Expansion AI for every computer team with a plan
  (Instant Action, skirmish, MPI): an idle fighter attacks an enemy within
  200 m, or falls back to its base's edge under 30 % health; an escort that
  guards a building or constructor attacks enemies within 200 m of it.
- AI Commander (AI_Unit's option, off by default; `options.instant.bool3`
  on the Instant Action screen, `network.session.ivar124` in MPI): every
  computer team gets a name and a commander craft of its own, "Cmd. <name>",
  built at its recycler (its base while the recycler is still a vehicle),
  plus one "Lt. <name>" per human player beyond the first. The craft is
  `<race>vcmdr<variant>`: `New-AiOverrides.ps1` writes one per scout and
  VSR variant (`ivcmdr_vsr` inherits `ivscout_vsr`, `cvcmdr` the stock
  Cerberi scout for Stock mode), unitName "Commander", with AI_Unit's
  commander AI settings, so the AIP cannot take it over or send it away.
  A lost commander comes back with its lieutenants two minutes later. The
  commander attacks enemies within 200 m even while busy, with a chat taunt
  from `Taunts_attack.otf` (AI_Unit's, in `mod/Data/Taunts`) when it goes
  for a player, and roams the pools away from enemy bases. Lieutenants
  fight, fall back when hurt, defend the commander one time in four, else
  roam. With the option on, Instant Action's chat taunts (game start, plan
  changes, kills, recyclers) come in computer #1's name instead of
  "Computer Team"; the game start taunt waits until the computers have
  their names. Saves of earlier builds do not load (the AI state grew).
- Service trucks (root class `service`, `serviceh`): the Hunt command,
  labelled "Heal All" (`New-AiOverrides.ps1`). `shared/UnitOrders.cpp`
  turns it into: repair the recycler, factory and armory, then every other
  friendly building, nearest the base first and outward over the map,
  leaving out anything with an enemy craft within 150 m or within 400 m of
  an enemy recycler or factory; with no building to repair, service the
  most damaged unit within 150 m, else drive back to the recycler and look
  again every 5 seconds. Any other order ends the job.
- Reactive Go To (Instant Action, and Strategy02 in a local game): a combat
  craft of the player (not a turret) on a plain Go To that an enemy shoots
  first drops the Go To and attacks that enemy (`GetLastEnemyShot`,
  `GetWhoShotMe`; `shared/UnitOrders.cpp`). Ctrl+Space gives the old
  behaviour, a forced Go To: `tools/New-KeyBindings.ps1` copies the game's
  `bzgame_keys.cfg` into VRV's data at install and binds Ctrl+Space to
  `options.instant.bool31 1` (an unused shell variable; the DLL reads and
  clears it) followed by the usual Space order. The Go To orders units take
  within a second of the key are forced until they end; a new plain Go To
  (a new destination) clears the mark. The first build marked the selected
  units instead, but the game clears the selection with the order, so
  Ctrl+Space marked nothing. Off in network games: the key press is
  local and lockstep needs every machine to give the same orders.
- Reactive Go To for turrets and Go To Nav: the player's turrets on a Go
  To answer the first shooter like combat craft (they were left out), and
  Go To Nav (line 2) counts as a Go To. Go To Nav has the nav as its target
  (`GetCurrentWho`) and its place (`GetCurrentCommandWhere`) follows the
  unit's route, so a new target, not a moved place, is a new order there
  (the first build took every few metres for a new order); after a fight
  the unit goes back to the nav (`Goto(h, nav)`). Go To Nav given with
  Ctrl, either way round (Ctrl+2 then the nav, or 2 then Ctrl with the
  nav's number), is forced. The game's key bindings never see Ctrl with a
  number key (tried `Bind("+ctrl -shift 2")`, `Bind("+ctrl 2")` and
  `Bind("LeftCtrl")`: none ran, while Ctrl+Space does), so in local games
  the DLL reads Ctrl from Windows (`GetAsyncKeyState`, user32) at every
  look: a Go To Nav within 4 s of Ctrl being down is forced, and so are the
  other units of that order within a second. Checked with key presses sent
  to the game: Ctrl+2 then 1, and 2 then Ctrl+1, gave forced Go To Nav
  orders; 2 then 1 a plain one that answered fire. VRV.log: `Go To: unit H
  to (x, z), target T[, forced]` for every new Go To.
- Defend Pools turrets answer fire on the way (`shared/UnitDefense.cpp`):
  a turret on its Go To to its place that an enemy hits
  (`GetLastEnemyShot`, `GetWhoShotMe`) attacks the shooter at once; when the
  shooter is dead or gone, or after 60 s, it goes on to its place. Another
  order of the player in between ends the job. Game state only, so network
  games too. VRV.log: `Defend Pools: turret H shot on its way, attacks E`,
  `... goes on to its place`.
- Reactive Go To drives on: when the fight is over (the enemy is dead, or
  the unit is 250 m from where it turned or has fought 90 s), the unit goes
  back to its Go To; an enemy that hit it meanwhile within 200 m is attacked
  first, so it answers everyone on the way. A player's own order ends it.
  The resume state is not saved, so saves of 0.0.1 keep loading.
- The command panel is the engine's: each command has a fixed line (combat
  craft: 1 Follow Me, 2 Go To Nav, 3 Attack, 4 Hold, 5 Pick Me Up, 6 Hunt,
  9 Bailout, 0 Recycle; the Scion's morph commands on 7 and 8). A DLL can
  only relabel a command (ODF `modeTextN`) and give it a new meaning; it
  cannot add a line or a sub-menu. Local games log each panel layout once
  (`Panel <odf>: 1 ... | 2 ...` in VRV.log, from
  `control.command.item<n>.text`).
- Defend, Shift+4 (`shared/UnitDefense.cpp`): combat craft and artillery
  stop hunting and spread over the team's scavengers. About half guard the
  deployed ones and patrol around them, the other half escort the roaming
  ones (at most two per scavenger); assault tanks, walkers, artillery and
  craft under 24 m/s (velocForward) take the guard posts first, fast hover
  craft the escorts. An attacked post (enemy within 150 m, an enemy inside
  its own weapon range of it up to 350 m, or hit by an enemy within 350 m)
  gets its own guards plus the nearest combat units on any job, a third of
  all; an escort within 200 m helps too, and a post at the base is helped
  this way when the base has no foe of its own. After the fight (enemy
  dead, or 260 m from the post / 250 m from open ground) everyone goes back
  to their post or scavenger. Roles
  and posts are evened out every 4 s with as few moves as possible. A unit
  that is shot answers a shooter within 250 m of it and of what it
  defends. Idle units strike defenseless enemy economy: extractors and
  deployed scavengers first, then scavengers, service trucks and
  constructors, within 300 m of the unit and 450 m of its post, with no
  enemy combat craft, turret or gun tower within 120 m of the target; two
  units per target, back to their post when it is destroyed or their own
  post is attacked. With no scavenger the units patrol the recycler. Any
  other order of the player ends the job. The Hold that Shift+4 also gives
  arrives after Defend has started; a Hold within 3 s of the start is
  replaced by Defend's orders (the first build took it for the player's
  next order and ended every job: "got command 17, job off"). Trigger:
  `Bind("+shift -ctrl 4", "options.instant.bool30 1")`
  (`tools/New-KeyBindings.ps1`); the DLL reads the unused shell variable,
  starts Defend for the local player's selected craft and, for a second,
  for craft that take a Hold order (`CMD_DEFEND` without a target, since
  the game clears the selection with an order). Local games only, like
  Ctrl+Space. The command panel and its slots stay the engine's.
- Tried before: Defend on Pick Me Up (line 5; the operator kept Pick Me
  Up); key 7 and a click on line 7 (a label written into
  `control.command.item7.text` never showed: the engine rewrites the line
  every frame); the Scion's Force Morph and Unlock Morph relabelled
  "Defend" and Force UnMorph as a two-way "Morph/UnMorph" (line 7 still
  morphed the craft first; the operator chose Shift+4 and the stock
  slots).
- Units, scavengers and extractors come from a scan of every object once a
  second: the game does not call `AddObject` for the objects of a loaded
  game, and a rescan in `PostLoad` did not find them either (key 7 found
  "0 selected unit(s)" in a loaded game).
- Defend Pools, slot 6 of turrets: the Hunt command (`canHunt`), labelled
  "Defend Pools". The turrets spread evenly over the team's deployed
  scavengers and extractors (from the scan, not from scrap pool objects:
  the first build found "no deployed pool" next to deployed ones) except
  the one nearest the recycler. Each turret goes to the pool with the least
  defense: friendly turrets and gun towers within 90 m plus turrets on
  their way there (the ordered turrets do not count where they stand), the
  nearest turret-pool pair first, so every pool gets one before any gets
  two and turrets ordered one at a time fill the gaps. The place is 38 m
  from the pool on the side facing the nearest enemy recycler or factory
  (else the nearest enemy craft, else away from the base); turrets at one
  pool fan out at 0, +-35, +-70 ... degrees, skipping places within 15 m of
  a turret or tower. A deployed turret gets a Go To at once (it packs up by
  itself; an undeploy order left it standing deployed), stops at its place
  and deploys by itself (8 s, `timeDeploy`); `Deploy()` works the deploy
  control like a key, so it comes only after 20 s (at 6 s it broke off the
  deploy under way, again and again). VRV.log: `Defend Pools: team N, T
  turret(s), P deployed pool(s), base pool B` and `-> pool ... (defense D)`.
- Defend, second version (`shared/UnitDefense.cpp`): three jobs instead of
  two. Guards patrol the deployed scavengers and extractors more than 220 m
  from the recycler (else the factory); escorts stay with the roaming
  scavengers more than 120 m from it; pickets patrol 300 m out from the
  base on the side facing the nearest enemy recycler or factory, at 0,
  +-40, +-80 ... degrees from that direction, 40 m around their place. The
  pools at the base are left to the base (the first version sent guards
  to the pool next to the recycler). Roaming scavengers, far posts and the
  base each count as one thing to look after; each job gets units in
  proportion (at least one escort with roaming scavengers, one picket with
  a base, at most two escorts per scavenger), and every 4 s units keep
  their job while it keeps its share: escorts lose their slowest, guards
  and pickets their fastest; free units take the job furthest below its
  share, fast ones escort and heavy ones guard first. An enemy within
  350 m of the recycler or factory (or 150 m of a pool at the base) is
  intercepted by two defenders per attacker, pickets first, then the
  nearest others on patrol, at most two thirds of all units; they chase it
  up to 450 m from the base. Raids: an idle unit goes for an enemy
  extractor or deployed scavenger within 600 m of it and 800 m of what it
  looks after (the first version: 300 m and 450 m, so escorts drove past
  deployed scavengers in plain sight); scavengers, service trucks and
  constructors from 300 m as before; escorts only within 300 m of their
  scavenger and while it is not threatened; at most half of all units raid
  at once, none while the base is attacked. Refresh: a unit on its way
  that moved less than 6 m in 12 s gets the next patrol point; an escort
  more than 150 m from its scavenger drives after it, then guards it
  again; a unit below the repair health goes through a service pod within
  400 m with no enemy within 120 m of it, else to the team's (or an
  ally's) service bay (`DLL_TEAM_SLOT_SERVICE`, `CMD_GET_REPAIR`; it drives
  up to the bay when the order ends short of it), and back to its job at
  90 % health or after 60 s. VRV.log: `Defend: unit H intercepts E at the
  base`, `raids <odf>`, `stuck, new patrol point`, `goes for repair`.
- Defend Pools refresh: a turret whose pool's object is gone takes a
  deployed scavenger or extractor at the same spot as its pool (an upgrade
  makes a new object), else does Defend Pools again (`CMD_HUNT`) to another
  pool; a turret pushed off its place drives back.
- The Defend and Defend Pools jobs are saved after the hunt fights
  (`UnitDefense::SaveTail`, tag `DEF1`: the Defend units, then each turret's
  job, pool, place and slot) and resume after loading; the units' roles are
  worked out again.
- Find Pool: a scavenger left without a free pool, or that could not deploy
  on any of its three, scavenges (`CMD_SCAVENGE`) instead of stopping; no
  message ("no free pool found" and "could not deploy on a pool" are gone).
- Scavenger autonomy (`UnitOrders::ScavAutonomy`; local games, human
  teams; Esc > VRV Orders): every 2 s each team sends one scavenger that
  is scavenging or idle, at least 50 % healthy and without a job, to a
  free pool within 350 m with no enemy combat craft, turret or gun tower
  within 150 m and no enemy recycler or factory within 400 m: of all such
  pairs the one with the least distance divided by health. The deploy is a
  Find Pool job; one that fails after 90 s leaves that pool alone for
  120 s and the scavenger scavenges. An idle scavenger (5 s on `CMD_NONE`,
  no job) scavenges; idle again within 20 s, or on Scavenge without moving
  10 m in 30 s, it drives to within 60 m of its recycler and scavenges
  from there every 30 s. Below the repair health it goes for repair like
  a Defend unit, then back to its pool job or to scavenging. Hold, Follow
  and every other order of the player are left alone. VRV.log:
  `Scavenger autonomy: ...`.
- Hunt refresh (local games, human teams): a unit seen on Hunt that the
  game leaves idle for 5 s gets Hunt again (`Hunt: ... stood idle, hunts
  again`); turrets and Defend units excepted.
- Auto Service Pod, Shift+7 (`Bind("+shift -ctrl 7",
  "options.instant.bool23 1")`, local games): switches the local team's
  recycler on and off. Every 5..15 s (Esc > VRV Orders, default 10), with
  the recycler deployed, the scrap for the pod's `scrapCost` and fewer than
  8 service pods within 200 m, the pod is made 45 m in front of the
  recycler (`BuildObject`) and its `scrapCost` taken from the team's scrap.
  The first build gave the recycler `Build(recycler, pod)` and, at the next
  look, `CMD_DONE` (GBD's LUA.md: a recycler or factory starts on the
  CMD_DONE after Build); in play that `CMD_DONE` also reached the units the
  player had selected, and all nine Defend units dropped their job ("got
  command 34"). Now the recycler gets no order and the player's builds go
  on; Defend also takes `CMD_DONE` on a unit as no order. The pod is the
  recycler's build item whose classLabel chain reaches `servicepod`
  (`FindBuildItem`, `ODFHasClassLabel` in `MapUtils.h`: apserv, apserv_vsr).
  VRV.log: `Auto pods: ...`.
- AutoBuild at Cap (`UnitOrders::AutoBuildStep`, local games, the local
  team, once a second; T-50): with the team's scrap at `GetMaxScrap`, the
  chosen producer (`DLL_TEAM_SLOT_RECYCLER` or `_FACTORY`, deployed, idle:
  `IsBusy`, `CMD_NONE`) and its chosen `[FactoryClass] buildItemN` (through
  ODF inheritance; skipped when the item's last classLabel is a building),
  the producer gets `Build(producer, item, 1)` and, at the next look,
  `SetCommand(producer, CMD_DONE, 1)`: it builds the unit itself and pays
  for it, and the unit drives out (a new unit: its job, its group). The
  first build made the unit with `BuildObject` in front of the factory after
  its `buildTime`; in play that looked like a spawn, not a factory build.
  Priority 1, not 0: a `CMD_DONE` at priority 0 reached the units the player
  had selected (auto pods, "got command 34"). A `Build` at priority 1 takes
  the player's selection away (eight selected units before the `Build`,
  none at the `CMD_DONE`), so the auto builds start only while nothing of
  the team is selected (`AnySelected`); test: auto pods stopped while a
  squad was selected for 20 s and went on after Tab. VRV.log: `AutoBuild:
  scrap full (C), factory queues <odf>`, `... builds <odf>`, `... finished
  <odf>`, `... did not start <odf>` (no `IsBusy` within 4 s), and `the
  CMD_DONE reached N selected unit(s)` should it ever happen. Setting
  `bool28`: 0 off, 1..9 the recycler's item, 11..19 the factory's. The page
  has a row of nine buttons per producer with each item's `unitName` under
  it: the DLL writes the names into string variables (recycler `string29,
  30, 31, 4, 9, 11..14`, factory `string20..28`) while the game runs, as it
  stands still in the Esc menu. `string6`, `7` and `10` are left alone:
  workshop item 2319157982 (another mod, its own `BZCInstant.dll`) uses
  `string6`, `7`, `10..14` on its pages and its maps set `string10`. The
  state is saved after the Defend jobs (tag `HNT3`; `HNT2` saves of the T-49
  build load without it). The Esc menu settings live in the session's shell
  variables: a restart of the game brings the defaults back.
- New units driving out of their factory on the game's first Go To start
  their job when they are out (at most 20 s): a Defend started at once
  ended at the next look ("got command 3, job off"); tested with AutoBuild
  tanks, which now keep Defend and intercept at the base.
- Auto Service Pod, second build: the recycler builds the pod itself
  (`Build` and `CMD_DONE` at priority 1, only while it is idle and nothing
  is selected), instead of `BuildObject` in front of it.
- Shift+4 closes the command menu (`IFace_ConsoleCmd("control.command.cancel")`,
  the stock "Close Menu" line) after the DLL has read the selection: the
  game closes it for an order, and Shift+4 is not one to the game.
- Defend units restored from a save take the order they have from the save
  as Defend's own (`orderCmd`, `orderWho`, the Go To's place; Follow counts
  as the escort's Defend2): the first load test ended every job at once
  ("got command 17 / 4 / 3, job off").
- Heal All: another service truck of the side (or an ally) below 75 %
  health within 400 m, safe like any target, comes before the main
  buildings, nearest first; the trucks keep each other going.
- Quiet auto units. Every VRV order to a player's unit goes at priority 0,
  so that the unit stays the player's, and at priority 0 the unit says its
  report (goMsg, attackMsg...) as if the player had ordered it.
  `SetVerbose(h, false)` on the units of a VRV job, the first build, made
  no difference by ear: it only silences priority 1 (GBD's LUA.md, AI
  Orders), and priority 1 takes the unit out of the player's hands. So:
  - every order report (16 `*Msg` keys of `[CraftClass]`, not the
    `select*Msg` lines nor `diedMsg`) of combat craft, turrets, artillery,
    service trucks and scavengers, every race, plays `vrv_quiet.wav`, 50 ms
    of silence that `tools/New-AiOverrides.ps1` writes next to its ODF
    copies (variants that set a report themselves are copied too). The
    game's values go to `[VrvRadio]` of the same copy. Heard in play before:
    "No mercy" / "Target down" on every Hunt and Defend attack (Hunt alone
    gave 145 in one test game), "Repair engaged" (a truck's `otherMsg`),
    "Will be repairing", "On my way". Lines found with faster-whisper on
    the stock `bz2r_en` files;
  - `shared/UnitRadio.cpp` plays the reports back for the local player's
    own orders: `CpuDirector::Execute` calls `BeforeOrders` before and
    `AfterOrders` after the turn's VRV orders; a command (and target, or Go
    To place) that changed in between two turns, on a unit the player had
    selected within 2 s (`IsSelected`), and that is not the player's last
    order coming back by itself (a truck back on Hunt after a Service), is
    the player's: the report for it from `[VrvRadio]` (the game's fallbacks:
    followMeMsg to followMsg, the rest to otherMsg) plays with
    `StartAudio3D(wav, player, AUDIO_CAT_UNIT_DLG)`, one a turn, then that
    unit is quiet for 3 s (the game turns Follow Me into Defend by
    itself); the kill of the target of such an Attack plays `killedMsg`.
    VRV.log: `Radio: unit H (odf) took order C from the player: wav`.
    With "talkative" on, VRV's own orders (the changes during the turn)
    are reported as well, while nothing else plays;
  - unless "talkative" is on (Esc > VRV Orders, `bool27`, default off;
    `UnitOrders::Quiet`, local games), VRV gives fewer orders: Defend
    guards and pickets take their place once instead of patrolling
    (`UnitDefense::SetQuiet`), and idle scavengers at home try to scavenge
    every 120 s instead of 30 s.
- Heal All, second version (`shared/HealAll.cpp`, out of UnitOrders):
  medics. Every 2 s (`kPLAN_SECONDS`, the turn saved per team) a team's
  Heal All trucks are shared out: base calls first (recycler, factory,
  other buildings below their thresholds, or still below 98 % with a truck
  on them), `BaseShare` percent of the trucks, nearest first, spread over
  the calls; the rest over the team's combat craft (`IsHeavyCraft`, moved
  to `MapUtils.h` with `CraftSpeed`: Defend uses the same): one each to the
  heavy craft in the field (away from the recycler, or on Attack or Hunt),
  a second each, one each to the other craft in the field, then the craft
  at the base, then round after round. Within a round the craft with the
  most medics now come first, so that a plan that changes nothing keeps
  every pair; a craft with a medic counts as in the field until it is
  within 180 m of the recycler (the medics swapped at the 300 m edge in
  the first test). Then the trucks keep their craft while it has room,
  the rest take the nearest pairs. A medic looks every second: its craft
  below `PatientPercent` (default 90 %), else a truck of its side below
  75 % within 120 m, else the most hurt craft of its side within 120 m
  (not while its craft is more than 250 m away): `Service`; else `Follow`
  its craft. Trucks with no craft (mode Base, Defend medics with nobody on
  Defend, no army) do the old job (`HealTarget`). A truck that goes back
  to its Hunt by itself when a Service ends keeps its job (the first build
  started the job over every time). Saved with `UnitOrders::SaveTail`,
  tag `HNT4` after the AutoBuild block; a save from before has its trucks
  in UnitOrders' old arrays (`HealAll::Import`, the command it has at the
  first look is taken as Heal All's), which every save still fills
  (`Export`). VRV.log: `Heal All: truck H is medic of <odf> P (heavy,
  field, N medic(s))`, `... answers the base call of <odf> (N %)`,
  `... has no patient, repairs the base`, `Heal All: medic H repairs <odf>
  U (N %)`. Test (dunes save, 10 trucks): 9 trucks over 6 heavy craft, 1
  or 2 each; a later save loaded with the same pairs.
- Heal All's settings, Esc > VRV Orders > Heal All >>
  (`vrv_escape_heal.cfg`): mode (Medics, Defend medics, Base), the base
  call thresholds of the recycler (50 %), factory (30 %) and other
  buildings (0: never), the share of trucks a call takes (50 %), the
  health below which medics repair (90 %). Every `options.instant`
  variable is taken, so the page has variables of its own (`vrv.heal.*`),
  made by `vrv_heal_vars.cfg` (`ConfigureVarSys`, `CreateInteger`,
  `SetIntegerRange`), which the DLL runs with `IFace_Exec` at the start of
  every mission (UnitOrders' constructor, only when the file exists:
  reading a variable that does not exist crashes) and the page runs too.
  Making a variable that is there already does nothing from a cfg file
  (VSR runs its `vsrbasesetup.cfg` the same way every mission); the
  `IFace_Create*` calls of a DLL abort instead. Checked in play: the page
  shows the defaults, a change is in VRV.log (`Orders: changed in the
  menu: Heal All ...`), and survives Esc.
- New units: the job is given when the unit still has the command the game
  gave it when it was built, or none (a new scavenger from the recycler has
  a Go To out of the base, `CMD_GO`; the first build took that for the
  player's order and left it alone). VRV.log: `New unit: <odf> H (command
  C) starts <job>` or `... has command C from the player, left alone`.
- Shift+4 on units already on Defend keeps their job: the Hold that comes
  with it counts as Defend's own again (it ended the job, "got command
  17").
- Instant Action sets the VRV Orders menu link in the constructor as well:
  a loaded game skips `Setup()`, and the first build left the page at the
  profile's zeros ("0%", "0 s") in a loaded game.
- New units (local games, the local team, built 10 s or more after the
  start): 1.5 s after it is built, a unit the player has not ordered yet
  starts its job: scavengers Find Pool, service trucks Heal All, turrets
  Defend Pools (all three the Hunt command), combat craft Defend or Hunt
  (artillery Defend). With stacked groups on it first joins the first group
  of its own type that has room (`SetBestGroup`), not a group of its own.
  VRV.log: `New unit: <odf> H starts <job>`.
- Esc > VRV Orders (`tools/New-InstantPages.ps1` writes
  `vrv_escape_orders.cfg`, `tools/New-EscapeMenu.ps1` runs it): a page of
  its own, the size of the Play page, opened by "VRV Orders >>" in the hover
  aces block and left by "<< Play Options" (the Play page has no free room
  for more rows). Variables: `bool20` scavenger autonomy (0 on, 1 off),
  `bool21` repair health 1..50 %, `bool22` pod interval 5..15 s, `bool24`
  new units (0 Defend, 1 Hunt, 2 Off), `bool25` stacked groups (0 on, 1 off),
  `bool26` = 1 once a game has written them. The defaults (on, 10 %, 10 s,
  Defend, on) are what an untouched profile (zeros) means; `bool26` keeps a
  value the page's ranges clamped before the first game from counting. A
  new game takes the menu's values, a loaded one its own; the menu shows
  the game's values and Instant.dll applies changes once a second. Other
  games (MPI, network) use the defaults. The settings, the autonomy's state,
  the Hunt refresh and the auto pods are saved in the tail (`HNT2`: the
  hunt fights, the `UnitOrders::Tail` block, then `DEF1`); `HNT1` saves
  still load.
- Hunt looks around (`shared/UnitOrders.cpp`, `shared/AiDispatch.cpp`): the
  game's Hunt heads for a target it picked and drove past enemies on the
  way. Every second a fighter on the engine's Hunt (any team, network games
  too) takes the nearest enemy within 250 m that is not its target and is
  closer than 0.6 of the distance to the target (or it has none): an Attack
  at priority 0, then `SetCommand(CMD_HUNT)` when that enemy is gone or the
  unit idles; any other command in between is the player's and stands. The
  unit and the enemy it left Hunt for are saved last in the mission data
  (`UnitOrders::SaveTail`, tag `HNT1`), so a joining player resumes the same
  way. The computers' hunters (`ROLE_HUNT`, Goto to random scrap at priority
  1, which ignores enemies) look around every second the same way and get a
  new hunt order as soon as they idle, not at the next 10 s dispatch.
  VRV.log: `Hunt: team N unit H attacks E on its way (D m)`.
- Hover aces (`shared/HoverAces.cpp`): some scouts, tanks and other hover
  craft (mortar bikes left out, as VSR keeps them out of its hover physics)
  fly like veteran players in a fight. The game's AI never balances a craft
  on its thrust and a DLL cannot steer its controls, so the DLL sets the
  ace's vertical speed every turn while an enemy is within range: it holds a
  height above the ground, bobbing up and down over 5 s, hovers for its air
  time and drops for its rest time; its own AI keeps moving, strafing and
  shooting. Two groups with their own settings: the computers hostile to the
  human side, and the allies (the human side's own craft and its allied
  computers). A craft a player flies (`IsPlayer`) is never lifted, and a
  craft that changes sides (sniped) takes its new side's settings.
  Settings, with their ranges and defaults (`kOPTION`, the same for both):

  | Setting | Range | Default | IA enemy / ally | Multiplayer enemy / ally |
  |---|---|---|---|---|
  | On | off/on | on | `bool4` / `bool12` | `ivar105` / `ivar113` (1 is off) |
  | Chance, % of hover craft | 0-100 | 30 | `bool5` / `bool13` | `ivar106` / `ivar114` |
  | Height, m | 4-40 | 16 | `bool6` / `bool14` | `ivar107` (both) |
  | Bob, +-m | 0-20 | 6 | `bool7` / `bool15` | `ivar108` (both) |
  | Air time, s | 2-60 | 11 | `bool8` / `bool16` | `ivar109` (both) |
  | Rest, s | 0-30 | 4 | `bool9` / `bool17` | `ivar110` (both) |
  | Range, m | 50-500 | 220 | `bool10` / `bool18` | `ivar111` (both) |
  | Lift (fastest climb), m/s | 2-30 | 12 | `bool11` / `bool19` | `ivar112` (both) |

  Instant Action sets them on page 2 (Computers, Alliances & Hover Aces):
  four rows under the alliance groups (enemy, then ally), written by
  `tools/New-InstantPages.ps1`; on the 14-computer page the side rows close
  up to 17 units apart to make room. Presets in the bottom row, beside
  "<< Main Settings", set both groups at once (`Cmd("options.instant.boolN
  v")` per value; the defaults are Flying):

  | Preset | Chance | Height | Bob | Air | Rest | Range | Lift |
  |---|---|---|---|---|---|---|---|
  | Light | 5 % | 10 | 3 | 7 s | 7 s | 180 | 8 |
  | Medium | 12 % | 14 | 5 | 9 s | 5 s | 200 | 10 |
  | Flying | 30 % | 16 | 6 | 11 s | 4 s | 220 | 12 |
  | Vets Around | 60 % | 20 | 7 | 14 s | 3 s | 260 | 14 |

  The in-game Esc menu (Instant Action) has the presets and each side's
  on/off and chance on the Play page, in its empty lower left under "3rd
  person laser sight": `mod/Data/Config/Escape/vrv_escape_aces.cfg` (from
  `New-InstantPages.ps1`) is a window the size of the Play page, run and
  shown with it by the player's own `bzescape.cfg` that
  `tools/New-EscapeMenu.ps1` writes at install (eight lines added: the
  `Exec`, `Activate`/`Deactivate` with the screen, `FadeIn` with the Play tab,
  `FadeOut` with the others, each last in its event so the block is drawn
  over the page; checked in game). The Play page file, which the main
  menu's options screen shares, and the multiplayer `bznopause.cfg` stay
  the game's. At the start and after loading Instant.dll writes the
  settings in force into the menu's variables (`PrimeInstantOptions`), so
  the menu shows them: a game loaded from the main menu or started from the
  command line found them unset (0 %, off) or another game's. It then looks
  once a second (`PollInstantOptions`, skirmish maps, never in a network
  game) and applies each value that changed, within its range, on top of
  the settings in force (VRV.log `Hover aces (side): N value(s) changed in
  the menu`). Checked by clicking the menu in a running game: Vets Around
  gave both sides 60 %, 20 m, 14 s up. The first build looked only with
  `bool1` set, which a loaded game does not have, and took a whole side's
  values, so one changed chance with the rest unset gave the defaults. So that a new
  chance also applies to craft already built, every hover craft of either
  side draws its roll when built (whatever the settings) and is an ace
  while roll * 100 < its side's chance; up to 512 craft, and craft whose
  roll is over both chances cost no engine calls but a once-a-second sweep.
 Every integer slot
  `options.instant.int0..31` is taken, so they use the shell's `bool4..19`
  slots; those are integer variables (the DLL already reads `bool1..3`,
  `bool30`, `bool31` with `IFace_GetInteger`), and the page widens their
  ranges with `SetIntegerRange`. The map `.inf` from
  `tools/New-SkirmishMaps.ps1` sets the defaults when a map is chosen. Maps
  without VRV's pages (`bool1` = 0), and a group with any value out of its
  range, get the defaults: a game started from the command line reads what
  the profile held (seen: chance 0, height under 4). Multiplayer (Strategy02
  MPI) reads the netvars above, 0 = default; only `ivar113`/`114` next to
  the enemy's were free (ivar115-121, 124, 127 are VSR/VRV options, 116, 125
  and 126 FE Remastered's), so the allies share the enemy's other values
  there. No lobby page sets them yet, so network games play with the
  defaults unless the map's `[NetVars]` set them. Network safety: a craft
  becomes an ace when it is built, by one `GetRandomFloat` draw (synced), not
  from its handle, because handles change on load; the settings and the
  aces (handle, rhythm offset, engaged flag) are saved last in the mission
  data (`CpuDirector::SaveTail`, after `PlayerRestore` in Strategy02), so a
  loaded game and a player joining a running game get the same state. The
  tail (tag `HVA3`: handles, rolls, engaged flags) is read only when
  `CpuDirector::m_TailVersion` (the 16th int of the
  AIP base name in VRV 0.0.1, always 0 there) marks it: the first build read
  it from every save, and reading past the end of a 0.0.1 save failed the
  whole load ("SAVEGAME CORRUPT AT OFFSET", "Damaged or invalid save file");
  0.0.1 saves now load without it (checked with a 0.0.1 test save);
  the engaged check and the hover rhythm count from `CpuDirector`'s saved
  turn counter; integer timing only (no `sinf`). A save without this block
  loads with no aces. VRV.log: `Hover aces (enemy|ally):
  <settings>` at the start, `Hover ace (enemy|ally): team N <odf>` and
  `Hover ace: unit H hovers`.
- Fixed before release: the first Ctrl+Space build made a mission command
  with `IFace_CreateCommand`. Interface names outlive the mission, so the
  next mission in the same session aborted the game ("Unable to create
  'vrv.forcegoto' since hash 0xA1FA141F already exists"). No VRV DLL makes
  interface names now (`tools/Test-KeyBindings.ps1` checks the sources).
- Taunts: the "player joined" category reads `Taunts_join.otf`, the name
  BZCC and VSR ship (1.3 looked for `_enter`; bug A15).
- `install.ps1` refuses to run while the game is running: reinstalling
  removes the VRV folder first, which deleted the data junctions under a
  running game and then stopped at its locked DLLs.
- VRV 0.2.5 additions (`shared/UnitOrders.cpp`, `shared/UnitDefense.cpp`,
  `shared/VrvLog.cpp`, `tools/New-KeyBindings.ps1`, `tools/Test-KeyBindings.ps1`,
  `Watch-VrvLog.ps1`, `Stop-WatchVrvLog.ps1`):
  - Secure Pools (`Shift+6`, `UnitOrders::SecureSelected`,
    `UnitDefense::StartSecureTurrets`, `UnitDefense::StartSecureUnits`):
    orders selected combat units and turrets to distribute across empty scrap
    pools and isolated enemy extractors along the map perimeter, routing around
    the center of the map. Resolves BZCC `VAR_BOOL` truncation by binding
    `Shift+6` to separate `options.instant.bool29 1` (`kSECURE_VAR`), avoiding
    overlap with `options.instant.bool30` (`Shift+4` Defend).
  - Queue build hotkey passthrough on producer menus (`Shift+4`, `Shift+6`,
    `Shift+7` in `DefendSelected`, `SecureSelected`, `ToggleAutoPods`): when a
    producer (Recycler, Factory, Armory, Rig) is selected or when no combat
    craft/turrets are selected, the hotkeys check `control.command.itemX.text`
    and forward directly to `control.command.itemX.trigger` without cancelling
    the menu, allowing players to queue 5x Service Trucks (`Shift+6` on
    Recycler), 5x Walkers (`Shift+6` on Factory), 5x Tugs (`Shift+4` on
    Recycler), 5x Rocket Tanks (`Shift+4` on Factory), and 5x Service Pods
    (`Shift+7` on Recycler).
  - Scavenger autonomy strictly respects `CMD_SCAVENGE` (`UnitOrders::ScavAutonomy`):
    scavengers collecting loose scrap under `CMD_SCAVENGE` are never assigned to
    empty scrap pools; pool assignment is limited strictly to idle scavengers
    standing with `CMD_NONE`.
  - Non-exclusive log mirroring and live monitoring (`shared/VrvLog.cpp`,
    `Watch-VrvLog.ps1`, `Stop-WatchVrvLog.ps1`, `Stop-WatchVrvLog.cmd`):
    writes dual output using `_SH_DENYNO`, enabling live tailing via PowerShell
    with `FileShare.ReadWrite` and clean one-click process termination.
- VRV 0.2.2 additions (`shared/UnitOrders.cpp`, `shared/UnitDefense.cpp`,
  `shared/UnitRadio.cpp`, `shared/AiDispatch.cpp`, `shared/MapUtils.h`,
  `tools/New-AiOverrides.ps1`, `tools/New-InstantPages.ps1`):
  - Auto Target (`vrv.orders.autotarget` in `vrv_heal_vars.cfg` and
    `vrv_escape_orders.cfg`, default 0): when on and the local player has no
    live hostile `GetUserTarget`, `UpdateAutoTarget` locks onto the nearest
    visible enemy combat or economy craft within 180 m, weighting targets in
    front of `GetLookFront` and `GetWhoShotMe(player)`.
  - Smart Pick Me Up (`UpdatePickMeUp`, `RestorePreviousOrder`,
    `UnitDefense::RestoreDefendOrder`): when 2+ friendly craft have
    `CMD_RESCUE`, only the single best craft (nearest, preferring combat and
    hover craft with higher health) keeps `CMD_RESCUE`; all others have
    their previous order or job restored immediately.
  - Role-based group stacking and consolidation (`StackIntoSameGroup`,
    `ConsolidateGroups`, `RegisterFighter`): new units join an existing
    group (< 10 units) matching their role (`ROLE_SERVICE`,
    `ROLE_SCAVENGER`, `ROLE_TURRET`) or cleaned ODF name; every 3 s while
    nothing is selected, split pure groups of the same key with combined
    size <= 10 are merged, and all living human-team fighters on the map are
    registered in `m_Fighter` (evicting AI/turret slots if full).
  - AutoBuild prerequisite check, ODF metadata cache and rank fallback
    (`GetCachedODFInfo`, `CanTeamBuildODF`, `ObjectProvidesRequirement`,
    `CleanODFName`): caches ODF inheritance chains, `requireName1..N`,
    `provideName1..N`, `buildItem1..9`, `scrapCost` and building/scout flags
    in memory so prerequisite checks perform zero repeated disk I/O per
    second; when `m_Build.item` is locked by missing tech prerequisites,
    `AutoBuildStep` falls back down `m_Build.item` to `1` and queues the
    highest-rank available combat unit.
  - Scout radar and HUD target painting (`UpdateScoutPaint`, `IsScoutODF`):
    friendly scouts reveal hostile craft and buildings within 450 m via
    `SetVisibleTo` and paint up to one primary target per scout on the radar
    and 3D HUD via `SetObjectiveOn` / `SetObjectiveOff` without touching the
    commander's `SetUserTarget` (`T`).
  - Heavy Hunt approach, line-of-fire unblocking and ammo resupply:
    `iv_walker`, `fv_walker` and `hover` join `$CombatClasses`, and
    `rockettankfriend`/`rockettankenemy` join `$PlainProcesses` in
    `New-AiOverrides.ps1`; `CLASS_ARTILLERY` joins `IsFighterClass`. Heavy
    craft standing on `CMD_HUNT` are picked up after 1 s and approach
    targets beyond 175 m via `Goto` (`SafeGroundNear`) before switching to
    `Attack`. `UnblockLineOfFire` steps a Defend or Hunt attacker 22 m
    laterally for 2 s when an allied craft blocks its line of fire.
    `UnitDefense::UpdateRepair` and `UnitOrders::UpdateHunter` resupply on
    both low health and low ammo (<= 8 %), scanning `CLASS_POWERUP_AMMO` as
    well as service/repair pods within 750 m (unclaimed pods first) and
    approaching the service bay via `SafeGroundNear` within 55 m before
    `CMD_GET_REPAIR`.
  - Terrain safety, starting tower floor placement, raid corridor check and
    loose-scrap zones: `TryBuildingGroundNear` and `GroundNearForODF` place
    starting building towers (`*bspir`: `fbspir_vsr` Gun Spire, `ebspir_vsr`
    Defender) on flat ground at exact `TerrainFindFloor` height (without
    `+kfSPAWN_HEIGHT`, falling back to `*vturr` on steep rings) so they never
    pull a 5 m square terrain plateau out of the ground. `IsFlatGround` and
    `SafeGroundNear` keep patrol points, pickets, escorts, depot approaches
    and AI leaders off steep cliff walls; wedged Defend units get a small
    velocity hop after 7 s (`kSTUCK_DISTANCE` 16 m). `PathDangerous` blocks
    raids whose 165 m corridor passes enemy fighters or gun towers or whose
    target is within 280 m of an enemy base. `UnitDefense::Scan` groups loose
    `CLASS_SCRAP` into 95 m `ScrapZone`s so `ScavAutonomy` and `ScavIdle`
    spread scavengers across underserved safe clusters before returning to
    the recycler.
  - AI Commander and Lieutenant combat & 2D radio: Commander craft get
    `AttachWingman`, skill 3, combat strafe/evasion parameters and weapon
    randomization through ODF inheritance (`FindConfig` depth 8), strafe on
    flat ground, repair/reload at the service bay, and hop free when stuck.
    `UnitRadio` plays reports over 2D `AudioMessage` (with 3D fallback),
    queries `IsAutonomousOrder`, silences `stopMsg`, and ignores internal
    `Follow <-> Defend` transitions, factory rollout and native AI
    auto-engagements while selected.

## deathmatch01.dll

- The starting pilot is of the player's race (ISDF's when the race has
  none).
- A pilot ODF in the vehicle list is respawned as that pilot, and no empty
  craft is built on landing for a player whose next vehicle is a pilot.

## ST Capture in Strategy02.dll

- ivar53 = 4: capture points at `capturegoal1..16` with the objects named by
  the map `.trn` `[DLL] CaptureTarget<n>` (`CaptureIsRandom` shuffles them).
  A side alone within 50 m (`CaptureRadius`) of a point for ivar54 seconds
  (30-120, default 60) takes it; the object joins the side's commander team
  and gives its perk. The side holding every point wins.

## VRV MPI in Strategy02.dll

- ivar12 = 1 in a teamplay game (or a local game) turns on MPI: the humans of
  team 1's team group play against up to 10 computer teams run by the same
  `CpuDirector`: races from ivar13 and ivar96-104 (computer #1 is ISDF when
  none is set), AIP set from svar3, CPU recycler from svar12 with the human
  recycler's starting variant, skills from ivar21/22, force from ivar24, human
  scrap cheat from ivar23, first AIP switch from ivar26. The human starting
  force uses the whole ivar7 mask, as in MPI.
- Computer teams count in the game-over check; in teamplay all computers are
  one side and a human on a computer team group is removed, as in the 1.3 MPI
  DLL.
- FFA MPI (ivar12 = 1 without teamplay): humans are teams 1..10, computers
  take 11..15 at `Enemy_11..15`, and the FFA alliance settings decide the
  sides; ivar23 stays an FFA alliance value there.
- AIP search order: `<base><race><team>_<type>`, `<base><race><type>`,
  `<base><race><human><type>`; stock `stock_` only for a computer with no plan
  yet; a missing file keeps the current plan.
- Label-based spawns and powerups are built only when the map has the path.
- Without shell settings a skirmish defaults to ISDF (human) against Scion.
- `tools/New-SkirmishMaps.ps1` (run by `install.ps1`) copies every installed
  strat map as `<map>_vrv.bzn` with `dllName = Instant.dll` (text and binary
  .bzn) plus an Instant Action `.inf`.
- `VRV.log` (shared/VrvLog.cpp) records mode, placement and AIP choices.

## Sole-host MPI parity

- `UnitOrders`: the sole MPI host gets Recycler command 9 (Auto Service Pod),
  like a local game. The capture/application path for Hunt/Defend/Secure is
  unchanged; key 9 is a local toggle and does not carry a selection.
- `build.cmd` stamps `VERSION` into `VRV_VERSION_STR`. Both mission DLLs log
  `VRV <version>: mission DLL active` in `VRV.log`; the generated Esc pages
  show the same version in the VRV Orders and Hover Aces titles.

## Bug fixes

- `DLLBase` glue (`DllBase.cpp`): `PostRun` deleted the current mission
  object and left `Mission` and the per-world `Missions[]` slots pointing at
  freed memory; any later call from the game used the dangling pointer. All
  world instances are now freed, the pointers cleared, and every glue entry
  point checks for a missing mission object.
- `Instant.dll` (`InstantMission.cpp`): when the map starts the player as a
  pilot, the pilot ODF was built with `"%spilo"` from a `char`, which reads the
  race letter as a string pointer (garbage name or crash). Now `"%cspilo"`,
  as already used elsewhere in the same file.
- `Instant.dll`: the "start as pilot" check read the never-set member `h`
  instead of the player handle; the custom AIP buffer was cleared with
  `sizeof(pointer)`.
- `Instant.dll`, `mpinstant.dll`: `DeleteObject()` counted comm bunkers of
  every non-human team for the CPU (the counter could go negative) and any
  destroyed armory cleared the CPU armory flag; now only the CPU team's.
- `Instant.dll`, `mpinstant.dll`: the scav cleanup shuffle read one slot past
  the scav list.
- `mpinstant.dll`: the per-human scrap bonus divided by zero with more players
  than turns per second plus one.
- `Instant.dll`, `mpinstant.dll`: the default AIP base `stock13_` does not
  exist in BZCC; now `stock_`, matching `bz2r_res/AIPs`.
- Custom taunts (`Taunts.cpp`): the loader appended every file suffix to one
  buffer, parsed each file into empty strings, freed the text while the taunt
  list still pointed into it, and closed a file it never opened. Rewritten:
  one file per taunt type, one taunt per non-empty line, text kept alive.
- `deathmatch01.dll`: an unknown game type from ivar7 indexed past
  `DMIsRaceSubtype[]`; now treated as normal deathmatch.
- `deathmatch01.dll`, `mpinstant.dll`, `StratCTF.dll`, `Strategy02.dll`: the
  allied-team loop wrote `m_TeamPos[3*i]` without checking the team range.
- `cintools.cpp`: `recordTime = 1000` assignment in a condition, now `>=`.
- `Strategy02.dll`: FFA ally values from ivar60/67-80 indexed `m_TeamHasCommander[]`
  unchecked; values outside 0..15 now mean "no ally".
- `Strategy02.dll`: FFA end of game. The 1.3.7.2 check counted sides inside the
  team loop with the same loop variable (only the first team was checked, an
  array was written past its end) and lumped all non-allied teams together.
  Sides are now counted after the loop: an alliance is one side, every other
  team its own; the last side standing wins.

The same list, written for the VSR author, is in `BUGFIX_LIST_GBD.md`.

## 0.5.2 — SAIHANDOFF XIII and T-1116: strict lab, BatchPool budget, Fog of War settings

- **`src/shared/CombatBatch.h`**: `BatchPool` now has an aggregate idle
  retention budget per thread (`kDefaultRetentionBudgetBytes = 64 MiB`,
  `VRV_BATCHPOOL_BUDGET_BYTES` override), LRU idle-only eviction with never
  evicting an active buffer, oversize-idle release, 8-small-use workload
  hysteresis and 256-release idle-age eviction. Adds `BatchPoolStats`
  (acquire failures, peak busy/retained/aggregate capacity, allocations,
  copied bytes, evictions), `NoteGrowth` call accounting and thread-pool
  lifetime counters. `Batch::Flush` releases through `BatchPool::Release`
  before clearing so pass size/high-water is recorded. VRV-819 regression
  retained: 17,000-quad pass keeps capacity and reuses it; geometry bytes
  are unchanged (Test-CommandMarker 624,800 checks Debug+Release).
- **`tools/Summarize-Perf.py`**: explicit `BENCHMARK_SCHEMAS['map']` required
  evidence schema with finite/plausible range and identity consistency
  checks; missing/None/empty/malformed values reject instead of defaulting
  to success; malformed CSV/JSON isolated per run; `qualification({"status":
  "COMPLETE"})` returns missing evidence, not `[]`. Separates controlled
  environmental qualification from inclusive product reliability findings
  (catch-ups, long stalls, crashes, timeouts, partial captures, TPS
  degradation, incomplete); writes `protocol-rejections.json`,
  `controlled-comparison.json`, `reliability-report.json`; strict pair
  identity binding (campaign/block/pair/positions, baseline/candidate arm
  manifests, map SHA, dependencies, config/scenario/seed/workload/tool);
  per-scenario metrics with absolute/relative deltas, 95 % t-CI and sign
  test, `INSUFFICIENT_PAIRS` below six pairs.
- **`tools/Run-Abba.ps1`**, **`tools/Measure-Map-Perf.ps1`**,
  **`tools/VrvPerfIdentity.ps1`** (new): immutable campaign manifest with
  campaign/block/run/pair identities, exact arm manifests/hashes, planned
  positions, labels, seed/workload; probe manifests record identities and
  config/scenario/tool hashes; default 3 blocks (6 pairs), `-MinPairs 6`,
  `-Control` A/A labels AA1/AA2, `-DirectMapMaps` for Chilli, adaptive
  stopping on `qualified_pairs >= MinPairs` and CI half-width <=
  `TargetHalfWidthPercent`.
- **`tools/VrvMissionProvenance.ps1`**: audited evidence rules: Toolhelp
  requires positive mission PID and session; provenance-pid requires positive
  PID matching the mission; missing/foreign session/PID rejected; malformed
  SHA/source rejected; identical duplicate records accepted and counted
  (`identicalDuplicates`), conflicting records rejected with
  `PROVENANCE_CONFLICT`. `Measure-VrvMission.ps1` and `Measure-Map-Perf.ps1`
  stamp PID/session on Toolhelp records.
- **`tools/tests/test_summarize_perf.py`** (new, run by new
  `tools/Test-SummarizePerf.ps1`): 16 red-first tests (schema, ranges,
  identity contradictions, truncated/malformed captures, absent files,
  outcome-bias synthetic regression, external contamination classification,
  pair boundaries/failures/binding, duplicate vs conflict, CLI resilience).
  `tools/tests/Test-PerfIdentity.ps1`: 27 checks. `Test-MeasureProvenance.ps1`
  60 checks. Added both suite scripts to `build.cmd` guards.
- **`tools/tests/CommandMarkerTests.cpp`**, **`tools/Test-BatchPoolBudget.ps1`**
  (new): BatchPool budget tests and 16/32/64/128 MiB benchmark.
- **`src/shared/EngineMapFog.h`**: `Enabled()` combines the Fog of war
  setting, local team and the new Cheat fog off rule for `game.cheat
  bzradar`.
- **`src/shared/GamePrefsHost.cpp`**: includes `EngineCheats.h`, reads
  `vrv::cheats::State("game.cheat bzradar")` and `rroute.fogcheat` each UI
  tick, logs transitions and drives `want.on` through `Enabled`.
- **`src/shared/GamePrefs.h`**: Routes page (19) label **Fog of war**
  (`rroute.fog`, default On), new row 16 **Cheat fog off**
  (`rroute.fogcheat`, switch default On); help and menu/page notes name the
  Fog of war rows. Regenerated `mod/Data/Config/Shell/vrv_shell_prefs.cfg`
  (`tools/New-GamePrefs.ps1`) and `docs/iface/GAMEPREFS.md`
  (`tools/Get-GamePrefs.py`, counts unchanged).
- **`tools/tests/GamePrefsTests.cpp`**, **`tools/tests/MapFogTests.cpp`**,
  **`tools/Test-MapFog.ps1`**: inventory 442 lines with `rroute.fogcheat`,
  81 fog checks (3 new), wiring checks for `rroute.fogcheat` and the
  bzradar state. Tests: GamePrefs 2,161,250 checks, Escape 4,412 checks,
  CommandMarker 624,660 Debug+Release, tactical suite 168/168 scripts.
- **Build/package**: `build.cmd native` built all six DLLs
  (`0.5.2+native.77ea725f82a7-dirty.20261217T010239Z`); candidate manifest
  and evidence in `docs/evidence/SAIHANDOFF-XIII/`. Live 1-block Quarry smoke
  validated strict identities/provenance and rejected contaminated/partial
  runs; no performance gain claimed; full campaign/endurance/MPI remain open.

- **Wave VIII review fixes**: sign-test tie handling and df>30 t quantile in
  `Summarize-Perf.py`; fresh-profile provenance PID rule; pair binding adds
  package SHA, mission DLL identities and role labels; partial/timeout vs
  non-zero exit classification; receipt-write errors surfaced; adaptive
  receipt freshness/exit-code guard in `Run-Abba.ps1`; foreign/malformed PID
  handling in `VrvMissionProvenance.ps1`/reader; sticky overflow buffer in
  `CombatBatch.h`; full-state fog transition log in `GamePrefsHost.cpp`;
  corrected profile/decimal docs and `workshop/STEAM_DESCRIPTION.md`.
  Final build `0.5.2+native.77ea725f82a7-dirty.20261217T010239Z`; CommandMarker 624,800 checks; provenance
  60 checks; summarizer 16 tests + 27 identity checks; tactical suite 168/168.
