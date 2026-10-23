# VRV 0.4.x roadmap: multiplayer first, as light as it can be

The owner's direction (2026-10-22): for everything to work in MPI, VRV does
everything as lightly as it can without losing any of its logic. 0.4.x is a
full review and revision of VRV under that rule. 0.3.x added features; 0.4.x
makes every one of them behave in a network game as it does alone, at the
lowest cost on every machine.

## What the engine does in a network game

These are measured or read from the SDK and the stock sources; the rules in
`DEVELOPMENT.md` (Multiplayer constraints) follow from them.

- **One lockstep world.** The mission DLL's `Execute` runs in world 0 only,
  on every machine, from the same synced inputs. Whatever VRV changes there
  (orders, `SetVelocity`, `BuildObject`, damage) must come out the same on
  every machine, or the machines part and the game resyncs; the host's world
  wins a resync (Nielk1, 2026-10-22).
- **Visual worlds run ahead without VRV.** The game simulates worlds 1 and 2
  ahead of the lockstep world for smooth play, without the DLL. What VRV
  changes in world 0 reaches them only when they catch up: a unit "pops"
  (the stock deathmatch's own note), and the player's craft jumps a little
  at a jet burn. Callbacks (`PreDamage`, UI events) do come in those worlds,
  on handles of their own.
- **Everything loads before the game starts.** A kind of object or effect
  loaded in play stalls every machine ("UHOH: MP late-loading"); the asset
  check list (svar8) and `PreloadODF` load them ahead.
- **A join is a save.** A player joining gets the host's DLL state through
  `Save(false)`/`Load(false)`; a record the reader does not expect fails the
  whole load.

## The rule for every feature

1. **Inputs**: only synced inputs (`GetControls`, the engine's own command
   stream, the lobby's netvars) change the simulation. Local keys, the Esc
   menu and the profile serve a local game.
2. **Mutations**: as few world-0 changes as the logic needs, on events, not
   every turn; nothing the visual worlds would have to guess for the player's
   own craft when the engine can do it itself.
3. **Work per turn**: every machine runs it; scans spread over turns, no
   full object scan per turn per feature.
4. **Assets**: everything VRV builds is preloaded.
5. **State**: everything that decides the simulation is saved for a join;
   nothing per machine (`GetLocalPlayerTeamNumber`, interface variables)
   enters it.

## Revision

Each step lists what is checked and how it is known to be done.

### 0.4.0 inventory and measure

- Every world-0 change VRV makes, with how often: `SetVelocity` (hover
  aces, classic wrecks, jets, APCs, portals, world rules, attachments),
  `SetPosition`/`SetOmega`, orders (Hunt, Defend, Secure Pools, Heal All,
  scavenger autonomy, APC raids, AutoBuild), `BuildObject`/`BuildExplosion`.
  Done: a table in this file, each entry an event or a per-turn cost.
- The cost of `Execute` per turn on a large map with 14 computers (a timer
  in VRV.log), and the object scans behind it (`GetAllGameObjectHandles`:
  about 60 call sites).
- Mission load time: the runtime projection takes 15 to 20 s per mission
  start (game log "Program took ... for 1.0f render cycle" at LoadDLL).
- A two-machine test protocol (two PCs or two installs on a LAN) with the
  MPI probe (`docs/MPI_PROBE.md`): desync, resync and join seen, not assumed.

### 0.4.1 inputs

- Jet: decide between the push in world 0 (today; a small jump in a network
  game) and the engine's own Jump (`accelJump` along the craft's up, carried
  in every world), which also makes AI craft of those kinds jump. Test both
  with two machines.
- The sole host: its local keys and live Esc settings are a network game's
  simulation too. Guards stop local edits when remote players are present,
  and mission state has join serialization. These mechanisms do not prove a
  safe transition: compare both clients through joins, lag and resyncs.
- VRV's MPI settings (orders, Heal All, jets, shields) as lobby netvars set
  by the host, the same for everybody, instead of defaults.

### 0.4.2 lighter world changes

- Per-turn `SetVelocity` writers (hover aces, classic wrecks) to event-driven
  or engine-carried motion where the look stays the same.
- Orders given again only when the unit's job changes (no re-issue of the
  same order).
- Object scans shared per turn instead of one per feature.

### 0.4.3 assets and load

- No "MP late-loading" in a full MPI match of every race (0.3.16 preloads
  the wrecks and effect carriers; check what else is built in play).
- The runtime projection cached between missions while its inputs stay the
  same, so a mission starts in seconds.

### 0.4.4 state and joins

- Every simulation decision saved for a join; `Test-SaveShape` keeps the
  record sizes (two had grown without a tag, found after 0.3.16), a join tested with
  two machines mid-game.
- Visual-world state never saved (shields: done in 0.3.16).

### 0.4.x release

The whole of VRV checked under the rule, two machines playing a full MPI
match without a resync, and the changes measured: turn cost, load time,
late loads.

## Done before 0.4.0 (0.3.16 and after)

- Preload of VRV's wrecks and effects in network games.
- Auto Target only in local games and for a sole host.
- Every team's Secure Pools mode in the join state (HNTI).
- Visual worlds' shields as copies, never saved.
- Saves from 0.3.8 to 0.3.13 load again (turret and truck records).
