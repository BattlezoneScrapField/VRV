#pragma once
// Terrain-draped route geometry cache, 2-way 2m terrain cell height cache,
// persistent solid-span meshes, 2D view culling, bounded TTL invalidation,
// compatible draw batching, and overlay rendering profiler (T-1068 / Audit III P1-04 & P1-08).
// Pure C++17 (no <windows.h>): directly testable for bit-for-bit geometry
// parity against uncached ribbon generation.

#include "CommandMarker.h"
#include "SatelliteRts.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>

namespace vrv { namespace satrts {

// T-1112: MSVC compiles std::isfinite(float) to an out-of-line CRT call
// (_fdtest/_fdclass); the exponent test gives the same answer for every
// float, inline. Used on the per-vertex terrain height path of order rings.
inline bool FiniteBits(float v) {
    std::uint32_t b = 0;
    std::memcpy(&b, &v, sizeof(b));
    return (b & 0x7f800000u) != 0x7f800000u;
}

struct ViewBounds2D {
    float minX   = 0.0f;
    float minZ   = 0.0f;
    float maxX   = 0.0f;
    float maxZ   = 0.0f;
    bool  active = false;

    bool Intersects(float aMinX, float aMinZ, float aMaxX, float aMaxZ) const {
        if (!active) return true;
        return aMaxX >= minX && aMinX <= maxX && aMaxZ >= minZ && aMinZ <= maxZ;
    }
};

struct OverlayRenderStats {
    std::uint64_t frames               = 0;
    std::uint64_t drawRibbonCalls      = 0;
    std::uint64_t spanCacheHits        = 0;
    std::uint64_t solidMeshHits        = 0;
    std::uint64_t spanCacheMisses      = 0;
    std::uint64_t spanCacheEvictions   = 0;
    std::uint64_t spanCacheExpired     = 0;
    std::uint64_t spansCulled          = 0;
    std::uint64_t movingFirstSpans     = 0;
    std::uint64_t segmentsEvaluated    = 0;
    std::uint64_t appendQuadCalls      = 0;
    std::uint64_t terrainHeightCalls   = 0;
    std::uint64_t terrainCellHits      = 0;
    std::uint64_t terrainCellMisses    = 0;
    std::uint64_t terrainCellEvictions = 0;
    std::uint64_t terrainCellExpired   = 0;
    std::uint64_t verticesGenerated    = 0;
    std::uint64_t indicesGenerated     = 0;
    std::uint64_t submitCalls          = 0;
    std::uint64_t buildTotalUs         = 0;
    std::uint64_t buildMaxUs           = 0;
    std::uint64_t submitTotalUs        = 0;
    std::uint64_t submitMaxUs          = 0;

    void RecordBuild(std::uint64_t us) {
        ++frames;
        buildTotalUs += us;
        if (us > buildMaxUs) buildMaxUs = us;
    }

    void RecordSubmit(std::uint64_t us) {
        ++submitCalls;
        submitTotalUs += us;
        if (us > submitMaxUs) submitMaxUs = us;
    }

    bool HasActivity() const {
        return drawRibbonCalls || submitCalls || terrainHeightCalls || frames || spansCulled;
    }

    void Reset() {
        *this = {};
    }
};

// 2-way set-associative 2 m terrain heightmap vertex cache (P1-04 + P1-08).
// - 4,096 sets x 2 ways = 8,192 vertices (~192 KB fixed, zero heap allocations),
//   dramatically cutting hash collision thrashing vs 4,096 direct-mapped.
// - Explicit local invalidation on building AddObject/DeleteObject and editor
//   terrain writes, global invalidation on world/save/load transitions, PLUS a
//   bounded staggered per-cell TTL fallback (default 15 s) so unnotified
//   terrain mutations (delayed construction flattening, mission scripts)
//   self-heal without global cache flush spikes.
struct TerrainCellCache {
    static constexpr int           kSets        = 4096; // power of two
    static constexpr int           kWays        = 2;
    static constexpr int           kSlots       = kSets * kWays;
    static constexpr std::uint64_t kDefaultTtlUs = 15000000ull; // 15 s staggered fallback

