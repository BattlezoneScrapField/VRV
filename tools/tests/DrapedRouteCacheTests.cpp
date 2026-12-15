#include "DrapedRouteCache.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <memory>
#include <vector>

using namespace vrv::satrts;

static int gChecks = 0;
static void Check(bool ok, const char *why) {
    ++gChecks;
    if (!ok) {
        std::fprintf(stderr, "FAIL DrapedRouteCache: %s\n", why);
        std::exit(1);
    }
}

struct RecordedDraw {
    std::vector<vrv::marker::Vertex> vertices;
    std::vector<std::uint16_t>       indices;
    int                              submitCount = 0;

    void Submit(const vrv::marker::Mesh &m) {
        ++submitCount;
        const std::uint16_t base = static_cast<std::uint16_t>(vertices.size());
        for (int i = 0; i < m.vertexCount; ++i) vertices.push_back(m.vertices[i]);
        for (int i = 0; i < m.indexCount; ++i)  indices.push_back(static_cast<std::uint16_t>(base + m.indices[i]));
    }
};

// Verbatim reference implementation of the original uncached drawRibbon loop
// from SatelliteRtsHost.cpp (pre-P0-08) for exact geometry parity verification.
template <class HeightFn>
static void ReferenceDrawRibbon(vrv::marker::Mesh &mesh, RecordedDraw &rec,
                                const Vec3 &a, const Vec3 &b, float half,
                                int style, float dash, float gap, float dot, float period,
                                float &pattern, const float rgba[4], float u, float v,
                                HeightFn &&heightFn) {
    const float dx = b.x - a.x;
    const float dz = b.z - a.z;
    const float len = std::sqrt(dx * dx + dz * dz);
    if (len <= 0.75f || len >= 8192.0f) { pattern += len; return; }
    if (rgba[3] <= 0.001f) { pattern += len; return; }
    const float nx = (dz / len) * half;
    const float nz = (-dx / len) * half;
    const int segs = (std::min)(style == 0 ? 128 : 256, static_cast<int>(len / (style == 0 ? 8.0f : 1.2f)) + 1);
    const float segment = len / static_cast<float>(segs);
    bool havePrevY = false;
    float prevY0 = 0.0f, prevY1 = 0.0f;
    for (int s = 0; s < segs; ++s) {
        const float phase = style == 0 ? 0.0f : std::fmod(pattern + (static_cast<float>(s) + 0.5f) * segment, period);
        const bool on = style == 0 ||
            (style == 3 ? (phase < dash || (phase >= dash + gap && phase < dash + gap + dot)) : phase < dash);
        if (on) {
            const float t0 = static_cast<float>(s) / static_cast<float>(segs);
            const float t1 = static_cast<float>(s + 1) / static_cast<float>(segs);
            const float ax = a.x + dx * t0, az = a.z + dz * t0;
            const float bx = a.x + dx * t1, bz = a.z + dz * t1;
            const float y0 = havePrevY ? prevY0 : heightFn(ax - nx, az - nz);
            const float y1 = havePrevY ? prevY1 : heightFn(ax + nx, az + nz);
            const float y2 = heightFn(bx + nx, bz + nz);
            const float y3 = heightFn(bx - nx, bz - nz);
            const float ys[4] = { y0, y1, y2, y3 };
            float minY = 1e30f, maxY = -1e30f;
            bool ok = true;
            for (int i = 0; i < 4; ++i) {
                if (!std::isfinite(ys[i])) { ok = false; break; }
                if (ys[i] < minY) minY = ys[i];
                if (ys[i] > maxY) maxY = ys[i];
            }
            if (ok && maxY - minY <= 8.0f) {
                if (mesh.vertexCount + 4 > static_cast<int>(mesh.vertices.size()) ||
                    mesh.indexCount + 6 > static_cast<int>(mesh.indices.size())) {
                    if (mesh.vertexCount > 0) rec.Submit(mesh);
                    mesh.vertexCount = mesh.indexCount = 0;
                }
                const int base = mesh.vertexCount;
                mesh.vertices[mesh.vertexCount++] = { ax - nx, y0 + 0.30f, az - nz, rgba[0], rgba[1], rgba[2], rgba[3], u, v };
                mesh.vertices[mesh.vertexCount++] = { ax + nx, y1 + 0.30f, az + nz, rgba[0], rgba[1], rgba[2], rgba[3], u, v };
                mesh.vertices[mesh.vertexCount++] = { bx + nx, y2 + 0.30f, bz + nz, rgba[0], rgba[1], rgba[2], rgba[3], u, v };
                mesh.vertices[mesh.vertexCount++] = { bx - nx, y3 + 0.30f, bz - nz, rgba[0], rgba[1], rgba[2], rgba[3], u, v };
                const int tris[6] = { 0, 1, 2, 0, 2, 3 };
                for (int idx : tris) mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + idx);
            }
            prevY0 = y3;
            prevY1 = y2;
            havePrevY = true;
        } else {
            havePrevY = false;
        }
    }
    pattern += len;
}

