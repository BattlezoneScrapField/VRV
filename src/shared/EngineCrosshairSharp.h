#pragma once
#include "EngineEvents.h"
#include "Crosshair.h"
#pragma push_macro("RGB")
#undef RGB
#include <d3d11.h>
#pragma pop_macro("RGB")
#include <cmath>
#include <cstdint>
#include <cstring>

namespace vrv { namespace crosshairsharp {
// Public BZCC 2.0.185 (x86): enforce pixel-sharp nearest-neighbor rendering
// (D3D11_FILTER_MIN_MAG_MIP_POINT, CLAMP, MaxLOD=0) on cockpit reticles, the
// active mouse cursor, the MapRadar terrain bitmap (*(image + 0x4aa0d4)),
// pixel-art radar/HUD sprites (colorize, bzone, blnkspot, sight, plus IFace
// colorize_x* sheets) and all engine UI font atlases, and snap 2D sharp sprite
// screen quads to exact integer pixels.
// Native FlushStates (0x2c2440) hardcodes MIN_MAG_MIP_LINEAR (0x15) or
// ANISOTROPIC (0x55) with MaxLOD=FLT_MAX, and Sprite::Draw2D (0x28182f)
// projects 3D aim and radar blips to fractional coordinates before VB writes.
constexpr DWORD SetMaterialStateRva = 0x2c8bb0;
constexpr DWORD FlushStatesExitRva = 0x2c2cc1;
constexpr DWORD SpriteDrawSnapRva = 0x281b2a;

constexpr DWORD DeviceRva = 0x5fc070;
constexpr DWORD ContextRva = 0x5fc040;
constexpr DWORD CurCursorRva = 0x6b4a2c;
constexpr DWORD SpriteCountRva = 0xa8b2ecc;
constexpr DWORD SpriteTabRva = 0xa8b5ed0;
constexpr DWORD SpriteNamesRva = 0xa8c9ed0;
constexpr DWORD SamplerCacheRva = 0xa8db5f0;
constexpr DWORD FontTree0Rva = 0xa861870;
constexpr DWORD FontTree1Rva = 0xa861868;
constexpr DWORD LoadbarFontRva = 0x4aa0b8;
constexpr DWORD MapRadarBmpRva = 0x4aa0d4;
constexpr DWORD BitmapTreeRootRva = 0x4786b8;
constexpr DWORD BitmapTreeCountRva = 0x4786bc;

constexpr int kMaxSprites = 1024;
constexpr int kMaxSharpBmps = 128;
constexpr int kMaxTreeWalkNodes = 128;
constexpr size_t kSpriteStride = 48;
constexpr size_t kSpriteNameStride = 64;
constexpr size_t kCursorBitmapOffset = 0x20;
constexpr size_t kMatTexCountOffset = 0x23;
constexpr size_t kMatBitmap0Offset = 0x24;
constexpr size_t kMatSrvSlotOffset = 0xa8;
constexpr size_t kFontNodeBytes = 0x14;
constexpr size_t kFontObjectOffset = 0x118;
constexpr size_t kFontBitmapOffset = 0x2d20;
constexpr size_t kBitmapNodeBytes = 0x14;

// BZCC CRC32 (0x04C11DB7, lowercase, no extension) for IFace colorize*.dds sheets.
constexpr unsigned kColorizeBitmapHashes[] = {
    0x3C42534Au, // colorize
    0x344EA037u, // colorize_x1_5
    0x21E23ED5u, // colorize_x2_0
    0x362755BEu, // colorize_x2_5
    0x203A9252u, // colorize_x3_0
    0x37FFF939u, // colorize_x3_5
    0x2531D5C7u, // colorize_x4_0
    0x32F4BEACu, // colorize_x4_5
    0x24E97940u  // colorize_x5_0
};

constexpr unsigned char SetMaterialStateBytes[] = {
    0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x10
};
constexpr unsigned char FlushStatesExitBytes[] = {
    0x8b, 0x8c, 0x24, 0xac, 0x01, 0x00, 0x00
};
constexpr unsigned char SpriteDrawSnapBytes[] = {
    0xf3, 0x0f, 0x10, 0x4d, 0xe4, 0x8b, 0xcb
};

inline char LowerAscii(char c) {
    return (c >= 'A' && c <= 'Z') ? static_cast<char>(c - 'A' + 'a') : c;
}

inline bool MatchesBaseName(const char* name, size_t maxLen, const char* target) {
    if(!name || !maxLen || !name[0] || !target) return false;
    size_t i = 0;
    while(target[i] && i < maxLen && LowerAscii(name[i]) == target[i]) ++i;
    return !target[i] && (i == maxLen || name[i] == '\0' || name[i] == '.');
}

inline bool IsReticleName(const char* name, size_t maxLen = kSpriteNameStride) {
    if(!name || !maxLen || !name[0]) return false;
    for(int r = 0; r < crosshair::kRETICLE_COUNT; ++r) {
        if(MatchesBaseName(name, maxLen, crosshair::kRETICLES[r])) return true;
    }
    return false;
}

inline bool IsHudSharpSpriteName(const char* name, size_t maxLen = kSpriteNameStride) {
    if(!name || !maxLen || !name[0]) return false;
    // Match colorize, colorize.tga, colorize.dds, and colorize_x* scale variants.
    const char* colorize = "colorize";
    size_t i = 0;
    while(colorize[i] && i < maxLen && LowerAscii(name[i]) == colorize[i]) ++i;
    if(!colorize[i] && (i == maxLen || name[i] == '\0' || name[i] == '.' ||
                        (name[i] == '_' && i + 1 < maxLen && LowerAscii(name[i + 1]) == 'x'))) {
        return true;
    }
    return MatchesBaseName(name, maxLen, "bzone") ||
           MatchesBaseName(name, maxLen, "blnkspot") ||
           MatchesBaseName(name, maxLen, "sight");
}

inline bool IsSharpSpriteName(const char* name, size_t maxLen = kSpriteNameStride) {
    return IsReticleName(name, maxLen) || IsHudSharpSpriteName(name, maxLen);
}

inline void SnapSpan(float& a, float& b) {
    if(!std::isfinite(a) || !std::isfinite(b)) return;
    const float span = b - a;
    const float snappedA = std::floor(a + 0.5f);
    float snappedSpan = std::floor(span + 0.5f);
    if(span > 0.0f && snappedSpan < 1.0f) snappedSpan = 1.0f;
    else if(span < 0.0f && snappedSpan > -1.0f) snappedSpan = -1.0f;
    a = snappedA;
    b = snappedA + snappedSpan;
}

class Adapter {
    engine185::EventHook flushExit_, spriteSnap_;
    unsigned char* image_ = nullptr;
    unsigned char* setMatEntry_ = nullptr;
    unsigned char* setMatCode_ = nullptr;
    unsigned char setMatSaved_[sizeof(SetMaterialStateBytes)] = {};
    unsigned char setMatPatch_[sizeof(SetMaterialStateBytes)] = {};
    bool active_ = false;
    bool pointBound_ = false;
    ID3D11Device* pointDevice_ = nullptr;
    ID3D11SamplerState* pointSampler_ = nullptr;
    int cachedProbeIdx_ = -1;
    int cachedSpriteLoopCount_ = 0;
    bool isSharpSprite_[kMaxSprites] = {};
    inline static Adapter* owner_ = nullptr;
    // Fast-path asm state (accessed directly by SetMaterialThunk & FlushStatesExit fastGate
    // without FXSAVE/FXRSTOR or VirtualQuery on the 99.9% world-draw path).
    inline static unsigned char hudSharpEnabled_ = 1;
    inline static unsigned char wantPoint_ = 0;
    inline static unsigned char flushGate_ = 0;
    inline static unsigned char* setMatTrampoline_ = nullptr;
    inline static const int* spriteCountPtr_ = nullptr;
    inline static const int* bitmapTreeCountPtr_ = nullptr;
    inline static const void* const* fontTree0Ptr_ = nullptr;
    inline static const void* const* fontTree1Ptr_ = nullptr;
    inline static const void* const* probeBmpPtr_ = nullptr;
    inline static const void* probeBmpVal_ = nullptr;
    inline static const void* const* probeFontBmpPtr_ = nullptr;
    inline static const void* probeFontBmpVal_ = nullptr;
    inline static const unsigned char* const* curCursorPtr_ = nullptr;
    inline static const void* const* mapRadarBmpPtr_ = nullptr;
    inline static int cachedCount_ = -1;
    inline static int cachedBitmapCount_ = -1;
    inline static const void* cachedTree0Val_ = nullptr;
    inline static const void* cachedTree1Val_ = nullptr;
    inline static const void* sharpBmps_[kMaxSharpBmps] = {};
    inline static int sharpBmpCount_ = 0;
    // P1-B02: 256-bit (32-byte) bloom bitmask keyed by (ptr >> 4) & 0xFF so
    // SetMaterialThunk rejects >90% of 3D world materials in 4 x86 instructions
    // with zero false negatives before touching sharpBmps_[].
    inline static std::uint32_t sharpBloom_[8] = {};

