// T-955: the mortar ladder's range/elevation arithmetic.
#include "MortarBallistics.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
using vrv::mortarladder::Elevation;

static int checks = 0;
static void Check(bool ok, const char* text) {
    ++checks;
    if(!ok) { std::printf("FAIL: %s\n", text); std::exit(1); }
}

int main() {
    using namespace vrv::mortarladder;
    Check(kRows == 13, "BZ1 uses thirteen pitch rows");
    Check(RowPitchDegrees(kHorizonRow) == 0, "the middle row marks the horizon");
    Check(RowPitchDegrees(0) == -30 && RowPitchDegrees(kRows - 1) == 30, "pitch extent is -30 to +30 degrees");
    for(int row = 1; row < kRows; ++row)
        Check(RowPitchDegrees(row) - RowPitchDegrees(row - 1) == 5, "the scale has no gap around the centre");
    const float gravity = 12.5f, speed = 50.0f;
    // A stock mortar's low arc lands at the range its elevation predicts.
    for(float range = 20.0f; range <= 200.0f; range += 20.0f) {
        float angle = 0.0f;
        Check(Elevation(speed, gravity, range, angle), "rung within the mortar's reach");
        const float flown = speed * speed * std::sin(2.0f * angle) / gravity;
        Check(std::fabs(flown - range) < 0.01f, "low arc reproduces its range");
        Check(angle > 0.0f && angle <= 0.7853985f, "low arc stays at or below 45 degrees");
    }
    float angle = 0.0f;
    // 50 m/s at BZ2's 12.5 m/s^2 reaches exactly 200 m; the next step is out.
    Check(!Elevation(speed, gravity, 220.0f, angle), "a range beyond the reach is refused");
    Check(!Elevation(0.0f, gravity, 100.0f, angle), "zero speed is refused");
    Check(!Elevation(-50.0f, gravity, 100.0f, angle), "negative speed is refused");
    Check(!Elevation(speed, 0.0f, 100.0f, angle), "zero gravity is refused");
    Check(!Elevation(speed, gravity, 0.0f, angle), "zero range is refused");
    Check(!Elevation(speed, gravity, -20.0f, angle), "negative range is refused");
    Check(!Elevation(std::nanf(""), gravity, 100.0f, angle), "nan speed is refused");
    Check(!Elevation(speed, gravity, std::nanf(""), angle), "nan range is refused");
    std::printf("PASS: %d mortar ladder ballistics checks\n", checks);
    return 0;
}