    struct Slot {
        std::int16_t  gx          = 0;
        std::int16_t  gz          = 0;
        std::uint32_t epoch       = 0;
        std::uint64_t storedAtUs  = 0;
        std::uint64_t lastTouch   = 0;
        float         h           = 0.0f;
    };

    Slot          slots[kSlots]{};
    std::uint32_t epoch     = 1;
    std::uint64_t touchSeq  = 0;
    std::uint64_t ttlUs     = kDefaultTtlUs;

    static std::uint32_t HashSet(int gx, int gz) {
        std::uint32_t h = static_cast<std::uint32_t>(gx) * 0x9E3779B1u;
        h ^= static_cast<std::uint32_t>(gz) * 0x85EBCA77u;
        h ^= h >> 16;
        h *= 0x7FEB352Du;
        h ^= h >> 15;
        h *= 0x846CA68Bu;
        h ^= h >> 16;
        return h & (kSets - 1);
    }

    template <class FetchFn>
    float Get(int gx, int gz, FetchFn &&fetch, OverlayRenderStats *stats = nullptr,
              std::uint64_t nowUs = 0) {
        const std::uint32_t base = HashSet(gx, gz) * kWays;
        const std::int16_t sx = static_cast<std::int16_t>(gx);
        const std::int16_t sz = static_cast<std::int16_t>(gz);

        Slot *victim = &slots[base];
        std::uint64_t oldestTouch = ~0ull;
        bool hadExpiredMatch = false;

        for (int w = 0; w < kWays; ++w) {
            Slot &s = slots[base + static_cast<std::uint32_t>(w)];
            if (s.epoch == epoch && s.gx == sx && s.gz == sz) {
                if (nowUs > 0 && ttlUs > 0 && s.storedAtUs > 0 &&
                    nowUs >= s.storedAtUs && (nowUs - s.storedAtUs) > ttlUs) {
                    victim = &s;
                    hadExpiredMatch = true;
                    break;
                }
                s.lastTouch = ++touchSeq;
                if (stats) ++stats->terrainCellHits;
                return s.h;
            }
            if (s.epoch != epoch) {
                victim = &s;
                oldestTouch = 0;
            } else if (oldestTouch > 0 && s.lastTouch < oldestTouch) {
                oldestTouch = s.lastTouch;
                victim = &s;
            }
        }

        if (stats) {
            ++stats->terrainCellMisses;
            if (hadExpiredMatch) ++stats->terrainCellExpired;
            else if (victim->epoch == epoch) ++stats->terrainCellEvictions;
        }
        const float h = fetch(gx, gz);
        if (FiniteBits(h)) {
            victim->gx         = sx;
            victim->gz         = sz;
            victim->epoch      = epoch;
            victim->storedAtUs = nowUs;
            victim->lastTouch  = ++touchSeq;
            victim->h          = h;
        }
        return h;
    }

    void InvalidateAll() {
        ++epoch;
        if (epoch == 0) {
            epoch = 1;
            for (int i = 0; i < kSlots; ++i) slots[i].epoch = 0;
        }
    }

    // Invalidate 2 m grid vertices within [cx +/- radius, cz +/- radius],
    // padded by 1 grid cell (2 m) for bilinear interpolation neighbors.
    int InvalidateRegion(float cx, float cz, float radius) {
        if (!std::isfinite(cx) || !std::isfinite(cz) || !(radius > 0.0f)) return 0;
        const int minGx = static_cast<int>(std::floor((cx - radius) * 0.5f)) - 1;
        const int maxGx = static_cast<int>(std::ceil((cx + radius) * 0.5f)) + 1;
        const int minGz = static_cast<int>(std::floor((cz - radius) * 0.5f)) - 1;
        const int maxGz = static_cast<int>(std::ceil((cz + radius) * 0.5f)) + 1;
        int cleared = 0;
        for (int i = 0; i < kSlots; ++i) {
            Slot &s = slots[i];
            if (s.epoch != epoch) continue;
            if (s.gx >= minGx && s.gx <= maxGx && s.gz >= minGz && s.gz <= maxGz) {
                s.epoch = 0;
                ++cleared;
            }
        }
        return cleared;
    }
};

// Bounded terrain-draped ribbon geometry cache (P1-04 + P1-08):
// - 1,024 slots (4-way associative) handling 512+ active spans without thrash.
// - Solid spans (style == 0) cache pre-validated persistent quad meshes so warm
//   frames copy vertices/indices directly with ZERO segment/cliff/finite checks.
// - Patterned spans (style 1..3) cache stations AND pre-validated cliff flags.
// - Dependency AABB is snapped to exact 2 m bilinear terrain grid vertices so
//   local InvalidateRegion catches boundary-adjacent terrain mutations.
// - Bounded staggered per-span TTL (15 s) self-heals unnotified terrain edits
//   without global flushes.
// - Optional ViewBounds2D frustum culling skips off-screen spans while keeping
//   exact dash phase continuity.
struct RibbonGeometryCache {
    static constexpr int           kSlots        = 1024; // power of two (4-way associative)
    static constexpr std::uint64_t kDefaultTtlUs = 15000000ull; // 15 s staggered fallback

