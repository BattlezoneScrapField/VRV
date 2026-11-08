# Local combat announcer (public 2.0.185)

The announcer starts **ON**, independently of Hitmarks: a human losing a craft
counts as a death, AI units count as targets, human-team AI and empty craft too,
combat and service craft but not pilots, volume 75, and Combo 10+ repeats at most
every 5 minutes (T-670: the owner's saved Custom preset). A saved `settings.txt` wins.
No voice pack is distributed: without local voices it stays silent. In a Strategy or
Instant Action mission, open **Ctrl+. > Hitmarks > Announcer >>**. From the
last Hitmarks setting, Down twice then Enter also opens it (Hitmarker studio
is the first link). Its seven sections
support mouse buttons, Up/Down, Left/Right, Enter and Page Up/Down. Back
returns to Hitmarks; Ctrl+. closes. The original six settings pages remain.

For a first solo trial, General > Preset selects **1 (Solo Testing)**;
**Load chosen preset** applies it. Then enable Master: a template starts OFF. A preset load is an
explicit operation; changing sections never loads a preset. Template loads
keep selected voices and start OFF. **0 Competitive**, **1 Solo Testing**,
**2 Chaos**, **3 Custom** are separate choices; Save Custom stores a snapshot
without rewriting the templates. Restore Defaults restores the default setup, Master ON.

The feature currently runs through the Strategy02 and Instant adapters,
including the native Commander IA wrapper and Strategy multiplayer. The
separate Deathmatch, StratCTF and legacy MPInstant DLLs have no announcer
adapter or Ctrl+. announcer UI. Do not infer support from their build passing.

## Local voices

The supplied `sound/amx_ultrakill/ultrakill_sound` directory stays unchanged
and ignored by Git. No voice pack is distributed. Attribution and permission
for redistribution are unknown. Local derived voices and the source folder
are explicitly rejected by the publication check.

The local launchers refresh both source collections before starting the game.
`vrv_latest_start.bat` prepares the normal `VRV` profile, and
`vrv_latest_new_user.bat` (through `Start-VrvNewUser.ps1`) prepares the
reusable `VRVNewUser` profile. The cache is per profile and is never part of
the Workshop item: without it the Announcer panel reports `0 valid files` and
stays silent. Put clips under `sound/hitmark/hit_mark`, `hit_crit`,
`hit_kill`, or the existing announcer event folders. Files in the hitmark
root are ignored. Originals stay untouched. A profile PCM cache is prepared
automatically; the first folder activation preserves volume, Master and
filters while switching event sound selections to folder pools. Later
refreshes retain individual sound selections made in the UI.

For an explicit refresh from the repository:

```powershell
./tools/Prepare-LocalCombatSounds.ps1                 # normal VRV profile
./tools/Prepare-LocalCombatSounds.ps1 -Profile VRVNewUser
```

Every admitted clip in a folder participates in a local random pool, with no
immediate repeat when another clip is available. Selection uses an independent
cosmetic random generator, never simulation RNG. Filename meaning cannot
override the enclosing folder: `2_doublekill/multikill.wav` is a Double clip.
Sound selection can use a whole folder (`@2_doublekill`) or one cache WAV.

| Source folder | Event |
|---|---|
| `1_firstblood` | First Blood |
| `2_doublekill`, `3_triplekill`, `4_quadrakill`, `5_pentakill` | Double, Triple, four and five kills in the multi window |
| `combo_3+` through `combo_10+` | The eight spree tiers: 10, 20, 30, 40, 50, 60, 75 and 90+ kills |
| `sniped` | Confirmed snipe |
| `teamkiller` | Teamkiller (On by default) |
| `WIN`, `LOSE` | Verified mission victory/defeat |
| `humiliation` (optional) | Humiliation; without this folder it plays the `LOSE` voice |
| `ACE` | Every known opposing human ship eliminated by the local player during this ship life |
| `leaved_solo` | Local human has the only remaining allied human ship |

Folder setup enables **Human kills count ships**. Human vehicle destruction
then advances multi/spree, and an ejected pilot does not count again. Turn
that setting off to retain the older pilot-death interpretation. ACE and
Last player alive always use confirmed human ship destruction, independently
of those counters. Pilots do not restore a ship; taking a new craft does.
AI teammates never satisfy the human roster. ACE resets on a new own ship.
In Events > Last player alive, **Minimum humans in team** defaults to **3**
and can be set to 4 (range 2-15); smaller teams cannot trigger the line.
Registered player identity and actual ship-loss callbacks are required.
A disconnect clears the roster rather than pretending someone died.

Kills made **with mines, a bomber or gun towers** join the human owner's
existing multi/spree series by default. They are killing methods, not new
target categories. Advanced > **Mines / bomber / tower owner series** controls
this policy. Mines require an observed native owner link; bomber and tower
kills use the human commanding their team. Other AI units keep their separate
source policy. The original engine killer remains available to Killfeed for
the source picture; game scores and damage are unchanged.

Ownership witnesses survive leaving the mine-laying craft. The bounded pending
list retries native ownership after AddObject, which can run before owner
initialization. Removal, handle reuse, disconnect and session/load/reset clear
the relevant witnesses. Ownerless/ambiguous mines are not assigned to a player
just because their team matches. Self kills, friendly victims, duplicate death
callbacks and existing target/source filters cannot earn a positive tier.

Win/Lose are wired to Instant objectives and Strategy base/team, capture and
kill-limit outcomes with a known winner. Time-limit/no-base draws do not
invent a winning team. Paired live multiplayer remains unverified.

PCM WAV input uses the Python standard library; MP3 input additionally needs
existing `ffmpeg` and `ffprobe` on PATH. Missing decoders and corrupt files
are recorded per file. No download or installation is performed.

`manifest.json` records each source hash, format, channels, duration, peak,
RMS, category hint, decoder provenance, derived hash and unknown licensing.
`catalog.txt` gives cache names their source-relative labels in the UI.
`mapping.txt` seeds event voices on the first configuration; repeated preparation
preserves edits. Filename hints are suggestions, not proofs of what a recording
says. Sounds selects any admitted local file, including none, and previews it.

Preparation reuses an existing cache only when its source hash, derived hash,
PCM header and conversion version agree. Unchanged voices need no decoder
and retain their file timestamps. Corrupt cache files are rebuilt; `--rebuild`
explicitly rebuilds everything. `suggested-mapping.txt` is regenerated from
filename and folder hints while `mapping.txt` keeps user edits. Sounds >
Fill empty event mappings takes the user's mapping first and fills remaining
empty events from suggestions, retaining every existing selected sound.

Derived files are PCM16 mono, averaged without gain normalization, with rate
and frame count preserved. Complete channel cancellation is rejected.
Playback uses the existing public185 2D effects adapter, pan zero, actual
sample rate, and master volume multiplied by event volume. Only this
feature's audio handles are stopped. Betty, Doppler, jet, hitmarker and
explosion settings are untouched. Ducking and fades are not implemented.

Use Sounds > Rescan after updating the local cache. Cache scanning and native
directory indexing happen on explicit opening/rescan or an enabled mission
start. Missing, stereo, truncated or unsupported cache files stay silent.
There is no filesystem scan in the playback loop.

## Events, identity and filters

Real world-0 ObjectKilled/ObjectSniped callbacks enter the game adapter.
On public185, the native Craft destruction boundary additionally supplies
confirmed deaths of unpiloted vehicles such as Service Trucks, which the
engine excludes from ObjectKilled. Ejection and sniping do not enter this
additional branch. These events use the same target filters and counter.
The engine supplies the killer; no last-shooter guess, raw damage estimate,
score change, simulation RNG or custom network message is used. Capture runs
before mission scoring and respawn can change handles or ownership.

With Human kills count ships off, a human-controlled ordinary vehicle loss
is excluded: the pilot may eject. A human person death or an explicit snipe
is eligible. Folder mode opts into human ship losses instead. IsPlayer distinguishes
the actual controller from team-owned AI or an empty craft. Remote humans
need a real AddPlayer DPID/team registration; unknown late-join identity fails
closed. Local and remote identity domains differ. Remote registration epochs
survive vehicle changes and change on disconnect/rejoin. No full 5v5 identity
or callback-delivery verdict has yet been obtained in live play.

The conservative Competitive preset hears the local human's confirmed enemy
human deaths. Solo additionally allows enemy AI combat units and pilots.
Combat, service, pilots, buildings, extractors and other are independent
unit-target switches, sharing Hitmarks' classification helper. The Extractor
(Scion `CLASS_EXTRACTOR` scrap maker) has a switch of its own: with Building
targets off it no longer counts under another category. Human deaths have
their own switch. Every row of the panel shows a one-line explanation on the
Help line as it is picked. Other humans, AI, human-team AI, friendly/enemy sources and
human-team AI/empty targets are independently configurable. Human-team AI
uses its own object lifetime; it never becomes its owner's player kill.
Invalid team/relationship evidence cannot qualify an enemy kill.

Enemy healing trucks (`CLASS_SERVICE` / `CLASS_SERVICEH`) use **Service targets**;
their repair weapon does not disqualify them. **Master**, **AI / unit targets**
and **Service targets** must all be On. An enemy medic on a human player's team
also follows General > **Human-team AI / empty targets**. The Targets detail
line exposes the master and team-target gates, and an ignored local kill names
the specific disabled target filter. Reset all restores Master On and the
default targets. A counted kill only speaks when it reaches an
enabled event threshold; the Counted multi/spree status distinguishes these.

Vehicle-to-pilot ejection itself does not reset a spree. A real human death
does, by default, including deaths caused by filtered sources or the
environment. Save/load, match start, disconnect and explicit reset clear
cosmetic evidence. Filters clear incompatible evidence. Volume, sound and
rule edits clear queued voices while retaining real counters. Unknown or
reused object handles cannot inherit an earlier object's AI identity.

The events form three systems (T-649), and the Events page picks the group
first (**Event group**), then an event inside it:

1. **Multi-kill**: Double, Triple, Quadra and Penta Kill, 2 to 5 kills inside
   the multi window.
2. **Spree**: eight tiers of kills without dying, 10 (the `combo 3+` voice),
   20, 30, 40, 50, 60, 75 and 90+ (`combo 10+`, which repeats).
3. **Special**: First Blood, Sniped, Humiliation, Last player alive (only),
   Ace, Shutdown, Revenge, Domination, Teamkiller, Suicide, Player Death,
   Victory and Defeat. Teamkiller and Suicide are On by default; Player Death
   is Off.

Monster Kill and the separate Killing Spree, Rampage, Unstoppable, Monster
Spree and Godlike events are gone: they repeated the spree tiers. Their keys
in an old settings file are ignored. Settings are saved as `VRV-ANNOUNCER 3`;
a version 1 file still loads, and its values still at the old defaults move
to the new ones (spree tiers 3..10 to 10..90, Shutdown 3 to 10, Teamkiller
and Suicide On); a value the player changed stays. In a version 1 or 2 file a
key it does not hold reads as the old default, and a Combo 10+ repeat gap of 30
(the old default) or 120 s (the old maximum) moves to 300; the row now goes to 600.
Every row with a number has **-100 -50 -10 -5 - + +5 +10 +50 +100** buttons (the
same in the Killfeed settings): the single - and + use the row's own step, one on a
count, the eight others add their amount in the number's units, kept inside its range.
**Humiliation** (on by default, priority 90) speaks when the local player's
craft or pilot is lost to an opposing human player (their mines and gun
towers count when the owner series is On) or to no attacker at all: lava
and other map damage, the Killfeed's "Environment" rule. Losses to AI units,
allies, the player's own weapons and bailing out are not Humiliation; a lost
match is the separate Defeat (`lose`) event. It does not depend on Human
kills count ships (at the death callback the engine no longer reports a
dying hull as a craft). One incident speaks once: a hull burnt in lava and
its pilot dying in it within 8 seconds give one line, and Clear queue on
death does not cut it off. It replaces a same-instant Death line and uses the
Defeat voice (`LOSE/humiliation.wav`) until another sound is chosen.
Teamkills and suicides never
earn positive kill tiers. First Blood is consumed by an earlier observed
qualifying match kill even when this listener filters its source.
Shutdown uses the victim's spree before death reset (default: a spree of 10 or more). Revenge and domination
use verified actor pairs. Last player alive has its separate human-ship roster above. A snipe means
the native ObjectSniped callback; it does not infer head location from damage.
Each confirmed snipe keeps its own line: an earlier queued snipe cannot absorb
it, the identical-line gap does not silence it, and it waits in the queue
instead of expiring while other voices play. Assists remain unavailable.

Multi-kill timing defaults to three seconds since the preceding qualifying
kill, inclusive at the boundary; an alternative anchors to the first kill.
The range is 0.5–15 seconds. Every actor has separate counters. Spree means
qualifying kills without death, with no default idle expiry. Event thresholds,
repeat behavior, delays, priorities, cooldowns and volumes are editable.
Combo 10+ is the exception: it repeats on every later qualifying kill, never
sooner than thirty seconds after its previous start, so fast kills cannot
stockpile duplicate lines. First Blood, Double, Triple, Quadra and Penta are
spoken in that order before spree and combo announcements, even while a voice
is still playing.
Optional idle/team/death resets are in Advanced. Display text can be edited
in the versioned file and loaded explicitly from Testing.

## Arbitration and testing

Voices default to a two-second global gap, no overlap, five-second source-event
expiry and a maximum queue of sixteen. Queue, Interrupt, Replace and Drop are
selectable. Kill milestones keep their achievement order and do not expire
while an earlier voice finishes; other events coalesce by priority, and
Shutdown outranks them. Event cooldowns and identical-repeat gaps are separate.
Counter timestamps never come from delayed playback. Overlap is opt-in and
audio handles remain bounded at eight. Queue capacity is bounded at 32;
actor states at 256, pair states at 1024 and recent kill deduplication at 512.
These are bounded cosmetic histories, not a complete match replay database.

Unmapped or unavailable voices are rejected before tier coalescing, so a
missing higher tier cannot remove a playable lower one. Missing voices and
failed SDK playback never consume audio spacing or event cooldowns. A failed
start is reported without retaining a fake handle. Actual playing priorities
are shared across preview/game queues; a lower-priority event cannot interrupt
a higher-priority preview by using an empty queue's priority history.
Counters stay independent of all output failures. Text-only output keeps its
own scheduling; unavailable audio can still show the configured HUD text.

Testing > Simulate uses an independent tracker and queue. Preview auditions
an event even with Master/event enable off. Arbitration previews competing
priorities. None changes gameplay, scores, network state or real counters.
Reset stops owned voices and clears counters/queues. Trace emits at most 200
decision/playback lines per session/reset, including acceptance reason,
classification, counters, priority, policy and queue depth.

`Announcer/settings.txt` starts with `VRV-ANNOUNCER 3`. Parsing is transactional;
invalid or unsupported versions retain the current settings (mission startup
falls back to OFF). Writes use a temporary file and atomic replacement.
Custom uses the same schema. `mapping.txt` is a first-run seed; after settings
exist, use Sounds or edit each `event.sound` then Testing > Reload.

Run `tools/Test-Announcer.ps1` for actual core, extracted production adapter,
PCM admission, UI geometry and conversion tests in Debug and Release.
The canonical suite includes it. Native DLL builds are a separate check.

Live IA playback, native file-system remount behavior, UI appearance, actual
ejection/snipe sequences, paired multiplayer, host migration and full 5v5 are
**unverified**. There is no safe configured unattended game runner here;
physical desktop input and foreground game launches were not used. Recent
callback deduplication and DPID fixtures do not prove authoritative network
delivery or every engine destruction order. Owner acceptance remains open.

Combat-only solo profiles use **First Blood uses enabled sources**. The first
eligible player kill can speak even after excluded AI armies have fought.
Version-1 profiles with AI targets On and human targets Off adopt this setting
when the key is absent. Competitive profiles retain match-global First Blood;
the General switch selects either policy explicitly.

A kill counts however the game told of it: a building lost to a blast, with no death
callback, is counted once like any other, for whoever last hit it within 2 s. A dead
craft's flags are gone by its death callback, its class string is not, so the **Building**
and **Service** switches go by class: until T-610 every such kill was "other" and only an
armed craft was counted. With **AI sources** on, a bomber's kill speaks for the bomber, or
for the human of its team under the owner series.

**Armed targets also count as combat** admits armed support and gun towers
under Combat targets even when their structural class is Off. Admission needs
an equipped offensive GUN/CANN/ROCK/MORT/HAND category. Shield, repair-pack and
unknown special devices do not prove an ability to retaliate. AI pilots retain
their own switch; unarmed buildings and service craft stay excluded. Disable
the option to use structural classes alone. This does not change kill scoring.

Local human source controls the player's own kills independently of Other
friendly sources and Enemy sources. Those two switches describe attackers,
not victims. The status line now reports counted multi/spree values or the
filter that excluded a local event; a counted kill need not reach a voice tier.

Every section has **Reset page to defaults** and **Reset all to defaults**.
Page reset keeps the other pages. On Events it resets the selected event's
thresholds and scheduling; its chosen sound, text and volume belong to Sounds
and remain intact. Sounds resets only that selected event's mapping/volume/text
from the local default mapping. Global reset restores all defaults with Master
ON. Source audio and the saved Custom preset file are not deleted.