static bool VerticesExactEqual(const RecordedDraw &a, const RecordedDraw &b) {
    if (a.vertices.size() != b.vertices.size() || a.indices.size() != b.indices.size()) return false;
    for (size_t i = 0; i < a.indices.size(); ++i) {
        if (a.indices[i] != b.indices[i]) return false;
    }
    for (size_t i = 0; i < a.vertices.size(); ++i) {
        const auto &va = a.vertices[i];
        const auto &vb = b.vertices[i];
        if (va.x != vb.x || va.y != vb.y || va.z != vb.z ||
            va.r != vb.r || va.g != vb.g || va.b != vb.b || va.a != vb.a ||
            va.u != vb.u || va.v != vb.v) return false;
    }
    return true;
}

int main() {
    // T-1112: FiniteBits answers as std::isfinite for zeros, denormals,
    // extremes, infinities, NaNs and a sweep of exponent/mantissa patterns.
    {
        const float specials[] = {0.0f, -0.0f, 1.0f, -1.0f, std::numeric_limits<float>::denorm_min(),
            std::numeric_limits<float>::min(), std::numeric_limits<float>::max(), -std::numeric_limits<float>::max(),
            std::numeric_limits<float>::infinity(), -std::numeric_limits<float>::infinity(),
            std::numeric_limits<float>::quiet_NaN(), -std::numeric_limits<float>::quiet_NaN(),
            std::numeric_limits<float>::signaling_NaN()};
        bool same = true;
        for (float v : specials) same = same && (vrv::satrts::FiniteBits(v) == std::isfinite(v));
        for (std::uint32_t bits = 0; bits < 0xffffffffu - 0x00fedcbau; bits += 0x00fedcbau) {
            float v; std::memcpy(&v, &bits, sizeof(v));
            same = same && (vrv::satrts::FiniteBits(v) == std::isfinite(v));
        }
        Check(same, "FiniteBits matches std::isfinite on every tested float");
    }
    // Synthetic undulating terrain with a steep cliff (> 8 m drop) at x in [60, 62]
    float cliffBias = 0.0f;
    auto terrain = [&](float x, float z) -> float {
        float h = 10.0f + 3.0f * std::sin(x * 0.08f) + 2.5f * std::cos(z * 0.07f);
        if (x > 61.0f) h += 14.0f; // steep cliff to test > 8 m rejection parity
        if (x >= 180.0f && x <= 220.0f && z >= 180.0f && z <= 220.0f) h += cliffBias;
        return h;
    };

    // 1. Exact bit-for-bit geometry parity across all 4 styles, cold miss, warm hit,
    //    and moving first span shifting dash phase on downstream static spans!
    auto cachePtr = std::make_unique<RibbonGeometryCache>();
    RibbonGeometryCache &cache = *cachePtr;
    OverlayRenderStats stats;
    const float rgba[4] = { 0.2f, 0.9f, 0.4f, 0.75f };
    const float u = 0.25f, v = 0.5f;

    for (int style = 0; style <= 3; ++style) {
        const float dash = style == 1 ? 3.0f : style == 2 ? 0.9f : 3.4f;
        const float gap  = style == 1 ? 2.2f : style == 2 ? 1.8f : 1.4f;
        const float dot  = 0.9f;
        const float period = style == 3 ? (dash + gap + dot + gap) : (dash + gap);

        // Simulate 3 frames where unit moves forward along leg 0 while spans 1 & 2 stay fixed.
        for (int frame = 0; frame < 3; ++frame) {
            cache.BeginFrame();
            const Vec3 p0{ static_cast<float>(frame) * 3.7f, 0.0f, 5.0f };
            const Vec3 p1{ 45.0f, 0.0f, 20.0f };
            const Vec3 p2{ 90.0f, 0.0f, 35.0f }; // crosses steep cliff at x=61
            const Vec3 p3{ 130.0f, 0.0f, 80.0f };

            RecordedDraw refRec, casRec;
            vrv::marker::Mesh refMesh{}, casMesh{};
            float refPat = 0.0f, casPat = 0.0f;

            ReferenceDrawRibbon(refMesh, refRec, p0, p1, 0.35f, style, dash, gap, dot, period, refPat, rgba, u, v, terrain);
            ReferenceDrawRibbon(refMesh, refRec, p1, p2, 0.35f, style, dash, gap, dot, period, refPat, rgba, u, v, terrain);
            ReferenceDrawRibbon(refMesh, refRec, p2, p3, 0.35f, style, dash, gap, dot, period, refPat, rgba, u, v, terrain);
            if (refMesh.vertexCount > 0) refRec.Submit(refMesh);

            auto submitCas = [&](const vrv::marker::Mesh &m) { casRec.Submit(m); };
            int heightCallsStaticFrame = 0;
            auto countedTerrain = [&](float x, float z) {
                ++heightCallsStaticFrame;
                return terrain(x, z);
            };
            // Span 0 is moving (cacheable=false); spans 1 & 2 are static (cacheable=true).
            cache.EmitSpan(casMesh, submitCas, p0, p1, 0.35f, style, dash, gap, dot, period, casPat, rgba, u, v, 1u, false, terrain, &stats);
            cache.EmitSpan(casMesh, submitCas, p1, p2, 0.35f, style, dash, gap, dot, period, casPat, rgba, u, v, 1u, true, countedTerrain, &stats);
            cache.EmitSpan(casMesh, submitCas, p2, p3, 0.35f, style, dash, gap, dot, period, casPat, rgba, u, v, 1u, true, countedTerrain, &stats);
            if (casMesh.vertexCount > 0) casRec.Submit(casMesh);

            Check(std::fabs(refPat - casPat) < 1e-4f, "accumulated dash phase matches reference");
            Check(VerticesExactEqual(refRec, casRec),
                  "cached draped ribbon emits bit-for-bit identical vertices and indices across all styles and moving dash phases");
            if (frame > 0) {
                Check(heightCallsStaticFrame == 0,
                      "unchanged static spans execute ZERO terrain height queries on subsequent frames even as dash phase scrolls");
            }
        }
    }
    Check(stats.spanCacheHits > 0 && stats.spanCacheMisses > 0 && stats.movingFirstSpans > 0,
          "render profiler records hits, misses, and moving first spans");

    // 2. Local terrain invalidation updates affected span while keeping distant span cached!
    {
        auto lcachePtr = std::make_unique<RibbonGeometryCache>();
        auto cellsPtr  = std::make_unique<TerrainCellCache>();
        RibbonGeometryCache &lcache = *lcachePtr;
        TerrainCellCache &cells = *cellsPtr;
        OverlayRenderStats lstats;
        lcache.BeginFrame();

        auto cellTerrain = [&](float x, float z) -> float {
            const int gx = static_cast<int>(std::floor(x * 0.5f));
            const int gz = static_cast<int>(std::floor(z * 0.5f));
            auto fetch = [&](int cx, int cz) { return terrain(static_cast<float>(cx) * 2.0f, static_cast<float>(cz) * 2.0f); };
            const float h00 = cells.Get(gx, gz, fetch, &lstats);
            const float h10 = cells.Get(gx + 1, gz, fetch, &lstats);
            const float h01 = cells.Get(gx, gz + 1, fetch, &lstats);
            const float h11 = cells.Get(gx + 1, gz + 1, fetch, &lstats);
            const float fx = x * 0.5f - static_cast<float>(gx);
            const float fz = z * 0.5f - static_cast<float>(gz);
            return (h00 + (h10 - h00) * fx) * (1.0f - fz) + (h01 + (h11 - h01) * fx) * fz;
        };

        RecordedDraw rec;
        vrv::marker::Mesh m{};
        auto submit = [&](const vrv::marker::Mesh &mm) { rec.Submit(mm); };
        float pat = 0.0f;
        // Span A near (200, 200), Span B far away at (500, 500)
        lcache.EmitSpan(m, submit, {185,0,185}, {215,0,215}, 0.35f, 0, 0, 0, 0, 1, pat, rgba, u, v, 1u, true, cellTerrain, &lstats);
        lcache.EmitSpan(m, submit, {500,0,500}, {540,0,540}, 0.35f, 0, 0, 0, 0, 1, pat, rgba, u, v, 1u, true, cellTerrain, &lstats);
        if (m.vertexCount > 0) rec.Submit(m);
        const float oldY = rec.vertices[0].y;
        Check(lstats.terrainCellHits > 0, "TerrainCellCache reuses shared 2 m vertices along ribbon");

        // Flatten/raise terrain at (200, 200) by +5 m and invalidate ONLY that region!
        cliffBias = 5.0f;
        const int clearedCells = cells.InvalidateRegion(200.0f, 200.0f, 30.0f);
        const int clearedSpans = lcache.InvalidateRegion(200.0f, 200.0f, 30.0f);
        Check(clearedCells > 0 && clearedSpans == 1,
              "local terrain invalidation expires only cells and spans inside the flattened region");

        lcache.BeginFrame();
        const auto hitsBefore = lstats.spanCacheHits;
        const auto missesBefore = lstats.spanCacheMisses;
        rec = {}; m = {}; pat = 0.0f;
        lcache.EmitSpan(m, submit, {185,0,185}, {215,0,215}, 0.35f, 0, 0, 0, 0, 1, pat, rgba, u, v, 1u, true, cellTerrain, &lstats);
        lcache.EmitSpan(m, submit, {500,0,500}, {540,0,540}, 0.35f, 0, 0, 0, 0, 1, pat, rgba, u, v, 1u, true, cellTerrain, &lstats);
        if (m.vertexCount > 0) rec.Submit(m);
        Check(std::fabs(rec.vertices[0].y - (oldY + 5.0f)) < 0.01f,
              "invalidated span reflects updated terrain height immediately");
        Check(lstats.spanCacheMisses == missesBefore + 1 && lstats.spanCacheHits == hitsBefore + 1,
              "unaffected distant span stays a warm cache hit during local terrain flattening");
    }

    // 3. Visibility rejection: zero-alpha span does zero height calls and zero quads
    {
        auto zcachePtr = std::make_unique<RibbonGeometryCache>();
        RibbonGeometryCache &zcache = *zcachePtr;
        OverlayRenderStats zstats;
        RecordedDraw rec;
        vrv::marker::Mesh m{};
        auto submit = [&](const vrv::marker::Mesh &mm) { rec.Submit(mm); };
        const float zeroAlpha[4] = { 1, 1, 1, 0.0f };
        int calls = 0;
        float pat = 0.0f;
        zcache.EmitSpan(m, submit, {0,0,0}, {100,0,0}, 0.35f, 1, 3.0f, 2.2f, 0.9f, 5.2f, pat, zeroAlpha, u, v, 1u, true,
                        [&](float, float) { ++calls; return 0.0f; }, &zstats);
        Check(calls == 0 && m.vertexCount == 0 && std::fabs(pat - 100.0f) < 0.01f,
              "zero-alpha visibility rejection skips terrain height calls and quad generation while preserving phase");
    }

    // 4. Compatible draw batching (AppendMeshBatched)
    {
        vrv::marker::Mesh batch{};
        RecordedDraw rec;
        auto submit = [&](const vrv::marker::Mesh &mm) { rec.Submit(mm); };
        OverlayRenderStats bstats;
        // 10 small marker passes of 20 vertices / 30 indices each = 200 verts / 300 indices -> fits in ONE batch!
        for (int k = 0; k < 10; ++k) {
            vrv::marker::Mesh pass{};
            for (int i = 0; i < 20; ++i) {
                pass.vertices[pass.vertexCount++] = { static_cast<float>(k), 0, static_cast<float>(i), 1, 1, 1, 1, 0, 0 };
            }
            for (int i = 0; i < 30; ++i) {
                pass.indices[pass.indexCount++] = static_cast<std::uint16_t>(i % 20);
            }
            AppendMeshBatched(batch, pass, submit, &bstats);
        }
        if (batch.vertexCount > 0) rec.Submit(batch);
        Check(rec.submitCount == 1, "10 compatible 20-vertex passes batch into 1 native Submit instead of 10");
        Check(rec.vertices.size() == 200 && rec.indices.size() == 300, "all batched vertices and indices preserved");
        Check(rec.indices[270] == 180, "batched index offsets adjusted cleanly for each appended pass");
    }

    // 5. P1-04: Exact bilinear boundary vertex invalidation & staggered TTL fallback
    {
        auto bcachePtr = std::make_unique<RibbonGeometryCache>();
        auto bcellsPtr = std::make_unique<TerrainCellCache>();
        RibbonGeometryCache &bcache = *bcachePtr;
        TerrainCellCache &bcells = *bcellsPtr;
        OverlayRenderStats bstats;
        float boundaryBump = 0.0f;
        auto bTerrain = [&](float x, float z) -> float {
            // Mutate vertex at x == 200.0, z in [198, 202]
            if (x >= 199.5f && x <= 200.5f && z >= 197.5f && z <= 202.5f) return 10.0f + boundaryBump;
            return 10.0f;
        };
        auto cellSample = [&](float x, float z, std::uint64_t nowUs) -> float {
            const int gx = static_cast<int>(std::floor(x * 0.5f));
            const int gz = static_cast<int>(std::floor(z * 0.5f));
            auto fetch = [&](int cx, int cz) { return bTerrain(static_cast<float>(cx) * 2.0f, static_cast<float>(cz) * 2.0f); };
            const float h00 = bcells.Get(gx, gz, fetch, &bstats, nowUs);
            const float h10 = bcells.Get(gx + 1, gz, fetch, &bstats, nowUs);
            const float h01 = bcells.Get(gx, gz + 1, fetch, &bstats, nowUs);
            const float h11 = bcells.Get(gx + 1, gz + 1, fetch, &bstats, nowUs);
            const float fx = x * 0.5f - static_cast<float>(gx);
            const float fz = z * 0.5f - static_cast<float>(gz);
            return (h00 + (h10 - h00) * fx) * (1.0f - fz) + (h01 + (h11 - h01) * fx) * fz;
        };

        std::uint64_t nowUs = 1000000ull;
        bcache.BeginFrame(nowUs);
        RecordedDraw rec;
        vrv::marker::Mesh m{};
        auto submit = [&](const vrv::marker::Mesh &mm) { rec.Submit(mm); };
        float pat = 0.0f;
        // Ribbon ends at x = 199.5 (strictly < 200.0!), yet its bilinear interpolation
        // samples grid vertex x = 200.0!
        bcache.EmitSpan(m, submit, {190.0f, 0, 200.0f}, {199.5f, 0, 200.0f}, 0.35f, 0, 0, 0, 0, 1,
                        pat, rgba, u, v, 1u, true,
                        [&](float x, float z) { return cellSample(x, z, nowUs); }, &bstats);
        if (m.vertexCount > 0) rec.Submit(m);
        Check(bstats.solidMeshHits == 1, "P1-08 solid span uses persistent static mesh path");
        const float yBefore = rec.vertices.back().y;

        // Mutate vertex at x = 200.0 and invalidate region [200.0, 230.0] (center 215, radius 15)!
        boundaryBump = 4.0f;
        bcells.InvalidateRegion(215.0f, 200.0f, 15.0f);
        const int invSpans = bcache.InvalidateRegion(215.0f, 200.0f, 15.0f);
        Check(invSpans == 1, "P1-04 exact bilinear dependency bounds catch boundary-adjacent span at x=199.5");

        rec = {}; m = {}; pat = 0.0f;
        bcache.BeginFrame(nowUs + 16000ull);
        bcache.EmitSpan(m, submit, {190.0f, 0, 200.0f}, {199.5f, 0, 200.0f}, 0.35f, 0, 0, 0, 0, 1,
                        pat, rgba, u, v, 1u, true,
                        [&](float x, float z) { return cellSample(x, z, nowUs + 16000ull); }, &bstats);
        if (m.vertexCount > 0) rec.Submit(m);
        Check(rec.vertices.back().y > yBefore + 0.5f,
              "P1-04 boundary-adjacent span reflects updated bilinear terrain vertex immediately");

        // Unnotified terrain mutation (e.g. delayed flattening / mission script) self-heals after 15 s TTL!
        boundaryBump = 7.0f;
        nowUs += RibbonGeometryCache::kDefaultTtlUs + 1000000ull; // +16 s
        rec = {}; m = {}; pat = 0.0f;
        bcache.BeginFrame(nowUs);
        bcache.EmitSpan(m, submit, {190.0f, 0, 200.0f}, {199.5f, 0, 200.0f}, 0.35f, 0, 0, 0, 0, 1,
                        pat, rgba, u, v, 1u, true,
                        [&](float x, float z) { return cellSample(x, z, nowUs); }, &bstats);
        if (m.vertexCount > 0) rec.Submit(m);
        Check(bstats.spanCacheExpired >= 1 && bstats.terrainCellExpired >= 1,
              "P1-04 bounded TTL expires stale terrain cells and spans lazily without global flush");
        Check(rec.vertices.back().y > yBefore + 1.5f,
              "P1-04 unnotified terrain edit reflects updated geometry after bounded TTL");
    }

    // 6. P1-08: 2D frustum culling preserves exact dash phase & skips off-screen work
    {
        auto ccachePtr = std::make_unique<RibbonGeometryCache>();
        RibbonGeometryCache &ccache = *ccachePtr;
        OverlayRenderStats cstats;
        ccache.BeginFrame(1000000ull);
        const ViewBounds2D view{ 100.0f, -50.0f, 300.0f, 150.0f, true };
        int heightCalls = 0;
        auto hfn = [&](float x, float z) { ++heightCalls; return terrain(x, z); };
        RecordedDraw rec;
        vrv::marker::Mesh m{};
        auto submit = [&](const vrv::marker::Mesh &mm) { rec.Submit(mm); };
        float pat = 0.0f;
        // Span 0 is off-screen (-200..0), Span 1 is on-screen (120..220).
        ccache.EmitSpan(m, submit, {-200,0,0}, {0,0,0}, 0.35f, 1, 3.0f, 2.2f, 0.9f, 5.2f,
                        pat, rgba, u, v, 1u, true, hfn, &cstats, &view);
        Check(cstats.spansCulled == 1 && heightCalls == 0 && std::fabs(pat - 200.0f) < 0.01f,
              "P1-08 off-screen span culled with zero height queries while advancing exact dash phase");
        ccache.EmitSpan(m, submit, {120,0,0}, {220,0,0}, 0.35f, 1, 3.0f, 2.2f, 0.9f, 5.2f,
                        pat, rgba, u, v, 1u, true, hfn, &cstats, &view);
        if (m.vertexCount > 0) rec.Submit(m);
        Check(rec.vertices.size() > 0 && heightCalls > 0, "on-screen span renders normally after culled span");
    }

    // 7. P1-08: Cache pressure under 600+ simultaneous spans (1024-slot 4-way cache)
    {
        auto pcachePtr = std::make_unique<RibbonGeometryCache>();
        RibbonGeometryCache &pcache = *pcachePtr;
        OverlayRenderStats pstats;
        auto submit = [](const vrv::marker::Mesh &) {};
        vrv::marker::Mesh m{};
        for (int frame = 0; frame < 2; ++frame) {
            pcache.BeginFrame(1000000ull + static_cast<std::uint64_t>(frame) * 16000ull);
            for (int i = 0; i < 600; ++i) {
                float pat = 0.0f;
                const Vec3 a{ static_cast<float>(i * 10), 0.0f, static_cast<float>((i % 30) * 15) };
                const Vec3 b{ a.x + 25.0f, 0.0f, a.z + 10.0f };
                pcache.EmitSpan(m, submit, a, b, 0.35f, 0, 0, 0, 0, 1, pat, rgba, u, v, 1u, true, terrain, &pstats);
            }
        }
        Check(pstats.spanCacheHits >= 540,
              "P1-08 1024-slot 4-way RibbonGeometryCache sustains >90% warm hit rate under 600 simultaneous spans");
        Check(pstats.solidMeshHits == 1200,
              "P1-08 all 600x2 solid spans served through persistent static mesh fast path");
    }

    std::printf("PASS: %d draped route geometry cache, terrain cell cache, P1-04 invalidation, P1-08 culling & batching checks\n", gChecks);
    return 0;
}
