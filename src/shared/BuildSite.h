#pragma once
// T-1086: which terrain squares a building takes, and the pick of a free place
// ahead of a driven constructor. The engine keeps buildings on whole 32 m
// squares and counts a square in steps of 16 ("engine units"), so a building's
// place is four integers. No engine and no trigonometry here: every machine
// picks the same place (lockstep), and BuildSiteTests.cpp runs it as it is.
#include <algorithm>
#include <cmath>

namespace vrv { namespace buildsite {

inline constexpr int kSTEP = 16;            // engine units along one square
inline constexpr int kREACH_SQUARES = 4;    // how many squares off the first place are tried
// Between the rig's middle and the nearest edge of the building's squares: the
// hull stays outside, and there is room to go round what already stands ahead
// (42 m left a rig before two Kilns no place even for a spire).
inline constexpr float kRIG_GAP = 9.0f, kRIG_REACH = 64.0f;
inline constexpr float kAHEAD = 0.3f;       // of the way there lies ahead of the rig

// [x0, x1) by [z0, z1) in engine units, whole squares.
struct Squares { int x0 = 0, z0 = 0, x1 = 0, z1 = 0; };

inline bool Valid(const Squares &s)
{
	return s.x1 > s.x0 && s.z1 > s.z0 && s.x1 - s.x0 <= 16 * kSTEP && s.z1 - s.z0 <= 16 * kSTEP;
}
inline Squares Moved(const Squares &s, int alongX, int alongZ)
{
	return { s.x0 + alongX * kSTEP, s.z0 + alongZ * kSTEP, s.x1 + alongX * kSTEP, s.z1 + alongZ * kSTEP };
}
// A shared edge is no overlap: buildings may stand side by side.
inline bool Overlap(const Squares &a, const Squares &b)
{
	return a.x0 < b.x1 && b.x0 < a.x1 && a.z0 < b.z1 && b.z0 < a.z1;
}
// The squares a building of half metres to each side covers around (x, z).
inline Squares Around(float x, float z, float half, float square)
{
	const auto low = [square](float v) { return static_cast<int>(std::floor((v + 0.001f) / square)) * kSTEP; };
	const auto high = [square](float v) { return static_cast<int>(std::ceil((v - 0.001f) / square)) * kSTEP; };
	return { low(x - half), low(z - half), high(x + half), high(z + half) };
}
// Metres from (x, z) to the squares; 0 inside them.
inline float Gap(const Squares &s, float square, float x, float z)
{
	const float k = square / kSTEP;
	const float dx = (std::max)({ s.x0 * k - x, 0.0f, x - s.x1 * k });
	const float dz = (std::max)({ s.z0 * k - z, 0.0f, z - s.z1 * k });
	return std::sqrt(dx * dx + dz * dz);
}

// at, (x, z): where the engine puts the building asked for ahead of the rig;
// every other place is whole squares off it. The rig stands at (rigX, rigZ)
// facing (frontX, frontZ), a unit vector. free(squares, x, z) says whether a
// place may be taken. Nearest first, straight ahead before the sides.
template <class Free>
inline bool Pick(const Squares &at, float x, float z, float square, float rigX, float rigZ, float frontX, float frontZ,
	Free free, Squares &site, float &siteX, float &siteZ)
{
	if(!Valid(at) || !(square > 1.0f)) return false;
	struct Candidate { float cost; int i, j; };
	constexpr int kSIDE = 2 * kREACH_SQUARES + 1;
	Candidate list[kSIDE * kSIDE];
	int count = 0;
	const float k = square / kSTEP;
	for(int i = -kREACH_SQUARES; i <= kREACH_SQUARES; ++i)
		for(int j = -kREACH_SQUARES; j <= kREACH_SQUARES; ++j)
		{
			const Squares s = Moved(at, i, j);
			const float gap = Gap(s, square, rigX, rigZ);
			if(gap < kRIG_GAP || gap > kRIG_REACH) continue;
			const float dx = (s.x0 + s.x1) * 0.5f * k - rigX, dz = (s.z0 + s.z1) * 0.5f * k - rigZ;
			const float away = std::sqrt(dx * dx + dz * dz), ahead = dx * frontX + dz * frontZ;
			if(ahead < away * kAHEAD) continue;
			list[count++] = { away + 0.5f * std::fabs(dx * frontZ - dz * frontX), i, j };
		}
	std::sort(list, list + count, [](const Candidate &a, const Candidate &b) {
		return a.cost != b.cost ? a.cost < b.cost : a.i != b.i ? a.i < b.i : a.j < b.j; });
	for(int n = 0; n < count; ++n)
	{
		const Squares s = Moved(at, list[n].i, list[n].j);
		const float px = x + list[n].i * square, pz = z + list[n].j * square;
		if(!free(s, px, pz)) continue;
		site = s;
		siteX = px;
		siteZ = pz;
		return true;
	}
	return false;
}

} } // namespace vrv::buildsite
