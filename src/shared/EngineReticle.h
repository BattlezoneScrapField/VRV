#pragma once
#include "EngineEvents.h"
#include <cmath>

namespace vrv { namespace engine185 {
// public185 main-reticle renderer, after pixel rounding and sprite draw.
// The displaced instruction has no relative operands. pushfd precedes
// pushad, so Registers::esp is four bytes below the interrupted ESP.
constexpr DWORD ReticleDrawRva=0x1b11f6;
constexpr unsigned char ReticleDrawBytes[]={0x8b,0x8e,0x70,0x05,0,0};
struct ReticleAnchor {
    float x=0,y=0;
    ULONGLONG at=0;
    bool valid=false;
    void Read(const Registers* registers,unsigned sprite,ULONGLONG now) {
        valid=false;at=now;
        if(!registers || sprite>1023) return;
        const auto* stack=reinterpret_cast<const unsigned char*>(registers->esp+4);
        if(!vrv::messages::Readable(stack,0x84)) return;
        float depth=0;
        std::memcpy(&x,stack+0x78,4);std::memcpy(&y,stack+0x14,4);std::memcpy(&depth,stack+0x80,4);
        valid=std::isfinite(x)&&std::isfinite(y)&&std::isfinite(depth)&&depth>0 &&
            x>=0 && y>=0 && x<32768 && y<32768;
    }
    bool Recent(ULONGLONG now) const {return valid && now>=at && now-at<=150;}
};
// Only presentation data crosses the native HUD and surface-reticle paths.
// The renderer frame is diagnostic metadata; freshness is bounded by time and
// the actual visual world's exact view mode, rather than a simulation turn.
struct ReticlePresentation {
    ReticleAnchor native,thirdPerson;
    int nativeWorld=-1,nativeMode=-1,thirdWorld=-1,thirdMode=-1;
    unsigned thirdFrame=0;
    void (*callback)()=nullptr;
};
inline ReticlePresentation reticlePresentation;
inline bool ReadReticleView(const unsigned char* image,int& world,int& mode) {
    if(!image || !messages::Readable(image+0x45d730,sizeof(int))) return false;
    world=*reinterpret_cast<const int*>(image+0x45d730);
    if(world<0 || world>2 || !messages::Readable(image+0xa87b730+world*sizeof(int),sizeof(int))) return false;
    mode=reinterpret_cast<const int*>(image+0xa87b730)[world];
    return mode>=0;
}
inline void NotifyReticleFollower() {
    if(reticlePresentation.callback) reticlePresentation.callback();
}
inline void PublishThirdPersonReticle(float x,float y,int world,int viewMode,unsigned frame,ULONGLONG now) {
    auto& shown=reticlePresentation;
    shown.native={};
    shown.thirdWorld=world;shown.thirdMode=viewMode;shown.thirdFrame=frame;
    shown.thirdPerson={x,y,now,world>=0 && world<=2 && (viewMode==1 || viewMode==2) &&
        std::isfinite(x) && std::isfinite(y) && x>=0 && y>=0 && x<32768 && y<32768};
    NotifyReticleFollower();
}
inline void InvalidateThirdPersonReticle() {
    reticlePresentation.thirdPerson={};
    NotifyReticleFollower();
}
inline void ResetReticlePresentation() {reticlePresentation={};}
} }
