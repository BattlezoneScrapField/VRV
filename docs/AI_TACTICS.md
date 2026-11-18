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
| First operation | 6 min | 3 min | 75 s (after the factory, see below) |
| Raids | 1 of 2 craft, straight in, every 5 min | 1 of 2-3, round a flank, every 2.5 min | 3 of 2-5 (4 while ahead), two prongs on opposite flanks, every 60 s; a raid starts at once while ahead |
| Patrols | 1 pair | 1 pair | 2 pairs |
| Ambushes | none | 1 of 2-3 | 2 of 2-3; the second beside the pool nearest the enemy; 130 m off the way in, springs at 240 m |
| Towers standing | 1 | 3 | 8, the strongest the race has, forward points at 45 % and 65 % of the way to the enemy plus a flank |
| Retreat | never | hurt or outnumbered | hurt or outnumbered, through its own ambush |
| Turrets | Defend posts close in | Defend posts mid-field, a quarter on Secure Pools | Defend posts 90 % deep, a third on Secure Pools |

None of it is a cheat: the craft are the AIP's own, the towers are paid
from the team's own scrap.

## What each operation does

- **Raid.** The fastest free craft gather on one side of their base, swing
  round the flank with fewer enemies and fall together on an economy target:
  extractors and deployed scavengers, constructors, service trucks, power.
  On Hard a raid of three or more drives in as two prongs on opposite flanks
  and still strikes one target together. Targets inside the enemy base
  belong to the AIP's assault, unless (Hard) the enemy army is out of its
  base. A target guarded by as many guns as the raid has craft is left alone
  (a dug-in turret counts as two, a gun tower as three), and so is one where
  a raid was wiped out, for four minutes. A raid pulls back hurt,
  outnumbered, after too long or when nothing is left; on Hard it pulls back
  through its own ambush.
- **Patrol.** A pair loops round the team's pools (an attacked pool first)
  and a point in front of its base, and fights whatever comes close. A
  patrol leaves room for the ambush: once the ambush is due it stops short
  of the craft share, so both can run together.
- **Ambush.** A group waits still beside the enemy's way in, on its own half
  of the map, and springs on the first enemies that pass. On Hard the group
  waits 130 m off the way in and springs at 240 m instead of 190 m, so a
  column is caught, not one scout; a second ambush waits beside the pool
  nearest the enemy.
