# Ideas from BZCC Stock Expansion

Source: <https://github.com/JJ173/BZCC-StockExpansion> (AI_Unit, commit
`77dba4a`, 2026-06-27), Steam Workshop item 3638464824.

License status: the README says "All content in this repository is free to
use for personal or public projects. All I ask is that you credit AI_Unit."
VRV may reuse its ideas and code with credit to AI_Unit. VRV's DLL is C++, so
what VRV takes is reimplemented there; anything copied as data (AIPs, Lua
condition scripts) keeps a credit line naming AI_Unit and the source file.

## What it does for the computer

| # | Idea | Source | VRV |
|---|---|---|---|
| 1 | AIP plans gated by Lua conditions that read the base state: attacks wait for extractors, factory, armory, relay bunker, service bay; no scout attack once the computer has a factory; no attack into enemy gun towers; mortar bikes are sent when the enemy has gun towers or turrets; heavy waves need two extractors and a tech center | `AI Plans/Instant Action/bzcc_x_i_0.aip`, `.lua` (`Attack1Condition` .. `ArtilleryAttackCondition`) | later: an own VRV AIP set built the same way (BZCC runs `<aip>.lua` next to the AIP by itself) |
| 2 | Defenders escort the assault units (a cap per assault unit); with nothing to escort they guard the recycler, factory or armory and attack enemies within 200 m; at under 40 % health or 30 % ammo they go to the service bay | `Scripts/AI's Library/Managers/_CPUManager.lua` `HandleAssaultDefender` | yes: VRV's escort role escorts assault units first, with the cap and the service-bay retreat |
| 3 | Service trucks follow assault units (a cap per unit); otherwise they repair gun towers under 70 % and recycler, factory, armory under 80 % | `_CPUManager.lua` `HandleAssaultServicer` | yes, for computer service trucks |
| 4 | Turrets are dispatched to guard a pool or a scrap field: the closest, a random one or the farthest, never the last pool (the one by the enemy base) | `_CPUManager.lua` `HandleTurret` (credits BlackDragon's dispatcher) | yes: VRV's idle-turret move gains pool guarding |
| 5 | Leash: an idle unit more than 450 m from its base returns to the base's edge (50-75 m out) to intercept attackers | `_CPUManager.lua` `ReturnUnitToBaseIfTooFar` | yes, for patrol/defence roles |
| 6 | APCs patrol slowly near the map center, moving every 30-90 s, attacking enemies within 200 m first | `_CPUManager.lua` `HandleAPCPatrol` | partly: the 200 m attack stays; the occasional Go To is replaced by a hover circle over the APC's own post, with APC-to-APC separation and a light trail |
| 7 | A named commander unit and lieutenants with chat taunts; lieutenants retreat under 30 % health, follow the commander a quarter of the time, otherwise roam between pools | `_CPUManager.lua` `HandleCommander`, `HandleLieutenant`, `_TauntManager.lua`, `Locale/Taunts/Taunts_attack.otf`, `ivcmdr_s.odf` | yes, as an option: a commander craft per race and VSR variant, built at the team's recycler |
| 8 | Anti-air units patrol `anti-air_<n>` paths | `_CPUManager.lua` `HandleAntiAir` | when maps have such paths |
| 9 | Per-team weapon loadouts by the buildings the team has (unfinished in the source) | `_WeaponManager.lua` | no (VSR's difficulty weapons already cover it) |
| 10 | A carrier/drone manager of its own | `_CarrierManager.lua` | compare with VRV's `Carriers.cpp` when the Demon is playtested |
| 11 | IA base layout paths for a computer base (`i_Power_1..3`, `i_GunTower_1..4`, plates, field towers) used by its AIPs' build locations | `AI Plans/ISDFCPUPaths.txt`, `ScionCPUPaths.txt` | later, with item 1 |

## Taken into VRV now

Items 2-6 go into `shared/AiDispatch.cpp` for computer teams that run an AIP
(the human side's units are never touched). Credit: AI_Unit, BZCC Stock
Expansion.

Second pass (T-18), also in `shared/AiDispatch.cpp`:

- "Don't sit idle" (from `HandleAssaultDefender`, `HandleLieutenant`,
  `HandleAPCPatrol`): an idle fighter attacks an enemy within 200 m; under
  30 % health it falls back to its base's edge (40-60 m out) unless it is
  already within 100 m of the base. An escort with no assault unit to guard
  attacks enemies within 200 m of the building or constructor it guards.
- AI Commander (item 7), off by default as in Stock Expansion
  (`options.instant.aiCommander` there; VRV: `options.instant.bool3`, and
  `network.session.ivar124` in MPI like Stock Expansion's MPI shell). Each
  computer team draws a name from Stock Expansion's `CPUNames`. Stock
  Expansion builds `*vcmdr_s` and `*vlt_c` at the start. VRV writes a
  commander craft per scout and VSR variant at install (`*vcmdr<variant>`,
  `New-AiOverrides.ps1`) with the AI settings of `ivcmdr_s.odf`
  (`CanAIPForceIdle`, `DoIdleDispatch` off; tenacious attack; engage range
  175), and builds it at the team's recycler as "Cmd. <name>", with one
  "Lt. <name>" per human player beyond the first; lost, they come back two
  minutes later. (The first build promoted the team's first fighter; the
  AIP then used it like any other unit and nobody could tell it was the
  commander.) Commander: unless attacking, it attacks
  an enemy within 200 m (a chat taunt from `Taunts_attack.otf` when that is
  a player); idle, it roams to a pool away from enemy bases. Lieutenant,
  when idle: enemy within 200 m: attack, or fall back under 30 % health;
  else defend the commander with a 25 % chance, else roam the pools.
  Looked at every 2 seconds.

Not taken, and why:

- Item 1 (Lua plan conditions): the conditions belong to the AIPs. VSR's
  Cerberi plans (`VSR_c*_0.lua`) already gate their attacks this way; adding
  conditions to the ISDF, Scion and Hadean plans means rewriting VSR's AIP
  data, which waits for an agreement with VSR's authors. Stock Expansion's
  own `bzcc_x_*` plans need its unit ODFs (`AIUnitType`, `ibsbay_c_a2`,
  base layout paths), so they cannot run on VSR data as they are.
- Item 8 (anti-air paths): no VSR map has `anti-air_<n>` paths and VSR's
  ODFs carry no `AIUnitType` to pick anti-air units by.