    void ReleasePointSampler() {
        if(pointSampler_) {
            pointSampler_->Release();
            pointSampler_ = nullptr;
        }
        pointDevice_ = nullptr;
    }

    void ResetCache() {
        cachedCount_ = -1;
        cachedBitmapCount_ = -1;
        cachedTree0Val_ = nullptr;
        cachedTree1Val_ = nullptr;
        cachedProbeIdx_ = -1;
        cachedSpriteLoopCount_ = 0;
        probeBmpPtr_ = nullptr;
        probeBmpVal_ = nullptr;
        probeFontBmpPtr_ = nullptr;
        probeFontBmpVal_ = nullptr;
        sharpBmpCount_ = 0;
        std::memset(sharpBmps_, 0, sizeof(sharpBmps_));
        std::memset(sharpBloom_, 0, sizeof(sharpBloom_));
        std::memset(isSharpSprite_, 0, sizeof(isSharpSprite_));
    }

    static void AddSharpBmp(const void* bmp) {
        if(!bmp) return;
        for(int k = 0; k < sharpBmpCount_; ++k) {
            if(sharpBmps_[k] == bmp) return;
        }
        if(sharpBmpCount_ < kMaxSharpBmps) {
            sharpBmps_[sharpBmpCount_++] = bmp;
            const auto bit = (reinterpret_cast<std::uintptr_t>(bmp) >> 4) & 0xFFu;
            sharpBloom_[bit >> 5] |= (1u << (bit & 31u));
        }
    }

