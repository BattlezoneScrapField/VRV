# Battlezone Combat Commander engine research

This is the canonical entry point for the engine documentation requested for the game's revival. It combines existing project knowledge, attributed public references and new analysis. **The research is active.** The collected interfaces and initial findings do not constitute a recovered or fully documented engine.

The measured installed target is `battlezone2.exe` **2.0.185** in `V:\__STORE_V\_SOFT\Steam\steamapps\common\BZ2R`. The user-facing name `battlezone.exe` refers to this installation; no second executable with that filename was selected.

## Read by question

| Topic | Canonical reference |
| --- | --- |
| What is already covered, and what still needs evidence? | [Research plan](RESEARCH-PLAN.md) |
| Which carrier and address space support a native claim? | [Binary carriers](BINARY-CARRIERS.md), existing [capture source record](../iface/SOURCES.md#engine-capture-identity) |
| Is any exported API undocumented, and where does undocumented behaviour live? | [Export surface](EXPORTS.md) and the [object model](OBJECT-MODEL.md) |
| Where are the public documents, and which editions are duplicates? | [Source catalog](SOURCES.md) and `source-registry.json` |
| Exact mission callback layout and SDK/native linkage | [Mission ABI](MISSION-ABI.md) |
| Native classes, inheritance and vtable observations | [Object model](OBJECT-MODEL.md) |
| ODF keys, cache, grammar and typed getters | [ODF native investigation](ODF.md) |
| Which source modules and subsystems does the engine contain? | [Module inventory](MODULES.md) |
| CFG grammar, typed variables, console commands and native IFace | Existing [IFACE reference](../IFACE_REFERENCE.md) and [source/evidence boundaries](../iface/SOURCES.md) |
| BZN map layout, version ambiguity and conversion | Existing [BZN compatibility specification](../BZN_COMPAT_SPEC.md), [measured public185 findings](../GBD_PUBLIC185_PORT.md) |
| Native command hook ABI and its actual tests | Existing [development documentation](../DEVELOPMENT.md#native-command-abi) |
| Current-world input, motion and jet observations | Existing [MPI motion trace](../MPI_MOTION_TRACE.md), [object trace](../OBJECT_TRACE.md), [jet trace](../JET_TRACE.md) |
| What belongs in published VRV source? | Existing [provenance](../PROVENANCE.md) and [licensing](../LICENSING.md) |

Each topic has one authored explanation. Existing documents remain canonical; the table links them rather than recreating them. Public source editions are registered once by source identity and content hash. Source text and authored interpretation are separate artifacts: the former preserves attribution, while the latter records the evidence and remaining uncertainty.

## Evidence location

The sibling `_BZ_REA` workspace contains the REA installation, collection/search tools and complete local analysis records. Engine binaries, captured sections, SDK payloads, Ghidra databases and full decompiler output remain outside the VRV source tree. Topic documents reference hashes, Evidence IDs and stable relative paths to those local records; a public checkout alone does not contain every private evidence artifact.

The raw public web archive is retained once in `_BZ_REA/corpus/web`. The local source store here holds normalized public documentation with exact-identity deduplication. Its `.gitignore` keeps third-party reference payloads out of accidental publication. No upstream redistribution grant is inferred from a readable public URL.

## Version discipline

Core author guides identify **2.0.185**. The collected maintainer patch notes identify **2.0.200**, and some archived SDK/extension references describe later builds. Historical Battlezone II source and extension APIs have their own identities. A newer document is useful evidence of that edition; it does not establish that its APIs exist or behave the same in the installed public build.

All native addresses are reported as an **RVA plus a named carrier**. An absolute address without its image base and artifact hash is insufficient. Source statements, byte observations, static interpretations, prior runtime reports and new runtime observations remain distinct evidence categories.
