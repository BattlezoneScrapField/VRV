#pragma once
// Actual engine route thinning for the Satellite path overlay (T-618).
// Pure C++17: the engine AiPath is read in the host, this header only keeps
// the polyline math testable without the game.

#include "SatelliteRts.h"

namespace vrv { namespace satrts {

// The overlay stores one short polyline per queued node. The engine already
// simplifies its route; thinning keeps the ribbon mesh bounded on long paths.
inline constexpr int kOverlayRoutePoints = 12;

struct RouteSamples {
    int count = 0;
    Vec3 points[kOverlayRoutePoints] = {};
};

// Converts an AiPath's interleaved XZ pairs into terrain overlay points. The
// path is thinned evenly when it has more points than the overlay can carry
// and always ends exactly on the requested goal. Returns 0 for unusable input.
inline int ThinRoute(const float *xz, int pointCount, const Vec3 &goal, RouteSamples &out) {
    out.count = 0;
    if (!xz || pointCount < 2 || !std::isfinite(goal.x) || !std::isfinite(goal.y) || !std::isfinite(goal.z))
        return 0;
    const int stride = pointCount > kOverlayRoutePoints
        ? (pointCount + kOverlayRoutePoints - 2) / (kOverlayRoutePoints - 1)
        : 1;
    for (int i = 0; i < pointCount && out.count < kOverlayRoutePoints - 1; i += stride) {
        const float x = xz[i * 2];
        const float z = xz[i * 2 + 1];
        if (!std::isfinite(x) || !std::isfinite(z)) continue;
        if (out.count > 0) {
            const float dx = out.points[out.count - 1].x - x;
            const float dz = out.points[out.count - 1].z - z;
            if (dx * dx + dz * dz < 0.0625f) continue; // < 0.25 m
        }
        out.points[out.count++] = { x, 0.0f, z };
    }
    if (out.count == 0) return 0;
    Vec3 &last = out.points[out.count - 1];
    const float dx = last.x - goal.x;
    const float dz = last.z - goal.z;
    if (dx * dx + dz * dz >= 0.0625f) {
        if (out.count < kOverlayRoutePoints) {
            out.points[out.count++] = { goal.x, goal.y, goal.z };
        } else {
            last = { goal.x, goal.y, goal.z };
        }
    } else {
        last = { goal.x, goal.y, goal.z };
    }
    return out.count;
}

} } // namespace vrv::satrts
