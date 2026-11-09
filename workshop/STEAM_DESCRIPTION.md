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
VRV - Vacuum Recycler Variant 0.3.20
```

## Short description

```
VRV - Vacuum Recycler Variant: Instant Action skirmishes on 189 multiplayer maps, up to 14 computers, hover aces, field medics and autonomous economy defense. Defend 7, Secure Pools 8, Recycler Auto Pod 9, APC Air Raid 6; 0.3.16 Jet & Shield Update: a thruster jet with each race's own sound and trail, shields for every craft, and hull, shield and ammo bars on the target view, at every HUD scale. Open source: gitlab.com/vacuum34/vrv
```

## Description

```
[img]https://i.ibb.co/WN1dcmBP/afblbbkk.png[/img]
[h1]VRV - Vacuum Recycler Variant[/h1]

[h2]WARNING: 100% AI-WRITTEN CODE. YES, REALLY.[/h2]
[b]Every line of new VRV code was hammered out by a machine. Third-party source is credited below. I bark orders, set rules, and playtest. I won't pretend I hand-coded this by candlelight.[/b]

Do I understand every C++ line the AI spat out? [b]Hell no.[/b] Do I audit every change? [b]No.[/b] I demand features, the toaster writes code, and I see if the match explodes. A match finishing without a crash doesn't mean the code is safe or sane - just that we got lucky.

Someone said players deserve this warning [b]before[/b] subscribing. Dead right. If you want artisanal C++ from a greybeard who knows every pointer by name, wrong Workshop page, pal.

[b]Risks:[/b] crashes, borked saves, desyncs, cursed unit behavior, and bugs big enough to eat a Walker. Zero stability guarantees. Don't trust unaudited robot code? [b]Don't install VRV.[/b] Common sense, no hard feelings.

[b]Why publish it?[/b] To play my childhood game ideas before I die of old age. AI swings the shovel; I point where to dig and own the release. Source is public. No fake "hand-crafted" stickers.

[h2]What VRV Actually Does[/h2]
[b]Supercharged mission DLLs for VSR:[/b] Instant Action, MPI Co-op, Strategy, ST Capture. [b]189 maps, up to 14 AI maniacs[/b], autonomous logistics, tactical orders, ruthless bots, and Hover Aces. Full IA-to-MPI parity is still on the anvil.

