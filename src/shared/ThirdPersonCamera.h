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
inline bool RenderedBody(const unsigned char* object,float fraction,float* body,bool translationOnly=false) {
    const auto* sim=reinterpret_cast<const float*>(object+0x50);
    std::memcpy(body,sim,64);
    if(!FinitePose(sim))return false;
    const auto quat=[&](int offset){const auto* f=reinterpret_cast<const float*>(object+offset);return Quat{f[0],f[1],f[2],f[3]};};
    const auto* before=reinterpret_cast<const float*>(object+0x130);
    const auto* now=reinterpret_cast<const float*>(object+0x13c);
    for(int i=0;i<3;++i)if(!std::isfinite(before[i]) || !std::isfinite(now[i]))return false;
    const float dx=now[0]-sim[12],dy=now[1]-sim[13],dz=now[2]-sim[14];
    if(!(dx*dx+dy*dy+dz*dz<100))return false;
    const unsigned flags=*reinterpret_cast<const unsigned*>(object+0xfc);
    const float t=std::isfinite(fraction)?(std::clamp)(fraction,0.f,1.f):1.f;
    // Tracked views take their basis from the turret. A missing or stale
    // hull quaternion should not discard a valid render-frame translation.
    if(!translationOnly || !(flags&0x40)) {
        float current[16];if(!QuatRows(quat(0xe0),current))return false;
        const marker::Point simFront{sim[8],sim[9],sim[10]},simUp{sim[4],sim[5],sim[6]};
        const marker::Point quatFront{current[8],current[9],current[10]},quatUp{current[4],current[5],current[6]};
        if(!(Dot(simFront,quatFront)>.9f) || !(Dot(simUp,quatUp)>.9f))return false;
        float drawn[16];
        if(!(flags&0x10) || !QuatRows(Slerp(quat(0xd0),quat(0xe0),t),drawn))std::memcpy(drawn,current,48);
        for(int i=0;i<12;++i)if(!std::isfinite(drawn[i]))return false;
        if(!translationOnly)std::memcpy(body,drawn,48);
    }
    for(int i=0;i<3;++i)body[12+i]=flags&0x40?before[i]+(now[i]-before[i])*t:now[i];
    body[15]=1;return true;
}