    void CollectFontTree(DWORD treeRva) {
        if(!image_) return;
        const auto* root = *reinterpret_cast<const unsigned char* const*>(image_ + treeRva);
        if(reinterpret_cast<std::uintptr_t>(root) < 0x10000u) return;
        const unsigned char* stack[kMaxTreeWalkNodes];
        int sp = 0, steps = 0;
        stack[sp++] = root;
        while(sp > 0 && steps < kMaxTreeWalkNodes) {
            const unsigned char* node = stack[--sp];
            ++steps;
            if(reinterpret_cast<std::uintptr_t>(node) < 0x10000u || !messages::Readable(node, kFontNodeBytes)) continue;
            const auto value = *reinterpret_cast<const std::uintptr_t*>(node + 4);
            if(value >= 0x10000u) {
                const auto* font = reinterpret_cast<const unsigned char*>(value) + kFontObjectOffset;
                if(messages::Readable(font + kFontBitmapOffset, sizeof(void*))) {
                    const void* const* slot = reinterpret_cast<const void* const*>(font + kFontBitmapOffset);
                    const void* bmp = *slot;
                    if(bmp) {
                        if(!probeFontBmpPtr_) {
                            probeFontBmpPtr_ = slot;
                            probeFontBmpVal_ = bmp;
                        }
                        AddSharpBmp(bmp);
                    }
                }
            }
            const auto* left = *reinterpret_cast<const unsigned char* const*>(node + 8);
            const auto* right = *reinterpret_cast<const unsigned char* const*>(node + 0xc);
            if(sp < kMaxTreeWalkNodes && reinterpret_cast<std::uintptr_t>(left) >= 0x10000u) stack[sp++] = left;
            if(sp < kMaxTreeWalkNodes && reinterpret_cast<std::uintptr_t>(right) >= 0x10000u) stack[sp++] = right;
        }
    }

