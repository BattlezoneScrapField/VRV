# VRV trailer plan and full feature inventory

Working document for filming the VRV 0.3.7 trailer. Its job is to miss no
feature VRV adds over stock Battlezone Combat Commander and over the original
VSR mod, and to claim none that belongs to someone else.

## 1. What may be claimed

VRV is an open replacement for the closed mission DLLs of VSR. It runs the VSR
data the player already has installed: races, units, physics, balance and
maps. On top of that VRV adds its own orders, automation, computers, screens
and fixes.

| Tag | Meaning | May the video say "VRV adds" |
|---|---|---|
| **R** | VRV's own feature | Yes |
| **R\*** | VRV's own feature, but local play, sole-host MPI, or not yet verified online | Yes, with the caveat stated |
| **V** | VSR content that VRV runs correctly | No. Say "VSR inside VRV" |
| **F** | Fix of an inherited bug | Yes, as a fix |

Scope codes:

- **IA** — Instant Action and local play.
- **H** — MPI where one player is the host.
- **N** — MPI, shared simulation for every human team.
- **L** — local input or local settings only.

## 2. Full inventory

Priority: **A** — required shot in the main trailer, **B** — montage or
caption, **C** — extra shot if time allows.

### 2.1. Entry, scale and maps

| ID | Feature | What to show | Tag | Scope | Prio |
|---|---|---|---|---|---|
| F01 | Five mission DLLs built from the public BZ2 1.3 source plus new code | "Open mission DLLs" title, repository tree, Mods screen | R | — | B |
| F02 | Install without a setup program: subscribe, Mods, play | three clicks in Steam and Mods | R | — | A |
| F03 | Separate VRV profile: pilots, saves, logs | the `Documents\...\VRV` folder | R | — | C |
| F04 | 179 `[VRV]` maps in Instant Action | scroll the map list past the counter | R | IA | A |
| F05 | Plus 10 local vacuum34 maps | `tools\Install-LocalMaps.ps1`, maps in the list | R | IA | B |
| F06 | Up to 14 computers on an FFA map | Ice Path, 14 bases, satellite view | R | IA | A |
| F07 | Every computer has its own race and alliance group | Computers & Alliances page | R | IA | A |
| F08 | FFA bases `Player_2..15` and `Enemy_2..15`; ordinary maps `Enemy_6..15` | 14-base map, then a normal strat map | R | IA | B |
| F09 | One Instant Action screen holds every setting | a full pass over the page | R | IA | A |
| F10 | MPI rules in skirmish: skills, cheats, bonus, 60 scrap, AIP timer | Difficulty / Force / Bonus controls | R | IA | A |
| F11 | Computers & Alliances sized to the map's base count | FFA 14 and an ordinary map | R | IA | A |
| F12 | Fixed the menu crash on FFA maps with 11-14 bases | opening the page on Ice Path | F | IA | C |
| F13 | Colors: player blue, primary enemy red; mirrored races stay distinct | a wide shot of a fight and bases | R | IA | A |
| F14 | IA notices use the seven-second objective timeout and hide themselves | objectives on screen | R | IA | C |
| F15 | Build version in the VRV Orders and Hover Aces titles | the menu header | R | IA | C |

### 2.2. Computer AI

