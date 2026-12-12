#pragma once
#include "ThirdPersonView.h"
#include "EngineCommandMarker.h"
#include "EngineReticle.h"
#include "ThirdPersonCamera.h"
#include "TrackedTurretAim.h"
#include "FrameGuard.h"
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
inline constexpr unsigned cockpitCommitRva=0x2be5b0;
inline constexpr unsigned sites[]={0x116017,0x112a10,0x1b0da4,0x11493c,0x114bbe};
inline constexpr unsigned targets[]={0x336ea0,0x336ea0,0x227bd7,cockpitCommitRva,cockpitCommitRva};
inline constexpr size_t callCount=sizeof(sites)/sizeof(sites[0]);
inline constexpr size_t thirdPersonCalls=3;
inline unsigned char savedCalls[callCount][5];
inline bool callInstalled[callCount]={};
inline bool thirdPersonInstalled=false,renderRegistered=false;
struct CockpitFollow {
    const void* craft=nullptr;
    marker::Point seat{},look{};
    unsigned long long lastFrame=0;
#ifdef VRV_TEST_HOOKS
    float nativeDrift=0,stableDrift=0;
#endif
};
inline CockpitFollow cockpit[3];
// The Archer this machine's player drives, 0 in any other seat: its eye hangs
// on a gun that folds. Set by UnitOrders::UpdateSeatFire, read per frame.
inline int foldingEyeCraft=0;
inline EyeFold eyeFold;
inline unsigned long long eyeFoldFrame=0;

inline float FrameSeconds(unsigned long long& lastFrame) {
    LARGE_INTEGER now{},rate{};QueryPerformanceCounter(&now);QueryPerformanceFrequency(&rate);
    const auto ticks=static_cast<unsigned long long>(now.QuadPart);
    const float seconds=lastFrame && rate.QuadPart>0?static_cast<float>(static_cast<double>(ticks-lastFrame)/static_cast<double>(rate.QuadPart)):0.f;
    lastFrame=ticks;
    return seconds;
}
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

inline bool StabilizeCockpit(void* camera,const float* native,float* next) {
    int world=-1,mode=-1;
    if(!engine185::ReadReticleView(image,world,mode) || mode!=0 ||
       camera!=*reinterpret_cast<void* const*>(image+0x5fc298))return false;
    const auto* player=*reinterpret_cast<const unsigned char* const*>(image+0x48d8c8);
    const auto* aim=trackedturret::aim[world].Direction(player);
    auto& follow=cockpit[world];
    const bool liveExe=image==reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
    if(!aim || (liveExe ? (reinterpret_cast<std::uintptr_t>(player)<0x10000u) : !messages::Readable(player,0x148))){follow={};return false;}
    if((liveExe ? (reinterpret_cast<std::uintptr_t>(native)<0x10000u) : !messages::Readable(native,64)) || !FinitePose(native))return false;
    float body[16];
    RenderedBody(player,*reinterpret_cast<const float*>(image+0x48c8dc),body,true);
    if(!FinitePose(body))return false;
    if(follow.craft!=player) {
        const marker::Point seat{native[12]-body[12],native[13]-body[13],native[14]-body[14]};
        if(Dot(seat,seat)>400.f)return false;
        follow={};follow.craft=player;follow.seat=seat;
    }
    marker::Point front{};
    if(!FollowTrackedAim(aim,front,&follow.look,FrameSeconds(follow.lastFrame)))return false;
    marker::Point right{front.z,0,-front.x};
    if(!Unit(right))return false;
    const auto up=Cross(front,right);
    // Carry the eye with the rendered centre of the hull. The sampled seat
    // offset stays in world axes, so hull rotation cannot swing it sideways.
    const float stable[16]={right.x,right.y,right.z,0, up.x,up.y,up.z,0,
        front.x,front.y,front.z,0, body[12]+follow.seat.x,body[13]+follow.seat.y,body[14]+follow.seat.z,1};
#ifdef VRV_TEST_HOOKS
    // Native versus stabilized lateral displacement, both against this same
    // rendered pose: the sideways share of the eye's drift from its seat.
    const auto lateral=[&](const float* eye) {
        const marker::Point seat{eye[12]-body[12],eye[13]-body[13],eye[14]-body[14]};
        return std::fabs((seat.x-follow.seat.x)*right.x+(seat.y-follow.seat.y)*right.y+(seat.z-follow.seat.z)*right.z);
    };
    follow.nativeDrift=(std::max)(follow.nativeDrift,lateral(native));
    follow.stableDrift=(std::max)(follow.stableDrift,lateral(stable));
#endif
    memcpy(next,stable,sizeof(stable));
    return true;
}

