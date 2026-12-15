#pragma once
#include "EngineMessages.h"
#include "GotoMarker.h"
#include "RadarDensity.h"
#include "NativePatch.h"
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>

namespace vrv { namespace radargrid {
// Public185 cockpit terrain grid. Copies are made from the verified loaded
// engine, never distributed game code. Contact/blip rendering is untouched.
constexpr DWORD GridRva=0x199102,CallRva=0x199964;
constexpr size_t GridBytes=1575,PageBytes=4096,ConstantsOffset=2048;
constexpr DWORD ScaleRva=0x51acb0,InverseRva=0x51ace4,RadiusRva=0x48ed54;
constexpr unsigned OriginalDigest=0x381bbec5;
// The grid is drawn in blocks of 1<<shift cells: Sparse steps 32 cells, Dense 8.
// A percent names the density against the stock grid; the slider's whole range
// is four times sparser to four times denser, and a percent between two of
// these stops is rounded to the nearer one.
enum Density { Sparsest=kRadarDensityStops[0],Sparse=kRadarDensityStops[1],Standard=kRadarDensityStops[2],Dense=kRadarDensityStops[3],Densest=kRadarDensityStops[4] };
// The airborne line is drawn the way the grid draws its lines. VerifiedGrid's
// digest covers every call and global below, since the grid body names them all.
constexpr DWORD CentreRva=0x825dd4,ViewScaleRva=0x48ed50;
constexpr DWORD RedRva=0x48b354,GreenRva=0x45d5dd,BlueRva=0x45d5dc;
constexpr DWORD LineEffectRva=0x5fc09c,LineFlagsRva=0x5fc304,LineMaskRva=0x4661c4;
constexpr DWORD ColourRva=0xe881,VertexRoomRva=0x2c73f0,IndexRoomRva=0x2cd580;
constexpr DWORD VerticesRva=0x2c7680,UnlockVerticesRva=0x2c76c0,IndicesRva=0x2cdcc0,UnlockIndicesRva=0x2cde60;
constexpr DWORD AllocateRva=0x32df68,ConstructRva=0x2c9290,RangeRva=0x2c93e0,FinishRva=0x2c9500,HeightRva=0x27254d;
// Hover craft ride about two metres up and slopes pass under them: this much
// clear air under the player is what counts as airborne.
constexpr float kAirborneMetres=4.0f;
// The radar is a tilted disc: on screen a line straight down leaves it at about
// 0.36 of the range (rim 0.357 as high as wide, seen in the game at 400 m up).
constexpr float kLineReach=0.33f;
struct LineVertex {float x,y,z,r,g,b,a;};
static_assert(sizeof(LineVertex)==28,"the grid's vertex layout");
inline bool Airborne(float height,float ground) {
    return std::isfinite(height)&&std::isfinite(ground)&&height-ground>=kAirborneMetres;
}
// The line's foot: the ground, or the rim of the disc when the ground is further
// down than the disc can show.
inline float LineFoot(float height,float ground,float radius) {
    return std::isfinite(radius)&&radius>0&&height-ground>radius*kLineReach?height-radius*kLineReach:ground;
}
// The five stops and the nearest-stop rule live in RadarDensity.h, shared with
// the settings pages (a settings rule, not a native detail).
inline constexpr auto &kStops=kRadarDensityStops;
inline int Normalize(int value) {return RadarDensityStop(value);}
inline float Ratio(int value) {return static_cast<float>(Normalize(value))*0.01f;}
// The grid's line stepping, one level a stop: 64, 32, 16, 8 and 4 cells.
inline int Shift(int value) {const int percent=Normalize(value);return percent==Sparsest?6:percent==Sparse?5:percent==Dense?3:percent==Densest?2:4;}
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
inline float GroundHeight(const unsigned char* image,int x,int z) {
    const void* function=image+HeightRva;float height=0;
    __asm {
        mov ecx,x
        mov edx,z
        call function
        movss height,xmm0
    }
    return height;
}
inline LineVertex* LineVerticesCount(const unsigned char* image,int count,int* first,int* handle) {
    const void* function=image+VerticesRva;LineVertex* result=nullptr;
    __asm {
        push 0
        mov eax,handle
        push eax
        mov eax,first
        push eax
        push 7
        mov edx,28
        mov ecx,count
        call function
        add esp,16
        mov result,eax
    }
    return result;
}
inline std::uint16_t* LineIndicesCount(const unsigned char* image,int count,int* first,int* handle) {
    const void* function=image+IndicesRva;std::uint16_t* result=nullptr;
    __asm {
        mov eax,handle
        push eax
        mov edx,first
        mov ecx,count
        call function
        add esp,4
        mov result,eax
    }
    return result;
}
inline LineVertex* LineVertices(const unsigned char* image,int* first,int* handle) {
    return LineVerticesCount(image,2,first,handle);
}
inline std::uint16_t* LineIndices(const unsigned char* image,int* first,int* handle) {
    return LineIndicesCount(image,2,first,handle);
}
// White dashed unit routes + bright green '+' destination markers projected
// inside the 3D tilted Cockpit Radar terrain disc. Pure presentation.
inline bool SubmitRadarRoutes(unsigned char* image,float cellsPerMetre) {
    using VertexRoom=bool(__fastcall*)(int);
    using Unlock=void(__fastcall*)(int);
    radarroutes::Settings settings{};
    radarroutes::CopySettings(settings);
    if(!settings.cockpitOn||settings.showMode==0) return false;
    if(!radarroutes::HasRoutes()) return false;
    static thread_local radarroutes::Snapshot snap;
    radarroutes::Copy(snap);
    if(snap.count<=0) return false;
    const auto* centre=reinterpret_cast<const float*>(image+CentreRva);
    const float scale=*reinterpret_cast<const float*>(image+ViewScaleRva);
    const float radius=*reinterpret_cast<const float*>(image+RadiusRva);
    if(!std::isfinite(centre[0])||!std::isfinite(centre[1])||!std::isfinite(centre[2])||
       !std::isfinite(scale)||scale<=0||!std::isfinite(radius)||radius<=1.0f) return false;
    static thread_local std::vector<gotomarker::Line3D> lines;
    gotomarker::BuildCockpitRadarRoutes(snap,centre[0],centre[2],radius,lines,settings,1024);
    if(lines.empty()) return false;
    const int numLines=static_cast<int>(lines.size());
    const int numVerts=numLines*2;
    if(!reinterpret_cast<VertexRoom>(image+VertexRoomRva)(numVerts)||
       !reinterpret_cast<VertexRoom>(image+IndexRoomRva)(numVerts)) return false;
    int firstVertex=0,vertexBuffer=0,firstIndex=0,indexBuffer=0;
    auto* vertices=LineVerticesCount(image,numVerts,&firstVertex,&vertexBuffer);
    if(!vertices||!vertexBuffer) return false;
    const float lift=static_cast<float>((std::clamp)(settings.cockpitLiftM,0,20));
    auto groundY=[image,cellsPerMetre,lift](float wx,float wz) {
        const float y=GroundHeight(image,static_cast<int>(std::floor(wx*cellsPerMetre+0.5f)),
            static_cast<int>(std::floor(wz*cellsPerMetre+0.5f)));
        return std::isfinite(y)?y+lift:lift;
    };
    for(int i=0;i<numLines;++i) {
        const auto& l=lines[static_cast<size_t>(i)];
        vertices[i*2]={l.x1,groundY(l.x1,l.z1),l.z1,l.r,l.g,l.b,l.a};
        vertices[i*2+1]={l.x2,groundY(l.x2,l.z2),l.z2,l.r,l.g,l.b,l.a};
    }
    reinterpret_cast<Unlock>(image+UnlockVerticesRva)(vertexBuffer);
    auto* indices=LineIndicesCount(image,numVerts,&firstIndex,&indexBuffer);
    if(!indices||!indexBuffer) return false;
    for(int i=0;i<numVerts;++i) indices[i]=static_cast<std::uint16_t>(i);
    reinterpret_cast<Unlock>(image+UnlockIndicesRva)(indexBuffer);
    auto* item=static_cast<unsigned char*>(reinterpret_cast<void*(__stdcall*)(unsigned)>(image+AllocateRva)(0x140));
    if(!item) return false;
    item=static_cast<unsigned char*>(reinterpret_cast<void*(__thiscall*)(void*)>(image+ConstructRva)(item));
    if(!item) return false;
    *reinterpret_cast<unsigned*>(item+0x24)=0;
    *reinterpret_cast<unsigned*>(item+0xac)=*reinterpret_cast<const unsigned*>(image+LineEffectRva);
    item[0x20]=1;
    *reinterpret_cast<unsigned*>(item+0x110)=(*reinterpret_cast<const unsigned*>(image+LineFlagsRva)|0x8065281cU)&*reinterpret_cast<const unsigned*>(image+LineMaskRva);
    const float matrix[16]={scale,0,0,0, 0,scale,0,0, 0,0,scale,0, -centre[0]*scale,-centre[1]*scale,-centre[2]*scale,1};
    std::memcpy(item+0xd0,matrix,sizeof(matrix));
    reinterpret_cast<void(__thiscall*)(void*,int,int,int,void*,int,int,int)>(image+RangeRva)(item,vertexBuffer,indexBuffer,firstVertex,item,numVerts,firstIndex,numLines);
    reinterpret_cast<void(__thiscall*)(void*)>(image+FinishRva)(item);
    return true;
}
// A line straight down from the player, in the radar's own colour at full
// strength, under the matrix the grid uses (metres here, so scale s on all axes).
inline bool SubmitAirLine(unsigned char* image,float cellsPerMetre) {
    using VertexRoom=bool(__fastcall*)(int);
    using Unlock=void(__fastcall*)(int);
    const auto* centre=reinterpret_cast<const float*>(image+CentreRva);
    const float scale=*reinterpret_cast<const float*>(image+ViewScaleRva);
    const float radius=*reinterpret_cast<const float*>(image+RadiusRva);
    if(!std::isfinite(centre[0])||!std::isfinite(centre[1])||!std::isfinite(centre[2])||!std::isfinite(scale)||scale<=0) return false;
    const float ground=GroundHeight(image,static_cast<int>(std::floor(centre[0]*cellsPerMetre+0.5f)),
        static_cast<int>(std::floor(centre[2]*cellsPerMetre+0.5f)));
    if(!Airborne(centre[1],ground)) return false;
    if(!reinterpret_cast<VertexRoom>(image+VertexRoomRva)(2)||!reinterpret_cast<VertexRoom>(image+IndexRoomRva)(2)) return false;
    int firstVertex=0,vertexBuffer=0,firstIndex=0,indexBuffer=0;
    auto* vertices=LineVertices(image,&firstVertex,&vertexBuffer);
    if(!vertices||!vertexBuffer) return false;
    float colour[4]={};
    const unsigned packed=0xff000000U|(static_cast<unsigned>(image[RedRva])<<16)|(static_cast<unsigned>(image[GreenRva])<<8)|image[BlueRva];
    reinterpret_cast<void(__thiscall*)(float*,unsigned)>(image+ColourRva)(colour,packed);
    vertices[0]={centre[0],centre[1],centre[2],colour[0],colour[1],colour[2],colour[3]};
    vertices[1]={centre[0],LineFoot(centre[1],ground,radius),centre[2],colour[0],colour[1],colour[2],colour[3]};
    reinterpret_cast<Unlock>(image+UnlockVerticesRva)(vertexBuffer);
    auto* indices=LineIndices(image,&firstIndex,&indexBuffer);
    if(!indices||!indexBuffer) return false;
    indices[0]=0;indices[1]=1;
    reinterpret_cast<Unlock>(image+UnlockIndicesRva)(indexBuffer);
    // The allocator returns with RET 4.
    auto* item=static_cast<unsigned char*>(reinterpret_cast<void*(__stdcall*)(unsigned)>(image+AllocateRva)(0x140));
    if(!item) return false;
    item=static_cast<unsigned char*>(reinterpret_cast<void*(__thiscall*)(void*)>(image+ConstructRva)(item));
    if(!item) return false;
    *reinterpret_cast<unsigned*>(item+0x24)=0;
    *reinterpret_cast<unsigned*>(item+0xac)=*reinterpret_cast<const unsigned*>(image+LineEffectRva);
    item[0x20]=1;
    *reinterpret_cast<unsigned*>(item+0x110)=(*reinterpret_cast<const unsigned*>(image+LineFlagsRva)|0x8065281cU)&*reinterpret_cast<const unsigned*>(image+LineMaskRva);
    const float matrix[16]={scale,0,0,0, 0,scale,0,0, 0,0,scale,0, -centre[0]*scale,-centre[1]*scale,-centre[2]*scale,1};
    std::memcpy(item+0xd0,matrix,sizeof(matrix));
    // The native call takes the item a second time, in a slot it ignores.
    reinterpret_cast<void(__thiscall*)(void*,int,int,int,void*,int,int,int)>(image+RangeRva)(item,vertexBuffer,indexBuffer,firstVertex,item,2,firstIndex,1);
    reinterpret_cast<void(__thiscall*)(void*)>(image+FinishRva)(item);
    return true;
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
    const unsigned char shift=static_cast<unsigned char>(Shift(density));
    output[0x3d3]=output[0x315]=shift;
    output[0x4d5]=output[0x500]=static_cast<unsigned char>(1U<<shift);
    return true;
}

class Adapter {
    using Render=void (__cdecl*)();
    using Site=vrv::nativepatch::PageTransaction<1,8>;
    inline static Adapter* active_=nullptr;
    unsigned char* image_=nullptr;
    unsigned char* copies_=nullptr;
    // The image base and scales the private render copies were built for: a
    // mission reload with the same image reuses them; nothing is freed while
    // the call site can still reach them.
    unsigned copiesBase_=0;
    float copiesStep_=0.0f,copiesInverse_=0.0f;
    Site site_{};
    // The copies, one page each: sparsest, sparse, dense, densest.
    static constexpr int kCopies=4;
    static int CopyIndex(int percent) {return percent==Sparsest?0:percent==Sparse?1:percent==Dense?2:3;}
    static constexpr int kCopyStops[kCopies]={Sparsest,Sparse,Dense,Densest};
    volatile LONG density_=Standard,limited_=0,airLine_=0,routes_=0;
    float inverse_=0;
    bool radiusVerified_=false;
    static void __cdecl Draw() {
        Adapter* self=active_;
        if(!self||!self->image_) return;
        int density=Normalize(static_cast<int>(self->density_));
        const auto* radius=reinterpret_cast<const float*>(self->image_+RadiusRva);
        const bool limited=density!=Standard&&((!self->radiusVerified_&&!messages::Readable(radius,sizeof(float)))||!Fits(*radius,self->inverse_,density));
        if(limited) density=Standard;
        InterlockedExchange(&self->limited_,limited?1:0);
        const auto* selected=density==Standard?self->image_+GridRva:
            self->copies_+static_cast<size_t>(CopyIndex(density))*PageBytes;
        reinterpret_cast<Render>(const_cast<unsigned char*>(selected))();
        if(self->airLine_) SubmitAirLine(self->image_,self->inverse_*16.0f);
        if(self->routes_) SubmitRadarRoutes(self->image_,self->inverse_*16.0f);
    }
    void ReleaseCopies() {
        if(copies_) {VirtualFree(copies_,0,MEM_RELEASE);copies_=nullptr;}
        copiesBase_=0;copiesStep_=copiesInverse_=0.0f;
    }
    // Reuses private copies built for this image base and scales, or builds
    // them when no call site can reach the old ones. A failed build publishes
    // nothing.
    bool Copies(unsigned char* image,float step,float inverse) {
        const unsigned base=Address(image);
        if(copies_&&copiesBase_==base&&copiesStep_==step&&copiesInverse_==inverse) return true;
        if(copies_) {
            if(!site_.Idle()) return false;
            ReleaseCopies();
        }
        auto* copies=static_cast<unsigned char*>(VirtualAlloc(nullptr,kCopies*PageBytes,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
        if(!copies) return false;
        for(int stop=0;stop<kCopies;++stop) if(!BuildCopy(copies+static_cast<size_t>(stop)*PageBytes,PageBytes,image+GridRva,Address(image),kCopyStops[stop],step,inverse)) {
            VirtualFree(copies,0,MEM_RELEASE);return false;
        }
        DWORD previous=0;
        if(!VirtualProtect(copies,kCopies*PageBytes,PAGE_EXECUTE_READ,&previous)||
           !FlushInstructionCache(GetCurrentProcess(),copies,kCopies*PageBytes)) {
            VirtualFree(copies,0,MEM_RELEASE);return false;
        }
        copies_=copies;copiesBase_=base;copiesStep_=step;copiesInverse_=inverse;
        return true;
    }
public:
    Adapter()=default;
    Adapter(const Adapter&)=delete;
    Adapter& operator=(const Adapter&)=delete;
    ~Adapter() {
        // The private copies go back only after a removal this object verified
        // as settled: no thread can then still be inside them.
        if(Remove()&&site_.Idle()) ReleaseCopies();
    }
    bool Installed() const {return image_!=nullptr;}
    bool Limited() const {return limited_!=0;}
    int Selected() const {return static_cast<int>(density_);}
    bool AirLine() const {return airLine_!=0;}
    bool Routes() const {return routes_!=0;}
    vrv::nativepatch::State Current() const {return site_.Current();}
    const Site& Transaction() const {return site_;}
    const unsigned char* Copies() const {return copies_;}
    int Effective() const {
        const int density=Normalize(Selected());
        if(!image_||density==Standard) return Standard;
        const auto* radius=reinterpret_cast<const float*>(image_+RadiusRva);
        return messages::Readable(radius,4)&&Fits(*radius,inverse_,density)?density:Standard;
    }
    bool Set(int density,HMODULE module=GetModuleHandleW(nullptr)) {return Apply(density,AirLine(),module);}
    bool SetAirLine(bool on,HMODULE module=GetModuleHandleW(nullptr)) {return Apply(Selected(),on,module);}
    bool SetRoutes(bool on,HMODULE module=GetModuleHandleW(nullptr)) {
        InterlockedExchange(&routes_,on?1:0);
        return Apply(Selected(),AirLine(),module);
    }
    bool Apply(int density,bool airLine,HMODULE module=GetModuleHandleW(nullptr)) {
        // The slider hands over any percent: it is rounded to the stop the grid
        // can draw (25, 50, 100, 200 or 400 %).
        density=Normalize(density);
        vrv::nativepatch::LivePage io;
        // A settle below is a transaction repair, not a mission exit: keep the
        // route switch the caller has already set.
        const LONG routes=routes_;
        if(!site_.Idle()) {
            // A site left in place by a removal without write access is taken
            // back without writing when it is healthy and this image's.
            if(site_.Applied()) {
                site_.Recover(io);
                if(site_.Applied() && !site_.Owes()) {
                    if(!image_||reinterpret_cast<HMODULE>(image_)!=module||!site_.Matches(true)) return false;
                    InterlockedExchange(&density_,density);InterlockedExchange(&limited_,0);InterlockedExchange(&airLine_,airLine?1:0);return true;
                }
            }
            // Settles what an earlier failure still owes; a Conflict stays.
            if(!Remove()) return false;
            InterlockedExchange(&routes_,routes);
        }
        if(density==Standard&&!airLine&&!routes_) {
            if(image_) {active_=nullptr;image_=nullptr;density_=Standard;limited_=0;airLine_=0;inverse_=0;radiusVerified_=false;}
            density_=Standard;airLine_=0;return true;
        }
        if(active_&&active_!=this) return false;
        auto* image=VerifiedGrid(module);
        if(!image||!messages::Readable(image+ScaleRva,4)||!messages::Readable(image+InverseRva,4)) return false;
        const float step=*reinterpret_cast<const float*>(image+ScaleRva),inverse=*reinterpret_cast<const float*>(image+InverseRva);
        if(!Scales(step,inverse)) return false;
        if(!Copies(image,step,inverse)) return false;
        HMODULE owner=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&Draw),&owner)) return false;
        auto* call=image+CallRva;
        if(call[0]!=0xe8||Address(call+5)+Word(call+1)!=Address(image+GridRva)||
           Digest(image+GridRva,Address(image))!=OriginalDigest) return false;
        unsigned char original[5],patch[5];std::memcpy(original,call,5);patch[0]=0xe8;
        Word(patch+1,Address(reinterpret_cast<const void*>(&Draw))-Address(call+5));
        const DWORD page=CallRva&~DWORD(0xfff);
        site_.Clear();
        if(!site_.AddKnown(image+page,CallRva-page,original,patch,5)) return false;
        image_=image;inverse_=inverse;density_=density;limited_=0;airLine_=airLine?1:0;
        radiusVerified_=(module==GetModuleHandleW(nullptr) && messages::Readable(image+RadiusRva,sizeof(float)));
        active_=this;
        if(site_.Apply(io) && !site_.Owes()) return true;
        // The hook is reachable only when the transaction kept it applied.
        if(!site_.Applied()) {active_=nullptr;image_=nullptr;radiusVerified_=false;}
        return false;
    }
    // Restores the caller first; the private copies are kept while the site
    // may still reach them, so a failed removal leaves the next Remove or
    // Install able to settle it.
    bool Remove() {
        if(site_.Idle()) {
            if(image_) {active_=nullptr;image_=nullptr;density_=Standard;limited_=0;airLine_=0;routes_=0;inverse_=0;radiusVerified_=false;}
            return true;
        }
        vrv::nativepatch::LivePage io;
        if(!site_.Revert(io)||!site_.Idle()) return false;
        active_=nullptr;image_=nullptr;density_=Standard;limited_=0;airLine_=0;routes_=0;inverse_=0;radiusVerified_=false;
        return true;
    }
};
inline Adapter renderer;
} }
