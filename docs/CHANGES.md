# Changes against the BZ2 1.3 public DLL source

## Port to the BZCC SDK

- Headers come from the BZCC install (`#include <ScriptUtils.h>`); include
  paths normalised to `../shared/...`; sources converted to LF.
- ODF name getters return `const char *`, matching the BZCC API
  (`GetPlayerODF`, `MisnExport::GetNextRandomVehicleODF`).
- `DLLBase` ordnance callbacks take `const char *` ODF names, matching the
  BZCC callback typedefs.
- `DLLBase` gained the BZCC-only callbacks `PreDamage`, `PostBulletInit`,
  `PostPickupPowerup` and `ChatMessageSent`. A mission subscribes by setting
  `WantPreDamage` (and so on) in its constructor; nothing is subscribed by
  default, so stock behavior and performance are unchanged.
- Build: MSVC v143, x86, static CRT (`/MT`) so players do not need a newer
  VC++ redistributable, `/fp:precise` for lockstep-safe floating point.

## Replaced template modules

- The starting-vehicles reader is VRV's own `src/shared/StartKit.{h,cpp}`
  (`StartKit::ReadList/Spawn/SpawnInFormation/Save/Load`). Same lobby
  bitmask, placement and save layout (entry count, then 64 bytes per entry).
- The template's unused multiplayer vehicle-list module is removed.

## VRV skirmish engine (Instant.dll)

- Maps without the stock `RecyclerEnemy` path run as a skirmish. FFA maps
  (`ivar3 = 0`) expose up to 14 computers at `Player_2..15` / `Enemy_2..15`,
  one base per team, with `Enemy_` preferred. Ordinary strategy maps retain
  their `Enemy_6..15` layout; multiplayer MPI retains its 10-CPU settings.
- FFA always gives the human commander team 1, so a pilot-mode choice left
  over from an old IA map cannot consume a second team needed by a computer.
- Teams 2-5 can use the selected AIP set's team-6 template when their own
  and generic plan names are missing, so additional computers can use
  their race's selected AI set instead of falling back to stock or getting
  no plan. Existing plans for the actual team retain priority.
- Generated map descriptions select a Computers & Alliances page for the
  actual base count and set `options.instant.float0` to that capacity. All
  unused races are cleared on map selection. Ice Path now exposes all 14
  available computer bases instead of just its five `Enemy_` bases.
- The first ten CPUs retain their race/alliance variables. CPUs 11-14 use
  `options.instant.int4`, `int6`, `int27`, `int31` for races and `int0..3`
  for alliance groups; skills come from the main screen's Difficulty. All
  option indices stay within the engine's 0..31 range, and all 15 side rows
  fit the teams page.
- Fixed: opening Computers & Alliances on an FFA map with 11-14 bases
  aborted the game ("'integer' argument expected (pos 1) but found type
  'floating point'" at `Row11RaceNone`). Race buttons of CPUs 11-14 were
  bound to float variables with `Value(0.0)`; the shell accepts only integer
  button values. Those races now use integer slots; the map capacity and the
  first AIP switch, which only the map `.inf` sets, moved to `float0`/`float1`.
  The unused `.inf` keys `int4` (AI scrap, now Computer Force) and `int27`
  (starting force, now Player Force) are no longer written.
- CPU save arrays now hold 14 slots. Start a new game when upgrading from
  the earlier 10-slot build; its saves use a different mission-state layout.
- The computer teams run in `shared/CpuDirector.cpp` (placement, starting
  forces, alliances, AIP choice, scrap, siege/anti-assault/late-game switches,
  defeat, load/save), so Strategy02 can reuse it for MPI. Victory when all
  hostile computers lost their recycler and factory.
- A skirmish is single player MPI and always plays by the rules of the 1.3
  MPI DLL (`MPInstant.cpp`): AI and player turret/non-turret skills, AI and
  human scrap cheats, the MPI scrap bonus per human and +10 every 2000 turns,
  the bigger MPI starting force and 60 starting scrap, the first AIP switch
  after `float1` seconds (ivar26), and the human starting force from the
  starting list (`string3`, mask from Player Force, as ivar7/svar6). The settings come
  from VRV's option pages (`options.instant.bool1` set by the map `.inf`,
  `int5`, `float1`); without them the map page's Difficulty and Computer
  Force stand in. Stock IA maps keep the 1.3 IA rules.
