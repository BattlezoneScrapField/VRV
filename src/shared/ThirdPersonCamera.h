#pragma once
#include "CommandMarker.h"
#include <algorithm>
#include <cmath>
#include <cstring>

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

// The engine's rotation quaternion, stored w, x, y, z.
struct Quat {float w,x,y,z;};
inline Quat Slerp(Quat a,Quat b,float t) {
    float d=a.w*b.w+a.x*b.x+a.y*b.y+a.z*b.z;
    if(d<0){b={-b.w,-b.x,-b.y,-b.z};d=-d;}
    float ka=1-t,kb=t;
    if(d<.9995f) {
        const float angle=std::acos((std::min)(d,1.f)),s=std::sin(angle);
        ka=std::sin(ka*angle)/s;kb=std::sin(kb*angle)/s;
    }
    return {a.w*ka+b.w*kb,a.x*ka+b.x*kb,a.y*ka+b.y*kb,a.z*ka+b.z*kb};
}
// Rows as 2.0.185's 0x336d50 writes them (right, up, front).
inline bool QuatRows(Quat q,float* m) {
    const float n=q.w*q.w+q.x*q.x+q.y*q.y+q.z*q.z;
    if(!std::isfinite(n) || n<.25f)return false;
    const float s=2/n,X=q.x*s,Y=q.y*s,Z=q.z*s;
    m[0]=1-(q.y*Y+q.z*Z);m[1]=q.x*Y-q.w*Z;m[2]=q.x*Z+q.w*Y;m[3]=0;
    m[4]=q.x*Y+q.w*Z;m[5]=1-(q.x*X+q.z*Z);m[6]=q.y*Z-q.w*X;m[7]=0;
    m[8]=q.x*Z-q.w*Y;m[9]=q.y*Z+q.w*X;m[10]=1-(q.x*X+q.y*Y);m[11]=0;
    return true;
}
// The craft as the game draws it this frame, not its 20 Hz simulation matrix
// (+0x50). The renderer (0x2b7180) slerps +0xd0 -> +0xe0 and lerps +0x130 ->
// +0x13c by the frame share (image+0x48c8dc) when +0xfc has 0x10 / 0x40.
// A camera anchored on +0x50 jumps against that drawn craft each turn: the
// rigid camera's endless micro-stutter (T-811). Data that does not describe
// the simulation pose leaves the simulation matrix in place.
inline bool RenderedBody(const unsigned char* object,float fraction,float* body) {
    const auto* sim=reinterpret_cast<const float*>(object+0x50);
    std::memcpy(body,sim,64);
    if(!FinitePose(sim))return false;
    const auto quat=[&](int offset){const auto* f=reinterpret_cast<const float*>(object+offset);return Quat{f[0],f[1],f[2],f[3]};};
    const auto* before=reinterpret_cast<const float*>(object+0x130);
    const auto* now=reinterpret_cast<const float*>(object+0x13c);
    for(int i=0;i<3;++i)if(!std::isfinite(before[i]) || !std::isfinite(now[i]))return false;
    float current[16];if(!QuatRows(quat(0xe0),current))return false;
    // The current turn must match the simulation pose it was made from.
    const marker::Point simFront{sim[8],sim[9],sim[10]},simUp{sim[4],sim[5],sim[6]};
    const marker::Point quatFront{current[8],current[9],current[10]},quatUp{current[4],current[5],current[6]};
    const float dx=now[0]-sim[12],dy=now[1]-sim[13],dz=now[2]-sim[14];
    if(!(Dot(simFront,quatFront)>.9f) || !(Dot(simUp,quatUp)>.9f) || !(dx*dx+dy*dy+dz*dz<100))return false;
    const unsigned flags=*reinterpret_cast<const unsigned*>(object+0xfc);
    const float t=std::isfinite(fraction)?(std::clamp)(fraction,0.f,1.f):1.f;
    float drawn[16];
    if(!(flags&0x10) || !QuatRows(Slerp(quat(0xd0),quat(0xe0),t),drawn))std::memcpy(drawn,current,48);
    for(int i=0;i<12;++i)if(!std::isfinite(drawn[i]))return false;
    std::memcpy(body,drawn,48);
    for(int i=0;i<3;++i)body[12+i]=flags&0x40?before[i]+(now[i]-before[i])*t:now[i];
    body[15]=1;return true;
}

