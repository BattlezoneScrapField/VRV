#pragma once
#include "EngineMessages.h"
#include <algorithm>
#include <cmath>

namespace vrv { namespace buildprogress {
// Recorded public185 carrier and native calculations: docs/engine/PRODUCTION-PROGRESS.md.
// UI observation only. No queue, producer, command or simulation state is written.
struct Site {DWORD rva;unsigned char bytes[48];size_t size;};
inline constexpr Site ReaderSites[]={
    {0x156c88,{0x56,0xe8,0x23,0xa2,9,0,0x8b,0xf0,0x85,0xf6,0x74,0x0f},12},
    {0xd2230,{0x8b,0x82,0x78,4,0,0,0x8b,0x40,0x20,0x3d,0x52,0x4d,0x52,0x41,0x74,0x3b,0x3d,0x54,0x53,0x4e,0x43,0x74,0x2c,0x3d,0x54,0x54,0x4e,0x43,0x74,0x1d,0x3d,0x54,0x43,0x41,0x46,0x74,0x0b,0x3d,0x43,0x59,0x43,0x52,0x74,4},44},
    {0x14ca00,{0xf3,0x0f,0x10,0x9e,0x80,8,0,0,0xf3,0x0f,0x10,0x87,0x70,6,0,0,0x0f,0x2f,0xd8,0x72,0x0c,0x8b,6,0x8b,0xce,0xff,0x90,0x18,2,0,0,0xeb,0x2a,0x8b,0x8e,0xe8,2,0,0,0xf3,0x0f,0x5e,0xd8},43},
    {0x138a84,{0xf3,0x0f,0x10,0x9e,0x54,9,0,0,0xf3,0x0f,0x58,0x5d,8,0x8b,0x86,0x34,9,0,0,0x59,0xf3,0x0f,0x11,0x9e,0x54,9,0,0,0xf3,0x0f,0x10,0x80,0x70,6,0,0,0x0f,0x2f,0xd8},39},
    {0xb8b8f,{0xf3,0x0f,0x10,0x9e,0x24,0x0a,0,0,0xf3,0x0f,0x58,0x5d,8,0x8b,0x86,4,0x0a,0,0,0x59,0xf3,0x0f,0x11,0x9e,0x24,0x0a,0,0,0xf3,0x0f,0x10,0x80,0x70,6,0,0,0x0f,0x2f,0xd8},39},
    {0x12b14a,{0xf3,0x0f,0x58,0x86,0x74,8,0,0,0x8d,0x8e,0x60,8,0,0,0xf3,0x0f,0x11,0x86,0x74,8,0,0,0xe8,0x97,0x56,0xee,0xff,0x8b,0,0x0f,0x2f,0x80,0x70,6,0,0},36},
    {0x19bdb5,{0x57,0x89,0x46,0x68,0xe8,0xbe,0xee,0,0,0x8b,0xd0,0x89,0x5e,0x70,0x89,0x56,0x6c,0x89,0x5e,0x74,0x89,0x5e,0x7c,0x89,0x5e,0x78},26},
    {0x107fc,{0x8b,1,0x56,0x8b,0x71,0x0c,0x85,0xc0,0x75,4,0x33,0xd2,0xeb,2,0x8b,0x10,0x8b,0x42,8,0x8b,0xce,0xc1,0xe9,2,0x83,0xe6,3,0x48,0x23,0xc8,0x8b,0x42,4,0x8b,4,0x88,0x8d,4,0xb0,0x5e,0xc3},41}
};
inline unsigned char* VerifiedReader(HMODULE module) {
    if(!module) return nullptr;
    static HMODULE verifiedLive=nullptr;
    if(module==verifiedLive && module==GetModuleHandleW(nullptr))
        return reinterpret_cast<unsigned char*>(module);
    auto* image=messages::VerifiedImage(module);if(!image) return nullptr;
    for(const auto& site:ReaderSites)
        if(!messages::Readable(image+site.rva,site.size) || std::memcmp(image+site.rva,site.bytes,site.size)) return nullptr;
    if(!messages::Readable(image+0x19bd98,5) || image[0x19bd98]!=0xbe ||
       *reinterpret_cast<unsigned char* const*>(image+0x19bd99)!=image+0x827770 ||
       !messages::Readable(image+0x39a250,11) || std::memcmp(image+0x39a250,"~1234567890",11)) return nullptr;
    if(module==GetModuleHandleW(nullptr)) verifiedLive=module;
    return image;
}
template<class T> inline bool Read(const unsigned char* object,size_t offset,T& value) {
    const auto address=reinterpret_cast<std::uintptr_t>(object);
    if(!address || offset>UINTPTR_MAX-address || sizeof(T)>UINTPTR_MAX-(address+offset)) return false;
    const auto* source=reinterpret_cast<const void*>(address+offset);
    if(!messages::Readable(source,sizeof(T))) return false;
    std::memcpy(&value,source,sizeof(T));return true;
}
inline const unsigned char* Front(const unsigned char* object,size_t deque) {
    const unsigned char *proxy=nullptr,*owner=nullptr,*map=nullptr,*block=nullptr,*recipe=nullptr;
    unsigned first=0,capacity=0;
    if(!Read(object,deque,proxy) || !Read(proxy,0,owner) || !Read(owner,4,map) ||
       !Read(owner,8,capacity) || !capacity || capacity>(1u<<20) || (capacity&(capacity-1)) ||
       !Read(object,deque+12,first) || !Read(map,((first>>2)&(capacity-1))*4,block) ||
       !Read(block,(first&3)*4,recipe)) return nullptr;
    return recipe;
}
inline bool SameRecipe(const unsigned char* item,const unsigned char* recipe) {
    if(item==recipe) return true;
    // Native runtime copies have distinct identities (apserv_vsr:1) but
    // retain their source ODF at +0x60. Automatic Build resolves the original
    // class while the command menu may hold that copy. Never use unitName:
    // unrelated recipes can share a displayed/localized label.
    unsigned itemTag=0,recipeTag=0;
    char itemFile[64]{},recipeFile[64]{};
    if(!Read(item,0x20,itemTag) || !Read(recipe,0x20,recipeTag) || itemTag!=recipeTag ||
       !Read(item,0x60,itemFile) || !Read(recipe,0x60,recipeFile)) return false;
    const auto* itemEnd=static_cast<const char*>(std::memchr(itemFile,0,sizeof(itemFile)));
    const auto* recipeEnd=static_cast<const char*>(std::memchr(recipeFile,0,sizeof(recipeFile)));
    if(!itemEnd || !recipeEnd || itemEnd-itemFile<=4 || recipeEnd-recipeFile<=4 ||
       _stricmp(itemEnd-4,".odf") || _stricmp(recipeEnd-4,".odf")) return false;
    return _stricmp(itemFile,recipeFile)==0;
}
// rows use the displayed numeric key, including key zero at rows[0].
// The native record order is '~1234567890'; tilde is never a recipe row.
inline bool ReadRows(HMODULE module,int producerHandle,float (&rows)[10],bool* matchedRow=nullptr) {
    if(matchedRow) *matchedRow=false;
    std::fill(rows,rows+10,0.0f);
    auto* image=VerifiedReader(module);if(!image || !producerHandle) return false;
    using Lookup=unsigned char* (__fastcall*)(int);
    auto* object=reinterpret_cast<Lookup>(image+0x156c88)(producerHandle);
    unsigned flags=0,tag=0;const unsigned char* cls=nullptr;
    if(!Read(object,0x2e8,flags) || (flags&0x400) || !Read(object,0x478,cls) || !Read(cls,0x20,tag)) return false;
    size_t recipeOffset=0,elapsedOffset=0,activeOffset=0,countOffset=0;
    switch(tag) {
    case 0x46414354:case 0x52435943: recipeOffset=0x86c;countOffset=0x87c;elapsedOffset=0x880;activeOffset=0x888;break;
    case 0x41524d52: recipeOffset=0x860;countOffset=0x870;elapsedOffset=0x874;activeOffset=0x878;break;
    case 0x434e5354: recipeOffset=0x934;elapsedOffset=0x954;activeOffset=0x949;break;
    case 0x434e5454: recipeOffset=0xa04;elapsedOffset=0xa24;activeOffset=0xa19;break;
    default:return false;
    }
    unsigned char active=0;float elapsed=0,duration=0;const unsigned char* recipe=nullptr;
    if(!Read(object,activeOffset,active) || !active || !Read(object,elapsedOffset,elapsed)) return false;
    if(countOffset) {
        int count=0;if(!Read(object,countOffset,count) || count<=0 || count>4096) return false;
        recipe=Front(object,recipeOffset);
    } else if(!Read(object,recipeOffset,recipe)) return false;
    if(!recipe || !Read(recipe,0x670,duration) || !std::isfinite(elapsed) || elapsed<0 ||
       !std::isfinite(duration) || duration<=0) return false;
    const float fraction=(std::min)(elapsed/duration,1.0f);
    bool matched=false;
    for(int key=0;key<10;++key) {
        const auto* row=image+0x827770+(key?key:10)*0x84;
        const unsigned char* item=nullptr;unsigned kind=0;
        if(Read(row,0x6c,item) && Read(row,0x70,kind) && kind==0 && SameRecipe(item,recipe)) {
            rows[key]=fraction;
            matched=true;
        }
    }
    if(matchedRow) *matchedRow=matched;
    return true;
}
} }
