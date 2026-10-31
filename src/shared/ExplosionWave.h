#ifndef VRV_EXPLOSION_WAVE_H__
#define VRV_EXPLOSION_WAVE_H__

#include <math.h>
#include <string>
#include <vector>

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

// SRC-453: the classic destruction cue passes the listener, rather than
// sitting at the dead craft. This is an authored moving sound packet, not
// a claim that a stationary explosion itself changes its emitted pitch.
// The front still travels at kSOUND_SPEED; its audible passage is subsonic.
// The game's own kCLASSIC_SOURCE is a 44.1 kHz file in BZCC (11025 Hz in
// BZ2 1.x), with no room above it under SetRate's 44100; the mission plays
// kCLASSIC_SOUND, a copy at kCLASSIC_RATE made from it at the mission's start
// (PassageWav), so that kDOPPLER_MAX still fits.
const char kCLASSIC_SOURCE[] = "ordin_a.wav", kCLASSIC_SOUND[] = "vrv_classic_pass.wav";
const int kCLASSIC_SLOTS = 24;
const float kCLASSIC_RATE = 22050.0f, kCLASSIC_PITCH = 0.75f, kPASS_LEAD = 60.0f, kPASS_SPEED = 120.0f, kPASS_OFFSET = 25.0f;
const float kPASS_FADE_START = 1.20f, kPASS_END = 2.15f;
inline float PassageOffset(float Age, float Speed = 1.0f) { return kPASS_LEAD - (kPASS_SPEED * Speed) * ((Age > 0.0f) ? Age : 0.0f); }
// The packet is the layer that carries the classic file's arrival and
// recession, and the boom it rides with peaks near 0.26. At the level the
// packet first had, the two were indistinguishable in a speaker capture: the
// cue was there but no listener could pick it out. It now sits above the boom.
inline float PassageVolume(float ExplosionDistance, float PacketDistance)
{
	const float base = 0.62f / (1.0f + ExplosionDistance / 350.0f);
	const float attenuation = (PacketDistance > 40.0f) ? 40.0f / PacketDistance : 1.0f;
	return base * attenuation;
}

// Per-explosion local acoustic signature (T-525): hashed locally from ordinal,
// position and emission time so every explosion has its own base pitch and
// wah-wah modulation without ever touching the simulation RNG (lockstep safe).
struct Signature
{
	float pitch;
	float wahRate;
	float wahDepth;
	float wahPhase;
	float wahDrift;
};

inline unsigned MixSeed(unsigned h, unsigned x)
{
	h ^= x + 0x9e3779b9u + (h << 6) + (h >> 2);
	h ^= h >> 16;
	h *= 0x7feb352du;
	h ^= h >> 15;
	h *= 0x846ca68bu;
	h ^= h >> 16;
	return h;
}

inline float UnitHash(unsigned &State)
{
	State = MixSeed(State, 0x6d2b79f5u);
	return static_cast<float>(State & 0xffffffu) / static_cast<float>(0x1000000u);
}

inline Signature PassageSignature(unsigned Ordinal, float X, float Y, float Z, float Emitted)
{
	unsigned s = MixSeed(0x56525621u, Ordinal);
	s = MixSeed(s, static_cast<unsigned>(static_cast<int>(X * 16.0f)));
	s = MixSeed(s, static_cast<unsigned>(static_cast<int>(Y * 16.0f)));
	s = MixSeed(s, static_cast<unsigned>(static_cast<int>(Z * 16.0f)));
	s = MixSeed(s, static_cast<unsigned>(static_cast<int>(Emitted * 100.0f)));
	Signature out;
	out.pitch = 0.68f + 0.15f * UnitHash(s);
	out.wahRate = 20.0f + 16.0f * UnitHash(s);
	out.wahDepth = 0.08f + 0.045f * UnitHash(s);
	out.wahPhase = 6.2831853f * UnitHash(s);
	out.wahDrift = -0.15f + 0.30f * UnitHash(s);
	return out;
}