    void CollectLoadbarFont() {
        if(!image_) return;
        const auto* font = *reinterpret_cast<const unsigned char* const*>(image_ + LoadbarFontRva);
        if(reinterpret_cast<std::uintptr_t>(font) < 0x10000u) return;
        if(!messages::Readable(font + kFontBitmapOffset, sizeof(void*))) return;
        AddSharpBmp(*reinterpret_cast<const void* const*>(font + kFontBitmapOffset));
    }

    const void* LookupBitmapByHash(unsigned hash) const {
        if(!image_) return nullptr;
        const auto* node = *reinterpret_cast<const unsigned char* const*>(image_ + BitmapTreeRootRva);
        for(int depth = 0; depth < kMaxTreeWalkNodes; ++depth) {
            if(reinterpret_cast<std::uintptr_t>(node) < 0x10000u || !messages::Readable(node, kBitmapNodeBytes)) return nullptr;
            const unsigned key = *reinterpret_cast<const unsigned*>(node);
            if(key == hash) return *reinterpret_cast<const void* const*>(node + 4);
            node = *reinterpret_cast<const unsigned char* const*>(node + (hash > key ? 0xc : 8));
        }
        return nullptr;
    }

    void CollectColorizeBitmaps() {
        for(unsigned hash : kColorizeBitmapHashes) {
            AddSharpBmp(LookupBitmapByHash(hash));
        }
    }

    void RefreshSharpCache() {
        if(!image_) return;
        const int rawCount = *reinterpret_cast<const int*>(image_ + SpriteCountRva);
        const int count = (rawCount > 0 && rawCount <= kMaxSprites) ? rawCount : 0;
        const int bmpCount = *reinterpret_cast<const int*>(image_ + BitmapTreeCountRva);
        const void* tree0 = *reinterpret_cast<const void* const*>(image_ + FontTree0Rva);
        const void* tree1 = *reinterpret_cast<const void* const*>(image_ + FontTree1Rva);
        if(rawCount == cachedCount_ && bmpCount == cachedBitmapCount_ &&
           tree0 == cachedTree0Val_ && tree1 == cachedTree1Val_) {
            const bool spriteOk = (cachedProbeIdx_ < 0) ||
                (cachedProbeIdx_ < count && probeBmpPtr_ && *probeBmpPtr_ == probeBmpVal_);
            const bool fontOk = (!probeFontBmpPtr_) || (*probeFontBmpPtr_ == probeFontBmpVal_);
            if(spriteOk && fontOk) return;
        }
        ResetCache();
        const bool hudSharp = hudSharpEnabled_ != 0;
        for(int i = 0; i < count; ++i) {
            const char* name = reinterpret_cast<const char*>(
                image_ + SpriteNamesRva + static_cast<size_t>(i) * kSpriteNameStride);
            const bool sharp = IsReticleName(name, kSpriteNameStride) ||
                (hudSharp && IsHudSharpSpriteName(name, kSpriteNameStride));
            if(!sharp) continue;
            isSharpSprite_[i] = true;
            const void* const* slot = reinterpret_cast<const void* const*>(
                image_ + SpriteTabRva + static_cast<size_t>(i) * kSpriteStride);
            const void* bmp = *slot;
            if(!bmp) continue;
            if(cachedProbeIdx_ < 0) {
                cachedProbeIdx_ = i;
                probeBmpPtr_ = slot;
                probeBmpVal_ = bmp;
            }
            AddSharpBmp(bmp);
        }
        if(hudSharp) {
            CollectColorizeBitmaps();
            CollectFontTree(FontTree0Rva);
            CollectFontTree(FontTree1Rva);
            CollectLoadbarFont();
        }
        cachedSpriteLoopCount_ = count;
        cachedBitmapCount_ = bmpCount;
        cachedTree0Val_ = tree0;
        cachedTree1Val_ = tree1;
        cachedCount_ = rawCount;
    }

    bool IsSharpBitmap(const void* bmp) {
        if(!bmp || !image_) return false;
        const auto* cur = *reinterpret_cast<const unsigned char* const*>(image_ + CurCursorRva);
        if(reinterpret_cast<std::uintptr_t>(cur) >= 0x10000u) {
            const void* cursorBmp = *reinterpret_cast<const void* const*>(cur + kCursorBitmapOffset);
            if(cursorBmp && bmp == cursorBmp) return true;
        }
        if(hudSharpEnabled_) {
            const void* mapRadarBmp = *reinterpret_cast<const void* const*>(image_ + MapRadarBmpRva);
            if(mapRadarBmp && bmp == mapRadarBmp) return true;
        }
        RefreshSharpCache();
        for(int i = 0; i < sharpBmpCount_; ++i) {
            if(sharpBmps_[i] == bmp) return true;
        }
        return false;
    }

