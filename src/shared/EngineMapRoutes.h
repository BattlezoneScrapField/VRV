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
constexpr DWORD kDrawLine2DRva   = 0x280574;
constexpr DWORD kClipStructRva   = 0x48d88c;

// Pure white & pure bright green (R==B so identical in both ARGB and ABGR).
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

        radarroutes::Snapshot snap{};
        radarroutes::Copy(snap);
        if (snap.count <= 0) return;

        void *clip = *reinterpret_cast<void *const *>(self->image_ + kClipStructRva);
        if (!clip || reinterpret_cast<std::uintptr_t>(clip) < 0x10000u) return;

        static thread_local std::vector<gotomarker::Line2D> dashes;
        static thread_local std::vector<gotomarker::Line2D> crosses;
        dashes.clear();
        crosses.clear();

        float px[radarroutes::kMaxPoints]{};
        float py[radarroutes::kMaxPoints]{};
        for (int r = 0; r < snap.count; ++r) {
            const auto &rt = snap.routes[r];
            const int n = rt.count > radarroutes::kMaxPoints ? radarroutes::kMaxPoints : rt.count;
            for (int i = 0; i < n; ++i) {
                float xy[2]{};
                WorldToMap(self->image_, rt.x[i], rt.z[i], xy);
                px[i] = xy[0];
                py[i] = xy[1];
            }
            if (n >= 2) {
                gotomarker::BuildDashedPolyline2D(px, py, n, 6.0f, 4.5f, dashes);
            }
            if (rt.hasDest) {
                float dxy[2]{};
                WorldToMap(self->image_, rt.destX, rt.destZ, dxy);
                gotomarker::BuildPlusCross2D(dxy[0], dxy[1], 4.5f, crosses);
            }
        }

        for (const auto &seg : dashes) {
            DrawClippedLine2D(self->image_, clip, kRouteWhite, seg.x1, seg.y1, seg.x2, seg.y2);
            // Secondary 1px offset gives crisp visibility on high-DPI HUD scales.
            const float dx = seg.x2 - seg.x1, dy = seg.y2 - seg.y1;
            const bool moreHoriz = (dx < 0 ? -dx : dx) >= (dy < 0 ? -dy : dy);
            const float ox = moreHoriz ? 0.0f : 1.0f;
            const float oy = moreHoriz ? 1.0f : 0.0f;
            DrawClippedLine2D(self->image_, clip, kRouteWhite,
                              seg.x1 + ox, seg.y1 + oy, seg.x2 + ox, seg.y2 + oy);
        }
        for (const auto &bar : crosses) {
            DrawClippedLine2D(self->image_, clip, kDestGreen, bar.x1, bar.y1, bar.x2, bar.y2);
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

        static const unsigned char kExpectedCall[5]     = { 0xe8, 0x60, 0xed, 0xff, 0xff };
        static const unsigned char kExpectedWorldToMap[5] = { 0x55, 0x8b, 0xec, 0x51, 0x51 };
        static const unsigned char kExpectedDrawLine[6] = { 0x55, 0x8b, 0xec, 0x83, 0xec, 0x0c };
        if (!messages::Readable(image + kCallSiteRva, 5) ||
            std::memcmp(image + kCallSiteRva, kExpectedCall, 5) != 0 ||
            !messages::Readable(image + kWorldToMapRva, 5) ||
            std::memcmp(image + kWorldToMapRva, kExpectedWorldToMap, 5) != 0 ||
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