- The computers' recycler and starting units take the starting variant of the
  human recycler (`[GameObjectClass] startingVariant`, else the name suffix:
  `ivrecy_vsr` gives `fvrecycpu_vsr`, whose VSR AIPs build `_vsr` units).
- Until a computer's recycler has deployed, it is ordered every 5 seconds to
  deploy near where it stands: VSR AIPs load with `IdleAllCraft = true`, which
  cancels any earlier order. The starting units stand 50-120 m away so the
  base has room.
- Sniper (`int28`, as ivar16): the player's starting pilot and respawn pilot
  carry the sniper rifle (`<race>spilo`) or not (`<race>suser_m`); ISDF's when
  the race has none. A human recycler that names its pilots
  (`PilotRespawnWithSniper` / `PilotRespawnWithOutSniper`) is used first.
- Starting units are built as the variant of the human recycler: the
  player's craft (`ivscout_vsr` with `ivrecy_vsr`, VSR's hover physics), the
  human starting units and, on stock IA maps, the computer's. A skirmish started without the shell uses
  `ivrecy_vsr`.
- Alliance groups only apply with two or more computers. A lone computer, or
  computers all grouped with the human, are enemies.
- Computer bases go to spawnpoints 150 m from the human base and each other,
  then 75 m, then 40 m, before the map is declared full.
- From MPI for both rule sets: a siege is also detected at the factory when the
  recycler is gone, the siege ends only once the late plan is taken, and
  anti-assault plans wait for the siege to end. A human recycler building that
  is already on the map skips AIP 0. A missing AIP type is remembered per
  computer instead of being looked up (and logged) every turn.
