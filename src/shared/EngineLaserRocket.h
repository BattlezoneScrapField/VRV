#pragma once
#include "EngineCommandMarker.h"
#include "LaserRocket.h"
#include <cstdio>

namespace vrv { namespace laserrocket {
// Public 2.0.185 LaserMissile::Sim. All steering, collision, attribution,
// serialization and prediction stay native. Only our ordnance bypasses the
// stock descending-flight gate; no local camera data enters simulation.
inline unsigned char* image=nullptr;
inline engine185::EventHook gateHook,aimHook,finishHook;
struct Flight {
    std::uintptr_t identity=0;
    int sequence=0,owner=0,world=-1;
    unsigned tick=0;
    bool surface=false;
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
    if(!messages::Readable(missile,0x420)) return false;
    const auto* kind=*reinterpret_cast<const unsigned char* const*>(missile+0x41c);
    return messages::Readable(kind,0xa8) &&
        std::memchr(kind+0x68,0,64) && !_stricmp(reinterpret_cast<const char*>(kind+0x68),"vrv_lmsl");
}
inline unsigned Tick() {
    if(!image || !messages::Readable(image+0x4c8e18,4)) return 0;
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
    const int owner=*reinterpret_cast<const int*>(missile+0x2e4);
    const bool selected=Selected(owner);
    // JBE consumes CF|ZF from COMISS. EventHook restores this edited snapshot
    // and replays only MOVs, leaving flags intact. Never test a bool as EAX.
    auto* registers=const_cast<engine185::Registers*>(saved);
    registers->flags=(registers->flags&~0x41u)|(selected?0u:0x40u);
    const int world=GetCurWorld();
    if(world<0 || world>=3) return;
    auto* flight=Find(saved->esi,world);
    if(flight) *flight=Flight{};
    if(!selected || owner!=GetPlayerHandle()) return;
    if(!flight) for(auto& candidate:flights) {
        if(!candidate.identity || Tick()-candidate.tick>1) {flight=&candidate;break;}
    }
    if(!flight) return; // Bounded visual capacity cannot change native steering.
    flight->identity=saved->esi;
    flight->sequence=*reinterpret_cast<const int*>(missile+0x2e0);
    flight->owner=owner;flight->world=world;flight->tick=Tick();
}
inline void __cdecl Aim(const engine185::Registers* saved) {
    if(!saved) return;
    auto* flight=Find(saved->esi,GetCurWorld());
    if(!flight) return;
    // This boundary runs only after the native terrain/mesh trace found a
    // surface. The matrix/range are the exact inputs consumed by steering.
    const auto* stack=reinterpret_cast<const unsigned char*>(saved->esp+4);
    if(!messages::Readable(stack,0x8c)) return;
    const auto dir=*reinterpret_cast<const Vector3*>(stack+0x70);
    const auto origin=*reinterpret_cast<const Vector3*>(stack+0x80);
    const float distance=*reinterpret_cast<const float*>(stack+0x4c);
    if(!std::isfinite(distance) || distance<0 || distance>kDEFAULT_MAX_RANGE) return;
    flight->point=origin+dir*distance;
    // Billboard at the actual hit, lifted toward the ray origin. No target
    // handle or target centre is used to designate or render the surface.
    flight->normal=Normalize(dir*-1.0f);
    flight->surface=std::isfinite(flight->point.x) && std::isfinite(flight->point.y) && std::isfinite(flight->point.z);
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
    bool ok=finishHook.Remove();ok=aimHook.Remove()&&ok;ok=gateHook.Remove()&&ok;
    if(ok) image=nullptr;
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
    if(!gateHook.Install(module,0x23d267,gate,sizeof(gate),Gate) ||
        !aimHook.Install(module,0x23d3ed,aim,sizeof(aim),Aim) ||
        !finishHook.Install(module,0x23d4b8,finish,sizeof(finish),Finish)) {Remove();return false;}
    image=verified;
    reinterpret_cast<void(__fastcall*)(void(__cdecl*)())>(image+0x14f032)(&Render);
    overlayRegistered=true;return true;
}
}}
