// T-1086: two buildings a driven constructor puts up never share a square, and
// the rig never ends up inside one (production BuildSite.h). The world here is a
// list of taken squares; the engine's side (EngineRigBuild.h) is the live probe's.
#include "BuildSite.h"
#include <cstdio>
#include <cstdlib>
#include <vector>

using namespace vrv::buildsite;

static int checks;
static void Check(bool ok, const char *label)
{
	++checks;
	if(!ok) { std::fprintf(stderr, "FAIL: %s\n", label); std::exit(1); }
}

static constexpr float kSQUARE = 32.0f;

// What the engine does with an asked place: an even number of squares is
// centred on a grid line, an odd one in the middle of a square.
static Squares Snap(float askX, float askZ, int wide, int deep, float &x, float &z)
{
	const auto one = [](float ask, int n) {
		const float shift = n % 2 ? kSQUARE * 0.5f : 0.0f;
		return std::floor((ask - shift) / kSQUARE + 0.5f) * kSQUARE + shift;
	};
	x = one(askX, wide);
	z = one(askZ, deep);
	const int x0 = static_cast<int>(std::lround((x - wide * kSQUARE * 0.5f) / kSQUARE)) * kSTEP;
	const int z0 = static_cast<int>(std::lround((z - deep * kSQUARE * 0.5f) / kSQUARE)) * kSTEP;
	return { x0, z0, x0 + wide * kSTEP, z0 + deep * kSTEP };
}

struct Rig { float x, z, fx, fz; };

static bool Place(const Rig &rig, int wide, int deep, const std::vector<Squares> &world, Squares &site, float &x, float &z)
{
	float fx, fz;
	const Squares at = Snap(rig.x + rig.fx * 40.0f, rig.z + rig.fz * 40.0f, wide, deep, fx, fz);
	return Pick(at, fx, fz, kSQUARE, rig.x, rig.z, rig.fx, rig.fz, [&](const Squares &s, float, float) {
		for(const Squares &other : world) if(Overlap(s, other)) return false;
		return true;
	}, site, x, z);
}

int main()
{
	// The owner's picture: Kilns (2 x 2 squares) 32 m apart grew into each other.
	float x = 0, z = 0;
	const Squares first = Snap(0, 32, 2, 2, x, z), second = Snap(-32, 32, 2, 2, x, z);
	Check(first.x0 == -16 && first.x1 == 16 && first.z0 == 0 && first.z1 == 32, "a Kiln takes 64 by 64 m");
	Check(Overlap(first, second), "Kilns 32 m apart share squares");
	Check(!Overlap(first, Moved(first, -2, 0)) && !Overlap(first, Moved(first, 0, 2)), "a shared edge is no overlap");
	Check(Gap(first, kSQUARE, -14.4f, 6.0f) == 0.0f, "the rig of the picture stood inside the Kiln");
	Check(std::fabs(Gap(first, kSQUARE, 0, -10) - 10) < 0.01f && std::fabs(Gap(first, kSQUARE, 35, -4) - 5) < 0.01f, "metres to the squares");

	// The same rig: two Kilns and a spire beside them from one spot.
	{
		const Rig rig{ -14.4f, 6.0f, -0.21f, 0.978f };
		std::vector<Squares> world;
		for(int n = 0; n < 2; ++n)
		{
			Squares s;
			Check(Place(rig, 2, 2, world, s, x, z), "a Kiln finds its place");
			world.push_back(s);
		}
		Squares s;
		Check(Place(rig, 1, 1, world, s, x, z), "a spire fits beside two Kilns");
		Check(world[0].x0 == -32 && world[0].x1 == 0 && world[0].z0 == 16, "the first stands straight ahead, 26 m off");
	}

	// Any rig, any heading, any size: the first building always finds a place on
	// open ground; however many follow, none shares a square, none covers the rig.
	unsigned seed = 1086;
	const auto roll = [&seed] { seed = seed * 1664525u + 1013904223u; return static_cast<float>(seed >> 8) / 16777216.0f; };
	int placed = 0;
	for(int round = 0; round < 4000; ++round)
	{
		const float a = roll() * 6.2831853f;
		const Rig rig{ roll() * 800.0f - 400.0f, roll() * 800.0f - 400.0f, std::sin(a), std::cos(a) };
		std::vector<Squares> world;
		for(int n = 0; n < 8; ++n)
		{
			const int wide = 1 + static_cast<int>(roll() * 3.99f), deep = 1 + static_cast<int>(roll() * 3.99f);
			Squares s, again;
			float x2 = 0, z2 = 0;
			const bool ok = Place(rig, wide, deep, world, s, x, z);
			Check(ok || n > 0, "open ground has room for the first building");
			if(!ok) continue;
			Check(Place(rig, wide, deep, world, again, x2, z2) && x2 == x && z2 == z, "the same place every time");
			Check(s.x1 - s.x0 == wide * kSTEP && s.z1 - s.z0 == deep * kSTEP, "the size stays");
			for(const Squares &other : world) Check(!Overlap(s, other), "no two buildings share a square");
			const float gap = Gap(s, kSQUARE, rig.x, rig.z);
			Check(gap >= kRIG_GAP && gap <= kRIG_REACH, "the rig stands outside and near");
			Check((x - rig.x) * rig.fx + (z - rig.z) * rig.fz > 0.0f, "the building stands ahead");
			float sx, sz;
			const Squares snapped = Snap(x, z, wide, deep, sx, sz);
			Check(std::fabs(sx - x) < 0.01f && std::fabs(sz - z) < 0.01f && snapped.x0 == s.x0 && snapped.z0 == s.z0, "the engine keeps the place asked for");
			world.push_back(s);
			++placed;
		}
	}
	std::printf("%.2f buildings a spot\n", placed / 4000.0);
	Check(placed > 8000, "a rig puts up two buildings and more from one spot");

	// Everything taken: no place. Broken sizes: no place.
	Squares s;
	Check(!Pick(first, 0, 32, kSQUARE, 0, 0, 0, 1, [](const Squares &, float, float) { return false; }, s, x, z), "no free square, no place");
	Check(!Pick(Squares{}, 0, 0, kSQUARE, 0, 0, 0, 1, [](const Squares &, float, float) { return true; }, s, x, z), "no size, no place");
	const Squares plain = Around(0.0f, 40.0f, 24.0f, kSQUARE);
	Check(plain.x0 == -16 && plain.x1 == 16 && plain.z0 == 0 && plain.z1 == 32, "a building without squares of its own takes whole ones too");
	std::printf("PASS: build sites, %d checks, %d buildings\n", checks, placed);
	return 0;
}
