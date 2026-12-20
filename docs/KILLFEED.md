# Tactical Killfeed (public BZCC 2.0.185)

Open **Ctrl+. > Combat HUD > Killfeed >>**. Select **Solo Testing**, press
**Load chosen preset**, then enable Killfeed. Presets and Restore Defaults
start with Master OFF. Advanced has a clearly labelled, isolated preview: one
row with a known weapon and one whose weapon is unknown, which shows the death
skull where the weapon would be (never a dash).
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
Public185 also observes Craft's native destruction dispatcher for vehicles
without a pilot (for example Service Trucks). The engine omits ObjectKilled
for that branch. Only destruction reason 0 in world zero qualifies; sniping,
ejection and ordinary removal cannot create a second death event.

Human pilot death and sniping qualify as human deaths. An occupied hull loss
does not prove a human death; its distinct **HULL LOST** row is optional. Hull
rows wait briefly, and a paired confirmed pilot death replaces that hull row.
The system never labels pilot survival as confirmed merely because ejection
was requested. AI pilots, combat/service craft, buildings, extractors and other
targets have separate filters. Scrap/powerup collection is excluded. Ordinary
Add/Delete notifications invalidate evidence; they do not create kill rows.

A native, accepted player bailout produces an **Actor Bailed** row. It uses
the existing hull-loss and self-kill filters and the own-deaths scope. It is
not a confirmed pilot death and never advances Announcer milestones or changes
the native bailout return value, damage or scoring. Repeated bailout and later
hull callbacks share one lifetime, preventing duplicate entries.

A confirmed pilot suicide or death without an identified attacker produces
**Actor Died**. These single-actor rows display the complete outcome text in
the actor's current team colour beside the supplied death skull. Ordinary
enemy kills retain their actual weapon/reticle. Network presentation still
reveals only the local player's confirmed death or own accepted bailout.

The skull uses binary alpha and nearest-neighbour rasterization at the actual
native control dimensions. A transparent guard preserves all source edges;
the original PNG is unchanged. Single-actor outcome backgrounds fit the name,
label and skull instead of reserving the two-actor row's empty columns, even
when ordinary kills are displayed alongside them.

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
Ordnance/pre-damage evidence must match the confirmed killer and the latest hit,
allowing up to two seconds for native death dispatch after damage.
Overlapping incompatible shot snapshots, expired evidence, healing,
unknown sources and mismatched killers fail to an unknown fallback. Owner
removal retains already-fired metadata; handle addition invalidates reused
owner/victim evidence. No metadata is used to alter damage or scores.

Damage sources are resolved as native Entity handles: GetObjInfo accepts
GameObjects and silently excludes bullets and explosions. An explosion ODF
is matched through the fired ordnance's inherited xplGround/xplVehicle/
xplBuilding/xplPerson fields. This preserves launch-time craft and weapon
metadata for splash victims, including Bomber-Mortar's xbmbxpl, after the
shooter changes weapons. Conflicting launches remain unknown.

The native ordnance-hit callback also identifies an attack when its bullet
initialization was not observed. Its exact ordnance ODF must match the attacker's
equipped weapon metadata; the selected weapon is never used. An already observed
conflicting launch stays ambiguous. This path preserves an explicit Ion Gun
impact instead of discarding it simply because a launch snapshot is missing.

Zero-damage impact effects do not erase the real damaging hit. Stock Ion Gun's
`xioncar`, for example, has zero explosion damage. Such effects cannot identify
a killing weapon on their own. Healing and malformed damage still invalidate
evidence, and a second unidentified positive hit cannot reuse an earlier witness.

An unresolved pre-damage source handle does not erase the immediately preceding
ordnance witness for the same owner, victim and simulation instant. That witness
is consumed once; a second damage event cannot reuse it. If weapon evidence is
still unavailable in solo play, the confirmed killer object's craft/name are
retained independently, rather than replacing a known craft icon with `?`.
Knowing the source's craft does not identify its weapon: craft-only source
metadata cannot replace a same-hit ordnance witness that identifies the method.

Mines, bombers and gun towers also work as **killing methods**. Their kills
share the human owner's series and own-kill highlight; the row shows the
owner's name while retaining the real attacking source's craft picture.
Native ISDF/Scion towers have their specific images, and a bomber has its
native bomber image as an identified-method fallback when no bullet reticle
exists. An identified ordinary weapon still uses its actual reticle.