- VRV's own Instant Action screen (`mod/Data/Config/Shell/bzshell_instant.cfg`,
  generated by `tools/New-InstantPages.ps1`): every setting on one large
  screen, no Extra Options pages. The game's three rows keep their variables
  and get MPI meanings in a skirmish: Difficulty is the computers' AI skill
  (Easy 1, Medium 2, Hard 3), Computer Force their force and scrap cheat
  (Small 1 .. Large 3), Player Force the human starting force from the
  starting list (Small 2 turrets, Medium + 2 scavengers, Large everything,
  VSR's ivar7 3/51/-1); the human side's units play at skill 3. Below the
  races: VSR mode (starting recycler and list), AI plan set (VSR, Boxhead
  Easy/Medium/Hard, Aegeis 4/5, stock), sniper, respawn, your scrap bonus,
  and the races and alliance groups of computers #2..#10. Without choices a
  skirmish plays VSR's plans (`vsr_`) and VSR's starting list. The older
  option pages (`bzshell_instant_xo_VRV*.cfg`) are still written but no
  longer opened.

## VSR AIP extras for computer teams (`shared/AiDispatch.cpp`)

Written from VSR's public changelog (`BEHAVIOR_SPEC.md` section 5); used by
the skirmish and MPI computer teams:

- `[Start] Difficulty = 1..4`: new units get a random weapon per hardpoint and
  a random weapon mask from `<unit>_config.odf` (found by ODF name,
  `classLabel` or `baseName`).
- `[Start] UnitsService = true`: every 10 seconds, with the unit's
  `AIServiceChance`, damaged or empty units go to get repaired or reloaded
  (`CanAIRepair`, `CanAIReload`, `AIRepairHealthRatio` in the unit ODF).
- `[IdleDispatcher] MaxPatrolUnits` / `MaxHuntUnits`: new offensive units
  patrol a `<team>Patrol<n>` path or hunt (random scrap, else the nearest
  enemy) with their `AIPatrolChance` / `AIHuntChance`.
- Turrets idle for 30 seconds move, BZ1 style, to the base, a scrap field or
  near an enemy base.
- ODF-driven, for every team and game mode: `BZCClasslabel = "DLLPatrolship"`,
  `"DLLMinelayer"`, `"DLLHuntUnit"` (patrol `<team>Patrol<n>`, lay mines on
  `<team>MLay<n>`, hunt), `PerceivedTeam`, and `ReplaceOnDeath` /
  `ReplaceTeam` / `ReplaceHeight` (the replacement is built the turn after
  the object is destroyed).
- Portals (`shared/Portals.cpp`): objects with `BZCClasslabel = "portal"`
  move ships and pilots within `PortalTargetRange` to another portal on the
  same channel (own team first, then allied or team 0), with the
  `[TeleportalClass]` options of VSR's changelog: `CanEnter`, `CanExit`,
  `RandomDestination`, `RandomUsesChannels`, `ExitVelocity`,
  `ExitForwardOnly`, `ExitUsesCenter`, `ExitKickAI`, `TeleportFilter`,
  `PortalEffectIn/Out/Vehicle`, full-ammo delay, `channel_<n>` labels,
  `portswitch` objects and `CanTeleport = false`. A traveller that just came
  out waits 3 seconds before another portal takes it.
- Attached objects (`shared/Attachments.cpp`): `AttachedObject1..8` are built
  on the host's team and kept on it every turn at `AttachedOffset<n>` /
  `AttachedRotation<n>`, shown per `AttachedDeployState<n>`, attack the
  host's target (`AttachedIndependent<n>` lets them pick their own) and go
  with the host.
- VSR's base panel gauges: `script.dll.base1hull..base4hull` follow the hull
  of the local side's recycler, factory, armory and comm tower.
- `[IdleDispatcher] MaxEscortUnits` with the unit's `AIEscortChance`: new
  offensive units escort the team's newest constructor, else its recycler.
- `ReplaceExplode = false` (the default): the replacement is built on the
  turn the object is destroyed, and the object is taken away before its
  explosion; `true` keeps the old timing.
- Portals give AI ships the goto to the second tap only when their own order
  led into the entrance (within its range + 25 m).
- Attached objects: independent taps spread over the enemies in range
  (`AttachedCoordinateFire = false`) or share one target (`true`) while the
  host targets nothing.

## VSR world rules (`shared/WorldRules.cpp`, `shared/Carriers.cpp`)

For every team and game mode of Strategy02 and Instant:

- Morph tanks of human teams get the ivar121 order as soon as they are
  built (1 morphed, 2 unmorphed, 3 unlocked).
- Aircraft, APCs and bombers play their `deploy` animation when they deploy
  and undeploy.
- More than 1024 loose scrap pieces: the oldest are removed.
- `DLLAnchor` ordnance drags what it hits (`StickTime`, `accelDrag`,
  `TeamFilter`).
- `BZCClasslabel = "comm"` objects: `BZCloop` / `BZCoff` follow the team's
  power, with the satellite enabled / disabled voice for the local side.
- `BZCundepl<n>` turns base slot n back into its vehicle form.
- Cerberi Demon carriers (`"carrier"`) and their drones (`"drone"`): idle
  drones gather under the carrier, attack in waves of `minAttackForce`, go
  home when their target is gone, are recalled after `droneIdleTime` or
  when no enemy is within `controlRange`, rest beyond `maxDrones`, get
  repaired within `repairRange`, and join another carrier of their team when
  theirs dies (`canSwitchCarrier`).

## VSR ST options in Strategy02.dll

- Sniper (ivar16, VSR values): 2 off, 0 sniper rifle on the starting pilot
  only, 1 also on respawn. A race without its own pilot ODF gets ISDF's.
- ivar50 = 0 with friendly fire on: human players do not hurt their own or
  allied teams (PreDamage).
- ivar117 = 1: the map's loose starting scrap is removed.
- ivar118 > 0: players, recyclers and starting vehicles face the map center
  (`StartKit::Spawn` takes a facing flag).
- ivar120: a respawned pilot cannot be hurt for that many seconds, until
  they get into a ship or fire (PostBulletInit). A new empty ship cannot be
  hurt for as long, until someone gets in.
- The starting and respawn pilot come from the recycler's
  `PilotRespawnWithSniper` / `PilotRespawnWithOutSniper` (vehicle or
  building form) when it names them.
- The recycler stands on the spawn point; the commander starts beside it.
  Starting vehicles take the recycler's variant (`_vsr`) and are placed 5 m
  over the terrain. With ivar118 everything faces the map center in a fixed
  formation: commander 30 m ahead of the recycler, teammates beside the
  commander, starting vehicles in mirrored pairs behind the recycler.
- ivar55 = 0 keeps the 1.3 rule (an allied AI pilot joins the empty ship's
  team); other values let the ship go over to the pilot's team.
- ivar119: a player who rejoins (1 by name, 2 by slot) gets back their ship,
  position, weapons, local ammo, score and respawn protection
  (`shared/PlayerRestore.cpp`).
- `.trn [DLL] FriendlySpawnpointMaxAllyRange`, `FriendlySpawnpointMinEnemyRange`,
  `RandomSpawnpointMinEnemyRange` tune the safe spawnpoint search (also in
  deathmatch01).
- FFA and MPI: team N's base is the map's `Player_N` path when it has one
  (the human side of a teamplay MPI game at `Player_1`).
- Nav beacons placed outside the map are moved back inside.
- Bailing out of a camera pod (comm vehicle) does not cost score.
- MPI says so when the map had no room for every computer.

## VRV AI (own feature, not from VSR)

- `tools/New-AiOverrides.ps1` (run by `install.ps1`) writes patched copies of
  the player's own installed unit ODFs into `VRV\Core\AI`, which the game
  searches before VSR and the stock data. Nothing of VSR or the stock game is
  shipped. Values come from the BZCC ODF documentation; the numbers are
  VRV's own and meant to be tuned after playtests:
  - combat craft (root class wingman, morphtank, walker, assaulttank,
    assaulthover): `canHunt = 1` (the Hunt command in the command panel);
    the plain tank/wingman/scout AI processes become `AttachWingman` (it
    hunts, strafes when hit, turns on whoever shoots it, jumps when it cannot
    hit); `RetargetOnStrafe`, `ClosestEnemyGoodEyes`,
    `SitAttackAllowCounterattack`; strafing instead of standing after a flee
    at every skill, longer strafes, more evasion (random, sight, ordnance)
    and better leading (`omegaScale`, `alphaScale`);
  - scavengers: the Hunt command, labelled "Find Pool".
- `shared/UnitOrders.cpp`: a scavenger given "Find Pool" drives to the
  nearest free scrap pool (one with no enemy near it first) and deploys on
  it; after 90 s without deploying it tries another pool, up to three.
  Scavengers ordered together each get their own pool.
- Computer teams, from AI_Unit's BZCC Stock Expansion (credit: AI_Unit; see
  `docs/IDEAS_StockExpansion.md`), on idle units so the AIP keeps priority:
  escorts guard assault units first (two each) and go for service when hurt
  or empty; service trucks follow assault units or repair gun towers and the
  main buildings; idle turrets may guard a pool away from enemy bases; idle
  fighters more than 450 m from base return to its edge; APCs fight what is
  near or move about near the map center.