    struct Station {
        float lx = 0.0f, ly = 0.0f, lz = 0.0f;
        float rx = 0.0f, ry = 0.0f, rz = 0.0f;
    };

    struct BakedQuad {
        float x0, y0, z0;
        float x1, y1, z1;
        float x2, y2, z2;
        float x3, y3, z3;
    };

    struct SpanKey {
        std::uint32_t axBits       = 0;
        std::uint32_t azBits       = 0;
        std::uint32_t bxBits       = 0;
        std::uint32_t bzBits       = 0;
        std::uint32_t halfBits     = 0;
        std::uint8_t  patterned    = 0; // 0 = solid (<=128 segs), 1 = patterned (<=256 segs)
        unsigned      routeGen     = 0;
        unsigned      terrainEpoch = 0;

        bool operator==(const SpanKey &o) const {
            return axBits == o.axBits && azBits == o.azBits &&
                   bxBits == o.bxBits && bzBits == o.bzBits &&
                   halfBits == o.halfBits && patterned == o.patterned &&
                   routeGen == o.routeGen && terrainEpoch == o.terrainEpoch;
        }
    };

    struct SpanEntry {
        SpanKey                   key{};
        bool                      used        = false;
        std::uint64_t             lastFrame   = 0;
        std::uint64_t             createdAtUs = 0;
        float                     len         = 0.0f;
        int                       segs        = 0;
        float                     segment     = 0.0f;
        // Exact bilinear terrain vertex dependency bounds (2 m grid aligned).
        float                     minX = 0.0f, minZ = 0.0f, maxX = 0.0f, maxZ = 0.0f;
        std::vector<Station>      stations;
        std::vector<std::uint8_t> segValid;   // pre-validated finite & cliff<=8m per segment
        std::vector<BakedQuad>    solidQuads; // pre-baked static mesh for style == 0
    };

    SpanEntry     entries[kSlots]{};
    int           usedCount    = 0;
    unsigned      terrainEpoch = 1;
    std::uint64_t frameSeq     = 0;
    std::uint64_t currentNowUs = 0;
    std::uint64_t ttlUs        = kDefaultTtlUs;

    static std::uint32_t FloatBits(float f) {
        if (f == 0.0f) f = 0.0f;
        std::uint32_t bits = 0;
        std::memcpy(&bits, &f, sizeof(bits));
        return bits;
    }

    static std::uint32_t HashKey(const SpanKey &k) {
        std::uint32_t h = k.axBits * 0x9E3779B1u;
        h ^= k.azBits * 0x85EBCA77u;
        h ^= k.bxBits * 0xC2B2AE3Du;
        h ^= k.bzBits * 0x27D4EB2Fu;
        h ^= k.halfBits * 0x165667B1u;
        h ^= static_cast<std::uint32_t>(k.patterned) * 0x7FEB352Du;
        h ^= k.routeGen * 0x846CA68Bu;
        h ^= k.terrainEpoch * 0x2C1B3C6Du;
        h ^= h >> 16;
        h *= 0x7FEB352Du;
        h ^= h >> 15;
        h *= 0x846CA68Bu;
        h ^= h >> 16;
        return h;
    }

    void BeginFrame(std::uint64_t nowUs = 0) {
        ++frameSeq;
        if (nowUs > 0) currentNowUs = nowUs;
    }

