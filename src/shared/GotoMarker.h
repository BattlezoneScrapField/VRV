#pragma once
#include "CommandMarker.h"
#include <algorithm>
#include <atomic>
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
    int   unit     = 0;
    int   group    = -1; // 0..9 -> F1..F10, -1 if ungrouped
    int   kind     = 0;  // 0 = move, 1 = attack, 2 = build, 3 = pool
    int   count    = 0;
    float x[kMaxPoints]{};
    float z[kMaxPoints]{};
    float destX    = 0.0f;
    float destZ    = 0.0f;
    bool  hasDest  = false;
    bool  selected = true;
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
    int  cockpitDashPct   = 100; // 25..300 %
    int  cockpitGapPct    = 100; // 25..300 %
    int  cockpitLiftM     = 3;   // 0..20 m
    int  cockpitAlpha     = 100; // 10..100 %
    bool destMark         = true;
    int  markShape        = 0;   // 0=Pls, 1=X, 2=Dia, 3=Sqr, 4=Rng, 5=Tri, 6=Dot, 7=Str
    int  markColor        = 2;   // 0=Kind, 1=Wht, 2=Grn, 3=Cyn, 4=Yel, 5=Red, 6=Org, 7=Pur
    int  cockpitMarkColor = 0;   // 0=Mtch (inherit markColor), 1..7 palette
    int  markAlpha        = 100; // 10..100 %
    int  mapMarkPx        = 5;   // 2..14 px
    int  mapMarkWidth     = 2;   // 1..4 px
    int  cockpitMarkPct   = 100; // 25..300 %
    int  unpickedPct      = 100; // 0..100 % opacity for unselected units on radar
    bool moveOn           = true;
    bool attackOn         = true;
    bool buildOn          = true;
    bool poolOn           = true;
    bool goto3dOn         = true;
    int  goto3dSizePct    = 100; // 25..300 %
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

inline std::atomic<int> &RouteCount() {
    static std::atomic<int> c{ 0 };
    return c;
}

inline std::atomic<std::uint64_t> &SnapshotVersionStore() {
    static std::atomic<std::uint64_t> v{ 1 };
    return v;
}

inline std::atomic<std::uint64_t> &SettingsVersionStore() {
    static std::atomic<std::uint64_t> v{ 1 };
    return v;
}

inline std::uint64_t SnapshotVersion() {
    return SnapshotVersionStore().load(std::memory_order_acquire);
}

inline std::uint64_t SettingsVersion() {
    return SettingsVersionStore().load(std::memory_order_acquire);
}

inline bool HasRoutes() {
    return RouteCount().load(std::memory_order_relaxed) > 0;
}

inline void Publish(const Snapshot &snap) {
    const int n = (std::clamp)(snap.count, 0, kMaxRoutes);
    std::lock_guard<std::mutex> lock(Mutex());
    Snapshot &dst = Store();
    dst.count = n;
    for (int i = 0; i < n; ++i) dst.routes[i] = snap.routes[i];
    RouteCount().store(n, std::memory_order_release);
    SnapshotVersionStore().fetch_add(1, std::memory_order_release);
}

inline void Copy(Snapshot &out) {
    if (!HasRoutes()) {
        out.count = 0;
        return;
    }
    std::lock_guard<std::mutex> lock(Mutex());
    const Snapshot &src = Store();
    const int n = (std::clamp)(src.count, 0, kMaxRoutes);
    out.count = n;
    for (int i = 0; i < n; ++i) out.routes[i] = src.routes[i];
}

inline void Clear() {
    if (!HasRoutes()) return;
    std::lock_guard<std::mutex> lock(Mutex());
    Store().count = 0;
    RouteCount().store(0, std::memory_order_release);
    SnapshotVersionStore().fetch_add(1, std::memory_order_release);
}

inline void SetSettings(const Settings &settings) {
    std::lock_guard<std::mutex> lock(Mutex());
    SettingsStore() = settings;
    SettingsVersionStore().fetch_add(1, std::memory_order_release);
}

inline void CopySettings(Settings &out) {
    std::lock_guard<std::mutex> lock(Mutex());
    out = SettingsStore();
}

inline void ResetSettings() {
    std::lock_guard<std::mutex> lock(Mutex());
    SettingsStore() = Settings{};
    SettingsVersionStore().fetch_add(1, std::memory_order_release);
}

} // namespace radarroutes