| ID | Feature | What to show | Tag | Scope | Prio |
|---|---|---|---|---|---|
| A01 | VSR plan sets, Boxhead Easy/Medium/Hard, Aegeis 4/5, Stock | choosing an AI plan set | V | IA | A |
| A02 | Random weapons per hardpoint by difficulty | close-up of a CPU tank with mixed weapons | V | IA | B |
| A03 | CPU units go for repair and reload by themselves | a queue at the service bay | V | IA | B |
| A04 | Idle dispatcher: patrol, hunt, escort, turrets | CPU units spreading over the map | V | IA | B |
| A05 | Escorts guard assault units | a CPU column with its escort | R | IA | A |
| A06 | CPU service trucks repair assault units and buildings | repair at the CPU base | R | IA | B |
| A07 | An idle CPU turret guards a pool | a turret at a forward pool | R | IA | B |
| A08 | An idle CPU fighter attacks within 200 m, falls back under 30% health | a short fight near the base | R | IA | B |
| A09 | Idle APCs circle their post in the air | an APC circling with its trail | R | IA | C |
| A10 | 450 m leash: a distant unit returns to its base edge | a CPU unit driving home | R | IA | C |
| A11 | AI Commander: a named "Cmd. <name>" craft that taunts | the commander in a fight, chat line | R | IA | A |
| A12 | One lieutenant "Lt. <name>" per human player beyond the first | commander and lieutenant together | R | IA | B |
| A13 | A killed commander returns two minutes later | a respawn time-lapse | R | IA | B |
| A14 | CPU base: guns in front, production and vehicles behind, support on the flanks | a base-building time-lapse | R | IA | A |
| A15 | CPU starting defenses face the enemy | the base from the front | R | IA | B |
| A16 | CPU turrets pass the same terrain/boundary gate and recover from a bad AIP Go To | a turret going around a cliff | R | IA | C |
| A17 | CPU bases use unused Player/Enemy paths and spawnpoints without overlap | a densely packed map | R | IA | C |
| A18 | CPU recyclers deploy; units use the VSR variants | the CPU base at match start | R | IA | B |
| A19 | Hover aces: hover craft rise, bob and shoot | an aerial fight, close camera | R | IA/H | A |
| A20 | Each fixed gun cuts its zone's guard demand by 25%; pickets and new turret stations move forward as protection grows | a zone diagram and the advance | R | IA | B |
| A21 | CPU taunts come in the team's name, not "Computer Team" | the chat | R | IA | B |

### 2.3. Orders for your units

