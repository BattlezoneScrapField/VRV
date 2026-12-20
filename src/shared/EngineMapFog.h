#pragma once
// Fog of war on the map radar (T-1096). 2.0.185 has none: MapRadar_Init
// (RVA1aa6fb) has the builder at RVA1a6d0e paint the whole map once into the
// 128x128 "MapRadar" bitmap (*(image+RVA4aa0d4), BGRA format 0x5b) through
// Bitmap::BeginEdit (RVA2c1fa0, thiscall: a CPU copy at +0x9c, row pitch at
// +0xa0, width +0x60, height +0x64), SetPixel (RVA2c2050) and EndEdit
// (RVA2c20a0: UpdateSubresource of the texture at +0x94, then the copy is
// freed). VRV takes the builder's EndEdit call (RVA1a7532, "mov ecx, esi;
// call") to keep the finished map, then repaints the bitmap through the same
// BeginEdit/EndEdit with the ground no friendly unit has seen darkened by
// "unseen %", and the ground seen before but out of sight now by "seen %".
// MapRadar_Draw (RVA1a7bb9) rebuilds the map when the byte at RVA4aa0c2 is
// set, which is how a map built before VRV took the call is kept.
// Only what is drawn changes, in this world alone: the simulation never reads
// the bitmap, so the fog cannot desync a multiplayer game.
// T-1105: MapRadar_Init (RVA1aa6fb) has the builder (call at RVA1aa896) paint
// the square of side max(maxX - minX, maxZ - minZ) centred on the map's
// bounds (floats maxZ, minZ, maxX, minX at RVA483dd8), row 0 north, and sets
// WorldToMap's scale to panel width / that side: the pixel under a world
// point follows from the bounds alone, whatever the panel shows (the cockpit
// radar). Init frees the bitmap and makes a new one each time it runs; it is
// still the same map until the mission ends, so what was seen stays.
#include <windows.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
#include <vector>
#include "EngineMessages.h"

