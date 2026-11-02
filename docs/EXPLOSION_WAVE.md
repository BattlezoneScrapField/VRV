# The explosion's sound wave (T-491)

The owner remembers BZ2 explosions as a wave of sound that came at the player
from the explosion's side ("Doppler effect", reference clip
`9026-9312.mp4`, titled "Explosion Doppler Effect (1.2)"), and the community
saying that 1.3 broke it. This page records what the engines did and do, and
what VRV adds.

## BZ2 1.0 to 1.3: DirectSound 3D

The 1.3 `bzone.exe` (2011, UEP install) plays through DirectSound 8 with a 3D
listener: its strings include `Audio: DirectSound8 setup complete`,
` - 3D Audio is OFF because DirectSound3DListener unavailable`,
` -- AUTO-DISABLING 3D Audio, as soundcard can't handle!`,
`options.audio.audioUse3D`, `options.audio.audioUseEAX` and
`options.audio.audioloc3d`; GBD's command line notes still list `/audioloc`
(hardware or software buffers) and `/nods3d` (2D sound only). On the sound
cards of 1999 to 2006 a DirectSound 3D buffer was mixed by the card (A3D,
EAX, Sensaura): head-related filtering put a sound on its side, and DirectSound
applied a Doppler factor from the buffer's and the listener's velocities.
Windows Vista removed hardware DirectSound; 3D buffers are mixed in software
since, without the card's filtering. That is the "1.3 broke it" the owner
quotes: the code stayed, the hardware path under it went away.

The 1.2 clip (9.6 s, 48 kHz stereo) shows what that sounded like: the
explosion of a tank on the left is 4 to 6 dB louder on the left channel for
a second, a notch near 5 to 6 kHz sweeps through the noise (the filtering of
a moving source), and falling tones follow the explosion (a moving source
passing, Doppler). No travel delay can be measured in a clip that short.

## BZCC 2.0.185: XAudio2 and X3DAudio

`battlezone2.exe` contains a native XAudio2/X3DAudio path. Its imports and
voice-creation code do not establish that a running game uses spatial voices:
T-518 measured a ready backend with `options.audio.channels3D` at zero, leaving
all sounds in the DirectSound 2D path without native Doppler. The
[moving-source restoration](CLASSIC_AUDIO.md) enables native spatial allocation
for such profiles. `bz2r_res/config/GamePrefs.ini` documents these parameters:

| key | value | note in the file |
|---|---|---|
| `explosionMaxDist` | 225.0 | "must be between 2.0f and 250.0f" |
| `CurveDistanceScaler` | 220.0 | "the max range at which 3D audio is hearable" |
| `DopplerScaler` | 1.1 | "adjustable only in private testing builds" |
| `UseListenerCone` | false | |

The Esc menu's "3D Sound (if supported)" switch is commented out
(`config/escape/bzescape_sound.cfg`). An explosion's sound starts the moment
it happens, with no travel time. In the measured zero-spatial-channel route,
past about 225 m it is silent: a tank blowing up 450 m away makes no sound at
all. Native spatial allocation has its own attenuation curve; the wave's
additional distance bands below remain unchanged.

## What VRV does

`src/shared/ExplosionWave.h` (the arithmetic) and `ClassicWrecks.cpp` (the
sounds). A craft's death (`ObjectKilled`), a destroyed building's removal and
a classic wreck's end (`DeleteObject`) send out a front at 343 m/s from where
it happened, with the dead object's velocity. Nothing else does: the game
calls `ObjectKilled` for scrap picked up too, and in the first package smoke
run every wave of a PLAY NOW minute came from scrap (`npscrx`, T-517).
`IsCraftButNotPerson || IsBuilding` did not stop it (the next smoke run had
six scrap waves), so VRV goes by `GetObjInfo(Get_EntityType)`: `CLASS_ID_CRAFT`,
`_VEHICLE`, `_STRUCT` and `_BUILDING` blow up, a classic wreck by its ODF
name, the rest is logged once per kind (`Wreck: npscrx makes no explosion
wave: CLASS_ID_SCRAP`). Each turn the front's radius is
compared with the camera's distance, so a camera flying at the explosion
meets it sooner. When it arrives:

