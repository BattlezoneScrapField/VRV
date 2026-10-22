// Wreck pieces from a baked mesh (WreckMesh.h): a synthetic mesh built with
// the module's own writers reads back, and its pieces keep the right
// triangles, a flame node whole, inside walls where a node was cut, and a
// head that agrees with the tail. With BZCC_DIR set, the game's own
// ivscout00.msh reads and cuts too.
#include "WreckMesh.h"
#include "RuntimeFx.h"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <sstream>

using namespace vrv::wreckmesh;
static int checks = 0;
static void Check(bool ok, const char *text) { ++checks; if(!ok) { fprintf(stderr, "FAIL: %s\n", text); exit(1); } }

static std::string Name(const char *s)
{
	std::string out;
	const uint16_t n = (uint16_t)(strlen(s) + 1);
	out.append((const char *)&n, 2);
	out.append(s, n);
	return out;
}
static std::string Material(const char *name)
{
	std::string out(kMAT, 4);
	out += Name(name);
	out.append(68, '\0');
	return out;
}
// A node: Count quads along z from Z0, each two triangles, one group.
static Node MakeNode(const char *name, uint32_t index, int parent, float x, float z0, int count, const std::string &material, const char *matName, bool flame)
{
	Node n;
	n.head = Name(name);
	n.head.append((const char *)&index, 4);
	const uint32_t one = 1;
	n.head.append((const char *)&one, 4);
	uint8_t flags[4] = { 0, (uint8_t)(flame ? 0x04 : 0x00), 0x65, 0 };
	n.head.append((const char *)flags, 4);
	float m[16] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, x, 0, 0, 1 };
	n.head.append((const char *)m, 64);
	n.index = index;
	memcpy(n.flags, flags, 4);
	memcpy(n.matrix, m, 64);
	n.parent = parent;
	n.idxTag = true;
	Group g;
	g.first = index;
	g.material = material;
	g.name = matName;
	g.vbase = 0;
	g.tstart = 0;
	for(int q = 0; q <= count; ++q)
		for(int s = 0; s < 2; ++s)
		{
			const float v[8] = { s ? 0.5f : -0.5f, 0.0f, z0 + (float)q, 0, 1, 0, (float)s, (float)q };
			n.verts.insert(n.verts.end(), v, v + 8);
		}
	for(int q = 0; q < count; ++q)
	{
		const uint16_t a = (uint16_t)(2 * q), b = (uint16_t)(a + 1), c = (uint16_t)(a + 2), d = (uint16_t)(a + 3);
		const uint16_t t[6] = { a, c, b, b, c, d };
		g.indices.insert(g.indices.end(), t, t + 6);
		for(int k = 0; k < 2; ++k)
		{
			const float p[4] = { 0, 1, 0, 0 };
			n.planes.append((const char *)p, 16);
		}
	}
	g.vcount = (uint32_t)(n.verts.size() / 8);
	g.icount = (uint32_t)g.indices.size();
	n.groups.push_back(g);
	return n;
}

