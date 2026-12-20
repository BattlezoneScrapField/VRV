# VRV MPI paper audit (2026-12-20)

Scope: a static ("on paper") audit that VRV features work in multiplayer
(`[VRV] MPI` maps), without claiming live game or two-machine verification.
This document records the code paths checked, the defects fixed in this pass,
the tests that ran on the current tree, and the explicit boundaries. It does
not replace a two-client acceptance run.

**Audit conclusion:** every in-scope VRV MPI feature row in the matrix below is
WORKS on paper (shared/world-0 deterministic or local presentation with synced
inputs, with executed/static coverage). The only non-WORKS items are listed in
the explicit exclusions table with their external, asset or privacy reasons;
they are not silent gaps. `MPI_VERIFIED` remains UNVERIFIED because no live
two-machine run was performed.

## How MPI actually runs

- **Entry point.** Generated `[VRV] MPI` maps use `Strategy02.dll` with
  `network.session.ivar12 != 0` (`m_MpiMode`). `NativeMissionRouter` routes
  network missions to `Strategy02`; `Instant.dll` is the Instant Action
  mission; `StratCTF.dll` and `deathmatch01.dll` are separate mission types.
- **Legacy DLL.** `mpinstant.dll` is the public 1.3 MPI reference wrapper, not
  the VRV shared controller path. It is shipped so maps naming it load, but it
  does not implement VRV's Strategy02 MPI feature set. It is explicitly outside
  the `[VRV] MPI` feature contract.
- **Shared controllers.** `Strategy02` owns `CpuDirector`, which owns
  `UnitOrders` (`UnitDefense`, `HealAll`, `HuntTactics`, `WaypointPlanner`,
  `WorldRules`, `Portals`, `Carriers`, `Attachments`, drivable-craft state),
  `AiDispatch`, `CpuTactics`, `HoverAces` and the presentation hosts. Commands
  mutate world 0 only; visual worlds 1/2 keep presentation-only state.
- **Native order transport.** `EngineOrderStream.h` hooks the engine's
  archive/replay boundaries; `NativeOrderStream.h` encodes bounded records
  through the existing player-order history, validates full frames before
  mutation, deduplicates per sender/turn, and delivers on the same native
  history turn on every peer. The transport carries:
  - tactical orders: Hunt/Defend/Secure, roles (turret, medic, scavenger,
    APC Air Raid), Follow Me, AutoDeploy;
  - forced Go To / Ctrl+Nav markers (tag 5);
  - settings edits with revisions and host/commander/team authorization
    (tags 2/6), selection flag (tag 3), Auto Target proposals (tag 4);
  - Air Roll tuning (tag 8), Pockets (tag 7), drivable craft pickups,
    repairs, structure actions and rig builds (tags 12/13/14/11);
  - formation waypoint packets (tag 9) and formation orders (tag 10);
  - post-load receiver state in `TransferNetworkOrders`/`Stream::TransferState`.
- **Per-team rules.** `rules` holds shared/host values; `teamRules[16]` holds
  per-team values for Team/Commander scopes; `CanEdit` and `ScopeOf` enforce
  host/commander/team/personal ownership. Saves carry scoped rules, secure-nav
  bits, extended rules and the HostPolicy mask in appended HNT tails.
- **HostPolicy.** `HostPolicy.h` publishes the host's feature mask through
  `network.session.svar15`, admits it to UI edits only for the host, saves it
  in HNTZ (`kTAIL_TAG35`), and restores it before `PreparePilotFallingPhysics`
  after `Load`. Each feature checks `SessionEffective()` at its decision point.
- **Save/join.** `SaveTail`/`LoadTail`/`PostLoadTail` append HNU1..HNU7; all
  stored handles are converted after load. The save shape (`Test-SaveShape`)
  was not widened. No new field was added to an old raw block in this pass.
- **Assets.** Network play preloads projected wrecks/effect carriers from
  `vrv_runtime_preload.list` and normal object kinds from the engine asset
  check list/current build trees. VRV-generated carriers include wrecks,
  jet/laser/service refresh effects, free service pods, etc.

## Feature matrix (in-scope MPI features)

