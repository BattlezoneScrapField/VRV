# VRV performance investigation

## Customer evidence for T-1064

The seven December handoff logs were read in place. The archive suffixes in `VRV-*.log` are timestamps from the **next** writer or log rotation. `src/shared/LogHistory.h` names a copy of the preceding log using local time and the performance counter. Match the contents to native events independently of the archive name.

| Native mission | Evidence window | Slow render-cycle reports | Min / median / max | 10-turn catch-up reports |
| --- | --- | ---: | --- | ---: |
| White as Snow | `Battlezone 2026-12-03 12.56.09.2281.log` lines 362–455 | 41 | 806 / 849 / 3006 ms | 41 |
| Chilli | `Battlezone 2026-12-03 13.03.47.500.log` lines 466–514 | 25 | 553 / 805 / 849 ms | 24 |

The customer used a Ryzen 5 4500 and RTX 4060 at 1920 × 1080 with MSAA 1. The White as Snow archive ends at the next process start. Its VRV 0.4.9 mission load took 17,281 ms, versus 17,303 ms in the native log, and both records use the team 6 `VSR_f6_0` plan. The 0.4.5 detailed archive predates both supplied native sessions. The archives ending in `10acf4934e.log` and `114c27193c.log` have identical bytes. The Chilli detailed mission archive, DLL hashes, source commits and customer map hashes are missing from the seven files.

White as Snow logged a 4,130 ms render cycle before the first post-load runtime remount. In Chilli, `icon_fvcons_vsr.tga` failed once, 17.368 s before the sustained episode. White's matching detailed log recorded no Killfeed mounts and no impact marks. It recorded one 2,203 ms UI tick and five further UI ticks at 50–165 ms. The latter are consistent with cold mesh-icon work. The native slow-cycle distributions are threshold-filtered and cannot yield whole-session average FPS or P95/P99.

White as Snow logged two consecutive Hitmarker configuration builds on that 2,203 ms tick and twice indexed the same runtime directory around the episode onset. Chilli twice indexed one runtime directory near startup, then played for minutes before its 25-cycle episode. In that episode, the 10-turn warning and the render-cycle warning were generally within 0–2 ms of one another. Those timestamps do not measure how much time the turns took, and the logs do not resolve native simulation, CPU rendering or GPU waits.

The White detailed log records 95.7 ms total for 17 model surfaces and no accepted impact events. `CombatVisualsHost.h` enumerates bodies every ten authoritative turns and caches parsed surfaces by kind. It warms at most two models per turn, stopping after the first slow read. The logged surface total excludes enumeration, native drawing and GPU work. White's log confirms the native builder adapter was installed. The current `EngineRigApproach.h` searches with an existing grid snapshot and allows lazy sector initialization only for the chosen point. The x86 fixture exercises build and upgrade destinations. The customer logs have no measured construction call counts or costs for this adapter.

The earlier 0.4.5 log separately records 188 ms of Killfeed reticle preparation and 297 ms of configuration generation and mount in a 494 ms UI update. The mount timer spans configuration generation, file writes, VFS indexing and native UI execution. The candidate splits the latter three stages on slow accumulating cosmetic mounts.

## Code changes and offline checks

- Killfeed object registration queues actual mission kinds without opening meshes or rendering icons on the simulation path. Idle UI ticks prepare at most one encountered kind and skip unused stock kinds. First-use rows still resolve their icon immediately. Mesh icon generation loads each shared material and diffuse DDS once per draw. Warm cache entries reuse the generated DDS when the mesh, materials and diffuse textures match. Changed or newly available textures invalidate the entry. Cache storage uses 256 replaceable slots. Layout-only changes reuse the existing texture files. Explicit icon reload and reticle style changes still refresh their resources.
- Incoming damage rebuilt its resources alongside a 444 ms UI tick on the local White as Snow run with Killfeed disabled. `DamageDirection.h` previously generated 288 DDS files and one CFG on each rebuild. It now generates 12 atlases and one CFG. The tests compare every cropped RGBA pixel to the original frames and verify their clamp or wrap border samples. An isolated MSVC x86 release benchmark compared the tracked 0.4.9 implementation and the candidate at 1920 × 1080, UI scale 2, using default settings. Across 12 retained runs per version in alternating order, median generation was 24.02 → 26.41 ms and median file creation and writes were 114.35 → 8.48 ms. Median combined time was 138.65 → 35.25 ms. Total payload grew from 6,501,728 to 6,681,320 bytes because atlas tiles have borders. Raw samples are in `build/performance/T-1064-offline/damage-atlas.json`. Native VFS, GPU upload and UI execution times remain unmeasured.
- `HitmarkerHost.cpp` used one synchronous VFS mount and CFG execution per distinct style warmed by `WarmStyles`. It now mounts the new styles together and executes one CFG while preserving per-style textures and controls. The production host fixture goes from two mounts to one for the default and one distinct custom style, and 100 alternating hits reuse the prepared controls. Mission projection also skips its unused duplicate default Hitmarker textures and CFG. The older logs group Hitmarker with other UI work, so neither the native time saved nor the effect on sustained FPS can be calculated offline.
- The native logs show one lookup failure per missing icon name in each session. Mission startup now supplies the 12 reported icon names from installed DDS resources when the requested texture is absent. Deployed scavengers fall back to their mobile icon where the deployed icon is missing. This enters the ordinary mission mount and preserves installed mod overrides. The fixture checks byte-for-byte copying, existing textures, missing or invalid sources and repeated projection.

Cold Killfeed icon generation still reads engine resources and rasterizes synchronously, including a first kill before its icon has been prepared. The available logs attribute isolated stalls to this work. They leave the source of the sustained episodes on both maps open.

## Offline candidate

`build.cmd native` produced all six DLLs. The local Workshop preview at `dist/staging/VRV-0.4.9-PERF-T1064` passed the package validator with 7,454 files. All six packaged DLL SHA-256 values match the build outputs. `build/performance/T-1064-offline/candidate.json` records those values, the installed item's hashes and the worktree's base commit. This preview includes local worktree edits. The installed item remains available as the previous build.

Offline checks covered Hitmarker and Killfeed in debug and release, mesh icon reads, incoming damage pixel parity, runtime projection and session lifecycle, x86 native event handling and construction order fixtures. The package was built without launching the game. Construction FPS, SP/IA and MPI gameplay, and soak acceptance remain open.

## Existing local game probes

These are installed 0.4.9 measurements gathered before the request to stop adding game launches. The traces measure successful DXGI Present intervals on a Ryzen 7 5800X and RTX 3060, windowed 1914 × 1055 at MSAA 1. They include startup work within the gameplay window.

| Mission and settings | Mean successful presents/s | P95 interval | P99 interval | Longest interval | Qualification |
| --- | ---: | ---: | ---: | ---: | --- |
| White as Snow, LOD on, Killfeed on | 158.12 | 14.26 ms | 19.53 ms | 1803.34 ms | 119.86 s, no menu interruption |
| White as Snow, LOD off, Killfeed on | 138.67 | 17.58 ms | 25.11 ms | 1853.80 ms | Two menu interruptions, incomplete trace window |
| White as Snow, LOD off, Killfeed off | 208.48 | 11.58 ms | 16.96 ms | 2127.52 ms | Four menu interruptions |
| Chilli, LOD off, Killfeed on | 124.63 | 12.93 ms | 20.77 ms | 1550.27 ms | One short menu interruption, incomplete trace window |

White as Snow with Killfeed off still logged UI stalls of 1508 ms and 444 ms. The local runs did not reproduce the customer's sustained slowdown. The interrupted traces cannot isolate the FPS effect of either setting. The candidate's impact on sustained slowdown, construction and rendering in the game remains unmeasured.

## Imported defaults

`vrv_import_current_as_defaults.bat` copies the active profile's values into the default manifest and its resource files. The Workshop builds carry those files. `src/shared/NewUserDefaults.h` applies them on a new profile and records a marker. Retain the package and test profile together when reproducing a report.

Both the checked-in defaults and the locally installed Workshop 0.4.9 contain `vrv.lod 1` and a five-row Killfeed with reticle icons enabled. The customer ran White as Snow with LOD off and Killfeed enabled. The installed 0.4.9 package ran impact chips on at 4 s, 150% size and 100% density on the local Chilli probe, matching the customer White log. The current checked-in import contains `chips.on 0` with different chip tuning. Keep this difference explicit when comparing a package built from the current import with 0.4.9.

## Measuring an isolated mission

Run `tools/Measure-VrvMission.ps1` against an installed Public 2.0.185 game and the intended Workshop content. Keep the report, actual loaded DLL hashes, map identity evidence, graphics line and raw timing output together. A local Ryzen 7 5800X and RTX 3060 run is a local comparison, with customer reproduction tracked separately.

The native collector is opt-in. Set `VRV_PERF_CAPTURE` to a duration in seconds from 1 to 1800. It arms on the first authoritative mission update and records a bounded series of successful non-test DXGI presents. `VRV-performance-<pid>-<uptime>.csv` is written to the profile after the sample window or at graceful mission exit. `frame_us` measures elapsed time between successful Present returns and `present_us` is CPU wall time around the Present call. A sample limit, premature exit or missing CSV marks an incomplete native capture. The collector does not measure GPU execution or displayed frames. Keep capture and gameplay settings fixed across before-and-after runs.

Run startup, uninterrupted idle and actual construction as identified scenarios. Record loading separately from gameplay. Compare cold and warm profiles, and verify that the selected map, race, AI, resolution, quality and package inputs match. For customer acceptance, both maps still need measured construction, lifecycle and soak coverage with the target workload.

## T-1066 second pass (4 December 2026)

The customer's two mission logs were read again at the mission level, not only at
their slow cycles. `UnitDefense::Execute` has an unconditional watchdog that logs
every turn of 20 ms or more (after five lines, every fiftieth), and neither log
contains one, so an expensive per-turn cost cannot be in `UnitDefense`. Both logs
bound every VRV cost that logged: no `UI tick` line in either log is above
2,527 ms (0.4.5) or 2,203 ms (0.4.9), and apart from one 494 ms tick every
other one is 193 ms or less. No 800-850 ms frame in these logs has a UI tick
above 193 ms behind it, so at most a quarter of such a frame can be spent in
that timer, the per-frame updates inside it included. The 0.4.5 log also ends
with `Combat visuals: ... 234 frames drawn ... 0.10 ms per frame`, so the
visual render callback is not that frame either. The
sustained cost is outside every VRV timer that logs by default. Any expensive
per-turn cost is therefore outside `UnitDefense::Execute` too, in the rest of
`Update()`: `Mission->Execute`, the wrecks, hop aim, the camera pods, the detonator.

The Killfeed mount cost is constant, not proportional to the payload: 0.4.5 mounted
1 file of 886,100 bytes in 187 ms and 16 files of 11,377,592 bytes in 297 ms;
0.4.9 mounted 7 files of 653,104 bytes in 250 ms. A one-file mount cannot spend
187 ms writing one 886 KB file, so that time is outside the write itself: either
the engine re-indexing the mounted file system on `ConfigureFileSystem` or the
native UI executing the rebuilt CFG, which the same timer covers. The logs do not
separate those two.

Rebuilds are already debounced: `kMET_SETTLE` waits one second after the last new
kind, so the 0.4.5 log rebuilds five times in a session that drew three icons,
while the 0.4.9 warm-up drew twenty-nine icons and mounted nothing. The startup
cost there is the icon generation itself (15-172 ms per kind, one kind per idle UI
tick by design), not one mount per kind. That accounts for the 2,203 ms first tick
and the 50-166 ms ticks after it, and it is why the code fix holds the work while
the frames are already late instead of batching the mounts.

The presentation guard (`src/shared/FrameGuard.h`) now holds every optional
presentation rebuild while the game's frames are late: the UI tick feeds it the
frame it measured, a frame above 200 ms arms it, and it releases only under 80 ms.
Armed, `KillfeedHost::Prepare` generates no icon and rebuilds no layout, and
`WorkshopBootstrap` mounts no presentation stream (Killfeed, Damage Direction,
Hitmarker, Target HUD, Avionics, hit sounds): the callers keep their previous
resources and retry after recovery, so a late frame can never be made later by a
rebuild. The first stream of each family is always made, so the panels appear
even on a machine that never recovers. Gameplay, orders, AI, simulation state and
already mounted resources are untouched; a game at 25 FPS or better never arms
the guard, and a single hitch arms it for one frame. `Test-FrameGuard.ps1` covers that hysteresis (16
checks), and `build.cmd` runs it with the other native gates.

The shipped package contains no `icon_*` file at all (`dist/workshop/VRV` matches
zero), so the twelve missing `icon_*_vsr.tga` names can only come from the T-1064
projection of installed DDS resources at mission start.

`DllBase.cpp Update()` is the DLL's whole per-turn work, and no `Phase` scope
covered it. It is now timed on every turn and the UI tick's `Frame:` line reports
the sum, the maximum and the call count, so one slow frame from a candidate says
how much of it the DLL spent in its turns (with `Mission->Execute` included) and
how much is left to the engine's render, native simulation and hooks. `TurnCost`
uses relaxed atomics, costs two clock reads per turn and resets in the UI tick.

This host cannot compile the change: `Windows Kits\10\Include` is absent under
`C:\Program Files (x86)`, `S:\VSBuildTools` has MSVC 14.44 without a Windows SDK,
and `build.cmd` stops at `Windows.h`. The counter itself was compiled and run in
an x64 harness: 10 turns of 2 ms read 20 ms total, 2 ms maximum and 10 calls; a
frame with no turn reads zero. The native x86 build and any customer measurement
remain UNVERIFIED until the build host and the customer log exist.

## T-1067 Wave 1 — satellite visual routes (5 December 2026)

The new handoff's static observations were confirmed in the current tree and
changed in `SatelliteRtsHost.cpp` / `UnitOrders.cpp`:

