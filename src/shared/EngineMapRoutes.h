#pragma once
// Native Map Radar route overlay for Public BZCC 2.0.185:
// Wraps the Map Radar pass call at RVA 0x1a8e54 (`e8 60 ed ff ff` -> `call 0x1a7bb9`).
// After the engine draws Map Radar terrain and blips, projects active visible
// unit routes through WorldToMap (RVA 0x1a91c1) and draws white dashed polylines
// plus bright green '+' destination markers through DrawClippedLine2D (RVA 0x280574)
// using the Map Radar's clip rect at *(image + 0x48d88c).
// Purely visual presentation: never mutates simulation state.
#include <windows.h>
#include <cstdint>
#include <cstring>
#include <vector>
#include "EngineMessages.h"
#include "GotoMarker.h"

namespace vrv { namespace maproutes {

constexpr DWORD kCallSiteRva     = 0x1a8e54;
constexpr DWORD kOriginalDrawRva = 0x1a7bb9;
constexpr DWORD kWorldToMapRva   = 0x1a91c1;
constexpr DWORD kMapScaleYRva    = 0x828104;
constexpr DWORD kDrawLine2DRva   = 0x280574;
constexpr DWORD kClipStructRva   = 0x48d88c;

// Default pure white & bright green (ARGB).
constexpr std::uint32_t kRouteWhite = 0xFFFFFFFFu;
constexpr std::uint32_t kDestGreen  = 0xFF20FF20u;

inline void WorldToMap(const unsigned char *image, float x, float z, float outXY[2]) {
    const void *fn = image + kWorldToMapRva;
    const float y = 0.0f;
    __asm {
        push z
        push y
        push x
        mov ecx, outXY
        call fn
        add esp, 12
    }
}

inline void DrawClippedLine2D(const unsigned char *image, void *clip,
                              std::uint32_t color,
                              float x1, float y1, float x2, float y2) {
    const void *fn = image + kDrawLine2DRva;
    __asm {
        movss xmm2, x2
        movss xmm3, y2
        push y1
        push x1
        push color
        mov ecx, clip
        call fn
        add esp, 12
    }
}

class Adapter {
    using OrigFn = void (__cdecl *)();
    inline static Adapter *active_ = nullptr;
    unsigned char *image_ = nullptr;
    unsigned char *site_  = nullptr;
    unsigned char  saved_[5]{};
    unsigned char  patch_[5]{};

