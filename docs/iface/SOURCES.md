# Sources, evidence and coverage

[Reference home](../IFACE_REFERENCE.md) · [Catalogue](CATALOGUE.md)

Reviewed **2026-10-27**. This reference combines archived documentation,
SDK declarations, inspected configurations, existing project runtime evidence
and additional read-only analysis of the engine capture. No running game's state was changed for this work.

## Primary documentation and code

| ID | Source | Use in this reference |
| --- | --- | --- |
| S1 | [UI Config Documentation](https://steamcommunity.com/sharedfiles/filedetails/?id=1497464096&l=english), GenBlackDragon; inspected from a local archive | CFG grammar, scopes, properties, control classes, streams |
| S2 | [Lua Scripting Documentation](https://steamcommunity.com/sharedfiles/filedetails/?id=1488402495&l=english), GenBlackDragon; inspected from a local archive | Lua IFace surface, with signature ambiguities checked against C++ |
| S3 | [Public SDK reference copy](https://github.com/VTrider/ExtraUtilities2/blob/27d57bba04c8650d1ca59c6eceabafc82ff80d47/include/ScriptUtils.h) | 38 IFace declarations; C++ types, networking and callbacks |
| S4 | [Archived command-line guide](https://steamcommunity.com/sharedfiles/filedetails/?id=1493766557&l=english) | Native launch flags as a separate interface |
| S5 | Installed `bz2r_res/config/**/*.cfg` | Stock command invocations, bindings, event wiring and creation contexts |
| S6 | [VRV configuration tree](../../mod/Data/Config) and [runtime documentation](../WORKSHOP_NATIVE_INSTALL.md) | Working project launch/lifecycle patterns and scale domains |
| S7 | [ExtraUtilities2 source](https://github.com/VTrider/ExtraUtilities2/tree/27d57bba04c8650d1ca59c6eceabafc82ff80d47), local `reference/ExtraUtilities2` at that commit | Argument getters, Lua return values, low-level VarSys handlers and flags |
| S8 | [Nielk1's Advanced Lua API](https://github.com/Nielk1/BZCC-Advanced-Lua-API/tree/4a8963f3bde9dffbcd60e13d88d8284dfca39634) | Historical console logging example and wrapper/framework context |
| S9 | Project public185 decrypted capture and export/function index | Registration types, wrapper behavior, native command handlers and load routes |

The guide archive's dates and authors are recorded in
the local `BATTLEZONE/DOCS/SOURCES.json` manifest (not distributed).
The SDK archive was copied while the installation reported 2.0.206.10; that
historical note is not a claim about today's installed executable. The
installation inspected for this reference reports **2.0.185**.

The EXU2 source pin is the revision actually inspected. Its compatibility
policy, supported game builds and distributed binary versions can change;
consult the [maintainer's current README](https://github.com/VTrider/ExtraUtilities2#compatibility)
before integration. EXU2 APIs are not silently attributed to the stock SDK.

The old FFI file `reference/BZ2-LuaMission/lua/_api.lua` is intentionally not
used as an ABI oracle. Its mismatched argument conversions/forwarding do not
override the installed SDK or a modern LuaMission's export table.

## Engine capture identity

The project's public185 target is identified by PE timestamp `0x5cd3ca32`
and image size `0x0a997000`. The analysis capture was rebased to
`0x00de0000`. RVAs in the catalogue are offsets from that image base, not
portable absolute addresses.

The installed Steam executable and the project's live/decrypted capture are
different carriers. The on-disk executable has its own image base and a
protected code section. The command analysis used the captured `.text`,
`.rdata` and `.data` bytes, not a disassembly of the protected on-disk code.
No proprietary executable, memory section or full decompiled source is
included in this documentation.

| Local evidence carrier | SHA-256 |
| --- | --- |
| `.freebuff/public-port-185/public-2.0.185-live.exe` | `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7` |
| `.freebuff/public-port-185/text.bin` | `369d6583b01217714f6001428d5298542b6fadacceeea5f8d6d1b0718c4f99b1` |
| `.freebuff/public-port-185/rdata.bin` | `46c161edc8c4c01453071107c11ee983a3cddd1c538fad4723fb77533252c4e1` |
| `.freebuff/public-port-185/data.bin` | `d3b3ab41fd3e1df411e18774b592a8b8ef13ab7a75e77a07a9ceb8604e47ad46` |
| `.freebuff/public-port-185/functions.tsv` | `c494a0813354b9ce6f395b547fa3330c2934e6f5eb6dea7059c7a2e2e7e5023e` |
| `BATTLEZONE/DOCS/SDK/ScriptUtils.h` | `4428b2aa5c7b6772ef9848d36954a1eb3b156a300a96189ed576d1c922bbaa70` |

The `.freebuff` paths are local evidence, relative to the outer BZDECOMP
workspace; they are not promised to exist in a public VRV checkout. Section
RVAs are `.text = 0x1000`, `.rdata = 0x353000`, `.data = 0x45c000`.
The machine-readable metadata also hashes both public/private export inventories
used for the SDK comparison.

## Static inventory method

1. Read the existing Ghidra function index and captured executable sections.
2. Disassemble 14,117 indexed functions with Capstone in x86 mode.
3. Identify direct calls to the creation functions below. Recover literal
   name arguments from immediate/register/stack setup where resolvable.
4. Preserve registration kind, creation call RVA and containing function RVA.
5. Match handler scopes where their literal scope and callback can be recovered.
6. Scan stock CFGs and VRV's source CFG tree, excluding comments and quoted
   display text from primitive detection. Record literal `Cmd` and `Bind`
   invocations; split command sequences outside their grouped arguments.
7. Keep CFG-only names separate from native creation evidence and keep
   VRV-only names separate from stock uses.
8. Compare archived SDK function names with public/private export inventories.

| Creation/registration function RVA | Inferred role, checked against SDK wrappers |
| --- | --- |
| `0x333594` | Command creation |
| `0x3335c8` | Integer creation |
| `0x33353a` | String creation |
| `0x333604` | Float creation |
| `0x3334d4` | Scope handler registration |

The scan found 959 direct creation/handler-registration call sites: 460
command, 250 integer, 79 string, 55 float and 115 handler calls. It recovered
448 command-name occurrences, representing **447 distinct command names**,
and **326 typed variable names**. Dynamic/unresolved arguments are omitted
from the typed-name totals.

The CFG survey includes **151 stock** and **52 VRV** files. It records 936
observed command-name spellings across `Cmd`/`Bind` input, including case
variants and variable assignments. After matching with native registrations,
201 additional names have stock CFG evidence and 450 are VRV-only. They remain
unresolved as to native creation type; no argument signature is invented.

The machine-readable inventory records every retained source invocation and
the hashes of all 203 CFG inputs. `stock/config/...` means a path beneath
`$BZCC_DIR/bz2r_res/config/`; `vrv/mod/Data/...` means the VRV source tree.
The source labels are provenance identifiers, not filesystem links.

For publication, the CFG survey was refreshed from a captured local
working-tree snapshot at **2026-10-27 18:51:20 UTC**. Its workspace HEAD was
`5e593d6cc84b82923b91ac502206f545a0ff6a37`, but generated CFGs can contain
uncommitted local changes: this is context, not a claim that every input byte
comes from that Git revision. The per-file hashes identify the actual inputs.
Repository source links illustrate the implementation and can differ from
these captured inputs as development continues. The original CFG files and
local archives are not bundled with this reference.

There are also 1,463 simple dotted strings in the captured `.rdata`. A string
can be an asset filename, diagnostic or unused identifier. Those strings were
not all promoted to commands. Conversely, an absent literal does not rule out
a dynamically constructed item.

This is a mechanical static inventory with manual review of the important
wrappers and handler paths below. It is not independent behavioral validation
of every catalogue entry or a complete dump of a live registry.

## Reviewed native paths

Ghidra was run against the existing project with `-readOnly -noanalysis`.
New decompilation exports are local under
`.freebuff/iface-docs-20261027/decomp/`; project changes were discarded.

| Public185 RVA | Reviewed path / result |
| --- | --- |
| `0x09f9fc` → `0x09fbd8` | `IFace_CreateCommand` and forwarding to the active mission's CRC callback |
| `0x09fb51` | `IFace_Exec`: bounded resource-name copy and resolution-selection path |
| `0x09fa75` | `IFace_ExecScaled`: explicit scale mode in the extension-based path, previous flag restored |
| `0x0d477c` → `0x33816b` | `IFace_ConsoleCmd`: temporary output state and console parser invocation |
| `0x3378aa` | Console tokenization and punctuation configuration |
| `0x337e61` | Registry-item type dispatch: command, scope or typed value |
| `0x33759c`, `0x337630` | Command/variable/scope listing and value formatting |
| `0x338025` | Generic invalid-argument / unavailable-command diagnostics |
| `0x06bf57` | Global `help`, `?`, `ls`, bind/unbind and exec paths |
| `0x11bf1c`, `0x11cde4` | Mission command handler and saved-directory load action |
| `0x120508` | Shared shell handler: single, instant and multiplayer shell branches |
| `0x192e26`, `0x1938b5` | `game.load`/`game.save` guards and selected-file/dialog branch |
| `0x21b499`, `0x21cb29` | Native load request paths, including selected filename without prompt |
| `0x1c75e1` | Network command dispatcher |
| `0x314bf0` | All reviewed `iface.*` command branches; obsolete-resolution diagnostics |
| `0x337542` | Console logging/dump callback |
| `0x32dd81` | Name CRC processing and ASCII lowercase translation table |

Command CRCs were recomputed with the captured engine tables to label relevant
handler branches. The matches include `iface.activate = 0x971ad37f`,
`game.load = 0xdb3d7886`, `mission.load = 0xbbf746c4` and
`shell.single.launch = 0x75e70434`. C++ integrations should call `CalcCRC`
instead of copying an unrelated CRC implementation.

Decompiler guesses about parameter types, structure fields and inlined calls
were not taken as a complete ABI specification. The installed SDK, assembly
call setup and stock caller context take precedence over a guessed C prototype.

## Project knowledge and runtime evidence

The following knowledge cards were read as project evidence; their local
paths are under `.saipen/KNOWLEDGE/cards/` in the outer workspace. Reading them
did not start the protocol or change its state.

| Card / source | Included finding | Evidence boundary |
| --- | --- | --- |
| `bzcc-shell-cfg-capabilities.md` | Shell-tree reloads, precomputed randomness, IA/MPI setup, quoted hyphenated strings, explicit list binding, conflicting types | Prior project observations, including T-420; no new runtime replay |
| `bzcc-native-ui-equal-value-notify.md` | Equal-value integer writes notify controls and can erase a pending radio press | T-407 trace and production test references |
| `bzcc-x86-command-bool-return.md` | Native bool return is consumed from AL; optimized/debug distinction | T-327 bridge tests; does not turn mission `ProcessCommand` into a bool API |
| `bzcc-public185-binary-map-layout.md` | A map can fail before the mission DLL loads despite a matching BZN version | Prior map-loader evidence; separates format failure from IFace/mission initialization |

Important supporting project sources:

- [WorkshopBootstrap.cpp](../../src/shared/WorkshopBootstrap.cpp): resource names,
  stream mounting, scaling and one-time UI application.
- [RuntimeSession.h](../../src/shared/RuntimeSession.h): indexed resource/file lifetime.
- [MapPreparation.cpp](../../src/shared/MapPreparation.cpp): preparation shell launches,
  map loading boundary and native return-to-menu adapter.
- [AutoStart.h](../../src/shared/AutoStart.h): custom launch options and deferred controls.
- [PlayNowMenu.h](../../src/shared/PlayNowMenu.h): persisted menu values and mounted-copy refresh.
- [UnitOrders.cpp](../../src/shared/UnitOrders.cpp): VarSys-lifetime registration guards,
  typed options and command forwarding.
- [EngineCommandInput.h](../../src/shared/EngineCommandInput.h) and
  [development guard](../DEVELOPMENT.md#native-command-abi): actual x86 callback bridge.
- Local `.saipen/evidence/T-407/native-var-button-contract.txt`: setter/observer
  trace at RVAs `0x333a8d`, `0x333e9c`, `0x3271f9`, `0x323313`.

## Open questions and honest limits

| Topic | What remains unresolved |
| --- | --- |
| Complete live registry | State-dependent/dynamic names need runtime inventories from shell, mission, editor and multiplayer contexts |
| Every command's parameters | A creation call establishes a name/type, not full arguments or permission/state rules |
| `iface.setlocale` | Registered name found; a useful argument/effect contract was not established |
| `iface.listcontrols` flags | Two flag CRCs are recognized, but their textual spellings were not resolved; the bare command is documented |
| Per-command help | No general `help <command>` usage facility was established; many errors are generic |
| Arbitrary mission-to-mission switching | Reviewed load routes do not replace target-build runtime validation and cleanup/network checks |
| Screenshot/dump destinations | Handler entry points were identified, destination/format contracts were not verified |
| Lua availability | Depends on the loaded LuaMission/extension and game build; export presence alone does not prove a Lua binding |
| UI active vs visible | Preserve the two APIs' distinction; the SDK comment itself qualifies the semantics |
| Unquoted punctuation and escaping | Single-quoted string grouping is established; a complete cross-version grammar/escape specification is not |
| Conditional/random CFG logic | No general facility was established; project logic is implemented outside the CFG tree |
| Other executables | RVAs and recovered implementations are public185-specific; private206 comparison is an export/API comparison |

## Verification of this documentation

`python tools/verify_iface_docs.py` (in the sibling `_BZ_REA` workspace) runs the
mechanical part: it regenerates `FUNCTIONS.md` from the measured records and
fails on any difference, resolves every relative link and `#anchor` in this
directory, and rebinds `branches.json` and `unindexed.json` to the capture,
catalogue and branch hashes they were produced from. The catalogue's own counts were reconciled with the recorded
static registrations/CFG inputs when it was generated. The work changes
documentation and inventory data; it does not change engine hooks, mission code,
build flags or game resources. No game-runtime or multiplayer acceptance is
claimed from a document check.