- **Demand.** `PublishOverlayState` generated native routes even when no overlay
  could draw them. `VisualRoutes::Needed()` now requires Satellite view or at
  least one selected local craft (the FPS overlay's only route consumer), and
  the builder near-side approach query is skipped while hidden. Radar,
  cockpit, ground markers and the Satellite renderer still receive the same
  overlay structures; only the A* work is gated.
- **Bounded, fair queue.** The old `routeBudget = 8` was a per-publication call
  count consumed in iteration order, so the first units could take every query
  and the tail starved. A 256-request rotating queue is now examined from a
  persistent cursor: at most 8 native calls and 2.0 ms of issuing time per
  publication, and the cursor advances over examined requests so every unit
  reaches the front. A native call already inside the engine is not
  preemptible; the reported maximum includes that overshoot.
- **Efficient cache.** The 256-entry linear scan became a 512-slot, four-probe
  hash keyed by the 8 m start/goal grid and the navigation generation. Good
  routes are fresh for 2.5 s and drawable-but-stale for up to 15 s while their
  refresh waits; negative (BAD_PATH/unreachable) results last 4 s. A route
  sampled more than 10 m behind the craft is rejected. The stale copy is the
  immediate visual feedback; a miss draws the existing straight line until the
  queued refresh lands.
- **Exact publication rate.** `UnitOrders` used `TPS / pathsPerSecond` integer
  division, which can exceed the requested rate (10 TPS at 8/s published every
  turn, i.e. 10/s), and a command-triggered publication bypassed the
  elapsed-time gate. `PathRefreshDue` uses one exact wall-clock interval,
  `1e6 / path.rate`, for periodic and command-triggered requests alike. A
  ten-turn catch-up therefore coalesces to the configured rate; a turn rewind
  or a new mission resets the scheduler.
- **Navigation generation.** Hook install and every world change bump
  `routeGeneration`; `InvalidateRouteCache()` is available for an explicit
  rebuild. Keys from an older generation can never hit.

Native A* work is reported separately instead of being folded into a UI total:
`Satellite routes: A* N calls, X ms total, Y ms max; cache hit ... stale ...
neg ... miss ...; pending ...` appears at most once per 10 s and only when
there is new work. `Phase::OverlayPublish` also times the publisher in the
opt-in motion trace.

Offline verification: `tools/Test-SatelliteRts.ps1` PASS after the change
(243 RTS, 26 fog, 120 minimap, 37 host/signature/wiring, 31 logout bytes, 264
priority-stack bytes, 54 logout, 676 settings, 800 input host, 58 camera, 81
orders). The input-host fixture gained 19 checks: demand gating in FPS and
Satellite, exact 8/s intervals at 20 and 10 TPS, turn-rewind reset, and
fresh/stale/expired/moved-start route-cache lookups plus generation keys.
`build.cmd native` EXIT=0 built all six DLLs, and the declared suite passed
137 of 137 scripts. No game was launched on the owner desktop.

Build outputs (SHA-256): Strategy02 `24e69abb05ebf7c914f9e70ac56c3c8aa57ecb97c81bd2e5ea24c8429b9ebcfa`,
Instant `25db23a8dc319d5ba94bc1f430750aabdd415780eeffc1a666e45166d0872084`,
deathmatch01 `b8621fe04c679fc9671bb16ae1b53320156bae70d08012046860cc3f878fc85f`,
mpinstant `f40e9a3164764ae1affd86f7aa48626193472704c2fb8cf5cd1b9096bc8f6377`,
StratCTF `16ad9b9902e1bbcf2ac2ebcd984a6395ea6716ece74adae00a1ab33d1680a3b8`,
VrvPrepare `4f40a7de701609f1555cb526d913678187849b7b463a923d0168302bdff22ab5`.

Limits: no customer-hardware FPS, native A* duration or construction cost is
claimed. The customer logs do not contain the new route line. A live dense
overlay is still needed to show the queue's real budget and overshoot.
Mid-mission navigation changes that are neither a world nor a hook change are
covered by the 2.5 s good / 4 s negative TTL, not by an engine notification.

## T-1068 — recursive audit II, Wave 2 world object index & remaining waves (6 December 2026)

All eight Wave 1 recursive-audit findings (`P0-01` through `P0-08`), Wave 2
(Deterministic World Object Index), and the remaining offline performance waves
were implemented and verified offline (`LIVE_UNVERIFIED`):

- **P0-01 — Shared per-route consumer-demand policy** (`src/shared/SatelliteRtsHost.cpp`).
  Extracted `ReadRadarSettings()` shared by `RenderWaypointOverlays()` and
  `PublishOverlayState()`. Replaced coarse `VisualRoutes::Needed()` with
  per-route `RouteDemand::Draws(...)`, snapshotting native selection once and
  honoring ground, Satellite, Map Radar, and Cockpit Radar consumers
  independently—including unselected direct-order routes, `ForceAlways` role
  exceptions, builder build-site routes, scavenger pool routes, and
  `unpickedPct == 0` radar gating—while skipping native A* and visual builder
  approach queries for any route with no active consumer. Verified in
  `SatelliteInputHostTests.cpp` (807 checks Debug+Release, including an
  exhaustive 9,216-tuple differential visibility matrix).
- **P0-02 — Real persistent fair queue** (`src/shared/VisualRouteScheduler.h`,
  `SatelliteRtsHost.cpp`). Replaced the per-publication 256-slot array with a
  persistent `RouteScheduler`: stable `RequestId{ unit, leg, kind, anonHash }`,
  bounded `512`-slot storage with O(1) open-addressing lookup (`1024` buckets),
  O(log 512) dual-indexed Min/Max priority queue ordered by
  `(isStale, lastServedSeq, enqueuedSeq)`, and a 4-way associative `8192`-slot
  `servedHistory` table guaranteeing starvation-free round-robin fairness even
  under 4× overflow (`2048` requested legs) and adversarial order permutations.
  Supports in-place coalescing for moving units / rapid command replacement,
  automatic consumer cancellation (`PruneUnseenConsumers()` and `CancelUnit()`
  on unit removal), generation-safe invalidation, and backpressure. Verified in
  `Test-VisualRouteScheduler.ps1` (877 checks Debug+Release across scales
  `1, 8, 32, 256, 257, 512, 2048`, stable/permuted orders, moving units, rapid
  re-orders, overflow, disappearance, world reset, and 5 ms native overshoot).
- **P0-03 — Visual constructor approach scheduling & authoritative instrumentation**
  (`VisualRouteScheduler.h`, `SatelliteRtsHost.cpp`, `EngineRigApproach.h`).
  Removed unbudgeted synchronous `PickNearBuildApproachFast` from
  `PublishOverlayState()`. Visual builder approach jobs now run inside
  `RouteScheduler::Flush()` sharing the same issuing budget as visual A*, backed
  by a 64-slot 4-way `ApproachCache` keyed by `(unit, from, target, buildRadius,
  generation)` with fresh (2.5 s) / stale (15 s) / negative (4 s) TTLs,
  handle-reuse purge, and local spatial invalidation. Authoritative
  `EngineRigApproach.h` behavior is unchanged and now exposes relaxed-atomic
  `vrv::rigapproach::TakeStats()` measuring `ResolveRigPlanDest` (calls,
  substitutions, backoffs, failures, total/max µs) and `PlanRigPath` native
  `PlanPath` calls independently with zero overhead on non-builder `GotoTask`
  calls (logged at most once per 10 s when active). Verified in
  `Test-EngineEvents.ps1` (1,682 checks Debug+Release) and
  `Test-VisualRouteScheduler.ps1`.
- **P1-04 — Overflow-safe monotonic clock** (`VisualRouteScheduler.h`,
  `SatelliteRtsHost.cpp`, `EngineRigApproach.h`). Replaced signed
  `counter.QuadPart * 1000000 / freq.QuadPart` with `vrv::motion::Trace::Now()`
  and overflow-safe `QpcToMicros()` / `NowMicrosSafe()`. Verified up to 10 years
  of simulated uptime at 10 MHz, 3.579545 MHz, and synthetic `1e14 Hz`.
- **P1-05 — Lifecycle & local spatial navigation invalidation** (`DllBase.cpp`,
  `SatelliteRtsHost.h/.cpp`). Connected `InvalidateRouteCache()` to
  `InitialSetup()`, `Load()`, `PostLoad()`, `InstallHooks()`, `RemoveHooks()`,
  and world transitions; added local spatial `InvalidateRouteRegion(x, z, 96m,
  terrainChanged)` on building `AddObject()` (`terrainChanged=true`) and
  `DeleteObject()` (`terrainChanged=false`), plus `CancelUnit(h)` on unit
  removal for handle reuse. Local invalidation checks per-route 2D AABBs
  (including interior waypoints) to avoid global invalidation storms during
  construction while retaining bounded TTL fallback.
- **P1-06 — Complete route cost accounting** (`VisualRouteScheduler.h`,
  `SatelliteRtsHost.cpp`). Separated `findAiPath`, `releasePath`, `thinRoute`,
  `routePostProcess`, `terrainQueries`, `cacheStore`, `queueAdmission`,
  `rigApproach`, `flushTotal`, `publishTotal`, budget overshoot count/total/max,
  route & approach cache hit/stale/neg/miss counters, queue admitted/coalesced/
  rejected/evicted/cancelled/served counters, `pendingNow`, `oldestPendingAgeUs`,
  `maxPendingAgeUs`, and `PercentileRing<64>` P50/P95/P99 summaries (sorted only
  on the 10 s log).
- **P1-07 — Publication clock accuracy** (`VisualRouteScheduler.h`,
  `SatelliteRtsHost.cpp`). Documented and implemented `PublishClock` targeting
  exact average `path.rate` via bounded phase accumulation + anti-burst floor
  (`min(intervalUs/5, 20ms)`), achieving exact 80 publishes / 10 s (8.00 Hz) at
  both steady 20 TPS and steady 10 TPS, coalescing 10-turn catch-up bursts to a
  single publish, preventing near-boundary double bursts, adapting immediately
  to mid-run `path.rate` changes, falling back to turn-divisor pacing on clock
  failure (`nowUs == 0`), and recovering from backward clock jumps and turn
  rewinds.
- **P0-08 — Terrain-draped route geometry cache, draw batching & radar cache**
  (`src/shared/DrapedRouteCache.h`, `SatelliteRtsHost.cpp`,
  `src/shared/EngineMapRoutes.h`). Added `TerrainCellCache` (4,096-slot 2 m
  terrain height cache with local spatial invalidation) inside
  `PathTerrainHeight()`, `RibbonGeometryCache` (512-slot 4-way station-strip
  cache reusing `(lx,ly,lz,rx,ry,rz)` stations across dash-phase scroll, color,
  opacity, and selection while streaming moving first spans without cache
  pollution), `AppendMeshBatched` batching compatible white-sprite overlay
  passes within `MeshStorage<280, 420>`, `OverlayRenderStats` profiling (logged
  every 10 s when active), and a 2D projected-segment cache in
  `EngineMapRoutes.h`. Verified in `Test-DrapedRouteCache.ps1` (41 checks
  Debug+Release proving bit-for-bit vertex/index parity across all 4 line
  styles, scrolling dash phase, cliff >8 m rejection, zero height queries on
  warm frames, local terrain invalidation, and draw-call batching).
- **Wave 2 — Deterministic World Object Index** (`src/shared/WorldObjectIndex.h`,
  `DllBase.cpp`, `ObjectScan.h`, `SatelliteRtsHost.cpp`, `HealAll.cpp`,
  `UnitDefense.cpp`, `CpuTactics.cpp`, `AiDispatch.cpp`, `CpuDirector.cpp`,
  `UnitOrders.cpp`, `AvionicsHost.cpp`, `CombatVisualsHost.h`). Added per-world
  (`0..3`) synchronously invalidated handle caching (`BeginTurn`,
  `OnObjectAdded`, `OnObjectDeleted`, `InvalidateAll`) preserving exact native
  enumeration order, world isolation, immediate visibility, and MPI lockstep
  determinism; unified `PublishOverlayState` into a single object pass and
  added `objIdx hit/build/inv` counters to the slow `Frame:` log line. Verified
  in `Test-WorldObjectIndex.ps1` (123 checks Debug+Release), `Test-ObjectScan`,
  `Test-Defense` (1,508), `Test-HealAll` (123), `Test-Tactics` (194), and
  `Test-Automation`.
- **Remaining waves — Adaptive scheduler, hidden UI & persistent logging**:
  - `FrameGuard.h` / `SatelliteRtsHost.cpp`: 4-tier adaptive visual-route
    budgets (`8/2000µs`, `4/1200µs`, `2/600µs`, `1/250µs` under slow guard);
    verified in `Test-FrameGuard.ps1` (22 checks).
  - `UnitOrders.h/.cpp`: cached `IFace_IsActive("StatusPanel")` once per UI tick
    and gated 6 pure-editor helpers behind `editing || m_EditorUiWasOpen ||
    !m_EditorUiSynced` (keeping `editorsave::Update` active for post-editor
    previews).
  - `VrvLog.cpp`: persistent shared Win32 `CreateFileW` (`FILE_APPEND_DATA`,
    shared read/write/delete) with stack-formatted single `WriteFile` and
    in-memory 4 MB rollover tracking; verified in `Test-LocalSettings.ps1`
    (all 13 sessions including 4 MB rollover).
- **Archive & defaults hygiene**: Audited all 8 changed
  `mod/Data/vrv_defaults_*.bin` files; restored 7 runtime-contaminated personal
  state blobs (`0002`, `0003`, `0052`, `0059`, `0062`, `0063`, `0211`) to
  `HEAD`, retaining only intentional `mod/Data/vrv_defaults_0060.bin`
  (`vrv_shell_prefs.cfg`).

Offline verification:
- `tools/Test-TacticalOrders.ps1 -Jobs 6 -NoFailFast`: **PASS 140 of 140 scripts**
  (including new `Test-VisualRouteScheduler.ps1`, `Test-DrapedRouteCache.ps1`,
  `Test-WorldObjectIndex.ps1`, plus `Test-PackageData.ps1 -Builder native` and
  `-Builder release`, `Test-Publishable.ps1`, `Test-SatelliteRts.ps1`,
  `Test-EngineEvents.ps1`, `Test-Preferences.ps1`, `Test-LocalSettings.ps1`).
- `build.cmd native`: **EXIT=0**, all 38 pre-build gates PASS, built all 6 native
  DLLs cleanly into `build/native`:
  - `Strategy02.dll` (`6,784,000` bytes): `d842ba542ed612d4be68025126a3db55828f7a06b1bbcc80d1e14f752da97f3d`
  - `Instant.dll` (`6,738,944` bytes): `64ffab688c63ed032546a97f89cfb3f038abc3d3004099d0238a19a7fc33290f`
  - `deathmatch01.dll` (`2,483,200` bytes): `cad122930d2cda93740944c446ab72512fd03fefb6c7cb96f0affda63e31fb1f`
  - `mpinstant.dll` (`2,488,832` bytes): `86f7678118f6c2a6b5c29d3810cd9dd6a3c1ebcc772d121726ab20a1807bcaa8`
  - `StratCTF.dll` (`2,475,520` bytes): `ac2dec74590144bdd475c38ca0716e8f5a3496e53afcab83c5ce1d7e6a068b61`
  - `VrvPrepare.dll` (`1,467,392` bytes): `a10ba20f1e2ffe3ccb87eb07a72606d56b26ae62b23367e6552e70a7a325068b`

**Live status: `LIVE_UNVERIFIED`.** No `battlezone2.exe` process was launched on
the owner desktop. Live FPS, construction lag, visual screenshot parity, and the
customer 1–2 FPS issue on White as Snow / Chilli remain unverified and are not
claimed resolved until controlled live measurements and customer attribution are
gathered.

## Recursive Audit III — repair, Phase II indexing/rendering, attribution & benchmarks (6 December 2026)

All nine findings from `SAIHANDOFF-VRV-PERFORMANCE-RECURSIVE-AUDIT-III-2.md`
were addressed and verified offline (`OFFLINE_VERIFIED`, `LIVE_UNVERIFIED`,
customer 1–2 FPS incident remains OPEN pending live attribution):

- **P0-01 — Heap-mutation cancellation defect repaired** (`src/shared/VisualRouteScheduler.h`).
  Independently reproduced `FAIL trial 4: disappeared unit 2 remains; 8 pending`.
  `PruneUnseenConsumers()` and `CancelUnit()` now collect matching stable slot
  indices into a bounded stack buffer in a read-only pass before invoking
  `RemoveSlot()`, eliminating sift-up/sift-down migration skips. Added
  `CheckInvariants()` verifying both heaps, `minPos`/`maxPos`, open-addressing
  hash table, tombstone count, free list, and `activeCount`. Permanent
  regression coverage in `VisualRouteSchedulerTests.cpp` includes the exact
  10,000-trial reproducer, randomized priorities, multi-leg `CancelUnit`, handle
  reuse, full-capacity (512) cancellation, and a 300-step differential
  comparison against a reference set verifying zero cancelled native work.
- **P1-02 — Cross-tier scheduler fairness** (`src/shared/VisualRouteScheduler.h`).
  Replaced strict `isStale` boolean dominance in `BetterPriority` /
  `BetterPriorityTuple` with bounded `EffectivePrioritySeq = lastServedSeq +
  (isStale ? 8 : 0)` plus `PickNextSlot()` streak caps (`kMaxConsecutiveFreshServed = 3`
  >= 25% share vs moving misses, `kMaxConsecutiveFreshNew = 7` >= 12.5% share vs
  brand-new miss floods, `kMaxConsecutiveStale = 3` >= 25% share for fresh misses).
  Added per-class pending age metrics (`oldestFreshRouteAgeUs`,
  `oldestStaleRouteAgeUs`, `oldestFreshApproachAgeUs`, `oldestStaleApproachAgeUs`)
  and `servedFresh`/`servedStale`/`servedApproach`.
  - **Achievable fairness guarantees & workload bounds**: Under `<= 512` active
    consumers, neither fresh misses nor stale refreshes can starve (at least
    1-in-4 serves against moving misses and 1-in-8 against brand-new floods,
    even under critical `maxCallsPerFlush == 1`). Under `> 512` concurrent
    overflow (up to `8,192` distinct IDs without 4-way `servedHistory` collision),
    distinct IDs rotate round-robin via `lastServedSeq`. Under permanent overload
    where distinct arrival rate exceeds sustainable native A* throughput, wait
    latency necessarily grows with `N / throughput` (no impossible throughput is
    claimed).
- **P1-05 — Critical performance budget & circuit breaker** (`VisualRouteScheduler.h`,
  `FrameGuard.h`, `PerformanceCapture.h`, `CaptureHost.h`, `SatelliteRtsHost.cpp`).
  Explicitly distinguishes issuing budget (`lastIssuingBudgetUs`), actual
  non-preemptible native call execution (`actualNativeExec`), overshoot
  (`budgetOvershootCount`/`MaxUs`), deferred flushes/jobs (`circuitDeferredFlushes`/
  `circuitDeferredJobs`), and controlled recovery latency (`circuitRecoveryLastUs`/
  `MaxUs`). No hard execution budget is claimed for non-preemptible engine calls.
  When actual native calls repeatedly overshoot (or once severely >= 1 ms under
  `frameGuardSlow`), the visual route circuit breaker trips `OPEN` (0.5 s base
  exponential backoff up to 8 s), executes zero cosmetic native calls while
  preserving cached/stale route snapshots and pending queue items, probes with 1
  call in `HALF_OPEN`, and closes cleanly on recovery. Authoritative
  `EngineRigApproach.h` pathfinding is untouched. `FrameGuard` now prefers
  measured DXGI Present intervals (`PresentSample`) when fresh (<= 1 s) over
  coarse UI tick deltas.
- **P0-09 — Native engine performance attribution** (`src/shared/FrameAttribution.h`,
  `DllBase.cpp`, `UnitOrders.cpp`, `SatelliteRtsHost.cpp`, `EngineRigApproach.h`,
  `CaptureHost.h`, `WorkshopBootstrap.cpp`, `tools/vrv-perf-etw.wprp`).
  Implemented a 14-bucket nesting-aware exclusive/inclusive attribution model
  (`DllUpdate`, `MissionExecute`, `NativeAi`, `NativeSimulation`,
  `NativePhysics`, `NativeNavigation`, `NativeBuilderPlanPath`, `RenderPrep`,
  `HookOutsideUpdate`, `NativeRendering`, `DxgiPresentWait`, `GpuExecution`,
  `FilesystemVfs`, `Unattributed`). Thread-local scope stacking guarantees zero
  double-counting of inclusive timings; `DxgiPresentWait` never populates
  `GpuExecution`; unhooked engine buckets stay honestly unmeasured in-process
  and are paired with `tools/vrv-perf-etw.wprp` (Windows Performance Recorder
  CPU sampling + CSwitch + FileIO + DXGI/D3D11/DxgKrnl GPU queues) to resolve
  the customer 805–849 ms unattributed frame residual in live WPA traces without
  blindly patching undocumented engine code. Verified in `Test-FrameAttribution.ps1`
  (42 checks Debug+Release).
- **P1-03 — World Object Index Phase II** (`src/shared/WorldObjectIndex.h`,
  `src/shared/ObjectScan.h`, `DllBase.cpp`, `Portals.cpp`, `HuntTactics.cpp`,
  `UnitDefense.cpp`, `CpuDirector.cpp`).
  - Removed all `reinterpret_cast` between `std::vector` specializations (exact
    32-bit `int` `Handle` enforced by `static_assert(std::is_same<HandleT, int>)`).
  - Established BZCC `DeleteObject` pre-removal ordering (objects remain live in
    `GetAllGameObjectHandles` during `DeleteObject` callbacks) and added
    `BeginDeleteObject` / `EndDeleteObject` passthrough + post-exit invalidation
    so queries inside `Mission->DeleteObject` can never poison the cache with a
    ghost handle.
  - Added explicit `std::recursive_mutex` threading contract and eliminated
    `static std::vector<Candidate> found` in `ObjectScan.h` for nested-query safety.
  - Implemented per-world `128 m` uniform spatial hash grid (`SpatialCandidateIndex`)
    indexing all `IsCraftOrPerson` handles (including neutral `team == 0` craft)
    with live re-check of `IsAlive2`/`GetTeamNum`/`GetPosition`/`Get_GOClass` on
    only the nearby cell subset, plus `InvalidateSpatial` on mid-turn `SetPosition`
    teleports (`Portals.cpp`, `DllBase.cpp`).
  - Remaining direct `GetAllGameObjectHandles` caller classification:
    - Migrated to `CopyHandles` / Phase II spatial index: `ObjectScan.h`,
      `SatelliteRtsHost.cpp`, `AvionicsHost.cpp`, `CombatVisualsHost.h`,
      `HealAll.cpp`, `UnitDefense.cpp`, `CpuTactics.cpp`, `AiDispatch.cpp`,
      `CpuDirector.cpp`, `HuntTactics.cpp`, `UnitOrders.cpp` (hot loops).
    - Kept fresh authoritative enumeration: `EditorSaveHost.cpp`,
      `EditorTerrainHost.cpp`, `EditorTerrainTest.cpp`, `SoundPointsHost.cpp`,
      `ChillzoneHost.h`, `ComBunkerToggle.h` (one-shot/editor mutations).
    - Diagnostic / test-only: `SyncTrace.h`, `UnitOrders.cpp` (slow-frame count
      diagnostic), `ArmoryMineProbe.h`, `VrvTestHooks.h`.
  - Verified in `Test-WorldObjectIndex.ps1` (635 checks Debug+Release across
    `100, 500, 1000, 2500, 5000` objects, sparse/dense, cell boundaries,
    morphing, team changes, equal-distance ties, RNG parity, pre-removal delete,
    nested queries, and multi-world isolation).
- **P1-04 & P1-08 — Terrain cache invalidation & geometry rendering Phase II**
  (`src/shared/DrapedRouteCache.h`, `src/shared/GotoMarker.h`,
  `src/shared/EngineMapRoutes.h`, `SatelliteRtsHost.cpp`, `DllBase.cpp`,
  `EditorTerrainHost.cpp`).
  - Fixed `DllBase::DeleteObject` building removal to pass `terrainChanged = true`,
    connected `EditorTerrainHost::StepGround` live edits to `InvalidateRouteCache()`,
    snapped `RibbonGeometryCache` dependency AABBs to exact enclosing 2 m bilinear
    terrain grid vertices, and added bounded staggered 15 s per-entry TTL fallback
    in both `TerrainCellCache` and `RibbonGeometryCache` (self-healing unnotified
    terrain mutations without global flushes).
  - Fixed a T-1068 victim-selection bug in `RibbonGeometryCache` where an occupied
    first probe slot prevented empty probe slots from being used. Upgraded to
    `1,024`-slot 8-probe `RibbonGeometryCache` + `8,192`-slot 2-way `TerrainCellCache`
    with Murmur3 finalizers, persistent pre-baked static solid meshes (`style == 0`),
    pre-validated patterned cliff flags, optional `ViewBounds2D` frustum culling
    preserving exact dash phase, and O(1) versioned radar snapshot caching in
    `GotoMarker.h` / `EngineMapRoutes.h` (eliminating per-frame FNV-1a route hashing).
  - Verified in `Test-DrapedRouteCache.ps1` (50 checks Debug+Release).
- **P1-06 — Complete presentation resource pipeline** (`src/shared/PresentationDiskCache.h`,
  `WorkshopBootstrap.cpp`, `DamageDirectionHost.cpp`, `HitmarkerHost.cpp`,
  `KillfeedHost.cpp`).
  - Added atomic, checksum-verified, dependency-keyed persistent disk bundle cache
    (`DiskBundleCache` with fast 32-bit-word-stride 64-bit digest and bounded slot
    caps) for Damage Direction 12-atlas bundles, Hitmarker style bundles, and
    Killfeed tinted reticle sheets (keyed on exact tinted source pixels so missing
    or modified pack sheets never serve stale assets).
  - Added content-digest write deduplication and skip of redundant VFS re-indexing
    in `WorkshopBootstrap.cpp`, independent `write / VFS index / CFG exec` timing
    logs attributed to `AttrBucket::FilesystemVfs`, and `RecoveryPacer` (250 ms
    cooldown spacing secondary recovery mounts after `FrameGuard` release).
  - Verified in `Test-PresentationPipeline.ps1` (116 checks Debug+Release),
    `Test-Hitmarker.ps1`, `Test-DamageDirection.ps1`, and `Test-Killfeed.ps1`.
- **P1-07 — Bounded asynchronous logging pipeline** (`src/shared/VrvLog.h`,
  `src/shared/VrvLog.cpp`, `DllBase.cpp`).
  - Moved `vsnprintf` formatting and `vrv::profile::Folder()` resolution outside
    the log mutex. Implemented bounded asynchronous logging (`1,024` entries /
    `2 MiB` cap) enabled during active missions (`DllBase::InitialSetup`/`Load`
    -> `PostRun`), coalescing batches up to 64 KB per `WriteFile` and running 4 MB
    rollover + `Archive` + `Prune` off the simulation/render threads, with explicit
    `[VRV log] dropped ...` backpressure accounting and crash-safe synchronous
    `VrvLogCritical` + `VrvLogFlush`.
  - Verified in `Test-LoggingPipeline.ps1` (510 Debug / 511 Release checks) and
    `Test-LocalSettings.ps1` (all 13 sessions including 4 MB rollover).

### Offline Release Benchmark Campaign (`tools/Bench-VrvPerformance.ps1`, MSVC x86 `/O2`)

All measurements below are real wall-clock subsystem timings in Release builds
(not live FPS claims):

| Subsystem / Workload | Median | P95 | P99 | Allocs/iter | Measured Result |
| --- | ---: | ---: | ---: | ---: | --- |
| Scheduler: 512 admit + 256 P0-01 prune | 133.7 µs | 158.7 µs | 192.0 µs | 0 | Zero heap allocs, P0-01 safe |
| Scheduler: 2,048-req 4× overflow | 183.7 µs | 231.8 µs | 244.3 µs | 0 | Bounded 512 slots |
| RouteCache: 256 warm hits | 36.6 µs | 123.3 µs | 213.0 µs | 0 | 0.14 µs / hit |
| RouteCache: 256 cold misses + enqueue | 81.0 µs | 112.6 µs | 205.2 µs | 0 | Admitted to fair dual-heap |
| Geometry: 200 solid spans BEFORE uncached | 208.9 µs | 263.4 µs | 553.8 µs | 1 | Per-frame terrain + cliff |
| Geometry: 200 solid spans AFTER Phase II | 41.5 µs | 68.4 µs | 81.0 µs | 0 | **5.03× speedup** (0 allocs) |
| Spatial `N=500` (50 queries) BEFORE → AFTER | 60.4 → 9.9 µs | 70.1 → 10.7 µs | 149.1 → 14.0 µs | 1 → 5 | **6.10× speedup** (1.6/500 cands) |
| Spatial `N=1000` (50 queries) BEFORE → AFTER | 145.2 → 16.8 µs | 376.7 → 104.3 µs | 877.4 → 461.7 µs | 1 → 7 | **8.64× speedup** (3.9/1000 cands) |
| Spatial `N=2500` (50 queries) BEFORE → AFTER | 238.1 → 20.4 µs | 384.1 → 33.1 µs | 392.4 → 40.3 µs | 1 → 8 | **11.67× speedup** (8.9/2500 cands) |
| Spatial `N=5000` (50 queries) BEFORE → AFTER | 540.4 → 56.3 µs | 1070.9 → 91.1 µs | 1073.3 → 163.7 µs | 1 → 9 | **9.60× speedup** (16.5/5000 cands) |
| Logging: 200 lines BEFORE sync → AFTER async | 1075.2 → 404.0 µs | 1453.5 → 507.7 µs | 1567.6 → 550.4 µs | 400 → 845 | **2.66× caller speedup** (418 vs 3400 `WriteFile`s) |
| Resources: DamageDir 12 atlases COLD → WARM disk | 31.32 → 11.56 ms | 32.93 → 17.55 ms | 32.93 → 19.10 ms | 2818 → 44 | **2.71× speedup**, 64× fewer allocs (6.4 MB) |

### Reproducible Live Acceptance & ETW Attribution Protocol (`LIVE_UNVERIFIED`)

Do **not** launch `battlezone2.exe` on the owner desktop without explicit
authorization. Once authorized, execute controlled A/B runs comparing baseline
installed DLLs vs candidate `build/native` DLLs on identical maps, settings,
resolution, MSAA, LOD, Killfeed, and chip toggles:

1. **Record binary & map identity**: SHA-256 of all loaded mission DLLs from
   `(Get-Process battlezone2).Modules`, map `.bzn` SHA-256, graphics line, and
   `VRV-preferences.txt` / `Killfeed/settings.txt`.
2. **Capture native + in-process + ETW attribution**:
   - Start WPR (elevated): `wpr -start vrv\tools\vrv-perf-etw.wprp!VrvPerfAttribution -filemode`
   - Run `tools/Measure-VrvMission.ps1 <map> -DllOverrideDir build/native -Dxgi` with
     `VRV_PERF_CAPTURE=120` (for `VRV-performance-*.csv` Present intervals + `Frame:`
     14-bucket `excl(ms)` lines + `Satellite routes:` + `Presentation:` write/VFS/CFG splits).
   - Stop WPR: `wpr -stop build\performance\<scenario>.etl` and open in WPA with
     VRV PDBs and `vrv/docs/engine/SYMBOL-INDEX.md` to split `Unattributed` into
     `NativeAi`, `NativeSimulation`, `NativePhysics`, `NativeRendering`, and
     DxgKrnl `GpuExecution`.
3. **Scenario matrix** (cold profile and warm profile separately):
   - Maps: `whiteassnow.bzn`, `chilli.bzn`
   - Workloads: idle, single constructor, multiple constructors, heavy combat,
     dense route overlays (50+ active units, Satellite + Map Radar + FPS), SP/IA,
     paired MPI, save/load round-trip, and >= 20 min soak.
4. **Keep local Ryzen 7 5800X / RTX 3060 measurements strictly separate from
   customer Ryzen 5 4500 / RTX 4060 reproduction.** Do not close the customer
   1–2 FPS incident until live attribution resolves the 805–849 ms episode.

### Audit III Native Build Artifacts (`build.cmd native`, EXIT=0, all 38 pre-build gates PASS)

- `Strategy02.dll` (`7,029,760` bytes): `cb541f5d5a59204fdf89f550c1f390bb374c9cbc1334c50c8a812b6f33d595ee`
- `Instant.dll` (`6,984,192` bytes): `f885f5e2c278f9c98b49a2e3c826d0e94731143d36b48086016384ce637de6cf`
- `deathmatch01.dll` (`2,716,160` bytes): `2c5d115d16eff4aa55123c6bb813c877caef962dd4862b2caad197622b2c8f61`
- `mpinstant.dll` (`2,721,792` bytes): `36d4f9eaa4b50558a747698e2ac6dd942a3a6df65f3813ae3cdf9b090d090cd8`
- `StratCTF.dll` (`2,708,480` bytes): `5af1a75458cc96ed2addd772defcae249991b4dd3f546bcca25819003e58b23c`
- `VrvPrepare.dll` (`1,478,656` bytes): `12658743a646ae100180d0f6a6cb7fc146606b4ee87547192529ebde5e02103b`

---

## Recursive Audit V — Hardening, Integrity & Parity (`0.4.9b`)

**Verdict:** `OFFLINE_VERIFIED` | **`LIVE_UNVERIFIED`** | **`CUSTOMER_INCIDENT_OPEN`**

### Build Identity & Final Verified Native Artifacts (`build.cmd native` + `Build-Latest.ps1`)

- **Version:** `0.4.9b`
- **Build ID:** `0.4.9b+native.dc5cd69741ed-dirty.20261206T050402Z`
- **Pre-build gates:** All 40 gates PASS (`build.cmd native` EXIT=0)
- **Manifest:** `vrv/build/native/vrv-build-manifest.json` (strict 6-module manifest, packaged into `dist/workshop/VRV/VRV/Missions/vrv-build-manifest.json`)
- **Workshop package:** `dist/workshop/VRV` (`7,455` files), `dist/VRV.zip` SHA-256 `1a46854ca673102f52912fc2b716fe56a268a028b5e7b70330e8c8026f9abd08`
- **Deploy verification (`Verify-VrvDeploy.ps1`):**
  - `BUILD_PASS` (`build/native` 6/6 match)
  - `DEPLOY_PASS [dist-package]` (`dist/workshop/VRV/VRV/Missions` 6/6 match)
  - `DEPLOY_STALE [steam-workshop]` (`3820486276` intentionally untouched / pending owner upload; strict mode returns `EXIT=4`, `-OptionalWorkshop` returns `EXIT=0`)
  - `RUNTIME_UNVERIFIED` (game not launched without explicit authorization)

| Module | Size (bytes) | SHA-256 |
|---|---:|---|
| `Strategy02.dll` | 7,204,864 | `0112bbd16a0328ec567a42207a8f6b8d5c1b6b508841a36db356bf7904d1fc61` |
| `Instant.dll` | 7,159,296 | `e641aeb5499a53d01558fbfcba733e5b6db6874a53265d7b130592232d3edf87` |
| `deathmatch01.dll` | 2,742,784 | `114735dbd4578c8aa48af989b5e27553c5f0a62ea18017746db75f66c9bfd3ea` |
| `mpinstant.dll` | 2,748,928 | `46e00aba38a41a9010247caed6f21da0877bbde3f0f91f6f3042809dc6d03eed` |
| `StratCTF.dll` | 2,735,104 | `c336f52ae7ea94d2145f81e168139aaed24f9fc9c1b6dfe9222492a78a4346e9` |
| `VrvPrepare.dll` | 1,500,160 | `20c6a4753e7b481e2f07c46264e4c830a5c50deff5f6b621ebecd028f23e4ade` |

### Completed Audit V Repairs & Evidence

1. **P0-01 + P0-02 + P0-03 + P0-04 (`src/shared/RuntimeProjectionCache.h`, `src/shared/WorkshopBootstrap.cpp`):**
   - Migrated schema to `VRV_PROJCACHE_V2` (`ProjectionCache-v2`), explicitly rejecting legacy `VRV_PROJCACHE_V1`.
   - Implemented portable streaming FIPS 180-4 SHA-256 (bounded 64 KB buffer per worker, up to 4 workers = ≤ 256 KB verification memory) verifying every cached file, manifest body, external dependency (`LodCache/lods.list`, `LodCache/*.msh`, `bz2r_res/datapak/audio/weapon.wav`, `VRV-bz2.txt`, BZ2 `*.pak`), and effective VFS resource dependency (`VfsDep` positive and negative probes).
   - Enforced exact output-set directory validation (`FindFirstFileExW(FindExInfoBasic | FIND_FIRST_EX_LARGE_FETCH)` on Windows) whitelisting only `manifest.bin` and `COMPLETE`, rejecting unmanifested files, nested directories, symlinks/junctions, unsafe names, and duplicate or case-insensitive filename collisions.
   - Replaced delete-then-rename with immutable generation folders (`cache-<keyHex>-g<genHex>`), single non-replacing rename under `.publish.lock`, and active OS-enforced consumer/producer leases stored outside cache directories (`ProjectionCache-v2/leases/`) so live mounted generations and active staging dirs are never deleted by `SweepAndPrune` or concurrent producers.
   - `Test-RuntimeProjectionCache.ps1`: **125/125 PASS** (Debug + Release, `/W4 /WX`).
2. **P1-05 (`src/shared/BuildProvenance.h`, `src/shared/DllBase.cpp`, `src/shared/MapPreparation.cpp`, `tools/New-BuildIdentity.ps1`, `tools/Verify-VrvDeploy.ps1`):**
   - Separated independent `LoadedModuleStatus`, `ManifestStatus`, and `DeploymentStatus`; missing siblings now report `LOADED_MODULE_MATCH_MISSING_SIBLINGS` instead of `LOADED_BUILD_MATCH` and log both `mismatched=` and `missing=` in `VRV.log`.
   - Hardened C++ and PowerShell JSON manifest parsers against malformed JSON, duplicate top-level keys, duplicate module names, invalid SHA-256 strings, and incomplete (<6) module sets.
   - Refactored `Verify-VrvDeploy.ps1` to return pure structured target objects internally and enforce nonzero exit codes (`1` build fail, `2` missing/unreadable log, `3` runtime provenance mismatch, `4` deploy fail).
   - `Test-BuildProvenance.ps1`: **43/43 C++ checks (Debug + Release) + 14/14 PowerShell regression checks across all 12 handoff scenarios PASS**.
3. **P1-06 (`src/shared/WorkshopBootstrap.cpp`, `tools/tests/RuntimeProjectionCacheTests.cpp`):**
   - Stripped mission-specific `vrvrfx_*` shadow names from BOTH `cachedImpacts` and `cachedBlasts` before caching; added `classicFxActive` (`classicfx==1 && !(networkMode && CountPlayers()>1)`) and `lodProjected` (`wantLods || networkMode`) to `depKey` so solo/local visual settings cannot leak into multi-player MPI caches; tracked `LodCache`, BZ2 PAKs, and effective VFS reads for warm/cold parity.
4. **P1-07 (`src/shared/KillfeedUi.h`, `src/shared/KillfeedHost.cpp`, `src/shared/WorkshopBootstrap.cpp`):**
   - Eliminated redundant `IFace_ExecScaled` on already-live cached layouts in both `KillfeedHost::BuildHud` and `UseKillfeedFiles` (0 CFG execs when reusing live persistent controls).
   - Pruned unreachable controls from `HudConfig` and `LeafChildren` (active `TeamPalette` groups + fallback, optional `Death`/`Cause`/`Outcome*`, background/own-highlight/fade switches) with full visual and feature parity.
   - `Test-Killfeed.ps1`: **31 + 8,094 + 30,027 PASS** (Debug + Release) + 47 DDS icons verified.
5. **P1-08 (`src/shared/FrameAttribution.h`, `src/shared/PerformanceCapture.h`, `src/shared/CaptureHost.h`):**
   - Separated owner/render-thread frame-wall exclusive accounting from off-thread concurrent synchronous scopes (`workerExclusiveUs` / `offThreadExclusiveUs` / `cpuThreadTotalUs`).
   - Fixed nested/interleaved `FrameAttribution` instance stack lookup (`FindTopOwnedIndex`).
   - Added `IDXGISwapChain*` identity tracking for automatic cadence reset on swap-chain/device recreation and hardened occlusion/focus recovery (`DXGI_STATUS_OCCLUDED`) across both live telemetry and CSV capture.
   - `Test-FrameAttribution.ps1`: **160/160 PASS** (Debug + Release); `Test-FrameGuard.ps1`: **32/32 PASS**; `Test-VideoFrameExport.ps1`: **10,311/10,311 PASS** (Debug + Release).
6. **P0-09 Tooling (`tools/Compare-VrvLiveSessions.ps1`):**
   - Added read-only offline comparison helper for owner-run live captures (`VRV.log` + Present CSV) without launching `battlezone2.exe`.

### Audit V Offline Benchmarks (`/O2`, Release x86)

- **100.00 MiB Projection Cache Integrity Benchmark (5,755 files, full streaming SHA-256 + exact directory validation + lease):**
  - Cold publish (5,755 files, 100.00 MiB): **2,909.8 ms** (`34.4 MiB/s`)
  - Warm `TryLoad` full SHA-256 verify — before NTFS/parallel optimization (single-threaded + 17,265 `GetFileAttributesW`): **7,396.0 ms** (`13.5 MiB/s`)
  - Warm `TryLoad` full SHA-256 verify — after `FindFirstFileExW(FindExInfoBasic | FIND_FIRST_EX_LARGE_FETCH)` + 4-worker bounded 64 KB SHA-256: **399.2 ms median** (`399.2 / 440.7 / 376.1 ms`, **`250.5 MiB/s`**, **18.5x speedup**, vs ~9.7 s cold mission projection)
- **Killfeed `HudConfig` Control Count (52 real icons + 91 real `sprite.stb` reticles):**
  - Full 16-team fallback: **6,401** `CreateControl` (`823.6 KB`)
  - Active 3-team `TeamPalette` + fallback: **5,681** `CreateControl` (`690.8 KB`, **-720 controls / -132.8 KB**)
  - Active 3-team without fade: **1,421** `CreateControl` (`175.7 KB`)
  - Minimal (no fade, no bg, no highlight): **1,016** `CreateControl` (`135.8 KB`)
  - Live identical layout reuse: **0** `IFace_ExecScaled` calls
- **`Bench-VrvPerformance.ps1` (`/O2`):**
  - `PresentTelemetry (1000 frames, CSV off)`: **0.137 us/present** (0 allocs, lock-free)
  - `Spatial N=5000 (50q)`: **832.3 us -> 63.8 us** (**13.05x**)
  - `Geometry (200 solid spans)`: **208.6 us -> 40.7 us** (**5.13x**, 0 allocs)
  - `Logging (200 lines)`: **1,371.2 us -> 503.6 us** (**2.72x**)
  - `DamageDir 12 atlases warm disk`: **22.7 ms -> 9.0 ms** (**2.52x**)
  - `RuntimeCache (500 files, 5 MiB) warm SHA-256 verify vs cold publish`: **670.7 ms -> 185.4 ms** (**3.62x**)

### Remaining Live Validation Requirements (Owner-Run Only)

Live performance incidents (`whiteassnow.bzn` / `chilli.bzn` sustained 1–2 FPS, `Wireless.bzn` 264.5 ms gameplay / 348 ms Escape slow-frame median) remain **OPEN (`LIVE_UNVERIFIED`, `CUSTOMER_INCIDENT_OPEN`)** until verified with owner-authorized live sessions:
1. Deploy/test build `0.4.9b+native.dc5cd69741ed-dirty.20261206T050402Z` (`dist/workshop/VRV` or `-DllOverrideDir build/native`) and verify `Verify-VrvDeploy.ps1 -RuntimeLog <VRV.log>` returns `LOADED_BUILD_MATCH`.
2. Capture cold and warm runs with `Measure-VrvMission.ps1 <map> -DllOverrideDir build/native -Trace -Dxgi` and WPR (`vrv-perf-etw.wprp!VrvPerfAttribution`).
3. Compare baseline vs candidate captures with `Compare-VrvLiveSessions.ps1`.

---

## Recursive Audit VI — Concurrency, Forensic Tooling, Effective Dependencies & End-to-End Warm Speed (`0.4.9b`)

**Verdict:** `OFFLINE_VERIFIED` | **`LIVE_UNVERIFIED`** | **`CUSTOMER_INCIDENT_OPEN`**

### Build Identity & Final Verified Native Artifacts (`Build-Latest.ps1 -SkipArt -ForceDll`)

- **Version:** `0.4.9b`
- **Build ID:** `0.4.9b+native.dc5cd69741ed-dirty.20261206T162450Z`
- **Pre-build gates:** All 41 gates PASS (`build.cmd native` EXIT=0)
- **Manifest:** `vrv/build/native/vrv-build-manifest.json` (strict 6-module manifest, packaged into `dist/workshop/VRV/VRV/Missions/vrv-build-manifest.json`)
- **Workshop package:** `dist/workshop/VRV` (`7,455` files, `515,323 KB`, `Test-Publishable.ps1 -Path` PASS), `dist/VRV.zip` SHA-256 `56cf86b7ca167c6f9c30d9af273296b69329823e19e61f4ebb9c0d96837d8a8b`
- **Deploy verification (`Verify-VrvDeploy.ps1`):**
  - `BUILD_PASS` (`build/native` 6/6 match)
  - `DEPLOY_PASS [dist-package]` (`dist/workshop/VRV/VRV/Missions` 6/6 match)
  - `DEPLOY_STALE [steam-workshop]` (`3820486276` intentionally untouched pending explicit owner upload; strict mode `EXIT=4`, `-OptionalWorkshop` `EXIT=0`)
  - `RUNTIME_UNVERIFIED` (game not launched without explicit owner authorization)
- **Full suite (`Test-TacticalOrders.ps1 -NoFailFast`):** `144/145` scripts PASS after repairing 6 stale C++ test-harness fixtures and a fail-closed `UseKillfeedFiles` stream/existence check bug caught by `Test-RuntimeUi.ps1` (`Test-WorkshopSetup.ps1` alone fails because Steam release texts remain `0.4.9a` pending owner release notes).

| Module | Size (bytes) | SHA-256 |
|---|---:|---|
| `Strategy02.dll` | 7,244,288 | `62b1710b85eb5721c7b10bafead2f7d6a231030613821275008a2aba6fcda72f` |
| `Instant.dll` | 7,199,232 | `b96216edcdb82bcbcfff21949cc95ab1a0bfaae18654e7f894b20fa7c6953e43` |
| `deathmatch01.dll` | 2,742,784 | `f1d0bfddffddec2272b7432eee38402e03c4da0da6ec219a3d32ed2fadd4975b` |
| `mpinstant.dll` | 2,748,928 | `6cf3ec2f2c8d3eb12af47639a604f79c24978f41f19a9abc835dfa8b25e472d0` |
| `StratCTF.dll` | 2,735,104 | `f22b3d6ebf169fee5c5ecbf7d637ca88a5a23a157d5204e4b61eab519a1c8bd2` |
| `VrvPrepare.dll` | 1,500,160 | `d208fcab9751f79d1235d884917fc8fa51e153c4a430906841ade29eda24b946` |

### Completed Audit VI Repairs & Evidence

1. **P0-01 — Cache Lease / Eviction TOCTOU Race (`src/shared/RuntimeProjectionCache.h`, `tools/tests/RuntimeProjectionCacheTests.cpp`):**
   - Unified cross-process metadata coordination under non-recursive `detail::CoordLockGuard` (`.publish.lock`, reparse-point rejection, configurable timeout, `thread_local` recursion guard).
   - Replaced uncoordinated sweep-and-delete with **two-phase eviction** (`SweepAndPruneDetailed` / `SweepAndPrune`): Phase 1 under `CoordLockGuard` performs fail-closed lease enumeration (`ScanActiveLeasesAndCleanStaleChecked`), fail-closed top-level enumeration (`EnumerateTopLevelChecked`), and atomic quarantine rename (`victim -> evict-*` protected by an active sweeper lease, aborting safely if rename fails). Phase 2 outside `CoordLockGuard` performs recursive removal so slow deletions never block readers/publishers.
   - Serialized `TryLoad` candidate selection + `CacheLease::AcquireLocked` under `CoordLockGuard` (releasing the lock before SHA-256 verification, retrying cleanly on corrupt fallback or disappearance), and serialized `Publish` Phase 1 (staging lease + `stageDir`) and Phase 3 (generation scan + `manifest.bin`/`COMPLETE` + final lease + non-replacing rename + LRU touch) under `CoordLockGuard` while keeping Phase 2 file writes/hashing and post-publish sweep outside the lock.
   - Hardened `CacheLease::AcquireLocked` against recycled-PID `EEXIST`/`ERROR_FILE_EXISTS` collisions and `TouchLruMarker` with shared access on Windows.
   - Verified in `Test-RuntimeProjectionCache.ps1`: **236 checks PASS** (Debug + Release, `/W4 /WX`), including all 13 deterministic interleaving scenarios (exact Audit VI reproducer) and native Windows separate-process (`CreateProcessW`/`TerminateProcess`) crash, timeout, and 4-process concurrency stress tests.
2. **P0-02 — Live Session Performance Comparison Analyzer (`tools/Compare-VrvLiveSessions.ps1`, `tools/Test-CompareLiveSessions.ps1`, `tools/tests/fixtures/historical-*.log`):**
   - Fixed false-zero parsing across legacy `Frame:`, current `Frame:` (`objIdx` + 14-bucket `excl(ms)`), and native `Program took Nms for 1.0f render cycle` + `Updated N turns at once` logs.
   - Separated explicit `Gameplay` / `Escape` / `Unknown` states using `Escape: enter/leave`, `Escape UI: open 1/0`, and native `[Mission] Entering run code [RUN]/[ESCAPE]/[ABORT]` transitions (never conflating `turns=0` with Escape), reporting per-state/per-origin counts, min/median/max, zero-turn counts, and bucket stats explicitly labeled as threshold-filtered only.
   - Implemented strict Present CSV validation (`elapsed_us,frame_us,present_us`, rejecting missing/duplicate columns, empty files, NaN/non-numeric, non-positive `frame_us`, non-monotonic `elapsed_us` with exit code `2`) and separated `DIAGNOSTIC_ONLY` vs `ACCEPTANCE_VERIFIED` / `ACCEPTANCE_BLOCKED` (exit code `3` when provenance, CSVs, build IDs, map, duration, graphics settings, or scenarios do not match).
   - Verified on sanitized historical Wireless fixtures (`47` VRV Frame records, `29` zero-turn, Gameplay median `264.5 ms`, Escape median `348 ms`) and in `Test-CompareLiveSessions.ps1`: **49 checks PASS** (wired into `Test-TacticalOrders.ps1` and `build.cmd`).
3. **P1-03 — Unified BZ2 Classic Effective Source Dependencies (`src/shared/Bz2ClassicSource.h`, `src/shared/Bz2ClassicHost.h`, `src/shared/Bz2ClassicHost.cpp`, `src/shared/WorkshopBootstrap.cpp`, `tools/tests/Bz2ClassicTests.cpp`):**
   - Eliminated duplicated BZ2 directory/PAK resolution between `Bz2ClassicHost.cpp` and `WorkshopBootstrap.cpp`. Single `ResolveSource` + `FinalizeEvidence` returns exact `SourceDependencyEvidence` (explicit path, selected folder, candidate priority, consumed/negative/corrupt PAKs, consumed loose files, negative loose probes, `looseInventoryDigest`, canonical `selectionKey`, fail-closed `coverageComplete`).
   - Resolves once before `TryLoad`, injects `bz2sel` into `depKey`, records `trackedCandidatePaks` + `consumedLooseFiles` as verified `ExtDep`s, and bypasses cache whenever `!coverageComplete`.
   - Verified in `Test-Bz2Classic.ps1`: **117 checks PASS** (Debug + Release, `/W4 /WX`), covering all 7 precedence/invalidation scenarios plus unreadable-PAK fail-closed cache bypass.
4. **P1-04 — End-to-End Warm Projection Optimization & 13-Stage Instrumentation (`src/shared/RuntimeProjectionCache.h`, `src/shared/WorkshopBootstrap.cpp`, `tools/tests/PerformanceBenchmarks.cpp`):**
   - Added dynamically loaded Windows CNG `bcrypt.dll` hardware-accelerated SHA-256 (`FastSha256`) with bit-for-bit verified portable C++ fallback (**7.60× single-thread speedup**: `191.3 ms -> 25.2 ms` on 32 MiB, `1,272 MiB/s`).
   - Parallelized source root verification (splitting loose source vs archive passes within `<= 256 KB` scratch across `<= 4` workers) and parallelized `manifest.extDeps` verification in `TryLoad`.
   - Eliminated repeated VFS reads during cold generation via `gVfsBytesTracker` on raw `LoadFile` bytes, eliminated ~96.7 MB duplicate heap copy during `projected` partitioning (`std::move`), and replaced raw `VRV-prefs.txt` / `VRV-extras.txt` hashes with exact projection-affecting keys (`blackout`, `chips.*`, `classicfx`, `bz2sel`) so 161+ unrelated visual/camera/audio settings never invalidate the cache.
   - **Cache-group architecture decision:** Because eliminating unrelated preference-file churn prevents spurious invalidations across normal settings changes, retaining one atomic `ProjectionCache-v2` generation directory avoids extra native VFS `AddDirRecurse` mounts and cross-group consistency risk while keeping full end-to-end warm verification well under 250 ms offline.
   - Instrumented all 13 warm/cold stages in `WorkshopBootstrap.cpp` (`rootEnum`, `srcHash`, `arcHash`, `critVfs`, `outEnum`, `outHash`, `vfsDep`, `extDep`, `overlay`, `mount`, `wpnRef`, `audio`, `preload`).
5. **P1-05 — Killfeed Control-Pool Audit & Parity-Preserving Reductions (`src/shared/KillfeedReticle.h`, `src/shared/KillfeedUi.h`, `src/shared/KillfeedHost.cpp`, `tools/tests/KillfeedTests.cpp`, `tools/tests/KillfeedHostTests.cpp`):**
   - **Verified native 2.0.185 IFace API audit:** Verified APIs are `IFace_ExecScaled`, `IFace_Activate`/`Deactivate`, `IFace_SetString`, and `Vrv185IFaceSetPosition`. No public `IFace_SetTexture`, `IFace_SetColor`, or `IFace_SetSize` exists; `DefineColorGroup` applies only at `CreateControl` time; internal `IControl` texture/color/size struct offsets are unverified in live 2.0.185; overlapping semi-transparent `Bg`/`Own*` strips breaks alpha blending (`Opacity < 100%` or fade phases `P0..P2`). Therefore unverified memory hacks and alpha-breaking strip overlaps were rejected.
   - **Safe parity-preserving reductions:**
     - Pruned 29 unreachable animated reticle subframes (`.1`..`.6` siblings of `.0`) and deduplicated identical reticle rectangles (`gforce.0 -> gghost.0`), reducing stock `sprite.stb` reticles from `91 -> 61` unique controls/leaf (`-600` controls in solo).
     - Deduplicated identical-texture icon controls per slot via `CanonicalIconControl` (`craft.pilot -> craft.ispilo`, `-40` controls, and prevents unbounded alias bloat).
     - Added network-only pruning (`IsNetworkOn() && preview.empty()`) omitting unreachable `Own*`, `Ret*`, `W*`, `Cause`, and `K1+` controls and skipping reticle sheet decode/upload while seamlessly mounting full HUD on Preview.
   - Verified in `Test-Killfeed.ps1`: **31 + 8,102 + 30,033 checks PASS** (Debug + Release, `/W4 /WX`) + 47 DDS icons verified.

### Audit VI Offline Benchmarks (`/O2`, Release x86)

- **32 MiB Single-Thread SHA-256 (`Bench-VrvPerformance.ps1`):**
  - Portable C++ `Sha256`: `191.3 ms` (`167 MiB/s`)
  - CNG `FastSha256` (`bcrypt.dll`): **`25.2 ms`** (`1,272 MiB/s`, **7.60× speedup**, bit-for-bit identical)
- **Full-Scale P1-04 13-Stage Warm Projection Benchmark (`100.00 MiB` / `5,755` cached files + `16 MiB` src archives + `32 MiB` ext PAKs, `hwSha=1`, `peakScratch=256 KB`):**
  - Cold publish: `1,504.9 ms`
  - Warm offline total median: **`233.3 ms`** (`rootEnum=30.6 ms`, `srcHash=7.6 ms`, `arcHash=9.8 ms`, `critVfs=0.1 ms`, `outEnum=5.9 ms`, `outHash=130.8 ms` [vs `399.2 ms` Audit V and `7,396.0 ms` initial baseline], `extDep=32.2 ms`, `vfsDep=0.2 ms`)
- **500-file (5 MiB) Warm SHA-256 Verify vs Cold Publish:** `187.3 ms -> 15.4 ms` (**12.16× speedup**, vs `185.4 ms` in Audit V)
- **Killfeed `HudConfig` Control Count (real `vrv_killfeed_icons.txt` + stock `sprite.stb`):**

| Configuration | Audit V Controls (Bytes) | Audit VI Controls (Bytes) | Delta |
|---|---:|---:|---:|
| Full 16-team fallback | 6,401 (`823.6 KB`) | **5,761** (`754.3 KB`) | `-640` (`-10.0%`) |
| Active 3-team solo (`solo3`) | 5,681 (`690.8 KB`) | **5,041** (`618.3 KB`) | `-640` (`-11.3%`) |
| Active 3-team solo, no fade (`solo3_nofade`) | 1,421 (`175.7 KB`) | **1,261** (`157.3 KB`) | `-160` (`-11.3%`) |
| Active 3-team network/MPI (`net3`) | 5,681 (`690.8 KB`) | **1,921** (`234.4 KB`) | **`-3,760` (`-66.2%`, 0 reticle sheets)** |
| Live identical layout reuse | `0` `IFace_ExecScaled` | **`0`** `IFace_ExecScaled` | Preserved |

### Single Owner-Run Live Capture & Acceptance Workflow (`LIVE_UNVERIFIED`)

Do **not** launch `battlezone2.exe` or upload Workshop item `3820486276` without explicit owner authorization. Prioritize **`Wireless.bzn`**, **`whiteassnow.bzn`**, and **`chilli.bzn`** using build `0.4.9b+native.dc5cd69741ed-dirty.20261206T162450Z`:

1. **Optional WPR/ETW trace (elevated PowerShell):**
   ```powershell
   wpr -start vrv\tools\vrv-perf-etw.wprp!VrvPerfAttribution -filemode
   ```
2. **Cold baseline vs candidate runs (repeat per map: `Wireless.bzn`, `whiteassnow.bzn`, `chilli.bzn`):**
   ```powershell
   # Baseline (currently installed Workshop DLLs)
   powershell -NoProfile -ExecutionPolicy Bypass -File vrv\tools\Measure-VrvMission.ps1 Wireless.bzn -Trace -Dxgi
   # Candidate (fresh Audit VI DLLs without modifying Workshop 3820486276)
   powershell -NoProfile -ExecutionPolicy Bypass -File vrv\tools\Measure-VrvMission.ps1 Wireless.bzn -DllOverrideDir vrv\build\native -Trace -Dxgi
   # Warm-cache second launch (reuse VRVPerf-<id> profile name printed by cold run)
   powershell -NoProfile -ExecutionPolicy Bypass -File vrv\tools\Measure-VrvMission.ps1 Wireless.bzn -DllOverrideDir vrv\build\native -WarmProfile VRVPerf-<id> -Trace -Dxgi
   ```
   Also record interactive Escape-menu toggle and construction/base-building workloads under `-Trace` + WPR to isolate the 348 ms Escape / 264.5 ms Wireless / 805–849 ms customer episode.
3. **Stop WPR (if started):**
   ```powershell
   wpr -stop vrv\build\performance\vrv-attribution.etl
   ```
4. **Verify loaded runtime provenance & compare A/B acceptance:**
   ```powershell
   powershell -NoProfile -ExecutionPolicy Bypass -File vrv\tools\Verify-VrvDeploy.ps1 -OptionalWorkshop -RuntimeLog <candidate-runDir>\VRV.log
   powershell -NoProfile -ExecutionPolicy Bypass -File vrv\tools\Compare-VrvLiveSessions.ps1 -Mode Acceptance `
     -BaselineLog <base-runDir>\VRV.log -BaselineNativeLog <base-runDir>\Battlezone.log -BaselineCsv <base-runDir>\VRV-performance-*.csv `
     -CandidateLog <cand-runDir>\VRV.log -CandidateNativeLog <cand-runDir>\Battlezone.log -CandidateCsv <cand-runDir>\VRV-performance-*.csv `
     -ExpectedCandidateBuildId 0.4.9b+native.dc5cd69741ed-dirty.20261206T162450Z
   ```
5. **Status discipline:** Until live owner-run A/B captures confirm `LOADED_BUILD_MATCH` + `ACCEPTANCE_VERIFIED` and resolve the customer 1–2 FPS episode, status stays strictly **`OFFLINE_VERIFIED`**, **`LIVE_UNVERIFIED`**, **`CUSTOMER_INCIDENT_OPEN`**.

---

## Recursive Audit IV Follow-Up — Live `0.4.9b` Defect Audit & Hardening (7 December 2026)

**Verdict:** `OFFLINE_VERIFIED` | **`LIVE_UNVERIFIED`** (new build not yet launched) | **`CUSTOMER_INCIDENT_OPEN`**

### Build Identity & Final Verified Native Artifacts (`Build-Latest.ps1 -SkipArt -ForceDll`)

- **Version:** `0.4.9b`
- **Build ID:** `0.4.9b+native.28ec6fc2773e-dirty.20261207T024330Z`
- **Pre-build gates:** All 41 gates PASS (`build.cmd native` EXIT=0)
- **Workshop package:** `dist/workshop/VRV` (`7,456` files, `515,402 KB`, `Test-Publishable.ps1 -Path` PASS), `dist/VRV.zip` SHA-256 `e48684400c070e8b2739097ed70462fa4cf41bbb57d5f7f3739c431ec423bc7c`
- **Deploy verification (`Verify-VrvDeploy.ps1`):**
  - `BUILD_PASS` (`build/native` 6/6 DLLs + manifest)
  - `DEPLOY_PASS [dist-package]` (`dist/workshop/VRV/VRV/Missions` 6/6 DLLs + matching `vrv-build-manifest.json`)
  - `DEPLOY_STALE [steam-workshop]` (`3820486276` intentionally untouched pending explicit owner sync/upload; strict `EXIT=4`, `-OptionalWorkshop` `EXIT=0`)
  - `LOADED_BUILD_MISMATCH` (`EXIT=3`) verified on both historical `audit/VRV.log` (pre-0.4.9b, no provenance banner) and previous `0.4.9b` log (`20261206T231352Z`)

| Module | SHA-256 |
|---|---|
| `Strategy02.dll` | `653b71b85def4c63ecdbcf3d36f55c75e72ba6639e8691d0cc209987892508ac` |
| `Instant.dll` | `fe18113d22f5d9c624c20a6edfd8066671b8356058a4f66691c5b5355b9d19a5` |
| `deathmatch01.dll` | `1f335c6cf52d2f2170d16c2870a4706e9e6a07aded8b39aaa11ab7b6532e5a0a` |
| `mpinstant.dll` | `ee5aee9e690ee163150a25dee9ec513d893b80706f5a4f5c3333f962ffe05917` |
| `StratCTF.dll` | `95e7ad4ae6568eaa483fc9e0f9599a8abb6e9f0ee2298c491dd8b08254fb5bf6` |
| `VrvPrepare.dll` | `d7b04adc3210eea0f1cf51b009c98e74fe316151f71e7bc5bc3303ff592e8c37` |

### Live-Proven Defects Found & Repaired in This Pass

1. **P1-06 — Silent `ProjectionCache-v2` Publish Abort & 1.2–1.5 s `rootEnum` Bottleneck (`RuntimeProjectionCache.h`, `WorkshopBootstrap.cpp`, `RuntimeProjectionCacheTests.cpp`):**
   - Inspection of owner's live `0.4.9b` runs (`01:57`, `03:36`, `LOADED_BUILD_MATCH`) proved `Runtime\ProjectionCache-v2` was never created on disk despite paying `1,176–1,493 ms` in `rootEnum` + `144 ms` in `srcHash` on every launch.
   - Root cause: `detail::SafeLeafName()` only allowed `[a-zA-Z0-9_.-]`, rejecting real Workshop FE:R/VSR ODF names (`slamburst(not used).odf`, `xwormacar(unused).odf`, `xsalvocar(unused).odf`) that `RuntimeAi.h::SafeOdfName()` explicitly permits, returning `unsafe_filename_publish` before `create_directories(cacheRoot)` while `WorkshopBootstrap.cpp` logged nothing in the `else` branch.
   - Repaired `SafeLeafName()` to align with `SafeOdfName()` (permitting safe interior spaces and parentheses while strictly rejecting `<>:"/\|?*`, `..`, control/non-ASCII bytes, leading/trailing spaces/dots, and reserved metadata names), added mandatory logging of exact cache bypass/publish-failure reasons, and replaced `std::filesystem::recursive_directory_iterator` + per-file `GetFileAttributesW`/`relative` in `FingerprintSourceRootsVerified` with an iterative `FindFirstFileExW(FindExInfoBasic | FIND_FIRST_EX_LARGE_FETCH)` walk.
   - Real-roots Release x86 benchmark across all 11 installed roots (9 Workshop packs + `VRV` + `bz2r_res`): `rootEnum` dropped from `1,176–1,493 ms` (live `0.4.9b`) to **`110.7–125.0 ms`** (warm OS cache; `636.6 ms` cold OS cache; `223.4 ms` total across all 11 roots). `Test-RuntimeProjectionCache.ps1`: **254/254 PASS** (Debug + Release).
2. **P0-05 — Warm Killfeed Reticle Cache Bypassing WIC Decode & CPU Tint (`CrosshairHost.h/.cpp`, `KillfeedHost.cpp`, `KillfeedHostTests.cpp`):**
   - Live `0.4.9b` log still showed `Killfeed: prepared 10 reticle sheets, 10487240 bytes in 203 ms` because `SheetRaster()` decoded all 10 512×512 PNGs via WIC and CPU-tinted 2.6M pixels BEFORE checking `reticlecache-v1`.
   - Added `crosshair::ReticleSheetSourceSignature()` hashing raw compressed PNG/DDS source bytes + settled tint without WIC decode; `SheetRaster()` checks `reticlecache-v1` (`kf-sheet-v3`) first and reads dimensions from the DDS header, performing **0** WIC decodes on warm mission starts while invalidating deterministically on any pack, addon, or tint change. `Test-Killfeed.ps1`: **31 + 8,102 + 30,036 PASS** (Debug + Release); `Test-CrosshairSource.ps1`: **13/13 PASS** (Debug + Release).
3. **P0-02 / P0-03 / P1-04 — Per-Frame Telemetry Alignment, Focus State, & Occlusion Invalidation (`UnitOrders.cpp`, `FrameGuard.h`, `CaptureHost.h`, `EngineRigApproach.h`):**
   - Fixed `Watch::Frame()` UI-tick off-by-one lag (`tick = us` instead of `lastTick`), moved `worldindex::TakeStats()` outside the `>= 250 ms` gate so `objIdx` is strictly per-frame, reset `Watch::Frame()` statics on mission transition via `vrv::perf::WatchEpoch()`, appended `focus=%d esc=%d` before `| excl(ms):` plus `cpu=`/`offThr=` when off-thread work is nonzero, and wrapped the rig-only body of `ResolveRigPlanDest` in `AttrScope(NativeBuilderPlanPath)`.
   - Added `vrv::perf::InvalidatePresent()` invoked on failed/occluded/swap-chain-reset `Present` in `CaptureHost::AfterPresent()` so pre-occlusion Present intervals never override `FrameGuard` for up to 1 s. `Test-FrameGuard.ps1`: **36 PASS**; `Test-FrameAttribution.ps1`: **160 PASS** (Debug + Release).
4. **P0-01 — Deployed Manifest Verification & Packaging Hardening (`Verify-VrvDeploy.ps1`, `New-WorkshopItem.ps1`, `Build-Latest.ps1`, `install.ps1`, `Test-BuildProvenance.ps1`):**
   - `Verify-VrvDeploy.ps1` now verifies that `vrv-build-manifest.json` is present and matches SHA-256 in every deployed target (`DEPLOY_MANIFEST_MISSING`/`DEPLOY_MANIFEST_MISMATCH`); `New-WorkshopItem.ps1` and `Build-Latest.ps1` fail/rebuild if the manifest is missing; `install.ps1` copies `vrv-build-manifest.json` and `VrvPrepare.dll`. `Test-BuildProvenance.ps1`: **43 C++ checks (Debug + Release) + 16 PowerShell checks across 13 scenarios PASS**.
5. **P1-07 — Resource Conflict Audit (Read-Only, Non-Destructive):**
   - `addon\Splash\intro.dds` vs `addon\VRV Splash\intro.dds`: intentional dual-write by `SplashScreen.cpp` (T-377 backward compatibility); <0.1 ms startup warning, zero runtime lag.
   - `addon\Missions\Instant\VRV Skirmish\mire_like1\*` vs `addon\VRV Maps\mire_like1\*`: accidental owner-map duplicate (5 files); zero gameplay lag, but `Missions\...` shadows `VRV Maps\...` — left untouched for owner review.
   - `bz2r_res` duplicates (`dds_to_png.py`, `texconv.exe`, `desktop.ini`): non-game files in stock tree — left untouched, zero gameplay impact.
   - Duplicate ODF labels (`xmagcar6_a.odf [puff]`, `xplbeac.odf`/`xplbowl.odf [ExplosionClass]`, `swarmer_c.odf [flame]`): inherited from BZ2 1.3 `data.pak` / stock ODFs when `BZ2 Effects` projects them; parsed once on load (<1 ms), zero per-frame lag.

---

## Recursive Audit IX — Parity Regressions, Readable Cache Lifetime & Combat Lock Hardening (`0.4.9b`)

**Verdict:** `OFFLINE_VERIFIED` | **`LIVE_UNVERIFIED`** | **`CUSTOMER_INCIDENT_OPEN`**

### Build Identity & Verified Native Artifacts (`build.cmd native` + `New-WorkshopRelease.ps1`)

- **Version:** `0.4.9b`
- **Build ID:** `0.4.9b+native.28ec6fc2773e-dirty.20261207T055456Z`
- **Pre-build native gates:** All 45 gates PASS (`build.cmd native` EXIT=0, including newly wired `Test-CombatDraw.ps1`)
- **Manifest:** `vrv/build/native/vrv-build-manifest.json` (6 x86 modules, packaged into `dist/workshop/VRV/VRV/Missions/vrv-build-manifest.json`)
- **Workshop package:** `dist/workshop/VRV` (`7,456` files, `515,841 KB`, `Test-Publishable.ps1 -Path` PASS), `dist/VRV.zip` SHA-256 `abe34b04bc6a34db9c382938ccb9766a9c29d052a82fac1a51eecacb7dcaa15a`
- **Deploy verification (`Verify-VrvDeploy.ps1 -OptionalWorkshop`):**
  - `BUILD_PASS` (`build/native` 6/6 match)
  - `DEPLOY_PASS [dist-package]` (`dist/workshop/VRV/VRV/Missions` 6/6 DLLs + manifest match)
  - `DEPLOY_STALE [steam-workshop]` (`3820486276` intentionally untouched pending explicit owner authorization)
  - `RUNTIME_UNVERIFIED` (game not launched; owner's desktop `battlezone2.exe` untouched)

| Module | SHA-256 |
|---|---|
| `Strategy02.dll` | `fe9e692ce8dc177b3e3a6549aaa85b0a8eaba23001b128281418e69d88916578` |
| `Instant.dll` | `0f54a5afe5222fd921dbbf07726c2e8b563eb1982a8712bbc145ce685db09242` |
| `deathmatch01.dll` | `b9e08170d65c1f4e8ee501846ffb71574d078ba86fdf08756ad3efde79bc27b9` |
| `mpinstant.dll` | `e2026a7ccddf4dc32c4c572cdf8c0b2793a309b5b1a22ef5ab1ef83c6070e647` |
| `StratCTF.dll` | `32a20b4b0c5abcacebc4000f6181c9f86ab03bfd8b0dfeac5983f933856afb84` |
| `VrvPrepare.dll` | `8851d05c44cd6f8da0ebacbb06a429cdc3734b12772f9af1bd5a6ca83370181e` |

### Completed Audit IX Repairs & Verification Evidence

1. **P0-01 — Attached Mark Global Order Regression (`src/shared/CombatVisuals.h`, `src/shared/CombatVisualsHost.h`, `src/shared/CombatVisualGeometry.h`, `tools/tests/CombatMarksBenchAndDiffTests.cpp`, `tools/tests/CombatDrawTests.cpp`):**
   - Restored exact legacy `attached_` visitation order (compact `AttachedRef{id, group}` with exact swap-and-pop removal semantics) while retaining generation-safe parent groups (`DropParentHandle`), `O(k log k)` `DropParent` sorted by `attachedPos` for bit-for-bit swap-and-pop parity, reusable `ParentFrameTable`, and lazy epoch-stamped per-parent conservative rejection (`groupEval_`) that never consumes draw budget or evaluates unreached parents on early exit.
   - Deferred live `HoleSurface`/`HolderBounds` checks in `CombatVisualsHost.h` until after cheap profile/fade checks pass, then cached rejections into `groupEval_` so expired/disabled profiles perform zero `HoleSurface` calls while hidden/dead/offscreen parents still skip all remaining marks in `O(1)`.
   - Added content signature validation in `ResolvedDrawSettings::Sync` so direct `Settings` mutations never serve stale precomputed profile/blood entries.
   - Upgraded `CombatMarksBenchAndDiffTests.cpp` (`VerifyExactFullParity`) to compare raw ordered sequences (never sorted sets) for both full walks and small fixed budgets (`1, 2, 5, 17, 64`), plus the exact Audit IX reproducer (`1 2 3` full / `1 2` 2-mark budget), swap-and-pop inversion before `DropParent`, generation reuse, slot reuse, repair, mixed ground+attached, overlapping transparent surfaces, and lazy `acceptParent` verification (**79,417** differential checks PASS).
   - Fixed and wired `Test-CombatDraw.ps1` into `build.cmd` (**136,597** production `Draw()` checks PASS Debug + Release, proving byte-for-byte geometry parity against `LegacyDraw()` across all 7 mixed material/blend/tint/life styles).

2. **P0-02 — World Index Stale Membership, Classification & Custom Lane Isolation (`src/shared/WorldObjectIndex.h`, `src/shared/DllBase.cpp`, `tools/tests/WorldObjectIndexTests.cpp`):**
   - **Documented BZCC lifecycle guarantees:** `GetAllGameObjectHandles` (`0xd2601`) and `IsCraftOrPerson` (`0xd24e0`) engine internals are unrecovered in `docs/engine/procedures/rva-000d.md`; `GetAllGameObjectHandles(n, nullptr)` is documented in `API-REFERENCE.md` as an allocation hint rather than an exact membership count; and `MendableNonPerson` (`GetMaxHealth(h) > 0`) can change without `AddObject`/`DeleteObject`.
   - Retained conservative authoritative per-turn refresh: `DllBase.cpp::Update()` calls `BeginTurn(curWorld)`, and `BeginTurnStable(world, liveHandleCount)` conservatively delegates to `BeginTurn(world)` so equal-count replacements, missed callbacks, generation reuse, enumeration-order changes, and cross-turn class-predicate flips can never poison authoritative simulation or MPI determinism. Within a turn, membership and named-lane (`CraftOrPerson`, `MendableNonPerson`) classification remain cached and synchronously invalidated on `OnObjectAdded`, `BeginDeleteObject`/`EndDeleteObject`, `InvalidateSpatial`, `InvalidateClassification`, and `InvalidateAll`.
   - Fixed `SpatialClass::Custom` same-turn collision: `Custom` queries never mark `lane.spatialValid = true` and never reuse another caller's incompatible classification or spatial index within the same turn, while reusing the turn's handle snapshot and keeping named lanes isolated.
   - Verified in `Test-WorldObjectIndex.ps1` (**759** checks PASS Debug + Release, including the exact Audit IX reproducer and adversarial tests) plus `Test-ObjectScan.ps1` (**229**), `Test-Defense.ps1` (**1,508**), `Test-HealAll.ps1` (**123**), `Test-Tactics.ps1` (**194** + **11**), `Test-Automation.ps1` (**1,116**), and `Test-EscapeMenu.ps1` (**4,402**).

3. **P1-03 — Native Readable Memory Cache Lifetime (`src/shared/EngineFrameCapture.h`, `src/shared/EngineThirdPerson.h`, `src/shared/FrameGuard.h`, `src/shared/DllBase.cpp`):**
   - Replaced `PresentationHooks`'s static `cachedStackBase_`/`cachedStackEnd_` with a stateless live per-thread `NT_TIB` (`NtCurrentTeb()`) stack-bounds check (`StackLimit <= addr && base - addr >= bytes`) falling back to `messages::Readable` outside the current thread's committed stack — preserving zero `VirtualQuery` syscalls per live `Present` while automatically handling thread identity, thread replacement, fibers, stack growth, guard pages, and hook removal/reinstallation.
   - Replaced unsynchronized process-wide static `verifiedCam`/`verifiedHud` caches in `EngineThirdPerson.h` with `thread_local` caches keyed by `(ptr, image, RenderFrameEpoch())` (plus `renderFrame` for HUD), backed by atomic `RenderFrameEpoch()` / `RenderLifecycleEpoch()` in `FrameGuard.h` bumped on every rendered frame, `PresentSample`, `InvalidatePresent` (DXGI swap-chain change / device recreation / fullscreen / occlusion), `thirdperson::Install`/`Remove`, and mission `InitialSetup`/`Load`/`PostLoad`/`PostRun`.
   - Verified in `Test-FrameGuard.ps1` (**39** checks), `Test-ThirdPersonView.ps1` (**7,112 / 7,112 / 7,115** checks), and `Test-VideoFrameExport.ps1` (**10,311** checks Debug + Release).

4. **P1-04 & Native Rendering Accuracy (`src/shared/CombatBatch.h`, `src/shared/CombatVisualsHost.h`, `src/shared/EngineCommandMarker.h`, `tools/tests/CommandMarkerTests.cpp`, `tools/tests/CombatDrawTests.cpp`):**
   - Eliminated premature `Batch::Flush()` inside `Batch::Quad`/`QuadUV`/`AppendCachedQuads` (`kMaxPassVerts = 4,194,304`, chunked submission in `Batch::Flush()`) so **zero** native D3D11 submissions can occur while `stateMutex` is held and material pass order is never disrupted even past `65,532` vertices.
   - Enforced strict lock hierarchy (`drawSubmitMutex -> stateMutex -> shapeMutex`): `Draw()` holds `drawSubmitMutex` across post-`stateMutex`-unlock native submission and draw-counter commits (serializing cleanly against `End()`/`Begin()`/`Remove()` while leaving `stateMutex` free for simulation producers); moved producer discovery/shape counters into `shapeTelemetry` under already-held `shapeMutex`; replaced global `cachedAtlasTextures` with a render-thread `thread_local` cache keyed by `RenderLifecycleEpoch()` and validated via `frameRegions(cached + 0x90, 4)`; accumulated hot-loop counters in stack-local `DrawFrameCounts` with runtime `SetTelemetryEnabled(bool)`.
   - Clarified `SubmitQuads` documentation as **intermediate-copy elimination** (eliminates intermediate `Mesh` copies and per-batch index generation while still `memcpy`-copying directly into locked native VB/IB allocations).
   - Verified in `Test-CommandMarker.ps1` (**368,762** checks Debug + Release, including >65,532-vertex deferred `Batch` no-early-flush and material pass-order checks) and `Test-CombatDraw.ps1` (runtime `stateMutex.try_lock()` verified unlocked on all 37+ native submissions of a 76,800-vertex pass).

### Reproducible MSVC x86 Release Benchmarks (`/O2 /Oy- /MT /DNDEBUG`, Isolated Offline Fixtures)

These are controlled offline MSVC x86 Release microbenchmarks, **not** live game FPS measurements:

- **Dense terrain-grid simultaneous expiration (`Test-CombatMarksBench.ps1`):**
  - `N=100`: `0.021 ms -> 0.008 ms` (`2.6x`, `99 -> 0` recomputes)
  - `N=1,000`: `1.588 ms -> 0.058 ms` (`27.5x`, `999 -> 0` recomputes)
  - `N=10,000`: `164.191 ms -> 0.691 ms` (`237.6x`, `9,999 -> 0` recomputes)
  - `N=100,000` OPT: `6.008 ms` (`0` recomputes)
  - Mixed 50% (`N=10,000`, 5,000 survive): `123.325 ms -> 0.406 ms` (`303.8x`, `5,000 -> 1` recompute)
- **Hierarchical 128 m Region -> 32 m Cell ground traversal (`16,384` marks, `600 m` range):**
  - Moving camera: `162.8 us -> 108.4 us/frame` (`1.50x`; box tests `1,176 -> 565`)
  - Coherent stationary camera: `40.7 us/frame` (`4.00x`)
- **Parent visibility sweep (`0%`, `20%`, `50%`, `100%`, contiguous & interleaved, sparse `20x10` & dense `100x80`, budget `64`):**
  - Against a trivial 1-compare mock predicate (`m.parent <= visLimit`), `groupEval_` epoch lookups add `0.2–10 us` overhead (`0.34x–1.18x` depending on visibility/budget; no universal microbenchmark parent-grouping speedup is claimed).
  - In the realistic production `Draw()` fixture (`Test-CombatDraw.ps1`, `512` hull marks across `1,000` objects with `HoleSurface`/`HolderBounds`/`FadeFast`/geometry emission), median draw time drops from **`371.0 us -> 221.3 us/frame`** (`1.68x`) with **byte-for-byte identical geometry**.
  - Warm terrain grid draw (`1,024` grids, `3,751,936` cache bytes): **`7,967.4 us -> 5,177.7 us/frame`** (`1.54x`).
- **Memory & Telemetry overhead:**
  - `sizeof(Mark) = 160 bytes`.
  - Telemetry overhead (`1,200` warm terrain grids, `Test-CombatDraw.ps1` Release): disabled `4,984.12 us/frame` vs enabled `5,041.48 us/frame` (`+57.36 us` / `+1.15%`, attributable to 1-in-16 per-mark `NowUs()` micro-sampling).

### Owner-Run Live Paired A/B Acceptance (Pending — `LIVE_UNVERIFIED`)

Do **not** launch `battlezone2.exe` or publish Workshop item `3820486276` without owner authorization. Run paired baseline vs candidate (`0.4.9b+native.28ec6fc2773e-dirty.20261207T055456Z`, `-DllOverrideDir vrv\build\native`) captures on identical maps/settings covering sustained foreground FPS, 1%/0.1% lows, dense accumulated decals, moving damaged vehicles, large bases, long battles, Satellite view, and MPI determinism, then verify via `Verify-VrvDeploy.ps1 -OptionalWorkshop -RuntimeLog <VRV.log>` and `Compare-VrvLiveSessions.ps1 -Mode Acceptance`.

## Recursive Audit X — defense planning snapshot, flight recorder & settings attribution (7 December 2026)

### Evidence state

The audit handoff (`SAIHANDOFF-VRV-0.5.0-PERFORMANCE-EDITION-2`, SRC-939) reports a
46-record slow-frame log with twelve mission-attributed frames of 185.6–407.3 ms
near Secure Pools / Defend Base, a 1,799 ms frame whose UI tick spent 1,758 ms in
HudTuner while opening the Form page (button 40017), and 118–128 ms follow-up
settings operations. Those live logs were not present in this workspace, so this
record does not re-read them and makes no new live attribution. The numbers below
come from the production fixture and the new instrumentation.

### P0-A01/A02/A04 — exact planning snapshot cache

`UnitDefense.cpp` now memoizes the terrain-only primitives it calls in nested
search loops: `TerrainFindFloor` (`PlanFloor`), `IsFlatGround` (`PlanFlat`),
`DefenseTravelGround`/`CraftTravelGround` whole-leg results, `TerrainView`,
`DefenseArea::Inside` and `DefenseArea::LegInside`. Keys are the exact IEEE-754
bits of every input coordinate; each cached value is exactly what the native
query returned, so sampling coordinates, their order, the arithmetic and every
floating-point comparison are unchanged. Tables are fixed-size and direct-mapped
(no allocation): floor 8,192×16 B, flat 4,096, travel 1,024, view 1,024, area
4,096, leg 1,024.

Safety boundary: a batch is one authoritative turn or one player order batch
between turns. The map cannot change inside it; construction flattening,
mission-script terrain edits, save/load and map changes happen between batches.
The outermost `DefensePlanScope` bumps an epoch (lazy invalidation), and
`Init()`/`LoadTail()` invalidate explicitly. No terrain result survives a turn.
`DefenseAreaData` is built once per batch and shared by transient queries instead
of once per `DefenseArea()` temporary. `PlaceBaseTurret` now evaluates map
bounds and enemy-base clearance, then obstacle/spacing, before flatness and
travel sampling; these are AND-ed filters, so the accepted candidate set,
ordering, score, chosen post/route, commands and RNG consumption are unchanged.

### P0-A05 — differential defense benchmark

`tools/Test-Defense.ps1 -NoPlanCache` compiles the same production source with
`VRV_DEFENSE_NO_PLAN_CACHE` (cache inert) and runs the full fixture in Debug and
Release. Both configurations pass **1,508 / 1,508** checks. The 15-turret valley
Secure order on identical fixtures:

| Configuration | Terrain probes | Fixture wall clock |
| --- | ---: | ---: |
| Legacy (`-NoPlanCache`) | 258,045 | noise-dominated |
| Snapshot cache | 223,749 | noise-dominated |

Reduction: **34,296 exact native queries (−13.3%)**. The fixture's
`TerrainFindFloor` is a two-compare stub, so its wall clock is not a model of the
native 535-byte height routine; no speedup is derived from it. The larger
structural saving is that the map-boundary data and each repeated whole-leg /
flatness / visibility query are evaluated once per batch rather than once per
candidate.

### P0-A03 / retry behavior

`RetrySecure` keeps its exact 10 s simulation schedule and its behavior. Within
one retry batch the shared snapshot removes repeated terrain work; no negative
result is reused across turns, because no revision of mission-script or
construction terrain changes is exposed to the DLL, so cross-turn reuse cannot
be proven safe. This is the documented reason the persistent negative cache is
not implemented.

### P0-E01/P1-E02 (hardened by Audit XI P0-01..P0-03/P1-04/P1-05) — continuous flight recorder

`vrv::performance::FrameWindow` (PerformanceCapture.h) records every successful
Present interval on the render thread into 192 fixed bins plus one counted
overflow bucket:

- 0–32 ms: 0.5 ms bins; 32–128 ms: 2 ms; 128–384 ms: 8 ms; 384–1408 ms: 32 ms;
  1408–3456 ms: 128 ms; above 3456 ms: one overflow bucket (never dropped).
- Percentiles use the documented nearest-rank definition: the smallest observed
  interval whose rank reaches `ceil(p/100 × N)`, at least 1. A percentile never
  selects an empty lower bin; the containing bin's upper edge is reported
  (conservative by at most one bin width, never false precision).
- Every frame belongs to exactly one lifecycle class: foreground gameplay,
  Escape, background/inactive, loading, explicit transition, or unknown. The
  primary release metric is the INCLUSIVE foreground distribution: a 1 s
  gameplay stall stays in foreground count/sum/max and FPS. A separately
  labelled trimmed foreground set (`< 500 ms`) exists for diagnostics only.
  Transitions are marked from explicit lifecycle evidence (Escape/focus/loading
  change), never from frame duration.
- `low1Fps`/`low01Fps` are percentile-equivalent frame rates (`1e6 / p99`,
  `1e6 / p99.9`); `slow1AvgFps`/`slow01AvgFps` are a separately labelled
  histogram estimate of the slowest 1%/0.1% mean interval.
- Coherent snapshots: two window buffers with an atomic ownership flip, an
  in-flight acknowledgement and a producer retry; every drained snapshot has a
  consistent count/histogram/sum/min/max and no frame is lost or double
  counted across rollover. The render path never blocks; `Take`/`Reset` wait
  only on the 10 s / mission cadence.
- The mission UI tick logs one `Perf window:` record per 10 s of WALL time with
  the wall interval, per-class durations and present counts (fg/esc/bg/trans/
  load/unknown), inclusive foreground FPS/percentiles/lows/slowest means,
  min/max, long and trimmed counts, turns (TPS of foreground time and of wall),
  attribution sample count, focus/Escape/world, map and `VRV_BUILD_ID_STR`.
  `Perf UI-watch:` averages the exclusive attribution buckets over UI ticks and
  is explicitly labelled as not joined to Present frames. Legacy `Perf 10s:`
  logs remain readable by `Compare-VrvLiveSessions.ps1`.
- Bounded stall flight recorder (P1-05): a fixed 64-entry ring of per-UI-tick
  records (timestamp, frame/tick ms, lifecycle class, turns) plus the recent
  defense-plan decision ring. On a stall of 500 ms or more one bounded
  `Stall trace:` line is published through the async logger; the render path
  allocates nothing and performs no I/O.
- `Memory:` logs every 60 s using documented `K32GetProcessMemoryInfo` counters
  (working set, private committed, pagefile, faults), the NtQuery virtual
  size/peak, the largest free range over the real `lpMaximumApplicationAddress`
  address space, and the measured `VirtualQuery` scan cost.

### P0-B01/B02 — settings stage attribution

`GamePrefsHost.cpp` now logs, when a build reaches 20 ms:
`Settings panel: made in X ms (swatches A, preview B, stream C, native exec D)`,
`Settings page N: shown in X ms (make, page vars, children, values, pick; built)`,
`Settings panel: remade in X ms (make, rest)` and
`Radar preview: built in X ms (render, write, mount, release; files)`.
This is instrumentation only. It does not change the panel, the preview or any
setting, and it deliberately claims no fix before the owner's next live log
attributes the 1,758 ms stage.

### Status

`OFFLINE_VERIFIED`: 1,508/1,508 defense differential checks; native build of all
six x86 modules; declared regression suite. `0.5.0_RELEASE_CANDIDATE`:
versioned package. `LIVE_UNVERIFIED`: sustained foreground FPS, 1%/0.1% lows,
the Form-page stall stage, Satellite entry, focus recovery and the original
customer incident all require the owner's hardware and a verified deployed build.

### Release candidate evidence (7 December 2026)

- `build.cmd native` exit 0; six modules; `build/native/vrv-build-manifest.json`
  `buildId=0.5.0+native.28ec6fc2773e-dirty.20261207T124451Z`.
- `Test-TacticalOrders.ps1 -Jobs 6 -NoFailFast`: **146 of 146 scripts PASS**.
- `Test-Defense.ps1` and `Test-Defense.ps1 -NoPlanCache`: **1,508/1,508**
  checks each in Debug and Release.
- Package `dist/VRV.zip`, 7,456 files, SHA-256
  `806bf313c186a51d72ecb6adc560f85011a7c38309fccb515857263a6626b017`;
  the packaged manifest is version `0.5.0` and all six packaged DLL hashes
  match `build/native`. The active installation and the Workshop item were not
  modified.

## T-1078 — kill-path Killfeed icon generation on a lost frame (9 December 2026)

The frame guard (T-1066/T-1073) promises that a generated Killfeed icon never
runs on a frame the game has already lost, and the owner's captured session
shows exactly what a generated icon costs: `Killfeed: fbrecy cache hit for
fbrecy00.msh in 78 ms` followed by `Killfeed: mounted 2 files, 883652 bytes in
78 ms (cfg)` — a first kill of a new building kind reads its mesh, rasterizes
the 64×64 picture and rebuilds the whole layout on that kill. The audit trail
records the same cost as 15-172 ms per kind.

`KillfeedHost.cpp::OnKill` called `DrawKind` unconditionally, so the kill path
bypassed the guard. With `vrv::perf::Slow()` armed the kill now queues the
victim and killer through `MeetKind` — the same bounded, deduplicated
`pendingKinds` queue `AddObject` already feeds — and keeps the generic
building/craft glyph for the row. The existing idle-tick `Prepare` draws the
picture on the first UI tick after recovery (one kind per tick, still gated by
`Slow()`), and the row takes the picture with the next rebuild (`s.metAt`
settle). With the guard not armed nothing changes: `DrawKind` still resolves
the picture at the kill. No simulation, command, score or save state is
touched.

Offline evidence: `Test-Killfeed.ps1` PASS in Debug and Release —
`KillfeedHostTests` 30,041 checks (was 30,036; 5 new), `KillfeedTests` 8,102,
`KillfeedImageNative` 31 plus the 2,049-byte native body comparison. The new
checks arm the guard through the same `vrv::perf::UpdateGuardFromMs` the UI
tick calls and assert: the kill keeps the generic building; no mesh is read,
no icon entry is created and no layout is mounted on the lost frame; after the
guard releases the picture is drawn once on an idle tick and the rebuilt feed
carries `vrv_kfm_ibpgen00.dds`; the guard is released for the rest of the
run. `LIVE_UNVERIFIED`: the saving is only visible on a machine whose frames
already exceed 200 ms; no live FPS claim is made.

Release candidate: `build.cmd native` EXIT=0, six modules, buildId
`0.5.0+native.28ec6fc2773e-dirty.20261210T095351Z`; declared suite 148/148 at
`4c25c831af4e3e4f-20261210T092545629888Z`; package `dist/VRV.zip` 7,455 files
sha256 `3e5b97c6a6548dbb8e0ece5eb996927d6bc01be06a83299a0bd340960aeca2dc`;
`Verify-VrvDeploy.ps1 -OptionalWorkshop` BUILD_PASS + DEPLOY_PASS [dist-package].
The installed Workshop item was not modified.

## T-1080 — busy-scene 30 FPS drops: defense planning snapshots (11 December 2026)

The owner's in-game log `VRV-20261211-020557-804` (quarry.bzn, build
`0.5.0+native...095351Z`, many scavengers) shows the scene at `FPS 30.65` with
`CPU 35.3:53.8 ms`. The 10-second flight recorder splits the 31.5-36.1 ms
frame: VRV's own DLL turns, mission execute and hooks account for about 2 ms;
the rest is the engine's render/simulation (unattributed) and cannot be changed
from a mission DLL. The VRV-controlled spikes are the defense planning turns:

- `turn max` 42-53 ms, matching the `Recent 18.59` minimum.
- `Defense plan: RetrySecure` 30.2-49.1 ms (p95 30.2-41.8 ms) with 80-93k
  threat checks per decision and 1 candidate/1 accepted, no terrain/spacing/
  route/view rejects.

Two per-call rescans caused it:

1. `UnitDefense::StationFire` recomputed "how many friendly turrets already
   fight this candidate" by rescanning every turret inside the per-candidate
   loop (O(turrets x candidates x turrets) `IsAlive2`/team reads). A 2,048-slot
   open-addressed per-call snapshot replaces it; 48 candidates and 48 turrets
   drop from 2,352 to 143 `IsAlive2` reads.
2. `SecurePoolSafe` replayed every pool candidate against every foe/gun and
   base slot, reading `IsAround`, `IsAlive2`, `IsBuilding`, `IsPowered`,
   `IsTeamAllied`, `LiveSlot` and `WeaponReach` per pair. `Scan()` now
   publishes a per-turn snapshot (building/power flags, weapon reach, all base
   slots with armed keep-out, 15x15 alliance matrix); the safety queries use
   it, and liveness is deferred to the rare candidate that would veto a leg.

The snapshot is runtime only and never serialized; `Init()` and load clear it.
The differential harness proves the decisions are unchanged: `Test-DefenseDiff`
matches all 1,703 ordered native commands (handles, order, IEEE floats), and
`Test-Defense` passes 1,664 checks in Debug and Release. `DefenseTests` bounds
the reuse: 50 safety replays with 24 hostile craft add at most 4 native
eligibility reads.

`LIVE_UNVERIFIED`: the owner's installed Workshop build was not modified; the
next live run should show the `Defense plan` p95/max dropping from the
30-49 ms range and the periodic 18-20 FPS dip disappearing. A sustained frame
near 30 FPS after that is engine time, not VRV work.

Offline evidence: `build.cmd native` EXIT=0, six modules, buildId
`0.5.0+native.28ec6fc2773e-dirty.20261211T052016Z`; declared suite 148/148 at
`4c25c831af4e3e4f-20261211T054205486949Z` (sha256 `e00ee933`);
`Test-Defense` 1,664 checks in Debug and Release; `Test-DefenseDiff` 1,703
ordered native commands identical to git HEAD.

## T-1089 — render store accelerator in VRV (12 December 2026)

The T-1088 experiment measured four replaced spans inside the two counted
loops of `FUN 0x226368`. The spans are now applied by `EngineRenderStores.h`
from a mission DLL, not from a test-only build:

- `InitialSetup` and `Load` call `renderstores::Install`; `PostRun` calls
  `Remove`, which writes back the exact bytes the process found.
- `Install` requires `VerifiedApiImage`, an executable page at `0x226000`,
  loop A hash `0xb6263893` over 119 bytes and loop B hash `0xd16901f8` over 310
  bytes with its five absolute operands normalized for the image base. No
  reviewed API site may share a span. On any mismatch it logs
  `unavailable (...)` and changes nothing.
- The patch is 56 bytes in memory: 16, 8, 16 and 16. It keeps both loop
  branches, adds no call and references no DLL memory.

Evidence: the offline 128-case Unicorn comparison in `.saipen/evidence/T-1088`
(random memory, 16 alignments, 1, 2, 17 or 120 iterations) matched output
memory, integer registers, flags and MXCSR; scratch XMM registers differ and
are caller-saved. Eleven isolated launches of the T-1088 test DLL exited 0,
but the replacement was active in only four of them (`BZEA stores: active` in
VRV.log: 40 vs 40 three times, 120 vs 120 once). Four were control runs with
the switch off (`BZEA stores: baseline`) and three were earlier harness runs
without the switch (no BZEA line, native bytes). The final 40 vs 40 pair moved
32.25 to 41.58 frames/s (+28.9%) and p99 55.22 to 51.22 ms.
`tools/Test-RenderStores.ps1` covered the adapter with 61 checks in `build.cmd`
(see T-1094 below for the transaction repair and the failure oracle).

`LIVE_UNVERIFIED`: the packaged 0.5.1 build with this adapter has not been
played. The measured pair belongs to the T-1088 test DLL. Frame pacing under
foreground play, a fixed replay and matched GPU output remain the acceptance
steps before this counts as a released speed win. The patch changes rendering
preparation only; no simulation, checksum, save or order code is touched.

## T-1094 — render store patch as a transaction, off by default (13 December 2026)

The BZEA audit III found the T-1089 page write unsafe: a flush failure after
the protection came back made the rollback write a re-protected page; a failed
protection restore was never retried; a failed revert left `applied` true over
original bytes, so `Install` reported active from stale state. The patch in
`EngineRenderStores.h` is now a transaction:

- States `Inactive`, `Active`, `Pending` (original bytes back, protection or
  cache flush still owed) and `Conflict` (another writer changed a span), each
  with one invariant written next to the enum. Replacement bytes are never
  left with a debt: every failure after the first write rolls back while write
  access is still held.
- The protection the page had is captured by the first unlock and only put
  back; a retry never saves our own writable state as the original. Flush is
  tried before the protection returns; the protection returns even if the
  flush stays owed. Transient refusals are retried at once (3 attempts);
  persistent ones stay owed and every later `Install`/`Remove` retries them.
- `Install` re-reads the page before it says active; a changed span becomes a
  conflict for the rest of the process. `Clear` never drops a debt.
- Log line per install with BZEA version, request source, engine identity,
  result, state and owed protection/flush; `PostRun` logs the restore result.
  The loaded DLL hash is the provenance line logged just before.
- Off unless `VRV_BZEA=1` (or `on`) is set: the live A/B, rendering and
  multiplayer gates of the audit have not passed. The same binary runs both
  arms of an A/B. No gameplay or simulation setting is involved.

Patching boundary (static, public185 capture): `FUN 0x226368` is
`EngineFlame`'s virtual slot 10. Render code runs on the main thread and on
`RenderHelperThread`, which only works inside the main thread's fork-join
dispatcher `0x2ce1a0` (it waits for the helper before returning). The other
engine threads are audio streaming, RakNet networking, a CPU monitor and a
message-wait thread. Mission callbacks run on the main thread outside that
dispatcher, so no engine thread executes the spans while they change; `Install`
also refuses off the thread that owns the game window. Details: FACTS.md and
`.saipen/evidence/T-1094`.

Oracle: `tools/tests/RenderStoreTests.cpp` runs on a real `VirtualAlloc` page
under `PAGE_EXECUTE_READ` with injected transient and persistent failures of
unlock, protection restore and flush, catches access violations instead of
crashing, checks exact bytes and `VirtualQuery` protection (RX, R and RWX), a
foreign writer, five lifecycles, partial tables, and the install/remove
lifecycle on the captured public185 loops. 199 checks pass in Debug and
Release. The same oracle built against the T-1089 header fails 12 checks,
including the rollback access violation (`Test-RenderStores.ps1 -Preimage`).

Live A/B of the repaired patch (13 December 2026, public 2.0.185, Ryzen 7
5800X, RTX 3060). One test-hooks `Instant.dll` built from this source
(sha256 `84FB5623…`) runs both arms; only `VRV_BZEA` differs (0 or 1). Scene
`huntend` on `vrv_new_blank.bzn`, 65 s capture, game window in the
foreground, two pairs per size, the order of the arms alternating. Every
Stores run logged `active … [state=active, protection owed=0, flush owed=0]`
and, at mission exit, `restore: restored (original bytes and page
protection)`; every Control run logged `off (not requested; engine
untouched)`.

| Per side | Control FPS | Stores FPS | FPS change | P99 change | 1% low change |
|---|---|---|---|---|---|
| 20 | 52.0 / 55.3 | 89.1 / 88.1 | +71 % / +59 % | −75 % / −19 % | +173 % / +20 % |
| 40 | 28.9 / 33.7 | 53.3 / 50.7 | +85 % / +51 % | −52 % / +30 % | +68 % / −45 % |
| 80 | 17.1 / 18.0 | 28.6 / 31.5 | +67 % / +75 % | +41 % / +4 % | −29 % / −7 % |
| 120 | 13.6 / 12.9 | 25.5 / 22.2 | +88 % / +72 % | −4 % / −16 % | 0 % / +11 % |

All 8 pairs are faster on average (median +71.5 %, two-sided sign test
p = 0.008). Simulation stays at 20 turns per second in both arms. The tail is
not better: P99 and the 1 % low move both ways, so the patch lifts the typical
frame, not the worst frame. One Control run at 120 per side (patch off)
crashed with an access violation in the engine at `0x2ecc65` right after the
spawn; the rerun passed. Runner, logs and `results.json`:
`.saipen/evidence/T-1094/wave4`. A first try whose game never got the
foreground (about 9 FPS) is kept apart in `runs-unfocused-try1`.

This was a synthetic scene: `huntend` on a blank map, one test-hooks DLL.
Its +71.5 % median is not the gain VRV states for play. That figure is the
T-1100 real-map A/B below (median +24.4 %, 13 of 15 pairs), see T-1106.

Still open after this A/B: the same A/B on real maps and with the native
package DLL, GPU output equivalence and the multiplayer/save checks of the
audit. The owner turned the accelerator on by default anyway (T-1100 below).

## T-1100 — accelerator on by default; ownership and ledger (13 December 2026)

The owner turned the render store accelerator on by default after the T-1094
live A/B above. `VRV_BZEA=0` or `off` turns it off; `1`, `0`, `on` and `off`
(case ignored) are the only accepted values, anything else is ignored and the
log line names the ignored value next to the build default. The log line
keeps the request (and where it came from) apart from the result.

BZEA audit V found that a T-1094 rollback could write the original bytes over
a span another writer had changed after our write, and that the transaction's
debts lived only in the mission DLL, which unloads between missions. BZEA 3:

- `Apply` compares every span with the reviewed original after the unlock and
  writes nothing if one differs. `Restore` (rollback and revert) writes only
  when every span still holds our complete replacement; otherwise nothing is
  written, the state is `Conflict` and every debt stays. A span is never
  written partly.
- The state, the saved protection and the owed unlock/flush are kept in the
  process environment variable `VRV_BZEA_LEDGER` after each `Install` and
  `Remove`. The next mission DLL reads it, rebuilds the patch from the
  captured original bytes (constants in the header, checked against the
  public185 capture) and carries on: restoring, retrying a debt or keeping a
  conflict. A ledger it cannot parse, or one for another page, is left alone.
  The line carries the process id: a child process inherits the environment
  block, and a ledger written by another process reads as none.
- `Remove` runs only on the engine main thread or on the thread that
  installed. `Install` with the request off undoes a live patch and records
  nothing when there was nothing.
- `Pending` (original bytes back, protection or flush owed) is logged as
  unverified and never as native. Its spans are read again after every
  flush and protection call, failed or not.
- The ledger is written before the page; if it refuses the record after the
  write, the write is undone and the log says `LEDGER WRITE REFUSED`. An
  entry whose state no transaction leaves is refused like a foreign one.
  `Remove` takes the page from the process image, not from the ledger.

Limits, stated in the header: the byte comparisons detect a foreign writer
after the fact; they cannot exclude one that writes between our comparison
and our own write. Excluding that would mean suspending every thread, which
the patch does not do. All VRV writers run on the main thread through the
ledger, so VRV never races itself.

Oracle: 305 checks in Debug and Release, including foreign writes during
unlock, write, flush, protection restore and rollback. Negative controls:
the T-1094 header fails 16 of 174 checks (`Test-RenderStores.ps1 -Preimage
<header> -PreimageLevel t1094`), the T-1089 header 12 of 115. Evidence:
`.saipen/evidence/T-1100`.

### T-1100 live A/B on real maps (BZEA 3, native production DLL)

`Measure-Map.ps1` (in `.saipen/evidence/T-1100`) starts the packaged
production DLL with PLAY NOW, `/fast`, 150 s per run, in ABBA order (accelerator
off by `VRV_BZEA=0`, then the build default twice, then off). Each run uses a
fresh `VRVProbe-T1100-<hash>` profile that is removed after its log is copied.
The FPS, P99 and 1% low come from VRV's own frame capture; frames within 2 s
of a sample where the game did not have focus are left out of the "focused"
figures (an unfocused game draws about 9 FPS).

| map | pairs | FPS change per pair |
|---|---|---|
| quarry | 4 | +95.8, +23.7, +5.8, +83.5 % |
| STMayhem | 4 | −10.0, +47.0, +7.3, +53.5 % |
| Wireless | 2 | +40.9, +41.8 % |
| chill | 2 | +67.7, −1.2 % |
| whiteassnow | 2 | +9.0, +24.4 % |
| VSRPhazon | 1 | +0.6 % |

15 pairs: median **+24.4 %** FPS, 13 of 15 better, sign test p = 0.0074.
Focused frames: median +25.3 % FPS, P99 frame time −8.2 % (better), 1 % low
+11.9 %. PLAY NOW battles differ from run to run, so a single pair says
little; the sign over all pairs is the result. Two VSRPhazon runs ended early
when the player was killed (partial capture); they are not counted, and the
script now refuses a partial capture.

Every default run logged `requested=on by build default ... -> active` and at
mission exit `restore: restored (original bytes and page protection)
[state=inactive, protection owed=0, flush owed=0]`. Every off run logged
`requested=off by VRV_BZEA`. No run logged an internal exception, an
ownership conflict or a refused ledger write.

Not measured: frame pacing at the swap chain. `wpr.exe` needs an
administrator and PresentMon is not installed, so the P99 and 1 % low above
are VRV's capture between frames, not present-to-present times.

### T-1100 where the main thread goes (quarry battle, accelerator on)

Two 1600-sample profiles of the main thread (suspended-thread EIP and a
stack scan, `Measure-Map.ps1 -Sample 1600 [-Stacks]`). The main thread was
about 94 % busy, the render helper about 34 %.

- Engine code 58 %, ntdll 16 % (6.6 % waiting on a single object, 4.7 %
  `NtQueryVirtualMemory`, 2.4 % releasing a semaphore).
- The largest engine function, image+0x263470 (10.5 %), stalls on cache
  misses reading `[ecx+0xb64]` and `[ecx+0x12]` of each object: a per-object
  distance computed from the recursive four-child tree walk 0x274792 →
  0x2609f0 (4.6 %). Terrain height lookup 0x27254d 3.2 %. The patched store
  site 0x20e45b is about 1 %.
- The helper dispatcher (0x2ce1a0) already runs in its default mode (main
  and background) with one world; there is no cheap threading or second-world
  setting left to turn (Wave IX notes, `.saipen/evidence/T-1100/wave9`).
- VRV's own code, with the system calls made for it, is about 26 % of the
  main thread. Combat visuals are 12–15 % of it: the vertex writer of cached
  decals 4.2 %, `StaticDecalCache::Emit` 2.1 %, copying into the native
  vertex buffer 2.1 %, zeroing grown vertex buffers 1.4 %, the CRT's
  out-of-line `isfinite` about 1.4 %. `VirtualQuery` calls made by VRV were
  about 6 %: 2.8 % from the Satellite RTS input context (three checks twice a
  frame) and 2.9 % from the per-frame readable-region cache of combat
  visuals.

Changes from this profile (T-1100):

- The Satellite text-input check reads the engine's focus reference under an
  access-violation guard, the way the menu key handler already does, instead
  of three `VirtualQuery` calls.
- The per-frame readable-region cache holds 32 regions instead of 8. Eight
  slots refilled in turn missed on every object once a frame touched more
  than eight heap regions; 20 regions visited three times now cost 20 queries
  instead of 60 (`Test-MeshSkin.ps1`).
- Combat pass buffers grow without zeroing: every grown vertex is written
  before use, and a cached decal that names extra quads it does not carry
  adds only its first quad.
- The mark loop's finite checks test the exponent bits instead of calling the
  CRT; the result equals `std::isfinite` for zero, denormals, the largest
  values, infinities and NaNs (`Test-CombatVisuals.ps1`).
- Death ragdolls: corpses drawn in one render frame share one region cache
  (`meshpose::BurstRegions`), dropped when the frame epoch moves or 1 ms after
  it was filled. Before, every corpse draw started an empty cache.

A second quarry profile with the first four changes (1600 samples at 50 s,
`wave8/compare.py`): `VirtualQuery` from the Satellite input check 41 → 0
samples, the CRT `isfinite` 22 → 5, `memset` in VRV 22 → 1, all VRV
`VirtualQuery` 94 → 41. The remaining 32 came from the ragdoll rig read
(`ragdoll::ReadRig` under `ragdoll::Draw`, 25 of them), which led to the
last change. That battle ended early (the recycler was destroyed), so it
gives no FPS figure, and its workload differed from the first one.

Third quarry profile with all five changes (package sha256 `4a46c9d1…`):

| main-thread samples (of 1600) | before | after |
|---|---|---|
| `VirtualQuery` from the Satellite input check | 41 | 0 |
| `VirtualQuery` from `ReadableRegions` | 46 | 22 |
| all `VirtualQuery` made by VRV | 94 | 25 |
| CRT `_fdtest`/`_fdclass` | 22 | 13 |
| `memset` in VRV | 22 | 0 |

The CRT calls left come mostly from `PathTerrainHeight` of the Satellite
order rings, not from combat visuals. Profiled runs are no FPS comparison:
the sampler suspends the main thread 1600 times, and every PLAY NOW battle
differs. The FPS effect of these five changes alone is not measured; what
the table shows is the work they remove, about 4 % of the main thread.

## T-1106 — audit VI: BZEA 4 journal, one patch transaction, mesh guard repair (13 December 2026)

What changed is in `docs/CHANGES.md` (0.5.1, T-1106). For performance work:

- **Stated gain.** VRV states the T-1100 real-map result for the render store
  accelerator: six maps, 15 ABBA pairs, median +24.4 % FPS, 13 of 15 pairs
  faster, sign test p = 0.0074. The T-1094 +71.5 % comes from a synthetic
  blank-map scene and is not stated as the gain.
- **Not separated yet.** The five T-1100 "less VRV work" changes, the
  accelerator and the mesh guard were never measured one at a time on the
  same scenes (audit VI wave VII asks for an A/B/C/D matrix). The real-map
  A/B switched only `VRV_BZEA`, so its +24.4 % belongs to the accelerator
  with the other changes present in both arms.
- **Cost of the new transaction.** Install and Remove add one `VirtualQuery`
  (BZEA journal) and one ledger write per mission boundary; nothing runs per
  frame. The mesh guard's draw path (`Build`) is unchanged: one plain bit
  test, and the lock only on the first draw of a mesh.
- **Frame pacing** is still not measured at the swap chain (no PresentMon,
  `wpr.exe` needs an administrator); P99 and 1 % low remain VRV's own
  capture.
- **Smoke on the package (14 December 2026).** `Measure-Map.ps1` (copy in
  `.saipen/evidence/T-1106`) on quarry.bzn, Default, 150 s, every loaded
  mission DLL equal to `build/native`:
  - Run 1 ended at about 142 s ("your recycler was destroyed"), so it saved a
    partial CSV. T-1100 had two such early ends, both with the accelerator
    off, so this is a mission outcome, not a refusal.
  - Run 2 completed: 210.5 FPS, P99 10.8 ms, 1 % low 76.6 FPS over 15–135 s,
    inside T-1100's Default quarry range (176–224 FPS).
  - Run 3, after the builder-fault lock fix (rebuilt DLLs and package):
    complete, 225.2 FPS, P99 9.3 ms, 1 % low 81.8 FPS.
  - All runs logged `BZEA 4 ... -> active [protection owed=0, flush owed=0]`,
    `Mesh build guard: active` and, at exit, `restored (original bytes and page
    protection)`. Mesh guard counters: 1 group and 1 edge build, 0 waits, 0
    bad group data, 0 lost bits.
  - The machine was shared with other jobs (system CPU 47–65 % busy), so these
    are smoke checks, not a measurement.

## T-1112 — performance lab repairs, guard journal, first ABBA (15 December 2026)

Evidence: `.saipen/evidence/T-1112` (`REPORT.md`, `perf/`, `profile/`,
`bench/`). Baseline arm `BASE` is the T-1111 build
(`…20261214T233121Z`, Strategy02 sha256 `695f8834…`). Candidate arm `CAND`
is `…20261215T121948Z` (Strategy02 `be9a06de…`).

**Probe repairs.** None of the T-1109 matrix runs verified the loaded DLLs.
`Process.Modules` from 64-bit pwsh lists nothing for the 32-bit game, so the
module check passed with no data. The provenance lines show older builds.
The probes now take a Toolhelp32 snapshot (`TH32CS_SNAPMODULE|SNAPMODULE32`)
and bind the `VRV provenance` banner to the game's pid (`pid=` now ends the
banner). Every run must prove the arm's hash through one of the two
(`loaded.json`).

