#pragma once
// Pure 5-minute safe-idle tracker for combat craft and mobile turrets.
// If a friendly combat unit or turret sits idle in safety (stationary, no
// nearby enemy, no combat damage) for >= 300 seconds, triggers Defend so
// forgotten units automatically rejoin base/pool defense.
#include <cmath>
#include <unordered_map>
#include <vector>

namespace vrv { namespace idledefend {

inline constexpr int kIdleSeconds = 300;        // 5 minutes
inline constexpr int kRetrySeconds = 30;        // Retry cadence if Defend had no post
inline constexpr float kSafeRadius = 220.0f;    // No enemy within 220 m
inline constexpr float kStillRadius = 14.0f;    // Stationary within 14 m

struct Entry {
    float anchorX = 0.0f;
    float anchorZ = 0.0f;
    float lastShot = 0.0f;
    int idleSinceTurn = 0;
    int nextRetryTurn = 0;
    int seenStamp = 0;
};

class Tracker {
    std::unordered_map<int, Entry> entries_;
    int stamp_ = 0;

public:
    void Clear() {
        entries_.clear();
        stamp_ = 0;
    }

    void BeginSweep() { ++stamp_; }

    // Observes one candidate unit. Returns true once it has remained idle in
    // safety for >= kIdleSeconds and is past its retry backoff.
    bool Observe(int handle, float x, float z, float shotTime, bool idleEligible, bool safe, int nowTurn, int tps) {
        if(handle <= 0 || tps <= 0) return false;
        if(!idleEligible || !safe) {
            entries_.erase(handle);
            return false;
        }
        auto it = entries_.find(handle);
        if(it == entries_.end()) {
            Entry e;
            e.anchorX = x;
            e.anchorZ = z;
            e.lastShot = shotTime;
            e.idleSinceTurn = nowTurn;
            e.nextRetryTurn = 0;
            e.seenStamp = stamp_;
            entries_.emplace(handle, e);
            return false;
        }
        Entry &e = it->second;
        e.seenStamp = stamp_;
        const float dx = x - e.anchorX;
        const float dz = z - e.anchorZ;
        if((dx * dx + dz * dz) > (kStillRadius * kStillRadius) || shotTime > e.lastShot + 0.01f) {
            e.anchorX = x;
            e.anchorZ = z;
            e.lastShot = shotTime;
            e.idleSinceTurn = nowTurn;
            e.nextRetryTurn = 0;
            return false;
        }
        if(nowTurn - e.idleSinceTurn < kIdleSeconds * tps) return false;
        if(nowTurn < e.nextRetryTurn) return false;
        e.nextRetryTurn = nowTurn + kRetrySeconds * tps;
        return true;
    }

    void ResetUnit(int handle, int nowTurn, int retrySeconds, int tps) {
        auto it = entries_.find(handle);
        if(it != entries_.end()) {
            it->second.idleSinceTurn = nowTurn;
            it->second.nextRetryTurn = nowTurn + retrySeconds * tps;
        }
    }

    void EndSweep() {
        for(auto it = entries_.begin(); it != entries_.end(); ) {
            if(it->second.seenStamp != stamp_) it = entries_.erase(it);
            else ++it;
        }
    }
};

} } // namespace vrv::idledefend
