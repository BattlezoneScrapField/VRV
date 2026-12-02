#pragma once
#include "CommandMarker.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <mutex>
#include <vector>

namespace vrv {

// Local-only visual snapshot of active unit routes published on the 3D overlay
// thread and read by the Map Radar (EngineMapRoutes.h) and Cockpit Radar
// (EngineRadarGrid.h). Never read by simulation logic.
namespace radarroutes {

static constexpr int kMaxRoutes = 128;
static constexpr int kMaxPoints = 40;

struct Route {
    int   unit    = 0;
    int   group   = -1; // 0..9 -> F1..F10, -1 if ungrouped
    int   kind    = 0;  // 0 = move, 1 = attack, 2 = build, 3 = pool
    int   count   = 0;
    float x[kMaxPoints]{};
    float z[kMaxPoints]{};
    float destX   = 0.0f;
    float destZ   = 0.0f;
    bool  hasDest = false;
};

struct Snapshot {
    int   count = 0;
    Route routes[kMaxRoutes]{};
};

// Live presentation settings edited on Ctrl+. > Routes (GamePrefs page 19).
struct Settings {
    int  showMode       = 1;   // 0=Off, 1=Paths (inherit), 2=Picked, 3=Always
    bool mapOn          = true;
    bool cockpitOn      = true;
    int  lineStyle      = 1;   // 0=Solid, 1=Dash, 2=Dot, 3=DshDot
    int  lineColor      = 1;   // 0=Kind, 1=Wht, 2=Grn, 3=Cyn, 4=Yel, 5=Red, 6=Org, 7=Pur
    int  lineAlpha      = 100; // 10..100 %
    int  mapWidth       = 2;   // 1..5 px
    int  mapDash        = 6;   // 2..24 px
    int  mapGap         = 5;   // 1..20 px
    int  cockpitDashPct = 100; // 25..300 %
    int  cockpitGapPct  = 100; // 25..300 %
    int  cockpitLiftM   = 3;   // 0..20 m
    bool destMark       = true;
    int  markShape      = 0;   // 0=Plus (+), 1=Cross (X), 2=Diam (<>), 3=Square ([])
    int  markColor      = 2;   // 0=Kind, 1=Wht, 2=Grn, 3=Cyn, 4=Yel, 5=Red, 6=Org, 7=Pur
    int  markAlpha      = 100; // 10..100 %
    int  mapMarkPx      = 5;   // 2..14 px
    int  mapMarkWidth   = 2;   // 1..4 px
    int  cockpitMarkPct = 100; // 25..300 %
    bool moveOn         = true;
    bool attackOn       = true;
    bool buildOn        = true;
    bool poolOn         = true;
    bool goto3dOn       = true;
    int  goto3dSizePct  = 100; // 50..200 %
};

inline void ResolveRgba(int colorIndex, int routeKind, bool isMarker, int alphaPct, float out[4]) {
    static constexpr float kPalette[8][3] = {
        { 1.00f, 1.00f, 1.00f }, // 0: Kind (handled below)
        { 0.98f, 0.99f, 1.00f }, // 1: Wht
        { 0.16f, 1.00f, 0.28f }, // 2: Grn
        { 0.20f, 0.94f, 1.00f }, // 3: Cyn
        { 1.00f, 0.90f, 0.20f }, // 4: Yel
        { 1.00f, 0.24f, 0.20f }, // 5: Red
        { 1.00f, 0.56f, 0.14f }, // 6: Org
        { 0.78f, 0.36f, 1.00f }, // 7: Pur
    };
    const int idx = (colorIndex >= 0 && colorIndex <= 7) ? colorIndex : 1;
    if (idx == 0) {
        if (routeKind == 1)      { out[0] = 1.00f; out[1] = 0.24f; out[2] = 0.20f; }
        else if (routeKind == 2) { out[0] = 0.20f; out[1] = 0.94f; out[2] = 1.00f; }
        else if (routeKind == 3) { out[0] = 1.00f; out[1] = 0.86f; out[2] = 0.22f; }
        else if (isMarker)       { out[0] = 0.16f; out[1] = 1.00f; out[2] = 0.28f; }
        else                     { out[0] = 0.98f; out[1] = 0.99f; out[2] = 1.00f; }
    } else {
        out[0] = kPalette[idx][0];
        out[1] = kPalette[idx][1];
        out[2] = kPalette[idx][2];
    }
    const float a = static_cast<float>((std::clamp)(alphaPct, 10, 100)) * 0.01f;
    out[3] = a;
}

inline std::uint32_t PackArgb(const float rgba[4]) {
    const auto toByte = [](float c) -> std::uint32_t {
        const float clamped = (std::clamp)(c, 0.0f, 1.0f);
        return static_cast<std::uint32_t>(std::floor(clamped * 255.0f + 0.5f)) & 0xFFu;
    };
    return (toByte(rgba[3]) << 24) | (toByte(rgba[0]) << 16) | (toByte(rgba[1]) << 8) | toByte(rgba[2]);
}

inline std::mutex &Mutex() {
    static std::mutex m;
    return m;
}

inline Snapshot &Store() {
    static Snapshot s;
    return s;
}

inline Settings &SettingsStore() {
    static Settings s;
    return s;
}

inline void Publish(const Snapshot &snap) {
    std::lock_guard<std::mutex> lock(Mutex());
    Store() = snap;
}

inline void Copy(Snapshot &out) {
    std::lock_guard<std::mutex> lock(Mutex());
    out = Store();
}

inline void Clear() {
    std::lock_guard<std::mutex> lock(Mutex());
    Store().count = 0;
}

inline void SetSettings(const Settings &settings) {
    std::lock_guard<std::mutex> lock(Mutex());
    SettingsStore() = settings;
}

inline void CopySettings(Settings &out) {
    std::lock_guard<std::mutex> lock(Mutex());
    out = SettingsStore();
}

inline void ResetSettings() {
    std::lock_guard<std::mutex> lock(Mutex());
    SettingsStore() = Settings{};
}

} // namespace radarroutes

namespace gotomarker {

using Mesh = vrv::marker::Mesh;
using IconMesh = vrv::marker::Mesh;

// 5x7 glyph bitmap for 'F' (digits 0..9 reuse vrv::marker::digits).
inline constexpr unsigned char kGlyphF[7] = { 31, 16, 16, 30, 16, 16, 16 };

inline void HorizontalRight(vrv::marker::Point center, vrv::marker::Point camera,
                            float &rx, float &rz, float &dist) {
    const float fx = center.x - camera.x;
    const float fz = center.z - camera.z;
    const float len = std::sqrt(fx * fx + fz * fz);
    const float dy = center.y - camera.y;
    dist = std::sqrt(len * len + dy * dy);
    if (len > 0.001f && std::isfinite(len)) {
        rx = fz / len;
        rz = -fx / len;
    } else {
        rx = 1.0f;
        rz = 0.0f;
    }
}

template<size_t V, size_t I>
inline bool PushQuadDoubleSided(vrv::marker::MeshStorage<V, I> &mesh,
                                const vrv::marker::Vertex &v0,
                                const vrv::marker::Vertex &v1,
                                const vrv::marker::Vertex &v2,
                                const vrv::marker::Vertex &v3) {
    if (mesh.vertexCount + 4 > static_cast<int>(mesh.vertices.size()) ||
        mesh.indexCount + 12 > static_cast<int>(mesh.indices.size()))
        return false;
    const std::uint16_t b = static_cast<std::uint16_t>(mesh.vertexCount);
    mesh.vertices[mesh.vertexCount++] = v0;
    mesh.vertices[mesh.vertexCount++] = v1;
    mesh.vertices[mesh.vertexCount++] = v2;
    mesh.vertices[mesh.vertexCount++] = v3;
    // Both windings ensure billboard visibility regardless of cull state.
    const std::uint16_t idx[12] = {
        b, static_cast<std::uint16_t>(b + 1), static_cast<std::uint16_t>(b + 2),
        b, static_cast<std::uint16_t>(b + 2), static_cast<std::uint16_t>(b + 3),
        b, static_cast<std::uint16_t>(b + 2), static_cast<std::uint16_t>(b + 1),
        b, static_cast<std::uint16_t>(b + 3), static_cast<std::uint16_t>(b + 2)
    };
    for (std::uint16_t k : idx) mesh.indices[mesh.indexCount++] = k;
    return true;
}

template<size_t V, size_t I>
inline bool PushTriDoubleSided(vrv::marker::MeshStorage<V, I> &mesh,
                               const vrv::marker::Vertex &v0,
                               const vrv::marker::Vertex &v1,
                               const vrv::marker::Vertex &v2) {
    if (mesh.vertexCount + 3 > static_cast<int>(mesh.vertices.size()) ||
        mesh.indexCount + 6 > static_cast<int>(mesh.indices.size()))
        return false;
    const std::uint16_t b = static_cast<std::uint16_t>(mesh.vertexCount);
    mesh.vertices[mesh.vertexCount++] = v0;
    mesh.vertices[mesh.vertexCount++] = v1;
    mesh.vertices[mesh.vertexCount++] = v2;
    mesh.indices[mesh.indexCount++] = b;
    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(b + 1);
    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(b + 2);
    mesh.indices[mesh.indexCount++] = b;
    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(b + 2);
    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(b + 1);
    return true;
}

// Soft radial green-white glow disc on terrain under the Go To ring.
template<class Height>
inline bool AppendGlowDisc(Mesh &mesh, float cx, float cz, float radius,
                           float alphaScale, float u, float v, Height height) {
    constexpr int kSegs = 16;
    if (mesh.vertexCount + kSegs + 1 > static_cast<int>(mesh.vertices.size()) ||
        mesh.indexCount + kSegs * 3 > static_cast<int>(mesh.indices.size()))
        return false;
    const float cy = height(cx, cz);
    if (!std::isfinite(cy)) return false;
    const std::uint16_t base = static_cast<std::uint16_t>(mesh.vertexCount);
    const float a = (std::clamp)(0.42f * alphaScale, 0.0f, 1.0f);
    mesh.vertices[mesh.vertexCount++] = { cx, cy + 0.30f, cz, 0.72f, 1.0f, 0.76f, a, u, v };
    constexpr float kTwoPi = 6.283185307f;
    for (int i = 0; i < kSegs; ++i) {
        const float ang = kTwoPi * static_cast<float>(i) / static_cast<float>(kSegs);
        const float px = cx + std::cos(ang) * radius * 0.90f;
        const float pz = cz + std::sin(ang) * radius * 0.90f;
        const float py = height(px, pz);
        if (!std::isfinite(py)) { mesh.vertexCount = base; return false; }
        mesh.vertices[mesh.vertexCount++] = { px, py + 0.30f, pz, 0.25f, 1.0f, 0.35f, 0.0f, u, v };
    }
    for (int i = 0; i < kSegs; ++i) {
        const std::uint16_t cur = static_cast<std::uint16_t>(base + 1 + i);
        const std::uint16_t nxt = static_cast<std::uint16_t>(base + 1 + ((i + 1) % kSegs));
        mesh.indices[mesh.indexCount++] = base;
        mesh.indices[mesh.indexCount++] = cur;
        mesh.indices[mesh.indexCount++] = nxt;
    }
    return true;
}

// 8-segment bright green outer ground ring on terrain.
template<class Height>
inline bool AppendSegmentedRing(Mesh &mesh, float cx, float cz, float radius,
                                float alphaScale, float u, float v, Height height) {
    constexpr int kArcs = 8;
    constexpr int kSteps = 2; // 2 quads per arc segment
    constexpr float kTwoPi = 6.283185307f;
    constexpr float kStepAng = kTwoPi / static_cast<float>(kArcs);
    constexpr float kArcSpan = kStepAng * 0.68f;
    const float rIn = radius * 0.86f;
    const float rOut = radius * 1.04f;
    const float a = (std::clamp)(0.94f * alphaScale, 0.0f, 1.0f);
    for (int seg = 0; seg < kArcs; ++seg) {
        if (mesh.vertexCount + (kSteps + 1) * 2 > static_cast<int>(mesh.vertices.size()) ||
            mesh.indexCount + kSteps * 6 > static_cast<int>(mesh.indices.size()))
            return false;
        const std::uint16_t base = static_cast<std::uint16_t>(mesh.vertexCount);
        const float a0 = static_cast<float>(seg) * kStepAng + (kStepAng - kArcSpan) * 0.5f;
        for (int s = 0; s <= kSteps; ++s) {
            const float ang = a0 + kArcSpan * static_cast<float>(s) / static_cast<float>(kSteps);
            const float c = std::cos(ang), sn = std::sin(ang);
            const float ix = cx + c * rIn,  iz = cz + sn * rIn;
            const float ox = cx + c * rOut, oz = cz + sn * rOut;
            const float iy = height(ix, iz), oy = height(ox, oz);
            if (!std::isfinite(iy) || !std::isfinite(oy)) { mesh.vertexCount = base; return false; }
            mesh.vertices[mesh.vertexCount++] = { ix, iy + 0.34f, iz, 0.22f, 1.0f, 0.32f, a, u, v };
            mesh.vertices[mesh.vertexCount++] = { ox, oy + 0.34f, oz, 0.14f, 0.96f, 0.24f, a, u, v };
        }
        for (int s = 0; s < kSteps; ++s) {
            const std::uint16_t b0 = static_cast<std::uint16_t>(base + s * 2);
            const std::uint16_t b1 = static_cast<std::uint16_t>(b0 + 1);
            const std::uint16_t b2 = static_cast<std::uint16_t>(b0 + 2);
            const std::uint16_t b3 = static_cast<std::uint16_t>(b0 + 3);
            mesh.indices[mesh.indexCount++] = b0;
            mesh.indices[mesh.indexCount++] = b2;
            mesh.indices[mesh.indexCount++] = b3;
            mesh.indices[mesh.indexCount++] = b0;
            mesh.indices[mesh.indexCount++] = b3;
            mesh.indices[mesh.indexCount++] = b1;
        }
    }
    return true;
}

// Cyan/blue crosshair reticle centered inside the ground ring.
template<class Height>
inline bool AppendCrosshair(Mesh &mesh, float cx, float cz, float radius,
                            float alphaScale, float u, float v, Height height) {
    const float a = (std::clamp)(0.95f * alphaScale, 0.0f, 1.0f);
    const float r = 0.14f, g = 0.78f, bl = 1.0f;
    const float inner = radius * 0.12f;
    const float outer = radius * 0.44f;
    const float halfW = radius * 0.055f;
    const float dirs[4][2] = { {1,0}, {-1,0}, {0,1}, {0,-1} };
    for (int d = 0; d < 4; ++d) {
        const float dx = dirs[d][0], dz = dirs[d][1];
        const float nx = -dz * halfW, nz = dx * halfW;
        const float x0 = cx + dx * inner, z0 = cz + dz * inner;
        const float x1 = cx + dx * outer, z1 = cz + dz * outer;
        const float y0 = height(x0 - nx, z0 - nz), y1 = height(x0 + nx, z0 + nz);
        const float y2 = height(x1 + nx, z1 + nz), y3 = height(x1 - nx, z1 - nz);
        if (!std::isfinite(y0) || !std::isfinite(y1) || !std::isfinite(y2) || !std::isfinite(y3))
            continue;
        if (mesh.vertexCount + 4 > static_cast<int>(mesh.vertices.size()) ||
            mesh.indexCount + 6 > static_cast<int>(mesh.indices.size()))
            return false;
        const std::uint16_t b = static_cast<std::uint16_t>(mesh.vertexCount);
        mesh.vertices[mesh.vertexCount++] = { x0 - nx, y0 + 0.37f, z0 - nz, r, g, bl, a, u, v };
        mesh.vertices[mesh.vertexCount++] = { x0 + nx, y1 + 0.37f, z0 + nz, r, g, bl, a, u, v };
        mesh.vertices[mesh.vertexCount++] = { x1 + nx, y2 + 0.37f, z1 + nz, r, g, bl, a, u, v };
        mesh.vertices[mesh.vertexCount++] = { x1 - nx, y3 + 0.37f, z1 - nz, r, g, bl, a, u, v };
        mesh.indices[mesh.indexCount++] = b;
        mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(b + 1);
        mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(b + 2);
        mesh.indices[mesh.indexCount++] = b;
        mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(b + 2);
        mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(b + 3);
    }
    return true;
}

// Camera-facing vertical bright green downward arrow pointing into center.
inline bool AppendDownArrow(Mesh &mesh, float cx, float cy, float cz,
                            float rx, float rz, float scale,
                            float alphaScale, float u, float v) {
    const float a = (std::clamp)(0.95f * alphaScale, 0.0f, 1.0f);
    const float tipY = cy + 0.95f * scale;
    const float headTopY = cy + 2.55f * scale;
    const float shaftTopY = cy + 4.35f * scale;
    const float shaftHalf = 0.24f * scale;
    const float headHalf = 0.72f * scale;
    const float gr = 0.24f, gg = 1.0f, gb = 0.34f;
    // Shaft quad
    PushQuadDoubleSided(mesh,
        { cx - rx * shaftHalf, shaftTopY, cz - rz * shaftHalf, gr, gg, gb, a, u, v },
        { cx + rx * shaftHalf, shaftTopY, cz + rz * shaftHalf, gr, gg, gb, a, u, v },
        { cx + rx * shaftHalf, headTopY,  cz + rz * shaftHalf, gr, gg, gb, a, u, v },
        { cx - rx * shaftHalf, headTopY,  cz - rz * shaftHalf, gr, gg, gb, a, u, v });
    // Downward arrowhead triangle
    return PushTriDoubleSided(mesh,
        { cx - rx * headHalf, headTopY, cz - rz * headHalf, gr, gg, gb, a, u, v },
        { cx + rx * headHalf, headTopY, cz + rz * headHalf, gr, gg, gb, a, u, v },
        { cx,                 tipY,     cz,                 0.55f, 1.0f, 0.62f, a, u, v });
}

// Camera-facing translucent green holographic unit sprite quad hovering above arrow.
inline bool BuildUnitSpriteQuad(IconMesh &iconMesh, float cx, float cy, float cz,
                                float rx, float rz, float scale, float alphaScale) {
    iconMesh.vertexCount = iconMesh.indexCount = 0;
    const float botY = cy + 4.65f * scale;
    const float topY = cy + 8.15f * scale;
    const float halfW = 1.85f * scale;
    const float a = (std::clamp)(0.78f * alphaScale, 0.0f, 1.0f);
    const float r = 0.32f, g = 1.0f, b = 0.44f;
    return PushQuadDoubleSided(iconMesh,
        { cx - rx * halfW, topY, cz - rz * halfW, r, g, b, a, 0.0f, 0.0f },
        { cx + rx * halfW, topY, cz + rz * halfW, r, g, b, a, 1.0f, 0.0f },
        { cx + rx * halfW, botY, cz + rz * halfW, r, g, b, a, 1.0f, 1.0f },
        { cx - rx * halfW, botY, cz - rz * halfW, r, g, b, a, 0.0f, 1.0f });
}

// Procedural fallback unit silhouette (chevron) when no icon texture exists.
inline bool AppendFallbackUnitSilhouette(Mesh &mesh, float cx, float cy, float cz,
                                         float rx, float rz, float scale,
                                         float alphaScale, float u, float v) {
    const float midY = cy + 6.40f * scale;
    const float halfW = 1.45f * scale;
    const float halfH = 0.95f * scale;
    const float a = (std::clamp)(0.68f * alphaScale, 0.0f, 1.0f);
    return PushQuadDoubleSided(mesh,
        { cx,                 midY + halfH, cz,                 0.45f, 1.0f, 0.55f, a, u, v },
        { cx + rx * halfW,    midY,         cz + rz * halfW,    0.25f, 0.95f, 0.35f, a, u, v },
        { cx,                 midY - halfH, cz,                 0.20f, 0.85f, 0.30f, a, u, v },
        { cx - rx * halfW,    midY,         cz - rz * halfW,    0.25f, 0.95f, 0.35f, a, u, v });
}

// Camera-facing bright green F1..F10 group label hovering above unit sprite.
// groupSlot is 1..10 (representing F1..F10).
inline bool AppendGroupLabel(Mesh &mesh, int groupSlot, float cx, float cy, float cz,
                             float rx, float rz, float scale,
                             float alphaScale, float u, float v) {
    if (groupSlot < 1 || groupSlot > 10) return false;
    const unsigned char *glyphs[3] = { kGlyphF, nullptr, nullptr };
    int count = 2;
    if (groupSlot == 10) {
        glyphs[1] = vrv::marker::digits[1];
        glyphs[2] = vrv::marker::digits[0];
        count = 3;
    } else {
        glyphs[1] = vrv::marker::digits[groupSlot];
    }
    const float cell = 0.24f * scale;
    const int totalCols = count * 6 - 1;
    const float baseY = cy + 8.60f * scale;
    const float a = (std::clamp)(0.98f * alphaScale, 0.0f, 1.0f);
    // Subtle translucent dark backing badge for crisp legibility against bright terrain/sky
    const float padW = (static_cast<float>(totalCols) * 0.5f + 1.0f) * cell;
    const float backBot = baseY - 0.6f * cell;
    const float backTop = baseY + 7.6f * cell;
    const float backA = (std::clamp)(0.36f * alphaScale, 0.0f, 1.0f);
    PushQuadDoubleSided(mesh,
        { cx - rx * padW, backTop, cz - rz * padW, 0.02f, 0.08f, 0.03f, backA, u, v },
        { cx + rx * padW, backTop, cz + rz * padW, 0.02f, 0.08f, 0.03f, backA, u, v },
        { cx + rx * padW, backBot, cz + rz * padW, 0.02f, 0.08f, 0.03f, backA, u, v },
        { cx - rx * padW, backBot, cz - rz * padW, 0.02f, 0.08f, 0.03f, backA, u, v });

    for (int g = 0; g < count; ++g) {
        for (int row = 0; row < 7; ++row) {
            const unsigned char bits = glyphs[g][row];
            const float y1 = baseY + static_cast<float>(7 - row) * cell;
            const float y0 = y1 - cell;
            for (int col = 0; col < 5; ) {
                if (!(bits & (1u << (4 - col)))) { ++col; continue; }
                int runEnd = col + 1;
                while (runEnd < 5 && (bits & (1u << (4 - runEnd)))) ++runEnd;
                const float x0 = (static_cast<float>(g * 6 + col) - static_cast<float>(totalCols) * 0.5f) * cell;
                const float x1 = (static_cast<float>(g * 6 + runEnd) - static_cast<float>(totalCols) * 0.5f) * cell;
                if (!PushQuadDoubleSided(mesh,
                        { cx + rx * x0, y1, cz + rz * x0, 0.25f, 1.0f, 0.36f, a, u, v },
                        { cx + rx * x1, y1, cz + rz * x1, 0.25f, 1.0f, 0.36f, a, u, v },
                        { cx + rx * x1, y0, cz + rz * x1, 0.20f, 0.96f, 0.30f, a, u, v },
                        { cx + rx * x0, y0, cz + rz * x0, 0.20f, 0.96f, 0.30f, a, u, v }))
                    return true;
                col = runEnd;
            }
        }
    }
    return true;
}

// Complete 3D Goto Marker builder split into safe <=280-vertex passes so every
// pass fits inside standard vrv::marker::MeshStorage<280, 420>.
// Pass 1 (groundMesh): terrain glow disc + 8-segment outer ring + cyan crosshair.
// Pass 2 (skyMesh): downward green arrow + F1..F10 group label (+ fallback silhouette if no icon).
// Pass 3 (iconMesh): textured translucent green holographic unit sprite quad.
template<class Height>
inline bool BuildWorldMarkerPasses(vrv::marker::Point center, vrv::marker::Point camera,
                                   int groupSlot, float alphaScale, bool hasIconTexture,
                                   float u, float v, Height height,
                                   Mesh &groundMesh, Mesh &skyMesh, IconMesh &iconMesh,
                                   float sizeScale = 1.0f) {
    groundMesh.vertexCount = groundMesh.indexCount = 0;
    skyMesh.vertexCount = skyMesh.indexCount = 0;
    iconMesh.vertexCount = iconMesh.indexCount = 0;
    if (!std::isfinite(center.x) || !std::isfinite(center.z) ||
        !std::isfinite(camera.x) || !std::isfinite(camera.z))
        return false;
    const float groundY = height(center.x, center.z);
    if (!std::isfinite(groundY)) return false;
    float rx = 1.0f, rz = 0.0f, dist = 60.0f;
    HorizontalRight({ center.x, groundY, center.z }, camera, rx, rz, dist);
    const float mult = (std::clamp)(std::isfinite(sizeScale) ? sizeScale : 1.0f, 0.5f, 2.0f);
    const float scale = (std::clamp)(dist * 0.017f, 0.85f, 3.6f) * mult;
    const float ringRadius = 4.6f * scale;

    AppendGlowDisc(groundMesh, center.x, center.z, ringRadius, alphaScale, u, v, height);
    AppendSegmentedRing(groundMesh, center.x, center.z, ringRadius, alphaScale, u, v, height);
    AppendCrosshair(groundMesh, center.x, center.z, ringRadius, alphaScale, u, v, height);

    AppendDownArrow(skyMesh, center.x, groundY, center.z, rx, rz, scale, alphaScale, u, v);
    if (hasIconTexture) {
        BuildUnitSpriteQuad(iconMesh, center.x, groundY, center.z, rx, rz, scale, alphaScale);
    } else {
        AppendFallbackUnitSilhouette(skyMesh, center.x, groundY, center.z, rx, rz, scale, alphaScale, u, v);
    }
    if (groupSlot >= 1 && groupSlot <= 10) {
        AppendGroupLabel(skyMesh, groupSlot, center.x, groundY, center.z, rx, rz, scale, alphaScale, u, v);
    }
    return groundMesh.vertexCount > 0 || skyMesh.vertexCount > 0;
}

// ----------------------------------------------------------------------------
// 2D Map Radar dashed polyline & green '+' destination marker helpers
// ----------------------------------------------------------------------------
struct Line2D {
    float x1, y1, x2, y2;
};

inline void BuildStyledPolyline2D(const float *px, const float *py, int count,
                                  int style, float dashPx, float gapPx,
                                  std::vector<Line2D> &out) {
    if (!px || !py || count < 2) return;
    if (style == 0) {
        for (int i = 0; i + 1 < count; ++i) {
            const float ax = px[i], ay = py[i], bx = px[i + 1], by = py[i + 1];
            if (!std::isfinite(ax) || !std::isfinite(ay) || !std::isfinite(bx) || !std::isfinite(by))
                continue;
            const float dx = bx - ax, dy = by - ay;
            const float len = std::sqrt(dx * dx + dy * dy);
            if (!(len > 0.25f) || len > 16384.0f) continue;
            out.push_back({ ax, ay, bx, by });
        }
        return;
    }
    const float safeDash = (style == 2) ? (std::max)(1.5f, (std::min)(dashPx * 0.35f, 3.0f)) : (std::max)(1.0f, dashPx);
    const float safeGap  = (std::max)(1.0f, gapPx);
    const float dotLen   = (std::max)(1.5f, (std::min)(safeDash * 0.35f, 3.0f));
    const bool  dashDot  = (style == 3);
    const float period   = dashDot ? (safeDash + safeGap + dotLen + safeGap) : (safeDash + safeGap);
    float phase = 0.0f;
    for (int i = 0; i + 1 < count; ++i) {
        const float ax = px[i], ay = py[i], bx = px[i + 1], by = py[i + 1];
        if (!std::isfinite(ax) || !std::isfinite(ay) || !std::isfinite(bx) || !std::isfinite(by))
            continue;
        const float dx = bx - ax, dy = by - ay;
        const float len = std::sqrt(dx * dx + dy * dy);
        if (!(len > 0.25f) || len > 16384.0f) continue;
        const float ux = dx / len, uy = dy / len;
        float pos = 0.0f;
        int guard = 0;
        while (pos < len && ++guard <= 2048) {
            if (phase < 0.0f || phase >= period) {
                phase = std::fmod(phase, period);
                if (phase < 0.0f) phase += period;
            }
            float nextBoundary = period;
            bool on = false;
            if (phase < safeDash) {
                on = true;
                nextBoundary = safeDash;
            } else if (!dashDot) {
                on = false;
                nextBoundary = period;
            } else if (phase < safeDash + safeGap) {
                on = false;
                nextBoundary = safeDash + safeGap;
            } else if (phase < safeDash + safeGap + dotLen) {
                on = true;
                nextBoundary = safeDash + safeGap + dotLen;
            } else {
                on = false;
                nextBoundary = period;
            }
            const float rem = nextBoundary - phase;
            const float step = (std::min)(rem, len - pos);
            if (on && step > 0.35f) {
                out.push_back({ ax + ux * pos, ay + uy * pos,
                                ax + ux * (pos + step), ay + uy * (pos + step) });
            }
            const float nextPos = pos + step;
            if (nextPos <= pos) break;
            pos = nextPos;
            phase = (step >= rem - 1e-4f) ? (nextBoundary >= period - 1e-4f ? 0.0f : nextBoundary) : (phase + step);
        }
    }
}

inline void BuildDashedPolyline2D(const float *px, const float *py, int count,
                                  float dashPx, float gapPx,
                                  std::vector<Line2D> &out) {
    if (!(dashPx > 0.5f) || !(gapPx >= 0.0f)) return;
    BuildStyledPolyline2D(px, py, count, 1, dashPx, gapPx, out);
}

inline void PushThickLine2D(float x1, float y1, float x2, float y2, int widthPx, std::vector<Line2D> &out) {
    const int w = (std::clamp)(widthPx, 1, 5);
    const float dx = x2 - x1, dy = y2 - y1;
    const bool moreHoriz = (dx < 0 ? -dx : dx) >= (dy < 0 ? -dy : dy);
    const float ox = moreHoriz ? 0.0f : 1.0f;
    const float oy = moreHoriz ? 1.0f : 0.0f;
    static constexpr float kOffsets[5] = { 0.0f, 1.0f, -1.0f, 2.0f, -2.0f };
    for (int k = 0; k < w; ++k) {
        const float o = kOffsets[k];
        out.push_back({ x1 + ox * o, y1 + oy * o, x2 + ox * o, y2 + oy * o });
    }
}

inline void BuildMarker2D(float cx, float cy, float armPx, int shape, int widthPx, std::vector<Line2D> &out) {
    if (!std::isfinite(cx) || !std::isfinite(cy) || !(armPx > 0.5f)) return;
    const int w = (std::clamp)(widthPx, 1, 4);
    if (shape == 1) {
        // Cross ('X')
        const float d = armPx * 0.78f;
        PushThickLine2D(cx - d, cy - d, cx + d, cy + d, w, out);
        PushThickLine2D(cx - d, cy + d, cx + d, cy - d, w, out);
    } else if (shape == 2) {
        // Diamond ('<>')
        PushThickLine2D(cx, cy - armPx, cx + armPx, cy, w, out);
        PushThickLine2D(cx + armPx, cy, cx, cy + armPx, w, out);
        PushThickLine2D(cx, cy + armPx, cx - armPx, cy, w, out);
        PushThickLine2D(cx - armPx, cy, cx, cy - armPx, w, out);
    } else if (shape == 3) {
        // Square ('[]')
        const float d = armPx * 0.85f;
        PushThickLine2D(cx - d, cy - d, cx + d, cy - d, w, out);
        PushThickLine2D(cx + d, cy - d, cx + d, cy + d, w, out);
        PushThickLine2D(cx + d, cy + d, cx - d, cy + d, w, out);
        PushThickLine2D(cx - d, cy + d, cx - d, cy - d, w, out);
    } else {
        // Plus ('+')
        PushThickLine2D(cx - armPx, cy, cx + armPx, cy, w, out);
        PushThickLine2D(cx, cy - armPx, cx, cy + armPx, w, out);
    }
}

inline void BuildPlusCross2D(float cx, float cy, float armPx, std::vector<Line2D> &out) {
    if (!std::isfinite(cx) || !std::isfinite(cy) || !(armPx > 0.5f)) return;
    // Two parallel passes per bar give a crisp 2px bright green '+' cross.
    out.push_back({ cx - armPx, cy,        cx + armPx, cy });
    out.push_back({ cx - armPx, cy + 1.0f, cx + armPx, cy + 1.0f });
    out.push_back({ cx,         cy - armPx, cx,         cy + armPx });
    out.push_back({ cx + 1.0f,  cy - armPx, cx + 1.0f,  cy + armPx });
}

// ----------------------------------------------------------------------------
// 3D Cockpit Radar circle-clipped dashed route & green '+' helpers
// ----------------------------------------------------------------------------
struct Line3D {
    float x1, z1, x2, z2;
    float r, g, b, a;
};

// Clip XZ segment (ax,az)->(bx,bz) to circle centered at (cx,cz) with radius R.
inline bool ClipSegmentToCircle(float ax, float az, float bx, float bz,
                                float cx, float cz, float R,
                                float &ox1, float &oz1, float &ox2, float &oz2) {
    if (!(R > 0.0f)) return false;
    const float fx = ax - cx, fz = az - cz;
    const float dx = bx - ax, dz = bz - az;
    const float a = dx * dx + dz * dz;
    const float rr = R * R;
    if (a < 1e-6f) {
        if (fx * fx + fz * fz > rr) return false;
        ox1 = ax; oz1 = az; ox2 = bx; oz2 = bz;
        return true;
    }
    const float b = 2.0f * (fx * dx + fz * dz);
    const float c = fx * fx + fz * fz - rr;
    const float disc = b * b - 4.0f * a * c;
    if (disc < 0.0f) return false;
    const float sq = std::sqrt(disc);
    float t0 = (-b - sq) / (2.0f * a);
    float t1 = (-b + sq) / (2.0f * a);
    if (t1 < 0.0f || t0 > 1.0f) return false;
    t0 = (std::max)(0.0f, t0);
    t1 = (std::min)(1.0f, t1);
    if (t1 <= t0) return false;
    ox1 = ax + dx * t0; oz1 = az + dz * t0;
    ox2 = ax + dx * t1; oz2 = az + dz * t1;
    return true;
}

inline void BuildCockpitRadarRoutes(const radarroutes::Snapshot &snap,
                                    float centreX, float centreZ, float radius,
                                    std::vector<Line3D> &out,
                                    const radarroutes::Settings &settings,
                                    int maxLines = 1536) {
    out.clear();
    if (snap.count <= 0 || !(radius > 1.0f) || !settings.cockpitOn || settings.showMode == 0) return;
    const float clipR = radius * 0.96f;
    const float dashScale = static_cast<float>((std::clamp)(settings.cockpitDashPct, 25, 300)) * 0.01f;
    const float gapScale  = static_cast<float>((std::clamp)(settings.cockpitGapPct, 25, 300)) * 0.01f;
    const float markScale = static_cast<float>((std::clamp)(settings.cockpitMarkPct, 25, 300)) * 0.01f;
    const int style = (std::clamp)(settings.lineStyle, 0, 3);
    const float baseDashM = (std::max)(6.0f, radius * 0.048f) * dashScale;
    const float dashM = (style == 2) ? (std::max)(2.5f, baseDashM * 0.35f) : baseDashM;
    const float gapM  = (std::max)(3.0f, radius * 0.036f) * gapScale;
    const float dotM  = (std::max)(2.5f, baseDashM * 0.35f);
    const bool dashDot = (style == 3);
    const float period = dashDot ? (dashM + gapM + dotM + gapM) : (dashM + gapM);
    const float crossArm = (std::max)(4.0f, radius * 0.045f * markScale);

    auto pushClipped = [&](float x1, float z1, float x2, float z2, const float rgba[4]) {
        if (static_cast<int>(out.size()) >= maxLines) return;
        float ox1 = 0, oz1 = 0, ox2 = 0, oz2 = 0;
        if (ClipSegmentToCircle(x1, z1, x2, z2, centreX, centreZ, clipR, ox1, oz1, ox2, oz2)) {
            out.push_back({ ox1, oz1, ox2, oz2, rgba[0], rgba[1], rgba[2], rgba[3] });
        }
    };

    for (int r = 0; r < snap.count && static_cast<int>(out.size()) < maxLines; ++r) {
        const auto &rt = snap.routes[r];
        float lineRgba[4]{};
        radarroutes::ResolveRgba(settings.lineColor, rt.kind, false, settings.lineAlpha, lineRgba);
        float phase = 0.0f;
        for (int i = 0; i + 1 < rt.count && static_cast<int>(out.size()) < maxLines; ++i) {
            const float ax = rt.x[i], az = rt.z[i], bx = rt.x[i + 1], bz = rt.z[i + 1];
            const float dx = bx - ax, dz = bz - az;
            const float len = std::sqrt(dx * dx + dz * dz);
            if (!(len > 0.5f) || len > 16384.0f) continue;
            float cx1 = 0, cz1 = 0, cx2 = 0, cz2 = 0;
            if (!ClipSegmentToCircle(ax, az, bx, bz, centreX, centreZ, clipR, cx1, cz1, cx2, cz2)) {
                phase += len;
                continue;
            }
            if (style == 0) {
                out.push_back({ cx1, cz1, cx2, cz2, lineRgba[0], lineRgba[1], lineRgba[2], lineRgba[3] });
                continue;
            }
            const float ux = dx / len, uz = dz / len;
            const float startDist = (cx1 - ax) * ux + (cz1 - az) * uz;
            const float endDist   = (cx2 - ax) * ux + (cz2 - az) * uz;
            float segPhase = std::fmod(phase + startDist, period);
            if (segPhase < 0.0f) segPhase += period;
            float pos = startDist;
            int guard = 0;
            while (pos < endDist && static_cast<int>(out.size()) < maxLines && ++guard <= 2048) {
                if (segPhase < 0.0f || segPhase >= period) {
                    segPhase = std::fmod(segPhase, period);
                    if (segPhase < 0.0f) segPhase += period;
                }
                float nextBoundary = period;
                bool on = false;
                if (segPhase < dashM) {
                    on = true;
                    nextBoundary = dashM;
                } else if (!dashDot) {
                    on = false;
                    nextBoundary = period;
                } else if (segPhase < dashM + gapM) {
                    on = false;
                    nextBoundary = dashM + gapM;
                } else if (segPhase < dashM + gapM + dotM) {
                    on = true;
                    nextBoundary = dashM + gapM + dotM;
                } else {
                    on = false;
                    nextBoundary = period;
                }
                const float rem = nextBoundary - segPhase;
                const float step = (std::min)(rem, endDist - pos);
                if (on && step > 0.5f) {
                    out.push_back({
                        ax + ux * pos, az + uz * pos,
                        ax + ux * (pos + step), az + uz * (pos + step),
                        lineRgba[0], lineRgba[1], lineRgba[2], lineRgba[3]
                    });
                }
                const float nextPos = pos + step;
                if (nextPos <= pos) break;
                pos = nextPos;
                segPhase = (step >= rem - 1e-4f) ? (nextBoundary >= period - 1e-4f ? 0.0f : nextBoundary) : (segPhase + step);
            }
            phase = std::fmod(phase + len, period);
            if (phase < 0.0f) phase += period;
        }
        if (settings.destMark && rt.hasDest && static_cast<int>(out.size()) + 4 <= maxLines) {
            const float dx = rt.destX - centreX, dz = rt.destZ - centreZ;
            if (dx * dx + dz * dz <= clipR * clipR) {
                float markRgba[4]{};
                radarroutes::ResolveRgba(settings.markColor, rt.kind, true, settings.markAlpha, markRgba);
                if (settings.markShape == 1) {
                    const float d = crossArm * 0.78f;
                    pushClipped(rt.destX - d, rt.destZ - d, rt.destX + d, rt.destZ + d, markRgba);
                    pushClipped(rt.destX - d, rt.destZ + d, rt.destX + d, rt.destZ - d, markRgba);
                } else if (settings.markShape == 2) {
                    pushClipped(rt.destX, rt.destZ - crossArm, rt.destX + crossArm, rt.destZ, markRgba);
                    pushClipped(rt.destX + crossArm, rt.destZ, rt.destX, rt.destZ + crossArm, markRgba);
                    pushClipped(rt.destX, rt.destZ + crossArm, rt.destX - crossArm, rt.destZ, markRgba);
                    pushClipped(rt.destX - crossArm, rt.destZ, rt.destX, rt.destZ - crossArm, markRgba);
                } else if (settings.markShape == 3) {
                    const float d = crossArm * 0.85f;
                    pushClipped(rt.destX - d, rt.destZ - d, rt.destX + d, rt.destZ - d, markRgba);
                    pushClipped(rt.destX + d, rt.destZ - d, rt.destX + d, rt.destZ + d, markRgba);
                    pushClipped(rt.destX + d, rt.destZ + d, rt.destX - d, rt.destZ + d, markRgba);
                    pushClipped(rt.destX - d, rt.destZ + d, rt.destX - d, rt.destZ - d, markRgba);
                } else {
                    pushClipped(rt.destX - crossArm, rt.destZ, rt.destX + crossArm, rt.destZ, markRgba);
                    pushClipped(rt.destX, rt.destZ - crossArm, rt.destX, rt.destZ + crossArm, markRgba);
                }
            }
        }
    }
}

inline void BuildCockpitRadarRoutes(const radarroutes::Snapshot &snap,
                                    float centreX, float centreZ, float radius,
                                    std::vector<Line3D> &out, int maxLines = 1536) {
    BuildCockpitRadarRoutes(snap, centreX, centreZ, radius, out, radarroutes::Settings{}, maxLines);
}

} // namespace gotomarker
} // namespace vrv