The T-1109 probe compared a local `Get-Date` with `UtcNow`. That disabled
its sampler, peek and screenshots. The ~110 ms frame clusters in its P99
were focus loss: an unfocused game renders about 9 FPS. `Summarize-Perf.py`
now reports focused-only metrics next to all frames. `--pairs` gives paired
deltas with a sign test.

**Main-thread profile** (quarry PLAY NOW, BASE, 1600 stack samples,
exclusive time):
- By module: engine 54.3 %, ntdll 10.8 %, VRV 10.1 %.
- Engine: `0x263470` 8.5 %, `0x27254d` (terrain height) 3.1 %,
  `0x2609f0` 3.0 %. Waiting on the render helper takes about 4.4 %.
- VRV: the cached-decal vertex writer (`CombatBatch.h`) 1.8 %,
  `TerrainCellCache::Get` 0.9 %, `StaticDecalCache::Emit` 0.75 %.
  `VirtualQuery` called by VRV takes 1.9 %, of which 1.25 % comes from
  `meshpose::ReadableRegions`.
- Ignore the inclusive column: the stack scanner counts stale return
  addresses (`_hypot`, `ResolveBloodColour`).

**Changes:**
- Cached decal writer: two plain loops replace a writer lambda that was not
  inlined.
- `FiniteBits` replaces the CRT `isfinite` on the order-ring terrain path.

