// The live mirror brush (EditorBrush.h) on the editor's height, colour and
// texture pages: the hooks (EngineEditorBrush.h) call Copy after each touch
// of the editor's own brush. Copy runs inside the editor's frame, so it
// calls nothing of the game's but the ground's own (no IFace, no log): the
// UI tick hands it the Mirror tab's settings (SetLive) and logs each stroke
// once it ends.
// Its own TU: EngineEditorBrush.h brings windows.h, whose RGB() is not the
// SDK's (CLAUDE.md).
#include <vector>
#include "EditorBrush.h"
#include "EditorBrushHost.h"
#include "EngineEditorBrush.h"
#include "VrvLog.h"

namespace vrv { namespace editorbrush {

namespace {

Live live;

// What the brush did since the last log line.
struct Stroke
{
	unsigned touches = 0, copied = 0, writes = 0, boxes = 0, noUndo = 0, failed = 0;
	unsigned pages = 0; // a bit for each page touched
	int source = -1, slices = 0;
	brush::Cells area; // every box the copies wrote, for the log
	long long time = 0, slowest = 0; // the copies' time, performance counter ticks
	long long plan = 0, undo = 0, set = 0, rebuild = 0; // and its parts
};
Stroke stroke;
unsigned lastTouches = 0;
// The hooks go in once a time live turns on (a failure is logged once).
bool tried = false;
Seen seen;

long long Now() { LARGE_INTEGER t = {}; QueryPerformanceCounter(&t); return t.QuadPart; }

void Grow(brush::Cells &into, const brush::Cells &c)
{
	if(into.Empty()) { into = c; return; }
	into.x0 = into.x0 < c.x0 ? into.x0 : c.x0;
	into.z0 = into.z0 < c.z0 ? into.z0 : c.z0;
	into.x1 = into.x1 > c.x1 ? into.x1 : c.x1;
	into.z1 = into.z1 > c.z1 ? into.z1 : c.z1;
}

unsigned char *Image(int page)
{
	switch(page)
	{
	case kHEIGHT: return heightBrush.Image();
	case kCOLOUR: return colourBrush.Image();
	case kTEXTURE: return textureBrush.Image();
	}
	return nullptr;
}

// The values round the brushed cells (and two round them), read once into
// values: a sampled copy reads four points a write.
template<class Value, class Get>
struct Around
{
	std::vector<Value> &values;
	int x0, z0, w, d;
	Get get;
	Around(std::vector<Value> &v, const brush::Cells &c, Get g) : values(v), x0(c.x0 - 2), z0(c.z0 - 2), w(c.x1 - c.x0 + 5), d(c.z1 - c.z0 + 5), get(g)
	{
		values.resize(static_cast<size_t>(w) * static_cast<size_t>(d));
		for(int j = 0; j < d; ++j)
			for(int i = 0; i < w; ++i) values[static_cast<size_t>(j) * w + i] = Ground(x0 + i, z0 + j) ? get(x0 + i, z0 + j) : Value();
	}
	Value operator()(int x, int z) const
	{
		const int i = x - x0, j = z - z0;
		if(i >= 0 && j >= 0 && i < w && j < d) return values[static_cast<size_t>(j) * w + i];
		return Ground(x, z) ? get(x, z) : Value();
	}
};
template<class Value, class Get>
Around<Value, Get> Read(std::vector<Value> &values, const brush::Cells &c, Get get) { return Around<Value, Get>(values, c, get); }

void Copy(int page, int)
{
	if(!live.on) return;
	unsigned char *const image = Image(page);
	if(!image) return;
	++stroke.touches;
	++seen.touches;
	stroke.pages |= 1u << page;
	LARGE_INTEGER start = {};
	QueryPerformanceCounter(&start);
	struct Timed
	{
		const LARGE_INTEGER &start;
		~Timed()
		{
			LARGE_INTEGER end = {};
			QueryPerformanceCounter(&end);
			const long long spent = end.QuadPart - start.QuadPart;
			stroke.time += spent;
			stroke.slowest = spent > stroke.slowest ? spent : stroke.slowest;
		}
	} timed{ start };
	try
	{
		const int *const at = reinterpret_cast<const int *>(image + kSITE[page].cells);
		const brush::Cells brushed = { at[0], at[1], at[2], at[3] };
		for(int k = 0; k < 4; ++k) seen.last[k] = at[k];
		if(brushed.Empty()) return;
		terrain::Grid g;
		g.minX = live.minX;
		g.minZ = live.minZ;
		g.width = live.width;
		g.depth = live.depth;
		terrain::Symmetry s;
		s.mirror = live.mirror;
		s.count = live.count;
		s.seam = live.seam;
		brush::Middle(brushed, s.x, s.z);
		terrain::Folder f;
		if(!terrain::Lay(g, s, f)) return;
		stroke.source = f.source;
		stroke.slices = f.slices;
		// The texture page paints the texture its stroke's record keeps.
		const int texture = page == kTEXTURE ? StrokeTexture(image) : 0;
		if(texture < 0) { ++stroke.noUndo; return; }
		if(page == kTEXTURE) seen.texture = texture;
		static std::vector<brush::Cells> boxes;
		static std::vector<brush::Source> sources;
		sources = brush::Sources(f, g, brushed, boxes);
		long long mark = start.QuadPart;
		const auto Lap = [&mark](long long &into) { const long long now = Now(); into += now - mark; mark = now; };
		if(sources.empty()) { Lap(stroke.plan); return; }
		// The values the copies take, read before any of them is written.
		static std::vector<float> heights;
		static std::vector<unsigned> colours;
		static std::vector<int> weights;
		if(page == kHEIGHT)
		{
			static std::vector<double> cache;
			const auto around = Read(cache, brushed, [image](int x, int z) { return static_cast<double>(Height(image, x, z)); });
			heights.clear();
			for(const brush::Source &p : sources) heights.push_back(static_cast<float>(brush::Sample(g, p.si, p.sj, around, brush::Between)));
		}
		else if(page == kCOLOUR)
		{
			static std::vector<unsigned> cache;
			const auto around = Read(cache, brushed, [image](int x, int z) { return Colour(image, x, z); });
			colours.clear();
			for(const brush::Source &p : sources) colours.push_back(brush::Sample(g, p.si, p.sj, around, brush::MixColour));
		}
		else
		{
			static std::vector<int> cache;
			const auto around = Read(cache, brushed, [image, texture](int x, int z) { return Weight(image, x, z, texture); });
			weights.clear();
			for(const brush::Source &p : sources) weights.push_back(brush::Sample(g, p.si, p.sj, around, brush::MixWeight));
		}
		Lap(stroke.plan);
		// The old values of every box go into the stroke's undo first, at
		// once: the record grows to the box round all of them.
		brush::Cells all;
		for(const brush::Cells &b : boxes) Grow(all, b);
		if(!Ground(all.x0 - 1, all.z0 - 1) || !Ground(all.x1 + 1, all.z1 + 1)) { ++stroke.failed; return; }
		const int keep[4] = { all.x0, all.z0, all.x1, all.z1 };
		if(!KeepForUndo(image, page, keep)) { ++stroke.noUndo; return; }
		Lap(stroke.undo);
		for(size_t n = 0; n < sources.size(); ++n)
		{
			const brush::Source &p = sources[n];
			if(page == kHEIGHT) SetHeight(image, p.x, p.z, heights[n]);
			else if(page == kCOLOUR) SetColour(image, p.x, p.z, colours[n]);
			else SetWeight(image, p.x, p.z, texture, weights[n]);
		}
		// Each block of 16 cells a texture copy wrote takes the layer's tile
		// of its first point's source block, as the brush gives its own.
		if(page == kTEXTURE)
		{
			static std::vector<std::pair<long long, int>> tiles;
			tiles.clear();
			for(const brush::Source &p : sources)
			{
				const long long block = (static_cast<long long>(p.z & ~15) << 32) ^ static_cast<unsigned>(p.x & ~15);
				bool known = false;
				for(const auto &t : tiles) known = known || t.first == block;
				if(known) continue;
				const int sx = g.minX + static_cast<int>(std::floor(p.si + 0.5)), sz = g.minZ + static_cast<int>(std::floor(p.sj + 0.5));
				const int tile = Tile(image, sx, sz, texture);
				tiles.push_back({ block, tile });
				SetTile(image, p.x & ~15, p.z & ~15, texture, tile);
			}
		}
		Lap(stroke.set);
		for(const brush::Cells &b : boxes) Rebuild(image, b.x0 - 1, b.z0 - 1, b.x1 + 1, b.z1 + 1);
		if(page == kHEIGHT) RefreshWorld(image);
		Lap(stroke.rebuild);
		++stroke.copied;
		++seen.copied;
		stroke.writes += static_cast<unsigned>(sources.size());
		stroke.boxes += static_cast<unsigned>(boxes.size());
		Grow(stroke.area, all);
	}
	catch(...)
	{
		++stroke.failed;
	}
}

} // namespace

void SetLive(const Live &next)
{
	live = next;
	if(live.width < 2 || live.depth < 2) live.on = false;
	// A stroke ended: no touch since the last tick.
	if(stroke.touches && stroke.touches == lastTouches)
	{
		LARGE_INTEGER rate = {};
		QueryPerformanceFrequency(&rate);
		const double ms = rate.QuadPart ? 1000.0 / static_cast<double>(rate.QuadPart) : 0.0;
		VrvLog("Editor live brush: %s%s%s page, %u touches, %u copied (source %d/%d), %u points in %u boxes, cells %d..%d x %d..%d; %u without undo, %u failed; %.1f ms (plan %.1f, undo %.1f, values %.1f, rebuild %.1f), slowest touch %.2f ms",
			(stroke.pages & 1u) ? "height " : "", (stroke.pages & 2u) ? "colour " : "", (stroke.pages & 4u) ? "texture" : "",
			stroke.touches, stroke.copied, stroke.source + 1, stroke.slices, stroke.writes, stroke.boxes, stroke.area.x0, stroke.area.x1,
			stroke.area.z0, stroke.area.z1, stroke.noUndo, stroke.failed, static_cast<double>(stroke.time) * ms, static_cast<double>(stroke.plan) * ms,
			static_cast<double>(stroke.undo) * ms, static_cast<double>(stroke.set) * ms, static_cast<double>(stroke.rebuild) * ms, static_cast<double>(stroke.slowest) * ms);
		stroke = Stroke();
	}
	lastTouches = stroke.touches;
	if(live.on && !tried)
	{
		tried = true;
		const HMODULE exe = GetModuleHandleW(nullptr);
		const bool height = heightBrush.Install(exe, Copy), colour = colourBrush.Install(exe, Copy), texture = textureBrush.Install(exe, Copy);
		VrvLog("Editor live brush: height page %s, colour page %s, texture page %s; map cells %d..%d x %d..%d",
			height ? "on" : "unavailable", colour ? "on" : "unavailable", texture ? "on" : "unavailable", live.minX, live.minX + live.width - 1,
			live.minZ, live.minZ + live.depth - 1);
	}
	else if(!live.on && tried)
	{
		tried = false;
		const bool restored = heightBrush.Remove() & colourBrush.Remove() & textureBrush.Remove();
		if(!restored) VrvLog("Editor live brush: restore unavailable");
	}
}

void Release()
{
	SetLive(Live());
}

const Seen &Watched() { return seen; }

namespace {
unsigned char *Verified(int page)
{
	static unsigned char *const image = vrv::messages::VerifiedImage(GetModuleHandleW(nullptr));
	return image && PageCalls(image, page) ? image : nullptr;
}
}

bool PointColour(int x, int z, unsigned &colour)
{
	const unsigned char *const image = Verified(kCOLOUR);
	if(!image || !Ground(x, z)) return false;
	colour = Colour(image, x, z);
	return true;
}

bool PointWeight(int x, int z, int texture, int &weight)
{
	const unsigned char *const image = Verified(kTEXTURE);
	if(!image || !Ground(x, z) || texture < 0) return false;
	weight = Weight(image, x, z, texture);
	return true;
}

bool RestartWithoutAsking()
{
	// 2.0.185 mission.restart (RVA11c91d) asks "Are you sure you want to
	// restart?" and its OK runs RVA11c3d8 (cdecl, one unused int): the
	// running map loaded again by its name. While a pause screen is up the
	// command skips the question and makes the same call (push 0, call, pop
	// at RVA11ca0a), which is what VRV does here.
	unsigned char *image = vrv::messages::VerifiedImage(GetModuleHandleW(nullptr));
	if(!image) return false;
	const DWORD kRESTART = 0x11c3d8, kASKED = 0x11ca0a;
	const unsigned char entry[] = { 0x55,0x8b,0xec,0x81,0xec,0x1c,0x02,0x00,0x00 };
	unsigned char direct[8] = { 0x6a,0x00,0xe8,0,0,0,0,0x59 };
	const auto relative = static_cast<std::uint32_t>(kRESTART - (kASKED + 7));
	std::memcpy(direct + 3, &relative, 4);
	if(!Matches(image + kRESTART, entry, sizeof(entry)) || !Matches(image + kASKED, direct, sizeof(direct))) return false;
	using Restart = void (__cdecl *)(int);
	reinterpret_cast<Restart>(image + kRESTART)(0);
	return true;
}

bool PointTile(int x, int z, int layer, int &tile)
{
	const unsigned char *const image = Verified(kTEXTURE);
	if(!image || !Ground(x, z) || layer < 0 || layer > 3) return false;
	tile = Tile(image, x, z, layer);
	return true;
}

bool SaveBackupWithoutRenaming(const wchar_t *bznPath)
{
	if(!bznPath || !bznPath[0]) return false;
	unsigned char *image = vrv::messages::VerifiedImage(GetModuleHandleW(nullptr));
	if(!image) return false;
	const DWORD kFLUSH_TERRAIN = 0x21b2e7, kSAVE_DIRECT = 0x21b3fd, kRELOAD_TRN = 0x26bedf;
	const DWORD kTERRAIN_SAVE_FLAG = 0x45dc5f, kMISSION_FILENAME = 0x48af18, kACTIVE_TRN_PATH = 0x48b060;
	const DWORD kMAP_TRN_FILENAME = 0x4c2e58, kEDITOR_SAVE_MODE = 0xa87c0a8, kSAVE_DIALOG_PATH = 0xa8b0d98;
	const unsigned char flushTail[] = { 0xe8, 0x7c, 0x72, 0x05, 0x00, 0x59, 0x59, 0x59, 0xc3 };
	const unsigned char saveHead[] = { 0x56, 0x8b, 0xf1, 0xe8, 0xac, 0x56, 0xfd, 0xff, 0x0f, 0xb6, 0x05 };
	const unsigned char saveTail[] = { 0x33, 0xd2, 0x50, 0x8b, 0xce, 0xe8, 0x94, 0xfc, 0xff, 0xff, 0x59, 0x5e, 0xc3 };
	const unsigned char trnMid[] = { 0x74, 0x07, 0x8b, 0xcf, 0xe8, 0xff, 0xea, 0xef, 0xff };
	if(!Matches(image + kFLUSH_TERRAIN + 25, flushTail, sizeof(flushTail)) ||
		!Matches(image + kSAVE_DIRECT, saveHead, sizeof(saveHead)) ||
		!Matches(image + kSAVE_DIRECT + 15, saveTail, sizeof(saveTail)) ||
		!Matches(image + kRELOAD_TRN + 17, trnMid, sizeof(trnMid))) return false;
	if(*reinterpret_cast<unsigned char *const *>(image + kSAVE_DIRECT + 11) != image + kTERRAIN_SAVE_FLAG ||
		*reinterpret_cast<unsigned char *const *>(image + kRELOAD_TRN + 13) != image + kACTIVE_TRN_PATH) return false;
	if(!vrv::messages::Readable(image + kMISSION_FILENAME, 64) ||
		!vrv::messages::Readable(image + kMAP_TRN_FILENAME, 100) ||
		!vrv::messages::Readable(image + kACTIVE_TRN_PATH, 260) ||
		!vrv::messages::Readable(image + kEDITOR_SAVE_MODE, sizeof(int)) ||
		!vrv::messages::Readable(image + kSAVE_DIALOG_PATH, 260 * sizeof(wchar_t))) return false;

	char savedMission[64] = {}, savedMapTrn[100] = {}, savedActiveTrn[260] = {};
	wchar_t savedDialogPath[260] = {};
	std::memcpy(savedMission, image + kMISSION_FILENAME, sizeof(savedMission));
	std::memcpy(savedMapTrn, image + kMAP_TRN_FILENAME, sizeof(savedMapTrn));
	std::memcpy(savedActiveTrn, image + kACTIVE_TRN_PATH, sizeof(savedActiveTrn));
	std::memcpy(savedDialogPath, image + kSAVE_DIALOG_PATH, sizeof(savedDialogPath));
	const unsigned char savedTerrainFlag = *(image + kTERRAIN_SAVE_FLAG);
	const int savedEditorMode = *reinterpret_cast<const int *>(image + kEDITOR_SAVE_MODE);

	*(image + kTERRAIN_SAVE_FLAG) = 1;
	*reinterpret_cast<int *>(image + kEDITOR_SAVE_MODE) = 1;
	using FlushTerrain = void (__cdecl *)();
	using SaveDirect = bool (__fastcall *)(const wchar_t *);
	using ReloadTrn = void (__fastcall *)(const char *);
	reinterpret_cast<FlushTerrain>(image + kFLUSH_TERRAIN)();
	const bool ok = reinterpret_cast<SaveDirect>(image + kSAVE_DIRECT)(bznPath);

	*(image + kTERRAIN_SAVE_FLAG) = savedTerrainFlag;
	*reinterpret_cast<int *>(image + kEDITOR_SAVE_MODE) = savedEditorMode;
	std::memcpy(image + kMISSION_FILENAME, savedMission, sizeof(savedMission));
	std::memcpy(image + kMAP_TRN_FILENAME, savedMapTrn, sizeof(savedMapTrn));
	std::memcpy(image + kSAVE_DIALOG_PATH, savedDialogPath, sizeof(savedDialogPath));
	if(savedActiveTrn[0]) reinterpret_cast<ReloadTrn>(image + kRELOAD_TRN)(savedActiveTrn);
	else std::memcpy(image + kACTIVE_TRN_PATH, savedActiveTrn, sizeof(savedActiveTrn));
	return ok;
}

} }