Status legend for this matrix:
- **WORKS** — code path is shared/world-0 deterministic or local presentation
  driven only by synced inputs; static or executed component coverage exists.
  Still subject to live two-client acceptance unless explicitly noted.

| Area | Feature | MPI status | Notes / code path |
|---|---|---|---|
| Routing | `[VRV] MPI` maps | WORKS | `Strategy02`, `ivar12=1`, `NativeMissionRouter` selects Strategy for network. |
| Transport | Tactical orders (6/7/8, roles 8/16/32/64, Follow, AutoDeploy) | WORKS | `ApplyNetworkOrders` validates sequences/team/ownership, then `ApplyTacticalOrder`. |
| Transport | Settings UI edits, revisions, host/commander/team scopes | WORKS | `PollNetworkOptions`/`ApplyNetworkOrders`; `ScopeOf`/`CanEdit`; pending edits retained until acknowledgement. |
| Transport | Forced Go To, Ctrl+Nav, Auto Target, selection, Air Roll, Pockets | WORKS | Tags 4/5/8/7; native history delivery; state saved where needed. |
| Transport | Satellite waypoints, formations, follow/attack-move | WORKS | `WaypointPlanner::kNetTag`, `formation::kNetTag`; step-all runs world 0 for all teams. |
| Transport | Drivable pickups/repairs/structures/rig builds | WORKS | Tags 11/12/13/14; validated team/player-craft ownership. |
| Joins | HNT/HNU save transfer, handle conversion, stream partials | WORKS | Tail chain preserves old prefixes; `OrderStateTests`/`Test-MpiRules` cover round trips. |
| Joins | Per-team automation, rules, HostPolicy, difficulty | WORKS | HNTM/HNTN/HNTO/HNTZ; `NetworkAutomationStep` swaps team state. |
| Host policy | 20 feature switches and carrier sync | WORKS | `HostPolicy.cpp`, `HostPolicy.h`; checked at each consumer. |
| Assets | Network preload manifest and carriers | WORKS | `PreloadAssets`, `vrv_runtime_preload.list`; engine asset check list covers map kinds. |
| Orders | Hunt, Chaos/Group/Adaptive/Destroy | WORKS | `HuntTactics`; seats sorted canonically; targets rank class/place; `HeavyMoveFire` skips non-unique twins. |
| Orders | Defend, Defend Pools, Defend Deepness | WORKS | `UnitDefense`; per-team Deepness via `TeamValue(team,17,...)`; idle relocation fixed this pass. |
| Orders | Secure Pools modes, turret/combat shares | WORKS | Allocated in canonical craft/place order; fallback depth fixed this pass. |
| Orders | Heal All, Find Pool, scavenger autonomy | WORKS | Per-team settings (`SettingsForTeam`), canonical pool/scavenger ties; base keeper. |
| Orders | New-unit jobs, starting force, stacking/group recovery | WORKS | Per-team `TeamValue`; canonical group sorting; starting force covered by tests. |
| Orders | Pick Me Up / role orders / APC Air Raid | WORKS | `UpdatePickMeUp` tie fixed this pass; role orders validate full selection; Air Raid shared AI. |
| Orders | AutoBuild (cap, immediate, fallback item, delay/min scavengers) | WORKS | One state per commander team; `NetworkAutomationStep`; `AutoBuildStep` fallback item deterministic; per-team auto-scav state fixed this pass. |
| Orders | Auto Service Pod | WORKS | Per-team `m_NetworkAuto` state; native key 9 through stream; per-team pod seconds in toggle message fixed this pass. |
| Orders | AutoBaseNav / scout target painting | WORKS | Per-team nav beacons; canonical service/pool order; objective state saved. |
| Orders | Follow Me, AutoDeploy | WORKS | Follow Me stream tag; AutoDeploy native history; pending queue is a two-turn buffer (see live-only note). |
| Core | Reactive Go To / forced Go To | WORKS | Shared `UpdateFighter`; network uses synced forced windows; `IsSelected` only local game. |
| Core | Classic wrecks / wreck physics | WORKS | World 0 and prediction worlds; `NearUnits` tie fixed; preload carriers. |
| Core | Pilot retreat / firing | WORKS | `PilotRetreat` runs in every world; equal-distance target tie fixed. |
| Core | Portals | WORKS | Nearest/random selection sorted by shared sequence; world-0 teleport. |
| Core | Carriers / drones | WORKS | Random wave draws and nearest-carrier tie sorted by shared sequence. |
| Core | Attachments, WorldRules, MDM, scrap/pocket/scrap bonus | WORKS | World 0; canonical handles/saves; pocket Q and auto pocket transported. |
| Core | MPI difficulty, double stats, Untouchable, shields, jets/Air Roll | WORKS | `difficulty::Apply`, HNTN/HNU1/HNU2/HNU7; synced settings/state. |
| Core | Hover Aces | WORKS | Host-scope settings; prediction copies; per-craft synced roll. |
| Drivable | Pick Me Up for rigs, landing, seat triggers | WORKS | HNU4-HNU7; world 0; sequence ties fixed. |
| Drivable | Constructor build/repair/upgrade/demolish | WORKS | Engine rig build or VRV fallback; HNU4-HNU6 state; stream actions. |
| Drivable | APC squads, bomber bomb, driven service truck | WORKS | HNU6/HNU7; service candidate tie fixed. |
| Drivable | Constructor `Build Empty Scout` row 6 | WORKS | Row appears in MPI when the Constructor's native build list carries Empty Scout (`ConstructorScoutListed`); digit/click opens the native Build placement, transported as a native Build command. All stock/VSR/VRV-projected Constructors carry the projected item. Covered by `CommandUiTests`. |
| Satellite | Satellite RTS camera, orders, formations, paths | WORKS (local UI + synced orders) | Camera/UI local; orders via stream; world-0 `StepAll` for all teams. |
| Presence | Announcer, Killfeed, Hitmarkers, DamageDirection | WORKS (local presentation) | Local hosts; Killfeed local death/bailout now uses shared world-0 attribution (killer craft/name, weapon/reticle) with unknown fallback; Hitmarker is visible-target and host-policy restricted; global remote Killfeed coverage is an explicit exclusion below. |
| Presence | Map radar fog, HUD tuner/boxes, camera pod, LOD, team colors | WORKS (local presentation) | Fog save block is deliberately empty in network; LOD projection uniform and local gate; team colors cosmetic. |
| Presence | Unit radio/taunts/Betty/text filters | WORKS (local presentation) | Local radio/selection observation; taunts routed by local options; no gameplay mutation. |
| Presentation | Combat visuals, third-person, camera/audio effects | WORKS (local) | Visual worlds/local hooks; no world-0 simulation decisions. |

