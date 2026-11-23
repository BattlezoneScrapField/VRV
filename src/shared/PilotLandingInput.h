#pragma once
#include <cmath>
#include <cstddef>

namespace vrv { namespace pilotlanding {

// T-968: descend with W or D held and, on touchdown, the pilot stands still
// until the key is released and pressed again. Native ClearThrust zeroes the
// walk controls on the mode switch and the input path does not rebuild them
// while the key is still down. The physical W/S/A/D bytes below are the same
// ones the engine reads each frame, so mirroring a held byte into an idle walk
// control immediately before Person::Sim restores movement without ever
// starting motion on its own or overriding a live analog value.
constexpr unsigned long kRvaThrottleUp   = 0x8062e8; // W
constexpr unsigned long kRvaThrottleDown = 0x8062e9; // S
constexpr unsigned long kRvaStrafeRight  = 0x8062ea; // D
constexpr unsigned long kRvaStrafeLeft   = 0x8062eb; // A
constexpr std::size_t kOffThrottle = 0x71c;
constexpr std::size_t kOffStrafe   = 0x718;
constexpr float kIdleEpsilon = 0.01f;

struct Repair {
    bool throttle = false;
    bool strafe = false;
};

// Pure core of the fix: `image` is the engine image, `object` a Person.
// Returns which controls were restored. A zero key byte never writes, and a
// non-idle float is left alone so native analog steering still wins.
inline Repair RepairHeldMovement(unsigned char* image, unsigned char* object) {
    Repair out;
    if(!image || !object) return out;
    float& throttle = *reinterpret_cast<float*>(object + kOffThrottle);
    float& strafe   = *reinterpret_cast<float*>(object + kOffStrafe);
    if(!std::isfinite(throttle) || !std::isfinite(strafe)) return out;
    if(std::fabs(throttle) <= kIdleEpsilon) {
        const bool up = image[kRvaThrottleUp] != 0, down = image[kRvaThrottleDown] != 0;
        if(up != down) { throttle = up ? 1.0f : -1.0f; out.throttle = true; }
    }
    if(std::fabs(strafe) <= kIdleEpsilon) {
        const bool right = image[kRvaStrafeRight] != 0, left = image[kRvaStrafeLeft] != 0;
        if(right != left) { strafe = right ? 1.0f : -1.0f; out.strafe = true; }
    }
    return out;
}

} }