- nearer than 40 m: nothing (the explosion's own sound is enough);
- 40 to 225 m: the pressure wave `vrv_blast_wave1/2.wav` after the game's own
  sound, volume 0.32 to 0.12;
- 225 to 1400 m: the rumble `vrv_far_boom1/2.wav`, where the game plays
  nothing, volume 0.35 to 0.05, deeper the farther.

It is panned to the explosion's side and pitched by the Doppler factor
`(c + listener speed toward it) / (c - source speed toward the listener)`,
and while it plays `SetPan` and `SetRate` keep it on its side and pitch as the
camera turns and moves. Sound only, on each machine for its own camera: no
game state, no random numbers, nothing saved (lockstep safe).

Two SDK facts this needed: `GetPosition` gives (0, 0, 0) for an object in
`ObjectKilled` and `DeleteObject` (the first in-game run had every wave at the
map's origin, the rumble before T-491 too), `GetPosition2` does not; and
`SetRate` takes 0 to 44100, so the pressure wave is recorded a quarter higher
and played at 35280, leaving room for a source coming closer
(`tools/New-DistantBoom.py`).

## Classic destruction passage (T-519, T-525)

The requested `ordin_a.wav` plays when a craft is destroyed (its first
explosion, not its subsequent wreck; destroyed buildings retain `vrv_blast_wave`,
T-520/T-522), including nearer than 40 m. It uses the installed sound resource;
the original game recording is not copied into VRV's source or package.
The supplied reference is mono 8-bit PCM at 11025 Hz, 1.670 seconds long;
BZCC installs the same sound as 16-bit 44100 Hz (`weapons\isdf\cannons\gatstab\ORDIN_A.wav`,
the shot sound of the AT/PL stabbers and Guard Cannon). Played as it is, a 44.1 kHz file has
no room above it under `SetRate`'s 44100, so at every mission start the runtime
projection (`WorkshopBootstrap.cpp`, `PassageWav`) makes `vrv_classic_pass.wav` plus 24
playback aliases (`vrv_classic_pass_0.wav` .. `23`) from the installed file: 16-bit mono at
22050 Hz with a 64-frame raised-cosine attack and 22% raised-cosine tail fade baked into
the PCM, so overlapping explosions allocate distinct XAudio2 voices and stack concurrently
without voice stealing or clicks. Without the projection (an older local install) no cue
plays and VRV.log says so once. The existing pressure and distant rumble layers above remain
independent.

The cue waits for the same 343 m/s front. Each explosion derives a deterministic local
`PassageSignature` (base pitch `0.68..0.83`, sinusoidal wah-wah rate `20..36 rad/s`,
depth `0.08..0.125`, phase and drift) from its local wave ordinal, world coordinates and
emission timestamp without touching lockstep RNG. On arrival, an audible packet starts
60 m toward the explosion, offset 25 m from the listener, and passes at 120 m/s. VRV
calculates its changing position and radial velocity relative to the camera, multiplies
base pitch by the Doppler shift and unclipped two-harmonic wah-wah modulation (clamped only
to `[4000, 44100]` Hz so recession never clips the bottom half of the oscillation), steers
its pan as the camera turns, and applies a raised-cosine `PassageFade` across both passage
age (`1.20..2.15 s`) and sample consumption (`68..98%` of `GetAudioFileDuration`), calling
`StopAudio` once faded to zero. A stationary listener therefore hears a distinct
faster/higher attack followed by a warbling slower/lower tail that fades out cleanly.
This is an authored passing-wave rendition: a stationary explosion by itself
does not change its emitted frequency merely because its sound travels.

The SDK's categorized playback buffer carries this spatial controller;
it is updated with position-derived pan, frequency and volume, rather than
left as a fixed stereo sound. It creates no game object, network state or
saved state. Reload stops both audio layers before discarding their handles.
Scrap, people, live removals and visual worlds retain the T-517 exclusions.

`tools/Test-ClassicWrecks.ps1` executes arrival, high-to-low passage and unclipped wah-wah
oscillation at a stationary camera, per-explosion pitch/wah uniqueness with zero RNG calls,
smooth fade-out and voice release, 8-way concurrent polyphonic alias stacking, world-space
panning, near deaths, reload cleanup and exclusions. `VRV_SCENARIO=blast` in test builds exercises actual
deaths at near and far distances and retains the installed reference only in
the private evidence directory. The normal release contains no test scenario.

## Evidence

`tools/Test-ClassicWrecks.ps1` runs the production code with a moving camera:
arrival at the speed of sound, side, Doppler up for a source coming closer,
the pan following a camera turned round, a camera flying at the explosion
meeting the front at 0.87 s instead of 1 s, buildings, pilots and visual
worlds.

In the game (30.10.2026, `build.cmd test`, `VRV_SCENARIO=wave`, PLAY NOW;
harness and run in `.saipen/evidence/T-491`), VRV.log:

| kill | distance | heard after (front due) | band, side | Doppler |
|---|---|---|---|---|
| tank on the left | 130 m | 0.40 s (0.38) | wave, ahead-left | 1.000 |
| tank on the right | 477 m, player moving away at 22 m/s | 1.50 s (1.39 at the kill) | rumble, right | 0.935 |
| tank behind on the left | 157 m | 0.50 s (0.46) | wave, left, behind | 0.973 |
| scout driving at the player | 266 m | 0.80 s (0.77) | rumble, ahead | 1.022 |
| tank ahead, player pushed at it at 40 m/s | 208 m | 0.55 s (0.61 if standing) | wave, ahead | 1.111 |

A WASAPI loopback recording of the same run (`analyse_loopback.py`): for the
tank 477 m on the right the game plays nothing at the kill, and the rumble
starts 1.37 s after it (the recording starts about 0.13 s early against the
wall clock), the right channel 11.7 dB louder than the left; for the tank
behind on the left the left channel becomes 6 to 9 dB louder from the wave's
arrival on.

A smoke run of the whole package (PLAY NOW, about a minute, no scenario;
`.saipen/evidence/T-517/smoke`) logs no scrap wave and one
`npscrx makes no explosion wave: CLASS_ID_SCRAP`, while a turret 406 m on the
left, a tank 95 m ahead and two wrecks' ends send theirs.
