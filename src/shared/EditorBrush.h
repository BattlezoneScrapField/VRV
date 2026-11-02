#pragma once
// The editor's own height, colour and texture brushes on every slice at
// once (T-476, T-486): with Live brush on in the Mirror tab, each touch of
// the brush is copied round the map's centre into the other slices while the
// player paints, by the engine's own calls (EngineEditorBrush.h), so no Save
// and no restart.
//
// The slice under the brush's middle is the source of a touch. After the
// editor's brush has changed its cells, every point the copies cover takes
// the value of its source point (TerrainShape.h Fold): halves, quarters and
// quarter turns land on points and copy exactly, other angles take the
// value between the source's four points (a colour channel by channel).
// Points of the source slice are never written, so a brush across a seam
// leaves a clean mirror there.
//
// Cells are the engine's: a point every 2 m, cell (x, z) at world (2x, 2z),
// the map's points from its world bounds (a 2048 m map: -512 .. 511).
#include <algorithm>
#include <cmath>
#include <vector>
#include "TerrainShape.h"

namespace vrv { namespace brush {

// A rectangle of cells, both ends in.
struct Cells
{
	int x0 = 0, z0 = 0, x1 = -1, z1 = -1;
	bool Empty() const { return x1 < x0 || z1 < z0; }
};
struct Write { int x, z; float height; };

// The map's points from the engine's world bounds in metres.
static inline terrain::Grid Bounds(float minX, float maxX, float minZ, float maxZ)
{
	terrain::Grid g;
	g.minX = static_cast<int>(std::floor(minX / 2.0f + 0.5f));
	g.minZ = static_cast<int>(std::floor(minZ / 2.0f + 0.5f));
	g.width = static_cast<int>(std::floor((maxX - minX) / 2.0f + 0.5f));
	g.depth = static_cast<int>(std::floor((maxZ - minZ) / 2.0f + 0.5f));
	return g;
}

// Where slice k puts the source point at offset (u, v): Fold the other way.
static inline void Unfold(const terrain::Folder &f, int k, double u, double v, double &tu, double &tv)
{
	const double local = std::fmod(terrain::Compass(u, v) - f.seam - f.source * f.width + 720.0, 360.0);
	const double b = (f.seam + k * f.width + ((f.mirror && ((k - f.source) & 1)) ? f.width - local : local)) / 57.29577951308232;
	const double r = std::sqrt(u * u + v * v);
	tu = r * std::sin(b);
	tv = r * std::cos(b);
}

// The touch's source: the slice under the middle of the brushed cells, in
// world metres for Lay.
static inline void Middle(const Cells &c, double &x, double &z)
{
	x = (c.x0 + c.x1) * 1.0; // (x0 + x1) / 2 cells, 2 m a cell
	z = (c.z0 + c.z1) * 1.0;
}

// Fold within slice k, with no angles: the source of offset (u, v) is
// (a u + b v, c u + d v), a turn or a mirror, so the matrix's transpose
// takes a source point to slice k.
struct Turn { double a, b, c, d; };
static inline Turn TurnOf(const terrain::Folder &f, int k)
{
	if(f.mirror && ((k - f.source) & 1))
	{
		const double m = (2.0 * f.seam + (f.source + k + 1) * f.width) / 57.29577951308232;
		return { -std::cos(m), std::sin(m), std::sin(m), std::cos(m) };
	}
	const double t = (f.source - k) * f.width / 57.29577951308232;
	return { std::cos(t), std::sin(t), -std::sin(t), std::cos(t) };
}

// A point a copy writes and where its value comes from, in grid points (0
// at the map's first point; may fall between points).
struct Source { int x, z; double si, sj; };

// A value between the four points round source point (si, sj): exact on a
// point, weighted between them otherwise. read(x, z) gives a point's value,
// mix(a, b, c, d, fi, fj) the one between a (x, z), b (x+1, z), c (x, z+1)
// and d (x+1, z+1).
template<class Read, class Mix>
static inline auto Sample(const terrain::Grid &g, double si, double sj, Read read, Mix mix) -> decltype(read(0, 0))
{
	si = terrain::Clamp(si, 0.0, g.width - 1.0);
	sj = terrain::Clamp(sj, 0.0, g.depth - 1.0);
	const int i = std::min(static_cast<int>(si), g.width - 2), j = std::min(static_cast<int>(sj), g.depth - 2);
	const double fi = si - i, fj = sj - j;
	const int x = g.minX + i, z = g.minZ + j;
	if(fi == 0.0 && fj == 0.0) return read(x, z);
	return mix(read(x, z), read(x + 1, z), read(x, z + 1), read(x + 1, z + 1), fi, fj);
}
static inline double Between(double a, double b, double c, double d, double fi, double fj)
{
	return (a * (1 - fi) + b * fi) * (1 - fj) + (c * (1 - fi) + d * fi) * fj;
}
// The ground's colour (0xAARRGGBB) channel by channel; a texture's weight.
static inline unsigned MixColour(unsigned a, unsigned b, unsigned c, unsigned d, double fi, double fj)
{
	unsigned out = 0;
	for(int shift = 0; shift < 32; shift += 8)
	{
		const double v = Between((a >> shift) & 0xff, (b >> shift) & 0xff, (c >> shift) & 0xff, (d >> shift) & 0xff, fi, fj);
		out |= static_cast<unsigned>(std::min(255.0, std::max(0.0, std::floor(v + 0.5)))) << shift;
	}
	return out;
}
static inline int MixWeight(int a, int b, int c, int d, double fi, double fj)
{
	return static_cast<int>(std::min(255.0, std::max(0.0, std::floor(Between(a, b, c, d, fi, fj) + 0.5))));
}

// The copies of a touch: the cells its slices cover (boxes, in cells, each
// one that holds a write) and, for each point they write, its source.
static inline std::vector<Source> Sources(const terrain::Folder &f, const terrain::Grid &g, const Cells &brushed, std::vector<Cells> &boxes)
{
	std::vector<Source> out;
	boxes.clear();
	if(brushed.Empty() || g.width < 2 || g.depth < 2) return out;
	// The brushed cells in grid points.
	const double gi0 = brushed.x0 - g.minX, gj0 = brushed.z0 - g.minZ, gi1 = brushed.x1 - g.minX, gj1 = brushed.z1 - g.minZ;
	// The source points a copy may read: the brushed cells and one round them.
	const auto Changed = [&](double si, double sj) { return si >= gi0 - 1.0 && si <= gi1 + 1.0 && sj >= gj0 - 1.0 && sj <= gj1 + 1.0; };
	// Each other slice: the box its turn of the brushed cells (and one round
	// them) covers, and in it the points of that slice whose source is there.
	// A point's own slice is Fold's (terrain::Slice), so each is written once
	// and the cells of the source slice (the brushed part of a touch over a
	// seam included) never.
	const double ci[4] = { gi0 - 1.0 - f.cx, gi1 + 1.0 - f.cx, gi1 + 1.0 - f.cx, gi0 - 1.0 - f.cx };
	const double cj[4] = { gj0 - 1.0 - f.cz, gj0 - 1.0 - f.cz, gj1 + 1.0 - f.cz, gj1 + 1.0 - f.cz };
	// Cells well inside the source slice (a slice is at most half the map,
	// so the box is when its corners are) turn into points well inside each
	// other slice: then no point's slice needs reading.
	bool inside = true;
	for(int n = 0; n < 4; ++n)
	{
		const double local = std::fmod(terrain::Compass(ci[n], cj[n]) - f.seam - f.source * f.width + 720.0, 360.0);
		inside = inside && ci[n] * ci[n] + cj[n] * cj[n] > 1e-6 && local > 1e-6 && local < f.width - 1e-6;
	}
	out.reserve(static_cast<size_t>(f.slices - 1) * static_cast<size_t>((gi1 - gi0 + 3) * (gj1 - gj0 + 3)));
	for(int k = 0; k < f.slices; ++k)
	{
		if(k == f.source) continue;
		const Turn t = TurnOf(f, k);
		double u0 = 1e300, u1 = -1e300, v0 = 1e300, v1 = -1e300;
		for(int n = 0; n < 4; ++n)
		{
			const double tu = t.a * ci[n] + t.c * cj[n], tv = t.b * ci[n] + t.d * cj[n];
			u0 = std::min(u0, tu); u1 = std::max(u1, tu);
			v0 = std::min(v0, tv); v1 = std::max(v1, tv);
		}
		Cells c;
		c.x0 = std::max(g.minX + static_cast<int>(std::floor(u0 + f.cx)) - 1, g.minX);
		c.x1 = std::min(g.minX + static_cast<int>(std::ceil(u1 + f.cx)) + 1, g.minX + g.width - 1);
		c.z0 = std::max(g.minZ + static_cast<int>(std::floor(v0 + f.cz)) - 1, g.minZ);
		c.z1 = std::min(g.minZ + static_cast<int>(std::ceil(v1 + f.cz)) + 1, g.minZ + g.depth - 1);
		if(c.Empty()) continue;
		const size_t before = out.size();
		for(int z = c.z0; z <= c.z1; ++z)
			for(int x = c.x0; x <= c.x1; ++x)
			{
				const double u = x - g.minX - f.cx, v = z - g.minZ - f.cz;
				const double si = terrain::Snap(t.a * u + t.b * v + f.cx), sj = terrain::Snap(t.c * u + t.d * v + f.cz);
				if(!Changed(si, sj) || (!inside && terrain::Slice(f, terrain::Compass(u, v)) != k)) continue;
				out.push_back({ x, z, si, sj });
			}
		if(out.size() == before) continue;
		// The box of this copy's writes.
		Cells box = { out[before].x, out[before].z, out[before].x, out[before].z };
		for(size_t w = before; w < out.size(); ++w)
		{
			box.x0 = std::min(box.x0, out[w].x);
			box.x1 = std::max(box.x1, out[w].x);
			box.z0 = std::min(box.z0, out[w].z);
			box.z1 = std::max(box.z1, out[w].z);
		}
		boxes.push_back(box);
	}
	return out;
}

// The copies' heights. height(x, z) reads the ground as the editor's brush
// left it.
template<class Height>
static inline std::vector<Write> Plan(const terrain::Folder &f, const terrain::Grid &g, const Cells &brushed, Height height, std::vector<Cells> &boxes)
{
	std::vector<Write> out;
	const std::vector<Source> sources = Sources(f, g, brushed, boxes);
	out.reserve(sources.size());
	const auto read = [&height](int x, int z) { return static_cast<double>(height(x, z)); };
	for(const Source &s : sources) out.push_back({ s.x, s.z, static_cast<float>(Sample(g, s.si, s.sj, read, Between)) });
	return out;
}

} }
