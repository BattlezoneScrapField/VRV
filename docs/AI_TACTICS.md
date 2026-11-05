# Computer tactics

The computer teams of a skirmish play their AIP plans (VSR's `vsr_` plans in
Instant Action) and, on top of them, VRV's own tactics
(`src/shared/CpuTactics.cpp`). The AIP builds the base and sends its
assaults; the tactics add what an AIP cannot do: flank raids, patrols,
ambushes, towers at the right places and a game sense that follows the
match. Turrets of the computer teams use the player's Defend and Secure
Pools jobs (`UnitDefense`).

## Settings (Instant Action screen)

| Row | What it does |
|---|---|
| Difficulty | The computers' brain: Easy, Medium or Hard (below), and their skill as before. |
| Computer Scrap | The computers' own income on top of their pools: None 0, Low 45, Normal 90 (default), High 180, Max 360 scrap a minute. It replaces the old force-based bonus, so Computer Force only sets the starting force. Variable `options.instant.bool21` (0 Normal, 1 None, 2 Low, 3 High, 4 Max). |

The rows are on the main page, so they apply to every VSR mode (Standard,
Plus, Experimental, Stock). Maps without VRV's pages keep the force-based
income. MPI uses the brain of its skill setting and its own income.

## The brains

| | Easy | Medium | Hard |
|---|---|---|---|
| For | a new player | an experienced player, the balanced game | a veteran |
| First operation | 6 min | 3 min | 1.5 min (after the factory, see below) |
| Raids | 1 of 2 craft, straight in, every 5 min | 1 of 2-3, round a flank, every 2.5 min | 2 of 2-4, round a flank, every 75 s; more when ahead, fewer when behind |
| Patrols | 1 pair | 1 pair | 2 pairs |
| Ambushes | none | 1 of 2-3 | 2 of 2-3; the second beside the pool nearest the enemy |
| Towers standing | 1 | 3 | 6, the strongest the race has, one well forward |
| Retreat | never | hurt or outnumbered | hurt or outnumbered, through its own ambush |
| Turrets | Defend posts close in | Defend posts mid-field, a quarter on Secure Pools | Defend posts forward, a third on Secure Pools |

None of it is a cheat: the craft are the AIP's own, the towers are paid
from the team's own scrap.

## What each operation does

- **Raid.** The fastest free craft gather on one side of their base, swing
  round the flank with fewer enemies and fall together on an economy target:
  extractors and deployed scavengers, constructors, service trucks, power.
  Targets inside the enemy base belong to the AIP's assault, unless (Hard)
  the enemy army is out of its base. A target guarded by as many guns as the
  raid has craft is left alone (a dug-in turret counts as two, a gun tower
  as three), and so is one where a raid was wiped out, for four minutes.
  A raid pulls back hurt, outnumbered, after too long or when nothing is
  left; on Hard it pulls back through its own ambush.
- **Patrol.** A pair loops round the team's pools (an attacked pool first)
  and a point in front of its base, and fights whatever comes close.
- **Ambush.** A group waits still beside the enemy's way in, on its own half
  of the map, and springs on the first enemies that pass.
- **Towers.** An idle constructor fortifies the team's pools, the one
  nearest its base first, so the towers spread out from home, and on Hard
  then a point further forward on its own half. A pool nearer the enemy's
  base than its own, shot at lately or with enemy craft within 250 m waits.
  Free craft ride along as escorts (Easy one, else two) and take on enemies
  that come at the constructor; with more enemy craft about it than escorts,
  or hit with enemies close, it turns home. A site where it failed or was
  killed waits four minutes. What it
  builds and where follows the race's own ODFs (`buildRequire`,
  `buildSupport`, `powerCost`, requirements):
  - ISDF: the gun tower needs a relay bunker to stand beside and power from
    the team's supply. The constructor builds a power plant beside the
    recycler when the tactics' own buildings would run short, a relay bunker
    by the pool, then the tower beside the bunker. A plant feeds a bunker and
    two towers. Plants, bunkers and generators keep to the side away from the
    enemy (behind the recycler, behind the pool), never round to the front;
    the tower stands toward the enemy.
  - Scion: the gun spire taps its own power and stands on any flat ground:
    straight at the pool.
  - Hadean: the big tower may only stand beside another of its kind, so the
    spike is built: a power generator by the pool, the spike beside it.
  - Cerberi: the gun tower stands on any flat ground but needs an armory;
    what the team lacks for it is built at home first.

  While the constructor drives out, the team puts the building's price aside
  (the AIP cannot spend it) and pays with it at the site; savings for a
  building that never comes go back. A tower that falls is built again.
- **Home defence.** With three enemy craft at its base, a team calls its
  raids home and throws its patrols and ambushes at the attackers.