| ID | Feature | What to show | Tag | Scope | Prio |
|---|---|---|---|---|---|
| O01 | Hunt 6: attack an enemy within 250 m on the way, then hunt on | two fights along a route | R | IA/H/N | A |
| O02 | Hunt modes: Chaos, Group, Adaptive | three short scenes | R | IA | A |
| O03 | Separate cohorts and full 512/2048-unit selections | a mass order | R | IA | B |
| O04 | `edge_path` bounds; units that leave the map come back | a unit returning to the map | R | IA/H/N | B |
| O05 | Walkers and hover craft get Hunt | a walker hunting | R | IA/H/N | B |
| O06 | An idle Hunt unit is re-issued automatically | the unit moving again | R | IA/H/N | C |
| O07 | Defend 7: guards, escorts, pickets | three groups on the map | R | IA/H | A |
| O08 | Roles by weight and speed: heavy in guards, fast in escorts | the split happening | R | IA/H | B |
| O09 | A shelled extractor raises the alarm out to 350 m; a responder follows the attacker to that range | a pool under fire and the relief arriving | R | IA/H | A |
| O10 | A base attack draws two defenders per attacker, pickets first | a raid being repelled | R | IA/H | A |
| O11 | Raids on lone enemy economy up to 420 m along a safe corridor | a raid on an extractor | R | IA/H | B |
| O12 | Defend sends the hurt for repair and returns them to their post | repair and return | R | IA/H | B |
| O13 | A unit blocking a friendly line of fire steps 22 m aside | a shot passing a friendly unit | R | IA/H | A |
| O14 | A stuck unit hops free onto flat ground | a unit getting off a cliff | R | IA/H | B |
| O15 | Turret Defend 7: a perimeter around the recycler, Deepness 10-100% | turrets taking the ring | R | IA/H | A |
| O16 | Turret Defend Pools 6: turrets spread over the pools | turrets at pools | R | IA/H | A |
| O17 | Defend Pools: turrets spread over deployed pools, skip the one by the recycler, face the enemy | deployment at a pool | R | IA/H | A |
| O18 | Separate turret dispatch share for Defend Pools | the 10-100% slider | R | IA/H | B |
| O19 | A turret on its way to a pool answers a shooter and drives on | a turret under fire en route | R | IA/H | A |
| O20 | A lost pool: the turret finds another | reassignment | R | IA/H | C |
| O21 | Secure Pools 8 for combat craft and turrets | pressing 8 | R | IA/H | A |
| O22 | Secure Pools modes: Side, Mid, Aggressive | three maps or three orders | R | IA/H | A |
| O23 | Avoids guarded objectives, finds safe flanks, returns when threatened | the route around | R | IA/H | B |
| O24 | Changing menu settings leaves occupied stations in place | menu and unmoved turrets | R | IA/H | C |
| O25 | Reactive Go To: answers fire, then drives on | a unit shot at, then back on route | R | IA/H/N | A |
| O26 | Go To Nav answers fire too | a nav order and a fight | R | IA/H | B |
| O27 | Forced Go To: Ctrl+Space and Ctrl+2 | key captions, a unit driving through fire | R* | L | A |
| O28 | Follow Me with F on the reticle | F on a friendly unit | R | IA/H | B |
| O29 | Smart Pick Me Up: the healthiest unit drives, the rest go back to work | a group and one unit leaving | R | IA/H/N | A |
| O30 | Heal All 6: medics spread over the army | trucks driving after craft | R | IA/H/N | A |
| O31 | Heavy craft get two medics first; medics follow into battle | a close-up of repair under fire | R | IA/H/N | A |
| O32 | Trucks repair each other | two trucks side by side | R | IA/H/N | B |
| O33 | Base call: recycler, factory, other buildings; share of the trucks | settings and base repair | R | IA/H/N | A |
| O34 | Heal All page: Medics / Defend medics / Base | a pass over the page | R | IA | B |
| O35 | Find Pool 6: a scavenger drives to a free pool and deploys | a scavenger at a pool | R | IA/H/N | A |
| O36 | Several scavengers take different pools; after three tries they collect scrap | a group of scavengers | R | IA/H/N | B |
| O37 | Auto Service Pod 9: the recycler builds pods itself | the key caption and a pod appearing | R | IA/H | A |
| O38 | AutoBuild at Cap: separate Recycler and Factory rows, first producer, alternation, parallel builds | the page and two factories working | R | IA | A |
| O39 | AutoBuild checks tech and falls back by rank | a blocked unit choice | R | IA | B |
| O40 | AutoBuild guarantees at least one scavenger | empty economy and a new scavenger | R | IA | B |
| O41 | New units start their job: Find Pool, Heal All, Defend Pools, Defend or Hunt | a unit leaving the factory | R | IA/H | A |
| O42 | New units join the group of their type; groups merge | the group panel | R | IA/H/N | A |
| O43 | Huge group recovery: F2-F6 in teamplay, F2-F10 in FFA | the group panel | R | IA/H/N | B |
| O44 | Scavengers take safe pools on their own | a scavenger driving out to a pool | R | IA/H/N | A |
| O45 | Spread over scrap clusters, at most two per cluster | several scavengers on different piles | R | IA/H/N | B |
| O46 | Repair and resupply: health below 25% or ammo at 8% or less, pods within 750 m | a unit driving to a pod | R | IA/H/N | B |
| O47 | Auto Target: lock the nearest enemy within 180 m, prefer whoever is shooting; Jammer respected | a target lock | R | IA | A |
| O48 | Scouts reveal enemies within 450 m on radar and HUD without taking T | radar and markers | R | IA | A |
| O49 | Quiet radio: autonomous units stay silent, your orders are still answered | a before/after comparison | R | IA/H/N | A |
| O50 | "Units on these jobs report on the radio" switch | the menu | R | IA | C |

### 2.4. Menus, settings and convenience

