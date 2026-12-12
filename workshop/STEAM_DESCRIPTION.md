# VRV on the Steam Workshop: texts to paste

Texts for the item page (3820486276), written in Steam's BBCode. Copy the
inside of a block, without the ``` lines.

- **Title**: the item name, including the release version, from `steam/title.txt`.
- **Short description**: the first lines people read; also fits the
  in-game Mods screen and a post about the mod.
- **Description**: the item page's description field (Steam's limit is
  8000 characters; this one is under it). The copy of record is
  `steam/description.en.bbcode`; the block below is a verbatim copy of it.
- **Change notes**: the short list Steam shows in the update feed and on
  the item page; the copy of record is `steam/changenotes.en.bbcode`.
- **Guide**: everything else in detail, controls, every setting and every
  change against the stock game and VSR. Post it as a Discussion on the
  item page and pin it; it is too long for the description. Steam may cut
  a discussion post at about 8000 characters too, so it comes in two
  posts.

Plain ASCII on purpose: the BZ2 Uploader sends the description in the
ANSI code page and Steam refuses any other character.

## Title

```
VRV - Vacuum Recycler Variant 0.5.1
```
## Short description

```
VRV 0.5.1 makes the support craft drivable: constructors, APCs, bombers, Archers and service trucks take a pilot and have Pick Me Up. Build, upgrade (Z), demolish (X) and repair from the constructor seat with the game's own construction effect; a service truck you drive services nearby friendly units, an APC sends and recalls its soldiers on a click, a bomber drops its bomb on a click. Instant Action, MPI, Strategy and ST Capture for VSR. Open source: gitlab.com/vacuum34/vrv
```
## Description

```
[img]https://i.ibb.co/WN1dcmBP/afblbbkk.png[/img]
[h1]VRV - Vacuum Recycler Variant[/h1]

[h2]WARNING: 100% AI-WRITTEN CODE[/h2]
[b]All new VRV code is AI-generated. I direct the work, define rules, test gameplay and own the release. I do NOT claim to understand or audit every C++ line.[/b]

A match that runs without crashing is not proof of safe code. [b]Expect crashes, broken saves, desyncs, strange AI and other bugs. No stability guarantees.[/b] If you don't trust unaudited AI code, don't install VRV. Source is public so you can judge for yourself.

Why publish? To bring my childhood game ideas to life. I give the orders; the toaster writes the code. No fake claims of hand-crafted software.

[h2]What VRV Does[/h2]
[b]Enhanced mission DLLs for VSR:[/b] Instant Action, MPI Co-op, Strategy and ST Capture. [b]189 maps, up to 14 AI bots[/b], autonomous logistics, tactical orders and Hover Aces. Full IA/MPI parity is still in progress.