    static void __cdecl Draw() {
        Adapter *self = active_;
        if (!self || !self->image_) return;
        const auto orig = reinterpret_cast<OrigFn>(self->image_ + kOriginalDrawRva);
        orig();

        if (!radarroutes::HasRoutes()) return;

        // P1-B02: Cache radarroutes::Settings by atomic SettingsVersion() to avoid
        // acquiring radarroutes::Mutex() on every Map Radar render frame.
        static thread_local radarroutes::Settings set{};
        static thread_local std::uint64_t cachedReadSetVer = 0;
        const std::uint64_t liveSetVer = radarroutes::SettingsVersion();
        if (liveSetVer != cachedReadSetVer) {
            radarroutes::CopySettings(set);
            cachedReadSetVer = liveSetVer;
        }
        if (!set.mapOn || set.showMode == 0) return;

        void *clip = *reinterpret_cast<void *const *>(self->image_ + kClipStructRva);
        if (!clip || reinterpret_cast<std::uintptr_t>(clip) < 0x10000u) return;

        static thread_local radarroutes::Snapshot snap;

        static thread_local std::vector<gotomarker::Line2D> rawSegs;
        static thread_local std::vector<gotomarker::Line2D> thickSegs;
        static thread_local std::vector<gotomarker::Line2D> marks;

        // P1-08: O(1) versioned radar projection cache. Checks atomic snapshot
        // & settings versions + 2 WorldToMap projection probes instead of
        // FNV-1a hashing every route point on every render frame!
        struct CachedLine { std::uint32_t col; float x1, y1, x2, y2; };
        static thread_local std::vector<CachedLine> cachedLines;
        static thread_local std::uint64_t cachedSnapVer = 0;
        static thread_local std::uint64_t cachedSetVer  = 0;
        static thread_local float cachedProbe0[2]{};
        static thread_local float cachedProbe1[2]{};
        static thread_local bool hasCache = false;

        float probe0[2]{}, probe1[2]{};
        WorldToMap(self->image_, 0.0f, 0.0f, probe0);
        WorldToMap(self->image_, 256.0f, 256.0f, probe1);
        const std::uint64_t snapVer = radarroutes::SnapshotVersion();
        const std::uint64_t setVer  = radarroutes::SettingsVersion();
        const bool sameKey = hasCache &&
            snapVer == cachedSnapVer && setVer == cachedSetVer &&
            std::memcmp(probe0, cachedProbe0, sizeof(probe0)) == 0 &&
            std::memcmp(probe1, cachedProbe1, sizeof(probe1)) == 0;

        if (!sameKey) {
            radarroutes::Copy(snap);
            if (snap.count <= 0) {
                cachedLines.clear();
                cachedSnapVer = snapVer;
                cachedSetVer  = setVer;
                std::memcpy(cachedProbe0, probe0, sizeof(probe0));
                std::memcpy(cachedProbe1, probe1, sizeof(probe1));
                hasCache = true;
                return;
            }
            cachedLines.clear();
            const float dashPx = static_cast<float>((std::clamp)(set.mapDash, 2, 24));
            const float gapPx  = static_cast<float>((std::clamp)(set.mapGap, 1, 20));
            const float markPx = static_cast<float>((std::clamp)(set.mapMarkPx, 2, 14));
            const int lineW    = (std::clamp)(set.mapWidth, 1, 5);
            const int markW    = (std::clamp)(set.mapMarkWidth, 1, 4);

            float px[radarroutes::kMaxPoints]{};
            float py[radarroutes::kMaxPoints]{};
            for (int r = 0; r < snap.count; ++r) {
                const auto &rt = snap.routes[r];
                if (!rt.selected && set.unpickedPct <= 0) continue;
                const float selMult = rt.selected ? 1.0f : static_cast<float>((std::clamp)(set.unpickedPct, 0, 100)) * 0.01f;
                const int n = rt.count > radarroutes::kMaxPoints ? radarroutes::kMaxPoints : rt.count;
                for (int i = 0; i < n; ++i) {
                    float xy[2]{};
                    WorldToMap(self->image_, rt.x[i], rt.z[i], xy);
                    px[i] = xy[0];
                    py[i] = xy[1];
                }
                if (n >= 2) {
                    rawSegs.clear();
                    thickSegs.clear();
                    gotomarker::BuildStyledPolyline2D(px, py, n, set.lineStyle, dashPx, gapPx, rawSegs);
                    float lineRgba[4]{};
                    radarroutes::ResolveRgba(set.lineColor, rt.kind, false, set.lineAlpha, lineRgba);
                    lineRgba[3] *= selMult;
                    const std::uint32_t col = radarroutes::PackArgb(lineRgba);
                    for (const auto &seg : rawSegs) {
                        gotomarker::PushThickLine2D(seg.x1, seg.y1, seg.x2, seg.y2, lineW, thickSegs);
                    }
                    for (const auto &seg : thickSegs) {
                        cachedLines.push_back({ col, seg.x1, seg.y1, seg.x2, seg.y2 });
                    }
                }
                if (set.destMark && rt.hasDest) {
                    float dxy[2]{};
                    WorldToMap(self->image_, rt.destX, rt.destZ, dxy);
                    marks.clear();
                    gotomarker::BuildMarker2D(dxy[0], dxy[1], markPx, set.markShape, markW, marks);
                    float markRgba[4]{};
                    radarroutes::ResolveRgba(set.markColor, rt.kind, true, set.markAlpha, markRgba);
                    markRgba[3] *= selMult;
                    const std::uint32_t col = radarroutes::PackArgb(markRgba);
                    for (const auto &bar : marks) {
                        cachedLines.push_back({ col, bar.x1, bar.y1, bar.x2, bar.y2 });
                    }
                }
            }
            cachedSnapVer = snapVer;
            cachedSetVer  = setVer;
            std::memcpy(cachedProbe0, probe0, sizeof(probe0));
            std::memcpy(cachedProbe1, probe1, sizeof(probe1));
            hasCache = true;
        }
        for (const auto &ln : cachedLines) {
            DrawClippedLine2D(self->image_, clip, ln.col, ln.x1, ln.y1, ln.x2, ln.y2);
        }
    }

public:
    Adapter() = default;
    Adapter(const Adapter &) = delete;
    Adapter &operator=(const Adapter &) = delete;
    ~Adapter() { Remove(); }

