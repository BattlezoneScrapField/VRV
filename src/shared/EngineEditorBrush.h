#pragma once
#include "EngineMessages.h"
#include "NativePatch.h"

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
// The colour page (editcolor.cpp, T-486) and the texture page
// (edittexture.cpp) work the same way with their own globals: the brush
// through RVA48b3a4 at RVA1076d5 (cells RVA48b384, undo record RVA48b380)
// and through RVA48c100 at RVA10f5fa (cells RVA48c0dc, record RVA48c0d8).
// A colour is read by RVA2701fb (ECX where to put it, EDX x, z on the
// stack) and written by RVA270228 (ECX x, EDX z, the colour 0xAARRGGBB on
// the stack). A texture's weight 0..255 at a point is read by RVA26ff3d (ECX
// x, EDX z, the texture on the stack; EAX) and written by RVA26ff5d (ECX x,
// EDX z, then the texture and the weight on the stack); the texture is the
// one the stroke's record keeps (+0x24). Most texture modes also give the
// blocks of 16 cells round the brushed ones their tile for that texture
// layer: RVA26ffa9 (ECX x, EDX z, then the layer and the tile 0-15 on the
// stack) writes it, RVA26ffe7 (ECX x, EDX z, the layer on the stack; EAX)
// reads it. Both records grow by their own Add
// (RVA110df8 and RVA111e6e, stdcall, the four ints), the texture one to
// whole blocks of 16 cells. The callers pop the stack arguments; the
// ground is rebuilt by the same RVA272581.
//
// A hook calls Brush in the place of its page's indirect call: Brush runs
// the editor's brush, then the observer copies the cells with the same
// calls, so the copies join the stroke's undo (Ctrl+Z takes them back with
// it).
enum Page { kHEIGHT, kCOLOUR, kTEXTURE, kPAGES };
struct Site { DWORD call, brush, cells, undo; };
inline constexpr Site kSITE[kPAGES] = {
    {0x10abc2,0x48b494,0x48b478,0x48b41c},
    {0x1076d5,0x48b3a4,0x48b384,0x48b380},
    {0x10f5fa,0x48c100,0x48c0dc,0x48c0d8},
};
constexpr DWORD kWORLD=0x45d730;
constexpr DWORD kGET=0x27254d,kSET=0x270002,kREBUILD=0x272581,kREFRESH=0x2700dc,kADD=0x1114f5;
constexpr DWORD kCOLOUR_GET=0x2701fb,kCOLOUR_SET=0x270228,kCOLOUR_ADD=0x110df8;
constexpr DWORD kWEIGHT_GET=0x26ff3d,kWEIGHT_SET=0x26ff5d,kTEXTURE_ADD=0x111e6e,kTILE_GET=0x26ffe7,kTILE_SET=0x26ffa9;

inline bool Matches(const unsigned char* at,const unsigned char* bytes,size_t size) {
    return vrv::messages::Readable(at,size) && !std::memcmp(at,bytes,size);
}
// The calls a page's copies make, by their first bytes.
inline bool PageCalls(const unsigned char* image,int page) {
    const unsigned char rebuild[]={0x55,0x8b,0xec,0x83,0xec,0x0c,0x53,0x8b,0x5d,0x08};
    if(!Matches(image+kREBUILD,rebuild,sizeof(rebuild))) return false;
    if(page==kHEIGHT) {
        const unsigned char get[]={0x56,0x57,0x8b,0xf2,0x8b,0xf9,0xe8};
        const unsigned char set[]={0x55,0x8b,0xec,0x83,0xec,0x0c,0x53,0x56,0x57,0x0f,0x28,0xc2};
        const unsigned char refresh[]={0x55,0x8b,0xec,0x51,0xf3,0x0f,0x10,0x0d};
        const unsigned char add[]={0x55,0x8b,0xec,0x83,0xec,0x28,0x53,0x8b,0xd9};
        return Matches(image+kGET,get,sizeof(get)) && Matches(image+kSET,set,sizeof(set)) &&
            Matches(image+kREFRESH,refresh,sizeof(refresh)) && Matches(image+kADD,add,sizeof(add));
    }
    if(page==kCOLOUR) {
        const unsigned char get[]={0x55,0x8b,0xec,0x56,0x8b,0xf2,0x8b,0x55,0x08,0x57};
        const unsigned char set[]={0x55,0x8b,0xec,0x83,0xec,0x10,0x53,0x56,0x8b,0xc1};
        const unsigned char add[]={0x55,0x8b,0xec,0x83,0xec,0x30,0x53,0x8b,0x1d};
        return Matches(image+kCOLOUR_GET,get,sizeof(get)) && Matches(image+kCOLOUR_SET,set,sizeof(set)) &&
            Matches(image+kCOLOUR_ADD,add,sizeof(add));
    }
    const unsigned char get[]={0x55,0x8b,0xec,0xff,0x75,0x08,0x8b,0xc2,0x83,0xe0,0x0f};
    const unsigned char set[]={0x55,0x8b,0xec,0x51,0x53,0x56,0x57,0xff,0x75,0x08,0x8b,0xda};
    const unsigned char add[]={0x55,0x8b,0xec,0x83,0xec,0x24,0x53,0x8b,0x1d};
    const unsigned char tileGet[]={0x55,0x8b,0xec,0xe8},tileGetNibble[]={0x8b,0x80,0x58,0x0b,0x00,0x00,0xd3,0xe8,0x83,0xe0,0x0f};
    const unsigned char tileSet[]={0x55,0x8b,0xec,0x56,0x57,0x8b,0xf2,0x8b,0xf9,0xe8};
    return Matches(image+kWEIGHT_GET,get,sizeof(get)) && Matches(image+kWEIGHT_SET,set,sizeof(set)) &&
        Matches(image+kTEXTURE_ADD,add,sizeof(add)) && Matches(image+kTILE_GET,tileGet,sizeof(tileGet)) &&
        Matches(image+kTILE_GET+0xe,tileGetNibble,sizeof(tileGetNibble)) && Matches(image+kTILE_SET,tileSet,sizeof(tileSet));
}