Dispenser weapons can be identified from the positive pre-damage source even
without a post-bullet callback. Matching follows the active dispenser's exact
object ODF and bounded TripMine payload chain, including MITS/Seeker stages.
Known stock mine objects additionally resolve their native dispenser metadata
after the owner changes equipment. Mine reticles use the active Crosshairs
pack and its real sprite rectangles. Unknown custom mines stay unknown unless
their equipped dispenser's object/payload link proves the method. A special
weapon category alone does not identify a mine. All fallback evidence must
still match the confirmed killer, victim and simulation instant; it cannot
overwrite an already identified weapon from that hit.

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
Standard and omitted sheets first use the native resource search, so installed
external packs participate. Recognized VRV-generated copies use their original
source to avoid applying the tint twice. Explicit selected VRV packs use their
lossless sources. Installed packs replace the native reticle sheets using their
native resource names. Sheet reads and aggregate exported
texture memory are bounded; malformed/unavailable art does not invent a method.

The native game and some packs share a reticle between several weapon ODFs
(for example Flamer and Minigun). Those weapons retain the shared shape;
reticle art alone cannot distinguish weapons whose ODFs name the same sprite.

With weapon reticles enabled, the actual weapon's `wpnReticle` selects its table
rectangle; the active pack supplies that rectangle's art. Missing/invalid sprites
or unavailable sheets retain an identified weapon/method icon, or the known
weapon name when no icon is available and name fallback is enabled. Only missing
weapon evidence uses the supplied death skull; a generic crosshair never
stands in for a killing weapon. The Unknown weapon switch can hide this marker.
With reticles disabled, explicit weapon/category mappings and known weapon-name
text remain available. Ambiguous weapons retain a shared reticle
only when every matching weapon names the same sprite; conflicting reticles
never select one arbitrarily. Native textures retain transparency. Selected
sheets are temporary derivatives; the Extractor outlines are VRV's own generated art.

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

Destroyed Extractors use a hollow square: **yellow for normal**, **red for
upgraded**. The inherited native `GameObjectClass.provideNameN` marker
`VIRTUAL_CLASS_EXTRACTOR_Upgraded`, within `provideCount`, identifies the upgrade;
the shared baseName, health and price are not used to guess it. The chosen icon
is captured with the destruction row. Both 32x32 sprites are generated locally
with opaque borders and transparent centres, independent of weapon-reticle
settings, crosshair packs, actor name colours and the own-kill row border.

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
and victim columns separately from the exact visible name lengths and rounds
each row up to a bounded two-glyph pixel grid, so one native configuration still
covers every row; turn it Off for a fixed configured width. All values persist in the existing
version-one settings file and participate in page/all resets and Custom presets.

Content fitting reuses already indexed selected-reticle sheets and at most64
layout CFG variants per style/viewport limit. A steady row performs no repeated
texture decoding or mounting. Cached layouts restore the Killfeed resource
index if another cosmetic layer changed the active stream. Its retained indexes
are removed newest-to-oldest before the corresponding files at mission end.

**Cold start.** The selected Crosshairs sheets are decoded and tinted once per
pack/tint style as soon as an enabled feed runs at mission start, not when the
first combat row arrives; that row then only writes bytes that are prepared
already. Team colours are not texture inputs: a new team in the palette re-emits
the CFG alone and keeps every indexed sheet. `VRV.log` records both costs
(`Killfeed: prepared ... sheets`, `Killfeed: mounted ... files`), so a visible
hitch can be measured instead of guessed.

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
The icon list is capped at 256 entries. Advanced > Reload icons explicitly
reloads the catalog and clears rows whose old indices could become stale.

### Every kind has a picture (T-647)

A kind no registry line names finds its picture in this order, the same for any
mod: its ODF's `unitIcon`, then `icon_<baseName>`, then `icon_<odf>`, when the
game or a pack has that file (no Hadean or Cerberi ODF names one; their packs
have them all). Failing that, the DLL draws it from its mesh
(`src/shared/MeshIcon.h`): 64 x 64 sRGB with mips, from the front a little to
the side and above, its own textures, without the ground pad, effects, collision
shape and holograms, and lifted when a dark hull would vanish on a dark row. It
reads the player's installed files and writes to the mission's runtime session:
nothing of it is shipped. Of the 245 objects the game's recyclers can reach, 69
kinds are in the registry, 86 have a file and 90 (41 meshes: all buildings of the
four races, the VSR bombers) are drawn. A mesh this reader refuses (nodes with
per-vertex animation data: 187 of 847 installed, none of those 41) leaves the
generic building, and a line in `VRV.log`.