    ID3D11SamplerState* EnsurePointSampler() {
        if(!image_) return nullptr;
        auto* device = *reinterpret_cast<ID3D11Device* const*>(image_ + DeviceRva);
        if(!device) return nullptr;
        if(pointSampler_ && pointDevice_ == device) return pointSampler_;
        ReleasePointSampler();
        D3D11_SAMPLER_DESC desc = {};
        desc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
        desc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
        desc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
        desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
        desc.MipLODBias = 0.0f;
        desc.MaxAnisotropy = 1;
        desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
        desc.MinLOD = 0.0f;
        desc.MaxLOD = 0.0f;
        ID3D11SamplerState* created = nullptr;
        if(FAILED(device->CreateSamplerState(&desc, &created)) || !created) return nullptr;
        pointSampler_ = created;
        pointDevice_ = device;
        return pointSampler_;
    }

    void RestoreCachedSampler0() {
        if(!pointBound_ || !image_) { pointBound_ = false; flushGate_ = wantPoint_; return; }
        auto* context = *reinterpret_cast<ID3D11DeviceContext* const*>(image_ + ContextRva);
        if(context) {
            auto* cached = *reinterpret_cast<ID3D11SamplerState* const*>(image_ + SamplerCacheRva);
            context->PSSetSamplers(0, 1, &cached);
        }
        pointBound_ = false;
        flushGate_ = wantPoint_;
    }

    static void __cdecl OnSetMaterialStateSlow(const engine185::Registers* r) {
        auto* self = owner_;
        if(!self || !self->active_) { wantPoint_ = 0; return; }
        bool want = false;
        const auto* item = reinterpret_cast<const unsigned char*>(r->ecx);
        if(reinterpret_cast<std::uintptr_t>(item) >= 0x10000u) {
            if(item[kMatTexCountOffset] != 0 && *reinterpret_cast<const int*>(item + kMatSrvSlotOffset) != 0) {
                const void* bmp = *reinterpret_cast<const void* const*>(item + kMatBitmap0Offset);
                if(bmp) want = self->IsSharpBitmap(bmp);
            }
        }
        wantPoint_ = want ? 1 : 0;
        if(want) flushGate_ = 1;
    }

    // Fast-filter on SetMaterialState (0x2c8bb0): 99.9% of world draws execute
    // integer pointer checks and jump straight to the original prologue with
    // zero FXSAVE/FXRSTOR and zero VirtualQuery syscalls.
    static void SetMaterialThunk();

    static void __cdecl OnFlushStatesExit(const engine185::Registers*) {
        auto* self = owner_;
        if(!self || !self->active_ || !self->image_) { flushGate_ = 0; return; }
        const bool want = wantPoint_ != 0;
        wantPoint_ = 0;
        if(!want && !self->pointBound_) { flushGate_ = 0; return; }
        auto* context = *reinterpret_cast<ID3D11DeviceContext* const*>(self->image_ + ContextRva);
        if(!context) { flushGate_ = self->pointBound_ ? 1 : 0; return; }
        if(want) {
            if(ID3D11SamplerState* point = self->EnsurePointSampler()) {
                context->PSSetSamplers(0, 1, &point);
                self->pointBound_ = true;
                flushGate_ = 1;
            } else {
                flushGate_ = self->pointBound_ ? 1 : 0;
            }
        } else {
            self->RestoreCachedSampler0();
        }
    }

