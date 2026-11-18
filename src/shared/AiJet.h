#pragma once
#include "JetBoost.h"
#include <algorithm>
#include <cmath>
#include <vector>

namespace vrv { namespace aijet {
constexpr int OptionIndex=80;
struct Vec {float x=0,y=0,z=0;};
inline bool Finite(Vec v) {return std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z);}
// screen: the object blocks a firing line for long enough to hop for (a
// structure). Other craft move or return to their firing spot; they are
// still hulls the flight must miss.
struct Obstacle {Vec position;float radius=7.5f;bool screen=true;};
inline bool Hits(Vec a,Vec b,const Obstacle& o,float margin=0) {
    const float dx=b.x-a.x,dy=b.y-a.y,dz=b.z-a.z;
    const float length=dx*dx+dy*dy+dz*dz;
    const float t=length>0?(std::clamp)(((o.position.x-a.x)*dx+(o.position.y-a.y)*dy+(o.position.z-a.z)*dz)/length,0.0f,1.0f):0;
    const float x=a.x+dx*t-o.position.x,y=a.y+dy*t-o.position.y,z=a.z+dz*t-o.position.z;
    return x*x+y*y+z*z<(o.radius+margin)*(o.radius+margin);
}
template<class Floor> bool FireClear(Vec from,Vec to,const std::vector<Obstacle>& objects,Floor floor) {
    from.y+=2; // conservative muzzle clearance, separate from hull/landing
    for(const auto& o:objects) if(o.screen && Hits(from,to,o,1)) return false;
    const float distance=std::hypot(to.x-from.x,to.z-from.z);
    const int steps=(std::max)(1,static_cast<int>(std::ceil(distance/4)));
    for(int k=1;k<steps;++k) {
        const float t=static_cast<float>(k)/steps;
        const float y=floor(from.x+(to.x-from.x)*t,from.z+(to.z-from.z)*t);
        if(!std::isfinite(y) || y+1>from.y+(to.y-from.y)*t) return false;
    }
    return true;
}
struct Situation {
    Vec position,velocity,up{0,1,0},goal;
    std::vector<Obstacle> obstacles;
    bool combat=false;
    float gravity=12,clearance=3;
};
enum Tactic {None,Climb,Counter,Flank,ClearShot,ObstacleJump};
// Why no launch: counted by the host for the AI Jet audit in VRV.log.
enum Refusal {Launched,Unset,Far,NoFight,Airborne,Wall,NoUse,Flight,Refusals};
struct Plan {bool launch=false;Vec tilt;float landingTime=0;Tactic tactic=None;Refusal why=Flight;};
struct Saved {int ship=0;JetBoost::State state{};Vec tilt;};
// A forward model of the same own-up acceleration used by the player. No
// teleport, altitude lock, extra horizontal impulse or free mid-air recharge.
// Sample the entire arc, including both hull edges and its landing footprint.
template<class Floor> Plan Choose(const Situation& s,const JetBoost::Rules& rules,Floor floor) {
    Plan out;
    if(!rules.on || rules.thrust<=0 || rules.burn<=0 || !Finite(s.position) ||
       !Finite(s.velocity) || !Finite(s.up) || !Finite(s.goal) || !(s.gravity>0)) {out.why=Unset;return out;}
    const float dx=s.goal.x-s.position.x,dz=s.goal.z-s.position.z;
    const float distance=std::hypot(dx,dz),ground=floor(s.position.x,s.position.z);
    if(!std::isfinite(ground) || s.up.y<0.2f || distance>220) {out.why=Far;return out;}
    // Native ground navigation owns travel. A legal ballistic landing above
    // a wall does not prove the craft can continue its route from there.
    if(!s.combat) {out.why=NoFight;return out;}
    const float height=s.position.y-ground,dy=s.goal.y-s.position.y;
    if(height>8 && (!s.combat || dy<8)) {out.why=Airborne;return out;} // no purposeless airborne re-boost
    const float fx=distance>1?dx/distance:0,fz=distance>1?dz/distance:0;
    // Combat hops must not bypass a terrain wall either. Check the complete
    // corridor, including its endpoint, before considering an airborne enemy
    // or a blocked firing line; both can otherwise disguise a climb.
    const int groundSteps=(std::max)(1,static_cast<int>(std::ceil(distance/4)));
    for(int step=1;step<=groundSteps;++step) {
        const float fraction=static_cast<float>(step)/groundSteps;
        const float y=floor(s.position.x+dx*fraction,s.position.z+dz*fraction);
        if(!std::isfinite(y) || y>ground+5) {out.why=Wall;return out;}
    }
    const bool elevated=s.combat && dy>8 && distance<150;
    const bool screened=s.combat && distance<180 && !FireClear(s.position,s.goal,s.obstacles,floor);
    // A lateral run is useful only in a close fight, not every time a target
    // is visible. Geometry determines the side; never local handles/random.
    const float across=s.velocity.x*fz-s.velocity.z*fx;
    const bool flank=s.combat && distance>25 && distance<95 && std::fabs(across)>3;
    if(!elevated && !flank && !screened) {out.why=NoUse;return out;}
    out.tactic=screened?ClearShot:elevated?Counter:Flank;
    // Pitch/roll bounded to ~20 degrees. Correct excess closing speed before
    // a ledge, or accelerate towards the climb; a flank keeps lateral motion.
    const float desired=distance<12?0:(std::min)(22.0f,distance*0.55f);
    out.tilt.x=(std::clamp)((fx*desired-s.velocity.x)*0.025f,-0.32f,0.32f);
    out.tilt.z=(std::clamp)((fz*desired-s.velocity.z)*0.025f,-0.32f,0.32f);
    if(flank && !elevated) {
        const float side=across>0?1.0f:-1.0f;
        out.tilt.x=fx*0.12f+fz*side*0.24f;
        out.tilt.z=fz*0.12f-fx*side*0.24f;
    }
    if(screened && !elevated) {
        // Rise to the side of the firing queue, not into the friendly hull
        // that blocked the shot (and not back down onto it on landing).
        out.tilt.x=fz*0.22f;out.tilt.z=-fx*0.22f;
    }
    const float tiltLength=std::hypot(out.tilt.x,out.tilt.z);
    if(tiltLength>0.34f) {out.tilt.x*=0.34f/tiltLength;out.tilt.z*=0.34f/tiltLength;}
    Vec p=s.position,v=s.velocity,up=s.up;
    const float burn=rules.burn*0.1f,step=0.05f;
    bool rose=false,reached=!elevated;
    const float initialDistance=distance;
    const float horizon=burn+2*(std::max)(0.0f,s.velocity.y+rules.thrust*burn)/s.gravity+4;
    if(!std::isfinite(horizon) || horizon>90) return out;
    for(float t=step;t<=horizon;t+=step) {
        const float burning=(std::min)(step,(std::max)(0.0f,burn-(t-step)));
        // The attitude controller has a finite turn rate; model that ramp.
        up.x+=(std::clamp)(out.tilt.x-up.x,-0.65f*step,0.65f*step);
        up.z+=(std::clamp)(out.tilt.z-up.z,-0.65f*step,0.65f*step);
        up.y=std::sqrt((std::max)(0.0f,1-up.x*up.x-up.z*up.z));
        v.x+=up.x*rules.thrust*burning;v.y+=up.y*rules.thrust*burning-s.gravity*step;v.z+=up.z*rules.thrust*burning;
        const Vec previous=p;
        p.x+=v.x*step;p.y+=v.y*step;p.z+=v.z*step;
        for(const auto& o:s.obstacles) if(Hits(previous,p,o,s.clearance)) {
            const auto distance2=[&](Vec point) {const float x=point.x-o.position.x,y=point.y-o.position.y,z=point.z-o.position.z;return x*x+y*y+z*z;};
            if(t>burn || !Hits(s.position,s.position,o,s.clearance) || distance2(p)<=distance2(previous)) return Plan{};
        }
        const float y=floor(p.x,p.z);
        if(!std::isfinite(y)) return Plan{};
        if(p.y>ground+8) rose=true;
        if(s.combat && p.y>=s.goal.y-6 && std::hypot(p.x-s.goal.x,p.z-s.goal.z)<150) reached=true;
        if(p.y<y+s.clearance) {
            if(!rose || t<burn || v.y>0) {
                // Suspension supports the initial launch; it cannot pass a
                // wall once the craft has left its starting footprint.
                if(std::hypot(p.x-s.position.x,p.z-s.position.z)>s.clearance || y>ground+2) return Plan{};
                continue;
            }
            const float edge=s.clearance;
            for(Vec offset:{Vec{edge,0,0},Vec{-edge,0,0},Vec{0,0,edge},Vec{0,0,-edge}}) {
                const float nearY=floor(p.x+offset.x,p.z+offset.z);
                if(!std::isfinite(nearY) || std::fabs(nearY-y)>edge*0.7f) return Plan{};
            }
            if(!reached || y<ground-18 || (!s.combat &&
               std::hypot(p.x-s.goal.x,p.z-s.goal.z)>initialDistance-5)) return Plan{};
            // A clear-shot hop has to end where the craft can shoot (T-863:
            // a line clear only in mid-air let three scouts on one target hop
            // in place over and over, landing back behind each other).
            if(screened && !FireClear(p,s.goal,s.obstacles,floor)) return Plan{};
            out.launch=true;out.landingTime=t;out.why=Launched;return out;
        }
        // Check the uphill edge throughout flight, not just the centre ray.
        if(t>0.15f) {
            const float edgeY=floor(p.x+fx*s.clearance,p.z+fz*s.clearance);
            if(!std::isfinite(edgeY) || edgeY>p.y-s.clearance) return Plan{};
        }
    }
    return Plan{}; // settings giving an unbounded/uninspected flight: use ground route
}
// Desired world-space angular velocity turns the craft's up towards the
// selected thrust direction. Native yaw/aim remain the engine AI's.
inline Vec Angular(Vec up,Vec tilt,Vec omega,float elapsed) {
    if(!Finite(up)||!Finite(tilt)||!Finite(omega)||!(elapsed>0)) return omega;
    const float y=std::sqrt((std::max)(0.0f,1-tilt.x*tilt.x-tilt.z*tilt.z));
    const float blend=1-std::exp(-6*elapsed);
    const float x=(std::clamp)(2.5f*(up.y*tilt.z-up.z*y),-0.65f,0.65f);
    const float z=(std::clamp)(2.5f*(up.x*y-up.y*tilt.x),-0.65f,0.65f);
    omega.x+=(x-omega.x)*blend;omega.z+=(z-omega.z)*blend;
    return omega;
}
} }
