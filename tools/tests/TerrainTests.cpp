// The map editor's Mirror and Shape tabs without the game (T-469): the .ter
// file (TerrainFile.h), symmetry and the Smooth, Rough and Relief tools
// (TerrainShape.h), the objects' copies (ObjectSymmetry.h) and a press of
// the tabs' buttons (EditorTerrain.h) on files, a ground and objects of the
// test's own. Optional argument: a list of .ter
// files (one path a line), each read and written back byte for byte and
// mirrored.
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <string>
#include "EditorTerrain.h"

using namespace vrv::terrain;
namespace et = vrv::editorterrain;
static int checks;
static void Check(bool ok, const char *label) { ++checks; if(!ok) { std::fprintf(stderr, "FAIL: %s\n", label); std::exit(1); } }

// A grid of the test's own: every point and block different, heights
// smooth or rough.
static Grid Make(int width, int depth, int minX, int minZ, bool smooth)
{
	Grid g;
	g.minX = minX; g.minZ = minZ; g.width = width; g.depth = depth;
	const size_t n = g.Count();
	g.height.resize(n); g.colour.resize(n * 3); for(auto &a : g.alpha) a.resize(n); g.flags.resize(n);
	g.textures.resize(static_cast<size_t>(g.BlocksX()) * g.BlocksZ()); g.drawn.resize(g.textures.size());
	unsigned r = 12345;
	auto next = [&]() { r = r * 1103515245u + 12345u; return (r >> 8) & 0xffff; };
	for(int j = 0; j < depth; ++j)
		for(int i = 0; i < width; ++i)
		{
			const size_t p = g.At(i, j);
			g.height[p] = smooth ? static_cast<float>(100.0 + 8.0 * std::sin(i / 7.0) + 5.0 * std::cos(j / 5.0) + 0.05 * i) : static_cast<float>(next() % 4000) / 10.0f;
			for(int c = 0; c < 3; ++c) g.colour[p * 3 + c] = static_cast<uint8_t>(next());
			for(auto &a : g.alpha) a[p] = static_cast<uint8_t>(next());
			g.flags[p] = static_cast<uint8_t>(next() & 0x1b);
		}
	for(size_t b = 0; b < g.textures.size(); ++b) { g.textures[b] = static_cast<uint16_t>(next()); g.drawn[b] = static_cast<uint16_t>(next() & 0x10f); }
	return g;
}
static bool Same(const Grid &a, const Grid &b)
{
	return a.minX == b.minX && a.minZ == b.minZ && a.width == b.width && a.depth == b.depth && a.height == b.height && a.colour == b.colour &&
		a.alpha[0] == b.alpha[0] && a.alpha[1] == b.alpha[1] && a.alpha[2] == b.alpha[2] && a.flags == b.flags && a.textures == b.textures && a.drawn == b.drawn;
}
// The point (i, j) and (si, sj) hold the same data, the blocks theirs too.
static bool PointSame(const Grid &g, int i, int j, int si, int sj, int parts)
{
	const size_t p = g.At(i, j), q = g.At(si, sj);
	if((parts & kHEIGHTS) && g.height[p] != g.height[q]) return false;
	if((parts & kCOLOURS) && std::memcmp(&g.colour[p * 3], &g.colour[q * 3], 3)) return false;
	if((parts & kTEXTURES) && (g.alpha[0][p] != g.alpha[0][q] || g.alpha[1][p] != g.alpha[1][q] || g.alpha[2][p] != g.alpha[2][q] || g.flags[p] != g.flags[q])) return false;
	if((parts & kTEXTURES) && (g.textures[g.Block(i / kBLOCK, j / kBLOCK)] != g.textures[g.Block(si / kBLOCK, sj / kBLOCK)] ||
		g.drawn[g.Block(i / kBLOCK, j / kBLOCK)] != g.drawn[g.Block(si / kBLOCK, sj / kBLOCK)])) return false;
	return true;
}
template<class Map> static bool Invariant(const Grid &g, Map map, int parts = kALL_PARTS)
{
	for(int j = 0; j < g.depth; ++j)
		for(int i = 0; i < g.width; ++i)
		{
			int si = 0, sj = 0;
			map(i, j, si, sj);
			if(!PointSame(g, i, j, si, sj, parts)) return false;
		}
	return true;
}
// World x, z of a grid point.
static double Wx(const Grid &g, double i) { return (g.minX + i) * 2.0; }
static double Wz(const Grid &g, double j) { return (g.minZ + j) * 2.0; }
static Symmetry Sym(bool mirror, int count, double seam, double x, double z, int parts = kALL_PARTS)
{
	Symmetry s; s.mirror = mirror; s.count = count; s.seam = seam; s.x = x; s.z = z; s.parts = parts; return s;
}
static double Roughness(const Grid &g)
{
	double sum = 0.0;
	for(int j = 1; j + 1 < g.depth; ++j)
		for(int i = 1; i + 1 < g.width; ++i)
		{
			const double l = 4.0 * g.height[g.At(i, j)] - g.height[g.At(i - 1, j)] - g.height[g.At(i + 1, j)] - g.height[g.At(i, j - 1)] - g.height[g.At(i, j + 1)];
			sum += l * l;
		}
	return sum;
}

