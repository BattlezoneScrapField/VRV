# Changelog

All notable changes to VRV (Vacuum Recycler Variant). Technical detail, file
by file, is in [docs/CHANGES.md](docs/CHANGES.md); bugs found in the public
1.3 source and in VSR are listed for their authors in
[docs/BUGFIX_LIST_GBD.md](docs/BUGFIX_LIST_GBD.md).

## VRV 0.5.2 — map fog, defence that moves out, safer model drawing

Status: **OFFLINE_VERIFIED (suite 168/168) / portable map export and cross-mod
mission loads verified / strict-provenance local smoke probe verified / full
campaign, owner play and two-machine MPI UNVERIFIED**.

- **Experimental batched dirty-bounds recompute** (`CombatVisuals.h`,
  `CombatVisualsHost.h`). Off by default behind `vrv.exp.markbatch` (test builds
  also read `VRV_MARK_BATCH=1`). Decal cell/region bounds recompute once at the
  next draw query instead of once per eviction; draw order and bounds are
  identical to the eager path (80,450 differential checks). On a synthetic
  dense 1024-mark cell with 60 evicting pushes per frame it cuts recomputes
  from 12,000 to 200 (39.4 ms -> 2.7 ms on a loaded host); no live FPS gain is claimed until a
  quiet-machine measurement confirms it.
- **Portable map export** (`PortableMap.h`, `PortableMapHost.cpp`, `MyMaps.h`,
  `MapPreparation.cpp`, `MapCreator.h`, `EditorSave.h`, T-954). The Map Editor
  has a **Portable** tab with `Export portable map...`: it shows the map's
  compatibility status (`STOCK COMPATIBLE`, `PORTABLE WITH INCLUDED ASSETS`,
  `MOD DEPENDENCY REQUIRED`, `VRV RUNTIME REQUIRED`, `UNVERIFIED`) and writes
  a new package under `<profile>\Portable Exports\<map>` without touching the
  source folder or overwriting an older package. `My maps` has an
  **Export portable map** button next to Open. Map-local and project-owned VRV
  assets are copied transitively under `assets/`; conflicting names are
  namespaced and rewritten; VSR and third-party packs are never copied without
  permission. A normal editor Save writes stock-clean `.bzn` and `.inf` and
  keeps VRV's sandbox and ride options in a `.vrvmeta` sidecar.
- **Faster rendering** (`EngineRenderStores.h`, `DllBase.cpp`). The two
  counted loops that prepare render buffers cleared 16 bytes each pass with a
  read-and-write `AND`; they now write the zero directly. The adapter checks
  the engine image and both loop digests first, so any other build keeps the
  native code, and it puts the original bytes back when the mission ends.
  Measured on a local VRV 40 vs 40 battle with the T-1088 test build: 32.25
  -> 41.58 frames/s, p99 55.22 -> 51.22 ms. In the packaged mod on six
  ordinary maps (PLAY NOW, 15 paired runs with it off and on) the median gain
  was 24 %, 13 of the 15 pairs faster (T-1100).
- **Closed a race in first-time model drawing** (`EngineMeshBuildGuard.h`,
  `DllBase.cpp`, T-1101, T-1106). The game builds a model's draw lists the
  first time it draws it, on two threads, and the two could build or read
  the same lists at once. VRV now lets one thread build while the other
  waits. A crash at `0x2ecc65` was seen once in a 120 vs 120 test; that this
  race caused it is not proved. If Windows refuses a step of the code
  write, the game's bytes come back, what is owed is retried, and VRV.log
  names the state. `VRV_MESHBUILD=0` turns it off.
- **Service truck medic rows moved to 6–8** (`UnitOrders.cpp`,
  `New-KeyBindings.ps1`, T-1091). VRV's Medics row sat on 5 over the truck's
  native Pick Me Up, and the two captions overlapped. The truck now reads
  5 Pick Me Up, 6 Medics, 7 Defend medics, 8 Base medics, by mouse and keyboard,
  in local games and MPI.
- **AutoBuild builds a lower rank when the chosen unit is too dear**
  (`UnitOrders.cpp`, T-1096). With a Tank picked and 57 scrap, AutoBuild used
  to build nothing at all. Now it builds the best affordable unit below the
  pick; it waits for the pick only when nothing cheaper fits and the pick
  itself fits the team's scrap limit.
- **Start units no longer spawn on hills** (`MapUtils.h`, `CpuDirector.cpp`,
  `MPInstant.cpp`, `StartKit.cpp`, T-1096). Start craft and the CPU's start
  units take flat ground at most 12 m above or below the recycler's, with no
  ridge between rising 20 m over it; when no spot in reach qualifies, the one
  nearest the recycler's height.
- **Defend turrets guard the side the enemy really comes from**
  (`UnitDefense.cpp`, T-1096). A base turret now faces where the engine's own
  path to the enemy base leaves the base, not the straight bearing over the
  mountains, and it skips a post the engine reaches only by a detour (near the
  enemy base, half again as long as straight, or far past the defence ring).
  On vsrStranded the turrets drove 270 m off toward the enemy and one sat on a
  cliff. Mobile Defend units still use the straight bearing.
- **Computer hunters no longer go for loose scrap itself** (`AiDispatch.cpp`
  `Hunt`, T-1104). A computer's hunting craft still roams from scrap to
  scrap to catch scavengers, but it stops on the ground beside the scrap
  instead of driving at the piece, which looked like an attack on it (seen
  on Phazon).
- **Fog of war on the map radar** (`EngineMapFog.h`, Ctrl+. > Routes, T-1096).
  The 2D map radar darkens ground your team and allies have never seen (Fog
  unseen %, default 75) and ground seen before but out of sight now (Fog seen
  %, default 35). Each unit clears the fog as far as its radar reaches (ODF
  `rangeScan`: a scout farther than a tank; a relay bunker 400 m), T-1103;
  units and buildings without a radar clear Fog sight m (default 250). The
  setting is named **Fog of war** now. The explored map is kept in saved
  games and comes back on load (T-1105), and it keeps filling in while the
  cockpit radar is shown instead of the map. Only your screen changes: the
  map picture is repainted twice a second, the game never reads it, so
  networked games stay in step. Explored ground is forgotten when the
  mission ends.
- **Fog of War setting and the bzradar cheat** (T-1116, Ctrl+. > Routes or
  Main menu Options > Routes). The former Map fog row is now **Fog of war**,
  and a new **Cheat fog off** switch (default On) clears the fog while
  `game.cheat bzradar` is active so the whole map stays visible.
- **Performance lab and pass-buffer memory bound** (`Summarize-Perf.py`,
  `Run-Abba.ps1`, `Measure-Map-Perf.ps1`, `VrvMissionProvenance.ps1`,
  `CombatBatch.h`). Run qualification now rejects any missing, malformed or
  contradictory evidence instead of defaulting to success; controlled FPS
  pairs are reported apart from inclusive reliability (catch-ups, stalls,
  crashes, timeouts and partial captures stay visible). Campaigns use
  immutable campaign/block/run/pair identities, six-pair minimum and 95 %
  confidence intervals. The 16-slot per-thread batch pool now has a 64 MiB
  aggregate idle retention budget with safe LRU eviction and workload
  hysteresis (old worst case 576 MiB per thread). Full six-map campaign,
  fresh profile and endurance acceptance remain open; no new FPS claim.
- **3D Go To mark for scavengers bound for a pool** (`GotoMarker.h`
  `MarksLeg`, T-1093). In Ctrl+. > 3DMark Show on Move or Waypt, a scavenger
  driving to a scrap pool now gets the 3D mark at the pool, labelled with its
  F group like a Go To. Before, only All showed it.
- **Render store accelerator is on, and its page write is safe**
  (`EngineRenderStores.h`, T-1094, T-1100). The T-1089 speed patch could leave
  the engine's code page writable or write it after protecting it again when
  Windows refused a step. Now every failure puts the game's own bytes back
  while it still may write, owes and retries what is left, and says so in
  VRV.log. It compares the bytes before each write and leaves spans another
  program changed alone, even to undo its own patch; a writer on another
  thread that changes them between the check and the write is not excluded.
  What it owes is recorded before each write (BZEA 4, T-1106), so the next
  mission's DLL takes it over and an older record never replaces a newer
  debt. The owner switched it on by default (13 December 2026). `VRV_BZEA=0` (or `off`) turns it off; any value other
  than `1`, `0`, `on` or `off` is ignored and logged.
- **Less VRV work per frame** (`SatelliteRtsHost.cpp`, `EngineMeshPose.h`,
  `CombatBatch.h`, `CombatVisuals.h`, `CombatVisualGeometry.h`, T-1100). A
  profile of a big battle put about a quarter of the main thread in VRV's own
  code. The Satellite text-input check no longer asks Windows about memory
  three times twice a frame; the bullet-hole and decal pass asks once per
  memory region instead of once per object, no longer zeroes vertex memory it
  writes right after, and checks numbers for infinity without a library call.
  Death ragdolls drawn in the same frame share those memory checks.
- **Defend moves out as the ground is held; Secure Pools closes the enemy
  base** (`DefendReach.h`, `UnitDefense.cpp`, T-1095). Defend turrets hold
  your half of the map, out to mid-map at most. When six standing defences
  (powered gun towers and turrets deployed at their posts) already hold that
  half ahead of the base, the farthest of them three quarters of the way to
  mid-map with another beside it, the next Defend post may stand 150 m past
  them, short of the enemy base's own ground; each post up there moves the
  line on. Secure Pools with no pool left free, and your side holding at
  least as many as the enemy, sends its turrets to posts round the enemy
  base (as Aggressive does first) instead of home to Defend; craft already
  did so.
- **The model-drawing guard keeps its records when it runs short of room**
  (`EngineMeshBuildGuard.h`, `DllBase.cpp`, T-1112; the guard above, as
  built for T-1111). When the guard's table
  cannot grow, its 256-entry journal used to overwrite its oldest record; a
  model whose record was pushed out could then be rebuilt while another
  thread was drawing it. The journal now keeps its records and only counts the
  ones it has no room for. A model that has no record is trusted only when no
  build has faulted, and faulted builds are remembered across missions (SEH,
  64 slots). On the normal path the first build and its record cost 135-192 ns
  instead of 574-706 ns. The mission-end line in VRV.log counts journal
  entries, dropped completions and faulted builds; 13 live runs on six maps
  logged 0 of each.
- **Cheaper decal vertices and terrain checks** (`CombatBatch.h`,
  `DrapedRouteCache.h`, `SatelliteRtsHost.cpp`, T-1112). Cached bullet-hole
  and decal vertices are written by two plain loops; offline this is 44 % less
  time for a 3000-mark frame, with the same bytes. The order-ring terrain path
  tests numbers for infinity by their exponent bits, which gives the same
  answer on all 2^32 floats. On the shared test machine the live FPS change
  was within noise (9 paired runs, median -0.8 %, sign test p = 1.0).
- **Probes check the DLL they measure** (`tools/Measure-VrvMission.ps1`,
  `tools/Test-MeasureProvenance.ps1`, T-1112). The loaded 32-bit modules are
  listed with Toolhelp32. The VRV.log provenance line, which now ends with
  `pid=N`, is bound to the game process it came from, and a conflict between
  the two fails the run.

## VRV 0.5.1 — drivable support craft and constructor repair

Status: **OFFLINE_VERIFIED / probe-verified in IA / owner play and two-machine
MPI UNVERIFIED**.

- **Drivable support craft** (`DrivableCraft.h`, `RuntimeFx.h`,
  `WorkshopBootstrap.cpp`, `UnitOrders.cpp`). Every constructor, APC, bomber,
  Archer (artillery) and service truck can now take a pilot: their ODFs are
  projected at load with `canRescue = true` and `AIOnly = false` (CPU-only
  variants stay untouched). The bomber and the Archer get the native Pick Me Up;
  constructors and service trucks get a VRV **Pick Me Up** row (key 8, root page
  only) because the native slot is Demolish/Medics there. The craft drives to
  the pilot and the pilot takes the seat within 14 m; a craft that never
  arrives gives up after 150 s.
- **Constructor build menu from the seat.** While you drive a constructor,
  Deploy opens its build list and packing up closes it; once the rig stands
  deployed, keys 1–0 build the item in front of it. When the building stands,
  the rig packs up by itself and you drive on (an upgrade or a demolition leaves
  it deployed for the next target). C opens and closes the list only while the
  rig drives, for F; it used to keep the list on screen after packing up.
  The engine itself builds (`EngineRigBuild.h`):
  it pays, checks pilots and prerequisites, and shows its own construction —
  the beams from the rig's arm for ISDF and Hadean, the rising chrome for Scion
  — with the rig's own sounds. The engine snaps the site to a 32 m terrain grid,
  up to 22.6 m from the asked spot. VRV allowed 16 m and answered about one order
  in five with "No room to build here" on free flat ground; it now asks the
  engine where the building would land before paying, and checks that place.
  Buildings never grow into each other or over the rig: a building takes whole
  32 m squares (a Kiln four of them), and VRV takes the nearest place ahead
  where all of its squares are empty, the same rule as the red outline in the
  commander's view. Before, two Kilns could stand 32 m apart, half inside one
  another, with the rig inside both. A row of the list you cannot order now is
  grey, as in the game's command panel; "(locked)" behind the name is gone.
  Undeploying or leaving the site cancels the build and the full price comes
  back (the engine itself returns only the scrap value; VRV pays the rest).
  A tracked rig the engine call does not cover builds the VRV
  way (paid at the start, the building placed after its build time).
- **Constructor repair.** A new **Repair** row (key 7) on an AI constructor,
  and C then F for the constructor you drive, repairs a damaged friendly
  building or gun tower: the target you hold (T), else the one you look at,
  else the nearest damaged one. The price is the share of the building's scrap
  cost its health lacks (a 50-scrap Gun Tower at 50% costs 25), paid up front;
  health comes back over the building's build time while the rig plays its
  construction animation under the engine's own construction effect (beams or
  chrome over the building, held short of finishing and never paid). Moving the rig away, a new
  order or boarding it stops the job and refunds the unrepaired share. The
  constructor answers with its race's repair voice line (ISDF `ivcons07`,
  Scion `fvcons06`).
- **Upgrade (Z) and Demolish (X) from the seat.** With the build list open on
  the constructor you drive, Z upgrades a building of yours to the class its
  ODF names in `upgradeName` (a Scion Kiln to a Forge): the one you hold (T),
  else the one you look at, else the nearest upgradable one within 45 m. The
  engine does it as its own upgrade does: it charges the new class's price,
  shows its construction effect over the building
  and, when the build time is over, replaces it in place, keeping its handle,
  its label and its health share. X demolishes the building or gun tower you
  hold or look at (never a guess), if its ODF allows `CanDemolish`: over the
  building's build time the construction effect runs backward, then the
  building goes and its `scrapValue` comes back to the team. Both need the rig
  deployed within 45 m; undeploying, driving off or losing the rig stops them
  (an unfinished upgrade refunds its price). The build list shows both rows
  with the price, the refund or why they cannot run.
- **Crews for constructors and service trucks.** Their ODFs are projected with
  `needPilot = true`: a constructor or truck now carries a pilot, loses one to
  a sniper and is left empty when its driver steps out.
- **The service truck you drive services** (`DrivableCraft.h`
  `UpdateDrivenService`). The engine's truck repairs and rearms only through
  its AI process, which does not run under a player: in a probe a tank 7.5 m
  from the driven truck stayed at 1414/3500 for 24 s. The truck you drive now
  works as its AI would, free: one patient at a time within its ODF
  `supplyRange` (buildings 12 m further, counted to their wall), at its
  `supplyRate` (else `healthRate` and `ammoRate`), the kinds its
  `serviceCraft`, `serviceBuildings`, `servicePilots`, `serviceSTs` and
  `serviceAllies` allow. The patient is the one that lacks the largest share
  of hull (ammunition counts half), the nearer one on a tie; it keeps the
  truck until it is full or 6 m past the range. A message names it and the
  service refresh shows on it every 2 s. The choice comes from the
  synchronized world only and runs in world 0 on every machine; the patients
  are saved in the new HNU6 save tail (HNU5 and HNU4 saves still load).
- **APC soldiers on a click** (`DrivableCraft.h` squads). With a player in the
  seat the APC's own process does not run: every Deploy spat out a new full
  squad and none came back. Now fire (a click) in the APC you drive sends its
  soldiers out in a ring 13 m around it, and the next click calls them back:
  they walk to the APC and get in; after the APC's `maxUndeployTime` (20 s)
  the ones within 150 m get in at once. Deploy only lands and lifts off: the
  squad the engine releases on it stays aboard. Soldiers lost are replaced at
  your Recycler (one every 3 s while the landed APC stands within 60 m). The
  squads are saved in the HNU6 save tail.
- **Bomber drops its bomb on a click.** The bomber has no weapon of its own
  (`weaponMask 00000`): fire in the bomber you drive now drops its bomb (the
  ODF's `bombName`, the Day Wrecker) from 20 m up or higher. The bomber's
  ammunition is its load: after the drop it is empty until you land within
  40 m of your Bomb Bay, which reloads it in the bomber's `reloadTime` (10 s).
  The pocket service and the scrap bonus no longer refill a bomber's or an
  APC's ammunition (the auto pocket had reloaded the bomb a second after the
  drop). The bomber still goes down with its Bomb Bay (the engine's rule, you
  come out as a pilot); you are warned once when the bay falls to 25 %.
- **Empty craft lands.** An APC, bomber or Archer its pilot leaves in the air
  now sets down instead of hanging where it was: VSR flies them and "deployed"
  is their landed state, so the empty craft is deployed. Any empty one left in
  the air (the crew of a native Pick Me Up bails out at 77–85 m) is found every
  2 s and brought down too.
- **Flying Pick Me Up lands by the pilot.** Within 60 m VRV takes a native Pick
  Me Up of an APC, bomber or Archer over before its crew jumps: the craft flies
  to the pilot, sets down within 25 m, its crew steps out and the pilot gets
  in from up to 32 m. A crewed flyer is ordered down with a priority deploy:
  a plain deploy lost to its Go To, so the bomber and the Archer hovered at
  about 80 m over the pilot.