Offline, with the native build flags and byte-identical output, these
changes cut the decal writer's time per 3000-mark frame from 243 µs to
136 µs (−44 %), and the `isfinite` call from 3.9 ns to 1.3 ns. Parity
checks: `CommandMarkerTests.cpp`, `DrapedRouteCacheTests.cpp`.

**VRV-813/814 (mesh guard).** The degraded journal no longer displaces
entries. Faulted stock builds are recorded under SEH. A lost bit over a
dropped completion is trusted only when every fault is accounted for. The
degraded oracle passes 367 checks. The T-1111 header fails its wraparound
case: it rebuilds arrays under a reader.

The normal path no longer scans the journal. In an interleaved run under
the same machine load, a first build with its record took 135–192 ns,
against 574–706 ns for the T-1111 header. Live, four CAND runs logged the
new counters: `journal 0, 0 completions dropped … 0 faulted builds`.

**ABBA** (150 s PLAY NOW captures):
- Runs: quarry, 3 blocks; whiteassnow, 1 block.
- Chilli: 1 block, added after the first two blocks.
- 9 complete pairs. Mean FPS median −0.8 % (focused frames only: +4.2 %).
  Sign test p = 1.0.
- Spread of paired deltas: SD about 30 %. The same arm on the same map
  ranged 217–462 FPS on whiteassnow and 117–177 FPS on quarry. The owner's
  applications kept the system 51–93 % busy, and focus was 82–99 %.
