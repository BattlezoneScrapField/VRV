#pragma once
// A map's ground as the 2.0.185 editor saves it: the .ter, version 5
// (T-469). Read from the files the editor writes (every v5 .ter of the
// game, the Workshop items and VRV's maps reads back this way, 987 files):
//
//   "TERR", version 5, MinX, MinZ, MaxX, MaxZ (int16, in two-metre steps)
//   then one record per block of 16 x 16 points, the blocks row by row from
//   MinZ, each row from MinX. A record is a flag byte and eight layers; a
//   layer whose flag bit is set holds 16 x 16 values (x fastest), otherwise
//   one value for the whole block:
//     0  height, float (metres)                              4 bytes
//     1  colour, red green blue                              3
//     2  alpha of texture layer 1                            1
//     3  alpha of texture layer 2                            1
//     4  alpha of texture layer 3                            1
//     5  the point's flags                                   1
//     6  the block's four textures, a nibble each (base low) 2
//     7  the block's layer bits (bits 0..3 which of the four
//        it draws: 0001 base alone .. 000F all; 0100 more)    2
// Layers 6 and 7 are one value in all 1.98 million blocks of those files,
// so they are a block's, and a file with them per point is not read.
//
// A point (i, j) of the grid lies at world x = (MinX + i) * 2, z = (MinZ +
// j) * 2 (seen in play: TerrainFindFloor matched a saved file at 700 points,
// and a square raised in the file stood there after a restart). The game
// writes a layer of one value when all 256 are equal, as Write does, so a
// file read and written back is the same file (all 987).
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace vrv { namespace terrain {

static const int kBLOCK = 16;
static const int kLAYERS = 8;
static const int kLAYER_BYTES[kLAYERS] = { 4, 3, 1, 1, 1, 1, 2, 2 };

struct Grid
{
	int minX = 0, minZ = 0, width = 0, depth = 0; // width x depth points, two metres apart
	std::vector<float> height;
	std::vector<uint8_t> colour; // three a point
	std::vector<uint8_t> alpha[3];
	std::vector<uint8_t> flags;
	std::vector<uint16_t> textures, drawn; // a block each
	size_t Count() const { return static_cast<size_t>(width) * static_cast<size_t>(depth); }
	size_t At(int i, int j) const { return static_cast<size_t>(j) * static_cast<size_t>(width) + static_cast<size_t>(i); }
	int BlocksX() const { return width / kBLOCK; }
	int BlocksZ() const { return depth / kBLOCK; }
	size_t Block(int bx, int bz) const { return static_cast<size_t>(bz) * static_cast<size_t>(BlocksX()) + static_cast<size_t>(bx); }
};

static inline int16_t Int16(const std::string &b, size_t at) { return static_cast<int16_t>(static_cast<uint8_t>(b[at]) | (static_cast<uint8_t>(b[at + 1]) << 8)); }

// False for anything but a whole version 5 file of that shape.
static inline bool Read(const std::string &b, Grid &g)
{
	if(b.size() < 16 || b.compare(0, 8, std::string("TERR\x05\x00\x00\x00", 8)) != 0) return false;
	g.minX = Int16(b, 8);
	g.minZ = Int16(b, 10);
	g.width = Int16(b, 12) - g.minX;
	g.depth = Int16(b, 14) - g.minZ;
	if(g.width <= 0 || g.depth <= 0 || g.width % kBLOCK || g.depth % kBLOCK) return false;
	const size_t n = g.Count(), blocks = static_cast<size_t>(g.BlocksX()) * static_cast<size_t>(g.BlocksZ());
	g.height.assign(n, 0.0f);
	g.colour.assign(n * 3, 0);
	for(auto &a : g.alpha) a.assign(n, 0);
	g.flags.assign(n, 0);
	g.textures.assign(blocks, 0);
	g.drawn.assign(blocks, 0);
	size_t at = 16;
	for(int bz = 0; bz < g.BlocksZ(); ++bz)
		for(int bx = 0; bx < g.BlocksX(); ++bx)
		{
			if(at >= b.size()) return false;
			const unsigned flag = static_cast<uint8_t>(b[at++]);
			if(flag & 0xC0) return false;
			for(int layer = 0; layer < kLAYERS; ++layer)
			{
				const bool full = (flag >> layer) & 1;
				const size_t bytes = static_cast<size_t>(kLAYER_BYTES[layer]) * (full ? 256 : 1);
				if(at + bytes > b.size()) return false;
				if(layer >= 6)
				{
					std::memcpy(&(layer == 6 ? g.textures : g.drawn)[g.Block(bx, bz)], &b[at], 2);
					at += bytes;
					continue;
				}
				for(int k = 0; k < kBLOCK * kBLOCK; ++k)
				{
					const char *v = &b[at + (full ? static_cast<size_t>(k) * kLAYER_BYTES[layer] : 0)];
					const size_t p = g.At(bx * kBLOCK + k % kBLOCK, bz * kBLOCK + k / kBLOCK);
					switch(layer)
					{
					case 0: std::memcpy(&g.height[p], v, 4); break;
					case 1: std::memcpy(&g.colour[p * 3], v, 3); break;
					case 5: g.flags[p] = static_cast<uint8_t>(v[0]); break;
					default: g.alpha[layer - 2][p] = static_cast<uint8_t>(v[0]); break;
					}
				}
				at += bytes;
			}
		}
	return at == b.size();
}

// One point's value of a per-point layer (0..5), as the file holds it.
static inline void Value(const Grid &g, int layer, size_t p, char *out)
{
	switch(layer)
	{
	case 0: std::memcpy(out, &g.height[p], 4); break;
	case 1: std::memcpy(out, &g.colour[p * 3], 3); break;
	case 5: out[0] = static_cast<char>(g.flags[p]); break;
	default: out[0] = static_cast<char>(g.alpha[layer - 2][p]); break;
	}
}

static inline std::string Write(const Grid &g)
{
	std::string b("TERR\x05\x00\x00\x00", 8);
	for(const int v : { g.minX, g.minZ, g.minX + g.width, g.minZ + g.depth })
	{
		b += static_cast<char>(v & 0xff);
		b += static_cast<char>((v >> 8) & 0xff);
	}
	std::string record;
	for(int bz = 0; bz < g.BlocksZ(); ++bz)
		for(int bx = 0; bx < g.BlocksX(); ++bx)
		{
			record.assign(1, '\0');
			unsigned flag = 0;
			for(int layer = 0; layer < 6; ++layer)
			{
				const int size = kLAYER_BYTES[layer];
				char first[4], v[4];
				Value(g, layer, g.At(bx * kBLOCK, bz * kBLOCK), first);
				bool same = true;
				for(int k = 1; k < kBLOCK * kBLOCK && same; ++k)
				{
					Value(g, layer, g.At(bx * kBLOCK + k % kBLOCK, bz * kBLOCK + k / kBLOCK), v);
					same = std::memcmp(first, v, size) == 0;
				}
				if(same) { record.append(first, size); continue; }
				flag |= 1u << layer;
				for(int k = 0; k < kBLOCK * kBLOCK; ++k)
				{
					Value(g, layer, g.At(bx * kBLOCK + k % kBLOCK, bz * kBLOCK + k / kBLOCK), v);
					record.append(v, size);
				}
			}
			record.append(reinterpret_cast<const char *>(&g.textures[g.Block(bx, bz)]), 2);
			record.append(reinterpret_cast<const char *>(&g.drawn[g.Block(bx, bz)]), 2);
			record[0] = static_cast<char>(flag);
			b += record;
		}
	return b;
}

} }