// The game for a press: one file, a ground that is the file's unless told.
struct FakeEnv
{
	typedef std::string Path;
	std::string trn = "vrv_symtest.trn", trnText = "[Size]\r\nHeightGranularity = 0.1\r\n";
	std::map<std::string, std::string> files;
	bool found = true, failStore = false;
	int restarts = 0, stores = 0;
	double camX = 0.0, camZ = 0.0;
	float offAt = -1e9f; // a ground that differs from the file at this x
	Grid ground;
	std::string Trn() { return trn; }
	bool Find(const std::string &base, Path &path) { path = "addon\\" + base + ".ter"; return found && files.count(path); }
	bool Load(const Path &path, std::string &bytes) { auto it = files.find(path); if(it == files.end()) return false; bytes = it->second; return true; }
	bool Store(const Path &path, const std::string &bytes) { if(failStore) return false; files[path] = bytes; ++stores; return true; }
	Path Undo(const Path &path) { return path + et::kUNDO_SUFFIX; }
	std::string TrnText() { return trnText; }
	float Floor(float x, float z)
	{
		const int i = static_cast<int>(std::floor(x / 2.0f + 0.5f)) - ground.minX, j = static_cast<int>(std::floor(z / 2.0f + 0.5f)) - ground.minZ;
		return ground.height[ground.At(i, j)] + (x == offAt ? 0.3f : 0.0f);
	}
	void Camera(double &x, double &z) { x = camX; z = camZ; }
	void Restart()
	{
		++restarts;
		Read(files["addon\\vrv_symtest.ter"], ground); // the map loads again with its file
	}
};
struct Vars
{
	std::map<std::string, int> v;
	Vars() { for(const auto &var : et::kVARS) v[var.name] = var.initial; }
	int operator()(const char *name) const { auto it = v.find(name); if(it == v.end()) { std::fprintf(stderr, "FAIL: unknown variable %s\n", name); std::exit(1); } return it->second; }
};

