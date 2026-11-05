# Incoming damage indicators

Damage to the local player's craft or pilot lights three independently
configurable layers: inward trapezoids at the screen edges, arrows around the
actual crosshair, and a soft directional colour mask at the four screen edges
instead of the native full-screen red flash. Hits from
ahead light the top, hits from behind the bottom, and side hits the matching
side. Diagonal hits can light two adjacent edges. Bearings use the current
view, including camera roll, rather than the vehicle's heading.

Every layer shows how much a hit hurts. A quarter of the craft's hull in one hit
is full strength, a smaller hit is that share of it, and the faintest hit is 15%
of the opacity you set. Hits from one side add up while they fade, so the side
taking the most fire is the brightest. The opacity sliders set the strongest it
can get.

Esc > Play > Screen controls opacity, duration and RGB colour. Changes in a
mission apply immediately. New-profile defaults are 70% opacity and 0.6 seconds;
existing saved choices remain intact. Set Strength to 0% to hide the icons;
the mask has its own switch and strength.
The main menu's Screen choices apply at the next mission.

Ctrl+. > Damage adds a saved page for incoming cues, separate from outgoing
hitmarkers. The same page is available from the main menu's Ctrl+. settings;
main-menu edits are adopted on the next mission. In play, changes apply at once.

- Indicators: On/Off, overall Size, Length and Thickness percentages, Edge gap,
  X/Y shift, icon opacity and duration. Geometry uses HUD pixels and stays
  inside the active viewport, including a resized or scaled HUD.
- Fade mask: On/Off, edge opacity, coverage, independent duration and fade curve.
  Coverage is depth as a percentage of the shorter viewport side. A larger
  curve confines the colour closer to the edge. Defaults:30%,25%,0.6s,100% curve.
- Aim arrows: On/Off, size, radial length, width, radius, X/Y shift, opacity and
  duration. The arrows follow the real reticle including its configured offsets,
  rather than the screen centre. A missing or out-of-viewport reticle temporarily
  hides only these arrows. A recent valid reticle resumes them automatically.
  Geometry stays inside the viewport and uses bounded textures at slider extremes.
- RGB colour is shared by all three layers. Icon opacity, duration and RGB are the
  same personal values as Esc > Play > Screen, with no duplicate profile owner.

Each row, the page and all pages have reset controls. Mask/geometry values use
VRV-prefs.txt; shared Screen values keep their existing personal preference
file. Neither adds mission save fields or synchronized gameplay state. Icons
and masks and arrows have independent per-edge fading, so each can outlast the others.
Small alpha textures stretch across the viewport; no screen-sized texture is
allocated per frame.
The native mask image uses a cropped texel guard to prevent bilinear wrapping
from joining its opaque outer edge to the transparent inner edge. Indicators
have a dark outline so they remain distinguishable over a strong same-colour
mask. Icon opacity zero still deliberately hides the indicators.

A live damage source takes precedence over its attacker's current position.
Missing or coincident sources fall back to the attacker; damage with no
directional evidence lights all four edges. Only accepted positive damage to
the local player in world 0 triggers feedback, including shield absorption.
There are no simulation writes, new save fields, or outgoing-hit confirmations.

The HUD hides during menus, Satellite View, death and absent native status HUD.
Respawn, save/load and a backwards game clock clear old hits. Independent edge
timelines allow repeated hits from different directions to overlap.

On the supported native image, two signature-checked damage-fade callsites are
disabled while this replacement owns them. Pod, repair, debug and scripted
colour-fade calls retain their native paths. Signature or runtime-mount failure
keeps the stock flash. Release restores only bytes still owned by VRV.

`tools/Test-DamageDirection.ps1` runs the production bearing, texture, host and
native patch code in Debug and Release. Its captured x86 caller blocks test
native fade execution before installation, suppression, restoration and foreign
patch refusal. These fixtures do not establish rendered-game or paired-MPI
acceptance.
