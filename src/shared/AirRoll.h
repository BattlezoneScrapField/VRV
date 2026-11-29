#pragma once

#include <algorithm>
#include <cmath>

namespace vrv::airroll {

enum class Input { Idle, Left, Right, Level };

// The public engine uses bits 0..4 in the last byte of turn input.
constexpr unsigned char PackTurnInput(unsigned char native, bool jet, unsigned char roll)
{
    return static_cast<unsigned char>((native & 0x1fu) | (jet ? 0x20u : 0u) | ((roll & 3u) << 6));
}

constexpr unsigned char ReadTurnInput(unsigned char wire) { return wire >> 5; }

struct Settings {
    int rate = 200;
    int acceleration = 900;
    int bank = 55;
    bool continuous = false;
    bool levelOnRelease = true;
    bool enabled = true;
    bool progressive = true;
    int startHeight = 8;
    int rampHeight = 15;
    int responseMs = 140;
};

constexpr float RadiansPerDegree = 0.01745329252f;
constexpr float MinimumCushion = 2.0f;

inline float RollAuthority(float hullY, float floorY, float cushion, const Settings &settings)
{
    if(!settings.enabled || !std::isfinite(hullY) || !std::isfinite(floorY) ||
        !std::isfinite(cushion) || cushion < 0.0f || cushion > 50.0f)
        return 0.0f;

    const float rise = hullY - floorY - (std::max)(MinimumCushion, cushion);
    const float start = static_cast<float>(std::clamp(settings.startHeight, 2, 30));
    if(rise <= start) return 0.0f;
    if(!settings.progressive) return 1.0f;

    const float ramp = static_cast<float>(std::clamp(settings.rampHeight, 2, 50));
    const float x = std::clamp((rise - start) / ramp, 0.0f, 1.0f);
    return x * x * (3.0f - 2.0f * x);
}

inline float StepOmegaZ(float omegaZ, float rightY, float upY, float seconds,
    Input input, const Settings &settings, float authority = 1.0f)
{
    if(!settings.enabled || input == Input::Idle || !(authority > 0.0f) || !std::isfinite(omegaZ) ||
        !std::isfinite(seconds) || seconds <= 0.0f)
        return omegaZ;
    if(input == Input::Level && !settings.levelOnRelease)
        return omegaZ;

    const float dt = (std::min)(seconds, 0.2f);
    const float strength = (std::min)(authority, 1.0f);
    const float cap = std::clamp(settings.rate, 30, 360) * RadiansPerDegree * strength;
    const float accel = std::clamp(settings.acceleration, 90, 1800) * RadiansPerDegree * strength;
    const float response = std::clamp(settings.responseMs, 40, 320) * 0.001f;
    const float direction = input == Input::Left ? 1.0f : input == Input::Right ? -1.0f : 0.0f;
    float wanted = direction * cap;
    if(!settings.continuous || input == Input::Level)
    {
        if(!std::isfinite(rightY) || !std::isfinite(upY) ||
            rightY*rightY + upY*upY < 0.01f)
            return omegaZ;
        const float bank = std::atan2(rightY, upY);
        const float target = direction * std::clamp(settings.bank, 15, 85) * RadiansPerDegree * strength;
        const float error = std::remainder(target - bank, 6.28318530718f);
        // Ease toward both the rate limit and the target bank. The bank loop's
        // gain is chosen to damp motion as the hull approaches the target.
        wanted = cap * std::tanh(error / (4.0f * response * cap));
    }
    // Native omega is the negative angular velocity in the craft's local axes.
    const float change = accel * dt;
    const float follow = -std::expm1(-dt / response);
    return omegaZ + std::clamp((-wanted - omegaZ) * follow, -change, change);
}

} // namespace vrv::airroll