- One BASE quarry run aborted in the engine 3.9 s after launch, before any
  VRV DLL loaded: `Unable to create 'iface.dyndata.2A23A050.selected' since
  hash 0x5BEE0E10 already exists`. The engine checks only the hash; whether
  a stale variable or another name caused it is UNVERIFIED (`bugs_list.md`
  D3). It is kept as INCOMPLETE; this was 1 of 25 launches in T-1112.

**Verdict.**
- No regression is detectable, and no gain is detectable either.
- On this shared machine, a few-percent change in VRV main-thread cost is
  below the noise floor of live FPS.
- PERFORMANCE_VERIFIED stays open until the same pairs run on an idle
  machine.
- The customer 1–2 FPS incident remains open. Chilli ran 95–284 FPS here
  on both builds, so the 1–2 FPS was not reproduced.

**Live coverage** (one CAND run each, 150 s, `perf/live-*.log`):

| Map | Mean FPS | P99 ms | 1 % low FPS |
| --- | --- | --- | --- |
| Wireless | 239 | 9.8 | 61 |
| STMayhem | 190 | 10.4 | 42 |
| VSRPhazon | 209 | 10.3 | 37 |

- All 13 CAND runs on six maps logged 0 dropped completions and 0 faulted
  builds.
- `FiniteBits` matches `std::isfinite` on all 2^32 float patterns
  (`bench/finitebits-exhaustive.txt`, with a red control).