    void InvalidateAll() {
        ++terrainEpoch;
        if (terrainEpoch == 0) terrainEpoch = 1;
        for (int i = 0; i < kSlots; ++i) {
            entries[i].used = false;
        }
        usedCount = 0;
    }

    int InvalidateRegion(float cx, float cz, float radius) {
        if (!std::isfinite(cx) || !std::isfinite(cz) || !(radius > 0.0f) || usedCount == 0)
            return 0;
        // Pad by 2 m (one terrain grid step) to match TerrainCellCache bilinear boundary.
        const float pad = radius + 2.0f;
        const float minX = cx - pad, maxX = cx + pad;
        const float minZ = cz - pad, maxZ = cz + pad;
        int cleared = 0;
        for (int i = 0; i < kSlots; ++i) {
            SpanEntry &e = entries[i];
            if (!e.used) continue;
            if (e.maxX >= minX && e.minX <= maxX && e.maxZ >= minZ && e.minZ <= maxZ) {
                e.used = false;
                if (usedCount > 0) --usedCount;
                ++cleared;
            }
        }
        return cleared;
    }

    static bool QuadHeightsValid(float y0, float y1, float y2, float y3) {
        if (!std::isfinite(y0) || !std::isfinite(y1) ||
            !std::isfinite(y2) || !std::isfinite(y3)) return false;
        const float minY = (std::min)((std::min)(y0, y1), (std::min)(y2, y3));
        const float maxY = (std::max)((std::max)(y0, y1), (std::max)(y2, y3));
        return (maxY - minY) <= 8.0f;
    }

    static bool SegmentOn(int style, float pattern, int s, float segment,
                          float dash, float gap, float dot, float period) {
        if (style == 0) return true;
        const float phase = std::fmod(pattern + (static_cast<float>(s) + 0.5f) * segment, period);
        return style == 3
            ? (phase < dash || (phase >= dash + gap && phase < dash + gap + dot))
            : (phase < dash);
    }

