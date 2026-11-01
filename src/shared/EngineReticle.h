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
} }