| ID | Feature | What to show | Tag | Scope | Prio |
|---|---|---|---|---|---|
| U01 | Esc > Play > VRV Orders page | a full pass | R | IA | A |
| U02 | Orders and Heal All buttons at the lower right of Play | clicking through | R | IA | B |
| U03 | Orders / Play / Heal radios remember the Esc landing page | switching and reopening Esc | R | IA | B |
| U04 | Hover Aces: 8 settings per side, presets, live changes, Advanced | sliders and a fight | R | IA/H | A |
| U05 | VRV Orders, Heal All and Aces settings survive a restart | restart and menu | R | IA | B |
| U06 | AutoBaseNav: a Base NAV at the recycler's first drop-off, survives save/load | the nav on the map | R | IA | A |
| U07 | Analog Pitch 40% and Steer 70% by default | Input > Movement | R | — | C |
| U08 | Role rows: Defend 7, Secure 8, Auto Pod 9; medics and scavengers get their own | the command panel, row by row | R | IA/H | A |
| U09 | VRV.log: mode, placement, plans, orders; live watchdog | the log window beside the game | R | — | B |
| U10 | Restore VRV defaults in MPI | the button | R | H | C |
| U11 | Two or more missions in one game session | returning to the menu and starting again | F | — | B |
| U12 | Defend, Defend Pools, Secure Pools and Hunt survive save/load | save, load, units still on station | R | IA/H | A |

### 2.5. VSR content VRV runs

These may be shown, but caption them "VSR", never "VRV adds".

| ID | Feature | What to show | Tag | Scope | Prio |
|---|---|---|---|---|---|
| V01 | Four VSR modes: Standard, Plus, Experimental, Stock | switching the mode | V | IA | A |
| V02 | Portals | a craft passing through | V | Experimental | B |
| V03 | Attached weapons and objects | a volley from a carrier | V | IA | B |
| V04 | Cerberi Demon and its drones | the carrier and a drone wave | V | IA | B |
| V05 | Recycler undeploy, deploy animations, VSR morph tanks | the turn and the morph | V | IA | C |
| V06 | DLLAnchor: a slowing swarm | a hit and the speed loss | V | IA | C |
| V07 | PerceivedTeam, ReplaceOnDeath, patrols, minelayers, hunt units | ODF units in a fight | V | IA | C |
| V08 | 1024 loose-scrap cleanup | a packed scrap field | V | IA | C |
| V09 | ST options: sniper, friendly fire, loose scrap, formation, respawn invulnerability, allied ship, rejoin restore | the lobby pages | V | ST | B |
| V10 | ST Capture: points, perks, holding, victory on all points | capturing a point | V | ST | A |
| V11 | MPI on strat maps, FFA MPI, thug/commander, alliances | lobby and battle | V | MPI | A |
| V12 | Deathmatch: the player's race pilot, pilot respawn | deathmatch | V | DM | C |
| V13 | Base hull panel: recycler, factory, armory, comm tower | the bottom panel | V | ST | C |
| V14 | VSR physics, balance, races, units and maps | wide beauty shots | V | all | A |

### 2.6. Fixes, saves and networking

| ID | Feature | What to show | Tag | Scope | Prio |
|---|---|---|---|---|---|
| X01 | Fixed a dangling pointer in DllBase: several missions without a crash | two missions in a row | F | — | B |
| X02 | Custom taunts actually load | CPU chat | F | IA | B |
| X03 | FFA game over: the last side standing wins, not the first one out | the victory screen | F | FFA | B |
| X04 | AIP `stock13_` replaced with the existing `stock_` | a CPU running a plan | F | IA | C |
| X05 | Comm bunker and armory counters only count the CPU's own team | a CPU base without false plan switches | F | IA | C |
| X06 | Fixed an out-of-bounds read in scavenger cleanup | a long game | F | IA | C |
| X07 | Fixed division by zero in the MPI scrap bonus | MPI with many players | F | MPI | C |
| X08 | Team checks fixed in deathmatch, StratCTF, MPInstant, Strategy02 | stability | F | all | C |
| X09 | Internet MPI: selected batch converted from visual world to simulation handles | an order in Internet MPI | R | MPI | B |
| X10 | MPI preload list `MPIVSRCheck.odf`, no late-loading warnings | a clean log | R | MPI | C |
| X11 | Sole host gets Hunt/Defend/Secure, Defend Pools, Heal All, Find Pool and Auto Pod | the command panel in MPI | R | H | A |
| X12 | MPI autonomy shared by every human team: Heal All, Find Pool, Hunt, Defend Pools, reactive Go To, new units, scavengers, groups | two human slots, units working | R | N | A |
| X13 | MPI Esc > Game offers VRV Orders, Heal All and Aces | the menu in MPI | R | H | B |
| X14 | Pick Me Up windows are separate per team | two teams | R | N | C |
| X15 | Rejoining a player restores position, ship, weapons, ammo and score | a rejoin | V | MPI | B |
| X16 | Save tails HNT1-HNTC, DEF1-DEF3, HVA3-HVA4; handle conversion | loading an older save | R | — | C |
| X17 | One exclusive page controller: Orders and Heal never leave another page open | fast switching | F | IA | C |
| X18 | Auto Target and scout painting skip targets under a powered Jammer | radar and Jammer | R | IA | B |
| X19 | Constructors keep their native radio acknowledgement, without a second synthesized reply | building placement | R | — | C |