    template <class SubmitFn>
    static void PushValidatedQuad(vrv::marker::Mesh &mesh, SubmitFn &&submitFn,
                                  float x0, float y0Plus, float z0,
                                  float x1, float y1Plus, float z1,
                                  float x2, float y2Plus, float z2,
                                  float x3, float y3Plus, float z3,
                                  const float rgba[4], float u, float v,
                                  OverlayRenderStats *stats) {
        if (mesh.vertexCount + 4 > static_cast<int>(mesh.vertices.size()) ||
            mesh.indexCount + 6 > static_cast<int>(mesh.indices.size())) {
            if (mesh.vertexCount > 0) submitFn(mesh);
            mesh.vertexCount = 0;
            mesh.indexCount  = 0;
        }
        const int base = mesh.vertexCount;
        mesh.vertices[mesh.vertexCount++] = { x0, y0Plus, z0, rgba[0], rgba[1], rgba[2], rgba[3], u, v };
        mesh.vertices[mesh.vertexCount++] = { x1, y1Plus, z1, rgba[0], rgba[1], rgba[2], rgba[3], u, v };
        mesh.vertices[mesh.vertexCount++] = { x2, y2Plus, z2, rgba[0], rgba[1], rgba[2], rgba[3], u, v };
        mesh.vertices[mesh.vertexCount++] = { x3, y3Plus, z3, rgba[0], rgba[1], rgba[2], rgba[3], u, v };
        mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 0);
        mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 1);
        mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 2);
        mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 0);
        mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 2);
        mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 3);
        if (stats) {
            ++stats->appendQuadCalls;
            stats->verticesGenerated += 4;
            stats->indicesGenerated  += 6;
        }
    }

    template <class SubmitFn>
    static void PushCachedQuad(vrv::marker::Mesh &mesh, SubmitFn &&submitFn,
                               float x0, float y0, float z0,
                               float x1, float y1, float z1,
                               float x2, float y2, float z2,
                               float x3, float y3, float z3,
                               const float rgba[4], float u, float v,
                               OverlayRenderStats *stats) {
        if (!QuadHeightsValid(y0, y1, y2, y3)) return;
        PushValidatedQuad(mesh, submitFn,
                          x0, y0 + 0.30f, z0,
                          x1, y1 + 0.30f, z1,
                          x2, y2 + 0.30f, z2,
                          x3, y3 + 0.30f, z3,
                          rgba, u, v, stats);
    }

    template <class HeightFn, class SubmitFn>
    void EmitSpan(vrv::marker::Mesh &mesh, SubmitFn &&submitFn,
                  const Vec3 &a, const Vec3 &b, float half,
                  int style, float dash, float gap, float dot, float period,
                  float &pattern, const float rgba[4], float u, float v,
                  unsigned routeGen, bool cacheable,
                  HeightFn &&heightFn, OverlayRenderStats *stats,
                  const ViewBounds2D *viewBounds = nullptr) {
        if (stats) ++stats->drawRibbonCalls;
        const float dx = b.x - a.x;
        const float dz = b.z - a.z;
        const float len = std::sqrt(dx * dx + dz * dz);
        if (len <= 0.75f || len >= 8192.0f) {
            pattern += len;
            return;
        }
        // Visibility rejection: invisible zero-alpha span advances dash phase
        // cleanly while skipping all terrain sampling and quad generation.
        if (rgba[3] <= 0.001f) {
            pattern += len;
            return;
        }
        // P1-08: Frustum / 2D view-bounds culling before cache/terrain work.
        if (viewBounds && viewBounds->active) {
            const float sMinX = (std::min)(a.x, b.x) - half;
            const float sMaxX = (std::max)(a.x, b.x) + half;
            const float sMinZ = (std::min)(a.z, b.z) - half;
            const float sMaxZ = (std::max)(a.z, b.z) + half;
            if (!viewBounds->Intersects(sMinX, sMinZ, sMaxX, sMaxZ)) {
                if (stats) ++stats->spansCulled;
                pattern += len;
                return;
            }
        }

        if (!cacheable) {
            if (stats) ++stats->movingFirstSpans;
            const float nx = (dz / len) * half;
            const float nz = (-dx / len) * half;
            const int segs = (std::min)(style == 0 ? 128 : 256,
                static_cast<int>(len / (style == 0 ? 8.0f : 1.2f)) + 1);
            const float segment = len / static_cast<float>(segs);
            bool havePrevY = false;
            float prevY0 = 0.0f, prevY1 = 0.0f;
            for (int s = 0; s < segs; ++s) {
                if (stats) ++stats->segmentsEvaluated;
                if (SegmentOn(style, pattern, s, segment, dash, gap, dot, period)) {
                    const float t0 = static_cast<float>(s) / static_cast<float>(segs);
                    const float t1 = static_cast<float>(s + 1) / static_cast<float>(segs);
                    const float ax = a.x + dx * t0, az = a.z + dz * t0;
                    const float bx = a.x + dx * t1, bz = a.z + dz * t1;
                    float y0, y1;
                    if (havePrevY) {
                        y0 = prevY0;
                        y1 = prevY1;
                    } else {
                        y0 = heightFn(ax - nx, az - nz);
                        y1 = heightFn(ax + nx, az + nz);
                        if (stats) stats->terrainHeightCalls += 2;
                    }
                    const float y2 = heightFn(bx + nx, bz + nz);
                    const float y3 = heightFn(bx - nx, bz - nz);
                    if (stats) stats->terrainHeightCalls += 2;
                    PushCachedQuad(mesh, submitFn,
                                   ax - nx, y0, az - nz,
                                   ax + nx, y1, az + nz,
                                   bx + nx, y2, bz + nz,
                                   bx - nx, y3, bz - nz,
                                   rgba, u, v, stats);
                    prevY0 = y3;
                    prevY1 = y2;
                    havePrevY = true;
                } else {
                    havePrevY = false;
                }
            }
            pattern += len;
            return;
        }

        const SpanKey key{
            FloatBits(a.x), FloatBits(a.z),
            FloatBits(b.x), FloatBits(b.z),
            FloatBits(half),
            static_cast<std::uint8_t>(style != 0 ? 1 : 0),
            routeGen,
            terrainEpoch
        };

        const std::uint32_t base = HashKey(key) & (kSlots - 1);
        SpanEntry *entry = nullptr;
        SpanEntry *emptySlot = nullptr;
        SpanEntry *lruVictim = nullptr;
        std::uint64_t oldestFrame = ~0ull;
        bool expiredMatch = false;
        for (int probe = 0; probe < 8; ++probe) {
            SpanEntry &e = entries[(base + static_cast<std::uint32_t>(probe)) & (kSlots - 1)];
            if (e.used && e.key == key) {
                if (currentNowUs > 0 && ttlUs > 0 && e.createdAtUs > 0 &&
                    currentNowUs >= e.createdAtUs && (currentNowUs - e.createdAtUs) > ttlUs) {
                    lruVictim = &e;
                    emptySlot = nullptr;
                    expiredMatch = true;
                    break;
                }
                entry = &e;
                break;
            }
            if (!e.used) {
                if (!emptySlot) emptySlot = &e;
            } else if (e.lastFrame < oldestFrame) {
                oldestFrame = e.lastFrame;
                lruVictim = &e;
            }
        }

        if (entry) {
            entry->lastFrame = frameSeq;
            if (stats) ++stats->spanCacheHits;
        } else {
            SpanEntry *target = expiredMatch ? lruVictim : (emptySlot ? emptySlot : (lruVictim ? lruVictim : &entries[base]));
            if (stats) {
                ++stats->spanCacheMisses;
                if (expiredMatch) ++stats->spanCacheExpired;
                else if (target->used) ++stats->spanCacheEvictions;
            }
            entry = target;
            if (!entry->used) ++usedCount;
            entry->key         = key;
            entry->used        = true;
            entry->lastFrame   = frameSeq;
            entry->createdAtUs = currentNowUs;
            entry->len         = len;
            const int segs     = (std::min)(style == 0 ? 128 : 256,
                static_cast<int>(len / (style == 0 ? 8.0f : 1.2f)) + 1);
            entry->segs        = segs;
            entry->segment     = len / static_cast<float>(segs);

            const float nx = (dz / len) * half;
            const float nz = (-dx / len) * half;
            entry->stations.resize(static_cast<size_t>(segs + 1));

            // P1-04: Snap dependency bounds to exact enclosing 2 m bilinear terrain grid vertices.
            const float rawMinX = (std::min)(a.x, b.x) - std::fabs(nx);
            const float rawMaxX = (std::max)(a.x, b.x) + std::fabs(nx);
            const float rawMinZ = (std::min)(a.z, b.z) - std::fabs(nz);
            const float rawMaxZ = (std::max)(a.z, b.z) + std::fabs(nz);
            entry->minX = std::floor(rawMinX * 0.5f) * 2.0f;
            entry->maxX = (std::floor(rawMaxX * 0.5f) + 1.0f) * 2.0f;
            entry->minZ = std::floor(rawMinZ * 0.5f) * 2.0f;
            entry->maxZ = (std::floor(rawMaxZ * 0.5f) + 1.0f) * 2.0f;

            for (int s = 0; s <= segs; ++s) {
                const float t = static_cast<float>(s) / static_cast<float>(segs);
                const float px = a.x + dx * t;
                const float pz = a.z + dz * t;
                Station &st = entry->stations[static_cast<size_t>(s)];
                st.lx = px - nx;
                st.lz = pz - nz;
                st.rx = px + nx;
                st.rz = pz + nz;
                st.ly = heightFn(st.lx, st.lz);
                st.ry = heightFn(st.rx, st.rz);
            }
            if (stats) stats->terrainHeightCalls += static_cast<std::uint64_t>((segs + 1) * 2);

            // P1-08: Pre-validate cliff/finite flags and bake static solid quad mesh once!
            if (style == 0) {
                entry->segValid.clear();
                entry->solidQuads.clear();
                entry->solidQuads.reserve(static_cast<size_t>(segs));
                for (int s = 0; s < segs; ++s) {
                    const Station &s0 = entry->stations[static_cast<size_t>(s)];
                    const Station &s1 = entry->stations[static_cast<size_t>(s + 1)];
                    if (QuadHeightsValid(s0.ly, s0.ry, s1.ry, s1.ly)) {
                        entry->solidQuads.push_back({
                            s0.lx, s0.ly + 0.30f, s0.lz,
                            s0.rx, s0.ry + 0.30f, s0.rz,
                            s1.rx, s1.ry + 0.30f, s1.rz,
                            s1.lx, s1.ly + 0.30f, s1.lz
                        });
                    }
                }
            } else {
                entry->solidQuads.clear();
                entry->segValid.resize(static_cast<size_t>(segs));
                for (int s = 0; s < segs; ++s) {
                    const Station &s0 = entry->stations[static_cast<size_t>(s)];
                    const Station &s1 = entry->stations[static_cast<size_t>(s + 1)];
                    entry->segValid[static_cast<size_t>(s)] =
                        QuadHeightsValid(s0.ly, s0.ry, s1.ry, s1.ly) ? 1u : 0u;
                }
            }
        }

        // P1-08 Fast path for persistent solid static meshes:
        // Zero SegmentOn, zero std::isfinite, zero cliff checks per render frame!
        if (style == 0) {
            if (stats) ++stats->solidMeshHits;
            for (const BakedQuad &q : entry->solidQuads) {
                PushValidatedQuad(mesh, submitFn,
                                  q.x0, q.y0, q.z0,
                                  q.x1, q.y1, q.z1,
                                  q.x2, q.y2, q.z2,
                                  q.x3, q.y3, q.z3,
                                  rgba, u, v, stats);
            }
            pattern += entry->len;
            return;
        }

        // Patterned spans (style 1..3): reuse pre-validated stations & cliff flags.
        const int segs = entry->segs;
        const float segment = entry->segment;
        for (int s = 0; s < segs; ++s) {
            if (stats) ++stats->segmentsEvaluated;
            if (!entry->segValid[static_cast<size_t>(s)]) continue;
            if (SegmentOn(style, pattern, s, segment, dash, gap, dot, period)) {
                const Station &s0 = entry->stations[static_cast<size_t>(s)];
                const Station &s1 = entry->stations[static_cast<size_t>(s + 1)];
                PushValidatedQuad(mesh, submitFn,
                                  s0.lx, s0.ly + 0.30f, s0.lz,
                                  s0.rx, s0.ry + 0.30f, s0.rz,
                                  s1.rx, s1.ry + 0.30f, s1.rz,
                                  s1.lx, s1.ly + 0.30f, s1.lz,
                                  rgba, u, v, stats);
            }
        }
        pattern += entry->len;
    }
};