- More of AI_Unit's Stock Expansion AI for every computer team with a plan
  (Instant Action, skirmish, MPI): an idle fighter attacks an enemy within
  200 m, or falls back to its base's edge under 30 % health; an escort that
  guards a building or constructor attacks enemies within 200 m of it.
- AI Commander (AI_Unit's option, off by default; `options.instant.bool3`
  on the Instant Action screen, `network.session.ivar124` in MPI): every
  computer team gets a name and a commander craft of its own, "Cmd. <name>",
  built at its recycler (its base while the recycler is still a vehicle),
  plus one "Lt. <name>" per human player beyond the first. The craft is
  `<race>vcmdr<variant>`: `New-AiOverrides.ps1` writes one per scout and
  VSR variant (`ivcmdr_vsr` inherits `ivscout_vsr`, `cvcmdr` the stock
  Cerberi scout for Stock mode), unitName "Commander", with AI_Unit's
  commander AI settings, so the AIP cannot take it over or send it away.
  A lost commander comes back with its lieutenants two minutes later. The
  commander attacks enemies within 200 m even while busy, with a chat taunt
  from `Taunts_attack.otf` (AI_Unit's, in `mod/Data/Taunts`) when it goes
  for a player, and roams the pools away from enemy bases. Lieutenants
  fight, fall back when hurt, defend the commander one time in four, else
  roam. With the option on, Instant Action's chat taunts (game start, plan
  changes, kills, recyclers) come in computer #1's name instead of
  "Computer Team"; the game start taunt waits until the computers have
  their names. Saves of earlier builds do not load (the AI state grew).
