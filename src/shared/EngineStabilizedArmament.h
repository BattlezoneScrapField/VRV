#pragma once
#include "EngineApiProfile.h"
#include "EngineReticle.h"
#include "TrackedTurretAim.h"
#include <cmath>

namespace vrv { namespace stabilizedarmament {

// Convert the stock turret orientation through its level reference frame
// and back into the actual chassis frame before hardpoints and firing.
inline Vector InWorld(const Vector& axis, float x, float z) {
    return Vector{z * axis.x + x * axis.z, axis.y, z * axis.z - x * axis.x};
}

inline void Stabilize(const Matrix& hull, Matrix& barrel, float x, float z) {
    const auto compensate = [&](const Vector& axis) {
        const Vector world=InWorld(axis,x,z);
        const auto project = [&](const Vector& onto) {
            return world.x * onto.x + world.y * onto.y + world.z * onto.z;
        };
        return Vector{project(hull.right), project(hull.up), project(hull.front)};
    };
    barrel.right = compensate(barrel.right);
    barrel.up = compensate(barrel.up);
    barrel.front = compensate(barrel.front);
}

inline engine185::EventHook barrelUpdated;
inline const unsigned char* engineImage=nullptr;

inline Vector Rotate(const Matrix& basis,const Vector& axis) {
    return Vector{basis.right.x*axis.x+basis.up.x*axis.y+basis.front.x*axis.z,
        basis.right.y*axis.x+basis.up.y*axis.y+basis.front.y*axis.z,
        basis.right.z*axis.x+basis.up.z*axis.y+basis.front.z*axis.z};
}

inline const unsigned char* Parent(const unsigned char* node) {
    return *reinterpret_cast<const unsigned char* const*>(node+0xf0);
}

inline void __cdecl AfterUpdate(const engine185::Registers* registers) {
    // ESI is the tracked craft. The whole turret tree has its native local
    // transforms now. A nested elevation joint inherits the stabilized turntable.
    const auto* hull = reinterpret_cast<const unsigned char*>(registers->esi);
    const Handle craftHandle = *reinterpret_cast<const Handle*>(hull + 0x2e0);
    const bool network = IsNetworkOn();
    const Handle player = GetPlayerHandle();
    if(network) {
        if(!craftHandle || !IsPlayer(craftHandle)) return;
    } else {
        if(!player || player != craftHandle) return;
    }
    const int count=*reinterpret_cast<const int*>(hull+0x524);
    if(count<1 || count>8)return;
    const auto* const* controllers=reinterpret_cast<const unsigned char* const*>(hull+0x9f0);
    unsigned char* nodes[8]{};
    for(int i=0;i<count;++i)
        if(controllers[i])nodes[i]=*reinterpret_cast<unsigned char* const*>(controllers[i]+0x10);
    const auto& chassis=*reinterpret_cast<const Matrix*>(hull+0x50);
    const float horizontal=std::hypot(chassis.front.x,chassis.front.z);
    const bool isLocal = (player != 0) && (player == craftHandle);
    int world=-1,mode=-1;
    const bool readView=isLocal && engine185::ReadReticleView(engineImage,world,mode);
    const bool stabilizedView=readView && (mode==1 || mode==2 || (mode==0 && trackedturret::cockpitCameraReady));
    if(readView && !stabilizedView) trackedturret::aim[world]={};
    const bool haveHeading=horizontal>.1f && std::isfinite(horizontal);
    float x = 0.0f, z = 1.0f;
    if(network) {
        // Lockstep MPI determinism: every peer stabilizes every human-piloted tracked craft
        // using strictly the synchronized chassis heading (zero local camera mode or
        // per-peer trackedturret::aim feedback into simulation transforms).
        if(!haveHeading) return;
        x = chassis.front.x / horizontal;
        z = chassis.front.z / horizontal;
        if(stabilizedView) {
            auto& aim = trackedturret::aim[world];
            aim.craft = hull;
            aim.x = x;
            aim.z = z;
        }
    } else {
        if(!haveHeading && (!stabilizedView || trackedturret::aim[world].craft!=hull)) return;
        x=haveHeading ? chassis.front.x/horizontal : trackedturret::aim[world].x;
        z=haveHeading ? chassis.front.z/horizontal : trackedturret::aim[world].z;
        if(stabilizedView) {
            auto& aim=trackedturret::aim[world];
            const auto now=GetTime();
            aim.Update(hull,now,x,z);
            x=aim.x;
            z=aim.z;
        }
    }
    const unsigned char* primary=nullptr;
    int primaryDepth=-1;
    for(auto* node:nodes) {
        if(!node)continue;
        const auto* parent=Parent(node);
        Matrix below{};
        below.right=Vector{1,0,0};
        below.up=Vector{0,1,0};
        below.front=Vector{0,0,1};
        bool inherited=false;
        int depth=0;
        for(;parent && parent!=hull && depth<32;parent=Parent(parent),++depth) {
            for(const auto* other:nodes)if(parent==other)inherited=true;
            const auto& matrix=*reinterpret_cast<const Matrix*>(parent+0x50);
            below.right=Rotate(matrix,below.right);
            below.up=Rotate(matrix,below.up);
            below.front=Rotate(matrix,below.front);
        }
        if(parent!=hull)continue;
        if(depth>primaryDepth){primary=node;primaryDepth=depth;}
        if(inherited)continue;

        auto& barrel=*reinterpret_cast<Matrix*>(node+0x50);
        Matrix actual=below;
        actual.right=Rotate(chassis,below.right);
        actual.up=Rotate(chassis,below.up);
        actual.front=Rotate(chassis,below.front);
        barrel.right=Rotate(below,barrel.right);
        barrel.up=Rotate(below,barrel.up);
        barrel.front=Rotate(below,barrel.front);
        Stabilize(actual,barrel,x,z);
    }
    if(!stabilizedView || !primary)return;
    auto& aim=trackedturret::aim[world];
    Vector direction{0,0,1};
    for(auto* node=primary;node!=hull;node=Parent(node))
        direction=Rotate(*reinterpret_cast<const Matrix*>(node+0x50),direction);
    direction=Rotate(chassis,direction);
    aim.direction[0]=direction.x;
    aim.direction[1]=direction.y;
    aim.direction[2]=direction.z;
    aim.hasDirection=true;
#ifdef VRV_TEST_HOOKS
    aim.inputX=*reinterpret_cast<const float*>(hull+0x710);
    aim.inputY=*reinterpret_cast<const float*>(hull+0x714);
#endif
}

inline bool Install(HMODULE module) {
    // The native tracked turret virtual updates every controller through
    // 0x2248ef. This covers all tracked variants using it, irrespective of ODF.
    constexpr DWORD site = 0x12e20e;
    constexpr unsigned char bytes[]{0x5f,0x5e,0x5b,0x8b,0xe5};
    auto* image = engine185::VerifiedApiImage(module);
    if(!image || !messages::Readable(image+0x12e1f7,5) ||
       std::memcmp(image+0x12e1f7,"\xe8\xf3\x66\x0f\x00",5)) return false;
    for(const auto& api : engine185::ApiSites)
        if(site < api.rva + api.size && api.rva < site + sizeof(bytes)) return false;
    if(!barrelUpdated.Install(module, site, bytes, sizeof(bytes), &AfterUpdate)) return false;
    engineImage=image;
    return true;
}

} }