- **Service.** A craft under 30 % hull or 10 % ammo leaves its operation
  for the nearest service or ammo pod (its own or an ally's) or the team's
  service bay, then goes back to the AIP; the engine's repair/reload order
  finds the pod. The team's recycler builds a Service Pod itself when fewer
  than two stand by its base and the team has the scrap, so a beaten group
  comes back whole instead of fighting empty.
- **Towers.** An idle constructor fortifies the team's pools, the one
  nearest its base first, so the towers spread out from home, and on Hard
  then points at 45 % and 65 % of the way to the enemy plus one 260 m off
  the line toward the weaker flank. A pool nearer the enemy's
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
- Operations hold at most half of a team's combat craft (70 % on Hard);
  one or two idle craft always stay home. Patrols leave the ambush its two
  craft once that trap is due.
- Craft are taken only while idle and given back with a Stop (or a repair
  trip when hurt and a service bay or truck exists). Orders go out at
  priority 1, so the AIP does not take a craft mid-operation; AiDispatch
  leaves craft of an operation alone.

## Computer turrets

AiDispatch hands every idle computer turret to UnitDefense, the jobs the
player's turrets get from Defend (key 7) and Secure Pools (key 8):

- Defend posts on the approaches to its base. The depth follows the game:
  Easy 40 %, Medium 70 %, Hard 90 % of the way to the front, 15 more when
  the team is ahead, 20 less when it is behind, 25 % while its base is
  attacked. Standing guns count as ground held: up to five friendly guns
  near the base let the next station stand further out, so a tower line
  keeps extending instead of ringing the recycler.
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
last. What rates at least a quarter of the best fires too (linked). Two hardpoints
with the same weapon are a pair: they fire together and the ammo rule drops them
together. A stock `weaponMask` does not limit what rates: it is `00001` on most
craft, the game's own `SelectWeapon` ignores it, but with `UseSelectWeapon = false`
it would hold (T-688). Unrated weapons (flares, mines, shields) still follow it, and
`00000` still means the craft never fires. The team's
difficulty caps the choice (`AiDispatch::WeaponCap`). This needs
`UseSelectWeapon = false`, which the AI profile sets; a kind the game made before
VRV's files were mounted keeps the default and its mask holds for a turn only.

Mortars are never in the mask: the AI would throw them flat, 38 m ahead. The DLL
lobs them at a target under 6 m/s, from 60 m out to 189 m, by the ballistic angle:
the control for 3 turns, every 2 s when only the mortar reaches, every 4 s otherwise.
No lob with the nose more than 3 degrees off the target, at or below the ammo
reserve, with one of its own within 30 m of the target, when the ground is in the
way of the arc (`Weapon lob: ... ground in the way`), or when the round would not pay
for its ammo (a blast of 5 on small heavy armour that moves, far away).

The control only gets a round close. Each round that falls (ordnance class `grenade`)
is pointed as it leaves, in every world: `EngineApi` calls `AimRound` from the hook at
0x23b0be, it solves the low arc from the round's own place and speed to where the
target will be by then, with the map's gravity (12.5 unless `[World] Gravity` says
otherwise), and writes velocity and pose. It keeps nothing, so a joining player gets
the same. A round stays as thrown when it would have to turn more than 25 degrees, on
the player's craft, on a person, on a deployed craft (artillery aims with its turret)
and on a target that is no enemy. On a craft the aim is its middle. On a building it
is 2 m above its position, so that the round meets it on the way down whatever its
shape. Not by the floor: `TerrainFindFloor` and `TerrainGetHeightAndNormal` read the
building's collision mesh (9 m up on a Scion extractor), and rounds aimed there flew
36 m past it from 80 m. For the same reason the path check stops 30 m short of a
building. `Weapon aim:` lists the first 60.

Measured in the lab, each row 8 s (T-668): a standing scout took a direct hit (400 and
the blast of 100) from every round from 70 to 180 m, 0.0 m across. A tank held with its
nose on a building put 54 of 54 rounds into it (300 and the blast of 5), landing 2.8 to
7.9 m before its middle: a Scion extractor 14 of 14 from 79 to 139 m, an ISDF extractor
22 of 22 from 81 to 170 m, a recycler 18 of 18 from 84 to 144 m. Held further out (168 m
on the Scion extractor, 174 m on the recycler, 185 m on the ISDF one) no round left: it
does not miss there, it does not lob. Why is not measured; a scout at 180 m is lobbed, and
a held tank wants to drive on to a far building and looks away (T-648), which the 3 degree
gate on the nose would refuse. A tank that drives itself lobbed on the recycler from 65 to
145 m. A target swinging at 2 to 5 m/s took 3 direct hits in 24 rounds from 100 to 180 m,
the rest within the blast. With `SetGravity(8)` every round still hit (velocity -0.4 a
turn). Before, past 100 m, a scout took the blast alone, and a lob with the nose still
rising fell 30 m short of the extractor for 4. Not measured: a hilly map, other mortars
and tanks, rounds in the other worlds of a network game.

`Weapon choice:` and `Weapon lob:` in VRV.log list the first 60 of each. The lab is
`VRV_SCENARIO=weaponlab` and `weapons` on the flat `vrv_new_blank.bzn`, with the
tank `ivtank_vsr`: that map's `player` kind derives from `ivtank`, made before the
mount. A tank held in place at long range wants to drive and does not aim: use a
row with a negative distance there. On a building the lab turns a held tank's nose
onto it each turn. A building stands up to 15 m off the lab's line.
`.saipen/evidence/T-668/lab.ps1` runs it, `-Off` leaves the rounds as thrown.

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