## Explicit MPI exclusions (not open in-scope gaps)

These features are intentionally outside the multiplayer feature contract. They
are listed so no reader mistakes an explicit boundary for a missing
implementation or an untested in-scope feature.

| Item | Why excluded from MPI | Where enforced / documented |
|---|---|---|
| BZ2 classic effects (`vrv.extras.classicfx`) | Optional import of the player's own Battlezone II ODFs/textures; not all peers have BZ2 or the same local files, and the engine's `network.session.svar8` asset check requires identical ODFs. Shipping third-party BZ2 assets is outside VRV's provenance. The effect is cosmetic only, never simulated. | `Bz2ClassicHost.cpp` disables projection when `IsNetworkOn() && CountPlayers() > 1`; `docs/BZ2_EFFECTS.md`; sole host keeps it. |
| Global Killfeed event visibility (remote AI/player kills) | No trustworthy public-visibility contract in the public 2.0.185 adapter; showing remote/hidden deaths would leak fog-of-war information. Network Killfeed only shows the local player's confirmed death/bailout, now with full shared attribution. | `Killfeed.h` `Eligible(..., network, ...)`; `docs/KILLFEED.md` multiplayer boundary. |
| Third-party Constructor direct `BuildObject` fallback | Only reached when a third-party mod Constructor fills all ten native build slots and lists no Empty Scout. Stock/VSR/VRV-projected Constructors use the native Empty Scout build slot; network refuses the local-only direct spawn instead of desyncing. | `UnitOrders.cpp` `ConstructorScoutListed` / `StartConstructorScout`; `CommandUiTests` MPI fallback-refusal check. |
| Experimental (IA Only) Ragdoll, Tactical Radar, Avionics, Experimental prefs | Explicitly labelled and gated IA-only local presentation/experimental settings (`!IsNetworkOn()`); not simulation features and not part of the multiplayer contract. | `ExperimentalPrefs.h`; `AvionicsHost.cpp`; `DeathRagdollHost.h`; UI labels "Experimental (IA Only)". |
| Editor, Map Creator, My Maps, Portable maps | Local authoring/export tooling and editor UI; not a multiplayer mission simulation path. | `Editor*`, `PortableMap*`, shell pages; documentation. |
| `mpinstant.dll` legacy maps | Public 1.3 MPI reference DLL wrapper, not the VRV `Strategy02.dll` shared-controller path. | `mpinstant/StratInstant.*`; `NativeMissionRouter` routes network missions to Strategy. |
| Non-Strategy mission DLLs (`Instant.dll`, `StratCTF.dll`, `deathmatch01.dll`) | Instant Action is solo; ST Capture and Deathmatch are separate mission modes with their own stock rules, not the Strategy02 `[VRV] MPI` shared-controller feature path. | Build targets and mission classes; documented scope. |

