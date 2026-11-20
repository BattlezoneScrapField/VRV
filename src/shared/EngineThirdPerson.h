#pragma once
#include "ThirdPersonView.h"
#include "EngineCommandMarker.h"
#include "EngineReticle.h"
#include "ThirdPersonCamera.h"
#include "TrackedTurretAim.h"
namespace vrv { namespace thirdperson {
static_assert(offsetof(Settings,bobble)==0,"native camera setting offset");
enum { SettingsStride=sizeof(Settings) };
inline unsigned char* image=nullptr;
inline void *slerp=nullptr,*nativeLaser=nullptr;
inline void *sceneTrace=nullptr,*viewTransform=nullptr,*screenProject=nullptr;
inline void *screenSprite=nullptr;
inline engine185::EventHook poseHooks[2];
inline unsigned frame=0;
inline float one=1.f;
inline Smoother smoothers[2];
inline Smoother turretSmoothers[2];
inline const void* trackedCameraCraft[2]{};
inline unsigned long long lastPose[2];
inline unsigned drawnPoses=0,simulationPoses=0;
inline unsigned char savedCalls[3][5];
inline constexpr unsigned sites[]={0x116017,0x112a10,0x1b0da4};
inline constexpr unsigned targets[]={0x336ea0,0x336ea0,0x227bd7};
inline int Current() {
    if(!image)return -1;
    const int world=*reinterpret_cast<const int*>(image+0x45d730);
    return world>=0 && world<3?Index(reinterpret_cast<const int*>(image+0xa87b730)[world]):-1;
}
__declspec(naked) inline void ForwardBlend() {
    __asm {
        cmp dword ptr [views],0
        jne original
        movss xmm3,one
    original:
        jmp dword ptr [slerp]
    }
}
__declspec(naked) inline void ChaseBlend() {
    __asm {
        cmp dword ptr [views+SettingsStride],0
        jne original
        movss xmm3,one
    original:
        jmp dword ptr [slerp]
    }
}
inline void __fastcall Laser(void* transform,void*) {
    const int view=Current();
    if(view>=0 && views[view].bz1 && !views[view].laser && marker::markerImage && marker::cameraPosition)return;
    reinterpret_cast<void(__thiscall*)(void*)>(nativeLaser)(transform);
}
// Native scene trace has register arguments AND caller-clean stack arguments.
// It is not an MSVC __fastcall function. Only AL is the boolean return value.
inline bool Trace(const marker::Point& origin,const marker::Point& direction,float& distance,marker::Point& normal,void* exclude,void** hitObject=nullptr) {
    if(!sceneTrace)return false;
    void* function=sceneTrace;const auto* from=&origin;const auto* ray=&direction;
    auto* range=&distance;auto* surface=&normal;unsigned char hit=0;
    __asm {
        push 1
        push exclude
        push hitObject
        push surface
        push range
        mov ecx,from
        mov edx,ray
        call function
        add esp,20
        mov hit,al
    }
    return hit!=0;
}
inline void __cdecl CameraPose(const engine185::Registers* registers) {
    int world=-1,mode=-1;
    if(!registers || !engine185::ReadReticleView(image,world,mode))return;
    const int view=Index(mode);
    if(view<0)return;
    auto* pose=reinterpret_cast<float*>(registers->esp+4+0x50);
    if(!messages::Readable(pose,64))return;
    const auto* player=*reinterpret_cast<const unsigned char* const*>(image+0x48d8c8);
    if(!messages::Readable(player,0x148))return;
    const float* turretAim=trackedturret::aim[world].Direction(player);
    const auto* tracked=turretAim?player:nullptr;
    if(trackedCameraCraft[view]!=tracked) {
        turretSmoothers[view]={};
        trackedCameraCraft[view]=tracked;
    }
    const auto& settings=views[view];
    if(!turretAim && !settings.yUnlock && !settings.rigid)return;
    float body[16];
    if(RenderedBody(player,*reinterpret_cast<const float*>(image+0x48c8dc),body))++drawnPoses;else ++simulationPoses;
    LARGE_INTEGER now{},rate{};QueryPerformanceCounter(&now);QueryPerformanceFrequency(&rate);
    const auto ticks=static_cast<unsigned long long>(now.QuadPart);
    Follow follow;
    follow.pitch=settings.pitch/100.f;follow.roll=settings.roll/100.f;follow.lift=static_cast<float>(settings.lift);
    follow.smooth=settings.smooth/100.f;follow.state=turretAim?&turretSmoothers[view]:&smoothers[view];
    // The native camera's anchor and offset (T-844): Shift+F2 adds its
    // configured offset in the aim basis, Shift+F3 orbits at its zoom.
    follow.origin=reinterpret_cast<const float*>(image+0x476f10);follow.orbit=view==1;
    if(view==1)follow.expectLength=*reinterpret_cast<const float*>(image+0xa86311c);
    else {const auto* offset=reinterpret_cast<const float*>(image+0x6d8494);follow.expect={offset[0],offset[1],offset[2]};}
    follow.seconds=lastPose[view] && rate.QuadPart>0?static_cast<float>(static_cast<double>(ticks-lastPose[view])/static_cast<double>(rate.QuadPart)):0.f;
    lastPose[view]=ticks;
    float next[16];memcpy(next,pose,64);
    const bool adjusted=turretAim ? AdjustTrackedCamera(next,body,turretAim,follow)
        : AdjustCamera(next,body,reinterpret_cast<const float*>(image+0x476f00),settings.yUnlock!=0,settings.rigid!=0,follow);
    if(!adjusted)return;
    if(turretAim || settings.rigid) {
        // Keep the camera offset while respecting nearby
        // terrain/objects. This is the same visual query used by native views.
        const marker::Point origin{body[12],body[13],body[14]};
        marker::Point direction{next[12]-origin.x,next[13]-origin.y,next[14]-origin.z},normal{};
        float distance=std::sqrt(Dot(direction,direction));
        if(Unit(direction) && Trace(origin,direction,distance,normal,const_cast<unsigned char*>(player)) && std::isfinite(distance)) {
            distance=(std::max)(0.f,distance-.5f);
            next[12]=origin.x+direction.x*distance;next[13]=origin.y+direction.y*distance;next[14]=origin.z+direction.z*distance;
        }
    }
    memcpy(pose,next,64);
}
// The player's view camera, *(image+0x5fc298). 0x22783 (used until T-811)
// projects with RadarCam (*(image+0x48ed58)), so third-person hitmarks were
// never placed. Same formula: 0x335d60 world -> view by the camera's matrix
// (+0x1a0), 0x2270b view -> pixels; its divide takes |w|, so a point behind
// the eye is refused here.
// The camera checked once, for callers that project many points in one frame:
// Readable is a VirtualQuery system call, too dear per point (T-787).
inline unsigned char* ViewCamera() {
    if(!image || !viewTransform || !screenProject)return nullptr;
    auto* camera=*reinterpret_cast<unsigned char* const*>(image+0x5fc298);
    return messages::Readable(camera,0x400)?camera:nullptr;
}
inline bool ProjectWith(unsigned char* camera,marker::Point point,marker::Point& pixel) {
    if(!camera)return false;
    marker::Point view{};
    reinterpret_cast<void(__thiscall*)(void*,marker::Point*,const marker::Point*)>(viewTransform)(camera+0x1a0,&view,&point);
    const float w=view.z*(*reinterpret_cast<const float*>(camera+0x18c))+*reinterpret_cast<const float*>(camera+0x19c);
    if(!std::isfinite(w) || w<.01f)return false;
    reinterpret_cast<void(__thiscall*)(void*,marker::Point*,const marker::Point*)>(screenProject)(camera,&pixel,&view);
    return std::isfinite(pixel.x) && std::isfinite(pixel.y) && pixel.x>=0 && pixel.y>=0 && pixel.x<32768 && pixel.y<32768;
}
inline bool Project(marker::Point point,marker::Point& pixel){return ProjectWith(ViewCamera(),point,pixel);}

// Same sprite, tint, alignment and HUD scale as the first-person draw at
// RVA 0x1b11d0. Only the two screen coordinates come from the chase camera.
inline bool DrawCockpitReticle(const marker::Point& pixel) {
    if(!screenSprite)return false;
    const auto* hud=*reinterpret_cast<const unsigned char* const*>(image+0x48d88c);
    const int sprite=*reinterpret_cast<const int*>(image+0x4b0e1c);
    const int count=*reinterpret_cast<const int*>(image+0xa8b2ecc);
    if(!messages::Readable(hud,0x400) || sprite<0 || sprite>=count || count>1024)return false;
    const auto color=*reinterpret_cast<const unsigned*>(image+0x46a498);
    const float x=std::round(pixel.x),y=std::round(pixel.y);
    void* draw=screenSprite;
    __asm {
        push 0x45
        push y
        push color
        movss xmm3,x
        mov edx,sprite
        mov ecx,hud
        call draw
        add esp,12
    }
    return true;
}
inline void __cdecl Render() {
    const auto hide=[](){engine185::InvalidateThirdPersonReticle();};
    const int view=Current();if(view<0 || !marker::markerImage || !marker::cameraPosition){hide();return;}
    const int count=*reinterpret_cast<const int*>(image+0xa87cbd8);
    if(count<=0 || count>320){hide();return;}
    if(marker::whiteSprite<0)marker::whiteSprite=reinterpret_cast<int(__fastcall*)(const char*)>(marker::backend.findSprite)("square.1");
    const int sprites=*reinterpret_cast<const int*>(image+0xa8b2ecc);
    if(marker::whiteSprite<0 || marker::whiteSprite>=sprites){hide();return;}
    const auto* sprite=image+0xa8b5ed0+marker::whiteSprite*48;
    const float u=(*reinterpret_cast<const float*>(sprite+4)+*reinterpret_cast<const float*>(sprite+20))*.5f;
    const float v=(*reinterpret_cast<const float*>(sprite+12)+*reinterpret_cast<const float*>(sprite+28))*.5f;
    marker::Point camera{};marker::cameraPosition(camera);bool shown=false;++frame;
    void* player=*reinterpret_cast<void**>(image+0x48d8c8);
    // One ring by default: the weapons' lasers merged at their mean origin and
    // direction (two rings side by side confused the owner). Off: one each.
    struct Ray {marker::Point origin,direction;float length;};
    Ray rays[320];int total=0;
    for(int i=0;i<count;++i) {
        const auto* transform=reinterpret_cast<const float*>(image+0x828160+i*64);
        if(!FinitePose(transform))continue;
        Ray ray{{transform[12],transform[13],transform[14]},{transform[8],transform[9],transform[10]},0};
        ray.length=std::sqrt(Dot(ray.direction,ray.direction));if(!Unit(ray.direction))continue;
        rays[total++]=ray;
    }
    if(views[view].single && total>1) {
        Ray merged{};
        for(int i=0;i<total;++i) {
            merged.origin={merged.origin.x+rays[i].origin.x,merged.origin.y+rays[i].origin.y,merged.origin.z+rays[i].origin.z};
            merged.direction={merged.direction.x+rays[i].direction.x,merged.direction.y+rays[i].direction.y,merged.direction.z+rays[i].direction.z};
            merged.length+=rays[i].length;
        }
        const float share=1.f/static_cast<float>(total);
        merged.origin={merged.origin.x*share,merged.origin.y*share,merged.origin.z*share};merged.length*=share;
        if(Unit(merged.direction)){rays[0]=merged;total=1;}
    }
    for(int i=0;i<total;++i) {
        const marker::Point origin=rays[i].origin,direction=rays[i].direction;
        marker::Point normal{};float distance=rays[i].length;
        const bool hit=Trace(origin,direction,distance,normal,player);
        if(!std::isfinite(distance) || distance<=0)continue;
        if(!hit)distance=(std::min)(distance,static_cast<float>(views[view].distance));
        const marker::Point point{origin.x+direction.x*distance,origin.y+direction.y*distance,origin.z+direction.z*distance};
        if(!hit || !Unit(normal))normal={-direction.x,-direction.y,-direction.z};
        marker::Mesh mesh;marker::Point visible=point;
        if(views[view].bz1==1) {
            marker::Point pixel{};
            if(Project(point,pixel) && DrawCockpitReticle(pixel)) {
                if(!shown) {
                    const int world=*reinterpret_cast<const int*>(image+0x45d730);
                    engine185::PublishThirdPersonReticle(std::round(pixel.x),std::round(pixel.y),world,view+1,frame,GetTickCount64());
                    shown=true;
                }
                continue;
            }
        }
        if(views[view].bz1 && (!BuildSurface(point,normal,camera,views[view],u,v,mesh,&visible) ||
            !marker::Submit(mesh,*reinterpret_cast<const int*>(sprite),*reinterpret_cast<const unsigned*>(sprite+44))))continue;
        marker::Point pixel{};
        if(!shown && Project(visible,pixel)) {
            const int world=*reinterpret_cast<const int*>(image+0x45d730);
            engine185::PublishThirdPersonReticle(pixel.x,pixel.y,world,view+1,frame,GetTickCount64());shown=true;
        }
    }
    if(!shown)hide();
}
inline bool Write(unsigned char* call,const unsigned char* bytes) {
    DWORD old=0;if(!VirtualProtect(call,5,PAGE_EXECUTE_READWRITE,&old))return false;
    memcpy(call,bytes,5);const bool flushed=FlushInstructionCache(GetCurrentProcess(),call,5)!=FALSE;
    DWORD ignored=0;return VirtualProtect(call,5,old,&ignored)!=FALSE && flushed;
}
inline bool Remove() {
    if(!image)return true;
    reinterpret_cast<void(__fastcall*)(void(__cdecl*)())>(image+0x14f047)(&Render);
    bool ok=true;for(auto& hook:poseHooks)ok=hook.Remove()&&ok;
    for(int i=0;i<3;++i)ok=Write(image+sites[i],savedCalls[i])&&ok;
    engine185::InvalidateThirdPersonReticle();
    if(ok){image=nullptr;sceneTrace=viewTransform=screenProject=screenSprite=nullptr;}return ok;
}
inline bool Install(HMODULE module) {
    if(image)return true;
    auto* base=messages::VerifiedImage(module);if(!base)return false;
    for(int i=0;i<3;++i)if(!messages::Readable(base+sites[i],5) || base[sites[i]]!=0xe8 ||
        base+sites[i]+5+*reinterpret_cast<const int*>(base+sites[i]+1)!=base+targets[i])return false;
    const unsigned char registry[]={0x8b,0xc1,0x8b,0x0d};
    if(!messages::Readable(base+0x14f032,4) || !messages::Readable(base+0x14f047,4) ||
        memcmp(base+0x14f032,registry,4) || memcmp(base+0x14f047,registry,4))return false;
    const unsigned char tracePrefix[]={0x6a,8,0x68,0xa8,0,0,0,0xb8};
    const unsigned char traceBody[]={0xe8,0xbc,0x6f,0x0c,0,0x89,0x55,0xb4,0x89,0x4d,0xb0};
    const unsigned char toView[]={0x55,0x8b,0xec,0x83,0xe4,0xf0,0x83,0xec,0x28};
    const unsigned char toScreen[]={0x55,0x8b,0xec,0x56,0x8b,0x75,0x0c,0x57,0x8b,0xf9};
    if(!messages::Readable(base+0x271d6b,23) || memcmp(base+0x271d6b,tracePrefix,sizeof(tracePrefix)) ||
        memcmp(base+0x271d6b+12,traceBody,sizeof(traceBody)) || !messages::Readable(base+0x335d60,sizeof(toView)) ||
        memcmp(base+0x335d60,toView,sizeof(toView)) || !messages::Readable(base+0x2270b,sizeof(toScreen)) ||
        memcmp(base+0x2270b,toScreen,sizeof(toScreen)))return false;
    const void* callbacks[]={&ForwardBlend,&ChaseBlend,&Laser};
    for(int i=0;i<3;++i)memcpy(savedCalls[i],base+sites[i],5);
    image=base;slerp=base+targets[0];nativeLaser=base+targets[2];sceneTrace=base+0x271d6b;viewTransform=base+0x335d60;screenProject=base+0x2270b;
    constexpr unsigned char spriteEntry[]={0x55,0x8b,0xec,0x83,0xec,0x48,0xf3,0x0f,0x11,0x5d,0xdc};
    if(messages::Readable(base+0x28182f,sizeof(spriteEntry)) && !memcmp(base+0x28182f,spriteEntry,sizeof(spriteEntry)))
        screenSprite=base+0x28182f;
    constexpr unsigned char forwardPose[]={0x8d,0x44,0x24,0x50,0x8b,0xce};
    constexpr unsigned char chasePose[]={0x8d,0x44,0x24,0x50,0x50};
    if(!poseHooks[0].Install(module,0x116228,forwardPose,sizeof(forwardPose),&CameraPose) ||
        !poseHooks[1].Install(module,0x112b80,chasePose,sizeof(chasePose),&CameraPose)) {
        for(auto& hook:poseHooks)hook.Remove();image=nullptr;return false;
    }
    for(int i=0;i<3;++i) {
        unsigned char patch[5]={};
        const auto delta=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(callbacks[i])-reinterpret_cast<std::uintptr_t>(base+sites[i]+5));
        patch[0]=0xe8;memcpy(patch+1,&delta,4);
        if(!Write(base+sites[i],patch)){for(int j=0;j<=i;++j)Write(base+sites[j],savedCalls[j]);for(auto& hook:poseHooks)hook.Remove();image=nullptr;return false;}
    }
    reinterpret_cast<void(__fastcall*)(void(__cdecl*)())>(image+0x14f032)(&Render);return true;
}
}}