int main(int argc, char **argv)
{
	// The file: written the game's way and read back.
	{
		const Grid g = Make(64, 48, -32, -16, false);
		const std::string bytes = Write(g);
		Grid back;
		Check(Read(bytes, back) && Same(g, back), "a grid written and read back is the same grid");
		Check(Write(back) == bytes, "and writes the same bytes");
		Grid flat = Make(32, 32, -16, -16, false);
		for(size_t p = 0; p < flat.Count(); ++p) { flat.height[p] = 50.0f; std::memset(&flat.colour[p * 3], 255, 3); for(auto &a : flat.alpha) a[p] = 0; flat.flags[p] = 0; }
		Check(Write(flat).size() == 16 + 4 * 16, "a flat block is 16 bytes, as the game writes it");
		Check(!Read(bytes.substr(0, bytes.size() - 1), back), "a short file is refused");
		Check(!Read(bytes + "x", back), "a long file is refused");
		std::string v4 = bytes; v4[4] = 4;
		Check(!Read(v4, back), "another version is refused");
		std::string perPoint = Write(flat); perPoint[16] = static_cast<char>(0x40);
		Check(!Read(perPoint, back), "textures per point (never seen) are refused, not lost");
		std::string odd = bytes; odd[12] = static_cast<char>(odd[12] + 1);
		Check(!Read(odd, back), "bounds not in whole blocks are refused");
	}

	// Exact symmetry: lines along block edges and quarter turns, on a map
	// whose centre is not the world's origin.
	{
		const int parts = kALL_PARTS;
		const Grid base = Make(64, 64, -16, -48, false);
		const double cx = Wx(base, 31.5), cz = Wz(base, 31.5);
		Grid g = base;
		Check(Symmetrize(g, Sym(true, 1, 0, cx + 20, cz + 3)), "mirror left and right");
		Check(Invariant(g, [](int i, int j, int &si, int &sj) { si = 63 - i; sj = j; }), "east copied to the west, point for point and block for block");
		bool kept = true;
		for(int j = 0; j < 64; ++j) for(int i = 32; i < 64; ++i) kept = kept && PointSame(g, i, j, i, j, parts) && g.height[g.At(i, j)] == base.height[base.At(i, j)];
		Check(kept, "the source half is left as it was");
		Grid twice = g;
		Symmetrize(twice, Sym(true, 1, 0, cx + 20, cz + 3));
		Check(Same(twice, g), "mirroring a mirrored map changes nothing");
		g = base;
		Symmetrize(g, Sym(true, 1, 0, cx - 20, cz));
		bool west = true;
		for(int j = 0; j < 64; ++j) for(int i = 0; i < 32; ++i) west = west && g.height[g.At(i, j)] == base.height[base.At(i, j)];
		Check(west && Invariant(g, [](int i, int j, int &si, int &sj) { si = 63 - i; sj = j; }), "the camera in the west copies the west");
		g = base;
		Symmetrize(g, Sym(true, 1, 90, cx, cz + 30));
		Check(Invariant(g, [](int i, int j, int &si, int &sj) { si = i; sj = 63 - j; }), "a seam to the east mirrors north and south");
		g = base;
		Symmetrize(g, Sym(false, 2, 0, cx + 10, cz + 10));
		Check(Invariant(g, [](int i, int j, int &si, int &sj) { si = 63 - i; sj = 63 - j; }), "two turned copies: point symmetry");
		g = base;
		Symmetrize(g, Sym(false, 4, 0, cx + 10, cz + 30));
		Check(Invariant(g, [](int i, int j, int &si, int &sj) { si = 63 - j; sj = i; }), "four turned copies: a quarter turn maps the map onto itself");
		g = base;
		Symmetrize(g, Sym(true, 2, 0, cx + 10, cz + 30));
		Check(Invariant(g, [](int i, int j, int &si, int &sj) { si = 63 - i; sj = j; }) && Invariant(g, [](int i, int j, int &si, int &sj) { si = i; sj = 63 - j; }), "two mirror lines: four mirrored quarters");
		g = base;
		Symmetrize(g, Sym(true, 4, 0, cx + 10, cz + 30));
		Check(Invariant(g, [](int i, int j, int &si, int &sj) { si = j; sj = i; }) && Invariant(g, [](int i, int j, int &si, int &sj) { si = 63 - i; sj = j; }) &&
			Invariant(g, [](int i, int j, int &si, int &sj) { si = 63 - j; sj = i; }), "four mirror lines: eight mirrored wedges (a kaleidoscope)");
		g = base;
		Symmetrize(g, Sym(true, 1, 45, cx + 30, cz + 10));
		Check(Invariant(g, [](int i, int j, int &si, int &sj) { si = j; sj = i; }, kHEIGHTS | kCOLOURS), "a diagonal seam mirrors across the diagonal");
		g = base;
		Symmetrize(g, Sym(true, 1, 0, cx + 20, cz, kHEIGHTS));
		Check(g.colour == base.colour && g.alpha[0] == base.alpha[0] && g.textures == base.textures && Invariant(g, [](int i, int j, int &si, int &sj) { si = 63 - i; sj = j; }, kHEIGHTS),
			"only the ground: colours and textures stay");
		g = base;
		Check(!Symmetrize(g, Sym(false, 1, 0, cx, cz)) && Same(g, base), "one turned copy is nothing to do");
		g = base;
		Symmetrize(g, Sym(false, 4, 0, cx - 10, cz - 30));
		bool sw = true;
		for(int j = 0; j < 32; ++j) for(int i = 0; i < 32; ++i) sw = sw && g.height[g.At(i, j)] == base.height[base.At(i, j)];
		Check(sw && Invariant(g, [](int i, int j, int &si, int &sj) { si = 63 - j; sj = i; }), "the camera in the south-west turns the south-west round");
		Grid wide = Make(96, 64, -48, -32, false);
		Symmetrize(wide, Sym(true, 1, 0, Wx(wide, 80), Wz(wide, 10)));
		Check(Invariant(wide, [](int i, int j, int &si, int &sj) { si = 95 - i; sj = j; }), "a map wider than deep mirrors about its own middle");
		Grid wideTurn = Make(96, 64, -48, -32, false);
		Symmetrize(wideTurn, Sym(false, 2, 0, Wx(wideTurn, 80), Wz(wideTurn, 50)));
		Check(Invariant(wideTurn, [](int i, int j, int &si, int &sj) { si = 95 - i; sj = 63 - j; }), "and turns about it");
	}

	// Other angles: sampled from the source, textures a block at a time.
	{
		const Grid base = Make(128, 128, -64, -64, true);
		for(const int count : { 3, 5, 6, 7, 12, 32 })
			for(const bool mirror : { false, true })
			{
				Grid g = base;
				const Symmetry s = Sym(mirror, count, 10, 15, 60);
				Check(Symmetrize(g, s), "a symmetry of any count");
				Folder f;
				Lay(g, s, f);
				double worst = 0.0;
				bool blocks = true;
				for(int j = 0; j < 128; ++j)
					for(int i = 0; i < 128; ++i)
					{
						double su, sv;
						const bool moved = Fold(f, i - f.cx, j - f.cz, su, sv);
						const double expect = moved ? HeightAt(base, Snap(su + f.cx), Snap(sv + f.cz)) : base.height[base.At(i, j)];
						worst = std::max(worst, std::fabs(expect - g.height[g.At(i, j)]));
					}
				for(int bz = 0; bz < 8; ++bz)
					for(int bx = 0; bx < 8; ++bx)
					{
						double su, sv;
						Fold(f, bx * 16 + 7.5 - f.cx, bz * 16 + 7.5 - f.cz, su, sv);
						const int sbx = static_cast<int>(Clamp(std::floor(Snap(su + f.cx) / 16), 0, 7)), sbz = static_cast<int>(Clamp(std::floor(Snap(sv + f.cz) / 16), 0, 7));
						blocks = blocks && g.textures[g.Block(bx, bz)] == base.textures[base.Block(sbx, sbz)];
						// Every point's alpha comes from inside that block.
						for(int k = 0; k < 256 && blocks; ++k)
						{
							const size_t p = g.At(bx * 16 + k % 16, bz * 16 + k / 16);
							bool inside = false;
							for(int q = 0; q < 256 && !inside; ++q)
							{
								const size_t s2 = base.At(sbx * 16 + q % 16, sbz * 16 + q / 16);
								inside = base.alpha[0][s2] == g.alpha[0][p] && base.alpha[1][s2] == g.alpha[1][p] && base.alpha[2][s2] == g.alpha[2][p] && base.flags[s2] == g.flags[p];
							}
							blocks = inside;
						}
					}
				Check(worst < 1e-4, "each point holds its source's ground");
				Check(blocks, "a block's textures and alphas come from one source block");
				// The slices look alike: a point and its turned twin, inside the circle.
				const double turn = (mirror ? 2.0 : 1.0) * 360.0 / (mirror ? 2 * count : count) / 57.29577951308232;
				double twin = 0.0;
				for(int j = 0; j < 128; j += 3)
					for(int i = 0; i < 128; i += 3)
					{
						const double u = i - 63.5, v = j - 63.5, r = std::sqrt(u * u + v * v);
						if(r > 55.0) continue;
						// Not beside a seam: copies meet there with a step, which a
						// sample between points would mix differently in the twin.
						const double local = std::fmod(Compass(u, v) - f.seam + 720.0, f.width);
						if(std::min(local, f.width - local) / 57.29577951308232 * r < 3.0) continue;
						const double tu = u * std::cos(turn) + v * std::sin(turn), tv = v * std::cos(turn) - u * std::sin(turn);
						twin = std::max(twin, static_cast<double>(std::fabs(HeightAt(g, i, j) - HeightAt(g, tu + 63.5, tv + 63.5))));
					}
				Check(twin < 0.5, "a turned twin holds nearly the same ground (smooth source)");
			}
	}

	// Smooth, Rough and Relief.
	{
		Shape s; s.strength = 100; s.grain = 16; s.seed = 7; s.limit = 3200.0f;
		Grid flat = Make(64, 64, -32, -32, false);
		for(float &h : flat.height) h = 25.0f;
		Grid g = flat;
		Smooth(g, s);
		Check(g.height == flat.height, "smoothing flat ground leaves it flat");
		Grid rough = Make(64, 64, -32, -32, false);
		g = rough;
		Smooth(g, s);
		Check(Roughness(g) < Roughness(rough) * 0.05, "Smooth takes the bumps out");
		s.strength = 0;
		g = rough;
		Smooth(g, s);
		Check(g.height == rough.height, "at no strength nothing moves");
		s.strength = 60; s.contrast = 40; s.softness = 20;
		g = flat;
		Rough(g, s, 1, nullptr);
		double most = 0.0;
		for(const float h : g.height) most = std::max(most, std::fabs(h - 25.0));
		Check(most > 0.5 && most <= 0.6 * 16 * 0.5 + 1e-3, "Rough + raises bumps up to half the grain at full strength");
		Grid again = flat;
		Rough(again, s, 1, nullptr);
		Check(again.height == g.height, "the same seed makes the same bumps");
		Rough(g, s, -1, nullptr);
		double back = 0.0;
		for(const float h : g.height) back = std::max(back, std::fabs(h - 25.0));
		Check(back < 1e-3, "Rough - takes the same bumps away");
		Shape other = s; other.seed = 8;
		Grid seeded = flat;
		Rough(seeded, other, 1, nullptr);
		Check(seeded.height != again.height, "another map's seed makes other bumps");
		// Rough keeps a mirrored map mirrored.
		Grid mirrored = Make(64, 64, -32, -32, false);
		const Symmetry m = Sym(true, 2, 0, 20, 20);
		Symmetrize(mirrored, m);
		Folder keep;
		Lay(mirrored, m, keep);
		Rough(mirrored, s, 1, &keep);
		Check(Invariant(mirrored, [](int i, int j, int &si, int &sj) { si = 63 - i; sj = j; }, kHEIGHTS) &&
			Invariant(mirrored, [](int i, int j, int &si, int &sj) { si = i; sj = 63 - j; }, kHEIGHTS), "Rough with Keep symmetry stays symmetric");
		// Relief.
		Grid relief = Make(32, 32, -16, -16, false);
		double mean = 0.0;
		for(const float h : relief.height) mean += h;
		mean /= relief.Count();
		Shape r; r.strength = 100; r.limit = 3200.0f;
		g = relief;
		Relief(g, r, 1);
		bool doubled = true;
		for(size_t p = 0; p < g.Count(); ++p) doubled = doubled && std::fabs((g.height[p] - mean) - 2.0 * (relief.height[p] - mean)) < 1e-2;
		Check(doubled, "Relief + at full strength doubles every height's distance from the mean");
		g = relief;
		Relief(g, r, -1);
		bool level = true;
		for(const float h : g.height) level = level && std::fabs(h - mean) < 1e-2;
		Check(level, "Relief - at full strength levels the map at its mean");
		r.limit = 10.0f;
		g = relief;
		Relief(g, r, 1);
		bool limited = true;
		for(const float h : g.height) limited = limited && h <= 10.0f && h >= -10.0f;
		Check(limited, "heights stay within the map's limit");
		Check(HeightLimit(0.1f) == 3200.0f && HeightLimit(0.08f) == 2560.0f && HeightLimit(0.0f) == 3200.0f, "the limit follows the height step");
	}

	// The tabs' settings and texts.
	{
		for(int i = 0; i < et::kVAR_COUNT; ++i)
		{
			const auto &v = et::kVARS[i];
			Check(v.low <= v.initial && v.initial <= v.high, "each variable starts inside its range");
			for(int k = 0; k < i; ++k) Check(std::strcmp(v.name, et::kVARS[k].name) != 0, "variable names differ");
		}
		Check(et::kVARS[et::kV_ACTION].high == et::kUNDO_OBJECTS, "the action variable holds every button");
		Check(et::kMIRROR_PAGE == 13 && et::kSHAPE_PAGE == 14, "pages after the Sun and Light/Fog tabs");
		for(int o = et::kDONE; o <= et::kSTALE_UNDO; ++o)
		{
			for(const et::Action a : { et::kSYMMETRY, et::kUNDO })
			{
				char one[64], two[64];
				et::Status(static_cast<et::Outcome>(o), a, one, two, sizeof(one));
				Check(one[0] && std::strlen(one) <= 34 && std::strlen(two) <= 34, "status lines fit the window (34 characters)");
			}
			for(const et::Action a : { et::kOBJECTS, et::kUNDO_OBJECTS })
			{
				char one[64], two[64];
				et::ObjectReport big;
				big.built = big.removed = big.restored = big.failed = 4096;
				et::ObjectStatus(static_cast<et::Outcome>(o), a, big, one, two, sizeof(one));
				Check(one[0] && std::strlen(one) <= 34 && std::strlen(two) <= 34, "the objects' status lines fit the window, counts and all");
			}
		}
		Grid bounds; bounds.minX = -512; bounds.minZ = -512; bounds.width = 1024; bounds.depth = 1024;
		char line[64];
		et::SourceLine(bounds, Sym(true, 32, 0, -1000, 900), line, sizeof(line));
		// The camera north-west of the centre: compass 312 deg, wedge 56 of 64 (5.625 deg each).
		Check(std::strlen(line) <= 34 && !std::strcmp(line, "Source 56/64: camera at 312 deg"), "the source line names the wedge under the camera");
		et::SourceLine(bounds, Sym(false, 1, 0, 0, 0), line, sizeof(line));
		Check(std::strstr(line, "2 copies") != nullptr, "the source line says a turn needs two copies");
		Check(et::Base("C:\\x\\addon\\vrv_symtest.TRN") == "vrv_symtest" && et::Base("map.trn") == "map" && et::Base(nullptr).empty(), "the map's name from its .trn");
		Check(std::fabs(et::Granularity("[Size]\r\nMetersPerGrid = 8.0\r\nHeightGranularity = 0.08\r\n") - 0.08f) < 1e-6 && et::Granularity("[Size]\r\n") == 0.1f &&
			et::Granularity("MyHeightGranularity = 5\r\n") == 0.1f, "the height step from the .trn");
		Check(et::Seed("Map") == et::Seed("map") && et::Seed("map") != et::Seed("map2"), "the seed is the map's name");
	}

	// A press, on files and a ground of the test's own.
	{
		const Grid base = Make(64, 64, -32, -32, false);
		auto Fresh = [&]() {
			FakeEnv env;
			env.files["addon\\vrv_symtest.ter"] = Write(base);
			env.ground = base;
			env.camX = 30; env.camZ = 5;
			return env;
		};
		Vars vars;
		et::Report report;
		FakeEnv env = Fresh();
		Check(et::Press(env, et::kSYMMETRY, vars, report) == et::kDONE && env.restarts == 1, "Mirror changes the saved map and restarts it");
		Check(env.files["addon\\vrv_symtest.ter.vrvundo"] == Write(base) && report.compared == 64 * 64 && report.differ == 0, "the map as it was is kept for Undo, every point checked");
		Grid now;
		Check(Read(env.files["addon\\vrv_symtest.ter"], now) && Invariant(now, [](int i, int j, int &si, int &sj) { si = 63 - i; sj = j; }), "the saved ground is mirrored");
		Check(et::Press(env, et::kUNDO, vars, report) == et::kDONE && env.files["addon\\vrv_symtest.ter"] == Write(base), "Undo puts the map back");
		Check(et::Press(env, et::kUNDO, vars, report) == et::kDONE && Read(env.files["addon\\vrv_symtest.ter"], now) && now.height[now.At(0, 5)] == now.height[now.At(63, 5)],
			"a second Undo redoes");
		env = Fresh();
		env.offAt = 10.0f;
		Check(et::Press(env, et::kSYMMETRY, vars, report) == et::kUNSAVED && env.stores == 0 && env.restarts == 0 && report.differ == 64,
			"an edit not saved stops it: nothing written, no restart");
		env = Fresh();
		const et::Outcome firstUndo = et::Press(env, et::kUNDO, vars, report);
		if(firstUndo != et::kNO_UNDO) std::fprintf(stderr, "first Undo: outcome %d, restarts %d\n", static_cast<int>(firstUndo), env.restarts);
		Check(firstUndo == et::kNO_UNDO && env.restarts == 0, "nothing to undo at first");
		env = Fresh(); env.trn = "";
		Check(et::Press(env, et::kSYMMETRY, vars, report) == et::kNO_MAP, "no map");
		env = Fresh(); env.found = false;
		Check(et::Press(env, et::kSYMMETRY, vars, report) == et::kNOT_SAVED, "a map never saved under addon");
		env = Fresh(); env.files["addon\\vrv_symtest.ter"] = "TERR";
		Check(et::Press(env, et::kSYMMETRY, vars, report) == et::kBAD_FILE, "not a version 5 .ter");
		env = Fresh(); env.failStore = true;
		Check(et::Press(env, et::kSMOOTH, vars, report) == et::kWRITE_FAILED && env.restarts == 0, "a failed write does not restart");
		Vars turn = vars; turn.v["vrv.editor.sym.mirror"] = 0; turn.v["vrv.editor.sym.count"] = 1;
		env = Fresh();
		Check(et::Press(env, et::kSYMMETRY, turn, report) == et::kNOTHING && env.stores == 0, "one turned copy writes nothing");
		Vars none = vars; none.v["vrv.editor.sym.heights"] = 0; none.v["vrv.editor.sym.colours"] = 0; none.v["vrv.editor.sym.textures"] = 0;
		env = Fresh();
		Check(et::Press(env, et::kSYMMETRY, none, report) == et::kNO_PARTS && env.stores == 0, "nothing chosen to copy writes nothing");
		// Rough + then Rough - over two restarts gives the ground back.
		env = Fresh();
		Check(et::Press(env, et::kROUGH_UP, vars, report) == et::kDONE && et::Press(env, et::kROUGH_DOWN, vars, report) == et::kDONE, "Rough + and Rough -");
		Check(Read(env.files["addon\\vrv_symtest.ter"], now), "the map reads back");
		double off = 0.0;
		for(size_t p = 0; p < now.Count(); ++p) off = std::max(off, static_cast<double>(std::fabs(now.height[p] - base.height[p])));
		Check(off < 1e-3, "Rough - after Rough + gives the ground back");
		Vars steep = vars; steep.v["vrv.editor.shape.strength"] = 500;
		env = Fresh();
		Check(et::Press(env, et::kRELIEF_DOWN, steep, report) == et::kDONE && Read(env.files["addon\\vrv_symtest.ter"], now) && now.height[0] == now.height[1],
			"settings out of range are clamped (500 % is 100 %: flat)");
		env = Fresh();
		env.trnText = "[Size]\r\nHeightGranularity = 1.0\r\n";
		env.offAt = 10.0f;
		Check(et::Press(env, et::kSYMMETRY, vars, report) == et::kDONE, "a coarse height step tolerates its own rounding");
	}

	// The objects: copies round the centre, the other slices' objects
	// replaced, Undo, on a world of the test's own.
	{
		struct FakeWorld
		{
			Grid bounds;
			bool bounded = true;
			double camX = 30.0, camZ = 5.0;
			std::map<int, Thing> objects;
			int next = 1000;
			bool Bounds(Grid &b) { b = bounds; return bounded; }
			void Camera(double &x, double &z) { x = camX; z = camZ; }
			void Things(std::vector<Thing> &t) { t.clear(); for(const auto &o : objects) t.push_back(o.second); }
			float Floor(float x, float z) { return 10.0f + 0.25f * x + 0.5f * z; } // a slope: heights follow the ground
			int Build(const Thing &kind, const Pose &p, bool label)
			{
				if(kind.odf == "broken") return 0;
				Thing t = kind;
				t.id = next++;
				t.pose = p;
				if(!label) t.label = "";
				objects[t.id] = t;
				return t.id;
			}
			void Remove(int id) { objects.erase(id); }
			bool Around(const Thing &made) { const auto it = objects.find(made.id); return it != objects.end() && it->second.odf == made.odf; }
		};
		// An upright object facing a compass heading, standing above the slope.
		auto Upright = [](double x, double above, double z, double heading) {
			const double h = heading * 0.017453292519943295;
			Pose p = {};
			p.right[0] = std::cos(h); p.right[2] = -std::sin(h);
			p.up[1] = 1.0;
			p.front[0] = std::sin(h); p.front[2] = std::cos(h);
			p.posit[0] = x; p.posit[1] = 10.0 + 0.25 * x + 0.5 * z + above; p.posit[2] = z;
			return p;
		};
		auto Add = [](FakeWorld &w, int id, const char *odf, const Pose &p, bool fixed = false) {
			Thing t; t.id = id; t.odf = odf; t.label = std::string("label_") + odf; t.team = id % 5; t.pose = p; t.fixed = fixed;
			w.objects[id] = t;
		};
		auto Heading = [](const Pose &p) { return Compass(p.front[0], p.front[2]); };
		auto Handed = [](const Pose &p) {
			// (right x up) . front: the frame's handedness.
			const double c[3] = { p.right[1] * p.up[2] - p.right[2] * p.up[1], p.right[2] * p.up[0] - p.right[0] * p.up[2], p.right[0] * p.up[1] - p.right[1] * p.up[0] };
			return c[0] * p.front[0] + c[1] * p.front[1] + c[2] * p.front[2];
		};
		auto At = [](const FakeWorld &w, const char *odf, double x, double z) -> const Thing * {
			for(const auto &o : w.objects)
				if(o.second.odf == odf && std::fabs(o.second.pose.posit[0] - x) < 1e-6 && std::fabs(o.second.pose.posit[2] - z) < 1e-6) return &o.second;
			return nullptr;
		};
		auto Fresh = [&]() {
			FakeWorld w;
			w.bounds.minX = -32; w.bounds.minZ = -32; w.bounds.width = 64; w.bounds.depth = 64; // centre (-1, -1) m
			Add(w, 1, "tank", Upright(19.0, 3.0, 9.0, 30.0));      // east: the source
			Add(w, 2, "rock", Upright(-21.0, 0.0, 4.0, 0.0));      // west: replaced
			Add(w, 3, "player", Upright(-26.0, 0.0, -1.0, 0.0), true);
			Add(w, 4, "pole", Upright(-1.0, 0.0, 19.0, 0.0));      // on the mirror line
			return w;
		};
		Vars vars;
		et::ObjectUndo undo;
		et::ObjectReport r;
		FakeWorld w = Fresh();
		Check(et::PressObjects(w, et::kOBJECTS, vars, undo, r) == et::kDONE, "Mirror the objects");
		Check(r.things == 4 && r.source == 2 && r.built == 1 && r.removed == 1 && r.same == 1 && r.failed == 0, "one copy, one object replaced, the one on the line kept single");
		const Thing *copy = At(w, "tank", -21.0, 9.0);
		Check(copy != nullptr && std::fabs(Heading(copy->pose) - 330.0) < 1e-6, "the copy stands mirrored across the line, facing the mirrored way");
		Check(copy && std::fabs(copy->pose.posit[1] - (10.0 + 0.25 * -21.0 + 0.5 * 9.0 + 3.0)) < 1e-6, "as high above the ground as the original");
		Check(copy && Handed(copy->pose) > 0.99 && std::fabs(Handed(w.objects[1].pose) - Handed(copy->pose)) < 1e-9, "a mirrored copy keeps a right-handed frame");
		Check(copy && copy->team == w.objects[1].team && copy->label.empty(), "the copy keeps the team, and gets a label of its own");
		Check(!w.objects.count(2) && w.objects.count(3) && w.objects.count(4) && w.objects.size() == 4, "the west's rock is gone, the player and the pole stay");
		// Again: the same map.
		std::vector<Thing> before;
		w.Things(before);
		Check(et::PressObjects(w, et::kOBJECTS, vars, undo, r) == et::kDONE && r.built == 1 && r.removed == 1 && w.objects.size() == before.size() &&
			At(w, "tank", -21.0, 9.0) != nullptr, "mirroring a mirrored map gives the same objects");
		// Undo the second press, then nothing.
		w = Fresh();
		undo = et::ObjectUndo();
		et::PressObjects(w, et::kOBJECTS, vars, undo, r);
		Check(et::PressObjects(w, et::kUNDO_OBJECTS, vars, undo, r) == et::kDONE && r.removed == 1 && r.restored == 1, "Undo removes the copy and builds the rock again");
		const Thing *rock = At(w, "rock", -21.0, 4.0);
		Check(rock && rock->label == "label_rock" && rock->team == 2 && !At(w, "tank", -21.0, 9.0) && w.objects.size() == 4, "the rock is back with its label and team");
		Check(et::PressObjects(w, et::kUNDO_OBJECTS, vars, undo, r) == et::kNO_UNDO, "one Undo only");
		// A restart since: the copies are gone, Undo forgets.
		w = Fresh();
		et::PressObjects(w, et::kOBJECTS, vars, undo, r);
		w.objects.erase(undo.made.at(0).id);
		Check(et::PressObjects(w, et::kUNDO_OBJECTS, vars, undo, r) == et::kSTALE_UNDO && !undo.any && !At(w, "rock", -21.0, 4.0), "after a restart Undo builds nothing");
		// Four turned copies: a quarter turn each.
		w = Fresh();
		w.camX = 20.0; w.camZ = 20.0;
		w.objects.erase(2); w.objects.erase(4);
		Vars turn = vars; turn.v["vrv.editor.sym.mirror"] = 0; turn.v["vrv.editor.sym.count"] = 4;
		// The tank is at offset (20, 10) from the centre: north-east, slice 0 of turns from north.
		Check(et::PressObjects(w, et::kOBJECTS, turn, undo, r) == et::kDONE && r.built == 3, "four turned copies: three more");
		const Thing *t90 = At(w, "tank", -1.0 + 10.0, -1.0 - 20.0), *t180 = At(w, "tank", -1.0 - 20.0, -1.0 - 10.0), *t270 = At(w, "tank", -1.0 - 10.0, -1.0 + 20.0);
		Check(t90 && t180 && t270, "each a quarter turn round the centre");
		Check(t90 && t180 && t270 && std::fabs(Heading(t90->pose) - 120.0) < 1e-6 && std::fabs(Heading(t180->pose) - 210.0) < 1e-6 && std::fabs(Heading(t270->pose) - 300.0) < 1e-6,
			"facing a quarter turn further each");
		// Eight mirrored wedges: the copies' set is the same mirrored.
		w = Fresh();
		w.objects.erase(2); w.objects.erase(4);
		w.camX = 19.0; w.camZ = 9.0;
		Vars mandala = vars; mandala.v["vrv.editor.sym.count"] = 4;
		Check(et::PressObjects(w, et::kOBJECTS, mandala, undo, r) == et::kDONE && r.built == 7, "a mandala of eight: seven copies");
		bool closed = true;
		for(const auto &o : w.objects)
			if(o.second.odf == "tank")
			{
				const double u = o.second.pose.posit[0] + 1.0, v = o.second.pose.posit[2] + 1.0;
				bool mirrorFound = false, turnFound = false;
				for(const auto &p : w.objects)
				{
					if(p.second.odf != "tank") continue;
					const double pu = p.second.pose.posit[0] + 1.0, pv = p.second.pose.posit[2] + 1.0;
					mirrorFound = mirrorFound || (std::fabs(pu + u) < 1e-6 && std::fabs(pv - v) < 1e-6);
					turnFound = turnFound || (std::fabs(pu - v) < 1e-6 && std::fabs(pv + u) < 1e-6);
				}
				closed = closed && mirrorFound && turnFound && std::fabs(std::sqrt(u * u + v * v) - std::sqrt(20.0 * 20.0 + 10.0 * 10.0)) < 1e-6;
			}
		Check(closed, "each copy's mirror image and quarter turn are copies too, all as far from the centre");
		// Off the map, too many, nothing to do, no map, a kind the game cannot build.
		w = Fresh();
		w.bounds.width = 96; w.bounds.minX = -48; // centre (-1, -1), 190 m wide, 126 m deep
		w.objects.clear();
		Add(w, 1, "tank", Upright(80.0, 0.0, 0.0, 0.0));
		w.camX = 80.0; w.camZ = 0.0;
		Check(et::PressObjects(w, et::kOBJECTS, turn, undo, r) == et::kDONE && r.built == 1 && r.outside == 2, "quarter turns that leave a wide map are not built");
		w = Fresh();
		w.objects.clear();
		for(int i = 0; i < 4097; ++i) Add(w, 10 + i, "tank", Upright(5.0 + (i % 50) * 0.5, 0.0, -20.0 + (i / 50) * 0.5, 0.0));
		Check(et::PressObjects(w, et::kOBJECTS, vars, undo, r) == et::kTOO_MANY && w.objects.size() == 4097, "over 4096 copies: nothing changes");
		w = Fresh();
		Vars one = vars; one.v["vrv.editor.sym.mirror"] = 0; one.v["vrv.editor.sym.count"] = 1;
		Check(et::PressObjects(w, et::kOBJECTS, one, undo, r) == et::kNOTHING && w.objects.size() == 4, "one turned copy: nothing changes");
		w = Fresh(); w.bounded = false;
		Check(et::PressObjects(w, et::kOBJECTS, vars, undo, r) == et::kNO_MAP && w.objects.size() == 4, "no map bounds: nothing changes");
		w = Fresh();
		w.objects[1].odf = "broken";
		Check(et::PressObjects(w, et::kOBJECTS, vars, undo, r) == et::kDONE && r.failed == 1 && r.built == 0, "a copy the game cannot build is counted");
		// A tilted object stays tilted, mirrored.
		Pose tilted = Upright(19.0, 0.0, 9.0, 0.0);
		tilted.up[0] = 0.6; tilted.up[1] = 0.8; tilted.right[0] = 0.8; tilted.right[1] = -0.6;
		Grid b; b.minX = -32; b.minZ = -32; b.width = 64; b.depth = 64;
		Folder f;
		Lay(b, Sym(true, 1, 0, 30, 5), f);
		const Pose m = PoseIn(b, f, 1, tilted, [](double, double) { return 0.0; });
		Check(std::fabs(m.up[0] + 0.6) < 1e-9 && std::fabs(m.up[1] - 0.8) < 1e-9 && Handed(m) > 0.99, "a tilted object leans the mirrored way");
	}

	// The game's own files: read and written back byte for byte, mirrored.
	if(argc > 1)
	{
		std::ifstream list(argv[1]);
		std::string path;
		int files = 0;
		while(std::getline(list, path))
		{
			std::ifstream f(path, std::ios::binary);
			const std::string bytes((std::istreambuf_iterator<char>(f)), {});
			if(bytes.size() < 8 || bytes[4] != 5) continue;
			Grid g;
			Check(Read(bytes, g) && Write(g) == bytes, path.c_str());
			if(files++ % 25 == 0)
			{
				Grid m = g;
				Symmetrize(m, Sym(true, 2, 0, Wx(g, g.width - 1.0), Wz(g, g.depth - 1.0)));
				Grid back;
				Check(Read(Write(m), back) && Same(back, m), "a mirrored map writes and reads back");
				const int w = g.width, d = g.depth;
				Check(Invariant(m, [w](int i, int j, int &si, int &sj) { si = w - 1 - i; sj = j; }) && Invariant(m, [d](int i, int j, int &si, int &sj) { si = i; sj = d - 1 - j; }),
					"a real map mirrors into four quarters");
			}
		}
		Check(files > 0, "the list holds version 5 files");
		std::printf("PASS: %d .ter files read and written back byte for byte\n", files);
	}
	std::printf("PASS: %d terrain checks\n", checks);
	return 0;
}
