#pragma once
// The white heading stick on the map radar (T-837; T-638 and T-701 asked for
// it too). 2.0.185 draws it at the end of the minimap's view-frame pass
// (RVA1a8e08): the player's map point and a line to
//   point + (front.x, -front.z) / |front.xz| * 10 px
// (rsqrtss xmm2, xmm2; mulss xmm2, [RVA41d588] at RVA1a9171; line 0x280574 at
// RVA1a919d). 10.0 at RVA41d588 is shared by 135 loads, so the patch points
// that one load at VRV's own length instead: a share of the map radar's width
// (int L, T, R, B at RVA4aa0d8), so the stick keeps its look at any HUD scale.
// BZ1's stick reached well into the radar; the stock one is a stub.
// With the reach switch (T-847) the tip lands where the player's own radar
// ends: the craft's [CraftClass] rangeScan in metres at the map's scale.
// WorldToMap (RVA1a91c1) is x px = sx * x + ox, y px = oy - sy * z with
// float sx, sy, ox, oy at RVA828100, so sx and sy are the map's pixels per metre.
#include <windows.h>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include "EngineMessages.h"

namespace vrv { namespace mapheading {

constexpr DWORD kRSQRT = 0x1a9171;    // rsqrtss xmm2, xmm2; mulss xmm2, [abs]
constexpr DWORD kSTOCK = 0x41d588;    // 10.0f
constexpr DWORD kPANEL = 0x4aa0d8;    // the map radar's int L, T, R, B in pixels
constexpr DWORD kSCALE = 0x828100;    // WorldToMap's float sx, sy: pixels per metre
constexpr float kSTOCK_PIXELS = 10.0f;
constexpr float kDEFAULT_SCAN = 200.0f; // [CraftClass] rangeScan when the ODF has none (ODF.md)

// The stick's length in pixels: percent of the radar's width, at least the
// stock 10 px. A width the engine has not laid out yet counts as 256 px.
inline float Pixels(int percent, int width)
{
	if(percent <= 0) return kSTOCK_PIXELS;
	if(width <= 0 || width > 8192) width = 256;
	const float pixels = static_cast<float>(width) * static_cast<float>(percent > 100 ? 100 : percent) / 100.0f;
	return pixels < kSTOCK_PIXELS ? kSTOCK_PIXELS : pixels;
}

// The radar's reach on the map: metres times the map's pixels per metre (the
// mean of x and y), never past the radar's width and never under the stock
// stick. 0 when the range or the map's scale is not known yet.
inline float ReachPixels(float metres, float sx, float sy, int width)
{
	if(!(metres > 0.0f) || !(metres < 1.0e6f)) return 0.0f;
	sx = sx < 0.0f ? -sx : sx;
	sy = sy < 0.0f ? -sy : sy;
	if(!(sx > 0.0f) || !(sy > 0.0f) || !(sx < 1000.0f) || !(sy < 1000.0f)) return 0.0f;
	float pixels = metres * (sx + sy) * 0.5f;
	if(width > 0 && width <= 8192 && pixels > static_cast<float>(width)) pixels = static_cast<float>(width);
	return pixels < kSTOCK_PIXELS ? kSTOCK_PIXELS : pixels;
}
// The stick's length this frame: the radar's reach when the switch is on and
// it is known, else the share of the radar's width.
inline float Length(int percent, bool reach, float metres, float sx, float sy, int width)
{
	const float tip = reach ? ReachPixels(metres, sx, sy, width) : 0.0f;
	return tip > 0.0f ? tip : Pixels(percent, width);
}
// A craft's radar range from its rangeScan text; the class default without one.
inline float ScanRange(const char *text)
{
	if(!text || !*text) return kDEFAULT_SCAN;
	char *end = nullptr;
	const float value = std::strtof(text, &end);
	return end != text && value > 0.0f && value < 1.0e6f ? value : kDEFAULT_SCAN;
}

class Stick {
	unsigned char *image_ = nullptr, *at_ = nullptr;
	std::uint32_t saved_ = 0;
	int percent_ = 0;
	bool reach_ = false;
	float metres_ = 0.0f;
	volatile float length_ = kSTOCK_PIXELS;
	bool liveVerified_ = false;
	static bool Write(unsigned char *at, std::uint32_t value)
	{
		DWORD old = 0, ignored = 0;
		if(!VirtualProtect(at, 4, PAGE_EXECUTE_READWRITE, &old)) return false;
		std::memcpy(at, &value, 4);
		const bool flushed = FlushInstructionCache(GetCurrentProcess(), at, 4) != FALSE;
		return VirtualProtect(at, 4, old, &ignored) != FALSE && flushed;
	}
	int Width() const
	{
		if(!image_ || (!liveVerified_ && !messages::Readable(image_ + kPANEL, 16))) return 0;
		int box[4] = {};
		std::memcpy(box, image_ + kPANEL, sizeof(box));
		return box[2] - box[0];
	}
	bool Scale(float &sx, float &sy) const
	{
		sx = sy = 0.0f;
		if(!image_ || (!liveVerified_ && !messages::Readable(image_ + kSCALE, 8))) return false;
		std::memcpy(&sx, image_ + kSCALE, 4);
		std::memcpy(&sy, image_ + kSCALE + 4, 4);
		return true;
	}
public:
	int Percent() const { return percent_; }
	float Length() const { return length_; }
	bool Installed() const { return at_ != nullptr; }
	bool Reaching() const { return reach_; }
	// The reach switch (T-847): before Set, which installs the patch for it.
	void Reach(bool on) { reach_ = on; }
	// The player's radar range in metres, every UI tick while reaching.
	void Range(float metres) { metres_ = metres; }
	// percent of the radar's width; 0 without the reach switch gives the
	// engine's own 10 px back.
	bool Set(int percent, HMODULE module = GetModuleHandleW(nullptr))
	{
		percent_ = percent < 0 ? 0 : (percent > 100 ? 100 : percent);
		if(!percent_ && !reach_) return Remove();
		if(!at_)
		{
			unsigned char *image = messages::VerifiedImage(module);
			if(!image) return false;
			// rsqrtss xmm2, xmm2; mulss xmm2, [10.0]; movss [esp], xmm1. The
			// operand may already name the other VRV mission DLL's length (it
			// stays loaded): that one is taken over, and the stock 10.0 is
			// what goes back.
			static const unsigned char kBEFORE[] = { 0xf3,0x0f,0x52,0xd2, 0xf3,0x0f,0x59,0x15 }, kAFTER[] = { 0xf3,0x0f,0x11,0x0c,0x24 };
			const auto stock = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image + kSTOCK));
			float ten = 0.0f;
			std::uint32_t operand = 0;
			if(!messages::Readable(image + kRSQRT, 17) || std::memcmp(image + kRSQRT, kBEFORE, 8) || std::memcmp(image + kRSQRT + 12, kAFTER, 5) ||
				!messages::Readable(image + kSTOCK, 4) || (std::memcpy(&ten, image + kSTOCK, 4), ten != kSTOCK_PIXELS)) return false;
			std::memcpy(&operand, image + kRSQRT + 8, 4);
			if(operand != stock && !messages::Readable(reinterpret_cast<const void *>(static_cast<std::uintptr_t>(operand)), 4)) return false;
			// The engine keeps reading the length after the mission: the DLL stays.
			HMODULE owner = nullptr;
			if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
				reinterpret_cast<LPCWSTR>(&kSTOCK_PIXELS), &owner)) return false;
			image_ = image;
			liveVerified_ = (module == GetModuleHandleW(nullptr) &&
				messages::Readable(image + kPANEL, 16) && messages::Readable(image + kSCALE, 8));
			length_ = Pixels(percent_, Width());
			const auto own = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&length_));
			if(!Write(image + kRSQRT + 8, own)) { image_ = nullptr; liveVerified_ = false; return false; }
			at_ = image + kRSQRT + 8;
			saved_ = stock;
		}
		Follow();
		return true;
	}
	// Every UI tick: the radar's width and the map's scale can change (HUD
	// scale, layout, a new map), and so can the player's craft.
	void Follow()
	{
		if(!at_) return;
		float sx = 0.0f, sy = 0.0f;
		if(reach_) Scale(sx, sy);
		length_ = mapheading::Length(percent_, reach_, metres_, sx, sy, Width());
	}
	bool Remove()
	{
		if(!at_) return true;
		const auto own = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&length_));
		std::uint32_t now = 0;
		std::memcpy(&now, at_, 4);
		if(now == own && !Write(at_, saved_)) return false; // another DLL's length now: leave it
		at_ = nullptr;
		image_ = nullptr;
		liveVerified_ = false;
		length_ = kSTOCK_PIXELS;
		return true;
	}
};
inline Stick stick;

} }
