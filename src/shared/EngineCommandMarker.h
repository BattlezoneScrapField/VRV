#pragma once
#include "EngineEvents.h"
#include "NativePatch.h"
#include "CommandMarker.h"
#include <mutex>

namespace vrv { namespace marker {
struct Backend {
    void* room=nullptr;
    void *vertices=nullptr,*unlockVertices=nullptr,*indices=nullptr,*unlockIndices=nullptr;
    void *allocate=nullptr,*construct=nullptr,*material=nullptr,*draw=nullptr,*finish=nullptr,*findSprite=nullptr;
};
inline Backend backend;
inline unsigned char* markerImage=nullptr;
inline void* originalTerrain=nullptr;
inline float (*groundHeight)(float,float)=nullptr;
inline void (*cameraPosition)(Point&)=nullptr;
inline int whiteSprite=-1;
inline std::mutex groundPulseMutex;
inline std::array<GroundPulse, 64> groundPulses;
inline unsigned nextGroundPulse = 0;
inline PulseStyle groundPulseStyle{};

inline void SetPulseStyle(const PulseStyle& style) {
    std::lock_guard<std::mutex> lock(groundPulseMutex);
    groundPulseStyle = style;
}

inline PulseStyle GetPulseStyle() {
    std::lock_guard<std::mutex> lock(groundPulseMutex);
    return groundPulseStyle;
}

inline void NoteGroundOrder(Point point) {
    if(!std::isfinite(point.x) || !std::isfinite(point.y) || !std::isfinite(point.z)) return;
    const auto now = GetTickCount64();
    std::lock_guard<std::mutex> lock(groundPulseMutex);
    for(const auto& existing : groundPulses) {
        if(existing.active && now >= existing.started && now - existing.started < 150 &&
           NearGround(existing.center, point, 1.0f))
            return;
    }
    groundPulses[nextGroundPulse++ % groundPulses.size()] = {point, now, true};
}

inline void ClearGroundOrders() {
    std::lock_guard<std::mutex> lock(groundPulseMutex);
    groundPulses = {};
    nextGroundPulse = 0;
}

inline Vertex* Vertices(int count,int* base,int* handle) {
    void* function=backend.vertices;Vertex* result=nullptr;
    __asm {
        push 0
        mov eax,handle
        push eax
        mov eax,base
        push eax
        push 1
        mov edx,36
        mov ecx,count
        call function
        add esp,16
        mov result,eax
    }
    return result;
}
inline std::uint16_t* Indices(int count,int* base,int* handle) {
    void* function=backend.indices;std::uint16_t* result=nullptr;
    __asm {
        mov eax,handle
        push eax
        mov edx,base
        mov ecx,count
        call function
        add esp,4
        mov result,eax
    }
    return result;
}
struct SubmitStats {
    std::uint64_t drawCalls = 0;
    std::uint64_t quadsSubmitted = 0;
    std::uint64_t verticesSubmitted = 0;
    std::uint64_t bytesCopied = 0;
    std::uint64_t roomFailures = 0;
    std::uint64_t vbAllocFailures = 0;
    std::uint64_t ibAllocFailures = 0;
    std::uint64_t itemAllocFailures = 0;
    std::uint64_t largeSubmitFailures = 0;
    std::uint64_t fallbackChunks = 0;
    void Reset() { *this = {}; }
};
inline SubmitStats submitStats{};

// P1-A05: Precomputed quad index pattern (up to 512 quads = 2048 vertices, 3072 indices).
// Eliminates per-batch index generation loops and intermediate index arrays.
inline const std::uint16_t* PrecomputedQuadIndices() {
    static const std::array<std::uint16_t, 3072> kIndices = []() {
        std::array<std::uint16_t, 3072> idx{};
        for (int q = 0; q < 512; ++q) {
            const std::uint16_t base = static_cast<std::uint16_t>(q * 4);
            const int dst = q * 6;
            idx[dst + 0] = base;
            idx[dst + 1] = static_cast<std::uint16_t>(base + 1);
            idx[dst + 2] = static_cast<std::uint16_t>(base + 2);
            idx[dst + 3] = base;
            idx[dst + 4] = static_cast<std::uint16_t>(base + 2);
            idx[dst + 5] = static_cast<std::uint16_t>(base + 3);
        }
        return idx;
    }();
    return kIndices.data();
}

// P1-A05: Direct bounded quad buffer submission from caller-owned vertex slices
// straight into native locked VB/IB via memcpy, eliminating intermediate Mesh copies
// and per-batch index generation.
inline bool SubmitQuads(const Vertex* srcVertices, int vertexCount, int texture, unsigned flags, SubmitStats* stats = &submitStats) {
    if (!srcVertices || vertexCount < 4 || vertexCount > 2048 || (vertexCount & 3) != 0) return false;
    const int indexCount = (vertexCount / 4) * 6;
    if (!reinterpret_cast<bool(__fastcall*)(int,int)>(backend.room)(vertexCount, indexCount)) {
        if (stats) ++stats->roomFailures;
        return false;
    }
    int firstVertex = 0, vertexBuffer = 0, firstIndex = 0, indexBuffer = 0;
    auto* vertices = Vertices(vertexCount, &firstVertex, &vertexBuffer);
    if (!vertices || !vertexBuffer) {
        if (stats) ++stats->vbAllocFailures;
        return false;
    }
    const size_t vbBytes = static_cast<size_t>(vertexCount) * sizeof(Vertex);
    std::memcpy(vertices, srcVertices, vbBytes);
    reinterpret_cast<void(__fastcall*)(int)>(backend.unlockVertices)(vertexBuffer);
    auto* indices = Indices(indexCount, &firstIndex, &indexBuffer);
    if (!indices || !indexBuffer) {
        if (stats) ++stats->ibAllocFailures;
        return false;
    }
    const size_t ibBytes = static_cast<size_t>(indexCount) * sizeof(std::uint16_t);
    std::memcpy(indices, PrecomputedQuadIndices(), ibBytes);
    reinterpret_cast<void(__fastcall*)(int)>(backend.unlockIndices)(indexBuffer);
    void* item = reinterpret_cast<void*(__stdcall*)(unsigned)>(backend.allocate)(0x140);
    if (!item) {
        if (stats) ++stats->itemAllocFailures;
        return false;
    }
    item = reinterpret_cast<void*(__thiscall*)(void*)>(backend.construct)(item);
    if (!item) {
        if (stats) ++stats->itemAllocFailures;
        return false;
    }
    reinterpret_cast<void(__thiscall*)(void*,int,int,unsigned,int)>(backend.material)(item, texture, 0, flags | 0xc29c, 1);
    reinterpret_cast<void(__thiscall*)(void*,int,int,int,int,int,int,int)>(backend.draw)
        (item, vertexBuffer, indexBuffer, firstVertex, vertexCount, vertexCount, firstIndex, indexCount / 3);
    reinterpret_cast<void(__thiscall*)(void*)>(backend.finish)(item);
    if (stats) {
        ++stats->drawCalls;
        stats->quadsSubmitted += static_cast<std::uint64_t>(vertexCount / 4);
        stats->verticesSubmitted += static_cast<std::uint64_t>(vertexCount);
        stats->bytesCopied += static_cast<std::uint64_t>(vbBytes + ibBytes);
    }
    return true;
}

template<size_t V,size_t I> inline bool Submit(const MeshStorage<V,I>& mesh,int texture,unsigned flags) {
    if(!reinterpret_cast<bool(__fastcall*)(int,int)>(backend.room)(mesh.vertexCount,mesh.indexCount)) return false;
    int firstVertex=0,vertexBuffer=0,firstIndex=0,indexBuffer=0;
    auto* vertices=Vertices(mesh.vertexCount,&firstVertex,&vertexBuffer);
    if(!vertices || !vertexBuffer) return false;
    std::memcpy(vertices,mesh.vertices.data(),mesh.vertexCount*sizeof(Vertex));
    reinterpret_cast<void(__fastcall*)(int)>(backend.unlockVertices)(vertexBuffer);
    auto* indices=Indices(mesh.indexCount,&firstIndex,&indexBuffer);
    if(!indices || !indexBuffer) return false;
    std::memcpy(indices,mesh.indices.data(),mesh.indexCount*sizeof(std::uint16_t));
    reinterpret_cast<void(__fastcall*)(int)>(backend.unlockIndices)(indexBuffer);
    // Public185's allocator returns with RET 4; its callee owns the size.
    void* item=reinterpret_cast<void*(__stdcall*)(unsigned)>(backend.allocate)(0x140);
    if(!item) return false;
    item=reinterpret_cast<void*(__thiscall*)(void*)>(backend.construct)(item);
    if(!item) return false;
    reinterpret_cast<void(__thiscall*)(void*,int,int,unsigned,int)>(backend.material)(item,texture,0,flags|0xc29c,1);
    reinterpret_cast<void(__thiscall*)(void*,int,int,int,int,int,int,int)>(backend.draw)
        (item,vertexBuffer,indexBuffer,firstVertex,mesh.vertexCount,mesh.vertexCount,firstIndex,mesh.indexCount/3);
    reinterpret_cast<void(__thiscall*)(void*)>(backend.finish)(item);
    return true;
}
struct SpriteSample { int texture; unsigned flags; float u, v; };

inline bool ReadWhiteSprite(SpriteSample& sample) {
    using messages::Readable;
    if(!markerImage || !backend.findSprite) return false;
    const bool liveExe=markerImage==reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
    const int count=*reinterpret_cast<const int*>(markerImage+0xa8b2ecc);
    if(count<=0 || count>1024) return false;
    if(whiteSprite<0) whiteSprite=reinterpret_cast<int(__fastcall*)(const char*)>(backend.findSprite)("square.1");
    if(whiteSprite<0 || whiteSprite>=count) return false;
    const auto* sprite=markerImage+0xa8b5ed0+whiteSprite*48;
    if(!liveExe && !Readable(sprite,48)) return false;
    const float u=(*reinterpret_cast<const float*>(sprite+4)+*reinterpret_cast<const float*>(sprite+20))*0.5f;
    const float v=(*reinterpret_cast<const float*>(sprite+12)+*reinterpret_cast<const float*>(sprite+28))*0.5f;
    sample = {*reinterpret_cast<const int*>(sprite), *reinterpret_cast<const unsigned*>(sprite+44), u, v};
    return std::isfinite(u) && std::isfinite(v);
}

inline void DrawGroundOrders() {
    if(!markerImage || !groundHeight || !cameraPosition) return;
    const auto now = GetTickCount64();
    std::array<GroundPulse, 64> pulses;
    PulseStyle style{};
    {
        std::lock_guard<std::mutex> lock(groundPulseMutex);
        pulses = groundPulses;
        style = groundPulseStyle;
    }
    if(!style.enabled) return;
    const std::uint64_t durMs = static_cast<std::uint64_t>((std::clamp)(style.durationMs, 150, 2000));
    if(std::none_of(pulses.begin(), pulses.end(), [now, durMs](const auto& pulse) {return pulse.Visible(now, durMs);})) return;
    SpriteSample sprite{};
    if(!ReadWhiteSprite(sprite)) return;
    Point camera{};
    cameraPosition(camera);
    Mesh mesh;
    for(const auto& pulse : pulses) {
        if(BuildGroundPulse(pulse, now, camera, sprite.u, sprite.v, groundHeight, mesh, style))
            Submit(mesh, sprite.texture, sprite.flags);
    }
}

inline bool Draw(const float* color,const Point* point,float radius) {
    using messages::Readable;
    if(!markerImage || !groundHeight || !cameraPosition || selectedSlot<1 || selectedSlot>10) return false;
    const bool liveExe=markerImage==reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
    if(liveExe ? (reinterpret_cast<std::uintptr_t>(color)<0x10000u || reinterpret_cast<std::uintptr_t>(point)<0x10000u)
               : (!Readable(color,16) || !Readable(point,12))) return false;
    SpriteSample sprite{};
    if(!ReadWhiteSprite(sprite)) return false;
    Point camera{};cameraPosition(camera);
    Mesh mesh;
    if(!Build(selectedSlot,*point,camera,radius,color,sprite.u,sprite.v,groundHeight,mesh)) return false;
    return Submit(mesh,sprite.texture,sprite.flags);
}
inline bool __cdecl DrawCaptured(const engine185::Registers* registers) {
    // PUSHAD records ESP after PUSHFD. Recover the original caller's stack:
    // return address, RGBA pointer, point pointer, radius, two scratch words.
    const auto* args=reinterpret_cast<const std::uint32_t*>(registers->esp+4);
    const bool liveExe=markerImage && markerImage==reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
    bool drawn=false;
    if(liveExe ? (reinterpret_cast<std::uintptr_t>(args)>=0x10000u) : messages::Readable(args,16)) {
        float radius=0;std::memcpy(&radius,args+3,4);
        drawn=Draw(reinterpret_cast<const float*>(args[1]),reinterpret_cast<const Point*>(args[2]),radius);
    }
    return drawn;
}
__declspec(naked) inline void TerrainProxy() {
    __asm {
        pushfd
        cmp dword ptr [selectedSlot], 1
        jl fast_stock
        cmp dword ptr [selectedSlot], 10
        jg fast_stock
        popfd
        pushfd
        pushad
        mov ebp,esp
        sub esp,528
        and esp,0xfffffff0
        fxsave [esp]
        push ebp
        call DrawCaptured
        add esp,4
        test al,al
        jz stock
        fxrstor [esp]
        mov esp,ebp
        popad
        popfd
        ret
    stock:
        fxrstor [esp]
        mov esp,ebp
        popad
        popfd
        jmp dword ptr [originalTerrain]
    fast_stock:
        popfd
        jmp dword ptr [originalTerrain]
    }
}
// T-1108 (docs/NATIVE_PATCH_AUDIT.md): the 5 CALL bytes at RVA 0x19ea48 are
// one nativepatch::PageTransaction. A refused flush or protection call stays
// owed and the next Remove or Install settles it with the protection the
// first unlock found (the T-1107 header took RWX for it after a refused
// restore and forgot the site). A removal without write access keeps the
// verified CALL; the next Install takes it back without writing. A site
// another writer changed is a Conflict: it is never written again. D3: the
// result of every restore is checked by the transaction. TerrainProxy is
// inline machine code in the DLL, already pinned; nothing is freed (D4).
class NativeMarker {
    using Site = vrv::nativepatch::PageTransaction<1,8>;
    static constexpr DWORD Rva = 0x19ea48, PageRva = Rva & ~DWORD(0xfff);
    static constexpr unsigned char original_[5] = {0xe8,0x67,0x2d,0x0e,0x00};
    Site site_{};
    unsigned char* image_ = nullptr; // the engine image TerrainProxy returns to
    unsigned char patch_[5]{};       // this image's CALL to TerrainProxy
    // The proxy is inert (it takes its native tail call) while this is set.
    static void Disarm() { selectedSlot=0;whiteSprite=-1; }
    // Clears what the proxy reads. Only a settled removal claims this; a
    // failed one keeps the wiring for the site it could not take out.
    static void ClearState() {
        // Only the painted marker is disowned. backend and originalTerrain
        // point into the pinned engine image and groundHeight/cameraPosition
        // into the pinned DLL; a draw that already passed the markerImage
        // check may still use them, so they stay valid (and are reassigned by
        // the next install).
        markerImage=nullptr;
        Disarm();
        ClearGroundOrders();
    }
public:
    bool Install(HMODULE module,float (*height)(float,float),void (*camera)(Point&)) {
        // Validate the arguments before tearing a live marker down.
        if(!height || !camera) return false;
        auto* image=reinterpret_cast<unsigned char*>(module);
        vrv::nativepatch::LivePage io;
        if(site_.Applied()) {
            // A CALL left in place (a removal without write access) still
            // reaches the proxy: nothing to write.
            site_.Recover(io);
            if(site_.Applied() && !site_.Owes()) return image && image==image_;
        }
        // Settles what an earlier failure still owes; a Conflict stays.
        if(!Remove()) return false;
        image=messages::VerifiedImage(module);
        if(!image) return false;
        struct Check {DWORD rva;unsigned char size,bytes[8];};
        const Check checks[]={
            {0x2c73d0,4,{0x85,0xc9,0x7e,0x0b}},
            {0x19ea48,8,{0xe8,0x67,0x2d,0x0e,0,0x83,0xc4,0x14}},
            {0x2817b4,8,{0x55,0x8b,0xec,0x8b,0xca,0x51,0xf3,0x0f}},
            {0x2c7680,8,{0x55,0x8b,0xec,0x56,0x57,0x8b,0x7d,0x0c}},
            {0x2c76c0,8,{0x56,0x8b,0xf1,0x80,0x7e,0x1e,0,0x74}},
            {0x2cdcc0,8,{0x53,0x8b,0xdc,0x83,0xec,8,0x83,0xe4}},
            {0x2cde60,8,{0x56,0x8b,0xf1,0x80,0x7e,0x1c,0,0x74}},
            {0x32df68,3,{0x55,0x8b,0xec}},
            {0x2c93c0,8,{0x56,0x8b,0xf1,0xe8,0x68,0xf6,0xff,0xff}},
            {0x2c9440,4,{0x55,0x8b,0xec,0xa1}},
            {0x2c93e0,8,{0x55,0x8b,0xec,0x8b,0x45,8,0x89,0x81}},
            {0x2c9500,7,{0x55,0x8b,0xec,0x83,0xec,8,0xa1}},
            {0x281ec5,7,{0x55,0x8b,0xec,0x83,0xec,0x14,0xa1}}
        };
        for(const auto& check:checks) if(!messages::Readable(image+check.rva,check.size) ||
            std::memcmp(image+check.rva,check.bytes,check.size)) return false;
        if(!messages::Readable(image+0xa8b2ecc,4)) return false;
        HMODULE owner=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(TerrainProxy),&owner)) return false;
        unsigned char patch[5];patch[0]=0xe8;
        const auto relative=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(TerrainProxy)-
            reinterpret_cast<std::uintptr_t>(image+Rva+5));
        std::memcpy(patch+1,&relative,4);
        std::memcpy(patch_,patch,sizeof(patch_));
        // Wired before the CALL can run; a failed apply disarms below.
        backend={image+0x2c73d0,image+0x2c7680,image+0x2c76c0,image+0x2cdcc0,image+0x2cde60,
            image+0x32df68,image+0x2c93c0,image+0x2c9440,image+0x2c93e0,image+0x2c9500,image+0x281ec5};
        originalTerrain=image+0x2817b4;markerImage=image;groundHeight=height;cameraPosition=camera;
        Disarm();
        site_.Clear();
        if(!site_.AddKnown(image+PageRva,Rva-PageRva,original_,patch,sizeof(patch))) {
            ClearState();return false;
        }
        image_=image;
        if(site_.Apply(io)) return true;
        // A failed apply leaves stock bytes (or a Conflict); never claim it.
        ClearState();
        return false;
    }
    // True once the site holds its stock bytes and nothing is owed; only then
    // are markerImage, the backend and the pulses cleared. A failure keeps the
    // site (and its debts) for the next Remove or Install.
    bool Remove() {
        Disarm(); // a site it cannot take out stays inert
        if(site_.Idle()) return true;
        vrv::nativepatch::LivePage io;
        if(!site_.Revert(io) || !site_.Idle()) return false;
        ClearState();
        return true;
    }
    vrv::nativepatch::State Current() const { return site_.Current(); }
    const Site& Transaction() const { return site_; }
};
inline NativeMarker nativeMarker;
}}
