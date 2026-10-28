#pragma once
#include "EngineMessages.h"

namespace vrv { namespace editorbrush {
// Public 2.0.185 map editor, height page (gamelgc\editheight.cpp; RVAs read
// in the decrypted capture, T-476). Each frame the page finds the brush's
// cells under the cursor (four ints at RVA48b478: x0, z0, x1, z1, cells of
// 2 m, both ends in) and, while a mouse button is down, calls the mode's
// brush through the pointer at RVA48b494 at RVA10abc2 (cdecl, 0 the left
// button, 1 the right; the caller pops). A brush keeps the old heights in
// the stroke's undo record (RVA48b41c; Add at RVA1114f5, thiscall, the cells
// as the four ints), reads points (RVA27254d: ECX x, EDX z, the height in
// XMM0) and writes them (RVA270002: ECX x, EDX z, the height in XMM2), then
// rebuilds the cells round them (RVA272581: ECX x0-1, EDX z0-1, then x1+1
// and z1+1 on the stack, the caller pops) and the world's ground (RVA2700dc,
// ECX the world at RVA45d730). Cells outside -2048..2047 are no ground's.
//
// The hook calls Brush in the place of that indirect call: Brush runs the
// editor's brush, then the observer copies the cells with the same calls,
// so the copies join the stroke's undo (Ctrl+Z takes them back with it).
class BrushHook {
public:
    using Observer=void (*)(int button);
    static constexpr DWORD kCALL=0x10abc2,kBRUSH=0x48b494,kCELLS=0x48b478,kUNDO=0x48b41c,kWORLD=0x45d730;
    static constexpr DWORD kGET=0x27254d,kSET=0x270002,kREBUILD=0x272581,kREFRESH=0x2700dc,kADD=0x1114f5;
private:
    inline static BrushHook* instance_=nullptr;
    unsigned char* image_=nullptr;
    unsigned char* entry_=nullptr;
    unsigned char saved_[6]={},patch_[6]={};
    Observer observer_=nullptr;
    static void __cdecl Brush(int button) {
        BrushHook* self=instance_;
        if(!self) return;
        using Apply=void (__cdecl*)(int);
        const Apply apply=*reinterpret_cast<const Apply*>(self->image_+kBRUSH);
        if(!apply) return;
        apply(button);
        if(self->observer_) self->observer_(button);
    }
    static bool Matches(const unsigned char* at,const unsigned char* bytes,size_t size) {
        return vrv::messages::Readable(at,size) && !std::memcmp(at,bytes,size);
    }
public:
    BrushHook()=default;
    BrushHook(const BrushHook&)=delete;
    BrushHook& operator=(const BrushHook&)=delete;
    unsigned char* Image() const {return entry_?image_:nullptr;}
    bool Install(HMODULE module,Observer observer) {
        static_assert(sizeof(void*)==4,"Native editor brush hook requires x86");
        if(entry_) return observer_==observer && Matches(entry_,patch_,6);
        if(!observer || (instance_ && instance_!=this)) return false;
        auto* image=vrv::messages::VerifiedImage(module);
        if(!image) return false;
        // The call site, the left/right pushes before it and the pop after,
        // with the absolute pointer at this load's base.
        const auto pointer=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image+kBRUSH));
        unsigned char call[6]={0xff,0x15};std::memcpy(call+2,&pointer,4);
        const unsigned char left[]={0x6a,0x00,0xeb,0x0b},right[]={0x6a,0x01},pop[]={0x59};
        // The brushes' calls, by their first bytes.
        const unsigned char get[]={0x56,0x57,0x8b,0xf2,0x8b,0xf9,0xe8};
        const unsigned char set[]={0x55,0x8b,0xec,0x83,0xec,0x0c,0x53,0x56,0x57,0x0f,0x28,0xc2};
        const unsigned char rebuild[]={0x55,0x8b,0xec,0x83,0xec,0x0c,0x53,0x8b,0x5d,0x08};
        const unsigned char refresh[]={0x55,0x8b,0xec,0x51,0xf3,0x0f,0x10,0x0d};
        const unsigned char add[]={0x55,0x8b,0xec,0x83,0xec,0x28,0x53,0x8b,0xd9};
        if(!Matches(image+kCALL,call,6) || !Matches(image+kCALL-15,left,4) || !Matches(image+kCALL-2,right,2) ||
           !Matches(image+kCALL+6,pop,1) || !Matches(image+kGET,get,sizeof(get)) || !Matches(image+kSET,set,sizeof(set)) ||
           !Matches(image+kREBUILD,rebuild,sizeof(rebuild)) || !Matches(image+kREFRESH,refresh,sizeof(refresh)) ||
           !Matches(image+kADD,add,sizeof(add))) return false;
        MEMORY_BASIC_INFORMATION region={};
        if(!VirtualQuery(image+kCALL,&region,sizeof(region)) ||
           !(region.Protect&(PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return false;
        HMODULE owner=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&Brush),&owner)) return false;
        unsigned char patch[6]={0xe8,0,0,0,0,0x90};
        const auto relative=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&Brush)-
            reinterpret_cast<std::uintptr_t>(image+kCALL+5));std::memcpy(patch+1,&relative,4);
        DWORD old=0;
        if(!VirtualProtect(image+kCALL,6,PAGE_EXECUTE_READWRITE,&old)) return false;
        instance_=this;image_=image;observer_=observer;entry_=image+kCALL;
        std::memcpy(saved_,call,6);std::memcpy(patch_,patch,6);std::memcpy(entry_,patch_,6);
        DWORD ignored=0;
        const bool flushed=FlushInstructionCache(GetCurrentProcess(),entry_,6)!=FALSE;
        const bool restored=VirtualProtect(entry_,6,old,&ignored)!=FALSE;
        if(!flushed || !restored) {Remove();return false;}
        return true;
    }
    bool Remove() {
        observer_=nullptr;
        if(!entry_) return true;
        if(!Matches(entry_,patch_,6)) return false;
        DWORD old=0;
        if(!VirtualProtect(entry_,6,PAGE_EXECUTE_READWRITE,&old)) return false;
        std::memcpy(entry_,saved_,6);
        const bool flushed=FlushInstructionCache(GetCurrentProcess(),entry_,6)!=FALSE;DWORD ignored=0;
        const bool restored=VirtualProtect(entry_,6,old,&ignored)!=FALSE;
        entry_=nullptr;image_=nullptr;instance_=nullptr;
        return flushed && restored;
    }
};
inline BrushHook nativeBrush;

