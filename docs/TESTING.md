# VRV 0.3.17 — test build

VRV (Vacuum Recycler Variant) is an open replacement for the mission DLLs of
the Vet Strat Recycler Variant (VSR) mod for Battlezone Combat Commander. It
plays the VSR game data you already have, with new skirmish options, smarter
computer opponents and new orders for your units. What is new is listed in
`CHANGELOG.md`.

This is a test build. Thanks for trying it; bug reports are the point.
Russian instructions are included in the archive as `docs/README.ru.md`.

Player and computer Scrap bonuses now default to **0 / None** in IA and MPI.
Starting reserves are separate from these recurring bonuses. Each producer's
new **0 AutoBuild** switch starts Off and uses its selected VRV Orders unit
as soon as that unit is affordable. The local profile retains `VRV.log` and
nine timestamped `VRV-*.log` archives (ten logs total).

The local `vrv_latest_start.bat` and `vrv_latest_start_mpi.bat` launchers show
the prepared VRV version to the left of Instant Action in the main menu.
Packaging with `tools/New-WorkshopRelease.ps1 -Source ... -TestTag T299-motion`
adds `TEST T299-motion` below it; omit `-TestTag` for an ordinary build.
The launcher refreshes this local menu addition from the installed originals
and the package metadata. Generated upstream menu content stays in the local
VRV profile, outside the upload package. A fresh Steam-only launch without
this local preparation does not yet have the main-menu label.

`vrv_latest_new_user.bat` starts the same local payload with a reusable
`VRVNewUser` profile: no pilots, saves or settings. The profile is kept after
the game exits, so the next launch shows the imported defaults; run
`vrv_flush_new_user.bat` to delete it. Add `fast` to start the prepared game at
once. The normal `VRV` profile is never touched. `vrv_import_current_as_defaults.bat`
imports the active profile's settings into the package before a build (230 files,
the current splash included); the startup mission copies them into a profile that
has no file of its own yet. When only those imported defaults are newer than the
package, the new-user launcher copies them into the installed test item in
seconds and leaves the upload folder and its ZIP alone; add `build` to force the
whole package build first, which is what an upload needs.
`vrv_build_latest.bat` then rebuilds the art, the DLLs only when a source changed,
and `dist\workshop\VRV` + `dist\VRV.zip` (add `full` to force the DLLs).

## You need