// The craft's compass heading. The nose's level direction alone swings wildly
// as the nose nears vertical (a hovering craft tumbling nose down, T-844);
// there the level line of the craft's own front-up plane takes over, which
// stays the heading through a vertical nose. Away from vertical the nose
// alone decides, exactly as before.
inline bool Heading(marker::Point front,marker::Point up,marker::Point& flat) {
    flat={front.x,0,front.z};
    const float level=std::sqrt(flat.x*flat.x+flat.z*flat.z);
    if(!std::isfinite(level))return false;
    constexpr float kVERTICAL=.35f; // nose within ~20 degrees of vertical
    if(level<kVERTICAL) {
        // Smooth in the craft's rotation: no sign switch at the vertical,
        // where noise in up.y would flip the camera half round.
        const float w=(1-level/kVERTICAL)*(1-level/kVERTICAL);
        flat.x+=(front.x*up.y-up.x*front.y)*w;
        flat.z+=(front.z*up.y-up.z*front.y)*w;
    }
    return Unit(flat);
}
// A hovercraft pitches and rolls with the ground. Following a share of that
// keeps the horizon and the target in view; 1 and 1 is the full craft basis.
inline void HoverBasis(marker::Point& right,marker::Point& up,marker::Point& front,float pitchShare,float rollShare) {
    pitchShare=(std::clamp)(pitchShare,0.f,1.f);rollShare=(std::clamp)(rollShare,0.f,1.f);
    if(pitchShare>=1 && rollShare>=1)return;
    marker::Point flat{};
    if(!Heading(front,up,flat))return; // no heading at all: keep the craft's basis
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
struct Smoother {
    bool turned=false,placed=false,offsetSet=false,proven=false;
    marker::Point front{},up{},offset{},trackedLook{};
    float behind=0,height=0;
};
// origin: the native camera's anchor (aim position, image+0x476f10). With it
// the rigid camera keeps the native offset in its own frame instead of the
// native pose's momentary place (T-844). orbit: Shift+F3's orbit camera;
// expect: Shift+F2's configured offset; expectLength: Shift+F3's zoom.
struct Follow {
    float pitch=1,roll=1,lift=0,smooth=0,seconds=0;Smoother* state=nullptr;
    const float* origin=nullptr;bool orbit=false;marker::Point expect{};float expectLength=0;
};
// The native camera's offset from its anchor in the native frame (T-844,
// 2.0.185). Shift+F2 (0x115f00..0x116228) adds a configured offset in the
// aim basis, rotated with the aim's pitch: right*x + up*y + front*z of the
// camera's own rows (0x11603a), image+0x6d8494/98/9c. Shift+F3
// (0x1126dd..0x112b80) orbits the aim position in the level aim basis at the
// zoom image+0xa86311c. Both then shorten it to the ground (scene trace). The
// native camera therefore swings around the craft with the look pitch, the
// orbit and the ground; the rigid camera keeps only the offset: F2's in the
// camera frame, F3's as height and distance behind.
inline bool NativeOffset(const float* pose,const float* origin,bool orbit,marker::Point& local) {
    if(!FinitePose(pose) || !origin)return false;
    const marker::Point d{pose[12]-origin[0],pose[13]-origin[1],pose[14]-origin[2]};
    if(!std::isfinite(d.x) || !std::isfinite(d.y) || !std::isfinite(d.z))return false;
    if(orbit) {
        const float behind=std::hypot(d.x,d.z);
        local={0,d.y,-behind};
    } else {
        marker::Point front{pose[8],pose[9],pose[10]},right{pose[0],pose[1],pose[2]};
        if(!Unit(front))return false;
        const float k=Dot(right,front);right={right.x-front.x*k,right.y-front.y*k,right.z-front.z*k};
        if(!Unit(right))return false;
        const marker::Point up=Cross(front,right);
        local={Dot(d,right),Dot(d,up),Dot(d,front)};
    }
    return std::isfinite(local.x) && std::isfinite(local.y) && std::isfinite(local.z);
}
// The offset the rigid camera keeps: the native's full one, not a frame cut
// short by the ground, since the rigid view traces its own way back. A native
// length is believed once a frame matched it exactly (the read is proven);
// without it a parallel, shorter offset fades in over 1.5 s (zoom in).
inline marker::Point RestOffset(Smoother& state,marker::Point local,const Follow& follow) {
    const float length=std::sqrt(Dot(local,local));
    float full=0;
    if(length>.01f && std::isfinite(length)) {
        float expected=follow.orbit?follow.expectLength:std::sqrt(Dot(follow.expect,follow.expect));
        if(!std::isfinite(expected))expected=0;
        bool along=expected>.5f && expected<1000 && length<=expected*1.01f+.02f;
        if(along && !follow.orbit)along=Dot(local,follow.expect)/(length*expected)>.999f;
        if(along) {
            if(std::fabs(length-expected)<=expected*.01f+.02f)state.proven=true;
            if(state.proven)full=expected;
        }
    }
    const bool timed=follow.seconds>0 && follow.seconds<=.5f;
    marker::Point target=local;bool faded=false;
    if(full>0) {
        const float k=full/length;target={local.x*k,local.y*k,local.z*k};
    } else if(state.offsetSet && length>.01f) {
        const float kept=std::sqrt(Dot(state.offset,state.offset));
        if(kept>length && Dot(local,state.offset)/(length*kept)>.995f) {
            const float a=timed?1-std::exp(-follow.seconds/1.5f):0.f,k=(kept+(length-kept)*a)/length;
            target={local.x*k,local.y*k,local.z*k};faded=true;
        }
    }
    if(state.offsetSet && timed && !faded) {
        const float a=1-std::exp(-follow.seconds/.15f);
        state.offset={state.offset.x+(target.x-state.offset.x)*a,state.offset.y+(target.y-state.offset.y)*a,state.offset.z+(target.z-state.offset.z)*a};
    } else state.offset=target;
    state.offsetSet=true;
    return state.offset;
}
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
        marker::Point local{};
        const bool native=NativeOffset(pose,follow.origin,follow.orbit,local);
        HoverBasis(right,up,front,follow.pitch,follow.roll);
        if(follow.state)SmoothBasis(*follow.state,right,up,front,follow.smooth,follow.seconds);
        const float lift=(std::clamp)(follow.lift,0.f,20.f);
        if(native) {
            // Locked behind (T-844): the native offset in the rigid basis,
            // whatever the native camera's look pitch, orbit or ground.
            if(follow.state)local=RestOffset(*follow.state,local,follow);
            pose[12]=body[12]+right.x*local.x+up.x*local.y+front.x*local.z;
            pose[13]=body[13]+right.y*local.x+up.y*local.y+front.y*local.z+lift;
            pose[14]=body[14]+right.z*local.x+up.z*local.y+front.z*local.z;
        } else {
            // No native anchor: the native pose's level distance and height.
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
            pose[12]=body[12]-front.x*behind+up.x*height;
            pose[13]=body[13]-front.y*behind+up.y*height+lift;
            pose[14]=body[14]-front.z*behind+up.z*height;
        }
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

// T-1084: the Archer's eye hangs on its gun (see UprightEye), so the cockpit
// view turned over with the gun each time it folded or unfolded: pitch -47 to
// -84, a jump to +85, then level, in 2 s down and 3.6 s up (probe archerview-1).
// The gun swings on for seconds after the craft has left the deployed state. The
// view therefore holds the hull's level from the moment the deploy state moves
// until the eye has settled, and glides to and from the eye's own direction
// within kEYE_GLIDE. A deployed eye and a settled folded one are left alone.
struct EyeFold {
    const void* craft=nullptr;
    int was=0;bool level=false;
    float glide=0,held=0; // seconds since the view changed over / since the state moved
    marker::Point front{},up{},fromFront{},fromUp{}; // in the hull's axes
};
inline constexpr float kEYE_GLIDE=.5f;
// state: the craft's deploy state, 0 folded, 1 deploying, 2 deployed, 3 folding.
// pose: the eye, already upright. True when out replaces it.
inline bool LevelEye(EyeFold& fold,const void* craft,int state,float seconds,const float* body,const float* pose,float* out) {
    if(!craft || !FinitePose(body) || !FinitePose(pose)){fold={};return false;}
    marker::Point right{body[0],body[1],body[2]},up{body[4],body[5],body[6]},front{body[8],body[9],body[10]};
    marker::Point eyeUp{pose[4],pose[5],pose[6]},eyeFront{pose[8],pose[9],pose[10]};
    if(!Unit(right) || !Unit(up) || !Unit(front) || !Unit(eyeUp) || !Unit(eyeFront)){fold={};return false;}
    const auto inHull=[&](marker::Point p){return marker::Point{Dot(p,right),Dot(p,up),Dot(p,front)};};
    const marker::Point ownFront=inHull(eyeFront),ownUp=inHull(eyeUp);
    const bool settled=ownFront.z>.998f && ownUp.y>.998f; // within ~3.6 degrees
    const bool moving=state==1 || state==3;
    if(fold.craft!=craft) {
        fold={};fold.craft=craft;fold.glide=kEYE_GLIDE;
        fold.level=moving || (state!=2 && !settled);
    } else {
        const float step=seconds>0?(std::min)(seconds,.1f):0.f;
        fold.glide+=step;fold.held+=step;
        bool level=fold.level;
        if(state==2)level=false;
        else if(moving || fold.was==2){level=true;fold.held=0;}
        else if(level && settled && fold.held>1)level=false;
        if(level!=fold.level){fold.level=level;fold.glide=0;fold.fromFront=fold.front;fold.fromUp=fold.up;}
    }
    fold.was=state;
    marker::Point toFront=fold.level?marker::Point{0,0,1}:ownFront,toUp=fold.level?marker::Point{0,1,0}:ownUp;
    const bool gliding=fold.glide<kEYE_GLIDE;
    if(gliding) {
        const float t=fold.glide/kEYE_GLIDE,s=t*t*(3-2*t);
        const auto mix=[s](marker::Point a,marker::Point b){return marker::Point{a.x+(b.x-a.x)*s,a.y+(b.y-a.y)*s,a.z+(b.z-a.z)*s};};
        marker::Point f=mix(fold.fromFront,toFront),u=mix(fold.fromUp,toUp);
        if(Unit(f)) {
            const float d=Dot(u,f);u={u.x-f.x*d,u.y-f.y*d,u.z-f.z*d};
            if(Unit(u)){toFront=f;toUp=u;}
        }
    }
    fold.front=toFront;fold.up=toUp;
    if(!fold.level && !gliding)return false;
    const auto inWorld=[&](marker::Point p){return marker::Point{right.x*p.x+up.x*p.y+front.x*p.z,
        right.y*p.x+up.y*p.y+front.y*p.z,right.z*p.x+up.z*p.y+front.z*p.z};};
    const marker::Point f=inWorld(toFront),u=inWorld(toUp),r=Cross(u,f);
    const float next[16]={r.x,r.y,r.z,0, u.x,u.y,u.z,0, f.x,f.y,f.z,0, pose[12],pose[13],pose[14],1};
    std::memcpy(out,next,sizeof(next));
    return true;
}

inline bool FollowTrackedAim(const float* aim,marker::Point& look,marker::Point* lastLook,float seconds) {
    if(!aim)return false;
    look={aim[0],aim[1],aim[2]};
    if(!Unit(look))return false;
    if(lastLook) {
        // The gun aim is published in simulation steps. Follow those samples
        // on the render clock, with a response time close to one game turn.
        const auto previous=*lastLook;
        if(seconds>0 && seconds<=.5f && Dot(previous,look)>-.95f) {
            constexpr float responseSeconds=.045f;
            const float blend=1-std::exp(-seconds/responseSeconds);
            marker::Point next{previous.x+(look.x-previous.x)*blend,
                previous.y+(look.y-previous.y)*blend,previous.z+(look.z-previous.z)*blend};
            if(Unit(next))look=next;
        }
        *lastLook=look;
    }
    return true;
}

inline bool AdjustTrackedCamera(float* pose,const float* body,const float* aim,Follow follow) {
    marker::Point look{};
    if(!FinitePose(body) || !FollowTrackedAim(aim,look,follow.state?&follow.state->trackedLook:nullptr,follow.seconds))return false;
    marker::Point front{look.x,0,look.z};
    if(!Unit(front))return false;
    const float level[16]={front.z,0,-front.x,0, 0,1,0,0,
        front.x,0,front.z,0, body[12],body[13],body[14],1};
    follow.pitch=0;
    follow.roll=0;
    const float visualAim[]{look.x,look.y,look.z};
    return AdjustCamera(pose,level,visualAim,true,true,follow);
}
}}
