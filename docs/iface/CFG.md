# UI CFG language

[Reference home](../IFACE_REFERENCE.md) · [Recipes](RECIPES.md)
· [Original UI guide](https://steamcommunity.com/sharedfiles/filedetails/?id=1497464096&l=english)

This chapter reorganizes the archived UI guide and checks its usage against
stock configurations and VRV. A documented primitive is not necessarily a
console command or an exported C++ function. Configuration syntax is a tree
of calls/scopes, not C++, Lua or a general scripting language.

## Syntax and loading

```text
ConfigureVarSys()
{
    CreateInteger("script.ifacedemo.enabled", 0);
    CreateString("script.ifacedemo.selection", "");
}

CreateControl("IfaceDemo", "WINDOW")
{
    Position(20, 20);
    Size(240, 120);
    Title("IFace example");
}
```

Braces establish a configuration/control scope. Quotes, commas, argument types
and call placement matter. A malformed file can abort UI loading; the engine
log supplies the parse/type error. `//` and block comments occur in stock CFGs.

The stock shell entry resource `bzshell_init.cfg` executes `bzgame_init.cfg`
and issues `Cmd("iface.fadein ShellMain")`. It is not the process's only
configuration entry point: launch/mod filesystem configuration is a separate
stage. The shell tree is rebuilt when returning from a mission in the project's
observed public185 flow.

## Root and configuration primitives

| CFG form | Purpose / scope |
| --- | --- |
| `Exec("file.cfg");` | Load another required CFG resource |
| `ExecOptional("file.cfg");` | Load it if available; absence is permitted |
| `Log("message");` | Write a configuration diagnostic to the engine log |
| `Cmd("console text");` | Dispatch console text |
| `Bind("key expression", "command/input expression");` | Install a key binding; actual stock order is key first |
| `BindDiscrete("control", "key", "key2");` | Configure discrete input; optional second key depends on the call form |
| `BindAnalog("control", "key");` | Configure an analog input binding |
| `ScaleAnalog("control", "key", scale);` | Analog scaling form documented by the guide; check the target input configuration |
| `CreateControl("name", "class") { ... }` | Instantiate a native class or a previously defined control type |
| `ConfigureInterface() { ... }` | Fonts, colors, reusable control types and default sounds |
| `ConfigureCursors() { ... }` | Cursor definitions and standard cursor assignments |
| `ConfigureVarSys() { ... }` | Typed UI variables and ranges |
| `ConfigureFileSystem() { ... }` | Resource streams, path substitutions and profile directories |

The guide also names `ConfigureMultiLanguage` and `ConfigureMono` but leaves
their practical behavior uncertain. No working recipe for them was established
in this review.

Stock bindings, not informal parameter labels, establish the direction of
`Bind`. For example, the stock Ctrl+O entry is:

```text
Bind("+ctrl O", "game.load");
```

`+` and `!` also occur in the input system's expressions; do not transfer a
modifier's meaning between a key chord, a continuous control and console
arithmetic. Use a matching stock binding as the template for the target action.

## Control paths and variable paths

| Form | Resolution in the current CFG control scope |
| --- | --- |
| `|RootPanel.Child` | Start from the root control tree |
| `<Sibling` | Move to the parent, then resolve its child |
| `<<OtherPanel.Child` | Move up twice, then descend |
| `Child.Grandchild` | Descend through child controls |
| `shell.page` in `UseVar` | Full VarSys name |
| `$value` | Variable relative to this control's scope |
| `$<value` | Variable in the parent scope |
| `$<sibling.value` | Variable in a sibling's scope |
| `$|value` | Variable from the root control-variable scope |

The leading `$` enables relative variable resolution. It is not ordinary
console variable substitution or PowerShell interpolation. A control path,
a VarSys name and a resource filename are separate identifiers even when all
three contain dots.

## Interface-wide definitions

| Primitive | Role |
| --- | --- |
| `CreateFont(name, file)` | Register a font resource; guide names `.bmf`/`.bm2` forms |
| `CreateFontRedux(name, fileBase)` | Resolution/scale-aware font family selection |
| `DefineControlType(name, baseClass) { ... }` | Reusable configured control type |
| `DefineColorGroup(name) { ... }` | Named set of UI-state colors |
| `Foreground(state, r, g, b, a)` | Foreground color for that state |
| `Background(state, r, g, b, a)` | Background color |
| `Gradient(state, r, g, b, a)` | Gradient color |
| `DefaultSound(event, resource)` | Default control-event sound |

Font names such as `SYSTEM`, `SMALL` and `MEDIUM` depend on the interface
definitions already loaded. Colors and font names in a stock menu are
resources of that configuration, not universal C++ enum values.

Re-executing a full native configuration containing `DefineControlType`
can fail on duplicate definitions. VRV loads an independent fragment for its
extra native command controls rather than redefining the whole original file
([runtime loader evidence](../WORKSHOP_NATIVE_INSTALL.md)).

## Base control properties

These apply to `IControl`-derived controls, with class-specific behavior on top.

| Property | Role |
| --- | --- |
| `ColorGroup(name)` | Use a defined color group |
| `ForceOpaqueBackground()` | Force opaque background color treatment |
| `Style(style1, style2, ...)` | Add style flags |
| `Geometry(...)`, `Geom(...)` | Anchor and size relationship |
| `Position(x, y)`, `Pos(x, y)` | Position in the applicable UI scale domain |
| `Size(width, height)` | Control dimensions |
| `Align(controlPath)` | Reference another control for alignment |
| `BorderSize(n)`, `BevelSize(n)`, `TabSize(n)` | Border, bevel and tab geometry |
| `Title(text)`, `TitleFont(font)` | Tab/title text and font |
| `TabStop(n)` | Tab-navigation participation |
| `Image(resource, ...)`, `ImageRect(...)`, `ImageTexCoords(...)` | Image and source rectangle/UV selection; optional coordinates depend on the form |
| `Cursor(name)` | Cursor defined by the cursor configuration |
| `Text(text)`, `Font(font)`, `JustifyText(mode)` | Text, font and alignment |
| `Sound(event, resource)` | Override a sound event |
| `OnEvent(event) { ... }` | React to an event |
| `NotifyParent(sourceEvent, parentEvent)` | Translate a child event into its parent's event |
| `PollInterval(n)` | Poll interval used by controls such as timers |

The guide describes pixel units in the configured shell resolution, with
854×480 as its default. The effective on-screen result also depends on the
menu/game scale domain and resolution-specific resources. Do not hard-code
that documentation default as every player's actual render resolution.

Documented base styles include `TRANSPARENT`, `ROLLOVER`, `RIGHTTAB`, `MODAL`,
`INERT`, `OUTLINE`, `BLINK`, `TABROOT` and `NORENDERMENU`. Window-specific styles
include `MOVEABLE`, `TITLEBAR` and `THINTITLEBAR`. A style accepted by one
class is not automatically accepted by another.

Documented geometry tokens include `TOP`, `LEFT`, `RIGHT`, `BOTTOM`,
`HCENTRE`/`HCENTER`, `VCENTRE`/`VCENTER`, `PERSIST`, `PARENTWIDTH`,
`PARENTHEIGHT`, `SQUARE`, `AUTOSIZE`, `HINTERNAL`, `VINTERNAL` and
`KEEPVISIBLE`. The guide gives center alignment priority over opposite-edge
alignment, and right/bottom over left/top. Follow a stock example for combined
flags rather than treating their order as a layout algorithm.

## Native control classes

| Class | Role and principal additions |
| --- | --- |
| `Window` | Container/window; movable/titlebar styles |
| `Static` | Display text/image, optionally bound with `UseVar`/`Value` |
| `Button` | Momentary, toggle or radio behavior; `UseVar`, `Value`, press/select events |
| `Edit` | Text input; `UseVar`, `MaxLength`, `MaskInput` |
| `Listbox` | Item selection; `UseVar`, `UseSlider`, `ItemConfig`, cell/padding configuration, fill helpers |
| `Checklist` | Checkable list; list layout/fill helpers and related styles |
| `Gauge` | Bound value display; `Orientation`, `GaugeImage` |
| `SquareGauge` | Gauge variation with a bound variable |
| `Slider` | Bound range adjustment; orientation, thumb/step images, `Range`, `SliderPageSize` |
| `ListSlider` | Slider used with a list control |
| `Menu` | Menu items through `AddItem(key, text)` and named item events |
| `Ticker` | Scrolling text; `Speed`, `Clear`, `AddText(text, direction)` |
| `Timer` | `PollInterval`, optional `OneShot`, timeout notification |
| `Viewer` | 3D model display; model, animation, light and camera configuration |

This is the guide's native class set. `DefineControlType` can add named types
and engine versions/mods can differ. `iface.listclasses` reports the classes
and types available in the actual process.

List helpers documented by the guide include `AddTextItem(key, text, color)`,
`FillFromPath(path, filter)`, `FillFromFile(resource)` and `SetSelected(index)`.
List layout includes `CellSize`, `CellPadding`, `SliderPadding` and
`ItemConfig`. A supplied key is not necessarily the visible label.

Viewer configuration includes `UseVar`, `SetAmbientColor`, `SetDiffuseColor`,
`SetDiffuseDir`, `SetModelName`, `DefineModelAnim`, `SetModelAnim`,
`SetModelDistance`, `SetModelInclination` and `SetModelRotation`. The guide
describes looping animation and `neutral` as the default animation name.

## Events and actions

```text
CreateControl("IfaceInspect", "WINDOW")
{
    Position(20, 20);
    Size(220, 90);

    CreateControl("Inspect", "BUTTON")
    {
        Position(10, 10);
        Size(180, 30);
        Font("SMALL");
        Text("List controls");
        NotifyParent("Button::Press", "Inspect");
    }

    OnEvent("Inspect")
    {
        Cmd("iface.listcontrols");
    }
}
```

The button emits `Button::Press`; its notification targets the parent's
`Inspect` event. That parent event invokes a console command. Control creation
alone does not activate this window; activate it explicitly when appropriate.
This example assumes the normal stock font definitions have been loaded.

Useful observed event/action names include:

| Names | Role |
| --- | --- |
| `Button::Press`, `Button::Select` | Button invocation / selection |
| `Control::Activate`, `Control::ActivateSelf` | Activation notifications; the `Self` distinction matters for a tree |
| `Control::Deactivate`, `Control::DeactivateSelf` | Deactivation notifications |
| `Control::StartFadeIn`, `Control::StartFadeInSelf`, `Control::FinishFadeIn`, `Control::FinishFadeInSelf` | Fade-in stages |
| `Control::StartFadeOut`, `Control::FinishFadeOut` | Fade-out stages documented by the guide |
| `Window::Close`, `Window::Activate`, `Window::Deactivate` | Window notifications |
| `Timer::TimeOut` | Timeout spelling used by the inspected CFGs |
| `Control::PrevTab`, `Control::NextTab` | Tab traversal notifications/actions |
| `Activate(path)`, `Deactivate(path)`, `FadeIn(path)`, `FadeOut(path)` | Event actions targeting controls |

The guide also mentions `ToggleActive`, `IFaceCmd` and `SendNotify` actions.
Their complete argument forms were not established by the inspected examples;
do not infer them from the similarly named console commands.

## Variables and list binding

Inside `ConfigureVarSys` the guide documents `CreateInteger`, `CreateFloat`,
`CreateString`, `SetIntegerRange` and `SetFloatRange`. Types and ranges belong
to the variable registry. `UseVar(name)` binds a control to a variable.
`Value(n)` supplies a control's own value, for example one radio choice.

Give persistent listboxes an explicit `UseVar`. The project observed an
unbound list generating `iface.dyndata.<address>.value`, followed by a shell
rebuild/type failure. A stable named variable also makes selection readable
from the mission API. Do not reuse that name as a different type later.

Updating a variable can notify bound controls immediately. Rewriting an
unchanged integer while polling can cancel a pending radio selection; see
[the native notification contract](CONSOLE.md#variables-callbacks-and-persistence).

## Timers and shell rebuilds

The production CFGs express deferred actions with a timer control:

```text
CreateControl("DeferredInspect", "WINDOW")
{
    Style("TRANSPARENT", "INERT");
    Size(1, 1);
    CreateControl("Wait", "TIMER")
    {
        PollInterval(1500);
        OneShot();
        NotifyParent("Timer::TimeOut", "Go");
    }
    OnEvent("Go")
    {
        Deactivate("|DeferredInspect");
        Cmd("iface.listcontrols");
    }
}
```

Activate the containing control when arming it. VRV uses this pattern to let
the shell finish construction before a launch/page transition. Its 1500/3000/
12000 values are recipe-specific timing, not an engine readiness guarantee.
The guide does not specify the unit; VRV's source uses these as millisecond
intervals. No new timing measurement was performed for this reference.

A return to the shell can reload its CFG tree. Repeated control/type creation,
generated VarSys names, persistent selections and the order of activation all
need an explicit lifecycle. Merely keeping a C++ pointer or a DLL-local static
does not preserve the correct UI generation.

## Filesystem configuration

| CFG form | Purpose |
| --- | --- |
| `SetSub("@key", path)` | Define/replace a path substitution |
| `ConfigureStream(name) { ... }` | Define a resource stream |
| `AddDir(path)` | Index a single directory |
| `AddDirRecurse(path)` | Include its directory tree |
| `AddPack(path)` | Include a pack resource |
| `AddStream(name)` | Include an existing stream |
| `AddLangDir(path)` | Language-dependent resource directory |
| `EnableAddonMods()` | Include active addon assets |
| `AddWorkshopConfigs()` | Include Workshop config-mod definitions |
| `AddGlobalConfigMod()` | Include the selected config mod/dependencies |
| `AddLocalWorkshopDirRecurse(path)` | Include a path relative to the mod's Workshop location |
| `QuietLoadBar()` | Suppress the load-bar's long-loading warning path |
| `SetActiveStream(name)` | Select the stream used for resource resolution |
| `AppendToMyDocs(name)` | Append a mod profile directory; order matters before resolving `@mydocsdir` |
| `SetPilotsDirectory`, `SetSavesDirectory`, `SetEditorDirectory` | Configure corresponding profile/editor paths |
| `SetStreamReadOnly(name)` | Mark a stream read-only |
| `DeleteStream(name)`, `DeleteAllStreams()` | Remove stream definitions; not a UI-control deletion API |

Guide path keys include `@rootdir`, `@mydocsdir` and `@workshop`. Profile
redirection, launch options and the active mod can affect their effective
locations. The project observed the base engine log being initialized before
the mod profile suffix, so a failed early load can leave its log in the parent
My Games directory rather than the mod's directory.

The virtual filesystem can retain an earlier indexed resource with the same
name. A new physical file appearing on disk is not proof that `IFace_Exec`
will resolve that copy. VRV's generated resources use a mounted private
overlay and controlled unmount/lifetime handling; see
[the runtime stream recipe](RECIPES.md#generated-resources-and-virtual-filesystem-lifetime).