## T-1114 — Wave I: strict mission provenance, build identity, scenario identity (16 December 2026)

Evidence: `.saipen/evidence/T-1114/` (P0-02 identity manifests in `p0-02/`,
DirectMap smoke in `smoke/`, suite log `tactical-orders-suite-20261216.log`).

**P0-01 — strict mission provenance.** New `tools/VrvMissionProvenance.ps1`
is shared by both probes. It derives the mission DLL leaf from the map's BZN
dll name (`strategy02.dll`, `instant.dll`, `deathmatch01.dll`, `mpinstant.dll`,
`stratctf.dll`; `vrvprepare.dll` is the map-preparation host and auxiliary),
defines the expected module set per mission type and runs the complete
acceptance decision `Get-MissionProvenanceDecision`. A run is accepted only
when the scenario-specific mission DLL is evidenced at the arm's expected
SHA-256 — in the live Toolhelp32 list, or in the pid-bound VRV.log provenance
line (unbound legacy line only in a genuinely fresh profile). An auxiliary
module alone (`VrvPrepare.dll`), a wrong or stale hash, a partial module
enumeration, conflicting or duplicate records, a pid/session mismatch and an
incomplete capture are rejected with a named code. `Measure-VrvMission.ps1`
and the promoted `Measure-Map-Perf.ps1` both call that decision;
`Test-MeasureProvenance.ps1` grew from 16 to 45 checks (the 29 new cases
exercise the decision, not only the banner parser).

**P0-02 — build identity.** Reconciled: T-1112 measured candidate
`0.5.1+native…20261215T121948Z`, archived `GeneratedBuildIdentity`
`0.5.2+native…20261215T143522Z`, git HEAD `c83144a` (dirty tree, unchanged),
and the packaged DLLs (equal to `build/native`; `VRV.zip` sha256 `c8c2eb81…`).
Every one of the six DLLs differs by exactly 16 bytes: COFF/debug timestamps,
the build-id/timestamp string, the `0.5.1`→`0.5.2` version string. No code
byte differs. Immutable manifests: `.saipen/evidence/T-1114/p0-02/baseline.json`
and `candidate.json` (DLL, engine, BZN, dependency, settings, scenario, tool
identities) with the `IDENTITY.md` reconciliation.

**P0-03 — measurement reproducibility and a scenario-identity defect.**
The T-1112 lab scripts moved into maintained tooling:
`tools/Measure-Map-Perf.ps1`, `tools/Run-Abba.ps1`, `tools/Summarize-Perf.py`,
`tools/Summarize-Soak.py`, `tools/Get-EngineGlobals.py`,
`tools/Sample-VrvThread.py`, `tools/Sample-VrvThreadStacks.py`. The probe
uses a monotonic Stopwatch for elapsed intervals and UTC for persisted
timestamps, samples private/virtual bytes next to the working set, writes the
map identity and mission DLL into `manifest.json`, and `loaded.json` now
carries the complete provenance decision. `Summarize-Perf.py` parses the
engine's own 10 s `Perf window` records — foreground/background/transition/
escape/loading frames separately, nearest-rank P50/P95/P99/P99.9, 1 %/0.1 %
low as 1000/mean(slowest N% durations), TPS of foreground and wall time —
prints the definitions and the peak private/virtual memory.

The probe now also rejects a run whose loaded map name (from the native log
`Loaded from file` or the engine `Perf window map` field) is not the requested
map. That check exposed a T-1112 defect: the four runs labelled `chilli.bzn`
never loaded Chilli. PLAY NOW only draws from `vrv_playnow_maps.txt`, which
has `chill.bzn` (ST: Big Chill) and no `chilli.bzn` entry, so the pool fell
back to every map — the four runs loaded `st_dunes.bzn`, `vsrcasiusv2.bzn`,
`vsrffascrappit5w.bzn` and `vsrLunaST.bzn`. They are not Chilli measurements
and the T-1112 statement "Chilli ran 95–284 FPS" does not describe Chilli.
`Measure-Map-Perf.ps1 -DirectMap` launches the map on the command line (like
`Measure-VrvMission.ps1`) for maps absent from the PLAY NOW catalogue.

**Live smoke** (chilli.bzn, DirectMap, 60 s, `-ArmDir build/native`,
`smoke/map-chilli-SMOKE-…`): loaded map `chilli.bzn`; mission DLL
`instant.dll` sha256 `f22c065b…` (provenance OK, `provenance-pid`, session
match); map identity `606b9ece…`. 9543 frames in 45 s: mean 212.0 FPS,
median 4.26 ms, P95 8.65, P99 12.75, P99.9 28.85 ms, 1 % low 51.2 FPS,
0.1 % low 20.9 FPS, focus 99 %, system CPU 71 %, game 115.7 % of a core,
peak working set 775 MB, private 842 MB, virtual 1694 MB; 0 catch-ups.

**Suite.** `tools/Test-TacticalOrders.ps1`: PASS, 167 of 167 scripts in
356.7 s including Test-MeasureProvenance (45 checks) and Test-BuildProvenance.

## T-1114 Wave II — customer incident re-check (16 December 2026)

