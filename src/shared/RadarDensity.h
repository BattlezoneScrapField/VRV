#pragma once
// The cockpit terrain grid's density, shared by the settings pages and the
// native adapter: a percent of the stock grid, drawn at these five stops.
#include <cmath>
namespace vrv {
inline constexpr int kRadarDensityStops[] = {25, 50, 100, 200, 400};
inline constexpr int kDensityStopCount = 5;
inline constexpr int kRadarDensityStock = 100;
// The stop a percent names: the nearest one, 100% for a missing density.
inline int RadarDensityStop(int percent) {
    if(percent <= 0) return kRadarDensityStock;
    int best = kRadarDensityStock;
    float distance = 1e9f;
    for(int stop : kRadarDensityStops) {
        const float d = std::fabs(static_cast<float>(percent - stop));
        if(d < distance) { distance = d; best = stop; }
    }
    return best;
}
}
