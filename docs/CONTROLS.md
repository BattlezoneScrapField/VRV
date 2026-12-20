# VRV controls and orders

These are VRV's additions to the stock game and VSR: tactical defense,
field medics, pool jobs, reactive travel and automatic unit management.

**Ctrl+/** opens Video settings directly when cheats are enabled in a solo
game. **Enter Camera Pod** places an empty pod nearby and boards it immediately;
the previous craft remains. World freeze and speed controls require that pod.
**Ctrl+F6** separately pauses/resumes VRV's AI script decisions. Native orders
already in progress and the rest of the world continue.

**Z / X / C** select three normal camera speeds, initially 10 / 60 / 200 m/s.
Edit the values under **Speeds** and rebind the keys under **Hotkeys**. Free and
Pod camera profiles retain their own selected speed. Shift and Ctrl still
multiply that normal speed. **Free > Clean screen automatically in freeview**
hides gameplay HUD, including Killfeed, on entering freeview and restores it
on leaving. Turn it off to retain HUD; Shift+F5 controls the separate filming
profile.

**Physics / Forces** change the current solo Camera Pod immediately: hover
height, drag, terrain tracking, damping, pitch/roll response, movement speeds,
acceleration, steering, jumping and Pod gravity. **Native** retains the pod's
own value; Reset restores it. Unedited fields retain their native values.
Gravity affects the Pod alone. These local physics settings do not run in
network games. The editor's three pod definitions are also included as stable
package assets, so a saved scene can resolve them before its mission starts.

**Ctrl+. > Third person** configures **Shift+F2/F3** separately. The BZ1-style
reticle follows the weapon ray to its surface hit, with a contrasting outline;
hitmarkers follow the visible ring. **Unlock Y aim** lets the camera follow
vertical aiming while keeping its horizontal bearing. **Rigid rear camera**
keeps the view behind the craft and follows its pitch, yaw and roll, including
hovering; nearby terrain and objects can shorten the camera distance. Both
switches start off and save per view. Enabling both adds vertical look to the
craft's camera basis. Aim distance controls the fallback when the ray hits
nothing; it does not pull an actual surface hit closer.

In local games, the third-person camera follows the turret on tracked
vehicles with independent turret controls. Turns and bumps leave the turret
and camera facing the same world direction. You can still steer the turret
with the normal aim controls.

**Ctrl+. > Bulletholes** controls surface marks and bouncing impact chips.

**Debris bounce %** sets how much of a shipbit's impact speed it keeps after
bouncing (5–100%, default 55%). **Debris bounces** caps its bounces at 1–8;
0 keeps the speed rule alone. Slow impacts still end the piece before the cap.
Both settings take effect at the next mission start or load in single-player;
network games keep the fixed defaults. They are stored in the VRV profile's
`VRV-prefs.txt`, which can also be edited while the game is closed:

```text
VRV-prefs 1
chunk.bounce 75
chunk.bounces 3
```

Keep the existing header and other settings when editing this file. Missing
or invalid entries use the defaults. Loading a save starts fresh bounce counts.
Marks fade over 600 seconds by default. Storage (262,144 by default, up to
1,048,576) and the number drawn per frame are separate. Range, size and opacity
apply live. Chip size, density, lifetime and the per-class particle limit apply
when the next solo mission loads its effects. Network games use shared chip
defaults. The main menu has the same settings
under **Options > Play > Ctrl+. menu**.

**Ctrl+. > Hit numbers** is off by default. Turn it on to see hull HP lost
after armour and shields, or HP restored with a plus sign. **Mine** includes
your attacks and allied medics healing allies. **Team** and **Visible** widen
the source filter. Numbers move from where the hit happened, independent of
the unit, with Rise, Arc, Scatter and Pop animations. Size, duration, fade,
motion and damage/healing colours can be edited separately. A service truck's
repair shows as one plus number a second while it works on a unit near it
(**Mine** and **Team**: allied trucks on allied units; **Visible**: any truck).

**Stack hits** adds repeated hits on one unit into a single total and refreshes
its lifetime. Damage and healing stay separate. Off keeps individual numbers.
Numbers start above the scaled model's roof; **Spawn height** adds clearance.
Native confirmation dialogs, including Alt+X, temporarily take input from the
Ctrl+. panel; Cancel returns input to the panel.

**Ctrl+. > Races** gives each race its own HUD palette. With **Race HUD** on,
pick a race and set it on the **HUD** page as usual (Preset, Hue, Saturation,
Brightness, RGB and the HUD-part switches); the HUD page then edits that race's
palette, and a mission's HUD is made with the palette of the race you played
last (a mission shows a race you have just switched to from the next mission
on). Each race has its own switch: a race **Off** keeps your own palette.
**Copy my palette into this race** starts a race from the palette you use now.
**Preset / palette slots** still save and load the palette the panel shows.

The same page colours the **reticle** for each race: **Reticle** on gives that
race's reticle its **Hue** (Colorize), with Saturation and Light. Like the
reticle colours in **Esc > VRV Crosshair**, the pictures are made for the next
game start. The colours of the HUD itself apply from the next mission.

Every Armory supplies one free empty scout of its race every five minutes.
The label is **Armory (ISDF/Scion/Hadean/Cerberi) Empty scout**. It is handed
out at the Armory's front bay, 16 metres ahead of the building, the way its
crates leave; a crowded bay falls back to a nearby 25–50 metre spawn. At most
five Armory-origin empty scouts
of its team may be within 80 metres; recycler-built empties do not count.
Boarding, destruction or taking a scout outside that radius frees a slot for
the next five-minute delivery. Save/load and multiplayer join retain the timer.
Deployed mines expire after ten minutes unless triggered or destroyed earlier.

The editor's **Paths** tool adds a 3D overlay alongside the stock **Shift+F9**
schematic view. **All paths / presets >>** lists every map path, including
custom names, and all 27 standard presets on numbered pages. Select a path or
preset, or enter a path name, then use
**Add at aim** to create points where the camera ray meets the ground.
Selecting a preset or opening its guide leaves the map unchanged. **Cycle type**
includes OneWay, RoundTrip and Loop. Deleting an entire path asks for confirmation.
**Add missing 1v1 paths** preserves existing paths. The checklist counts names,
point counts and the boundary's Loop type; it does not prove terrain accessibility
or AI behavior. Save changes with the editor's top bar.
**Ctrl+Z** or **Undo path edit** restores up to 32 recent path edits during the
current editor visit, including whole Auto-Setup transactions and native point
drags. Other editor tools retain the game's own undo.

Radar colours are under **Ctrl+. > HUD colours > Radar colours >>** (also
the **Radar** tab). Lines and the full sprite, including its background,
have separate Standard/Grey/BZ1/Gold/Red/Cyan/Ice presets, Off/Hue/Colorize,
hue, saturation and light. Lines apply live; the full sprite requires a game
restart, as the page states. Sliders save on release and refresh the line
colour and texture previews. Existing Crosshair-page radar tints are preserved;
that page now directs radar editing to HUD colours. Reticle, cursor and team
blip colours remain independent.

**Grid density %** on the same Radar page is a slider, not a three-way
choice: drag under the row, or use its − / + buttons to step one stop at a
time, from 25% to 400% of the stock terrain wireframe — four times sparser to
four times denser. The renderer draws at five stops (25, 50, 100, 200 and
400 %) and any other percent settles on the nearer stop, which the row then
shows. 100% is the original renderer. The choice is saved with the other
personal settings; resetting that row restores 100% without changing either
colour layer. Range, terrain heights, contacts and team blips keep their
existing behavior. Very large ranges use the standard grid to stay within the
renderer's geometry limit, and the status line says so. The line preview
follows the effective grid density. An unsupported renderer reports that the
saved choice could not be applied.

**Airborne line** on the same page (on by default) draws a line on the radar from
you straight down to the ground while you have four metres or more of air under
you, in the radar's line colour at full strength, so height reads at a glance
during a jump or from a cliff. Ground further down than the radar can show ends
the line at the rim of the disc. It applies live and is saved. Off draws nothing.

Defend can keep fighting nearby enemy buildings when enough healthy, supplied
combat craft are together. Immediate base defense and repair still take priority;
medics and distant allies do not authorize an assault on a protected base.
Autonomous deployed turrets reconsider a target after five seconds without
their own recorded hit. They choose another enemy in weapon range with a clear
terrain/structure corridor and keep their assigned station. An explicit manual
Attack remains under player control.

## Hotkeys

In play, **Ctrl+. > Hotkeys by mode >>** explains FPS, Classic, WASD, Edge,
command menus, chat/settings and editor contexts separately. Click a mode tab or
use the arrows; Enter/Backspace returns to settings. The guide does not change
settings. Modern Satellite uses bare **4** to leave and **Alt+4** to recall group 4;
text editing and modal menus retain their own input.

**Esc > Play > Hotkeys >>** (and **Hotkeys >>** in the main menu's
Options, Play tab, VRV settings) lists every key VRV adds, what it does and
where it works. The page is made from one table in
`tools/New-InstantPages.ps1` (`$Hotkeys`); a new key gets its row there and
here, and `Test-EscapeMenu` checks that both lists match.

**Esc > Graphic > VRV LOD models** switches VRV's simplified far models Off or
On (`vrv.lod`, on by default; the lower right of the page). Off draws the full
models at every distance from the next mission or Restart; a local setting, it
never reaches a save or other players.

| Key | What it does | Where |
|---|---|---|
| **Shift+F5** | Selective filming HUD; choose retained elements under Ctrl+. > Camera view > Video. | All Games |
| **Ctrl+/** | Open / close Video settings directly, with cheats enabled. | Solo |
| **Ctrl+F6** | Pause / resume VRV AI script decisions; existing native orders continue. | Solo |
| **Z / X / C** | Select configured normal camera speed 1 / 2 / 3. | Free camera |
| **Shift+F12** | Free camera; own movement, smoothing, lens, pitch / yaw / roll in Video settings. | All Games |
| **WASD, R/F** | Free camera move / rise / descend; mouse or arrows aim; Shift fast, Ctrl precise. | Free camera |
| **Ctrl+F8** | Freeze / resume world (Camera Pod only); shortcuts can be rebound under Video > Hotkeys. | Solo Pod |
| **Ctrl+F7 / F9** | Slower / faster world time (Camera Pod only); shortcuts can be rebound. | Solo Pod |
| **Ctrl+F10** | Normal world time; also restored on leaving Camera Pod. | Solo Pod |
| **Alt+Home / L** | Return camera to start / level horizon; shortcuts can be rebound. | Free camera |
| **Alt+Q / E** | Hold to roll camera left / right; shortcuts can be rebound. | Free camera |
| **Alt+Num+ / -** | Hold to zoom camera in / out; shortcuts can be rebound. | Free camera |
| **Ctrl+F11** | Native frame recording; folder, layers and FPS on Video > Capture (Ctrl+Shift+F11 stops, Alt+F11 toggles). | Camera |
| **Ctrl+.** | HUD layout panel with **Hotkeys by mode >>**: size, place and colour of the radars, the target view, the score and timer; its tabs: HUD colours, team colours and the view, start-up settings, and **Satellite** RTS controls. Also **Esc > Play > Screen > Ctrl+. menu**; the settings are in the main menu's **Options > Play > Ctrl+. menu** too. | All games |
| **Arrows, Enter** | Every menu, the Esc menu and pop-ups included: a gold frame marks where the keys are, the arrows move it and Enter presses as a click would (see Menu keys below). In the HUD layout panel in flight: pick a button and press it; Backspace resets the group. **Page Up/Down**: its pages. | All games, main menu |
| **WASD, RMB drag** | In Satellite View: pan camera in both modern profiles (plus configurable multi-pixel screen-edge scroll and MMB drag) and zoom with Mouse Wheel; **Q/E/F/X/Z/G/T** RTS tactical grid in WASD profile (configured on **Ctrl+. > Satellite**; **Classic** preset restores stock BZCC Satellite controls). | All games |
| **Shift+LMB** | In Satellite View: append a ground waypoint to each selected unit's logical command queue on release; a press that moves no further than **Drag start px** stays a click, a longer drag is the Shift selection box (**Shift+G** also appends; **Alt+RMB** or **Z** loops a cyclic Patrol; **Backspace** pops the last waypoint; **X** stops and clears; **Ctrl+Shift+Space** appends an aimed ground waypoint from vehicle/pilot FPS). Each queued leg is drawn along the route the unit will really drive (the engine's own path around obstacles). | IA and MPI |
| **Ctrl+1..0** | In Satellite View: assign RTS control group (`Ctrl+Shift+1..0` appends) without overwriting native `F1..F10` factory squads; **1..0** recalls when the command menu is closed, and double-tapping **1..0** centers the Satellite camera. | All games |
| **4** | Enter Com Bunker / Satellite if a powered bunker exists and the FPS command panel does not own the key. Click the Satellite icon beside Armory to enter from the base bar. A build item, Upgrade or other row on 4 keeps the key there (Armory on a constructor's Build page). In Satellite, press 4 to exit, including over the panel's Hold. Logout also restores the previous view after a sessionless entry. | All games |
| **Alt** | Jet: your hover craft pushes off along its own up; the keys are set on Esc > Play > Jet >>. | Local games |
| **Spec. Weapon** | Jet in a network game: the game's Special Weapon key, on a craft without a special weapon. | Network games |
| **6** | Hunt or the unit's role order. Scavengers use Find Pool, service trucks use Heal All, turrets use Defend Pools, and APCs use Air Raid. Select a Constructor and press 6 to build an empty Scout: in MPI this opens/triggers the native Build placement for the Empty Scout slot (all stock/VSR/VRV-projected constructors); the direct field-assembly fallback for third-party rigs with all ten build slots occupied stays IA-only. | IA and MPI |
| **7** | Defend: craft guard pools, scavengers and base; turrets take perimeter stations. | IA and MPI |
| **8** | Secure Pools: craft and turrets take the forward pools (mode in Esc > VRV Orders). | IA and MPI |
| **9** | With your recycler selected: Auto Service Pod on / off. | IA and MPI |
| **CapsLock** | Portable Service Pod: repair and reload with one of two charges (rebind below). | IA and MPI |
| **Q / E** | Hold to roll the airborne craft left / right around its nose-to-tail axis. | IA, MP Strategy, ST Capture and MPI |
| **F** | With a recycler or factory selected: AutoBuild on / off. While aiming at a craft of yours: it follows you (Follow Me). | IA and MPI |
| **P**, **Shift+P** | Flying a camera pod: your view moves to the next or the previous craft to watch; past the end of the list is your own view again. See below. | IA and MPI |
| **Space** | Attack-move to individual formation places. A combat unit engages enemies along the way, then returns to its assigned place. | IA / MP |
| **Shift+Space** | Aimed ground Go To / Attack-Move from FPS view, ignoring any unit under the reticle. | IA / MP |
| **Ctrl+Space** | Forced Go To in formation. Units continue to their places when fired on. | IA / MP |
| **Ctrl+2, nav** | Go To Nav that does not stop to answer fire (or 2, then Ctrl+ the nav's number). | Local games |
| **Ctrl+,** | The game's five test cheats on / off at once, the map editor's among them. | Local games |
| **Ctrl+K** | Map editor open / close. Needs the editor cheat: Ctrl+, turns the test cheats on. | Local games |
| **Alt+K** | In the editor: the list of its own hotkeys (brush size, shape, mode, tools, view). | Editor |
| **Ctrl+Z** | Undo the last path edit in Paths, including creation, deletion, point edits, type changes and Auto-Setup; other editor tools keep native undo. | Editor |
| **Wheel** | In the editor: zoom in and out. | Editor |

"Local games" are Instant Action and MPI with networking off.

For **Shift+F12**, open **Ctrl+/ > Free** (cheats enabled), or
**Ctrl+. > Camera view > Video > Free**. Free and Lens apply even when the
player occupies a Camera Pod; the Pod's live Physics and Forces remain separate.
Acceleration controls the velocity ramp while moving; Braking controls velocity
decay after release. Position smoothing adds a separate visible follow-through.
Set all three to **0** for immediate movement and a hard stop. Try acceleration
**0.5**, braking **1**, position smoothing **0.2** for a gradual start and stop.
The times are exponential response constants: about 63% response after one
configured interval and 95% after three. Rotation smoothing affects aim only.
Select a row, then use **+50, +10, +5, +1, -1, -5, -10, -50** to change it by
that exact amount; the row's ordinary **-/+** keeps its smaller fractional step.
**Frame recording.** Set the take folder on **Ctrl+/ > Capture > Folder...**:
type or paste an absolute path, **Enter** accepts it, **Esc** cancels without
touching the saved folder. **Ctrl+F11** starts a take, **Ctrl+Shift+F11** stops
it, **Alt+F11** toggles, and **Record** on the Capture tab does the same. An
existing take is never overwritten; the folder gets `_001`, `_002` and so on.
A take holds the composite PNG sequence, the separated ordered layers, the
depth EXRs, `camera.csv`, `audio.wav`, the `capture.json` manifest and
`import_after_effects.jsx`. `capture.json` with `complete: false` is an
unfinished take. Recording only reads the rendered frame; it never changes the
simulation, so it is safe in a local game.

While flying the free camera, stock gameplay bindings such as **Ctrl+S** and
**Ctrl+F12** are suppressed. Escape, console, stock Shift view keys and the
explicit **Ctrl+/** / **Ctrl+.** settings entrances remain available; chat and
menus retain their own keyboard input.

The item currently being built fills its command row from left to right.
Select a Recycler, Factory, Armory or Constructor and open its build menu to
see the active item, including Service Pods. The fill follows production,
including pauses, and clears when the job is cancelled or finished.
On a Constructor's build menu, **6** builds its race's standard Scout.
Choose the Scout's position directly on the terrain. If the build menu is
full, **0** opens a submenu with the displaced item and the previous key-0 item.

With automatic repair enabled, AI-controlled fighters leave Follow, Go To or
Attack for base resupply at the configured hull threshold or 8% ammo. They
resume the order or Satellite route when the required supplies are restored.

### Menu keys

Every menu works from the keyboard (T-680): the main menu and all its pages, Instant
Action, Single Player, Multiplayer, Options, Load, Mods, Stats, the Esc menu with all
its VRV pages, pop-ups and message boxes, and pages other mods add. Whatever the mouse
can press there the keys can press, because they read what is on the screen and not a
list of pages. A gold frame marks where they are.

- **Arrows** move the frame to the nearest thing that way. Left and Right stay on the
  row; Up and Down keep to the same panel first.
- **Enter** (or the numpad's) presses a button, a radio button or a check box as a
  click would, and puts the caret in a text box.
- **Lists:** Up and Down pick the row, past the first or last row the arrow goes on,
  Left and Right leave at once. **Page Up/Down, Home, End** work in them. Enter on a
  long list does what a double click does: on the map list it launches the map. A list
  that fits, like the race lists, is one stop, and Enter takes its next row, round and
  round. A list with nothing to pick scrolls with Up and Down.
- **Check lists:** Up and Down move the row, Enter ticks it.
- **Sliders:** Left and Right change a flat one, Up and Down a tall one; the other
  pair goes on to the next stop.
- **Text boxes:** after Enter all keys type. Up and Down leave the box, and so do the
  box's own Enter, Tab and Esc.

The frame shows only while you use the keys. The first arrow or Enter brings it back
where it was, or on the page's first stop, and presses nothing; a page opened with the
keys shows it at once. It goes 6 seconds after the last key and as soon as the mouse
moves or clicks. Each page remembers where the frame was.

The keys stay the game's in flight, in Satellite and in the map editor, where the
arrows steer, and while the console is open. Ctrl or Alt held, or a mouse button held
on a control, also leaves them to the game. The Ctrl+. panels in flight have their own
keys, listed above. **Viewers** (the unit pictures you can turn) have no key: dragging
only looks around.

## New keys

Select a deployed Recycler or Factory and use **F AutoBuild** to toggle that
producer's continuous production. It builds the unit selected for that row
in **VRV Orders > AutoBuild at Cap** as soon as its cost is available, without
waiting for storage to fill. Both switches start Off, are independent of the
Cap switch and survive saves. Native manual builds keep priority. This uses
the native command-history transport in MPI, with independent team state.

**Betty alerts** in Instant Action (Esc > Play > Screen) controls Betty's
text and radio-event queue. Off blocks new Betty announcements and discards
pending ones; an already playing clip may finish. Ordinary unit responses
remain available. **Betty text** in MPI (Esc > Game) independently controls
HUD/chat messages, preserving radio audio. Both switches are saved, default
Off, and the MPI text switch also works with remote peers.

Number keys keep the game's native input mapping. In the individual-unit
selection menu, 6–9 select squad members just like 1–5. VRV tactical orders
apply from the command panel after selection.

The ground command marker shows the selected owned F-group's number (1–10).
Its square cells retain sharp edges under texture filtering. Selecting
several groups or an ungrouped unit keeps the ordinary marker.

When Secure Pools has no reachable pool left, combat craft spread across
safe enemy perimeter posts and patrol the exits. They reconsider objectives
when an allied extractor captures their current pool. **Quiet Defend** does
not stop Secure Pools patrols; manual orders and resupply keep priority.

| Key | What it does | Where |
|---|---|---|
| **6** | **Hunt**: Chaos, Group or Adaptive (default), chosen in Esc > VRV Orders. | IA and native MPI |
| **Ctrl+Space** | Forced Go To. Selected units continue toward their assigned places under fire. | IA / MP |
| **7** | **Defend**: combat craft and artillery guard pools, scavengers and base; turrets take spaced perimeter stations. | IA and native MPI |
| **F**, while aiming at a selectable owned craft | **Follow Me** for that craft, with the captured craft identity sent through native history in MPI. | IA and MPI; two-client engine test pending |
| **8** | **Secure Pools**: selected combat craft and turrets secure forward pools using Side, Mid or Aggressive mode from Esc > VRV Orders. **Aggressive is the default**: turrets search enemy perimeter sectors out to 700 m, outside fixed gun reach, watching visible exits where the recycler is hidden by terrain; pools come second. A turret with no reachable forward post takes base Defend. | IA and native MPI |
| **9**, with your recycler selected | **Auto Service Pod**: your recycler builds a Service Pod every few seconds; press again to switch it off. | IA and native MPI |
| **CapsLock** | **Portable Service Pod**: spend one of the two charges your craft carries to repair and reload it at once. 30 s between uses and blocked for 15 s after being hit. One friendly service pod picked up on the ground stocks one charge (a full pocket takes nothing), and so does a friendly service pod within 150 m with hull and ammo already full. Two discs by the hull gauge show a spent charge hollow and a carried one lit; the ring sits only on the disc the next use spends and fills as the blocking cooldown runs out (the 30 s use cooldown or the 15 s after a hit, whichever is longer); when both charges are spent the ring keeps filling on the first disc a pod refills, so the wait is visible then too, and both discs stay grey while it blocks; the discs hide while a menu covers the screen. With the pocket empty, the SCRAP indicator below the discs shows the ground-scrap bonus, and **CapsLock** absorbs it (a tenth of the missing hull and ammo, once a minute) by eating a loose scrap piece lying within 15 m, which it takes off the ground — with no piece that close **CapsLock** does nothing; its ring fills through the 60 s cooldown, or through the 15 s after a hit when that blocks it. **Rebindable** on Esc > Play > Hotkeys >> (Bind, then any key or mouse button; Clear makes it none); the key is your own and is kept with VRV's settings. | IA and MPI |
| **Q / E** | **Air Roll**. Hold a direction to bank around the craft's nose-to-tail axis. Short ground hops stay under the default start height. Open Esc > Play > Hotkeys > Air Roll in IA or Esc > Game > Hotkeys > Air Roll online. You can rebind both keys and set the start height above the hover cushion, the extra rise to full strength, and the smoothing time. Disable Gradual strength for full authority above the start height or disable Air Roll entirely. Your profile saves these choices. Online, each pilot's tuning applies to their own craft. | IA, MP Strategy, ST Capture and MPI |
| **Ctrl** with Go To Nav | **Ctrl+2** then the nav, or **2** then **Ctrl+** the nav's number: a forced Go To Nav. | Local games |
| **Ctrl+.** | **HUD layout** panel: size, place and colour of the radars, the target view and the score and timer, in steps of ±100 to ±0.01, shown at once and kept; the target's bars follow the target view. Click a button or pick one with the arrows and press Enter; Backspace resets the group. **Layout 1–3**: Save keeps every value, Load sets them again. While the panel shows, the mouse moves its cursor, not the craft. Ctrl+. or Close hides it. Its tabs (or Page Up/Down): **HUD colours** (presets, hue, saturation, brightness, a tint, which parts; a preview now and after; the HUD has them from the next mission or a restart), **Teams, view** (team colours and the view's range at once; team A/B colours from the next start), **Start-up** (FPS, version, Alt+Tab, sound faders and more, from the next start of the game), and **Satellite** (**Keep cmd menu**: retain the command menu after orders, Off closes it as in stock; WASD / Edge / Classic camera profiles, QEFXZG tactical grid, RMB/MMB drag pan with movement threshold, multi-pixel edge scroll, wheel zoom speed, camera smoothing, double-tap recenter and 3D waypoint queue paths). **Reset page** sets a page back. | Any game, on your own screen |
| **Live brush** (editor, Mirror tab) | The Height, Color and Texture pages' brushes paint every slice of the Mirror tab's symmetry while you paint: set the lines or copies, turn Live brush on, go back to the page and paint. Ctrl+Z takes back a stroke with its copies. | Map editor, local games |

Open **Ctrl+. > Form** to set the formation template, spacing, grid width, facing, slope limit, footprint and search radius. Each green ground marker shows the destination assigned to one craft. The planner looks for a nearby reachable place when terrain blocks the original slot.

In cockpit and Satellite views, direct movement and attack orders draw terrain-following paths. An attack target has a red ring. Selecting a craft on Follow marks its target in cyan. A softly pulsing gold ring shows pools claimed by your team or an ally.

Esc > VRV Orders adds **Secure Pools Turrets Nav** and **Secure Pools Units Nav**,
each with one exclusive **Off / Far first / Near first** choice (Off by
default). Selecting a distance priority also enables Nav. Distance is measured from the player's ship, with the
base as fallback. Secure Pools uses only that team's player Nav markers; the
automatic Base marker is excluded. It fills useful markers evenly, counting
existing assignments, before adding another defender to the same point.
Active fronts and threatened zones outrank quiet friendly territory. Distance
breaks ties within that useful coverage. Up to four defenders cover each useful
marker; surplus units and turrets spread over the enemy perimeter. Removed or
outdated markers release their defenders to the current front. Each teammate's
Nav settings are synchronized separately and survive save/join.

Defend craft with empty ammunition seek resupply before attacking. If no local
supply exists, they search safe ammo pods across the map; without supplies they
retain Defend, return toward friendly ground and wait/retry. Ammo-only depot
trips use the native reload command and resume Defend after the refill.

Turrets in Defend, Defend Pools and Secure Pools also obey the repair health
threshold while deployed on a post. With a suitable repair pod or service bay,
they pack up, seek repair and return to their reserved post after recovery.
Incoming fire during that repair trip does not change the return post. New
manual orders cancel the trip; repair Off keeps the turret on duty.

"Local games" are Instant Action and MPI with networking off. Commands 7
and 8 apply on the main combat-unit menu; nav and production menus keep
their own entries. Recycler and factory build slots, including 7/8/9,
remain available; Recycler 9 is VRV's Auto Pod toggle. Service trucks keep
their medic commands without combat Defend/Secure rows: 5 Pick Me Up (the
game's own), 6 Medics, 7 Defend medics, 8 Base medics. Version 0.3.19 carries
these custom orders in native player input history. Another player joining no
longer disables the rows. Live paired gameplay/late-join acceptance remains due.

MPI still runs Heal All, Find Pool, Hunt, turret Defend Pools, reactive Go To,
new-unit jobs, scavenger autonomy and group recovery for every human team.
New units use the shared rules. Live VRV rules, Heal All, Jet and hover ace
settings are shared and controlled by the host. Production choices and AutoBuild/
AutoPod switches belong to each team. Forced Go To modifiers are captured on
the local machine and synchronized through the native order history in MPI.
## Command slot 6

| Unit | Slot reads | What it does |
|---|---|---|
| Combat craft | **6 Hunt** | Hunts by itself and attacks any enemy that comes within 250 m on the way, instead of driving past it to a target far away; then hunts on. |
| Scavenger | **6 Find Pool** | Drives to the nearest free scrap pool (one without enemies near it first) and deploys. Scavengers ordered together each take their own pool; one that cannot deploy tries another, up to three. The ones left without a pool scavenge. |
| Service truck | **6 Medics** (7 Defend medics, 8 Base medics) | Medic: your Heal All trucks spread evenly over your combat craft, heavy craft in the field first (assault tanks, rocket tanks, walkers, artillery: two trucks each before the others get one), follow behind the fighting line and repair their craft and nearby allies, a hurt truck first. A truck whose craft dies takes another one at once or falls back behind the friendly front. When your recycler or factory falls below the health you set, part of the trucks drive home and repair it. Settings: Esc > VRV Orders > Heal All. |
| Turret | **6 Defend Pools** | Turrets prioritize unfortified allied deployed pools, skipping the one next to the recycler, and deploy facing the enemy. Powered towers count by reach and visibility; spare guards move to unfortified pools unless their current pool is under attack. |
| APC | **6 Air Raid** | The APCs you order together split into squads of two or three and each squad raids a target of its own (see [APCs](#apcs)). |

Any other order ends the job. On service trucks the engine puts Hunt, and
so Heal All, on slot 6.

Turrets on Defend, Defend Pools or Secure Pools keep the place they were
sent to. Enemy craft are weighed when a pool or station is chosen; after
that a turret answers them where it stands. Only a fixed threat, an enemy
gun, tower or producer covering its place, sends it somewhere else.

A turret on Secure Pools sent to a pool with an enemy extractor drives to a
place that reaches the extractor with its own weapon, with nothing between
them and no other turret in its line, deploys there and fires until it is
gone. If the extractor is built later or a friend stands in the line, it
looks for another such place after 10 s, unless it is being shot at. Out of
ammo it stays: the ammo comes back.

## Drivable support craft (0.5.1)

Constructors, APCs, bombers, Archers and service trucks take a pilot.

- **Pick Me Up.** Bombers and Archers have it on the native panel. Constructors
  and service trucks get it on VRV row **8** (on a constructor, only on the root
  page, not inside Build). The craft drives to your pilot; within 14 m you take
  the seat. It gives up after 150 s.
- **Building from a constructor you drive.** Press **Deploy**: the build list opens
  with it and closes when the rig packs up. When the rig stands deployed,
  **1**-**0** build the item in front of it, on the nearest free square of the
  game's 32 m building grid. The scrap is paid at the start and refunded if the
  rig moves away, undeploys or dies first. When the building stands, the rig
  packs up by itself and you drive on; after an upgrade or a demolition it stays
  deployed. **C** opens and closes the list while the rig drives (for **F**).
  A row you cannot order now is grey, as in the command panel; its key tells why.
- **Repair.** On an AI constructor, row **7 Repair**. In your own, **C** then
  **F**. The target is the damaged friendly building or gun tower you hold
  with **T**, else the one you look at, else the nearest one. It costs the share
  of the building's scrap price that its health lacks (a 50-scrap Gun Tower at
  50% costs 25), paid up front. Health comes back over the building's build
  time. Moving more than 55 m away, a new order or boarding the rig stops it and
  refunds the unrepaired share.
- **Upgrade and Demolish.** With the build list open on the constructor you
  drive and the rig deployed within 45 m: **Z** upgrades the building you hold
  (**T**), look at, or the nearest upgradable one (a Scion Kiln to a Forge) for
  the new class's price; **X** demolishes the building or gun tower you hold or
  look at, if its ODF allows it, and returns its scrap value. Undeploying or
  driving off stops both; an unfinished upgrade refunds its price.
- **Archer you drive.** **Deploy** sets it down and unfolds the gun; fire once
  it stands. Deploy again lifts it off. The cockpit view stays level meanwhile.
- **Service truck you drive.** It services as its AI would, free: the friendly
  craft or building within its supply range (about 20 m, buildings a little
  further) that lacks the most hull (ammunition counts half), until it is full
  or out of range, at the truck's supply rate (40 a second for the ISDF truck).
  A message names the patient; the green refresh shows on it every 2 s.
- **APC you drive.** **Fire** (a click) sends its soldiers out around it;
  **fire** again calls them back: they walk to the APC and get in (after
  20 s the ones within 150 m get in at once). **Deploy** only sets it down
  and lifts it off. Lost soldiers come back at your Recycler, one every 3 s
  while the APC stands landed by it.
- **Bomber you drive.** **Fire** drops its bomb, from 20 m up or higher. The
  load comes back when you land within 40 m of your Bomb Bay (10 s). If the
  Bomb Bay dies, the bomber dies with it and you come out as a pilot; a
  message warns you when the bay is down to 25 %.
- **Stepping out in the air.** An APC, bomber or Archer you leave sets down by
  itself.

## APCs

An APC never lands on a Go To. It flies to the point and wheels over it
like a gull; APCs sent to the same point share it and fly concentric
circles, 18 m apart, so they never meet. Ground is touched only to unload.

An attack is an air assault from every side. Each APC on a target takes a
side of its own: the first its approach side, each next one the middle of
the widest gap left. It flies round the target on a ring 140 m out to its
side, turns in, lands 55 m from the target and puts its soldiers down. A
moving target takes the stations with it. When the soldiers are out the
APC takes off again and circles. Your own Attack order on an APC is flown
the same way; an APC you fly yourself is never touched.

**Air Raid (6)** turns the APCs you select into raiding squads. Four or
more split into pairs while the enemy has a building for every pair, else
into threes; up to three stay one squad. Each squad takes a target of its
own and flies the air assault above on it, so the raid lands on many
buildings at once instead of every craft on one. Targets, in this order:
enemy buildings in sight (extractors count at half their distance), heavy
or slow units (assault tanks, walkers, artillery, anything under 24 m/s),
any other unit, buildings out of sight. A target another squad already
raids comes last. When the target falls, the squad flies straight on to
the next one; a raider whose soldiers are all dead goes to refill them and
rejoins with a full load. Any other order ends the raid for that APC. In a
network game the raid ignores sight, so every machine picks the same
targets.

## Go To answers fire

A combat craft or turret on a plain Go To (Space, or Go To Nav on line 2)
that an enemy shoots first turns on the shooter. When the fight is over it
drives on to its destination, answering every attacker on the way. Turrets
on their way to a pool (Defend Pools) answer a shooter at once, then go on
to their place. Use Ctrl+Space or Ctrl with Go To Nav when the units must
not stop. The forced modifiers and ordinary reactive Go To both run in MPI;
the modifier is captured locally and sent through the native order history.

## Defend (7)

Turrets take perimeter stations around your recycler (factory as fallback).
A Thug without either uses a living allied commander's base. The turrets
remain owned by the Thug and keep their normal manual command controls.
Esc > Play > **Talkative AI (computer taunts)** (the game's DM/IA/MPI Taunts
switch, Off by default in VRV): On, the computers' taunts pop up in the
message box; Off keeps the box away.

Esc > VRV Orders > **Turret Defend Deepness** limits deployment distance:
10% stays beside the base, up to 85 m from its anchor; 100% allows expansion
toward forward territory while avoiding enemy producers and unsafe routes.
The default is 100%. Existing guns and incoming turret reservations fill gaps
before crowding another station. Well covered bases permit further stations.
Flat ground, building clearance and sampled visibility influence placement.
The slider applies to new orders; each existing order retains its own depth.

The selected craft spread evenly over three jobs: **guards** patrol your
deployed scavengers away from the base, **escorts** stay with the
scavengers driving about, **pickets** patrol a line in front of your base,
on the side facing the enemy. The pools next to your base are left to the
base. Heavy and slow craft take the guard and picket jobs, fast hover craft
the escorts.

- The base line holds only what the base needs: seven pickets for a base
  without gun towers, two fewer for each tower (none with four). While no
  enemy is at the base, the pickets beyond that stand on a **forward line**
  150 m further toward the enemy (never closer than 450 m to its base); the
  scavengers keep their two escorts each. An enemy at the base calls the
  forward line back; when it is gone the line goes out again.

- An attacked scavenger or extractor gets its own guards and a third of the
  others; the rest keep their posts. An enemy shooting a post from its own
  weapon range (up to 350 m) counts, and a responder follows the attacker
  out to that range instead of turning back at 250 m.
- A post at the base normally belongs to the base defence; when the base
  itself sees no attacker, its guards and the nearest combat craft still
  answer the burning extractor.
- Turrets ordered to Defend take their stations at match start, even in the
  tick the recycler registers and the engine's team slot is still empty.
- An enemy at your base is intercepted by two defenders for each attacker,
  pickets first.
- Idle defenders raid lone enemy economy: deployed scavengers and
  extractors up to 420 m away, scavengers, service trucks and constructors
  closer by, only when away from enemy bases and along a safe corridor;
  never more than half of them at once.
- The job keeps itself going: a craft stuck on its way hops free onto flat
  ground and picks a new point, a craft with a friendly unit blocking its
  line of fire steps aside to clear its shot, an escort left behind drives
  after its scavenger, a craft below the repair health (Esc > VRV Orders)
  or out of ammo gets resupplied at an unclaimed pod or the service bay, and
  everyone returns to their job afterwards.

Any order of your own ends the job. When you order **Pick Me Up** (slot 5)
on a group of two or more units, only the single best unit drives to pick
you up while the rest of the group immediately return to their previous
orders or jobs. Defend, Defend Pools and Secure Pools carry on after a game
is saved and loaded.

## On their own (Esc > VRV Orders)

In Instant Action, Esc > Play > **VRV Orders >>** opens VRV's own page;
changes apply at once, and "<< Play Options" goes back.

| Setting | What it does |
|---|---|
| **Scavengers on their own** | A scavenger never stands about unless you told it to hold. One at a time, the nearest healthy scavenger drives to a free pool nearby that has no enemies near it and deploys; scavenging units spread across safe loose-scrap clusters when three or more crowd one spot; an idle one checks for underserved loose-scrap clusters first and only drives home when none remain. A Satellite order you gave a scavenger owns it: no pool is reserved for it, and an automatic pool job it already had is dropped, until that order queue is done. |
| **Repair below N %** | Scavengers, Defend units and Hunt units this hurt (or out of ammo, 8 % or less) go to an unclaimed service/ammo pod within 750 m or your service bay, then back to work. Default 25 %. A scavenger on a Satellite order is not sent for repair until that order queue is done. |
| **Auto Service Pod every N s** | The interval for Recycler 9 (5 to 15 s, default 10). The recycler builds the pod itself while idle, with enough scrap and fewer than 8 nearby pods. |
| **Secure Pools: deploy N % of turrets** | The share of selected turrets sent out on key 8 (10 % to 100 %, default 100 %). Deployed turrets are prioritized to stay at their station over mobile or idle ones. In Aggressive the ring around the enemy base is filled first and the pools take what is left; in Side and Mid it is the share of forward pools. The rest, and any turret with no place, take Defend: perimeter posts of the base at the next Turret Defend Deepness. |
| **Defend Pools: dispatch N % of turrets** | The share of selected turrets sent to your deployed pools on Defend Pools (6); the others hold where they are (10 % to 100 %, default 100 %). |
| **New units start on their own** | A unit you build, and every craft of your starting force but the scavengers (they go by themselves), starts its job: scavengers Find Pool, service trucks Heal All, turrets the job set by **New turrets**, combat craft **Secure Pools** by default, or **Defend** / **Hunt** by choice. Artillery can Secure Pools; under Hunt it retains Defend. **Off**: as in the stock game. |
| **New turrets** | The job a turret you build starts: **Secure Pools** by default (the Secure Pools tactics chosen below), **Defend** (a perimeter station at the next Turret Defend Deepness), or **Defend Pools**. A turret that cannot take Defend (no recycler or factory) or Secure Pools starts Defend Pools. Off under New units leaves new turrets as the game made them. |
| **New units join the group of their own type** | A unit gets its initial group once. MPI starting mobile combat craft share a battle group, up to ten members; extra craft open another. Starting turrets, Service trucks and scavengers each have separate groups. IA starts and later production use the type preference. Your later group changes are kept. When visible slots run out, combat units share only combat groups, and support units share only support groups, with up to ten members each. A free seat in the other category never causes mixing. Inaccessible teammate slots are recovered. Teamplay squads use F2-F6; FFA uses F2-F10. Scrap and technology requirements still apply. |
| **Auto Target: lock the enemy fighting most** | On (default) / Off: while you have no live hostile target locked, your craft locks onto the visible enemy within 180 m that fights most right now: whoever hit you in the last 4 s first, then whoever hit your side or allies (more hits first), aims at you or is under fire. Combat units (fighters, artillery, turret tanks, turrets) come before support craft (scavengers, service trucks, constructors, a moving recycler); among equals the nearest one in front of your aim. |
| **AutoBuild when your scrap is full** | Pick one button: a recycler item or a factory item (the names are your race's, e.g. Factory 3 Tank). Whenever your scrap reaches its limit (Cap), the producer is idle and your team has the unit's prerequisite buildings, it builds that unit itself (falling back down `buildItemN..1` to the strongest available combat unit if the selected item's tech is not ready yet), and if your team has zero live mobile scavengers the recycler immediately builds one as soon as you have the scrap for it. **Off**: nothing. The slider under the block sets how long the scrap must stay full before AutoBuild spends it, 0-60 s (0, the default, builds at once): keep 60 scrap for an Armory with one extractor, for example. Spending below the cap starts the wait again; Immediate AutoBuild is not delayed. A producer's or constructor's page left visible does not stop automatic production; only a command menu being composed pauses it, and never longer than 15 s (T-929). |
| **Portable Service Pod auto-use** | Off by default. When enabled, your craft spends a ready Portable Service Pod charge when HP or ammo reaches its own threshold. Defaults are 50% HP and 25% ammo. Set either slider to 0% to disable that trigger. The normal cooldown and post-hit delay apply. |
| **Units on these jobs report on the radio** | Off (default): the units VRV gives orders to (combat craft, turrets, artillery, service trucks, scavengers; every race) do their jobs without a word, and VRV gives fewer orders (Defend guards and pickets take their place once instead of patrolling, idle scavengers at home try to scavenge every 120 s instead of 30 s). Your own orders are always answered over the 2D radio, as in the game, and so is the kill of a target you sent them after. On: they also report VRV's orders, and the patrols are back. |

**Heal All >>** on that page opens the service trucks' own page:

| Setting | What it does |
|---|---|
| **Medics / Defend medics / Base** | Base (default): trucks repair the base first (recycler, factory, armory, other buildings from the base outward), then nearby units, and wait at a friendly recycler. Defend medics: only over the units on Defend, around the base and the scavengers. Medics: over all friendly combat craft. All modes include allied commander/Thug units and buildings in both directions; emergency allied base calls use the same health thresholds. Existing profile/save choices remain; Restore VRV defaults applies the new default. |
| **Base call: recycler below N %** | Below this health the recycler calls trucks home to repair it until it is whole, enemies or not (default 65 %; 0: never). |
| **Base call: factory below N %** | The same for the factory (default 50 %). |
| **Base call: any other building below N %** | The same for every other building (default 35 %; 0: never). |
| **A base call takes N % of the trucks** | The nearest trucks answer, spread over the calls, the recycler first; the others stay medics (default 50 %). Medics mode first reserves one truck for each heavy craft in the field. |
| **Medics repair below N %** | A medic repairs below this hull health (default 90 %) and rearms below 85 % ammunition, continuing an active refill to 95 %. Heavy craft and walkers have priority. |

In Medics mode, an empty heavy on Hunt holds its ground for a nearby assigned
medic and resumes its original Hunt after rearming. A covered medic can service
the heavy during combat. If the medic is lost, retreats, receives another order,
or cannot finish within a minute, the hunter uses its normal service route.

**Screen >>** on the Play page (under Hover aces in detail) opens VRV Screen, the screen effects (local games; the game shows no screen colours in multiplayer):

**Crosshair >>** on VRV Screen selects a reticle pack and its size, from
**25% to 300%** in **25% steps** (100% by default). The **Minigun — Now /
After** comparison updates with the pending pack and size. Now keeps the
size loaded at game start; After shows the next start's selection. Resizing
uses nearest pixels without added smoothing. Pack and size are local
preferences, remembered in `VRV-crosshair.txt`; restart the game to apply
them. **Reset to default** restores the game's own pack at 100%.

| Setting | What it does |
|---|---|
| **When you are hit: Strength** | 100 % (default): the game's own red screen. Lower: it fades faster; 0 %: no flash at all. |
| **When you are hit: Red / Green / Blue** | The colour of that screen (default 255, 0, 0: the game's red). |
| **A service pod repairs you: Strength, Length, Red / Green / Blue** | A flash when a pod (or anything) mends a tenth of your ship at once: how strong (default 60 %; 0 %: none), how long in tenths of a second (default 6), its colour (default blue, 40, 120, 255). |
| **An ammo pod rearms you: Strength, Length, Red / Green / Blue** | The same when a tenth of your ammo comes back at once (default 60 %, 6, orange 255, 170, 40). |

Units on Hunt that the game leaves standing hunt again by themselves. The
With AutoBuild at Cap on, scavengers come first: two at the start of a game (the first
ten minutes), and later one whenever none is left. Capped units wait for them.
With new-unit and scavenger autonomy enabled, the first scavenger starts
Scavenge immediately and the second starts Find Pool. Manual orders take
priority; normal out-of-scrap autonomy still applies afterwards.
auto pods and AutoBuild start a build only while you have nothing selected
(a build order from the mission would take your selection away), so they
wait while you give orders. VRV Orders, Heal All, VRV Screen, Auto Target, the turret
share and both sides' Hover Aces settings persist across game restarts in
`VRV-preferences.txt` in VRV's user-data folder. New games use these preferences;
each saved game retains its own settings. Loading a save does not replace
the new-game preferences; subsequent edits update only the options you change.
AutoBuild defaults to **Factory 3 (Tank)**. An explicit different choice,
including **Off**, is remembered. Menu edits are captured when saving or quitting.
MPI uses the shared automation defaults and new-unit jobs. Live settings,
AutoBuild and automatic pods use per-team state and travel through the
engine's native order history, with pending edits held until acknowledgement.

## Instant Action settings

VRV adds per-computer races and alliances, expanded CPU counts, **AI Commander**
and separate **Hover Aces** settings for each side. The inherited game and VSR
options retain their existing meanings; this guide covers VRV's additions.

**Enhance AI weapons** (row under AI Commander; also on every Play Presets
and MPI NOW slot, beside Concurrent scrap): **Off** by default, so computer
craft and turrets start with the same stock weapons as yours and upgrade only
in play. **On** gives them random weapon upgrades from the start, as VSR did.
An AIP with `[Start] EnhanceAIWeapons = true` still asks for them itself.
Saves and late joiners keep the choice.

Page 2, **Computers, Alliances & Hover Aces** (the button that opens the
map's extra options): the race and alliance group of every computer, sized
to the map's bases, and the hover aces of each side. Computers in the same
group are allies; a lone computer is always an enemy.

**Hover aces**: some hover craft take to the air in a fight like veteran
pilots. The enemy side and your side (your AI craft and allied computers,
never the craft you fly) each have: on/off, chance, height, bob, air time,
rest, the enemy range that starts a hover, and lift. Presets next to
"<< Main Settings" set both sides at once:

| Preset | Chance | Style |
|---|---|---|
| Light | 5 % | low and short |
| Medium | 12 % | |
| Flying | 30 % | the default |
| Vets Around | 60 % | higher and longer |

In a running Instant Action game, **Esc > Play** shows the presets and each
side's on/off and chance; a change takes effect at once, also for craft
already in the field. **Advanced** opens each side's full settings.
Setup and live presets use the same calm motion: the default Flying preset
uses 12 m height, 2 m bob and 6 m/s lift. Bob is limited to 0–6 m and lift
to 2–12 m/s; older saved values are bounded to those limits. Airborne pitch
and bank use modest targets and a combined 0.35 rad/s limit, preserving
native AI yaw, steering and landing.

**AutoBaseNav** in **Esc > VRV Orders** starts On. It maintains one native
**Base** NAV for each human base at the recycler's initial Drop Off/Deploy
destination, or its initial position when no deployment order is active.
A powered Service Bay or Dower moves the marker to its exact position; without
one the marker uses the original anchor. Off removes the generated marker. Existing player NAVs
remain independent. Saves retain the switch, anchor and marker.

Analog **Pitch** and **Steer** start at **40%** and **70%**. Adjust them in
the game's **Input > Movement** settings; VRV remembers subsequent choices.

## Jets and shields

Camera Pods also have Jet while flying, using the same configured Jet keys,
rules and cooldown as hover craft. Thrust follows the pod's own up direction;
it stops while deployed. Blink/Special retains its native input and slot.
In multiplayer, the pod uses the existing synchronized Jet input and shared rules.

In a hover craft, the jet adds thrust along the craft's own up direction:
up off the ground, away from a wall, or forward when tilted. Local games
use the two keys on **Esc > Play > Jet >>** (Alt by default). The defaults
are thrust 60, a 0.6-second burn and a 10-second cooldown after a full burn;
a shorter local burn earns a shorter cooldown. Release the key before the
next burn. This replaces the older fixed-height hover prototype.
Jet keys keep any action already bound to them in the game. Choose a spare
key on the Jet page when you want those actions separate.

With remote players, use the game's **Special Weapon** action on a craft
without a special weapon. Its network burn completes once started. A craft
with mines, blink or another special weapon keeps that action for its weapon;
its custom jet keys remain limited to local play or a sole host. The yellow
band beside the ammo gauge shows jet readiness. A sole-host custom input
does not establish synchronization across a subsequent player join.

Every craft has a shield with 10% of its maximum hull strength. Weapon hits
use the shield first and pass excess damage to the hull. It refills after
60 seconds without a hit; another hit restarts the wait. Purple glints show
hits, breaking and restoration. Your shield band follows the hull gauge;
the selected target's shield and hull bars follow its camera view. These
replace the proposed extra bar over each unit's native health bar.
**Screen >>** controls the faint flash when your shield returns.

The current static multiplayer audit is in [MPI paper audit](MPI_FULL_AUDIT.md);
historical fixes are in [MPI fixes](MPI_FIXES.md). Two-client synchronization
and late join still need gameplay acceptance.

## Multiplayer variables

VRV-specific settings for map makers and hosts, read from the session's ivars.

| ivar | Meaning |
|---|---|
| 56 | Concurrent scrap: 1 = every extractor and recycler pays at once (MPI NOW writes it) |
| 57 | Enhance AI weapons: 1 = computer craft and turrets start with random weapon upgrades (MPI NOW writes it) |
| 105-112 | Hover aces of the enemy computers |
| 113, 114 | Hover aces of your side: on/off and chance |
| 124 | AI Commander |

Inherited game and VSR variables, including MPI and ST Capture, are documented
in [BEHAVIOR_SPEC.md](BEHAVIOR_SPEC.md). Their presence is not a VRV improvement.

## Logs

`Documents\My Games\Battlezone Combat Commander\VRV\VRV.log` records the
mode, each computer's base and plan, and VRV's orders: `Hunt: ... attacks
... on its way`, `Go To: ... forced`, `Reactive Go To`, `Defend Pools: ...`,
`Hover aces (enemy|ally): ...`, `Defend: ...` (intercepts, raids, repair),
`Scavenger autonomy: ...`, `Auto pods: ...`, `New unit: ...`, `Orders: ...`
(the VRV Orders settings), and once per unit type the command panel layout
(`Panel <odf>: 1 ... | 2 ...`). Close the game before you open it.
## Hunt modes

In Instant Action or MPI, choose Chaos, Group or Adaptive in Esc > VRV Orders,
then select combat units and use Hunt (6 or the command-panel row). The heading and
short captions on the Orders page explain which buttons belong to Hunt.
Chaos continuously circles the field in
several lanes and both directions, intercepts nearby enemies and resumes
circling after combat. It does not switch to attacking an enemy base.
Destinations stay inside the authored playable rectangle (terrain bounds when
no boundary path exists); a hunter found outside receives an inward order.
Group keeps a distinct formation for each order;
selecting F1 and F2 together creates one group. Adaptive puts fast scouts ahead,
light flankers to the sides and heavy units in the main force. Separate orders
remain independent; a later manual command releases only the affected units.
Modes and active groups survive saves. In MPI, each team has its own mode and
selection snapshot transported through the native order history.

## Escape landing

The two lower-right Play-page buttons open VRV Orders and Heal All directly.
Their Orders / Play / Heal radio controls choose the next Escape landing page
in local games. Play restores the standard default. The shared radio value
allows one choice and saves it immediately, without waiting for play to resume.

## Camera pod: watching

Flying a camera pod (the VSR spectator craft), **P** puts your view in the next craft
to watch, **Shift+P** in the one before. Past the end of the list you are back in your
own view. Your pod stays where it is, and the craft you watch knows nothing about it:
this is only your machine's camera.

The list is allied players in a network game (never an enemy) and every craft on the
map in a local game, which has no other players. A watched player who dies is given
six seconds to come back in a new craft, then the view steps on; a craft that dies in
a local game steps on at once. Getting out of the pod or deploying it brings your own
view back. The view looks where the craft looks, from just above and ahead of its
nose, because the game draws the hull of a craft you are not flying. It hides the HUD
while a camera is up, so you see neither the watched player's HUD nor your own; a line
at the top of the screen says whose view it is. Space does nothing here: the view just
waits while it is held.

The automatic **Base** marker moves to the exact position of an operational friendly
Service Bay or Dower; without one it returns to the initial base anchor. Sending
combat craft to Base requests repair and ammunition first, then a nearby patrol
or a spaced heavy defensive position. **Keep cmd menu** on the Ctrl+. Satellite
page controls automatic closing after orders in both first-person and Satellite
views. Tab still closes the command menu.

AI Jet: Esc > Play > Jet >> > **AI uses Jet** (default On). Combat hover craft only; heavy ground units keep ground formations and Hover Aces retain their own flight. See [AI_JET.md](AI_JET.md) for tactics, mine coordination and validation limits.
