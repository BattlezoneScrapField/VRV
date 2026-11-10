#pragma once
#include "ThirdPersonView.h"
#include "EngineCommandMarker.h"
#include "EngineReticle.h"
#include "ThirdPersonCamera.h"
namespace vrv { namespace thirdperson {
static_assert(offsetof(Settings,bobble)==0,"native camera setting offset");
enum { SettingsStride=sizeof(Settings) };
inline unsigned char* image=nullptr;
inline void *slerp=nullptr,*nativeLaser=nullptr;
inline void *sceneTrace=nullptr,*projectPoint=nullptr;
inline engine185::EventHook poseHooks[2];
inline unsigned frame=0;
inline float one=1.f;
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
    if(view>=0 && views[view].bz1 && marker::markerImage && marker::cameraPosition)return;
    reinterpret_cast<void(__thiscall*)(void*)>(nativeLaser)(transform);
}
// Native scene trace has register arguments AND caller-clean stack arguments.
// It is not an MSVC __fastcall function. Only AL is the boolean return value.
inline bool Trace(const marker::Point& origin,const marker::Point& direction,float& distance,marker::Point& normal,void* exclude) {
    if(!sceneTrace)return false;
    void* function=sceneTrace;const auto* from=&origin;const auto* ray=&direction;
    auto* range=&distance;auto* surface=&normal;unsigned char hit=0;
    __asm {
        push 1
        push exclude
        push 0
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
    const int view=Current();if(view<0 || !registers || (!views[view].yUnlock && !views[view].rigid))return;
    auto* pose=reinterpret_cast<float*>(registers->esp+4+0x50);
    if(!messages::Readable(pose,64))return;
    const auto* player=*reinterpret_cast<const unsigned char* const*>(image+0x48d8c8);
    if(!messages::Readable(player,0x90))return;
    const auto* body=reinterpret_cast<const float*>(player+0x50);
    float next[16];memcpy(next,pose,64);
    if(!AdjustCamera(next,body,reinterpret_cast<const float*>(image+0x476f00),views[view].yUnlock!=0,views[view].rigid!=0))return;
    if(views[view].rigid) {
        // Keep the rigid offset behind the craft while respecting nearby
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
inline bool Project(marker::Point point,marker::Point& pixel) {
    if(!projectPoint)return false;
    reinterpret_cast<void(__stdcall*)(marker::Point*,const marker::Point*)>(projectPoint)(&pixel,&point);
    return std::isfinite(pixel.x) && std::isfinite(pixel.y) && std::isfinite(pixel.z) && pixel.z>=0 && pixel.z<=1 &&
        pixel.x>=0 && pixel.y>=0 && pixel.x<32768 && pixel.y<32768;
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
    for(int i=0;i<count;++i) {
        const auto* transform=reinterpret_cast<const float*>(image+0x828160+i*64);
        if(!FinitePose(transform))continue;
        const marker::Point origin{transform[12],transform[13],transform[14]};
        marker::Point direction{transform[8],transform[9],transform[10]},normal{};
        float distance=std::sqrt(Dot(direction,direction));if(!Unit(direction))continue;
        const bool hit=Trace(origin,direction,distance,normal,player);
        if(!std::isfinite(distance) || distance<=0)continue;
        if(!hit)distance=(std::min)(distance,static_cast<float>(views[view].distance));
        const marker::Point point{origin.x+direction.x*distance,origin.y+direction.y*distance,origin.z+direction.z*distance};
        if(!hit || !Unit(normal))normal={-direction.x,-direction.y,-direction.z};
        marker::Mesh mesh;marker::Point visible=point;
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
    if(ok){image=nullptr;sceneTrace=projectPoint=nullptr;}return ok;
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
    const unsigned char projection[]={0x55,0x8b,0xec,0x51,0x56};
    if(!messages::Readable(base+0x271d6b,23) || memcmp(base+0x271d6b,tracePrefix,sizeof(tracePrefix)) ||
        memcmp(base+0x271d6b+12,traceBody,sizeof(traceBody)) || !messages::Readable(base+0x22783,5) ||
        memcmp(base+0x22783,projection,5))return false;
    const void* callbacks[]={&ForwardBlend,&ChaseBlend,&Laser};
    for(int i=0;i<3;++i)memcpy(savedCalls[i],base+sites[i],5);
    image=base;slerp=base+targets[0];nativeLaser=base+targets[2];sceneTrace=base+0x271d6b;projectPoint=base+0x22783;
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
