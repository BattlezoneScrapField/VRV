# Licensing and permissions

This file records what VRV publishes, where each part comes from, on what
terms, and what still needs an author's permission. It is the project's own
record, written for the maintainer and for anyone who reuses VRV; it is not
legal advice. Source rules for contributors are in
[PROVENANCE.md](PROVENANCE.md); names and thanks are in
[CREDITS.md](../CREDITS.md).

Last local content audit: 2026-10-18, VRV 0.3.0 and subsequent development.
This records local inputs and existing origin/permission notes; it does not
establish new upstream permission or verify current external licensing terms.

## What VRV publishes

| Channel | Contents |
|---|---|
| GitLab repository (gitlab.com/vacuum34/vrv) | VRV source (`src/`), VRV's own data (`mod/`), vacuum34's splash art (`splashscreen/`, without screen 8) and sound pack (`sound/`), installer and generators (`tools/`, `install.ps1`), Workshop kit (`workshop/`), documentation |
| New release ZIP | Five VRV mission DLLs, the explicit reviewed data inventory, installer, generators, documentation, checksums |
| New Steam Workshop item | Five VRV mission DLLs, the Data portion of that inventory, the runtime recipes (`VRV/RuntimeRecipes/`), documentation; the item's config, `Mod.ini`, its in-game description and preview. The native item (0.3.9+) also carries vacuum34's ten own maps and contains no setup script, generator or installer |

`tools/Get-PackageData.ps1` selects 22 reviewed source files: the VRV config,
15 generated Instant Action pages, four generated Escape pages and the two
attributed taunt files. Workshop uses the 21 Data files. Neither builder
copies arbitrary contents of `mod/`; maps, imported multiplayer shell pages
and unknown local files are excluded. Missing reviewed inputs or linked input
paths refuse before an existing package is replaced. The inventory works
without Git and must be extended when new owned data is added.

