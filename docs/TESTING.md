# VRV 0.0.1 — test build

VRV (Vacuum Recycler Variant) is an open replacement for the mission DLLs of
the Vet Strat Recycler Variant (VSR) mod for Battlezone Combat Commander. It
plays the VSR game data you already have, with new skirmish options, smarter
computer opponents and new orders for your units. What is new is listed in
`CHANGELOG.md`.

This is a test build. Thanks for trying it; bug reports are the point.
Russian instructions are included in the archive as `docs/README.ru.md`.

## You need

- Battlezone Combat Commander on Steam.
- [Vet Strat Recycler Variant (VSR)](https://steamcommunity.com/sharedfiles/filedetails/?id=1325933293)
  from the Steam Workshop, with all eight required asset packs below.
  Let Steam finish downloading them, then start and close the game once.
- Windows with Windows PowerShell 5.1 (built into Windows 10/11).

All eight packs are required, including the map packs. The installer reports
the Workshop IDs of any missing items.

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

## Install

1. Close the game.
2. Extract the complete archive to a folder outside the game's `VRV` folder.
   Open the extracted `VRV-0.0.1` folder; do not run files inside the ZIP.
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
The installed version is recorded in the game's `VRV\VERSION` file.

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

Send the VRV version (`0.0.1`), what you did, the map and your settings,
whether it was single-player or multiplayer, and these files from
`Documents\My Games\Battlezone Combat Commander\` after closing the game:

- `VRV\VRV.log` (VRV's own log)
- the newest `Battlezone*.log` (after a crash it is named
  `Battlezone-Crashed <date>.log`)

Also include `SHA256SUMS.txt` from the extracted release. It identifies the
DLLs, installer and data files in this package. If the install fails, send
the error text shown by `install.cmd`.

## Uninstall

Close the game and run `uninstall.cmd`. It removes everything the installer
added; your VRV profile in `Documents\My Games` stays.
For a manually selected game folder, pass the same path again:
`uninstall.cmd -BzDir "D:\SteamLibrary\steamapps\common\BZ2R"`.
Existing `steam_appid.txt` files, or ones edited after installation, stay.

## Known limitations

- Go To that answers fire is off in network games.
- Heal All is on command slot 6; the game decides the slot order.
- Saves from earlier VRV test builds do not load.
- More in `CHANGELOG.md`.

## Credits

VSR by its team (General BlackDragon, Feared_1 and others); the public
Battlezone II 1.3 DLL source; AI_Unit's BZCC Stock Expansion (AI Commander,
escort and service ideas, taunts).
