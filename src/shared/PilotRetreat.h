#pragma once
#include <algorithm>
#include <cmath>
#include <cstring>
#include <cstdlib>
#include <map>
#include <string>
#include <vector>

namespace vrv { namespace pilotretreat {
// A live probe of a real ejection (T-818) showed what the native game does with
// the pilot: command CMD_NONE, no destination handle, and it walks to its own
// recycler by itself (73 m -> 27 m in 20 s). So combat must never replace that
// pathfinding. On a clear local home leg, face the enemy and project that leg
// onto the pilot's current forward/right axes, allowing backward/sideways fire.
// Every refusal records why, so a live run shows the actual decision.
enum Reason {
    kFIRED=0,kNO_PILOT=1,kPLAYER=2,kNOT_PERSON=3,kNOT_ALIVE=4,kTEAM=5,kCOMMAND=6,
    kNO_RECYCLER=7,kARRIVED=8,kFALLING=9,kLEG=10,kBLOCKED=11,kNO_WEAPON=12,
    kNO_TARGET=13,kTOO_FAR=14,kNO_LINE=15,kWAIT=16,kBOARD=17
};
inline Reason reason=kFIRED;
// Sight, not a weapon range: an ejected pilot's own weapon decides how far its
// shot really goes. 200 m keeps it from looking across the whole map.
const float kSIGHT=200.0f;
// The controller runs in the native per-world physics hook for every armed
// pilot on every substep of every world; a scene scan per call is the class of
// stall the AI Jet's per-step ODF reads caused (T-786, T-820). With a known
// turn, a pilot is decided once per kEVERY_TURNS turns and all pilots of one
// world and turn share one object scan. Turn and world are the simulation's
// own, so every lockstep machine decides on the same turn with the same list.
// Geometry is reused between decisions; axes follow the current pose each step.
inline constexpr int kEVERY_TURNS=4;
inline constexpr float kBOARD_RANGE=60.0f;
struct Foe {Handle handle=0;int team=0;Vector at;};
struct Motion {float steer=0,throttle=0,strafe=0,pitch=0;bool active=false,fire=false,walk=false,controlFire=false;Handle home=0,target=0;};
struct Plan {Handle home=0,target=0;bool walk=true;};
struct Scene {
    int turn=-1;
    std::vector<Foe> foes, empty;
    std::vector<Handle> decided, reserved;
    std::map<Handle,Plan> plans;
    bool scanned=false;
};
inline Scene scenes[4];
inline std::map<Handle,Handle> boarding;
inline unsigned scans=0,calls=0;
inline bool EmptyHull(Handle craft) {
    return IsCraftButNotPerson(craft) && !IsBuilding(craft) && GetCurHealth(craft)>0 &&
        !HasPilot(craft) && !IsPlayer(craft);
}
inline bool Boardable(Handle craft,int team) {
    if(!craft || !IsAround(craft) || !EmptyHull(craft))return false;
    const int owner=GetTeamNum(craft);
    return owner==0 || owner==team || IsTeamAllied(team,owner);
}
inline void Collect(Scene& scene,bool worldZero) {
    scene.foes.clear();scene.empty.clear();scene.reserved.clear();++scans;
    size_t count=0;GetAllGameObjectHandles(count,nullptr);if(!count)return;
    static std::vector<Handle> objects;objects.assign(count,0);
    if(!GetAllGameObjectHandles(count,objects.data()))return;
    if(count<objects.size())objects.resize(count);
    for(const Handle other:objects) {
        if(!other || !IsAround(other))continue;
        if(!IsAlive2(other)) {
            if(worldZero && EmptyHull(other))scene.empty.push_back({other,GetTeamNum(other),GetPosition(other)});
            continue;
        }
        if(worldZero && IsPerson(other) && GetCurrentCommand(other)==CMD_GET_IN)
            scene.reserved.push_back(GetCurrentWho(other));
        // Only what a soldier fights: craft, people and buildings. A team's
        // spawn point (pspwn_*, the orange marker where its recycler lands),
        // nav beacons, pods and sound points carry a team too, and the
        // closest-first pick shot them (owner, gram 12.11.2026, T-839).
        if(!IsCraftOrPerson(other) && !IsBuilding(other))continue;
        const int team=GetTeamNum(other);
        if(team<=0)continue;
        scene.foes.push_back({other,team,GetPosition(other)});
    }
}
inline std::string Definition(const char* text) {
    std::string name=text?text:"";
    const auto suffix=name.find(':');if(suffix!=name.npos)name.resize(suffix);
    for(char& c:name)if(c>='A' && c<='Z')c=static_cast<char>(c-'A'+'a');
    if(name.size()>4 && name.compare(name.size()-4,4,".odf")==0)name.resize(name.size()-4);
    return name;
}
inline float Radius(const char* cfg,float fallback) {
    const auto name=Definition(cfg);if(name.empty())return fallback;
    static std::map<std::string,float> cache;
    auto known=cache.find(name);
    if(known==cache.end()) {
        char text[64]="";float radius=0;
        if(GetODFStringInherited(name.c_str(),"GameObjectClass","collisionRadius",text,sizeof(text))) {
            const float value=static_cast<float>(atof(text));
            if(std::isfinite(value) && value>0 && value<500)radius=value;
        }
        if(cache.size()>=4096)return radius>0?radius:fallback;
        known=cache.emplace(name,radius).first;
    }
    return known->second>0?known->second:fallback;
}
// An AI pilot on foot that is already heading home: the native order says
// "recycle"/"go to" a recycler, or the pilot has no order at all, which is the
// state a real ejection leaves it in. Any other order is the player's or a
// real fight, and stays native.
inline bool Recycler(Handle h) {
    char kind[64]="";
    if(!h || !GetObjInfo(h,Get_GOClass,kind))return false;
    return !strcmp(kind,"CLASS_RECYCLER") || !strcmp(kind,"CLASS_RECYCLERVEHICLE") ||
        !strcmp(kind,"CLASS_RECYCLERVEHICLEH");
}
inline Handle Home(Handle pilot,int team,int command) {
    if(command==CMD_RECYCLE || command==CMD_GO) {
        const Handle who=GetCurrentWho(pilot);
        return who && IsAround(who) && IsAlive2(who) && GetTeamNum(who)==team && Recycler(who)?who:0;
    }
    if(command==CMD_NONE) {
        const Handle who=GetObjectByTeamSlot(team,DLL_TEAM_SLOT_RECYCLER);
        return who && IsAround(who) && IsAlive2(who)?who:0;
    }
    return 0;
}
inline bool SequenceBefore(Handle first,Handle second) {
    const auto a=static_cast<unsigned>(first)&0xfffff, b=static_cast<unsigned>(second)&0xfffff;
    return a==b?first<second:a<b;
}
template<class Clear>
bool VisibleHull(const Vector& start,const Vector& at,Handle target,float range,Clear& clear) {
    if(range<.001f)return true;
    float radius=IsPerson(target)?1.f:7.5f;char cfg[64]="";
    if(GetObjInfo(target,Get_CFG,cfg))radius=Radius(cfg,radius);
    const float reach=(std::max)(0.f,range-radius-1)/range;
    return clear(start,Vector(start.x+(at.x-start.x)*reach,start.y+(at.y-start.y)*reach,start.z+(at.z-start.z)*reach));
}
inline float Range(const Vector& from,const Vector& to) {
    return std::hypot(to.x-from.x,to.y-from.y,to.z-from.z);
}
template<class Clear>
Handle NearbyCraft(Handle pilot,int team,const Vector& eye,float homeDistance,const Scene& scene,Clear& clear) {
    Handle craft=0;
    float best=(std::min)(homeDistance,kBOARD_RANGE);
    for(const auto& object:scene.empty) {
        const float gap=Range(eye,object.at);
        if(!(gap<best || (craft && gap==best && SequenceBefore(object.handle,craft))) ||
           std::find(scene.reserved.begin(),scene.reserved.end(),object.handle)!=scene.reserved.end() ||
           !Boardable(object.handle,team) || !VisibleHull(eye,object.at,object.handle,gap,clear))continue;
        craft=object.handle;best=gap;
    }
    if(!craft)return 0;
    for(const auto& foe:scene.foes) {
        if(foe.handle==pilot || foe.handle==craft || foe.team==team || IsTeamAllied(team,foe.team) || !IsAlive2(foe.handle))continue;
        const float gap=Range(eye,foe.at);
        if(gap<=kSIGHT && VisibleHull(eye,foe.at,foe.handle,gap,clear))return craft;
    }
    return 0;
}
inline void BoardOffered() {
    std::vector<Handle> pilots,reserved;
    for(const auto& offer:boarding)pilots.push_back(offer.first);
    std::sort(pilots.begin(),pilots.end(),SequenceBefore);
    for(Handle pilot:pilots) {
        if(!IsAround(pilot) || !IsAlive2(pilot) || !IsPerson(pilot) || IsPlayer(pilot))continue;
        const Handle craft=boarding.find(pilot)->second;
        const int team=GetTeamNum(pilot);
        if(!Home(pilot,team,GetCurrentCommand(pilot)) || !Boardable(craft,team) ||
           std::find(reserved.begin(),reserved.end(),craft)!=reserved.end())continue;
        GetIn(pilot,craft,1);
        reserved.push_back(craft);
    }
    boarding.clear();
}
inline Motion Drive(Handle pilot,const Plan& plan) {
    Motion out;
    if(IsPlayer(pilot) || !IsPerson(pilot) || !IsAlive2(pilot))return out;
    const Handle homeNow=Home(pilot,GetTeamNum(pilot),GetCurrentCommand(pilot));
    out.controlFire=homeNow!=0;
    if(!IsAround(plan.target) || !IsAlive2(plan.target))return out;
    const int team=GetTeamNum(pilot),other=GetTeamNum(plan.target);
    if(team<=0 || other<=0 || team==other || IsTeamAllied(team,other) ||
       homeNow!=plan.home || !GetWeaponMask(pilot))return out;
    const auto velocity=GetVelocity(pilot);if(!std::isfinite(velocity.y))return out;
    Matrix pose;GetPosition(pilot,pose);const auto base=GetPosition(plan.home),enemy=GetPosition(plan.target);
    const float hx=base.x-pose.posit.x,hz=base.z-pose.posit.z,home=std::hypot(hx,hz);
    const float ex=enemy.x-pose.posit.x,ez=enemy.z-pose.posit.z,range=std::hypot(ex,ez);
    const float fn=std::hypot(pose.front.x,pose.front.z),rn=std::hypot(pose.right.x,pose.right.z);
    if(!std::isfinite(home) || home<30 || !std::isfinite(range) || range<.001f || range>kSIGHT ||
       !std::isfinite(fn) || fn<.001f || !std::isfinite(rn) || rn<.001f)return out;
    const float ahead=(ex*pose.front.x+ez*pose.front.z)/(range*fn);
    const float side=(ex*pose.right.x+ez*pose.right.z)/(range*rn);
    const float angle=std::atan2(side,ahead);
    if(!std::isfinite(angle))return out;
    // Positive native Person steer turns toward the right axis. A negative
    // sign converges to facing away (T-822 live heading witness).
    out.steer=(std::clamp)(angle*2.f,-1.f,1.f);
    out.throttle=(hx*pose.front.x+hz*pose.front.z)/(home*fn);
    out.strafe=(hx*pose.right.x+hz*pose.right.z)/(home*rn);
    out.active=std::isfinite(out.throttle) && std::isfinite(out.strafe);
    out.walk=plan.walk && std::fabs(velocity.y)<=3;
    // Person's native pitch is an absolute look angle, separate from yaw and
    // locomotion. Aim from the same muzzle height as the line-of-fire test.
    out.pitch=std::atan2(enemy.y-pose.posit.y-.5f,range);
    if(!std::isfinite(out.pitch)){out.active=false;return out;}
    out.fire=std::fabs(angle)<.12f;
    out.home=plan.home;out.target=plan.target;
    return out;
}
// Query callbacks are supplied by the existing native scene trace boundary.
// A missing/unsupported trace keeps native retreat and never guesses a shot.
template<class Clear>
bool Control(Handle pilot,Clear clear,int world=0,int turn=-1,Motion* motion=nullptr) {
    if(motion)*motion={};
    reason=kFIRED;++calls;
    if(!pilot){reason=kNO_PILOT;return false;}
    if(IsPlayer(pilot)){reason=kPLAYER;return false;}
    if(!IsPerson(pilot)){reason=kNOT_PERSON;return false;}
    if(!IsAlive2(pilot)){reason=kNOT_ALIVE;return false;}
    const int team=GetTeamNum(pilot);if(team<=0 || team>=16){reason=kTEAM;return false;}
    const int command=GetCurrentCommand(pilot);
    const Handle home=Home(pilot,team,command);
    if(!home){reason=command==CMD_RECYCLE || command==CMD_GO || command==CMD_NONE?kNO_RECYCLER:kCOMMAND;return false;}
    // Even a refusal/no cached plan must release a retreat pilot's trigger.
    // Other native orders and human pilots retain their own fire input.
    if(motion)motion->controlFire=true;
    // An unknown turn (a fixture, or no native clock) keeps one scan per call.
    Scene own;Scene* scene=&own;
    if(turn>=0) {
        scene=&scenes[world&3];
        if(turn%kEVERY_TURNS || (scene->turn==turn && std::find(scene->decided.begin(),scene->decided.end(),pilot)!=scene->decided.end())) {
            const auto known=scene->plans.find(pilot);
            if(motion && scene->turn<=turn && turn-scene->turn<kEVERY_TURNS && known!=scene->plans.end())*motion=Drive(pilot,known->second);
            reason=kWAIT;return false;
        }
        if(scene->turn!=turn){scene->turn=turn;scene->decided.clear();scene->plans.clear();scene->scanned=false;}
        scene->decided.push_back(pilot);
    }
    Matrix pose;GetPosition(pilot,pose);const auto base=GetPosition(home);
    const float dx=base.x-pose.posit.x,dz=base.z-pose.posit.z,distance=std::hypot(dx,dz);
    if(!std::isfinite(distance)){reason=kLEG;return false;}
    // Airborne pilots keep their native flight/glide; aiming is independent
    // of the checked ground leg used for backward/sideways walking.
    const auto velocity=GetVelocity(pilot);
    if(!std::isfinite(velocity.y)){reason=kFALLING;return false;}
    const float floor=TerrainFindFloor(pose.posit.x,pose.posit.z);
    if(!std::isfinite(floor)){reason=kLEG;return false;}
    const bool walking=std::fabs(velocity.y)<=3 && pose.posit.y-floor<=4;
    const Vector start(pose.posit.x,pose.posit.y+.5f,pose.posit.z);
    if(world==0 && walking) {
        if(!scene->scanned){Collect(*scene,true);scene->scanned=true;}
        const Handle craft=NearbyCraft(pilot,team,start,distance,*scene,clear);
        if(craft){boarding[pilot]=craft;reason=kBOARD;return false;}
    }
    if(distance<30){reason=kARRIVED;return false;} // finish native recycling
    const float ahead=(std::min)(distance,8.f),ux=dx/distance,uz=dz/distance;
    float previous=floor;
    for(int i=1;walking && i<=4;++i) {
        const float at=ahead*i/4;
        const float next=TerrainFindFloor(pose.posit.x+ux*at,pose.posit.z+uz*at);
        if(!std::isfinite(next) || std::fabs(next-previous)>1.25f){reason=kLEG;return false;}
        previous=next;
    }
    if(walking && !clear(start,Vector(start.x+ux*ahead,previous+.5f,start.z+uz*ahead))){reason=kBLOCKED;return false;}
    // The engine's own weapon logic decides when the shot goes off; this only
    // names a target. The weapons of a mod may not be resolvable as ODF text
    // here (DoesODFExist returns 0 for a VSR hand weapon), so no reach is
    // guessed from files: an equipped weapon is enough to defend.
    const ObjectInfoType names[]={Get_Weapon0Config,Get_Weapon1Config,Get_Weapon2Config,Get_Weapon3Config,Get_Weapon4Config};
    bool armed=false;
    const long selected=GetWeaponMask(pilot);
    for(int i=0;i<5 && !armed;++i)if(selected&(1L<<i)) {
        char weapon[64]="";
        if(GetObjInfo(pilot,names[i],weapon) && weapon[0])armed=true;
    }
    if(!armed){reason=kNO_WEAPON;return false;}
    // GetNearestEnemy answered nothing for a real ejected pilot (T-818), and the
    // engine's per-team visibility bit read 0 for every enemy, so the scene is
    // scanned directly: the closest live enemy in sight with a clear line. A
    // wall, a hill or a friend stops the shot below; visibility alone does not.
    if(!scene->scanned){Collect(*scene,world==0);scene->scanned=true;}
    Handle target=0;float best=0;
    for(const Foe& foe:scene->foes) {
        if(foe.handle==home || foe.handle==pilot || foe.team==team || IsTeamAllied(team,foe.team))continue;
        const float gap=std::hypot(foe.at.x-start.x,foe.at.z-start.z);
        if(!std::isfinite(gap) || gap>kSIGHT)continue;
        if(!target || gap<best || (gap==best && SequenceBefore(foe.handle,target))){target=foe.handle;best=gap;}
    }
    // The shared list is from earlier in this turn: the target must still live.
    if(!target || !IsAround(target) || !IsAlive2(target)){reason=kNO_TARGET;return false;}
    const auto enemy=GetPosition(target);
    const float ex=enemy.x-start.x,ey=enemy.y-start.y,ez=enemy.z-start.z;
    const float shot=std::sqrt(ex*ex+ey*ey+ez*ez);
    if(!std::isfinite(shot) || shot>kSIGHT){reason=kTOO_FAR;return false;}
    float radius=IsPerson(target)?1.f:7.5f;char cfg[64]="";
    if(GetObjInfo(target,Get_CFG,cfg))radius=Radius(cfg,radius);
    const float tested=(std::max)(0.f,shot-radius-1);
    if(shot>.001f && !clear(start,Vector(start.x+ex*tested/shot,start.y+ey*tested/shot,start.z+ez*tested/shot))){reason=kNO_LINE;return false;}
    // FireAt alone does not turn a retreating Person. The native input hook
    // consumes this plan before Sim reads the axes and gates fire until aimed.
    const Plan plan{home,target,walking};scene->plans[pilot]=plan;
    if(motion)*motion=Drive(pilot,plan);
    FireAt(pilot,target,true);
    return true;
}
} }
