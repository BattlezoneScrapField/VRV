#pragma once
#include "EngineMessages.h"
#include <cmath>
#include <cstdint>
#include <cstring>

namespace vrv { namespace radargrid {
// Public185 cockpit terrain grid. Copies are made from the verified loaded
// engine, never distributed game code. Contact/blip rendering is untouched.
constexpr DWORD GridRva=0x199102,CallRva=0x199964;
constexpr size_t GridBytes=1575,PageBytes=4096,ConstantsOffset=2048;
constexpr DWORD ScaleRva=0x51acb0,InverseRva=0x51ace4,RadiusRva=0x48ed54;
constexpr unsigned OriginalDigest=0x381bbec5;
enum Density { Sparse=0,Standard=1,Dense=2 };
inline int Normalize(int value) {return value>=Sparse&&value<=Dense?value:Standard;}
inline float Ratio(int value) {return value==Sparse?0.5f:value==Dense?2.0f:1.0f;}
inline bool Scales(float step,float inverse) {
    return std::isfinite(step)&&std::isfinite(inverse)&&step>0&&inverse>0&&
        step<65536&&inverse<65536&&std::fabs(step*inverse-1.0f)<0.001f;
}
inline bool Fits(float radius,float inverse,int density) {
    if(!std::isfinite(radius)||!std::isfinite(inverse)||radius<=0||inverse<=0) return false;
    // Include both rounded endpoints and a spare cell on either side. The
    // native reservation truncates its vertex count to 16 bits.
    const double side=std::ceil(2.0*radius*inverse*Ratio(density))+3.0;
    return side<=244.0 && side*side<=60000.0;
}
inline constexpr unsigned short Relocations[]={
    33,41,52,97,145,187,214,222,233,245,252,259,294,317,325,333,341,
    356,368,385,393,401,416,428,445,453,461,476,491,516,524,532,
    547,559,797,812,820,856,864,893,904,915,927,935,947,955,968,
    1003,1030,1069,1089,1098,1106,1243,1368,1383,1398,1502,1507,
    1513,1517,1523,1527,1533,1543,1553
};
struct Call {unsigned short offset;DWORD target;};
inline constexpr Call Calls[]={
    {308,0xe881},{627,0x2c73f0},{642,0x2cd580},{674,0x2c7680},
    {713,0x2cdcc0},{1062,0x27254d},{1324,0x2c76c0},{1332,0x2cde60},
    {1342,0x32df68},{1356,0x2c9290},{1478,0x2c93e0},{1483,0x2c9500},
    {1492,0x2c76c0},{1558,0x32d6a8}
};
inline unsigned Word(const unsigned char* at) {unsigned value=0;std::memcpy(&value,at,4);return value;}
inline void Word(unsigned char* at,unsigned value) {std::memcpy(at,&value,4);}
inline unsigned Address(const void* value) {return static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(value));}
inline unsigned Digest(const unsigned char* body,unsigned imageBase) {
    unsigned hash=2166136261U;
    size_t relocation=0;
    for(size_t i=0;i<GridBytes;) {
        if(relocation<sizeof(Relocations)/sizeof(Relocations[0])&&i==Relocations[relocation]) {
            unsigned value=Word(body+i)-imageBase;
            for(unsigned b=0;b<4;++b) {hash=(hash^((value>>(8*b))&255U))*16777619U;}
            i+=4;++relocation;
        } else hash=(hash^body[i++])*16777619U;
    }
    return hash;
}
inline unsigned char* VerifiedGrid(HMODULE module) {
    auto* image=messages::VerifiedImage(module);
    if(!image||!messages::Readable(image+GridRva,GridBytes)||
       !messages::Readable(image+CallRva,5)||Digest(image+GridRva,Address(image))!=OriginalDigest) return nullptr;
    MEMORY_BASIC_INFORMATION region={};
    if(!VirtualQuery(image+GridRva,&region,sizeof(region))||!(region.Protect&
        (PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return nullptr;
    const auto* call=image+CallRva;
    if(call[0]!=0xe8||Address(call+5)+Word(call+1)!=Address(image+GridRva)) return nullptr;
    for(const auto& site:Calls) {
        const auto* at=image+GridRva+site.offset;
        if(at[0]!=0xe8||Address(at+5)+Word(at+1)!=Address(image+site.target)) return nullptr;
    }
    return image;
}

// The caller validates the complete source body first. This helper only
// rewrites known operands in a private, still-writable copy.
inline bool BuildCopy(unsigned char* output,size_t bytes,const unsigned char* body,
                      unsigned imageBase,int density,float step,float inverse) {
    static_assert(sizeof(void*)==4,"Radar grid adapter requires x86");
    if(!output||!body||bytes<PageBytes||Normalize(density)!=density||density==Standard||!Scales(step,inverse)) return false;
    std::memcpy(output,body,GridBytes);
    for(const auto& call:Calls) {
        if(body[call.offset]!=0xe8||Address(body+call.offset+5)+Word(body+call.offset+1)!=imageBase+call.target) return false;
        Word(output+call.offset+1,imageBase+call.target-Address(output+call.offset+5));
    }
    const float ratio=Ratio(density);
    const float values[]={inverse*ratio,step/ratio,16.0f/ratio};
    std::memcpy(output+ConstantsOffset,values,sizeof(values));
    const unsigned reciprocal[]={0x151,0x18d,0x1c9,0x210,0x379,0x3af};
    for(unsigned offset:reciprocal) {
        if(body[offset]!=0xf3||body[offset+1]!=0x0f||body[offset+2]!=0x59||
           Word(body+offset+4)!=imageBase+InverseRva) return false;
        Word(output+offset+4,Address(output+ConstantsOffset));
    }
    const unsigned rowScale=0x328,vertexStep=0x4d7;
    if(body[rowScale]!=0xf3||body[rowScale+2]!=0x59||Word(body+rowScale+4)!=imageBase+ScaleRva||
       body[vertexStep]!=0xf3||body[vertexStep+2]!=0x58||Word(body+vertexStep+4)!=imageBase+0x41d5ac) return false;
    Word(output+rowScale+4,Address(output+ConstantsOffset+4));
    Word(output+vertexStep+4,Address(output+ConstantsOffset+8));
    const unsigned char xShift[]={0xc1,0xe1,4},zShift[]={0xc1,0xe0,4};
    const unsigned char xAdd[]={0x83,0x45,0xdc,16},zAdd[]={0x83,0xc0,16};
    if(std::memcmp(body+0x3d1,xShift,3)||std::memcmp(body+0x313,zShift,3)||
       std::memcmp(body+0x4d2,xAdd,4)||std::memcmp(body+0x4fe,zAdd,3)) return false;
    const unsigned char shift=density==Sparse?5:3;
    output[0x3d3]=output[0x315]=shift;
    output[0x4d5]=output[0x500]=static_cast<unsigned char>(1U<<shift);
    return true;
}

class Adapter {
    using Render=void (__cdecl*)();
    inline static Adapter* active_=nullptr;
    unsigned char* image_=nullptr;
    unsigned char* copies_=nullptr;
    unsigned char original_[5]={},patch_[5]={};
    volatile LONG density_=Standard,limited_=0;
    float inverse_=0;
    static void __cdecl Draw() {
        Adapter* self=active_;
        if(!self||!self->image_) return;
        int density=Normalize(static_cast<int>(self->density_));
        const auto* radius=reinterpret_cast<const float*>(self->image_+RadiusRva);
        const bool limited=density!=Standard&&(!messages::Readable(radius,sizeof(float))||!Fits(*radius,self->inverse_,density));
        if(limited) density=Standard;
        InterlockedExchange(&self->limited_,limited?1:0);
        const auto* selected=density==Standard?self->image_+GridRva:
            self->copies_+(density==Dense?PageBytes:0);
        reinterpret_cast<Render>(const_cast<unsigned char*>(selected))();
    }
    void ReleaseCopies() {if(copies_){VirtualFree(copies_,0,MEM_RELEASE);copies_=nullptr;}}
public:
    Adapter()=default;
    Adapter(const Adapter&)=delete;
    Adapter& operator=(const Adapter&)=delete;
    ~Adapter() {Remove();}
    bool Installed() const {return image_!=nullptr;}
    bool Limited() const {return limited_!=0;}
    int Selected() const {return static_cast<int>(density_);}
    int Effective() const {
        const int density=Normalize(Selected());
        if(!image_||density==Standard) return Standard;
        const auto* radius=reinterpret_cast<const float*>(image_+RadiusRva);
        return messages::Readable(radius,4)&&Fits(*radius,inverse_,density)?density:Standard;
    }
    bool Set(int density,HMODULE module=GetModuleHandleW(nullptr)) {
        if(density!=Normalize(density)) return false;
        if(image_) {
            if(reinterpret_cast<HMODULE>(image_)!=module||!messages::Readable(image_+CallRva,5)||
               std::memcmp(image_+CallRva,patch_,5)) return false;
            InterlockedExchange(&density_,density);InterlockedExchange(&limited_,0);return true;
        }
        if(density==Standard) {density_=Standard;return true;}
        if(active_&&active_!=this) return false;
        auto* image=VerifiedGrid(module);
        if(!image||!messages::Readable(image+ScaleRva,4)||!messages::Readable(image+InverseRva,4)) return false;
        const float step=*reinterpret_cast<const float*>(image+ScaleRva),inverse=*reinterpret_cast<const float*>(image+InverseRva);
        if(!Scales(step,inverse)) return false;
        auto* copies=static_cast<unsigned char*>(VirtualAlloc(nullptr,2*PageBytes,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
        if(!copies) return false;
        if(!BuildCopy(copies,PageBytes,image+GridRva,Address(image),Sparse,step,inverse)||
           !BuildCopy(copies+PageBytes,PageBytes,image+GridRva,Address(image),Dense,step,inverse)) {
            VirtualFree(copies,0,MEM_RELEASE);return false;
        }
        DWORD previous=0;
        if(!VirtualProtect(copies,2*PageBytes,PAGE_EXECUTE_READ,&previous)||
           !FlushInstructionCache(GetCurrentProcess(),copies,2*PageBytes)) {
            VirtualFree(copies,0,MEM_RELEASE);return false;
        }
        HMODULE owner=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&Draw),&owner)) {VirtualFree(copies,0,MEM_RELEASE);return false;}
        auto* call=image+CallRva;
        if(call[0]!=0xe8||Address(call+5)+Word(call+1)!=Address(image+GridRva)||
           Digest(image+GridRva,Address(image))!=OriginalDigest) {VirtualFree(copies,0,MEM_RELEASE);return false;}
        std::memcpy(original_,call,5);patch_[0]=0xe8;
        Word(patch_+1,Address(reinterpret_cast<const void*>(&Draw))-Address(call+5));
        DWORD protection=0;
        if(!VirtualProtect(call,5,PAGE_EXECUTE_READWRITE,&protection)) {VirtualFree(copies,0,MEM_RELEASE);return false;}
        image_=image;copies_=copies;inverse_=inverse;density_=density;limited_=0;active_=this;
        std::memcpy(call,patch_,5);
        const bool flushed=FlushInstructionCache(GetCurrentProcess(),call,5)!=FALSE;
        DWORD ignored=0;const bool restored=VirtualProtect(call,5,protection,&ignored)!=FALSE;
        if(!flushed||!restored) {Remove();return false;}
        return true;
    }
    bool Remove() {
        if(!image_) {ReleaseCopies();return true;}
        auto* call=image_+CallRva;
        if(!messages::Readable(call,5)||std::memcmp(call,patch_,5)) return false;
        DWORD protection=0;
        if(!VirtualProtect(call,5,PAGE_EXECUTE_READWRITE,&protection)) return false;
        std::memcpy(call,original_,5);
        const bool flushed=FlushInstructionCache(GetCurrentProcess(),call,5)!=FALSE;
        DWORD ignored=0;const bool restored=VirtualProtect(call,5,protection,&ignored)!=FALSE;
        if(!flushed||!restored) return false;
        active_=nullptr;image_=nullptr;density_=Standard;limited_=0;inverse_=0;ReleaseCopies();
        return true;
    }
};
inline Adapter renderer;
} }
