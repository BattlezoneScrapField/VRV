#pragma once
// T-838: sound points, the editor's Sounds tab (SoundPointsHost.cpp).
//
// A sound point is one object of VRV's own vrv_sndpoint.odf: an ObjectSpawn
// (classLabel "objectspawn", hidden outside the editor's view, no collision)
// that spawns nothing. Its label carries the settings, so the editor's Save
// keeps them with the map and its Object tool moves the point like any other:
//
//   vrvsnd:<sound>:<volume>:<range>:<interval>:<jitter>:<pitch>:<near>
//
// The sound is any file name the game finds (DoesFileExist): stock, the mods,
// the player's addon, the map's own sound folder. VRV plays the points itself
// on this machine only (never game state): 2D audio, with a volume that falls
// off to nothing at the range and a pan from the camera's side, so ranges
// longer than the engine's 225 m of 3D hearing work and stereo files are
// heard in both speakers (3D plays a stereo file in the left one, T-552).
//
// T-716 wrote an ObjectSpawn ODF per sound with soundAmbient under
// [GameObjectClass]; the engine reads that key under [BuildingClass] (ODF.md),
// had no volume for it, and an ODF written mid-session is not in the game's
// file list until the next start. This replaces it.
//
// Plain arithmetic and text only: tested without the game
// (tools/tests/SoundPointsTests.cpp).
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace vrv { namespace soundpoints {

static const char *const kODF = "vrv_sndpoint";
static const char *const kPREFIX = "vrvsnd:";

struct Range { int low, high, initial; };
// The tab's sliders (New-EditorEnvironment.ps1 reads these lines).
static const Range kVOLUME = { 0, 100, 70 };      // % of the game's effects volume
static const Range kRANGE = { 10, 2000, 150 };    // m, silent at and past it
static const Range kINTERVAL = { 0, 600, 0 };     // s between plays, 0 = a seamless loop
static const Range kJITTER = { 0, 100, 0 };       // % of the interval, random either way
static const Range kPITCH = { 25, 200, 100 };     // % of the file's own speed
static const Range kNEAR = { 0, 90, 20 };         // % of the range at full volume

inline int Clamp(int value, const Range &r) { return value < r.low ? r.low : (value > r.high ? r.high : value); }

struct Settings
{
	std::string sound;
	int volume = kVOLUME.initial;
	int range = kRANGE.initial;
	int interval = kINTERVAL.initial;
	int jitter = kJITTER.initial;
	int pitch = kPITCH.initial;
	int nearPart = kNEAR.initial;
};

// A file name the label can carry: letters, digits, _ - . only (no path, no
// space, no ':'), 1..48 characters, an extension the game plays.
inline bool SafeName(const std::string &name)
{
	if(name.empty() || name.size() > 48) return false;
	for(char c : name)
		if(!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '.')) return false;
	const size_t dot = name.find_last_of('.');
	if(dot == std::string::npos || dot == 0) return false;
	const std::string ext = name.substr(dot);
	return !_stricmp(ext.c_str(), ".wav") || !_stricmp(ext.c_str(), ".ogg");
}

// What the player typed or picked: the file name only (the game finds files
// by name, wherever they lie), trimmed, lower case, ".wav" when it has none.
inline std::string NormalName(std::string text)
{
	const size_t slash = text.find_last_of("/\\");
	if(slash != std::string::npos) text.erase(0, slash + 1);
	size_t a = 0, b = text.size();
	while(a < b && (text[a] == ' ' || text[a] == '\t')) ++a;
	while(b > a && (text[b - 1] == ' ' || text[b - 1] == '\t')) --b;
	text = text.substr(a, b - a);
	for(char &c : text) if(c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
	if(text.empty()) return text;
	const size_t dot = text.find_last_of('.');
	if(dot == std::string::npos) text += ".wav";
	return text;
}

// The SDK plays "x.wav" from x.ogg when that exists (ScriptUtils.h).
inline std::string OggTwin(const std::string &name)
{
	if(name.size() < 4 || _stricmp(name.c_str() + name.size() - 4, ".wav")) return std::string();
	return name.substr(0, name.size() - 4) + ".ogg";
}

inline std::string Label(const Settings &s)
{
	char numbers[64];
	std::snprintf(numbers, sizeof(numbers), ":%d:%d:%d:%d:%d:%d",
		Clamp(s.volume, kVOLUME), Clamp(s.range, kRANGE), Clamp(s.interval, kINTERVAL),
		Clamp(s.jitter, kJITTER), Clamp(s.pitch, kPITCH), Clamp(s.nearPart, kNEAR));
	return std::string(kPREFIX) + s.sound + numbers;
}

// A label made by Label; numbers that are missing keep their defaults, ones
// out of range are clamped. False for any other label.
inline bool Parse(const char *label, Settings &out)
{
	if(!label) return false;
	const size_t prefix = std::strlen(kPREFIX);
	if(_strnicmp(label, kPREFIX, prefix)) return false;
	std::vector<std::string> parts;
	std::string part;
	for(const char *p = label + prefix; ; ++p)
	{
		if(*p == ':' || !*p) { parts.push_back(part); part.clear(); if(!*p) break; }
		else part += *p;
	}
	Settings s;
	s.sound = NormalName(parts[0]);
	if(!SafeName(s.sound)) return false;
	int *fields[] = { &s.volume, &s.range, &s.interval, &s.jitter, &s.pitch, &s.nearPart };
	const Range *ranges[] = { &kVOLUME, &kRANGE, &kINTERVAL, &kJITTER, &kPITCH, &kNEAR };
	for(size_t i = 0; i < 6 && i + 1 < parts.size(); ++i)
	{
		const std::string &t = parts[i + 1];
		if(t.empty()) continue;
		char *end = nullptr;
		const long v = std::strtol(t.c_str(), &end, 10);
		if(end == t.c_str() || *end) continue;
		*fields[i] = Clamp(static_cast<int>(v), *ranges[i]);
	}
	out = s;
	return true;
}

// Loudness 0..1 at a distance: full inside the near part of the range, then
// falling as the square of what is left, nothing at the range.
inline float Falloff(float distance, const Settings &s)
{
	const float range = static_cast<float>(Clamp(s.range, kRANGE));
	const float inner = range * static_cast<float>(Clamp(s.nearPart, kNEAR)) / 100.0f;
	if(!(distance > inner)) return 1.0f;
	if(distance >= range) return 0.0f;
	const float t = (distance - inner) / (range - inner);
	return (1.0f - t) * (1.0f - t);
}

inline float Volume(float distance, const Settings &s)
{
	return Falloff(distance, s) * static_cast<float>(Clamp(s.volume, kVOLUME)) / 100.0f;
}

// Pan -1 (left) .. 1 (right) of a point (Tx, Tz from the camera) for a camera
// looking along (Dx, Dz); the camera's right is (Dz, -Dx). Within Centre
// metres it eases to the middle, so walking through a point does not flip it.
inline float Pan(float Dx, float Dz, float Tx, float Tz, float Centre = 6.0f)
{
	const float facing = std::sqrt(Dx * Dx + Dz * Dz), to = std::sqrt(Tx * Tx + Tz * Tz);
	if(facing < 0.001f || to < 0.001f) return 0.0f;
	const float side = 0.75f * (Dz * Tx - Dx * Tz) / (facing * to);
	return to < Centre ? side * to / Centre : side;
}

// The SDK's rate is the playback sample rate, 0..44100 (ScriptUtils.h
// SetRate): a file plays at its own speed at its own sample rate. Above
// 44100 nothing is faster, so a 44.1 kHz file cannot be pitched up.
inline float Rate(int fileRate, int pitch)
{
	if(fileRate <= 0) fileRate = 22050;
	float rate = static_cast<float>(fileRate) * static_cast<float>(Clamp(pitch, kPITCH)) / 100.0f;
	if(rate > 44100.0f) rate = 44100.0f;
	if(rate < 1000.0f) rate = 1000.0f;
	return rate;
}

inline std::uint32_t U32(const std::string &b, size_t at)
{
	return static_cast<std::uint32_t>(static_cast<unsigned char>(b[at])) |
		(static_cast<std::uint32_t>(static_cast<unsigned char>(b[at + 1])) << 8) |
		(static_cast<std::uint32_t>(static_cast<unsigned char>(b[at + 2])) << 16) |
		(static_cast<std::uint32_t>(static_cast<unsigned char>(b[at + 3])) << 24);
}

// The sample rate of a RIFF WAV (its fmt chunk) or an Ogg Vorbis file (its
// identification header); 0 when neither.
inline int FileRate(const std::string &bytes)
{
	if(bytes.size() >= 12 && !bytes.compare(0, 4, "RIFF") && !bytes.compare(8, 4, "WAVE"))
	{
		size_t at = 12;
		while(at + 8 <= bytes.size())
		{
			const std::uint32_t size = U32(bytes, at + 4);
			if(!bytes.compare(at, 4, "fmt ") && at + 16 <= bytes.size()) return static_cast<int>(U32(bytes, at + 12));
			at += 8 + size + (size & 1);
		}
		return 0;
	}
	if(bytes.size() >= 64 && !bytes.compare(0, 4, "OggS"))
	{
		const size_t id = bytes.find("\x01vorbis", 0, 7);
		if(id != std::string::npos && id + 16 <= bytes.size()) return static_cast<int>(U32(bytes, id + 12));
	}
	return 0;
}

// The pause before the next play: the interval, spread by up to jitter % of
// it either way, from a local generator (never the game's: that is lockstep
// state). Seconds; never under a tenth of one.
inline std::uint32_t NextRandom(std::uint32_t &seed)
{
	seed = seed * 1664525u + 1013904223u;
	return seed >> 8;
}
inline float NextPause(const Settings &s, std::uint32_t &seed)
{
	const float interval = static_cast<float>(Clamp(s.interval, kINTERVAL));
	const float spread = interval * static_cast<float>(Clamp(s.jitter, kJITTER)) / 100.0f;
	const float unit = static_cast<float>(NextRandom(seed) & 0xffff) / 65535.0f;
	const float pause = interval + spread * (2.0f * unit - 1.0f);
	return pause < 0.1f ? 0.1f : pause;
}

// The list beside the name box: every sound name found, the ones holding the
// filter text, Rows a page.
static const int kROWS = 8;
inline std::vector<int> Filter(const std::vector<std::string> &names, const std::string &filter)
{
	std::string f;
	for(char c : filter) f += (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
	const size_t dot = f.find_last_of('.');
	// "wind.wav" typed in full still lists wind_01.wav and the like.
	if(dot != std::string::npos && (f.substr(dot) == ".wav" || f.substr(dot) == ".ogg")) f.erase(dot);
	std::vector<int> out;
	for(size_t i = 0; i < names.size(); ++i)
		if(f.empty() || names[i].find(f) != std::string::npos) out.push_back(static_cast<int>(i));
	return out;
}
inline int Pages(int count) { return count <= 0 ? 1 : (count + kROWS - 1) / kROWS; }
inline int ClampPage(int page, int count)
{
	const int pages = Pages(count);
	return page < 0 ? 0 : (page >= pages ? pages - 1 : page);
}

} }
