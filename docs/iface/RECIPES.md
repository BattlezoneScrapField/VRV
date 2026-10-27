# IFace recipes and lifecycle rules

[Reference home](../IFACE_REFERENCE.md) · [Console](CONSOLE.md)
· [SDK](SDK.md) · [CFG](CFG.md)

Examples below identify their intended context. They were assembled from
reviewed SDK contracts, native handlers and project configurations. A source
example is not a fresh in-game acceptance test.

## Map loading routes

| Route | Filename / state | What is established |
| --- | --- | --- |
| `game.load [filename]` | Native editor/game load flow | Stock editor Load and Ctrl+O call it. Public185 reads an optional string and enters a guarded load path; a stored filename selects its no-prompt branch, otherwise a dialog path is used. The handler is gated by editor/game state and network status. |
| `mission.load [filename]` | Configured save-file directory / selected mission filename | Escape's save/load screen uses it. The handler optionally updates the selected filename, then the load action builds a path under the saves directory. It is not a lookup of an arbitrary map in the active resource stream. |
| `shell.single.launch [filename]` | Single-player shell | An optional string overrides the current selection, then the normal shell launch transition is requested. VRV uses it for its preparation/trip missions. |
| `shell.instant.name` + `shell.instant.launch` | IA shell state | Uses the selected BZN and IA setup variables; load selection data before applying overrides. |
| `network.session.svar0` + lobby/launch commands | Multiplayer session | Sets the map slot, after session creation and before network launch. Other clients and dependencies still have to be ready. |

The public185 static inventory contains these names, not a stock registered
`loadmap` command. A mod can register its own name; absence from this static
scan is not proof that no extension implements one.

For a shell button that starts an installed mission resource, the project has
this established pattern:

```text
OnEvent("Launch")
{
    Cmd("shell.single.launch 'example.bzn'");
}
```

The filename is illustrative; the resource must exist and the normal mission
dependencies must be available. It is a shell launch recipe, not a guarantee
that invoking the same command from an arbitrary mission callback switches
the current map correctly.

The editor command can be issued through the SDK when its engine context is
appropriate:

```cpp
// Editor context, using a map resource already available to that context.
IFace_ConsoleCmd("game.load 'example.bzn'", false);
```

This is a handler-backed form, not a newly replayed runtime test. Document a
working target build and resulting map transition before promoting it to an
automatic mission-to-mission transition mechanism. A `void` console call,
normal process exit or resolved map filename is insufficient evidence.

The distinction is also why a map load failure before the mission DLL is
constructed cannot be repaired from that DLL's `InitialSetup`. BZN layout
compatibility is covered separately in [BZN_COMPAT_SPEC.md](../BZN_COMPAT_SPEC.md).

## Starting Instant Action from CFG

The production sequence first loads selection data, then applies the desired
settings, then launches:

```text
Cmd("shell.instant.load");
Cmd("shell.instant.name 'example.bzn'");
Cmd("shell.instant.loadDataSelChanged");
Cmd("shell.instant.difficulty 1");
Cmd("shell.instant.computerforce 1");
Cmd("shell.instant.playerforce 1");
Cmd("shell.instant.goaltype 1");
Cmd("shell.instant.launch");
```

Values of 1 are an example policy, not a universal difficulty/mission enum.
The mission DLL and map `.inf` determine the semantics of many options.
The current VRV source adds race, starting recycler, starting units, AIP and
mode values; see
[vrv_playnow_roll.cfg](../../mod/Data/Config/Shell/vrv_playnow_roll.cfg).

Important variable families:

| Family | Role / qualification |
| --- | --- |
| `shell.instant.name` | Selected BZN resource name |
| `shell.instant.difficulty`, `.computerforce`, `.playerforce`, `.goaltype` | Native IA selection values |
| `options.instant.myrace`, `.hisrace`, related index values | Race selection used by the IA setup |
| `options.instant.intN`, `.floatN`, `.boolN`, `.stringN` | Option slots; the mission/configuration supplies their meaning |

A name containing `boolN` does not prove that the mission treats its value as
only 0/1. For example, VRV's inspected `bool21` slot carries a mode choice of
2 in its initial recipe. Do not transplant a VSR/VRV slot number into another
DLL and assume the same setting.

The shell CFG tree has no established random-number/conditional facility.
VRV prepares a roll in C++ and hands a plain command sequence to a hidden
control's activation event. This keeps selection policy outside the CFG
interpreter while retaining the native launch path.

## Hosting MPI from the shell

The project uses a staged flow:

1. Set `network.session.namebox` and optional server text; enter multiplayer.
2. Allow shell/session initialization to complete.
3. Invoke `network.session.create`, then `shell.multi.createGame`.
4. Set `network.session.svar0` to the BZN resource name.
5. Complete the lobby/map setup and wait for the required ready state.
6. Invoke the applicable `shell.multi.launch` / `network.launch` path.

The concrete UI and timer stages are in
[vrv_mpinow_roll.cfg](../../mod/Data/Config/Shell/vrv_mpinow_roll.cfg).
Its fixed delays belong to that recipe; they are not documented guarantees
for a remote client, Steam session creation or asset availability. Assigning
`svar0` alone does not create a lobby or synchronize an arbitrary map transfer.

Names such as `shell.multi.session.create` and `network.session.create`
both exist in the registry catalogue; that does not establish that they are
interchangeable. Use the sequence implemented by the matching shell CFG.

## Returning to the menu

The project observed `mission.abort` / `mission.exit` entering confirmation
flows, and `mission.reset` restarting the current mission flow. They are not
equivalent to an unconditional, silent return to the main shell.