From 0.3.9 the native Workshop item also carries vacuum34's own map pack:
`Get-PackageData.ps1 -OwnedMaps` lists ten maps by folder and name (90 files,
the map's own `.bzn`, `.inf`, `.des`, terrain, sky, water and images) and the
builder copies them into the item's `Maps` folder. The owner confirmed on
2026-10-20 that he made all ten. Stale copies under an old name (`hard3.*`,
`white.*`) and any other map in `mod/Data/Maps` stay local.

### Local inputs and the frozen 0.3.0 baseline

| Scope | Current finding | Distribution treatment |
|---|---|---|
| `mod/Data/Maps` | 98 local files, 219,219,253 bytes: vacuum34's own ten maps plus stale copies | Ignored by Git. The release ZIP excludes it; the native Workshop item (0.3.9+) ships only the 90 inventoried own-map files |
| Eight `mod/Data/Config/Shell/bzshell_multi*_VSR*.cfg` pages | Local derivatives retain most of the installed VSR shell text | Preserved locally, ignored by Git and excluded from new packages; the installed VSR supplies its own pages |
| Frozen `dist/VRV-0.3.0.zip` and `dist/workshop/VRV` | Both contain those eight shell derivatives **and all 98 imported map files** | Preserve as the requested test baseline, **do not publish these frozen payloads**; prepare a corrected successor with a new version |
| Public-template mission framework | Existing attribution and source restrictions below still apply | SDK and study material stay outside packages; local scan results do not grant an upstream license |
| New VRV source, generators and generated UI | Origins recorded in `PROVENANCE.md`, `CHANGES.md` and credits | Source review and explicit package inventory; a name scan is not proof of authorship |
| Workshop media | Local preview DDS exists; media files stay outside the source index | Preview is an explicit builder input; no new artwork or permission was assumed |
| `splashscreen/SplashScreen8.jpg` | VSR's own intro (`VSR\Extras\intro_2.dds`), one of the 154 splash screens | Ignored by Git, so a clone builds 153 splash screens. The Workshop item carries it only until it goes public, unless the VSR team allows it (`workshop/PERMISSIONS.md`) |
| `splashscreen/SplashScreen23.jpg` and on | Stills and screenshots added 2026-10-21; `splashscreen/SOURCES.md` names the file each comes from | All vacuum34's own work (renders, screenshots, video stills). The ones with downloaded names (`120Edp6.jpg`, `e7cGVQ4.jpg`, `fK0bVk8.jpg`, `ce58140d-....png`, `1.png`, `6.jpg`; SplashScreen142, 145, 150, 152, 153, 154) are his Cinema 4D renders, fetched back from where he had posted them (confirmed by vacuum34, 2026-10-21) |

The shell comparison and frozen hashes are recorded under the workspace's
`.saipen/evidence/T-45-*` and `T-85-frozen-manifest.json`. Existing baseline
checksum equality proves preservation, not publishability. Nothing was
uploaded and no author was contacted by this audit.

`Test-Publishable.ps1` checks tracked working files by default, staged content
or new revision history when requested, and complete output folders with
`-Path`. It also rejects known local-import paths. It does not inspect every
untracked source file or prove redistribution rights. The package-data tests
exercise both actual builders with imported-map, copied-shell and unknown-file
sentinels, and prove those input files remain unchanged.

## Where each part comes from

| Part | Origin and author | Terms | In VRV |
|---|---|---|---|
| Mission framework (`src/shared/*` from the template, the five mission skeletons) | Battlezone II 1.3 public DLL source, `BZ2 1.3.7.2-b132L`: Nathan Mates and the 1.3 team; `MathUtils` and `ScriptUtilsExtention` by Ken Miller and General BlackDragon; FFA and alliance code in Strategy by General BlackDragon | No formal license. Released "to give aspiring DLL authors a template to work from". Its readme recommends new DLL names so that different DLLs never meet in one network game; VRV keeps the stock names because, as a config mod, every player runs the same DLLs | Ported to the BZCC SDK and changed; in-file author notes kept; every change listed in [CHANGES.md](CHANGES.md). The two template files that carry a studio copyright header (`StartingVehicles`, `MPVehicles`) are not used: `StartKit` is VRV's own replacement |
| New VRV code and data | vacuum34 (vacterro) | See "VRV's own license" below | Everything not listed in this table |
| vacuum34 map pack: Brave Lil Toaster, Gram, Hard, Illuminate, Imposter, Ramide, Special, Stable, White as Snow, Wireless | vacuum34 (vacterro) | VRV's own | Native Workshop item, `Maps` folder (0.3.9+); not in Git or the release ZIP |
| BZCC SDK (`ScriptUtils.h`, `AiCmds.h`, `battlezone2.lib`) | The game's SDK | Part of the game | Read from the player's game folder at build time; never copied |
| VSR behaviour | VSR team | Published documents in the VSR item | Re-implemented from descriptions ([BEHAVIOR_SPEC.md](BEHAVIOR_SPEC.md)); no code, data table or constant from VSR's binaries |
| `mod/Data/Taunts/Taunts_attack.otf`, AI Commander ideas and settings, computer names | AI_Unit (JJ173), [BZCC Stock Expansion](https://github.com/JJ173/BZCC-StockExpansion) | README: "All content in this repository is free to use for personal or public projects. All I ask is that you credit AI_Unit if you use anything from here." | Credited in `CREDITS.md`, `mod/Data/Taunts/CREDITS.txt`, the changelog and the Workshop description |
| Engine reference (ODF, AIP, UI, map settings) | General BlackDragon's BZCC documentation | Reference only | Used to choose values; the text is not copied into VRV |
| ExtraUtilities2 | VTrider, LGPL-3.0 | LGPL-3.0 | Used as a basis and as a reference while building VRV (published Lua/C++ API documentation and design approach); VRV's code is written anew and no EXU2 source file or binary is included. Not bundled, not linked and not a Workshop asset dependency: no VRV DLL, data file or script uses it. The legacy setup path keeps the stock `LuaMission.dll` (a local copy made at install) so third-party Lua maps can use EXU2 |
| Shell pages (`mod/Data/Config/Shell`, `Escape`) | Written by `tools/New-InstantPages.ps1` (VRV) | VRV's own | The game's shell commands and control names are used as the engine documents them |

## Data made on the player's computer

The native Workshop item ships recipes, not copies: a mission start builds
these in the player's profile from the files that player already has installed
(`VRV/RuntimeRecipes/` read by `src/shared/WorkshopBootstrap.cpp`). The release
ZIP's installer (`install.ps1`) builds the same files on disk for local
development. They stay on that computer and are never uploaded:

| Generated | Made from | Owners of the source files |
|---|---|---|
| AI overrides: 67 patched unit ODFs plus 14 new AI Commander ODFs (count with the current VSR packs) | Root unit ODFs: 28 stock, 7 VSR, 11 FE: Remastered Hadean, 17 FE: Remastered Cerberi, 1 FE: Remastered Scion, 3 Aegeis VSR Map Pack | Stock game; VSR team; General BlackDragon (FE: Remastered packs); Aegeis |
| 179 Instant Action skirmish maps (`<map>_vrv.bzn`, `.inf`) | Every multiplayer strat map in VSR and its packs | VSR team and the map authors: ExE, Aegeis, Gravey and others |
| `bzgame_keys.cfg`, `bzescape.cfg` with VRV's lines | The stock key file and Esc menu | Stock game |
| `LuaMission.dll` | Stock copy | Stock game |

Shipping any of these pre-made would redistribute other authors' work. That
is why VRV makes them locally: the native item generates them inside the game
at mission start, so a subscriber never runs a setup script, command file or
PowerShell window.

## Permissions to ask for before a public release

VRV redistributes nothing of theirs, but it is a mod that runs on, and
locally modifies, their content, and two of them state conditions:

1. **VSR team (Feared_1, General BlackDragon).** The VSR Workshop page:
   "Please do not use any converted VSR BZCC content without permission."
   VRV mounts VSR's data, patches seven VSR unit ODFs locally, turns VSR's
   maps into skirmishes and replaces VSR's mission DLLs. Ask before the
   Workshop item goes public. Drafts of the requests are in
   `workshop/PERMISSIONS.md` in the repository.
2. **Gravey (Graves), Gravey's VSR Map Pack (2467249743).** The pack page:
   "Use of these maps in other mods may only be done via permission first."
   VRV lists the pack as a dependency and makes Instant Action copies of its
   maps. Without permission, remove the pack from `Mod.ini`, the item config's
   dependency mount list and the generators' sources.
3. **Aegeis, Aegeis VSR Map Pack (1329659846).** "These maps are an asset
   mod for use with VSR only." VRV runs on VSR, but it is a different mod;
   three Aegeis ODFs are patched locally, and the Aegeis 4/5 AI plan sets
   are offered on the Instant Action screen. Ask together with the VSR team.
4. **FE: Remastered asset packs and ISDF Model Enhancement Pack** (uploaded
   by General BlackDragon; ISDF pack with Zorn). Covered by the same request
   to General BlackDragon.

Until the answers arrive, publish the Workshop item as **Hidden** or
**Friends only** for testing.

## VRV's own license

The repository has no `LICENSE` file yet, so VRV's own code is "all rights
reserved" by default: people may read it, but not reuse it. The maintainer
decides; points to weigh:

- The 1.3 template has no formal license, so VRV cannot put the
  template-derived files under a license of its own choosing. A license file
  can cover VRV's new files and name the template files as "Battlezone II
  1.3 public DLL source, used as a template under its release terms".
- A permissive license (MIT, BSD-2-Clause) keeps reuse simple for other
  mission DLL authors, which matches the reason the 1.3 source was released.
- LGPL-3.0 (as EXU2) or GPL-3.0 keeps changes open but makes reuse in
  closed mods harder.

## Names, logos and media

- "Battlezone Combat Commander" and "VSR" are named only to say what VRV
  runs on. VRV is an independent fan project; the Workshop description says
  so. The names of the game's studios and publishers are not used anywhere
  (`Test-Publishable.ps1` enforces this).
- Workshop images and videos: your own gameplay screenshots and footage are
  fine. Do not use VSR's logo or artwork, the official game logo or box art,
  or other mods' images, without permission. Music in videos needs a
  license that allows it (or the game's own sounds).

## Checks

```powershell
.\tools\Test-Publishable.ps1             # tracked files
.\tools\Test-Publishable.ps1 -SelfTest   # the checker itself
.\tools\New-WorkshopItem.ps1             # runs Test-Publishable on the Workshop folder
```


## Source-only publication, 2026-10-28

The source counterpart excludes the sound directory. A provenance audit identified commercial and third-party recordings; remaining unidentified sounds are also withheld. Earlier ownership descriptions do not establish redistribution rights. Original source licenses and attributions remain applicable. No audio ownership is asserted by this import.
