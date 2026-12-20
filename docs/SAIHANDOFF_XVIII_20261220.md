# SAIHANDOFF XVIII — VRV 0.5.2

Build-tree hygiene (P0), the experimental batched dirty-bounds recompute (P1)
and offline qualification. Source tree `vrv`, version `0.5.2`. No Steam
Workshop publication was performed. Evidence: `docs/evidence/SAIHANDOFF-XVIII/`.

## P0 — Build hygiene

- **Uncommitted work preserved.** The `vrv` repository carried the complete
  SAIHANDOFF XV–XVII work uncommitted (208 tracked files modified, ~3,200
  untracked files including the native portable-map sources `PortableMap*.h/.cpp`,
  new tests/tools, engine documentation pages and the handoff docs). It was
  committed as `258e2f3a` (2,168 files: `src/shared/PortableMap.h`,
  `PortableMapJson.h`, `PortableMapHost.h/.cpp`, `tools/vrv_portable.py`,
  `tools/tests/PortableMapTests.cpp`, `test_vrv_portable.py`,
  `check_portable_parity.py`, `tools/Test-PortableMap*.ps1`,
  `tools/Summarize-Sustained.py`, `tools/Export-EvidenceBundle.py`, the
  `vrv_heal_vars.cfg` generator updates, tests and docs). The following commits
  are `1e9d590f` (batched bounds switch, tests and docs), `4dd0fe87` (mesh guard
  flake fix), `acc9454e` (identity gitRev pass-through) and `b283c843` (the
  `$GitRev`/`$gitRev` shadowing fix); the identity/doc commit follows this file.
- **Artifacts separated from sources.** `docs/evidence/` (1,250 handoff files:
  logs, frame CSVs, traces, campaign output) is now in `vrv/.gitignore`; the
  files stay on disk and are shipped in the source pack, not in source history.
  A stray `vrv-metadata.json` at the repository root moved to
  `docs/evidence/SAIHANDOFF-XVII/stray/vrv-metadata.json`.
- **Divergent worktrees checked.** Eleven stale worktree entries whose
  directories were already gone were pruned with `git worktree prune` after
  checking every recorded HEAD: only `bb2abd5c` ("T-516 fresh-checkout probe 3",
  30 October) was not reachable from `main`; it is preserved on branch
  `preserve/t516-fresh`. The old `github-old-main` branch (VRV 0.0.1, 14 commits,
  15 October) is left untouched. The working tree is otherwise clean except
  for another live session's in-progress `docs/engine` T-662 edits, which this
  pass did not commit or touch.
- **Flaky pre-build guard repaired.** `tools/tests/EngineMeshBuildGuardTests.cpp`
  failed twice in clean Release builds at "an unrecorded non-null array is
  rebuilt before it is drawn" (reproduced 1/50 standalone Release runs). Cause:
  the unrecorded-array and pre-install subtests allocate a fresh `FakeRoot`
  after earlier subtests freed large vectors, and the allocator could reuse an
  address whose completed record was still in the guard's table. Both subtests
  now call the idempotent `guard.Install(module)` (mission boundary, clears
  completion records) before allocating; 246 checks PASS in Debug and Release,
  0/200 standalone Release runs fail (`evidence/.../mesh-guard-flake.txt`).
- **Reproducible identity.** `build.cmd` now passes the `GIT_REV` captured with
  the compile-time header to `New-BuildIdentity.ps1 -Mode Manifest` (`-GitRev`),
  so a clean-commit build no longer reports `-dirty` in the manifest just
  because the regenerated header itself changed the tree (the first attempt
  `acc9454e` had a PowerShell case-insensitivity collision between `$GitRev`
  and `$gitRev`, fixed in `b283c843` and verified in a throwaway git repo).
- **Clean build.** `build.cmd native` in a detached clean worktree at
  `acc9454e338b6a6066db8ac262a09d835b6159b4` passed every pre-build guard
  (640 PASS lines, 0 FAIL, one expected skip: native Workshop map pack not on
  this machine) and built all six DLLs with buildId
  `0.5.2+native.acc9454e338b.20261220T052940Z`, `gitRev acc9454e338b` (clean)
  in both `GeneratedBuildIdentity.h` and `vrv-build-manifest.json`. The
  manifest `gitRev` was re-emitted by the fixed generator for the same six
  DLLs (the build ran at `acc9454e` with the shadowing bug); all six module
  hashes are byte-identical to the pre-fix manifest sample. Module SHA256 and
  the full build log are in `evidence/release-package.txt` and
  `evidence/build-native.log`.
  A parallel session was writing `docs/engine` (T-662) in the main tree during
  the build; the detached worktree pinned the compiled source to the commit so
  those edits could not pollute the build identity.

