# Console commands and VarSys

[Reference home](../IFACE_REFERENCE.md) · [Full name catalogue](CATALOGUE.md)
· [Sources](SOURCES.md)

## Dispatch and types

The console looks up the first token in VarSys. A command dispatches its CRC
to a registered handler. A typed variable is read or assigned through its
type-specific path. A scope can be listed. The native execution path is
reviewed at public185 RVA `0x337e61` (**RE185**).

The same dotted spelling convention is used for commands and variables:

```text
shell.instant.name 'example.bzn'
shell.instant.launch
```

The first line assigns a string variable. The second invokes a command. A dot
does not imply an API method, an object field, or a command with no arguments.
The catalogue records the creation type where it was statically recoverable.

Command-name CRC processing folds ASCII uppercase to lowercase in the reviewed
engine (`CalcCRC` delegates to RVA `0x32dd81`). Preserve stock spellings in
files and use the engine's `CalcCRC`; it is not the ordinary reflected CRC32
used by tools such as zlib. This observation does not establish equivalent
case handling for every resource filename or UI lookup.

## Arguments and quoting

Arguments follow the name, separated by whitespace:

```text
iface.activate MyPanel
editor.height.size.width 16
sky.fogColor 80 100 120
network.session.namebox 'An example session'
```

Single quotes group string arguments. They are particularly important inside
the outer double quotes of `Cmd(...)` or a C++ string:

```cpp
IFace_ConsoleCmd("network.session.namebox 'An example session'", false);
```

```text
Cmd("vrv.play.lastseed '02SJ-CN4S'");
```

The second example is VRV-specific. The project observed the unquoted
hyphenated seed failing to arrive as intended; quoting fixed it (**Observed**,
knowledge card `bzcc-shell-cfg-capabilities`, T-420). The console tokenizer
treats punctuation including `-`, `+`, `=`, `;`, quotes and braces specially
(RVA `0x3378aa`). Do not infer shell-style escaping rules from Windows,
PowerShell or C++.

Semicolons can separate a command sequence; the editor binding files use
this to update several brush variables. CFG calls themselves also end in a
semicolon. These are two different parsing levels:

```text
Cmd("editor.height.size.width 16;editor.height.size.depth 16");
```

No general console arithmetic, random expression language or conditional
execution facility was established in the reviewed material. A punctuation
character recognized by the tokenizer does not prove such an operator exists.

## Discovery without guessing arguments

Useful inspection input, entered one line at a time:

```text
console.log 1
help
ls
iface
mission
shell.instant
iface.listclasses
iface.listcontrols
```

**RE185:** `help` and `?` share a handler that lists commands from the root
scope. `ls` uses the broader item-listing path. Entering a scope name goes
through the scope-listing path. A bare variable can display its value; whether
an attempted assignment succeeds depends on its type, flags and handler.

These facilities expose names and values. They are not a complete parameter
reference: `help some.command` was not established as a per-command usage
facility. A missing argument can produce only `Invalid command arguments`.
RVA `0x338025` also distinguishes `Command unavailable at this time` from an
unknown execution error.

Use `IFace_ConsoleCmd(line, false)` while investigating. Its default second
argument is `true`, which suppresses console output; a silent return from this
`void` API is not a success result. The wrapper temporarily changes output
state, invokes the parser, and restores that state (**SDK**, **RE185**,
RVA `0x0d477c`).

`console.log` enables console file logging; `console.dump` invokes the console
dump path. The dump destination/filename was not established here. Read a
completed log after closing the game if it keeps its active log locked.

## Global commands

| Command | Established use | Qualification |
| --- | --- | --- |
| `help`, `?` | List root commands | Same native handler path; not verified as command-specific usage help |
| `ls` | List registry items | Includes more than command names |
| `bind` | Inspect/create a keyboard binding | With two string arguments, enters the binding path; missing arguments enter its listing path |
| `unbind` | Remove a named binding | Requires a string argument |
| `exec <resource>` | Execute a CFG resource | Uses the CFG loader, despite being invoked from the console |
| `quit` | Request engine state exit | An action command, not an inspection command |

The CFG form `Bind("+ctrl O", "game.load");` demonstrates that its first
argument is the key expression and its second is the dispatched command.
For console strings containing a chord or command sequence, use grouped
string arguments. The CFG guide's informal argument labels must be read
against actual stock configurations.

## Native `iface.*` commands

All eleven names below have native command registrations in the public185
capture. The handler is RVA `0x314bf0`.