- Service trucks (root class `service`, `serviceh`): the Hunt command,
  labelled "Heal All" (`New-AiOverrides.ps1`). `shared/UnitOrders.cpp`
  turns it into: repair the recycler, factory and armory, then every other
  friendly building, nearest the base first and outward over the map,
  leaving out anything with an enemy craft within 150 m or within 400 m of
  an enemy recycler or factory; with no building to repair, service the
  most damaged unit within 150 m, else drive back to the recycler and look
  again every 5 seconds. Any other order ends the job.
- Reactive Go To (Instant Action, and Strategy02 in a local game): a combat
  craft of the player (not a turret) on a plain Go To that an enemy shoots
  first drops the Go To and attacks that enemy (`GetLastEnemyShot`,
  `GetWhoShotMe`; `shared/UnitOrders.cpp`). Ctrl+Space gives the old
  behaviour, a forced Go To: `tools/New-KeyBindings.ps1` copies the game's
  `bzgame_keys.cfg` into VRV's data at install and binds Ctrl+Space to
  `options.instant.bool31 1` (an unused shell variable; the DLL reads and
  clears it) followed by the usual Space order. The Go To orders units take
  within a second of the key are forced until they end; a new plain Go To
  (a new destination) clears the mark. The first build marked the selected
  units instead, but the game clears the selection with the order, so
  Ctrl+Space marked nothing. Off in network games: the key press is
  local and lockstep needs every machine to give the same orders.
- Fixed before release: the first Ctrl+Space build made a mission command
  with `IFace_CreateCommand`. Interface names outlive the mission, so the
  next mission in the same session aborted the game ("Unable to create
  'vrv.forcegoto' since hash 0xA1FA141F already exists"). No VRV DLL makes
  interface names now (`tools/Test-KeyBindings.ps1` checks the sources).
- Taunts: the "player joined" category reads `Taunts_join.otf`, the name
  BZCC and VSR ship (1.3 looked for `_enter`; bug A15).
- `install.ps1` refuses to run while the game is running: reinstalling
  removes the VRV folder first, which deleted the data junctions under a
  running game and then stopped at its locked DLLs.

## deathmatch01.dll

- The starting pilot is of the player's race (ISDF's when the race has
  none).
- A pilot ODF in the vehicle list is respawned as that pilot, and no empty
  craft is built on landing for a player whose next vehicle is a pilot.

## ST Capture in Strategy02.dll

- ivar53 = 4: capture points at `capturegoal1..16` with the objects named by
  the map `.trn` `[DLL] CaptureTarget<n>` (`CaptureIsRandom` shuffles them).
  A side alone within 50 m (`CaptureRadius`) of a point for ivar54 seconds
  (30-120, default 60) takes it; the object joins the side's commander team
  and gives its perk. The side holding every point wins.

## VRV MPI in Strategy02.dll

