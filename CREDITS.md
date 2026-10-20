# Credits

VRV stands on a lot of other people's work. Nothing listed here is bundled
with VRV unless the entry says so; VSR, its packs and the game itself are
installed by each player. Terms and permissions are recorded in
[docs/LICENSING.md](docs/LICENSING.md).

## VRV

Vacuum Recycler Variant is made and maintained by
[vacuum34 (vacterro)](https://gitlab.com/vacuum34).

## Battlezone II 1.3 mission sources

The public `BZ2 1.3.7.2-b132L Dll Source Code` is the base of every VRV
mission DLL: its shared framework and the Deathmatch, Instant Action,
MPInstant, StratCTF and Strategy missions. In-file notes name
**Nathan Mates** (DLL interface, 1.3 work), **Ken Miller** and
**General BlackDragon** (`MathUtils`, `ScriptUtilsExtention`), and
**General BlackDragon** (FFA alliances and thugs in Strategy). Those notes are
kept in VRV's copies. VRV's SDK port and changes are recorded in
[docs/CHANGES.md](docs/CHANGES.md).

## Vet Strat Recycler Variant (VSR)

[VSR](https://steamcommunity.com/sharedfiles/filedetails/?id=1325933293) is
the game data VRV plays: its physics, balance, races, maps, AI plans and
options. VRV replaces only its mission DLLs, with new code written from VSR's
published documents.

- Workshop authors: **General BlackDragon**, **Zero Angel (Ocelot)**,
  **Feared_1**.
- Original concept and content: Zero_Angel, General BlackDragon, Vearie and
  many others; conversion to BZCC led by Feared_1 and General BlackDragon.
  VSR's balance is voted on by its strategy community.
- VSR's own thanks: Nielk1, Blaedicus, Aegeis, ExE, Katherlyn, Red_Devil,
  Vearie, Jayden, Jabbapop, Fel, Boxhead, Gravey, Herp McDerperson.

## VSR's required items

VRV needs the same Workshop items as VSR:

| Workshop ID | Item | By |
|---|---|---|
| [3532748119](https://steamcommunity.com/sharedfiles/filedetails/?id=3532748119) | VSR Asset Pack | General BlackDragon |
| [1329659846](https://steamcommunity.com/sharedfiles/filedetails/?id=1329659846) | Aegeis VSR Map Pack | Aegeis |
| [2785557433](https://steamcommunity.com/sharedfiles/filedetails/?id=2785557433) | FE: Remastered Shared Asset Pack | General BlackDragon |
| [2785542655](https://steamcommunity.com/sharedfiles/filedetails/?id=2785542655) | FE: Remastered Hadean Asset Pack | General BlackDragon; Hadean models updated by Jayden |
| [2814914461](https://steamcommunity.com/sharedfiles/filedetails/?id=2814914461) | FE: Remastered Cerberi Asset Pack | General BlackDragon |
| [2049956570](https://steamcommunity.com/sharedfiles/filedetails/?id=2049956570) | ISDF Model Enhancement Pack | General BlackDragon, Zorn |
| [3493379153](https://steamcommunity.com/sharedfiles/filedetails/?id=3493379153) | FE: Remastered Scion Asset Pack | General BlackDragon |
| [2467249743](https://steamcommunity.com/sharedfiles/filedetails/?id=2467249743) | Gravey's VSR Map Pack | Gravey (Graves); thanks there to Kat, GBD and Blue |

The Hadean and Cerberi races come from the Forgotten Enemies mod.

## Maps and AI plans

VRV's Instant Action skirmishes are made, on each player's computer, from
the multiplayer maps of VSR and the packs above: maps by the VSR team, ExE,
Aegeis, Gravey and other authors. The AI plan sets on the Instant
Action screen are VSR's: **Boxhead** (VSR MPI levels 1-3, "Boxhead
Easy/Medium/Hard") and **Aegeis** (levels 4 and 5).

## BZCC Stock Expansion

[AI_Unit (JJ173)](https://github.com/JJ173/BZCC-StockExpansion) supplied
ideas for commander, lieutenant, escort, service, turret, leash and APC
behaviour, the AI Commander craft settings, computer names and the
`Taunts_attack.otf` content, which VRV ships
([taunt credit](mod/Data/Taunts/CREDITS.txt),
[source notes](docs/IDEAS_StockExpansion.md)). Its README: "All content in
this repository is free to use for personal or public projects. All I ask
is that you credit AI_Unit if you use anything from here."

## ExtraUtilities2

[VTrider](https://github.com/VTrider/ExtraUtilities2)'s ExtraUtilities2 was
used as a basis and as a reference while building VRV: its published Lua and
C++ API documentation and its approach to extending the game shaped VRV's own
design. The project is LGPL-3.0. Its
[Workshop item](https://steamcommunity.com/sharedfiles/filedetails/?id=3515140097)
is not bundled, not linked and not a Workshop asset dependency of VRV, and no
VRV DLL, data file or script calls it. The legacy setup path keeps the stock
`LuaMission.dll` so that third-party Lua maps can use it.

## References and compatibility

- **General BlackDragon's BZCC documentation** (ODF, AIP, UI, map settings,
  command line): the reference for every ODF value and shell setting VRV
  uses.

## Source origins and terms

[docs/PROVENANCE.md](docs/PROVENANCE.md) records the source boundaries and
[docs/LICENSING.md](docs/LICENSING.md) the terms and permissions. The BZCC
SDK and VSR, asset pack and stock game files are read from the player's
installation; they are not bundled with the source, the release package or
the Workshop item.