The original customer evidence is not in this archive. The seven December
handoff logs were read in place for T-1064; the log-derived facts stay in the
opening of this file (White as Snow: 41 slow render cycles 806–3006 ms; Chilli:
25 cycles 553–849 ms with 10-turn catch-up requests; customer Ryzen 5 4500 +
RTX 4060, 1920×1080 MSAA 1, LOD off, Killfeed on). The archive has no customer
DLL hashes, source commit or map hashes, so an exact rebuild of the incident
conditions is not possible.

First controlled isolation runs on the promoted lab (fresh probe profile,
loaded map identity and mission DLL proven, 90 s captures,
`.saipen/evidence/T-1114/incident/`):

| Map (condition) | Frames | Mean FPS | P50 ms | P95 | P99 | P99.9 | 1 % low | 0.1 % low | Max ms | Focus | System CPU | GPU | Peak WS / private / virtual MB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| whiteassnow.bzn, LOD off (PLAY NOW) | 20733 | 276.4 | 3.10 | 7.28 | 10.53 | 18.43 | 73.6 | 44.2 | 33.2 | 99.3 % | 69.9 % | 21.6 % | 754 / 818 / 1714 |
| chilli.bzn, LOD off (`-DirectMap`) | 20518 | 273.6 | 3.33 | 6.43 | 9.07 | 16.64 | 78.5 | 34.7 | 74.7 | 99.2 % | 60.5 % | 38.2 % | 780 / 843 / 1636 |

Both runs passed the complete provenance decision (strategy02.dll `cb4e4698…`,
instant.dll `f22c065b…`; map identity `a20155a2…`, `606b9ece…`), logged 0
engine catch-ups and no `long` (≥500 ms) foreground frame. The customer's
sustained ~800 ms render cycles and 1–2 FPS are not reproduced: the local
0.1 % low is 34–44 FPS on both maps. The gap to the original incident cannot
be closed here — the customer's logs, build and machine are missing and the
local machine differs (Ryzen 7 5800X, RTX 3060, shared load 60–70 % system
CPU). CUSTOMER_INCIDENT_OPEN stays open.

## T-1114 Wave III — measurement protocol and adaptive repetition (16 December 2026)

**Qualification (predefined, `tools/Summarize-Perf.py`).** A run counts for a
pair only when all of these hold; otherwise it is rejected with named codes and
the rejection receipt is preserved (the run's files plus the row's `qual` field
and `protocol-rejections.json` in the evidence directory):

- COMPLETE — `completed.txt` exists; an incomplete capture is never a pass;
- provenance decision OK (P0-01: scenario mission DLL at the arm hash, loaded map identity,
  requested map = loaded map);
- focus >= 95 % of the probe samples (an unfocused game renders about 9 FPS);
- system CPU <= 85 % (the rest of the machine not saturated by competing work);
- 0 engine catch-ups ("Updated N turns at once");
- 0 transition or escape-menu frames in the engine Perf window records.

Long gameplay stalls (>= 500 ms) are NOT rejected: they stay in the primary
metrics (P99/P99.9, 1 %/0.1 % low include them by definition).

**Retrospective check on T-1112.** Applying the protocol to the T-1112 perf
directory rejects 5 of the 9 pairs (focus loss 82–94 %, system CPU 86–98 %).
The four surviving pairs have FPS deltas −24.5 %, +13.2 %, +49.5 %, −21.5 %
(median −4.2 %, stdev 30 %) — inconclusive, as T-1112 already concluded. The
protocol is therefore a gate for future comparisons, not a reinterpretation.

**Adaptive repetition (`tools/Run-Abba.ps1 -Adaptive`).** After every finished
block the runner re-reads `Summarize-Perf.py --pairs` and stops early when
every map has at least 2 qualified pairs whose FPS-delta sample stdev is
<= `-TargetSpreadPercent` (default 10); else it continues up to `-MaxBlocks`
(default 4). Plain `Run-Abba.ps1` still runs exactly `-Blocks` blocks. Order
per block is A B B A and B A A B on the next block; runs are serial (no
concurrent probes), and no heavy build runs during timed measurements.

**Attribution.** CPU-side: the engine's own `Perf window`/`Perf UI-watch`
attribution records (in `VRV.log`) and optional main-thread sampling
(`-Sample <n>` with `tools/Sample-VrvThread.py` / `-Stacks`
`tools/Sample-VrvThreadStacks.py`); presentation timing: the engine's DXGI
Present intervals in the frame CSV and the Perf window lines, plus the DXGI
ETW capture when a run is made with `Measure-VrvMission.ps1 -Dxgi`.

## T-1114 Wave IV — fresh profile and the pass-buffer capacity fix (VRV-819, 16 December 2026)

Evidence: `.saipen/evidence/T-1114/profile/` (pre- and post-fix main-thread
samples), `abba-819/`, `build-819.log`, `arms/base-052` and `arms/cand-819`.
Profiler: `tools/Measure-Map-Perf.ps1 -Sample 1600 -Stacks` (main-thread stack
sampling from 50 s), folded by `tools/Fold-Stacks.py`.

**Fresh profile.** Quarry, 0.5.2 native build (`20261215T143522Z`), 90 s, 1600
main-thread samples. Exclusive by module: engine 46.4 %, VRV 15.1 %, win32u
10.6 %, ntdll 10.4 %, VCRUNTIME 4.7 %, d3dx9 3.9 %. Top VRV exclusive items:
`StaticDecalCache::Emit<Batch>` 48 (3.0 %, includes the inlined cached writer),
`std::vector<marker::Vertex, UninitializedGrowth>::_Resize_reallocate` 19
(1.2 %) plus its inlined `resize` 22 (1.4 %); the samples' callers are
`StaticDecalCache::Emit<Batch>` → `Batch::AppendCachedQuads` → `resize`.
`TerrainCellCache::Get` 13 (0.8 %), `RibbonGeometryCache::EmitSpan` 14,
`Marks::Nearby` 14. No reallocation samples exist in the T-1112 profile of
the T-1111 build; the growth came with the batch writer path changes.

**Defect and fix (VRV-819, `src/shared/CombatBatch.h`).** `BatchPool::Release`
swapped the pass buffer empty whenever its capacity exceeded 65,536 vertices.
A pass buffer that had grown past 65,536 vertices (16,384 quads) lost its
capacity at every release and reallocated from zero on the next use — vector
growth plus copies, every frame. `Release` now keeps the capacity up to
`kKeepCapacity = 1u << 20` vertices (about 36 MB); only a larger buffer is
dropped. One header constant; reverting restores 65,536.

**Oracle (red-first).** `tools/tests/CommandMarkerTests.cpp`: a 17,000-quad
pass (68,000 vertices) flushes; the released slot keeps capacity >= 68,000;
the next pass reuses that capacity without reallocating; geometry is
unchanged. Pre-fix header fails at "a released pass buffer larger than
65,536 vertices keeps its capacity". Post-fix: PASS 576,638 command marker
checks in Debug and Release (`Test-CommandMarker.ps1`).

**Rebuild.** `build.cmd native`: buildId `0.5.2+native.c83144adb4a6-dirty.20261215T230128Z`,
0 FAIL, 634 PASS; Strategy02 sha256 `72decc01…`, Instant `6b4b167d…`,
deathmatch01 `66fe45ed…`, mpinstant `e0e19ab9…`, StratCTF `9f2a2b3f…`,
VrvPrepare `3fe6b7ff…` (`p0-02/candidate-vrv819.json`).

**Post-fix profile** (same conditions, quarry 90 s, 1600 samples): the
`_Resize_reallocate` samples are gone (27 → 0).

**Live ABBA** (quarry, 90 s, one block A B B A; `abba-819/`): only 1 of 2
pairs passed the Wave III protocol (the second was rejected: CAND transition
and escape frames, BASE focus 93.1 %). That pair shows FPS −17.75 %, inside
the same-arm spread (106–153 FPS over these four runs). No live gain is
claimed; PERFORMANCE_VERIFIED stays open — the proof here is the oracle and
the profile attribution, not a favourable run.

## T-1114 Wave V — hunt-end stress scenarios (20v20 to 120v120, 16 December 2026)

Evidence: `.saipen/evidence/T-1114/wave5/` (five `live-hunt-Stores-*` runs,
`test-build/` with `build.json`). Test-hook Instant.dll built from the current
source with VRV_TEST_HOOKS (`build.json` dll sha256 `c4f10526…`, identity
`1bca2120…`) by the T-1094 `Build-TestInstant.ps1`; runs by the T-1094
`Measure-Bzea.ps1` harness on `vrv_new_blank.bzn`, Mode Stores (VRV_BZEA on),
45 s capture, foreground; VRV_SCENARIO=huntend with VRV_HUNTEND_OURS/THEIRS =
20/20, 40/40, 60/60, 80/80, 120/120.

| Scenario | Peak objects | Peak holes | Frames/s range | Slowest second (wall ms) | Guard (helper builds / waited / bad / lost bits) |
| --- | ---: | ---: | ---: | ---: | --- |
| 20v20 | 122 | 1675 | up to 324 | 1028 | 6 / 0 / 0 / 0 |
| 40v40 | 180 | 2324 | up to 318 | 1017 | 6 / 1 / 0 / 0 |
| 60v60 | 220 | 2264 | up to 206 | 1082 | 6 / 0 / 0 / 0 |
| 80v80 | 250 | 2490 | up to 174 | 1014 | 5 / 0 / 0 / 0 |
| 120v120 | 361 | 3812 | up to 138 | 1016 | 5 / 0 / 0 / 0 |

All five runs ended with game exit code 0; no crash, hang, lost bits or bad
group data; every simulated second took about 1000 ms of wall time (slowest
second 1014–1082 ms — real-time, no catch-up). Frames/s falls with the unit
count (up to 324 at 20v20 → 138 at 120v120 in the first seconds), as a
shrinking draw load per frame would. The huntend done signal did not fire
before the 45 s capture ended (the scenario runs to 300 s); the runs are
short-window stress probes, not full hunt completions.

Still open from Wave V: 30- and 60-minute endurance, repeated missions in one
game process, save/load cycles, map changes, satellite RTS, fog of war,
Defend and Secure Pools, AutoBuild, large unit selections, and the recorded
`iface.dyndata` duplicate-hash startup failure (not reproduced here — 0
occurrences in the T-1114 runs; cause UNVERIFIED).

## T-1114 Wave VI–VII — parity notes and review (16 December 2026)

**Gameplay parity.** The only source change of this night is the pass-buffer
capacity constant in `src/shared/CombatBatch.h` (`BatchPool::kKeepCapacity`)
— allocation behaviour only. The oracle compares every emitted vertex byte
against the per-quad reference (576,638 CommandMarker checks, Debug and
Release); the tactical suite (167 scripts) covers the tactical orders, MPI
rules/intents, save compatibility and map fog tests. No gameplay logic,
order, target or path code changed. No two-machine MPI session was run in this
ticket, so MPI_VERIFIED stays UNVERIFIED; the single-machine parts of parity
are covered by the suite only.

**Review findings (Wave VII), all fixed in place:**
- `Summarize-Perf.py`: an INCOMPLETE run returned before qualification, so its
  `qual` was absent and it was not written to `protocol-rejections.json`; now
  `qual = REJECT:INCOMPLETE` is set on the early return.
- `Run-Abba.ps1`: the block log line interpolated `$(Get-Date)` only and
  printed the rest literally; fixed to `$((Get-Date).ToUniversalTime().ToString('s')+'Z')`.
- `VrvMissionProvenance.ps1`: `Read-VrvProvenanceRecords` had a `$Pid`
  parameter, a read-only PowerShell automatic variable; the first live smoke
  caught it ("Cannot overwrite variable Pid") and the parameter is now
  `$ProcessId`.
- `Get-MissionProvenanceDecision`: the conflict check was reordered before the
  per-leaf arm-hash check so two differing records for one module report
  `PROVENANCE_CONFLICT` instead of the first hash mismatch (the red-first test
  "conflicting provenance records rejected" proved the ordering).
- Doc typos in the Wave III section were corrected.

No acceptance gate was weakened; nothing was reopened on a failed gate. The
conformance FAIL from duplicate active source receipts SRC-977/978/979 is an
external ledger condition (host re-delivery), documented in the LOG.


## SAIHANDOFF XIII — strict lab, BatchPool budget, Fog of War settings (T-1116, 16 December 2026)

Evidence: `vrv/docs/evidence/SAIHANDOFF-XIII/` (candidate manifest, build
manifest, budget benchmark CSV, test outputs, live smoke campaign with raw
frame captures and rejection receipts). Build
`0.5.2+native.77ea725f82a7-dirty.20261217T010239Z`:
`strategy02.dll` `02c3df31…`, `instant.dll` `0b895184…`, `deathmatch01.dll`
`446966f6…`, `mpinstant.dll` `bf9cdfc9…`, `stratctf.dll` `ac36d05c…`,
`vrvprepare.dll` `6b21a700…`. Tactical suite: **168 of 168 scripts PASS** in
506.3 s; `build.cmd native` guards passed and built all six DLLs;
`Test-CommandMarker.ps1` **624,800 checks** in Debug and Release.

### Wave I P0-01 — evidence schema and malformed input isolation

`tools/Summarize-Perf.py` no longer treats missing data as success. The
reproducer `qualification({"status": "COMPLETE"})` now returns the missing
evidence list (`MISSING_EVIDENCE:benchmark_type`, `prov_ok`, identities,
capture, telemetry, simulation metrics …) instead of `[]`. `BENCHMARK_SCHEMAS`
names the required map-probe evidence: provenance decision and consistency,
expected/observed map, expected/observed mission DLL, full map SHA-256,
complete six-DLL dependency identity plus observed records, package SHA-256,
session, PID and per-record provenance evidence, focus/CPU/memory telemetry,
native logs, capture file/row/bad-row counts, duration vs requested window,
frame sample count, metric ordering and finite/plausible ranges, TPS and DLL
turn cost. Unknown benchmark types, absent files, truncated captures
(`CAPTURE_TRUNCATED`), malformed CSV rows/JSON and conflicting records are
rejected per run; one malformed run never terminates directory summarisation.
Red-first: the new `tools/tests/test_summarize_perf.py` failed against the
old qualifier; post-fix 16 tests pass, plus 27 identity checks in
`tools/tests/Test-PerfIdentity.ps1`.

### Wave I P0-02 — controlled performance vs inclusive reliability

Qualification is environmental validity only: `qual` no longer rejects a run
for simulation catch-ups. `Summarize-Perf.py` writes three receipts next to
the runs:

- `controlled-comparison.json` — pairs that passed environmental validity and
  strict identity binding, with per-scenario metrics;
- `reliability-report.json` — every attempted run counted per label:
  attempted, complete, environment-valid, external-contaminated,
  product-failure runs, incomplete/crash/timeout, catch-up/long-stall/TPS
  degradation findings, and `candidate_acceptable` reasons;
- `protocol-rejections.json` — full environmental rejection receipts.

Product findings (`SIM_CATCHUP`, `LONG_STALL`, `CRASH`, `TIMEOUT`,
`PARTIAL_CAPTURE`, `SIM_DEGRADATION`, `INCOMPLETE`) remain visible as
negative outcomes; external contamination (focus loss, system CPU > 85 %,
transition/escape frames) is classified separately. The synthetic regression
B A S E clean vs C A N D with 4 catch-ups on every run (6 pairs) keeps all
12 runs, reports the favourable controlled FPS delta, marks C A N D
`candidate_acceptable = false` with `SIM_CATCHUP`, and never declares the
candidate acceptable by excluding its bad runs. A focus-loss candidate run is
counted as external contamination, not a product failure.

### Wave II — BatchPool aggregate retention budget

`src/shared/CombatBatch.h`: the 16-slot `thread_local` `BatchPool` previously
retained up to 1,048,576 vertices (36 bytes each) per slot, a theoretical
**576 MiB per thread**. `CombatVisualsHost.cpp` creates at most **11
simultaneous `Batch` passes** per draw frame (batch, multiply, atlas ×2,
metal ×2, metal passes ×4, decal); the pool is owned by the draw thread and
lives for that thread/process across missions. The pool now has:

- `kDefaultRetentionBudgetBytes = 64 MiB` (`VRV_BATCHPOOL_BUDGET_BYTES`
  overridable), aggregate across all idle retained slots;
- LRU idle-only eviction (`trimToBudget`) until the aggregate fits; an active
  slot is never freed or relocated by retention logic; a single idle buffer
  larger than the whole budget is released (`oversizeReleases`);
- workload-reduction hysteresis: a buffer is kept while reused, but after 8
  consecutive small passes its idle capacity is released; large idle buffers
  unused for 256 release cycles are evicted;
- instrumentation (`BatchPoolStats`): acquire/release calls, acquire
  failures/overflow, peak busy slots, per-slot high-water capacity, peak
  retained/aggregate capacity, allocations/reallocations/copied bytes,
  evictions by cause, live thread pools.

Budget experiment (`docs/evidence/SAIHANDOFF-XIII/batchpool-budget.csv`;
fixture workload 6 frames × 11 simultaneous passes: 5 × 80,000 quads + 6 ×
100 quads; Release x86):

| Budget | Allocations | Reallocations | Copied bytes | CPU ms | Retained bytes | Peak total capacity | Evictions | Working set | Private bytes | Largest free VA | Acquire failures |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 16 MiB | 797 | 766 | 804,398,544 | 318.17 | 16,183,044 | 80,522,964 | 24 | 18,399,232 | 17,870,848 | 1,922,629,632 | 0 |
| 32 MiB | 652 | 626 | 643,557,024 | 290.00 | 32,268,024 | 80,522,964 | 18 | 29,708,288 | 33,714,176 | 1,833,435,136 | 0 |
| 64 MiB | 362 | 346 | 321,873,984 | 217.47 | 64,437,984 | 80,522,964 | 6 | 52,744,192 | 65,961,984 | 1,846,296,576 | 0 |
| 128 MiB | 217 | 206 | 161,032,464 | 159.88 | 80,522,964 | 80,522,964 | 0 | 63,946,752 | 81,690,624 | 1,833,377,792 | 0 |

64 MiB was chosen: 16/32 MiB reallocate repeatedly on this workload (797/652
allocations, 804/644 MB copied) while 128 MiB keeps 25 % more resident
(80.5 vs 64.4 MB retained, 81.7 vs 66.0 MB private) on an x86 address space;
64 MiB halves copied bytes and cuts CPU ~25 % against 32 MiB with ~1.8 GB
largest free VA range and zero acquire failures. The first frame peak total
capacity (80.5 MB) includes active buffers which cannot be evicted.

Tests in `tools/tests/CommandMarkerTests.cpp` (Debug and Release):
17,000-quad VRV-819 retention/reuse regression; 16 simultaneous slots + 17th
overflow buffer path; active buffer survives a budget reduction with exact
vertex count; 16/32/64/128 MiB maximum retained aggregate; repeated high/low
cycles shrink idle capacity; exact 5000-quad vertex-byte parity; 25 repeated
missions in one process and per-thread pool lifetime; allocation pressure and
oversize release. `Test-BatchPoolBudget.ps1` reproduces the table above.

### Wave III — immutable campaign identity, strict provenance audit, statistics

`tools/VrvPerfIdentity.ps1` (new) provides the canonical arm manifest and
SHA-256 shared by PowerShell and Python (`Get-VrvArmManifest`,
`Get-VrvManifestSha256`; Python `manifest_identity_sha256` agrees byte for
byte). `tools/Run-Abba.ps1` writes an immutable `campaign-*.json` before the
first launch with campaign, block, pair and run IDs, both arm manifests,
labels, maps, seed, workload and every planned position. `Measure-Map-Perf.ps1`
records in every run manifest: `benchmarkType`, campaign/block/run/pair IDs
and positions, arm role, baseline/candidate manifest objects and hashes,
configIdentity, scenarioIdentity, seed, workload, measurement tool version and
hash, full map identity and dependency hashes. `Summarize-Perf.py` pairs only
by `(campaignId, blockId, pairId)` with opposite A/B positions, requires both
runs environmentally valid and binds map SHA, config, scenario, seed,
workload, tool version, block ordinal and exact baseline/candidate manifests;
missing/mismatched binding rejects the pair; runs in another block/campaign
are never paired and a failed run never shifts adjacent successful runs into
a pair.

`tools/VrvMissionProvenance.ps1` audits missing session/PID evidence,
Toolhelp records from unexpected processes, malformed hashes, unknown sources,
and treats identical duplicate evidence as accepted/deduplicated while any
conflicting hash for a module is `PROVENANCE_CONFLICT`. `Test-MeasureProvenance`
now passes **60 checks** including the new audit cases.

Statistics: default `Blocks=3` (6 pairs per map), `-MinPairs 6`,
per-scenario mean/median absolute and relative deltas, sample stdev, two-sided
95 % t-CI, exact sign-test p, and per-metric status independently for average
FPS, 1 %/0.1 % low, P50/P95/P99/P99.9, TPS and memory; metrics with fewer
than six qualified pairs report `INSUFFICIENT_PAIRS`. Adaptive stopping
requires `qualified_pairs >= MinPairs` and the 95 % CI half-width of the
mean-FPS delta `<= TargetHalfWidthPercent` (default 5 %), not a 2-pair stdev.
`-Control` builds baseline-vs-baseline A/A runs (default labels AA1/AA2);
`-DirectMapMaps` launches maps absent from PLAY NOW (Chilli) directly.
Scenarios are aggregated only within one map + scenario identity; per-scenario
results are always printed.

**Live smoke (1 ABBA block, Quarry, 90 s, arms `base-052` vs current
budgeted build; evidence `perf-smoke/`)**: all four runs completed or were
correctly classified; pair 1 rejected because BASE lost focus 90.1 % with
system CPU 93.7 % and CAND ended early (partial capture, 64.5 s of 90 s,
missing provenance because no completed capture); pair 2 rejected because
CAND system CPU was 89.6 %. Zero controlled pairs; reliability:
BASE 2 attempted / 1 environment-valid / 0 product failures, CAND 2 attempted
/ 0 environment-valid / 1 `PARTIAL_CAPTURE` → `candidate_acceptable = false`.
This validates the strict identities, provenance decision, malformed/partial
handling and two-report split end to end; it is **not** a performance result.

### Wave IV–VIII status

- **PERFORMANCE_VERIFIED: OPEN.** The six-map, six-pair controlled campaign
  and A/A variance measurement were not completed in this pass; the 1-block
  smoke above was externally contaminated. No new global FPS gain is claimed.
- **MEMORY_BUDGET_VERIFIED: offline verified** (budget tests, benchmark and
  repeated-mission fixture); long live memory-pressure/endurance measurement
  remains open.
- **Wave V fresh CPU/render attribution after Wave II** (Quarry, 90 s, 1600
  main-thread stack samples, `profile/`; folded in `profile-folded.txt`):
  exclusive by module engine 42.1 %, mission DLL 20.2 %, win32u 12.4 %,
  ntdll 8.9 %, d3dx9 4.1 %, VCRUNTIME 3.9 %, d3d11 2.6 %. Top VRV exclusive
  items: `StaticDecalCache::Emit<Batch>` 102 samples (6.4 %, includes the
  inlined cached writer), `memcpy` 25 (1.6 %), `TerrainCellCache::Get` 23
  (1.4 %), `Marks::Nearby` 22 (1.4 %), `RibbonGeometryCache::EmitSpan` 10
  (0.6 %). No `_Resize_reallocate` samples are present after VRV-819 and the
  retention budget. No speculative optimization was added beyond these
  changes: StaticDecalCache::Emit is now the largest VRV item and needs a
  separate measured optimization with a correctness oracle; the remaining
  Wave V targets stay open.
