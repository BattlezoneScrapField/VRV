# Changelog

All notable changes to VRV (Vacuum Recycler Variant). Technical detail, file
by file, is in [docs/CHANGES.md](docs/CHANGES.md); bugs found in the public
1.3 source and in VSR are listed for their authors in
[docs/BUGFIX_LIST_GBD.md](docs/BUGFIX_LIST_GBD.md).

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
