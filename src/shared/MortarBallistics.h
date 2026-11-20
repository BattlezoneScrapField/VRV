#pragma once
// T-955 (SRC-835): a mortar round's low launch elevation for a range. The
// arithmetic lives here, apart from the HUD, so the fixture can execute it
// without the game and the ladder and the test share one definition.
#include <cmath>

namespace vrv { namespace mortarladder {

// Battlezone 1's Reticle::Submit projects this scale from the horizon.
inline constexpr int kMinimumPitch = -30;
inline constexpr int kPitchStep = 5;
inline constexpr int kHorizonRow = -kMinimumPitch / kPitchStep;
inline constexpr int kRows = 2 * kHorizonRow + 1;
inline constexpr int RowPitchDegrees(int row) { return kMinimumPitch + row * kPitchStep; }

// Level ground: range = v^2 * sin(2a) / g. The engine keeps a mortar's aim
// below 45 degrees (gmortar AllowAimHigh = false), so only the low root is
// usable. False when the round cannot reach that far with this speed.
inline bool Elevation(float speed, float gravity, float range, float& radians) {
    if(!(speed > 0.0f) || !(gravity > 0.0f) || !(range > 0.0f) ||
       !std::isfinite(speed) || !std::isfinite(gravity) || !std::isfinite(range)) return false;
    const float sine = gravity * range / (speed * speed);
    if(!(sine > 0.0f) || sine > 1.0f) return false;
    radians = 0.5f * std::asin(sine);
    return std::isfinite(radians);
}

} }