Kinds that look the same share one entry: a row holds a control per entry, so a
variant on one mesh or icon file adds nothing. That also is what keeps the list
short: with a copy for each `_vsr` variant the 192 of the first version ran out
in the bulk test, and ISDF, last in the alphabet, showed `?`.

So that a first kill does not stutter, a team's kind is met as it appears
(`MeetKind`, from AddObject): its picture is found or drawn then, about 15 ms a
mesh and 63 at most. The new configuration waits for an empty feed and one second
with no new kind (T-639); a kill of a kind it does not yet have rebuilds at once.
That rebuild takes 47 to 79 ms at the default 5 rows in the bulk test (0.6 to 1.2 MB
of configuration; 94 to 188 ms at 10 rows, one of 547 ms). A loaded game calls no
AddObject: its kinds wait for their first kill. Nor does a network game meet kinds,
whose feed shows only the local death.

What nothing killed shows the **Environment** picture, a mountain drawn in the
DLL pixel by pixel with no smoothing (`EnvironmentPicture`, T-662).

### What a kill is at its death (T-647)

All that dies with no pilot in it reaches the Killfeed through the native
destruction callback, and there the engine's building and craft flags are already
gone. It used to fall into "other", off by default: buildings and armed craft had
no row at all from that path, or a `?`. `hitmarker::KillTarget` decides from the
class string, which stays readable. Hitmarks keep `TargetOf`: a mark on a dead
craft stays "other".

The game also does not tell of every death: a building lost to a mortar's blast
goes with no callback at all and `GetWhoShotMe` 0 (the first target of the test
scenario, twice in a row). `AnnouncerHost PublishUnreported` hears of it in
DeleteObject, where it has no health left, and names who last hit it from the
record of the hits, at most 2 s old (`combat::NoteHit`, `combat::Attacker`):
**Tank, Mortar, Power**, not the Environment. The same record names the killer when
a death callback has none: a killer gone from the world before its victim's callback
is no killer to the engine. A later hit with no owner (lava) or healing takes the
witness away. An object removed with health left is no death.

A Gun Spire's row, stock and VSR variant, in play: **Gun Spire, its Arc Blast, Scout**
with the spire's own picture; a bomber's: **Bomber, bomber, Lung**. `weapon.bomber` is
named by the source's class, CLASS_BOMBER, never by an explosion: `xbmbxpl` is what a
Bomber-Mortar's shell and the bomb both explode with, and it names neither.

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
only the local player's confirmed human death or own accepted bailout. It hides
remote kill confirmations and hidden enemy events. For that observable local
death, the shared world-0 shot/ordnance/damage evidence supplies the killer
craft/name and weapon/reticle attribution, using the same unknown fallback
when evidence is ambiguous. Spectator rows are suppressed in a network game
regardless of preset. All Events cannot override this boundary. There is no new
replication, packet format or gameplay save data.

Global teammate/enemy kill coverage requires a trustworthy public-visibility
contract that this engine adapter does not yet provide; that global coverage is
an explicit out-of-scope boundary, not an attribution gap. No paired-client,
host-migration or full 5v5 verification is claimed.

## Validation and acceptance

`tools/Test-Killfeed.ps1` runs the real core and the complete production host
body against SDK/IFace boundaries in Debug and Release. It covers filters,
human/hull/snipe classification, bounded queues, source snapshots, late impacts,
ambiguity, name safety, viewport/safe-area placement, disabled-feature
independence, atomic settings, resets, previews and lifecycle. Local resource
checks validate all 47 registry references and DDS headers. Announcer,
Hitmarker/editor, native router, runtime cleanup and the canonical
`tools/Test-TacticalOrders.ps1` remain separate regression checks.

**Pending real-game acceptance:** enable Solo Testing, destroy enemy AI and
inspect actual names/icons, gun-tower classification, scale/fade and Satellite
switching; test save/load, ejection/sniping, delayed projectiles and another
mission. The supplied screenshot is evidence for Announcer settings and the
existing native icon style, not evidence of this Killfeed running. No synthetic
desktop input, foreground capture or automated live game action was used.
