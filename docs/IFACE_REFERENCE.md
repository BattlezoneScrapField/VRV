# IFace, console commands and UI configuration

An engine reference for Battlezone Combat Commander, reviewed **2026-10-27**.
The native command analysis targets **public 2.0.185**. The archived
**2.0.206.10 SDK** and private-build export inventory provide a separate API
comparison. Version differences are explicit throughout this reference.

The usual way for a mission DLL to issue an engine command is
`IFace_ConsoleCmd(command, squelchOutput)`. In particular, loading a map through
the command dispatcher does not require a dedicated `LoadMap()` ScriptUtils
function. The command, game state, filename namespace and load route still
matter: `game.load`, `mission.load` and `shell.single.launch` are different
operations. See [map loading](iface/RECIPES.md#map-loading-routes).

```cpp
// Execute a console command and leave its diagnostic output visible.
IFace_ConsoleCmd("iface.listcontrols", false);

// Load a UI/configuration resource. This is a different interpreter.
IFace_Exec("my_interface.cfg");
```

## Start here

| Need | Reference |
| --- | --- |
| Console syntax, discovery, all eleven native `iface.*` commands | [Console and VarSys](iface/CONSOLE.md) |
| C++ declarations, Lua differences, version availability, EXU2 arguments | [SDK and extensions](iface/SDK.md) |
| CFG scopes, controls, events, variables, bindings, filesystem streams | [CFG language](iface/CFG.md) |
| Map loading, Instant Action, MPI, custom commands, UI lifecycle | [Recipes](iface/RECIPES.md) |
| How a name becomes a dispatch branch; item types, registrars and argument helpers | [Dispatch model](iface/DISPATCH.md) |
| Every analysed handler, registrar and callee, with one row per command branch | [Per-function reference](iface/FUNCTIONS.md) |
| Searchable command/variable names with registration RVAs and CFG locations | [Catalogue](iface/CATALOGUE.md) |
| Machine-readable entries, invocations, SDK symbols, source hashes | [catalogue.json](iface/catalogue.json) |
| Provenance, confidence levels, reverse-engineering method and open questions | [Sources and coverage](iface/SOURCES.md) |

## Four things called “IFace”

| Layer | Example | What consumes it |
| --- | --- | --- |
| Console / VarSys | `iface.activate MyPanel` | Tokenizer, typed variable registry and registered command handlers |
| UI CFG language | `Activate("|MyPanel");` | CFG interpreter, with a current control/event scope |
| Mission C++ API | `IFace_Activate("MyPanel");` | An exported SDK function; this particular call resolves a control directly |
| Mission Lua binding | `IFace_Activate("MyPanel")` | The functions exposed by the loaded LuaMission implementation |

`IFace_Exec("file.cfg")` executes the CFG interpreter. It does not execute an
arbitrary console command string. `Cmd("...")` inside CFG crosses into the
console interpreter. `IFace_CreateCommand()` registers a command name; the
mission receives its CRC through `ProcessCommand` when that name is executed.

```mermaid
flowchart TD
    Console[Console input] --> Tokens[Console tokenizer]
    Cpp[IFace_ConsoleCmd] --> Tokens
    Cfg[CFG Cmd] --> Tokens
    Tokens --> Registry[VarSys lookup]
    Registry --> Variable[Typed variable read or write]
    Registry --> Native[Native scope handler]
    Registry --> Mission[Registered mission command callback]
    Mission --> CRC[Mission ProcessCommand with CRC]
    Exec[IFace_Exec or CFG Exec] --> Loader[CFG resource loader]
    Loader --> Controls[Control and event definitions]
    Loader --> Cfg
```

## What the catalogue establishes

The static public185 inventory resolves **447 command names** and **326 typed
variables** at native creation call sites. The CFG survey covers **203 files**:
151 installed stock configurations and 52 VRV configurations. It adds **201
stock CFG-only names** and **450 VRV-only names** whose native type was not
resolved by that scan. The latter group is an extension inventory, not a list
of stock engine features.

A registration identifies a name and its creation type. It does not establish
that the item exists in every game state, that a command is allowed in MPI,
or that its arguments can be guessed from its spelling. Dynamic registration,
generated names and other executable versions require separate inspection.

The API table covers **38 C++ declarations**, including two `IFace_SetImageRect`
overloads. Export presence is checked by symbol name, with the ABI caveat in
the [SDK reference](iface/SDK.md#version-availability).

## Evidence levels

| Label | Meaning |
| --- | --- |
| **SDK** | Declaration or contract in the archived/installed SDK |
| **CFG** | A literal invocation or definition in an inspected configuration |
| **RE185** | Reviewed native registration, handler or wrapper in the decrypted public185 capture |
| **Observed** | Prior project runtime evidence, identified in the sources page |
| **Unresolved** | Name or behavior needs another implementation/runtime check |

Existing runtime observations are attributed to their project evidence. This
documentation session did not launch the game, change a running registry, or
exercise map changes on live clients. Configuration and SDK examples are
source-backed examples, not a claim that every recipe was replayed now.
