#pragma once
// A whole map's ground changed at once (T-469): symmetry round the map's
// centre and the Smooth, Rough and Relief tools of VRV's editor tabs, on a
// Grid read from the map's .ter (TerrainFile.h). No SDK call writes the
// ground of a running map, so the editor's tabs change the saved file and
// the map is restarted (EditorTerrain.h); the live brush copies only the
// cells the editor's brush paints, by the editor's own calls (EditorBrush.h).
//
// The centre is the middle of the grid, between its two middle rows and
// columns: on a map of whole blocks every axis through it runs along block
// edges, so a mirror or a quarter turn maps points onto points and blocks
// onto blocks and copies the ground exactly. Other angles sample the source:
// heights and colours between their four points, the texture data of a
// block from one source block (its four textures and the points' alphas
// belong together; points that fall outside that block take its nearest).
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>
#include "TerrainFile.h"

namespace vrv { namespace terrain {

enum Part { kHEIGHTS = 1, kCOLOURS = 2, kTEXTURES = 4, kALL_PARTS = 7 };

// The slices: count turned copies of the source slice round the centre, or
// with mirror count mirror lines through it (2 x count wedges, each the
// mirror image of its neighbours: one line halves the map, two quarter it).
// seam is the compass direction of the first seam from the centre in
// degrees (0 north, +z; 90 east, +x), and the slice holding the world point
// x, z is the source.
struct Symmetry
{
	bool mirror = true;
	int count = 1;
	double seam = 0.0;
	double x = 0.0, z = 0.0;
	int parts = kALL_PARTS;
};
static const int kMAX_SLICES = 32;

// A symmetry laid on a grid: offsets (u, v) are in points from the centre.
struct Folder
{
	bool mirror = false;
	int slices = 0;     // wedges round the centre
	double width = 0.0; // a wedge's angle
	double seam = 0.0;
	int source = 0;
	double cx = 0.0, cz = 0.0;
};

static inline double Compass(double u, double v)
{
	const double a = std::atan2(u, v) * 57.29577951308232;
	return a < 0.0 ? a + 360.0 : a;
}
static inline int Slice(const Folder &f, double angle)
{
	const double a = std::fmod(angle - f.seam + 720.0, 360.0);
	const int k = static_cast<int>(std::floor(a / f.width));
	return k < 0 ? 0 : (k >= f.slices ? f.slices - 1 : k);
}
// False for a symmetry with nothing to copy (one turned copy).
static inline bool Lay(const Grid &g, const Symmetry &s, Folder &f)
{
	const int count = std::min(std::max(s.count, 1), kMAX_SLICES);
	if(!s.mirror && count < 2) return false;
	f.mirror = s.mirror;
	f.slices = s.mirror ? 2 * count : count;
	f.width = 360.0 / f.slices;
	f.seam = std::fmod(std::fmod(s.seam, 360.0) + 360.0, 360.0);
	f.cx = (g.width - 1) * 0.5;
	f.cz = (g.depth - 1) * 0.5;
	const double u = s.x / 2.0 - g.minX - f.cx, v = s.z / 2.0 - g.minZ - f.cz;
	f.source = (u * u + v * v < 1e-6) ? 0 : Slice(f, Compass(u, v));
	return true;
}
// The source of the point at offset (u, v); false when it is in the source.
static inline bool Fold(const Folder &f, double u, double v, double &su, double &sv)
{
	const double a = Compass(u, v);
	const int k = Slice(f, a);
	if(k == f.source) { su = u; sv = v; return false; }
	const double local = std::fmod(a - f.seam + 720.0, 360.0) - k * f.width;
	const double b = (f.seam + f.source * f.width + ((f.mirror && ((k - f.source) & 1)) ? f.width - local : local)) / 57.29577951308232;
	const double r = std::sqrt(u * u + v * v);
	su = r * std::sin(b);
	sv = r * std::cos(b);
	return true;
}
// A grid position, a hair from a point taken as the point (an exact copy).
static inline double Snap(double p) { const double q = std::floor(p + 0.5); return std::fabs(p - q) < 1e-6 ? q : p; }
static inline double Clamp(double p, double low, double high) { return p < low ? low : (p > high ? high : p); }

// The height at a grid position between points (clamped to the grid).
static inline float HeightAt(const Grid &g, double gi, double gj)
{
	gi = Clamp(gi, 0.0, g.width - 1.0);
	gj = Clamp(gj, 0.0, g.depth - 1.0);
	const int i = std::min(static_cast<int>(gi), g.width - 2 < 0 ? 0 : g.width - 2), j = std::min(static_cast<int>(gj), g.depth - 2 < 0 ? 0 : g.depth - 2);
	const double fi = gi - i, fj = gj - j;
	if(fi == 0.0 && fj == 0.0) return g.height[g.At(i, j)];
	const double h00 = g.height[g.At(i, j)], h10 = g.height[g.At(i + 1, j)], h01 = g.height[g.At(i, j + 1)], h11 = g.height[g.At(i + 1, j + 1)];
	return static_cast<float>((h00 * (1 - fi) + h10 * fi) * (1 - fj) + (h01 * (1 - fi) + h11 * fi) * fj);
}
static inline void ColourAt(const Grid &g, double gi, double gj, uint8_t *out)
{
	gi = Clamp(gi, 0.0, g.width - 1.0);
	gj = Clamp(gj, 0.0, g.depth - 1.0);
	const int i = std::min(static_cast<int>(gi), g.width - 2 < 0 ? 0 : g.width - 2), j = std::min(static_cast<int>(gj), g.depth - 2 < 0 ? 0 : g.depth - 2);
	const double fi = gi - i, fj = gj - j;
	for(int c = 0; c < 3; ++c)
	{
		const double v = (g.colour[g.At(i, j) * 3 + c] * (1 - fi) + g.colour[g.At(i + 1, j) * 3 + c] * fi) * (1 - fj) +
			(g.colour[g.At(i, j + 1) * 3 + c] * (1 - fi) + g.colour[g.At(i + 1, j + 1) * 3 + c] * fi) * fj;
		out[c] = static_cast<uint8_t>(Clamp(std::floor(v + 0.5), 0.0, 255.0));
	}
}

// Copies the source slice round the centre. False when there is nothing to
// copy.
static inline bool Symmetrize(Grid &g, const Symmetry &s)
{
	Folder f;
	if(!Lay(g, s, f) || !g.Count()) return false;
	const Grid src = g;
	double su, sv;
	if(s.parts & (kHEIGHTS | kCOLOURS))
		for(int j = 0; j < g.depth; ++j)
			for(int i = 0; i < g.width; ++i)
			{
				if(!Fold(f, i - f.cx, j - f.cz, su, sv)) continue;
				const double gi = Snap(su + f.cx), gj = Snap(sv + f.cz);
				const size_t p = g.At(i, j);
				if(s.parts & kHEIGHTS) g.height[p] = HeightAt(src, gi, gj);
				if(s.parts & kCOLOURS) ColourAt(src, gi, gj, &g.colour[p * 3]);
			}
	if(s.parts & kTEXTURES)
		for(int bz = 0; bz < g.BlocksZ(); ++bz)
			for(int bx = 0; bx < g.BlocksX(); ++bx)
			{
				const double ci = bx * kBLOCK + (kBLOCK - 1) * 0.5, cj = bz * kBLOCK + (kBLOCK - 1) * 0.5;
				Fold(f, ci - f.cx, cj - f.cz, su, sv);
				const int sbx = static_cast<int>(Clamp(std::floor(Snap(su + f.cx) / kBLOCK), 0, g.BlocksX() - 1));
				const int sbz = static_cast<int>(Clamp(std::floor(Snap(sv + f.cz) / kBLOCK), 0, g.BlocksZ() - 1));
				g.textures[g.Block(bx, bz)] = src.textures[src.Block(sbx, sbz)];
				g.drawn[g.Block(bx, bz)] = src.drawn[src.Block(sbx, sbz)];
				for(int k = 0; k < kBLOCK * kBLOCK; ++k)
				{
					const int i = bx * kBLOCK + k % kBLOCK, j = bz * kBLOCK + k / kBLOCK;
					Fold(f, i - f.cx, j - f.cz, su, sv);
					const int si = static_cast<int>(Clamp(std::floor(su + f.cx + 0.5), sbx * kBLOCK, sbx * kBLOCK + kBLOCK - 1));
					const int sj = static_cast<int>(Clamp(std::floor(sv + f.cz + 0.5), sbz * kBLOCK, sbz * kBLOCK + kBLOCK - 1));
					const size_t p = g.At(i, j), q = src.At(si, sj);
					for(int a = 0; a < 3; ++a) g.alpha[a][p] = src.alpha[a][q];
					g.flags[p] = src.flags[q];
				}
			}
	return true;
}

// The ground's height limits. How the engine keeps a height is not known
// (a saved 100 came back 100.00001 at HeightGranularity 0.1, a written
// 120.083 stood at 120.08), so the tools stay within 32000 steps of the
// map's HeightGranularity either way, as if they were 16-bit.
static inline float HeightLimit(float granularity) { return 32000.0f * (granularity > 0.0f ? granularity : 0.1f); }
static inline float Limit(float h, float limit) { return h < -limit ? -limit : (h > limit ? limit : h); }

// A three-pass box blur of the heights (near a Gaussian of about radius
// points), the edge points repeated.
static inline void Blur(const Grid &g, std::vector<float> &out, int radius)
{
	out = g.height;
	std::vector<float> line;
	for(int pass = 0; pass < 3; ++pass)
		for(int axis = 0; axis < 2; ++axis)
		{
			const int n = axis ? g.depth : g.width, lines = axis ? g.width : g.depth;
			line.resize(static_cast<size_t>(n));
			for(int l = 0; l < lines; ++l)
			{
				auto at = [&](int k) -> float & { return out[axis ? g.At(l, k) : g.At(k, l)]; };
				for(int k = 0; k < n; ++k) line[k] = at(k);
				double sum = 0.0;
				for(int k = -radius; k <= radius; ++k) sum += line[std::min(std::max(k, 0), n - 1)];
				for(int k = 0; k < n; ++k)
				{
					at(k) = static_cast<float>(sum / (2 * radius + 1));
					sum += line[std::min(k + radius + 1, n - 1)] - line[std::max(k - radius, 0)];
				}
			}
		}
}

// The tools' settings, as the editor's sliders give them.
struct Shape
{
	int strength = 50; // percent
	int grain = 16;    // metres: the size of what Smooth evens out and Rough adds
	int contrast = 0;  // percent: Rough's bumps flat-topped with steep sides at 100
	int softness = 50; // percent: Rough as one soft swell at 100, rocky at 0
	unsigned seed = 0; // the same seed and grain make the same bumps
	float limit = 3200.0f;
};
static inline int GrainPoints(const Shape &s) { return std::max(1, std::min(s.grain, 64) / 2); }
static inline double Fraction(int percent) { return std::min(std::max(percent, 0), 100) / 100.0; }

// Smooth: the heights pulled toward their blur by the strength, three times
// a press: one pull at 100 % still left most of the bumps (T-490).
static const int kSMOOTH_PASSES = 3;
static inline void Smooth(Grid &g, const Shape &s)
{
	std::vector<float> blur;
	const double t = Fraction(s.strength);
	if(t <= 0.0) return;
	for(int pass = 0; pass < kSMOOTH_PASSES; ++pass)
	{
		Blur(g, blur, std::max(1, GrainPoints(s) / 2));
		for(size_t p = 0; p < g.Count(); ++p) g.height[p] = Limit(static_cast<float>(g.height[p] + t * (blur[p] - g.height[p])), s.limit);
	}
}

// Rough: value noise of the grain's size (and finer octaves as the softness
// falls), shaped by the contrast, up to half the grain high at full
// strength; sign -1 takes the same bumps away again. With a Folder the
// noise is read at each point's source, so a symmetric map stays symmetric.
static inline double Lattice(int i, int j, int octave, unsigned seed)
{
	uint32_t h = static_cast<uint32_t>(i) * 0x8da6b343u ^ static_cast<uint32_t>(j) * 0xd8163841u ^ static_cast<uint32_t>(octave) * 0xcb1ab31fu ^ seed * 0x9e3779b9u;
	h ^= h >> 15; h *= 0x2c1b3c6du; h ^= h >> 12; h *= 0x297a2d39u; h ^= h >> 15;
	return (h & 0xffffff) / 8388607.5 - 1.0;
}
static inline double Noise(double x, double z, double spacing, int octave, unsigned seed)
{
	const double gx = x / spacing, gz = z / spacing;
	const int ix = static_cast<int>(std::floor(gx)), iz = static_cast<int>(std::floor(gz));
	double fx = gx - ix, fz = gz - iz;
	fx = fx * fx * fx * (fx * (fx * 6 - 15) + 10);
	fz = fz * fz * fz * (fz * (fz * 6 - 15) + 10);
	const double a = Lattice(ix, iz, octave, seed), b = Lattice(ix + 1, iz, octave, seed), c = Lattice(ix, iz + 1, octave, seed), d = Lattice(ix + 1, iz + 1, octave, seed);
	return (a * (1 - fx) + b * fx) * (1 - fz) + (c * (1 - fx) + d * fx) * fz;
}
static inline double Bumps(double x, double z, const Shape &s)
{
	const double soft = Fraction(s.softness), contrast = Fraction(s.contrast);
	const int octaves = 1 + static_cast<int>(std::floor(3.0 * (1.0 - soft) + 0.5));
	const double persistence = 0.5 - 0.2 * soft;
	double n = 0.0, weight = 1.0, total = 0.0, spacing = GrainPoints(s);
	for(int o = 0; o < octaves; ++o)
	{
		n += weight * Noise(x, z, spacing, o, s.seed);
		total += weight;
		weight *= persistence;
		spacing = std::max(1.0, spacing / 2.0);
	}
	n /= total;
	if(contrast > 0.0) { const double k = 4.0 * contrast; n = std::tanh(k * n) / std::tanh(k); }
	return n;
}
static inline void Rough(Grid &g, const Shape &s, int sign, const Folder *keep)
{
	const double amplitude = Fraction(s.strength) * std::min(std::max(s.grain, 2), 64) * 0.5 * (sign < 0 ? -1.0 : 1.0);
	double su, sv;
	for(int j = 0; j < g.depth; ++j)
		for(int i = 0; i < g.width; ++i)
		{
			double x = g.minX + i, z = g.minZ + j;
			if(keep)
			{
				Fold(*keep, i - keep->cx, j - keep->cz, su, sv);
				x = g.minX + Snap(su + keep->cx);
				z = g.minZ + Snap(sv + keep->cz);
			}
			const size_t p = g.At(i, j);
			g.height[p] = Limit(static_cast<float>(g.height[p] + amplitude * Bumps(x, z, s)), s.limit);
		}
}

// Relief: every height moved away from (sign 1) or toward (sign -1) the
// map's mean height by the strength; at full strength down, flat.
static inline void Relief(Grid &g, const Shape &s, int sign)
{
	if(!g.Count()) return;
	double mean = 0.0;
	for(const float h : g.height) mean += h;
	mean /= static_cast<double>(g.Count());
	const double factor = 1.0 + (sign < 0 ? -1.0 : 1.0) * Fraction(s.strength);
	for(float &h : g.height) h = Limit(static_cast<float>(mean + (h - mean) * factor), s.limit);
}

} }
