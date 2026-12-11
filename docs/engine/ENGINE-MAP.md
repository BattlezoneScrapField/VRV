# Engine reference map

This map connects documentation to concrete installed files. Public guides describe interfaces; installed files provide examples; REA records bind native observations to exact hashes. Those forms of evidence answer different questions.

## Identity and version boundaries

- Installed executable: BZCC **2.0.185**, x86 PE32, 5,316,976 bytes. `Version resource observation`, `REA imports`.
- Installed `LuaMission.dll`: x86 PE32, 230,400 bytes; SHA-256 `b197f15b12901c9d87a0b80a7b775860a15302320cd33f1b09fa2b8683da57db`.
- Seven core guides explicitly target 2.0.185. The collected `maintainer patch thread` describes 2.0.200. Keep those additions separate.
- Historical `Nielk1/BZ2-LuaMission` and multi-game `BZNTools` supply reference implementations, not proof of current binary equivalence. Commit identities are in `sources.json`.
- The shipped editor RTF identifies itself as legacy Battlezone II advice by Carey Chico. Its presence in BZCC does not update the document's age or guarantee every old command still behaves identically.

## Subsystems and primary entry points

| Question | Read first | Installed examples / evidence |
| --- | --- | --- |
| Resource search paths and Workshop overrides | `UI/config guide`, `uploader instructions` | `bzone.cfg`, uploader ExampleConfig/ExampleAsset/ExampleAddon |
| Entity classes, physics settings, weapons and AI properties | `ODF guide` | `corpus/local/game/bz2r_res/baked`, `objects`, `weapons`; 1,478 ODF examples |
| Effects and render ODFs | `Render guide` | `corpus/local/game/bz2r_res/effects`, materials and `bzone_shaders.cfg` |
| Native mission ABI, types and callbacks | `ScriptUtils.h`, `AiCmds.h` | `Native evidence`, `battlezone2.lib`, PE linkage TSVs |
| Lua mission functions and callbacks | `Lua guide` | Native `GetMisnAPI` evidence, historical LuaMission repository and local Lua scripts |
| AI production plans and transitions | `AIP guide` | 95 installed `.aip` files; pinned Stock-AIPs repository |
| Map environment/TRN/INF settings | `Map settings` | 78 installed `.trn` files and map `.inf` files |
| Editor workflow and terrain authoring | `Editor tips`, `advanced maps`, `HMT` | Pinned Better-Map-Editor configs; binary terrain files inventoried, not decoded |
| BZN serialization | Pinned `Nielk1/BZNTools` source | Version-specific parser code; no complete installed-BZN roundtrip validation performed |
| Model hierarchy, hardpoints and asset baking | `Model specifications`, `author workflow` | `ivscout.odf`, animation references and 1,492 material files |
| Textures and material authoring | `Substance guide`, pinned export presets | Installed `.material` files; actual image payloads not copied |
| HUD and shell controls | `UI guide` | `corpus/local/game/bz2r_res/interface` and `config` |
| Launch options and diagnostics | `Command-line guide` | `render.cfg`, `fps.cfg`, `log.ini`, `eventlog.ini` |
| Renderer, sound, networking and middleware implementation | `Native evidence report` | Import/export names identify potential boundaries; internal algorithms and runtime behavior remain unverified |

## Resource and mission relationships

The following is a source-derived navigation model, not a measured runtime call graph. Resource routing comes from installed `bzone.cfg`; Lua mission selection comes from the Lua guide; ABI declarations come from `ScriptUtils.h` and the matching native bridge evidence.

```mermaid
flowchart LR
    Config["bzone.cfg / selected mod config"] --> Resources["Configured resource directories"]
    Resources --> ODF["ODF: objects, weapons, effects"]
    Resources --> Map["BZN mission + TRN / INF settings"]
    Resources --> UI["UI CFG and materials"]
    ODF --> Models["Geometry, animations, textures"]
    Map --> Mission["Selected mission DLL"]
    Mission --> Lua["LuaMission: matching mission Lua file"]
    Mission <-->|"MisnImport / MisnExport"| Native["Native game API"]
```

## Established findings

1. The installed SDK defines `DLLAPI` as `__cdecl`, `BZCC_DEFAULT_TPS` as 20, and mission ABI magic `0x4C89322E`. Those are declarations; current runtime TPS was not measured.
2. REA's static tables match all 430 named LuaMission imports from `battlezone2.exe` to the executable's named exports. The EXE exposes 892 named export rows with 687 distinct reported addresses.
3. Entry-aligned `GetMisnAPI` analysis copies 18 dwords from the supplied import table and writes the same version magic into a callback table. This corroborates the header interpretation for that entry; it is not a test of all callbacks.
4. The ODF bool export exists in the PE table, but the selected Ghidra function body is inconsistent and contains bad-instruction warnings. Its implementation was not established.

Full Evidence IDs, addresses, provenance and limitations are in `NATIVE-EVIDENCE.md`.

## Coverage and open questions

<!-- coverage-figures: procedures=14122 described=10591 anchored=10613 gap=3509 -->

Semantic credit is reported separately from independently justified knowledge. The ledger's `reported_semantic` field preserves 1,186 historical acceptance declarations for audit; `verified_semantic` is currently **0** because historical reviews were authored by the same pipeline that declared them independent. Those records remain as research evidence, but they do not establish independent semantic acceptance until a separately produced, hash-bound reviewer execution attests the exact body and page.

<!-- tools/verify_engine_docs.py compares this marker with evidence/deep/coverage/coverage.json.
     Quoting a figure no check reads is how prose goes stale: the numbers were right when written,
     then the ledger was regenerated and nothing compared the two again. -->

| Investigation question | State | Evidence still needed |
| --- | --- | --- |
| Can the documented SDK and modding interfaces be searched locally? | Answered | Hash-verified corpus and FTS search smoke checks |
| Is REA installed and usable against the actual game? | Answered for CLI | Nine completed Evidence records; MCP host reconnection remains a separate session action |
| Does this LuaMission declare matching native imports? | Answered statically | Actual DLL loading and gameplay behavior require runtime observation |
| Is the entire native engine documented/recovered? | Partial | Many private functions and structures have not been identified. The current procedure inventory and described, anchored, and uncited counts are measured by the ledger-bound marker under [Coverage and open questions](#coverage-and-open-questions); the REA/Ghidra overview's own 1,206 procedures is an earlier, coarser session boundary, not the current count |
| What is the exact ODF parser/default behavior? | Partial | Repair/independently establish function boundaries, then compare parser instructions with documented defaults |
| Which 2.0.200 interfaces work in the installed 2.0.185 build? | Unresolved individually | Per-function binary and controlled runtime evidence; patch-note presence alone is insufficient |
| What are complete BZN/TER/SKY/WAT/MSH/BMF/PAK layouts? | Partial | Version-specific parsers, sample corpus and parse/roundtrip comparisons; binary signatures alone do not prove schemas |
| How do save/resync, deterministic simulation and lockstep behave? | Unresolved | Controlled same-build missions, saved-state comparison, debugger or recorded network evidence |
| How do renderer submission, terrain LOD, physics and pathfinding work internally? | Unresolved | Focused function/call/data-flow analysis and behavior-specific observations |
| Are every public document and visual tutorial archived? | Bounded collection | Additional source discovery, images/video and large art packs remain external |

These are research directions, not assertions that missing behavior was tested or that unavailable source exists. The present deliverable is the collected reference library and initial static evidence.
