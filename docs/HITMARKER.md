# Hitmarkers (T-551)

An optional X around the reticle for damage the local player deals, in three
classes the owner asked for: a hit (including shield damage), a heavy hit (more than 40 % of the
victim's hull in one attack) and a kill. Off until the player turns it on, in
Ctrl+. > Hitmarks (the main menu's Options has the same page).

## Hitmarker studio

In a mission, open **Ctrl+. > Hitmarks > Hitmarker studio >>**. Four
style sections (Geometry, Colours, Animation, Fade / motion) edit the selected profile. Use the
profile row's minus/plus buttons to select Shared, a category, or an
individual weapon. Categories cover every native hardpoint: Gun, Cannon,
Rocket, Mortar, Special, Shield, Hand and Pack, plus Other / unknown.
Individual weapons are collected from the player's equipped weapons and
retained saved profiles. Specific weapon > category > shared is the order
of overrides. Editing an inherited profile makes a copy of its effective
style; Inherit switches it back. Copy shared and Reset affect only the
selected profile. All changes save immediately; a failed write is reported.

Geometry controls size (25–300%), gap (0–128 physical pixels), stroke
(1–8 HUD units), independent Normal/Heavy/Kill arm lengths (1–64 units),
angle (0–90 degrees), and opacity (5–100%). Eight colours include White,
Amber, Red, Cyan, Green, Purple, Pink and Yellow. Animation offers Expand,
Pulse, Contract, Twist and Tip flutter, amplitude (0–12), speed (25–400%),
duration (25–500%), and movement on repeated hits. Tip flutter keeps inner
ends fixed and moves the tips. Repeated confirmations advance its phase
instead of freezing every shot at frame zero. Animation Off stays finite.

Fade / motion adds fade-in and fade-out (each 0-100% of the flash), Linear,
Ease out, Smooth step and Spring curves, one to three oscillations per
motion cycle, and the point along the arm where flutter starts (0-95%).
Fades work with stationary geometry too. Each repeated hit restarts its
opacity envelope while motion can keep advancing. Zero fade preserves the
old instant flash; the flash duration still controls its finite lifetime.
Overlapping fade ranges use the lower opacity rather than adding brightness.

Normal, Heavy and Kill preview buttons show an isolated sample beside the
controls. Preview series repeats at 80 ms intervals; press again to stop.
Up/Down select, Left/Right edit, Page Up/Down change sections, Backspace
returns to Hitmarks, and Ctrl+. closes. These reuse existing settings keys.

**Sound Normal**, **Sound Heavy** and **Sound Kill** independently edit each
sound's random pitch (50–200%), full-clip length (50–200%) and cutoff
(5–2000 ms). Each effect has its own On/Off and minimum/maximum. All default
to Off. A fixed range gives a fixed effect. The shared Sounds master and
volume still apply. Sound settings apply to that event's selected folder
pool, independently of weapon visual profiles. Reset page restores only
this sound; the explicit Reset ALL sound variations row affects all three.
Visual profile reset is hidden on sound pages.

Full-clip stretching preserves pitch using waveform-similarity overlap-add;
native pitch playback is compensated so pitch alone does not change the
requested full duration. Cutoff then caps that playback, with a 2 ms fade
at the cut. It never extends a shorter clip. Preview buttons and Preview
series play the selected sound on these pages when Sounds master is On.
The settings save immediately in `VRV-hitmark-sounds.txt` within the player
profile. Unsupported or corrupt settings leave variations Off.

Variations use a cosmetic RNG and eight sampled variants per clip/settings
combination, reused during a mission. Source clips remain untouched. Derived
PCM WAVs use the native runtime's owned stream; active sounds stop before
the stream and its files are released. Processing accepts PCM16 mono clips
up to eight seconds, with a 64 MiB / 2048-variant runtime budget. An
unsupported clip or unavailable derived sound is reported in the sound
page's status and log, without substituting another sound.

Extended settings live in the profile's versioned `VRV-hitmarkers.txt`.
Existing common size/gap/stroke/colour/animation keys remain in
`VRV-prefs.txt`, synchronized with the ordinary settings page and its main
menu copy. Old profiles need no conversion. Corrupt/unsupported extended
files fall back to common settings without replacing the file on load.

Weapon attribution uses `DAMAGE.source`'s ODF matched to catalogued equipped
weapons' `WeaponClass.ordName` and `wpnCategory`. Both fields follow
`WeaponClass.classLabel` inheritance, including FAF variants that omit a
local `wpnCategory`. The generic ODF helper still defaults to
`GameObjectClass` for existing craft callers. If the source is unavailable,
`PreOrdnanceHit` can supply the actual ordnance ODF for the same owner,
victim and simulation instant. That identity is consumed once and cleared
on turn boundaries, foreign/zero damage, handle removal and resets. It is
only a profile hint; measured HP loss is still required. The pending HP
interval and lethal interval retain that identity. It never substitutes the weapon
currently selected when a delayed projectile arrives. Shared ordnance with
multiple possible weapons uses their common category; differing categories
or an unavailable source without a matching callback use Other. The SDK
warns that PreOrdnanceHit does not cover every ordnance family. The local observation boundary still
has the coverage limitations described below.

## Where a mark's truth comes from

The engine has no post-damage event. Its only damage callback is the
pre-damage one (`SetPreDamageCallback`, `WantPreDamage` in
`src/strategy/VRVStrat.cpp` and `src/instant/InstantMission.cpp`), which runs
*before* armour and shields are applied and does not see every family of
damage. A hit there is therefore not proof of lost hull, and the DLL does not
treat it as one:

1. `PreDamage` (world 0 only) notes the victim, the hull it has at that moment
   and the damage the engine is about to apply.
2. The next `PreDamage` for that victim closes the preceding interval with
   the new callback's pre-damage HP. At the next turn `HitmarkerHost::Turn`
   measures the last outstanding interval against the current hull.
   `effective = hull before that callback - hull at the next boundary`. A mark needs
   `effective > 0`; a repair, a shield or armour that took everything, or a
   hit that did not connect shows nothing.
3. `ObjectKilled` (the engine's own killer, world 0) replaces an outstanding
   interval with a kill only for the local killer. Another killer cancels the
   outstanding interval. A kill is never shown as a hit as well.
4. `Classify` (`src/shared/Hitmarker.h`): a kill; else `effective * 100 >
   maxHull * 40` is heavy, exactly 40 % is a normal hit; else a normal hit.

Shield absorption is confirmed synchronously by VRV's `ShieldDamage`:
the difference between its input and returned hull damage is the actual
shield depletion. A positive finite loss produces Normal even with no hull
loss. Both mission families report it after applying shield rules and keep
the same local-player, hostile-target, category, master and network filters.
Shield damage retains the damaging weapon profile and coalesces with hull
damage in the same turn. Measured Heavy and confirmed Kill retain priority;
shield absorption alone never produces either. Disabled shields, scripted
shield bypass, invulnerability and unchanged shields produce no shield mark.

Public185 skips `ObjectKilled` for craft without a pilot, including Builders
and Service units. The reviewed native Craft destruction observer covers
that branch in world 0, for destruction only; ejection and sniping retain
their existing callbacks. It reads the native killer from the still-valid
Craft directly. The public `GetWhoShotMe(handle)` cannot resolve that craft
after destruction and would discard its killer. Unknown and foreign killers
remain uncredited; disappearing hulls do not imply a local kill.

At that destruction boundary a Service truck can already report that it is no
longer a craft while its object class is still readable. The target category
therefore matches `CLASS_SERVICE`/`CLASS_SERVICEH` (and the other support
classes) before the craft fallback, so the death lands under **Service
targets** and the Service switch, never under Other.

Every callback for a tracked victim closes the preceding interval, including
foreign attacks, healing and zero-damage attacks. Raw damage values never
apportion HP loss. Two 25% shots remain normal; a 50% shot followed by a 1%
shot remains heavy. Each splash victim has a separate measurement. The best
class of the turn is presented once; this is presentation coalescing, not a
claim that callbacks share one attack identity. Normal sounds are throttled
to one per 60 ms.

The tracker holds at most 32 outstanding victims; overflow drops new
intervals. Add/delete callbacks invalidate a handle before reuse. Load and
disabling the option clear pending evidence and presentation. A vanished
victim without a confirmed local kill produces no mark.

This remains a callback-boundary approximation, not a verified native
post-damage hook. Unobserved health changes inside an interval, reentrant
damage callbacks, delayed shooter changes, and aggregation of several
callbacks into one projectile/action remain unverified. Missing callback
families have no damage feedback. Full event provenance and multiplayer
acceptance remain incomplete; do not treat these tests as runtime proof.

## Attribution and fair play

A mark is shown only for the local player's own craft or person
(`GetPlayerHandle(GetLocalPlayerTeamNumber())` or `IsPlayer(own)` of the same
team) and only against a hostile victim. Friendly damage, self damage,
environmental damage and AI attacks are not marked.

**Marks stay off in a network game** (`IsNetworkOn()`), whatever the client
toggle says: a mark would confirm damage the player cannot see — an enemy
behind a hill, a hit past the fog. Local Instant Action and local MPI (not
networked) keep them. The suppression is logged once per mission. This is the
conservative policy the handoff requires until paired-client evidence exists;
network marks are unverified.

## Drawing

`Files` (`Hitmarker.h`) writes one cfg and 24 DDS (eight per class), or
192 DDS with fades (eight motion frames and eight alpha levels per class), into the
mission's runtime projection (`WorkshopBootstrap`), and a later generation
into a stream of its own when the player changes a size, a gap, a stroke or a
colour (`MountHitmarkerFiles`, as the target bars follow their view).

* The window is a `STATIC` with absolute `LEFT/TOP` geometry. The public185
  main-reticle renderer supplies its rounded physical screen coordinates at
  RVA `0x1b11f6`; the adapter moves only `|VrvHitmark...` controls using the
  reviewed native position method. It follows the moving reticle each draw,
  including when the same hit frame remains visible. Missing, stale (>150 ms),
  behind-camera or unavailable reticles hide the mark.
* A frame control a class (`N0..N7`, `H0..H7`, `K0..K7`; up to 63 with fades), each as
  big as the box, `Image("<frame>.tga")`.
* Textures are DX10 `R8G8B8A8_UNORM_SRGB` at exactly the control's pixels, so
  the game draws one texel to a pixel (nearest) and the colours are the ones
  chosen — UNORM data the engine would lift as a 2.2 gamma (T-508).
  Extreme combinations cap the raster at 1024 pixels per side (256 with
  fade palettes) and stretch
  to the requested control size, bounding memory while retaining geometry.
* The X's arms start at the reticle's half-width plus the gap and run a
  separately configurable arm length per class. A HUD unit is `hudScale`
  pixels (`launch.ini`); one unit is 2 physical pixels at HUD scale 2.0.
* The box is an even number of units: whole pixels at every scale of the
  Options (0.5 steps). The reticle's half comes from the crosshair size
  (`CrosshairSize.h`, 32 units at 100 %); an unknown size falls back to 100 %.
* All frames are hidden when the files are mounted; a mark activates one, and
  the window hides when it is over. Marks hide with the Esc menu
  (`options.entered`), and no mark is drawn in satellite view or while the
  window's cfg is missing.
* Parent activation is followed by hiding every child before the selected
  frame is activated. A red kill frame cannot remain behind a normal mark.
  Texture names contain both generation and style content identity, so
  changes remain visible across stream replacement and mission restarts.
* Only the currently presented style is rasterized. Switching to another
  weapon style rebuilds that small frame set; inherited styles share it.

## Save/load and delayed kills

Loading either Strategy or Instant restarts the local hitmarker host from
the current profile. It reinstalls the render callback, clears transient
hits/previews and creates a fresh control generation on the next UI/hit tick.
Finding `vrv_hitmark.cfg` in the file system is not evidence that its native
controls survived loading. No hitmarker state is added to the save format.

ObjectKilled can arrive at the end of the destruction sequence, after
IsAround has become false and the HP interval has already closed. Its
engine-confirmed local killer and hostile victim metadata still authorize
the Kill presentation. IsAround no longer suppresses that callback.
ObjectSniped also produces a Kill mark. AI death messages are subscribed on
fresh mission setup as well as restored games.

## Settings and sounds

Keys in `VRV-prefs.txt` (the Ctrl+. page, `GamePrefs.h` page 5):

| key | default | meaning |
|---|---|---|
| `hit.enabled` | 0 | off until turned on |
| `hit.size` | 100 | arms, 25–300 %; gap remains independent |
| `hit.gap` | 4 | pixels between the reticle and the arms |
| `hit.stroke` | 1 | HUD units, 1–8 |
| `hit.colour.normal` / `.heavy` / `.kill` | 0 / 1 / 2 | eight colours, listed above |
| `hit.animate` | 1 | frame steps; off shows one short flash |
| `hit.sounds` | 0 | event sounds off |
| `hit.volume` | 70 | % of the class's loudness |
| `hit.targets.combat` | 1 | combat craft, including scouts, tanks and mobile turrets |
| `hit.targets.service` | 1 | scavengers, service/constructor vehicles, mobile recyclers, comm vehicles and tugs |
| `hit.targets.pilots` | 1 | people and pilots |
| `hit.targets.buildings` | 1 | buildings, including deployed structures and fixed defenses |
| `hit.targets.extractor` | 1 | the Scion Extractor (`CLASS_EXTRACTOR`), apart from buildings and other units |
| `hit.targets.other` | 1 | other eligible damageable objects |
| `hit.preview` | 0 | page only: Off / Normal / Heavy / Kill |

`hit.preview` is not kept: a normal, heavy or kill preview shows the mark
(and its sound) at once, even while the marks are off, and writes nothing.
Animation Off means a stationary first frame for the same short lifetime,
without outward expansion. It still expires; it is never a permanent X.
Category switches apply to both visual and sound feedback. Changing one
clears pending evidence and the current flash; previews remain independent.

Sounds are the event ids `hit_mark`, `hit_crit`, `hit_kill`, looked up as
`hit_mark.wav`, `hit_crit.wav`, `hit_kill.wav` in the game's files, played as
2D sounds through `StartAudio2D`. The local launcher first prepares the user's `sound/hitmark/hit_mark`,
`hit_crit` and `hit_kill` folders. Each event selects a random admitted clip
from its matching folder, avoiding immediate repeats, at its actual sample
rate (the current user clips are 11025 Hz). The first clip keeps the exact
`hit_mark.wav`, `hit_crit.wav`, `hit_kill.wav` cache names. Root-level loose
files are not mixed into these events. Originals stay unchanged.

Without local clips VRV ships its own three (made by
`tools/New-HitmarkerSounds.py`, no third-party audio); a missing file leaves
the event silent and logs once, and nothing else is played in its place.

## Tests

* `tools/Test-Hitmarker.ps1` — `tools/tests/HitmarkerTests.cpp`, pure code:
  classification, category policy, priority, finite static/animated timelines,
  geometry and DDS; plus extracted production host observation and drawing
  bodies, at /W4 /WX in Debug and Release. Tests include actual ODF inheritance,
  FAF Rocket/individual overrides, source-less impact fallback and its stale,
  foreign and reused-handle rejection, fade alpha/geometry/lifetime, old
  profile compatibility and cache identity. The FAF regression fails on the
  source before the inheritance fix.
* `tools/Test-EngineEvents.ps1` — actual x86 event trampoline, renderer stack,
  reticle validity/freshness and reviewed native control-position machine code.
* `tools/Test-GamePrefs.ps1` — the page's layout, its persistence and the main
  menu's copy, from the same tables.
* `build.cmd native Strategy02 Instant` — the Workshop DLLs.

Not verified in game yet: the mark's exact placement on the reticle, its
pixel weight at 1.0–5.0 and light to read, and the sounds' loudness need the
owner's playtest (the handoff forbids synthetic desktop input, so no automated
in-game run was made).

Every studio section has **Reset page to defaults** and **Reset profile to
defaults** buttons. Page reset changes only the current Geometry, Colours,
Animation or Fade/motion section of the selected shared/category/weapon
profile. Profile reset changes all style sections of that selected profile.
Other weapon/category overrides remain intact. Both actions save immediately;
the same actions remain available as selectable rows for keyboard navigation.