VRV runs on your existing [url=https://steamcommunity.com/sharedfiles/filedetails/?id=1325933293]VSR[/url] physics, balance, races, units, and maps. It swaps in replacement mission DLLs built on BZ2 1.3 source and AI code. No VSR or stock files are patched or repackaged.

[b]Source, build docs, credits & licenses:[/b] [url=https://gitlab.com/vacuum34/vrv]gitlab.com/vacuum34/vrv[/url]

[h2]What is new in 0.3.20[/h2]
[b]Use Steam's "Default Public Version" (2.0.185).[/b] Two-player MPI and late join are still under test.
[img]https://i.ibb.co/W46m2nmC/4jyf4am7.gif[/img]
[list]
[*][b]Killfeed & Announcer[/b]: every unit and building of every race has a picture, blast kills get their row. The announcer ships without voices and stays silent unless you have your own.
[*][b]More FPS[/b]: far models use coarser copies made on your own PC; frames took about 30% less time in a test with about 1000 objects.
[*][b]Satellite[/b]: sees the whole map, RTS controls, minimap turns with the camera.
[*][b]Ctrl+. panel[/b]: HUD layout, colours, radar styles and a Font Tool. A font family goes on all text at once, no restart.
[*][b]Keyboard[/b]: every menu, Esc pages and pop-ups included, works from the keyboard. New and still being tested in play.
[*][b]Meaner computers[/b]: all guns fire, mortars hit, the recycler deploys on one order instead of wandering for minutes.
[*][b]Fixes[/b]: Ctrl+. no longer kicks you out of fullscreen, far turrets no longer look folded, wrecks keep their motion and fly from the killing blow.
[/list]
[img]https://i.ibb.co/3YdhXyht/ff4f404q.gif[/img]

[h2]Controls & Tactical Orders[/h2]
Hotkeys wire orders straight to the command panel. Manual orders override autonomous jobs.
[img]https://i.ibb.co/PZWPsqnQ/ql50flhx.png[/img]
[img]https://i.ibb.co/spC8pKWd/0ypbm015.gif[/img]

[h3]Essential Hotkeys[/h3]
[list]
[*][b]7 - Defend (combat/artillery):[/b] guard extractors, escort scavs, patrol base edges, intercept raiders, chew up isolated enemy economy.
[*][b]8 - Secure Pools (combat/turrets):[/b] lock down open pools, flank center, smash exposed extractors. Turrets auto-face enemies.
[*][b]9 - Auto Service Pod (Recycler):[/b] spits out pods every 5-15s when idle and funded; stops at 8 nearby pods.
[*][b]Space - Reactive Go To:[/b] slap attackers along the way, then keep marching.
[*][b]Ctrl+Space - Forced Go To:[/b] ignore enemies and haul ass straight to the point.
[*][b]Ctrl+2 / Nav# - Forced Go To Nav:[/b] sprint to the nav beacon without stopping for a bar fight.
[*][b]Slot 5 - Smart Pickup:[/b] in a 2+ unit group, only the healthiest craft fetches the crate; others get back to work.
[/list]

[h3]Command Slot 6 - Autonomous Roles[/h3]
[list]
[*][b]Combat Craft - Hunt:[/b] Adaptive by default; Chaos and Group remain selectable.
[*][b]Scavenger - Find Pool:[/b] claim a safe pool or vacuum loose scrap.
[*][b]Service Truck - Heal All:[/b] Base repair by default; select Medics or Defend medics to assign patients.
[*][b]Turret - Defend Pools:[/b] send your chosen % of turrets to forward pools.
[*][b]APC - Air Raid:[/b] 2-3 unit hit squads strike separate targets, economy first.
[/list]

[h3]Autonomous Battlefield Behavior[/h3]
[list]
[*][b]Anti-Stuck & Friendly Fire:[/b] wedged units wiggle free; friendlies step out of your firing line.
[*][b]Self-Service:[/b] Defend/Hunt units below 25% hull or 8% ammo find a medic/ammo pod, then return to the front.
[*][b]Smart Scavenging:[/b] stops scrap dogpiles and spreads scavs across open fields.
[/list]

[h3]VRV Orders Menu (Esc > Play > VRV Orders >>)[/h3]
[list]
[*]Separate [b]Defend / Secure Pools[/b] turret sliders (10%-100%, default 100%).
[*][b]Auto Target:[/b] idle units lock onto visible enemies within 180m.
[*][b]AutoBuild at Cap:[/b] burn full scrap on chosen combat craft, or auto-replace dead scavs.
[*][b]New Unit Autonomy & Groups:[/b] fresh units auto-join jobs and groups.
[*][b]Quiet Radio:[/b] mutes bot chatter, keeps manual order confirmations.
[*][b]Heal All:[/b] set medic follow rules and base-repair thresholds.
[/list]
[b]Hover Aces settings:[/b] Esc > Play > Advanced, 8 toggles per side.

[img]https://i.ibb.co/prhKwncZ/lk9ldxlh.png[/img]
[img]https://i.ibb.co/8LYgccLd/1r8o7e8t.gif[/img][img]https://i.ibb.co/Xf7jGntS/1xqs4eej.png[/img]

[h2]Instant Action - 189 Maps[/h2]
[list]
[*][b]189 skirmish maps:[/b] 179 from VSR, Aegeis & Gravey packs + 10 VRV maps by vacuum34.
[*][b]Up to 14 AI bots[/b] on FFA layouts; races, alliances, co-op, and pure free-for-all carnage.
[*][b]Custom setup:[/b] difficulty, bot scrap, AI bonuses, starting force, VSR mode, AI plans (VSR, Boxhead 1-3, Aegeis 4-5, Stock), sniper rules, AI Commander.
[/list]

[h3]Computer AI & Hover Aces[/h3]
[list]
[*]Bots raid economy, patrol, ambush, guard pools, escort constructors/assaults, and pull damaged units back.
[*][b]AI Commander:[/b] roaming commanders coordinate pushes and talk trash.
[*][b]Hover Aces:[/b] bunny-hopping, climbing, air-strafing bots (Light, Medium, Flying, Vets Around presets).
[/list]
[img]https://i.ibb.co/wZ4kGXK7/s5bbu2ru.gif[/img]

[h2]Multiplayer / MPI Co-op - Experimental[/h2]
[b]MPI Co-op, Strategy PvP, and ST Capture run VRV DLLs, but two-client testing is NOT done.[/b] Roles work; sync and host setup need live human guinea pigs. All players MUST run matching VRV and VSR versions. Expect bugs and desyncs - a clean solo run doesn't certify multiplayer.

[h2]Credits & Attribution[/h2]
[list]
[*][b]VSR:[/b] General BlackDragon, Zero Angel, Feared_1, Vearie & the VSR community.
[*][b]Maps & assets:[/b] General BlackDragon, Jayden, Aegeis, Gravey, Boxhead, ExE, community creators; vacuum34 (10 VRV maps).
[*][b]BZ2 1.3 mission source:[/b] Nathan Mates, Ken Miller & original devs.
[*][b]BZCC Stock Expansion:[/b] AI_Unit (JJ173).
[*][b]ExtraUtilities2 references:[/b] VTrider - [url=https://github.com/VTrider/ExtraUtilities2]source[/url] / [url=https://steamcommunity.com/sharedfiles/filedetails/?id=3515140097]Workshop[/url] - consulted as reference. VRV does not bundle or load EXU2.
[/list]

[b]Bottom line:[/b] 100% robot code. 100% human direction. Zero full human code audits. Check the source, weigh the risks, play at your own peril.

VRV is an independent fan project. It is not made, endorsed or supported by the VSR team or by Rebellion. All credit for VSR, its packs and the original game belongs to their authors.
```

## Change notes

The copy of record is `steam/changenotes.en.bbcode`; the block below is a
verbatim copy of it. Pasted into the item's change notes field when the
release is published.

```
[h2]VRV 0.3.20 - every kill has a picture[/h2]
[list]
[*]Fixed sustained FPS drops with large Hunt/Defend groups: formation placement and AI Jet obstacle checks no longer reopen the same hull definitions repeatedly.
[*]Fixed Force Morph/Unmorph captions overlapping Defend (7) and Secure Pools (8).
[*]Killfeed: a picture for every destroyable kind of every race, drawn from your own files where the game has none. Rows for buildings, blasts and pilotless deaths.
[*]Announcer: three event systems, Humiliation; bombers and blasts count. VRV ships no voices: it stays silent unless you have your own.
[*]Far models get coarser copies, made once on your PC and kept in the profile. Frames took about 30% less time in a test with about 1000 objects. Models that unfold, such as turrets, keep the full model.
[*]Satellite: the whole map stays visible, RTS selection and Shift+click queues, the minimap turns with the camera.
[*]Ctrl+. panel: HUD layout, colours, radar styles. It no longer leaves fullscreen.
[*]Font Tool: 93 families. A family goes on all text at once and is in use at once, no Restart.
[*]Menus work from the keyboard: every page, the Esc menu and pop-ups included. New and still being tested in play.
[*]Computer craft fire every gun and pick their weapons; tank mortars hit what they aim at; the computer's recycler deploys on one order.
[*]Wrecks keep the craft's motion and fly from the killing blow. Explosion sound wave. Weapon effects nearer BZ2.
[*]Editor: Ctrl+K, live brush, mirror, VSR's ships and buildings listed.
[/list]
Checked: the full automated suite and single-player games on this build, except the keyboard, which only the suite has passed so far. Two-client games and late join are not accepted yet; no full IA/MPI parity claim.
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