// Multi-path terrain/air "wah-wah" pitch modulation (T-525). Applied after
// Doppler's camera-jump clamp so recession and approach keep full oscillation.
inline float PassageWah(const Signature &Sig, float Age, float WahScale = 1.0f)
{
	if(Age <= 0.06f)
		return 1.0f;
	const float t = Age - 0.06f;
	const float ramp = (t < 0.14f) ? (t / 0.14f) : 1.0f;
	const float span = (t < 1.8f) ? t : 1.8f;
	const float angle = Sig.wahPhase + t * Sig.wahRate * (1.0f + Sig.wahDrift * span);
	const float wave = 0.78f * sinf(angle) + 0.22f * sinf(angle * 1.73f + 1.1f);
	return 1.0f + ramp * Sig.wahDepth * WahScale * wave;
}

// Live-tunable Doppler / passage acoustic parameters (Ctrl+. > Start-up / Audio).
struct Tuning
{
	float volume;      // 0..2 (default 0.75 in GamePrefs)
	float pitch;       // 0.5..1.5 (default 0.65 in GamePrefs)
	float shift;       // 0..2 (default 2.0 in GamePrefs)
	float wah;         // 0..2 (default 0.5 in GamePrefs)
	float reflection;  // 0..2 (default 2.0 in GamePrefs, 3D terrain-reflected stereo body)
	float speed;       // 0.25..3.0 (default 0.25 in GamePrefs)
};

// Raw un-tuned audio baseline before live GamePrefs apply.
inline Tuning DefaultTuning() { return { 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f }; }

inline float ScaleShift(float RawDoppler, float ShiftScale)
{
	const float scaled = 1.0f + (RawDoppler - 1.0f) * ShiftScale;
	return (scaled < 0.45f) ? 0.45f : (scaled > 1.75f) ? 1.75f : scaled;
}

// Ground-bounce acoustic path delay (s) from source/camera height above terrain
// and local terrain slope, clamped to the 35..140 ms outdoor reflection window.
inline float TerrainBounceDelay(float Distance, float SourceClearance, float CameraClearance, float Slope)
{
	const float hs = (SourceClearance > 2.0f ? SourceClearance : 2.0f) + 12.0f * (1.0f + Slope);
	const float hc = (CameraClearance > 2.0f ? CameraClearance : 2.0f) + 12.0f * (1.0f + Slope);
	const float bouncePath = sqrtf(Distance * Distance + (hs + hc) * (hs + hc));
	const float delay = (bouncePath - Distance) / kSOUND_SPEED + 0.032f;
	return (delay < 0.035f) ? 0.035f : (delay > 0.140f) ? 0.140f : delay;
}

inline float SmoothDecay(float T)
{
	if(T <= 0.0f) return 1.0f;
	if(T >= 1.0f) return 0.0f;
	return 0.5f * (1.0f + cosf(3.14159265f * T));
}

// Raised-cosine end fade across both passage age and consumed buffer fraction,
// so neither fast-pitched buffers nor slow-pitched tails end abruptly.
inline float PassageFade(float Age, float Progress)
{
	const float byAge = SmoothDecay((Age - kPASS_FADE_START) / (kPASS_END - kPASS_FADE_START));
	const float byProgress = SmoothDecay((Progress - 0.68f) / (0.98f - 0.68f));
	return (byAge < byProgress) ? byAge : byProgress;
}

