# Tactical Killfeed (public BZCC 2.0.185)

Open **Ctrl+. > Combat HUD > Killfeed >>**. Select **Solo Testing**, press
**Load chosen preset**, then enable Killfeed. Presets and Restore Defaults
start with Master OFF. Advanced has a clearly labelled, isolated preview.
Settings are local: `@mydocsdir/Killfeed/settings.txt`. The saved Custom preset
and optional `icons.txt` mappings live in the same folder.

Every settings section has **Reset page to defaults** and **Reset all to
defaults** buttons. Page reset keeps the other sections. Global reset restores
Master OFF. Neither action deletes local audio, assets or the Custom file.

## Confirmed events

`CombatEvents.h` owns the shared `Actor`/`Kill` contract used by Announcer and
Killfeed. The existing world-0 ObjectKilled/ObjectSniped adapter publishes
before respawn code, independently of Announcer's Master, voice queue and
optional human-ship counting policy. Hitmarker's existing ordnance/pre-damage
boundaries publish attribution independently of its enable/sound switches.
The shot callback retains the mission's original opt-in forwarding behavior.

Human pilot death and sniping qualify as human deaths. An occupied hull loss
does not prove a human death; its distinct **HULL LOST** row is optional. Hull
rows wait briefly, and a paired confirmed pilot death replaces that hull row.
The system never labels pilot survival as confirmed merely because ejection
was requested. AI pilots, combat/service craft, buildings, extractors and other
targets have separate filters. Scrap/powerup collection is excluded. Ordinary
Add/Delete notifications invalidate evidence; they do not create kill rows.

Names, native icon indices and weapon/craft descriptions are copied into rows;
rows keep no object pointers. Names use bounded IFace variables, safe character
handling and ellipsis truncation. Unsupported Unicode glyphs become `?` in the
native font rather than entering generated configuration code.

Native object, equipped-weapon, shot/impact ordnance and damage-source ODF names are normalized with
the shared `CleanODFName` helper before identification. Factory and restored
instances can append `.odf` and `:team`; those native decorations must not turn
a known craft or recorded weapon into an unknown. Config IDs remain strict.

## Weapon and craft evidence

The native post-bullet callback snapshots the attacker's craft/name and all
equipped weapon ODFs. The actual ordnance identity selects a unique weapon or
verified category; the selected weapon at kill time is never consulted.
Ordnance/pre-damage evidence must match the confirmed killer and simulation
instant. Overlapping incompatible shot snapshots, expired evidence, healing,
unknown sources and mismatched killers fail to an unknown fallback. Owner
removal retains already-fired metadata; handle addition invalidates reused
owner/victim evidence. No metadata is used to alter damage or scores.

An unresolved pre-damage source handle does not erase the immediately preceding
ordnance witness for the same owner, victim and simulation instant. That witness
is consumed once; a second damage event cannot reuse it. If weapon evidence is
still unavailable in solo play, the confirmed killer object's craft/name are
retained independently, rather than replacing a known craft icon with `?`.

This adapter does not expose an individual projectile lifetime ID to the
mission subscriber. Correlation is therefore conservative within the observed
owner/ordnance/time window; unusual pre-enable projectiles, engine handle reuse
and destruction callback order remain gameplay acceptance cases. It must not
be described as universal exact-weapon attribution.

## Native resources

The maintainable registry is `mod/Data/Config/vrv_killfeed_icons.txt`.
It references the installed game's `bz2r_res/baked/HUD/icons` craft images and
`HUD/hp` category images. Scout/tank/pilot DDS images are 64x64; the inspected
hardpoint icons are 32x32. Their DXGI 78 BC3 sRGB payloads were decoded locally
for inspection. No native texture was copied into this feature's source or
redistributed as a new asset.

