#pragma once

#include <cmath>

namespace vrv { namespace trackedturret {

struct Aim {
    const void* craft=nullptr;
    float time=0, x=0, z=1;
    float direction[3]{};
    bool hasDirection=false;
#ifdef VRV_TEST_HOOKS
    float inputX=0,inputY=0;
#endif

    void Update(const void* owner, float now, float headingX, float headingZ) {
        if(craft!=owner || now<time || now-time>.5f) {
            *this={};
            craft=owner;
            x=headingX;
            z=headingZ;
        }
        time=now;
    }

    const float* Direction(const void* owner) const {
        return hasDirection && craft==owner ? direction : nullptr;
    }
};

// The tracked turret advances its own yaw and pitch from native input. Use
// the entry heading as its world reference so chassis steering isn't added
// to that input. Each local prediction world keeps its own reference.
inline Aim aim[3];
inline bool cockpitCameraReady=false;

} }