namespace gotomarker {

using Mesh = vrv::marker::Mesh;
using IconMesh = vrv::marker::Mesh;

// Full live presentation style for the 3D holographic Go To ground marker
// (Ctrl+. > 3DMark, GamePrefs page 20 — 38 live settings). Defaults reproduce
// the exact stock VRV 0.4.9 green 8-segment holographic marker.
struct Style {
    bool  enabled        = true;
    int   scope          = 0;     // 0=Move (final, pool trips too), 1=Waypt (all queued), 2=All (move+attack+build+pool); MarksLeg
    int   sizePct        = 100;   // 25..300 % overall scale
    int   alphaPct       = 100;   // 10..100 % master opacity
    int   unpickedPct    = 85;    // 0..100 % opacity for unselected units (0=selected only)
    int   color          = 2;     // 0=Kind, 1=Wht, 2=Grn, 3=Cyn, 4=Yel, 5=Red, 6=Org, 7=Pur
    int   distScalePct   = 100;   // 0..200 % camera-distance scaling (0=fixed world size)
    int   animMode       = 0;     // 0=Off, 1=Pulse, 2=Spin, 3=Both, 4=Wave (sonar ripple)
    int   animSpeedPct   = 100;   // 25..300 % animation speed
    int   ringStyle      = 1;     // 0=Off, 1=Sg8, 2=Sg4, 3=Sld, 4=Dbl, 5=Hex, 6=Sqr, 7=Tri
    int   ringRadiusPct  = 100;   // 40..250 % ground ring & glow radius
    int   ringThickPct   = 100;   // 40..250 % ground ring band width
    int   ringColor      = 0;     // 0=Mtch (Main), 1..7 palette
    bool  glowOn         = true;
    int   glowAlphaPct   = 42;    // 0..100 % radial glow disc peak alpha
    int   glowColor      = 0;     // 0=Mtch (Main), 1..7 palette
    int   groundLiftPct  = 100;   // 25..300 % ground offset above terrain
    int   beamStyle      = 0;     // 0=Off, 1=Thin, 2=Med, 3=Wide, 4=Cone
    int   beamColor      = 0;     // 0=Mtch (Main), 1..7 palette
    int   beamHeightPct  = 100;   // 40..300 % light beam height
    int   beamAlphaPct   = 42;    // 10..100 % light beam base opacity
    int   crossStyle     = 1;     // 0=Off, 1=Pls, 2=X, 3=Dia, 4=Dot, 5=Rng, 6=Str
    int   crossColor     = 3;     // 0=Mtch (Main), 1=Wht, 2=Grn, 3=Cyn, 4=Yel, 5=Red, 6=Org, 7=Pur
    int   crossSizePct   = 100;   // 40..250 % center crosshair size
    int   arrowStyle     = 1;     // 0=Off, 1=Arr, 2=Chv, 3=Pin, 4=Spk, 5=Orb, 6=Hlo
    int   arrowColor     = 0;     // 0=Mtch (Main), 1..7 palette
    int   arrowSizePct   = 100;   // 40..250 % arrow scale
    int   arrowLiftPct   = 100;   // 40..250 % arrow height above ground
    int   iconMode       = 1;     // 0=Off, 1=Sprt, 2=Diam, 3=Hex, 4=Star
    int   iconSizePct    = 100;   // 40..250 % unit hologram scale
    int   iconLiftPct    = 100;   // 40..250 % unit hologram altitude
    int   iconAlphaPct   = 78;    // 10..100 % unit hologram opacity
    int   iconTintMode   = 0;     // 0=Holo, 1=True, 2=Mtch, 3=Neon
    bool  labelOn        = true;
    int   labelColor     = 0;     // 0=Mtch (Main), 1..7 palette
    int   labelSizePct   = 100;   // 40..250 % F1..F10 text scale
    int   labelLiftPct   = 100;   // 40..250 % F1..F10 altitude
    int   labelBackPct   = 36;    // 0..100 % dark legibility badge opacity
};

// Route legs, numbered as OverlayUnitPath::PathKind in SatelliteRtsHost.cpp.
enum LegKind { kLegGoTo = 0, kLegPool = 1, kLegBuild = 2 };

// Which route legs get the 3D mark (Style::scope). Move: the last ground
// point of a Go To and of a scavenger's trip to a scrap pool (T-1093); Waypt:
// every queued ground point of those; All: any ground point, build sites too.
// A leg aimed at a unit never gets one.
inline bool MarksLeg(int scope, int kind, bool finalLeg, bool unitTarget) {
    if (unitTarget) return false;
    if (scope == 2) return true;
    if (kind != kLegGoTo && kind != kLegPool) return false;
    return scope == 1 || finalLeg;
}

inline void ResolveColorRgb(int colorIndex, int routeKind, float out[3]) {
    float rgba[4]{};
    vrv::radarroutes::ResolveRgba(colorIndex, routeKind, true, 100, rgba);
    out[0] = rgba[0]; out[1] = rgba[1]; out[2] = rgba[2];
}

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

// Soft radial glow disc on terrain under the Go To ring.
template<class Height>
inline bool AppendGlowDisc(Mesh &mesh, float cx, float cz, float radius,
                           const float rgb[3], float peakAlpha, float lift,
                           float u, float v, Height height) {
    constexpr int kSegs = 16;
    if (!(peakAlpha > 0.005f)) return true;
    if (mesh.vertexCount + kSegs + 1 > static_cast<int>(mesh.vertices.size()) ||
        mesh.indexCount + kSegs * 3 > static_cast<int>(mesh.indices.size()))
        return false;
    const float cy = height(cx, cz);
    if (!std::isfinite(cy)) return false;
    const std::uint16_t base = static_cast<std::uint16_t>(mesh.vertexCount);
    const float a = (std::clamp)(peakAlpha, 0.0f, 1.0f);
    const float cr = (std::min)(1.0f, rgb[0] * 0.55f + 0.45f);
    const float cg = (std::min)(1.0f, rgb[1] * 0.55f + 0.45f);
    const float cb = (std::min)(1.0f, rgb[2] * 0.55f + 0.45f);
    mesh.vertices[mesh.vertexCount++] = { cx, cy + lift, cz, cr, cg, cb, a, u, v };
    constexpr float kTwoPi = 6.283185307f;
    for (int i = 0; i < kSegs; ++i) {
        const float ang = kTwoPi * static_cast<float>(i) / static_cast<float>(kSegs);
        const float px = cx + std::cos(ang) * radius * 0.90f;
        const float pz = cz + std::sin(ang) * radius * 0.90f;
        const float py = height(px, pz);
        if (!std::isfinite(py)) { mesh.vertexCount = base; return false; }
        mesh.vertices[mesh.vertexCount++] = { px, py + lift, pz, rgb[0], rgb[1], rgb[2], 0.0f, u, v };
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

template<class Height>
inline bool AppendGlowDisc(Mesh &mesh, float cx, float cz, float radius,
                           float alphaScale, float u, float v, Height height) {
    const float rgb[3] = { 0.25f, 1.0f, 0.35f };
    return AppendGlowDisc(mesh, cx, cz, radius, rgb, 0.42f * alphaScale, 0.30f, u, v, height);
}

// Ground ring helper supporting Seg8 (1), Seg4 (2), Solid (3), and Double (4).
template<class Height>
inline bool AppendRingBand(Mesh &mesh, float cx, float cz, float rIn, float rOut,
                           int arcs, float arcFill, int stepsPerArc, float angleOffset,
                           const float rgb[3], float alpha, float lift,
                           float u, float v, Height height) {
    constexpr float kTwoPi = 6.283185307f;
    const float stepAng = kTwoPi / static_cast<float>(arcs);
    const float arcSpan = stepAng * arcFill;
    const float a = (std::clamp)(alpha, 0.0f, 1.0f);
    const float orR = rgb[0] * 0.85f, orG = rgb[1] * 0.96f, orB = rgb[2] * 0.85f;
    for (int seg = 0; seg < arcs; ++seg) {
        if (mesh.vertexCount + (stepsPerArc + 1) * 2 > static_cast<int>(mesh.vertices.size()) ||
            mesh.indexCount + stepsPerArc * 6 > static_cast<int>(mesh.indices.size()))
            return false;
        const std::uint16_t base = static_cast<std::uint16_t>(mesh.vertexCount);
        const float a0 = angleOffset + static_cast<float>(seg) * stepAng + (stepAng - arcSpan) * 0.5f;
        for (int s = 0; s <= stepsPerArc; ++s) {
            const float ang = a0 + arcSpan * static_cast<float>(s) / static_cast<float>(stepsPerArc);
            const float c = std::cos(ang), sn = std::sin(ang);
            const float ix = cx + c * rIn,  iz = cz + sn * rIn;
            const float ox = cx + c * rOut, oz = cz + sn * rOut;
            const float iy = height(ix, iz), oy = height(ox, oz);
            if (!std::isfinite(iy) || !std::isfinite(oy)) { mesh.vertexCount = base; return false; }
            mesh.vertices[mesh.vertexCount++] = { ix, iy + lift, iz, rgb[0], rgb[1], rgb[2], a, u, v };
            mesh.vertices[mesh.vertexCount++] = { ox, oy + lift, oz, orR,    orG,    orB,    a, u, v };
        }
        for (int s = 0; s < stepsPerArc; ++s) {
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

template<class Height>
inline bool AppendOuterRing(Mesh &mesh, float cx, float cz, float radius,
                            int ringStyle, float thickScale, float spinAngle,
                            const float rgb[3], float alphaScale, float lift,
                            float u, float v, Height height) {
    if (ringStyle <= 0) return true;
    const float halfBand = radius * 0.09f * (std::clamp)(thickScale, 0.4f, 2.5f);
    const float mid = radius * 0.95f;
    const float rIn = (std::max)(radius * 0.25f, mid - halfBand);
    const float rOut = mid + halfBand;
    const float a = (std::clamp)(0.94f * alphaScale, 0.0f, 1.0f);
    if (ringStyle == 2) {
        return AppendRingBand(mesh, cx, cz, rIn, rOut, 4, 0.62f, 3, spinAngle, rgb, a, lift, u, v, height);
    }
    if (ringStyle == 3) {
        return AppendRingBand(mesh, cx, cz, rIn, rOut, 1, 1.0f, 24, spinAngle, rgb, a, lift, u, v, height);
    }
    if (ringStyle == 4) {
        const bool outerOk = AppendRingBand(mesh, cx, cz, rIn, rOut, 8, 0.68f, 2, spinAngle, rgb, a, lift, u, v, height);
        const float innerMid = radius * 0.64f;
        const float innerHalf = halfBand * 0.55f;
        const float iIn = (std::max)(radius * 0.20f, innerMid - innerHalf);
        const float iOut = innerMid + innerHalf;
        const bool innerOk = AppendRingBand(mesh, cx, cz, iIn, iOut, 1, 1.0f, 16, -spinAngle * 0.7f, rgb, a * 0.78f, lift, u, v, height);
        return outerOk && innerOk;
    }
    if (ringStyle == 5) {
        // Hexagon
        return AppendRingBand(mesh, cx, cz, rIn, rOut, 1, 1.0f, 6, spinAngle, rgb, a, lift, u, v, height);
    }
    if (ringStyle == 6) {
        // Square box
        return AppendRingBand(mesh, cx, cz, rIn * 1.08f, rOut * 1.08f, 1, 1.0f, 4, spinAngle + 0.78539816f, rgb, a, lift, u, v, height);
    }
    if (ringStyle == 7) {
        // Triangle
        return AppendRingBand(mesh, cx, cz, rIn * 1.12f, rOut * 1.12f, 1, 1.0f, 3, spinAngle - 1.5707963f, rgb, a, lift, u, v, height);
    }
    return AppendRingBand(mesh, cx, cz, rIn, rOut, 8, 0.68f, 2, spinAngle, rgb, a, lift, u, v, height);
}

// Legacy 8-segment bright green outer ground ring helper.
template<class Height>
inline bool AppendSegmentedRing(Mesh &mesh, float cx, float cz, float radius,
                                float alphaScale, float u, float v, Height height) {
    const float rgb[3] = { 0.22f, 1.0f, 0.32f };
    return AppendOuterRing(mesh, cx, cz, radius, 1, 1.0f, 0.0f, rgb, alphaScale, 0.34f, u, v, height);
}

// Center terrain reticle: Plus (1), Cross (2), Diamond (3), Dot+ticks (4).
template<class Height>
inline bool AppendGroundBar(Mesh &mesh, float x0, float z0, float x1, float z1, float halfW,
                            const float rgb[3], float a, float lift, float u, float v, Height height) {
    const float dx = x1 - x0, dz = z1 - z0;
    const float len = std::sqrt(dx * dx + dz * dz);
    if (!(len > 1e-4f)) return true;
    const float nx = (-dz / len) * halfW;
    const float nz = (dx / len) * halfW;
    const float y0 = height(x0 - nx, z0 - nz), y1 = height(x0 + nx, z0 + nz);
    const float y2 = height(x1 + nx, z1 + nz), y3 = height(x1 - nx, z1 - nz);
    if (!std::isfinite(y0) || !std::isfinite(y1) || !std::isfinite(y2) || !std::isfinite(y3))
        return true;
    if (mesh.vertexCount + 4 > static_cast<int>(mesh.vertices.size()) ||
        mesh.indexCount + 6 > static_cast<int>(mesh.indices.size()))
        return false;
    const std::uint16_t b = static_cast<std::uint16_t>(mesh.vertexCount);
    mesh.vertices[mesh.vertexCount++] = { x0 - nx, y0 + lift, z0 - nz, rgb[0], rgb[1], rgb[2], a, u, v };
    mesh.vertices[mesh.vertexCount++] = { x0 + nx, y1 + lift, z0 + nz, rgb[0], rgb[1], rgb[2], a, u, v };
    mesh.vertices[mesh.vertexCount++] = { x1 + nx, y2 + lift, z1 + nz, rgb[0], rgb[1], rgb[2], a, u, v };
    mesh.vertices[mesh.vertexCount++] = { x1 - nx, y3 + lift, z1 - nz, rgb[0], rgb[1], rgb[2], a, u, v };
    mesh.indices[mesh.indexCount++] = b;
    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(b + 1);
    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(b + 2);
    mesh.indices[mesh.indexCount++] = b;
    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(b + 2);
    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(b + 3);
    return true;
}

template<class Height>
inline bool AppendCrosshair(Mesh &mesh, float cx, float cz, float radius,
                            int crossStyle, float spinAngle,
                            const float rgb[3], float alphaScale, float lift,
                            float u, float v, Height height) {
    if (crossStyle <= 0) return true;
    const float a = (std::clamp)(0.95f * alphaScale, 0.0f, 1.0f);
    const float halfW = radius * 0.055f;
    const float c = std::cos(spinAngle), s = std::sin(spinAngle);
    auto rotX = [&](float lx, float lz) { return cx + lx * c - lz * s; };
    auto rotZ = [&](float lx, float lz) { return cz + lx * s + lz * c; };

    if (crossStyle == 2) {
        // Diagonal 'X'
        const float inner = radius * 0.11f;
        const float outer = radius * 0.42f;
        constexpr float kInvSq2 = 0.70710678f;
        const float dirs[4][2] = { {kInvSq2,kInvSq2}, {-kInvSq2,kInvSq2}, {-kInvSq2,-kInvSq2}, {kInvSq2,-kInvSq2} };
        for (int d = 0; d < 4; ++d) {
            if (!AppendGroundBar(mesh, rotX(dirs[d][0] * inner, dirs[d][1] * inner),
                    rotZ(dirs[d][0] * inner, dirs[d][1] * inner),
                    rotX(dirs[d][0] * outer, dirs[d][1] * outer),
                    rotZ(dirs[d][0] * outer, dirs[d][1] * outer), halfW, rgb, a, lift, u, v, height))
                return false;
        }
        return true;
    }
    if (crossStyle == 3) {
        // Diamond '<>'
        const float r = radius * 0.40f;
        const float pts[4][2] = { {0, r}, {r, 0}, {0, -r}, {-r, 0} };
        for (int d = 0; d < 4; ++d) {
            const int n = (d + 1) & 3;
            if (!AppendGroundBar(mesh, rotX(pts[d][0], pts[d][1]), rotZ(pts[d][0], pts[d][1]),
                    rotX(pts[n][0], pts[n][1]), rotZ(pts[n][0], pts[n][1]), halfW * 0.9f, rgb, a, lift, u, v, height))
                return false;
        }
        return true;
    }
    if (crossStyle == 4) {
        // Center octagon dot + 4 short ticks
        constexpr int kSegs = 8;
        const float dotR = radius * 0.16f;
        if (mesh.vertexCount + kSegs + 1 <= static_cast<int>(mesh.vertices.size()) &&
            mesh.indexCount + kSegs * 3 <= static_cast<int>(mesh.indices.size())) {
            const float cy = height(cx, cz);
            if (std::isfinite(cy)) {
                const std::uint16_t base = static_cast<std::uint16_t>(mesh.vertexCount);
                mesh.vertices[mesh.vertexCount++] = { cx, cy + lift, cz, 1.0f, 1.0f, 1.0f, a, u, v };
                constexpr float kTwoPi = 6.283185307f;
                for (int i = 0; i < kSegs; ++i) {
                    const float ang = spinAngle + kTwoPi * static_cast<float>(i) / static_cast<float>(kSegs);
                    const float px = cx + std::cos(ang) * dotR, pz = cz + std::sin(ang) * dotR;
                    const float py = height(px, pz);
                    mesh.vertices[mesh.vertexCount++] = { px, std::isfinite(py) ? py + lift : cy + lift, pz, rgb[0], rgb[1], rgb[2], a, u, v };
                }
                for (int i = 0; i < kSegs; ++i) {
                    mesh.indices[mesh.indexCount++] = base;
                    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 1 + i);
                    mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 1 + ((i + 1) % kSegs));
                }
            }
        }
        const float inner = radius * 0.28f, outer = radius * 0.44f;
        const float dirs[4][2] = { {1,0}, {-1,0}, {0,1}, {0,-1} };
        for (int d = 0; d < 4; ++d) {
            if (!AppendGroundBar(mesh, rotX(dirs[d][0] * inner, dirs[d][1] * inner),
                    rotZ(dirs[d][0] * inner, dirs[d][1] * inner),
                    rotX(dirs[d][0] * outer, dirs[d][1] * outer),
                    rotZ(dirs[d][0] * outer, dirs[d][1] * outer), halfW * 0.8f, rgb, a, lift, u, v, height))
                return false;
        }
        return true;
    }
    if (crossStyle == 5) {
        // Inner ring ('O')
        const float rIn = radius * 0.24f;
        const float rOut = radius * 0.36f;
        return AppendRingBand(mesh, cx, cz, rIn, rOut, 1, 1.0f, 12, spinAngle, rgb, a, lift, u, v, height);
    }
    if (crossStyle == 6) {
        // 8-ray tactical star ('*')
        const float inner = radius * 0.10f;
        const float outerAxis = radius * 0.44f;
        const float outerDiag = radius * 0.34f;
        constexpr float kInvSq2 = 0.70710678f;
        const float dirs[8][2] = {
            {1,0}, {-1,0}, {0,1}, {0,-1},
            {kInvSq2,kInvSq2}, {-kInvSq2,kInvSq2}, {-kInvSq2,-kInvSq2}, {kInvSq2,-kInvSq2}
        };
        for (int d = 0; d < 8; ++d) {
            const float outR = (d < 4) ? outerAxis : outerDiag;
            if (!AppendGroundBar(mesh, rotX(dirs[d][0] * inner, dirs[d][1] * inner),
                    rotZ(dirs[d][0] * inner, dirs[d][1] * inner),
                    rotX(dirs[d][0] * outR, dirs[d][1] * outR),
                    rotZ(dirs[d][0] * outR, dirs[d][1] * outR), halfW * 0.78f, rgb, a, lift, u, v, height))
                return false;
        }
        return true;
    }
    // Style 1: Plus ('+')
    const float inner = radius * 0.12f;
    const float outer = radius * 0.44f;
    const float dirs[4][2] = { {1,0}, {-1,0}, {0,1}, {0,-1} };
    for (int d = 0; d < 4; ++d) {
        if (!AppendGroundBar(mesh, rotX(dirs[d][0] * inner, dirs[d][1] * inner),
                rotZ(dirs[d][0] * inner, dirs[d][1] * inner),
                rotX(dirs[d][0] * outer, dirs[d][1] * outer),
                rotZ(dirs[d][0] * outer, dirs[d][1] * outer), halfW, rgb, a, lift, u, v, height))
            return false;
    }
    return true;
}

template<class Height>
inline bool AppendCrosshair(Mesh &mesh, float cx, float cz, float radius,
                            float alphaScale, float u, float v, Height height) {
    const float rgb[3] = { 0.14f, 0.78f, 1.0f };
    return AppendCrosshair(mesh, cx, cz, radius, 1, 0.0f, rgb, alphaScale, 0.37f, u, v, height);
}

// Optional vertical translucent holographic light beam rising from center.
// beamStyle: 1=Thin, 2=Med, 3=Wide, 4=Cone (flared holographic projector cone).
inline bool AppendLightBeam(Mesh &mesh, float cx, float cy, float cz,
                            float scale, int beamStyle, float heightScale,
                            const float rgb[3], float alphaScale,
                            float u, float v) {
    if (beamStyle <= 0) return true;
    const float botY = cy + 0.35f;
    const float topY = cy + 9.2f * scale * (std::clamp)(heightScale, 0.4f, 3.0f);
    const float botHalf = (beamStyle == 1 ? 0.22f : beamStyle == 3 ? 0.90f : beamStyle == 4 ? 0.35f : 0.48f) * scale;
    const float topHalf = (beamStyle == 4) ? (1.65f * scale) : botHalf;
    const float botA = (std::clamp)(alphaScale, 0.0f, 1.0f);
    const float topA = 0.0f;
    const float hr = (std::min)(1.0f, rgb[0] * 0.75f + 0.25f);
    const float hg = (std::min)(1.0f, rgb[1] * 0.75f + 0.25f);
    const float hb = (std::min)(1.0f, rgb[2] * 0.75f + 0.25f);
    // Two crossed vertical planes visible from every camera azimuth.
    PushQuadDoubleSided(mesh,
        { cx - topHalf, topY, cz, hr, hg, hb, topA, u, v },
        { cx + topHalf, topY, cz, hr, hg, hb, topA, u, v },
        { cx + botHalf, botY, cz, rgb[0], rgb[1], rgb[2], botA, u, v },
        { cx - botHalf, botY, cz, rgb[0], rgb[1], rgb[2], botA, u, v });
    return PushQuadDoubleSided(mesh,
        { cx, topY, cz - topHalf, hr, hg, hb, topA, u, v },
        { cx, topY, cz + topHalf, hr, hg, hb, topA, u, v },
        { cx, botY, cz + botHalf, rgb[0], rgb[1], rgb[2], botA, u, v },
        { cx, botY, cz - botHalf, rgb[0], rgb[1], rgb[2], botA, u, v });
}

// Camera-facing vertical pointer: Arrow (1), Double Chevron (2), Pin (3), Spike (4), Orb (5), Halo (6).
inline bool AppendDownArrow(Mesh &mesh, float cx, float cy, float cz,
                            float rx, float rz, float scale, float liftScale,
                            int arrowStyle, const float rgb[3],
                            float alphaScale, float u, float v) {
    if (arrowStyle <= 0) return true;
    const float a = (std::clamp)(0.95f * alphaScale, 0.0f, 1.0f);
    const float tipR = (std::min)(1.0f, rgb[0] * 0.65f + 0.35f);
    const float tipG = (std::min)(1.0f, rgb[1] * 0.65f + 0.35f);
    const float tipB = (std::min)(1.0f, rgb[2] * 0.65f + 0.35f);
    const float baseOffset = 0.95f * scale * liftScale;
    if (arrowStyle == 2) {
        // Stacked double downward holographic chevrons.
        for (int k = 0; k < 2; ++k) {
            const float yTip = cy + baseOffset + static_cast<float>(k) * 1.45f * scale;
            const float yMid = yTip + 0.65f * scale;
            const float yWing = yTip + 1.35f * scale;
            const float yWingBot = yTip + 0.85f * scale;
            const float w = 0.95f * scale;
            PushQuadDoubleSided(mesh,
                { cx - rx * w, yWing,    cz - rz * w, rgb[0], rgb[1], rgb[2], a, u, v },
                { cx,          yMid,     cz,          tipR,   tipG,   tipB,   a, u, v },
                { cx,          yTip,     cz,          tipR,   tipG,   tipB,   a, u, v },
                { cx - rx * w, yWingBot, cz - rz * w, rgb[0], rgb[1], rgb[2], a, u, v });
            PushQuadDoubleSided(mesh,
                { cx,          yMid,     cz,          tipR,   tipG,   tipB,   a, u, v },
                { cx + rx * w, yWing,    cz + rz * w, rgb[0], rgb[1], rgb[2], a, u, v },
                { cx + rx * w, yWingBot, cz + rz * w, rgb[0], rgb[1], rgb[2], a, u, v },
                { cx,          yTip,     cz,          tipR,   tipG,   tipB,   a, u, v });
        }
        return true;
    }
    if (arrowStyle == 3) {
        // Tall diamond beacon pin needle.
        const float tipY = cy + baseOffset;
        const float midY = tipY + 2.35f * scale;
        const float topY = tipY + 3.55f * scale;
        const float w = 0.52f * scale;
        PushTriDoubleSided(mesh,
            { cx - rx * w, midY, cz - rz * w, rgb[0], rgb[1], rgb[2], a, u, v },
            { cx + rx * w, midY, cz + rz * w, rgb[0], rgb[1], rgb[2], a, u, v },
            { cx,          tipY, cz,          tipR,   tipG,   tipB,   a, u, v });
        return PushTriDoubleSided(mesh,
            { cx - rx * w, midY, cz - rz * w, rgb[0], rgb[1], rgb[2], a, u, v },
            { cx,          topY, cz,          tipR,   tipG,   tipB,   a, u, v },
            { cx + rx * w, midY, cz + rz * w, rgb[0], rgb[1], rgb[2], a, u, v });
    }
    if (arrowStyle == 4) {
        // Tall needle spike with glowing cap.
        const float tipY = cy + baseOffset;
        const float topY = tipY + 4.0f * scale;
        const float w = 0.34f * scale;
        return PushTriDoubleSided(mesh,
            { cx - rx * w, topY, cz - rz * w, tipR,   tipG,   tipB,   a, u, v },
            { cx + rx * w, topY, cz + rz * w, tipR,   tipG,   tipB,   a, u, v },
            { cx,          tipY, cz,          rgb[0], rgb[1], rgb[2], a, u, v });
    }
    if (arrowStyle == 5) {
        // Floating glowing 8-facet beacon orb.
        const float midY = cy + baseOffset + 1.80f * scale;
        const float r = 0.92f * scale;
        constexpr int kSegs = 8;
        constexpr float kTwoPi = 6.283185307f;
        for (int i = 0; i < kSegs; ++i) {
            const float a0 = kTwoPi * static_cast<float>(i) / static_cast<float>(kSegs);
            const float a1 = kTwoPi * static_cast<float>(i + 1) / static_cast<float>(kSegs);
            PushTriDoubleSided(mesh,
                { cx, midY, cz, tipR, tipG, tipB, a, u, v },
                { cx + rx * std::cos(a0) * r, midY + std::sin(a0) * r, cz + rz * std::cos(a0) * r, rgb[0], rgb[1], rgb[2], a * 0.85f, u, v },
                { cx + rx * std::cos(a1) * r, midY + std::sin(a1) * r, cz + rz * std::cos(a1) * r, rgb[0], rgb[1], rgb[2], a * 0.85f, u, v });
        }
        return true;
    }
    if (arrowStyle == 6) {
        // Vertical camera-facing halo ring.
        const float midY = cy + baseOffset + 1.85f * scale;
        const float rIn = 0.72f * scale;
        const float rOut = 1.05f * scale;
        constexpr int kSegs = 10;
        constexpr float kTwoPi = 6.283185307f;
        for (int i = 0; i < kSegs; ++i) {
            const float a0 = kTwoPi * static_cast<float>(i) / static_cast<float>(kSegs);
            const float a1 = kTwoPi * static_cast<float>(i + 1) / static_cast<float>(kSegs);
            const float c0 = std::cos(a0), s0 = std::sin(a0);
            const float c1 = std::cos(a1), s1 = std::sin(a1);
            PushQuadDoubleSided(mesh,
                { cx + rx * c0 * rIn,  midY + s0 * rIn,  cz + rz * c0 * rIn,  tipR,   tipG,   tipB,   a, u, v },
                { cx + rx * c0 * rOut, midY + s0 * rOut, cz + rz * c0 * rOut, rgb[0], rgb[1], rgb[2], a, u, v },
                { cx + rx * c1 * rOut, midY + s1 * rOut, cz + rz * c1 * rOut, rgb[0], rgb[1], rgb[2], a, u, v },
                { cx + rx * c1 * rIn,  midY + s1 * rIn,  cz + rz * c1 * rIn,  tipR,   tipG,   tipB,   a, u, v });
        }
        return true;
    }
    // Style 1: Classic shaft + downward arrowhead.
    const float tipY = cy + baseOffset;
    const float headTopY = tipY + 1.60f * scale;
    const float shaftTopY = tipY + 3.40f * scale;
    const float shaftHalf = 0.24f * scale;
    const float headHalf = 0.72f * scale;
    PushQuadDoubleSided(mesh,
        { cx - rx * shaftHalf, shaftTopY, cz - rz * shaftHalf, rgb[0], rgb[1], rgb[2], a, u, v },
        { cx + rx * shaftHalf, shaftTopY, cz + rz * shaftHalf, rgb[0], rgb[1], rgb[2], a, u, v },
        { cx + rx * shaftHalf, headTopY,  cz + rz * shaftHalf, rgb[0], rgb[1], rgb[2], a, u, v },
        { cx - rx * shaftHalf, headTopY,  cz - rz * shaftHalf, rgb[0], rgb[1], rgb[2], a, u, v });
    return PushTriDoubleSided(mesh,
        { cx - rx * headHalf, headTopY, cz - rz * headHalf, rgb[0], rgb[1], rgb[2], a, u, v },
        { cx + rx * headHalf, headTopY, cz + rz * headHalf, rgb[0], rgb[1], rgb[2], a, u, v },
        { cx,                 tipY,     cz,                 tipR,   tipG,   tipB,   a, u, v });
}

inline bool AppendDownArrow(Mesh &mesh, float cx, float cy, float cz,
                            float rx, float rz, float scale,
                            float alphaScale, float u, float v) {
    const float rgb[3] = { 0.24f, 1.0f, 0.34f };
    return AppendDownArrow(mesh, cx, cy, cz, rx, rz, scale, 1.0f, 1, rgb, alphaScale, u, v);
}

// Camera-facing translucent holographic unit sprite quad hovering above arrow.
inline bool BuildUnitSpriteQuad(IconMesh &iconMesh, float cx, float cy, float cz,
                                float rx, float rz, float scale, float liftY,
                                int tintMode, const float rgb[3], float alpha) {
    iconMesh.vertexCount = iconMesh.indexCount = 0;
    const float halfH = 1.75f * scale;
    const float halfW = 1.85f * scale;
    const float midY = cy + liftY;
    const float botY = midY - halfH;
    const float topY = midY + halfH;
    const float a = (std::clamp)(alpha, 0.0f, 1.0f);
    float r = 1.0f, g = 1.0f, b = 1.0f;
    if (tintMode == 0) {
        // Holo: bright luminous tint of main color
        r = (std::min)(1.0f, rgb[0] * 0.85f + 0.16f);
        g = (std::min)(1.0f, rgb[1] * 0.85f + 0.16f);
        b = (std::min)(1.0f, rgb[2] * 0.85f + 0.16f);
    } else if (tintMode == 2) {
        // Match: full saturated main color
        r = rgb[0]; g = rgb[1]; b = rgb[2];
    } else if (tintMode == 3) {
        // Neon: ultra-bright luminous white-hot core tint
        r = (std::min)(1.0f, rgb[0] * 0.55f + 0.45f);
        g = (std::min)(1.0f, rgb[1] * 0.55f + 0.45f);
        b = (std::min)(1.0f, rgb[2] * 0.55f + 0.45f);
    }
    return PushQuadDoubleSided(iconMesh,
        { cx - rx * halfW, topY, cz - rz * halfW, r, g, b, a, 0.0f, 0.0f },
        { cx + rx * halfW, topY, cz + rz * halfW, r, g, b, a, 1.0f, 0.0f },
        { cx + rx * halfW, botY, cz + rz * halfW, r, g, b, a, 1.0f, 1.0f },
        { cx - rx * halfW, botY, cz - rz * halfW, r, g, b, a, 0.0f, 1.0f });
}

inline bool BuildUnitSpriteQuad(IconMesh &iconMesh, float cx, float cy, float cz,
                                float rx, float rz, float scale, float alphaScale) {
    const float rgb[3] = { 0.20f, 1.0f, 0.34f };
    return BuildUnitSpriteQuad(iconMesh, cx, cy, cz, rx, rz, scale, 6.40f * scale, 0, rgb, 0.78f * alphaScale);
}

// Procedural fallback / geometric unit crest: Diam (2), Hex (3), Star (4).
inline bool AppendFallbackUnitSilhouette(Mesh &mesh, float cx, float cy, float cz,
                                         float rx, float rz, float scale, float liftY,
                                         const float rgb[3], float alpha, float u, float v,
                                         int shapeMode = 2) {
    const float midY = cy + liftY;
    const float a = (std::clamp)(alpha, 0.0f, 1.0f);
    const float topR = (std::min)(1.0f, rgb[0] * 0.7f + 0.3f);
    const float topG = (std::min)(1.0f, rgb[1] * 0.7f + 0.3f);
    const float topB = (std::min)(1.0f, rgb[2] * 0.7f + 0.3f);
    if (shapeMode == 3) {
        // Hexagonal holographic crest
        const float r = 1.25f * scale;
        constexpr int kSegs = 6;
        constexpr float kTwoPi = 6.283185307f;
        for (int i = 0; i < kSegs; ++i) {
            const float a0 = kTwoPi * static_cast<float>(i) / static_cast<float>(kSegs) + 0.52359878f;
            const float a1 = kTwoPi * static_cast<float>(i + 1) / static_cast<float>(kSegs) + 0.52359878f;
            PushTriDoubleSided(mesh,
                { cx, midY, cz, topR, topG, topB, a, u, v },
                { cx + rx * std::cos(a0) * r, midY + std::sin(a0) * r, cz + rz * std::cos(a0) * r, rgb[0], rgb[1], rgb[2], a * 0.85f, u, v },
                { cx + rx * std::cos(a1) * r, midY + std::sin(a1) * r, cz + rz * std::cos(a1) * r, rgb[0], rgb[1], rgb[2], a * 0.85f, u, v });
        }
        return true;
    }
    if (shapeMode == 4) {
        // 4-point holographic star emblem
        const float rOut = 1.45f * scale;
        const float rIn  = 0.48f * scale;
        constexpr float kPiOver4 = 0.78539816f;
        for (int i = 0; i < 8; ++i) {
            const float a0 = static_cast<float>(i) * kPiOver4;
            const float a1 = static_cast<float>(i + 1) * kPiOver4;
            const float sr0 = (i & 1) ? rIn : rOut;
            const float sr1 = (i & 1) ? rOut : rIn;
            PushTriDoubleSided(mesh,
                { cx, midY, cz, topR, topG, topB, a, u, v },
                { cx + rx * std::cos(a0) * sr0, midY + std::sin(a0) * sr0, cz + rz * std::cos(a0) * sr0, rgb[0], rgb[1], rgb[2], a * 0.9f, u, v },
                { cx + rx * std::cos(a1) * sr1, midY + std::sin(a1) * sr1, cz + rz * std::cos(a1) * sr1, rgb[0], rgb[1], rgb[2], a * 0.9f, u, v });
        }
        return true;
    }
    const float halfW = 1.45f * scale;
    const float halfH = 0.95f * scale;
    return PushQuadDoubleSided(mesh,
        { cx,              midY + halfH, cz,              topR,          topG,          topB,          a, u, v },
        { cx + rx * halfW, midY,         cz + rz * halfW, rgb[0],        rgb[1],        rgb[2],        a, u, v },
        { cx,              midY - halfH, cz,              rgb[0] * 0.8f, rgb[1] * 0.8f, rgb[2] * 0.8f, a, u, v },
        { cx - rx * halfW, midY,         cz - rz * halfW, rgb[0],        rgb[1],        rgb[2],        a, u, v });
}

inline bool AppendFallbackUnitSilhouette(Mesh &mesh, float cx, float cy, float cz,
                                         float rx, float rz, float scale,
                                         float alphaScale, float u, float v) {
    const float rgb[3] = { 0.25f, 0.95f, 0.35f };
    return AppendFallbackUnitSilhouette(mesh, cx, cy, cz, rx, rz, scale, 6.40f * scale, rgb, 0.68f * alphaScale, u, v);
}

// Camera-facing F1..F10 group label hovering above unit sprite.
inline bool AppendGroupLabel(Mesh &mesh, int groupSlot, float cx, float cy, float cz,
                             float rx, float rz, float scale, float baseYOffset,
                             const float rgb[3], float alphaScale, float backAlpha,
                             float u, float v) {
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
    const float baseY = cy + baseYOffset;
    const float a = (std::clamp)(0.98f * alphaScale, 0.0f, 1.0f);
    const float backA = (std::clamp)(backAlpha * alphaScale, 0.0f, 1.0f);
    if (backA > 0.005f) {
        const float padW = (static_cast<float>(totalCols) * 0.5f + 1.0f) * cell;
        const float backBot = baseY - 0.6f * cell;
        const float backTop = baseY + 7.6f * cell;
        PushQuadDoubleSided(mesh,
            { cx - rx * padW, backTop, cz - rz * padW, 0.02f, 0.05f, 0.03f, backA, u, v },
            { cx + rx * padW, backTop, cz + rz * padW, 0.02f, 0.05f, 0.03f, backA, u, v },
            { cx + rx * padW, backBot, cz + rz * padW, 0.02f, 0.05f, 0.03f, backA, u, v },
            { cx - rx * padW, backBot, cz - rz * padW, 0.02f, 0.05f, 0.03f, backA, u, v });
    }
    const float topR = (std::min)(1.0f, rgb[0] * 0.85f + 0.15f);
    const float topG = (std::min)(1.0f, rgb[1] * 0.85f + 0.15f);
    const float topB = (std::min)(1.0f, rgb[2] * 0.85f + 0.15f);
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
                        { cx + rx * x0, y1, cz + rz * x0, topR,          topG,          topB,          a, u, v },
                        { cx + rx * x1, y1, cz + rz * x1, topR,          topG,          topB,          a, u, v },
                        { cx + rx * x1, y0, cz + rz * x1, rgb[0] * 0.9f, rgb[1] * 0.96f, rgb[2] * 0.9f, a, u, v },
                        { cx + rx * x0, y0, cz + rz * x0, rgb[0] * 0.9f, rgb[1] * 0.96f, rgb[2] * 0.9f, a, u, v }))
                    return true;
                col = runEnd;
            }
        }
    }
    return true;
}