- **Archer cockpit view upright.** The Archer's eye point sits on its folded
  turret and looks backward and upside down, so the cockpit view was inverted
  and driving forward looked like driving backward. The cockpit camera now
  turns such an eye the right way up; only the view changes, the craft and
  its aim do not. Third-person views are unchanged. The view also stays level
  while Deploy folds and unfolds the gun: the eye rides on it and swung from -47
  to +85 degrees.
- **Seat hints.** Taking the seat of a constructor, APC, bomber, Archer or
  service truck says in one line what its keys do.
- **Multiplayer.** Rig builds, Pick Me Up, repairs, upgrades and demolitions
  travel through the VRV order stream (tags 11, 12, 13, 14) and run in world 0
  on every machine; the jobs and demolitions are saved in the HNU5 save
  tail, the driven trucks' patients in HNU6, landings under way, seat triggers,
  rigs packing up and each player's last craft in HNU7 (HNU6, HNU5 and HNU4
  saves still load).
- **Less defense-planner hitching** (`UnitDefense.cpp`). A refused Secure
  Pools retry now waits 30 s instead of 10 s, and at most one retry runs per
  turn. The owner's play log showed RetrySecure taking 25–33 ms every 10–20 s.

## VRV 0.5.0 — performance edition, audit X

Status: **OFFLINE_VERIFIED / 0.5.0_RELEASE_CANDIDATE / LIVE_UNVERIFIED**;
the original customer 1–2 FPS incident is **CUSTOMER_INCIDENT_OPEN** until an
equivalent live reproduction passes. No live FPS improvement is claimed below.

- **Defend/Secure Pools planning snapshot cache** (`UnitDefense.cpp`,
  `UnitDefense.h`, `UnitOrders.cpp`). Terrain height, flatness, line of travel,
  terrain visibility and map-boundary tests are pure functions of the
  synchronized map; inside one planning batch (one authoritative turn, or one
  player order batch between turns) their exact results are reused. Keys are
  the exact IEEE-754 bits of every input coordinate and every value is exactly
  what the native query returned, so candidate order, scoring, the chosen
  post/route and issued commands are unchanged. The batch is invalidated at
  `Init()`, `LoadTail()` and every outermost scope; construction flattening,
  mission-script edits, save/load and map changes all happen between batches.
  The map-boundary data is now built once per batch instead of once per
  transient query. The production 15-turret fixture drops from **258,045 to
  223,749 terrain probes** (−13.3%) with **1,508/1,508** decisions identical;
  the offline wall-clock is fixture noise, not a live claim.
- **Defense decision telemetry** (`UnitDefense.cpp`). One bounded line names a
  decision of 20 ms or more (candidates, accepted, ground/spacing/route/view
  rejections, threat checks, cache queries/hits); a periodic line reports the
  decision count, median/P95/max, cache savings and retry/refusal counts.
- **Continuous 10-second performance flight recorder**
  (`PerformanceCapture.h`, `UnitOrders.cpp`). The render thread records every
  successful foreground Present interval into a fixed 192-bin distribution (no
  allocation, mutex or I/O). Every 10 s the owner thread logs successful
  presents, average FPS, P50/P95/P99/P99.9 frame times, 1% and 0.1% lows,
  min/max, excluded long/background frames, simulation turns and TPS, focus,
  Escape and world state, map name and the loaded build id. A second line
  reports the average exclusive attribution buckets for the same window.
  Background presents and transition frames of 500 ms or more never enter the
  distribution. Statistical definitions are in `docs/PERFORMANCE.md`.
- **Process memory telemetry** (`UnitOrders.cpp`). Once a minute: working set,
  private committed bytes, virtual size and peak, largest free address range,
  pagefile and page faults, with the 32-bit address-space pressure visible
  before a batch allocation fails.
- **Settings panel stage timings** (`GamePrefsHost.cpp`). The first built page,
  a page switch, a remake and a radar-preview rebuild now log their own stages
  (swatches, preview render/write/mount/release, stream switch, native
  `IFace_Exec`/`IFace_ExecScaled`), so the owner's 1,758 ms Form-page stall and
  the 118–128 ms follow-ups can be attributed to one stage in the next live
  run. No behaviour change and no unmeasured "fix" is claimed.
- **Differential defense harness** (`tools/Test-Defense.ps1 -NoPlanCache`).
  Builds the same production source with the cache inert and runs the complete
  1,508-check fixture, proving the optimized path preserves every ordered
  decision and query count.
