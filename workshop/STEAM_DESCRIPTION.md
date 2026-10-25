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
VRV - Vacuum Recycler Variant 0.3.17
```

## Short description

```
VRV - Vacuum Recycler Variant: Instant Action skirmishes on 189 multiplayer maps, up to 14 computers, hover aces, field medics and autonomous economy defense. Defend 7, Secure Pools 8, Recycler Auto Pod 9, APC Air Raid 6; 0.3.16 Jet & Shield Update: a thruster jet with each race's own sound and trail, shields for every craft, and hull, shield and ammo bars on the target view, at every HUD scale. Open source: gitlab.com/vacuum34/vrv
```

## Description

```
[img]https://i.ibb.co/2YPvk7cQ/otd546d2.png[/img]
[h1]VRV - Vacuum Recycler Variant[/h1]

[h2]WARNING: 100% AI-WRITTEN CODE. YES, REALLY.[/h2]
[b]100% of the new VRV-specific code was written by AI. Existing third-party source is credited below. I provide the ideas, requirements, decisions and gameplay checks. I am not pretending I hand-coded the mod.[/b]

Do I understand everything the AI writes? [b]No.[/b] Do I personally audit every change? [b]No.[/b] I request features, AI implements them, and I test what I can. A match running without exploding does not prove the code is safe, correct or sane.

Someone pointed out that subscribers deserve this warning [b]before[/b] installing. They were right. I have nothing to hide. If you came for hand-crafted C++ from a developer who understands every pointer, wrong Workshop page.

[b]Potential risks:[/b] crashes, save or match problems, desyncs, unexpected behavior and undiscovered bugs. I cannot guarantee safety or stability. If you do not trust AI-written, not-fully-human-audited code, [b]please do not install VRV.[/b] That's a reasonable choice, not a personal insult.

[b]Why publish it anyway?[/b] To make childhood game ideas playable. AI writes the code; I choose the goals and own the decision to release it. The source is public. No fake hand-crafted label and no imaginary safety certificate.

[h2]What VRV Actually Does[/h2]
[b]Custom mission DLLs for VSR:[/b] Instant Action, MPI Co-op, Strategy and ST Capture. [b]189 maps, up to 14 AI computers[/b], autonomous logistics, tactical orders, computer opponents and hover aces. Full IA-to-MPI feature parity is still in development.