    static void __cdecl OnSpriteDrawSnap(const engine185::Registers* r) {
        auto* self = owner_;
        if(!self || !self->active_ || !self->image_) return;
        const auto tabBase = reinterpret_cast<std::uintptr_t>(self->image_ + SpriteTabRva);
        if(r->esi < tabBase) return;
        const auto delta = r->esi - tabBase;
        if(delta % kSpriteStride != 0) return;
        const auto rawIdx = delta / kSpriteStride;
        if(rawIdx >= static_cast<std::uintptr_t>(kMaxSprites)) return;
        const int idx = static_cast<int>(rawIdx);
        self->RefreshSharpCache();
        if(idx >= self->cachedSpriteLoopCount_ || !self->isSharpSprite_[idx]) return;
        auto* coords = reinterpret_cast<float*>(r->ebp - 0x24);
        // Sprite::Draw2D frame layout: [ebp-0x24]=y1, [ebp-0x20]=x1, [ebp-0x1c]=y0, [ebp-0x18]=x0.
        SnapSpan(coords[3], coords[1]);
        SnapSpan(coords[2], coords[0]);
    }

    bool InstallSetMaterial(unsigned char* image) {
        auto* entry = image + SetMaterialStateRva;
        constexpr size_t sz = sizeof(SetMaterialStateBytes);
        if(setMatEntry_) {
            return setMatEntry_ == entry && messages::Readable(setMatEntry_, sz) &&
                !std::memcmp(setMatEntry_, setMatPatch_, sz);
        }
        MEMORY_BASIC_INFORMATION region = {};
        if(!VirtualQuery(entry, &region, sizeof(region)) ||
           !(region.Protect & (PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY))) {
            return false;
        }
        HMODULE owner = nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
                               reinterpret_cast<LPCWSTR>(&SetMaterialThunk), &owner)) {
            return false;
        }
        auto* code = static_cast<unsigned char*>(VirtualAlloc(nullptr, 64, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
        if(!code) return false;
        std::memcpy(code, SetMaterialStateBytes, sz);
        messages::Jump(code + sz, entry + sz);
        DWORD old = 0;
        if(!VirtualProtect(code, 64, PAGE_EXECUTE_READ, &old) ||
           !FlushInstructionCache(GetCurrentProcess(), code, 64)) {
            VirtualFree(code, 0, MEM_RELEASE);
            return false;
        }
        unsigned char patch[sz];
        std::memset(patch, 0x90, sz);
        patch[0] = 0xe9;
        const auto delta = static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(&SetMaterialThunk) - reinterpret_cast<std::uintptr_t>(entry + 5));
        std::memcpy(patch + 1, &delta, 4);
        if(!VirtualProtect(entry, sz, PAGE_EXECUTE_READWRITE, &old)) {
            VirtualFree(code, 0, MEM_RELEASE);
            return false;
        }
        setMatEntry_ = entry;
        setMatCode_ = code;
        setMatTrampoline_ = code;
        std::memcpy(setMatSaved_, SetMaterialStateBytes, sz);
        std::memcpy(setMatPatch_, patch, sz);
        std::memcpy(setMatEntry_, setMatPatch_, sz);
        const bool flushed = FlushInstructionCache(GetCurrentProcess(), setMatEntry_, sz) != FALSE;
        DWORD ignored = 0;
        const bool restored = VirtualProtect(setMatEntry_, sz, old, &ignored) != FALSE;
        if(!flushed || !restored) {
            RemoveSetMaterial();
            return false;
        }
        return true;
    }

    bool RemoveSetMaterial() {
        if(!setMatEntry_) return true;
        constexpr size_t sz = sizeof(SetMaterialStateBytes);
        if(!messages::Readable(setMatEntry_, sz) || std::memcmp(setMatEntry_, setMatPatch_, sz)) return false;
        DWORD old = 0;
        if(!VirtualProtect(setMatEntry_, sz, PAGE_EXECUTE_READWRITE, &old)) return false;
        std::memcpy(setMatEntry_, setMatSaved_, sz);
        const bool flushed = FlushInstructionCache(GetCurrentProcess(), setMatEntry_, sz) != FALSE;
        DWORD ignored = 0;
        const bool restored = VirtualProtect(setMatEntry_, sz, old, &ignored) != FALSE;
        VirtualFree(setMatCode_, 0, MEM_RELEASE);
        setMatEntry_ = nullptr;
        setMatCode_ = nullptr;
        setMatTrampoline_ = nullptr;
        return flushed && restored;
    }

public:
    void InvalidateCache() {
        cachedCount_ = -1;
    }

    void SetHudSharp(bool enabled) {
        const unsigned char next = enabled ? 1 : 0;
        if(hudSharpEnabled_ == next) return;
        hudSharpEnabled_ = next;
        InvalidateCache();
    }

