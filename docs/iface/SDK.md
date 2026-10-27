# Mission SDK, Lua and extensions

[Reference home](../IFACE_REFERENCE.md) · [Recipes](RECIPES.md)
· [Sources](SOURCES.md)

## Version availability

Declarations below follow the archived 2.0.206.10 SDK. All 38 IFace declarations
were also compared with the linked
[public reference header](https://github.com/VTrider/ExtraUtilities2/blob/27d57bba04c8650d1ca59c6eceabafc82ff80d47/include/ScriptUtils.h)
and match it after whitespace normalization.
`ConstName` is the SDK's constant string-name type; output `Name` parameters
are writable buffers. Build against the header and import library belonging
to the target game. Historical headers also use mutable `Name` for input.

The export comparison uses the project's public185 and private206 inventories.
“Exported” means a matching C++ function name is present. It does not prove
that an arbitrary overload, calling convention or typedef from another SDK
can be used unchanged. [catalogue.json](catalogue.json) retains the exact
archived declarations and symbol-presence results.

## Common API: exported by both inspected builds

Every row below has a matching exported name in public185 and private206.

| C++ signature, without export macros | Contract / use |
| --- | --- |
| `void IFace_Exec(ConstName n)` | Load a configuration/interface resource |
| `void IFace_ExecScaled(ConstName n, bool bMenuScale)` | Load with explicit menu (`true`) or in-game (`false`) scale handling |
| `void IFace_ConsoleCmd(const char* text, bool squelch = true)` | Execute console text; `false` keeps diagnostic output visible |
| `void IFace_Activate(ConstName n)` | Resolve and activate a control |
| `void IFace_Deactivate(ConstName n)` | Resolve and deactivate a control |
| `void IFace_EnterMenuMode()` | Enter the engine's menu UI mode |
| `void IFace_ExitMenuMode()` | Leave that mode |
| `void IFace_CreateCommand(ConstName n)` | Create a mission command routed to `ProcessCommand` |
| `void IFace_CreateString(ConstName n, ConstName value)` | Create a typed string item |
| `void IFace_SetString(ConstName n, ConstName value)` | Update an existing string item |
| `void IFace_GetString(ConstName n, Name out, int maxSize)` | Copy a string into the caller's buffer |
| `void IFace_CreateInteger(ConstName n, int value)` | Create an integer item |
| `void IFace_SetInteger(ConstName n, int value)` | Update an integer and trigger its notification path |
| `int IFace_GetInteger(ConstName n)` | Read an integer |
| `void IFace_SetIntegerRange(ConstName n, int low, int high)` | Set the integer range |
| `void IFace_CreateFloat(ConstName n, float value)` | Create a float item |
| `void IFace_SetFloat(ConstName n, float value)` | Update a float |
| `float IFace_GetFloat(ConstName n)` | Read a float |
| `void IFace_ClearListBox(ConstName n)` | Clear the named listbox |
| `void IFace_AddTextItem(ConstName n, ConstName value)` | Add an item through the SDK's two-argument listbox helper |
| `void IFace_GetSelectedItem(ConstName n, Name out, int maxSize)` | Copy the selected item's returned string into a buffer |

The CFG `AddTextItem(key, text, color)` form has a different argument contract
from the C++ two-argument helper. Do not substitute one for the other. The SDK
comment describes the selected item string but does not fully specify the
key-versus-display-text behavior for every list population mechanism.

```cpp
char selected[128] = {};
IFace_GetSelectedItem("MyPanel.List", selected, sizeof(selected));

char mapName[128] = {};
IFace_GetString("shell.instant.name", mapName, sizeof(mapName));
```

No stock `IFace_SetFloatRange` declaration was found in this header. The
separate CFG primitive `SetFloatRange(...)` is described in the UI guide.

## Additional API: present in private206, absent from public185 exports

| C++ signature, without export macros | Contract / use |
| --- | --- |
| `bool IFace_IsActive(ConstName n)` | Query a control's active state |
| `bool IFace_IsVisible(ConstName n)` | Query visibility; the header itself leaves the exact distinction from active state qualified |
| `void IFace_SetImage(ConstName n, ConstName image)` | Change a control's background image |
| `void IFace_SetImageRect(ConstName n, long x0, long y0)` | Set the image origin; derive the remaining rectangle from control size |
| `void IFace_SetImageRect(ConstName n, long x0, long y0, long x1, long y1)` | Set the full image rectangle |
| `void IFace_FadeIn(ConstName n)` | SDK entry for control fade-in |
| `void IFace_FadeOut(ConstName n)` | SDK entry for fade-out |
| `bool IFace_IsMenuMode()` | Query the engine's menu-mode flag |
| `void IFace_SetViewerModel(ConstName n, const char* model)` | Set a viewer model |
| `void IFace_SetViewerAnim(ConstName n, const char* anim)` | Set a viewer animation |
| `void IFace_SetViewerAmbientColor(ConstName n, float r, float g, float b)` | Set viewer ambient color |
| `void IFace_SetViewerDiffuseColor(ConstName n, float r, float g, float b)` | Set viewer diffuse color |
| `void IFace_SetViewerDiffuseDir(ConstName n, float x, float y, float z)` | Set viewer light direction |
| `void IFace_SetViewerModelDistance(ConstName n, float dist)` | Set viewer distance |
| `void IFace_SetViewerModelInclination(ConstName n, float angle)` | Set inclination |
| `void IFace_SetViewerModelRotation(ConstName n, float rotation)` | Set model rotation speed |
| `void IFace_SetViewerModelAngleLimits(ConstName n, float min, float max)` | Set viewer angle limits |

The console commands `iface.fadein` and `iface.fadeout` already exist in
public185, even though these newer SDK export names do not. This illustrates
why console capability and SDK-export availability need separate checks.
A game-specific adapter is another implementation, not proof of a stock
public185 export.

## Configuration loading and scaling

**SDK + RE185:** `IFace_Exec` copies the resource name into a bounded local
buffer and, when an extension is present, goes through the engine's
resolution-aware name selection. The guide describes a 256-character limit;
use short resource names rather than relying on an edge-length truncation
contract. Supplying no extension follows a different path without that
resolution-specific selection.

`IFace_ExecScaled` explicitly switches the scale mode for its extension-based
loading path and restores the previous flag. Its no-extension branch goes
straight to the loader. Include `.cfg` when relying on menu/game scale
selection. The reviewed wrapper is RVA `0x09fa75`.

VRV's runtime loader uses `false` for HUD fragments and `true` for the escape
screen. Key-binding CFGs contain no UI geometry and use ordinary execution.
The distinction fixed a clipped-menu regression; see
[WORKSHOP_NATIVE_INSTALL.md](../WORKSHOP_NATIVE_INSTALL.md).

Resource names resolve through the active virtual filesystem. An arbitrary
absolute Windows filename is not an equivalent input. Missing required CFGs
and invalid definitions can terminate loading; preflight known resources with
the appropriate file API. A loader may choose `ExecOptional` when a file is
explicitly optional. Neither `IFace_Exec` nor `IFace_ConsoleCmd` returns a
general command-success boolean.

## Registering and receiving mission commands

`IFace_CreateCommand(name)` creates a VarSys command and installs the mission
callback on its scope. In public185 the wrapper is RVA `0x09f9fc`, and the
callback at `0x09fbd8` forwards the CRC through the current mission export when
the relevant engine state permits it. The callback also invokes a secondary
native path; this review does not assign undocumented semantics to that call.

The C++ mission receives:

```cpp
void MyMission::ProcessCommand(unsigned long crc)
{
    if (crc == CalcCRC("script.ifacedemo.refresh")) {
        pendingRefresh = true;
        return;
    }
    DLLBase::ProcessCommand(crc);
}
```

`ProcessCommand` receives a CRC, not an argument array or command text. Typed
VarSys variables are a portable way to supply parameters. Preserve the base
handler for commands the mission does not own. Register once per actual
VarSys lifetime, not once per `Execute` tick; see the guard example in
[Recipes](RECIPES.md#registering-a-mission-command).

## Lua bindings

The documented Lua surface includes the common `IFace_*` operations. Lua
getters return values/strings rather than taking C++ output buffers. The Lua
guide exposes scaled loading as `IFace_Exec(filename, menuScale)`; the C++
export is named `IFace_ExecScaled` instead. Check the loaded LuaMission's
implementation before using either spelling in Lua.

```lua
-- Requires a LuaMission that exposes these stock bindings.
IFace_ConsoleCmd("iface.listcontrols", false)
local name = IFace_GetString("shell.instant.name")
```

A C++ export does not imply an identically named Lua global. The archived
legacy `BZ2-LuaMission/lua/_api.lua` FFI wrapper contains inconsistent signatures
and forwarding bodies; it is historical evidence, not the authoritative ABI
for modern BZCC. Prefer the installed SDK and the actual LuaMission binding.

The EXU2 maintainer's compatibility table distinguishes public185 DLL support
from its LuaMission integration and newer builds. It does not justify assuming
that every modern Lua example runs on an unmodified public185 installation.
See the [maintainer's compatibility section](https://github.com/VTrider/ExtraUtilities2#compatibility)
and the pinned source details in [Sources](SOURCES.md).

## ExtraUtilities2: command arguments and VarSys control

These APIs are extensions, not additional stock public185 ScriptUtils exports.
Contracts below come from the inspected EXU2 source/header revision.

| C++ API in `exu2` | Established contract |
| --- | --- |
| `int IFace_GetArgCount()` | Includes the command-name token; first supplied argument is index 1 |
| `bool IFace_GetArgFloat(int arg, float& out)` | Parse a float; false leaves the output unchanged |
| `bool IFace_GetArgInteger(int arg, int& out)` | Parse an integer |
| `bool IFace_GetArgString(int arg, char*& out)` | Obtain a string argument |
| `bool IFace_GetArgBool(int arg, bool& out)` | Accept case-folded `true`/`false`, or integer 0/1; other values fail |
| `void VarSys_CreateCmd(ConstName name)` | Low-level command creation without the mission `ProcessCommand` registration; source clears `NODELETE` |
| `bool IFace_DeleteItem(ConstName name)` | Delete an item and its subitems; report whether it exists/succeeds |
| `void VarSys_RegisterHandler(ConstName scope, VarSysHandler handler, unsigned long magic)` | Register `void(unsigned long crc)` for a scope; header recommends magic 0 and leaves other values untested |
| `void VarSys_InstallGlobalHandler(VarSysHandler handler)` | Install the extension's global hook; inspected implementation invokes custom handler and then saved stock handler |
| `void VarSys_UninstallGlobalHandler()` | Restore the saved stock global handler |
| `bool VarSys_GetVarFlag(ConstName name, VarFlag flag, bool& status)` | Return item existence and the requested flag's state |
| `bool VarSys_SetVarFlag(ConstName name, VarFlag flag, bool status)` | Change a known flag if the item exists |

Known EXU2 flag values are `CONST = 0x4` and `NODELETE = 0x8000`. The header
explicitly leaves the rest unresolved. Deleting a scope affects its subtree;
do not treat it as a single command's unregister operation.

The inspected Lua implementation returns `(value-or-nil, success)` from the
float/integer/string argument getters, although the lightweight definition
file describes only the value. `IFace_GetArgBool` is declared in C++ but is
not in that revision's Lua export table. Low-level handler registration is
also not offered as a Lua binding there. Lua flag helpers are named
`IFace_GetVarFlag` / `IFace_SetVarFlag`, unlike the C++ `VarSys_*` names.

```cpp
// Inside a command callback, with compatible EXU2 loaded:
int count = 0;
if (exu2::IFace_GetArgCount() == 2 &&
    exu2::IFace_GetArgInteger(1, count)) {
    // Copy/queue this value according to the mission's execution protocol.
}
```

No lifetime guarantee for an argument string beyond the command callback was
established here; copy data needed later. EXU2 compatibility and its versioned
native offsets must be checked independently of these API names.

## Related networking APIs

`Network_SetInteger(name, value)` and `Network_SetString(name, value)` are SDK
operations with special propagation for host-owned session `ivar*`/`svar*`
variables. They do nothing when the caller is not the MP host, clients poll,
and the SDK warns that delivery can be delayed substantially. They are not
a general deterministic gameplay-command transport. See
[network boundaries](CONSOLE.md#network-and-prediction-boundary).