## P1 — Experimental batched dirty-bounds recompute

- **Implementation** (`src/shared/CombatVisuals.h`, `Marks`):
  `SetDeferredBounds(bool)` / `DeferredBounds()` / `HasPendingBounds()`, off by
  default. With it on, `Expire`, capacity eviction in `Push`, `Remove`,
  `DropParent` and `DropParentHandle` only mark dirty cells/regions/parent
  groups; `FlushDirty()` runs once at the start of the next `Nearby()` (or when
  the switch is turned off; `Clear()` discards pending work). Bounds handed to
  `acceptCell`/`acceptParent`, reject counters, the sorted `(distance, head)`
  ground visit order and all early-exit budget cuts are identical to the eager
  path; only the number of recomputes falls. Region erasure timing can reorder
  `regions_` (and the `acceptCell` call order) but never the draw order.
- **Switch**: `vrv.exp.markbatch` created in
  `mod/Data/Config/Escape/vrv_heal_vars.cfg` (and its generator
  `tools/New-InstantPages.ps1`), default `0`, range `0..1`, read every `Turn()`
  by `CombatVisualsHost`; `Turn()` logs the mode change and `End()` appends
  `deferred=on/off` to the counts line. Test builds (`VRV_TEST_HOOKS`) also
  read `VRV_MARK_BATCH=1` (production builds do not). Off by default: no live
  FPS gain is claimed.
- **Parity tests** (`tools/tests/CombatMarksBenchAndDiffTests.cpp`):
  `RunBatchedBoundsSuite()` / `VerifyBatchedParity()` cover a dense single-cell
  capacity burst (eager ≥400 recomputes vs batched 1 at the query), a 500-step
  adversarial mixed workload (attached/ground, sparse, removes, expirations,
  `DropParent`/`DropParentHandle`, toggle off/on mid-stream), parent-radius
  dirty groups, `Clear()` with pending work, and exact `acceptCell` /
  `acceptParent` value equality. **80,450 differential checks PASS**.
- **Microbenchmark** (one dense 1024-mark cell, 60 evicting pushes + one query
  per frame, 200 frames, loaded host): EAGER 39.35 ms / 12,000 recomputes /
  12,276,000 visited marks; BATCHED 2.71 ms / 200 recomputes / 204,800 visited
  marks (`evidence/offline-tests.txt`; an earlier run 44.30 / 3.55 ms).
- **Synthetic-scale check**: 40 s 120v120 runs never reach the 16,384 sparse
  mark cap (all 30 XVII campaign runs logged `bounds(recomp=0 vis=0)`), so that
  campaign cannot show this effect. The XVI 30/60-minute endurance logs did hit
  the cap: 30-min 40v40 `bounds(recomp=374701 vis=186577830)`, 60-min 20v20
  `bounds(recomp=549506 vis=406469503)`. The quiet-machine probe must run long
  enough to hit the cap.
- **Other CPU overhead candidates, not applied** (latest T-1114 profile:
  `StaticDecalCache::Emit<Batch>` 6.4 %, `memcpy` 1.6 %,
  `TerrainCellCache::Get` 1.4 %, `Marks::Nearby` 1.4 %,
  `RibbonGeometryCache::EmitSpan` 0.6 %): no speculative change this pass; they
  need a fresh profile on the final build and a correctness oracle first.
- **Tests and guard**: `Test-EscapeMenu` now asserts the switch exists and
  defaults Off (4,413 checks PASS); CombatVisuals 579,809 (Debug and Release),
  CombatDraw 136,597 PASS; `Test-EngineMeshBuildGuard` 246 both configs.

## P2–P5 — Status of the remaining acceptance items

- **P2 benchmark**: not run. CPU idle gate at 08:16 local measured 48.6–64.4 %
  idle over five 4 s samples (needs ≥85 % for 4×4 s; 367 processes, ZAICODE,
  vmmem, Chrome, OBS busy) — `evidence/cpu-idle-sample.txt`. The 40 s campaign
  matrix would also not exercise the batched-bounds change (above); the
  prepared probe is `bzea/lab/Run-MarkBatchCampaign.ps1` (same test DLL
  `build/test/Instant.dll`, sha256 `a7f8e0922afdc6d571973a61604999eecd158c46b1ff6fb8108762c692445ffa`,
  buildId `0.5.2+test.b283c843bcc0.20261220T054754Z`; arm A `VRV_MARK_BATCH`
  unset, arm B `VRV_MARK_BATCH=1`; default 120v120 240 s; per-run
  `Wait-IdleCpu.ps1` 85 %/4x4 s gate; arm proven from `VRV.log`
  `deferred=on/off`; A/A + ABBA per size; analyze with
  `bzea/lab/Analyze-SustainedCampaign.py`).
