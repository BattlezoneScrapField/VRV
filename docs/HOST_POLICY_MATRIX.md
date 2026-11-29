# T-572 host-policy feature matrix (SRC-497)

Generated from `vrv/src/shared/HostPolicy.h` (`Features[]`), the authoritative catalogue.
Wiring status is derived from carrier reads in `vrv/src` outside the header definition.

## Switch classification

| id | label | scope | carrier bit | named producer/consumer | wiring |
| --- | --- | --- | --- | --- | --- |
| jet | Craft jet | Gameplay | Bit(Jet) | UnitOrders.cpp/EngineJet.h | WIRED (T-1025) |
| shields | Craft shields | Gameplay | Bit(Shields) | UnitOrders.cpp/ShieldCore.h | WIRED (T-1025) |
| orders | VRV tactical commands | Gameplay | Bit(TacticalOrders) | UnitOrders.cpp | WIRED (T-1025) |
| autobuild | Automatic production | Gameplay | Bit(AutoBuild) | UnitOrders.cpp | WIRED (T-1025) |
| autopods | Automatic repair pods | Gameplay | Bit(AutoPods) | UnitOrders.cpp | WIRED (T-1025) |
| repair | Automatic repair trips | Gameplay | Bit(AutoRepair) | UnitOrders.cpp/HuntTactics.cpp/UnitDefense.cpp | WIRED (T-1025) |
| cpu | VRV computer tactics | Gameplay | Bit(CpuTactics) | CpuDirector.cpp/CpuTactics.h | WIRED (T-1025) |
| aces | Hover aces | Gameplay | Bit(HoverAces) | CpuDirector.cpp/HoverAces.cpp/NativeHover.h | WIRED (T-1025) |
| wrecks | VRV wreck motion | Gameplay | Bit(Wrecks) | ClassicWrecks.cpp | WIRED (T-1025) |
| satorders | Satellite order queues | Gameplay | Bit(SatelliteOrders) | UnitOrders.cpp/SatelliteRtsHost.cpp | WIRED (T-1025) |
| descent | Pilot descent correction | Gameplay | Bit(PilotDescent) | DllBase.cpp/PilotFallingPhysics.h | WIRED (T-1025) |
| hitmarkers | Hitmarkers | Presentation | Bit(Hitmarkers) | HitmarkerHost.cpp | WIRED (T-1025) |
| hitsounds | Hit sounds | Presentation | Bit(HitSounds) | HitmarkerHost.cpp | WIRED (T-1025) |
| announcer | Announcer | Presentation | Bit(Announcer) | AnnouncerHost.cpp | WIRED (T-1025) |
| killfeed | Killfeed | Presentation | Bit(Killfeed) | KillfeedHost.cpp | WIRED (T-1025) |
| targethud | VRV target information | Presentation | Bit(TargetHud) | UnitOrders.cpp/TargetHud.h | WIRED (T-1025) |
| screenfx | VRV screen effects | Presentation | Bit(ScreenEffects) | UnitOrders.cpp/DamageDirectionHost.cpp | WIRED (T-1025) |
| jetfx | VRV jet effects | Presentation | Bit(JetEffects) | UnitOrders.cpp | WIRED (T-1025) |
| shieldfx | Shield effects | Presentation | Bit(ShieldEffects) | UnitOrders.cpp | WIRED (T-1025) |
| wreckaudio | VRV wreck audio | Presentation | Bit(WreckAudio) | ClassicWrecks.cpp | WIRED (T-1025) |
| camera | Camera and input preferences | Local | — | GamePrefs.h/SatelliteViewSettings.h | N/A (non-bit classification) |
| theme | Themes and crosshairs | Local | — | GamePrefs.h/CrosshairHost.cpp | N/A (non-bit classification) |
| audiofiles | Local sound packs | Local | — | Extras.h/Prepare-LocalCombatSounds.ps1 | N/A (non-bit classification) |
| graphics | Graphics and native audio | Local | — | VrvPreferences.h/ClassicAudioHost.h | N/A (non-bit classification) |
| nativeabi | Native callback ABI guards | Required | — | EngineCommandInput.h/EngineEvents.h | N/A (non-bit classification) |
| transport | Shared command transport | Required | — | EngineOrderStream.h/NativeOrderStream.h | N/A (non-bit classification) |
| prediction | Prediction and snapshot integrity | Required | — | EngineJet.h/EngineWorldMotion.h | N/A (non-bit classification) |
| saveformat | Save and join compatibility | Required | — | UnitOrders.cpp/MapCompatibility.h | N/A (non-bit classification) |
| assets | VSR unit and weapon assets | AssetBaseline | — | WorkshopBootstrap.cpp/Get-PackageData.ps1 | N/A (non-bit classification) |
| laser | Laser launcher asset integration | AssetBaseline | — | EngineLaserRocket.h/ibarmo.odf | N/A (non-bit classification) |
| facing | Automatic building facing | Deferred | — | T-569 | N/A (non-bit classification) |
| snipehop | Complete native snipe-hop | Deferred | — | T-574 | N/A (non-bit classification) |
| pilotfps | Native pilot steering transport | Required | — | EnginePilotSteer.h | N/A (non-bit classification) |
| radar | Cockpit radar density and airborne line | Local | — | GamePrefs.h/EngineRadarGrid.h | N/A (non-bit classification) |
| campod | Camera pod view of allied players | Local | — | CamPodWatch.h | N/A (non-bit classification) |

## Meaning of scope

- **Gameplay / Presentation:** bit-bearing switches; host-authoritative only once the launch adapter publishes the carrier and each named consumer reads it.
- **Local:** per-player preferences, never synchronized; no carrier bit.
- **Required:** prerequisites always enforced, not user-toggleable.
- **AssetBaseline:** content parity prerequisites (VRV/VSR assets).
- **Deferred:** requested but not scheduled in this audit.

## Current authority status

- Runtime consumers read `vrv::hostpolicy::SessionEffective(...)`. `PrepareHostPolicy` reads the `VRVHP1` carrier from `network.session.svar15`. `UnitOrders::TransferExtendedRules` restores the saved policy on load and MPI late join from `HNTZ` and `HNU1` saves. The native lobby publisher and paired acceptance are tracked by T-979.
- Explicitly excluded from MPI (IA-only by policy): Death Ragdoll (`WorkshopBootstrap.cpp`, `DeathRagdollHost.h`) and VRV Tactical Radar (`AvionicsHost.cpp`).
- `HostPolicyMenu.h` remains decoupled pending a native lobby UI backend.

## Acceptance still owed (separate Work)

- Paired two-client physical MPI launch acceptance (`T-979`): live lobby role and launch-state capture plus receive-side carrier authority proof across two BZCC processes (`Start-MpiPair.ps1` / `SbieSvc` operator step).