## Defects fixed in this pass

| # | Defect | Location | Fix | Coverage |
|---|---|---|---|---|
| 1 | Pick Me Up ranked equal scores in local object-scan order and truncated the rescue list in scan order | `UnitOrders.cpp` `UpdatePickMeUp` | Sort rescue candidates by shared object sequence (`h & 0xfffff`, raw handle last); tie score by the same order; restore order canonical. | `CommandUiTests` reversed-scan regression; `Test-MpiRules`. |
| 2 | Driven service truck picked an equally good patient by object-scan order | `DrivableCraft.h` `UpdateDrivenService` | Need/distance/sequence tie-break via `HandleBefore`; original need tolerance boundary preserved; distance inside it is deterministic. | `Test-MpiRules`; `Test-Boarding`; build. |
| 3 | Newborn squad adoption and owner selection could depend on scan/array order | `DrivableCraft.h` `UpdateSquads` | Sort `Newborns` by `HandleBefore`; tie nearest squad owner by shared sequence. | `Test-MpiRules`. |
| 4 | Periodic empty-flyer landing scan depended on local object enumeration | `UnitOrders.cpp` `UpdateDrivable` | Sort scan with `drivable::HandleBefore` before calls. | `Test-MpiRules`. |
| 5 | Heavy Hunt move-fire could choose one of two coincident indistinguishable targets by scan order | `HuntTactics.cpp` `HeavyMoveFire` | Skip `!t.unique` targets (consistent with `Pick`/`Destroy`). | `HuntTests` (291 checks). |
| 6 | Ejected pilot's equal-distance enemy pick depended on scan order | `PilotRetreat.h` `Control` | Tie by `SequenceBefore(foe.handle,target)`. | `PilotRetreatTests` (175 checks + red/wrong-sign controls). |
| 7 | Wreck bump neighbor sort left equal-position/equal-distance ties to scan order | `ClassicWrecks.cpp` `NearUnits` | Added shared-sequence/raw-handle final tie-break. | `ClassicWrecksTests` 27,939 checks. |
| 8 | Free pod/scout sites with identical position/team sorted ambiguously | `ArmoryScouts.h` `State::Step` | Add shared-sequence/raw-handle sort tie-break. | `Test-Automation` 166 + ArmoryScoutsTests 185 checks. |
| 9 | Portals nearest ties and random candidate mapping depended on portal registration order | `Portals.cpp` `SwitchChannel`/`PickDestination` | Shared-sequence nearest tie-break; insertion-sort candidates by shared sequence before one random draw. | Build + `Test-MpiRules` static invariant. |
| 10 | Carrier nearest ties and per-drone RNG draw order depended on array order | `Carriers.cpp` `NearestCarrier`/`LaunchWave`/`Execute` | Shared-sequence tie/order for carriers/drones and wave loop; one RNG draw per eligible drone in canonical order. | Build + `Test-MpiRules` static invariant. |
| 11 | APC raid target ties could remain unresolved at equal position/score | `AiDispatch.cpp` `PickRaidTarget` | Add y and shared-sequence final tie-break. | Build + `Test-MpiRules`. |
| 12 | Base NAV service building nearest tie lacked shared-sequence tie-break | `UnitOrders.cpp` `UpdateBaseNav` | Add shared-sequence/raw-handle final tie-break. | Build + `Test-MpiRules`. |
| 13 | `UpdateIdleAutoDefend` and `StartSecureOrder` used global `m_DefendDeepness` instead of the team's synchronized value | `UnitOrders.cpp` | Use `vrv::orders::TeamValue(team/Team, 17, m_DefendDeepness)`. | `Test-MpiRules`; DefenseTests 1,697. |
| 14 | AutoBuild opening-scavenger pending flags were shared globals across all human teams in MPI | `UnitOrders.h`/`.cpp` (`m_AutoScavPendingSpawn`, `m_LastAutoScavTurn`) | Per-team arrays indexed by team; reset all teams in `ResetTail`; AddObject/AutoBuildStep use the owning team. No save-layout change. | Build + `Test-MpiRules`. |
| 15 | Auto Pod toggle message/log used global PodSeconds instead of team value | `UnitOrders.cpp` `ToggleAutoPods` | Read `TeamValue(team,2,...)`. | Build. |
| 16 | Network Killfeed hid attacker craft/weapon/reticle evidence and pruned those controls from its HUD | `KillfeedHost.cpp` (`OnShot`/`OnOrdnance`/`OnDamage`/`OnKill`/`BuildHud`/`Render`) | Collect shared world-0 attribution in network; use it for eligible local death/bailout rows with `AtSource` fallback; keep full HUD controls; keep `Eligible` local-death visibility boundary. | `KillfeedTests` 8,102 ×2; `KillfeedHostTests` 30,041 ×2; native assets 47. |
| 17 | MPI Constructor `Build Empty Scout` row was suppressed by `IsNetworkOn()` | `UnitOrders.cpp` (`ConstructorScoutListed`, `UpdateCommandPanel`, `EscapeCommand`, `StartConstructorScout`) | Expose row in MPI when tactical input is available and the Constructor's native build list carries Empty Scout; run the native Build placement UI path; refuse local-only direct fallback in MPI instead of desyncing. | `CommandUiTests` (2,106 checks, debug/release via `Test-MpiRules`). |
| 18 | `Test-Preferences.ps1` and `Test-HuntDestroyReceipt.ps1` failed to compile on current tree | test fixtures only | Add `vrv::portable::Update` and `ConstructorScoutListed` stubs; add current `WorldObjectIndex`/`HostPolicy` includes and 4-arg `SendForRepair`; update stale Hunt Destroy expectations to current production repair behavior. | `Test-Preferences` 512 ×2 PASS; `Test-HuntDestroyReceipt` TAP 1/1 PASS. |

