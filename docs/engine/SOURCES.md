# Engine source catalog

This catalog identifies one canonical text or existing source tree per source edition. Existing VRV documentation remains authoritative for project-specific findings; primary author documents remain evidence with their own version boundaries.

Third-party texts under `sources/` are **local-only third-party source references**, excluded from Git by their own `.gitignore`. Raw HTML/PDF evidence remains in the REA workspace. No SDK, game binaries or decompiler output is imported here.

## Existing project references

| Topic | Canonical document |
| --- | --- |
| IFACE_REFERENCE | [IFACE_REFERENCE.md](../IFACE_REFERENCE.md) |
| CFG | [iface/CFG.md](../iface/CFG.md) |
| CONSOLE | [iface/CONSOLE.md](../iface/CONSOLE.md) |
| SDK | [iface/SDK.md](../iface/SDK.md) |
| RECIPES | [iface/RECIPES.md](../iface/RECIPES.md) |
| CATALOGUE | [iface/CATALOGUE.md](../iface/CATALOGUE.md) |
| SOURCES | [iface/SOURCES.md](../iface/SOURCES.md) |
| BZN_COMPAT_SPEC | [BZN_COMPAT_SPEC.md](../BZN_COMPAT_SPEC.md) |
| BEHAVIOR_SPEC | [BEHAVIOR_SPEC.md](../BEHAVIOR_SPEC.md) |
| AI_TACTICS | [AI_TACTICS.md](../AI_TACTICS.md) |
| DEVELOPMENT | [DEVELOPMENT.md](../DEVELOPMENT.md) |
| PROVENANCE | [PROVENANCE.md](../PROVENANCE.md) |
| LICENSING | [LICENSING.md](../LICENSING.md) |

## Primary documents and source implementations