    bool Installed() const { return site_ != nullptr; }

    bool Install(HMODULE module = GetModuleHandleW(nullptr)) {
        if (site_) return messages::Readable(site_, 5) && !std::memcmp(site_, patch_, 5);
        if (active_ && active_ != this) return false;
        unsigned char *image = messages::VerifiedImage(module);
        if (!image) return false;

        // WorldToMap (0x1a91c1) may already carry satmap's 5-byte E9 jump wrapper
        // (installed right before us in DllBase.cpp); verify the unpatched body
        // starting at +5 (`movss xmm1, [image+0x828104]`) in both cases.
        static const unsigned char kExpectedCall[5]     = { 0xe8, 0x60, 0xed, 0xff, 0xff };
        static const unsigned char kExpectedWorldToMap[5] = { 0x55, 0x8b, 0xec, 0x51, 0x51 };
        static const unsigned char kExpectedDrawLine[6] = { 0x55, 0x8b, 0xec, 0x83, 0xec, 0x0c };
        unsigned char expectedWorldBody[8] = { 0xf3, 0x0f, 0x10, 0x0d, 0, 0, 0, 0 };
        const auto scaleY = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image + kMapScaleYRva));
        std::memcpy(expectedWorldBody + 4, &scaleY, 4);
        const bool worldToMapOk = messages::Readable(image + kWorldToMapRva, 13) &&
            (std::memcmp(image + kWorldToMapRva, kExpectedWorldToMap, 5) == 0 ||
             image[kWorldToMapRva] == 0xe9) &&
            std::memcmp(image + kWorldToMapRva + 5, expectedWorldBody, 8) == 0;
        if (!messages::Readable(image + kCallSiteRva, 5) ||
            std::memcmp(image + kCallSiteRva, kExpectedCall, 5) != 0 ||
            !worldToMapOk ||
            !messages::Readable(image + kDrawLine2DRva, 6) ||
            std::memcmp(image + kDrawLine2DRva, kExpectedDrawLine, 6) != 0 ||
            !messages::Readable(image + kClipStructRva, 4)) {
            return false;
        }

        HMODULE owner = nullptr;
        if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
                                reinterpret_cast<LPCWSTR>(&Draw), &owner)) {
            return false;
        }

        unsigned char *site = image + kCallSiteRva;
        std::memcpy(saved_, site, 5);
        patch_[0] = 0xe8;
        const auto rel = static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(&Draw) - reinterpret_cast<std::uintptr_t>(site + 5));
        std::memcpy(patch_ + 1, &rel, 4);

        DWORD oldProt = 0;
        if (!VirtualProtect(site, 5, PAGE_EXECUTE_READWRITE, &oldProt)) return false;
        image_ = image;
        site_ = site;
        active_ = this;
        std::memcpy(site, patch_, 5);
        const bool flushed = FlushInstructionCache(GetCurrentProcess(), site, 5) != FALSE;
        DWORD ignored = 0;
        const bool restored = VirtualProtect(site, 5, oldProt, &ignored) != FALSE;
        if (!flushed || !restored) {
            Remove();
            return false;
        }
        return true;
    }

    bool Remove() {
        if (!site_) return true;
        if (!messages::Readable(site_, 5) || std::memcmp(site_, patch_, 5) != 0) return false;
        DWORD oldProt = 0;
        if (!VirtualProtect(site_, 5, PAGE_EXECUTE_READWRITE, &oldProt)) return false;
        std::memcpy(site_, saved_, 5);
        const bool flushed = FlushInstructionCache(GetCurrentProcess(), site_, 5) != FALSE;
        DWORD ignored = 0;
        const bool restored = VirtualProtect(site_, 5, oldProt, &ignored) != FALSE;
        if (!flushed || !restored) return false;
        active_ = nullptr;
        image_ = nullptr;
        site_ = nullptr;
        return true;
    }
};

inline Adapter adapter;

} } // namespace vrv::maproutes