    bool HudSharp() const {
        return hudSharpEnabled_ != 0;
    }

    bool Active() const {
        return active_;
    }

    bool Install(HMODULE module) {
        auto* candidate = messages::VerifiedImage(module);
        if(!candidate || (owner_ && owner_ != this)) return false;
        if(active_) {
            return InstallSetMaterial(candidate) &&
                flushExit_.Install(module, FlushStatesExitRva, FlushStatesExitBytes, sizeof(FlushStatesExitBytes), OnFlushStatesExit, &flushGate_) &&
                spriteSnap_.Install(module, SpriteDrawSnapRva, SpriteDrawSnapBytes, sizeof(SpriteDrawSnapBytes), OnSpriteDrawSnap);
        }
        if(!messages::Readable(candidate + SetMaterialStateRva, sizeof(SetMaterialStateBytes)) ||
           std::memcmp(candidate + SetMaterialStateRva, SetMaterialStateBytes, sizeof(SetMaterialStateBytes)) ||
           !messages::Readable(candidate + FlushStatesExitRva, sizeof(FlushStatesExitBytes)) ||
           std::memcmp(candidate + FlushStatesExitRva, FlushStatesExitBytes, sizeof(FlushStatesExitBytes)) ||
           !messages::Readable(candidate + SpriteDrawSnapRva, sizeof(SpriteDrawSnapBytes)) ||
           std::memcmp(candidate + SpriteDrawSnapRva, SpriteDrawSnapBytes, sizeof(SpriteDrawSnapBytes)) ||
           !messages::Readable(candidate + DeviceRva, sizeof(void*)) ||
           !messages::Readable(candidate + ContextRva, sizeof(void*)) ||
           !messages::Readable(candidate + CurCursorRva, sizeof(void*)) ||
           !messages::Readable(candidate + SpriteCountRva, sizeof(int)) ||
           !messages::Readable(candidate + SpriteTabRva, kSpriteStride) ||
           !messages::Readable(candidate + SpriteNamesRva, kSpriteNameStride) ||
           !messages::Readable(candidate + SamplerCacheRva, sizeof(void*)) ||
           !messages::Readable(candidate + FontTree0Rva, sizeof(void*)) ||
           !messages::Readable(candidate + FontTree1Rva, sizeof(void*)) ||
           !messages::Readable(candidate + LoadbarFontRva, sizeof(void*)) ||
           !messages::Readable(candidate + MapRadarBmpRva, sizeof(void*)) ||
           !messages::Readable(candidate + BitmapTreeRootRva, sizeof(void*)) ||
           !messages::Readable(candidate + BitmapTreeCountRva, sizeof(int))) {
            return false;
        }
        image_ = candidate;
        owner_ = this;
        wantPoint_ = 0;
        flushGate_ = 0;
        pointBound_ = false;
        spriteCountPtr_ = reinterpret_cast<const int*>(candidate + SpriteCountRva);
        bitmapTreeCountPtr_ = reinterpret_cast<const int*>(candidate + BitmapTreeCountRva);
        fontTree0Ptr_ = reinterpret_cast<const void* const*>(candidate + FontTree0Rva);
        fontTree1Ptr_ = reinterpret_cast<const void* const*>(candidate + FontTree1Rva);
        curCursorPtr_ = reinterpret_cast<const unsigned char* const*>(candidate + CurCursorRva);
        mapRadarBmpPtr_ = reinterpret_cast<const void* const*>(candidate + MapRadarBmpRva);
        ResetCache();
        if(!InstallSetMaterial(candidate) ||
           !flushExit_.Install(module, FlushStatesExitRva, FlushStatesExitBytes, sizeof(FlushStatesExitBytes), OnFlushStatesExit, &flushGate_) ||
           !spriteSnap_.Install(module, SpriteDrawSnapRva, SpriteDrawSnapBytes, sizeof(SpriteDrawSnapBytes), OnSpriteDrawSnap)) {
            Remove();
            return false;
        }
        active_ = true;
        return true;
    }

