# VRV 0.0.1 — test build

VRV (Vacuum Recycler Variant) is an open replacement for the mission DLLs of
the Vet Strat Recycler Variant (VSR) mod for Battlezone Combat Commander. It
plays the VSR game data you already have, with new skirmish options, smarter
computer opponents and new orders for your units. What is new is listed in
`CHANGELOG.md`.

This is a test build. Thanks for trying it; bug reports are the point.

## You need

- Battlezone Combat Commander on Steam.
- The VSR mod from the Steam Workshop (Vet Strat Recycler Variant) with the
  items it requires (Steam subscribes them with it). Start the game once
  after subscribing so Steam downloads everything.
- Windows with PowerShell (built in).

## Install

1. Close the game.
2. Unzip this archive anywhere.
3. Run `install.cmd`.

The installer finds the game through Steam. If it cannot, run it from a
command prompt with the folder that holds `battlezone2.exe`:
`install.cmd -BzDir "D:\SteamLibrary\steamapps\common\BZ2R"`.
If Windows refuses to write into the game folder, run `install.cmd` as
administrator.

It adds to the game folder: `VRV.bat`, `VRV.cfg`, a `VRV` folder (the DLLs,
VRV's data and links to the VSR workshop folders) and, when missing,
`steam_appid.txt`. Nothing else in the game or the workshop folders changes.
VRV keeps its own pilot, saves and logs in
`Documents\My Games\Battlezone Combat Commander\VRV`, so make a new pilot on
first start.

Running `install.cmd` again reinstalls (do it after a VSR update too: the
skirmish maps and AI settings are made from your installed VSR files).

## Play

Start Steam, then run `VRV.bat` from the game folder (a desktop shortcut to
it works). Instant Action lists the VRV skirmish maps as `[VRV] <map name>`.

## Please test

- Instant Action on several `[VRV]` maps against one and many computers:
  races, alliance groups (Computers & Alliances), victory and defeat.
- FFA maps with many bases (Ice Path: 14 computers).
- VSR mode (Standard, Plus, Experimental, Stock) and AI plan set on the
  Instant Action screen; Difficulty, Computer Force, Player Force, Sniper,
  Respawn, Scrap Bonus.
- AI Commander On: each computer team has a named "Cmd." craft that hunts
  around its base and taunts you; it returns two minutes after you kill it.
- Your units: scavenger "Find Pool", service truck "Heal All" (command slot
  6), and Go To: units on a plain Go To turn on whoever shoots them first;
  Ctrl+Space gives a Go To that ignores fire.
- Two or more missions in a row without restarting the game.
- Multiplayer strategy with VSR options, MPI against computers, ST Capture,
  Cerberi Demon carriers, portals (VSR Experimental). Every player must have
  the same VRV version installed.

## Report a problem

Send what you did, the map and your settings, and these files from
`Documents\My Games\Battlezone Combat Commander\`:

- `VRV\VRV.log` (VRV's own log; copy it after closing the game)
- the newest `Battlezone*.log` (after a crash it is named
  `Battlezone-Crashed <date>.log`)

## Uninstall

Close the game and run `uninstall.cmd`. It removes everything the installer
added; your VRV profile in `Documents\My Games` stays.

## Known limitations

- Go To that answers fire is off in network games.
- Heal All is on command slot 6; the game decides the slot order.
- Saves from earlier VRV test builds do not load.
- More in `CHANGELOG.md`.

## Credits

VSR by its team (General BlackDragon, Feared_1 and others); the public
Battlezone II 1.3 DLL source; AI_Unit's BZCC Stock Expansion (AI Commander,
escort and service ideas, taunts).
