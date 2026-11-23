#include "PilotLandingInput.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

using namespace vrv::pilotlanding;

static int checks = 0;
static void Check(bool ok, const char* text) {
    ++checks;
    if(!ok) { printf("FAIL: %s\n", text); exit(1); }
}

int main() {
    // The engine image has W/S/D/A bytes; the Person has walk floats at +0x71c/+0x718.
    std::vector<unsigned char> image(kRvaStrafeLeft + 1, 0);
    std::vector<unsigned char> person(kOffThrottle + sizeof(float), 0);
    auto* throttle = reinterpret_cast<float*>(person.data() + kOffThrottle);
    auto* strafe = reinterpret_cast<float*>(person.data() + kOffStrafe);

    // 1. No key held: standing still stays still.
    Repair r = RepairHeldMovement(image.data(), person.data());
    Check(!r.throttle && !r.strafe && *throttle == 0.0f && *strafe == 0.0f,
          "no held key never starts pilot motion");

    // 2. Held W with cleared throttle restores forward walk at the Sim boundary.
    image[kRvaThrottleUp] = 1;
    r = RepairHeldMovement(image.data(), person.data());
    Check(r.throttle && *throttle == 1.0f, "held W restores cleared forward walk");
    Check(!r.strafe && *strafe == 0.0f, "held W does not fabricate strafe");

    // 3. Held D with cleared strafe restores right strafe; existing throttle survives.
    image[kRvaThrottleUp] = 0;
    image[kRvaStrafeRight] = 1;
    *throttle = -0.5f;
    r = RepairHeldMovement(image.data(), person.data());
    Check(r.strafe && *strafe == 1.0f, "held D restores cleared strafe");
    Check(!r.throttle && *throttle == -0.5f, "live analog throttle is left untouched");

    // 4. Held S and A restore reverse and left.
    *throttle = 0.0f; *strafe = 0.0f;
    image[kRvaStrafeRight] = 0;
    image[kRvaThrottleDown] = 1; image[kRvaStrafeLeft] = 1;
    r = RepairHeldMovement(image.data(), person.data());
    Check(r.throttle && *throttle == -1.0f, "held S restores reverse walk");
    Check(r.strafe && *strafe == -1.0f, "held A restores left strafe");

    // 5. Diagonal W+D restores both axes together.
    *throttle = 0.0f; *strafe = 0.0f;
    image[kRvaThrottleDown] = 0; image[kRvaStrafeLeft] = 0;
    image[kRvaThrottleUp] = 1; image[kRvaStrafeRight] = 1;
    r = RepairHeldMovement(image.data(), person.data());
    Check(r.throttle && r.strafe && *throttle == 1.0f && *strafe == 1.0f,
          "held W+D restores both walk axes");

    // 6. Opposing keys cancel, as the native input path does.
    *throttle = 0.0f; *strafe = 0.0f;
    image[kRvaThrottleUp] = 1; image[kRvaThrottleDown] = 1;
    image[kRvaStrafeRight] = 1; image[kRvaStrafeLeft] = 1;
    r = RepairHeldMovement(image.data(), person.data());
    Check(!r.throttle && !r.strafe && *throttle == 0.0f && *strafe == 0.0f,
          "opposing held keys cancel and start no motion");

    // 7. Null inputs are harmless.
    r = RepairHeldMovement(nullptr, person.data());
    Check(!r.throttle && !r.strafe, "null image is harmless");
    r = RepairHeldMovement(image.data(), nullptr);
    Check(!r.throttle && !r.strafe, "null person is harmless");

    // 8. A non-finite control is left to the engine rather than overwritten.
    *throttle = NAN; *strafe = 0.0f;
    r = RepairHeldMovement(image.data(), person.data());
    Check(!r.throttle && !r.strafe, "non-finite control is not repaired");

    printf("PASS: %d pilot landing held-WASD checks.\n", checks);
    return 0;
}
