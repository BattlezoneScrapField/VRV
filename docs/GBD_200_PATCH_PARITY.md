# GBD 2.0.185 -> 2.0.200 Patch Notes Parity in VRV

Working audit of the BZCC community beta changes from public **2.0.185** through **2.0.200**. The [developer's Steam announcement and follow-up posts](https://steamcommunity.com/app/624970/discussions/0/4756451748408853019/) cover the public beta. The [versioned changelog](https://github.com/BattlezoneScrapField/BZCC-Patch-Notes/blob/16701845e13298d6cb7aee69074856a4f6bc676d/README.md) records 589 entries across 26 builds and links to the asset, ODF, and Lua notes. The rows below cover the portions investigated so far. Full entry-by-entry applicability and gameplay verification remain open.

The pinned release comparison identifies changed files. It does not provide their replacement contents. Use it alongside the [ODF interface changes](https://github.com/BattlezoneScrapField/BZCC-Patch-Notes/blob/16701845e13298d6cb7aee69074856a4f6bc676d/patch_notes_odf.md), [Lua interface changes](https://github.com/BattlezoneScrapField/BZCC-Patch-Notes/blob/16701845e13298d6cb7aee69074856a4f6bc676d/patch_notes_lua.md), and [changed file inventory](https://github.com/BattlezoneScrapField/BZCC-Patch-Notes/blob/16701845e13298d6cb7aee69074856a4f6bc676d/patch_notes_files.md).

## 1. Implemented in VRV Mission DLLs

| 2.0.200 Item | VRV Implementation |
| --- | --- |
| MPI custom-faction starting ships & pathless spawning around CPU Recycler | `vrv/src/mpinstant/MPInstant.cpp` resolves faction ODFs and places mobile start units around the recycler. Authored gun tower sites are still used for static defenses. VRV's Strategy02 MPI route already has a pathless, variant-aware set in `vrv/src/shared/CpuDirector.cpp`. |
| MPI / Instant Action wider starting ship spacing (preventing Turrets blocking Recycler deploy) | `vrv/src/mpinstant/MPInstant.cpp` (`70..110 m` turrets, `55..105 m` craft), `vrv/src/instant/InstantMission.cpp` (`SetupHumanForce` `30..65 m`) |
| MPI / Instant Action Siege (`AIPTypeS`) & Anti-Assault (`AIPTypeA`) stalling before CommBunker | `vrv/src/mpinstant/MPInstant.cpp`, `vrv/src/shared/CpuDirector.cpp` (only latch state when `SetPlan` succeeds, never on `PLAN_BLOCKED`) |
| Instant Action & MPI Late Game AIP (`AIPTypeL`) never triggering | `vrv/src/mpinstant/MPInstant.cpp` and `vrv/src/shared/CpuDirector.cpp` persist the artillery/bomber trigger and retry once each CPU can leave the early AIP. Active siege takes precedence. |
| View camera stuck in Satellite view when pilot dies while logged in | `vrv/src/instant/InstantMission.cpp` (`PlayerDied`), `vrv/src/strategy/VRVStrat.cpp` (`DeadObject`) exit active Satellite view via `vrv::satrts::ExitSatellite()` |
| DeathMatch counting Gun Towers as empty ships (CTF:FlagFort wall deletion) | `vrv/src/deathmatch/deathmatch01.cpp` (excludes `CLASS_TURRET` from `m_LastPlayerCraftHandle`) |
| DeathMatch Rabbit spam on hop-out or single Rabbit | `vrv/src/deathmatch/deathmatch01.cpp` |
| DeathMatch negative score from Team 0 objects in Rabbit mode | `vrv/src/deathmatch/deathmatch01.cpp` (`DeadTeam == 0` guard moved before Rabbit scoring) |
| DeathMatch 1-shot kill mode not triggering on sniped AI bot ships | `vrv/src/deathmatch/deathmatch01.cpp` (`m_WeenieMode` path) |
| DeathMatch Craft Only mode not killing AI bot pilots | `vrv/src/deathmatch/deathmatch01.cpp` (`m_ShipOnlyMode` path) |
| CTF Flag Carrier staying highlighted after snipe / hop-out | `vrv/src/deathmatch/deathmatch01.cpp` |
| StrategyCTF FFA alliances, spawnpoint TRN `[DLL]` ranges, TPS timers (`5*TPS`, `30*TPS`), local player tug notice and scoring | `vrv/src/stratctf/stratctf.cpp` reads the engine-resolved terrain file and recognizes a surviving FFA alliance across all team slots. The ranges stay outside the serialized fields. StrategyCTF shares Strategy's scrap-cost, ejection and spawn-kill rules and applies the goal-destruction penalty to the neutral goal. |
| Strategy and Deathmatch TRN `[DLL]` spawnpoint distance calibration (`FriendlySpawnpointMaxAllyRange`, `FriendlySpawnpointMinEnemyRange`, `RandomSpawnpointMinEnemyRange`) | The Strategy, StrategyCTF and Deathmatch DLLs share the range reader in `vrv/src/shared/MapUtils.h`. Stock 2.0.185 ST:Rock omits the section. It now gets the later 100/150/150 m defaults observed in the 2.0.206.10 TRN, and explicit map settings override them. |
| Preload Factory Dropoff & Flag Stands (`ibdrop`/`fbdrop`/`ebdrop`/`cbdrop`/`ioflag01`/`foflag01`) | `vrv/src/shared/WorkshopBootstrap.cpp` (`PreloadLocalObjects`) |

## 2. Implemented in VRV Runtime Data Projection (`RuntimeData.h` + `WorkshopBootstrap.cpp`)

Deterministic, idempotent runtime projection (applied cleanly across IA and MPI without touching stock installs):

- `rktbomb_a.odf`: `damageValue(S) = 80` -> `800` (Assault Rocket Bomb stasis shield damage typo).
- `gbolt_a.odf`: `"Lighting"` -> `"Lightning"` (Assault Lightning weapon name typo).
- `apwrck.odf`: adds missing `requireText1 = "Build Armory"`.
- `fbrecy.odf`: corrects `[GameObjectClass] provideNeme4` and preserves an existing `provideName4`.
- `ivturr.odf`: adds `subAttackClass = "ADS"` (matching Scion Turret range behavior).
- `fvcons.odf`: adds missing `stepSound = "conswalk.wav"`.
- `ibrecy.odf`: adds missing `deployedMsg = "ivrecydeploy.wav"`.
- `ibgtoww1.odf`: adds `[CraftClass] CanBailout = false`, following the regular gun tower's stock definition. An explicit craft setting takes precedence.
- `gpummel_c.odf`: fixes `[Flash] renderCount = 6` -> `2`.
- `flame.odf`: closes the missing quote on `[OrdnanceClass] renderName`.
- `bznopause_game.cfg` (`ProjectNoPauseGame`): adds `"NOSELECTION"` style to `RecentChat` for MP Escape menu chat readability.
- `bzescape_load.cfg` (`ProjectEscapeLoad`): adds `"OUTLINE"` style to `Delete` button to match Escape Load buttons.
- Editor object list (`ProjectEditorObjects`): fixes `"Fury_Archer"` -> `"Fury_MissileTank"`.

## 3. Already Present in VRV Prior to T-1022

- **Max FOV >= 135**: `VrvPreferences.h` already supports `options.graphics.defaultfov` in `30..150` (default `90`).
- **Instant Action startup taunts**: `InstantMission.cpp` already initializes `m_LastTauntPrintedAt = -2000`.
- **Service Trucks not trying to refill Gun Tower ammo**: `HealAll.cpp` already excludes `CLASS_TURRET` from ammo service.
- **Scavenger / Constructor mid-deploy safety**: `UnitOrders.cpp` / `ScavengerOrders` / `AiDispatch.cpp` already guard deploying states and preserve base construction.
- **High-DPI cursor scaling & Satellite RTS controls / Exit**: `HudCursor.cpp` and `SatelliteRtsHost.cpp` already provide scaled cursors and clean Satellite enter/exit/command panel workflows.
- **Terrain & rendering performance**: VRV's rendering and combat visual optimizations (`CombatBatch.h`, `CombatVisualsHost.h`, `MeshSurface.h`, `EngineCrosshairSharp.h`, `EngineEvents.h`) address render-path bottlenecks directly on 2.0.185.

## 4. Engine and Stock-Asset Follow-up

These areas require separate investigation against the public 2.0.185 engine, its mod interfaces, or the matching stock assets:
- Steam Workshop Uploader tool changes (`.material` allowlist, visibility flags, two-stage GOG/Steam mod downloader).
- New engine ODF class labels (`TurretTankT`, `minelayerT`), new engine particle render types (`draw_billboard`), new LuaMission C++ API bindings, new engine CLI switches (`/modid`, `/disablemipmaps`, `/loclogging`, `/positionmultonload`), and internal engine renderer/network/FBX-loader bugfixes.
- Stock campaign mission scripts/maps (`ISDF05`, `ISDF08`, `ISDF10`, `ISDF11`, `ISDF14`, `Scion06`, `Scion07`, `Demo`) and stock binary `.msh`/`.tga`/localization tables.

Two already-correct values in the inspected 2.0.185 installation are the Lancer's `provideCount = 4` for four entries and the ISDF/Scion satchel packs' `shotDelay` in `[SatchelPackClass]`. The Stasis vehicle already names the dust effect, so the ODF reference alone does not explain the missing dust. Validate the loaded models before editing the emitter.

The Mods and Single Player/Instant Action debrief backgrounds still lack the stock `BackStarField.tga` argument. Both the public assets and the optional BZ1 UI copies need coverage. The 2.0.200 change log also calls out AIP targeting and build/deploy state checks, and the MP scoreboard toggle across Escape. Verify each against the corresponding 2.0.185 code or asset before recording parity.

## 5. Verification to Date

- `Test-RuntimeData.ps1`: four generations at 5,696 native checks each and 1,630 generator checks. The same fixture fails at the wall gun tower section assertion with the earlier projection.
- `Test-MpiRules.ps1`: actual mission methods cover scrap-cost scoring, neutral goal scoring, mobile MPI starting force placement, deferred late AIPs, and FFA alliance win detection.
- A standalone x86 probe exercised the actual StrategyCTF terrain settings method with no terrain filename, omitted keys, a custom terrain file, and a reload preserving saved respawn altitude.
- The x86 GBD mission fixture now checks ST:Rock defaults, individual authored overrides and a similarly named custom map. The fixture fails the first two checks on the preimage. All three mission translation units compile against the public 2.0.185 SDK with the release compatibility flags.