| Console command | Arguments / effect | Evidence and limits |
| --- | --- | --- |
| `iface.activate <control>` | Request control activation | Handler reads string argument 1 |
| `iface.deactivate <control>` | Request deactivation | Handler reads string argument 1 |
| `iface.toggleactive <control>` | Toggle active state | Handler reads string argument 1 |
| `iface.fadein <control>` | Fade/activate through the engine UI path | Handler reads string argument 1; stock shell startup uses `ShellMain` |
| `iface.fadeout <control>` | Fade out through the UI path | Handler reads string argument 1 |
| `iface.closedialog` | Close the current active dialog through its control callback | Requires an applicable current dialog; no control-name argument was established |
| `iface.listclasses` | List known control classes and defined types | A defined type can be printed with its base type |
| `iface.listcontrols` | List controls | Handler accepts optional string flags, but their accepted spellings are unresolved; use the bare form |
| `iface.screenshot` | Invoke the native screenshot path | Destination/format not established by this handler review |
| `iface.setlocale` | Name is registered | Argument contract and effect remain unresolved; do not assume it is a stock language-switch API |
| `iface.setnativeres` | Obsolete compatibility command | Public185 explicitly prints an obsolete/remove-from-CFG warning |

`iface.shellresx`, `iface.shellresy` and `iface.shellexpandfont` are variables
or handler notification names, not additional command registrations in this
list. The handler warns about the obsolete resolution settings. The static
catalogue's `integer` type for a UI setting is different from `command`.

Names such as `MyPanel.Child` are control identifiers. In CFG events, `|`, `<`
and `.` resolve relative control paths; see [CFG scope rules](CFG.md#control-paths-and-variable-paths).
Use an existing control name when calling from C++, where there is no current
CFG control scope to borrow.

## Mission, map and shell command families

| Family | Established role | Typical context |
| --- | --- | --- |
| `mission.run`, `.edit`, `.pause`, `.resume`, `.escape`, `.reset`, `.restart`, `.abort`, `.exit` | Mission state transitions and UI | Loaded mission, subject to engine state/network guards |
| `mission.save`, `.load`, `.delete`, `.fileedit` | Saved-file/mission UI flow | Escape load/save screen and its selected filename |
| `game.load`, `game.save` | Native game/editor load/save entry | Editor menu and Ctrl+O binding; handler has editor/network guards |
| `shell.single.launch [filename]` | Start the single-player shell launch path | Shell state; supplied filename overrides the selected value |
| `shell.instant.*` | IA selection, data loading, extras and launch | Instant Action shell |
| `shell.multi.*`, `network.*` | Session creation/join, map selection and launch | Multiplayer shell/lobby |
| `editor.*` | Editor modes, object tools and brushes | Editor, with corresponding variables and controls initialized |
| `control.command.*` | Native unit-command panel actions | Local input/command panel, not an automatically replicated mission API |

The [catalogue](CATALOGUE.md) contains every statically resolved name in these
families, including diagnostics and rendering commands. The
[recipes](RECIPES.md) document the launch sequences with known prerequisites.

## Variables, callbacks and persistence

Strings, integers and floats are distinct VarSys types. Prefer typed SDK
getters/setters when the item is known to be a variable. Keep custom names
under a namespace the mod owns. A name reused with a conflicting type can
abort with a type error; getter/setter calls are not an existence test.

An integer setter is not a silent assignment. The reviewed public185 setter
at RVA `0x333a8d` notifies listeners even for an equal value. The project
traced a radio-button failure through `IFaceVar` and `ICButton`: repeatedly
writing the old value during a press overwrote the button's pending value.
Compare values before polling writes; preserve actual authoritative updates
(**Observed**, T-407; [source record](SOURCES.md#project-knowledge-and-runtime-evidence)).

Mission command registrations can survive mission/DLL reloads in the VRV
integration. A DLL static boolean alone does not establish that re-registration
is safe. The project uses a CFG-created integer guard in the same VarSys
lifetime; see [custom commands](RECIPES.md#registering-a-mission-command).

## Network and prediction boundary

Console dispatch happens on the machine issuing the command. It does not
make an arbitrary UI variable update or gameplay command part of lockstep.
`IFace_SetInteger`/`IFace_SetString` do not replace the network setter APIs.

The SDK explicitly gives `Network_SetInteger`/`Network_SetString` special
host-side propagation behavior for session `ivar*`/`svar*` values; clients
poll, and delivery is not guaranteed to be timely. Use a synchronized gameplay
protocol for authoritative actions. VRV's command-input bridge, intent stream
and prediction-world rules are separate from IFace's ability to execute text.