- **Frame guard covers the Killfeed kill path** (`KillfeedHost.cpp`,
  `tools/tests/KillfeedHostTests.cpp`). The first kill of a craft kind with no
  icon file read its mesh and rasterized a 64×64 picture synchronously (15–172
  ms, measured in the owner's log); the frame guard already promised that a
  generated Killfeed icon never runs on a frame the game has lost, but the kill
  path bypassed it. A kill inside an armed guard now queues the kind exactly as
  an appearing object does and keeps the generic craft/building glyph; the
  picture is drawn on the first idle UI tick after the frames recover and the
  row takes it with the next rebuild. Healthy frames are unchanged. The host
  fixture adds 5 checks (30,041) proving no mesh read and no mount on the lost
  frame, and the picture, once, after recovery.
- **AI combat target ranking** (`TurretPriority.h`, `EngineTurretTarget.h`,
  `ObjectScan.h`, `AiDispatch.cpp`, `UnitOrders.cpp`, `CpuTactics.cpp`,
  `UnitDefense.cpp`). Every target pick now follows Combat > Service > Building
  > Pilot: the native hook splits the old NonCombat tier, and the DLL AI's own
  attack choices (commander, lieutenants, idle fighters, guarded escorts,
  hunters, Attack-Move auto target, carrier waves, raid threat response and
  stationary turrets) use a ranked spatial pick instead of nearest-any. A unit
  no longer stops to shoot a scavenger while combat craft shoot at the
  commander; buildings come third and pilots stay last. The synchronized
  tie-break keeps every peer's choice identical for MPI lockstep.
- **Busy-base turret fire pressure snapshot** (`UnitDefense.cpp::StationFire`,
  `tools/tests/DefenseTests.cpp`). Picking a target for an autonomous turret
  counted how many friendly turrets already fight each candidate by rescanning
  the whole turret list for every candidate — O(turrets × candidates) native
  reads per turret per turn, a real cost in a large base. The counts are now
  snapshotted once per call in a small open-addressed table with an exact scan
  fallback if it ever fills; no turret's fight can change during the call, so
  the values are identical. The 48-candidate/48-turret fixture drops from
  **2,352 to 143** `IsAlive2` reads, the chosen targets and ordered commands are
  unchanged (`Test-DefenseDiff` 1,703 commands), and `Test-Defense` passes all
  **1,663** checks in Debug and Release.
- **Defense safety snapshot** (`UnitDefense.cpp`, `UnitDefense.h`). The owner's
  30 FPS scene log (`VRV-20261211-020557`, quarry.bzn) showed `RetrySecure`
  planning decisions of 30–49 ms with 80–93k threat checks each; the
  per-candidate `SecurePoolSafe` replay re-read `IsAround`, `IsAlive2`,
  `IsBuilding`, `IsPowered`, `IsTeamAllied` and the base slots for every
  candidate and threat. `Scan()` now snapshots each threat's building/power
  flags, weapon reach, all base slots and the alliance matrix for the turn, and
  `SecurePoolSafe`, `EnemyNear`, `PathDangerous` and `NearEnemyBase` read it;
  liveness is checked live only for a threat that would veto the leg.
  Decisions are unchanged (`Test-DefenseDiff` 1,703 ordered commands identical,
  `Test-Defense` 1,664 checks in Debug and Release), while 50 safety replays
  with 24 threats add no native eligibility reads (fixture bound: 4).
- Version 0.5.0 across `VERSION`, build identity, package metadata and docs.

## VRV 0.4.9b — pixel-sharp HUD, MapRadar & fonts + performance campaign (T-1067 / T-1068)

- **Pixel-sharp NO-AA HUD, MapRadar & fonts** (`EngineCrosshairSharp.h`, `New-HudColorize.ps1`, `mod/Data/HUD/colorize*.dds`):
  - Rebuilt all nine `Data/HUD/colorize*.dds` radar/HUD sprite sheets with `-if POINT -m 1` (single-mip sharp pixels, zero bilinear blur).
  - Extended `EngineCrosshairSharp` (`D3D11_FILTER_MIN_MAG_MIP_POINT`, `CLAMP`, `MaxLOD=0` + `Sprite::Draw2D` integer quad snapping) to cover the `MapRadar` terrain bitmap (`*(image + 0x4aa0d4)` on the zero-syscall fast path, tracking mid-mission recreation immediately), radar/HUD `colorize*` sprites, `bzone`/`blnkspot`/`sight`, IFace scaled `colorize*.dds` sheets, and engine UI font atlases while keeping 3D world textures smoothly filtered (`Test-EngineCrosshairSharp.ps1` 499 checks Debug+Release).

- **Shared per-route visual-route demand & fair persistent scheduler** (`VisualRouteScheduler.h`, `SatelliteRtsHost.cpp`):
  - Replaced coarse visibility gating with a shared per-route `RouteDemand` policy matching ground, Satellite, Map Radar, and Cockpit Radar consumers independently (preserving unselected direct-order routes, `ForceAlways` role exceptions, builder sites, and scavenger pool routes while skipping native A* and approach work for unrendered routes).
  - Replaced the per-publication 256-slot array with a bounded 512-slot persistent fair queue (`O(1)` lookup, `O(log N)` priority queue + 4-way 8192-slot served history) with coalescing, cancellation, generation-safe invalidation, backpressure, adaptive `FrameGuard` budgets (4 tiers from `8/2000µs` down to `1/250µs`), and complete stage-level cost/percentile telemetry.
  - Moved visual builder approach queries into the same scheduled budget with a TTL/radius-keyed `ApproachCache`; added relaxed-atomic independent `EngineRigApproach` (`ResolveRigPlanDest` / `PlanRigPath`) telemetry without altering authoritative construction behavior.
  - Replaced `QPC * 1e6 / freq` with overflow-safe monotonic clocks, wired local spatial (`96 m`) and mission/save/world navigation invalidation, and implemented exact target-average `PublishClock` with anti-burst protection (exact 8.00 Hz at both 20 TPS and 10 TPS).
- **Terrain-draped route geometry cache, draw batching & radar cache** (`DrapedRouteCache.h`, `SatelliteRtsHost.cpp`, `EngineMapRoutes.h`):
  - Added a 4,096-slot 2 m terrain height cache (`TerrainCellCache`), 512-slot 4-way station-strip `RibbonGeometryCache` (reusing unchanged spans across scrolling dash phase, opacity, and selection while streaming moving first spans), batched white-sprite overlay submissions (`AppendMeshBatched`), and 2D projected-segment caching for Map/Cockpit radar routes.
- **Wave 2 Deterministic World Object Index** (`WorldObjectIndex.h`):
  - Synchronously invalidated per-world (`0..3`) handle cache wired across `DllBase`, `ObjectScan`, `SatelliteRtsHost` (unified single-pass overlay enumeration), `UnitOrders`, `UnitDefense`, `HealAll`, `AiDispatch`, `CpuDirector`, `CpuTactics`, `AvionicsHost`, and `CombatVisualsHost`, preserving native handle order and MPI lockstep determinism.
- **Hidden UI & persistent logging** (`UnitOrders.h/.cpp`, `VrvLog.cpp`):
  - Cached `StatusPanel` queries per UI tick, gated pure-editor helpers when the editor is closed, and switched `VrvLog` to a persistent shared Win32 append handle with in-memory 4 MB rollover tracking.
- **Defaults hygiene & offline verification**:
  - Restored 7 runtime-contaminated `mod/Data/vrv_defaults_*.bin` blobs while keeping intentional `vrv_defaults_0060.bin` (`vrv_shell_prefs.cfg`).
  - Added `Test-VisualRouteScheduler.ps1` (877 checks), `Test-DrapedRouteCache.ps1` (41 checks), and `Test-WorldObjectIndex.ps1` (123 checks); declared suite passed **140/140** and `build.cmd native` built all 6 DLLs (`LIVE_UNVERIFIED` — no game launched).

## VRV 0.4.9a — the presentation guard for late frames

- Presentation guard (`FrameGuard.h`): while the game's frames stay later than
  200 ms (under 5 FPS), VRV rebuilds no presentation resource. The Killfeed
  generates no icon and rewrites no layout, and no presentation stream
  (Killfeed, Damage Direction, Hitmarker, Target HUD, Avionics, hit sounds) is
  written or mounted; each caller keeps its previous resources and retries once
  the frames recover below 80 ms. A game at 25 FPS or better never arms the
  guard, one hitch arms it for a single frame, and gameplay, orders, AI and
  simulation state are never deferred. `Test-FrameGuard.ps1` covers the
  hysteresis with 16 native x86 checks.
- Diagnostics: the UI tick's `Frame:` line states the DLL's own per-turn work in
  a frame (total, worst turn, call count) beside the engine's turn count, the UI
  tick and the world's object count, so one slow-frame log separates VRV from
  the engine.
- Deferred rebuilds stay deferrable: a rebuild the guard holds back is not a
  failure. Damage Direction, the Avionics radar and the Killfeed layout keep
  their mounted resources and retry after recovery, instead of switching the
  indicators off for the whole mission or dropping the layout cache.

## VRV 0.4.9 — AutoBuild loadouts, 3D Go To markers, radar routes & combat fixes

- AutoBuild & unified key `F`: resolves BZCC 2.0.185 `<odf>:%X` team clones and
  live `customCost` so AutoBuild preserves Factory/Recycler weapon loadouts;
  unifies AutoBuild on key `F` for every race and producer (keeping native slots
  `9`/`0` intact) and validates solo-MPI AutoBuild/AutoPod commands.
- 3D Go To markers, radar routes, ground marks & 2-row `Ctrl+.` tabs:
  dedicated `Ctrl+. > 3DMark` page (38 live settings covering 8 outer shapes,
  5 animations, light beams, 7 crosshairs, 7 pointers, 5 unit-icon modes,
  F1..F10 labels, glow disc & per-layer colours), expanded `Ctrl+. > Routes`
  (26 settings: 8 radar destination marker shapes, independent Cockpit Radar
  opacity/marker colour & idle opacity), expanded `Paths`/`Form` (8 target ring
  shapes/animations, dedicated enemy `Attack col` and `Target end` /
  `Target end col` fixing the white mark under attacked enemies, formation slot
  mark styles, ground click-pulse customization, and live-synced mirrored
  toggles), a 2-row bottom tab bar fitting all 21 tabs cleanly across `Ctrl+.`
  and Options, and persistent builder site paths/rings (suppressing stale idle
  rig paths).
- Controls & third-person camera: separates RTS `Shift+Click` waypoint queuing
  from FPS `Shift+Space` ground Go/Attack (ignoring hovered units, inactive
  panels and chat input) and eliminates moving third-person reticle jitter.
- Combat, turrets & autonomy: combat-first turret targeting with defensive
  memory checks, no dry-firing on empty turrets, pocket-charge wait / reload-and-return
  behavior, 5-minute safe-idle Auto-Defend (without uprooting well-stationed
  turrets), restored Recycler free service pods (with tech-unlock checks),
  `CMD_GET_RELOAD` routing for full-hull low-ammo fighters, and Scions armed
  with Arc Cannon stay unmorphed instead of wasting time morphing.
- Enemy AI, FX & polish: veteran diagonal strafe-jump nose-down retreat boost
  (`W+A/D+E` + nose down, ~133–153% speed) for retreating, repairing and rearming
  AI hovercraft across player orders, CPU tactics and native repair/reload trips,
  reliable critical-HP enemy AI disengagement/retreat (repair pod -> service
  bay -> rear of home base -> service truck -> emergency disengage, protected
  from `AiDispatch` overrides), completed enemy ISDF gun towers, refreshed
  minigun particle FX, Constructor Empty Scout `buildTime` matching the Recycler
  (plus localized/direct-list constructor handling), and no spurious ragdoll
  corpse on vehicle boarding.

## VRV 0.4.8 — Satellite formations, Go To modes, AutoBuild & battle FPS

- Satellite RTS & tactical orders: 3-way Go To mode (`Forced` / `React` / `Attack`,
  default `Attack`) in Game Prefs Sat page; Go To Nav supports attack-move;
  reliable group formation targeting on rapid re-orders (eliminated 50/50
  single-point collapse), per-unit arrival pulse markers, and full-cohort
  simultaneous engagement in Destroy Hunt.
- Satellite path visibility: `Picked` mode honors explicit per-role exceptions
  (such as scavengers going to pools and constructors moving to build) and
  suppresses zero-shield bars.
- Constructor `Build Empty Scout` (20 scrap): works on stock/VSR constructors
  without "Impossible!" via direct field assembly fallback and pilot-AI cleanup.
- AutoBuild & scavengers: fixed 15 s open-menu `CMD_DONE` deadlock, allowed
  `CMD_GO`/`CMD_STOP` rally points as idle, added `BUILD_QUEUED` timeout and
  fast rejected-order recovery, prevented duplicate scavenger queues on spawn
  ticks, and kept scavengers #2+ claiming free pools automatically.
- Balance & performance: excluded active `magnet` mines (activated MFF / MITS
  stage 2) from the 600 s dormant mine timer; capped per-frame bullet-hole draw
  budget to ~6 ms during heavy battles; pre-warmed common VSR/Hadean killfeed
  units before mission start to eliminate mid-match UI stalls; fixed corrupted
  animated loading logo texture binding.

## VRV 0.4.7b — Air Roll menu and multiplayer

- Keep the Hotkeys introduction on its own page so the Air Roll heading has
  room in both Options menus.
- Open Hotkeys from Game in network Strategy, ST Capture and MPI. Carry
  each player's Air Roll tuning from the main menu into the match.

## VRV 0.4.7a — Smoother Air Roll

- Short jumps stay below the default Air Roll start height. Pushing Q or E
  farther above the hover cushion gradually increases bank angle and roll force.
- The Air Roll page adds an on/off switch, optional gradual strength, start
  height, rise to full strength and adjustable smoothing in both control modes.

## VRV 0.4.7 — Air Roll, Mortar Bikes and loading

- Prepare shell options first and process AI plans in parallel with map setup.
  Keep the loading screen animated during mission preparation.
- CapsLock uses the Portable Service Pod. Q and E bank airborne hovercraft.
  The bindings and the Air Roll speed, acceleration, bank angle, mode and leveling save with the player profile.
- Restore Mortar Bike firing by separating the Jet slot from the mortar group
  and enabling the native attack task's weapon selector.
- Skip mine-policy lookups on each simulation turn for craft without mine dispensers.

## VRV 0.4.6 — Skirmish startup hotfix

- Preload the starting recycler during map loading and mount the initial killfeed once.

## VRV 0.4.5 — Untouchable buff, weapon-panel Service Pod, Experimental IA toggles & fixes

- **Untouchable cumulative mobility buff & `#3932FF` HUD bar** (T-1016, SRC-889). Every
  mobile unit (combat and service) accumulates up to +25% speed and agility over 5 min
  of active movement without taking damage, plus up to 25% lighter gravity strictly for
  airborne hovercraft (tracked vehicles such as Service Trucks, Scavengers and Assault
  Tanks stay grounded). Any damage — including shield-absorbed hits — resets to 0 with a
  30 s lockout. Displayed as a 10-segment `#3932FF` band along the inner ammo arc.

- **Portable Service Pod integrated into the weapon panel** (T-1013, SRC-886). Replaces
  the old pocket discs, SCRAP shard and JET word/counter with a clean bottom weapon-panel
  row (raising the craft wireframe above it). Two charges restore 1500 hull + 1500 ammo
  each (left cell spends first, right-to-left cooldown fill: 60 s use / 15 s hit block)
  before switching to `use scrap` (30 s / 30 s).

- **Experimental (IA Only) Play settings: Ragdoll & VRV Tactical Radar** (T-1018,
  SRC-891). Added default-Off IA-only toggles in both `Esc > Play` and
  `Main Menu > Options > Play` (persisted in `VRV-experimental.txt`, zero save-file
  impact). Enables articulated pilot/walker death ragdolls directly in IA and completes
  VRV Tactical Radar to playable in-game state (one-click APD/RWR/MWS/IFF/TAD/CMS,
  `Ctrl+Alt+R` RLD mode switching `DEM`/`TSM`/`THR` with live cockpit radar grid
  overrides, and 3D world-to-screen target reticle brackets).

- **Mortar elevation ladder live fix** (T-1017, SRC-890): reads the player's live
  selected weapon bitmask (`WeaponHolder+0x9c`) and projects ladder assets directly at
  mission start.

- **Green build-zone placement fix** (T-1015, SRC-888): relaxes `CheckFlat` (`0x27191c`)
  so green build-zone tiles bordering differently flattened buildings no longer trigger
  false `CAN'T DEPLOY`, while preserving every red-zone, slope and occupancy check in
  `CheckBuildCells`.

- **AutoBuild & Hadean updates** (T-984..T-994, T-1014): tech-locked combat unit
  fallback, dual-producer scrap fairness & `CMD_DROPOFF` idle fix, `Min scavengers` in
  VRV Orders (counting mobile scavengers only, persisted in save tail `HNTX` alongside
  Concurrent Scrap), Hadean slot 11 (`F`) AutoBuild keeping key `0` native, plus Hadean
  bulletholes and weapon audio projection fixes.

- **Instant Action `Random Map` button, menu overlap & Map Creator fixes**
  (T-1009..T-1012, T-1019, T-1020): `Random Map` button beneath the minimap preview
  (click + Enter), end-of-game Main Menu / debrief overlap fix (`AutoStart`, mutual
  `Deactivate`, `GuardShellOverlap`), Map Creator `My maps` row-index fix and
  `Open as: Edit (no script) / Play` mode without enemy base respawns.

- **Upgraded Extractors are a restoration aura** (T-980, SRC-858). An
  upgraded extractor (an ODF that provides
  `virtual_class_extractor_upgraded`, the same identity the killfeed icon
  uses) mends its own hull 2% of its maximum every 30 s from the moment it
  stands, with no damage wait. Around it, every allied object within 500 m,
  buildings included, regains hull and ammunition: 2% of the object's
  maximum per 30 s window, dripped continuously second by second (the
  window's phase carries the rounding, so nothing jumps), at the full rate
  within 100 m and linearly down to nothing at 500 m. Overlapping auras do
  not stack; the towers themselves are excluded from the scan and heal once
  in their own step. Plain extractors keep the T-972 rule: 1% every 30 s
  after 90 s without attacks. Lockstep-safe: world 0 only, all timers in
  turns, state saved with the mission tail.

- **Death ragdolls are articulated** (T-960, T-966). Pilots and walkers now
  fall as a pelvis plus chest joined by a flexible spine under anatomical
  cones, with knees, elbows and ankles; a hit pitches the upper body over
  planted feet; walker hulls tumble in 3D instead of freezing on one axis.
  Constraint solving no longer creates speed (corpses stop launching and
  pole-vaulting after a nearby blast), a corpse is put to sleep only while
  lying down instead of balancing upright on its head or hips, and the rig
  binds the visible drawn triangles instead of hidden collision vertices so
  bodies rest on the terrain.

- **Third-person cockpit camera** (T-959): the cockpit commit path is
  stabilized on its own, removing the rigid camera's endless micro-stutter;
  the camera hooks now cover the cockpit commit sites.

- **Pilot landing input** (T-968): landing while a movement key is held keeps
  the pilot walking instead of standing still until the key is released and
  pressed again.

- **Computer aim and the mortar ladder** (SRC-855/T-975, T-964): computer
  attacks target extractors above the hull instead of the ground beside
  them, and the mortar ladder keeps the mortar when another weapon slot is
  selected, with a per-mission ODF cache for the selection test.

- **Map pool screen** (T-976, T-977): the main menu no longer bleeds into the
  map pool panel; the shell pages and profile defaults were regenerated.

## VRV 0.4.4 — battle FPS optimization, hit blood & AI/pod fixes

- Battle-loop and decal rendering optimizations without altering game rules:
  `UnitDefense::ClearFireLane` caches inherited `collisionRadius` per mission
  ODF and pre-filters blockers by squared envelope before ODF lookups, while
  `ClearMoveTarget` and `StationFire` skip fire-lane checks for candidates that
  cannot beat the current best score. `CraftSpeed` results share the mission
  ODF cache (`ClearCachedODFInfo`), `UnitOrders::HeavyMoveFire` caches each
  fighter slot's heavy flag, `AdoptHunts` gathers pending hunts in one pass, and
  HUD/build-progress updates skip unchanged writes or hidden panels. Planar ground
  blood and scorch decals (at most 2 cm height deviation) flatten to one quad
  instead of 16 quads, `StaticDecalCache` expands to 12,288 open-addressed
  entries with inline single-quad storage, `SkinSurfaceCache` expands to 128
  entries, `BloodTone` replaces per-decal `std::pow` with a 256-entry linear
  RGB LUT, `ResolveOdfRace` caches ODF races per mission, `DrawnSurface` skips
  per-hit model-name string checks, and `TraceBloodRay` pre-collects nearby
  building pads once per ray instead of scanning `grounds` on every step.

- Living combat units, walkers and pilots now leave Counter-Strike 1.6-style
  hit-blood splatters (`BLOOD1..8`) projected onto the ground behind them when
  struck by gunfire; static buildings and props never bleed. **Ctrl+. >
  Bulletholes** adds **Stack blood** (Off coalesces overlapping drops like CS
  1.6; On stacks them), **Team blood** (tints blood by the victim's team
  colour), and **Blood bright %** (`10..200%`). Bulletholes mark tracking and
  decal atlas texture lookups are also optimized to reduce frame cost while
  preserving the draw limit.

- Giving **Defend** to turrets on compact maps or inside ringed craters no
  longer refuses with `DEFEND: NO REACHABLE BASE POST FOUND`: enemy-base
  clearance scales with the actual base-to-base distance and falls back to
  inner rings down to 55 m when outer rings sit behind crater walls.

- Scion scouts on **Defend** or **Patrol** no longer stand idle or drop their
  job when the engine clips a long `Go To` waypoint along the ray, when an
  enemy sits under a distant enemy gun tower, or when an enemy craft enters
  self-defense range.

- Damaged or low-ammo Scion scouts now reach service pods parked beside or
  behind the Recycler via a local flank waypoint and leave a no-pod repair hold
  once passive Scion ammo regeneration restores their ammo.

- A Hard computer attacks in two prongs on opposite flanks, pushes its
  standing turrets out past the perimeter (they count as ground held), keeps
  its ambush nearer the way in, and splits a raid of three or more so both
  prongs strike the same target. The owner's "turrets do not push out, the
  computer is not smart enough" report.

- Mortar bikes no longer stand idle: the engine plan can park one on a look-at
  order that never moves or ends, which left it owned by no AI layer. A
  standing bike now takes any enemy within 200 m, a look whose object is gone
  is let go, and raids, patrols and ambushes can claim the bike. The owner's
  "mortar bikes can just stand and do nothing" report.

- A craft standing on a service pod no longer spawns the green refresh wash
  every frame: the engine calls the pickup callback repeatedly while the pod
  stays under the craft (a full pocket never takes it), and one pod now owes
  one credit and one wash, not one per callback. The pickup log line also
  stops repeating.

- The pocket cooldown no longer doubles the scrap one: with both service
  charges spent only the SCRAP indicator's ring counts down, instead of a
  second ring on the empty first disc. Fixed the owner's "cooldown counter is
  duplicated again".

- The Q scrap absorb now needs a loose scrap within 15 m: the piece is eaten
  and heals a tenth of the missing hull and ammo; with no piece in reach Q
  does nothing and spends no cooldown. Fixed the owner's "must drive close to
  the scrap for the consume to work".
- The cooldown after the last pocket service charge is now visible: the ring
  keeps filling on the disc the next pod refills, where before both empty discs
  showed no timer for 30 s after the second charge was spent. The scrap timer
  is the ring alone — no numbers on screen. Fixed the owner's "no cooldown
  after using 2 pocket pods, then it worked after damage".
- The SCRAP indicator's ring now shows the 15 s block after a hit, arc by arc,
  as the pocket's own ring does; the indicator stays visible (grey) while the
  block runs. Fixed the owner's "no cooldown visible when Scrap is usable after
  an attack".
- The ground-scrap bonus now consumes the loose scrap piece that Q absorbs, so
  the piece does not stay lying on the ground; the craft must have a loose
  scrap within 15 m, and with none in reach Q does nothing (no bonus and no
  cooldown spent).
- One picked-up Service pod stocks one pocket service charge (a full pocket
  takes nothing), and the pickup is heard from the engine's pre-pickup
  callback, so driving over a pod now actually refills where the post-pickup
  hook could lose the pod. Fixed the owner's "picked up a pod, no charges came
  back" report.
- AutoBuild keeps producing while a recycler, factory or constructor page is
  left visible; only a command menu being composed pauses it, and never longer
  than 15 s. Fixed the owner's "AutoBuild stopped" report.
- The ground-scrap bonus no longer draws a third circle: its shard stands in
  the right-hand charge disc, the cooldown ring wraps that disc, and the word
  SCRAP is centred under the two discs.

## VRV 0.4.3 — editor and new-user fixes

- A Service pod picked up after loading a save plays the VRV pickup sound
  again, instead of the old stock recording.
- Pocket service charges: a craft carries two. **Q** spends one to repair and
  reload it at once, 30 s apart and never within 15 s of a hit; one friendly
  service pod picked up on the ground stocks both charges, and a friendly
  service bay with hull and ammo already full stocks them too. Two discs by
  the hull gauge read hollow when spent and lit when carried; the ring sits
  only on the disc the next use spends and fills as the blocking cooldown runs
  out, the 15 s after a hit included. Both discs stay grey while blocked, and
  they hide while a menu covers the screen. With the pocket empty, the SCRAP
  indicator below the discs shows the ground-scrap bonus, and **Q** absorbs it
  for a tenth of the missing hull and ammo. AI craft spend a charge in place
  on a repair order when they were not attacked in the last 15 s, instead of
  driving to a pod.
- An Armory's free empty scout now leaves from the Armory's front bay, the way
  its crates leave the building, instead of appearing in the open beside it.
  The empty craft is set down ahead of the building facing outward; a crowded
  bay still falls back to the nearby spawn so the five-minute bonus is not lost.
- Shift+F12 uses Free/Lens settings even from a Camera Pod; camera movement
  no longer triggers save/editor/cheat shortcuts. Video settings include
  +50/+10/+5/+1 and -1/-5/-10/-50 buttons for the selected value.
- Solo filming time controls keep frame timing consistent through slowdown,
  acceleration and return to 1x, clearing leftover clock correction on return.

- Map Creator's new-map and Blank launches explicitly enter an editing
  session. Direct `/edit` and `-startedit` launches authorize that session
  once per process, including the editor cheat required by Ctrl+E.
- Holding Ctrl+Z applies one undo until the keys are released, for native
  editor actions and VRV path edits.
- Camera Pod aliases use hidden, stealth, non-targetable spectator settings.
- New User starts its packaged-defaults check correctly in Windows PowerShell.
- Mirror and terrain tools accept the engine's size-query convention when
  reading indexed terrain resources.
- Killfeed rows no longer show a question mark instead of a picture. A craft
  with no icon in the pack (a player's custom craft, a Harvester) gets a
  neutral craft glyph drawn by VRV, and an empty icon slot is a dash. Each row
  also sizes its own background to its own killer and victim names instead of
  borrowing the longest row's width, and the fitted width follows the exact
  name lengths rather than rounding them up to four-character buckets, so a
  short row ends just past its text instead of in a dead black block.

## VRV 0.4.2 — fresh Workshop candidate

- Hit numbers: optional **Stack hits**, separate damage/healing totals, and
  birth positions above the model roof. Alt+X confirmation receives native
  mouse input while Ctrl+. settings are open.
- Armories supply a free empty scout of their race every five minutes,
  separately labelled and capped at five nearby Armory-origin empty scouts.
  Recycler-built empty scouts do not consume that stock limit. Their private
  craft definitions retain the race prefix required by the native engine.
  A new Armory gives its first scout immediately; Scion stock is labelled
  **Stronghold (Scion) Empty scout**. Service Bays also give their first pod
  immediately, then one per minute. Their two-pod stock limit counts only
  free Service Bay pods, independently of recycler purchases.
- Deployed mines last ten minutes. AI leaders retain native attack steering
  instead of receiving periodic sideways velocity overrides.
- Bullet-hole rendering combines consecutive identical materials into larger
  native submissions while preserving triangle and blend order and visual settings.
  Ground decals fully outside the current camera are skipped before geometry
  submission; marks crossing the view edge keep their full terrain grid.
  Holes on animated hulls reuse each face's skinned corners within the current
  bone snapshot, refreshing them for every camera draw.

- Tactical Avionics (experimental, off by default): Ctrl+. > Combat HUD >
  **Avionics (exp)**. A small status row on the right, above the target
  panel, shows TVL, IFF, TAD, RWR and CMS: green works, grey switched off, dark
  not available yet. When an enemy your team can see picks you as its
  target, a centred line reads `TRACKING HOSTILE 350 M` with an amber
  arrow box on its left pointing at the attacker (12 up, 3 right), and a
  short double tone; when no track is left it reads `THREAT CLEARED`.
  **Warn banner** chooses Off, Clock (`TRACKING HOSTILE 3 O'CLOCK 350 M`,
  no arrow) or Arrow. It never guesses about enemies nobody sees. Switches
  for the row, the tracking alert and the tone; tone volume and shifts for
  the row and the line. Only your own screen changes, so it is safe in
  multiplayer.

- Missile warning and countermeasures (experimental, off by default), below
  the avionics switches on Ctrl+. > Combat HUD: a hostile guided missile whose
  own engine target is you raises a `MISSILE INBOUND` / `TARGETED` banner with
  its range closing, and a short triple tone. **Ctrl+Alt+C** spends one of
  three charges to clear one confirmed missile's engine target (8 s cooldown;
  it costs a charge even when nothing is left to clear, and it is refused in
  network games). A local **Failure test** shows one chosen subsystem FAILED
  for 6 s and restarts it once; it never touches the world. The same page's
  Announcer, Killfeed and Hitmarker studio buttons sit below the new rows.

- Bullet holes on Scion craft and the ISDF Constructor. Their models bend on
  bones, so hits used to leave no marks. Now holes sit on the hull and move
  with the legs, arms and morphing parts.
- Bullet holes and decals per weapon. Guns no longer leave scorch or mortar
  cracks by default, so a long burst stops blackening the ground. In play,
  Ctrl+. > Bulletholes has **Weapon** (Guns, Cannons, Rockets, Mortars,
  Specials, Shields, Hand guns, Packs, Other) and **Decal** (Plain holes,
  Metal holes, Scorch, Mortar crack, Pilot blood) pickers. Below them, the
  chosen decal of the chosen weapon has its own on/off, size, opacity, life,
  fade, draw range, tint and blend. Values never changed follow the shared
  Bulletholes lines, and a line's Reset returns it to them. Settings apply to
  existing marks at once; scorch, crack and blood size apply to new marks.
  A blast that several weapon kinds share gets a private copy for each kind,
  so a rocket's hit does not use the guns' settings. Every player in a
  network game makes the same copies.
- Scaled VSR mortar bikes get their own wrecks even when the installed game
  supplies only the original unscaled baked model. The same fallback covers
  other scaled craft with an available hull, retaining its full detail.
- CPU craft leaving a fight for ammo or repairs drive to a suitable supply
  pod, or return home when none is available. They no longer wait in the
  field under the targetless service command seen on stalled Scion craft.
- Startup preloads the laser weapon through its powerup and warms free
  supply pods before their first in-game build. Weapon and ordnance files
  are no longer passed to the engine as game-object definitions.
- Map editor: a **Sounds** tab places sound points. Type a name or pick one
  from the list of every sound the game finds (stock, mods, your addon, the
  map's own folder), then set Volume, Range (up to 2000 m), Every (seconds
  between plays; 0 is a seamless loop), Random (spread of the interval), Pitch
  and Full volume (the part of the range at full loudness). Place puts an
  invisible point at the view's centre; Take, Set and Delete work on the
  point nearest it; Play previews the file; Hear points switches them on or
  off while editing. Points are saved with the map and sound in play for the
  local player only, paused in the Escape menu. It replaces the Weather
  tab's "Make sound loop", whose objects never sounded.
- Ejected AI pilots release the trigger when their target disappears or a
  shot is blocked. They aim vertically as well as horizontally, including
  while airborne, and retain native flight controls until they land.
- Idle AI craft with proximity, tripwire or magnet mines can lay small batches
  of 2–5 on enemy traffic routes their team has observed, preferring crossings
  and the base perimeter. They keep 30% ammo, avoid nearby fights and mined
  sites, then return to their starting position. Player craft and units busy
  with other orders are left alone. The planner runs in IA and MPI; its traffic
  history and current batches survive saves and joins.
- Bullet holes and impact chips: hits leave marks on the surfaces they strike
  (they fade over 600 s by default) and throw small bouncing chips. Drawing is
  nearest the camera first, marks too small to see are skipped and marks on a
  destroyed craft go with it; VRV.log writes the drawing cost per frame at the
  end of a mission and names any frame that took 20 ms or more. Holes are
  textured: a black core with a torn edge, a lip that catches the light and a
  soft shadow, 64 different holes (VRV's own procedural atlas
  `vrv_holes.dds`), turned and mirrored per hit. A hole takes
  the colour of what it lies on (dark sand on sand, dark snow on snow, darker
  paint on a hull); **Surface tint %** sets how much (100 by default, 0 is the
  old flat grey). Holes sit on the surface the model shows: on a craft's hull
  where the round's flight meets it, and on the walls of buildings, rocks and
  crates rather than in the air before them. Extractors (and every model that
  unfolds when built or deployed) carry holes on the shape you see unfolded;
  their spinning rods take none. Turning turrets and barrels take none, and a
  turret that folds or unfolds loses the holes of its other pose. A craft or
  building repaired back to full hull (service pod, service truck or any
  other repair) loses its holes. Settings:
  **Ctrl+. > Bulletholes** and **Options > Play > Ctrl+. menu**.
- Hit numbers (**Ctrl+. > Hit numbers**, off by default): hull HP lost after
  armour and shields, or HP restored with a plus sign, moving from where the
  hit happened. A service truck's repair shows as one plus number a second.
  Size, duration, fade, motion, colours and the source filter (Mine, Team,
  Visible) are separate settings.
- Computer pilots who ejected keep fighting: on their way home they fire at
  enemies in range, facing the enemy and walking sideways or backwards toward
  their base. The choice is made a few times a second for all pilots at
  once, so many pilots on foot do not slow the game.
- Computers start with the same weapons as the player: no random chain gun or
  minigun upgrades at spawn, for craft and turrets; upgrades come in play.
  The old behaviour is **Enhance AI weapons** (off by default) on the Instant
  Action page under AI Commander and on every Play Presets and MPI NOW slot
  (MPI session integer `ivar57`). Saves and joiners keep the choice.
- MPI NOW: Concurrent scrap no longer turns AI Commander on or off with it;
  the switch has its own session integer (`ivar56`), AI Commander stays
  `ivar124`.
- Third person: the rigid rear camera follows the craft as it is drawn, so it
  no longer stutters; hitmarkers appear in third person (they were placed with
  the radar's camera); the aim ring stands a little toward the eye so a
  target's model does not hide it, and the weapons share one ring by default.
- Minigun hits throw the chain gun's fast sparks and trailed sparks, thicker
  than the chain gun's, and dirt chunks where they land on the ground.
- A profile other than the main one (VRVNewUser, a test profile) keeps VRV's
  files where the game mounts them after the editor was opened: leaving Play
  Presets no longer ends as a lost campaign mission, and the next game has
  VRV's features again.
- Stack Groups: an empty craft (Scion Empty Scout) keeps its group when a
  pilot gets in. The game used to move every boarded craft to a new empty
  F-group of its own; VRV now puts it back with the others, or in a group of
  its own type when that group is gone or full.
- Defend: a unit sent off with a Go To in the middle of its fight (a scout
  ended up idle far behind the base) stays in Defend and goes back to the
  fight at once; the short side-steps of the game's own attack are left
  alone.
- Defend adapts to how well the base is protected: the base line keeps the
  units the base needs (fewer for every gun tower there), the scavengers keep
  their escorts, and the rest take a forward line further toward the enemy
  instead of crowding the base line. An enemy at the base brings them all
  back; when it is gone they go out again.
- Computer raids, patrols, ambushes and tower escorts leave a craft alone
  once it has reached its spot. They used to send it to the same spot again
  every second while the rest of the group was on the way, and the craft
  turned and wobbled round the point (an enemy scout "just turning in
  place"). VRV.log names any computer craft that still turns in place
  (`Turns in place:`).
- Computer Scions in their assault form (Sentry, Warrior) use AI Jet in a
  fight like every other craft; only the player's morphed craft stays down.
- Computer scouts on one target no longer hop in place over and over. AI
  Jet used to jump aside whenever another craft stood in the firing line,
  then the craft drove straight back behind it. Now only a building blocks
  a shot, and a jump past it has to land where the shot is clear.
- The free service pod shows the service pod's info card, not a missing
  `vrv_free_servicepod.inf` message.
- Map radar heading stick: **Ctrl+. > Radar > Map stick %** now starts at 15 %
  of the map radar's width (it was too long), and the new **Stick = radar**
  switch makes the stick's tip end where your craft's radar ends (its scan
  range at the map's scale). Both apply live.
- Deactivating VRV in the Mods screen no longer ends the game with an
  Internal Exception. The game restarts itself without VRV but kept running
  VRV's main-menu Options page, which needs VRV's files. That page now lives
  in the profile's `VRV Shell` folder, which only VRV mounts; the old copy is
  removed by the second start with this version.
- Rigid 3rd-person camera (Shift+F2 / Shift+F3 > Rigid camera) is now locked
  behind the craft: it keeps the view's own distance and height in the
  craft's frame instead of swinging with the look pitch, the orbit or the
  ground, and a hovering craft tumbling nose down no longer spins it round.
- A computer commander or lieutenant keeps its `Cmd. <Name>` / `Lt. <Name>`
  label after a Scion morph. The morph renamed the craft back to its type
  name (`Commander`); VRV now puts the label back the same turn.
- An empty command panel (a group key flashes "select" and no orders open)
  is now logged in VRV.log as `Panel empty:` with the game's own selection
  state, to find why it once lasted for minutes.

In-game acceptance of these items is still open.

## VRV 0.4.1 — third-person aim, pilot flicks and loading bar

- Loading bar: one solid band along the bottom edge of the screen, coloured
  from the player's HUD theme with the text kept readable; texts start at the
  left with a small gap, and a text that does not fit (MPI waiting and
  Esc: Abort lines) goes on its own line above.
- `vrv_latest_new_user.bat` starts again (Blackout's `.tga` backgrounds were
  refused by the runtime projection); every launcher stops with a message
  instead of closing silently on an error.
- A building's placement preview faces the player: Service Bay and Factory
  show their open side.
- Pilots on foot accelerate and stop faster; their speeds and jumps are
  unchanged. Fast mouse flicks have 64 times more horizontal turn headroom,
  including while deployed, with the race's original small-movement gain and
  mouse smoothing retained. Computer pilots and craft keep native steering.
- Pilot Jet: a catapult 45 degrees forward with the same cooldown; pilots have
  their own shield.
- Hitmarker: styles and sounds are prepared once, so Gun and Rocket hits
  together no longer hitch.
- Auto Target uses the current craft's radar range and prefers the enemy the
  player is actually hitting.
- Computer craft whose fight stalled (standing far from their target or
  turning in place) take a visible enemy within 200 m after 8 s and are given
  their Attack again after 15 s. AI Jet considers a visible enemy within
  150 m when the order's target is across the map; VRV.log writes an
  `AI Jet audit` of why craft did not jump.
- Concurrent extractors pay scrap only up to the green zone of the bar.
- Hits: sparks and embers on impacts that had none, brighter and fuller
  plasma, thicker minigun and faint weapons.
- Service Bay and similar buildings make one free service pod every 60 s,
  at most 2 waiting.
- Third person (Shift+F2/F3): the outlined aim ring follows the actual hit
  surface and hitmarkers follow its screen position. Each view has separate
  vertical-aim and rigid rear-camera switches; rigid follows craft pitch,
  yaw and roll, including while hovering. View bobble, fallback aim range
  and aim colour remain adjustable per view.

In-game acceptance of these items is still open.

## VRV 0.4.0 — square menus and distinct kill combos

- Ordinary menu backgrounds are solid `#43321F`; the main menu uses the
  supplied SAIPELION_DUET3 image and no longer plays the stock movie.
- Blackout Background gets its own main screen (the supplied SAIPELION_DUET2
  image) and its pages a dark shade of `#43321F` instead of black.
- The HUD's colour ramp (`colorize.dds`) and its eight scaling copies are
  VRV's own by default, made from `media/colorize.tga`.
- Instant Action's settings and Play Presets' option rows sit on one grid:
  borders no longer touch, the AI plans block has no hole under it, and the
  stat sliders end on the same edge as the buttons.
- Buttons have square corners and a subtle hover highlight across palettes.
  VRV and engine version badges use matching compact rectangular frames.
- Main-menu HUD colours now have live preview swatches.
- Killfeed rows keep the combo count of their own kill: a later 3x does not
  rewrite an earlier 2x. A later death does not erase the old row's ordinal.
- Service Pods use the stock `weapon.wav` pickup recording through a private
  runtime alias. Powerup crates retain their own pickup sounds.

Native visual/audio acceptance and two-client acceptance remain separate
from automated checks. Preparing a local package does not publish it.

## VRV 0.3.20 — every kill has a picture

- Fixed sustained FPS drops with large Hunt/Defend groups: formation placement
  and AI Jet obstacle checks cache hull definitions instead of reopening them.
- Fixed Force Morph/Unmorph labels overlapping Defend (7) and Secure Pools (8).

- Killfeed: a picture for every destroyable kind of every race, drawn from the player's
  own files where the game has none. Rows for buildings, blasts and pilotless deaths.
- Announcer: three event systems, Humiliation; bombers and blasts count. On by default, but
  no voices are distributed: it stays silent without local voices.
- Far models get coarser copies made once on the player's machine (`LodCache` in the
  profile). Frames took about 30 % less time in a test with about 1000 objects. Models that unfold
  (turrets, artillery, morphers) keep the full model.
- Satellite: the whole map stays visible, RTS selection and Shift+click queues, the
  minimap turns with the camera.
- Ctrl+. panel: HUD layout, colours, radar styles; drawn by the game, so it no longer
  leaves fullscreen.
- Font Tool: 93 families. A family goes on every role and is in use at once, no Restart.
- Menus work from the keyboard: every page, the Esc menu and pop-ups included. Passed the
  suite; the in-game verdict (T-680) is still open.
- Computer craft fire every gun and pick their weapons. Tank mortars hit what they aim
  at. The computer's recycler deploys on one order.
- Wrecks keep the craft's motion and fly from the killing blow. Explosion sound wave.
  Weapon effects nearer BZ2.
- Editor: Ctrl+K, live brush, mirror, VSR's ships and buildings listed.

## VRV 0.3.19 — multiplayer commands candidate

- Hitmarker studio: independent weapon/category styles, arm lengths, gap,
  thickness, colours and five animations with moving tips during continuous
  hits. Fix overlapping red frames and cached textures after colour changes.
- Deployed turrets hold their trigger when a friendly craft or intervening
  building screens the target. Stationary fire no longer forces five seconds
  of shots into a blocked lane before trying an exposed target.

- Classic `ordin_a.wav` destruction sound now passes as a spatial sound wave:
  a faster, higher attack and a slower, lower, fading tail (T-519).

- Restore moving craft and projectile Doppler for profiles with zero hidden
  spatial audio channels or spatial master gain: approaching sounds rise in pitch and speed, and
  receding sounds fall, through the native audio system (T-518).

- Chillzone (T-493): vacuum34's training and showcase ground heads the
  Instant Action list as "[VRV] (Chillzone) Training Ground" and is an MPI
  map. No computers, no difficulty, no starting forces, no end; your Race
  picks your craft (ISDF Scout, Scion Drone, Hadean Xypos). The map's units
  hold where the map put them, come back from the owner's spawners piloted,
  leave no scrap, scorch or wreck and fire the owner's brighter weapons, on
  this map only. MPI is a friendly free-for-all: every player on one side,
  friendly fire always on.
- Ctrl+. no longer ends the game on Std after another HUD colour preset
  (T-513): the status line had reached 128 characters, which the game does
  not survive. Every status text now fits (127 at most), and is cut if not.
- Map conversion for public 2.0.185: craft that save their own fields first
  (turrets, scavengers, constructors, pilots, APCs, Scion spires) lose
  2.0.200's ejectRatio too; Chillzone's powered buildings lose
  scriptPowerOverride (the map stopped with "Damaged or invalid save file").
- Defense scans capture native class/position keys once before sorting;
  turret route and station safety rechecks run on a spread half-second cadence.
- Command-row transition diagnostics record selection, world and transport
  authority to distinguish hidden controls from an unavailable command source.
- Defend considers nearby hostile structures when its local combat support
  can win the encounter, sharing targets instead of camping one spawned unit.
- Deployed autonomous turrets try another unobstructed target in weapon range
  after five seconds without their own confirmed hit, keeping their station.
- Secure Pools Nav uses one Off / Far first / Near first row per unit type.
  Existing profiles, saved games and multiplayer option values remain compatible.
- New-unit orders put Off first; AutoBuild groups Off / Recycler / Factory
  together above the two unit-selection rows.
- Optional motion tracing separates Orders input, targeting, repair, new-unit,
  group, fighter, scavenger, defense and production costs for stutter diagnosis.
- Adds a developer live observer for both MPI peers: shared log following,
  bounded read-only memory/turn samples and private capture files.
- New combat craft offer Secure Pools alongside Defend, Hunt and Off, and
  default to Secure Pools in IA and MPI, including starting forces.
- New turrets default to Secure Pools across IA, MPI and menu Defaults.
  Explicit saved and profile choices remain in effect.
- Network menu polling leaves unchanged variables alone, preserving a radio
  button's pressed state until mouse release instead of resetting it each tick.
- Hunt retains its failed field-medic retry cooldown across saves and joins,
  so restored peers keep the same orders and next state. Older Hunt saves
  remain readable.
- Adds optional bounded object-reference tracing with destination slots,
  reference domains and per-world creation/removal evidence for MPI diagnosis.
- A production queue whose saved build class no longer resolves no longer
  crashes the game: the native start and refund paths are signature-guarded and
  the invalid queue is cancelled through the engine's own no-refund path.
- The ground command marker shows the selected owned F-group number as
  sharp pixel geometry (1–10). Mixed or ungrouped selections retain the box.
- Secure Pools combat groups patrol safe enemy exits and perimeter posts
  when remaining pools cannot be reached or have been captured. Defend Quiet
  leaves these patrols active.
- Hunt Group and Adaptive validate local terrain legs, follow cliff contours
  together and avoid unreachable ridge prey. Units at a wall's foot no longer
  bounce between approach and downhill recovery.
- CPU base layout retains the existing owned armory and active construction
  sites, preventing a Scion Dower's build location from moving elsewhere.
- Adds host-selected MPI damage difficulty with the single-player engine's
  coefficients and save/join persistence, independently of AI skill.
- Keeps Thug tactical defaults separate from commander production and host
  rules; menu edits wait for acknowledgement instead of reverting immediately.
- Adds separate Nav coverage options for turrets and combat craft, and keeps
  empty-ammunition Defend craft resupplying instead of continuing to attack.
- Guards a reproduced public185 disconnect crash caused by a stale local
  player index, with executed native-machine-code regression coverage.
- When every visible squad is occupied, producers prefer a group of the same
  category, then use a free seat in another visible squad. Teamplay keeps
  F7–F10 reserved for teammates and counts pending builds toward each limit.
- Reapplying unchanged Hover Aces network rules no longer opens and writes
  the log twice per turn; initial settings and real changes remain logged.
- Routes tactical 6/7/8, producer AutoBuild 0, recycler AutoPod 9 and Follow
  through native synchronized command history on public185.
- Keeps independent team automation, replicates selection guards and live
  gameplay settings, and saves partial commands for late join in HNTM.
- Shares Jet/hover ace/Heal All settings; synchronizes Auto Target proposals.
- Adds debug/release native-stream fixtures and remote-team controller checks.
  Two-client gameplay acceptance remains separate from these component tests.
- Ctrl+. opens a HUD layout panel in play: radar, target view and score
  sizes, places and colours change live in ±100 to ±0.01 steps and persist.
  It brings its own mouse cursor; the craft stops steering while it shows.
  The target's hull, shield and ammo bars follow the target view at once,
  and three layout slots keep a whole layout to save and load.
- The HUD panel's and the map editor's VRV buttons no longer lie on one
  another.
- The map editor's Mirror tab has **Live brush**: with it on, the Height
  page's brush paints every slice of the map's symmetry while you paint
  (halves, quarters, turned copies, mandalas), with no Save and no restart.
  Ctrl+Z takes a stroke back with its copies. Colour and textures are not
  copied live yet.
- **Hotkeys >>** on the Esc menu's Play page and in the main menu's Options
  opens **VRV Hotkeys**: every key VRV adds (Ctrl+., the jet, 6–0, F,
  Ctrl+Space, Ctrl+2, Ctrl+, and the editor's Ctrl+K, Alt+K and wheel), what
  it does and where it works.

## VRV 0.3.18 — public185 port candidate

- Targets Steam's Default Public Version, BZCC 2.0.185, with VRV adapters for
  missing SDK calls and reviewed native input, physics and presentation hooks.
- Converts all ten owned maps during packaging, preserving every unrelated
  byte and supplying SHA-256-bound metadata for exact original restoration.
- Adds a standalone binary/ASCII map converter for reviewed 1196/1197/1200
  layouts, with pack conversion and corruption/source-preservation checks.
- Restores damage, firing, pickup and chat subscriptions on saved-game and
  network Load. Enabled MPI probes carry the original sender turn on 185.
- Prepares newer installed dependency maps in a native startup mission, before
  their first object load. Original files remain unchanged; renamed terrain
  companions receive missing aliases locally. New profiles reach pilot login.
- The tactical suite passed in PowerShell 7 and 5.1. Full two-client command
  transport and gameplay acceptance remain open; this candidate does not
  establish complete IA/MPI parity.

## VRV 0.3.17 — 2026-10-25

- **MP Buttons That Actually Work:** Producer AutoBuild (`0`) and Recycler Auto Service Pod (`9`) retain their producer across simulation and visual callbacks for a sole MPI host. Captions update immediately; remote-client input/settings transport is still unfinished.
- **Turrets With Survival Instincts:** Beat-up Defend turrets now pack up, retreat to a service truck or bay for repairs, and waddle right back to their reserved posts once patched up.
- **No More `-2147483647` Score Curses:** Score math now throws out absurd unpriced scrap values, killing the `INT_MIN+1` allied-kill overflow bug in IA and MPI while keeping real stats intact and logging the culprits while we hunt down the root cause.
- **Gagged Betty:** Flipping "Betty Off" in IA and MPI now actually shuts her up and flushes queued radio spam. On BZCC `2.0.206.10`, mission DLLs also nuke all Betty text spam from the HUD/chat box ("under attack", "unit destroyed") while leaving player chat and MPI radio audio alone.
- **APC Flight Therapy:** APC orbit math and prediction snapshots pass the simulation/prediction fixtures, and APCs let go of their old orbit when given a native order like Get Ammo. Live two-client flight and synchronization still need testing.
- **Legacy Installer Taken Behind the Barn:** Deleted `workshop/setup` (`VRV-Setup.ps1`/`.cmd`), old `Mod.cfg`/`Mod.des` templates, and the `-LegacySetup` flag. Workshop packaging is 100% native now and rejects external setup scripts—nobody poking around the repo will trip over obsolete install steps.
- **Default Tactics & Field Reloads:** `Hunt` defaults to `Adaptive`; `Heal All` defaults to `Base`. Medics and Defend medics remain selectable. In Medics mode, an empty heavy on `Hunt` can pause for a nearby assigned medic to reload it. Existing profile/save choices remain; Restore VRV defaults takes the new defaults.
- **MPI Colors & Starting Squads:** MPI now uses the same Blue (human) vs. Red (main CPU) paint jobs as Instant Action. Starting tanks, scouts, and combat craft auto-pack into one battle group (up to 10 units), while turrets, medics, and scavs keep their own lanes.
- **Fixed Optimized Builds Eating Your Keys:** Squashed an x86 bridge bug where Release builds ignored the `AL` register bool and swallowed native keys (`Tab`, `Space`, numbers), and added build-blocking execution tests so it never happens again.
- **Hover Hotkeys `7`/`8` & Tactical `6`–`0` Unbroken:** Bypassed a dumb engine quirk where hovercraft ignored keys `7` (Defend) and `8` (Secure Pools) on the keyboard because they lacked native 7th/8th command rows. Keys `6`–`0` fire cleanly in IA and solo MPI host without breaking squad member selection on `1`–`5`.
- **Secure Pools "Aggressive" Default (The Chokehold):** `Aggressive` is now the default Secure Pools mode: turrets take reachable sectors around enemy bases outside fixed gun range, covering exits before grabbing scrap pools. `Side` and `Mid` retain their pool tactics.
- **Covered Pools Free Their Guards:** Defend Pools counts powered allied towers by actual reach and visibility, then redistributes mobile guards to unfortified allied pools while keeping support at a pool under attack. Aggressive searches perimeter sectors out to 700 m and visible exits when terrain hides the recycler; passing craft no longer cancel the initial advance.
- **Wreck Physics & MPI Preload Cleanup:** Wreck physics stopped scanning every object on the map every single tick—now it just tracks fresh wrecks and checks loaded ones after a save/join. MPI preloads custom wrecks properly, falls back to stock crashes if a model is missing, and hides stock crash hulls when a custom VRV wreck spawns *(live MP hull/motion verification still pending)*.
- **MPI Jet Freed From Weapon Slots:** MPI Jet candidate now uses its own native input bit and prediction snapshots instead of hijacking one of the 5 weapon slots, leaving E-Jump and Specials untouched *(needs live two-player torture testing)*.
- **MP Desync Exorcism (Hunt, Scavs, Drones & Lost Groups):** Killed a whole nest of local object-list order desyncs. `Hunt` target ranking, Carrier drones, independent attachments, Scavenger pool claiming, and inaccessible-group recovery now sort strictly by synchronized position, health, team, and class across all peers. If two identical targets are literally stacked inside each other, units wait for them to separate instead of flipping a local coin and blowing up the match sync.

## VRV 0.3.16 — 2026-10-22

- Network games no longer stall at the first jet burn, the first shield hit
  and the first wreck of each kind ("UHOH: MP late-loading" in the console):
  VRV's wrecks and effects load as the game starts, with the kinds the
  game's own asset list names and everything they build.
- The main menu's VRV settings no longer print "Error : (col 15) Numeric
  value required" (the jet key names, "-" for no key).
- With other players: Auto Target works in local games and for a sole host
  only (it set the target on one machine alone); every team's Secure Pools
  mode and every craft's shield reach a player who joins correctly.
- Known: a jet burn in a network game can show a small jump, as the game
  simulates your craft ahead without the push.

## VRV 0.3.15 — 2026-10-22

- The jet's and shield's bands along the hull and ammo gauge and the target's
  bars along its camera view fit every HUD scale of the Options (1.0 to 5.0):
  VRV makes them as a mission starts for the scale the game started with,
  every piece on whole pixels and each texture as many pixels as the game
  draws it. At 2.0 they look as in 0.3.14; the target's bars now meet the
  view's edges to the pixel at any scale.
- After the game restarts itself (a HUD scale or other video change in the
  Options) VRV wrote into the game's main profile instead of its own
  (`My Games\Battlezone Combat Commander\VRV`): that mission had no jet,
  shield or target HUD and lost VRV's own files, and the main profile's
  addon folder got VRV's splash screen and Options screen, shown in every
  other game. VRV now always uses its own profile and takes its files back
  out of the main profile.

## VRV 0.3.14 — Jet & Shield Update — 2026-10-22

- Jet (Esc > Play > Jet): Alt, two keys of your choice, or Special Weapon on a
  craft without a special weapon, fires a thruster under the hull: 60 m/s
  each second for 0.6 s along the craft's own up, then a cooldown of up to
  10 s, the share of a whole burn you used. A HUD band beside the ammo gauge
  shows it (hidden with the game's gauge); it works in network games. Each
  race has its own soft jet sound (placeholders, 11025 Hz mono in the style
  of the early 2000s) and a thin trail of puffs in its own colours.
- Shields for every craft but pilots: 10 % of the hull that takes hits first,
  whole again 60 s after the last hit. Purple glints on hits, breaks and
  returns; a faint purple flash when yours comes back; your shield as a band
  along the hull gauge, as thick as the jet's, filling from the top.
- Target view: the target's hull along the top of the game's target camera
  view (a foe's red, an ally's green with its ammo in blue under it) and its
  shield along the bottom, sized by your view settings and UI scale. The bar
  under the reticle is gone.
- Computer turrets stand on their base's Defend posts from the start (no
  Secure Pools in the first four minutes, nearer posts where far ones have
  no ground, a Defend post instead of the pools when no pool is safe).
- Heal All medics die last: alone, outnumbered or ahead of their side they
  fall back behind the friendly front; they follow a fighting patient from
  behind and repair nobody next to an enemy.
- Every wreck burns where its own mesh has a point for it. A craft whose kind
  the map or a save placed keeps the game's own death in a local game: no
  second, stock crash model beside its wreck.
- Hunters climbing cliff walls come down; build sparks like welding sparks;
  VRV's settings in the main menu's Options.

## VRV 0.3.13 — 2026-10-21

- Esc > Play > Talkative AI (computer taunts), Off by default: with it off
  the computers' taunts ("Computer Team : Ready......FIGHT!") no longer pop
  up in the message box over the view (seen in play). It is the game's
  DM/IA/MPI Taunts switch under a clearer name; VRV keeps the choice. The
  taunt at the very start of a game is silent too (it came before the
  choice was applied, and the game's own switch is on by default).
- Esc > Play > Screen >>: a new page, VRV Screen, for the screen's colour
  flashes. When you are hit: how strong (opacity) and how long the game's
  red screen is, and its colour; faint and short by default (25 %, 0.1 s),
  0 % none at all. When a service pod repairs you or an ammo pod rearms
  you: a flash in the pod's colour, its strength, length and colour (by
  default a blue service pod flash at 10 % for 0.2 s, no ammo pod flash).
  VRV keeps the choices. The strength is the game's own limit on screen
  colours, which it reads as it starts (VRV writes it to the profile's
  addon\LocalPrefs.ini): a change counts from the next start, then also
  under heavy fire and in network games. A LocalPrefs.ini of your own
  stays as it is.
- 154 splash screens (from 19): vacuum34's renders, screenshots and video
  stills, splash screens 17 and 19 from new, sharper art. The item carries
  them as JPEGs (43 MB, where the game's format would have taken 320 MB);
  VRV makes the one for the next start the game's BC7 picture.
- Tracked craft (assault tanks, recyclers, scavengers, service trucks)
  leave wrecks too: blown up and over, end over end toward where they
  drove or onto a side, and they end in a bigger blast. Walkers keep their
  death animation and die in the heaviest blast, like a small bomb.
- Wrecks no longer stand on their nose or tail: they tip over.
- Secure Pools (key 8) sends turrets out again: with Aggressive, or when a
  pool had no place to stand, they took Defend or Defend Pools instead of
  trying another pool.
- Wrecks are burnt out: dark, without lights (ISDF, Scion and VSR craft;
  FE:R and Cerberi craft keep their colours for now).
- Wrecks keep the craft's name ("Warrior", not "Wreck") and burn with the
  smoke and fire of the old crash model for their four seconds, and their
  end is a show: a bigger fireball, an orange fire ring over the ground
  (the craft death's own), a glowing ball that swells out, a wispy shock
  ring that always faces you, a dust splash that spreads along the ground
  under it, and dust thrown along it (damage and kick as before). Where a
  craft dies, a smaller dust splash spreads over the ground too. A wreck
  that ends far away (120 to 1400 m) is heard as a soft, deep boom that
  rolls away like distant thunder: it arrives as late as sound would,
  quieter, deeper and duller the farther it is, from its side. VRV's own
  sounds (tools/New-DistantBoom.py).
- Craft deaths as in the first Battlezone II, step two: a hover craft that
  dies leaves its wreck, which is thrown with the craft's own speed, a kick
  up and a spin, then tumbles, bounces and slides over the ground and
  explodes four seconds after the death. It hits the ground with the size
  and shape of its own hull (the model's box): it lands on a corner and
  tips over, rests on a side or upside down, and no longer sinks halfway
  into the ground or hops like a spark. The game's own crash model, which
  exploded where it first touched the ground, is off for those craft. A
  wreck cannot be picked up and is not on the radar; it can be shot. The
  first three wrecks of a mission report how they move in VRV.log
  ("Wreck: ...").
- Craft deaths as in the first Battlezone II, step one: ship bits fly far
  and high, then bounce and tumble across the ground for five or six
  seconds like confetti, and the blast kicks twice as hard (kickVeloc and
  kickOmega of the craft and vehicle death explosions), so the wreck flies
  further. The game's own chunks and wreck still explode where they touch
  the ground (the engine has no setting for that); the new bits are seen
  only and change nothing in the game. A rolling wreck comes next.
- Turret Defend Deepness is 100 % by default (was 40 %): Defend posts may
  reach out to the base's forward ground. A profile that still holds 40 %
  takes 100 % once; saves keep their own Deepness.

## VRV 0.3.12 — 2026-10-21

- Heal All base calls come sooner: the recycler calls trucks home below
  65 % health (was 50 %), the factory below 50 % (was 30 %) and any other
  building below 35 % (was never). A profile that still holds the old
  defaults takes the new ones once; a value you chose is kept.
- Your starting force works from the first second: every craft of yours
  but the scavengers (scavenger autonomy already sends them) takes the job
  a new unit of its kind would (Esc > VRV Orders > New units): combat craft
  Defend or Hunt, artillery Defend, turrets the New turrets job, service
  trucks Heal All. A craft you order in the first seconds keeps your
  order; New units Off leaves the starting force as the game made it. Only
  the recycler is left for you to deploy.
- Computer bases keep their important buildings at the back (seen in play:
  power plants spread to the flanks and one out in front of the base). The
  AIP's base buildings take the nearest free spot behind the recycler, in
  60 m steps, before its flanks, never ahead of its line; the base faces the
  nearest enemy recycler or factory instead of an enemy player flying about.
  The tactics' own plants and relay bunkers stand on the side away from the
  enemy (behind the pool, behind the tower they serve) and go further out
  rather than round to the front when the near spots are taken.

## VRV 0.3.11 — 2026-10-21

- Computer tactics (docs/AI_TACTICS.md): on top of their AIP plans the
  computers raid economy targets round a flank, patrol their pools, lay
  ambushes on the way in, fall back through them on Hard, and fortify their
  pools with gun towers. Difficulty picks the brain: Easy for a new player
  (late small raids straight in, a patrol, one tower), Medium the balanced
  game, Hard a veteran's (earlier and more, a tower well forward, raids that
  follow how the match goes and hit the economy while your army is out).
  Raids leave alone targets guarded better than they can take and places
  where a raid was lost. Nothing is free: the craft are the AIP's own and a
  tower is paid from the team's scrap, saved up while the constructor
  drives out.
- Towers go where the engine allows them, per race: ISDF builds power at
  home when short, a relay bunker by the pool and the gun tower beside it;
  Scion spires stand at the pool; Hadean builds a power generator by the
  pool and a spike beside it; Cerberi first gets what its tower requires.
  VSR's deployed scavengers count as the team's pools.
- The tactics start once a team has its factory: taking the idle craft
  earlier stalled the AIP's first assault and its base build (seen in a
  test: the factory at minute nine; 5:48 after the change).
- Computer Scrap on the Instant Action screen (every VSR mode, Standard
  included): None, Low, Normal (default, 90 a minute), High or Max, apart
  from Computer Force, which now only sets the starting force.
- Splash screens: VRV brings 19 splash screens (VRV\Splash; vacuum34's art,
  screen 8 is VSR's own intro, see workshop/PERMISSIONS.md) and
  the game shows another one, picked at random, at each start: every
  mission start puts one (never the one shown last) in the profile's
  addon\VRV Splash\intro.dds for the next start. 1920x1080 BC7, 2 MB each:
  the stock BC1 loses faint stars, thin lines and gradients. Art cut wider
  for the cinema keeps all of it, with black bars to 16:9. The very first
  start shows splash screen 1. Starting the game with /nointro skips it.
- Computer constructors no longer drive alone into the middle of the map
  (seen in play: three constructors in a row sent to the same pool there,
  killed or stopped). Towers go to the team's pools nearest its base first,
  never to one on the enemy's half, shot at lately or with enemy craft by
  it; one or two free craft ride along as escorts; with more enemies about
  it than escorts, or hit with enemies close, the constructor turns home,
  and a site where one failed or died waits four minutes.
- Computer craft stuck on a cliff wall (seen on Wireless: tanks sliding down
  a canyon wall and driving up it again) hop toward flat ground after 8 s
  without progress on steep ground; the dispatcher's hunters, patrols and
  escorts then take a new order.
- vacuum34's own maps head the map lists: "(vac34) <name>" in
  Multiplayer (MPI) and "[VRV] (vac34) <name>" in Instant Action, which
  sort before every other map.
- Secure Pools and Defend Pools send all selected turrets by default
  (100 %, was 50 %).
- Secure Pools (key 8): the turrets beyond the share, and any turret with
  no safe pool, take Defend (perimeter posts of the base at the next Defend
  Deepness) instead of Defend Pools, which put them in a row by the pool
  next to the base. A computer's turrets keep Defend Pools.
- New turrets spread over the Defend posts instead of bunching: the
  factory gives a new turret its way out again just after its Defend began,
  and that Go To ended the job, so the next turrets took the same free
  posts. A Go To a few metres off within 20 s of the job now keeps it.
- Computer gun towers are built at last: VRV read a constructor's build list
  from [FactoryClass] only, where recyclers and factories keep theirs, so no
  constructor (stock or VSR, [ConstructionRigClass]) had a tower to offer
  (VRV.log: "fvconscpu_vsr, 0 tower(s) it can build: none").
- Esc > VRV Orders > New turrets: Defend (default), Defend Pools or Secure
  Pools, the job a turret you build starts (it always took Defend Pools).
  Saves keep the choice (orders tail HNTE; older saves load with Defend).
- Computer turrets take the player's Defend and Secure Pools jobs: posts on
  their base's approaches at a depth that follows the game (further out on
  Hard or when ahead, close in when behind or attacked), a share of them
  (Medium a quarter, Hard a third) on Secure Pools. They no longer wander
  from post to post every few seconds; on their way they stop to answer
  fire instead of driving on under it.
- Easy: while your craft is badly hurt, the nearest service pod (or bay)
  carries a "Pick up pod" marker instead of repeated Go To orders.
- Defend Pools: turrets still on their way to a pool that a gun tower now
  guards count as spare and move on to the next pool.
- Scavengers: Scavenge is a job of its own. Scavenger autonomy no longer
  sends a scavenger that is collecting scrap (your Scavenge order or its
  own) to a pool; only one standing about or out of scrap goes. With loose
  scrap near the base and nobody collecting it, the free scavenger nearest
  the base (or a new one from the recycler) collects it first. Scrap close
  to the base or to the scavenger is preferred.
- Defend on a turret that is not deployed and is hurt below the repair
  threshold (Esc > VRV Orders): it goes to a service pod or the bay first,
  then to its post.
- Defaults: Auto Target is on; Instant Action plays at a field of view of
  90 and anisotropic filtering 16 (Esc > Graphics: Default FOV, Anisotropic
  Filtering). Another value picked there is remembered in
  VRV-preferences.txt; VRV's Defaults button leaves the graphics alone.
- vacuum34's own sound pack comes with the Workshop item (`VRV\Sound`, 33
  sounds): each replaces the game's sound of the same name.
- Computer Scion craft with a sonic cannon no longer morph to "wave" at
  buildings or light craft (the wave does no damage): they are put back on
  the cannon and attack again. They morph only to push a heavy tracked
  craft (assault or rocket tank) within 110 m.
- Air Raid from the Workshop item: key 6 on selected APCs starts it even
  where the panel shows no row 6. The item's projected ODFs come too late
  for unit prototypes the engine made at map load (seen in play: no Air Raid
  row, and no Hunt row on VSR scouts either), so APCs became a key 6 role
  order (mask 64) like turrets, medics and scavengers.
  VRV draws its own "6 Air Raid" row for selected APCs where the engine
  shows none, so the order is always on screen.
- Hover Aces Advanced: a menu value outside its range (seen in play: every
  slider at 1, knobs off their tracks) is replaced at once by the setting in
  force and never taken or stored.
- APCs follow Go To Nav and Go To on a building. The engine names the nav as
  the order's target and moves the order's place along with the craft, so
  VRV took every such APC for arrived and held it where it was (seen in
  play: APCs sent to a nav or to the base circled on the spot). The nav or
  building is now the destination; the craft flies there and circles it.
- APC ground wait after a drop: Esc > Heal All (now "VRV Heal All & APC"),
  10 to 120 s, 30 s by default (it was a fixed 90 s plus 25 s for boarding).
  Kept in saves and network joins (APC block tag "WA"; older saves load
  with 30 s) and in VRV-preferences.txt.
- Computer turrets keep the destination they set out for. The cliff check
  ran again every second from wherever the turret was, and a straight line
  from a point on its way often crossed a ridge the route went round, so the
  turret was stopped and sent somewhere else (seen in play: five such
  re-plans in four minutes). A Go To is now checked once, when first seen.
- Computer escorts under 40 % health go for repair only where their team has
  a service bay or a service truck, and are not ordered again on the way;
  without either they keep guarding instead of standing idle.
- AI Commander and lieutenants: the stuck-hop and strafe state is saved with
  the game (APC block tag "LD"), so a loaded game or a network join moves
  them on the same turns as the other machines.
- Hunt: a wounded hunter sent home because there was no service pod or bay
  looks again every 20 s and drives to the first pod there is (Auto pods
  builds them at the recycler). It used to wait at home for good.

## VRV 0.3.10 — 2026-10-20

- APC Air Raid on command 6 (Hunt, relabelled by VRV's ODF overrides). The
  APCs you order together split into squads of two or three, pairs while
  the enemy has a building for every pair; each squad flies the air assault
  from every side on a target of its own: buildings in sight first
  (extractors preferred), then heavy or slow units, then any unit, then
  buildings out of sight, a target another squad already has last. A squad
  goes straight on when its target falls; an empty raider refills its
  soldiers and rejoins. Saves and network joins keep the raid (APC block
  tag "RA"; older saves load with no raid).
- APC drops now put soldiers on the ground. At its station the APC is given
  its own native attack on the target, which lands it and sends the
  soldiers out; the bare Deploy() it used before landed the craft with every
  soldier still aboard (seen in play: APCs down, ramps open, doing nothing).
  The craft waits while its soldiers fight the target and any enemy within
  120 m (90 s at most), then calls them back and takes off to circle the
  spot or raid on. Soldiers that cannot reach it within 25 s are left to
  walk home; a craft that put nobody down lifts off after 20 s.
- The drop station keeps to the target's ground (within 12 m in height,
  trying 55/45/65/35/80 m), so a craft no longer lands on a ledge above its
  soldiers. Air Raid skips targets at or past the playable map edge.
- Auto Target: when the engine drops a lock it has just taken, VRV learns
  that reach (15 m short of it) and leaves that target alone for 15 s, so
  the lock no longer blinks and resets.
- Pitch and Steer: a 0 the engine reports before its input variables exist
  is never stored as the player's choice (it left both at 10 %).

## VRV 0.3.9 — 2026-10-20

- vacuum34's ten own maps come with the Workshop item: Brave Lil Toaster,
  Gram, Hard, Illuminate, Imposter, Ramide, Special, Stable, White as Snow
  and Wireless. Each is a `[VRV]` map in Instant Action and in the MPI lobby,
  189 maps in all. The item keeps them in `Maps\Missions\Multiplayer\vacuum34`,
  mounted after the stock resources and before the catalogue markers;
  `tools/Get-PackageData.ps1 -OwnedMaps` lists the 90 files (stale copies
  under an old name stay local).
- A profile `addon` overlay from `tools/Install-LocalMaps.ps1` is no longer
  needed with the Workshop item; remove it with `-Remove`, or multiplayer
  lists these maps twice.
- No gameplay change against 0.3.8.

## VRV 0.3.8 — 2026-10-20

- Turrets keep the place they were sent to. A Secure Pools turret that
  reached its pool, or is on its way, no longer packs up and leaves when
  enemy craft arrive: the craft were weighed when the pool was chosen, and
  from then on only fixed threats (enemy guns, towers, producers) send it
  elsewhere. Before, the enemy it was sent against drove it home, and a
  moving turret could swap pools back and forth.
- Defend (7) sends turrets to their base stations while raiders are at the
  base. Stations were refused whenever an enemy craft was near, so turrets
  stayed put exactly when the base was attacked; now only fixed guns and
  enemy producers disqualify a station.
- APCs wheel over the point they are sent to like gulls: craft that stop at
  one point share it as the centre of concentric circles (32 m and 18 m
  further per ring), so a group circles the very point it was ordered to
  instead of being pushed to separate spots.
- APC air assault from every side: each APC on a target takes its own side
  (the first its approach side, each next one the middle of the widest free
  gap), flies round the target on a 140 m ring to that side, then turns in,
  lands on its own station 55 m out and unloads. A moving target takes its
  stations with it. VRV.log records each assault, landing and circle.
- The APC circles and assaults are saved and sent to a player who joins a
  network game, so every machine flies the same craft (save tail HNTD;
  older saves load and recapture the circles).
- Esc menu: VRV's buttons sit on the game's own grid. On the Play page
  **VRV Orders >>** and **Heal All >>** share the Mouse Acceleration line,
  the landing choice is a labelled row (**Esc menu opens on:** Play / VRV
  Orders / Heal All) and **Advanced >>** has its own row. On VRV Orders
  every heading is left-aligned, every choice is a standard button in a
  column, Hunt sits in the right column and AutoBuild **Off** sits under
  Recycler and Factory. The Heal All page uses the same grid.
- `build.cmd test` builds development DLLs with in-game test scenarios
  (`VRV_SCENARIO=apc`); release and Workshop builds do not contain them.
- Local maps appear in the multiplayer list. The list is built from BZN files
  under `Missions\Multiplayer`, and the installer only wrote a `<map>.inf`
  description there, so a pack kept in `Maps\` was described but never
  listed. `install.ps1` and `tools\Install-LocalMaps.ps1` now copy each local
  map beside its description.
- Heal All keeps its job when the player gives a Go To: only a destination
  away from the truck's own recycler counts as the player's order. Orders
  Heal All has just given, which the engine may still report as the previous
  command for a few turns, no longer start or end the job.
- Heal All ignores dead or foreign objects that still answer a team slot, and
  Base mode leaves damaged units near enemies or enemy bases alone as its
  documented rule says.
- Every Defend raider comes home while the base is attacked, not only
  pickets; guarding and escorting raiders count toward the half-force cap
  correctly, and another team's raiders or Secure units no longer consume
  this team's raid slots.
- A deployed turret pushed off its Defend station packs up and drives back.
- Turret Defend, Secure Pools, base anchors and repair trips read team slots
  through one live-object check, so a destroyed building cannot supply a
  position for a turn.
- New Heal All controller fixture and extended Defend fixtures cover these
  cases.
- APCs no longer land on a move order. A Go To is flown natively until 60 m
  from the ordered point and stopped there, so the engine never starts a
  landing; the ordered point becomes the APC's hover circle. Ground is
  touched only for a drop: a deployed APC that unloaded for VRV's own attack
  takes off again once empty and goes back to circling, while a deploy the
  player ordered is left alone. A landing the engine performed itself when a
  Go To finished mid-attack counts as that drop too. An APC a human is
  actually flying is never moved or ordered.
- APC attacks surround the target. Each APC flies to its own station on a
  55 m ring around the target (golden-angle spacing, so a group spreads
  evenly instead of stacking) and only that APC unloads at its station; the
  perimeter is covered instead of one shared drop point. Stations are
  remembered per APC, re-issued if the approach finishes off-station, and a
  dead target drops the attack.
- Idle APCs still circle above their hover point instead of hanging
  motionless; each APC keeps its own circle, the circles never cross, and a
  light contrail shows the path.
- Secure Pools turret dispatch is now covered by its own fixture: the
  configured 10..100 % share (`SetTurretSecureShare`) dispatches
  `(fresh * share + 50) / 100` turrets, never fewer than one, and the
  setter clamps out-of-range values. The APC hover fixture covers hold,
  orbit, attack stations, drop-only landing and take-off; the AI override
  and runtime parity tests keep the APC trail assertions.

## VRV 0.3.7 — 2026-10-19

- AutoBaseNav starts enabled and maintains a Base NAV at the initial recycler
  Drop Off location, with an independent On/Off switch in Esc > VRV Orders.
  Its anchor, beacon and switch survive save/load; old saves default to On.
- Native analog Pitch and Steer default to 40% and 70%. Changes remain
  adjustable through the game's Input settings and persist with VRV preferences.
- Aces use calmer motion: the default is 12 m height, 2 m bob and 6 m/s
  lift. Setup and live presets agree; advanced Bob is limited to 6 m and
  Lift to 12 m/s, including old saves. Pitch/bank targets stay within about
  10/13 degrees and combined tilt speed within 0.35 rad/s; native yaw stays
  under AI control. Esc > Play > Advanced opens all Aces settings.
- Turret and combat Defend stations face a living enemy base. Fill front
  lanes and supporting layers, inside edge_path, with complete terrain
  approach checks instead of selecting cliff tops or rear map edges.
- CPU turrets use the same terrain/boundary gate, including recovery from
  an existing native/AIP Go To pointing at a wall or off-map destination.
- Each fixed gun reduces its zone's mobile guard demand by 25%, down to zero
  after four. Defenders rebalance across zones by uncovered demand; active
  attacks restore help priority. Pickets and new turret stations move forward
  gradually as home protection grows, within terrain and Deepness limits.
- Deepness and Secure Pools policy belong to the accepted turret order;
  changing menu settings leaves occupied stations in place. Preserve held
  Secure stations when deployment leaves a native Hunt command visible.
- Auto Pod starts enabled in new games. Explicit Off remains saved.
- The default automatic repair threshold is 25% health instead of 10%.
- AutoBuild has independent Recycler and Factory unit selections, plus a
  first-producer toggle. Producers alternate at Cap; an available producer
  takes over while the other is absent or busy and both can build in parallel.
  Defaults are Recycler Scavenger (1), Factory Tank (3), Factory first.
- IA forces distinct team colors when opposing sides share a race,
  including multiple CPU groups and reloads; allies keep a common color.
- Constructors keep native construction/upgrade radio acknowledgements,
  avoiding a second synthesized "construction started" reply.
- IA notices use the native seven-second objective display timeout,
  retaining message history while hiding the panel automatically.
- Auto Target and scout painting respect powered Jammer range and native
  damping/scanner team filters, avoiding repeated acquisition of blocked targets.
- CPU starting defenses prefer the enemy-facing side. Native BaseBuildMinimums
  AIPs gain clear, flat construction anchors: guns in front, production,
  technology and support behind or on the flanks. Authored map anchors remain
  in effect; special build loops retain their native behavior.
- Smart Pick Me Up ranks the group by health first: a whole craft (70% or
  more) goes before a damaged one, then 40% or more, and a barely-alive craft
  is chosen only when nobody in the group is above the lower floor.
- Defend answers a burning extractor: the first turret Defend of a match no
  longer refuses while the team slot is still empty in the tick the recycler
  registers; the controller finds the base by scanning live recycler/factory
  objects. An enemy shooting a post from its own weapon range (up to 350 m)
  raises the alarm, its guards and the nearest combat units respond, and a
  responder follows the attacker out to the shooter range instead of turning
  back at 250 m.
- Defend sends combat units on any job, not guards only, to an extractor
  under fire away from the base; escorts stay with a threatened scavenger and
  pickets stay while the base itself is attacked.

## VRV 0.3.6 — 2026-10-19

- Route every Play/Orders/Heal navigation button through the same exclusive
  page controller; avoid fade callbacks that left several pages active and
  caused the independent observer to reopen Aces over them.
- Reuse an already visible, correctly labelled native Hunt/role-6 row. Its
  key handler already uses the VRV adapter, so a duplicate custom layer is
  unnecessary.
- Queue local tactical input for world-zero application as well as sole-host
  MPI input. Capture current Deepness with the visual-world selection.
- Preserve turret perimeter Defend while an old Hunt remains visible during
  the queued Go To handoff; new-unit automation respects an accepted tactical
  job. Explicit role-6 orders still cancel the prior defense job immediately.

## VRV 0.3.5 — 2026-10-19

- Esc > Play Aces quick presets always set Bob to 20 m and Lift to 30 m/s
  for both sides. All other quick-preset values and setup-page presets keep
  their previous values.
- Airborne AI Aces pitch with climb/thrust and bank with strafe/steering,
  using bounded native angular velocity. Native yaw and AI controls are
  preserved; player craft, deployed craft, ground clearance and landing
  recovery retain native attitude control. In-game physics/visual validation
  remains necessary.

## VRV 0.3.4 — 2026-10-19

- Turrets accept **7 Defend** around the base, filling gaps between existing
  guns and reserved turret stations. Placement checks slopes, short approaches,
  building clearance, terrain and building sight lines, and hostile approaches.
- **Deepness**, 10–100% in Esc > VRV Orders, limits outward deployment. A
  base covered from more directions permits further stations within that limit.
  Each job retains its setting through save/load and handle conversion.
- **F** under the reticle gives the selectable owned craft **Follow Me**.
  IA and a sole MPI host use the validated order adapter. With remote peers,
  the UI requests native selection and dispatches the native Follow row only
  after the aimed unit is selected. Two-client engine validation is pending.
- Leave recycler radio acknowledgements to the native game, avoiding the
  second synthesized deployment report. Audible engine validation is pending.

## VRV 0.3.3 — 2026-10-19

- Keep native MPI Game as the Escape entry page, independently of the Instant
  Action landing preference. Observe actual native tab/close transitions so
  cached handlers cannot leave VRV pages underneath another tab.
- Give the sole MPI host Recycler **9 Auto Pod** as well; the row stays hidden
  without sole-host input authority. The build version is logged at mission
  start and shown in the Esc > VRV Orders and Hover Aces titles, so a player
  can confirm which package the running mod loaded.
- Silence native command sound names retained by cached MPI prototypes. Keep
  original voice bytes under local runtime aliases for player acknowledgements;
  original audio files are never included in the Workshop payload.
- Brake the landing approach and hand Aces back to native suspension once per
  rest phase. Native bounces no longer restart scripted downward assistance.
  HVA4 saves the handoff state; historical HVA3 saves remain readable.

## VRV 0.3.2 — 2026-10-19

- Fix the Hover Aces preference-history buffer: all 34 values now fit without
  overwriting the following mission state. Compile-time size checks prevent
  the preferences table and history buffers from drifting apart again.
- Resolve inherited ODFs through the game filesystem, including base units
  stored in archives, before preparing AI overrides and quiet radio. Keep
  original player acknowledgements and bridge MPI selection identities to
  the local radio observer.
- Give every derived craft explicit quiet fields and resolved original voice
  fields, avoiding dependence on an already cached, unsilenced base prototype.
- Add VRV Orders, Heal All and a complete enemy/ally Aces page to the MPI
  Game tab. A sole host can change live settings and restore VRV defaults;
  remote-player sessions retain the existing settings transport boundary.
- Ease Aces into a controlled descent during rest or disengagement, use a
  smooth bob and preserve network interpolation endpoints after lift changes.
- Assign MPI computers to ordinary free team slots before extended teams,
  independently of authored Enemy_N path names. Register computer stat names.

## VRV 0.3.1 — 2026-10-19

- Install through Workshop subscription and in-game Mods selection. AI data,
  commands and menus are prepared inside the game from current dependencies;
  players do not run setup scripts or regenerate files after updates.
- Keep original map geometry in the installed dependencies. The release contains
  VRV code, original additions and map-listing metadata, excluding local imports.
- Enable tactical commands for a sole MPI host: combat Hunt/Defend/Secure Pools,
  turret Defend Pools/Secure Pools, medic Heal All and scavenger Find Pool.
  Role buttons dispatch real orders. Additional clients keep the existing
  network input boundary; full multiplayer transport remains future work.
- Fix Internet MPI rejecting these commands after capture: resolve the complete
  selected batch from visual-world sequence identities to simulation handles.
- Select the MPI asset preload list when a generated map starts in MPI,
  removing the reported late-loading warnings on Barren and Dunes.
- Keep newly accepted Defend/Secure active during the engine's queued order
  handoff; later manual orders still cancel established jobs.
- Preserve native IA saves with an explicit mission route and keep legacy
  Strategy and Instant save readers separate. Recover abandoned owned runtime
  sessions without removing foreign files or active sessions.
- Unmount native runtime data before deleting its files at mission end, so
  subsequent missions do not resolve UI or ODF files from a deleted session.
- Chaos Hunt continuously circulates in several lanes and both directions,
  intercepting nearby enemies and resuming its circuit after combat. It no
  longer switches to an enemy-base assault when field prey runs out.
- Hunt destinations use the map's authored `edge_path` rectangle where
  available, with terrain bounds as fallback. Formation, recovery and repair
  movement respect these bounds; escaped hunters receive an inward order.
- Label the three tactics as Hunt (6) in VRV Orders, with a brief explanation
  below each choice.

## VRV 0.3.0 — 2026-10-18

- Remember VRV Orders, Heal All and Hover Aces preferences between sessions.
  Each save keeps its own values; saving and quitting capture paused menu edits.
  AutoBuild defaults to Factory 3 (Tank), while explicit choices including Off
  persist. HNT8 saves retain Auto Target, Secure Pools/Hunt modes and active
  Hunt cohorts; HNT1-HNT7 remain readable without changing historical raw records.
- Hunt 6 supports Chaos (independent field prey/exploration), Group (one
  coordinated formation per selection/order) and Adaptive (scouts, flankers,
  heavy main force). Combined F-key selections form one cohort; separate
  orders remain independent. Full selections of 512/2048 units are covered by
  executed regression fixtures; movement and ineffective native attacks recover.
- Move VRV Orders and Heal All buttons together to the lower-right Play page.
  Exclusive Orders / Play / Heal radios choose the Escape landing page and
  persist immediately while paused. Standard Play remains the default.
- Secure Pools offers persistent Side, Mid and Aggressive modes. Forward modes
  prioritize useful map zones, clear isolated extractors and place turret
  blockade stations using equipped weapon reach, terrain view and threat checks.
- Defend patrols reject cliff walls and nearby inaccessible ledges; stuck
  units choose another ground point without upward velocity impulses.
- Secure Pools refuses guarded objectives and routes through enemy bases.
  Safety is checked again en route: combat units return to Defend and turrets
  to Defend Pools, or the home base when no outlying friendly pool exists.
  Safe pools on the friendly side remain eligible. A blocked direct approach
  first searches safe flanks inside the map; new danger triggers a search for
  another safe pool before returning to defense.
- Constructors acknowledge Upgrade with their construction voice.
- Scavenger autonomy assigns a healthy idle or scavenging unit to a nearby
  safe free pool before loose-scrap redistribution, one per team per pass.
  Hold, Go To and Follow orders remain authoritative.
- Recover inaccessible Huge-force groups into the available squad slots:
  teamplay uses F2-F6; FFA uses F2-F10. Share partially occupied groups when
  unit types outnumber slots, respect ten units per group, and pause AutoBuild
  when the command groups are full. Recovery also works with merging off.
- Show role-specific local command rows: combat craft get Defend 7 and
  Secure Pools 8; turrets get Secure Pools 8; recyclers get Auto Pod 9.
  Medics, scavengers and constructors retain their own native commands.
  Independent controls follow native panel visibility and selection changes.
- Start idle human starting-force service trucks on Heal All and preserve
  existing medic assignments during periodic discovery.
- Use unused Player/Enemy paths and every spawnpoint as CPU base candidates,
  avoid all human/reserved bases and duplicate positions, and reserve FFA
  human teams from the lobby rather than unconditionally reserving 1-10.
- Separate local keys/settings/build automation from multiplayer simulation;
  keep deterministic autonomy and native orders active for every human team.
  Pick Me Up windows are now separate per team.
- Save pending new units, interrupted orders, repair jobs, defender roles,
  scan caches and schedules for joins/loads (HNT5/DEF2); remap their handles.
  Older HNT1-HNT4/DEF1 saves retain their existing read paths.
- Full IA input/settings parity remains incomplete: custom selection orders,
  forced Go To modifiers, live Esc settings and auto builds/pods are local.

## VRV 0.2.6 — 2026-10-17

What is new after 0.2.5 (the section below). Every key, order and setting
is described in [docs/CONTROLS.md](docs/CONTROLS.md).

### Direct Tactical Hotkeys, Multiplayer Parity, and Force Morph Removal

- **Direct Tactical Hotkeys (7, 8, 9 - No Shift Required)**:
  - **Key 7**: Defend for selected combat craft and artillery (protects extractors, scavengers, base).
  - **Key 8**: Secure Pools for selected combat craft and turrets (edge pools, hostile extractors).
  - **Key 9**: Toggle Recycler Auto Service Pods on/off.
- **Removed Force Morph / Unmorph**: completely removed unused force morph automation (`ivar121`) and morph tracking tables, freeing Command Panel slots 7 and 8 uniformly across all combat units.
- **Multiplayer Lockstep Parity**: overhauled `UnitOrders.cpp` background autonomous systems (scavenger autonomy, smart pick me up, group consolidation) to loop deterministically across all human teams (`1..MAX_TEAMS`) simultaneously, preventing MP peer desyncs.
- **10 New Skirmish Maps (189 total)**: custom maps added to Instant Action with fixed BZN terrain buffer mismatches in White as Snow and Hard.
- **Turret Secure Dispatch Ratio Slider**: configurable in Esc > Play > VRV Orders (10% to 100%, default 50%).
- **Esc Menu Overhaul**: fixed overlapping layout in VRV Orders configuration page.

## VRV 0.2.5 — 2026-10-17

What is new after 0.2.2 (the section below). Every key, order and setting
is described in [docs/CONTROLS.md](docs/CONTROLS.md).

### Secure Pools, Smart Hotkeys and Builder Queues

- **Secure Pools (`Shift+6`) for combat units and turrets**: `Shift+6` orders
  the selected combat craft and turrets to distribute across empty scrap pools
  (favoring map-edge pools) and attack isolated enemy extractors, flanking around
  the central lane of the map. Fixed engine boolean truncation by routing
  `Shift+6` through dedicated `options.instant.bool29 1` so the command reliably
  fires in lockstep without being misread as Defend.
- **Turret Secure Dispatch Ratio in Esc > VRV Orders**: added an in-game slider
  (**Secure Pools: deploy %d%% of turrets (rest hold post)**, range 10%..100%, default 50%).
  When ordering turrets to secure pools via `Shift+6`, only the configured percentage is
  dispatched forward, while the rest stay holding their defensive posts. Deployed/station
  turrets are prioritized to hold ground over mobile/idle units.
- **Queue Build Passthrough on Producer Menus (`Shift+4`, `Shift+6`, `Shift+7`)**:
  when a builder (Recycler, Factory, Armory, Rig) is selected or when no combat
  craft/turrets are selected, pressing `Shift+6`, `Shift+4` or `Shift+7` forwards
  directly to the corresponding command slot (`item6.trigger`, `item4.trigger`,
  `item7.trigger`) without closing the menu. Players can now queue 5x Service
  Trucks (`Shift+6` on Recycler), 5x Walkers (`Shift+6` on Factory), 5x Tugs
  (`Shift+4` on Recycler), 5x Rocket Tanks (`Shift+4` on Factory), and 5x Service
  Pods (`Shift+7` on Recycler) without hotkey conflict.
- **Scavenger autonomy respects `CMD_SCAVENGE`**: scavengers given a direct
  scavenge order focus exclusively on collecting loose scrap and are never
  redirected to deploy at scrap pools. Autonomous pool deployment is restricted
  strictly to completely idle scavengers standing with `CMD_NONE`.
- **Live log diagnostics**: added dual-mirror log writing to `VrvLog.cpp` with
  shared access, along with `Watch-VrvLog.ps1` live watchdog and `Stop-WatchVrvLog.cmd`
  single-click shutdown scripts.

## VRV 0.2.2 — 2026-10-17

What is new after 0.2.1 (the section below). Every key, order and setting
is described in [docs/CONTROLS.md](docs/CONTROLS.md).

### Orders, groups and AutoBuild

- **Auto Target in combat**: a new setting in **Esc > Play > VRV Orders >>**
  (**Auto Target: lock nearest enemy in combat**, default Off). While it is
  On and you do not already have a live hostile target locked, your craft
  locks onto the nearest visible enemy combat or economy unit within 180 m,
  preferring enemies in front of your aim and whoever is shooting you.
- **Smart Pick Me Up (slot 5 on a group)**: when you order Pick Me Up with a
  group of two or more units selected, only the single best unit (nearest,
  preferring fast hover and combat craft with high health) drives to pick
  you up; every other unit in the group immediately returns to the order or
  job it had before (Defend, Hunt, Go To, Find Pool, Scavenge, Heal All).
- **Role-based Stacked Groups and group consolidation**: new units join an
  existing group of the same role or unit type (service trucks together,
  scavengers together, turrets together, combat craft by ODF) that has room
  (under 10 units), and split pure groups of the same type whose combined
  count fits in one group (10 or fewer) are merged automatically while you
  have nothing selected. All human-team combat craft on the map are kept
  registered even above 128 total map units or after loading a save.
- **AutoBuild at Cap respects tech prerequisites, falls back by rank, and
  guarantees at least one scavenger**: AutoBuild checks the unit's
  `requireCount` / `requireName1..N` against your live, powered buildings and
  objects (matching ODF name, `baseName`, `classLabel` or `provideName1..N`)
  using an in-memory ODF metadata cache so prerequisite checks never cause a
  1 s disk I/O stutter. When the chosen item is locked by missing tech (for
  example, selecting Walker before a Tech Center is built), AutoBuild
  automatically falls back down the producer's rank order (`buildItemN` down
  to `1`) to build the highest-rank available combat unit. In addition,
  whenever AutoBuild is enabled and your team has zero live mobile scavengers,
  the recycler immediately queues a scavenger as soon as you have the scrap
  for it (without waiting for full scrap cap).
- **Turret command 7 — `Secure Pools`**: when you select turrets (`CLASS_TURRETTANK`),
  line 7 of the command panel shows **`7 Secure Pools`** (activated with key
  `7` or by clicking the row). Ordered turrets proactively drive out to claim
  and deploy beside **empty scrap pools** away from the bases, prioritizing
  pools along the **outer edges of the map** and closer to enemy bases while
  avoiding the central mid-map lane (routing via an outer flank waypoint when
  a direct line would cut through mid).
- **Scouts paint targets on radar and HUD without hijacking `T`**: friendly
  scouts reveal enemy craft and buildings within 450 m on your radar
  (`SetVisibleTo`) and paint their primary target on the radar and 3D HUD
  (`SetObjectiveOn` / `SetObjectiveOff`) without overwriting the commander's
  personal `T` target (`UserTarget`).

### Combat, Hunt and resupply

- **Heavy craft and walkers on Hunt**: walkers (`iv_walker`, `fv_walker`) and
  hover craft get `canHunt = 1` and silent order reports; scouts and rocket
  tanks use `AttachWingman`. Heavy units (`assaulttank`, `assaulthover`,
  `walker`, `artillery`) that the engine leaves standing on Hunt are picked
  up after 1 s, and when the nearest enemy is more than 175 m away (where
  their native AI process would ignore an `Attack` order), VRV drives them
  toward the enemy first and switches to `Attack` within 175 m while
  scanning for closer enemies on the way.
- **Unblocking friendly line of fire**: a unit on Defend or Hunt attacking an
  enemy 18 to 220 m away that has a friendly craft standing directly in its
  line of fire steps 22 m to the side onto flat ground for 2 s to clear its
  shot instead of shooting into the back of an ally, then attacks again.
- **Health and ammo resupply, pod priority and bay approach**: units on
  Defend and on Hunt go for resupply both below the repair health and when
  low on ammo (8 % or less). They scan up to 750 m (before: 400 m) for
  service, repair or ammo pods, taking an unclaimed pod before one another
  unit is already heading for, and fall back to the service bay (or armory
  when only ammo is needed). Trips to the service bay drive onto flat ground
  within 55 m first before issuing `CMD_GET_REPAIR`, and nudge the unit
  beside the bay if `CMD_GET_REPAIR` stalls short of it.

### Defend, scavengers and terrain

- **Starting Gun Spire and Defender placement without terrain deformation**:
  starting building towers (`*bspir`: Scion Gun Spire `fbspir_vsr`, Hadean
  `ebspir_vsr` / Defender) are placed on verified flat ground at exact
  terrain floor height (`TerrainFindFloor`, without the +5 m vehicle spawn
  offset `kfSPAWN_HEIGHT`), or fall back to mobile turrets (`*vturr`) when
  the base ring has no flat ground, preventing permanent 5 m square terrain
  plateaus.
- **Flat ground and unstuck hops**: patrol points, picket positions, escort
  chase points, service-bay approaches and AI leader positions use
  `SafeGroundNear` (`IsFlatGround`), avoiding steep canyon walls and cliffs.
  A Defend unit that moves less than 16 m in 7 s (before: 6 m in 12 s) gets
  a small velocity hop when wedged and picks a new safe patrol point.
- **Safer raids and immediate self-defense**: defenders raid enemy
  extractors and deployed scavengers (up to 420 m, leash 550 m, guard radius
  220 m) only when the target is at least 280 m from enemy bases and the
  165 m corridor to it is clear of enemy fighters and gun towers. If an
  enemy fighter intercepts a raider within 155 m, the raider fights the
  interceptor; if the raid target becomes guarded, the raid aborts. Defenders
  on patrol or on the move immediately answer any shooter within 250 m and
  engage any enemy combat craft within 135 m instead of driving past it.
- **Scavengers spread across loose scrap clusters**: loose scrap pieces on
  the map are grouped into 95 m clusters. When three or more friendly
  scavengers crowd the same loose-scrap area while another safe scrap
  cluster (away from enemies and enemy bases) has fewer than two scavengers,
  excess scavengers are redirected to the underserved cluster; an idle
  scavenger checks for any safe underserved loose-scrap cluster on the map
  before driving home to the recycler.

### AI Commander, Lieutenants and radio

- **Smarter AI Commander and Lieutenants**: Commander craft use
  `AttachWingman` at skill 3 with combat strafe and evasion tuning and
  difficulty weapon randomization from `<odf>_config` through ODF
  inheritance. In battle Commanders and Lieutenants strafe and manage
  distance on flat ground, retarget to whoever shoots them or to a much
  closer enemy, go to the service bay for repair (below 40 % health) or
  reload, and hop free onto flat ground if stuck against a cliff wall or
  obstacle for 6 s.
- **2D radio and cleaner order detection**: unit voice responses to your
  orders play over the 2D radio (`AudioMessage`, with 3D fallback), so they
  are heard clearly in satellite view and anywhere on the map. `UnitRadio`
  checks `IsAutonomousOrder` across `UnitOrders`, `UnitDefense` and
  `HealAll`, ignores the engine's internal `Follow <-> Defend` transition,
  initial factory rollout and native AI auto-engagements while a unit is
  selected, silences `stopMsg` as well, and answers `Shift+4` Defend only on
  the actual key press without squad echo.

## VRV 0.2.1 — 2026-10-17

What is new after 0.1.0 (the section below). Every key, order and setting
is described in [docs/CONTROLS.md](docs/CONTROLS.md).

### Breakthrough: service trucks become real medics

Heal All used to send every truck to the same damaged building or unit,
then park them all at the recycler while your army fought alone. Now the
trucks work like a medic sticking to a heavy:

- **Spread evenly over your army.** Your Heal All trucks share out over
  your combat craft: every heavy craft in the field (assault tanks, rocket
  tanks, walkers, artillery) gets a truck, then a second one, before the
  lighter craft get any; more trucks go round again, so nobody gets ten
  medics while another gets none. Twice as many trucks as heavy craft: two
  each.
- **They go into battle.** A truck follows its craft wherever it goes and
  repairs it, or anyone of your side near it, when they are hurt; a hurt
  truck comes first, so the trucks keep each other alive.
- **No standing about.** When its craft is destroyed, the truck takes
  another one at once instead of waiting to die where it was.
- **Base calls.** When your recycler (below 50 %) or factory (below 30 %)
  is in trouble, half of the trucks, the nearest, drive home and repair it,
  enemies or not, then go back to the front.
- **Your choice of how they work**: Esc > VRV Orders > **Heal All >>**:
  Medics, Defend medics (only the units on Defend) or the old Base job; the
  health at which the recycler, the factory and any other building call
  the trucks home (each on its own, or never); how many trucks a call
  takes; the health below which medics repair.
- **Silent at work**: the trucks no longer say "Repair engaged", "Will be
  repairing" or "On my way" every few seconds, in every race; they still
  answer your own orders.

### Your units carry on by themselves

A new page of the in-game menu, **Esc > Play > VRV Orders >>** (Instant
Action), switches it all; changes apply at once.

- **Scavengers on their own**: a scavenger never stands about unless told
  to hold. One at a time, the nearest healthy one deploys on a free pool
  nearby that has no enemies near it; an idle one scavenges; one with
  nothing left to scavenge drives home and tries again from there.
- **Repair**: scavengers and Defend units below 10 % health (1 to 50 %)
  go to a service pod or the service bay, then back to work.
- **New units start on their own**: scavengers Find Pool, service trucks
  Heal All, turrets Defend Pools, combat craft Defend or Hunt (or Off, as
  in the game). A unit from the factory starts once it has driven out.
- **Stacked groups**: a new unit joins the group of its own type that has
  room instead of taking a new one.
- **AutoBuild at Cap**: pick a recycler or factory item, shown with your
  race's names (e.g. Factory 3 Tank); whenever your scrap is full, the
  producer builds that unit itself, again and again.
- **Quiet radio, your orders answered**: the units VRV gives orders to
  (combat craft, turrets, artillery, service trucks, scavengers; every
  race) do their jobs without a word ("No mercy", "Target down", "On my
  way"... every few seconds), but answer every order you give them as
  before, and report the kill of a target you sent them after. Switch
  "Units on these jobs report on the radio" on to hear their own work too
  (and get the Defend patrols back).
- Units on Hunt that the game leaves standing hunt again.

### Keys and orders

- **Shift+7** on the recycler: **Auto Service Pod**. The recycler builds a
  Service Pod every 5 to 15 s (VRV Orders, default 10) while it is idle,
  you have the scrap and fewer than 8 pods lie near it. Shift+7 again
  switches it off.
- **Shift+4** closes the command menu, as any order does; pressing it again
  on units already on Defend keeps them on their job.
- **Find Pool**: the scavengers that get a free pool deploy, the others
  scavenge, without a message.
- **Heal All**: service trucks repair each other first when one is badly
  hurt, so the repair crew keeps going.

### Defend, second version

- Three jobs instead of two, spread evenly: guards for the pools away from
  the base, escorts for the scavengers driving about, and **pickets** on a
  line in front of the base, on the side facing the enemy. The pools at the
  base are left to the base itself.
- Enemies at the base are **intercepted**, two defenders per attacker,
  pickets first.
- Idle defenders **raid** lone enemy extractors and deployed scavengers up
  to 600 m away (before: 300 m, so escorts drove past them), never more
  than half of them at once.
- The job keeps itself going: a craft stuck on its way picks a new point,
  an escort left behind drives after its scavenger, a hurt craft gets
  repaired and comes back.
- Defend and Defend Pools **survive save and load**.
- **Defend Pools**: a turret whose pool is lost goes to another one; one
  pushed off its place drives back.

### Known limitations

- The VRV Orders settings return to the defaults when the game is
  restarted; a loaded game keeps its own.
- Auto pods and AutoBuild start a build only while you have nothing
  selected: a build order from the mission would take your selection away.
- All of this works in local games (Instant Action, local MPI); the
  settings page is Instant Action's.
- Saves of 0.1.0 load; the new state is stored after theirs.

## VRV 0.1.0 — 2026-10-16

The first Workshop build, a closed test (unlisted item).

### Steam Workshop

- VRV can be published as a Workshop config mod. `tools/New-WorkshopItem.ps1`
  builds the item folder for the BZ2 Uploader from `workshop/`: `Mod.cfg`
  mounts VRV, VSR's data from its own item (`@workshop\1325933293\VSR`) and
  VSR's asset packs. The item holds no VSR, asset pack or stock game file.
- **VRV Setup** (`VRV Setup\VRV-Setup.cmd` in the item) makes the skirmish
  maps, AI overrides, key file, Esc menu and the stock `LuaMission.dll` copy
  from the player's installed files into
  `Documents\My Games\Battlezone Combat Commander\VRV\Generated`: the same
  files the installer writes. The game folder is left alone, and VRV is
  selected in the game's Mods screen instead of starting from `VRV.bat`.
- Addon mods (UI, reticles, sounds) work with the Workshop VRV.
- `workshop/` also has the Steam page texts and change notes (English and
  Russian), a player guide, the picture and video spec, and the permission
  requests to the VSR team and the map pack authors.

### Documentation

- `docs/CONTROLS.md`: every new key, order and setting in one place.
- `docs/LICENSING.md`: what VRV publishes, where each part comes from, on
  what terms, and which permissions are still to be asked for.
- `CREDITS.md` names everyone whose work VRV uses: VSR's authors and their
  thanks, the asset pack and map authors, the AI plan authors (Boxhead,
  Aegeis) and the authors in the 1.3 source.

### Your units

- **Defend** (Shift+4): combat craft and artillery guard your scavengers
  instead of hunting. About half patrol around the deployed scavengers,
  the rest escort the ones still driving about; heavy and slow craft take
  the guard posts, fast hover craft the escorts. An attacked scavenger gets
  its own guards and a third of the others, the rest keep their posts;
  afterwards everyone returns. Local games only.
- **Defend Pools** (slot 6 of turrets): turrets spread over your deployed
  pools, skipping the one next to the recycler, and deploy on the side
  facing the enemy.
- Go To that answers fire now drives on to its destination after the
  fight, answering every attacker on the way. It works for **Go To Nav**
  (line 2) and for **turrets** too; Go To Nav with Ctrl, either way round
  (Ctrl+2 then the nav, or 2 then Ctrl+the nav's number), is forced, like
  Ctrl+Space.
- Turrets on their way to a pool (Defend Pools) answer a shooter at once
  and then go on to their place, instead of driving on under fire.
- Local games write each command panel layout to `VRV.log`.
- **Hunt looks around**: a unit on Hunt attacks any enemy that comes within
  250 m instead of driving past it to a target far away, then hunts on.
  The computers' hunters do the same on their way to scrap or a far enemy.

### Computer AI

- **Hover aces**: some hover craft take to the air in a fight like veteran
  players, bobbing over the ground while they shoot, and drop down now and
  then. Enemy computers and your own side (your AI craft and allied
  computers, never the craft you fly) have their own settings: Instant
  Action page 2 (Computers, Alliances & Hover Aces) switches each on and off
  and sets the chance, height, bob, air time, rest, enemy range and lift.
  Presets beside "<< Main Settings" set both sides at once: Light (5 %,
  low and short), Medium (12 %), Flying (30 %, the default) and Vets Around
  (60 %, higher and longer). In Instant Action the in-game Esc menu (Play
  page) has the presets and each side's on/off and chance too, and a change
  takes effect at once, on the craft already in the field as well. Multiplayer reads `ivar105..112` (enemy) and
  `ivar113/114` (your side's on/off and chance).

### Known limitations

- The game builds the command panel: a new command can only take the
  place of an existing one, and sub-menus cannot be added; Defend is a key.
- Defend (Shift+4) is off in network games.
- Defend and Defend Pools jobs end when a game is saved and loaded.
- Hover aces in network games are untested with players, and no lobby page
  sets them yet: network games use the defaults.
- A game saved before this build loads without hover aces.

## VRV 0.0.1 — 2026-10-15

First release. VRV replaces the closed mission DLLs of the VSR mod
(Vet Strat Recycler Variant) with open ones: `Strategy02.dll`,
`Instant.dll`, `deathmatch01.dll`, `mpinstant.dll` and `StratCTF.dll`, built
from the public Battlezone II 1.3 DLL source, ported to the BZCC SDK and
extended with new code written from VSR's published notes. It runs on the
VSR game data you already have installed; no VSR or stock game file is
redistributed.

### Highlights

- Every installed multiplayer strat map becomes an Instant Action skirmish
  (`[VRV] <map>`, 179 maps with the current VSR packs), against up to 14
  computers on FFA maps.
- One Instant Action screen with every setting, MPI rules, VSR modes and AI
  plan sets.
- Smarter computer opponents: VSR's AIP extras plus ideas from AI_Unit's
  BZCC Stock Expansion, and an optional named AI Commander.
- New orders for your units: Find Pool for scavengers, Heal All for service
  trucks, and Go To that answers fire (Ctrl+Space for the old forced Go To).
- VSR's ST options, ST Capture, MPI in Strategy02, portals, attached
  weapons, Cerberi Demon carriers and other VSR features.
- Many fixes to bugs inherited from the 1.3 source.

### Installation

- The release archive installs with `install.cmd` and uninstalls with
  `uninstall.cmd`; the installer finds the game through Steam (or takes
  `-BzDir`) and checks that VSR and its required workshop items are there.
  Tester notes: `README.md` in the archive (`docs/TESTING.md`).
- All eight VSR asset packs are mandatory. Installation and removal support
  paths with spaces, brackets and non-ASCII characters; the CMD launchers
  preserve failures and leave the error visible.
- The archive includes checksums for every payload file and an adjacent
  `.zip.sha256` file. The installed version is saved as `VRV\VERSION`.
- English and Russian tester guides, source-origin notes and credits are
  included. GitHub provides bug-report forms and Windows PowerShell checks.
- `install.ps1` sets up a local install next to the game: `VRV.cfg`,
  `VRV.bat` and a `VRV` folder with the DLLs, VRV's data and directory
  junctions to the VSR workshop item and its asset packs. `-Uninstall`
  removes all of it; nothing Steam owns is changed.
- Removal detaches directory junctions without following them, including
  broken links. Preexisting or subsequently edited `steam_appid.txt` files
  are preserved.
- Start the game with `VRV.bat` (`battlezone2.exe /nointro /config VRV.cfg`).
  VRV uses its own profile folder, `My Games\Battlezone Combat Commander\VRV`,
  with its own pilots, saves and logs.
- `steam_appid.txt` is created when missing, so the game does not restart
  through Steam and pick up unrelated Steam launch options.
- The installer refuses to run while the game is running.
- At install, VRV writes its data from the files on your machine: the
  skirmish maps, AI tuning of your unit ODFs, the AI Commander craft, and a
  copy of the game's key bindings with VRV's keys added.
- `VRV.log` in the profile folder records the mode, where each computer was
  placed, which plan it runs, and VRV's orders.

### Instant Action skirmish

- Every installed strat map gets an Instant Action copy (text and binary
  `.bzn`) running `Instant.dll`, with a description that sets the map's
  computer capacity and VSR's default settings.
- FFA maps offer as many computers as the map has bases, up to 14 (Ice Path:
  all 14), on teams 2-15 at the `Player_<n>` / `Enemy_<n>` bases; other
  strategy maps keep their `Enemy_6..15` layout. Without labelled bases,
  computers take spawnpoints away from the human base.
- Each computer has its own race and alliance group; computers in the same
  group are allies, so free-for-all, two-versus-many and computer allies all
  work. A lone computer is always an enemy.
- The computers' recycler and starting units use the same VSR variant as
  your recycler (`_vsr` units for VSR's plans). Your starting craft is the
  VSR variant too (VSR hover physics).
- A skirmish plays by the 1.3 MPI rules: separate turret and unit skills,
  scrap cheats, the MPI scrap bonus, the bigger starting force, 60 starting
  scrap, and the first AIP switch timer. Stock Instant Action maps keep the
  stock rules.
- AIP plans are used only when the file exists; a set with fewer stages
  keeps its current plan instead of leaving the computer idle. Extra FFA
  computers on teams 2-5 use their race's team-6 plan of the chosen set.
- Computer recyclers are told to deploy until they have (VSR's plans cancel
  earlier orders).
- Siege, anti-assault and late-game plan switches as in MPI; you win when
  every hostile computer has lost its recycler and factory.
- Sniper rifle on the starting and respawn pilot per the Sniper setting.

### Instant Action screen

- A new single screen replaces the stock one: map list, preview and
  description, your race and computer #1's race, Difficulty (computer AI
  skill), Computer Force (their force and scrap cheat), Player Force (your
  starting force from VSR's starting list), VSR mode (Standard, Plus,
  Experimental, Stock), AI plan set (VSR, Boxhead Easy/Medium/Hard, Aegeis
  4/5, Stock), Sniper, Respawn, Scrap Bonus and AI Commander.
- Computers & Alliances: the races and alliance groups of every side, sized
  to the map's base count.
- Fixed: opening Computers & Alliances on an FFA map with 11-14 bases
  crashed the game.

### Computer AI

From VSR's published changelog (computer teams that run a VSR plan):

- Difficulty weapons: new computer units get random weapons per hardpoint
  from the unit's `_config` ODF, by the plan's difficulty level.
- Units go for repair and reload by themselves when the plan says so.
- Idle dispatcher: new units patrol, hunt or escort with their configured
  chances; idle turrets move up to defend the base, a scrap field or the
  approach to an enemy base.

From AI_Unit's BZCC Stock Expansion (credit: AI_Unit), for every computer
team with a plan, on idle units so the plan keeps priority:

- Escorts guard assault units (two each), else the newest constructor or the
  recycler, attacking enemies that come within 200 m of a guarded building
  or constructor; hurt or empty escorts go for service.
- Service trucks follow assault units, else repair gun towers and the main
  buildings.
- Idle turrets may guard a scrap pool away from enemy bases.
- An idle fighter attacks an enemy within 200 m, or falls back to its base
  under 30 % health; one more than 450 m from base returns to its edge.
- APCs fight what is near, else move about near the map center.
- The computers' starting units join all of this, not only units built
  later.

AI Commander (option, off by default; MPI: `ivar124`):

- Each computer team gets a name and its own commander craft, "Cmd. <name>",
  built at its base: a scout of the team's race and VSR mode with AI_Unit's
  commander AI, which the plan cannot take over. It attacks enemies within
  200 m even while busy, taunts when it goes for a player, and roams the
  scrap pools away from enemy bases. A lost commander returns two minutes
  later.
- One lieutenant, "Lt. <name>", per human player beyond the first: fights,
  falls back when hurt, sometimes guards the commander, else roams.
- Chat taunts come in the computer's name instead of "Computer Team".
- Checked in Standard, Plus, Experimental and Stock modes.

### Your units

- Combat craft get the Hunt command and a sharper AI: the AttachWingman
  process (hunts, strafes when hit, turns on whoever shoots it), better
  aim, more evasion and longer strafes. Written as overrides of your own
  unit ODFs at install; the values are VRV's and will be tuned.
- Scavengers: Hunt is labelled **Find Pool**. The scavenger drives to the
  nearest free scrap pool (one without enemies near it first) and deploys on
  it; scavengers ordered together each take their own pool, and one that
  cannot deploy tries another pool, up to three.
- Service trucks: Hunt is labelled **Heal All**. The truck repairs the
  recycler, factory and armory first, then every other friendly building
  from the base outward over the map, skipping anything near enemies or an
  enemy base; with nothing left it services damaged units around it, else
  returns to the recycler and keeps watching. Any other order ends the job.
- **Go To answers fire**: a combat craft on a plain Go To that an enemy
  shoots first drops the Go To and attacks the shooter. **Ctrl+Space** gives
  a forced Go To (the units drive on, as before). Turrets are not affected.
  Local games only (Instant Action, local MPI); network games keep the
  stock Go To.

### VSR features (Strategy and Instant Action)

- Portals (`portal` objects): ships and pilots travel to another portal on
  the same channel, with VSR's teleporter options (entry/exit rules, random
  destinations, exit speed and direction, filters, effects, channel
  switches, cooldown).
- Attached weapons and objects on a host unit, following its target or
  picking their own, spread over enemies or focused.
- Cerberi Demon carriers and their drones: attack waves, recall, rest,
  repair near the carrier, and switching to another carrier.
- Morph tanks get the ivar121 starting order; aircraft, APCs and bombers
  play their deploy animations; comm towers follow the team's power with
  the satellite voice; `BZCundepl` returns a base slot to its vehicle form;
  `DLLAnchor` ordnance drags what it hits.
- `PerceivedTeam`, `ReplaceOnDeath` (with `ReplaceExplode`), patrol,
  minelayer and hunt units set by ODF.
- More than 1024 loose scrap pieces: the oldest are removed.
- VSR's base panel shows the hull of your recycler, factory, armory and
  comm tower.

### Strategy (Strategy02.dll)

- VSR ST options: sniper rifle (ivar16), no player friendly fire (ivar50),
  no loose starting scrap (ivar117), face the map center with a fixed
  starting formation (ivar118), respawn protection (ivar120), who keeps an
  empty allied ship (ivar55), restore a rejoining player's ship, position,
  weapons, ammo and score (ivar119).
- Pilots from the recycler's `PilotRespawnWithSniper` /
  `PilotRespawnWithOutSniper`; starting vehicles in the recycler's variant;
  team bases at `Player_<n>` paths; tunable safe spawnpoint ranges from the
  map's `.trn`.
- Nav beacons outside the map are moved back in; bailing out of a camera pod
  costs no score.
- **ST Capture** (ivar53 = 4): hold every capture point to win; points from
  the map's `.trn`, optional shuffle, hold time 30-120 s.
- **MPI** (ivar12 = 1): humans against up to 10 computer teams run by the
  same engine as the skirmish, with the shell's races, plan set, recycler,
  skills, force and timers; FFA MPI puts computers on teams 11-15. The game
  says so when the map has no room for every computer.

### Deathmatch (deathmatch01.dll)

- The starting pilot is of the player's race.
- A pilot in the vehicle list respawns as that pilot, without an extra
  empty craft.

### Bug fixes (inherited from the public 1.3 source)

- Mission object freed while the game still used it (`DllBase.cpp`).
- Instant Action "start as pilot" built a garbage ODF name and read an
  unset handle; the custom AIP buffer was cleared with the size of a
  pointer.
- Comm bunker and armory counters of the computer counted other teams.
- The scavenger cleanup read past its list; the MPI scrap bonus could
  divide by zero.
- Default AIP base `stock13_` does not exist in BZCC; now `stock_`.
- Custom taunts never loaded (broken file loading and freed text); the
  "player joined" taunts looked for `_enter` instead of BZCC's `_join` file.
- Deathmatch read past its game-type table on unknown values; allied-team
  loops wrote past their arrays; FFA ally values outside 0..15 indexed
  arrays unchecked.
- FFA end of game counted sides wrongly (only the first team was checked)
  and wrote past an array; the last side standing now wins.
- `cintools`: an assignment used as a condition.

### Known limitations

- Saves from earlier test builds do not load; start a new game.
- Go To that answers fire is off in network games.
- The Heal All command sits where the engine puts Hunt in the command panel
  (slot 6 for service trucks).
- Lua scripts next to a map's `strategy02.dll` are not run, and the `comm`
  satellite view is the engine's own.
- Many VSR features are implemented from VSR's notes but not yet played in
  every mode; see `docs/BEHAVIOR_SPEC.md` for the status of each.

### Credits

- VSR, by its team (General BlackDragon, Feared_1 and others): VRV runs on
  the VSR game data you have installed and follows VSR's published notes.
- Battlezone II 1.3 public DLL source: the base of every VRV DLL.
- AI_Unit (JJ173), BZCC Stock Expansion: commander, lieutenant, escort,
  service, turret, leash and APC ideas, the AI Commander craft settings,
  computer names and `Taunts_attack.otf`.
