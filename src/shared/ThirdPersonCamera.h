#pragma once
#include "CommandMarker.h"
#include <algorithm>
#include <cmath>

namespace vrv { namespace thirdperson {
inline bool FinitePose(const float* matrix) {
    if(!matrix)return false;
    for(int i=0;i<16;++i)if(!std::isfinite(matrix[i]))return false;
    return true;
}
inline bool Unit(marker::Point& p) {
    const float length=std::sqrt(p.x*p.x+p.y*p.y+p.z*p.z);
    if(!std::isfinite(length) || length<.0001f)return false;
    p.x/=length;p.y/=length;p.z/=length;return true;
}
inline float Dot(marker::Point a,marker::Point b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline marker::Point Cross(marker::Point a,marker::Point b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
// Only the visual camera pose changes. Native look/weapon and simulation state
// remain the source of aiming. A rigid view follows the complete body basis;
// optional Y aiming adds pitch in that basis without freeing the yaw axis.
inline bool AdjustCamera(float* pose,const float* body,const float* aim,bool yUnlock,bool rigid) {
    if(!FinitePose(pose) || (!yUnlock && !rigid))return false;
    marker::Point front{},right{},up{};
    if(rigid) {
        if(!FinitePose(body))return false;
        right={body[0],body[1],body[2]};up={body[4],body[5],body[6]};front={body[8],body[9],body[10]};
        if(!Unit(right) || !Unit(up) || !Unit(front))return false;
        const float dx=pose[12]-body[12],dz=pose[14]-body[14];
        const float behind=(std::clamp)(std::hypot(dx,dz),.5f,1000.f);
        const float height=(std::clamp)(pose[13]-body[13],-100.f,100.f);
        pose[12]=body[12]-front.x*behind+up.x*height;
        pose[13]=body[13]-front.y*behind+up.y*height;
        pose[14]=body[14]-front.z*behind+up.z*height;
    } else {
        front={pose[8],0,pose[10]};if(!Unit(front))return false;
        right={front.z,0,-front.x};up={0,1,0};
    }
    if(yUnlock && aim) {
        marker::Point direction{aim[0],aim[1],aim[2]};
        if(!Unit(direction))return false;
        const float vertical=Dot(direction,up),horizontal=std::hypot(Dot(direction,right),Dot(direction,front));
        // Pitch stays below the singular pole and never follows aim yaw.
        const float pitch=(std::clamp)(std::atan2(vertical,horizontal),-1.553343f,1.553343f);
        const float c=std::cos(pitch),s=std::sin(pitch);
        const marker::Point oldFront=front;
        front={front.x*c+up.x*s,front.y*c+up.y*s,front.z*c+up.z*s};
        up={up.x*c-oldFront.x*s,up.y*c-oldFront.y*s,up.z*c-oldFront.z*s};
    }
    pose[0]=right.x;pose[1]=right.y;pose[2]=right.z;pose[3]=0;
    pose[4]=up.x;pose[5]=up.y;pose[6]=up.z;pose[7]=0;
    pose[8]=front.x;pose[9]=front.y;pose[10]=front.z;pose[11]=0;pose[15]=1;
    return true;
}
}}
