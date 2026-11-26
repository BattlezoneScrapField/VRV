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
// (D3D11_FILTER_MIN_MAG_MIP_POINT, CLAMP, MaxLOD=0) on cockpit reticles and
// the active mouse cursor, and snap reticle 2D screen quads to integer pixels.
// Native FlushStates (0x2c2440) hardcodes MIN_MAG_MIP_LINEAR (0x15) or
// ANISOTROPIC (0x55) with MaxLOD=FLT_MAX, and Sprite::Draw2D (0x28182f)
// projects 3D aim to fractional coordinates before vertex buffer writes.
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

constexpr int kMaxSprites = 1024;
constexpr int kMaxReticleBmps = 16;
constexpr size_t kSpriteStride = 48;
constexpr size_t kSpriteNameStride = 64;
constexpr size_t kCursorBitmapOffset = 0x20;
constexpr size_t kMatTexCountOffset = 0x23;
constexpr size_t kMatBitmap0Offset = 0x24;
constexpr size_t kMatSrvSlotOffset = 0xa8;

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

inline bool IsReticleName(const char* name, size_t maxLen = kSpriteNameStride) {
    if(!name || !maxLen || !name[0]) return false;
    for(int r = 0; r < crosshair::kRETICLE_COUNT; ++r) {
        const char* target = crosshair::kRETICLES[r];
        size_t i = 0;
        while(target[i] && i < maxLen && LowerAscii(name[i]) == target[i]) ++i;
        if(!target[i] && (i == maxLen || name[i] == '\0' || name[i] == '.')) return true;
    }
    return false;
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
    engine185::EventHook setMaterial_, flushExit_, spriteSnap_;
    unsigned char* image_ = nullptr;
    bool active_ = false;
    bool wantPoint_ = false;
    bool pointBound_ = false;
    ID3D11Device* pointDevice_ = nullptr;
    ID3D11SamplerState* pointSampler_ = nullptr;
    int cachedCount_ = -1;
    int cachedProbeIdx_ = -1;
    const void* cachedProbeBmp_ = nullptr;
    const void* reticleBmps_[kMaxReticleBmps] = {};
    int reticleBmpCount_ = 0;
    bool isReticleSprite_[kMaxSprites] = {};
    inline static Adapter* owner_ = nullptr;

    void ReleasePointSampler() {
        if(pointSampler_) {
            pointSampler_->Release();
            pointSampler_ = nullptr;
        }
        pointDevice_ = nullptr;
    }

    void ResetCache() {
        cachedCount_ = -1;
        cachedProbeIdx_ = -1;
        cachedProbeBmp_ = nullptr;
        reticleBmpCount_ = 0;
        std::memset(reticleBmps_, 0, sizeof(reticleBmps_));
        std::memset(isReticleSprite_, 0, sizeof(isReticleSprite_));
    }

    void RefreshReticleCache() {
        if(!image_) return;
        const int rawCount = *reinterpret_cast<const int*>(image_ + SpriteCountRva);
        const int count = (rawCount > 0 && rawCount <= kMaxSprites) ? rawCount : 0;
        if(count == cachedCount_) {
            if(cachedProbeIdx_ < 0) return;
            if(cachedProbeIdx_ < count) {
                const void* probe = *reinterpret_cast<const void* const*>(
                    image_ + SpriteTabRva + static_cast<size_t>(cachedProbeIdx_) * kSpriteStride);
                if(probe == cachedProbeBmp_) return;
            }
        }
        ResetCache();
        for(int i = 0; i < count; ++i) {
            const char* name = reinterpret_cast<const char*>(
                image_ + SpriteNamesRva + static_cast<size_t>(i) * kSpriteNameStride);
            if(!IsReticleName(name, kSpriteNameStride)) continue;
            isReticleSprite_[i] = true;
            const void* bmp = *reinterpret_cast<const void* const*>(
                image_ + SpriteTabRva + static_cast<size_t>(i) * kSpriteStride);
            if(!bmp) continue;
            if(cachedProbeIdx_ < 0) {
                cachedProbeIdx_ = i;
                cachedProbeBmp_ = bmp;
            }
            bool seen = false;
            for(int k = 0; k < reticleBmpCount_; ++k) {
                if(reticleBmps_[k] == bmp) { seen = true; break; }
            }
            if(!seen && reticleBmpCount_ < kMaxReticleBmps) reticleBmps_[reticleBmpCount_++] = bmp;
        }
        cachedCount_ = count;
    }

    bool IsSharpBitmap(const void* bmp) {
        if(!bmp || !image_) return false;
        const auto* curSlot = reinterpret_cast<const unsigned char* const*>(image_ + CurCursorRva);
        if(messages::Readable(curSlot, sizeof(void*))) {
            const auto* cur = *curSlot;
            if(cur && messages::Readable(cur, kCursorBitmapOffset + sizeof(void*))) {
                const void* cursorBmp = *reinterpret_cast<const void* const*>(cur + kCursorBitmapOffset);
                if(cursorBmp && bmp == cursorBmp) return true;
            }
        }
        RefreshReticleCache();
        for(int i = 0; i < reticleBmpCount_; ++i) {
            if(reticleBmps_[i] == bmp) return true;
        }
        return false;
    }

    ID3D11SamplerState* EnsurePointSampler() {
        if(!image_) return nullptr;
        auto* device = *reinterpret_cast<ID3D11Device* const*>(image_ + DeviceRva);
        if(!device || !messages::Readable(device, sizeof(void*))) return nullptr;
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
        if(!pointBound_ || !image_) { pointBound_ = false; return; }
        auto* context = *reinterpret_cast<ID3D11DeviceContext* const*>(image_ + ContextRva);
        if(context && messages::Readable(context, sizeof(void*))) {
            auto* cached = *reinterpret_cast<ID3D11SamplerState* const*>(image_ + SamplerCacheRva);
            context->PSSetSamplers(0, 1, &cached);
        }
        pointBound_ = false;
    }

    static void __cdecl OnSetMaterialState(const engine185::Registers* r) {
        auto* self = owner_;
        if(!self || !self->active_) return;
        bool want = false;
        const auto* item = reinterpret_cast<const unsigned char*>(r->ecx);
        if(item && messages::Readable(item, kMatSrvSlotOffset + sizeof(int))) {
            if(item[kMatTexCountOffset] != 0 && *reinterpret_cast<const int*>(item + kMatSrvSlotOffset) != 0) {
                const void* bmp = *reinterpret_cast<const void* const*>(item + kMatBitmap0Offset);
                if(bmp) want = self->IsSharpBitmap(bmp);
            }
        }
        self->wantPoint_ = want;
    }

    static void __cdecl OnFlushStatesExit(const engine185::Registers*) {
        auto* self = owner_;
        if(!self || !self->active_ || !self->image_) return;
        const bool want = self->wantPoint_;
        self->wantPoint_ = false;
        if(!want && !self->pointBound_) return;
        auto* context = *reinterpret_cast<ID3D11DeviceContext* const*>(self->image_ + ContextRva);
        if(!context || !messages::Readable(context, sizeof(void*))) return;
        if(want) {
            if(ID3D11SamplerState* point = self->EnsurePointSampler()) {
                context->PSSetSamplers(0, 1, &point);
                self->pointBound_ = true;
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
        self->RefreshReticleCache();
        if(idx >= self->cachedCount_ || !self->isReticleSprite_[idx]) return;
        auto* coords = reinterpret_cast<float*>(r->ebp - 0x24);
        if(!messages::Readable(coords, 4 * sizeof(float))) return;
        // Sprite::Draw2D frame layout: [ebp-0x24]=y1, [ebp-0x20]=x1, [ebp-0x1c]=y0, [ebp-0x18]=x0.
        SnapSpan(coords[3], coords[1]);
        SnapSpan(coords[2], coords[0]);
    }

public:
    bool Install(HMODULE module) {
        auto* candidate = messages::VerifiedImage(module);
        if(!candidate || (owner_ && owner_ != this)) return false;
        if(active_) {
            return setMaterial_.Install(module, SetMaterialStateRva, SetMaterialStateBytes, sizeof(SetMaterialStateBytes), OnSetMaterialState) &&
                flushExit_.Install(module, FlushStatesExitRva, FlushStatesExitBytes, sizeof(FlushStatesExitBytes), OnFlushStatesExit) &&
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
           !messages::Readable(candidate + SamplerCacheRva, sizeof(void*))) {
            return false;
        }
        image_ = candidate;
        owner_ = this;
        wantPoint_ = false;
        pointBound_ = false;
        ResetCache();
        if(!setMaterial_.Install(module, SetMaterialStateRva, SetMaterialStateBytes, sizeof(SetMaterialStateBytes), OnSetMaterialState) ||
           !flushExit_.Install(module, FlushStatesExitRva, FlushStatesExitBytes, sizeof(FlushStatesExitBytes), OnFlushStatesExit) ||
           !spriteSnap_.Install(module, SpriteDrawSnapRva, SpriteDrawSnapBytes, sizeof(SpriteDrawSnapBytes), OnSpriteDrawSnap)) {
            Remove();
            return false;
        }
        active_ = true;
        return true;
    }

    bool Remove() {
        active_ = false;
        wantPoint_ = false;
        RestoreCachedSampler0();
        const bool a = setMaterial_.Remove();
        const bool b = flushExit_.Remove();
        const bool c = spriteSnap_.Remove();
        ReleasePointSampler();
        ResetCache();
        if(a && b && c) {
            image_ = nullptr;
            if(owner_ == this) owner_ = nullptr;
        }
        return a && b && c;
    }
};

inline Adapter adapter;
} }
