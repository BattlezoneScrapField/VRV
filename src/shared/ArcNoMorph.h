#pragma once

#include <cstring>
#include <unordered_map>

namespace vrv {
namespace arcnomorph {

// BZCC AiCmds values mirrored as plain constants so unit tests compile without
// pulling the game SDK headers.
static constexpr int kCmdNone              = 0;
static constexpr int kCmdStop              = 2;
static constexpr int kCmdGo                = 3;
static constexpr int kCmdAttack            = 4;
static constexpr int kCmdFollow            = 5;
static constexpr int kCmdDefend            = 17;
static constexpr int kCmdHunt              = 21;
static constexpr int kCmdMorphSetDeployed  = 47;
static constexpr int kCmdMorphSetUndeploy  = 48;
static constexpr int kCmdMorphUnlock       = 49;

inline bool StartsWithInsensitive(const char *str, const char *prefix) {
    if (!str || !prefix) return false;
    while (*prefix) {
        char a = *str++;
        char b = *prefix++;
        if (!a) return false;
        if (a >= 'A' && a <= 'Z') a = static_cast<char>(a - 'A' + 'a');
        if (b >= 'A' && b <= 'Z') b = static_cast<char>(b - 'A' + 'a');
        if (a != b) return false;
    }
    return true;
}

inline bool EqualsInsensitive(const char *a, const char *b) {
    if (!a || !b) return false;
    while (*a && *b) {
        char ca = *a++, cb = *b++;
        if (ca >= 'A' && ca <= 'Z') ca = static_cast<char>(ca - 'A' + 'a');
        if (cb >= 'A' && cb <= 'Z') cb = static_cast<char>(cb - 'A' + 'a');
        if (ca != cb) return false;
    }
    return *a == '\0' && *b == '\0';
}

// Matches stock BZCC & VSR Arc Cannon weapon ODFs and classLabels:
//   garc_c, garc_a, garcvsr_c, garcvsr_a, garccpu_c, arccannon, etc.
inline bool IsArcWeaponOdf(const char *odf) {
    if (!odf || !odf[0]) return false;
    return StartsWithInsensitive(odf, "garc") ||
           EqualsInsensitive(odf, "arccannon") ||
           StartsWithInsensitive(odf, "aparc");
}

struct PendingOrder {
    int   cmd      = 0;
    int   who      = 0;
    float x        = 0.0f;
    float y        = 0.0f;
    float z        = 0.0f;
    int   priority = 0;
    bool  active   = false;
};

enum Action {
    ActionNone = 0,
    ActionForceUnmorph = 1,
    ActionResumeOrder = 2,
    ActionUnlock = 3,
};

inline bool IsResumableCommand(int cmd) {
    return cmd == kCmdAttack || cmd == kCmdGo || cmd == kCmdFollow ||
           cmd == kCmdDefend || cmd == kCmdHunt;
}

// Per-mission runtime tracker (not serialized: lock state is re-applied safely
// after load or spawn without touching save-file layouts).
class Tracker {
    struct Entry {
        bool         locked = false;
        PendingOrder pending{};
    };
    std::unordered_map<int, Entry> entries_;

public:
    void Reset() { entries_.clear(); }

    void Forget(int handle) { entries_.erase(handle); }

    template<class Pred>
    void Prune(Pred isAlive) {
        for (auto it = entries_.begin(); it != entries_.end(); ) {
            if (!isAlive(it->first)) it = entries_.erase(it);
            else ++it;
        }
    }

    Action Step(int handle, bool isMorphTank, bool isPlayer, bool hasArc,
                bool isDeployed, bool isDeploying,
                int currentCmd, int currentWho,
                float cmdX, float cmdY, float cmdZ,
                int orderPriority, PendingOrder &outResume) {
        outResume = PendingOrder{};
        if (handle == 0 || !isMorphTank || isPlayer) {
            entries_.erase(handle);
            return ActionNone;
        }
        auto it = entries_.find(handle);
        if (!hasArc) {
            if (it != entries_.end() && it->second.locked) {
                entries_.erase(it);
                return ActionUnlock;
            }
            return ActionNone;
        }

        Entry &st = (it != entries_.end()) ? it->second : entries_[handle];
        if (currentCmd == kCmdMorphSetUndeploy) {
            // Unmorph lock order is still running; keep any saved order.
            return ActionNone;
        }

        if (st.pending.active) {
            if (currentCmd == kCmdNone || currentCmd == kCmdStop) {
                if (!isDeployed && !isDeploying) {
                    outResume = st.pending;
                    st.pending = PendingOrder{};
                    st.locked = true;
                    return ActionResumeOrder;
                }
            } else if (currentCmd != kCmdMorphSetDeployed && currentCmd != kCmdMorphUnlock) {
                // Player or higher-level AI already gave a fresh command.
                st.pending = PendingOrder{};
            }
        }

        const bool needsLock = !st.locked || isDeployed || isDeploying ||
            currentCmd == kCmdMorphSetDeployed || currentCmd == kCmdMorphUnlock;
        if (needsLock) {
            if (!st.pending.active && IsResumableCommand(currentCmd)) {
                st.pending.cmd      = currentCmd;
                st.pending.who      = currentWho;
                st.pending.x        = cmdX;
                st.pending.y        = cmdY;
                st.pending.z        = cmdZ;
                st.pending.priority = orderPriority;
                st.pending.active   = true;
            }
            st.locked = true;
            return ActionForceUnmorph;
        }
        return ActionNone;
    }
};

} // namespace arcnomorph
} // namespace vrv
