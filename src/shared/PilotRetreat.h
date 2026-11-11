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
// locomotion. This controller only names a visible enemy for an equipped pilot;
// FireAt aims and fires, the native walk and the engine's own weapon logic go on.
// Every refusal records why, so a live run shows the actual decision.
enum Reason {
    kFIRED=0,kNO_PILOT=1,kPLAYER=2,kNOT_PERSON=3,kNOT_ALIVE=4,kTEAM=5,kCOMMAND=6,
    kNO_RECYCLER=7,kARRIVED=8,kFALLING=9,kLEG=10,kBLOCKED=11,kNO_WEAPON=12,
    kNO_TARGET=13,kTOO_FAR=14,kNO_LINE=15,kWAIT=16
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
// FireAt keeps its target between decisions; the native walk is untouched.
inline constexpr int kEVERY_TURNS=4;
struct Foe {Handle handle=0;int team=0;Vector at;};
struct Scene {int turn=-1;std::vector<Foe> foes;std::vector<Handle> decided;bool scanned=false;};
inline Scene scenes[4];
inline unsigned scans=0,calls=0;
inline void Collect(std::vector<Foe>& foes) {
    foes.clear();++scans;
    size_t count=0;GetAllGameObjectHandles(count,nullptr);if(!count)return;
    static std::vector<Handle> objects;objects.assign(count,0);
    if(!GetAllGameObjectHandles(count,objects.data()))return;
    if(count<objects.size())objects.resize(count);
    for(const Handle other:objects) {
        if(!other || !IsAround(other) || !IsAlive2(other))continue;
        const int team=GetTeamNum(other);if(team<=0)continue;
        Foe foe;foe.handle=other;foe.team=team;foe.at=GetPosition(other);foes.push_back(foe);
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
// Query callbacks are supplied by the existing native scene trace boundary.
// A missing/unsupported trace keeps native retreat and never guesses a shot.
template<class Clear>
bool Control(Handle pilot,Clear clear,int world=0,int turn=-1) {
    reason=kFIRED;++calls;
    if(!pilot){reason=kNO_PILOT;return false;}
    if(IsPlayer(pilot)){reason=kPLAYER;return false;}
    if(!IsPerson(pilot)){reason=kNOT_PERSON;return false;}
    // An unknown turn (a fixture, or no native clock) keeps one scan per call.
    Scene own;Scene* scene=&own;
    if(turn>=0) {
        if(turn%kEVERY_TURNS){reason=kWAIT;return false;}
        scene=&scenes[world&3];
        if(scene->turn!=turn){scene->turn=turn;scene->foes.clear();scene->decided.clear();scene->scanned=false;}
        if(std::find(scene->decided.begin(),scene->decided.end(),pilot)!=scene->decided.end()){reason=kWAIT;return false;}
        scene->decided.push_back(pilot);
    }
    if(!IsAlive2(pilot)){reason=kNOT_ALIVE;return false;}
    const int team=GetTeamNum(pilot);if(team<=0 || team>=16){reason=kTEAM;return false;}
    const int command=GetCurrentCommand(pilot);
    const Handle home=Home(pilot,team,command);
    if(!home){reason=command==CMD_RECYCLE || command==CMD_GO || command==CMD_NONE?kNO_RECYCLER:kCOMMAND;return false;}
    Matrix pose;GetPosition(pilot,pose);const auto base=GetPosition(home);
    const float dx=base.x-pose.posit.x,dz=base.z-pose.posit.z,distance=std::hypot(dx,dz);
    if(!std::isfinite(distance)){reason=kLEG;return false;}
    if(distance<30){reason=kARRIVED;return false;} // finish native recycling
    // A falling pilot, or one the game is still launching, keeps native movement.
    const auto velocity=GetVelocity(pilot);
    if(!std::isfinite(velocity.y) || std::fabs(velocity.y)>3){reason=kFALLING;return false;}
    const float floor=TerrainFindFloor(pose.posit.x,pose.posit.z);
    if(!std::isfinite(floor)){reason=kLEG;return false;}
    const float ahead=(std::min)(distance,8.f),ux=dx/distance,uz=dz/distance;
    float previous=floor;
    for(int i=1;i<=4;++i) {
        const float at=ahead*i/4;
        const float next=TerrainFindFloor(pose.posit.x+ux*at,pose.posit.z+uz*at);
        if(!std::isfinite(next) || std::fabs(next-previous)>1.25f){reason=kLEG;return false;}
        previous=next;
    }
    const Vector start(pose.posit.x,pose.posit.y+.5f,pose.posit.z);
    if(!clear(start,Vector(start.x+ux*ahead,previous+.5f,start.z+uz*ahead))){reason=kBLOCKED;return false;}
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
    if(!scene->scanned){Collect(scene->foes);scene->scanned=true;}
    Handle target=0;float best=0;
    for(const Foe& foe:scene->foes) {
        if(foe.handle==home || foe.handle==pilot || foe.team==team || IsTeamAllied(team,foe.team))continue;
        const float gap=std::hypot(foe.at.x-start.x,foe.at.z-start.z);
        if(!std::isfinite(gap) || gap>kSIGHT)continue;
        if(!target || gap<best){target=foe.handle;best=gap;}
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
    // FireAt sets this pilot's target and ties its aim; the native walk home and
    // its own pathfinding are left alone. No velocity, teleport or new order.
    FireAt(pilot,target,true);
    return true;
}
} }