- ivar12 = 1 in a teamplay game (or a local game) turns on MPI: the humans of
  team 1's team group play against up to 10 computer teams run by the same
  `CpuDirector`: races from ivar13 and ivar96-104 (computer #1 is ISDF when
  none is set), AIP set from svar3, CPU recycler from svar12 with the human
  recycler's starting variant, skills from ivar21/22, force from ivar24, human
  scrap cheat from ivar23, first AIP switch from ivar26. The human starting
  force uses the whole ivar7 mask, as in MPI.
- Computer teams count in the game-over check; in teamplay all computers are
  one side and a human on a computer team group is removed, as in the 1.3 MPI
  DLL.
- FFA MPI (ivar12 = 1 without teamplay): humans are teams 1..10, computers
  take 11..15 at `Enemy_11..15`, and the FFA alliance settings decide the
  sides; ivar23 stays an FFA alliance value there.
- AIP search order: `<base><race><team>_<type>`, `<base><race><type>`,
  `<base><race><human><type>`; stock `stock_` only for a computer with no plan
  yet; a missing file keeps the current plan.
- Label-based spawns and powerups are built only when the map has the path.
- Without shell settings a skirmish defaults to ISDF (human) against Scion.
- `tools/New-SkirmishMaps.ps1` (run by `install.ps1`) copies every installed
  strat map as `<map>_vrv.bzn` with `dllName = Instant.dll` (text and binary
  .bzn) plus an Instant Action `.inf`.
- `VRV.log` (shared/VrvLog.cpp) records mode, placement and AIP choices.

## Bug fixes

- `DLLBase` glue (`DllBase.cpp`): `PostRun` deleted the current mission
  object and left `Mission` and the per-world `Missions[]` slots pointing at
  freed memory; any later call from the game used the dangling pointer. All
  world instances are now freed, the pointers cleared, and every glue entry
  point checks for a missing mission object.
- `Instant.dll` (`InstantMission.cpp`): when the map starts the player as a
  pilot, the pilot ODF was built with `"%spilo"` from a `char`, which reads the
  race letter as a string pointer (garbage name or crash). Now `"%cspilo"`,
  as already used elsewhere in the same file.
- `Instant.dll`: the "start as pilot" check read the never-set member `h`
  instead of the player handle; the custom AIP buffer was cleared with
  `sizeof(pointer)`.
- `Instant.dll`, `mpinstant.dll`: `DeleteObject()` counted comm bunkers of
  every non-human team for the CPU (the counter could go negative) and any
  destroyed armory cleared the CPU armory flag; now only the CPU team's.
- `Instant.dll`, `mpinstant.dll`: the scav cleanup shuffle read one slot past
  the scav list.
- `mpinstant.dll`: the per-human scrap bonus divided by zero with more players
  than turns per second plus one.
- `Instant.dll`, `mpinstant.dll`: the default AIP base `stock13_` does not
  exist in BZCC; now `stock_`, matching `bz2r_res/AIPs`.
- Custom taunts (`Taunts.cpp`): the loader appended every file suffix to one
  buffer, parsed each file into empty strings, freed the text while the taunt
  list still pointed into it, and closed a file it never opened. Rewritten:
  one file per taunt type, one taunt per non-empty line, text kept alive.
- `deathmatch01.dll`: an unknown game type from ivar7 indexed past
  `DMIsRaceSubtype[]`; now treated as normal deathmatch.
- `deathmatch01.dll`, `mpinstant.dll`, `StratCTF.dll`, `Strategy02.dll`: the
  allied-team loop wrote `m_TeamPos[3*i]` without checking the team range.
- `cintools.cpp`: `recordTime = 1000` assignment in a condition, now `>=`.
- `Strategy02.dll`: FFA ally values from ivar60/67-80 indexed `m_TeamHasCommander[]`
  unchecked; values outside 0..15 now mean "no ally".
- `Strategy02.dll`: FFA end of game. The 1.3.7.2 check counted sides inside the
  team loop with the same loop variable (only the first team was checked, an
  array was written past its end) and lumped all non-allied teams together.
  Sides are now counted after the loop: an alliance is one side, every other
  team its own; the last side standing wins.

The same list, written for the VSR author, is in `BUGFIX_LIST_GBD.md`.
