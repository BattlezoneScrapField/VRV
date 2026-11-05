# VRV controls and orders

These are VRV's additions to the stock game and VSR: tactical defense,
field medics, pool jobs, reactive travel and automatic unit management.

Radar colours are under **Ctrl+. > HUD colours > Radar colours >>** (also
the **Radar** tab). Lines and the full sprite, including its background,
have separate Standard/Grey/BZ1/Gold/Red/Cyan/Ice presets, Off/Hue/Colorize,
hue, saturation and light. Lines apply live; the full sprite requires a game
restart, as the page states. Sliders save on release and refresh the line
colour and texture previews. Existing Crosshair-page radar tints are preserved;
that page now directs radar editing to HUD colours. Reticle, cursor and team
blip colours remain independent.

**Grid density** on the same Radar page changes the terrain wireframe live:
Sparse (50%), Standard (100%, the original renderer) or Dense (200%). It is
saved with the other personal settings; resetting that row restores Standard
without changing either colour layer. Range, terrain heights, contacts and
team blips keep their existing behavior. Very large ranges use the standard
grid to stay within the renderer's geometry limit. The line preview follows
the effective grid density. An unsupported renderer reports that the saved
choice could not be applied.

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

| Key | What it does | Where |
|---|---|---|
| **Ctrl+.** | HUD layout panel with **Hotkeys by mode >>**: size, place and colour of the radars, the target view, the score and timer; its tabs: HUD colours, team colours and the view, start-up settings, and **Satellite** RTS controls. Also **Esc > Play > Screen > Ctrl+. menu**; the settings are in the main menu's **Options > Play > Ctrl+. menu** too. | All games |
| **Arrows, Enter** | In the HUD layout panel: pick a button and press it; Backspace resets the group. **Page Up/Down**: its pages. In VRV's main menu pages a gold frame marks the button, the arrows move it, Enter (or the numpad's) presses it, and Up/Down walk Instant Action's map list: see [Menu keys](#menu-keys). | All games, main menu |
| **WASD, RMB drag** | In Satellite View: pan camera in both modern profiles (plus configurable multi-pixel screen-edge scroll and MMB drag) and zoom with Mouse Wheel; **Q/E/F/X/Z/G/T** RTS tactical grid in WASD profile (configured on **Ctrl+. > Satellite**; **Classic** preset restores stock BZCC Satellite controls). | All games |
| **Shift+LMB** | In Satellite View: append a ground waypoint to each selected unit's logical command queue on release; a press that moves no further than **Drag start px** stays a click, a longer drag is the Shift selection box (**Shift+G** also appends; **Alt+RMB** or **Z** loops a cyclic Patrol; **Backspace** pops the last waypoint; **X** stops and clears; **Ctrl+Shift+Space** appends an aimed ground waypoint from vehicle/pilot FPS). Each queued leg is drawn along the route the unit will really drive (the engine's own path around obstacles). | IA and MPI |
| **Ctrl+1..0** | In Satellite View: assign RTS control group (`Ctrl+Shift+1..0` appends) without overwriting native `F1..F10` factory squads; **1..0** recalls when the command menu is closed, and double-tapping **1..0** centers the Satellite camera. | All games |
| **4** | Enter Com Bunker / Satellite if a powered bunker exists and the FPS command panel does not own the key; exit from Satellite even when the command panel is open. Logout also restores the previous view after a sessionless entry. | All games |
| **Alt** | Jet: your hover craft pushes off along its own up; the keys are set on Esc > Play > Jet >>. | Local games |
| **Spec. Weapon** | Jet in a network game: the game's Special Weapon key, on a craft without a special weapon. | Network games |
| **6** | Hunt; on scavengers Find Pool, on service trucks Heal All, on turrets Defend Pools, on APCs Air Raid. | IA and MPI |
| **7** | Defend: craft guard pools, scavengers and base; turrets take perimeter stations. | IA and MPI |
| **8** | Secure Pools: craft and turrets take the forward pools (mode in Esc > VRV Orders). | IA and MPI |
| **9** | With your recycler selected: Auto Service Pod on / off. | IA and MPI |
| **0** | With a recycler or factory selected: AutoBuild on / off. | IA and MPI |
| **F** | While aiming at a craft of yours: it follows you (Follow Me). | IA and MPI |
| **P**, **Shift+P** | Flying a camera pod: your view moves to the next or the previous craft to watch; past the end of the list is your own view again. See below. | IA and MPI |
| **Ctrl+Space** | Go To that does not stop to answer fire. | Local games |
| **Ctrl+2, nav** | Go To Nav that does not stop to answer fire (or 2, then Ctrl+ the nav's number). | Local games |
| **Ctrl+,** | The game's five test cheats on / off at once, the map editor's among them. | Local games |
| **Ctrl+K** | Map editor open / close; switches the editor's cheat on when it is off. | Local games |
| **Alt+K** | In the editor: the list of its own hotkeys (brush size, shape, mode, tools, view). | Editor |
| **Wheel** | In the editor: zoom in and out. | Editor |

"Local games" are Instant Action and MPI with networking off.

### Menu keys

The main menu, Instant Action with its second page (Computers, Alliances &
Hover Aces), Map Creator, Play Presets and MPI NOW Settings work without the
mouse (T-658). A gold frame marks one button; the arrows move it to the
nearest button that way (Left and Right stay on the row, Up and Down keep to
the button's own panel first) and **Enter** presses it as a click would. A page
opens with its first button framed: PLAY NOW in the main menu, the map list in
Instant Action, Start a map in Map Creator and the open slot in Play Presets and
MPI NOW.

In Instant Action's map list **Up** and **Down** select the map above or below,
scroll to it and load its picture and text; past the first or last map the
arrow leaves the list. The first press after the game starts goes to the first
map (Down) or the last (Up): the keys cannot read which map the mouse chose.
Enter on the list launches the map, like a double click.

Not reachable from the keyboard: text boxes (preset and map names, seed,
session name, password), sliders and the two race lists of Instant Action (the
game does not let a menu file set them). The map pool editor of Play Presets
is mouse only: the keys rest while it is open and come back with Done. The
game's own pages (Options, Single, Multi, Load, Mods) keep their stock
behaviour; the keys rest there.

**Ctrl+. > Camera view** also appears in the main menu's matching settings.
Satellite starts with the **45deg** view, **Smoothing Off**, **Sat. fog Off**
and a 1000 m **Sat. range** (700–2000 m); values you saved stay. Fog Off
clears the map's fog out to the range, fog On keeps the map's own fog; both
apply only in Satellite and the map's sky comes back when you leave. In every
Satellite view but Game the minimap turns with the camera (heading up; 45deg
shows a diamond) and moves in until its tip touches the screen edge;
**Sat. map frame** (On by default) draws the black frame turned with it. The
map takes clicks only inside its original square. In both
modern profiles the units you order (left click, Space or a command-menu
number) stay selected; Tab, Esc, a selection box, another click on a unit and
the right button (the native Cancel) still change the selection. Classic
keeps the stock deselect.
**Smoothing Off** removes VRV movement and angle glide; On uses the saved **Move
smooth %** and **Angle smooth %** amounts. Drag the numeric sliders to compare
the result live. Release, close or change pages to save the final value.
**Top** looks straight down at 90 degrees; **45deg** uses 45-degree pitch and
heading. Both start at 400 m, base FOV 60 degrees and zoom 100%. **Own** exposes
pitch, heading, height, base FOV, zoom, orbit speed and height/zoom bounds.
Editing a pose value selects Own. Selecting a preset again reapplies it;
opening settings alone preserves the camera position and orbit.
Effective Satellite FOV is base FOV divided by zoom (100% = 1). Coupled limits
keep it within 10–140 degrees. **Game** restores native view defaults and FOV.
Classic retains native pan/drag ownership and its native pan smoothing;
Classic with the Game view keeps native camera motion. Custom views use the selected
height, zoom, orbit and smoothing controls. The FPS FOV stays native.

With the Satellite QEFXZG grid enabled, **Q** gives each selected unit its
supported action: combat craft attack the pointed enemy or engage visible
enemies along the ground route; scavengers move to the resource area and
**Scavenge here**, with a white route marker; service craft service a friendly
target or move to the ground point. Constructors and other utility craft move.
**F** guards a ground point after arrival (support craft hold there), **E**
follows a friendly target, and **Z** patrols while combat craft engage enemies
along the route. A later native order supersedes the unit's queued route.

## New keys

Select a deployed Recycler or Factory and use **0 AutoBuild** to toggle that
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
| **Ctrl+Space** | Bypasses VRV's reactive Go To: the selected units continue to their destination when fired on. | Local games |
| **7** | **Defend**: combat craft and artillery guard pools, scavengers and base; turrets take spaced perimeter stations. | IA and native MPI |
| **F**, while aiming at a selectable owned craft | **Follow Me** for that craft, with the captured craft identity sent through native history in MPI. | IA and MPI; two-client engine test pending |
| **8** | **Secure Pools**: selected combat craft and turrets secure forward pools using Side, Mid or Aggressive mode from Esc > VRV Orders. **Aggressive is the default**: turrets search enemy perimeter sectors out to 700 m, outside fixed gun reach, watching visible exits where the recycler is hidden by terrain; pools come second. A turret with no reachable forward post takes base Defend. | IA and native MPI |
| **9**, with your recycler selected | **Auto Service Pod**: your recycler builds a Service Pod every few seconds; press again to switch it off. | IA and native MPI |
| **Ctrl** with Go To Nav | **Ctrl+2** then the nav, or **2** then **Ctrl+** the nav's number: a forced Go To Nav. | Local games |
| **Ctrl+.** | **HUD layout** panel: size, place and colour of the radars, the target view and the score and timer, in steps of ±100 to ±0.01, shown at once and kept; the target's bars follow the target view. Click a button or pick one with the arrows and press Enter; Backspace resets the group. **Layout 1–3**: Save keeps every value, Load sets them again. While the panel shows, the mouse moves its cursor, not the craft. Ctrl+. or Close hides it. Its tabs (or Page Up/Down): **HUD colours** (presets, hue, saturation, brightness, a tint, which parts; a preview now and after; the HUD has them from the next mission or a restart), **Teams, view** (team colours and the view's range at once; team A/B colours from the next start), **Start-up** (FPS, version, Alt+Tab, sound faders and more, from the next start of the game), and **Satellite** (WASD / Edge / Classic camera profiles, QEFXZG tactical grid, RMB/MMB drag pan with movement threshold, multi-pixel edge scroll, wheel zoom speed, camera smoothing, double-tap recenter and 3D waypoint queue paths). **Reset page** sets a page back. | Any game, on your own screen |
| **Live brush** (editor, Mirror tab) | The Height, Color and Texture pages' brushes paint every slice of the Mirror tab's symmetry while you paint: set the lines or copies, turn Live brush on, go back to the page and paint. Ctrl+Z takes back a stroke with its copies. | Map editor, local games |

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

"Local games" are Instant Action and MPI with networking off. Commands 7
and 8 apply on the main combat-unit menu; nav and production menus keep
their own entries. Recycler and factory build slots, including 7/8/9,
remain available; Recycler 9 is VRV's Auto Pod toggle. Service trucks keep
their medic commands without combat Defend/Secure rows. Version 0.3.19 carries
these custom orders in native player input history. Another player joining no
longer disables the rows. Live paired gameplay/late-join acceptance remains due.

MPI still runs Heal All, Find Pool, Hunt, turret Defend Pools, reactive Go To,
new-unit jobs, scavenger autonomy and group recovery for every human team.
New units use the shared rules. Live VRV rules, Heal All, Jet and hover ace
settings are shared and controlled by the host. Production choices and AutoBuild/
AutoPod switches belong to each team. Forced Go To modifiers remain local.
## Command slot 6

| Unit | Slot reads | What it does |
|---|---|---|
| Combat craft | **6 Hunt** | Hunts by itself and attacks any enemy that comes within 250 m on the way, instead of driving past it to a target far away; then hunts on. |
| Scavenger | **6 Find Pool** | Drives to the nearest free scrap pool (one without enemies near it first) and deploys. Scavengers ordered together each take their own pool; one that cannot deploy tries another, up to three. The ones left without a pool scavenge. |
| Service truck | **6 Heal All** | Medic: your Heal All trucks spread evenly over your combat craft, heavy craft in the field first (assault tanks, rocket tanks, walkers, artillery: two trucks each before the others get one), follow behind the fighting line and repair their craft and nearby allies, a hurt truck first. A truck whose craft dies takes another one at once or falls back behind the friendly front. When your recycler or factory falls below the health you set, part of the trucks drive home and repair it. Settings: Esc > VRV Orders > Heal All. |
| Turret | **6 Defend Pools** | Turrets prioritize unfortified allied deployed pools, skipping the one next to the recycler, and deploy facing the enemy. Powered towers count by reach and visibility; spare guards move to unfortified pools unless their current pool is under attack. |
| APC | **6 Air Raid** | The APCs you order together split into squads of two or three and each squad raids a target of its own (see [APCs](#apcs)). |

Any other order ends the job. On service trucks the engine puts Hunt, and
so Heal All, on slot 6.

Turrets on Defend, Defend Pools or Secure Pools keep the place they were
sent to. Enemy craft are weighed when a pool or station is chosen; after
that a turret answers them where it stands. Only a fixed threat, an enemy
gun, tower or producer covering its place, sends it somewhere else.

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
not stop. The forced modifiers are local-game inputs; ordinary reactive Go To also runs in MPI.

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
| **AutoBuild when your scrap is full** | Pick one button: a recycler item or a factory item (the names are your race's, e.g. Factory 3 Tank). Whenever your scrap reaches its limit (Cap), the producer is idle and your team has the unit's prerequisite buildings, it builds that unit itself (falling back down `buildItemN..1` to the strongest available combat unit if the selected item's tech is not ready yet), and if your team has zero live mobile scavengers the recycler immediately builds one as soon as you have the scrap for it. **Off**: nothing. |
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
AutoBuild and automatic pods still need verified network transport.

## Instant Action settings

VRV adds per-computer races and alliances, expanded CPU counts, **AI Commander**
and separate **Hover Aces** settings for each side. The inherited game and VSR
options retain their existing meanings; this guide covers VRV's additions.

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
Moving the recycler leaves that anchor in place. Off removes the generated
marker; switching On restores it at the original base. Existing player NAVs
remain independent. Saves retain the switch, anchor and marker.

Analog **Pitch** and **Steer** start at **40%** and **70%**. Adjust them in
the game's **Input > Movement** settings; VRV remembers subsequent choices.

## Jets and shields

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

The current multiplayer validation boundary is in [MPI fixes](MPI_FIXES.md).
Two-client synchronization and late join still need gameplay acceptance.

## Multiplayer variables

VRV-specific settings for map makers and hosts, read from the session's ivars.

| ivar | Meaning |
|---|---|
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

In a local game, choose Chaos, Group or Adaptive in Esc > VRV Orders, then
select combat units and use Hunt (6 or the command-panel row). The heading and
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
Modes and active groups survive saves. Local selection commands are not yet
synchronized in MPI.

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