## Rules that keep the AIP working

- Nothing starts before the team has its factory (or five minutes after the
  brain's start): the AIP's first assault gathers the idle craft, and its
  base build waits for that assault. Taking those craft early held the
  factory back to minute nine.
- Operations hold at most half of a team's combat craft (60 % on Hard);
  one or two idle craft always stay home.
- Craft are taken only while idle and given back with a Stop (or a repair
  trip when hurt and a service bay or truck exists). Orders go out at
  priority 1, so the AIP does not take a craft mid-operation; AiDispatch
  leaves craft of an operation alone.

## Computer turrets

AiDispatch hands every idle computer turret to UnitDefense, the jobs the
player's turrets get from Defend (key 7) and Secure Pools (key 8):

- Defend posts on the approaches to its base. The depth follows the game:
  Easy 40 %, Medium 60 %, Hard 75 % of the way to the front, 15 more when
  the team is ahead, 20 less when it is behind, 25 % while its base is
  attacked.
- Secure Pools for a share of them (Medium a quarter, Hard a third).

A turret keeps its post until another order comes. On its way, the first
enemy shot makes it dig in where it stands: the ground under it becomes its
post, so it stops at once and deploys there instead of driving on through
the fire (`VRV.log`: `...: turret N shot on its way, stops where it is (x, z)
instead of (x, z)`, T-161). The old idle wandering (recycler, scrap field,
enemy base) is left only for a turret the defender cannot take.

## Sonic cannon

The sonic cannon of Scion craft morphs into the sonic wave, which does no
damage and only pushes craft away; the engine's morph AI uses it on any
"assault" target, buildings first. AiDispatch keeps a computer craft that
carries one on the cannon (`CMD_MORPH_SETUNDEPLOYED`, then the attack again)
unless its target is a heavy tracked craft (`CLASS_ASSAULTTANK`,
`CLASS_TRACKEDVEHICLE`) within 110 m, which it waves away
(`CMD_MORPH_SETDEPLOYED`). `VRV.log`: `CPU sonic ...`.

## Weapons

Every craft not flown by a player, allied or enemy, picks its weapons once a
second (`WeaponChoice.h`, `WeaponChoiceHost.cpp`, T-648). Each hardpoint rates as
damage per second on the craft's target: its range, its round's flight against
how the target moves, its scatter, the damage against the target's armour or
shield class, the hit points left, and how long the ammo above the reserve would
last. What rates at least a quarter of the best fires too (linked). The team's
difficulty caps the choice (`AiDispatch::WeaponCap`). This needs
`UseSelectWeapon = false`, which the AI profile sets; a kind the game made before
VRV's files were mounted keeps the default and its mask holds for a turn only.

Mortars are never in the mask: the AI would throw them flat, 38 m ahead. The DLL
lobs them at a target under 6 m/s, from 60 m out to what the pitch control can aim
at (some 180 m), by the ballistic angle: the control for 3 turns, every 2 s when
only the mortar reaches, every 4 s otherwise. No lob with the nose more than 3
degrees off the target, at or below the ammo reserve, with one of its own within
30 m of the target, or when the round would not pay for its ammo (a blast of 5 on
small heavy armour far away).

`Weapon choice:` and `Weapon lob:` in VRV.log list the first 60 of each. The lab is
`VRV_SCENARIO=weaponlab` and `weapons` on the flat `vrv_new_blank.bzn`, with the
tank `ivtank_vsr`: that map's `player` kind derives from `ivtank`, made before the
mount. A tank held in place at long range wants to drive and does not aim: use a
row with a negative distance there.

## Network games and saves

Everything runs on game state, the synced turn and `GetRandomFloat`, so
every machine does the same. The tactics state (operations, savings, the
towers built, the brain and Computer Scrap) is saved after AiDispatch's APC
block (tag "TC"). A save without it, or with a development layout, starts
the tactics afresh with the force-based income.

## Log

`VRV.log` shows the brain and income at the start (`Tactics: computer brain
Hard, computer scrap 90/min`), when a team begins (`has its factory at
5:48`), each operation (`raid, 3 craft on ... round the left flank`,
`fortifies (x, z) ...: ibpgen_vsr then ibcbun_vsr then ibgtow_vsr`), why no
tower is built yet, and every two minutes a line per team: free craft,
operations, towers and scrap. Turrets log `CPU turret ...: Defend post of
its base, depth 60 %` or `Secure Pools`.

## Checks

`tools/Test-Tactics.ps1` runs the production code against a world fixture:
income, profiles, raids (flank, focus, retreat, recall, guarded targets),
patrols, ambushes, towers for ISDF, Scion, Hadean and VSR scavengers,
saving up, the factory gate, save/load and lockstep determinism.
