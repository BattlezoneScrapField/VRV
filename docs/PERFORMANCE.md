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