static std::string Synthetic(void)
{
	// mainbody: 8 m long from z -4; tail_fin (child) behind it; flame behind;
	// hp_light (no geometry) at the front.
	Mesh m;
	const std::string hull = Material("hull.material"), glow = Material("glow.material");
	m.nodes.push_back(MakeNode("mainbody", 0, -1, 0.0f, -4.0f, 8, hull, "hull.material", false));
	m.nodes.push_back(MakeNode("fin", 1, 0, 0.0f, -4.0f, 1, hull, "hull.material", false));
	m.nodes.push_back(MakeNode("flame_1", 2, 0, 0.0f, -5.0f, 1, glow, "glow.material", true));
	Node hp = MakeNode("hp_light_1", 3, 0, 0.0f, 3.0f, 0, hull, "hull.material", false);
	hp.verts.clear(); hp.groups.clear(); hp.planes.clear();
	hp.matrix[14] = 3.0f; // at the front
	memcpy(&hp.head[hp.head.size() - 8], &hp.matrix[14], 4);
	m.nodes.push_back(hp);
	m.nodes[0].children = { 1, 2, 3 };
	for(Node &n : m.nodes) memcpy(n.world, n.matrix, 64);
	std::string bytes("DOCB", 4);
	const uint32_t one = 1;
	bytes.append((const char *)&one, 4); bytes.append((const char *)&one, 4);
	bytes.append(36, '\0'); bytes.append(4, '\0'); // ... and the length at 48
	bytes += Name("mainbody");
	m.box = bytes.size();
	const float box[20] = { 4.6f, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0.5f, 0.5f, 4.5f }; // z -4.5 .. 4.5
	bytes.append((const char *)box, 80);
	m.words = bytes.size();
	const uint32_t words[7] = { 0, 0x3f800000, 1, 0, 1, 1, 0 };
	bytes.append((const char *)words, 28);
	// What WriteHead copies after the faces' planes: bind matrices (a count
	// first) and per-node poses (here empty).
	std::string bind;
	const uint32_t count = (uint32_t)m.nodes.size();
	bind.append((const char *)&count, 4);
	bind.append(64u * count, '\0');
	bind.append((const char *)&count, 4);
	m.bytes = bytes + bind;
	m.bind = bytes.size();
	m.tree = m.bytes.size();
	HeadGroup g0{ 0x0065, hull, "hull.material" }, g1{ 0x0065, glow, "glow.material" };
	m.groups = { g0, g1 };
	m.tags = true;
	m.parts = { { 1, hull, "hull.material" }, { 0, hull, "hull.material" } };
	std::vector<Cut> cuts(m.nodes.size());
	for(size_t i = 0; i < m.nodes.size(); ++i)
		for(const Group &g : m.nodes[i].groups)
			cuts[i].groups.push_back({ &g, m.nodes[i].verts, g.indices, m.nodes[i].planes });
	std::string out = WriteHead(m, cuts);
	Check(!out.empty(), "synthetic head written");
	WriteTree(m, cuts, 0, out);
	out.append(kEND, 4);
	const uint32_t length = (uint32_t)(out.size() - 52);
	memcpy(&out[48], &length, 4);
	return out;
}

static size_t Triangles(const Node &n)
{
	size_t t = 0;
	for(const Group &g : n.groups) t += g.indices.size() / 3;
	return t;
}
// The area of a mesh's triangles, in model space, its flames left out.
static double Area(const Mesh &m)
{
	double area = 0.0;
	for(const Node &n : m.nodes)
	{
		if(n.Flame()) continue;
		for(const Group &g : n.groups)
			for(size_t k = 0; k + 2 < g.indices.size(); k += 3)
			{
				float p[3][3];
				for(int v = 0; v < 3; ++v) ToModel(n.world, &n.verts[8u * (g.vbase + g.indices[k + v])], p[v]);
				const double e1[3] = { p[1][0] - p[0][0], p[1][1] - p[0][1], p[1][2] - p[0][2] }, e2[3] = { p[2][0] - p[0][0], p[2][1] - p[0][1], p[2][2] - p[0][2] };
				const double c[3] = { e1[1] * e2[2] - e1[2] * e2[1], e1[2] * e2[0] - e1[0] * e2[2], e1[0] * e2[1] - e1[1] * e2[0] };
				area += 0.5 * std::sqrt(c[0] * c[0] + c[1] * c[1] + c[2] * c[2]);
			}
	}
	return area;
}