inline bool AppendGroupLabel(Mesh &mesh, int groupSlot, float cx, float cy, float cz,
                             float rx, float rz, float scale,
                             float alphaScale, float u, float v) {
    const float rgb[3] = { 0.22f, 1.0f, 0.34f };
    return AppendGroupLabel(mesh, groupSlot, cx, cy, cz, rx, rz, scale, 8.60f * scale, rgb, alphaScale, 0.36f, u, v);
}

// Complete styled 3D Goto Marker builder split into safe <=280-vertex passes:
//   Pass 1 (groundMesh): glow disc + outer ring + center crosshair
//   Pass 2 (skyMesh): optional light beam + arrow/chevron/pin (+ fallback silhouette)
//   Pass 3 (iconMesh): textured holographic unit sprite quad
//   Pass 4 (labelMesh): F1..F10 group badge & label
template<class Height>
inline bool BuildStyledWorldMarkerPasses(vrv::marker::Point center, vrv::marker::Point camera,
                                         int groupSlot, int routeKind, float baseAlpha,
                                         bool hasIconTexture, float animSeconds,
                                         const Style &style,
                                         float u, float v, Height height,
                                         Mesh &groundMesh, Mesh &skyMesh,
                                         IconMesh &iconMesh, Mesh &labelMesh) {
    groundMesh.vertexCount = groundMesh.indexCount = 0;
    skyMesh.vertexCount = skyMesh.indexCount = 0;
    iconMesh.vertexCount = iconMesh.indexCount = 0;
    labelMesh.vertexCount = labelMesh.indexCount = 0;
    if (!style.enabled) return false;
    if (!std::isfinite(center.x) || !std::isfinite(center.z) ||
        !std::isfinite(camera.x) || !std::isfinite(camera.z))
        return false;
    const float groundY = height(center.x, center.z);
    if (!std::isfinite(groundY)) return false;

    float rx = 1.0f, rz = 0.0f, dist = 60.0f;
    HorizontalRight({ center.x, groundY, center.z }, camera, rx, rz, dist);

    const float mult = static_cast<float>((std::clamp)(style.sizePct, 25, 300)) * 0.01f;
    const float distWeight = static_cast<float>((std::clamp)(style.distScalePct, 0, 200)) * 0.01f;
    const float adaptive = (std::clamp)(dist * 0.017f, 0.85f, 3.6f);
    // distWeight 0 -> fixed 1.15 world scale; 1 -> adaptive; >1 -> stronger high-altitude boost.
    const float distFactor = (distWeight <= 1.0f)
        ? (1.15f * (1.0f - distWeight) + adaptive * distWeight)
        : (adaptive * (1.0f + (distWeight - 1.0f) * 0.65f));
    const float scale = distFactor * mult;

    const float masterAlpha = (std::clamp)(baseAlpha * static_cast<float>((std::clamp)(style.alphaPct, 10, 100)) * 0.01f, 0.0f, 1.0f);
    if (!(masterAlpha > 0.01f)) return false;

    const float spd = static_cast<float>((std::clamp)(style.animSpeedPct, 25, 300)) * 0.01f;
    const float t = std::isfinite(animSeconds) ? animSeconds * spd : 0.0f;
    const bool doPulse = (style.animMode == 1 || style.animMode == 3 || style.animMode == 4);
    const bool doSpin  = (style.animMode == 2 || style.animMode == 3);
    const bool doWave  = (style.animMode == 4);
    const float pulseWave = doPulse ? (0.5f + 0.5f * std::sin(t * 3.2f)) : 0.5f;
    const float bobY      = doPulse ? (std::sin(t * 2.8f) * 0.45f * scale) : 0.0f;
    const float spinAng   = doSpin  ? (t * 0.95f) : 0.0f;
    const float wavePhase = doWave  ? std::fmod(std::fabs(t * 0.65f), 1.0f) : 0.0f;

    float mainRgb[3]{};
    ResolveColorRgb(style.color, routeKind, mainRgb);
    auto resolveLayerColor = [&](int overrideIdx, float out[3]) {
        if (overrideIdx <= 0) { out[0] = mainRgb[0]; out[1] = mainRgb[1]; out[2] = mainRgb[2]; }
        else ResolveColorRgb(overrideIdx, routeKind, out);
    };
    float ringRgb[3]{}, glowRgb[3]{}, beamRgb[3]{}, crossRgb[3]{}, arrowRgb[3]{}, labelRgb[3]{};
    resolveLayerColor(style.ringColor, ringRgb);
    resolveLayerColor(style.glowColor, glowRgb);
    resolveLayerColor(style.beamColor, beamRgb);
    resolveLayerColor(style.crossColor, crossRgb);
    resolveLayerColor(style.arrowColor, arrowRgb);
    resolveLayerColor(style.labelColor, labelRgb);

    const float liftMult = static_cast<float>((std::clamp)(style.groundLiftPct, 25, 300)) * 0.01f;
    const float ringWave = doWave ? (0.86f + 0.28f * wavePhase) : 1.0f;
    const float ringRadius = 4.6f * scale * static_cast<float>((std::clamp)(style.ringRadiusPct, 40, 250)) * 0.01f * ringWave;
    const float ringThick  = static_cast<float>((std::clamp)(style.ringThickPct, 40, 250)) * 0.01f;
    const float crossRad   = 4.6f * scale * static_cast<float>((std::clamp)(style.crossSizePct, 40, 250)) * 0.01f;

    if (style.glowOn) {
        const float glowBase = static_cast<float>((std::clamp)(style.glowAlphaPct, 0, 100)) * 0.01f;
        const float glowPulse = doPulse ? (0.72f + 0.50f * pulseWave) : 1.0f;
        AppendGlowDisc(groundMesh, center.x, center.z, ringRadius, glowRgb,
            glowBase * glowPulse * masterAlpha, 0.30f * liftMult, u, v, height);
    }
    if (style.ringStyle > 0) {
        const float ringAlpha = doWave ? (masterAlpha * (1.0f - 0.35f * wavePhase)) : masterAlpha;
        AppendOuterRing(groundMesh, center.x, center.z, ringRadius, style.ringStyle,
            ringThick, spinAng, ringRgb, ringAlpha, 0.34f * liftMult, u, v, height);
    }
    if (style.crossStyle > 0) {
        AppendCrosshair(groundMesh, center.x, center.z, crossRad, style.crossStyle,
            doSpin ? -spinAng * 0.6f : 0.0f, crossRgb, masterAlpha, 0.37f * liftMult, u, v, height);
    }

    if (style.beamStyle > 0) {
        const float beamBase = static_cast<float>((std::clamp)(style.beamAlphaPct, 10, 100)) * 0.01f;
        const float beamAlpha = masterAlpha * beamBase * (doPulse ? (0.78f + 0.38f * pulseWave) : 1.0f);
        const float beamH = static_cast<float>((std::clamp)(style.beamHeightPct, 40, 300)) * 0.01f;
        AppendLightBeam(skyMesh, center.x, groundY, center.z, scale, style.beamStyle, beamH, beamRgb, beamAlpha, u, v);
    }
    const float arrowScale = scale * static_cast<float>((std::clamp)(style.arrowSizePct, 40, 250)) * 0.01f;
    const float arrowLift  = static_cast<float>((std::clamp)(style.arrowLiftPct, 40, 250)) * 0.01f;
    if (style.arrowStyle > 0) {
        AppendDownArrow(skyMesh, center.x, groundY + bobY, center.z, rx, rz, arrowScale, arrowLift,
            style.arrowStyle, arrowRgb, masterAlpha, u, v);
    }

    const float iconScale = scale * static_cast<float>((std::clamp)(style.iconSizePct, 40, 250)) * 0.01f;
    const float iconLiftY = 6.40f * scale * static_cast<float>((std::clamp)(style.iconLiftPct, 40, 250)) * 0.01f + bobY;
    const float iconAlpha = static_cast<float>((std::clamp)(style.iconAlphaPct, 10, 100)) * 0.01f * masterAlpha;
    if (style.iconMode == 1 && hasIconTexture) {
        BuildUnitSpriteQuad(iconMesh, center.x, groundY, center.z, rx, rz, iconScale, iconLiftY,
            style.iconTintMode, mainRgb, iconAlpha);
    } else if (style.iconMode >= 2 || (style.iconMode == 1 && !hasIconTexture)) {
        const int shapeMode = (style.iconMode >= 2) ? style.iconMode : 2;
        AppendFallbackUnitSilhouette(skyMesh, center.x, groundY, center.z, rx, rz, iconScale, iconLiftY,
            mainRgb, iconAlpha, u, v, shapeMode);
    }

    if (style.labelOn && groupSlot >= 1 && groupSlot <= 10) {
        const float labelScale = scale * static_cast<float>((std::clamp)(style.labelSizePct, 40, 250)) * 0.01f;
        const float labelLiftMult = static_cast<float>((std::clamp)(style.labelLiftPct, 40, 250)) * 0.01f;
        const float baseAnchor = (style.iconMode > 0)
            ? (iconLiftY + 1.95f * iconScale + 0.25f * scale)
            : ((style.arrowStyle > 0) ? (4.70f * arrowScale * arrowLift + bobY) : (2.20f * scale + bobY));
        const float labelBaseY = baseAnchor * labelLiftMult;
        const float backAlpha = static_cast<float>((std::clamp)(style.labelBackPct, 0, 100)) * 0.01f;
        AppendGroupLabel(labelMesh, groupSlot, center.x, groundY, center.z, rx, rz, labelScale, labelBaseY,
            labelRgb, masterAlpha, backAlpha, u, v);
    }

    return groundMesh.vertexCount > 0 || skyMesh.vertexCount > 0 ||
           iconMesh.vertexCount > 0 || labelMesh.vertexCount > 0;
}