// T-1082: an eye hung upside down and backwards on its hull. The Archer's
// hp_eyepoint (the craft's eye, obj+0x728, found by name at 0x13fa1b) is a
// child of its gun, turret_x_1 under turret_y_1 under hp_dummyroot_1; the two
// parents each turn -90 deg about x, so with the gun folded for driving the
// eye's up and front point down and backwards (fvartl_skel.msh rest pose):
// the cockpit view was upside down and "forward" drove away from it. Turned
// 180 deg about its own right axis it faces the hull's front again. An eye the
// right way up (any other craft, a deployed Archer) is never touched. Only the
// local view changes; the simulation keeps the engine's eye.
inline bool UprightEye(void* camera,const float* pose,float* out) {
    if(camera!=*reinterpret_cast<void* const*>(image+0x5fc298))return false;
    const auto* player=*reinterpret_cast<const unsigned char* const*>(image+0x48d8c8);
    const bool liveExe=image==reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
    if(liveExe ? (reinterpret_cast<std::uintptr_t>(player)<0x10000u) : !messages::Readable(player,0x148))return false;
    if((liveExe ? (reinterpret_cast<std::uintptr_t>(pose)<0x10000u) : !messages::Readable(pose,64)) || !FinitePose(pose))return false;
    float body[16];
    RenderedBody(player,*reinterpret_cast<const float*>(image+0x48c8dc),body);
    if(!FinitePose(body))return false;
    const marker::Point up{pose[4],pose[5],pose[6]},front{pose[8],pose[9],pose[10]};
    const marker::Point hullUp{body[4],body[5],body[6]},hullFront{body[8],body[9],body[10]};
    const bool turned=Dot(up,hullUp)< -.1f && Dot(front,hullFront)< -.1f;
    if(turned) {
        memcpy(out,pose,64);
        for(int i=4;i<11;++i)if(i!=7)out[i]=-pose[i];
    }
    // T-1084: level while that gun folds. +0x2e0 the handle, +0x590 the deploy state.
    if(!foldingEyeCraft || (!liveExe && !messages::Readable(player,0x594)) ||
       *reinterpret_cast<const int*>(player+0x2e0)!=foldingEyeCraft){eyeFold={};return turned;}
    float upright[16];memcpy(upright,turned?out:pose,64);
    return LevelEye(eyeFold,player,*reinterpret_cast<const int*>(player+0x590),FrameSeconds(eyeFoldFrame),body,upright,out) || turned;
}