int main(void)
{
	Mesh m;
	const std::string synthetic = Synthetic();
	Check(Read(synthetic, m), "the synthetic mesh reads back");
	Check(m.nodes.size() == 4 && Triangles(m.nodes[0]) == 16 && Triangles(m.nodes[2]) == 2, "its nodes and triangles");
	Check(m.parts.size() == 2 && m.groups.size() == 1, "its head: parts for the fin and the hull, one material (no flame part)");
	float box[6];
	// The front half (z 0 .. 4.5 of the box).
	const std::string front = Piece(m, 2, 0.5f, 1.01f, box);
	Mesh f;
	Check(!front.empty() && Read(front, f), "the front piece reads");
	Check(Triangles(f.nodes[0]) == 2 * 8, "the hull keeps its front half and the same again inside");
	Check(f.nodes[1].groups.empty() && f.nodes[1].verts.empty(), "the fin, behind the cut, has no geometry left");
	Check(Triangles(f.nodes[2]) == 2 && f.nodes[2].verts.size() == m.nodes[2].verts.size(), "the flame stays whole");
	Check(f.nodes[3].groups.empty(), "the hard point stays a point");
	Check(f.parts.size() == 1 && f.parts[0].node == 0, "the head names only what is left");
	Check(std::fabs(box[2] - 2.0f) < 0.01f && std::fabs(box[5] - 2.0f) < 0.01f, "the piece's box: z 0 .. 4");
	// Inside walls: the kept triangles again, turned.
	const Group &g = f.nodes[0].groups[0];
	Check(g.indices[24] == g.indices[0] && g.indices[25] == g.indices[2] && g.indices[26] == g.indices[1], "inside walls turn the other way");
	float p0[4], p8[4];
	memcpy(p0, &f.nodes[0].planes[0], 16); memcpy(p8, &f.nodes[0].planes[16 * 8], 16);
	Check(p8[1] == -p0[1], "and so do their planes");
	// The back quarter: the fin with it, no inside walls for the fin (whole).
	const std::string back = Piece(m, 2, 0.0f, 0.25f, box);
	Mesh b;
	Check(!back.empty() && Read(back, b), "the back piece reads");
	Check(Triangles(b.nodes[1]) == 2, "the fin, whole, has no inside walls");
	Check(Triangles(b.nodes[0]) > 0 && Triangles(b.nodes[0]) < 16, "the hull keeps its back");
	// Nothing on a side: no piece.
	Check(Piece(m, 2, 2.0f, 3.0f, box).empty(), "an empty piece is none");
	Check(Piece(m, 1, 0.0f, 1.0f, box).empty(), "only along x or z");
	// Broken bytes read as nothing.
	std::string broken = synthetic;
	broken[broken.size() - 9] ^= 0x55;
	Mesh x;
	Check(!Read(broken.substr(0, broken.size() - 1), x), "a cut-short file is no mesh");
	{
		// The projection: a dark wreck whose mesh can be cut gets its seven
		// pieces, each an ODF of its own; the fire stays on the pieces that
		// hold its hard point; the wreck names its pieces; no room, no pieces.
		using namespace vrv::runtime;
		const std::string odf = "// VRV: the classic wreck of ivscout\r\n[GameObjectClass]\r\nclassLabel = \"powerup\"\r\ngeometryName = \"synth.xsi\"\r\n"
			"collisionName = \"synthcol.xsi\"\r\ncanCollide = true\r\neffectHard1 = \"hp_light_1\"\r\neffectName1 = \"dmgvhcl4\"\r\n[VrvWreck]\r\ntier = 1\r\n";
		std::map<std::string, std::string> projected = { { "vrv_wreck_ivscout.odf", odf }, { "synth.msh", synthetic } };
		Check(ProjectWreckPieces(projected, 50u * 1024 * 1024) == 1, "the wreck gets pieces");
		const auto wreck = Lines(projected.at("vrv_wreck_ivscout.odf"));
		Check(Unquote(Get(wreck, "vrvwreck", "pieces")) == "vrv_wreck_ivscout_", "and names them");
		int burning = 0;
		for(const char *code : { "b25", "f75", "b50", "f50", "b75", "f25", "m50" })
		{
			const std::string name = std::string("vrv_wreck_ivscout_") + code;
			Check(projected.count(name + ".odf") && projected.count(std::string("synth_") + code + ".msh"), "every piece: an ODF and a mesh");
			const auto piece = Lines(projected.at(name + ".odf"));
			Mesh pm;
			Check(Read(projected.at(std::string("synth_") + code + ".msh"), pm), "every piece mesh reads");
			Check(Unquote(Get(piece, "gameobjectclass", "geometryname")) == std::string("synth_") + code + ".xsi" &&
				Get(piece, "gameobjectclass", "cancollide").find("false") == 0 && Get(piece, "gameobjectclass", "collisionname").empty() &&
				!Get(piece, "vrvwreck", "box").empty() && Unquote(Get(piece, "vrvwreck", "piece")) == code && Get(piece, "vrvwreck", "pieces").empty(),
				"a piece: its mesh, its box, no collision, no pieces of its own");
			if(!Get(piece, "gameobjectclass", "effecthard1").empty()) ++burning;
			else Check(Get(piece, "gameobjectclass", "effectname1").empty(), "no fire, no effect");
		}
		Check(burning == 3, "the fire (at the front) burns on the front quarter, half and three quarters");
		std::map<std::string, std::string> tight = { { "vrv_wreck_ivscout.odf", odf }, { "synth.msh", synthetic } };
		Check(ProjectWreckPieces(tight, 1000) == 0 && tight.size() == 2 && Get(Lines(tight.at("vrv_wreck_ivscout.odf")), "vrvwreck", "pieces").empty(),
			"without room the wreck stays whole");
	}
	char dir[512] = "";
	size_t size = 0;
	if((getenv_s(&size, dir, sizeof(dir), "BZCC_DIR") == 0) && dir[0])
	{
		std::ifstream in(std::string(dir) + "\\bz2r_res\\baked\\ISDF\\vehicles\\ivscout00.msh", std::ios::binary);
		if(in)
		{
			const std::string bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
			Mesh s;
			Check(Read(bytes, s) && s.nodes.size() == 25, "ivscout00 reads: 25 nodes");
			size_t tris = 0;
			for(const Node &n : s.nodes) tris += Triangles(n);
			Check(tris == 1448, "ivscout00: 1448 triangles");
			const std::string piece = Piece(s, 2, 0.5f, 1.01f, box);
			Mesh p;
			Check(!piece.empty() && Read(piece, p) && piece.size() < bytes.size() / 2, "ivscout00's front half reads, under half the size");
			int flames = 0;
			size_t flameTris = 0;
			for(size_t i = 0; i < p.nodes.size(); ++i)
				if(p.nodes[i].Flame()) { flames += (p.nodes[i].verts == s.nodes[i].verts) ? 1 : -100; flameTris += Triangles(s.nodes[i]); }
			Check(flames == 1, "ivscout00's flame stays as it is");
			// The pieces of a split make the whole once: their hulls' areas
			// add up to the craft's (the flame rides on every piece), and each
			// lies on its side of the cut.
			(void)flameTris;
			const double whole = Area(s);
			const float sets[4][2] = { { 0.25f, -1.0f }, { 0.5f, -1.0f }, { 0.75f, -1.0f }, { 0.25f, 0.75f } };
			float frame[16], halfs[3];
			memcpy(frame, &s.bytes[s.box + 4], 64);
			memcpy(halfs, &s.bytes[s.box + 68], 12);
			for(const auto &set : sets)
			{
				std::vector<std::pair<float, float>> ranges;
				if(set[1] < 0.0f) ranges = { { -1.0e9f, set[0] }, { set[0], 1.0e9f } };
				else ranges = { { -1.0e9f, set[0] }, { set[0], set[1] }, { set[1], 1.0e9f } };
				double sum = 0.0;
				for(const auto &r : ranges)
				{
					Mesh q;
					const std::string bytes2 = Piece(s, 2, r.first, r.second, box, false);
					Check(!bytes2.empty() && Read(bytes2, q), "a piece without inside walls reads");
					sum += Area(q);
					// Its box along the cut axis stays within its cuts.
					const float from = (box[2] - box[5] - frame[14] + halfs[2]) / (2.0f * halfs[2]), to = (box[2] + box[5] - frame[14] + halfs[2]) / (2.0f * halfs[2]);
					Check(from >= r.first - 0.001f && to <= r.second + 0.001f, "a piece lies between its cuts");
				}
				Check(std::fabs(sum - whole) < 0.001 * whole, "ivscout00's pieces of a split hold the whole hull once");
			}
			printf("ivscout00: %zu bytes, front half %zu\n", bytes.size(), piece.size());
		}
	}
	printf("PASS: %d wreck mesh checks\n", checks);
	return 0;
}
