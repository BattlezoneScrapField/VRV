#ifndef VRV_EXPLOSION_WAVE_H__
#define VRV_EXPLOSION_WAVE_H__

#include <math.h>

// The explosion's sound wave (T-491). BZ2 1.0-1.2 played its sounds through
// DirectSound3D, on the hardware 3D (A3D/EAX) sound cards of the time: an
// explosion was heard from its side, with a Doppler shift from how fast the
// source and the listener moved. Windows Vista dropped hardware DirectSound,
// and BZCC 2.0 plays through XAudio2 and X3DAudio: GamePrefs.ini
// explosionMaxDist 225 m (2 to 250) and CurveDistanceScaler 220, past that
// an explosion is silent; it starts the moment it happens, with no travel
// time (docs/EXPLOSION_WAVE.md).
//
// VRV adds the wave itself, as local sound only (never game state, never
// saved): an explosion sends out a front at the speed of sound, and it is
// heard when the front reaches the camera, from the explosion's side, pitched
// by the Doppler shift of the source's and the listener's speed along the
// line between them. Nearer than kNEAR the explosion's own sound is enough;
// up to the game's own hearing range a short pressure wave
// (vrv_blast_wave*.wav) follows it, farther a deep rumble
// (vrv_far_boom*.wav) stands in for the sound the game no longer plays.
//
// Only the arithmetic lives here, in plain floats, so that it is tested
// without the game (tools/tests/ClassicWrecksTests.cpp); ClassicWrecks.cpp
// plays the sounds.
namespace vrv { namespace wave {

const float kSOUND_SPEED = 343.0f;
// Bands by the distance (m) from the camera when the explosion happens.
const float kNEAR = 40.0f, kGAME_RANGE = 225.0f, kFAR = 1400.0f;
// Volume of the pressure wave from kNEAR to kGAME_RANGE and of the rumble
// from kGAME_RANGE to kFAR.
const float kWAVE_LOUDEST = 0.32f, kWAVE_QUIETEST = 0.12f;
const float kFAR_LOUDEST = 0.35f, kFAR_QUIETEST = 0.05f;
// Pan at the far left or right; the Doppler factor's limits (a craft at
// 100 m/s straight at the listener is 1.41, so the limits only catch a
// camera jump); a camera faster than this (m/s) has jumped.
const float kPAN = 0.7f, kDOPPLER_MIN = 0.75f, kDOPPLER_MAX = 1.35f, kCAMERA_JUMP = 150.0f;
// The SDK takes rates from 0 to 44100 (ScriptUtils.h SetRate), and the
// sounds are 44.1 kHz files. The pressure wave is recorded a quarter higher
// (tools/New-DistantBoom.py) to be played at kWAVE_RATE, so that a source
// coming closer has room above it; the rumble plays at its own rate or lower.
const float kMAX_RATE = 44100.0f, kWAVE_RATE = 35280.0f;

enum Band { NONE, WAVE, FAR };

inline Band BandFor(float Distance)
{
	if((Distance < kNEAR) || (Distance > kFAR))
		return NONE;
	return (Distance < kGAME_RANGE) ? WAVE : FAR;
}

inline float Distance(float dx, float dy, float dz) { return sqrtf(dx * dx + dy * dy + dz * dz); }

// Has the front sent out at Emitted reached a listener now Distance away?
inline bool Arrived(float Emitted, float Now, float Distance)
{
	return kSOUND_SPEED * (Now - Emitted) >= Distance;
}

inline float Volume(Band B, float Distance)
{
	if(B == WAVE)
	{
		const float t = (Distance - kNEAR) / (kGAME_RANGE - kNEAR);
		return kWAVE_QUIETEST + (kWAVE_LOUDEST - kWAVE_QUIETEST) * (1.0f - t) * (1.0f - t);
	}
	if(B == FAR)
	{
		const float t = (Distance - kGAME_RANGE) / (kFAR - kGAME_RANGE);
		return kFAR_QUIETEST + (kFAR_LOUDEST - kFAR_QUIETEST) * powf(1.0f - t, 1.5f);
	}
	return 0.0f;
}

// The farther, the deeper: high frequencies die in the air.
inline float Tone(Band B, float Distance)
{
	if(B == FAR)
		return 1.0f - 0.18f * (Distance - kGAME_RANGE) / (kFAR - kGAME_RANGE);
	return 1.0f;
}

inline float Rate(Band B, float Tone, float Doppler)
{
	const float rate = ((B == WAVE) ? kWAVE_RATE : kMAX_RATE) * Tone * Doppler;
	return (rate > kMAX_RATE) ? kMAX_RATE : rate;
}

// Pan from -1 (left) to 1 (right) of a point (Tx, Tz from the camera) for a
// camera looking along (Dx, Dz); the camera's right is (Dz, -Dx).
inline float Pan(float Dx, float Dz, float Tx, float Tz)
{
	const float facing = sqrtf(Dx * Dx + Dz * Dz), to = sqrtf(Tx * Tx + Tz * Tz);
	if((facing < 0.001f) || (to < 0.001f))
		return 0.0f;
	return kPAN * (Dz * Tx - Dx * Tz) / (facing * to);
}

// Is the point behind the camera?
inline bool Behind(float Dx, float Dz, float Tx, float Tz) { return Dx * Tx + Dz * Tz < 0.0f; }

// Doppler factor of the heard pitch: Toward is the unit vector from the
// listener to the source, Source and Listener their velocities (m/s).
// f' = f (c + listener speed toward the source) / (c - source speed toward
// the listener).
inline float Doppler(float Ux, float Uy, float Uz, float Sx, float Sy, float Sz, float Lx, float Ly, float Lz)
{
	const float listener = Lx * Ux + Ly * Uy + Lz * Uz;
	const float source = -(Sx * Ux + Sy * Uy + Sz * Uz);
	float factor = (kSOUND_SPEED + listener) / (kSOUND_SPEED - source);
	if(factor < kDOPPLER_MIN) factor = kDOPPLER_MIN;
	if(factor > kDOPPLER_MAX) factor = kDOPPLER_MAX;
	return factor;
}

// The camera's velocity from two positions DT apart; a jump (a new camera
// view, a teleport) reads as standing still.
inline void CameraVelocity(float Dx, float Dy, float Dz, float DT, float &Vx, float &Vy, float &Vz)
{
	Vx = Vy = Vz = 0.0f;
	if(DT <= 0.0f)
		return;
	const float speed = Distance(Dx, Dy, Dz) / DT;
	if(speed > kCAMERA_JUMP)
		return;
	Vx = Dx / DT; Vy = Dy / DT; Vz = Dz / DT;
}

inline const char *Side(float Pan, bool Behind)
{
	if(Pan > 0.35f) return Behind ? "right, behind" : "right";
	if(Pan < -0.35f) return Behind ? "left, behind" : "left";
	return Behind ? "behind" : "ahead";
}

} }

#endif
