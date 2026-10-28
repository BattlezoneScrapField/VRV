// The live mirror brush (EditorBrush.h) on the editor's height page: the
// hook (EngineEditorBrush.h) calls Copy after each touch of the editor's own
// brush. Copy runs inside the editor's frame, so it calls nothing of the
// game's but the ground's own (no IFace, no log): the UI tick hands it the
// Mirror tab's settings (SetLive) and logs each stroke once it ends.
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
	int source = -1, slices = 0;
	brush::Cells area; // every box the copies wrote, for the log
	long long time = 0, slowest = 0; // the copies' time, performance counter ticks
	long long plan = 0, undo = 0, set = 0, rebuild = 0; // and its parts
};
Stroke stroke;
unsigned lastTouches = 0;
// The hook goes in once a time live turns on (a failure is logged once).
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

void Copy(int)
{
	if(!live.on) return;
	unsigned char *const image = nativeBrush.Image();
	if(!image) return;
	++stroke.touches;
	++seen.touches;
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
		const int *const at = reinterpret_cast<const int *>(image + BrushHook::kCELLS);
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
		// The copies read only the brushed cells and two round them: read
		// those once (a sampled copy reads four points a write).
		static std::vector<float> around;
		const int nx0 = brushed.x0 - 2, nz0 = brushed.z0 - 2, nw = brushed.x1 - brushed.x0 + 5, nd = brushed.z1 - brushed.z0 + 5;
		around.resize(static_cast<size_t>(nw) * static_cast<size_t>(nd));
		for(int j = 0; j < nd; ++j)
			for(int i = 0; i < nw; ++i) around[static_cast<size_t>(j) * nw + i] = Ground(nx0 + i, nz0 + j) ? Height(image, nx0 + i, nz0 + j) : 0.0f;
		const auto read = [image, nx0, nz0, nw, nd](int x, int z) {
			const int i = x - nx0, j = z - nz0;
			if(i >= 0 && j >= 0 && i < nw && j < nd) return around[static_cast<size_t>(j) * nw + i];
			return Ground(x, z) ? Height(image, x, z) : 0.0f;
		};
		static std::vector<brush::Cells> boxes;
		const std::vector<brush::Write> writes = brush::Plan(f, g, brushed, read, boxes);
		long long mark = Now();
		stroke.plan += mark - start.QuadPart;
		const auto Lap = [&mark](long long &into) { const long long now = Now(); into += now - mark; mark = now; };
		if(writes.empty()) return;
		// The old heights of every box go into the stroke's undo first, at
		// once: the record grows to the box round all of them.
		brush::Cells all;
		for(const brush::Cells &b : boxes) Grow(all, b);
		if(!Ground(all.x0 - 1, all.z0 - 1) || !Ground(all.x1 + 1, all.z1 + 1)) { ++stroke.failed; return; }
		const int keep[4] = { all.x0, all.z0, all.x1, all.z1 };
		if(!KeepForUndo(image, keep)) { ++stroke.noUndo; return; }
		Lap(stroke.undo);
		for(const brush::Write &w : writes) SetHeight(image, w.x, w.z, w.height);
		Lap(stroke.set);
		for(const brush::Cells &b : boxes) Rebuild(image, b.x0 - 1, b.z0 - 1, b.x1 + 1, b.z1 + 1);
		RefreshWorld(image);
		Lap(stroke.rebuild);
		++stroke.copied;
		++seen.copied;
		stroke.writes += static_cast<unsigned>(writes.size());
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
		VrvLog("Editor live brush: %u touches, %u copied (source %d/%d), %u points in %u boxes, cells %d..%d x %d..%d; %u without undo, %u failed; %.1f ms (plan %.1f, undo %.1f, heights %.1f, rebuild %.1f), slowest touch %.2f ms",
			stroke.touches, stroke.copied, stroke.source + 1, stroke.slices, stroke.writes, stroke.boxes, stroke.area.x0, stroke.area.x1,
			stroke.area.z0, stroke.area.z1, stroke.noUndo, stroke.failed, static_cast<double>(stroke.time) * ms, static_cast<double>(stroke.plan) * ms,
			static_cast<double>(stroke.undo) * ms, static_cast<double>(stroke.set) * ms, static_cast<double>(stroke.rebuild) * ms, static_cast<double>(stroke.slowest) * ms);
		stroke = Stroke();
	}
	lastTouches = stroke.touches;
	if(live.on && !tried)
	{
		tried = true;
		VrvLog("Editor live brush: %s; map cells %d..%d x %d..%d", nativeBrush.Install(GetModuleHandleW(nullptr), Copy) ?
			"on (height page)" : "unavailable (engine version/signature or patch conflict)", live.minX, live.minX + live.width - 1,
			live.minZ, live.minZ + live.depth - 1);
	}
	else if(!live.on && tried)
	{
		tried = false;
		if(!nativeBrush.Remove()) VrvLog("Editor live brush: restore unavailable");
	}
}

void Release()
{
	SetLive(Live());
}

const Seen &Watched() { return seen; }

} }