- Battlezone Combat Commander on Steam.
- [Vet Strat Recycler Variant (VSR)](https://steamcommunity.com/sharedfiles/filedetails/?id=1325933293)
  from the Steam Workshop, with all eight required asset packs below.
  Let Steam finish downloading them, then start and close the game once.
- Windows. No external setup program or script is required.

All eight packs are required, including the map packs. Subscribe to each required item and wait for Steam to finish downloading.

| Workshop ID | Required item |
|---|---|
| 3532748119 | VSR Asset Pack |
| 1329659846 | Aegeis' VSR map pack |
| 2785557433 | FE:R Shared Asset Pack |
| 2785542655 | FE:R Hadean Asset Pack |
| 2814914461 | FE:R Cerberi Asset Pack |
| 2049956570 | ISDF Model Pack |
| 3493379153 | FE:R Scion Asset Pack |
| 2467249743 | Gravey's VSR Map Pack |

## Install and play

Subscribe to VRV, VSR and all required packs. Start the game, choose VRV in
**Mods**, and let it restart. Create a pilot and choose a `[VRV]` Instant Action
map, or create a multiplayer lobby and choose a `[VRV] MPI` map.

No Setup, CMD, PowerShell or installer is needed. New missions read current
dependency data automatically. Pilots, saves, preferences and logs stay under
`Documents\My Games\Battlezone Combat Commander\VRV`.

## Please test

- Instant Action on several `[VRV]` maps against one and many computers:
  races, alliance groups (Computers & Alliances), victory and defeat.
- FFA maps with many bases (Ice Path: 14 computers).
- VSR mode (Standard, Plus, Experimental, Stock) and AI plan set on the
  Instant Action screen; Difficulty, Computer Force, Computer Scrap, Player
  Force, Sniper, Respawn, Scrap Bonus.
- Computer tactics (`docs/AI_TACTICS.md`) on Easy, Medium and Hard: once a
  computer has its factory, flank raids on your scavengers and extractors,
  patrol pairs at its pools, ambushes on the way to its base, gun towers at
  its pools (ISDF: plant, relay bunker, tower; Hadean: generator, spike),
  its turrets on Defend posts and Secure Pools. `VRV.log`: `Tactics: ...`
  lines and `CPU turret ...: Defend post`.
- AI Commander On: each computer team has a named "Cmd." craft that hunts
  around its base and taunts you; it returns two minutes after you kill it.
- Your units: scavenger "Find Pool", service truck "Heal All" (command slot
  6), and Go To: units on a plain Go To turn on whoever shoots them first
  and drive on after the fight; Ctrl+Space gives a Go To that ignores fire.
- Defend (Key 7): combat craft guard and escort your scavengers. At match
  start turrets take their perimeter positions at once; a single enemy
  shooting an extractor from its own weapon range pulls its guards and the
  nearest combat craft, even away from the base.
  Turrets: 6 Defend Pools. Key 8: Secure Pools. Key 9: Toggle Auto Service Pods.
- Hunt (6 on combat craft): units attack enemies they pass (`VRV.log`:
  `Hunt: ... attacks ... on its way`) and hunt on after the kill.
- Go To Nav (2) answers fire like Go To; Ctrl+2 then the nav, or 2 then
  Ctrl+the nav's number, drives on whatever happens (`Go To: ... forced`).
  Turrets on a Go To or on their way to a pool (Defend Pools) turn on
  whoever shoots them, then go on.
- Hover aces (Computers, Alliances & Hover Aces page): some hover craft
  rise and bob in a fight, enemy ones and, with Ally Aces on, yours. Try
  the presets (Light, Medium, Flying, Vets Around), then Off, Chance 100 %,
  a big height and a long air time for each side; in a running game, the
  same presets, on/off and chance in the Esc menu (Play page);
  `VRV.log` lists the settings (`Hover aces (enemy|ally): ...`) and each
  ace. In a network game, check that nobody drops out of sync while aces
  fly, and that a player who joins late sees them too.
- APCs in the air: an APC never lands on a move order. A Go To is held by
  circling the ordered point (it stops short of it before the engine can
  start a landing), not the spot where it happened to stop; each APC has its
  own circle (two APCs never share one) and a light contrail follows it.
  An attack spreads the APCs: each flies to its own station on a ring around
  the target and only that APC unloads there, so the drop is even around the
  perimeter instead of one point. Ground is touched only for the drop; once
  empty, the APC takes off and circles again, and a landing the engine made
  itself when the Go To finished still counts as that drop. A deployed APC
  the player ordered stays put. Check several APCs together and in a network
  game.
- Two or more missions in a row without restarting the game.
- Multiplayer strategy with VSR options, MPI against computers, ST Capture,
  Cerberi Demon carriers, portals (VSR Experimental). Every player must have
  the same VRV version installed.

## Report a problem

Send the VRV version (`0.3.17`), what you did, the map and your settings,
whether it was single-player or multiplayer, and these files from
`Documents\My Games\Battlezone Combat Commander\` after closing the game:

- `VRV\VRV.log` (VRV's own log)
- the newest `Battlezone*.log` (after a crash it is named
  `Battlezone-Crashed <date>.log`)

The publisher handoff includes `ITEM_SHA256SUMS.txt` and the ZIP checksum.
Mention the Workshop version and whether Steam had finished updating.

## Remove

Select another mod in **Mods**, then unsubscribe from VRV. Your profile and
saves remain available.

## Known limitations

- MPI acceptance for 0.3.17 is limited to one host/client; two-client synchronization and late join remain unverified.

- Forced Go To modifiers remain local inputs; ordinary Go To answers fire
  through the shared world-state controller.
- Heal All is on command slot 6; the game decides the slot order.
- Native IA saves and legacy Instant/Strategy saves keep separate routes; private experimental untagged IA saves are unsupported.
- More in `CHANGELOG.md`.

## Credits

VSR by its team (General BlackDragon, Feared_1 and others); the public
Battlezone II 1.3 DLL source; AI_Unit's BZCC Stock Expansion (AI Commander,
escort and service ideas, taunts).
