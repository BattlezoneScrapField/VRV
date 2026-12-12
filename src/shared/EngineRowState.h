#pragma once
// T-1087: the grey state of a command panel row, for the rows of VRV's own
// panels (public 2.0.185, recorded from the capture; RVAs are image offsets).
// The four low bits of a control's flags (+0x118) choose its colours: the paint
// 0x31de03 reads Foreground/Background/Gradient[flags & 0xf] of the control's
// colour group, and 4 is "disabled mode: inert" (grey in the stock COMMANDTEXT,
// whatever a HUD theme gives it otherwise). The command panel sets it on the
// key, the item, its backgrounds, text and cost of a command that is not
// available: 0x19f99c fastcall(control, mode), flags & ~0x2d | table[mode],
// mode 1 = 0x24 (visible and disabled), 2 = 0x20 (visible).
// Only bit 4 is touched here: showing and hiding stay with IFace_Activate.
#include "EngineBuildProgressUi.h"
#include <cstdio>

namespace vrv { namespace rowstate {

inline constexpr std::uint32_t kDISABLED=4;
inline constexpr size_t kFLAGS=0x118;

inline constexpr buildprogress::UiSite Sites[]={
    // the paint: colour index = flags & 0xf
    {0x31df03,{0x8b,0x8f,0x18,0x01,0x00,0x00,0x83,0xe1,0x0f,0xf6,0xc3,0x40},12},
    // the command panel's own setter of a row's state
    {0x19f9a5,{0xf7,0xd0,0x21,0x81,0x18,0x01,0x00,0x00,0x8b,0x04,0x95},11},
    {0x19f9b4,{0x09,0x81,0x18,0x01,0x00,0x00,0xc3},7}
};

inline constexpr const char* Parts[]={"Key","Item","Item.BG1","Item.BG2","Item.Text","Item.Cost"};

inline constexpr std::uint32_t Flags(std::uint32_t flags,bool available) {
    return available ? flags&~kDISABLED : flags|kDISABLED;
}

inline unsigned char* Image(HMODULE module=GetModuleHandleW(nullptr)) {
    auto* image=buildprogress::VerifiedUiImage(module);
    if(!image) return nullptr;
    static unsigned char* verified=nullptr;
    static unsigned char* refused=nullptr;
    if(image==verified) return image;
    if(image==refused) return nullptr;
    for(const auto& site:Sites)
        if(!messages::Readable(image+site.rva,site.size) || std::memcmp(image+site.rva,site.bytes,site.size)) {
            refused=image;
            return nullptr;
        }
    verified=image;
    return image;
}

using Lookup=unsigned char* (__stdcall*)(const char*,void*);
inline std::uint32_t* FlagsOf(unsigned char* image,const char* row,const char* part) {
    char path[96];
    if(std::snprintf(path,sizeof(path),"|%s.%s",row,part)>=static_cast<int>(sizeof(path))) return nullptr;
    auto* control=reinterpret_cast<Lookup>(image+0x326e78)(path,nullptr);
    if(!control || !messages::Readable(control,kFLAGS+sizeof(std::uint32_t))) return nullptr;
    return reinterpret_cast<std::uint32_t*>(control+kFLAGS);
}

// row: full control name of a row built like the command panel's own ("Key"
// beside "Item" with its backgrounds, text and cost). False when the engine is
// another one: the row then keeps its usual colours.
inline bool Set(const char* row,bool available) {
    auto* image=Image();
    if(!image || !row || !row[0]) return false;
    int found=0;
    for(const char* part:Parts) if(auto* flags=FlagsOf(image,row,part)) {
        *flags=Flags(*flags,available);
        ++found;
    }
    return found>0;
}

} }