// kCLASSIC_SOUND from the bytes of an installed kCLASSIC_SOURCE: 8- or 16-bit
// PCM, mono or stereo, at any rate, to 16-bit mono at kCLASSIC_RATE (a box
// average going down, linear going up). Empty for anything else, and then no
// cue plays.
inline std::string PassageWav(const std::string &Source)
{
	const auto word = [&Source](size_t At, int Bytes) {
		unsigned value = 0;
		for(int i = 0; i < Bytes; ++i) value |= static_cast<unsigned>(static_cast<unsigned char>(Source[At + i])) << (8 * i);
		return value;
	};
	if(Source.size() < 12 || Source.compare(0, 4, "RIFF") || Source.compare(8, 4, "WAVE"))
		return std::string();
	unsigned format = 0, channels = 0, rate = 0, bits = 0;
	size_t data = 0, length = 0;
	for(size_t at = 12; at + 8 <= Source.size(); )
	{
		const size_t size = word(at + 4, 4), body = at + 8;
		const bool isData = !Source.compare(at, 4, "data");
		if(isData) { data = body; length = (size < Source.size() - body) ? size : Source.size() - body; }
		else if(!Source.compare(at, 4, "fmt ") && size >= 16 && size <= Source.size() - body)
		{
			format = word(body, 2); channels = word(body + 2, 2); rate = word(body + 4, 4); bits = word(body + 14, 2);
		}
		if(isData || size > Source.size() - body)
			break;
		at = body + size + (size & 1);
	}
	if(format != 1 || channels < 1 || channels > 2 || (bits != 8 && bits != 16) || rate < 4000 || rate > 192000 || !data)
		return std::string();
	const size_t step = channels * bits / 8, frames = length / step;
	if(!frames)
		return std::string();
	std::vector<float> in(frames);
	for(size_t f = 0; f < frames; ++f)
	{
		float sum = 0.0f;
		for(unsigned c = 0; c < channels; ++c)
		{
			const size_t at = data + f * step + c * bits / 8;
			sum += (bits == 8) ? 256.0f * (static_cast<float>(static_cast<unsigned char>(Source[at])) - 128.0f)
				: static_cast<float>(static_cast<short>(word(at, 2)));
		}
		in[f] = sum / channels;
	}
	const double ratio = rate / static_cast<double>(kCLASSIC_RATE);
	size_t count = static_cast<size_t>(frames / ratio);
	if(!count) count = 1;
	std::string out(44 + 2 * count, '\0');
	const auto put = [&out](size_t At, unsigned Value, int Bytes) { for(int i = 0; i < Bytes; ++i) out[At + i] = static_cast<char>((Value >> (8 * i)) & 0xff); };
	for(size_t i = 0; i < count; ++i)
	{
		float value;
		if(ratio > 1.0)
		{
			size_t first = static_cast<size_t>(i * ratio), last = static_cast<size_t>((i + 1) * ratio);
			if(first >= frames) first = frames - 1;
			if(last <= first) last = first + 1;
			if(last > frames) last = frames;
			float sum = 0.0f;
			for(size_t f = first; f < last; ++f) sum += in[f];
			value = sum / static_cast<float>(last - first);
		}
		else
		{
			const double t = i * ratio;
			size_t a = static_cast<size_t>(t);
			if(a >= frames) a = frames - 1;
			const size_t b = (a + 1 < frames) ? a + 1 : a;
			const float part = static_cast<float>(t - static_cast<double>(a));
			value = in[a] + (in[b] - in[a]) * part;
		}
		if(count > static_cast<size_t>(kCLASSIC_RATE * 0.4f))
		{
			const size_t attack = 64;
			const size_t release = count * 22 / 100;
			if(i < attack)
				value *= 0.5f * (1.0f - cosf(3.14159265f * static_cast<float>(i) / static_cast<float>(attack)));
			if(release > 0 && i + release >= count)
			{
				const float t = static_cast<float>(i + release - count + 1) / static_cast<float>(release);
				value *= SmoothDecay(t);
			}
		}
		const int sample = static_cast<int>(value < -32768.0f ? -32768.0f : value > 32767.0f ? 32767.0f : value);
		put(44 + 2 * i, static_cast<unsigned>(sample) & 0xffff, 2);
	}
	const unsigned bytes = static_cast<unsigned>(2 * count), outRate = static_cast<unsigned>(kCLASSIC_RATE);
	out.replace(0, 4, "RIFF"); put(4, 36 + bytes, 4); out.replace(8, 8, "WAVEfmt ");
	put(16, 16, 4); put(20, 1, 2); put(22, 1, 2); put(24, outRate, 4); put(28, 2 * outRate, 4); put(32, 2, 2); put(34, 16, 2);
	out.replace(36, 4, "data"); put(40, bytes, 4);
	return out;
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