VRV's preparation mission uses a measured native return-to-shell boundary and
resets its campaign route. That is a version-gated native adapter, not a new
portable IFace console command. Its source is
[MapPreparation.cpp](../../src/shared/MapPreparation.cpp).
If that boundary is unsupported, the source records a failure rather than
pretending the command interface provides the same operation.

## Registering a mission command

Choose an owned namespace such as `script.ifacedemo.*`. Bootstrap its typed
variables once for the VarSys lifetime, before the mission reads them:

```text
ConfigureVarSys()
{
    CreateInteger("script.ifacedemo.ready", 0);
    CreateInteger("script.ifacedemo.level", 0);
    SetIntegerRange("script.ifacedemo.level", 0, 10);
}
```

Then register using a guard whose lifetime matches the registry, not a DLL
static that is reset on a reload:

```cpp
// After the variables above have been initialized:
if (IFace_GetInteger("script.ifacedemo.ready") != 1) {
    IFace_CreateCommand("script.ifacedemo.apply");
    IFace_SetInteger("script.ifacedemo.ready", 1);
}

// In the mission's ProcessCommand override:
if (crc == CalcCRC("script.ifacedemo.apply")) {
    pendingLevel = IFace_GetInteger("script.ifacedemo.level");
    pendingApply = true;
    return;
}
// Forward unowned CRCs to the mission's base handler.
```

Invoke it with variables plus a command:

```text
Cmd("script.ifacedemo.level 3");
Cmd("script.ifacedemo.apply");
```

The queued work still needs the mission's appropriate execution and network
protocol. This example demonstrates dispatch and parameter transport, not
authoritative multiplayer gameplay changes. A command guard must also be
versioned/updated when the set of registered commands changes.

The production guard and forwarding pattern is in
[UnitOrders.cpp](../../src/shared/UnitOrders.cpp) and
[InstantMission.cpp](../../src/instant/InstantMission.cpp).
The separate EXU2 route can read command arguments directly; see
[SDK extensions](SDK.md#extrautilities2-command-arguments-and-varsys-control).

## Updating a bound UI value

For an already created integer variable:

```cpp
const int shown = IFace_GetInteger("script.ifacedemo.level");
if (shown != desiredLevel) {
    IFace_SetInteger("script.ifacedemo.level", desiredLevel);
}
```

This avoids redundant native notifications. It does not replace legitimate
authoritative updates or pending-revision acknowledgements. The T-407
radio-button evidence describes a press spanning several poll ticks; a
high-level map of variables that suppresses equal-value notifications would
miss that engine behavior.

For listboxes, pair a stable `UseVar` with the correct string/integer type.
Read selection after the list has been populated, and distinguish item keys
from labels. Do not retain control pointers across a shell rebuild.

## Editor hotkeys

The stock editor has separate enter/exit configuration hooks. VRV adds its
bindings from an editor-specific file:

```text
Bind("+shift 3", "editor.height.size.width 16;editor.height.size.depth 16;editor.texture.size.width 16;editor.texture.size.depth 16");
Bind("+alt P", "editor.object.mode.place");
```

These are literal production examples from
[vrv_editor_keys.cfg](../../mod/Data/Config/Editor/vrv_editor_keys.cfg).
Native `editor.*` actions and their variable families require editor state.
CFG changes bind or configure existing engine behavior; they do not implement
a new editor tool in the mission DLL.

## Generated resources and virtual filesystem lifetime

The existing runtime loader follows this pattern:

1. Read originals through the source resource stream.
2. Generate owned resources in a private session directory.
3. Expose the directory through a loader CFG using a resource name.
4. Execute the generated mount CFG, then select the intended overlay.
5. Verify that resource lookup resolves the new generation.
6. Load UI fragments in their correct scale domains, once per lifecycle.
7. Switch back/unmount before releasing files still indexed by the engine.

An example loader configuration is
[vrv_map_loader.cfg](../../mod/Data/Config/Runtime/vrv_map_loader.cfg).
Its `@mydocsdir` path is used by the filesystem configuration, while
`IFace_Exec` receives the CFG resource name. The production implementation
also handles duplicate indexed names, private leases and deferred cleanup;
see [Workshop runtime installation](../WORKSHOP_NATIVE_INSTALL.md).

The shell rebuild can reopen an earlier mounted copy of a same-named CFG.
VRV's return-page code refreshes those mounted copies rather than assuming
the newest physical file automatically wins. New files added to an existing
indexed directory may need a fresh mount/index stage.

## Launch flags and UI bootstrap

The game has native command-line options, documented separately in
[CMDLINE.md](https://steamcommunity.com/sharedfiles/filedetails/?id=1493766557&l=english). A custom flag is not automatically
an IFace command. VRV's `/fast`, `/playnow`, `/mpi-fast`, `/mpifast` and
`/mpinow` are interpreted by its own
[AutoStart.h](../../src/shared/AutoStart.h), after which a generated hidden
control and timer perform the launch. They are not newly discovered stock
public185 launch flags.

VRV's observed startup failure when launching while the shell was still being
built is why this implementation defers the action. Likewise, menu reloads and
return-page selection are part of the lifecycle, not just a single command
string to execute early.

## Native integration notes

Mission `ProcessCommand` is a `void` CRC callback. Some separate native input
hooks return C++ `bool`. For those x86 hooks, only AL is the defined boolean
return; testing the whole EAX can swallow a command when upper bytes are dirty.
The project's actual trampoline tests cover both debug and optimized builds.
This ABI rule belongs to that bridge, not to ordinary CFG parsing; see
[Development: native command ABI](../DEVELOPMENT.md#native-command-abi).

UI actions are local input. A console command invoked on a predicted visual
world or one client does not automatically become a lockstep gameplay action.
Keep mission authority, synchronized intents, profile preferences and UI
presentation as separate parts of the implementation.