## 3. Main trailer, 120 seconds

| Time | Scene | Features | On-screen caption |
|---|---|---|---|
| 0:00-0:06 | Cold open: battle panorama, then the VRV title | V14 | "VRV. The VSR you were promised" |
| 0:06-0:16 | Install: Steam, Mods, VRV; the `[VRV]` map list | F02, F04 | "179 maps. No installer" |
| 0:16-0:28 | Ice Path, 14 computers, satellite view, blue against red | F06, F07, F13, F11 | "Up to 14 computers. Their own races and alliances" |
| 0:28-0:40 | AI Commander and lieutenant, a taunt in chat, hover aces in a fight | A11, A12, A19 | "The computer has a name" |
| 0:40-0:52 | CPU base: guns in front, factories behind; escort, repair, pool turret | A14, A15, A05, A06, A07 | "The AI builds, repairs and guards" |
| 0:52-1:06 | Defend 7: guards, escorts, pickets; a shelled extractor and the relief | O07, O08, O09, O10, O13 | "Defend: three roles, one order" |
| 1:06-1:18 | Secure Pools 8: three modes, avoiding guards; turrets 6 take pools | O21, O22, O23, O16, O17, O19 | "Secure Pools: the map under control" |
| 1:18-1:30 | Reactive Go To: shot at, fights back, drives on; Ctrl+Space | O25, O26, O27 | "A Go To that shoots back" |
| 1:30-1:42 | Heal All: medics on heavies, repair under fire, base call; Find Pool; Auto Pod 9 | O30, O31, O33, O35, O37 | "The army heals itself" |
| 1:42-1:52 | AutoBuild, new-unit jobs, groups, Auto Target, scouts, quiet radio | O38, O41, O42, O47, O48, O49 | "Less micro" |
| 1:52-2:00 | Montage: portals, ST Capture, MPI, save/load; end card | V01, V10, V11, X11, X12, U12 | "VSR inside. VRV on top. Subscribe and play" |

### Short version, 30 seconds

1. 0-3 s: VRV title.
2. 3-8 s: 14 computers, blue against red.
3. 8-13 s: hover aces and the AI Commander.
4. 13-18 s: Defend 7 and the shelled extractor.
5. 18-23 s: Secure Pools 8 and turrets at pools.
6. 23-27 s: Heal All and Find Pool.
7. 27-30 s: AutoBuild and "Subscribe, Mods, VRV".

## 4. Filming checklist

- [ ] Record the install: Steam Workshop, Mods, VRV, restart.
- [ ] Film the `[VRV]` map list and scroll to the end so the scale shows.
- [ ] Ice Path: 14 computers, Computers & Alliances page, satellite view.
- [ ] An ordinary strat map: `Enemy_6..15`, then an FFA map: `Player_2..15`.
- [ ] Colors: player blue, primary enemy red, allies one color.
- [ ] AI Commander: name, lieutenant, taunt in chat, return after death.
- [ ] Hover aces: Vets Around preset, height and bob, then a live change in Esc.
- [ ] CPU base: construction, guns in front, production behind, escort and repair.
- [ ] Defend 7: guards at deployed pools, escorts with moving scavengers,
      pickets in front of the base.