| Mapping | Native resource | Meaning |
| --- | --- | --- |
| `craft.ivscout` | `icon_ivscout` | ISDF Scout |
| `craft.ivtank` | `icon_ivtank` | ISDF Tank |
| `craft.fvtank` | `icon_fvtank` | Scion Tank |
| `category.gun` | `hp_gun` | Gun category, not an exact Minigun claim |
| `category.cannon` | `hp_cannon` | Cannon category |
| `category.mortar` | `hp_mortar` | Mortar category |
| `category.rocket` | `hp_rocket` | Rocket category |

**Appearance > Use weapon reticle from Crosshairs** is On by default. The row
shows killer craft + weapon reticle + victim craft between the actor names.
Turn it Off to use the existing weapon/category icon mappings. Show weapon
icon still controls the weapon slot; the two craft switches remain independent.

The shot snapshot reads the weapon's inherited `WeaponClass.wpnReticle`.
Its named rectangle comes from the loaded binary `sprite.stb`, the same table
the engine uses. For example, `gatstab_c` (AT-Stab) names `gatstab`: `ir_cann`,
U/V 0/0, W/H 32/32 in a 128/128 logical sheet. These are normalized coordinates,
not a whole-sheet icon or a guessed weapon category. Animated sprites use
their `.0` frame; wide rectangles preserve their aspect ratio.

Reticle art and colour follow the selected **Crosshairs** pack immediately,
including existing feed rows. The Crosshairs page still applies cockpit
reticles on the next game start. Feed icon size remains independent of cockpit
reticle size. The existing Crosshair decoder, source selection and colour
processing create temporary DDS sheets in the feed's owned resource stream;
changing the pack/tint rebuilds that stream once, never on every kill or tick.
Packs that omit a sheet use the standard sheet through the existing selector;
the No reticles pack stays blank as selected.

The native game and some packs share a reticle between several weapon ODFs
(for example Flamer and Minigun). Those weapons retain the shared shape;
reticle art alone cannot distinguish weapons whose ODFs name the same sprite.

With weapon reticles enabled, missing/invalid sprites, unavailable sheets or
missing weapon evidence use an original neutral crosshair instead of a question
mark. This fallback does not identify a weapon. The Unknown weapon switch can
hide it. With reticles disabled, explicit weapon/category mappings and known
weapon-name text remain available. Ambiguous weapons retain a shared reticle
only when every matching weapon names the same sprite; conflicting reticles
never select one arbitrarily. Native textures retain transparency;
only the temporary selected sheets are generated, with no new bundled art.

VSR craft variants resolve their inherited `GameObjectClass.unitIcon` against
the admitted craft textures when an exact ODF/baseName mapping is absent. No
suffix guess or weapon-image substitution is used. Native image controls draw
with matching white Background and Gradient tints in every fade phase. The
native image emitter requires nonzero alpha at both endpoints; a newly defined
colour group's unspecified Gradient is zero and suppresses the image. Row
backgrounds likewise set both endpoints to the configured opacity.
`TRANSPARENT` is reserved for text/containers because it suppresses a control's
background image. This fixes a native drawing gate; missing or ambiguous weapon
evidence still uses the configured unknown fallback rather than an invented icon.

Placement and text bounds use physical viewport pixels. Generated CFG geometry
removes the native HUD loader scale before loading, so it is applied once.
The visible row count determines the container height. Settings show **Upper
right (below target view)** or **Upper left**; a saved left position remains
left. If the viewport cannot fit even the native font height, the feed hides.
All feed HUD controls are inert so their transparent areas do not capture
mouse input intended for the native Satellite Logout or other game controls.

**Geometry** has maximum width, minimum row height, automatic content fitting,
UI scale, icon size, row spacing and horizontal/vertical margins. Width and
height use logical HUD pixels and remain bounded by the actual viewport.
Font and icon minima prevent unreadable rows. Automatic fitting sizes killer
and victim columns separately from visible names, with small bounded steps;
turn it Off for a fixed configured width. All values persist in the existing
version-one settings file and participate in page/all resets and Custom presets.

