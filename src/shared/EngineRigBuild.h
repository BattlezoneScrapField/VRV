#pragma once
// T-1082: the engine's own ConstructionRig build, started by the DLL for a rig
// the player drives (public 2.0.185, recorded from the capture; RVAs are image
// offsets). The AI's build task does the same three calls:
//   SetBuildClass  0x13a75f  thiscall(rig, cls, upgradeTarget) -> bool, ret 8:
//                  cancels a build under way, checks the team's scrap, pilots,
//                  prerequisites and that cls is one of the rig's own build
//                  items, pays, sets +0x934 class, +0x948 paid.
//   SetBuildMatrix 0x13aad8  thiscall(rig, pos*, front*, cls, rotate, b), ret 0x14:
//                  building matrix at +0x960 (posit +0x990), terrain height;
//                  takes cls into +0x934 when none is set (unpaid).
//   StartBuild     0x13aab6  thiscall(rig): elapsed +0x954 = 0, active +0x949,
//                  then 0x138c63 creates the rig class's effects: the beams from
//                  hp_special, the extrude lines, the building's ghost, the
//                  Scion chrome (class ChromeEffect).
// The rig's own simulate (0x137b38 -> 0x138a2e) then adds dt to +0x954 every
// turn, whoever controls the rig, and at class+0x670 (buildTime) FinishBuild
// 0x1387f3 removes the effects, places the building, plays soundFinish and
// clears +0x934/+0x948/+0x949 (+0x954 stays). CancelBuild 0x13a9b9 refunds
// class+0x668 (scrapReturn) when +0x948 is set and removes the effects. The engine saves
// +0x948/+0x949/+0x954/+0x960 and the class, and recreates the effects on load
// (0x138492), so a save or a joining player gets the build as it stands.
// Repairs show the same effect over the damaged building without paying: the
// class comes in through SetBuildMatrix, and Hold keeps +0x954 short of the
// building's buildTime so the engine never finishes it; Hide cancels it (an
// unpaid build refunds nothing).
// Class scrap fields in ODF order: +0x660 scrapCost, +0x664 scrapValue,
// +0x668 scrapReturn, +0x66c powerCost (SetBuildClass subtracts an upgrade
// target's), +0x670 buildTime.
// The squares a building takes (T-1086): the engine rounds the building's box to
// whole 32 m squares (BuildSite.h). 0x13a3ff thiscall(rig, &x0, &z0, &x1, &z1),
// ret 16, gives those of the rig's current class and matrix. Every square lists
// the objects registered on it: 0xe09d fastcall(x, z) -> {begin, end}. The
// commander's own placement (0x13920c -> 0x271ac0) is red over a square with
// anything in its list; Taken asks the same.
// Lockstep: call in world 0 only; the visual worlds take the rig's state on
// their next catch-up.
#include "BuildSite.h"
#include "EngineBuildProgress.h"
#include <cmath>
#include <cstring>