## Regression and verification run on the current tree

Obligation-by-obligation backing (root-cause research, alternative evaluation,
behavioral verification logs and refinement history) is in
[MPI_AUDIT_EVIDENCE.md](MPI_AUDIT_EVIDENCE.md), with raw logs under
`docs/evidence/MPI-AUDIT-20261220/`.

| Command | Result |
|---|---|
| `pwsh -NoProfile -File tools/Test-Hunt.ps1` | PASS, 291 checks (debug + release) |
| `pwsh -NoProfile -File tools/Test-PilotRetreat.ps1` | PASS, 175 checks + red/wrong-sign controls |
| `pwsh -NoProfile -File tools/Test-MpiRules.ps1` | PASS, 110 checks; Command UI 2,106; Strategy factory 8×2 |
| `pwsh -NoProfile -File tools/Test-ClassicWrecks.ps1` | PASS, 27,939 checks |
| `pwsh -NoProfile -File tools/Test-SatelliteOrders.ps1` | PASS, 81 checks (debug + release) |
| `pwsh -NoProfile -File tools/Test-SatelliteRts.ps1` | PASS, 243 + 26 + 120 + 54 + 676 + 809 + 58 + 81 checks |
| `pwsh -NoProfile -File tools/Test-Defense.ps1` | PASS, 1,697 checks |
| `pwsh -NoProfile -File tools/Test-Automation.ps1` | PASS: Automation 166, TeamColor 18×2, Targeting 52, BaseLayout 425, PlayerRestore 15, FreeServicePods 46, ArmoryScouts 185, Pocket 77, Scrap 57, Untouchable 61 |
| `pwsh -NoProfile -File tools/Test-Scavenger.ps1` | PASS, 56 checks |
| `pwsh -NoProfile -File tools/Test-GroupOrders.ps1` | PASS, 118 checks |
| `pwsh -NoProfile -File tools/Test-Boarding.ps1` | PASS: production Strategy and mpinstant boarding callbacks keep mutations in world zero |
| `pwsh -NoProfile -File tools/Test-CamPodWatch.ps1` | PASS, 21 checks ×2 |
| `pwsh -NoProfile -File tools/Test-Killfeed.ps1` | PASS: 31×2 native palette/image, 8,102×2 event/attribution/HUD, 30,041×2 host, 47 native DDS icons |
| `pwsh -NoProfile -File tools/Test-Preferences.ps1` | PASS, 512 checks ×2 (compile failure fixed) |
| `pwsh -NoProfile -File tools/Test-HuntDestroyReceipt.ps1` | PASS, TAP ok 1/1 (compile and stale-expectation failure fixed) |
| `pwsh -NoProfile -File tools/Test-SaveShape.ps1` | PASS, 50 save records keep their size |
| `pwsh -NoProfile -File tools/Test-SaveCompatibility.ps1` | PASS, 6 legacy WorldRules save checks |
| `pwsh -NoProfile -File tools/Test-MpiPreset.ps1` | PASS, 1,001 IA/MPI preset checks |
| `pwsh -NoProfile -File tools/Test-HostPolicy.ps1` | PASS, 1,453 checks ×2 |
| `BZCC_DIR=<BZ2R> build.cmd native Strategy02` | PASS (exit 0); pre-build native ABI/test guards passed; `build/native/Strategy02.dll` rebuilt 2026-12-20 17:25 local, 8,311,808 bytes, sha256 `c8f6a5be902925888930afa002e121279ee2015bc6781d262c14f7213a22108b`, buildId `0.5.2+native.ae3d8229fc2f-dirty.20261220T152149Z` (log `build/native-audit3.log`; manifest 6 modules) |