namespace vrv { namespace mapfog {

constexpr DWORD kBITMAP = 0x4aa0d4;   // Bitmap* of the map radar
constexpr DWORD kREBUILD = 0x4aa0c2;  // byte: MapRadar_Draw rebuilds the map
constexpr DWORD kPANEL = 0x4aa0d8;    // int L, T, R, B of the map radar on screen
constexpr DWORD kSCALE = 0x828100;    // float sx, sy, ox, oy: WorldToMap
constexpr DWORD kBOUNDS = 0x483dd8;   // float maxZ, minZ, maxX, minX of the map
constexpr DWORD kMAP_SHOWN = 0x4a776f; // byte: 1 = the 2D map shows, 0 = R swapped in the cockpit radar (T-1105 trace)
constexpr DWORD kCALL = 0x1a7530;     // mov ecx, esi; call EndEdit (in the builder)
constexpr DWORD kDRAW_TEST = 0x1a7bbf; // cmp byte [RVA4aa0c2], 0 (MapRadar_Draw)
constexpr DWORD kBEGIN = 0x2c1fa0, kEND = 0x2c20a0;
constexpr size_t kWIDTH = 0x60, kHEIGHT = 0x64, kFORMAT = 0x8c, kTEXTURE = 0x94, kEDITING = 0x98, kPIXELS = 0x9c, kPITCH = 0xa0;
constexpr int kBGRA = 0x5b;
constexpr int kMAX_SIDE = 1024;
constexpr unsigned kREPAINT_MS = 500;

struct Settings { bool on = true; int unseen = 75; int seen = 35; int sight = 250; };
constexpr int kMIN_SIGHT = 50, kMAX_SIGHT = 2000;
inline Settings Clamp(Settings s)
{
	s.unseen = std::clamp(s.unseen, 0, 100);
	s.seen = std::clamp(s.seen, 0, 100);
	s.sight = std::clamp(s.sight, kMIN_SIGHT, kMAX_SIGHT);
	return s;
}
inline bool Same(const Settings &a, const Settings &b)
{
	return a.on == b.on && a.unseen == b.unseen && a.seen == b.seen && a.sight == b.sight;
}
// Whether the fog is active for the local team. The user's switch and team
// decide normally; the game.cheat bzradar cheat clears the fog when the
// Cheat fog off setting is on, because that cheat reveals the whole map.
inline bool Enabled(bool settingOn, int localTeam, bool bzradarCheat, bool cheatClearsFog)
{
	return settingOn && localTeam > 0 && !(bzradarCheat && cheatClearsFog);
}

// Where the bitmap lies on the world: the map radar's rectangle on screen and
// WorldToMap (x px = sx*x + ox, y px = oy - sy*z). Bitmap row 0 is the top of
// the rectangle (the quad's v = 0 at L, T).
struct Frame { int l = 0, t = 0, r = 0, b = 0; float sx = 0, sy = 0, ox = 0, oy = 0; int w = 0, h = 0; };
inline bool Valid(const Frame &f)
{
	return f.w > 0 && f.h > 0 && f.w <= kMAX_SIDE && f.h <= kMAX_SIDE && f.r > f.l && f.b > f.t &&
		std::isfinite(f.sx) && std::isfinite(f.sy) && std::isfinite(f.ox) && std::isfinite(f.oy) &&
		std::fabs(f.sx) > 1.0e-6f && std::fabs(f.sy) > 1.0e-6f;
}
// The bitmap's pixel (fractional) under a world point.
inline void WorldToPixel(const Frame &f, float x, float z, float &u, float &v)
{
	const float px = f.sx * x + f.ox, py = f.oy - f.sy * z;
	u = (px - static_cast<float>(f.l)) * static_cast<float>(f.w) / static_cast<float>(f.r - f.l + 1);
	v = (py - static_cast<float>(f.t)) * static_cast<float>(f.h) / static_cast<float>(f.b - f.t + 1);
}
// The frame of a w x h bitmap from the map's bounds (T-1105): the square of
// side max(x span, z span) around their centre, as MapRadar_Init builds it.
inline bool BoundsFrame(float minX, float maxX, float minZ, float maxZ, int w, int h, Frame &f)
{
	if(!std::isfinite(minX) || !std::isfinite(maxX) || !std::isfinite(minZ) || !std::isfinite(maxZ)) return false;
	const float side = (std::max)(maxX - minX, maxZ - minZ);
	if(!(side > 1.0f) || side > 1.0e6f || w <= 0 || h <= 0) return false;
	Frame b;
	b.l = 0; b.t = 0; b.r = w - 1; b.b = h - 1; b.w = w; b.h = h;
	b.sx = static_cast<float>(w) / side;
	b.sy = static_cast<float>(h) / side;
	b.ox = 0.5f * static_cast<float>(w) - 0.5f * (minX + maxX) * b.sx;
	b.oy = 0.5f * static_cast<float>(h) + 0.5f * (minZ + maxZ) * b.sy;
	if(!Valid(b)) return false;
	f = b;
	return true;
}

// What friendly eyes have seen, a byte per bitmap pixel.
class Field {
public:
	int w = 0, h = 0;
	std::vector<std::uint8_t> seen, now;
	void Reset(int width, int height)
	{
		w = width; h = height;
		seen.assign(static_cast<size_t>(w) * h, 0);
		now.assign(static_cast<size_t>(w) * h, 0);
	}
	void BeginLook() { std::fill(now.begin(), now.end(), static_cast<std::uint8_t>(0)); }
	// A unit at x, z sees `metres` around it.
	void Reveal(const Frame &f, float x, float z, float metres)
	{
		if(!Valid(f) || f.w != w || f.h != h || !(metres > 0.0f) || !std::isfinite(x) || !std::isfinite(z)) return;
		float u = 0, v = 0;
		WorldToPixel(f, x, z, u, v);
		const float ru = metres * std::fabs(f.sx) * static_cast<float>(w) / static_cast<float>(f.r - f.l + 1);
		const float rv = metres * std::fabs(f.sy) * static_cast<float>(h) / static_cast<float>(f.b - f.t + 1);
		if(!(ru > 0.0f) || !(rv > 0.0f)) return;
		const int u0 = (std::max)(0, static_cast<int>(std::floor(u - ru))), u1 = (std::min)(w - 1, static_cast<int>(std::ceil(u + ru)));
		const int v0 = (std::max)(0, static_cast<int>(std::floor(v - rv))), v1 = (std::min)(h - 1, static_cast<int>(std::ceil(v + rv)));
		for(int y = v0; y <= v1; ++y)
		{
			const float dv = (static_cast<float>(y) + 0.5f - v) / rv;
			for(int x0 = u0; x0 <= u1; ++x0)
			{
				const float du = (static_cast<float>(x0) + 0.5f - u) / ru;
				if(du * du + dv * dv > 1.0f) continue;
				const size_t i = static_cast<size_t>(y) * w + x0;
				seen[i] = now[i] = 1;
			}
		}
	}
};

// A BGRA pixel with its colour darkened by percent; alpha stays.
inline std::uint32_t Shade(std::uint32_t pixel, int percent)
{
	if(percent <= 0) return pixel;
	const std::uint32_t keep = static_cast<std::uint32_t>(100 - (std::min)(percent, 100));
	const std::uint32_t b = (pixel & 0xff) * keep / 100, g = ((pixel >> 8) & 0xff) * keep / 100, r = ((pixel >> 16) & 0xff) * keep / 100;
	return (pixel & 0xff000000u) | (r << 16) | (g << 8) | b;
}
// The map as the fog leaves it: in sight as built, seen before darkened by
// seen %, never seen by unseen %.
inline void Paint(const std::vector<std::uint32_t> &source, const Field &field, const Settings &s, std::vector<std::uint32_t> &out)
{
	out.resize(source.size());
	const bool fits = field.seen.size() == source.size() && field.now.size() == source.size();
	for(size_t i = 0; i < source.size(); ++i)
	{
		if(!s.on || !fits) { out[i] = source[i]; continue; }
		out[i] = field.now[i] ? source[i] : Shade(source[i], field.seen[i] ? s.seen : s.unseen);
	}
}

// The explored map in a save (T-1105): team, width, height, then the seen
// pixels a bit each, 32 to an int, row by row. An empty field packs to nothing.
inline std::vector<std::int32_t> PackSeen(const Field &field, int team)
{
	std::vector<std::int32_t> out;
	const size_t n = static_cast<size_t>((std::max)(field.w, 0)) * static_cast<size_t>((std::max)(field.h, 0));
	if(n == 0 || field.seen.size() != n) return out;
	out.assign(3 + (n + 31) / 32, 0);
	out[0] = team; out[1] = field.w; out[2] = field.h;
	for(size_t i = 0; i < n; ++i)
		if(field.seen[i]) out[3 + i / 32] = static_cast<std::int32_t>(static_cast<std::uint32_t>(out[3 + i / 32]) | (1u << (i % 32)));
	return out;
}
// Back into a byte per pixel; false when the block is not a whole field.
inline bool UnpackSeen(const std::vector<std::int32_t> &data, int &team, int &w, int &h, std::vector<std::uint8_t> &seen)
{
	if(data.size() < 3) return false;
	const int tw = data[1], th = data[2];
	if(tw <= 0 || th <= 0 || tw > kMAX_SIDE || th > kMAX_SIDE) return false;
	const size_t n = static_cast<size_t>(tw) * static_cast<size_t>(th);
	if(data.size() != 3 + (n + 31) / 32) return false;
	team = data[0]; w = tw; h = th;
	seen.assign(n, 0);
	for(size_t i = 0; i < n; ++i) seen[i] = static_cast<std::uint8_t>((static_cast<std::uint32_t>(data[3 + i / 32]) >> (i % 32)) & 1u);
	return true;
}

// A saved explored map into the field: only for the team it was seen for and
// only on a field of its size. 1 merged (pixels seen in the save), -1 refused
// (savedTeam: the team it was seen for, 0 when the block is unreadable).
inline int MergeSaved(Field &field, const std::vector<std::int32_t> &data, int team, unsigned &pixels, int &savedTeam)
{
	int t = 0, w = 0, h = 0;
	std::vector<std::uint8_t> seen;
	pixels = 0; savedTeam = 0;
	if(!UnpackSeen(data, t, w, h, seen)) return -1;
	savedTeam = t;
	if(t != team || w != field.w || h != field.h || field.seen.size() != seen.size()) return -1;
	for(size_t i = 0; i < seen.size(); ++i)
		if(seen[i]) { field.seen[i] = 1; ++pixels; }
	return 1;
}

// A friendly unit's eyes for one repaint: where it stands and how far its
// radar reaches (0: it has none).
struct Eye { float x = 0, z = 0, metres = 0; };
// How far one eye clears the fog (T-1103): as far as its radar reaches, or
// Fog sight m when it has none, kept to 50..2000 m.
inline float Sight(const Eye &e, const Settings &s)
{
	const float m = std::isfinite(e.metres) && e.metres > 0.0f ? e.metres : static_cast<float>(s.sight);
	return std::clamp(m, static_cast<float>(kMIN_SIGHT), static_cast<float>(kMAX_SIGHT));
}

// An ODF's rangeScan text: false when unset or not a number; a number of 0
// or less is set, and means no radar.
inline bool ParseScan(const std::string &text, float &out)
{
	if(text.empty()) return false;
	char *end = nullptr;
	const float v = std::strtof(text.c_str(), &end);
	if(end == text.c_str()) return false;
	out = std::isfinite(v) && v > 0.0f ? v : 0.0f;
	return true;
}
// How far an object's radar reaches, 0 for none (T-1103), from its
// GameObject class (GetObjInfo Get_GOClass) and its ODF as ODF.md has it:
// craft and pilots [CraftClass] rangeScan, 200 when unset; a deployed morph
// tank its own [MorphTankClass] rangeScan first (that block is not
// inherited); a comm vehicle the larger of that and [CommVehicleClass] (or
// [CommVehicleHClass]) rangeScan, 300 when unset; comm bunkers
// [CommBunkerClass] rangeScan, 300 when unset; comm towers [CommTowerClass]
// rangeScan; motion sensors [MotionSensorClass] rangeScan, 500 when unset.
// Other buildings have no radar. read(block, inherited) gives the text of
// the ODF's [block] rangeScan ("" when unset), through the ODFs its
// classLabel names when inherited.
template<class Read> float RadarRange(const char *goClass, bool craft, bool deployed, Read &&read)
{
	const char *cls = goClass ? goClass : "";
	const auto is = [cls](const char *name) { return _stricmp(cls, name) == 0; };
	const auto scan = [&read](const char *block, bool inherited, float unset) {
		float v = 0.0f;
		return ParseScan(read(block, inherited), v) ? v : unset;
	};
	if(is("CLASS_COMMBUNKER")) return scan("CommBunkerClass", true, 300.0f);
	if(is("CLASS_COMMTOWER")) return scan("CommTowerClass", true, 0.0f);
	if(is("CLASS_MOTIONSENSOR")) return scan("MotionSensorClass", true, 500.0f);
	if(!craft) return 0.0f;
	float v = 0.0f;
	if(deployed && is("CLASS_MORPHTANK") && ParseScan(read("MorphTankClass", false), v)) return v;
	const float own = scan("CraftClass", true, 200.0f);
	if(is("CLASS_COMMVEHICLE"))
	{
		float comm = 300.0f;
		if(!ParseScan(read("CommVehicleClass", true), comm)) ParseScan(read("CommVehicleHClass", true), comm);
		return (std::max)(own, comm);
	}
	return own;
}

class Fog;
inline Fog *&Active() { static Fog *fog = nullptr; return fog; }
// The game image the catcher hands the call on to: kept after Remove, so a
// catcher still called (a hook laid over ours that Remove left) works.
inline unsigned char *&StockImage() { static unsigned char *image = nullptr; return image; }

class Fog {
	unsigned char *image_ = nullptr, *call_ = nullptr;
	unsigned char saved_[5] = {};
	std::vector<std::uint32_t> source_, out_;
	const void *sourceBitmap_ = nullptr;
	int sourceW_ = 0, sourceH_ = 0;
	unsigned generation_ = 0;
	Field field_;
	std::vector<std::int32_t> pending_; // explored map from a save (T-1105), until the field exists
	int team_ = 0;                      // the local team the field is seen for
	int restore_ = 0, restoreTeam_ = 0; // 1 restored, -1 refused (another team or size); 0 nothing
	unsigned restored_ = 0, repaints_ = 0, boundsFrames_ = 0, panelFrames_ = 0;
	bool panelOnly_ = false; // the T-1096 frame from the panel alone (probe control)
	std::vector<Eye> eyes_;
	Settings settings_;
	DWORD lastPaint_ = 0;
	bool painted_ = false, rebuildAsked_ = false, dirty_ = true;
	static void __fastcall Captured(unsigned char *bitmap)
	{
		Fog *fog = Active();
		if(fog) fog->Keep(bitmap);
		using End = void (__thiscall *)(void *);
		if(StockImage()) reinterpret_cast<End>(StockImage() + kEND)(bitmap);
	}
	void Keep(unsigned char *bitmap)
	{
		if(!bitmap || !messages::Readable(bitmap, kPITCH + 4)) return;
		int w = 0, h = 0, format = 0, pitch = 0;
		std::memcpy(&w, bitmap + kWIDTH, 4); std::memcpy(&h, bitmap + kHEIGHT, 4);
		std::memcpy(&format, bitmap + kFORMAT, 4); std::memcpy(&pitch, bitmap + kPITCH, 4);
		const unsigned char *pixels = nullptr;
		std::memcpy(&pixels, bitmap + kPIXELS, sizeof(pixels));
		if(!bitmap[kEDITING] || format != kBGRA || w <= 0 || h <= 0 || w > kMAX_SIDE || h > kMAX_SIDE || pitch < w * 4 || !pixels) return;
		// MapRadar_Init makes a new bitmap each time; the map is the same until
		// the mission ends (Forget), so what was seen stays (T-1105).
		source_.resize(static_cast<size_t>(w) * h);
		for(int y = 0; y < h; ++y) std::memcpy(&source_[static_cast<size_t>(y) * w], pixels + static_cast<size_t>(y) * pitch, static_cast<size_t>(w) * 4);
		sourceBitmap_ = bitmap; sourceW_ = w; sourceH_ = h;
		++generation_;
		rebuildAsked_ = false;
		dirty_ = true;
		painted_ = false;
	}
	// The mission is over: nothing of this map may be painted on the next one.
	void Forget()
	{
		source_.clear(); out_.clear(); field_.Reset(0, 0); pending_.clear();
		restore_ = restoreTeam_ = 0; restored_ = repaints_ = boundsFrames_ = panelFrames_ = 0;
		sourceBitmap_ = nullptr; sourceW_ = sourceH_ = 0;
		painted_ = rebuildAsked_ = false; dirty_ = true;
	}
	static bool Write(unsigned char *at, const unsigned char *bytes, size_t n)
	{
		DWORD old = 0, ignored = 0;
		if(!VirtualProtect(at, n, PAGE_EXECUTE_READWRITE, &old)) return false;
		std::memcpy(at, bytes, n);
		const bool flushed = FlushInstructionCache(GetCurrentProcess(), at, n) != FALSE;
		return VirtualProtect(at, n, old, &ignored) != FALSE && flushed;
	}
	static std::uint32_t Address(const void *p) { return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(p)); }
	bool Frame_(mapfog::Frame &f)
	{
		// The map's bounds first: they hold whatever the radar panel shows.
		float bounds[4] = {};
		if(!panelOnly_ && messages::Readable(image_ + kBOUNDS, 16))
		{
			std::memcpy(bounds, image_ + kBOUNDS, 16);
			if(BoundsFrame(bounds[3], bounds[2], bounds[1], bounds[0], sourceW_, sourceH_, f)) { ++boundsFrames_; return true; }
		}
		int box[4] = {};
		float scale[4] = {};
		if(!messages::Readable(image_ + kPANEL, 16) || !messages::Readable(image_ + kSCALE, 16)) return false;
		std::memcpy(box, image_ + kPANEL, 16);
		std::memcpy(scale, image_ + kSCALE, 16);
		f.l = box[0]; f.t = box[1]; f.r = box[2]; f.b = box[3];
		f.sx = scale[0]; f.sy = scale[1]; f.ox = scale[2]; f.oy = scale[3];
		f.w = sourceW_; f.h = sourceH_;
		if(!Valid(f)) return false;
		++panelFrames_;
		return true;
	}
	// A saved explored map joins the field once the field has its size: only
	// for the team it was seen for, and only on a bitmap of its size.
	void ApplyPending()
	{
		if(pending_.empty()) return;
		restore_ = MergeSaved(field_, pending_, team_, restored_, restoreTeam_);
		pending_.clear();
	}
	// The repainted map back into the live bitmap, through the engine's own
	// edit: BeginEdit gives a CPU copy, EndEdit uploads and frees it.
	bool Upload(unsigned char *bitmap, const std::vector<std::uint32_t> &pixels)
	{
		using Edit = void (__thiscall *)(void *);
		int w = 0, h = 0, format = 0;
		std::memcpy(&w, bitmap + kWIDTH, 4); std::memcpy(&h, bitmap + kHEIGHT, 4); std::memcpy(&format, bitmap + kFORMAT, 4);
		if(w != sourceW_ || h != sourceH_ || format != kBGRA || bitmap[kEDITING] || pixels.size() != static_cast<size_t>(w) * h) return false;
		reinterpret_cast<Edit>(image_ + kBEGIN)(bitmap);
		unsigned char *copy = nullptr; int pitch = 0;
		std::memcpy(&copy, bitmap + kPIXELS, sizeof(copy)); std::memcpy(&pitch, bitmap + kPITCH, 4);
		if(copy && pitch >= w * 4)
			for(int y = 0; y < h; ++y) std::memcpy(copy + static_cast<size_t>(y) * pitch, &pixels[static_cast<size_t>(y) * w], static_cast<size_t>(w) * 4);
		reinterpret_cast<Edit>(image_ + kEND)(bitmap); // uploads (when the copy exists) and frees it
		return copy != nullptr;
	}
public:
	bool Installed() const { return call_ != nullptr; }
	const Settings &Current() const { return settings_; }
	unsigned Generation() const { return generation_; }
	unsigned Repaints() const { return repaints_; }
	unsigned BoundsFrames() const { return boundsFrames_; }
	unsigned PanelFrames() const { return panelFrames_; }
	// T-1105 trace: the engine's 2D-map flag (radar_mode handler image+0x1a96fc
	// clears it in image+0x1a9590, sets it in image+0x1a9692); -1 unreadable.
	int MapShown() const { return image_ && messages::Readable(image_ + kMAP_SHOWN, 1) ? image_[kMAP_SHOWN] : -1; }
	unsigned Seen() const { unsigned n = 0; for(std::uint8_t b : field_.seen) n += b ? 1u : 0u; return n; }
	// Probe control (VRV_FOG_TRACE=panel): the frame from the panel only, as T-1096 had it.
	void PanelOnly(bool on) { panelOnly_ = on; }
	// The local team the fog is seen for (every UI tick, before Tick).
	void Team(int local) { team_ = local; }
	// The explored map for a save: the field, or a loaded one not applied yet.
	std::vector<std::int32_t> Snapshot() const { return !pending_.empty() ? pending_ : PackSeen(field_, team_); }
	// A loaded save's explored map; applied at the next repaint.
	void Restore(std::vector<std::int32_t> data) { pending_ = std::move(data); restore_ = 0; }
	// What the last restore did, once: 1 restored (pixels), -1 refused
	// (savedTeam is the team it was seen for, 0 when unreadable), 0 nothing.
	int TakeRestore(unsigned &pixels, int &savedTeam)
	{
		const int r = restore_;
		pixels = restored_; savedTeam = restoreTeam_;
		restore_ = 0;
		return r;
	}
	// Takes the builder's EndEdit call once; the settings may change any time.
	bool Configure(const Settings &wanted, HMODULE module = GetModuleHandleW(nullptr))
	{
		const Settings next = Clamp(wanted);
		if(!Same(next, settings_)) dirty_ = true;
		settings_ = next;
		if(call_) return true;
		unsigned char *image = messages::VerifiedImage(module);
		if(!image) return false;
		static const unsigned char kBEGIN_BYTES[] = { 0x56, 0x8b, 0xf1, 0x68 }, kBEGIN_TAIL[] = { 0x8b, 0x46, 0x64 };
		static const unsigned char kEND_BYTES[] = { 0x56, 0x8b, 0xf1, 0x80, 0xbe, 0x98, 0x00, 0x00, 0x00, 0x00 };
		if(!messages::Readable(image + kCALL, 7) || !messages::Readable(image + kBEGIN, 11) || !messages::Readable(image + kEND, 10) ||
			!messages::Readable(image + kDRAW_TEST, 7)) return false;
		if(std::memcmp(image + kBEGIN, kBEGIN_BYTES, 4) || std::memcmp(image + kBEGIN + 8, kBEGIN_TAIL, 3) ||
			std::memcmp(image + kEND, kEND_BYTES, sizeof(kEND_BYTES))) return false;
		std::uint32_t flag = 0;
		std::memcpy(&flag, image + kDRAW_TEST + 2, 4);
		if(image[kDRAW_TEST] != 0x80 || image[kDRAW_TEST + 1] != 0x3d || flag != Address(image + kREBUILD) || image[kDRAW_TEST + 6] != 0) return false;
		if(image[kCALL] != 0x8b || image[kCALL + 1] != 0xce || image[kCALL + 2] != 0xe8) return false;
		// Only the stock call is taken: another hook there (another mod's, or a
		// VRV DLL whose mission never ended) is left alone, and the fog stays off.
		std::int32_t rel = 0;
		std::memcpy(&rel, image + kCALL + 3, 4);
		if(image + kCALL + 7 + rel != image + kEND) return false;
		HMODULE owner = nullptr;
		if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
			reinterpret_cast<LPCWSTR>(&Captured), &owner)) return false;
		image_ = image;
		StockImage() = image;
		Active() = this;
		unsigned char patch[5] = { 0xe8 };
		const std::int32_t mine = static_cast<std::int32_t>(Address(reinterpret_cast<const void *>(&Captured)) - Address(image + kCALL + 7));
		std::memcpy(patch + 1, &mine, 4);
		saved_[0] = 0xe8;
		const std::int32_t stock = static_cast<std::int32_t>(Address(image + kEND) - Address(image + kCALL + 7));
		std::memcpy(saved_ + 1, &stock, 4);
		if(!Write(image + kCALL + 2, patch, 5)) { image_ = nullptr; Active() = nullptr; return false; }
		call_ = image + kCALL + 2;
		return true;
	}
	// Every UI tick; gather(eyes) names where the local player's team and its
	// allies see from and how far, and runs only when the map is repainted (every
	// kREPAINT_MS). Returns true when the bitmap was repainted. What was seen
	// stays seen until the mission ends (Remove), the map rebuilt or not.
	template<class Gather> bool Tick(DWORD nowMs, Gather &&gather)
	{
		if(!call_ || !image_ || !messages::Readable(image_ + kBITMAP, 4)) return false;
		unsigned char *bitmap = nullptr;
		std::memcpy(&bitmap, image_ + kBITMAP, sizeof(bitmap));
		if(!bitmap || !messages::Readable(bitmap, kPITCH + 4)) return false;
		if(bitmap != sourceBitmap_)
		{
			// Built before VRV took the call: have the map radar build it again.
			if(settings_.on && !rebuildAsked_ && messages::Readable(image_ + kREBUILD, 1)) { image_[kREBUILD] = 1; rebuildAsked_ = true; }
			return false;
		}
		if(!settings_.on)
		{
			if(!painted_) return false;
			painted_ = false;
			return Upload(bitmap, source_);
		}
		if(!dirty_ && nowMs - lastPaint_ < kREPAINT_MS) return false;
		mapfog::Frame f;
		if(!Frame_(f)) return false;
		dirty_ = false; lastPaint_ = nowMs; // a failed upload tries again a repaint later
		if(field_.w != f.w || field_.h != f.h) field_.Reset(f.w, f.h);
		ApplyPending();
		eyes_.clear();
		gather(eyes_);
		field_.BeginLook();
		for(const Eye &e : eyes_) field_.Reveal(f, e.x, e.z, Sight(e, settings_));
		Paint(source_, field_, settings_, out_);
		if(!Upload(bitmap, out_)) return false;
		painted_ = true;
		++repaints_;
		return true;
	}
	bool Remove()
	{
		if(!call_) return true;
		std::int32_t rel = 0;
		std::memcpy(&rel, call_ + 1, 4);
		const std::int32_t mine = static_cast<std::int32_t>(Address(reinterpret_cast<const void *>(&Captured)) - Address(call_ + 5));
		if(rel == mine && !Write(call_, saved_, 5)) return false; // another DLL's catcher now: leave it
		// The bitmap is not painted back: at the mission's end it may be gone
		// already, and the next map builds its own.
		if(Active() == this) Active() = nullptr;
		call_ = nullptr; image_ = nullptr;
		Forget();
		return true;
	}
};
inline Fog fog;

} }