    bool Remove() {
        active_ = false;
        wantPoint_ = 0;
        RestoreCachedSampler0();
        flushGate_ = 0;
        const bool a = RemoveSetMaterial();
        const bool b = flushExit_.Remove();
        const bool c = spriteSnap_.Remove();
        ReleasePointSampler();
        ResetCache();
        if(a && b && c) {
            image_ = nullptr;
            spriteCountPtr_ = nullptr;
            bitmapTreeCountPtr_ = nullptr;
            fontTree0Ptr_ = nullptr;
            fontTree1Ptr_ = nullptr;
            curCursorPtr_ = nullptr;
            mapRadarBmpPtr_ = nullptr;
            if(owner_ == this) owner_ = nullptr;
        }
        return a && b && c;
    }
};

inline __declspec(naked) void Adapter::SetMaterialThunk() {
    __asm {
        pushfd
        push eax
        push edx
        cmp ecx, 10000h
        jb clear_want
        cmp byte ptr [ecx + 23h], 0
        je clear_want
        cmp dword ptr [ecx + 0a8h], 0
        je clear_want
        mov eax, dword ptr [ecx + 24h]
        test eax, eax
        jz clear_want
        mov edx, dword ptr [spriteCountPtr_]
        test edx, edx
        jz slow_path
        mov edx, dword ptr [edx]
        cmp edx, dword ptr [cachedCount_]
        jne slow_path
        mov edx, dword ptr [bitmapTreeCountPtr_]
        test edx, edx
        jz check_tree0
        mov edx, dword ptr [edx]
        cmp edx, dword ptr [cachedBitmapCount_]
        jne slow_path
    check_tree0:
        mov edx, dword ptr [fontTree0Ptr_]
        test edx, edx
        jz check_sprite_probe
        mov edx, dword ptr [edx]
        cmp edx, dword ptr [cachedTree0Val_]
        jne slow_path
        mov edx, dword ptr [fontTree1Ptr_]
        test edx, edx
        jz check_font_probe
        mov edx, dword ptr [edx]
        cmp edx, dword ptr [cachedTree1Val_]
        jne slow_path
    check_font_probe:
        mov edx, dword ptr [probeFontBmpPtr_]
        test edx, edx
        jz check_sprite_probe
        mov edx, dword ptr [edx]
        cmp edx, dword ptr [probeFontBmpVal_]
        jne slow_path
    check_sprite_probe:
        mov edx, dword ptr [probeBmpPtr_]
        test edx, edx
        jz check_cursor
        mov edx, dword ptr [edx]
        cmp edx, dword ptr [probeBmpVal_]
        jne slow_path
    check_cursor:
        mov edx, dword ptr [curCursorPtr_]
        test edx, edx
        jz check_mapradar
        mov edx, dword ptr [edx]
        cmp edx, 10000h
        jb check_mapradar
        cmp eax, dword ptr [edx + 20h]
        je use_point
    check_mapradar:
        cmp byte ptr [hudSharpEnabled_], 0
        je check_sharp
        mov edx, dword ptr [mapRadarBmpPtr_]
        test edx, edx
        jz check_sharp
        cmp eax, dword ptr [edx]
        je use_point
    check_sharp:
        mov edx, dword ptr [sharpBmpCount_]
        test edx, edx
        jz clear_want
        mov edx, eax
        shr edx, 4
        and edx, 0ffh
        bt dword ptr [sharpBloom_], edx
        jnc clear_want
        mov edx, dword ptr [sharpBmpCount_]
    loop_sharp:
        dec edx
        cmp eax, dword ptr [sharpBmps_ + edx*4]
        je use_point
        test edx, edx
        jnz loop_sharp
    clear_want:
        mov byte ptr [wantPoint_], 0
        jmp resume_native
    use_point:
        mov byte ptr [wantPoint_], 1
        mov byte ptr [flushGate_], 1
    resume_native:
        pop edx
        pop eax
        popfd
        jmp dword ptr [setMatTrampoline_]
    slow_path:
        pop edx
        pop eax
        popfd
        pushfd
        pushad
        mov ebp, esp
        sub esp, 210h
        and esp, 0fffffff0h
        fxsave [esp]
        push ebp
        call OnSetMaterialStateSlow
        add esp, 4
        fxrstor [esp]
        mov esp, ebp
        popad
        popfd
        jmp dword ptr [setMatTrampoline_]
    }
}

inline Adapter adapter;
} }
