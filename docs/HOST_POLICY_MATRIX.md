# T-572 host-policy feature matrix (SRC-497)

Generated from `vrv/src/shared/HostPolicy.h` (`Features[]`), the authoritative catalogue.
Wiring status is derived from carrier reads in `vrv/src` outside the header definition.

## Switch classification

| id | label | scope | carrier bit | named producer/consumer | wiring |
| --- | --- | --- | --- | --- | --- |
| jet | Craft jet | Gameplay | Bit(Jet) | UnitOrders.cpp/EngineJet.h | UNWIRED |
| shields | Craft shields | Gameplay | Bit(Shields) | UnitOrders.cpp/ShieldCore.h | UNWIRED |
| orders | VRV tactical commands | Gameplay | Bit(TacticalOrders) | UnitOrders.cpp | UNWIRED |
| autobuild | Automatic production | Gameplay | Bit(AutoBuild) | UnitOrders.cpp | UNWIRED |
| autopods | Automatic repair pods | Gameplay | Bit(AutoPods) | UnitOrders.cpp | UNWIRED |
| repair | Automatic repair trips | Gameplay | Bit(AutoRepair) | UnitOrders.cpp/HuntTactics.cpp/UnitDefense.cpp | UNWIRED |
| cpu | VRV computer tactics | Gameplay | Bit(CpuTactics) | CpuDirector.cpp/CpuTactics.h | UNWIRED |
| aces | Hover aces | Gameplay | Bit(HoverAces) | UnitOrders.cpp/NativeHover.h | UNWIRED |
| wrecks | VRV wreck motion | Gameplay | Bit(Wrecks) | ClassicWrecks.cpp | UNWIRED |
| satorders | Satellite order queues | Gameplay | Bit(SatelliteOrders) | UnitOrders.cpp/SatelliteRtsHost.cpp | UNWIRED |
| descent | Pilot descent correction | Gameplay | Bit(PilotDescent) | PilotFallingPhysics.h | UNWIRED |
| hitmarkers | Hitmarkers | Presentation | Bit(Hitmarkers) | HitmarkerHost.cpp | UNWIRED |
| hitsounds | Hit sounds | Presentation | Bit(HitSounds) | HitmarkerHost.cpp | UNWIRED |
| announcer | Announcer | Presentation | Bit(Announcer) | AnnouncerHost.cpp | UNWIRED |
| killfeed | Killfeed | Presentation | Bit(Killfeed) | KillfeedHost.cpp | UNWIRED |
| targethud | VRV target information | Presentation | Bit(TargetHud) | UnitOrders.cpp/TargetHud.h | UNWIRED |
| screenfx | VRV screen effects | Presentation | Bit(ScreenEffects) | UnitOrders.cpp | UNWIRED |
| jetfx | VRV jet effects | Presentation | Bit(JetEffects) | UnitOrders.cpp | UNWIRED |
| shieldfx | Shield effects | Presentation | Bit(ShieldEffects) | UnitOrders.cpp | UNWIRED |
| wreckaudio | VRV wreck audio | Presentation | Bit(WreckAudio) | ClassicWrecks.cpp | UNWIRED |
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

- Foundation gates PASS: `Test-HostPolicy.ps1` (985 checks), `Test-EngineHostCommands.ps1` (663 checks).
- No source consumer reads the `VRVHP1` carrier; `HostPolicyMenu.h` awaits a native backend; no launch adapter is wired.
- Therefore no switch is advertised as host-enforced yet. All 20 bit-bearing switches remain UNWIRED at their producers/consumers.
- Closing the audit with this matrix does NOT claim any gameplay switch is implemented, synchronized or accepted.

## Acceptance still owed (separate Work)

- Wire each bit-bearing switch into its named producer/consumer with red/green authority tests.
- Paired two-client MPI acceptance: lobby role and launch-state capture plus receive-side carrier authority proof. `Start-MpiPair.ps1 -CheckOnly` currently fails (candidate overlays removed) and `SbieSvc` is stopped; this is an operator/physical step.