template<int P>
class BrushHook {
public:
    using Observer=void (*)(int page,int button);
    using Site=vrv::nativepatch::PageTransaction<1,8>;
private:
    inline static BrushHook* instance_=nullptr;
    unsigned char* image_=nullptr;
    Observer observer_=nullptr;
    Site site_{};
    static void __cdecl Brush(int button) {
        BrushHook* self=instance_;
        if(!self||!self->image_) return;
        using Apply=void (__cdecl*)(int);
        const Apply apply=*reinterpret_cast<const Apply*>(self->image_+kSITE[P].brush);
        if(!apply) return;
        apply(button);
        // Read the observer once: a removal on the same thread must not leave
        // this call with a callback that has already been cleared.
        const Observer observer=self->observer_;
        if(observer) observer(P,button);
    }
public:
    BrushHook()=default;
    BrushHook(const BrushHook&)=delete;
    BrushHook& operator=(const BrushHook&)=delete;
    unsigned char* Image() const {return site_.Applied()?image_:nullptr;}
    vrv::nativepatch::State Current() const {return site_.Current();}
    const Site& Transaction() const {return site_;}
    bool Install(HMODULE module,Observer observer) {
        static_assert(sizeof(void*)==4,"Native editor brush hook requires x86");
        if(!observer || (instance_ && instance_!=this)) return false;
        auto* image=vrv::messages::VerifiedImage(module);
        if(!image) return false;
        vrv::nativepatch::LivePage io;
        // A hook left in place (a removal without write access) is rearmed
        // without writing when it is this image's and still verified.
        if(!site_.Idle()) {
            if(site_.Applied()) {
                site_.Recover(io);
                if(site_.Applied() && !site_.Owes() && image_==image && site_.Matches(true)) {
                    instance_=this; observer_=observer;
                    return true;
                }
            }
            // Settles what an earlier failure still owes; a Conflict stays.
            if(!Remove()) return false;
        }
        const DWORD at=kSITE[P].call;
        // The call site, the left/right pushes before it and the pop after,
        // with the absolute pointer at this load's base: the height page
        // pushes 0, the others EBX (0 there).
        const auto pointer=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image+kSITE[P].brush));
        unsigned char call[6]={0xff,0x15};std::memcpy(call+2,&pointer,4);
        const unsigned char heightLeft[]={0x6a,0x00,0xeb,0x0b},pageLeft[]={0x53,0xeb,0x0a},right[]={0x6a,0x01},pop[]={0x59};
        const bool left=P==kHEIGHT ? Matches(image+at-15,heightLeft,sizeof(heightLeft)) : Matches(image+at-13,pageLeft,sizeof(pageLeft));
        if(!Matches(image+at,call,6) || !left || !Matches(image+at-2,right,2) || !Matches(image+at+6,pop,1) || !PageCalls(image,P))
            return false;
        MEMORY_BASIC_INFORMATION region={};
        if(!VirtualQuery(image+at,&region,sizeof(region)) ||
           !(region.Protect&(PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return false;
        // The callback lives in the pinned DLL; there is no trampoline to free
        // (D4): the patch is a CALL to it.
        HMODULE owner=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&Brush),&owner)) return false;
        unsigned char patch[6]={0xe8,0,0,0,0,0x90};
        const auto relative=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&Brush)-
            reinterpret_cast<std::uintptr_t>(image+at+5));std::memcpy(patch+1,&relative,4);
        const DWORD page=at&~DWORD(0xfff);
        site_.Clear();
        if(!site_.AddKnown(image+page,at-page,call,patch,6)) return false;
        image_=image;instance_=this;observer_=observer;
        if(site_.Apply(io) && !site_.Owes()) return true;
        // A failed install leaves the observer off. The hook itself is only
        // reachable when the transaction kept it applied; keep its image then.
        observer_=nullptr;
        if(!site_.Applied()) {image_=nullptr;if(site_.Idle()) instance_=nullptr;}
        return false;
    }
    // True once the site holds its stock bytes and nothing is owed. A failure
    // keeps the site (and its debts) for the next Remove or Install.
    bool Remove() {
        observer_=nullptr;
        if(site_.Idle()) {image_=nullptr;instance_=nullptr;return true;}
        vrv::nativepatch::LivePage io;
        const bool settled=site_.Revert(io) && site_.Idle();
        if(settled) {image_=nullptr;instance_=nullptr;}
        return settled;
    }
};
inline BrushHook<kHEIGHT> heightBrush;
inline BrushHook<kCOLOUR> colourBrush;
inline BrushHook<kTEXTURE> textureBrush;

