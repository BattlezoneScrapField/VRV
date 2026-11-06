#ifndef VRV_BZ2_CLASSIC_H
#define VRV_BZ2_CLASSIC_H
// Battlezone II's own weapon look, 1:1 (T-663, docs/BZ2_EFFECTS.md). BZCC
// kept BZ2's weapon, ordnance and explosion ODFs by name, but drew them with
// textures of its own, dimmer and thinner (BZ2's blast, bulhit, flare,
// particle and plasma sprites carry a bright core with star rays), and with
// render sections of its own (the minigun's pale lilac tracer, where BZ2 drew
// a saturated blue trail). VRV reads both from the player's own Battlezone II
// (its paks or a folder of its files): nothing of BZ2's is in VRV's source
// or package. This header holds what needs no engine: the paks (DOCP, zlib
// entries), the textures (TGA to DDS), and the projection of a game ODF onto
// BZ2's render sections.
#include "RuntimeAi.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <tuple>
#include <vector>

namespace vrv { namespace bz2classic {

// ---- Deflate (RFC 1951) and its zlib wrapper (RFC 1950), as BZ2's paks
// store their packed entries. Written for VRV from the RFCs.
namespace inflate {
struct Bits {
	const unsigned char *data; size_t size, at = 0; uint32_t buffer = 0; int count = 0; bool bad = false;
	Bits(const unsigned char *d, size_t s) : data(d), size(s) {}
	uint32_t Take(int n) {
		while(count < n) {
			if(at >= size) { bad = true; return 0; }
			buffer |= static_cast<uint32_t>(data[at++]) << count;
			count += 8;
		}
		const uint32_t value = n ? buffer & ((1u << n) - 1u) : 0u;
		buffer >>= n;
		count -= n;
		return value;
	}
};
// A canonical Huffman code: how many codes of each length, the symbols in
// code order.
struct Code { short count[16]; short symbol[320]; };
// 0 complete, > 0 incomplete, < 0 over-subscribed.
inline int Build(Code &code, const short *length, int n) {
	for(int i = 0; i < 16; ++i) code.count[i] = 0;
	for(int s = 0; s < n; ++s) ++code.count[length[s]];
	if(code.count[0] == n) return 0;
	int left = 1;
	for(int len = 1; len < 16; ++len) {
		left <<= 1;
		left -= code.count[len];
		if(left < 0) return -1;
	}
	short offset[16];
	offset[1] = 0;
	for(int len = 1; len < 15; ++len) offset[len + 1] = static_cast<short>(offset[len] + code.count[len]);
	for(int s = 0; s < n; ++s)
		if(length[s]) code.symbol[offset[length[s]]++] = static_cast<short>(s);
	return left;
}
inline int Decode(Bits &bits, const Code &code) {
	int value = 0, first = 0, index = 0;
	for(int len = 1; len < 16; ++len) {
		value |= static_cast<int>(bits.Take(1));
		if(bits.bad) return -1;
		const int count = code.count[len];
		if(value - count < first) return code.symbol[index + (value - first)];
		index += count;
		first += count;
		first <<= 1;
		value <<= 1;
	}
	return -1;
}
static const short kLengthBase[29] = { 3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258 };
static const short kLengthExtra[29] = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0 };
static const short kDistanceBase[30] = { 1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577 };
static const short kDistanceExtra[30] = { 0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13 };
inline bool Codes(Bits &bits, std::string &out, const Code &literal, const Code &distance, size_t limit) {
	for(;;) {
		int symbol = Decode(bits, literal);
		if(symbol < 0) return false;
		if(symbol < 256) {
			if(out.size() >= limit) return false;
			out.push_back(static_cast<char>(symbol));
			continue;
		}
		if(symbol == 256) return true;
		symbol -= 257;
		if(symbol >= 29) return false;
		const size_t length = static_cast<size_t>(kLengthBase[symbol]) + bits.Take(kLengthExtra[symbol]);
		const int d = Decode(bits, distance);
		if(d < 0 || d >= 30) return false;
		const size_t back = static_cast<size_t>(kDistanceBase[d]) + bits.Take(kDistanceExtra[d]);
		if(bits.bad || back > out.size() || out.size() + length > limit) return false;
		const size_t from = out.size() - back;
		for(size_t i = 0; i < length; ++i) out.push_back(out[from + i]);
	}
}
inline bool Stored(Bits &bits, std::string &out, size_t limit) {
	bits.buffer = 0;
	bits.count = 0;
	if(bits.at + 4 > bits.size) return false;
	const unsigned length = bits.data[bits.at] | (bits.data[bits.at + 1] << 8);
	const unsigned check = bits.data[bits.at + 2] | (bits.data[bits.at + 3] << 8);
	bits.at += 4;
	if(length != (~check & 0xffffu) || bits.at + length > bits.size || out.size() + length > limit) return false;
	out.append(reinterpret_cast<const char *>(bits.data + bits.at), length);
	bits.at += length;
	return true;
}
inline bool Fixed(Bits &bits, std::string &out, size_t limit) {
	short length[288];
	for(int i = 0; i < 288; ++i) length[i] = static_cast<short>(i < 144 ? 8 : i < 256 ? 9 : i < 280 ? 7 : 8);
	Code literal, distance;
	Build(literal, length, 288);
	for(int i = 0; i < 30; ++i) length[i] = 5;
	Build(distance, length, 30);
	return Codes(bits, out, literal, distance, limit);
}
inline bool Dynamic(Bits &bits, std::string &out, size_t limit) {
	static const short kOrder[19] = { 16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15 };
	const int literals = static_cast<int>(bits.Take(5)) + 257, distances = static_cast<int>(bits.Take(5)) + 1, codes = static_cast<int>(bits.Take(4)) + 4;
	if(bits.bad || literals > 286 || distances > 30) return false;
	short length[320] = {};
	for(int i = 0; i < codes; ++i) length[kOrder[i]] = static_cast<short>(bits.Take(3));
	Code lengths;
	if(bits.bad || Build(lengths, length, 19) != 0) return false;
	int index = 0;
	while(index < literals + distances) {
		const int symbol = Decode(bits, lengths);
		if(symbol < 0) return false;
		if(symbol < 16) { length[index++] = static_cast<short>(symbol); continue; }
		short value = 0;
		int repeat;
		if(symbol == 16) {
			if(index == 0) return false;
			value = length[index - 1];
			repeat = 3 + static_cast<int>(bits.Take(2));
		}
		else if(symbol == 17) repeat = 3 + static_cast<int>(bits.Take(3));
		else repeat = 11 + static_cast<int>(bits.Take(7));
		if(bits.bad || index + repeat > literals + distances) return false;
		while(repeat--) length[index++] = value;
	}
	if(length[256] == 0) return false;
	// Incomplete codes only of a single code (as zlib allows).
	short dist[30] = {};
	for(int i = 0; i < distances; ++i) dist[i] = length[literals + i];
	Code literal, distance;
	int left = Build(literal, length, literals);
	if(left < 0 || (left > 0 && literals - literal.count[0] != 1)) return false;
	left = Build(distance, dist, distances);
	if(left < 0 || (left > 0 && distances - distance.count[0] != 1)) return false;
	return Codes(bits, out, literal, distance, limit);
}
// Raw deflate; Used: the bytes it read.
inline bool Raw(const unsigned char *data, size_t size, std::string &out, size_t limit, size_t &used) {
	Bits bits(data, size);
	uint32_t last = 0;
	do {
		last = bits.Take(1);
		const uint32_t type = bits.Take(2);
		if(bits.bad) return false;
		const bool ok = type == 0 ? Stored(bits, out, limit) : type == 1 ? Fixed(bits, out, limit) : type == 2 ? Dynamic(bits, out, limit) : false;
		if(!ok) return false;
	} while(!last);
	used = bits.at - static_cast<size_t>(bits.count / 8);
	return true;
}
inline uint32_t Adler(const std::string &bytes) {
	uint32_t a = 1, b = 0;
	for(unsigned char c : bytes) { a = (a + c) % 65521u; b = (b + a) % 65521u; }
	return (b << 16) | a;
}
} // namespace inflate

// A zlib stream of Size bytes once unpacked; false when it is not one.
inline bool Inflate(const std::string &packed, size_t size, std::string &out) {
	out.clear();
	if(packed.size() < 6 || size > 64u * 1024u * 1024u) return false;
	const auto *p = reinterpret_cast<const unsigned char *>(packed.data());
	if((p[0] & 0x0f) != 8 || ((p[0] << 8) | p[1]) % 31 != 0 || (p[1] & 0x20)) return false;
	out.reserve(size);
	size_t used = 0;
	if(!inflate::Raw(p + 2, packed.size() - 2, out, size, used) || out.size() != size) return false;
	const size_t at = 2 + used;
	if(at + 4 > packed.size()) return false;
	const uint32_t want = (static_cast<uint32_t>(p[at]) << 24) | (p[at + 1] << 16) | (p[at + 2] << 8) | p[at + 3];
	return inflate::Adler(out) == want;
}

// ---- BZ2's paks (data.pak, patch13.pak): "DOCP", version 2, the number of
// folders and where their table is, the number of files and where theirs is.
// A file: its folder (u32), its name (u8 length, no end mark), where it
// starts, its bytes in the pak and its size (u32 each); fewer bytes in the
// pak than its size: zlib.
struct PakEntry { std::string name; uint32_t offset = 0, stored = 0, size = 0; };
inline uint32_t U32(const unsigned char *p) { return p[0] | (p[1] << 8) | (p[2] << 16) | (static_cast<uint32_t>(p[3]) << 24); }
inline bool PakHeader(const std::string &head, uint32_t &files, uint32_t &table) {
	if(head.size() < 24 || head.compare(0, 4, "DOCP") != 0) return false;
	const auto *p = reinterpret_cast<const unsigned char *>(head.data());
	if(U32(p + 4) != 2) return false;
	files = U32(p + 16);
	table = U32(p + 20);
	return files > 0 && files < 200000 && table >= 24;
}
inline bool PakTable(const std::string &bytes, uint32_t files, uint64_t pakSize, std::vector<PakEntry> &entries) {
	entries.clear();
	const auto *p = reinterpret_cast<const unsigned char *>(bytes.data());
	size_t at = 0;
	for(uint32_t i = 0; i < files; ++i) {
		if(at + 5 > bytes.size()) return false;
		const size_t length = p[at + 4];
		at += 5;
		if(!length || at + length + 12 > bytes.size()) return false;
		PakEntry entry;
		entry.name = bytes.substr(at, length);
		at += length;
		entry.offset = U32(p + at);
		entry.stored = U32(p + at + 4);
		entry.size = U32(p + at + 8);
		at += 12;
		if(static_cast<uint64_t>(entry.offset) + entry.stored > pakSize) return false;
		entries.push_back(entry);
	}
	return true;
}
// An entry's file from its bytes in the pak.
inline bool Unpack(const PakEntry &entry, const std::string &stored, std::string &file) {
	if(entry.stored == entry.size) { file = stored; return stored.size() == entry.size; }
	return Inflate(stored, entry.size, file);
}

// ---- Textures: BZ2's TGA (true colour, grey or mapped, plain or run
// length) to a DDS the game draws as it is: R8G8B8A8 sRGB, every mip. sRGB:
// the game puts sRGB textures on the screen as they are and lifts UNORM ones
// (CLAUDE.md), and BZ2 drew its textures as they are. A texture without an
// alpha channel is drawn added (one one) and gets its brightest channel as
// alpha, so a section that blends by alpha shows the sprite, not its square.
struct Image { int width = 0, height = 0; bool alpha = false; std::vector<unsigned char> rgba; };
inline bool DecodeTga(const std::string &file, Image &image) {
	if(file.size() < 18) return false;
	const auto *p = reinterpret_cast<const unsigned char *>(file.data());
	const int idLength = p[0], mapType = p[1], type = p[2];
	const int mapFirst = p[3] | (p[4] << 8), mapLength = p[5] | (p[6] << 8), mapBits = p[7];
	const int width = p[12] | (p[13] << 8), height = p[14] | (p[15] << 8), bits = p[16], desc = p[17];
	if(width <= 0 || height <= 0 || width > 4096 || height > 4096) return false;
	const bool rle = type >= 9;
	const int base = rle ? type - 8 : type;
	if(base < 1 || base > 3) return false;
	size_t at = 18 + static_cast<size_t>(idLength);
	std::vector<unsigned char> palette;
	if(mapType == 1) {
		const int bytes = (mapBits + 7) / 8;
		if(bytes != 3 && bytes != 4) return false;
		if(at + static_cast<size_t>(mapLength) * bytes > file.size()) return false;
		palette.resize(static_cast<size_t>(mapFirst + mapLength) * 4, 0);
		for(int i = 0; i < mapLength; ++i) {
			const unsigned char *q = p + at + static_cast<size_t>(i) * bytes;
			unsigned char *o = &palette[static_cast<size_t>(mapFirst + i) * 4];
			o[0] = q[2]; o[1] = q[1]; o[2] = q[0]; o[3] = bytes == 4 ? q[3] : 255;
		}
		at += static_cast<size_t>(mapLength) * bytes;
	}
	else if(mapType != 0) return false;
	if((base == 1 && (palette.empty() || bits != 8)) || (base == 2 && bits != 24 && bits != 32) || (base == 3 && bits != 8)) return false;
	const int bpp = bits / 8;
	image.width = width;
	image.height = height;
	image.alpha = (base == 2 && bits == 32) || (base == 1 && mapBits == 32);
	const size_t n = static_cast<size_t>(width) * height;
	std::vector<unsigned char> read(n * 4);
	auto pixel = [&](const unsigned char *q, unsigned char *o) -> bool {
		if(base == 2) { o[0] = q[2]; o[1] = q[1]; o[2] = q[0]; o[3] = bpp == 4 ? q[3] : 255; return true; }
		if(base == 3) { o[0] = o[1] = o[2] = q[0]; o[3] = 255; return true; }
		const size_t index = q[0];
		if(index * 4 + 3 >= palette.size()) return false;
		memcpy(o, &palette[index * 4], 4);
		return true;
	};
	size_t i = 0;
	while(i < n) {
		if(!rle) {
			if(at + bpp > file.size() || !pixel(p + at, &read[i * 4])) return false;
			at += bpp;
			++i;
			continue;
		}
		if(at >= file.size()) return false;
		const unsigned head = p[at++];
		const size_t count = (head & 0x7f) + 1u;
		if(i + count > n) return false;
		if(head & 0x80) {
			unsigned char one[4];
			if(at + bpp > file.size() || !pixel(p + at, one)) return false;
			at += bpp;
			for(size_t k = 0; k < count; ++k) memcpy(&read[(i + k) * 4], one, 4);
		}
		else {
			if(at + count * bpp > file.size()) return false;
			for(size_t k = 0; k < count; ++k) if(!pixel(p + at + k * bpp, &read[(i + k) * 4])) return false;
			at += count * bpp;
		}
		i += count;
	}
	const bool top = (desc & 0x20) != 0, right = (desc & 0x10) != 0;
	image.rgba.assign(n * 4, 0);
	for(int y = 0; y < height; ++y)
		for(int x = 0; x < width; ++x) {
			const size_t from = (static_cast<size_t>(top ? y : height - 1 - y) * width + (right ? width - 1 - x : x)) * 4;
			unsigned char *o = &image.rgba[(static_cast<size_t>(y) * width + x) * 4];
			memcpy(o, &read[from], 4);
			if(!image.alpha) o[3] = (std::max)(o[0], (std::max)(o[1], o[2]));
		}
	return true;
}
inline float ToLinear(unsigned char c) {
	const float v = c / 255.0f;
	return v <= 0.04045f ? v / 12.92f : std::pow((v + 0.055f) / 1.055f, 2.4f);
}
inline unsigned char ToSrgb(float v) {
	v = v < 0.0f ? 0.0f : v > 1.0f ? 1.0f : v;
	const float s = v <= 0.0031308f ? v * 12.92f : 1.055f * std::pow(v, 1.0f / 2.4f) - 0.055f;
	return static_cast<unsigned char>(s * 255.0f + 0.5f);
}
// The DDS: a DX10 header (R8G8B8A8_UNORM_SRGB), the mips halved in linear
// light.
inline std::string Dds(const Image &image) {
	std::vector<std::vector<unsigned char>> levels{ image.rgba };
	std::vector<std::pair<int, int>> sizes{ { image.width, image.height } };
	float linear[256];
	for(int c = 0; c < 256; ++c) linear[c] = ToLinear(static_cast<unsigned char>(c));
	while(sizes.back().first > 1 || sizes.back().second > 1) {
		const int w = sizes.back().first, h = sizes.back().second;
		const int nw = (std::max)(1, w / 2), nh = (std::max)(1, h / 2);
		const auto &from = levels.back();
		std::vector<unsigned char> next(static_cast<size_t>(nw) * nh * 4);
		for(int y = 0; y < nh; ++y)
			for(int x = 0; x < nw; ++x) {
				float sum[4] = {};
				for(int dy = 0; dy < 2; ++dy)
					for(int dx = 0; dx < 2; ++dx) {
						const int sx = (std::min)(w - 1, x * 2 + dx), sy = (std::min)(h - 1, y * 2 + dy);
						const unsigned char *q = &from[(static_cast<size_t>(sy) * w + sx) * 4];
						for(int k = 0; k < 3; ++k) sum[k] += linear[q[k]];
						sum[3] += q[3];
					}
				unsigned char *o = &next[(static_cast<size_t>(y) * nw + x) * 4];
				for(int k = 0; k < 3; ++k) o[k] = ToSrgb(sum[k] / 4.0f);
				o[3] = static_cast<unsigned char>(sum[3] / 4.0f + 0.5f);
			}
		levels.push_back(std::move(next));
		sizes.push_back({ nw, nh });
	}
	std::string dds = "DDS ";
	auto put = [&dds](uint32_t v) { for(int i = 0; i < 4; ++i) dds += static_cast<char>((v >> (8 * i)) & 0xff); };
	put(124);
	put(0x1 | 0x2 | 0x4 | 0x8 | 0x1000 | 0x20000); // caps, height, width, pitch, pixel format, mip count
	put(static_cast<uint32_t>(image.height));
	put(static_cast<uint32_t>(image.width));
	put(static_cast<uint32_t>(image.width) * 4);
	put(0);
	put(static_cast<uint32_t>(levels.size()));
	for(int i = 0; i < 11; ++i) put(0);
	put(32); put(0x4); put(0x30315844); // pixel format: FourCC "DX10"
	for(int i = 0; i < 5; ++i) put(0);
	put(0x1000 | 0x400000 | 0x8); // texture, mip map, complex
	for(int i = 0; i < 4; ++i) put(0);
	put(29); put(3); put(0); put(1); put(0); // R8G8B8A8_UNORM_SRGB, 2D, one
	for(const auto &level : levels) dds.append(reinterpret_cast<const char *>(level.data()), level.size());
	return dds;
}

// ---- The ODFs. A file as its sections, kept as text: what precedes the
// first section has the name "".
struct Part { std::string name; std::vector<std::string> lines; };
struct Odf { std::vector<Part> parts; };
inline Odf ParseOdf(const std::string &text) {
	Odf odf;
	odf.parts.push_back(Part{});
	for(const auto &line : runtime::Lines(text)) {
		const auto section = runtime::Section(line);
		if(!section.empty()) odf.parts.push_back(Part{ section, { line } });
		else odf.parts.back().lines.push_back(line);
	}
	return odf;
}
inline std::string WriteOdf(const Odf &odf) {
	std::vector<std::string> lines;
	for(const auto &part : odf.parts) lines.insert(lines.end(), part.lines.begin(), part.lines.end());
	return runtime::Join(lines);
}
inline bool Has(const Odf &odf, const std::string &section) {
	for(const auto &part : odf.parts) if(part.name == section) return true;
	return false;
}
// The last value of a key (the engine reads the last), "" when missing.
inline std::string Get(const Odf &odf, const std::string &section, const std::string &key) {
	std::string value;
	for(const auto &part : odf.parts)
		if(part.name == section)
			for(const auto &line : part.lines) if(runtime::Key(line) == key) value = runtime::Value(line);
	return value;
}
inline void SetKey(Odf &odf, const std::string &section, const std::string &key, const std::string &value) {
	bool done = false;
	for(auto &part : odf.parts)
		if(part.name == section)
			for(auto &line : part.lines) if(runtime::Key(line) == key) { line = key + " = " + value + " // VRV BZ2"; done = true; }
	if(done) return;
	for(auto &part : odf.parts)
		if(part.name == section) { part.lines.insert(part.lines.begin() + 1, key + " = " + value + " // VRV BZ2"); return; }
}
inline bool StartsWith(const std::string &text, const char *prefix) { return text.compare(0, strlen(prefix), prefix) == 0; }
inline bool Digits(const std::string &text, size_t from) {
	if(from >= text.size()) return false;
	for(size_t i = from; i < text.size(); ++i) if(text[i] < '0' || text[i] > '9') return false;
	return true;
}
// A key whose value names a section ("file.section" or "section"): what a
// weapon flashes, an ordnance draws, an explosion throws, a container draws
// or emits.
inline bool RefKey(const std::string &key) {
	return key == "flashname" || key == "rendername" || key == "emitname" ||
		(StartsWith(key, "rendername") && Digits(key, 10)) || (StartsWith(key, "particleclass") && Digits(key, 13));
}
inline std::string Plain(const std::string &value) { return runtime::Lower(runtime::Unquote(runtime::Trim(value))); }
inline std::string Stem(const std::string &name) {
	const auto lower = runtime::Lower(name);
	return lower.size() > 4 && lower.compare(lower.size() - 4, 4, ".odf") == 0 ? lower.substr(0, lower.size() - 4) : lower;
}
// The classes a file of a shot holds.
inline bool Effect(const Odf &odf) { return Has(odf, "weaponclass") || Has(odf, "ordnanceclass") || Has(odf, "explosionclass"); }

static const char *const kMARK = "// VRV BZ2 effects (T-663, Bz2Classic.h)";
// BZ2's files by name ("xbulcar.odf"), "" when it has none.
using Read = std::function<std::string(const std::string &)>;

// The game's ODF Name (Game its text) drawn as BZ2 draws it: its weapon's
// flash, its ordnance's render and its explosion's particles are BZ2's, with
// every section they name copied into the file (BZ2's sections of other
// files under names of their own: "vrvbz2_<file>_<section>"). Damage, kick,
// sound, speed and every other key stay the game's. The same text when BZ2
// has nothing of the file's classes.
class Projector {
public:
	Projector(const std::string &stem, const Read &bz2) : m_Stem(stem), m_Bz2(bz2) {}
	const Odf *Bz2(const std::string &stem) {
		auto found = m_Files.find(stem);
		if(found == m_Files.end()) {
			const std::string text = m_Bz2 ? m_Bz2(stem + ".odf") : std::string();
			found = m_Files.emplace(stem, text.empty() ? Odf() : ParseOdf(text)).first;
		}
		return found->second.parts.empty() ? nullptr : &found->second;
	}
	// A reference written in BZ2's file From: its new value, the section it
	// names queued for copying; "" when it names nothing of BZ2's.
	std::string Ref(const std::string &from, const std::string &raw) {
		const auto value = Plain(raw);
		std::string file = from, section = value;
		const auto dot = value.find('.');
		if(dot != value.npos) { file = value.substr(0, dot); section = value.substr(dot + 1); }
		if(file.empty() || section.empty()) return std::string();
		const Odf *odf = Bz2(file);
		if(!odf || !Has(*odf, section)) return std::string();
		const auto key = file + "." + section;
		auto found = m_Names.find(key);
		if(found == m_Names.end()) {
			// A class section is never a drawn one: keep the game's.
			std::string dest = file == m_Stem && !(section.size() > 5 && section.compare(section.size() - 5, 5, "class") == 0) ? section : "vrvbz2_" + file + "_" + section;
			for(char &c : dest) if(!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_')) c = '_';
			found = m_Names.emplace(key, dest).first;
			m_Queue.emplace_back(file, section, dest);
		}
		return "\"" + m_Stem + "." + found->second + "\"";
	}
	std::vector<std::tuple<std::string, std::string, std::string>> &Queue() { return m_Queue; }
private:
	std::string m_Stem;
	Read m_Bz2;
	std::map<std::string, Odf> m_Files;
	std::map<std::string, std::string> m_Names;
	std::vector<std::tuple<std::string, std::string, std::string>> m_Queue;
};

// A BZ2 texture VRV has made (Textures): its own name, so the sections BZ2
// drew with it get BZ2's, and the game's own effects keep the game's
// ("trail.tga" -> "vrvbz2_trail.tga", the file vrvbz2_trail.dds).
inline std::string OwnTexture(const std::string &texture) { return "vrvbz2_" + texture; }

// ---- BZ2's thin bullets drawn bold. BZ2 drew its minigun and chain gun as a
// trail 2 to 5 cm wide: a hair at today's resolutions, nothing at all at a
// distance (seen in the game, T-663). The owner wants them "contrasting,
// bright and fat", as BZ2 looked on the screens of its day. A bullet that
// draws nothing but such trails gets a tracer of its trail's colour at full
// strength, with a pale core, over BZ2's own trail.
static const float kTHIN = 0.3f; // metres: a trail at least this wide is seen
static const char *const kBOLD = "vrvbz2_bold";
struct Drawn { std::string base; std::string color; float radius; };
// What a render section (Raw, written in BZ2's file From) draws, through
// draw_multi; an unknown section as base "".
inline void Drawing(Projector &projector, const std::string &from, const std::string &raw, std::vector<Drawn> &out, int depth = 0) {
	const auto value = Plain(raw);
	std::string file = from, section = value;
	const auto dot = value.find('.');
	if(dot != value.npos) { file = value.substr(0, dot); section = value.substr(dot + 1); }
	const Odf *odf = depth > 4 ? nullptr : projector.Bz2(file);
	if(!odf || !Has(*odf, section)) { out.push_back(Drawn{ std::string(), std::string(), 0.0f }); return; }
	const auto base = Plain(Get(*odf, section, "renderbase"));
	if(base == "draw_multi") {
		for(const auto &part : odf->parts)
			if(part.name == section)
				for(const auto &line : part.lines) {
					const auto key = runtime::Key(line);
					if(StartsWith(key, "rendername") && Digits(key, 10)) Drawing(projector, file, runtime::Value(line), out, depth + 1);
				}
		return;
	}
	const float start = static_cast<float>(atof(Plain(Get(*odf, section, "startradius")).c_str()));
	const float finish = static_cast<float>(atof(Plain(Get(*odf, section, "finishradius")).c_str()));
	out.push_back(Drawn{ base, Plain(Get(*odf, section, "startcolor")), (std::max)(start, finish) });
}
// A colour "r g b [a]": its parts, each 0..255; false when it has no three.
inline bool Colour(const std::string &text, int rgba[4]) {
	rgba[3] = 255;
	const char *at = text.c_str();
	for(int i = 0; i < 4; ++i) {
		char *end = nullptr;
		const long v = strtol(at, &end, 10);
		if(end == at) return i >= 3;
		rgba[i] = static_cast<int>((std::min)(255L, (std::max)(0L, v)));
		at = end;
	}
	return true;
}
// The bold sections for a bullet drawing Drawn (the colour of its strongest
// trail; lights are not drawn shapes), empty when it draws anything wide or
// of another kind. Stem: the file; Bz2Ref: its BZ2 render, kept under them.
inline std::vector<Part> BoldSections(const std::string &stem, const std::vector<Drawn> &drawn, const std::string &bz2Ref) {
	int best[4] = { 0, 0, 0, -1 };
	for(const auto &d : drawn) {
		if(d.base == "draw_light") continue;
		if((d.base != "draw_trail" && d.base != "draw_twirl_trail") || d.radius >= kTHIN) return std::vector<Part>();
		int rgba[4];
		if(Colour(d.color, rgba) && rgba[3] > best[3]) for(int i = 0; i < 4; ++i) best[i] = rgba[i];
	}
	if(best[3] < 0 || best[0] + best[1] + best[2] == 0) return std::vector<Part>();
	auto colour = [](const int rgb[3], float pale, int alpha) {
		std::string text;
		for(int i = 0; i < 3; ++i) text += std::to_string(static_cast<int>(rgb[i] + (255 - rgb[i]) * pale + 0.5f)) + " ";
		return "\"" + text + std::to_string(alpha) + "\"";
	};
	auto tracer = [&](const char *name, float pale, const char *radius, const char *length) {
		const std::string dest = std::string(kBOLD) + "_" + name;
		return Part{ dest, { "[" + dest + "] // VRV: BZ2's trail drawn bold (T-663)", "renderBase = \"draw_tracer\"", "textureBlend = \"one one modulate\"",
			"textureName = \"spark2.tga\"", "startColor = " + colour(best, pale, 255), "finishColor = " + colour(best, pale, 96),
			std::string("startRadius = ") + radius, std::string("finishRadius = ") + radius, std::string("tracerLength = ") + length } };
	};
	const std::string bold = kBOLD;
	return {
		Part{ bold, { "[" + bold + "] // VRV: BZ2's trail drawn bold (T-663)", "renderBase = \"draw_multi\"", "renderCount = 3",
			"renderName1 = \"" + stem + "." + bold + "_glow\"", "renderName2 = \"" + stem + "." + bold + "_core\"", "renderName3 = " + bz2Ref } },
		tracer("glow", 0.0f, "0.4", "4.5"),
		tracer("core", 0.6f, "0.15", "3.5"),
	};
}

inline std::string ProjectFile(const std::string &name, const std::string &game, const Read &bz2, const std::set<std::string> &textures = std::set<std::string>()) {
	if(game.find(kMARK) != game.npos) return game;
	const auto stem = Stem(name);
	Projector projector(stem, bz2);
	const Odf *z = projector.Bz2(stem);
	if(!z || !Effect(*z)) return game;
	Odf g = ParseOdf(game);
	bool changed = false;
	std::vector<Part> bold;
	for(const auto &pair : { std::make_pair("weaponclass", "flashname"), std::make_pair("ordnanceclass", "rendername") }) {
		if(!Has(g, pair.first) || !Has(*z, pair.first)) continue;
		const auto raw = Get(*z, pair.first, pair.second);
		if(raw.empty()) continue;
		const auto ref = projector.Ref(stem, raw);
		if(ref.empty()) continue;
		std::string value = ref;
		if(std::string(pair.first) == "ordnanceclass" && Plain(Get(*z, pair.first, "classlabel")) == "bullet") {
			std::vector<Drawn> drawn;
			Drawing(projector, stem, raw, drawn);
			bold = BoldSections(stem, drawn, ref);
			if(!bold.empty()) value = "\"" + stem + "." + kBOLD + "\"";
		}
		SetKey(g, pair.first, pair.second, value);
		changed = true;
	}
	if(Has(g, "explosionclass") && Has(*z, "explosionclass")) {
		std::vector<std::string> particles;
		for(const auto &part : z->parts)
			if(part.name == "explosionclass")
				for(const auto &line : part.lines) {
					const auto key = runtime::Key(line);
					if(!StartsWith(key, "particle")) continue;
					std::string value = runtime::Value(line);
					if(StartsWith(key, "particleclass")) {
						const auto ref = projector.Ref(stem, value);
						if(!ref.empty()) value = ref;
					}
					particles.push_back(key + " = " + value + " // VRV BZ2");
				}
		if(!particles.empty()) {
			bool placed = false;
			for(auto &part : g.parts) {
				if(part.name != "explosionclass") continue;
				std::vector<std::string> kept;
				for(const auto &line : part.lines) if(!StartsWith(runtime::Key(line), "particle")) kept.push_back(line);
				if(!placed) { kept.insert(kept.end(), particles.begin(), particles.end()); placed = true; }
				part.lines = kept;
			}
			changed = true;
		}
	}
	if(!changed) return game;
	// The sections named, with what they name in turn (the queue grows).
	auto &queue = projector.Queue();
	for(size_t i = 0; i < queue.size(); ++i) {
		const std::string file = std::get<0>(queue[i]), section = std::get<1>(queue[i]), dest = std::get<2>(queue[i]);
		const Odf *source = projector.Bz2(file);
		Part copy{ dest, { "[" + dest + "] // VRV BZ2: " + file + "." + section } };
		for(const auto &part : source->parts) {
			if(part.name != section) continue;
			for(size_t l = 1; l < part.lines.size(); ++l) {
				const auto &line = part.lines[l];
				const auto key = runtime::Key(line);
				if(RefKey(key)) {
					const auto ref = projector.Ref(file, runtime::Value(line));
					if(!ref.empty()) { copy.lines.push_back(key + " = " + ref); continue; }
				}
				if(key == "texturename") {
					const auto texture = Plain(runtime::Value(line));
					if(textures.count(texture)) { copy.lines.push_back(key + " = \"" + OwnTexture(texture) + "\""); continue; }
				}
				copy.lines.push_back(line);
			}
		}
		std::vector<Part> parts;
		for(auto &part : g.parts) if(part.name != dest) parts.push_back(std::move(part));
		parts.push_back(std::move(copy));
		g.parts = std::move(parts);
	}
	for(auto &part : bold) {
		std::vector<Part> parts;
		for(auto &kept : g.parts) if(kept.name != part.name) parts.push_back(std::move(kept));
		parts.push_back(std::move(part));
		g.parts = std::move(parts);
	}
	return std::string(kMARK) + "\r\n" + WriteOdf(g);
}

// The BZ2 files a shot draws from: every weapon, ordnance and explosion
// file, and every file their sections name; Names: BZ2's ODF names.
inline std::set<std::string> EffectFiles(const std::vector<std::string> &names, const Read &bz2) {
	std::set<std::string> files;
	std::vector<std::string> todo;
	std::map<std::string, Odf> parsed;
	auto load = [&](const std::string &stem) -> const Odf * {
		auto found = parsed.find(stem);
		if(found == parsed.end()) {
			const auto text = bz2(stem + ".odf");
			found = parsed.emplace(stem, text.empty() ? Odf() : ParseOdf(text)).first;
		}
		return found->second.parts.empty() ? nullptr : &found->second;
	};
	for(const auto &name : names) {
		const auto stem = Stem(name);
		const Odf *odf = load(stem);
		if(odf && Effect(*odf) && files.insert(stem).second) todo.push_back(stem);
	}
	while(!todo.empty()) {
		const auto stem = todo.back();
		todo.pop_back();
		const Odf *odf = load(stem);
		if(!odf) continue;
		for(const auto &part : odf->parts)
			for(const auto &line : part.lines) {
				if(!RefKey(runtime::Key(line))) continue;
				const auto value = Plain(runtime::Value(line));
				const auto dot = value.find('.');
				if(dot == value.npos) continue;
				const auto other = value.substr(0, dot);
				if(!files.count(other) && load(other)) { files.insert(other); todo.push_back(other); }
			}
	}
	return files;
}
// The textures (lower case, as written: "blast.tga") the files draw with.
inline std::set<std::string> Textures(const std::set<std::string> &files, const Read &bz2) {
	std::set<std::string> textures;
	for(const auto &stem : files) {
		const auto text = bz2(stem + ".odf");
		if(text.empty()) continue;
		for(const auto &line : runtime::Lines(text))
			if(runtime::Key(line) == "texturename") {
				const auto value = Plain(runtime::Value(line));
				if(!value.empty() && value != "null" && value.find_first_of("/\\") == value.npos) textures.insert(value);
			}
	}
	return textures;
}
// The name the game finds a texture by: "vrvbz2_blast.tga" -> "vrvbz2_blast.dds".
inline std::string DdsName(const std::string &texture) {
	const auto dot = texture.rfind('.');
	return (dot == texture.npos ? texture : texture.substr(0, dot)) + ".dds";
}

} } // namespace vrv::bz2classic
#endif
