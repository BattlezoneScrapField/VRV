#pragma once
#include "EngineCommandMarker.h"
#include "LaserRocket.h"
#include <cstdio>

namespace vrv { namespace laserrocket {
// Public 2.0.185 LaserMissile::Sim. All steering, collision, attribution,
// serialization and prediction stay native. Only our ordnance bypasses the
// stock descending-flight gate; no local camera data enters simulation.
inline unsigned char* image=nullptr;
inline bool liveExe=false;
inline const unsigned char* verifiedClock=nullptr;
inline engine185::EventHook gateHook,aimHook,finishHook,traceHook;
struct Flight {
    std::uintptr_t identity=0;
    int sequence=0,owner=0,world=-1;
    unsigned tick=0;
    bool surface=false;
    bool traced=false;
    float traceDistance=0.0f;
    Vector3 point{},normal{};
};
inline std::array<Flight,192> flights{};
inline bool overlayRegistered=false;

inline bool Selected(int owner) {
    if(!owner || !IsAround(owner) || !IsAlive2(owner)) return false;
    const unsigned mask=static_cast<unsigned>(GetWeaponMask(owner));
    for(int slot=0;slot<5;++slot) {
        if(!(mask&(1u<<slot))) continue;
        char name[64]={};
        if(GetObjInfo(owner,static_cast<ObjectInfoType>(Get_Weapon0Config+slot),name) &&
            !_stricmp(name,"vrv_glmsl")) return true;
    }
    return false;
}
inline bool OurMissile(const unsigned char* missile) {
    if(liveExe ? (reinterpret_cast<std::uintptr_t>(missile)<0x10000u) : !messages::Readable(missile,0x420)) return false;
    const auto* kind=*reinterpret_cast<const unsigned char* const*>(missile+0x41c);
    return (liveExe ? (reinterpret_cast<std::uintptr_t>(kind)>=0x10000u) : messages::Readable(kind,0xa8)) &&
        std::memchr(kind+0x68,0,64) && !_stricmp(reinterpret_cast<const char*>(kind+0x68),"vrv_lmsl");
}
inline unsigned Tick() {
    if(!image) return 0;
    if(liveExe) {
        const auto* clock=*reinterpret_cast<const unsigned char* const*>(image+0x4c8e18);
        if(!clock) return 0;
        if(clock!=verifiedClock) {
            if(!messages::Readable(clock,0x64)) return 0;
            verifiedClock=clock;
        }
        return *reinterpret_cast<const unsigned*>(clock+0x60);
    }
    if(!messages::Readable(image+0x4c8e18,4)) return 0;
    const auto* clock=*reinterpret_cast<const unsigned char* const*>(image+0x4c8e18);
    return messages::Readable(clock,0x64)?*reinterpret_cast<const unsigned*>(clock+0x60):0;
}
inline Flight* Find(std::uintptr_t identity,int world) {
    for(auto& flight:flights) if(flight.identity==identity && flight.world==world) return &flight;
    return nullptr;
}
inline void __cdecl Gate(const engine185::Registers* saved) {
    if(!saved) return;
    const auto* missile=reinterpret_cast<const unsigned char*>(saved->esi);
    if(!OurMissile(missile)) return;
    // JBE consumes CF|ZF from COMISS. EventHook restores this edited snapshot
    // and replays only MOVs, leaving flags intact. Never test a bool as EAX.
    // Every vrv_lmsl guides, on every client and in every prediction world,
    // so the flight stays deterministic in lockstep; only the dot is local.
    auto* registers=const_cast<engine185::Registers*>(saved);
    registers->flags&=~0x41u;
    const int owner=*reinterpret_cast<const int*>(missile+0x2e4);
    const int world=GetCurWorld();
    if(world<0 || world>=3) return;
    auto* flight=Find(saved->esi,world);
    if(flight) *flight=Flight{};
    if(!flight) for(auto& candidate:flights) {
        if(!candidate.identity || Tick()-candidate.tick>1) {flight=&candidate;break;}
    }
    if(!flight) return; // Bounded table; native steering stays if it is full.
    flight->identity=saved->esi;
    flight->sequence=*reinterpret_cast<const int*>(missile+0x2e0);
    flight->owner=owner;flight->world=world;flight->tick=Tick();
}
inline void __cdecl Trace(const engine185::Registers* saved) {
    if(!saved) return;
    auto* flight=Find(saved->esi,GetCurWorld());
    if(!flight) return;
    // LaserMissile::Sim has just traced the shooter's aim ray into the world.
    // Capture the surface distance before TargetScan replaces it with the
    // centre of the first object on that ray (0x23d3d3).
    const auto* stack=reinterpret_cast<const unsigned char*>(saved->esp+4);
    if(!messages::Readable(stack,0x5c)) return;
    const float distance=*reinterpret_cast<const float*>(stack+0x58);
    const bool surface=stack[0x17]!=0;
    flight->traced=surface && std::isfinite(distance) && distance>=0 && distance<=kDEFAULT_MAX_RANGE;
    flight->traceDistance=flight->traced?distance:0.0f;
}
inline void __cdecl Aim(const engine185::Registers* saved) {
    if(!saved) return;
    auto* flight=Find(saved->esi,GetCurWorld());
    if(!flight) return;
    auto* stack=reinterpret_cast<unsigned char*>(saved->esp+4);
    if(!messages::Readable(stack,0x8c)) return;
    const auto dir=*reinterpret_cast<const Vector3*>(stack+0x70);
    const auto origin=*reinterpret_cast<const Vector3*>(stack+0x80);
    if(!std::isfinite(dir.x) || !std::isfinite(dir.y) || !std::isfinite(dir.z) ||
        !std::isfinite(origin.x) || !std::isfinite(origin.y) || !std::isfinite(origin.z)) return;
    // The native target scan has just replaced [esp+0x4c] with the centre of
    // the first object on the ray. Restore the surface trace so the dot and
    // the flight path are the same point, as with Half-Life 2's laser RPG.
    const bool surface=flight->traced;
    const float distance=surface?flight->traceDistance:kDEFAULT_MAX_RANGE;
    const float bounded=(std::max)(0.0f,(std::min)(distance,kDEFAULT_MAX_RANGE));
    *reinterpret_cast<float*>(stack+0x4c)=bounded;
    flight->point=origin+dir*bounded;
    flight->normal=Normalize(dir*-1.0f);
    flight->surface=surface;
}
inline void __cdecl Finish(const engine185::Registers* saved) {
    if(!saved) return;
    auto* flight=Find(saved->esi,GetCurWorld());
    if(!flight) return;
    const auto* missile=reinterpret_cast<const unsigned char*>(saved->esi);
    // Native Missile::Sim changes its sequence when it terminates. Never
    // retain/dereference the ordnance pointer from a later render callback.
    if(!messages::Readable(missile,0x2e8) ||
        *reinterpret_cast<const int*>(missile+0x2e0)!=flight->sequence) *flight=Flight{};
}
inline void __cdecl Render() {
    if(!image || !marker::markerImage || !marker::cameraPosition ||
        IFace_GetInteger("options.entered") || IFace_IsActive("VrvHudTuner") ||
        IFace_IsActive("EditMenu") || IFace_IsActive("StatsPanel.GameChatEdit")) return;
    for(int page=1;page<=4;++page) {
        char name[32];std::snprintf(name,sizeof(name),"VrvGamePrefs%d",page);
        if(IFace_IsActive(name)) return;
    }
    const int world=GetCurWorld();
    if(world<0 || world>=3 || !Selected(GetPlayerHandle()) ||
        *reinterpret_cast<const unsigned*>(image+0xa87b730+world*4)==4) return;
    const Flight* active=nullptr;
    for(const auto& flight:flights) if(flight.identity && flight.world==world &&
        flight.owner==GetPlayerHandle() && flight.surface && Tick()-flight.tick<=1) {active=&flight;break;}
    if(!active || !marker::backend.findSprite) return;
    const int count=*reinterpret_cast<const int*>(image+0xa8b2ecc);
    if(count<=0 || count>1024) return;
    if(marker::whiteSprite<0) marker::whiteSprite=reinterpret_cast<int(__fastcall*)(const char*)>(marker::backend.findSprite)("square.1");
    if(marker::whiteSprite<0 || marker::whiteSprite>=count) return;
    const auto* sprite=image+0xa8b5ed0+marker::whiteSprite*48;
    if(!messages::Readable(sprite,48)) return;
    const float u=(*reinterpret_cast<const float*>(sprite+4)+*reinterpret_cast<const float*>(sprite+20))*0.5f;
    const float v=(*reinterpret_cast<const float*>(sprite+12)+*reinterpret_cast<const float*>(sprite+28))*0.5f;
    if(!std::isfinite(u) || !std::isfinite(v)) return;
    GuidanceState state{};state.active=state.hasSurfaceHit=true;
    state.hitPoint=active->point;state.hitNormal=active->normal;
    marker::Point camera{};marker::cameraPosition(camera);
    marker::Mesh mesh{};
    if(!BuildLaserDotMesh(state,{camera.x,camera.y,camera.z},mesh,0.18f)) return;
    for(int i=0;i<mesh.vertexCount;++i) {mesh.vertices[i].u=u;mesh.vertices[i].v=v;}
    marker::Submit(mesh,*reinterpret_cast<const int*>(sprite),*reinterpret_cast<const unsigned*>(sprite+44));
}
inline bool Remove() {
    if(overlayRegistered && image) {
        reinterpret_cast<void(__fastcall*)(void(__cdecl*)())>(image+0x14f047)(&Render);
        overlayRegistered=false;
    }
    bool ok=finishHook.Remove();ok=traceHook.Remove()&&ok;ok=aimHook.Remove()&&ok;ok=gateHook.Remove()&&ok;
    if(ok) {image=nullptr;liveExe=false;verifiedClock=nullptr;}
    flights={};return ok;
}
inline bool Install(HMODULE module) {
    flights={};
    if(image) return true;
    auto* verified=messages::VerifiedImage(module);
    if(!verified) return false;
    const unsigned char registry[]={0x8b,0xc1,0x8b,0x0d};
    if(!messages::Readable(verified+0x14f032,4) || !messages::Readable(verified+0x14f047,4) ||
        std::memcmp(verified+0x14f032,registry,4) || std::memcmp(verified+0x14f047,registry,4)) return false;
    const unsigned char gate[]={0x8b,0x86,0x1c,0x04,0,0,0x89,0x44,0x24,0x0c};
    const unsigned char aim[]={0xf3,0x0f,0x10,0x44,0x24,0x70};
    const unsigned char finish[]={0x8b,0x8c,0x24,0x9c,0,0,0};
    // 0x23d319: lea eax,[esp+0x20]; push esi. Five bytes are the hook minimum;
    // replaying both is exactly the native instruction pair.
    const unsigned char trace[]={0x8d,0x44,0x24,0x20,0x56};
    if(!gateHook.Install(module,0x23d267,gate,sizeof(gate),Gate) ||
        !aimHook.Install(module,0x23d3ed,aim,sizeof(aim),Aim) ||
        !finishHook.Install(module,0x23d4b8,finish,sizeof(finish),Finish) ||
        !traceHook.Install(module,0x23d319,trace,sizeof(trace),Trace)) {Remove();return false;}
    image=verified;
    liveExe=(module==GetModuleHandleW(nullptr) && messages::Readable(verified+0x4c8e18,4));
    verifiedClock=nullptr;
    reinterpret_cast<void(__fastcall*)(void(__cdecl*)())>(image+0x14f032)(&Render);
    overlayRegistered=true;return true;
}
}}