namespace vrv { namespace rigbuild {

inline constexpr unsigned kTAG_RIG = 0x434e5354;      // ConstructionRig ("CNST")
inline constexpr float kHOLD_MARGIN = 3.0f;           // seconds a shown repair stays short of finishing

struct Code { DWORD rva; unsigned char bytes[32]; size_t size; };
inline constexpr Code Sites[] = {
    // GetBuildItem(rigClass, group, slot) -> GameObjectClass*, ret 8 (pointers kept xor-coded)
    {0x13ba7c,{0x55,0x8b,0xec,0x8b,0x45,0x08,0x8b,0xd1,0x83,0xf8,0x09,0x77,0x27,0x83,0x7d,0x0c,0x09,0x77,0x21,0x6b,0xc8,0x0a,0x8b,0x82,0xc4,0x45,0x00,0x00,0x33,0xc2,0x35,0x06},32},
    // SetBuildClass
    {0x13a75f,{0x55,0x8b,0xec,0x83,0xec,0x18,0x53,0x8b,0xd9,0x56,0x57,0x89,0x5d,0xe8,0x8b,0x83,0x78,0x04,0x00,0x00,0x89,0x45,0xf0,0xe8,0x3e,0x02,0x00,0x00,0x8b,0xcb,0xe8,0x1c},32},
    // SetBuildMatrix: prologue, then (after the absolute cookie address) its arguments
    {0x13aad8,{0x55,0x8b,0xec,0x83,0xe4,0xf0,0x81,0xec,0xa8,0x00,0x00,0x00,0xa1},13},
    {0x13aae9,{0x33,0xc4,0x89,0x84,0x24,0xa4,0x00,0x00,0x00,0x8b,0x55,0x0c,0x56,0x57,0x8b,0xf9,0x8b,0x4d,0x08},19},
    // StartBuild
    {0x13aab6,{0x83,0xb9,0x34,0x09,0x00,0x00,0x00,0x75,0x03,0x32,0xc0,0xc3,0x83,0xa1,0x54,0x09,0x00,0x00,0x00,0xc6,0x81,0x49,0x09,0x00,0x00,0x01,0xe8},27},
    // CancelBuild
    {0x13a9b9,{0x55,0x8b,0xec,0x51,0x53,0x56,0x8b,0xf1,0x33,0xdb,0x57,0x8b,0xbe,0x34,0x09,0x00,0x00,0x85,0xff,0x75,0x0b,0x88,0x9e,0x49,0x09,0x00,0x00,0xe9,0xcf,0x00,0x00,0x00},32},
    // the rig's simulate: active +0x949 drives the update
    {0x137b38,{0x55,0x8b,0xec,0x56,0x8b,0xf1,0x57,0x80,0xbe,0x49,0x09,0x00,0x00,0x00,0x74,0x3d,0xff,0x75,0x08,0xe8,0xde,0x0e,0x00,0x00},24},
    // the update: no class clears active; the paid flag and the finish write in FinishBuild
    {0x138a2e,{0x55,0x8b,0xec,0x8b,0x45,0x08,0x56,0x8b,0xf1,0xf3,0x0f,0x10,0x00,0xf3,0x0f,0x11,0x45,0x08,0x83,0xbe,0x34,0x09,0x00,0x00,0x00,0x75,0x0c,0xc6,0x86,0x49,0x09,0x00},32},
    {0x138a18,{0x66,0xc7,0x86,0x48,0x09,0x00,0x00,0x00,0x00},9},
    // the AI's upgrade task (0xb6a97) takes the upgrade class from the target's class+0x20cc
    {0xb6aeb,{0x8b,0x87,0x78,0x04,0x00,0x00,0x8b,0x80,0xcc,0x20,0x00,0x00},12},
    // SetBuildClass keeps an upgrade target's handle (+0x2e0) at +0x938 ...
    {0x13a984,{0x8b,0x45,0x0c,0x89,0xbb,0x34,0x09,0x00,0x00,0x85,0xc0,0x74,0x08,0x8b,0x80,0xe0,0x02,0x00,0x00,0xeb,0x02,0x33,0xc0,0x89,0x83,0x38,0x09,0x00,0x00},29},
    // ... and FinishBuild replaces the object it names
    {0x138868,{0x8b,0x8e,0x38,0x09,0x00,0x00,0xe8},7},
    // the squares the rig's building takes, and the list of a square's objects
    {0x13a3ff,{0x55,0x8b,0xec,0x83,0xe4,0xf0,0x83,0xec,0x58,0x8b,0x45,0x0c,0x56,0x89,0x44,0x24,0x18,0x8b,0x45,0x10,0x57,0x8b,0xf9,0x89,0x44,0x24,0x18,0x8b,0x45,0x14,0x8b,0x4d},32},
    {0xe09d,{0x8d,0x82,0x00,0xf8,0xff,0xff,0xc1,0xf8,0x04,0x0f,0xb6,0xd0,0xa1},13},
    {0x271ade,{0xe8,0xba,0xc5,0xd9,0xff,0x8b,0x08,0x3b,0x48,0x04,0x75,0x66},12},
    // the AI's demolish task (0xb6e91): refund class+0x664, time class+0x670
    {0xb6fe6,{0x8b,0x81,0x64,0x06,0x00,0x00,0x89,0x86,0x84,0x01,0x00,0x00,0x8b,0x81,0x70,0x06,0x00,0x00},18},
};

inline unsigned char* Image() {
    const HMODULE module=GetModuleHandleW(nullptr);
    auto* image=buildprogress::VerifiedReader(module);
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

inline unsigned char* Object(unsigned char* image,int handle) {
    if(!image || !handle) return nullptr;
    using Lookup=unsigned char* (__fastcall*)(int);
    auto* object=reinterpret_cast<Lookup>(image+0x156c88)(handle);
    unsigned flags=0;
    if(!object || !buildprogress::Read(object,0x2e8,flags) || (flags&0x400)) return nullptr;
    return object;
}

// The rig's object when it is a ConstructionRig the engine can drive here.
inline unsigned char* Rig(unsigned char* image,int handle) {
    auto* object=Object(image,handle);
    const unsigned char* cls=nullptr;unsigned tag=0;
    if(!object || !buildprogress::Read(object,0x478,cls) || !buildprogress::Read(cls,0x20,tag) || tag!=kTAG_RIG ||
       !messages::Readable(object+0x930,0x80)) return nullptr;
    return object;
}

// The class's ODF name (class+0x28, without a team suffix ":<hex>").
inline bool SameName(const unsigned char* cls,const char* odf) {
    char name[48]{};
    if(!cls || !odf || !odf[0] || !buildprogress::Read(cls,0x28,name)) return false;
    name[sizeof(name)-1]='\0';
    size_t n=0;while(name[n] && name[n]!=':') ++n;
    size_t m=0;while(odf[m] && odf[m]!=':' && odf[m]!='.') ++m;
    return n==m && n>0 && _strnicmp(name,odf,n)==0;
}

// One of the rig's own build items, the way SetBuildClass checks it.
inline unsigned char* ItemClass(unsigned char* image,unsigned char* rig,const char* odf) {
    const unsigned char* rigClass=nullptr;
    if(!image || !rig || !buildprogress::Read(rig,0x478,rigClass) || !rigClass) return nullptr;
    using Item=unsigned char* (__thiscall*)(const void*,int,int);
    const auto item=reinterpret_cast<Item>(image+0x13ba7c);
    for(int group=0;group<10;++group)
        for(int slot=0;slot<10;++slot) {
            auto* cls=item(rigClass,group,slot);
            if(cls && messages::Readable(cls,0x680) && SameName(cls,odf)) return cls;
        }
    return nullptr;
}

struct State {
    bool rig=false;       // a ConstructionRig the engine drives here
    bool pending=false;   // a class is set (+0x934)
    bool active=false;    // building (+0x949)
    bool paid=false;      // +0x948
    float elapsed=0.0f;   // +0x954
    float duration=0.0f;  // the class's buildTime
};
inline State Query(int handle) {
    State s;
    auto* image=Image();auto* rig=Rig(image,handle);
    if(!rig) return s;
    s.rig=true;
    const unsigned char* cls=nullptr;unsigned char active=0,paid=0;
    buildprogress::Read(rig,0x934,cls);
    buildprogress::Read(rig,0x949,active);
    buildprogress::Read(rig,0x948,paid);
    buildprogress::Read(rig,0x954,s.elapsed);
    s.pending=cls!=nullptr;s.active=active!=0;s.paid=paid!=0;
    if(cls) buildprogress::Read(cls,0x670,s.duration);
    if(!std::isfinite(s.elapsed)) s.elapsed=0.0f;
    if(!std::isfinite(s.duration) || s.duration<0.0f) s.duration=0.0f;
    return s;
}
inline bool Available(int handle) { return Rig(Image(),handle)!=nullptr; }

enum BeginResult { BEGUN=0, UNAVAILABLE, NO_CLASS, REFUSED, BAD_PLACE };

// SetBuildMatrix moves the building onto the terrain grid (0x270a63 rewrites
// posit x and z) and sets its height. The grid is 32 m: up to 16 m along x and
// as much along z, 22.6 m in all (measured: asked (-2.47, 35.95), got (-16, 48)).
// Further than this from the asked site means the engine did not take it.
inline constexpr float kSNAP_RANGE = 24.0f;

// What the last Begin asked the engine for and what it answered with, for the
// log line of a refused place.
struct Attempt { float asked[3]; float got[3]; int kept; };
inline Attempt& LastAttempt() { static Attempt last{};return last; }

using buildsite::Squares;

// The squares of the building the rig has its matrix set for.
inline bool SquaresOf(unsigned char* image,unsigned char* rig,Squares& out) {
    const unsigned char* cls=nullptr;const void* box=nullptr;
    if(!image || !rig || !buildprogress::Read(rig,0x934,cls) || !cls || !buildprogress::Read(cls,0x19c,box) || !box) return false;
    using Fill=void (__thiscall*)(void*,int*,int*,int*,int*);
    Squares s;
    reinterpret_cast<Fill>(image+0x13a3ff)(rig,&s.x0,&s.z0,&s.x1,&s.z1);
    if(!buildsite::Valid(s)) return false;
    out=s;
    return true;
}
// Those of the building another constructor puts up now, a commander's too. World 0.
inline bool UnderWay(int handle,Squares& out) {
    auto* image=Image();
    return SquaresOf(image,Rig(image,handle),out);
}
// Anything the engine has registered on one of the squares. World 0.
inline bool Taken(const Squares& s) {
    auto* image=Image();
    if(!image || !buildsite::Valid(s)) return false;
    struct List { const void* begin;const void* end; };
    using Square=const List* (__fastcall*)(int,int);
    for(int z=s.z0;z<s.z1;z+=buildsite::kSTEP)
        for(int x=s.x0;x<s.x1;x+=buildsite::kSTEP) {
            const auto* list=reinterpret_cast<Square>(image+0xe09d)(x,z);
            if(messages::Readable(list,sizeof(List)) && list->begin!=list->end) return true;
        }
    return false;
}
// Metres along a square: the engine keeps its inverse.
inline float SquareSize() {
    auto* image=Image();float inverse=0.0f;
    return image && buildprogress::Read(image,0x51ace4,inverse) && inverse>0.001f && inverse<1.0f ? 1.0f/inverse : 32.0f;
}

// Where the engine would put the rig's item odf asked for at site, facing
// front: SetBuildMatrix without SetBuildClass (no price, no effect), then
// cleared. squares gets what it takes there. False: not the engine's rig, the
// rig builds, or no such item. World 0.
inline bool Preview(int handle,const char* odf,const float (&site)[3],const float (&front)[3],float (&placed)[3],Squares* squares=nullptr) {
    auto* image=Image();auto* rig=Rig(image,handle);
    const unsigned char* pending=nullptr;
    if(!rig || !buildprogress::Read(rig,0x934,pending) || pending) return false;
    auto* cls=ItemClass(image,rig,odf);
    if(!cls) return false;
    for(float f:site) if(!std::isfinite(f)) return false;
    if(!std::isfinite(front[0]) || !std::isfinite(front[2]) || std::fabs(front[0])+std::fabs(front[2])<0.5f) return false;
    using SetMatrix=unsigned char (__thiscall*)(void*,const float*,const float*,void*,int,int);
    using Call=unsigned char (__thiscall*)(void*);
    const float pos[4]={site[0],site[1],site[2],0.0f},dir[4]={front[0],0.0f,front[2],0.0f};
    reinterpret_cast<SetMatrix>(image+0x13aad8)(rig,pos,dir,cls,0,0);
    float at[3]{};const unsigned char* set=nullptr;
    const bool ok=buildprogress::Read(rig,0x934,set) && set==cls && buildprogress::Read(rig,0x990,at) &&
        std::isfinite(at[0]) && std::isfinite(at[1]) && std::isfinite(at[2]) &&
        std::hypot(at[0]-site[0],at[2]-site[2])<=kSNAP_RANGE;
    const bool sized=!squares || (ok && SquaresOf(image,rig,*squares));
    reinterpret_cast<Call>(image+0x13a9b9)(rig);   // nothing paid: only forgets the class
    if(ok && sized) for(int i=0;i<3;++i) placed[i]=at[i];
    return ok && sized;
}

// The engine's own build of the rig's item odf at site, facing front. Pays the
// scrap the engine's way (class+0x660). placed gets the snapped site. On a
// failure after paying, CancelBuild gives back only class+0x668 (the ODF's
// scrapReturn, by default its scrapValue): the caller makes up the rest. World 0.
inline BeginResult Begin(int handle,const char* odf,const float (&site)[3],const float (&front)[3],float* duration=nullptr,
    float (*placed)[3]=nullptr) {
    auto* image=Image();auto* rig=Rig(image,handle);
    if(!rig) return UNAVAILABLE;
    auto* cls=ItemClass(image,rig,odf);
    if(!cls) return NO_CLASS;
    for(float f:site) if(!std::isfinite(f)) return BAD_PLACE;
    if(!std::isfinite(front[0]) || !std::isfinite(front[2]) || std::fabs(front[0])+std::fabs(front[2])<0.5f) return BAD_PLACE;
    using SetClass=unsigned char (__thiscall*)(void*,void*,void*);
    using SetMatrix=unsigned char (__thiscall*)(void*,const float*,const float*,void*,int,int);
    using Call=unsigned char (__thiscall*)(void*);
    if(!(reinterpret_cast<SetClass>(image+0x13a75f)(rig,cls,nullptr)&0xff)) return REFUSED;
    const float pos[4]={site[0],site[1],site[2],0.0f},dir[4]={front[0],0.0f,front[2],0.0f};
    reinterpret_cast<SetMatrix>(image+0x13aad8)(rig,pos,dir,cls,0,0);
    float at[3]{};
    const unsigned char* set=nullptr;
    const bool read=buildprogress::Read(rig,0x934,set) && buildprogress::Read(rig,0x990,at);
    LastAttempt()={{site[0],site[1],site[2]},{at[0],at[1],at[2]},read && set==cls ? 1 : 0};
    if(!read || set!=cls || !std::isfinite(at[0]) || !std::isfinite(at[1]) || !std::isfinite(at[2]) ||
       std::hypot(at[0]-site[0],at[2]-site[2])>kSNAP_RANGE) {
        reinterpret_cast<Call>(image+0x13a9b9)(rig);   // refunds scrapReturn only
        return BAD_PLACE;
    }
    if(placed) for(int i=0;i<3;++i) (*placed)[i]=at[i];
    if(!(reinterpret_cast<Call>(image+0x13aab6)(rig)&0xff)) {
        reinterpret_cast<Call>(image+0x13a9b9)(rig);
        return REFUSED;
    }
    if(duration) buildprogress::Read(cls,0x670,*duration);
    return BEGUN;
}

// The class a building's ODF names in upgradeName, as the engine resolved it
// (the target's class+0x20cc, where the AI's upgrade task reads it). odf gets
// its name without the team suffix.
inline unsigned char* UpgradeClass(unsigned char* image,int targetHandle,char (*odf)[48]=nullptr) {
    auto* target=Object(image,targetHandle);
    const unsigned char* cls=nullptr;unsigned char* up=nullptr;
    if(!target || !buildprogress::Read(target,0x478,cls) || !cls || !messages::Readable(cls,0x20d0) ||
       !buildprogress::Read(cls,0x20cc,up) || !up || !messages::Readable(up,0x680)) return nullptr;
    if(odf) {
        char name[48]{};
        if(!buildprogress::Read(up,0x28,name)) return nullptr;
        name[sizeof(name)-1]='\0';
        size_t n=0;while(name[n] && name[n]!=':') ++n;
        name[n]='\0';
        if(!n) return nullptr;
        strcpy_s(*odf,name);
    }
    return up;
}
inline bool UpgradeName(int targetHandle,char (&odf)[48]) { odf[0]='\0';return UpgradeClass(Image(),targetHandle,&odf)!=nullptr; }

// The engine's own upgrade of the target by the rig, the calls the AI's upgrade
// task (0xb6a97) makes: SetBuildClass(rig, up, target) pays the upgrade's price
// and keeps the target's handle at +0x938 (the rig's build list is not
// checked); SetBuildMatrix on the target's own matrix; StartBuild. FinishBuild
// then takes the target's matrix, label and share of health, removes it and
// builds the upgrade under the target's handle. World 0.
inline BeginResult Upgrade(int rigHandle,int targetHandle,float* duration=nullptr) {
    auto* image=Image();auto* rig=Rig(image,rigHandle);
    auto* target=Object(image,targetHandle);
    if(!rig || !target) return UNAVAILABLE;
    auto* up=UpgradeClass(image,targetHandle);
    if(!up) return NO_CLASS;
    float posit[4]{},front[4]{};int handle=0;
    if(!buildprogress::Read(target,0x80,posit) || !buildprogress::Read(target,0x70,front) ||
       !buildprogress::Read(target,0x2e0,handle) || !handle) return BAD_PLACE;
    for(int i=0;i<3;++i) if(!std::isfinite(posit[i]) || !std::isfinite(front[i])) return BAD_PLACE;
    posit[3]=0.0f;front[1]=0.0f;front[3]=0.0f;
    if(std::fabs(front[0])+std::fabs(front[2])<0.01f) return BAD_PLACE;
    using SetClass=unsigned char (__thiscall*)(void*,void*,void*);
    using SetMatrix=unsigned char (__thiscall*)(void*,const float*,const float*,void*,int,int);
    using Call=unsigned char (__thiscall*)(void*);
    if(!(reinterpret_cast<SetClass>(image+0x13a75f)(rig,up,target)&0xff)) return REFUSED;
    reinterpret_cast<SetMatrix>(image+0x13aad8)(rig,posit,front,up,0,0);
    float at[3]{};int kept=0;
    const unsigned char* set=nullptr;
    if(!buildprogress::Read(rig,0x934,set) || set!=up || !buildprogress::Read(rig,0x938,kept) || kept!=handle ||
       !buildprogress::Read(rig,0x990,at) || !std::isfinite(at[0]) || !std::isfinite(at[2]) ||
       std::hypot(at[0]-posit[0],at[2]-posit[2])>kSNAP_RANGE) {
        reinterpret_cast<Call>(image+0x13a9b9)(rig);   // refunds scrapReturn only
        return BAD_PLACE;
    }
    if(!(reinterpret_cast<Call>(image+0x13aab6)(rig)&0xff)) {
        reinterpret_cast<Call>(image+0x13a9b9)(rig);
        return REFUSED;
    }
    if(duration) buildprogress::Read(up,0x670,*duration);
    return BEGUN;
}

// What the engine's demolish gives back for a building (class+0x664, the
// ODF's scrapValue) and how long it takes (class+0x670, buildTime).
inline bool DemolishTerms(int targetHandle,int& value,float& seconds) {
    auto* target=Object(Image(),targetHandle);
    const unsigned char* cls=nullptr;
    if(!target || !buildprogress::Read(target,0x478,cls) || !cls || !messages::Readable(cls,0x680) ||
       !buildprogress::Read(cls,0x664,value) || !buildprogress::Read(cls,0x670,seconds)) return false;
    if(value<0) value=0;
    if(!std::isfinite(seconds) || seconds<0.0f) seconds=0.0f;
    return true;
}

// Stops the rig's build; a paid one gets its scrap back from the engine.
inline bool Cancel(int handle) {
    auto* image=Image();auto* rig=Rig(image,handle);
    if(!rig) return false;
    using Call=unsigned char (__thiscall*)(void*);
    reinterpret_cast<Call>(image+0x13a9b9)(rig);
    return true;
}

// The construction effect over an existing building (a repair), unpaid.
inline bool Show(int rigHandle,int targetHandle) {
    auto* image=Image();auto* rig=Rig(image,rigHandle);
    auto* target=Object(image,targetHandle);
    if(!rig || !target) return false;
    const unsigned char* pending=nullptr;unsigned char* cls=nullptr;
    if(!buildprogress::Read(rig,0x934,pending) || pending) return false;   // the rig builds
    float posit[3]{},front[3]{};
    if(!buildprogress::Read(target,0x478,cls) || !cls || !messages::Readable(cls,0x680) ||
       !buildprogress::Read(target,0x80,posit) || !buildprogress::Read(target,0x70,front)) return false;
    for(float f:posit) if(!std::isfinite(f)) return false;
    if(!std::isfinite(front[0]) || !std::isfinite(front[2]) || std::fabs(front[0])+std::fabs(front[2])<0.01f) return false;
    using SetMatrix=unsigned char (__thiscall*)(void*,const float*,const float*,void*,int,int);
    using Call=unsigned char (__thiscall*)(void*);
    reinterpret_cast<Call>(image+0x13a9b9)(rig);   // nothing set: only resets the group slot
    const float pos[4]={posit[0],posit[1],posit[2],0.0f},dir[4]={front[0],0.0f,front[2],0.0f};
    reinterpret_cast<SetMatrix>(image+0x13aad8)(rig,pos,dir,cls,0,0);
    const unsigned char* set=nullptr;unsigned char paid=1;
    if(!buildprogress::Read(rig,0x934,set) || set!=cls || !buildprogress::Read(rig,0x948,paid) || paid) {
        if(set && !paid) reinterpret_cast<Call>(image+0x13a9b9)(rig);
        return false;
    }
    if(!(reinterpret_cast<Call>(image+0x13aab6)(rig)&0xff)) {
        reinterpret_cast<Call>(image+0x13a9b9)(rig);
        return false;
    }
    return true;
}

// Keeps a shown repair at fraction (0..1) of its effect, short of finishing.
inline void Hold(int handle,float fraction) {
    auto* rig=Rig(Image(),handle);
    unsigned char active=0,paid=1;const unsigned char* cls=nullptr;float duration=0.0f;
    if(!rig || !buildprogress::Read(rig,0x949,active) || !active || !buildprogress::Read(rig,0x948,paid) || paid ||
       !buildprogress::Read(rig,0x934,cls) || !cls || !buildprogress::Read(cls,0x670,duration) || !std::isfinite(duration)) return;
    if(!(fraction>=0.0f)) fraction=0.0f;
    if(fraction>1.0f) fraction=1.0f;
    const float most=duration>kHOLD_MARGIN?duration-kHOLD_MARGIN:0.0f;
    const float elapsed=fraction*most;
    std::memcpy(rig+0x954,&elapsed,sizeof(elapsed));
}

// Ends a shown repair. A paid build (a real one) is left alone.
inline bool Hide(int handle) {
    auto* image=Image();auto* rig=Rig(image,handle);
    unsigned char paid=1;const unsigned char* cls=nullptr;
    if(!rig || !buildprogress::Read(rig,0x934,cls) || !cls || !buildprogress::Read(rig,0x948,paid) || paid) return false;
    using Call=unsigned char (__thiscall*)(void*);
    reinterpret_cast<Call>(image+0x13a9b9)(rig);
    return true;
}

} }
