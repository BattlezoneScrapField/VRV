#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>
#include "SatelliteRts.h"

namespace vrv { namespace formation {

using satrts::Vec3;
enum Shape { Grid, Staggered, Line, Column, Wedge };
enum Setting { ShapeSetting, Spacing, Columns, Slope, Search, Footprint, Facing, SettingCount };
struct SettingRange { const char* key; int minimum, maximum, initial; };
inline constexpr SettingRange settings[SettingCount] = {
    {"formation.shape", Grid, Wedge, Staggered},
    {"formation.spacing", 8, 40, 16},
    {"formation.columns", 0, 16, 0},
    {"formation.slope", 10, 50, 30},
    {"formation.search", 8, 96, 48},
    {"formation.footprint", 2, 10, 4},
    {"formation.facing", 0, 1, 0},
};
inline constexpr int kNetTag = 10;
inline constexpr int kMaxUnits = 255;
inline constexpr float kArrivalRadius = 4.0f;
enum Order { Move, AttackMove, ForcedMove, ContextAttack };

using Settings = std::array<int, SettingCount>;
struct Bounds { float minX, maxX, minZ, maxZ; };
struct Member { int unit; Vec3 from; };
struct Slot { int unit; Vec3 destination; };

inline float DistanceSq(Vec3 a, Vec3 b) {
    const float dx = a.x - b.x, dz = a.z - b.z;
    return dx * dx + dz * dz;
}

template<class Floor, class Reachable>
std::vector<Slot> Plan(std::vector<Member> members, Vec3 goal, const Settings& cfg,
                      Bounds bounds, Floor floor, Reachable reachable) {
    if(members.empty()) return {};
    Vec3 center{};
    for(const auto& m : members) {
        center.x += m.from.x;
        center.z += m.from.z;
    }
    const int count = static_cast<int>(members.size());
    float fx = goal.x - center.x / count, fz = goal.z - center.z / count;
    const float travel = std::hypot(fx, fz);
    if(cfg[Facing] == 0 && travel > 0.01f) { fx /= travel; fz /= travel; }
    else { fx = 0; fz = 1; }

    const float spacing = static_cast<float>(cfg[Spacing]);
    const float sample = static_cast<float>(cfg[Footprint]);
    const float grade = std::tan(cfg[Slope] * 0.01745329252f);
    const int shape = cfg[ShapeSetting];
    int columns = cfg[Columns] ? cfg[Columns] : static_cast<int>(std::ceil(std::sqrt(count * 1.4f)));
    if(shape == Line) columns = count;
    if(shape == Column) columns = 1;
    columns = (std::min)(columns, count);
    const auto point = [&](float right, float forward) {
        return Vec3{goal.x + fz * right + fx * forward, 0, goal.z - fx * right + fz * forward};
    };
    std::vector<Vec3> desired;
    for(int row = 0, first = 0; first < count; ++row) {
        const int width = (std::min)(count - first, shape == Wedge ? (std::min)(columns, 1 + 2 * row) : columns);
        for(int i = 0; i < width; ++i) {
            const float stagger = shape == Staggered && width > 1 ? (row % 2 ? 0.25f : -0.25f) : 0.0f;
            desired.push_back(point((i - (width - 1) * 0.5f + stagger) * spacing, -row * spacing));
        }
        first += width;
    }
    const float depth = ((desired.back().x - goal.x) * fx + (desired.back().z - goal.z) * fz) * 0.5f;
    for(auto& p : desired) { p.x -= fx * depth; p.z -= fz * depth; }

    const auto placeable = [&](Vec3& p) {
        if(p.x - sample < bounds.minX || p.x + sample > bounds.maxX ||
           p.z - sample < bounds.minZ || p.z + sample > bounds.maxZ) return false;
        p.y = floor(p.x, p.z);
        if(!std::isfinite(p.y)) return false;
        for(int z = -1; z <= 1; ++z) for(int x = -1; x <= 1; ++x) {
            if(x == 0 && z == 0) continue;
            const float y = floor(p.x + x * sample, p.z + z * sample);
            if(!std::isfinite(y) || std::abs(y - p.y) > grade * sample * (x && z ? 1.41421356f : 1.0f))
                return false;
        }
        return true;
    };
    // Keep places at least one spacing cell apart when a blocked slot slides.
    const float separationSq = spacing * spacing * 0.81f;
    std::vector<Slot> result;
    result.reserve(members.size());
    std::vector<size_t> repair;
    const auto assign = [&](Vec3 p, int& routeChecks) {
        if(!placeable(p)) return false;
        for(const auto& slot : result) if(DistanceSq(slot.destination, p) < separationSq) return false;
        // Reserve a nearby unit for each seat. Stable sequence-number order
        // at the boundary gives identical ties on every network peer.
        std::stable_sort(members.begin(), members.end(), [&](const Member& a, const Member& b) {
            return DistanceSq(a.from, p) < DistanceSq(b.from, p);
        });
        const auto end = members.begin() + (std::min)(members.size(), size_t{4});
        const auto member = std::find_if(members.begin(), end, [&](const Member& m) {
            ++routeChecks;
            return reachable(m.from, p, grade);
        });
        if(member == end) return false;
        result.push_back({member->unit, p});
        members.erase(member);
        return true;
    };
    for(size_t i = 0; i < desired.size(); ++i) {
        int routeChecks = 0;
        if(!assign(desired[i], routeChecks)) repair.push_back(i);
    }

    struct Offset { int x, z; };
    const float step = (std::max)(3.0f, spacing * 0.5f);
    const int search = static_cast<int>(std::ceil(cfg[Search] / step));
    std::vector<Offset> offsets;
    for(int z = -search; z <= search; ++z) for(int x = -search; x <= search; ++x) {
        if((x || z) && (x*x + z*z)*step*step <= cfg[Search]*cfg[Search]) offsets.push_back({x,z});
    }
    std::stable_sort(offsets.begin(), offsets.end(), [](Offset a, Offset b) {
        return a.x*a.x + a.z*a.z < b.x*b.x + b.z*b.z;
    });
    for(size_t i : repair) {
        int routeChecks = 0;
        for(Offset offset : offsets) {
            Vec3 p = desired[i];
            p.x += (fz * offset.x + fx * offset.z) * step;
            p.z += (-fx * offset.x + fz * offset.z) * step;
            if(assign(p, routeChecks) || routeChecks >= 16) break;
        }
    }
    return result;
}
}}