// Legacy 3-mesh overload preserved for existing tests/callers.
template<class Height>
inline bool BuildWorldMarkerPasses(vrv::marker::Point center, vrv::marker::Point camera,
                                   int groupSlot, float alphaScale, bool hasIconTexture,
                                   float u, float v, Height height,
                                   Mesh &groundMesh, Mesh &skyMesh, IconMesh &iconMesh,
                                   float sizeScale = 1.0f) {
    Style st{};
    st.sizePct = static_cast<int>(std::lround((std::clamp)(std::isfinite(sizeScale) ? sizeScale : 1.0f, 0.25f, 3.0f) * 100.0f));
    Mesh labelMesh;
    const bool ok = BuildStyledWorldMarkerPasses(center, camera, groupSlot, 0, alphaScale,
        hasIconTexture, 0.0f, st, u, v, height, groundMesh, skyMesh, iconMesh, labelMesh);
    // Merge labelMesh into skyMesh when space permits (preserves 3-mesh caller contract).
    if (labelMesh.vertexCount > 0 &&
        skyMesh.vertexCount + labelMesh.vertexCount <= static_cast<int>(skyMesh.vertices.size()) &&
        skyMesh.indexCount + labelMesh.indexCount <= static_cast<int>(skyMesh.indices.size())) {
        const std::uint16_t base = static_cast<std::uint16_t>(skyMesh.vertexCount);
        for (int i = 0; i < labelMesh.vertexCount; ++i)
            skyMesh.vertices[skyMesh.vertexCount++] = labelMesh.vertices[i];
        for (int i = 0; i < labelMesh.indexCount; ++i)
            skyMesh.indices[skyMesh.indexCount++] = static_cast<std::uint16_t>(base + labelMesh.indices[i]);
    }
    return ok;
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
    } else if (shape == 4) {
        // Octagon Ring ('O')
        constexpr int kSegs = 8;
        constexpr float kTwoPi = 6.283185307f;
        for (int i = 0; i < kSegs; ++i) {
            const float a0 = kTwoPi * static_cast<float>(i) / static_cast<float>(kSegs);
            const float a1 = kTwoPi * static_cast<float>(i + 1) / static_cast<float>(kSegs);
            PushThickLine2D(cx + std::cos(a0) * armPx, cy + std::sin(a0) * armPx,
                            cx + std::cos(a1) * armPx, cy + std::sin(a1) * armPx, w, out);
        }
    } else if (shape == 5) {
        // Triangle ('/\')
        const float r = armPx * 1.05f;
        const float bx = r * 0.8660254f, by = r * 0.5f;
        PushThickLine2D(cx, cy - r, cx + bx, cy + by, w, out);
        PushThickLine2D(cx + bx, cy + by, cx - bx, cy + by, w, out);
        PushThickLine2D(cx - bx, cy + by, cx, cy - r, w, out);
    } else if (shape == 6) {
        // Solid Dot (filled horizontal scanlines)
        const float r = (std::max)(1.5f, armPx * 0.65f);
        const int half = (std::max)(1, static_cast<int>(std::lround(r)));
        for (int dy = -half; dy <= half; ++dy) {
            const float span = std::sqrt((std::max)(0.0f, r * r - static_cast<float>(dy * dy)));
            out.push_back({ cx - span, cy + static_cast<float>(dy), cx + span, cy + static_cast<float>(dy) });
        }
    } else if (shape == 7) {
        // 8-ray Star ('*')
        const float d = armPx * 0.72f;
        PushThickLine2D(cx - armPx, cy, cx + armPx, cy, w, out);
        PushThickLine2D(cx, cy - armPx, cx, cy + armPx, w, out);
        PushThickLine2D(cx - d, cy - d, cx + d, cy + d, w, out);
        PushThickLine2D(cx - d, cy + d, cx + d, cy - d, w, out);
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
        if (!rt.selected && settings.unpickedPct <= 0) continue;
        const float selMult = rt.selected ? 1.0f : static_cast<float>((std::clamp)(settings.unpickedPct, 0, 100)) * 0.01f;
        const int effLineAlpha = (std::max)(10, static_cast<int>(std::lround(
            static_cast<float>((std::clamp)(settings.lineAlpha, 10, 100)) *
            static_cast<float>((std::clamp)(settings.cockpitAlpha, 10, 100)) * 0.01f)));
        float lineRgba[4]{};
        radarroutes::ResolveRgba(settings.lineColor, rt.kind, false, effLineAlpha, lineRgba);
        lineRgba[3] *= selMult;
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
        if (settings.destMark && rt.hasDest && static_cast<int>(out.size()) + 8 <= maxLines) {
            const float dx = rt.destX - centreX, dz = rt.destZ - centreZ;
            if (dx * dx + dz * dz <= clipR * clipR) {
                float markRgba[4]{};
                const int mCol = (settings.cockpitMarkColor > 0) ? settings.cockpitMarkColor : settings.markColor;
                radarroutes::ResolveRgba(mCol, rt.kind, true, settings.markAlpha, markRgba);
                markRgba[3] *= selMult;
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
                } else if (settings.markShape == 4) {
                    constexpr int kSegs = 8;
                    constexpr float kTwoPi = 6.283185307f;
                    for (int i = 0; i < kSegs; ++i) {
                        const float a0 = kTwoPi * static_cast<float>(i) / static_cast<float>(kSegs);
                        const float a1 = kTwoPi * static_cast<float>(i + 1) / static_cast<float>(kSegs);
                        pushClipped(rt.destX + std::cos(a0) * crossArm, rt.destZ + std::sin(a0) * crossArm,
                                    rt.destX + std::cos(a1) * crossArm, rt.destZ + std::sin(a1) * crossArm, markRgba);
                    }
                } else if (settings.markShape == 5) {
                    const float rr = crossArm * 1.05f;
                    const float bx = rr * 0.8660254f, bz = rr * 0.5f;
                    pushClipped(rt.destX, rt.destZ + rr, rt.destX + bx, rt.destZ - bz, markRgba);
                    pushClipped(rt.destX + bx, rt.destZ - bz, rt.destX - bx, rt.destZ - bz, markRgba);
                    pushClipped(rt.destX - bx, rt.destZ - bz, rt.destX, rt.destZ + rr, markRgba);
                } else if (settings.markShape == 6) {
                    const float d = crossArm * 0.45f;
                    pushClipped(rt.destX - d, rt.destZ, rt.destX + d, rt.destZ, markRgba);
                    pushClipped(rt.destX, rt.destZ - d, rt.destX, rt.destZ + d, markRgba);
                    pushClipped(rt.destX - d, rt.destZ - d, rt.destX + d, rt.destZ + d, markRgba);
                    pushClipped(rt.destX - d, rt.destZ + d, rt.destX + d, rt.destZ - d, markRgba);
                } else if (settings.markShape == 7) {
                    const float d = crossArm * 0.72f;
                    pushClipped(rt.destX - crossArm, rt.destZ, rt.destX + crossArm, rt.destZ, markRgba);
                    pushClipped(rt.destX, rt.destZ - crossArm, rt.destX, rt.destZ + crossArm, markRgba);
                    pushClipped(rt.destX - d, rt.destZ - d, rt.destX + d, rt.destZ + d, markRgba);
                    pushClipped(rt.destX - d, rt.destZ + d, rt.destX + d, rt.destZ - d, markRgba);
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
