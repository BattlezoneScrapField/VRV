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
VRV - Vacuum Recycler Variant 0.3.14
```

## Short description

```
VRV - Vacuum Recycler Variant: Instant Action skirmishes on 189 multiplayer maps, up to 14 computers, hover aces, field medics and autonomous economy defense. Defend 7, Secure Pools 8, Recycler Auto Pod 9, APC Air Raid 6; 0.3.14 Jet & Shield Update: a thruster jet with each race's own sound and trail, shields for every craft, and hull, shield and ammo bars on the target view. Open source: gitlab.com/vacuum34/vrv
```

## Description

```
[img]https://i.ibb.co/2YPvk7cQ/otd546d2.png[/img]
[h1]VRV - Vacuum Recycler Variant[/h1]
[b]Overhauled mission DLLs for VSR: Instant Action, MPI Co-op, Strategy and ST Capture. 189 maps, up to 14 AI computers, smart combat AI, hover aces, and autonomous units: service trucks act as field medics, scavengers find and deploy pools, and combat craft defend your economy and secure scrap fields. Full IA-to-MPI parity remains in development.[/b]

VRV runs on [url=https://steamcommunity.com/sharedfiles/filedetails/?id=1325933293]VSR[/url] game data you already have: physics, balance, races, units and maps. It replaces only mission DLLs with engines built from BZ2 1.3 mission source and modern code. No files of VSR, its asset packs or the stock game are altered or redistributed.

[b]Open source:[/b] code, build guide, credits and licensing at [url=https://gitlab.com/vacuum34/vrv]gitlab.com/vacuum34/vrv[/url].

[h2]What is new in 0.3.14[/h2]
[list]
[*][b]Jet[/b]: Alt (or your own keys, Esc > Play > Jet) fires a short thruster burn under your hover craft; a HUD band by the ammo gauge shows its cooldown. Each race has its own soft jet sound and trail.
[*][b]Shields[/b] for every craft: 10 % of the hull, back 60 s after the last hit. Purple glints on hits, your shield band along the hull gauge, and the target's hull, shield and (allies) ammo as bars along the target view.
[*]Computer turrets stand on their base's Defend posts from the start; Heal All medics fall back from fights they cannot win.
[*]0.3.13: burnt-out wrecks, the red screen setting, 154 splash screens.
[/list]

[h2]Controls and Tactical Orders[/h2]
VRV enhances the command panel with direct 1-button tactical hotkeys. Player orders immediately take units off automated jobs.

[img]https://i.ibb.co/PZWPsqnQ/ql50flhx.png[/img]
[img]https://i.ibb.co/spC8pKWd/0ypbm015.gif[/img]

[h3]Essential Hotkeys[/h3]
[table]
[tr][th]Hotkey / Command[/th][th]Unit / Target[/th][th]Tactical Behavior[/th][/tr]
[tr][td][b]7[/b][/td][td]Combat craft / Artillery[/td][td][b]Defend[/b]: Guards protect extractors, escorts shadow mobile scavengers, pickets patrol base perimeter. Intercepts raiders, raids isolated enemy economy.[/td][/tr]
[tr][td][b]8[/b][/td][td]Combat craft / Turrets[/td][td][b]Secure Pools[/b]: Flanks around map center to capture free scrap pools (favoring map edges) and destroy lone enemy extractors. Turrets deploy facing enemy.[/td][/tr]
[tr][td][b]9[/b][/td][td]Recycler[/td][td][b]Auto Service Pod[/b]: Toggles automatic pod drops from Recycler every 5-15s while idle with scrap (stops if >=8 pods nearby).[/td][/tr]
[tr][td][b]Space[/b] (Go To)[/td][td]Any combat unit[/td][td][b]Reactive Go To[/b]: Moves to destination, turns to engage attackers, then resumes route after combat.[/td][/tr]
[tr][td][b]Ctrl+Space[/b][/td][td]Any unit[/td][td][b]Forced Go To[/b]: Moves straight to destination, strictly ignoring hostile fire along the path.[/td][/tr]
[tr][td][b]Ctrl+2[/b] / [b]Nav#[/b][/td][td]Any unit[/td][td][b]Forced Go To Nav[/b]: Moves to specified Nav beacon without stopping to fight.[/td][/tr]
[tr][td][b]Slot 5[/b] (Pick Me Up)[/td][td]Group selection (2+ units)[/td][td][b]Smart Pickup[/b]: The healthiest eligible craft answers, so a whole or lightly damaged unit goes before a barely-alive one; other units immediately resume previous posts and orders.[/td][/tr]
[/table]

[h3]Command Slot 6 (Autonomous Roles)[/h3]
[list]
[*][b]6 on Combat Craft (Hunt)[/b]: Autonomous patrol engaging any enemy within 250m. Assists heavy assault units and walkers.
[*][b]6 on Scavenger (Find Pool)[/b]: Navigates to nearest safe scrap pool and deploys; scavenges loose scrap if pools are full.
[*][b]6 on Service Truck (Heal All)[/b]: Field medics distribute across combat units (heavies get 2 medics). Repairs allies and retreats home if base is critically damaged.
[*][b]6 on Turret (Defend Pools)[/b]: Dispatches the configured turret share to forward pools, facing the enemy. 100% sends all.
[*][b]6 on APC (Air Raid)[/b]: Selected APCs split into squads of 2-3, each raiding its own target from every side: buildings first (extractors preferred), then heavy units, then any unit.
[/list]

[h3]Tactical AI and Micro-Management[/h3]
[list]
[*][b]Anti-Stuck & Line-of-Fire[/b]: Stuck units jump free to clear ground; units blocking friendly fire step aside.
[*][b]Self-Sustaining Logistics[/b]: Defend and Hunt units low on hull (<25%, default) or ammo (<8%) disengage to service at nearby pods or bay, then resume their roles.
[*][b]Scavenger Distribution[/b]: Scavengers avoid crowding loose scrap (max 2/pile) and route to open scrap fields.
[/list]

[h3]In-Game VRV Orders Menu (Esc > Play > VRV Orders >>)[/h3]
[list]
[*][b]Turret Dispatch Ratios[/b]: Independent Defend Pools and Secure Pools sliders (10%-100%, default 100%) set how many turrets go.
[*][b]Auto Target in Combat[/b] (on by default): Locks nearest visible enemy within 180m when unassigned, prioritizing frontal attackers.
[*][b]AutoBuild at Cap[/b]: Auto-builds selected combat craft at full scrap; auto-builds emergency scavenger if none remain.
[*][b]New Units Autonomy & Groups[/b]: Fresh units start their roles immediately (new turrets: the job you pick) and merge into matching unit-type groups.
[*][b]Quiet Radio[/b]: Suppresses autonomous order chatter while preserving voice confirmations for player commands.
[*][b]Heal All Sub-Menu[/b]: Medic follow policies (All Army, Defend-only, Base-only) and base repair thresholds.
[/list]

[b]Aces Advanced[/b]: Esc > Play > Advanced opens all eight settings for each side during a game.

[img]https://i.ibb.co/prhKwncZ/lk9ldxlh.png[/img]
[img]https://i.ibb.co/8LYgccLd/1r8o7e8t.gif[/img][img]https://i.ibb.co/Xf7jGntS/1xqs4eej.png[/img]
[h2]Key Features[/h2]
[h3]Instant Action Skirmish on 189 Maps[/h3]
[list]
[*]Every installed multiplayer strategy map becomes an Instant Action skirmish: [b]189 maps[/b], 179 from the VSR, Aegeis and Gravey map packs and 10 vacuum34 maps that come with VRV.
[*][b]Up to 14 AI Computers[/b] on FFA layouts, each with custom race selection and alliance diplomacy (2v2, FFA, co-op with AI allies).
[*]Full game setup panel: Difficulty, Computer Scrap, AI Scrap Bonus, Player Force, VSR Mode, AI Plans (VSR, Boxhead 1-3, Aegeis 4-5, Stock), Sniper rules, and AI Commander.
[/list]

[h3]Advanced Computer AI and Hover Aces[/h3]
[list]
[*]Computers raid your economy, patrol and ambush, build gun towers at their pools, escort constructors and assault columns, and retreat wounded fighters.
[*][b]AI Commander[/b]: Roaming enemy commanders patrol their sector, coordinate raids, and taunt the human player in combat.
[*][b]Hover Aces[/b]: Craft realistically jump, elevate, and strafe mid-air during intense combat engagements (presets: Light, Medium, Flying, Vets Around).
[/list]
[img]https://i.ibb.co/wZ4kGXK7/s5bbu2ru.gif[/img]
[h2]Multiplayer & MPI Co-op[/h2]
[b]MPI co-op, Strategy PvP and ST Capture[/b] use the VRV mission DLLs. Two-client acceptance is still pending.
[list]
[*]Background automation includes field medics, scavenger pool finding, turret defense, smart pickup and group consolidation. Live multiplayer behavior still needs verification.
[*]All players in a network match must have identical VRV and VSR versions installed.
[*]Host setup and Hover Aces synchronization remain subject to two-client testing.
[/list]

[h2]Credits[/h2]
[list]
[*][b]VSR Team[/b]: General BlackDragon, Zero Angel, Feared_1, Vearie, and the VSR community.
[*][b]Asset Creators[/b]: General BlackDragon, Jayden, Aegeis, Gravey, Boxhead, ExE, and community map authors; vacuum34 for the 10 VRV maps.
[*][b]BZ2 1.3 Engine & Mission Source[/b]: Nathan Mates, Ken Miller, and BZ2 1.3 developers.
[*][b]BZCC Stock Expansion[/b]: AI_Unit (JJ173).
[*][b]ExtraUtilities2[/b]: VTrider (https://github.com/VTrider/ExtraUtilities2
https://steamcommunity.com/sharedfiles/filedetails/?id=3515140097).
[/list]
```

## Change notes

The copy of record is `steam/changenotes.en.bbcode`; the block below is a
verbatim copy of it. Pasted into the item's change notes field when the
release is published.

```
[h2]VRV 0.3.14 - Jet & Shield Update[/h2]
[list]
[*][b]Jet[/b] (Esc > Play > Jet): Alt, two keys of your choice, or Special Weapon on a craft without a special weapon, fires a thruster under the hull: 60 m/s each second for 0.6 s along the craft's own up, then a cooldown of up to 10 s, as long as the share of the burn you used. A HUD band beside the ammo gauge shows it, and works in network games too. Each race has its own soft whoosh, in the style of the early 2000s, and a thin trail of puffs in its colours.
[*][b]Shields[/b] for every craft but pilots: 10 % of the hull that takes the hits first, whole again 60 s after the last hit. Purple glints on the hull when it is hit, breaks or comes back, and a faint purple flash when yours returns. Your shield is a band along the hull gauge, as thick as the jet's, filling from the top.
[*][b]Target view[/b]: the target's hull (red; an ally's green, with its ammo in blue) along the top of the game's target camera view and its shield along the bottom, sized by your view settings and UI scale. The bar under the reticle is gone.
[*][b]Computer turrets[/b] stand on their base's Defend posts from the start: no Secure Pools in the first four minutes, nearer posts where the far ones have no ground.
[*][b]Heal All medics[/b] die last: alone, outnumbered or ahead of their side they fall back behind the friendly front; they follow a fighting patient from behind and repair nobody next to an enemy.
[*]Every wreck burns where its own mesh has a point for it; no stock crash model beside the wreck of a craft the map or a save placed. Hunters climbing cliff walls come down. Build sparks like welding sparks. VRV settings in the main menu's Options.
[/list]
[h2]VRV 0.3.13 - burnt-out wrecks, a quiet red screen, 154 splash screens[/h2]
[list]
[*][b]Wrecks[/b]: a hover or tracked craft that dies leaves its wreck, dark and burnt out, with the craft's own name. It is thrown with the craft's speed, tumbles and bounces on its hull's real shape, never stays standing on its nose, and ends in a fireball, an orange fire ring over the ground, a glowing ball, a ring that faces you and a dust splash. Tracked craft are thrown higher and flip toward where they drove (onto a side when they stood) and end in a bigger blast. Far away, a wreck's end is heard as distant thunder.
[*][b]Walkers[/b] keep their death animation and die in the heaviest blast, like a small bomb.
[*][b]Esc > Play > Screen[/b]: the red screen when you are hit - strength, length, colour (25 %, 0.1 s by default; 0 % none, also under heavy fire, from the next start) - and service and ammo pod flashes.
[*][b]154 splash screens[/b] (from 19), carried as JPEGs: 43 MB instead of 320 MB.
[*][b]Secure Pools[/b] (8) sends turrets out again; with Aggressive none went. [b]Talkative AI[/b] (computer taunts) is off by default. Turret Defend Deepness 100 %.
[/list]
[h2]VRV 0.3.12 - autonomous from the start, computer bases with their core at the back[/h2]
[list]
[*][b]Autonomous from the start[/b]: every craft of your starting force but the scavengers (they already go by themselves) takes the job a new unit of its kind would: combat craft Defend or Hunt, artillery Defend, turrets the New turrets job, service trucks Heal All. A craft you order in the first seconds keeps your order; New units Off leaves them as the game made them. Only the recycler is left for you to deploy.
[*][b]Computer bases[/b] keep power plants and other important buildings behind the recycler, close together, never ahead of its line; the base faces the nearest enemy base instead of a player flying about. The tactics' plants and relay bunkers stand behind the pool and its tower.
[*][b]Heal All base calls[/b] come sooner: recycler below 65 % (was 50 %), factory 50 % (was 30 %), any other building 35 % (was never). A profile with the old defaults takes the new ones once.
[/list]
[h2]VRV 0.3.11 - computer tactics and gun towers, Computer Scrap, splash screens[/h2]
[list]
[*][b]Computer tactics[/b]: once a computer has its factory it raids your scavengers and extractors round a flank, patrols its pools in pairs, lays ambushes on the way to its base (on Hard it also falls back through them) and fortifies its pools with gun towers paid from its own scrap. Easy plays like a new player, Medium the balanced game, Hard a veteran's.
[*][b]Gun towers for every race[/b]: ISDF builds power, a relay bunker and the tower; Scion spires; Hadean a generator and a spike; Cerberi what its tower needs. Constructors take one or two escorts, keep to their own half and turn home when outnumbered.
[*][b]Computer Scrap[/b] on the Instant Action screen: None, Low, Normal (default), High or Max. Computer Force now only sets the starting force.
[*][b]Computer turrets[/b] hold Defend posts and Secure Pools like yours, stop to answer fire on their way and no longer wander between posts. Craft stuck on a cliff wall hop to flat ground; Scion sonic cannons morph to wave only against heavy tanks.
[*][b]New turrets[/b] (Esc > VRV Orders): Defend (default), Defend Pools or Secure Pools. Secure Pools and Defend Pools send all selected turrets by default; turrets left over or without a safe pool take Defend posts, and new turrets no longer bunch on one post.
[*][b]Scavengers[/b]: Scavenge is a job of its own, and a free scavenger collects loose scrap near the base first. A hurt undeployed turret given Defend repairs before it takes its post; on Easy a hurt craft gets a "Pick up pod" marker instead of repeated Go To orders.
[*][b]APCs[/b]: 6 starts Air Raid in the Workshop item too, and VRV draws the "6 Air Raid" row; Go To Nav works; the ground wait after a drop is a setting (10-120 s, default 30 s) in Esc > VRV Heal All & APC.
[*][b]19 splash screens[/b], a different one at each start, the whole picture on 16:9 (black bars where it is wider). vacuum34's sound pack, and vacuum34's 10 maps at the top of the map lists as "(vac34) <name>".
[*]Defaults: Auto Target on, field of view 90, anisotropic filtering 16. Hover Aces Advanced never shows out-of-range values; hunters waiting at home take the first pod that appears.
[/list]
[h2]VRV 0.3.10 - APC Air Raid, soldiers that land, steady Auto Target[/h2]
[list]
[*][b]Air Raid (6 on APCs)[/b]: the APCs you order together split into squads of two or three; each squad raids a target of its own from every side: seen buildings first (extractors preferred), then heavy or slow units, then any unit. A squad moves on when its target falls; an empty APC refills its soldiers and rejoins.
[*][b]Soldiers land[/b]: at its station an APC now uses its own attack, which puts the soldiers down (before, it landed with everyone aboard). It waits while they fight the target and enemies within 120 m (90 s at most), takes them back and lifts off to circle the spot or raid on. Soldiers who cannot reach it in 25 s walk home; an APC that put nobody down lifts off after 20 s.
[*]Drop points stay level with the target, never on a ledge above the soldiers; raids skip targets at the map edge.
[*]Auto Target learns how far the game keeps a lock and no longer blinks and resets.
[*]Pitch and Steer stay at 40/70 percent: a 0 the game reported at start-up is no longer saved as your setting.
[/list]
[h2]VRV 0.3.9 - 10 vacuum34 maps, 189 maps in all[/h2]
[list]
[*][b]10 new maps by vacuum34[/b] now come with the Workshop item: Brave Lil Toaster, Gram, Hard, Illuminate, Imposter, Ramide, Special, Stable, White as Snow and Wireless. Each appears as a [VRV] map in Instant Action and in the MPI lobby; 189 maps in all.
[*]Players who copied these maps into Documents\My Games\Battlezone Combat Commander\VRV\addon by hand can delete that copy; otherwise the multiplayer list shows them twice.
[*]Gameplay and settings are the same as in 0.3.8; only the version number in the DLLs and menus changes.
[/list]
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
[*][b]Auto Target in Combat[/b] (on by default): When unassigned with no target locked, your craft locks onto the nearest visible hostile unit within 180m, prioritizing frontal targets and active attackers. Targets covered by a powered Jammer field are never acquired.
[*][b]AutoBuild at Cap[/b]: Two independent rows, one selected unit per producer. Click Recycler or Factory to choose who builds first; Cap builds then alternate and can run in parallel. A busy, missing or unpowered producer yields to the other. Defaults: Recycler Scavenger, Factory Tank, Factory first. Emergency fail-safe builds a scavenger if all mobile collectors are lost.
[*][b]New Units Autonomy[/b]: Newly constructed units immediately begin their assigned jobs (Defend, Hunt, Heal All, Find Pool) without player micro, and so does the starting force, so only the recycler is yours to deploy; New turrets picks the turret job: Defend (default), Defend Pools or Secure Pools.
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