| Source / author | Declared version / scope | Canonical text or tree |
| --- | --- | --- |
| [Community Beta Patch (2.0.200 patch notes)](https://steamcommunity.com/app/624970/discussions/0/4756451748408853019/?l=english) — GenBlackDragon (thread author marked developer) | 2.0.200 | [Local reference](sources/community-beta-patch-4a2361779f76404b.md) |
| [Nielk1/BZ2-LuaMission](https://github.com/Nielk1/BZ2-LuaMission) — Nielk1 | commit 54eca12ef46878ca7b06551814bedcc6a694f5ca | [Local reference](../../../reference/BZ2-LuaMission) |
| [Nielk1/BZNTools](https://github.com/Nielk1/BZNTools) — Nielk1 | commit 7ee7de243a89115248294093931ac2b0186608d3 | [Local reference](../../../../_BZ_REA/corpus/github/Nielk1__BZNTools/7ee7de243a89115248294093931ac2b0186608d3) |
| [BattlezoneScrapField/BZCC-Stock-AIPs](https://github.com/BattlezoneScrapField/BZCC-Stock-AIPs) — BattlezoneScrapField | commit 44f367fbdecca154a0ad61baf7063e3e4e7357c4 | [Local reference](../../../../_BZ_REA/corpus/github/BattlezoneScrapField__BZCC-Stock-AIPs/44f367fbdecca154a0ad61baf7063e3e4e7357c4) |
| [BattlezoneScrapField/BZCC-Better-Map-Editor](https://github.com/BattlezoneScrapField/BZCC-Better-Map-Editor) — BattlezoneScrapField | commit d43fe2a7d63416141d1e6b054b98205fbab21924 | [Local reference](../../../../_BZ_REA/corpus/github/BattlezoneScrapField__BZCC-Better-Map-Editor/d43fe2a7d63416141d1e6b054b98205fbab21924) |
| [BattlezoneScrapField/Substance-3D-Painter-Export-Presets](https://github.com/BattlezoneScrapField/Substance-3D-Painter-Export-Presets) — BattlezoneScrapField | commit 3655a1f3084efafd85258a9d6f9fe1af5915fd18 | [Local reference](../../../../_BZ_REA/corpus/github/BattlezoneScrapField__Substance-3D-Painter-Export-Presets/3655a1f3084efafd85258a9d6f9fe1af5915fd18) |
| [BattlezoneScrapField/BZCC-Source-Assets](https://github.com/BattlezoneScrapField/BZCC-Source-Assets) — BattlezoneScrapField | commit 0ef5dd499475e54b98bbf7654264e8b742f69cca | [Local reference](../../../../_BZ_REA/corpus/github/BattlezoneScrapField__BZCC-Source-Assets/0ef5dd499475e54b98bbf7654264e8b742f69cca) |
| [ODF Documentation](https://steamcommunity.com/sharedfiles/filedetails/?id=1423355866&l=english) — GenBlackDragon and [BZ] Ultraken | 2.0.185 | [Local reference](sources/steam-odf-39c83096f26e47cc.md) |
| [ODF Render Documentation](https://steamcommunity.com/sharedfiles/filedetails/?id=1449689106&l=english) — GenBlackDragon | 2.0.185 | [Local reference](sources/steam-odf-render-89888661e4c1d672.md) |
| [Map Setting Documentation](https://steamcommunity.com/sharedfiles/filedetails/?id=1450167369&l=english) — GenBlackDragon | 2.0.185 | [Local reference](sources/steam-map-settings-5afda902fa3d148f.md) |
| [AI Plan Documentation](https://steamcommunity.com/sharedfiles/filedetails/?id=1451714014&l=english) — GenBlackDragon | 2.0.185 | [Local reference](sources/steam-aip-35af0bf31a17928e.md) |
| [Lua Scripting Documentation](https://steamcommunity.com/sharedfiles/filedetails/?id=1488402495&l=english) — GenBlackDragon | 2.0.185 | [Local reference](sources/steam-lua-10a04bc1e2ff9cd6.md) |
| [Command Line Argument Documentation](https://steamcommunity.com/sharedfiles/filedetails/?id=1493766557&l=english) — GenBlackDragon | 2.0.185 | [Local reference](sources/steam-command-line-ac548ceb272c96b6.md) |
| [UI Config Documentation](https://steamcommunity.com/sharedfiles/filedetails/?id=1497464096&l=english) — GenBlackDragon | 2.0.185 | [Local reference](sources/steam-ui-config-6eb39be7f4e29330.md) |
| [BZCC Model Specifications [WIP]](https://steamcommunity.com/sharedfiles/filedetails/?id=3590258149&l=english) — Zorn | unspecified; WIP | [Local reference](sources/steam-model-specifications-8900d346b73487a7.md) |
| [Advanced Map Making Guide](https://steamcommunity.com/sharedfiles/filedetails/?id=3340833163&l=english) — Graves | unspecified; WIP | [Local reference](sources/steam-advanced-map-making-6151a74a5ce433c6.md) |
| [Substance Painter w/ BZCC](https://steamcommunity.com/sharedfiles/filedetails/?id=2848553789&l=english) — SirBrambley | unspecified; WIP | [Local reference](sources/steam-substance-painter-c51634c21e4c8e86.md) |
| [HotshotMapmakingTemplate (HMT)](https://steamcommunity.com/sharedfiles/filedetails/?id=3639789916&l=english) — Magnetar | unspecified | [Local reference](sources/steam-hotshot-mapmaking-9cbbdba156360d4d.md) |
| [Battlezone Combat Commander modding guide](https://coeleveld.com/battlezone-combat-commander-bzcc-modding-guide/) — telleropnul (byline dated July 18, 2018) | unspecified; consult original dates | [Local reference](sources/coeleveld-modding-1c4db56a82fc732b.md) |
| [Battlezone II 1.3 developer release and source index](https://matesfamily.org/bz2/) — Nathan Mates / BZII 1.3 team | Historical Battlezone II 1.3; not BZCC 2.0.185 | [Local reference](sources/mates-bz2-home-a7252772daa6fb09.md) |
| [Tips for Battlezone 2 Multiplayer](https://www.matesfamily.org/bz2/nettips.html) — Nathan Mates | Historical Battlezone II 1.2/1.3; page states April 14, 2009 | [Local reference](sources/mates-bz2-nettips-1fe83b032a47b91b.md) |
| [Battlezone II 1.3.7.2 Public Beta Readme](https://matesfamily.org/bz2/Readme13.pdf) — Battlezone II 1.3 team; Ken Miller and Nathan Mates | Historical Battlezone II 1.3.7.2; not BZCC 2.0.185 | [Local reference](sources/mates-bz2-readme13-d2de77a453fb7703.md) |
| [Official Battlezone mod source asset portal](https://mods.battlezone.com/) — Game publisher / source-asset provider | BZCC art-source distribution; not native engine source | Unavailable; original link retained |
| [Official source-material announcement linked by asset EULA](https://battlezonecombatcommander.com/en/news/715) — Game publisher | BZCC art-source distribution | Unavailable; original link retained |
| [ExtraUtilities2 compatibility and API integration](https://github.com/VTrider/ExtraUtilities2/blob/27d57bba04c8650d1ca59c6eceabafc82ff80d47/README.md) — VTrider | Extension snapshot 27d57bba04c8650d1ca59c6eceabafc82ff80d47; not stock API | [Local reference](../../../reference/ExtraUtilities2/README.md) |
| [Historical BZII source pack: README.md](https://github.com/BlackDragonN001/LuaMission/blob/353698f578e00ea5f9806fea701b5bd7c69d94ce/README.md) — BZII 1.3 team / BlackDragonN001 repository | Historical BZII source pack at 353698f578e00ea5f9806fea701b5bd7c69d94ce | [Local reference](../../../reference/LuaMission/README.md) |
| [Historical BZII source pack: Readme_Source.txt](https://github.com/BlackDragonN001/LuaMission/blob/353698f578e00ea5f9806fea701b5bd7c69d94ce/BZ2%201.3.7.2-b132L%20Dll%20Source%20Code/Readme_Source.txt) — BZII 1.3 team / BlackDragonN001 repository | Historical BZII source pack at 353698f578e00ea5f9806fea701b5bd7c69d94ce | [Local reference](../../../reference/LuaMission/BZ2%201.3.7.2-b132L%20Dll%20Source%20Code/Readme_Source.txt) |
| [Historical BZII source pack: LuaMissionDocs.txt](https://github.com/BlackDragonN001/LuaMission/blob/353698f578e00ea5f9806fea701b5bd7c69d94ce/BZ2%201.3.7.2-b132L%20Dll%20Source%20Code/Debug/missions/LuaMissionDocs.txt) — BZII 1.3 team / BlackDragonN001 repository | Historical BZII source pack at 353698f578e00ea5f9806fea701b5bd7c69d94ce | [Local reference](../../../reference/LuaMission/BZ2%201.3.7.2-b132L%20Dll%20Source%20Code/Debug/missions/LuaMissionDocs.txt) |
| [Historical BZII source pack: vars.txt](https://github.com/BlackDragonN001/LuaMission/blob/353698f578e00ea5f9806fea701b5bd7c69d94ce/BZ2%201.3.7.2-b132L%20Dll%20Source%20Code/Source/network/vars.txt) — BZII 1.3 team / BlackDragonN001 repository | Historical BZII source pack at 353698f578e00ea5f9806fea701b5bd7c69d94ce | [Local reference](../../../reference/LuaMission/BZ2%201.3.7.2-b132L%20Dll%20Source%20Code/Source/network/vars.txt) |
| [Microsoft DirectXTex pixel conversion implementation](https://github.com/microsoft/DirectXTex) — Microsoft Corporation | 2019 comparison edition at c7261a095121bc4e483df64d3dfb1fa74e0e48d7; not proof of engine's exact library commit | [Local reference](../../../../_BZ_REA/corpus/github/directxtex/c7261a095121bc4e483df64d3dfb1fa74e0e48d7) |

## Deduplication and preservation

- Identity combines canonical URL, declared version/commit and normalized body SHA-256. Equivalent captured bodies become aliases; distinct editions remain registered. Normalization preserves code/inline whitespace and normalizes Unicode/newline/provenance differences.
- Exact and normalized hashes were compared with existing VRV documents before importing. Existing reference repositories are linked, not copied.
- Content-addressed source filenames are immutable. Existing modified canonical bytes cause refusal rather than replacement.
- Same-volume hard links share storage with the REA evidence cache. Source-cache refresh uses atomic replacement, so a normal refresh preserves the archived target. Independent manual in-place edits remain detectable by hash verification.
- The registry preserves raw-response, original normalized and canonical-file hashes, attribution and retrieval evidence. A record's version does not establish compatibility with a different engine build.

## Coverage gaps

- Core author guides target 2.0.185; patch notes target 2.0.200; BZII 1.3 and extension repositories are separate historical/versioned authorities.
- Official art-source downloads are cataloged; art-source availability does not establish access to native engine source.
- Images, videos and large art packs remain external; normalized text is not an OCR/visual archive.
- Stock resources/SDK/game binaries/decompiler payloads remain outside this target source store; existing project and REA evidence links supply those contexts.
- Unlicensed VSR Lua source is excluded; existing project provenance rules remain authoritative.

## Reproduce / verify

Run from the sibling `_BZ_REA` workspace:

```powershell
python tools/integrate_engine_sources.py --verify
python tools/integrate_engine_sources.py                 # read-only plan
python tools/integrate_engine_sources.py --apply         # idempotent integration
python tools/integrate_engine_sources.py --discover      # fetch additional primary evidence
```

No release, Git staging or publishing action is performed by this integration.
