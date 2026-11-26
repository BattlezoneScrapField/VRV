#pragma once
// Satellite minimap turned with the camera (T-645): in VRV's Satellite views
// the map turns so the camera's heading points up, as in AoE2 or Dawn of War
// (the 45deg view shows the square map as a diamond). Pure geometry, shared by
// the native hooks (SatelliteMinimapHost.cpp) and the tests: the engine's
// minimap point (WorldToMap), its terrain quad and the click on the map go
// through the same turn around the panel's centre, at the map's own size (the
// owner, 04.11.2026: keep the size, only turn it). A diamond corner that would
// leave the screen moves the whole map in until its tip touches the edge.
#include <cmath>

namespace vrv { namespace satmap {

// A map point kept on the map (the view frame's corners, T-676).
inline void KeepInside(float &value, float low, float high) {
    if (value < low) value = low;
    else if (value > high) value = high;
}

struct Turn {
    bool  on = false;
    float cx = 0.f, cy = 0.f; // the panel's centre, screen pixels
    float c = 1.f, s = 0.f;   // cos and sin of the camera's yaw
    float k = 1.f;            // scale: 1, the map keeps its size
    float ox = 0.f, oy = 0.f; // shift that keeps the turned map's tips on screen
    float hw = 0.f, hh = 0.f; // half the map's width and height, screen pixels
};

// yaw: the Satellite camera's heading in radians, front = (sin yaw, cos yaw)
// over world (x, z) as in SatelliteRts.h; the panel's edges in pixels. An
// unturned (north-up) or unusable input leaves the map as the engine draws it.
// screen*: the game's view in the same pixels; an empty one shifts nothing.
inline Turn Make(bool wanted, float yaw, float left, float top, float right, float bottom,
                 float screenLeft, float screenTop, float screenRight, float screenBottom) {
    Turn t;
    if (!wanted || !std::isfinite(yaw) || !std::isfinite(left) || !std::isfinite(top) ||
        !std::isfinite(right) || !std::isfinite(bottom) || right <= left || bottom <= top) return t;
    const float c = std::cos(yaw), s = std::sin(yaw);
    if (std::fabs(s) < 1e-4f && c > 0.f) return t;
    t.on = true;
    t.cx = (left + right) * 0.5f;
    t.cy = (top + bottom) * 0.5f;
    t.c = c;
    t.s = s;
    t.k = 1.f;
    t.hw = 0.5f * (right - left);
    t.hh = 0.5f * (bottom - top);
    if (std::isfinite(screenLeft) && std::isfinite(screenTop) && std::isfinite(screenRight) &&
        std::isfinite(screenBottom) && screenRight > screenLeft && screenBottom > screenTop) {
        const float w = right - left, h = bottom - top;
        const float ex = 0.5f * (w * std::fabs(c) + h * std::fabs(s));
        const float ey = 0.5f * (w * std::fabs(s) + h * std::fabs(c));
        auto inside = [](float lo, float hi, float minEdge, float maxEdge) {
            if (hi - lo >= maxEdge - minEdge) return 0.5f * ((minEdge + maxEdge) - (lo + hi));
            if (lo < minEdge) return minEdge - lo;
            if (hi > maxEdge) return maxEdge - hi;
            return 0.f;
        };
        t.ox = inside(t.cx - ex, t.cx + ex, screenLeft, screenRight);
        t.oy = inside(t.cy - ey, t.cy + ey, screenTop, screenBottom);
    }
    return t;
}

// Map y grows down and world +z is map up, so the camera's front is the map
// delta (sin yaw, -cos yaw); turning by -yaw puts it straight up.
inline void Forward(const Turn &t, float &x, float &y) {
    if (!t.on) return;
    const float dx = x - t.cx, dy = y - t.cy;
    x = t.cx + t.ox + t.k * (dx * t.c + dy * t.s);
    y = t.cy + t.oy + t.k * (-dx * t.s + dy * t.c);
}

// A screen point on the turned map back to the engine's own map point.
inline void Inverse(const Turn &t, float &x, float &y) {
    if (!t.on) return;
    const float dx = (x - t.cx - t.ox) / t.k, dy = (y - t.cy - t.oy) / t.k;
    x = t.cx + dx * t.c - dy * t.s;
    y = t.cy + dx * t.s + dy * t.c;
}

// The turned map's axis-aligned box on screen. The native map button is an
// ordinary square control, so while turned its hit box grows to this box; the
// click itself is still refused outside the diamond (Contains).
inline void Bounds(const Turn &t, float &left, float &top, float &right, float &bottom) {
    const float cx = t.cx + t.ox, cy = t.cy + t.oy;
    const float ex = t.hw * std::fabs(t.c) + t.hh * std::fabs(t.s);
    const float ey = t.hw * std::fabs(t.s) + t.hh * std::fabs(t.c);
    left = cx - ex;
    top = cy - ey;
    right = cx + ex;
    bottom = cy + ey;
}

// A screen point on the turned map itself (not in the empty box corners).
inline bool Contains(const Turn &t, float x, float y) {
    if (!t.on) return false;
    const float dx = (x - t.cx - t.ox) / t.k, dy = (y - t.cy - t.oy) / t.k;
    const float ix = dx * t.c - dy * t.s;
    const float iy = dx * t.s + dy * t.c;
    // A tip lands exactly on the edge; pixel rounding must not lose it.
    return std::fabs(ix) <= t.hw + 0.01f && std::fabs(iy) <= t.hh + 0.01f;
}

// The engine keeps minimap points on whole pixels.
inline float Whole(float v) { return std::floor(v + 0.5f); }

// The engine's terrain quad: 4 vertices, x and y floats at the start of each
// `stride`-byte vertex.
inline void TurnQuad(const Turn &t, void *vertices, int count, int stride) {
    if (!t.on || !vertices || count <= 0 || stride < 8) return;
    auto *bytes = static_cast<unsigned char *>(vertices);
    for (int i = 0; i < count; ++i) {
        float *xy = reinterpret_cast<float *>(bytes + i * stride);
        Forward(t, xy[0], xy[1]);
    }
}

// The engine's black backdrop quad (the panel plus its border) would leave
// black corners around the turned map: while turned it shrinks to the
// panel's centre and is not seen.
inline void HideQuad(const Turn &t, void *vertices, int count, int stride) {
    if (!t.on || !vertices || count <= 0 || stride < 8) return;
    auto *bytes = static_cast<unsigned char *>(vertices);
    for (int i = 0; i < count; ++i) {
        float *xy = reinterpret_cast<float *>(bytes + i * stride);
        xy[0] = t.cx + t.ox;
        xy[1] = t.cy + t.oy;
    }
}

// T-997: guard Satellite minimap dragging against stuck ICButton capture
// (released LMB outside the window / Alt+Tab / empty-corner click in the
// expanded diamond AABB). Only a press that began inside the drawn map while
// LMB is physically held in the foreground window may drag the minimap.
struct MapDragState {
    bool active = false;
    bool prevButtonDown = false;
    void Reset() { active = false; prevButtonDown = false; }
};

inline bool UpdateMapDrag(MapDragState &s, bool buttonDown, bool physicalLmbDown, bool foreground, bool turned, bool inDiamond) {
    if (!physicalLmbDown || !foreground) {
        s.active = false;
        s.prevButtonDown = false;
        return false;
    }
    if (!buttonDown) {
        s.active = false;
        s.prevButtonDown = false;
        return false;
    }
    if (!s.prevButtonDown) {
        s.prevButtonDown = true;
        s.active = !turned || inDiamond;
    }
    return s.active && (!turned || inDiamond);
}

} } // namespace vrv::satmap