- **P3 portable maps**: unchanged from XVII. Native export host/editor/My Maps
  cfg wiring and in-game host functions verified; physical mouse click on the
  editor tab / My Maps button not automated; stock/VSR editor-save round trips
  `UNVERIFIED` (public 2.0.185 `/edit` does not produce an editor run code).
- **P4 endurance**: the 30/60-minute runs of XVII remain the standing evidence;
  repeated Save/Load, map changes, Satellite RTS/Fog live matrix, mode switches
  and restart loops are still not automated; two-machine MPI still needs
  account B and a second machine. No live run this pass.
- **P5 release candidate**: clean native build and package regenerated
  (`dist/workshop/VRV`, `dist/VRV.zip` sha256
  `8264172fb1e42b8c1717a372bda3efce0c026fc6c600aac34f5dbbcea6ab1397`, 258,359,199
  bytes, 7,456 files); packaged DLL hashes equal the native manifest 6/6; no
  test-hook markers in the packaged `Instant.dll`; packaged
  `Config/Escape/vrv_heal_vars.cfg` carries `vrv.exp.markbatch 0`. Package and
  provenance tests: WorkshopSetup 44, WorkshopOutputs 13, PackageData 20,497,
  BuildProvenance 43 + 16, DefaultsPackaged exit 0. Not published.
  Source pack refreshed (`evidence/source-pack-verify.txt`).

## Independent statuses (this pass)

- `OFFLINE_VERIFIED`: PASS (CombatMarks 80,450; CombatVisuals 579,809 x2;
  CombatDraw 136,597; EscapeMenu 4,413; MeshBuildGuard 246 x2; WorkshopSetup
  44; WorkshopOutputs 13; PackageData 20,497; BuildProvenance 43+16;
  DefaultsPackaged exit 0).
- `BUILD_IDENTIFIER_VERIFIED`: PASS (clean rev `acc9454e338b` in header and
  manifest; buildId `0.5.2+native.acc9454e338b.20261220T052940Z`; six DLL hashes).
- `BATCHED_BOUNDS_PARITY_VERIFIED`: PASS (differential suite).
- `BATCHED_BOUNDS_LIVE_PERFORMANCE`: NOT_MEASURED (machine loaded; probe ready).
- `PERFORMANCE_VERIFIED`: NOT_VERIFIED (unchanged from XVII).
- `MEMORY_BUDGET_VERIFIED`: PARTIAL (unchanged from XVII).
- `ENDURANCE_VERIFIED`: PARTIAL (unchanged from XVII; no live run this pass).
- `GAMEPLAY_PARITY`: UNVERIFIED (unchanged; no gameplay code touched by the
  experiment; default path unchanged).
- `STOCK_MAP_LOAD_VERIFIED`, `STOCK_MAP_PLAY_VERIFIED`,
  `PORTABLE_EXPORT_VERIFIED`, `UI_INTEGRATION_VERIFIED`,
  `ASSET_CONFLICT_ISOLATION_VERIFIED`: PASS (unchanged from XVII; prior
  receipts remain valid for the same source tree).
- `STOCK_ROUNDTRIP_VERIFIED`, `MPI_VERIFIED`: UNVERIFIED;
  `OTHER_MOD_COMPATIBILITY_VERIFIED`: UNVERIFIED;
  `CUSTOMER_INCIDENT_STATUS`: OPEN;
  `CLEAN_MACHINE_VERIFIED`: PARTIAL.
- `RELEASE_CANDIDATE_STATUS`: LOCAL_CANDIDATE_BUILT_AND_VERIFIED, NOT_PUBLISHED.

## Remaining risks / exact next actions

1. On a genuinely idle machine (Wait-IdleCpu 85 % for 4x4 s before every run):
   run `bzea/lab/Run-MarkBatchCampaign.ps1 -Seconds 240 -Sizes 120` (optionally
   `-Sizes 40,120`) with `build/test/Instant.dll`; analyze with
   `bzea/lab/Analyze-SustainedCampaign.py`; enable `vrv.exp.markbatch` by
   default only if a qualified A/A + ABBA pair shows a real gain.
2. Re-run the ordinary 20..120 campaign matrix on the quiet machine for
   `PERFORMANCE_VERIFIED` (the 40 s runs do not hit the sparse cap).
3. Stock/VSR editor save round trips (manual steps or bundled hooks) and a
   second clean machine.
4. Live repeated Save/Load, Satellite RTS/Fog matrix, map changes, restarts;
   two-machine MPI; customer incident logs.