- **FULL_HUNT_VERIFIED: OPEN.** The prior T-1114 45 s huntend probes remain
  short-window stress probes, not 300 s completion runs; 20v20–120v120 full
  completion and 30/60-minute endurance were not run here.
- **ENDURANCE_VERIFIED: OPEN.** Repeated missions/repeated allocations are
  covered offline only (25-mission fixture).
- **MPI_VERIFIED: OPEN** (no two-machine MPI run); **CUSTOMER_INCIDENT_OPEN**
  remains open (Chilli/White as Snow local runs do not prove the historical
  incident fixed).

### T-1116 — Fog of War setting and bzradar cheat switch

Owner request: a switch that disables Fog of War when `game.cheat bzradar` is
active, and the Fog of War setting was not findable in settings.

- `src/shared/EngineMapFog.h`: `Enabled(settingOn, localTeam, bzradarCheat,
  cheatClearsFog)` centralises the rule; a spectator (team 0) still sees no
  fog.
- `src/shared/GamePrefsHost.cpp`: includes `EngineCheats.h`, reads
  `vrv::cheats::State("game.cheat bzradar")` and the live
  `rroute.fogcheat` switch, logs cheat/fog transitions once, and sets the fog
  `on` state through `Enabled`.
- `src/shared/GamePrefs.h` Routes page (19): `rroute.fog` label renamed
  **Fog of war**, new row 16 **Cheat fog off** (`rroute.fogcheat`, switch,
  default **On**); help text and the page notes now name Fog of war, Fog
  unseen/seen %, Fog sight m and Cheat fog off. Where to find it: in play
  **Ctrl+. > Routes**, or main menu **Options > Routes**.
- Regenerated `mod/Data/Config/Shell/vrv_shell_prefs.cfg` with
  `tools/New-GamePrefs.ps1` and `docs/iface/GAMEPREFS.md` with
  `tools/Get-GamePrefs.py` (inventory unchanged: 248 settings, 8 live, 30
  extra, 58 offered).
- Tests: `MapFogTests.cpp` **81 checks** (3 new for the rule), `MapFogSaveTests`
  26, `Test-MapFog.ps1` PASS with `rroute.fogcheat` wiring checks; `GamePrefs`
  tests **2,161,250 checks**; `Test-EscapeMenu` **4,412 checks**; tactical
  suite **168/168 PASS**. Rebuilt DLLs above; package rebuilt and hashes
  checked in `docs/evidence/SAIHANDOFF-XIII/candidate-manifest.json`.


### Wave VIII — recursive review and repairs

An independent review of the working-tree diff reproduced and closed these
defects (all with regression tests):

- `Summarize-Perf.py`: sign test treated ties as losses (all-zero deltas gave
  a fake p=0.001953); now excludes ties and returns p=1.0 when all deltas are
  zero. 95 % t critical above df 30 used 1.96; now uses the Cornish–Fisher
  Student-t expansion (df 31 → 2.0395, df 40 → 2.0211). Unbound legacy
  `provenance-fresh-profile` records without a PID were rejected by Python;
  now accepted with a session, while a positive foreign PID is rejected.
  Pair binding now also covers `package_sha256`, expected/observed mission
  DLL and each row's label against its role's manifest. Incomplete capture
  classification checks partial CSV and timeout marker before a non-zero exit
  (`NONZERO_EXIT` instead of false `CRASH`). Receipt write failures are
  surfaced in the result and the CLI exits non-zero.
- `Run-Abba.ps1`: adaptive stopping now removes the old receipt before
  calling Python, checks `$LASTEXITCODE` and requires a fresh receipt mtime.
- `VrvMissionProvenance.ps1`: fresh-profile provenance with a positive PID
  but no mission PID is rejected; a foreign-PID banner is kept as
  `provenance-foreign` and rejected `PID_MISMATCH`; a line with trailing text
  after `pid=` is no longer accepted as unbound. Reader regression checks:
  provenance tests now **60 checks**.
- `CombatBatch.h`: a `Batch` that used the overflow buffer can no longer
  switch to a pool slot acquired later and lose its earlier vertices; the
  overflow choice is sticky until Flush. Regression in CommandMarkerTests:
  **624,800 checks** Debug + Release.
- `GamePrefsHost.cpp`: fog transition log now keys on the full tuple
  `(bzradar, Fog of war, Cheat fog off, local team)` instead of only
  `cheatActive`.
- Documentation: profile exclusive count for `RibbonGeometryCache::EmitSpan`
  corrected to 10 (0.6 %; 14 was inclusive); `workshop/STEAM_DESCRIPTION.md`
  updated from "Map fog" to **Fog of war** / **Cheat fog off**.

Recursive review verdict: the fixed defects are covered by tests; remaining
open items are the acceptance-window items (full six-map campaign, A/A
variance, fresh profile after final build, full 300 s hunt scenarios,
30/60-minute endurance, two-machine MPI and customer incident), not code
defects in this delta.

## SAIHANDOFF XV — P0 acceptance defect repairs (17 December 2026)

Full handoff preserved in `docs/SAIHANDOFF_XV_20261217.md`. Six P0 defects
repaired with red-first regressions in `tools/tests/test_handoff_xv.py`
(10 tests) plus the 16 existing Python tests, the archived CAND-2 telemetry
fixture, the PowerShell identity checks and FrameWindowTests:

- **P0-01** controlled scenarios now bind campaign, scenario identity, exact
  baseline/candidate manifests, measurement protocol (version + SHA) and
  control flag; duplicate run identities are rejected; three campaigns with
  two pairs each stay three insufficient scenarios.
- **P0-02** completion needs valid exit evidence: `completed.txt` + `exit=0`,
  or a documented `termination-receipt.json` (authorized HARNESS_STOP).
  Missing, malformed, contradictory, non-zero exit, timeout and crash
  outcomes are distinct and reject qualification.
- **P0-03** evidence completeness is independent of reliability; unresolved
  missing evidence blocks acceptance unless explicitly disposed in
  `disposition.json` (EXCLUDED_ENVIRONMENTAL/EXCLUDED_PROTOCOL).
- **P0-04** `Run-Abba.ps1` uses a unique campaign directory, immutable plan,
  start/result attempt receipts with the child probe `$LASTEXITCODE`,
  per-launch arm identity recheck and `adaptive-termination.json`; the
  summariser reconciles planned runs (started/completed/rejected/missing/
  retried/skipped), validates strict plan identities, rejects duplicates and
  never consumes foreign/old campaigns.
- **P0-05** producer root cause: `ArmPerformance()` called
  `ResetTelemetry()` every mission turn, clearing `frameWindow` ~20 times per
  second; windows were 0.01–0.04 s while turns covered 10 s (archived CAND-2:
  1626 turns, wall 0.04 s, fg 0.10 s -> impossible TPS). `PresentTrace::Arm()`
  now resets only on Configured -> Recording; `FrameWindowTests` 311 checks.
  Mission TPS (engine rates 10/15/20/30/60, default 20) is logged and bound to
  Perf windows; parser rejects impossible durations/time budgets, inconsistent
  logged TPS, non-engine rates, insufficient coverage and capture/window
  mismatch. Archived raw logs are untouched; CAND-2 fixture rejects.
- **P0-06** `release-status.json` splits `evidence_complete`,
  `reliability_acceptable`, `performance_acceptable` (with
  `performance_status`), `gameplay_parity` and `release_acceptable`. Fixed
  tolerances: mean FPS -2 %, 1 % low -5 %, 0.1 % low -8 %, P99 +5 %, P99.9
  +8 %, TPS -2 %, peak memory +10 %, product failures 0. CI crossing the line
  is INCONCLUSIVE; -50 % FPS is REGRESSION and blocks release while
  reliability remains acceptable.

Verification in the working tree: 16/16 + 10/10 Python tests, 46 identity
checks, FrameWindowTests 311 checks (Debug/Release), and `build.cmd native`
passed (build `0.5.2+native.77ea725f82a7-dirty.20261217T124654Z`). An isolated
60 s Quarry probe on those rebuilt DLLs recorded `Mission TPS: 20`, six Perf
windows of 10.00–10.02 s and TPS 20.00 fg / 20.36 wall, provenance OK and
qualification OK (evidence `docs/evidence/SAIHANDOFF-XV/real-probe-quarry-60s/`);
it retains one startup-window long-stall product finding and is not an A/B
result. No clean A/A or >=6-pair ABBA campaign, optimization, full Hunt,
endurance, MPI or release candidate is claimed yet; Waves IV–VIII remain open.

## SAIHANDOFF XV Wave V/VI offline follow-up (17 December 2026)

- `src/shared/CombatBatch.h`: `AppendCachedQuads` writes the four live colour
  channels once per vertex as one 16-byte block (`r,g,b,a`) instead of four
  scalar stores; XYZ/UV bytes and order are unchanged. Exact oracle:
  `Test-CombatDraw` 136,597 checks Debug+Release (`mixed-pass bytes identical`),
  `Test-CombatVisuals` 579,809 checks, `Test-CommandMarker` 624,941 checks.
  Controlled Release x86 fixture (1024 terrain grids, alternating baseline and
  optimized binaries): cached/legacy ratio median 0.235 -> 0.214, cached
  median 276.6 -> 241.8 us/frame (~9-13%), recorded in
  `docs/evidence/SAIHANDOFF-XV/decal-cache-optimization.txt`. No in-game FPS
  claim.
- `Batch::Flush()` empty path now clears `overflowUsed` after a failed
  Acquire, so an empty overflow pass cannot pin the Batch to the overflow
  buffer for later passes; regression in `CommandMarkerTests`.
- Probe (`Measure-Map-Perf.ps1`) records per-process attribution
  (`processes.csv`), external foreground culprits (`focus-log.txt`), and uses
  a documented `termination-receipt.json` when it must stop a game after a
  complete capture. `Battlezone-Crashed <date>.log` is no longer treated as
  crash evidence by filename alone (strong crash signatures in content are
  needed); regression covers it.
- Rebuilt and locally packaged candidate
  `0.5.2+native.77ea725f82a7-dirty.20261217T162945Z`
  (`dist/VRV.zip` sha256 5c6485b2...; package hashes verified equal to
  build/native). Clean A/A and candidate ABBA campaigns remain open; the
  machine was shared with other active sessions whose windows stole focus.

## SAIHANDOFF XV campaigns and final local candidate (17 December 2026)

- Final local candidate `0.5.2+native.77ea725f82a7-dirty.20261217T162945Z`;
  `dist/VRV.zip` sha256
  `5c6485b2f3245f92738c2991da576d2a6c06ffd2565e9631c5aa3bbdb4601c6a`;
  packaged DLLs equal `build/native`; Workshop setup/output checks 44+13 PASS.
- Clean A/A control (`campaign-20261217T173435Z-68be29cd`, Quarry, 6 pairs):
  12/12 qualified, reconciliation 12/12, mean FPS CI95 [-42.1, +48.1] %
  (INCONCLUSIVE; noise floor), evidence/reliability true.
- Clean baseline-vs-final ABBA (`campaign-20261217T180814Z-fb508baf`):
  6/6 qualified pairs, reconciliation 12/12; mean FPS +1.80 % CI95
  [-26.21, +29.80] % (INCONCLUSIVE), 1 % low CI95 [-34.93, +21.11] %,
  TPS acceptable, memory within tolerance; evidence/reliability true,
  performance_acceptable false, gameplay_parity UNVERIFIED,
  release_acceptable false. Arm hashes distinguish baseline-equivalent
  `...20261217T133017Z` (rebuilt pre-optimization code with corrected
  telemetry) and final `...20261217T162945Z`.
- Evidence archives: `docs/evidence/SAIHANDOFF-XV/campaigns/aa-control.zip`
  and `abba-candidate.zip` plus top-level JSON receipts.
- Remaining open: performance conclusiveness (shared machine noise), Fog live
  matrix, full Hunt 20v20-120v120 300 s, 30/60-minute endurance, two-machine
  MPI (needs account-B/Steam login), customer incident (missing evidence).

## SAIHANDOFF XV Wave VII full Hunt 300 s runs (17 December 2026)

Test-hooks `build/test/Instant.dll` built from current source with
`VRV_TEST_HOOKS` (sha256 f185255f93d88c3806059ff9535b3b7bba1c8f6dbc3a6c8fb1d065cc3ca8cd1a),
run through `bzea/lab/Measure-Hunt.ps1 -Mode Original -Seconds 300
-Map vrv_new_blank.bzn -Foreground`; evidence zipped in
`docs/evidence/SAIHANDOFF-XV/hunt-300s/`.

| Scenario | Capture | Done / enemy gone | Peak objects | Peak holes | Mean FPS (15 s+) | Max ms | Slowest second | Guard (helper/waited/bad/lost) |
|---|---:|---|---:|---:|---:|---:|---:|---|
| 20v20 | 300.0 s | 300 s / -1 s (ours 0, enemy remains) | 160 | 2740 | 132.1 | 36.5 | 1011 ms | 6/0/0/0 |
| 40v40 | 300.0 s | 300 s / -1 s | 275 | 5301 | 92.5 | 102.1 | 1026 ms | 3/1/0/0 |
| 60v60 | 300.08 s | 300 s / -1 s | 442 | 10883 | 50.9 | 133.1 | 1101 ms | 4/0/0/0 |
| 80v80 | 300.01 s | 300 s / **135 s** | 579 | 15890 | 56.8 | 101.4 | 1041 ms | 5/0/0/0 |
| 120v120 | 300.0 s | 300 s / **153 s** | 737 | 16392 | 55.7 | 101.0 | 1030 ms | 5/1/0/0 |

All five exited 0, wrote done.txt and completed.txt, kept near-real-time
simulation (slowest second 1011-1101 ms), 0 bad/lost bits; no catch-ups.
20/40/60 ended with our force destroyed and enemies remaining; 80v80 and
120v120 eliminated all enemy objects (Hunt completion). 30/60-minute
endurance, repeated missions/save-load/map changes/large selections/Satellite
RTS/Fog live matrix/native model drawing and two-machine MPI remain open.

## SAIHANDOFF XVII — portable maps, sustained campaign, endurance (18 December 2026)

Full record: `vrv/docs/SAIHANDOFF_XVII_20261218.md` and
`vrv/docs/evidence/SAIHANDOFF-XVII/`.

- **Portable maps (T-954)**: native exporter inside the mission DLL
  (`PortableMap.h`, `PortableMapHost.cpp`), Map Editor Portable tab and My Maps
  Export button; packages written under `<profile>\Portable Exports\<stem>`
  (source untouched, never overwritten). Python oracle parity: 72 native checks
  + 12 Python tests, 13-file Gram package and in-game exports (11/12 files)
  byte-identical. Saved maps are stock-clean (`.bzn`/`.inf`) with VRV metadata
  in `.vrvmeta`; a live VRV editor save/reload entered `[RUN]` with 0 load
  errors. Clean stock environment: VRV saved map, vac1, conflict-isolated and
  chilli portable packages, VSR and fresh VRV package runs PASS; stock/VSR
  editor-save round trips UNVERIFIED; stock/VSR/other-mod editor save and a
  second OS not automated -> `CLEAN_MACHINE_VERIFIED = PARTIAL`.
- **Sustained campaign (Wave III)**: 5 sizes (20..120) x (A/A pair + ABBA),
  40 s runs (10 s warm-up); 25/30 valid, 5 rerun after foreground loss; all
  final cells valid. Same-DLL A/A deltas -0.4% .. -23.4%, ABBA drift up to
  -27.9% on a shared machine (~480-540 processes, CPU near 100%).
  `PERFORMANCE_VERIFIED = NOT_VERIFIED` / INCONCLUSIVE; no FPS gain claimed.
  The XVI 40v40 high result was invalid (escape-menu windows, fg 0.145) and
  excluded; the summarizer marks such runs contaminated.
- **Accumulation (Wave IV)**: 120v120 40 s telemetry - object handles
  241 -> 571; +330 mostly stock scrap (244) and pilots (62), bounded wrecks and
  ragdolls; holes 0 -> 8403 (slots, effective clamp 16384); correlation holes
  vs hole draw ms r=0.959, hole ms/frame vs holes r=0.993, objects vs hole
  ms/frame r=0.992. No objects, effects or gameplay data deleted for FPS.
- **BatchPool (Wave V)**: offline CommandMarker 627,574 checks PASS including
  64/96/128 MiB budgets; live 60v60 64/96/128 MiB: applied 67,108,864 /
  100,663,296 / 134,217,728 B, peak retained 1,271,592 / 717,600 / 717,600 B,
  0 acquire failures, 0 budget evictions, 0 oversize releases. The 128 MiB run
  lost foreground (stats valid, FPS not used); `MEMORY_BUDGET_VERIFIED = PARTIAL`.
- **Endurance (Wave VI)**: 30-minute 40v40 (done 1800 s, 1791 exact samples,
  objects 106 -> 1222 max 1345, holes 595 -> 16384 max 16398, mean 20.6 FPS,
  exit 0, private max 905 MB, VA max 1739 MB) and 60-minute 20v20 (done 3600 s,
  3591 samples, objects 45 -> 1002 max 1073, holes 568 -> 16386 max 16397,
  mean 18.3 FPS, exit 0, private max 885 MB, VA max 1677 MB). Foreground
  fractions 0.19 / 0.013 (shared machine) - frame rates not used for claims;
  `ENDURANCE_VERIFIED = PARTIAL`; `GAMEPLAY_PARITY = UNVERIFIED`.
- **Final stable native rebuild (18 December, evening)**: `build.cmd native`
  guards passed and built all six DLLs
  `0.5.2+native.77ea725f82a7-dirty.20261218T173816Z` (timestamp
  2026-12-18T17:38:16Z); package `dist/VRV.zip` and hashes recorded in
  `docs/evidence/SAIHANDOFF-XVII/release-package.txt`.

## SAIHANDOFF XVIII — experimental batched dirty-bounds recompute (20 December 2026)

Full record: `vrv/docs/SAIHANDOFF_XVIII_20261220.md` and
`vrv/docs/evidence/SAIHANDOFF-XVIII/`.

- **Change.** `CombatVisuals::Marks` gained `SetDeferredBounds(bool)` (off by
  default). When on, the mutators (`Expire`, capacity eviction in `Push`,
  `Remove`, `DropParent`, `DropParentHandle`) only mark dirty cells, regions
  and parent groups; `FlushDirty()` runs once at the start of the next
  `Nearby()` (or when the switch is turned off, or `Clear()` discards pending
  work). The bounds passed to `acceptCell`/`acceptParent`, the reject counters,
  the sorted `(distance, head)` ground visit order and every early-exit budget
  cut are identical to the eager path; only the number of recomputes drops.
  Region erasure timing can reorder `regions_` and so the `acceptCell` call
  order, never the draw order.
- **Switch and default.** `vrv.exp.markbatch` (in `vrv_heal_vars.cfg` and the
  `New-InstantPages.ps1` generator, default `0`, range `0..1`) is read each
  `Turn()` by `CombatVisualsHost`; test builds (`VRV_TEST_HOOKS`) also read
  `VRV_MARK_BATCH=1` from the environment for same-DLL A/B probes. The feature
  is off by default and can be disabled at any time (state flushes on off).
- **Offline verification.** `CombatMarksBenchAndDiffTests`: 80,450 differential
  checks PASS (dense single-cell capacity bursts, 500-step adversarial mixed
  workload, group-radius dirtiness, `Clear()` with pending work, toggle
  off/on, exact acceptCell/acceptParent bound equality). Microbenchmark (one
  dense 1024-mark cell, 60 evicting pushes + one query per frame, 200 frames):
  EAGER 39.35 ms, 12,000 recomputes, 12,276,000 visited marks; BATCHED
  2.71 ms, 200 recomputes, 204,800 visited marks (captured in
  `docs/evidence/SAIHANDOFF-XVIII/offline-tests.txt`; an earlier run 44.30 /
  3.55 ms). `CombatVisualsTests`
  579,809 checks (Debug and Release), `CombatDraw` 136,597 checks,
  `Test-EscapeMenu` 4,413 checks PASS.
- **Why the 40 s sustained campaign does not exercise it.** Sparse marks clamp
  at 16,384; a 40 s 120v120 record reaches ~7,900 holes and every one of the
  30 XVII campaign runs logged `bounds(recomp=0 vis=0)`. The 30/60-minute XVI
  endurance runs did hit the cap: 30-min 40v40 `bounds(recomp=374701
  vis=186577830)`, 60-min 20v20 `bounds(recomp=549506 vis=406469503)`. The
  quiet-machine probe must therefore run long enough to hit the cap:
  `bzea/lab/Run-MarkBatchCampaign.ps1` (same test `Instant.dll`, arm A
  `VRV_MARK_BATCH` unset, arm B `VRV_MARK_BATCH=1`, default 120v120 for 240 s,
  per-run `Wait-IdleCpu.ps1` gate, arm proven from `VRV.log` `deferred=on/off`,
  A/A + ABBA per size).
- **Other CPU overhead candidates, not applied.** The latest available fresh
  profile (Quarry, 90 s, T-1114) puts VRV's exclusive items at
  `StaticDecalCache::Emit<Batch>` 6.4 %, `memcpy` 1.6 %,
  `TerrainCellCache::Get` 1.4 %, `Marks::Nearby` 1.4 % and
  `RibbonGeometryCache::EmitSpan` 0.6 %. No speculative change was made to
  them in this pass; they need a fresh profile on the final build and an
  oracle before touching them. The batched bounds change targets the
  producer-side eviction recompute measured in the endurance logs above.
- **Status.** `PERFORMANCE_VERIFIED` remains `NOT_VERIFIED` / INCONCLUSIVE; the
  experiment stays off by default because no qualified live measurement has
  been made on a quiet machine yet.
- **Clean build and package (20 December).** `build.cmd native` from a detached
  clean worktree at `acc9454e338b` passed every pre-build guard (640 PASS
  lines, 0 FAIL, one expected skip) and produced
  `0.5.2+native.acc9454e338b.20261220T052940Z` with `gitRev acc9454e338b`
  (clean in both `GeneratedBuildIdentity.h` and `vrv-build-manifest.json`);
  `dist/VRV.zip` sha256
  `8264172fb1e42b8c1717a372bda3efce0c026fc6c600aac34f5dbbcea6ab1397` (258,359,199
  bytes, 7,456 files), packaged DLL hashes 6/6 MATCH the native manifest, no
  test-hook markers in the packaged `Instant.dll`, `vrv.exp.markbatch 0` in
  the packaged `Config/Escape/vrv_heal_vars.cfg`. Package/provenance tests:
  WorkshopSetup 44, WorkshopOutputs 13, PackageData 20,497, BuildProvenance
  43 + 16, DefaultsPackaged exit 0. Test arm `build/test/Instant.dll`
  `0.5.2+test.b283c843bcc0.20261220T054754Z` sha256 `a7f8e092...`.
  Receipts: `docs/evidence/SAIHANDOFF-XVIII/build-native.log`,
  `release-package.txt`.