## Remaining live-only work (not paper gaps)

These are verification obligations that need a real game/two-machine session;
they are not unresolved in-scope static feature gaps:

1. **No live two-machine acceptance.** `MPI_VERIFIED` remains UNVERIFIED; the
   audit does not prove absence of engine-level desync, JOIN/resync behavior,
   or engine-ordered callback differences.
2. **Live join matrix.** Joining during active Hunt/Defend/Secure/Heal/drivable
   jobs, during an APC squad release, during an AutoBuild opening, or inside
   AutoDeploy's two-turn pending window should be exercised live.
3. **MP late-loading.** The projection/preload path is statically checked, but
   a full match with every race/drivable craft/bomb/effect should be observed
   in the game log for `UHOH: MP late-loading`.
4. **Same-team editing.** Two human players sharing a command team may race
   menu revisions (`appliedRevision[team]` has one slot per team); host
   authority and team ownership are enforced, but simultaneous edits should be
   policy-checked if observed live.
5. **Presentation vs simulation.** Team colors, HUD, local LOD gate, radio,
   camera/pod views and overlays are local presentation; they do not
   participate in world-0 simulation decisions, but local visual differences
   are expected in a network game.

## Bottom line

The in-scope VRV MPI feature matrix is closed on paper: every row is WORKS
with static or executed component coverage, and the only non-MPI items are the
explicit exclusions above (BZ2 external assets, global network kill visibility,
third-party all-slots-full Constructor fallback, Experimental IA-only settings,
editor/portable-map tooling, the legacy `mpinstant.dll`, and non-Strategy mission
DLLs). The defects found in this pass
were deterministic-order ties, per-team-state leaks, network Killfeed
attribution, MPI Constructor Scout row enablement and two stale test fixtures;
all are fixed and covered by the listed tests. Native `Strategy02.dll` builds
with all pre-build guards. This remains a paper/offline audit, not a live
multiplayer certification: two-machine play, joins, resyncs and performance
remain UNVERIFIED until an authorized live run.