// Both cockpit calls are thiscall(camera, pose). Use a local copy because the
// incoming pose can belong to the model node rather than the caller's stack.
inline void __fastcall CommitCockpit(void* camera,void*,const float* pose) {
    float upright[16];
    if(UprightEye(camera,pose,upright))pose=upright;
    float stable[16];
    // Cockpit bobble (third.f1.bobble) Off, the default, holds the eye on the
    // hull; On passes the native sway through untouched.
    const bool held=!cockpitBobble && StabilizeCockpit(camera,pose,stable);
    reinterpret_cast<void(__thiscall*)(void*,const float*)>(image+cockpitCommitRva)(camera,
        held?stable:pose);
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
    const bool liveExe=image && image==reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
    auto* pose=reinterpret_cast<float*>(registers->esp+4+0x50);
    if(liveExe ? (reinterpret_cast<std::uintptr_t>(pose)<0x10000u) : !messages::Readable(pose,64))return;
    const auto* player=*reinterpret_cast<const unsigned char* const*>(image+0x48d8c8);
    if(liveExe ? (reinterpret_cast<std::uintptr_t>(player)<0x10000u) : !messages::Readable(player,0x148))return;
    const float* turretAim=trackedturret::aim[world].Direction(player);
    const auto* tracked=turretAim?player:nullptr;
    if(trackedCameraCraft[view]!=tracked) {
        turretSmoothers[view]={};
        trackedCameraCraft[view]=tracked;
    }
    const auto& settings=views[view];
    if(!turretAim && !settings.yUnlock && !settings.rigid)return;
    float body[16];
    if(RenderedBody(player,*reinterpret_cast<const float*>(image+0x48c8dc),body,turretAim!=nullptr))++drawnPoses;else ++simulationPoses;
    Follow follow;
    follow.pitch=settings.pitch/100.f;follow.roll=settings.roll/100.f;follow.lift=static_cast<float>(settings.lift);
    follow.smooth=settings.smooth/100.f;follow.state=turretAim?&turretSmoothers[view]:&smoothers[view];
    // The native camera's anchor and offset (T-844): Shift+F2 adds its
    // configured offset in the aim basis, Shift+F3 orbits at its zoom.
    follow.origin=reinterpret_cast<const float*>(image+0x476f10);follow.orbit=view==1;
    if(view==1)follow.expectLength=*reinterpret_cast<const float*>(image+0xa86311c);
    else {const auto* offset=reinterpret_cast<const float*>(image+0x6d8494);follow.expect={offset[0],offset[1],offset[2]};}
    follow.seconds=FrameSeconds(lastPose[view]);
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
// The camera checked once per rendered frame & lifecycle epoch, for callers that
// project many points in one frame: Readable is a VirtualQuery system call, too
// dear per point (T-787). Scoped per thread and invalidated across frames, hook
// install/remove, mission transitions, and DXGI swap-chain/device resets (P1-03).
inline void InvalidateReadableCaches() noexcept {
    vrv::perf::BumpRenderLifecycleEpoch();
}
inline unsigned char* ViewCamera() {
    if(!image || !viewTransform || !screenProject)return nullptr;
    auto* camera=*reinterpret_cast<unsigned char* const*>(image+0x5fc298);
    if(!camera)return nullptr;
    if(image==reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr))) {
        struct CamCache { unsigned char* cam=nullptr; unsigned char* img=nullptr; unsigned long long epoch=0; };
        static thread_local CamCache cache;
        const auto epoch=vrv::perf::RenderFrameEpoch();
        if(cache.cam==camera && cache.img==image && cache.epoch==epoch)return camera;
        if(!messages::Readable(camera,0x400))return nullptr;
        cache={camera,image,epoch};
        return camera;
    }
    return messages::Readable(camera,0x400)?camera:nullptr;
}
inline bool ProjectUnclippedWith(unsigned char* camera,marker::Point point,marker::Point& pixel) {
    if(!camera)return false;
    marker::Point view{};
    reinterpret_cast<void(__thiscall*)(void*,marker::Point*,const marker::Point*)>(viewTransform)(camera+0x1a0,&view,&point);
    const float w=view.z*(*reinterpret_cast<const float*>(camera+0x18c))+*reinterpret_cast<const float*>(camera+0x19c);
    if(!std::isfinite(w) || w<.01f)return false;
    reinterpret_cast<void(__thiscall*)(void*,marker::Point*,const marker::Point*)>(screenProject)(camera,&pixel,&view);
    return std::isfinite(pixel.x) && std::isfinite(pixel.y);
}
inline bool ProjectWith(unsigned char* camera,marker::Point point,marker::Point& pixel) {
    return ProjectUnclippedWith(camera,point,pixel) && pixel.x>=0 && pixel.y>=0 && pixel.x<32768 && pixel.y<32768;
}
inline bool Project(marker::Point point,marker::Point& pixel){return ProjectWith(ViewCamera(),point,pixel);}

