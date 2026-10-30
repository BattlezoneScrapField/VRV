# Moving-source Doppler (T-518)

An approaching craft or projectile should sound higher and play faster; after
it passes, its sound should fall in pitch and play slower. VRV restores the
engine's native spatial audio allocation so that this applies to its actual
moving sounds, including ordnance, rather than adding a second simulated sound.

## The measured public185 defect

The executable contains XAudio2/X3DAudio support and initializes it successfully.
However, an existing pilot profile can retain **zero** spatial sound channels
and **zero** hidden spatial master gain (`options.audio.mix3d`).
`options.audio.channels3D` is absent from the normal Sound page, although the
engine still registers it. With that count at zero, attached sounds receive
ordinary 2D DirectSound buffers: their pan and distance attenuation work, but
the native Doppler path is never reached.

In the measured local profile, the native spatial backend was ready, its
capacity was 60, and both the profile and effective spatial count were zero.
3345 baseline memory samples found every source's spatial slot at -1 and no
Doppler calculation. In an owned test process, temporarily requesting 32
available spatial voices activated the native slots and produced Doppler
factors from 0.958 to 1.035 as computer craft approached and receded. This is
runtime evidence; importing X3DAudio alone does not prove that a game uses it.
Allocating channels alone is insufficient: the measured zero master gain muted
the sounds moved into spatial voices. Restoring that gain in a controlled
process experiment made a 1500 Hz passing tone rise to about 1890 Hz and fall
below its original frequency after passing. The unchanged 2D baseline stayed
at 1500 Hz. Actual projectile descriptors also received native spatial slots.

Local measurements and the version-bound native analysis are retained under
`.saipen/evidence/T-518` in the outer development workspace. They are not part
of the published source package. This finding does not establish which historical
patch first changed a particular player's sound.

## Restoration

`ClassicAudioHost.h` runs in the startup preparation mission, before playable
craft create their sounds, and in the ordinary mission factory as a fallback
for routes without preparation. For a zero-channel profile, with VRV's existing
3D sound preference enabled, it first restores a zero hidden spatial master
gain to 100%, then requests 60 channels through the engine's existing
`options.audio.channels3D` variable. The engine clamps that request to its own
available capacity and handles the native notification.

Existing positive channel counts and positive spatial gain are preserved. A
positive channel count with zero gain receives the gain repair too. An explicit
VRV 3D sound Off prevents both repairs. The native per-source/category mixer
continues to apply the player's sound levels. No buffers are hooked, no audio samples
are duplicated, and no simulation or multiplayer state is changed. The existing
explosion-wave timing, sounds and distance bands remain in `ExplosionWave.h`.

The native backend derives listener velocity from camera motion, takes attached
source velocity from the moving object, calculates the radial Doppler factor
with a speed of sound of 343.5 world units per second, and applies it to the
source voice's frequency ratio. The same native route serves craft and ordnance.
Pitch and playback speed therefore change together. Interfaces, music and
non-spatial dialogue retain their own native routes.

## Verification

`tools/Test-ClassicAudio.ps1` exercises zero-channel restoration, repeated entry,
positive choices, gain-before-allocation ordering, explicit Off, native capacity
clamping, an allocated-but-muted spatial path and unavailable state
in both debug and release configurations. It is included in
`tools/Test-TacticalOrders.ps1`.

Development builds additionally provide `VRV_SCENARIO=doppler`: an attached
1500 Hz test sound passes the camera at 80 m/s, once as engine audio and once
as ordnance-category audio; a native rocket craft then attacks a temporary
target to exercise real projectiles. The test tone and capture tools are local
evidence assets, not release content. Normal and Workshop builds contain no
scenario execution.

The API distinction between source position and velocity, and the application
of DopplerFactor to playback frequency, is documented by
[Microsoft's X3DAudio overview](https://learn.microsoft.com/en-us/windows/win32/xaudio2/x3daudio-overview)
and [DSP settings reference](https://learn.microsoft.com/en-us/windows/win32/api/x3daudio/ns-x3daudio-x3daudio_dsp_settings).