// The engine's own ground calls, at their registers (above).
inline bool Ground(int x,int z) {return static_cast<unsigned>(x+0x800)<=0xfff && static_cast<unsigned>(z+0x800)<=0xfff;}
__declspec(noinline) inline float Height(const unsigned char* image,int x,int z) {
    const void* code=image+kGET;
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
    const void* code=image+kSET;
    __asm {
        mov ecx,x
        mov edx,z
        movss xmm2,height
        call code
    }
}
__declspec(noinline) inline unsigned Colour(const unsigned char* image,int x,int z) {
    const void* code=image+kCOLOUR_GET;
    unsigned colour=0;
    __asm {
        push z
        lea ecx,colour
        mov edx,x
        call code
        add esp,4
    }
    return colour;
}
__declspec(noinline) inline void SetColour(const unsigned char* image,int x,int z,unsigned colour) {
    const void* code=image+kCOLOUR_SET;
    __asm {
        push colour
        mov ecx,x
        mov edx,z
        call code
        add esp,4
    }
}
__declspec(noinline) inline int Weight(const unsigned char* image,int x,int z,int texture) {
    const void* code=image+kWEIGHT_GET;
    int weight=0;
    __asm {
        push texture
        mov ecx,x
        mov edx,z
        call code
        add esp,4
        mov weight,eax
    }
    return weight&0xff;
}
__declspec(noinline) inline void SetWeight(const unsigned char* image,int x,int z,int texture,int weight) {
    const void* code=image+kWEIGHT_SET;
    __asm {
        push weight
        push texture
        mov ecx,x
        mov edx,z
        call code
        add esp,8
    }
}
__declspec(noinline) inline int Tile(const unsigned char* image,int x,int z,int layer) {
    const void* code=image+kTILE_GET;
    int tile=0;
    __asm {
        push layer
        mov ecx,x
        mov edx,z
        call code
        add esp,4
        mov tile,eax
    }
    return tile&0xf;
}
__declspec(noinline) inline void SetTile(const unsigned char* image,int x,int z,int layer,int tile) {
    const void* code=image+kTILE_SET;
    __asm {
        push tile
        push layer
        mov ecx,x
        mov edx,z
        call code
        add esp,8
    }
}
__declspec(noinline) inline void Rebuild(const unsigned char* image,int x0,int z0,int x1,int z1) {
    const void* code=image+kREBUILD;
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
    reinterpret_cast<Refresh>(const_cast<unsigned char*>(image)+kREFRESH)(*reinterpret_cast<const int*>(image+kWORLD));
}
// The stroke's undo record of the page; null without a stroke.
inline unsigned char* Record(unsigned char* image,int page) {
    unsigned char* record=*reinterpret_cast<unsigned char* const*>(image+kSITE[page].undo);
    return record && vrv::messages::Readable(record,page==kTEXTURE ? 0x34 : 0x18) ? record : nullptr;
}
// The texture the texture page's stroke paints; -1 without a stroke.
inline int StrokeTexture(unsigned char* image) {
    const unsigned char* record=Record(image,kTEXTURE);
    return record ? *reinterpret_cast<const int*>(record+0x24) : -1;
}
// The stroke's undo record keeps the old values of these cells; false
// without a record (no stroke). A record is the box round all it keeps
// (x0, z0, x1, z1 at +4, its values at +0x14; the texture record's box at
// +0x14, its values at +0x28): Add makes it again round the new cells,
// reading the ones it lacks, so cells inside it are left alone.
inline bool KeepForUndo(unsigned char* image,int page,const int cells[4]) {
    unsigned char* record=Record(image,page);
    if(!record) return false;
    const int box=page==kTEXTURE ? 0x14 : 4,values=page==kTEXTURE ? 0x28 : 0x14;
    const int* kept=reinterpret_cast<const int*>(record+box);
    if(*reinterpret_cast<void* const*>(record+values) && kept[0]<=cells[0] && kept[1]<=cells[1] && kept[2]>=cells[2] &&
       kept[3]>=cells[3]) return true;
    if(page==kHEIGHT) {
        using Add=void (__thiscall*)(void*,const int*);
        reinterpret_cast<Add>(image+kADD)(record,cells);
    } else {
        using Add=void (__stdcall*)(const int*);
        reinterpret_cast<Add>(image+(page==kCOLOUR ? kCOLOUR_ADD : kTEXTURE_ADD))(cells);
    }
    return true;
}
} }
