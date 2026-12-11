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