// The engine's own ground calls, at their registers (above).
inline bool Ground(int x,int z) {return static_cast<unsigned>(x+0x800)<=0xfff && static_cast<unsigned>(z+0x800)<=0xfff;}
__declspec(noinline) inline float Height(const unsigned char* image,int x,int z) {
    const void* code=image+BrushHook::kGET;
    float height=0.0f;
    __asm {
        mov ecx,x
        mov edx,z
        call code
        movss height,xmm0
    }
    return height;
}
__declspec(noinline) inline void SetHeight(const unsigned char* image,int x,int z,float height) {
    const void* code=image+BrushHook::kSET;
    __asm {
        mov ecx,x
        mov edx,z
        movss xmm2,height
        call code
    }
}
__declspec(noinline) inline void Rebuild(const unsigned char* image,int x0,int z0,int x1,int z1) {
    const void* code=image+BrushHook::kREBUILD;
    __asm {
        push z1
        push x1
        mov ecx,x0
        mov edx,z0
        call code
        add esp,8
    }
}
inline void RefreshWorld(const unsigned char* image) {
    using Refresh=void (__fastcall*)(int);
    reinterpret_cast<Refresh>(const_cast<unsigned char*>(image)+BrushHook::kREFRESH)(*reinterpret_cast<const int*>(image+BrushHook::kWORLD));
}
// The stroke's undo record keeps the old heights of these cells; false
// without a record (no stroke). The record is the box round all it keeps
// (x0, z0, x1, z1 at +4, its heights at +0x14): Add makes it again round the
// new cells, reading the ones it lacks, so cells inside it are left alone.
inline bool KeepForUndo(unsigned char* image,const int cells[4]) {
    unsigned char* record=*reinterpret_cast<unsigned char* const*>(image+BrushHook::kUNDO);
    if(!record || !vrv::messages::Readable(record,0x18)) return false;
    const int* kept=reinterpret_cast<const int*>(record+4);
    if(*reinterpret_cast<void* const*>(record+0x14) && kept[0]<=cells[0] && kept[1]<=cells[1] && kept[2]>=cells[2] &&
       kept[3]>=cells[3]) return true;
    using Add=void (__thiscall*)(void*,const int*);
    reinterpret_cast<Add>(image+BrushHook::kADD)(record,cells);
    return true;
}
} }
