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
    bool isReticleSprite_[kMaxSprites] = {};
    inline static Adapter* owner_ = nullptr;
    // Fast-path asm state (accessed directly by SetMaterialThunk & FlushStatesExit fastGate
    // without FXSAVE/FXRSTOR or VirtualQuery on the 99.9% non-reticle draw path).
    inline static unsigned char wantPoint_ = 0;
    inline static unsigned char flushGate_ = 0;
    inline static unsigned char* setMatTrampoline_ = nullptr;
    inline static const int* spriteCountPtr_ = nullptr;
    inline static const void* const* probeBmpPtr_ = nullptr;
    inline static const void* probeBmpVal_ = nullptr;
    inline static const unsigned char* const* curCursorPtr_ = nullptr;
    inline static int cachedCount_ = -1;
    inline static const void* reticleBmps_[kMaxReticleBmps] = {};
    inline static int reticleBmpCount_ = 0;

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
        probeBmpPtr_ = nullptr;
        probeBmpVal_ = nullptr;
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
            if(cachedProbeIdx_ < count && probeBmpPtr_ && *probeBmpPtr_ == probeBmpVal_) return;
        }
        ResetCache();
        for(int i = 0; i < count; ++i) {
            const char* name = reinterpret_cast<const char*>(
                image_ + SpriteNamesRva + static_cast<size_t>(i) * kSpriteNameStride);
            if(!IsReticleName(name, kSpriteNameStride)) continue;
            isReticleSprite_[i] = true;
            const void* const* slot = reinterpret_cast<const void* const*>(
                image_ + SpriteTabRva + static_cast<size_t>(i) * kSpriteStride);
            const void* bmp = *slot;
            if(!bmp) continue;
            if(cachedProbeIdx_ < 0) {
                cachedProbeIdx_ = i;
                probeBmpPtr_ = slot;
                probeBmpVal_ = bmp;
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
        const auto* cur = *reinterpret_cast<const unsigned char* const*>(image_ + CurCursorRva);
        if(reinterpret_cast<std::uintptr_t>(cur) >= 0x10000u) {
            const void* cursorBmp = *reinterpret_cast<const void* const*>(cur + kCursorBitmapOffset);
            if(cursorBmp && bmp == cursorBmp) return true;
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

    // Fast-filter on SetMaterialState (0x2c8bb0): 99.9% of draws (non-reticle,
    // non-cursor) execute ~15 integer instructions and jump straight to the
    // original prologue with zero FXSAVE/FXRSTOR and zero VirtualQuery syscalls.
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
        self->RefreshReticleCache();
        if(idx >= cachedCount_ || !self->isReticleSprite_[idx]) return;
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
           !messages::Readable(candidate + SamplerCacheRva, sizeof(void*))) {
            return false;
        }
        image_ = candidate;
        owner_ = this;
        wantPoint_ = 0;
        flushGate_ = 0;
        pointBound_ = false;
        spriteCountPtr_ = reinterpret_cast<const int*>(candidate + SpriteCountRva);
        curCursorPtr_ = reinterpret_cast<const unsigned char* const*>(candidate + CurCursorRva);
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
            curCursorPtr_ = nullptr;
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
        mov edx, dword ptr [probeBmpPtr_]
        test edx, edx
        jz check_cursor
        mov edx, dword ptr [edx]
        cmp edx, dword ptr [probeBmpVal_]
        jne slow_path
    check_cursor:
        mov edx, dword ptr [curCursorPtr_]
        test edx, edx
        jz check_reticles
        mov edx, dword ptr [edx]
        cmp edx, 10000h
        jb check_reticles
        cmp eax, dword ptr [edx + 20h]
        je use_point
    check_reticles:
        mov edx, dword ptr [reticleBmpCount_]
        test edx, edx
        jz clear_want
    loop_ret:
        dec edx
        cmp eax, dword ptr [reticleBmps_ + edx*4]
        je use_point
        test edx, edx
        jnz loop_ret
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