// Pack compatible meshes sharing the same (texture, flags) into one batch mesh
// before invoking native Submit(), respecting MeshStorage<280, 420> bounds.
template <class SubmitFn>
inline void AppendMeshBatched(vrv::marker::Mesh &dst, const vrv::marker::Mesh &src,
                              SubmitFn &&submitFn, OverlayRenderStats *stats = nullptr) {
    if (src.vertexCount <= 0 || src.indexCount <= 0) return;
    if (src.vertexCount > static_cast<int>(dst.vertices.size()) ||
        src.indexCount > static_cast<int>(dst.indices.size())) {
        if (dst.vertexCount > 0) {
            submitFn(dst);
            dst.vertexCount = 0;
            dst.indexCount  = 0;
        }
        submitFn(src);
        if (stats) {
            stats->verticesGenerated += static_cast<std::uint64_t>(src.vertexCount);
            stats->indicesGenerated  += static_cast<std::uint64_t>(src.indexCount);
        }
        return;
    }
    if (dst.vertexCount + src.vertexCount > static_cast<int>(dst.vertices.size()) ||
        dst.indexCount + src.indexCount > static_cast<int>(dst.indices.size())) {
        if (dst.vertexCount > 0) {
            submitFn(dst);
            dst.vertexCount = 0;
            dst.indexCount  = 0;
        }
    }
    const std::uint16_t base = static_cast<std::uint16_t>(dst.vertexCount);
    for (int i = 0; i < src.vertexCount; ++i) {
        dst.vertices[dst.vertexCount++] = src.vertices[i];
    }
    for (int i = 0; i < src.indexCount; ++i) {
        dst.indices[dst.indexCount++] = static_cast<std::uint16_t>(base + src.indices[i]);
    }
    if (stats) {
        stats->verticesGenerated += static_cast<std::uint64_t>(src.vertexCount);
        stats->indicesGenerated  += static_cast<std::uint64_t>(src.indexCount);
    }
}

} } // namespace vrv::satrts