// A hovercraft pitches and rolls with the ground. Following a share of that
// keeps the horizon and the target in view; 1 and 1 is the full craft basis.
inline void HoverBasis(marker::Point& right,marker::Point& up,marker::Point& front,float pitchShare,float rollShare) {
    pitchShare=(std::clamp)(pitchShare,0.f,1.f);rollShare=(std::clamp)(rollShare,0.f,1.f);
    if(pitchShare>=1 && rollShare>=1)return;
    marker::Point flat{front.x,0,front.z};
    if(!Unit(flat))return; // straight up or down: keep the craft's basis
    const marker::Point flatRight{flat.z,0,-flat.x};
    const float pitch=std::atan2(front.y,std::hypot(front.x,front.z));
    const float roll=std::atan2(Dot(right,Cross(front,flatRight)),Dot(right,flatRight));
    const float p=pitch*pitchShare,r=roll*rollShare,cp=std::cos(p),sp=std::sin(p);
    front={flat.x*cp,sp,flat.z*cp};
    const marker::Point pitchedUp{-flat.x*sp,cp,-flat.z*sp};
    right={flatRight.x*std::cos(r)+pitchedUp.x*std::sin(r),flatRight.y*std::cos(r)+pitchedUp.y*std::sin(r),flatRight.z*std::cos(r)+pitchedUp.z*std::sin(r)};
    up=Cross(front,right);
}
// Per view: the glide of the rigid basis and a steadied distance behind.
struct Smoother {bool turned=false,placed=false;marker::Point front{},up{};float behind=0,height=0;};
struct Follow {float pitch=1,roll=1,lift=0,smooth=0,seconds=0;Smoother* state=nullptr;};
inline void SmoothBasis(Smoother& state,marker::Point& right,marker::Point& up,marker::Point& front,float keep,float seconds) {
    keep=(std::min)(keep,.95f);
    if(state.turned && seconds>0 && seconds<=.5f && keep>0) {
        const float a=1-std::pow(keep,seconds*60);
        marker::Point f{state.front.x+(front.x-state.front.x)*a,state.front.y+(front.y-state.front.y)*a,state.front.z+(front.z-state.front.z)*a};
        marker::Point u{state.up.x+(up.x-state.up.x)*a,state.up.y+(up.y-state.up.y)*a,state.up.z+(up.z-state.up.z)*a};
        if(Unit(f)) {
            const float d=Dot(u,f);u={u.x-f.x*d,u.y-f.y*d,u.z-f.z*d};
            if(Unit(u)){front=f;up=u;right=Cross(up,front);}
        }
    }
    state.turned=true;state.front=front;state.up=up;
}
// Only the visual camera pose changes. Native look/weapon and simulation state
// remain the source of aiming. A rigid view follows the drawn body's yaw and
// a share of its pitch and roll; optional Y aiming adds pitch in that basis
// without freeing the yaw axis.
inline bool AdjustCamera(float* pose,const float* body,const float* aim,bool yUnlock,bool rigid,const Follow& follow=Follow{}) {
    if(!FinitePose(pose) || (!yUnlock && !rigid))return false;
    marker::Point front{},right{},up{};
    if(rigid) {
        if(!FinitePose(body))return false;
        right={body[0],body[1],body[2]};up={body[4],body[5],body[6]};front={body[8],body[9],body[10]};
        if(!Unit(right) || !Unit(up) || !Unit(front))return false;
        HoverBasis(right,up,front,follow.pitch,follow.roll);
        if(follow.state)SmoothBasis(*follow.state,right,up,front,follow.smooth,follow.seconds);
        const float dx=pose[12]-body[12],dz=pose[14]-body[14];
        float behind=(std::clamp)(std::hypot(dx,dz),.5f,1000.f);
        float height=(std::clamp)(pose[13]-body[13],-100.f,100.f);
        if(auto* state=follow.state) {
            // The native camera's own anchor may be the simulation pose: its
            // offset to the drawn body wobbles per turn, so it is steadied.
            if(state->placed && follow.seconds>0 && follow.seconds<=.5f) {
                const float a=1-std::exp(-follow.seconds/.15f);
                state->behind+=(behind-state->behind)*a;state->height+=(height-state->height)*a;
            } else {state->behind=behind;state->height=height;}
            state->placed=true;behind=state->behind;height=state->height;
        }
        const float lift=(std::clamp)(follow.lift,0.f,20.f);
        pose[12]=body[12]-front.x*behind+up.x*height;
        pose[13]=body[13]-front.y*behind+up.y*height+lift;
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
