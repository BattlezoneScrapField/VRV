#pragma once
// Another file into a font the engine already made (T-694): the two steps of
// its own reload-all 0x319092 (each resize and each mission load), for one
// font, so the Font Tool's choice shows at once. Each interface role has an
// object in each of the two font trees. The loader writes the rows only of the
// glyphs its file has, so the old font's rows are cleared first; it takes any
// name and asserts on a short file, so only a complete file goes in. A name the
// active stream cannot see leaves the font without its atlas: text as blocks.
#include <cstring>
#include <string>
#include "EngineMessages.h"

namespace vrv { namespace fontswap {
constexpr DWORD FreeRva=0x319dde,LoadRva=0x31a27d;
constexpr int Trees=2;
constexpr DWORD TreeRvas[Trees]={0xa861870,0xa861868};
// Node: +0 name's hash, +4 value, +8 smaller hash, +0xc larger. Font = value + 0x118.
constexpr size_t NodeBytes=0x14,ObjectOffset=0x118;
constexpr size_t WidthsOffset=0x320,WidthsBytes=0x100,RowsOffset=0x420,RowsBytes=0x2800;
constexpr size_t FileOffset=0x2c20,FileBytes=0x100,FontBytes=0x2d24;
constexpr int MaxDepth=64;

// The engine's hash of each role's name, read from its trees.
struct RoleHash {const char* name;unsigned hash;};
inline constexpr RoleHash RoleHashes[]={{"LARGE",0x858527b6},{"MEDIUM",0xc111ee37},{"SMALL",0xfccb00d0},{"TINY",0x06c5a76f},{"SYSTEM",0xf81d1051}};
// VRVFONTSAFE, the Font Tool's own name, in both trees (T-694 trees-*.txt).
inline constexpr unsigned SafeHash=0x5631f60d;
// The engine's separate target-name font in the second tree (key bgmm_16,BMF);
// it is not one of the five roles (T-694 trees-mission.txt).
inline constexpr unsigned Bgmm16Hash=0xcb9adbecu;
inline unsigned HashOf(const char* role) {
    for(const auto& known:RoleHashes)if(!std::strcmp(known.name,role))return known.hash;
    return 0;
}

// The reload-all routine names all of it: both trees, both calls and the fields.
struct Push {DWORD rva,value;};
inline constexpr Push Pushes[]={{0x3190af,TreeRvas[0]},{0x319134,TreeRvas[1]}};
struct Call {DWORD rva,target;};
inline constexpr Call Calls[]={{0x3190fa,FreeRva},{0x319117,LoadRva},{0x31917f,FreeRva},{0x31919c,LoadRva}};
struct Exact {DWORD rva;unsigned char bytes[6];};
inline constexpr Exact Fields[]={{0x3190f4,{0x81,0xc1,0x18,0x01,0x00,0x00}},{0x319110,{0x8d,0x81,0x20,0x2c,0x00,0x00}}}; // add ecx,0x118; lea eax,[ecx+0x2c20]
inline unsigned Word(const unsigned char* at){unsigned value=0;std::memcpy(&value,at,4);return value;}
inline unsigned Address(const void* at){return static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(at));}
inline bool Proven(const unsigned char* image) {
    for(const auto& push:Pushes){const auto* at=image+push.rva;
        if(!messages::Readable(at,5)||at[0]!=0x68||Word(at+1)!=Address(image+push.value))return false;}
    for(const auto& call:Calls){const auto* at=image+call.rva;
        if(!messages::Readable(at,5)||at[0]!=0xe8||Address(at+5)+Word(at+1)!=Address(image+call.target))return false;}
    for(const auto& field:Fields)
        if(!messages::Readable(image+field.rva,6)||std::memcmp(image+field.rva,field.bytes,6))return false;
    return true;
}
inline unsigned char* Image(HMODULE module=GetModuleHandleW(nullptr)) {
    auto* image=messages::VerifiedImage(module);
    return image&&Proven(image)?image:nullptr;
}
// The role's font in a tree, or null.
inline unsigned char* Find(const unsigned char* image,int tree,unsigned hash) {
    if(!hash||tree<0||tree>=Trees||!messages::Readable(image+TreeRvas[tree],4))return nullptr;
    const unsigned char* node=reinterpret_cast<const unsigned char*>(static_cast<std::uintptr_t>(Word(image+TreeRvas[tree])));
    for(int depth=0;node&&depth<MaxDepth;++depth) {
        if(!messages::Readable(node,NodeBytes))return nullptr;
        const unsigned key=Word(node);
        if(key==hash) {
            const unsigned value=Word(node+4);
            if(!value)return nullptr;
            auto* font=reinterpret_cast<unsigned char*>(static_cast<std::uintptr_t>(value))+ObjectOffset;
            return messages::Readable(font,FontBytes)?font:nullptr;
        }
        node=reinterpret_cast<const unsigned char*>(static_cast<std::uintptr_t>(Word(node+(hash<key?8:0xc))));
    }
    return nullptr;
}
inline std::string FileOf(const unsigned char* font) {
    const char* at=reinterpret_cast<const char*>(font+FileOffset);
    return std::string(at,strnlen(at,FileBytes));
}
// The font reads File again. False: the file was not found, and no atlas now.
inline bool Reload(unsigned char* image,unsigned char* font,const char* file) {
    using Free=void(__thiscall*)(void*);
    using Load=bool(__thiscall*)(void*,const char*);
    std::memset(font+WidthsOffset,0,WidthsBytes);
    std::memset(font+RowsOffset,0,RowsBytes);
    reinterpret_cast<Free>(image+FreeRva)(font);
    return reinterpret_cast<Load>(image+LoadRva)(font,file);
}
} }