// Same sprite, tint, alignment and HUD scale as the first-person draw at
// RVA 0x1b11d0. Only the two screen coordinates come from the chase camera.
inline bool DrawCockpitReticle(const marker::Point& pixel) {
    if(!screenSprite)return false;
    const auto* hud=*reinterpret_cast<const unsigned char* const*>(image+0x48d88c);
    const int sprite=*reinterpret_cast<const int*>(image+0x4b0e1c);
    const int count=*reinterpret_cast<const int*>(image+0xa8b2ecc);
    if(!hud || sprite<0 || sprite>=count || count>1024)return false;
    if(image==reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr))) {
        struct HudCache { const unsigned char* hud=nullptr; unsigned char* img=nullptr; unsigned long long epoch=0; unsigned renderFrame=0; };
        static thread_local HudCache cache;
        const auto epoch=vrv::perf::RenderFrameEpoch();
        if(cache.hud!=hud || cache.img!=image || cache.epoch!=epoch || cache.renderFrame!=frame) {
            if(!messages::Readable(hud,0x400))return false;
            cache={hud,image,epoch,frame};
        }
    } else if(!messages::Readable(hud,0x400))return false;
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
    vrv::perf::BumpRenderFrameEpoch();
    void* player=*reinterpret_cast<void**>(image+0x48d8c8);
    // Match CameraPose's render-frame interpolated hull position and smoothed
    // tracked turret aim so the 3rd-person reticle never sawtooth-stutters at
    // 20 Hz against the smoothly gliding camera while driving.
    marker::Point renderOffset{};
    bool useTrackedLook=false;
    marker::Point trackedLook{};
    const auto* playerBytes=static_cast<const unsigned char*>(player);
    const bool liveExe=image==reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
    const bool playerReadable=playerBytes && (liveExe
        ? (reinterpret_cast<std::uintptr_t>(playerBytes)>=0x10000u)
        : messages::Readable(playerBytes,0x148));
    const int curWorld=*reinterpret_cast<const int*>(image+0x45d730);
    const float* turretAim=(playerReadable && curWorld>=0 && curWorld<3)
        ? trackedturret::aim[curWorld].Direction(playerBytes) : nullptr;
    if(playerReadable) {
        float body[16]{};
        if(RenderedBody(playerBytes,*reinterpret_cast<const float*>(image+0x48c8dc),body,turretAim!=nullptr)) {
            const auto* sim=reinterpret_cast<const float*>(playerBytes+0x50);
            if(FinitePose(sim) && FinitePose(body)) {
                const marker::Point delta{body[12]-sim[12],body[13]-sim[13],body[14]-sim[14]};
                if(Dot(delta,delta)<100.f) renderOffset=delta;
            }
        }
        if(turretAim && trackedCameraCraft[view]==playerBytes) {
            marker::Point cand=turretSmoothers[view].trackedLook;
            if(Unit(cand)) { trackedLook=cand; useTrackedLook=true; }
        }
    }
    // One ring by default: the weapons' lasers merged at their mean origin and
    // direction (two rings side by side confused the owner). Off: one each.
    struct Ray {marker::Point origin,direction;float length;};
    Ray rays[320];int total=0;
    for(int i=0;i<count;++i) {
        const auto* transform=reinterpret_cast<const float*>(image+0x828160+i*64);
        if(!FinitePose(transform))continue;
        Ray ray{{transform[12]+renderOffset.x,transform[13]+renderOffset.y,transform[14]+renderOffset.z},
                {transform[8],transform[9],transform[10]},0};
        ray.length=std::sqrt(Dot(ray.direction,ray.direction));if(!Unit(ray.direction))continue;
        if(useTrackedLook && Dot(ray.direction,trackedLook)>0.96f) ray.direction=trackedLook;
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
    if(renderRegistered)reinterpret_cast<void(__fastcall*)(void(__cdecl*)())>(image+0x14f047)(&Render);
    bool ok=true;for(auto& hook:poseHooks)ok=hook.Remove()&&ok;
    for(size_t i=0;i<callCount;++i)if(callInstalled[i])ok=Write(image+sites[i],savedCalls[i])&&ok;
    trackedturret::cockpitCameraReady=false;
    for(auto& view:cockpit)view={};
    engine185::InvalidateThirdPersonReticle();
    InvalidateReadableCaches();
    if(ok){image=nullptr;for(auto& installed:callInstalled)installed=false;
        sceneTrace=viewTransform=screenProject=screenSprite=nullptr;
        slerp=nativeLaser=nullptr;thirdPersonInstalled=renderRegistered=false;}return ok;
}
inline bool Install(HMODULE module) {
    if(image)return true;
    auto* base=messages::VerifiedImage(module);if(!base)return false;
    const auto matchesCall=[&](size_t i) {
        const auto* call=base+sites[i];
        return messages::Readable(call,5) && call[0]==0xe8 && call+5+*reinterpret_cast<const int*>(call+1)==base+targets[i];
    };
    // The cockpit commits are a stabilization path of their own (T-959): a
    // third-person path that cannot be proven never removes the cockpit.
    const bool cockpitCalls=matchesCall(3)&&matchesCall(4);
    bool thirdPerson=matchesCall(0)&&matchesCall(1)&&matchesCall(2);
    if(thirdPerson) {
        const unsigned char registry[]={0x8b,0xc1,0x8b,0x0d};
        thirdPerson=!(!messages::Readable(base+0x14f032,4) || !messages::Readable(base+0x14f047,4) ||
            memcmp(base+0x14f032,registry,4) || memcmp(base+0x14f047,registry,4));
        if(thirdPerson) {
            const unsigned char tracePrefix[]={0x6a,8,0x68,0xa8,0,0,0,0xb8};
            const unsigned char traceBody[]={0xe8,0xbc,0x6f,0x0c,0,0x89,0x55,0xb4,0x89,0x4d,0xb0};
            const unsigned char toView[]={0x55,0x8b,0xec,0x83,0xe4,0xf0,0x83,0xec,0x28};
            const unsigned char toScreen[]={0x55,0x8b,0xec,0x56,0x8b,0x75,0x0c,0x57,0x8b,0xf9};
            thirdPerson=!(!messages::Readable(base+0x271d6b,23) || memcmp(base+0x271d6b,tracePrefix,sizeof(tracePrefix)) ||
                memcmp(base+0x271d6b+12,traceBody,sizeof(traceBody)) || !messages::Readable(base+0x335d60,sizeof(toView)) ||
                memcmp(base+0x335d60,toView,sizeof(toView)) || !messages::Readable(base+0x2270b,sizeof(toScreen)) ||
                memcmp(base+0x2270b,toScreen,sizeof(toScreen)));
        }
    }
    if(!thirdPerson && !cockpitCalls)return false;
    const void* callbacks[callCount]={&ForwardBlend,&ChaseBlend,&Laser,&CommitCockpit,&CommitCockpit};
    size_t chosen[callCount],chosenCount=0;
    if(thirdPerson) {
        for(size_t i=0;i<thirdPersonCalls;++i){chosen[chosenCount++]=i;memcpy(savedCalls[i],base+sites[i],5);}
    }
    if(cockpitCalls)for(int i=3;i<5;++i){chosen[chosenCount++]=i;memcpy(savedCalls[i],base+sites[i],5);}
    image=base;
    if(thirdPerson) {
        slerp=base+targets[0];nativeLaser=base+targets[2];sceneTrace=base+0x271d6b;viewTransform=base+0x335d60;screenProject=base+0x2270b;
        constexpr unsigned char spriteEntry[]={0x55,0x8b,0xec,0x83,0xec,0x48,0xf3,0x0f,0x11,0x5d,0xdc};
        if(messages::Readable(base+0x28182f,sizeof(spriteEntry)) && !memcmp(base+0x28182f,spriteEntry,sizeof(spriteEntry)))
            screenSprite=base+0x28182f;
        constexpr unsigned char forwardPose[]={0x8d,0x44,0x24,0x50,0x8b,0xce};
        constexpr unsigned char chasePose[]={0x8d,0x44,0x24,0x50,0x50};
        if(!poseHooks[0].Install(module,0x116228,forwardPose,sizeof(forwardPose),&CameraPose) ||
            !poseHooks[1].Install(module,0x112b80,chasePose,sizeof(chasePose),&CameraPose)) {
            // The third-person observer cannot bind; the cockpit still can.
            for(auto& hook:poseHooks)hook.Remove();
            slerp=nativeLaser=sceneTrace=viewTransform=screenProject=screenSprite=nullptr;
            thirdPerson=false;chosenCount=0;
            if(cockpitCalls){chosen[chosenCount++]=3;chosen[chosenCount++]=4;}
        }
    }
    if(!chosenCount){image=nullptr;return false;}
    for(size_t k=0;k<chosenCount;++k) {
        unsigned char patch[5]={};
        const auto delta=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(callbacks[chosen[k]])-reinterpret_cast<std::uintptr_t>(base+sites[chosen[k]]+5));
        patch[0]=0xe8;memcpy(patch+1,&delta,4);
        if(!Write(base+sites[chosen[k]],patch)) {
            for(size_t j=0;j<k;++j)Write(base+sites[chosen[j]],savedCalls[chosen[j]]);
            for(auto& hook:poseHooks)hook.Remove();
            image=nullptr;return false;
        }
        callInstalled[chosen[k]]=true;
    }
    thirdPersonInstalled=thirdPerson;
    InvalidateReadableCaches();
    trackedturret::cockpitCameraReady=callInstalled[3]&&callInstalled[4];
    if(thirdPerson) {
        reinterpret_cast<void(__fastcall*)(void(__cdecl*)())>(image+0x14f032)(&Render);
        renderRegistered=true;
    }
    return true;
}
}}