Content fitting reuses already indexed selected-reticle sheets and at most64
layout CFG variants per style/viewport limit. A steady row performs no repeated
texture decoding or mounting. Cached layouts restore the Killfeed resource
index if another cosmetic layer changed the active stream. Its retained indexes
are removed newest-to-oldest before the corresponding files at mission end.

**Colours > Highlight my kills** outlines confirmed local-player kills, red by
default. Colour, opacity and line thickness are independent controls; zero
opacity or the switch removes the outline. Other actors and self kills do not
receive it. The outline follows the row's fade, stays inside its rectangle and
remains independent of the background switch and actor-name colours. Presets,
Custom save/load and both reset scopes retain the same rules as other settings.

Add a local mapping without rebuilding:

```text
weapon.custom_rocket existing_native_texture
craft.custom_scout existing_native_scout_texture
```

Only simple resource identifiers are accepted, never paths or CFG fragments.
The registry is capped at 64 entries. Advanced > Reload icons explicitly
reloads the catalog and clears rows whose old indices could become stale.

## Presentation and settings

General, Events, Scope, Colours, Appearance, Timing and Advanced are separate
pages. They include presets, enable, row cap, lifetime, position, margins,
scale, event/source filters, name colours, native font choice, icon size,
background opacity, individual icons, fallbacks, fade, slide, reduced motion,
trace and preview. Friendly/enemy colours use event-time relationships, not
team-number assumptions. AI and unknown actors have separate colour choices.

The default queue has five rows and a five-second lifetime; ten rows is the
hard limit. Newest is first unless explicitly reversed. Placement uses the
native game viewport and reserves the existing target camera/bar rectangle;
it tries the opposite side when there is insufficient vertical space. An
oversized row layout scales down to fit; an unusable viewport hides the feed. No mouse capture or gameplay key
interception is added by the renderer.

Fade uses four native colour/alpha phases timed in seconds. Reduced motion
disables fade/slide. The indexed IFace tree is built on first display and when
geometry/settings or selected crosshair art/colour change. It references native textures; kills do not rebuild
atlases or read ODFs in the renderer. Steady unchanged display skips repeated
IFace writes. Initial tree creation latency and rendered pixel quality still
need a real game check.

Presentation state is ephemeral. Mission begin/load, backwards game time and
release clear queues and attribution. Resource streams unmount before their
files are released; a failed unmount retains indexed files and retry state.

## Multiplayer boundary

**Competitive 5v5** excludes routine AI spam. The current network adapter shows
only the local player's confirmed human death. It hides remote kill
confirmations, AI killer identity and attacker equipment. Public human killer
names can be used, but private craft/weapon data are omitted. Spectator rows
are suppressed in a network game regardless of preset. All Events cannot
override this boundary. There is no new replication, packet format or gameplay
save data.

Global teammate/enemy kill coverage requires a trustworthy public-visibility
contract that this engine adapter does not yet provide. No paired-client,
host-migration or full 5v5 verification is claimed.

## Validation and acceptance

`tools/Test-Killfeed.ps1` runs the real core and the complete production host
body against SDK/IFace boundaries in Debug and Release. It covers filters,
human/hull/snipe classification, bounded queues, source snapshots, late impacts,
ambiguity, name safety, viewport/safe-area placement, disabled-feature
independence, atomic settings, resets, previews and lifecycle. Local resource
checks validate all 42 registry references and DDS headers. Announcer,
Hitmarker/editor, native router, runtime cleanup and the canonical
`tools/Test-TacticalOrders.ps1` remain separate regression checks.

**Pending real-game acceptance:** enable Solo Testing, destroy enemy AI and
inspect actual names/icons, gun-tower classification, scale/fade and Satellite
switching; test save/load, ejection/sniping, delayed projectiles and another
mission. The supplied screenshot is evidence for Announcer settings and the
existing native icon style, not evidence of this Killfeed running. No synthetic
desktop input, foreground capture or automated live game action was used.
