#ifndef VRV_WRECK_MESH_H
#define VRV_WRECK_MESH_H
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

// Wreck pieces cut from a craft's baked mesh (DOCB version 1, .msh;
// docs/WRECK_SPLIT.md, tools/Read-DocbMesh.py). Engine-free: bytes in,
// bytes out; anything not understood gives no piece, and the wreck stays
// whole.
//
// What the game needs, found in play on ivscout00 (2026-10-22):
// - It draws the node hierarchy at the file's tail. The copy of the model
//   between the root box and it (the head) is not drawn, but it must agree
//   with the tail: the old head with a changed tail, or an emptied head,
//   crash the game as it loads; a head rebuilt from the tail loads.
// - A flame node (flag byte 1, 0x04) must stay as it is: emptied or shrunk,
//   the game crashes. Any other node may lose all its geometry (it then is
//   as an hp_ point is: no vertices, no groups, one 0 word).
// Skinned meshes (Scion *_skel: the head's last word 1, streams of their
// own lengths) are not cut.
namespace vrv { namespace wreckmesh {

static const char kCHILD[4] = { '\xee', '\x51', '\x4c', '\xf7' };
static const char kNONE[4] = { '\x64', '\xb8', '\x3e', '\xa9' };
static const char kSIBLING[4] = { '\x80', '\x08', '\x99', '\xb8' };
static const char kEND[4] = { '\xf1', '\x47', '\xbb', '\xe3' };
static const char kMAT[4] = { '\x3e', '\x51', '\x09', '\x97' };
static const char kIDX[4] = { '\x3f', '\x51', '\x09', '\x97' };
static const char kTEX[4] = { '\x0b', '\xfc', '\x51', '\x79' };

struct Group
{
	uint32_t first;               // the node's index, in the files read
	uint32_t vcount, icount, tstart;
	std::string material, name;   // MAT and TEX records as in the file; the material's name
	uint32_t vbase;               // its first vertex in the node
	std::vector<uint16_t> indices; // from vbase
};
struct Node
{
	std::string head; // its name up to its matrix, as in the file
	uint32_t index;
	uint8_t flags[4];
	float matrix[16];
	float world[16];  // in the model's space
	std::string colours, planes;
	std::vector<float> verts; // 8 floats each: position, normal, UV
	std::vector<Group> groups;
	bool idxTag;
	int parent;
	std::vector<int> children;
	bool Flame(void) const { return (flags[1] & 0x04) != 0; }
};
struct HeadGroup { uint16_t flags; std::string material, name; };
struct HeadPart { uint32_t node; std::string material, name; };
struct Mesh
{
	std::string bytes;
	size_t box;        // the root box: radius, 4x4 frame, three half-extents
	size_t words;      // the head's 7 words
	size_t bind;       // the head's bind matrices (a u32 node count first)
	size_t tree;       // the hierarchy
	bool tags;         // IDX tags in the head's lists
	std::vector<HeadGroup> groups;
	std::vector<HeadPart> parts;
	std::vector<Node> nodes;
};

// Bounds-checked little-endian reading.
struct Reader
{
	const std::string &b;
	size_t at;
	bool ok;
	Reader(const std::string &B, size_t At) : b(B), at(At), ok(At <= B.size()) {}
	bool Has(size_t n) { if(!ok || at > b.size() || n > b.size() - at) ok = false; return ok; }
	uint32_t U32(void) { uint32_t v = 0; if(Has(4)) { memcpy(&v, &b[at], 4); at += 4; } return v; }
	uint16_t U16(void) { uint16_t v = 0; if(Has(2)) { memcpy(&v, &b[at], 2); at += 2; } return v; }
	float F32(void) { float v = 0.0f; if(Has(4)) { memcpy(&v, &b[at], 4); at += 4; } return v; }
	bool Tag(const char *t) { if(!Has(4) || memcmp(&b[at], t, 4)) return false; at += 4; return true; }
	bool Skip(size_t n) { if(Has(n)) at += n; return ok; }
	// A name: u16 length with its terminator, the letters, a 0.
	bool Name(std::string &out)
	{
		const uint16_t n = U16();
		if(!ok || (n < 1) || (n > 256) || !Has(n) || (b[at + n - 1] != 0)) return ok = false;
		out.assign(&b[at], n - 1u);
		at += n;
		return true;
	}
};

inline void Multiply(const float *a, const float *m, float *out)
{
	for(int r = 0; r < 4; ++r)
		for(int c = 0; c < 4; ++c)
		{
			float s = 0.0f;
			for(int k = 0; k < 4; ++k) s += a[r * 4 + k] * m[k * 4 + c];
			out[r * 4 + c] = s;
		}
}
inline void ToModel(const float *w, const float *v, float *out)
{
	for(int a = 0; a < 3; ++a) out[a] = v[0] * w[a] + v[1] * w[4 + a] + v[2] * w[8 + a] + w[12 + a];
}

// MAT and TEX records from at; returns false when there is no MAT.
inline bool ReadMaterial(Reader &r, std::string &raw, std::string &name)
{
	const size_t from = r.at;
	if(!r.Tag(kMAT) || !r.Name(name) || !r.Skip(68)) return false;
	std::string texture;
	while(r.Tag(kTEX))
		if(!r.Name(texture) || !r.Skip(8)) return false;
	raw = r.b.substr(from, r.at - from);
	return r.ok;
}

inline bool ReadNode(Reader &r, std::vector<Node> &nodes, int parent, int depth)
{
	if(depth > 64 || nodes.size() > 4096) return false;
	Node n;
	const size_t from = r.at;
	std::string name;
	if(!r.Name(name)) return false;
	n.index = r.U32();
	r.U32(); // 1 in every file read
	if(!r.Has(4)) return false;
	memcpy(n.flags, &r.b[r.at], 4);
	r.at += 4;
	for(float &m : n.matrix) m = r.F32();
	n.head = r.b.substr(from, r.at - from);
	const uint32_t colours = r.U32();
	if(colours > 200000 || !r.Has(4u * colours)) return false;
	n.colours = r.b.substr(r.at, 4u * colours);
	r.at += 4u * colours;
	const uint32_t planes = r.U32();
	if(planes > 400000 || !r.Has(16u * planes)) return false;
	n.planes = r.b.substr(r.at, 16u * planes);
	r.at += 16u * planes;
	const uint32_t count = r.U32();
	if(count > 65535 || !r.Has(32u * count)) return false;
	n.verts.resize(8u * count);
	if(count) memcpy(n.verts.data(), &r.b[r.at], 32u * count);
	r.at += 32u * count;
	const uint32_t groups = r.U32();
	if(!r.ok || groups > 64) return false;
	n.idxTag = false;
	if(!groups && r.U32() != 0) return false;
	uint32_t base = 0, total = 0;
	for(uint32_t g = 0; g < groups; ++g)
	{
		Group G;
		G.first = r.U32(); G.vcount = r.U32(); G.icount = r.U32(); G.tstart = r.U32();
		if(!ReadMaterial(r, G.material, G.name)) return false;
		G.vbase = base;
		base += G.vcount;
		if(3u * G.tstart + G.icount > total) total = 3u * G.tstart + G.icount;
		n.groups.push_back(G);
	}
	if(groups)
	{
		n.idxTag = r.Tag(kIDX);
		const uint32_t indices = r.U32();
		if(indices != total || base != count || !r.Has(2u * indices)) return false;
		std::vector<uint16_t> all(indices);
		if(indices) memcpy(all.data(), &r.b[r.at], 2u * indices);
		r.at += 2u * indices;
		for(Group &G : n.groups)
		{
			G.indices.assign(all.begin() + 3u * G.tstart, all.begin() + 3u * G.tstart + G.icount);
			for(uint16_t i : G.indices) if(i >= G.vcount) return false;
			if(G.icount % 3) return false;
		}
		if(n.planes.size() != 16u * (indices / 3u)) return false;
	}
	n.parent = parent;
	const int me = (int)nodes.size();
	if(parent >= 0) nodes[parent].children.push_back(me);
	nodes.push_back(n);
	if(r.Tag(kCHILD))
	{
		for(;;)
		{
			if(!ReadNode(r, nodes, me, depth + 1)) return false;
			if(r.Tag(kSIBLING)) continue;
			if(r.Tag(kNONE)) break;
			return false;
		}
		return true;
	}
	return r.Tag(kNONE);
}

// The head up to its bind matrices; false for a layout not known (skinned
// meshes among them).
inline bool ReadHead(Mesh &m)
{
	Reader r(m.bytes, m.words);
	if(!r.Skip(28)) return false;
	uint32_t last = 0;
	memcpy(&last, &m.bytes[m.words + 24], 4);
	if(last != 0) return false; // skinned
	uint32_t V = 0;
	const size_t sizes[4] = { 12, 12, 8, 4 }; // positions, normals, UVs, colours
	for(int s = 0; s < 4; ++s)
	{
		const uint32_t c = r.U32();
		if(s == 0) V = c;
		if(c != V || c > 400000 || !r.Skip(sizes[s] * c)) return false;
	}
	const uint32_t F = r.U32();
	if(F > 400000 || !r.Skip(20u * F)) return false;
	const uint32_t G = r.U32();
	if(G < 1 || G > 64) return false;
	m.groups.clear();
	for(uint32_t g = 0; g < G; ++g)
	{
		if(g) r.Tag(kIDX);
		HeadGroup H;
		r.U16();
		H.flags = r.U16();
		r.U32(); r.U32();
		if(!ReadMaterial(r, H.material, H.name)) return false;
		m.groups.push_back(H);
	}
	m.tags = !(m.groups[0].flags & 0x4000);
	if(m.tags && !r.Tag(kIDX)) return false;
	if(r.U32() != V) return false;
	for(uint32_t i = 0; i < V; ++i)
	{
		const uint32_t k = r.U32();
		if(k < 1 || k > 4 || !r.Skip(6u * k)) return false;
	}
	const uint32_t P = r.U32();
	if(P > 4096) return false;
	m.parts.clear();
	for(uint32_t p = 0; p < P; ++p)
	{
		if(p && m.tags && !r.Tag(kIDX)) return false;
		HeadPart H;
		H.node = r.U32();
		r.U32(); r.U32(); r.U32();
		if(!ReadMaterial(r, H.material, H.name)) return false;
		m.parts.push_back(H);
	}
	if(m.tags && !r.Tag(kIDX)) return false;
	const uint32_t I = r.U32();
	if(!r.Skip(2u * I)) return false;
	if(r.U32() != F || !r.Skip(16u * F)) return false;
	m.bind = r.at;
	return r.ok;
}

// A whole mesh; false for anything not understood.
inline bool Read(const std::string &bytes, Mesh &m)
{
	m = Mesh();
	m.bytes = bytes;
	if(bytes.size() < 54 + 80 + 28 || memcmp(bytes.data(), "DOCB", 4) || memcmp(&bytes[bytes.size() - 4], kEND, 4)) return false;
	uint32_t version = 0, layout = 0, length = 0;
	memcpy(&version, &bytes[4], 4); memcpy(&layout, &bytes[8], 4); memcpy(&length, &bytes[48], 4);
	if(version != 1 || layout != 1 || length != bytes.size() - 52) return false;
	Reader r(bytes, 52);
	std::string root;
	if(!r.Name(root)) return false;
	m.box = r.at;
	m.words = m.box + 80;
	if(!ReadHead(m)) return false;
	uint32_t count = 0;
	memcpy(&count, &bytes[m.bind], 4);
	// The hierarchy: the one place after the bind matrices where a node
	// reads to END at the file's end.
	for(size_t at = m.bind + 4 + 64u * count; at + 16 < bytes.size(); ++at)
	{
		const uint16_t n = (uint16_t)((unsigned char)bytes[at] | ((unsigned char)bytes[at + 1] << 8));
		if(n < 2 || n > 64 || at + 6 + n > bytes.size() || bytes[at + 1 + n] != 0) continue;
		bool name = true;
		for(size_t i = at + 2; i < at + 1 + n && name; ++i)
		{
			const unsigned char c = (unsigned char)bytes[i];
			name = (c >= 48 && c < 123) || c == 95 || c == 45 || c == 46 || c == 32;
		}
		// The root is node 0.
		if(!name || memcmp(&bytes[at + 2 + n], "\0\0\0\0", 4)) continue;
		std::vector<Node> nodes;
		Reader t(bytes, at);
		if(!ReadNode(t, nodes, -1, 0) || !t.ok || t.at + 4 != bytes.size() || memcmp(&bytes[t.at], kEND, 4)) continue;
		if(nodes.size() != count) return false;
		m.tree = at;
		m.nodes = nodes;
		for(Node &node : m.nodes)
		{
			if(node.parent >= 0) Multiply(node.matrix, m.nodes[node.parent].world, node.world);
			else memcpy(node.world, node.matrix, sizeof(node.world));
		}
		return true;
	}
	return false;
}

inline void Put32(std::string &out, uint32_t v) { out.append((const char *)&v, 4); }
inline void PutF(std::string &out, float v) { out.append((const char *)&v, 4); }

// One node's geometry after the cut: per kept group, its vertices and
// indices (from the group's first vertex) and planes.
struct Cut
{
	struct G { const Group *group; std::vector<float> verts; std::vector<uint16_t> indices; std::string planes; };
	std::vector<G> groups;
};

inline void WriteNode(const Node &n, const Cut &c, std::string &out)
{
	out += n.head;
	uint32_t verts = 0, tris = 0;
	for(const auto &g : c.groups) { verts += (uint32_t)(g.verts.size() / 8); tris += (uint32_t)(g.indices.size() / 3); }
	Put32(out, 0); // vertex colours: none (Piece cuts no mesh that has them)
	Put32(out, tris);
	for(const auto &g : c.groups) out += g.planes;
	Put32(out, verts);
	for(const auto &g : c.groups) out.append((const char *)g.verts.data(), 4 * g.verts.size());
	Put32(out, (uint32_t)c.groups.size());
	if(c.groups.empty()) { Put32(out, 0); return; }
	uint32_t t = 0;
	for(const auto &g : c.groups)
	{
		Put32(out, g.group->first);
		Put32(out, (uint32_t)(g.verts.size() / 8));
		Put32(out, (uint32_t)g.indices.size());
		Put32(out, t);
		out += g.group->material;
		t += (uint32_t)(g.indices.size() / 3);
	}
	if(n.idxTag) out.append(kIDX, 4);
	Put32(out, 3u * t);
	for(const auto &g : c.groups) out.append((const char *)g.indices.data(), 2 * g.indices.size());
}

inline void WriteTree(const Mesh &m, const std::vector<Cut> &cuts, int i, std::string &out)
{
	WriteNode(m.nodes[i], cuts[i], out);
	const auto &kids = m.nodes[i].children;
	if(kids.empty()) { out.append(kNONE, 4); return; }
	out.append(kCHILD, 4);
	for(size_t k = 0; k < kids.size(); ++k)
	{
		if(k) out.append(kSIBLING, 4);
		WriteTree(m, cuts, kids[k], out);
	}
	out.append(kNONE, 4);
}

// The head rebuilt from the cut tail: parts for the nodes the original's
// parts name (not the flames, in the files read), in its order, a node's
// groups in their order; one head group per material, in the original's
// order (a material it lacked after them).
inline std::string WriteHead(const Mesh &m, const std::vector<Cut> &cuts)
{
	std::string out = m.bytes.substr(0, m.words + 28);
	std::vector<int> order;
	for(const auto &p : m.parts)
		for(size_t i = 0; i < m.nodes.size(); ++i)
			if(m.nodes[i].index == p.node && std::find(order.begin(), order.end(), (int)i) == order.end()) order.push_back((int)i);
	std::vector<std::string> materials, raws;
	for(const auto &g : m.groups) { materials.push_back(g.name); raws.push_back(g.material); }
	struct Part { uint32_t node, vc, ic, t0; const std::string *material; size_t group; };
	std::vector<Part> parts;
	std::vector<float> verts;
	std::vector<uint16_t> skin, index;
	std::string faces, planes;
	std::vector<uint32_t> usedV(materials.size() + 64, 0), usedI(materials.size() + 64, 0);
	for(int i : order)
	{
		const Node &n = m.nodes[i];
		for(const auto &g : cuts[i].groups)
		{
			if(g.indices.empty()) continue;
			size_t mat = std::find(materials.begin(), materials.end(), g.group->name) - materials.begin();
			if(mat == materials.size()) { materials.push_back(g.group->name); raws.push_back(g.group->material); }
			if(mat >= usedV.size()) return std::string();
			const uint32_t base = (uint32_t)(verts.size() / 8), t0 = (uint32_t)(index.size() / 3);
			verts.insert(verts.end(), g.verts.begin(), g.verts.end());
			skin.insert(skin.end(), g.verts.size() / 8, (uint16_t)n.index);
			for(size_t k = 0; k + 2 < g.indices.size(); k += 3)
			{
				uint16_t f[10];
				const uint32_t a = base + g.indices[k], b = base + g.indices[k + 1], c = base + g.indices[k + 2];
				if(c > 65535 || a > 65535 || b > 65535) return std::string();
				f[0] = (uint16_t)mat;
				f[1] = f[4] = f[7] = (uint16_t)a; f[2] = f[5] = f[8] = (uint16_t)b; f[3] = f[6] = f[9] = (uint16_t)c;
				faces.append((const char *)f, 20);
				const float *p0 = &verts[8u * a], *p1 = &verts[8u * b], *p2 = &verts[8u * c];
				const float e1[3] = { p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2] }, e2[3] = { p2[0] - p0[0], p2[1] - p0[1], p2[2] - p0[2] };
				float nn[3] = { e1[1] * e2[2] - e1[2] * e2[1], e1[2] * e2[0] - e1[0] * e2[2], e1[0] * e2[1] - e1[1] * e2[0] };
				const float L = std::sqrt(nn[0] * nn[0] + nn[1] * nn[1] + nn[2] * nn[2]);
				if(L > 0.0f) for(float &x : nn) x /= L; else { nn[0] = 0.0f; nn[1] = 1.0f; nn[2] = 0.0f; }
				PutF(planes, nn[0]); PutF(planes, nn[1]); PutF(planes, nn[2]);
				PutF(planes, -(nn[0] * p0[0] + nn[1] * p0[1] + nn[2] * p0[2]));
			}
			index.insert(index.end(), g.indices.begin(), g.indices.end());
			usedV[mat] += (uint32_t)(g.verts.size() / 8);
			usedI[mat] += (uint32_t)g.indices.size();
			parts.push_back({ n.index, (uint32_t)(g.verts.size() / 8), (uint32_t)g.indices.size(), t0, &g.group->material, mat });
		}
	}
	const uint32_t V = (uint32_t)(verts.size() / 8);
	if(!V || V > 65535) return std::string();
	Put32(out, V);
	for(uint32_t i = 0; i < V; ++i) out.append((const char *)&verts[8u * i], 12);
	Put32(out, V);
	for(uint32_t i = 0; i < V; ++i) out.append((const char *)&verts[8u * i + 3], 12);
	Put32(out, V);
	for(uint32_t i = 0; i < V; ++i) out.append((const char *)&verts[8u * i + 6], 8);
	Put32(out, V);
	out.append(4u * V, '\xff');
	// Faces name their head group by its place among the groups written.
	std::vector<int> place(materials.size(), -1);
	int written = 0;
	for(size_t k = 0; k < materials.size(); ++k) if(usedI[k]) place[k] = written++;
	for(size_t f = 0; f < faces.size(); f += 20)
	{
		uint16_t g = 0;
		memcpy(&g, &faces[f], 2);
		g = (uint16_t)place[g];
		memcpy(&faces[f], &g, 2);
	}
	Put32(out, (uint32_t)(faces.size() / 20));
	out += faces;
	Put32(out, (uint32_t)written);
	const uint16_t flags = m.groups[0].flags;
	bool first = true;
	for(size_t k = 0; k < materials.size(); ++k)
	{
		if(!usedI[k]) continue;
		if(!first && m.tags) out.append(kIDX, 4);
		first = false;
		const uint16_t zero = 0;
		out.append((const char *)&zero, 2);
		out.append((const char *)&flags, 2);
		Put32(out, usedV[k]);
		Put32(out, usedI[k]);
		out += raws[k];
	}
	if(m.tags) out.append(kIDX, 4);
	Put32(out, V);
	for(uint16_t s : skin) { Put32(out, 1); PutF(out, 1.0f); out.append((const char *)&s, 2); }
	Put32(out, (uint32_t)parts.size());
	for(size_t k = 0; k < parts.size(); ++k)
	{
		if(k && m.tags) out.append(kIDX, 4);
		Put32(out, parts[k].node); Put32(out, parts[k].vc); Put32(out, parts[k].ic); Put32(out, parts[k].t0);
		out += *parts[k].material;
	}
	if(m.tags) out.append(kIDX, 4);
	Put32(out, (uint32_t)index.size());
	out.append((const char *)index.data(), 2 * index.size());
	Put32(out, (uint32_t)(planes.size() / 16));
	out += planes;
	out += m.bytes.substr(m.bind, m.tree - m.bind);
	return out;
}

// A vertex of a triangle being cut: its 8 floats, where it lies along the
// cut axis (0 .. 1 of the root box), and which node vertex it is (-1: a new
// one where an edge meets a cut, Edge naming that edge and cut so the
// triangles on both sides of the edge share it; 0: not shared).
struct ClipVertex { float v[8]; float f; int orig; uint64_t edge; };

// One cut of a polygon (Sutherland-Hodgman): what lies on Side (+1: f at or
// above At; -1: at or below) stays, an edge across gets a new vertex.
inline void ClipPolygon(std::vector<ClipVertex> &poly, float At, float Side, uint64_t Plane)
{
	std::vector<ClipVertex> out;
	const size_t n = poly.size();
	for(size_t i = 0; i < n; ++i)
	{
		const ClipVertex &a = poly[i], &b = poly[(i + 1) % n];
		const float da = Side * (a.f - At), db = Side * (b.f - At);
		if(da >= 0.0f) out.push_back(a);
		if((da >= 0.0f) == (db >= 0.0f)) continue;
		const float t = da / (da - db);
		ClipVertex c;
		for(int k = 0; k < 8; ++k) c.v[k] = a.v[k] + t * (b.v[k] - a.v[k]);
		const float L = std::sqrt(c.v[3] * c.v[3] + c.v[4] * c.v[4] + c.v[5] * c.v[5]);
		if(L > 0.0f) for(int k = 3; k < 6; ++k) c.v[k] /= L;
		c.f = At;
		c.orig = -1;
		c.edge = 0;
		if((a.orig >= 0) && (b.orig >= 0))
		{
			const uint64_t lo = (uint64_t)std::min(a.orig, b.orig), hi = (uint64_t)std::max(a.orig, b.orig);
			c.edge = (lo << 34) | (hi << 2) | Plane;
		}
		out.push_back(c);
	}
	poly.swap(out);
}

// A piece: what of the hull lies between Lo and Hi (fractions 0 .. 1 of the
// root box along Axis, 0 x or 2 z, from its negative end), triangles across
// a cut cut there, so the pieces of one split fit together, each bit of the
// hull in one of them (a triangle lying on a cut goes to the lower piece);
// and the other parts (turrets, wings, nozzles), each whole, whose middle
// lies there. Flame nodes stay whole on every piece. Where the hull was cut,
// what it keeps is drawn from inside too (reversed copies), so the break
// does not show through it. Box gets the piece's bounds in model space
// (centre, half-extents). Empty when the mesh cannot be cut or nothing is
// left.
inline std::string Piece(const Mesh &m, int Axis, float Lo, float Hi, float Box[6], bool Inside = true)
{
	if(m.nodes.empty() || (Axis != 0 && Axis != 2)) return std::string();
	for(const Node &n : m.nodes)
		if(!n.colours.empty()) return std::string();
	float frame[16], half[3];
	memcpy(frame, &m.bytes[m.box + 4], 64);
	memcpy(half, &m.bytes[m.box + 68], 12);
	const float *dir = &frame[4 * Axis];
	const float centre[3] = { frame[12], frame[13], frame[14] };
	const float extent = half[Axis];
	if(!(extent > 0.0f)) return std::string();
	auto fraction = [&](const float *p) {
		const float along = (p[0] - centre[0]) * dir[0] + (p[1] - centre[1]) * dir[1] + (p[2] - centre[2]) * dir[2];
		return (along + extent) / (2.0f * extent);
	};
	// Only the hull is cut: the root, or where the root has no geometry, its
	// child with the most triangles beneath it, and on down. Every other part
	// stays whole with what hangs from it (a turret with its gun, a wing with
	// its tip; the owner saw a tank's gun cut off with the hull's front) on
	// the piece its middle lies in. Nodes come parents first.
	const size_t count = m.nodes.size();
	std::vector<size_t> below(count, 0);
	for(size_t i = count; i-- > 0;)
	{
		for(const Group &g : m.nodes[i].groups) below[i] += g.indices.size() / 3;
		if(m.nodes[i].parent >= 0) below[m.nodes[i].parent] += below[i];
	}
	std::vector<bool> hullPath(count, false); // the hull and the nodes above it
	int hull = 0;
	for(;;)
	{
		hullPath[hull] = true;
		if(!m.nodes[hull].groups.empty()) break;
		int next = -1;
		for(int child : m.nodes[hull].children)
			if((next < 0) || (below[child] > below[next])) next = child;
		if(next < 0) break;
		hull = next;
	}
	// Each part's root (the highest node of it below the hull's path), and
	// whether that part is on this piece, by the middle of its vertices.
	std::vector<int> part(count, -1);
	for(size_t i = 0; i < count; ++i)
		if(!hullPath[i]) part[i] = ((m.nodes[i].parent >= 0) && (part[m.nodes[i].parent] >= 0)) ? part[m.nodes[i].parent] : (int)i;
	std::vector<double> sum(count * 4, 0.0);
	for(size_t i = 0; i < count; ++i)
	{
		if((part[i] < 0) || m.nodes[i].Flame()) continue;
		for(size_t v = 0; v < m.nodes[i].verts.size() / 8; ++v)
		{
			float p[3];
			ToModel(m.nodes[i].world, &m.nodes[i].verts[8 * v], p);
			double *s = &sum[4 * part[i]];
			s[0] += p[0]; s[1] += p[1]; s[2] += p[2]; s[3] += 1.0;
		}
	}
	std::vector<bool> onPiece(count, false);
	for(size_t i = 0; i < count; ++i)
	{
		if(part[i] < 0) continue;
		const double *s = &sum[4 * part[i]];
		if(s[3] <= 0.0) continue;
		const float middle[3] = { (float)(s[0] / s[3]), (float)(s[1] / s[3]), (float)(s[2] / s[3]) };
		const float f = fraction(middle);
		onPiece[i] = (f >= Lo) && (f < Hi);
	}
	std::vector<Cut> cuts(count);
	float lo[3] = { 1e9f, 1e9f, 1e9f }, hi[3] = { -1e9f, -1e9f, -1e9f };
	size_t kept = 0;
	for(size_t i = 0; i < count; ++i)
	{
		const Node &n = m.nodes[i];
		// A part off this piece leaves nothing; one on it, all of itself.
		if((part[i] >= 0) && !n.Flame() && !onPiece[i]) continue;
		const bool whole = n.Flame() || (part[i] >= 0);
		const std::string &planes = n.planes; // one a triangle, in index buffer order
		for(const Group &g : n.groups)
		{
			Cut::G c;
			c.group = &g;
			std::vector<int> remap(g.vcount, -1);
			std::vector<std::pair<uint64_t, int>> shared;
			std::vector<uint16_t> keep;
			std::string keepPlanes;
			bool cut = false;
			// A polygon vertex's place in the piece's vertices, added when new.
			auto place = [&](const ClipVertex &v) -> int {
				if(v.orig >= 0)
				{
					if(remap[v.orig] < 0) { remap[v.orig] = (int)(c.verts.size() / 8); c.verts.insert(c.verts.end(), v.v, v.v + 8); }
					return remap[v.orig];
				}
				if(v.edge)
					for(const auto &s : shared) if(s.first == v.edge) return s.second;
				const int at = (int)(c.verts.size() / 8);
				c.verts.insert(c.verts.end(), v.v, v.v + 8);
				if(v.edge) shared.push_back({ v.edge, at });
				return at;
			};
			const size_t tris = g.indices.size() / 3;
			for(size_t k = 0; k < tris; ++k)
			{
				const std::string plane = planes.substr(16 * (g.tstart + k), 16);
				std::vector<ClipVertex> poly(3);
				float fmin = 1e9f, fmax = -1e9f;
				for(int v = 0; v < 3; ++v)
				{
					const int at = g.indices[3 * k + v];
					memcpy(poly[v].v, &n.verts[8u * (g.vbase + at)], 32);
					float p[3];
					ToModel(n.world, poly[v].v, p);
					poly[v].f = fraction(p);
					poly[v].orig = at;
					poly[v].edge = 0;
					fmin = std::min(fmin, poly[v].f);
					fmax = std::max(fmax, poly[v].f);
				}
				if(!whole)
				{
					if((fmax <= Lo) || (fmin > Hi)) { cut = true; continue; }
					if((fmin < Lo) || (fmax > Hi))
					{
						cut = true;
						if(fmin < Lo) ClipPolygon(poly, Lo, 1.0f, 1);
						if(fmax > Hi) ClipPolygon(poly, Hi, -1.0f, 2);
						if(poly.size() < 3) continue;
					}
				}
				// The polygon in triangles (a fan), slivers left out.
				for(size_t j = 1; j + 1 < poly.size(); ++j)
				{
					const float *p0 = poly[0].v, *p1 = poly[j].v, *p2 = poly[j + 1].v;
					const float e1[3] = { p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2] }, e2[3] = { p2[0] - p0[0], p2[1] - p0[1], p2[2] - p0[2] };
					const float cx = e1[1] * e2[2] - e1[2] * e2[1], cy = e1[2] * e2[0] - e1[0] * e2[2], cz = e1[0] * e2[1] - e1[1] * e2[0];
					if(cx * cx + cy * cy + cz * cz < 1.0e-12f) continue;
					keep.push_back((uint16_t)place(poly[0]));
					keep.push_back((uint16_t)place(poly[j]));
					keep.push_back((uint16_t)place(poly[j + 1]));
					keepPlanes += plane;
					if(!n.Flame())
					{
						++kept;
						for(const ClipVertex *v : { &poly[0], &poly[j], &poly[j + 1] })
						{
							float p[3];
							ToModel(n.world, v->v, p);
							for(int a = 0; a < 3; ++a) { if(p[a] < lo[a]) lo[a] = p[a]; if(p[a] > hi[a]) hi[a] = p[a]; }
						}
					}
				}
				if(c.verts.size() / 8 > 65535) return std::string();
			}
			if(keep.empty()) continue;
			// Inside walls: where the node was cut, what it keeps again, turned
			// the other way, with its planes turned too.
			if(Inside && cut && !n.Flame())
			{
				const size_t kept3 = keep.size();
				for(size_t k = 0; k < kept3; k += 3)
				{
					keep.push_back(keep[k]); keep.push_back(keep[k + 2]); keep.push_back(keep[k + 1]);
					float p[4];
					memcpy(p, &keepPlanes[16 * (k / 3)], 16);
					for(float &x : p) x = -x;
					keepPlanes.append((const char *)p, 16);
				}
			}
			c.indices = keep;
			c.planes = keepPlanes;
			cuts[i].groups.push_back(c);
		}
	}
	if(!kept) return std::string();
	for(int a = 0; a < 3; ++a) { Box[a] = (lo[a] + hi[a]) * 0.5f; Box[3 + a] = std::fmax((hi[a] - lo[a]) * 0.5f, 0.05f); }
	std::string head = WriteHead(m, cuts);
	if(head.empty()) return std::string();
	std::string out = head;
	WriteTree(m, cuts, 0, out);
	out.append(kEND, 4);
	const uint32_t length = (uint32_t)(out.size() - 52);
	memcpy(&out[48], &length, 4);
	return out;
}

} }
#endif