- [ ] A long-range shelling of an extractor: alarm, relief, pursuit of the shooter.
- [ ] Secure Pools 8: Side, Mid, Aggressive; a route around a guarded pool.
- [ ] Turret Defend Pools 6: pools, spread, facing the enemy.
- [ ] Reactive Go To: fired on en route, answer, return to the route.
- [ ] Ctrl+Space: a unit driving through fire.
- [ ] Heal All: spread over heavies, repair under fire, base call.
- [ ] Find Pool: several scavengers at different pools.
- [ ] Auto Service Pod 9: a pod appearing at the recycler.
- [ ] AutoBuild: two rows, first producer, two units in parallel.
- [ ] A new unit leaving the factory and starting its job.
- [ ] Smart Pick Me Up: a group, one unit driving, the rest back at work.
- [ ] Auto Target and scout painting.
- [ ] VRV Orders and Heal All: pages and sliders.
- [ ] Save/load: Defend and Defend Pools stay on station.
- [ ] Two missions in a row without restarting the game.
- [ ] ST Capture: a point and a perk.
- [ ] MPI: sole host, command panel, then shared autonomy.
- [ ] VSR Experimental: a portal; Cerberi: Demon and drones (caption VSR).
- [ ] End card: VRV, VSR, eight packs, GitHub.

## 5. What not to show or promise

- Do not call portals, Demon, ST Capture, VSR modes or VSR maps "VRV
  features". They are VSR data that VRV runs.
- Do not present two-client network play as verified: two clients and late
  join are unconfirmed.
- Do not show the custom tactical rows on a second client: they switch off
  when another player joins.
- Do not promise network transport for live Esc settings, AutoBuild or Auto
  Pod: these are local or sole-host features.
- Do not promise forced Go To online: Ctrl+Space and Ctrl+2 are local inputs.
- Do not show map Lua scripts as working: Lua next to a mission DLL is not
  ported.
- Do not present stock Hold 4 or other unchanged stock commands as an
  improvement.
- Do not show VSR features with `wip` status as verified in play.

## 6. Release coverage map

| Release | Covered by this plan |
|---|---|
| 0.0.1 | F01, F04, F06-F08, F09-F12, A01-A10, A11-A13, A17, A18, A21, O01, O25, O30, O35, O36, U09, U11, V01-V14, X01-X08, X15, X16 |
| 0.1.0 | O07, O15, O16, O25-O27, A19, X02 |
| 0.2.1 | O06, O30-O34, O41, O42, O44, O49, O50, U01, U08, O37 |
| 0.2.2 | O47, O29, O42, O38-O40, O21-O24, O48, O05, O13, O46, O11, O45, A11-A13, O49 |
| 0.2.5 | O21-O24, O18, O44 |
| 0.2.6 | O07-O20, O25-O27, O37, O49, F05 |
| 0.3.0 | U02, U03, U05, O02-O04, O22-O24, O14, O42, O43, U12, X14 |
| 0.3.1 | F02, X11-X13, X09, X10, F03 |
| 0.3.2 | U04, X13, O49, A19 |
| 0.3.3 | U10, F15, O49, A19 |
| 0.3.4 | O15, O28 |
| 0.3.5 | U04, A19 |
| 0.3.6 | X17, U08, O41 |
| 0.3.7 | O09, O10, O13, O15, O17, O24, O37, O38, F13, F14, O29, O47, O48, A14, A15, A16, A20, U06, U07, X18, X19 |

## 7. Sources

- `vrv/README.md`, "What changes".
- `vrv/CHANGELOG.md`, entries 0.0.1-0.3.7.
- `vrv/docs/CONTROLS.md`.
- `vrv/docs/BEHAVIOR_SPEC.md`.
- `vrv/docs/CHANGES.md`.
- `vrv/docs/releases/v0.2.1.md` through `v0.3.7.md`.
- `vrv/docs/MPI_FIXES.md`, `vrv/docs/IDEAS_StockExpansion.md`.
- `vrv/workshop/media/README.md`, "Shot list" and "Trailer".
- `vrv/workshop/steam/description.en.bbcode`.