VRV uses your existing [url=https://steamcommunity.com/sharedfiles/filedetails/?id=1325933293]VSR[/url] physics, balance, races, units and map assets. It supplies replacement mission DLLs based on BZ2 1.3 mission source and newly generated code. VSR, its asset packs and stock-game files are not redistributed or patched by VRV.

[b]Source, build instructions, credits and licenses:[/b] [url=https://gitlab.com/vacuum34/vrv]gitlab.com/vacuum34/vrv[/url]

[h2]What is new in 0.3.17[/h2]
[img]https://i.ibb.co/W46m2nmC/4jyf4am7.gif[/img]
[list]
[*][b]MPI Tactical & AutoBuild[/b]: Producer AutoBuild (0) and Recycler Auto Pod (9) toggle cleanly in multiplayer with instant caption refresh.
[*][b]Command ABI[/b]: Fixed x86 bool AL return, keeping keys 1-0 and Tab/Space working in release builds.
[*][b]Perimeter Ring[/b]: Secure Pools in Aggressive mode (now default) rings enemy bases outside defense range.
[*][b]Turret Repairs[/b]: Deployed Defend turrets retreat for repairs and return to post.
[*][b]Score Guard[/b]: Fixed negative score bug (-2147483647) with ODF cost fallback.
[/list]
[img]https://i.ibb.co/3YdhXyht/ff4f404q.gif[/img]

[h2]Controls & Tactical Orders[/h2]
Direct hotkeys add orders to the command panel. Manual orders override autonomous assignments.
[img]https://i.ibb.co/PZWPsqnQ/ql50flhx.png[/img]
[img]https://i.ibb.co/spC8pKWd/0ypbm015.gif[/img]

[h3]Essential Hotkeys[/h3]
[list]
[*][b]7 - Defend (combat craft/artillery):[/b] guard extractors, escort scavengers, patrol base edges, intercept raiders and attack isolated enemy economy.
[*][b]8 - Secure Pools (combat craft/turrets):[/b] secure open scrap pools, flank around the center and attack exposed enemy extractors. Turrets face the enemy.
[*][b]9 - Auto Service Pod (Recycler):[/b] deploy pods every 5-15s when idle and stocked; stops at 8 nearby pods.
[*][b]Space - Reactive Go To:[/b] fight attackers on the way, then resume movement.
[*][b]Ctrl+Space - Forced Go To:[/b] ignore enemies and keep moving.
[*][b]Ctrl+2 / Nav# - Forced Go To Nav:[/b] reach the designated beacon without fighting.
[*][b]Slot 5 - Smart Pickup:[/b] from a group of 2+ units, the healthiest eligible craft responds; others return to their jobs.
[/list]

[h3]Command Slot 6 - Autonomous Roles[/h3]
[list]
[*][b]Combat Craft - Hunt:[/b] patrol and engage enemies within 250m; support heavies and walkers.
[*][b]Scavenger - Find Pool:[/b] claim a safe pool or collect loose scrap.
[*][b]Service Truck - Heal All:[/b] distribute medics among troops (two for heavies), repair allies and fall back when the base is critically damaged.
[*][b]Turret - Defend Pools:[/b] send your chosen percentage of turrets to forward pools.
[*][b]APC - Air Raid:[/b] form 2-3-unit teams that raid different enemy targets; economic buildings first.
[/list]

[h3]Autonomous Battlefield Behavior[/h3]
[list]
[*][b]Anti-Stuck & Friendly Fire:[/b] stuck units move to clear ground; friendly units can step out of firing lines.
[*][b]Self-Service:[/b] Defend/Hunt units below 25% hull or 8% ammo seek repair/rearm, then resume duty.
[*][b]Smart Scavenging:[/b] limit crowding at scrap piles and spread to available fields.
[/list]

[h3]VRV Orders Menu (Esc > Play > VRV Orders >>)[/h3]
[list]
[*]Separate [b]Defend Pools / Secure Pools[/b] turret dispatch sliders (10%-100%, default 100%).
[*][b]Auto Target:[/b] acquire nearby visible enemies within 180m when unassigned.
[*][b]AutoBuild at Cap:[/b] produce selected combat craft with full scrap, or replace a lost scavenger.
[*][b]New Unit Autonomy & Groups:[/b] automatically assign fresh units to jobs and matching groups.
[*][b]Quiet Radio:[/b] silence automated chatter but keep player command confirmations.
[*][b]Heal All:[/b] choose medic follow policies and base-repair thresholds.
[/list]
[b]Hover Aces settings:[/b] Esc > Play > Advanced, eight options per side.

[img]https://i.ibb.co/prhKwncZ/lk9ldxlh.png[/img]
[img]https://i.ibb.co/8LYgccLd/1r8o7e8t.gif[/img][img]https://i.ibb.co/Xf7jGntS/1xqs4eej.png[/img]

[h2]Instant Action - 189 Maps[/h2]
[list]
[*][b]189 skirmish maps:[/b] 179 from VSR, Aegeis and Gravey packs, plus 10 VRV maps by vacuum34.
[*][b]Up to 14 AI computers[/b] on supported FFA layouts; race choices, alliances, co-op allies and free-for-all play.
[*][b]Custom setup:[/b] difficulty, computer scrap, AI bonuses, player force, VSR mode, AI plans (VSR, Boxhead 1-3, Aegeis 4-5, Stock), sniper rules and AI Commander.
[/list]

[h3]Computer AI & Hover Aces[/h3]
[list]
[*]Enemies raid the economy, patrol, ambush, guard pools, escort constructors and assaults, and withdraw damaged forces.
[*][b]AI Commander:[/b] roaming commanders coordinate attacks and taunt opponents.
[*][b]Hover Aces:[/b] jumping, elevating and aerial strafing; Light, Medium, Flying and Vets Around presets.
[/list]
[img]https://i.ibb.co/wZ4kGXK7/s5bbu2ru.gif[/img]

[h2]Multiplayer / MPI Co-op - Experimental[/h2]
[b]MPI Co-op, Strategy PvP and ST Capture use VRV mission DLLs, but two-client acceptance is NOT complete.[/b] Autonomous roles are implemented; sync and host setup still need real-player validation. Every participant must use matching VRV and VSR versions. Expect bugs and desyncs; do not treat a successful solo test as multiplayer certification.

[h2]Credits & Attribution[/h2]
[list]
[*][b]VSR:[/b] General BlackDragon, Zero Angel, Feared_1, Vearie and the wider VSR community.
[*][b]Maps & assets:[/b] General BlackDragon, Jayden, Aegeis, Gravey, Boxhead, ExE, community creators; vacuum34 (10 VRV maps).
[*][b]BZ2 1.3 mission source:[/b] Nathan Mates, Ken Miller and the original developers.
[*][b]BZCC Stock Expansion:[/b] AI_Unit (JJ173).
[*][b]ExtraUtilities2 references:[/b] VTrider - [url=https://github.com/VTrider/ExtraUtilities2]source[/url] / [url=https://steamcommunity.com/sharedfiles/filedetails/?id=3515140097]Workshop[/url] - consulted as a reference while exploring BZCC extensions. The checked VRV package does not bundle or load the EXU2 library..
[/list]

[b]Bottom line:[/b] VRV-specific code: 100% AI-written. Human direction and release decision. No complete independent human code audit. Inspect the source, consider the risks, decide for yourself.
```

## Change notes

The copy of record is `steam/changenotes.en.bbcode`; the block below is a
verbatim copy of it. Pasted into the item's change notes field when the
release is published.

```
[h2]VRV 0.3.17 - tactical automation and perimeter defense[/h2]
[list]
[*][b]MPI Tactical & AutoBuild[/b]: Producer AutoBuild (0) and Recycler Auto Service Pod (9) toggle reliably in multiplayer across worlds with immediate caption updates.
[*][b]Command Input ABI[/b]: Native command dispatch fixed for release builds, keeping keys 1-0 and Tab/Space working in every build configuration.
[*][b]Perimeter Defense[/b]: Secure Pools in Aggressive mode (now default) forms an evenly spaced ring of turrets around enemy bases outside defensive weapon reach.
[*][b]Defend Turret Repairs[/b]: Damaged Defend turrets retreat to nearby service trucks or depots for repair and return to station.
[*][b]Extreme Score Guard[/b]: Fixed the negative score bug (-2147483647) on kills with proper ODF cost fallback.
[*][b]Betty Radio Mute[/b]: Betty Off toggle in Instant Action and MPI silences spoken radio announcements and clears queued events.
[/list]
[h2]VRV 0.3.16 - network games[/h2]
[list]
[*][b]No stalls[/b]: a network game loads every kind of object before it starts; VRV's wrecks, jet puffs and shield glints loaded later and the game hitched at the first of each (console: UHOH: MP late-loading). They load with the game now.
[*][b]With other players[/b]: Auto Target only in local games and for a sole host (it set the target on one machine only); every team's Secure Pools mode and every shield reach a joining player correctly.
[*]The main menu's VRV settings no longer print Error : (col 15) Numeric value required.
[*]Known: a jet burn in a network game can show a small jump (the game simulates your craft ahead without the push).
[/list]
[h2]VRV 0.3.15 - the HUD at every scale[/h2]
[list]
[*][b]HUD at every scale[/b]: the jet's band by the ammo gauge, your shield's band along the hull gauge and the target's bars along the target view are made for the HUD scale the game started with (Options, 1.0 to 5.0): every piece on whole pixels, each texture as many pixels as it is drawn. At 2.0 they look as before; the target's bars meet the view's edges to the pixel at any scale.
[*][b]After a HUD scale change[/b] the game restarts itself; VRV then wrote into the main game profile instead of its own VRV profile, lost its HUD and files for that mission and left its splash screen and Options screen in the main profile's addon folder. VRV now always uses its own profile and removes those files.
[/list]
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
