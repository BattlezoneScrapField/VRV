# VSR behavior spec

What the VSR mission DLLs do, described in plain words so VRV can implement it
independently (see `PROVENANCE.md`). Each entry names the public source it
comes from. Paths are relative to the VSR workshop item `1325933293`:

- `NV`  = `VSR Documents/Developer Notes/vsr-netvars.txt`
- `CL`  = `VSR Documents/Developer Notes/VSR Changelog - GBD 5.1.txt`
- `MI`  = `VSR Documents/VSR Map Info/` (several files, named per entry)
- `SH`  = `VSR/Config/Shell/bzshell_multi_VSR*.cfg` (shell option pages)
- `V6`  = `VSR Documents/Old Documents/VSR 6.0 Changes (1.3).txt`
- `BC`  = `VSR Documents/VSR changes since BZCC.txt`
- `HM`  = `VSR/Config/Shell/bzshell_multi_help_vsrmodes.txt`
- `F1`  = `VSR Documents/Feared_1_Comments.txt` (release notes of the BZCC versions)
- `CA`  = Cerberi asset pack `2814914461/Cerberi/Units/cvdcar/` (the comments
  in the Demon and drone ODFs describe each `[CarrierClass]` / `[DroneClass]` value)

Status: `todo`, `wip` (implemented, not yet seen in a played game), `done`
(implemented and tested in game), `stock` (the 1.3 code already behaves this
way), `data` (VSR's data files do it; nothing for the DLL).

VRV owner request, 2026-10-26 (independent of VSR): a Thug without its own
recycler/factory uses a living allied commander's base for turret Defend.
An owned base remains preferred. Medics can escort and repair allied combat
craft in both directions, with allied emergency base calls using the same
thresholds as owned buildings. Idle baseless medics return to an allied
recycler. Existing medic modes, manual orders and hostile-target exclusions
still apply. Status: wip; automated decisions and paired gameplay are separate.

## 1. Network variables read by Strategy02

VSR keeps the stock 1.3 meaning of ivar0-34 (`NV`) and adds the ones below.
The shell pages (`SH`) write them; the map `.inf` files give defaults (`MI`
"Map inf vars.txt").

| Var | Meaning | Status |
|---|---|---|
| ivar12 | In ST: 1 turns on MPI mode (humans against CPU teams on a strat map) | wip (Instant Action, Strategy02 teamplay and FFA MPI) |
| ivar13, ivar96-104 | Race letter (ASCII) of CPU team 1 and CPU teams 2-10 | wip (Strategy02 MPI) |
| ivar16 | Sniper: 2 = off, 0 = sniper rifle at start only, 1 = respawn with sniper | wip (Strategy02; shell values checked in `SH`) |
| ivar23, ivar60, ivar67-80 | FFA alliances: which team each team is allied with by default | stock (in the public 1.3.7.2 Strategy02); in teamplay MPI ivar23 is the human scrap cheat |
| ivar25 | Strat: minutes of recycler invulnerability | stock |
| ivar35-49 | Default team for player slots 1-15 | shell/engine (team assignment in the lobby; nothing for the DLL) |
| ivar50 | Player friendly fire (damage from human teammates) on/off, separate from ivar32 for AI | wip (with ivar32 on and ivar50 = 0, damage from a human player to their own or an allied team is cancelled) |
| ivar53 | ST game type: 0 = normal, 4 = ST Capture | wip |
| ivar54 | ST Capture: seconds to capture a point (30-120) | wip |
| ivar55 | `MI`: "When an ALLIED pilot gets into an EMPTY ALLIED ship, the TEAM of the ship DOES NOT CHANGE to the PILOT'S team" (default 0) | wip (VRV reading: 0 keeps the 1.3 rule that an allied AI pilot joins the ship's team; any other value lets the ship go over to the pilot's team; a human player always takes the ship) |
| ivar81-95 | FFA: per-team commander (0) or thug (1); team 1 = ivar81 | stock (in the public 1.3.7.2 Strategy02) |
| ivar117 | Starting loose scrap: 0 = on, 1 = off | wip (STBarrenvsr: 48 of 48 pieces removed) |
| ivar118 | > 0: players and starting units spawn facing the map center | wip (facing; the symmetric formation is section 3) |
| ivar119 | Restore player on rejoin: 0 = off, 1 = by name, 2 = by slot | wip (section 3) |
| ivar120 | Seconds of invulnerability for respawned pilots and new empty ships | wip (pilots until they enter a ship or fire; empty ships until someone gets in) |
| ivar121 | `F1`, `SH` "MorphTankAutoDeployType": VSR's automatic morph command for newly built morph tanks (0 none, 1 morphed, 2 unmorphed, 3 unlocked) | retired in VRV; listed only as VSR reference, not an active VRV setting |
| ivar127 | VSR mode chosen in the shell: 0 Standard, 1 Plus, 2 Experimental, 3 Stock | shell (the mode buttons set the recycler and starting list; the DLL only follows them) |
| svar3 | MPI AIP base name (VSR uses `VSR_`) | wip |
| svar11 | Name of team group 3 (CPU teams 11-15), e.g. "Bots" | shell (team group names are shown by the lobby) |
| svar12 | Base ODF of CPU recyclers (default `ivrecycpu`); first letter is the race | wip |
| civar5 | Per-player DLL logging switch | VRV keeps its own `VRV.log` always on (nothing to switch) |

## 2. Game modes

### 2.1 ST (team strategy) — `stock`
The 1.3 Strategy02 behavior: commanders and thugs per team, recycler start,
starting force from svar6, kill/time limits, recycler protection (ivar25).

### 2.2 MPI on strat maps — `wip` (`NV` ivar12, `MI` "Game Mode Map Paths.txt", "IA Path Instructions.txt", `CL`)
- Turned on by ivar12 = 1 on a strat map. The shell's "MPI Mode" button sets
  ivar12 = 1, locks teamplay, caps players at 5, names team 2 "Team Computer",
  svar3 = `VSR_`, svar12 = `ivrecycpu`.
- Humans play on team group 1 starting at `Player_1`. Up to 10 CPU teams,
  the first on team 6 (older notes) or team 11 (`BZCC Changelog`: "AI start on
  Team 6 and go up to 15" for MPI). Each CPU team starts at `Enemy_<team>`.
- Map requirements: `Player_1`, `Enemy_11`, patrol paths `11Patrol1..3`,
  minelayer paths `11MLay1..3`, stage points `stage1..stage3` (up to 32).
- CPU race per team from ivar13 / ivar96-104; available races are the ones
  for which `<race><svar12 without first letter>.odf` exists.
- AIP file chosen from svar3 + CPU race + human race + stage, like stock
  MPInstant (`NV` svar3), and moved from stage 0 to the next stage after
  ivar26 seconds (default 180). `F1`: each computer team has its own plan
  files (team 11 uses the files of plan 6, team 12 of plan 7, ...).
- Units of human team group 2 (teams 6-10) are never handed to the computer's
  idle dispatcher (`F1`).
- `F1`: FFA MPI warns the players when the map has too few spawn points left
  for the computers. VRV: any MPI game says how many computers were placed
  when the map had no room for all of them.
- Public reference implementation of MPI: `src/mpinstant/StratInstant.cpp`
  and `MPInstant.cpp` (1.3 public source). VRV hosts that computer logic in
  `shared/CpuDirector.cpp`; Instant.dll plays it single player on every
  wrapped strat map, Strategy02 under ivar12 (command-line runs tested, menu
  and hosted playtest pending).
- MPI settings in Instant Action (`options.instant.*`): bool1 MPI rules; AI
  skill from Difficulty, AI force and scrap cheat from Computer Force, human
  units at skill 3; int5 human scrap cheat (ivar23, default 0); float1 first
  AIP switch in seconds (ivar26; 0 = 180, < 0 never). Defaults from `NV`.
  Button values must be integers (the shell aborts on `Value(0.0)`), so
  every radio button binds an `int` variable; see `src/instant/InstantMission.h`.

### 2.3 FFA strategy and FFA MPI — `wip` (`MI` "FFA Path Instructions.txt", "Map inf vars.txt", `CL` "FFA Alliance code")
- Teamplay off, up to 14-15 players, one base area per player (`Player_1..15`).
- Default alliances from ivar23/60/67-80; each team may be commander or thug
  (ivar80/81-94).
- A thug's scavengers deliver scrap, and its extractors belong, to the last
  commander it belonged to. Thug pilots switch to the first commander on the
  team after 15 seconds. `F1`: this also works in FFA MPI.
- FFA MPI: CPU teams use `Enemy_15 .. Enemy_11` placed in reverse order of the
  player paths, so the first CPU base is farthest from `Player_1`.
- VRV: FFA alliances, commanders/thugs and thug scavengers come with the
  public 1.3.7.2 Strategy02 (A11/A12 fixed). FFA MPI: ivar12 = 1 without
  teamplay puts computer #1..#5 on teams 11..15 at `Enemy_11..15` (computer
  #1 at `Enemy_11`, the farthest); humans are teams 1..10 and the FFA
  alliance settings stand. Command-line run on vsrffa3x34w: 3 computers
  placed and deployed with VSR AIPs. FFA play itself is not yet tested.

### 2.4 ST Capture — `wip` (`BC` Release 55, `MI` "Enable ST Capture.txt", "CapturePointsPerMap.txt")
- Turned on by ivar53 = 4 (shell "Capture Mode" button).
- Capture points spawn at path points `capturegoal1..16`. The object for each
  point comes from the map `.trn`: `[DLL] CaptureTarget<n> = "<odf>"`,
  optional `CaptureIsRandom = true/false`.
- Known capture objects: `VSRcap1` healing crystal, `VSRcap2` ammo regen
  mushroom, `VSRcap3` radar, `VSRcap4` scrap well, `VSRcap5` plain pillar.
- A team captures a point by holding it for ivar54 seconds and gets its perk;
  the team that holds all points wins. Place the last points in base areas.
  `F1`: ST Capture shows an objective text.
- VRV (the docs give no numbers): holding = units of only one side within 50 m
  (`.trn [DLL] CaptureRadius` overrides); a contested point stands still, an
  empty one counts back down; the captured object joins the side's commander
  team, so its own class gives the perk (supply depot, extractor...). Missing
  `CaptureTarget<n>` builds `VSRcap5` (no perk). Implemented in Strategy02;
  the points load (Death Island, 4 points), capture is not yet played.

### 2.5 Instant Action — `wip` (`F1`)
- VRV FFA skirmishes expose one computer slot per usable map base, up to
  14 computers plus the human. For maps with teamplay off (`ivar3 = 0`),
  `Player_2..15` and `Enemy_2..15` are computer bases; a team with both paths
  counts once and uses `Enemy_<team>` first. The human commands team 1 at
  `Player_1`; an old IA pilot-mode selection cannot reserve another team.
  Other strategy maps keep their `Enemy_6..15` computer layout. The map's
  generated `.inf` selects the matching Computers & Alliances page, resets
  unused races and records the capacity, which Instant.dll also enforces.
  Ice Path has `Player_2..10` and `Enemy_11..15`: 14 computer slots, rather
  than the five obtained by counting only `Enemy_` paths. This is a VRV
  extension requested by the operator; multiplayer MPI keeps its 10-CPU
  settings. If a selected AIP set supplies team plans only for teams 6..15,
  FFA teams 2..5 may use its team-6 plan after their own and generic plan
  names are tried. This is an explicit fallback template; existing plans
  for the actual team always take priority.
  Status: implemented; live menu/gameplay check pending.
- The Instant Action DLL spawns the VSR variants of vehicles instead of the
  stock ones: the player's craft and the starting units of the human side are
  the variant of the human recycler (`ivrecy_vsr` gives `ivscout_vsr`, the
  hover physics of VSR's "1.2 feel"). VRV: also with no shell settings.
- A defence or unit whose path point is missing is not built (never at 0,0,0).
- The custom dispatcher (patrol, hunt, service, idle turrets) runs in Instant
  Action too.

## 3. Spawning and players

| Behavior | Source | Status |
|---|---|---|
| Starting pilot is of the player's race in ST and DM | `CL` | wip (Strategy02, deathmatch01) |
| Recycler ODFs (vehicle and building form) may name the pilots: `[GameObjectClass] PilotRespawnWithSniper`, `PilotRespawnWithOutSniper`; used first for the starting and the respawn pilot, old logic as fallback (VSR data: `ivrecy_vsr` names `isuser` / `isuser_m`) | `CL` | wip (Strategy02, Instant) |
| Missing `<race>suser_m` / `<race>spilo` falls back to the ISDF versions so unknown races do not end the game | `CL` | wip (Strategy02, Instant, deathmatch01) |
| Starting units are placed at terrain height + 5 m so they never fall through cliffs | `CL` | wip (Strategy02 recycler and starting list, Instant, computer teams) |
| Recyclers spawn on the map's spawn point itself, not at a random place near it | `F1` | wip (Strategy02; the commander starts 20-40 m away) |
| FFA and MPI: team N's base is the map's `Player_N` path (MPI teamplay: the human side at `Player_1`); without that path the spawnpoints decide | `MI` "FFA Path Instructions.txt", "Game Mode Map Paths.txt" | wip (command-line FFA MPI on vsrffa3x34w) |
| Starting craft and recycler spawn in a fixed symmetric formation facing the map center (ivar118) | `V6`, `NV` | wip (VRV formation, the picture in `V6` is not available: recycler on the spawn point, commander 30 m ahead toward the center, teammates 15 m apart beside the commander, starting vehicles in mirrored pairs beside and behind the recycler; command-line run on STBarrenvsr) |
| Starting units inherit the recycler variant: recycler `startingVariant = "_vsr"` (or the recycler name suffix) makes `ivtank` spawn as `ivtank_vsr` when that ODF exists | `CL` | wip (Strategy02 starting list, Instant, computer recyclers and units) |
| Respawned pilots and new empty ships are invulnerable for ivar120 seconds, until the pilot enters a ship or fires; the timer stops when the player leaves | `CL`, `V6` | wip |
| Rejoining player gets back position, stats, ship and the pilot's local ammo (ivar119 by name or slot) | `CL`, `V6`, `F1` | wip (`shared/PlayerRestore.cpp`: noted once a second; a slot whose player is gone two seconds is kept; the joining player gets the old ship if it is still there, else one built as it was, with health, ammo, pilot, weapons, mask, local ammo, score, kills, deaths and the respawn protection left) |
| DM: a pilot ODF in the vehicle list is respawned as that pilot, and no empty craft is built for a player whose next vehicle is a pilot | `CL` | wip (deathmatch01) |
| Safe spawnpoint distances from the map `.trn`: `[DLL] FriendlySpawnpointMaxAllyRange` (100), `FriendlySpawnpointMinEnemyRange` (400), `RandomSpawnpointMinEnemyRange` (450), for ST and DM | `F1` | wip (Strategy02, deathmatch01; DM keeps its 1.3 defaults 100/300/150) |
| Nav beacons cannot be placed outside the map boundaries in strategy games; map size from the `.trn` `[Size]`, 4096 x 4096 when missing | `F1` | wip (a nav placed outside is moved 10 m inside the edge) |
| More than 1024 loose scrap pieces on the map: the oldest are cleaned up (max-entity crash) | `F1` | wip (checked every 10 s, brought down to 960) |
| Camera pods: bailing out of one does not change the score | `F1` | wip (any comm vehicle) |
| Sniper rifle needs a relay bunker (ISDF) / antenna mound (Scion) / Eyes of Xyr (Hadean) | `BC` 64 | data |
| No firing delay for the sniper rifle after hopping out | `BC` 68 | data (weapon ODFs) |
| Camera pods can bail out so their players can join; they are `CommVehicleH` craft that deploy into satellite view | `BC` 105, `F1` | data |

## 4. Object features driven by ODF parameters

All of these are opt-in through ODF lines, so maps and units without them
behave like stock.

| Feature | ODF interface (from `CL`) | Status |
|---|---|---|
| Portals | `BZCClasslabel = "portal"`; `[TeleportalClass]` `PortalEffectIn/Out/Vehicle`, `TeleporterChannel`, `CanEnter`, `CanExit`, `RandomDestination`, `RandomUsesChannels`, `ExitVelocity`, `ExitForwardOnly`, `ExitUsesCenter`, `ExitKickAI`, `PortalTargetRange`, `TeleportFilter` (1 ships, 2 pilots, 3 both), `ShowChannel`; label `channel_<n>`; teleports only with full ammo, then ammo = 0; `[GameObjectClass] CanTeleport`; `BZCClasslabel = "portswitch"` + `PortalChannel`; first tap = exit point, second tap = where AI ships go after exiting. `F1`: that goto is only given when the ship's own order pointed within (portal radius + 25 m) of the entrance, so an accidental trip does not override its orders | wip (`shared/Portals.cpp`; ShowChannel shows the channel as the portal's name; a traveller waits 3 s after coming out; the goto is given when the ship's order pointed at the portal or within its range + 25 m) |
| Remote satellite | `BZCClasslabel = "comm"`; Activate enters BZ1-style satellite view; animations `BZCloop`/`BZCoff`; sounds EVEN_SOUND_13/16 from `<race>event.odf` (fallback `aevent.odf`) | partial: the BZCC DLL API has no call that enters satellite view; BZCC gives satellite view to comm bunker / `CommVehicleH` classes itself (VSR's own camera pods use that, `F1`), and no shipped VSR data uses `"comm"`. VRV: wip, the loop/off animations follow the team's power and the side hears the enabled/disabled voice (`shared/WorldRules.cpp`) |
| Attached objects | `[GameObjectClass] AttachedObject1..8`, `AttachedIndependent1..8`, `AttachedOffset<n>`, `AttachedRotation<n>` (degrees), `AttachedCoordinateFire<n>` (false: several taps pick different targets in range unless the host targets something), `AttachedDeployState<n>` (-1 always, 0 undeployed, 1 deployed) | wip (`shared/Attachments.cpp`; CoordinateFire: every 2 s an independent tap with the same target as an earlier tap of its host moves to the nearest other enemy within its `engageRange`) |
| Patrols and minelayers | `BZCClasslabel = "DLLPatrolship"` / `"DLLMinelayer"` go to random `<team>Patrol<n>` / `<team>MLay<n>` paths | wip (`AiDispatch`, any team; in-game check pending) |
| Hunters | `BZCClasslabel = "DLLHuntUnit"` roams to random scrap, or random objects when no scrap is left | wip (random scrap, else the nearest enemy) |
| Perceived team | `[GameObjectClass] PerceivedTeam = 0..15` at spawn | wip |
| Recycler undeploy | building `BZCundepl<slot>` makes the base slot's building play `deploy` backwards, then become its vehicle form after `timeUndeploy` | wip (`shared/WorldRules.cpp`; the vehicle form is the building ODF with `v` for `b` as the second letter; slot numbers as `DLL_TEAM_SLOT_*`; no shipped data has a `BZCundepl` ODF) |
| Anchor ordnance | `[OrdinanceClass] BZCClasslabel = "DLLAnchor"` uses `[LeaderRoundClass] StickTime`, `[AnchorRocketClass] accelDrag`, `TeamFilter` | wip (`shared/WorldRules.cpp`: a hit craft or pilot loses accelDrag m/s of speed per second for StickTime seconds; TeamFilter bits 1 own team, 2 allies, 4 enemies, 0 all) |
| Replace on death | `[GameObjectClass] ReplaceOnDeath`, `ReplaceTeam`, `ReplaceHeight`, `ReplaceExplode` (false: replaced before it explodes; true: after its explosion and scrap) | wip (false: replaced on the turn it is destroyed and taken away before the explosion) |
| Base hull gauges | DLL publishes recycler/base hull ratios to `script.dll.base1hull..base9hull` for the base panel (`VSR/Config/In Game/vsrbasesetup.cfg`) | wip (base1-4: recycler, factory, armory, comm tower; the panel has four buttons) |
| Deploy animations | aircraft, APCs and bombers play their `deploy` animation when they deploy, and backwards when they undeploy | wip (`shared/WorldRules.cpp`) |
| Cerberi Demon carrier | section 9 | wip |

## 5. AI

| Feature | Interface (from `CL`) | Status |
|---|---|---|
| Difficulty weapon randomisation | AIP `[Start] Difficulty = 0..4`; per-unit `<odf>_config.odf` with `[EasyWeaponSlot1..5]` ... `[ExtremeWeaponSlot1..5]`, `WeaponName1..16` (weapon powerups, `ap*`; the powerup's `[WeaponPowerupClass] weaponName` is mounted), `WeaponMask1..16`, `MinWeaponMask`; lookup order odf name, `classLabel`, `baseName` | wip (`shared/AiDispatch.cpp`, computer teams; in-game check pending) |
| Units service themselves | AIP `[Start] UnitsService`; ODF `CanAIReload`, `CanAIRepair`, `AIRepairHealthRatio` (default 0.15); `_config` `AIServiceChance` (per 10 s) | wip (get repair / get reload orders) |
| Idle dispatcher | Idle turrets defend base, go to scrap fields or near an enemy base (BZ1 style); AIP `[IdleDispatcher] MaxPatrolUnits`, `MaxHuntUnits`, `MaxEscortUnits`; `_config` `AIPatrolChance`, `AIHuntChance`, `AIEscortChance` | wip (patrol on `<team>Patrol<n>`, hunt random scrap else nearest enemy, idle turrets; escort: the changelog does not say what is escorted; VRV escorts the team's newest constructor, else its recycler) |
| AI ignores flame mines while the VSR DLL runs | `V6` | done through `PerceivedTeam = 0` in VSR's flame mine ODF (`fball2c`) |
| "Smart Scouts" (better dogfighting, weapon linking) in VSR Plus | `HM` | data (`*12smartvsr` ODFs) |

## 6. Mode bundles (ivar127, `HM`)

- **Standard**: VSR balance and physics (data).
- **Plus**: Standard + Smart Scouts + undeployable recyclers + Hammer and
  Brawler rocket bombers for ISDF and Scion.
- **Experimental**: Plus + buildable portals + BZ1-style satellite from any
  location + DLL-driven recycler undeploy.
- **Stock**: map defaults back to stock 1.3 ships and recyclers.

## 7. Open questions to settle in game

- Exact CPU team numbering in MPI: settled by `CL` ("Upped max AI in MPI to 10. Now starts first AI
  on team 6 and goes up from there"): teams 6..15.
- Which perks each capture object gives and their rates.
- Thug/commander flags: `NV` says ivar81-95, "Map inf vars.txt" uses ivar80-94 for players 1-15.

## 8. Lua alongside the mission (`F1`)

"Updated DLLs to all support running a LuaMission script along side the normal
code. Note: The LuaMission script runs before the mission code." Also two Lua
bindings: `DoesPathExist(pathName)` and `ReplaceWeapons(h, newWeapons,
prevLocalAmmo, prevODF)`. Status: not ported. It would need a whole Lua
binding layer for the mission API inside every DLL, and VRV may only use
openly licensed code for it. No shipped VSR map depends on it: the only VSR
map with a script beside `strategy02.dll` (`STTemple.lua`) requires a
`Strategy` module that VSR does not ship. Maps that run `LuaMission.dll`
(Ad Memoriam) keep working, VRV leaves that DLL alone.

## 9. Cerberi Demon carrier and drones (`CA`, `F1`)

The Demon (`cvdcar`, `BZCClasslabel = "carrier"`) launches drones from its
dispenser weapons (`gvgcar` / `gvmcar` build `cvgdron` / `cvmdron`, both
`BZCClasslabel = "drone"`). `F1`: drones gather under the Demon and attack in
waves, stay near their carrier and go back to it when no targets are near,
are not selectable, give no "unit lost" voice and do not count against the
unit limit (the last three come from the drone ODF: `canSelect = 0`,
`DoBettyLost = false`, `isLimited = 0`); a drone whose Demon died is taken over
by another Demon that comes near.

`[CarrierClass]` (Demon ODF, comments in `CA`):

| Key | Meaning |
|---|---|
| `controlRange` | Drones farther than this from a carrier go dormant until a carrier comes in range. When > 0 and no enemy is within it, drones are recalled into the carrier (their ammo goes back to it). 0 = no limit |
| `defendRange` | Within this range drones go idle and defend the carrier (300) |
| `recallRange` | Within this range a recalled drone goes into the carrier (50) |
| `droneIdleTime` | Seconds a drone may idle before it is recalled (120) |
| `maxDrones` | Number of drones, if limited; drones beyond it are dormant (0 = no limit) |
| `minAttackForce` | Number of idle drones at which they launch an attack wave (8) |
| `repairRange`, `HealthRepairAmount`, `AmmoRepairAmount` | Drones within the range get that much health / ammo per second, all at once (0 = off) |

`[DroneClass]` (drone ODF): `RandomTargetRange` (a drone may pick a random
target within this range of the wave's target instead, 100), `canSwitchCarrier`
(false: a drone whose carrier died is not taken over by another, default true).

Status: wip (`shared/Carriers.cpp`, every team and mode; no game played with
a Demon yet).

## Automatic Secure Pools for new combat craft

VRV extension requested by the owner on 2026-10-27: add Secure Pools to the
new-unit job selector and make it the default, alongside the independent
Secure Pools default for new turrets. Keep Defend=0, Hunt=1 and Off=2; append
Secure Pools=3. Newly built and idle starting combat craft use their owning
team's existing Secure controller, including its tactics and coverage rules.
Factory rollout and explicit player orders retain priority. The new value
survives profiles, saves and native MPI rule replication. Support craft keep
their existing Find Pool/Heal All jobs, and the global Off choice remains.