Requires [url=https://steamcommunity.com/sharedfiles/filedetails/?id=1325933293]VSR[/url] for physics, balance, races, units and maps. VRV replaces mission DLLs using BZ2 1.3 source and AI code. It does not patch or repackage VSR or stock files.

[b]Source, build docs, credits & licenses:[/b] [url=https://gitlab.com/vacuum34/vrv]VRV on GitLab[/url]
[img]https://i.ibb.co/fTfYp90/677mb9w4.gif[/img]
[h2]What is new in 0.5.1[/h2]
[list]
[*]Drivable support craft: every constructor, APC, bomber, Archer and service truck takes a pilot and has Pick Me Up. Empty flying craft set down when you step out.
[*]Constructor from the seat: Deploy opens the build list, keys 1-0 build in front of the rig with the game's own effect, then it packs up by itself; Z upgrades, X demolishes the building you aim at.
[*]Constructor repair: row 7 Repair for an AI rig, C then F in your own. Price = the share of the building's cost its health lacks (50-scrap Gun Tower at 50% = 25).
[*]A service truck you drive services nearby friendly craft and buildings, free. In an APC you drive, a click sends the soldiers out and the next click calls them back; in a bomber, a click drops the bomb (reload at your Bomb Bay).
[*]MP-safe order stream and saves for all of it; less Secure Pools retry hitching.
[/list]

[h2]From 0.5.0 / 0.4.9b[/h2]
[list]
[*][b]0.5.0:[/b] exact defense-planning snapshot (-13% terrain probes, decisions unchanged), 10 s FPS flight recorder, memory telemetry and settings stage timings.
[*][b]0.4.9b:[/b] pixel-sharp HUD, MapRadar & fonts (POINT filtering, integer snapping), fair 512-slot route scheduler, route/radar caches, world object index, projection cache v2.
[/list]

[h2]From 0.4.9a / 0.4.9 / 0.4.8 / 0.4.7 / 0.4.6 / 0.4.5[/h2]
[list]
[*][b]0.4.9a / 0.4.9:[/b] Presentation guard (<5 FPS rebuild defer), AutoBuild weapon loadouts on unified key F, Ctrl+. > 3DMark/Routes/Paths/Form customization, 2-row 21-tab bar, RTS Shift+Click vs FPS Shift+Space split, combat-first turrets, AI veteran retreat boost & critical-HP disengage, completed ISDF gun towers and Constructor Empty Scout buildTime.
[*][b]0.4.8:[/b] 3-way Go To mode (Forced/React/Attack), attack-move Go To Nav, reliable formations, Picked path role exceptions, Constructor Empty Scout (20 scrap), AutoBuild/scavenger fixes, stock magnet mine timers, 6 ms bullet-hole cap and pre-warmed killfeed.
[*][b]0.4.7 / 0.4.6:[/b] Air Roll (Q/E in air, gradual height curve, online Game > Hotkeys > Air Roll), CapsLock Portable Service Pod, Mortar Bike firing, parallel loading and preloaded starting recycler.
[*][b]0.4.5:[/b] Untouchable +25% speed/agility buff & #3932FF bar, weapon-panel Service Pod row, upgraded Extractor aura, Experimental (IA Only) Ragdoll & Tactical Radar, mortar ladder, green build zones, Min scavengers and Random Map.
[/list]
[img]https://i.ibb.co/My6yb7Y6/wezaof5i.png[/img]
[h2]From 0.4.4 / 0.4.3 / 0.4.1 / 0.4.0 / 0.3.20[/h2]
[b]Use Default Public Version (2.0.185).[/b] MPI/late join remains experimental.
[list]
[*]Hit blood (Ctrl+. > Blood), battle FPS optimizations, compact-map Defend, pocket service pods & AutoBuild.
[*]Third-person aim ring, per-view aim & rigid camera; faster pilot flicks, catapult & shield; loading bar; free pods.
[*]Square menus (#43321F), live HUD colour preview, race killfeed icons & combos, cached LODs, Satellite RTS, Ctrl+. panel, keyboard menus, smarter AI.
[/list]
[img]https://i.ibb.co/3YdhXyht/ff4f404q.gif[/img]

[h2]Controls & Tactical Orders[/h2]
Orders use the command panel; manual commands override autonomous jobs.
[img]https://i.ibb.co/PZWPsqnQ/ql50flhx.png[/img]
[img]https://i.ibb.co/spC8pKWd/0ypbm015.gif[/img]

[h3]Essential Hotkeys[/h3]
[list]
[*][b]7 - Defend:[/b] guard extractors, escort scavs, patrol, intercept raiders, hit enemy economy.
[*][b]8 - Secure Pools:[/b] capture/defend pools, flank, raid extractors; turrets auto-face enemies.
[*][b]9 - Auto Service Pod:[/b] recycler drops pods every 5-15s when idle/funded (cap 8 nearby).
[*][b]F - AutoBuild / Follow Me:[/b] unified AutoBuild hotkey for all producers/races, or Follow Me on an aimed ally.
[*][b]Space / Ctrl+Space / Shift+Space:[/b] Reactive Go To / Forced Go To / FPS ground Go or Attack ignoring hovered units (RTS Shift+Click queues waypoints).
[*][b]Ctrl+2 / Nav#:[/b] Forced Go To Nav without stopping to fight.
[*][b]Slot 5 - Smart Pickup:[/b] healthiest craft in a 2+ group picks you up; rest resume work.
[/list]

[h3]Slot 6 - Autonomous Roles[/h3]
[list]
[*][b]Combat - Hunt:[/b] Adaptive (default), Chaos or Group.
[*][b]Scavenger - Find Pool:[/b] secure a pool or collect loose scrap.
[*][b]Service Truck - Heal All:[/b] base repair by default; Medics/Defend medics follow patients.
[*][b]Turret - Defend Pools:[/b] send a chosen percentage to forward pools.
[*][b]APC - Air Raid:[/b] 2-3-unit squads strike separate targets, economy first.
[/list]

[h3]Autonomous Behavior & VRV Orders (Esc > Play > VRV Orders)[/h3]
[list]
[*]Anti-Stuck, Friendly Fire lane clearing, Self-Service (<25% hull or <8% ammo) and smart scavenging.
[*]Defend / Secure Pools turret sliders, Auto Target (180m), AutoBuild at Cap, Min scavengers, New Unit autonomy/groups, Quiet Radio, Heal All thresholds and Hover Aces (Esc > Play > Advanced).
[/list]

[img]https://i.ibb.co/prhKwncZ/lk9ldxlh.png[/img]
[img]https://i.ibb.co/8LYgccLd/1r8o7e8t.gif[/img][img]https://i.ibb.co/Xf7jGntS/1xqs4eej.png[/img]

[h2]Instant Action - 189 Maps[/h2]
[list]
[*]179 maps from VSR, Aegeis and Gravey packs + 10 VRV maps by vacuum34, with Random Map picker.
[*]Up to 14 AI bots in FFA layouts, alliances, co-op, AI Commander, Hover Aces and plans: VSR, Boxhead 1-3, Aegeis 4-5, Stock.
[/list]
[img]https://i.ibb.co/wZ4kGXK7/s5bbu2ru.gif[/img]

[h2]Multiplayer / MPI Co-op - Experimental[/h2]
[b]MPI Co-op, Strategy PvP and ST Capture use VRV DLLs, but two-client testing is unfinished.[/b] Every player must use matching VRV/VSR versions. Expect bugs and desyncs: solo testing does not certify multiplayer.

[h2]Credits & Attribution[/h2]
[list]
[*][b]VSR:[/b] General BlackDragon, Zero Angel, Feared_1, Vearie and community.
[*][b]Maps/assets:[/b] General BlackDragon, Jayden, Aegeis, Gravey, Boxhead, ExE, community; vacuum34 (10 maps).
[*][b]BZ2 1.3 source:[/b] Nathan Mates, Ken Miller and original developers.
[*][b]BZCC Stock Expansion:[/b] AI_Unit (JJ173).
[*][b]ExtraUtilities2:[/b] VTrider, [url=https://github.com/VTrider/ExtraUtilities2]source[/url] / [url=https://steamcommunity.com/sharedfiles/filedetails/?id=3515140097]Workshop[/url]. Reference only; not bundled or loaded.
[/list]

[b]Bottom line:[/b] AI-written code, human direction, no full human code audit. Check the source and play at your own risk.

VRV is an independent fan project, not made, endorsed or supported by the VSR team or Rebellion. Rights and credit remain with their respective creators.
[img]https://i.ibb.co/3m0CBbrG/tucbgk7i.gif[/img]
```
## Change notes

The copy of record is `steam/changenotes.en.bbcode`; the block below is a
verbatim copy of it. Pasted into the item's change notes field when the
release is published.

```
[h2]VRV 0.5.1 - drivable support craft, constructor upgrade, demolish & repair[/h2]
[list]
[*]Drivable support craft: every constructor, APC, bomber, Archer and service truck now takes a pilot and has Pick Me Up (VRV row 8 on constructors and service trucks, the native slot on the others). The craft drives to your pilot and you take the seat.
[*]Constructor build menu from the seat: Deploy opens the build list and packing up closes it; once the rig stands deployed, keys 1-0 build in front of it with the game's own construction effect (arm beam for ISDF and Hadean, rising chrome for Scion). Then the rig packs up by itself. Leaving early refunds the full price.
[*]Upgrade and demolish from the seat: with the build list open, Z upgrades the building you aim at (or the nearest upgradable one in reach), X demolishes the one you aim at and returns its scrap value. The rig must stand deployed within 45 m.
[*]Constructor repair: Repair row 7 for an AI constructor, C then F in your own. Fixes a damaged friendly building or gun tower for the share of its price its health lacks (a 50-scrap Gun Tower at 50% costs 25).
[*]Constructors and service trucks carry a pilot. An empty APC, bomber or Archer lands instead of hanging in the air, a flying Pick Me Up sets down by the pilot, and the Archer's cockpit view is upright and stays level while its gun folds.
[*]A service truck you drive repairs and rearms the friendly craft or building in its supply range that lacks the most, free, as its AI does.
[*]APC: a click in the seat sends the soldiers out, the next calls them back; Deploy only lands and lifts off (it spat out a new squad on every press). The Recycler replaces lost soldiers.
[*]Bomber: a click drops the bomb from 20 m up; land by your Bomb Bay to reload. The pocket service no longer refills bomber or APC ammo.
[*]Builds, pickups, repairs, upgrades and demolitions go through the VRV order stream for multiplayer and are saved with the game.
[*]Less defense-planner hitching: a refused Secure Pools retry waits 30 s instead of 10 s, one per turn.
[/list]

[h2]VRV 0.5.0 - performance edition, audit X[/h2]
[list]
[*]Defense planning: exact terrain, flatness, travel, visibility and map-boundary results are shared inside one authoritative turn or order batch, with unchanged candidate order and chosen posts/routes. The 15-turret production fixture drops from 258,045 to 223,749 terrain probes with 1,508/1,508 decision checks unchanged.
[*]Performance flight recorder: a bounded line every 10 s of foreground gameplay with successful presents, average FPS, P50/P95/P99/P99.9 frame times, 1% and 0.1% lows, min/max, long/background frame counts, turn rate, focus/Escape state, map and loaded build id; a second line averages attribution buckets. Background and 500 ms+ transition frames are excluded.
[*]Memory telemetry once a minute: working set, private committed, virtual size/peak, largest free address range, pagefile and page faults.
[*]Settings stage timings for the first panel build, page switches, remakes and radar previews. Live FPS acceptance is still pending.
[/list]

[h2]VRV 0.4.9b - pixel-sharp HUD, MapRadar, fonts & performance pipeline[/h2]
[list]
[*]Pixel-sharp HUD, MapRadar & fonts: single-mip POINT-filtered colorize*.dds sheets and D3D11 nearest-neighbor (POINT/CLAMP/MaxLOD=0) plus integer quad snapping for MapRadar terrain, reticles, cursor, radar/HUD sprites and engine UI fonts (leaving 3D world textures smoothly filtered).
[*]Performance campaign: shared per-route demand and fair 512-slot persistent visual-route scheduler, terrain-draped route geometry & radar projection caches, deterministic per-world object index with 128 m spatial grid, presentation disk cache & async logger, and live Killfeed control reuse with unreachable-control pruning.
[*]Runtime projection cache (v2): parallel streaming SHA-256 verification, immutable atomic generation directories and strict source/VFS dependency tracking.
[*]Diagnostics & provenance: 14-bucket frame attribution, continuous DXGI Present telemetry and 6-module build provenance verification.
[/list]

[h2]VRV 0.4.9a - presentation guard for late frames[/h2]
[list]
[*]Presentation guard: while the game's frames stay later than 200 ms (under 5 FPS), VRV writes and mounts no presentation stream (Killfeed, Damage Direction, Hitmarker, Target HUD, Avionics, hit sounds) and generates no Killfeed icon; the rebuilds resume under 80 ms, and gameplay, orders, AI and simulation state are never deferred.
[*]Deferred rebuilds: a rebuild the guard holds back is not a failure; Damage Direction, the Avionics radar and the Killfeed layout keep their mounted resources and retry after recovery.
[*]Diagnostics: the UI tick's Frame line states the DLL's own per-turn work in a slow frame beside the engine's simulation turns, the UI tick and the object count.
[/list]

[h2]VRV 0.4.9 - AutoBuild loadouts, 3D Go To markers, radar routes and combat fixes[/h2]
[list]
[*]AutoBuild loadouts & unified key F: preserves customized Factory/Recycler weapon loadouts (<odf>:%X team clones and live customCost), unifies AutoBuild on key F across all races and producers without conflicting with native slots 9/0, and validates solo-MPI AutoBuild/AutoPod toggles.
[*]3D Go To markers, radar routes & ground marks: new Ctrl+. > 3DMark page (38 live settings: shapes, beams, crosshairs, pointers, unit icons, F1..F10 labels, animations and per-layer colors), expanded Routes (26 settings, 8 marker shapes, Cockpit Radar opacity/color), expanded Paths/Form (8 target ring shapes/animations, enemy Attack col and Target end mark controls, formation slot marks, click-pulse settings and live-synced toggles), 2-row bottom tab bar for all 21 tabs, and persistent constructor build paths/rings.
[*]Controls & camera: separates RTS Shift+Click waypoint queuing from FPS Shift+Space ground Go/Attack (ignoring hovered units, chat and closed panels) and stabilizes the moving third-person reticle.
[*]Turrets & unit autonomy: combat-first turret targeting, no dry-firing on empty turrets, pocket-charge wait or bay reload-and-return, 5-minute safe-idle Auto-Defend (keeping stationed turrets in place), restored Recycler free service pods, bay reload routing for full-hull low-ammo fighters, and Scions carrying Arc Cannon never morph.
[*]AI, FX & fixes: veteran diagonal strafe-jump nose-down retreat boost (W+A/D+E + nose down, up to ~150% speed) for AI hovercraft retreating to heal or rearm, reliable critical-HP enemy AI disengage/retreat, completed enemy ISDF gun towers, refreshed minigun particle FX, Constructor Empty Scout buildTime matched to the Recycler, and no death ragdoll corpse when boarding a craft.
[/list]

[h2]VRV 0.4.8 - Satellite formations, Go To modes, AutoBuild and battle FPS[/h2]
[list]
[*]Satellite RTS & Go To modes: 3-way Go To mode (Forced / React / Attack, default Attack) in Game Prefs > Sat, attack-move Go To Nav, reliable group formations on rapid re-orders, per-unit Go To arrival markers, and simultaneous full-group Destroy Hunt attacks.
[*]Satellite path visibility: Picked mode honors role exceptions (scavengers heading to pools, constructors moving to build) and hides zero-shield bars.
[*]Constructor Build Empty Scout (20 scrap): works on stock/VSR constructors without "Impossible!" errors.
[*]AutoBuild & scavengers: fixes 15 s open-menu CMD_DONE deadlocks, accepts rally points as idle, adds queue timeout recovery, avoids spawn-tick duplicate scavengers, and keeps scavengers #2+ claiming free pools automatically.
[*]Balance & performance: active magnet mines (activated MFF / MITS stage 2) keep stock 10.5-15 s timers instead of 10 min; heavy-battle bullet-hole draw time capped to ~6 ms/frame; pre-warmed VSR/Hadean killfeed icons eliminate mid-match UI stutters; fixed corrupted animated loading logo.
[/list]

Use Default Public Version (2.0.185). Source: gitlab.com/vacuum34/vrv
```
## Guide, post 1: controls and settings

Title: `VRV guide 1/2: controls and settings`

```
[h1]Controls and settings[/h1]
VRV keeps the game's own controls and extends them with tactical shortcuts, smart behaviors, and autonomous unit roles. Standard player orders immediately take units off autonomous jobs.

[h2]Keys and Hotkeys[/h2]
[list]
[*][b]Key 7[/b] (Defend): The selected combat craft and artillery distribute across your economy. Guards watch deployed extractors, escorts shadow mobile scavengers, and pickets hold the side of the map that faces the nearest living enemy base. Turrets fill front lanes and supporting layers within Deepness, at most 700 m from home and inside your half of the field, after terrain, edge_path and building-clearance checks. Automatically intercepts raiders and raids lone enemy extractors. Every powered fixed gun removes a quarter of its zone's mobile guard demand, down to zero after four.
[*][b]Key 8[/b] (Secure Pools): Selected combat craft and turrets flank around the map center to capture free scrap pools along map edges and destroy lone enemy extractors. Turrets deploy facing enemy approach.
[*][b]9[/b] (Recycler): Auto Service Pod toggle. The recycler builds and drops a Service Pod every few seconds (5-15s) while idle, scrap is available, and fewer than 8 pods lie nearby. Key 9 again stops it.
[*][b]Space[/b] (Go To): Reactive movement. Combat craft turn and engage attackers along the way, then resume their journey once the threat is neutralized.
[*][b]Ctrl+Space[/b]: Bypass VRV's reactive Go To when you want units to continue toward the destination under fire.
[*][b]Ctrl with Go To Nav[/b]: Ctrl+2 then the nav, or 2 then Ctrl+the nav's number: a forced Go To Nav without stopping to engage attackers.
[*][b]Slot 5 on Group Selection (Pick Me Up)[/b]: The healthiest eligible unit responds to pick up the pilot, so a whole craft goes before a nearly destroyed one. Remaining units immediately return to their prior posts and orders.
[/list]
The direct keys work without Shift and are mounted with the mod, so no Setup or installer is needed. When builder menus (Recycler, Factory, Armory) are open, Keys 7, 8, and 9 automatically forward to build items. Full IA-to-MPI parity and two-client acceptance remain pending.

[h2]Command Slot 6 (Autonomous Roles)[/h2]
[list]
[*][b]Hunt[/b] (Combat craft): Autonomous search-and-destroy. Engages any enemy within 250 m along the path instead of flying past enemies. Assault tanks, rocket tanks, and walkers that the stock game leaves idle are actively assisted.
[*][b]Find Pool[/b] (Scavenger): Drives to the nearest safe, free scrap pool and deploys into an extractor. Scavengers ordered together distribute to separate pools. Falls back to loose scrap scavenging if all pools are taken.
[*][b]Heal All[/b] (Service truck): Field medics. Shared out evenly across combat craft: heavy craft (Assault Tanks, Rocket Tanks, Walkers, Artillery) get two dedicated medics before lighter craft get one. Medics trail their craft into battle, repair neighboring wounded allies, and prioritize repairing fellow trucks. Recycler or Factory in trouble: nearest medics return home to repair.
[*][b]Defend Pools[/b] (Turret): Turrets distribute evenly across all forward deployed scrap pools (skipping the home base pool) and deploy facing the enemy base.
[/list]

[h2]Tactical Micro & AI[/h2]
[list]
[*][b]Anti-Stuck & Line-of-Fire[/b]: Combat craft stuck on geometry hop free onto clear ground and acquire new waypoints. Craft whose firing lane is blocked by friendly units step sideways to clear their shot.
[*][b]Self-Sustaining Logistics[/b]: Defend and Hunt units low on hull (below 25%, the 0.3.7 default) or ammo (<8%) automatically disengage to service at nearby unclaimed pods or the service bay, then return to their stations.
[*][b]Scavenger Cluster Distribution[/b]: Scavengers automatically avoid overcrowding loose scrap piles (max 2 per cluster) and route to underserved scrap fields.
[/list]

[h2]Esc > Play > VRV Orders >> (Instant Action)[/h2]
Live in-game configuration applying instantly:
[list]
[*][b]Secure Pools Turret Ratio[/b]: Slider (10% to 100%, default 100%) configures the fraction of selected turrets dispatched on Key 8; the rest, and turrets with no safe pool, take Defend posts. Deployed turrets prioritize holding station while mobile turrets lead expeditions. The routing mode, Deepness and this share are accepted with the order, so changing them here does not move occupied stations.
[*][b]Auto Target in Combat[/b] (on by default): When unassigned with no target locked, your craft locks onto the visible hostile unit within 180m that is fighting most right now (hitting you or your side, aiming at you, under fire), combat units before support craft, then the nearest one in front. Targets covered by a powered Jammer field are never acquired.
[*][b]AutoBuild at Cap[/b]: Two independent rows, one selected unit per producer. Click Recycler or Factory to choose who builds first; Cap builds then alternate and can run in parallel. A busy, missing or unpowered producer yields to the other. Defaults: Recycler Scavenger, Factory Tank, Factory first. Emergency fail-safe builds a scavenger if all mobile collectors are lost.
[*][b]New Units Autonomy[/b]: Newly constructed combat craft and the starting force default to Secure Pools; Defend, Hunt and Off remain available. Service trucks Heal All and scavengers Find Pool. New turrets picks the turret job: Secure Pools (default), Defend or Defend Pools.
[*][b]Screen >>[/b] (Esc > Play): the red screen when you are hit (strength, length, colour; 25 %, 0.1 s by default, 0 % none) and service and ammo pod flashes. Strength counts from the next start. [b]Talkative AI[/b] shows computer taunts (off by default).
[*][b]Role Grouping[/b]: Fresh units automatically merge into existing sub-10 unit control groups of their matching type.
[*][b]Quiet Radio[/b]: Suppresses automated chatter from VRV-controlled units while preserving full voice responses for player-issued orders.
[*][b]Heal All Sub-Menu[/b]: Configure medic follow policies (All Army, Defend-only, Base-only) and base-call thresholds: Recycler below 65 %, Factory 50 %, any other building 35 %.
[/list]

[h2]Instant Action & Hover Aces[/h2]
VRV adds expanded CPU counts, separate computer races and alliance groups, AI Commander and Hover Aces. Existing game and VSR options retain their familiar meanings.
Second page (Computers, Alliances & Hover Aces): race and alliance group of up to 14 computers, and hover aces settings (presets Light 5%, Medium 12%, Flying 30% default, Vets Around 60%). In a running game, Esc > Play has live presets.
```
## Guide, post 2: everything VRV changes

Title: `VRV guide 2/2: everything VRV changes against the game and VSR`

```
[h1]Everything VRV changes[/h1]
VRV runs on VSR's game data and replaces its mission DLLs: Strategy02.dll (strategy, MPI, ST Capture), Instant.dll (skirmish), deathmatch01.dll, mpinstant.dll and StratCTF.dll. Built from the public Battlezone II 1.3 mission source, ported to the BZCC SDK, with VSR's features written anew and VRV's modern enhancements.

[h2]Skirmish[/h2]
[list]
[*]Every installed multiplayer strategy map becomes an Instant Action map, [VRV] <map>, with 189 maps: 179 across the VSR, Aegeis and Gravey map packs and 10 vacuum34 maps that come with the Workshop item.
[*]FFA maps: as many computers as the map has bases, up to 14; other strat maps keep their layout.
[*]Every computer has its own race and alliance group; computers in one group are allies, a lone computer is always an enemy.
[*]Plan sets: VSR, Boxhead Easy/Medium/Hard, Aegeis 4/5, Stock. A missing plan keeps the computer on its current one instead of leaving it idle.
[*]Computer Scrap: None, Low, Normal (default), High or Max scrap a minute for the computers.
[*]Each start shows one of 154 splash screens; vacuum34's sound pack replaces the game's sounds of the same names.
[/list]

[h2]Computer AI[/h2]
[list]
[*]Computer tactics by Difficulty: flank raids on your economy, patrol pairs at their pools, ambushes on the way in, gun towers at their pools for every race; their turrets take Defend posts and Secure Pools like yours.
[*]From AI_Unit's BZCC Stock Expansion, on idle units: escorts for assault units and constructors, service trucks with the army and on gun towers, turrets guarding scrap pools, fighters attacking near enemies or falling back hurt, APCs fighting near the center. Starting units join in.
[*]AI Commander (option): "Cmd. <name>" per computer team, a scout with a commander AI the plan cannot take over: attacks enemies within 200 m even while busy, roams the scrap pools, taunts the player it goes for, returns two minutes after it is killed. One lieutenant per extra human player. Taunts come in the computer's name.
[*]Hover aces: hover craft that rise and bob in a fight and drop down now and then, enemy side and yours, with their own settings and presets, also live in the Esc menu.
[*]Computer hunters attack what they pass and hunt again at once when idle.
[/list]

[h2]Your units[/h2]
[list]
[*]Combat craft: Hunt command, the AttachWingman AI (strafes when hit, turns on whoever shoots it, jumps when it cannot hit), better aim, more evasion.
[*]Hunt that looks around; heavy craft standing on Hunt are hunted for; idle hunters hunt again.
[*]Go To that answers fire and drives on, also for Go To Nav and turrets; forced Go To with Ctrl.
[*]Tactical orders: Defend (Key 7), Secure Pools (Key 8), Auto Service Pod (Key 9), Smart Pickup (slot 5).
[*]Heal All medics with base emergency calls; Find Pool; Defend Pools with ratio slider.
[*]Autonomy: scavengers, repair trips, new units starting their job, groups by type, AutoBuild at the scrap cap, Auto Service Pod.
[*]Wrecks: hover and tracked craft leave dark wrecks with their own name that tumble, flip and tip over, and end in a fire ring, a glowing ball and a dust splash; walkers die in a blast like a small bomb.
[*]Quiet radio: the units VRV gives orders to (combat craft, turrets, artillery, service trucks, scavengers; every race) no longer report VRV's background orders, but answer every order of yours and report the kill of a target you gave them.
[/list]

[h2]Saves and logs[/h2]
Saves of earlier VRV versions load. VRV has its own profile folder, Documents\My Games\Battlezone Combat Commander\VRV, with its own pilots, saves and logs; VRV.log there records the computers, their plans and VRV's orders.
```
