#pragma once
#include "AiJet.h"
#include "JetPhysics.h"
#include "NativeHover.h"
#include <vector>
#include <map>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace vrv { namespace aijet {
struct WorldObstacle { Handle h; Vec pos; float radius; bool building; };
struct ScanCache { int world=-1; int turn=-1; double simTime=-1.0; std::vector<WorldObstacle> items; };
struct ScanCacheStore {
    ScanCache slots[3];
    std::map<std::string,float> obstacleRadii;
};
inline ScanCacheStore& ObstacleStore() { static ScanCacheStore store; return store; }
inline void ClearScanCache() {
    auto& store=ObstacleStore();
    for(auto& slot:store.slots) { slot.world=-1; slot.turn=-1; slot.simTime=-1.0; slot.items.clear(); }
    store.obstacleRadii.clear();
}
// Published at the authoritative mission boundary, never sampled from local
// menu state inside network/prediction physics.
inline JetBoost::Rules localRules=JetBoost::DefaultRules();
inline bool localEnabled=true;
inline bool Eligible(Handle h) {
    char kind[64]="",cfg[64]="";
    if(!GetObjInfo(h,Get_GOClass,kind) ||
       (_stricmp(kind,"CLASS_WINGMAN") && _stricmp(kind,"CLASS_HOVER") && _stricmp(kind,"CLASS_MORPHTANK"))) return false;
    if(!GetObjInfo(h,Get_CFG,cfg)) return false;
    if(char* colon=strchr(cfg,':')) *colon=0;
    for(char* p=cfg;*p;++p) if(*p>='A' && *p<='Z') *p=static_cast<char>(*p-'A'+'a');
    static std::map<std::string,bool> known;
    const auto found=known.find(cfg);if(found!=known.end()) return found->second;
    char assault[32]="",speed[32]="",canAttack[32]="";
    GetODFStringInherited(cfg,"GameObjectClass","isAssault",assault,sizeof(assault));
    GetODFStringInherited(cfg,"HoverCraftClass","velocForward",speed,sizeof(speed));
    GetODFStringInherited(cfg,"CraftClass","canAttack",canAttack,sizeof(canAttack));
    const float forward=static_cast<float>(atof(speed));
    const bool heavy=assault[0]=='1' || !_stricmp(assault,"true") || !_stricmp(assault,"yes") ||
        (forward>0 && forward<24);
    const bool worker=canAttack[0]=='0' || !_stricmp(canAttack,"false") || !_stricmp(canAttack,"no");
    const bool allowed=!heavy && !worker && !strstr(cfg,"mbike") && !strstr(cfg,"arch") && !strstr(cfg,"lancer");
    if(known.size()<4096) known.emplace(cfg,allowed);
    return allowed;
}
inline std::vector<Saved> Capture() {
    size_t count=0;GetAllGameObjectHandles(count,nullptr);
    if(!count || count>4096) return {};
    std::vector<Handle> handles(count);std::vector<Saved> result;
    if(!GetAllGameObjectHandles(count,handles.data())) return {};
    for(Handle h:handles) {
        if(IsPlayer(h) || !IsAlive2(h)) continue;
        auto* actor=physics::JetActor(h);if(!actor) continue;
        const auto key=reinterpret_cast<std::uintptr_t>(actor);
        Saved entry;entry.ship=h;
        if(jet::physicsStates.Read(key,h,entry.state)) {
            entry.tilt=jet::physicsStates.Tilt(key,h);result.push_back(entry);
        }
    }
    return result;
}
inline void Restore(const Saved& saved) {
    auto* actor=physics::JetActor(saved.ship);if(!actor) return;
    const auto key=reinterpret_cast<std::uintptr_t>(actor);
    jet::physicsStates.Restore(key,saved.ship,saved.state);
    jet::physicsStates.Tilt(key,saved.ship,saved.tilt);
}
// AI Jet audit (logging only, world 0): why armed, eligible computer craft
// did not jump. Answers "do they use Jet at all?" from the next game's log.
constexpr int AuditOff=Refusals,AuditOrder=Refusals+1,AuditBlind=Refusals+2,AuditSlots=Refusals+3;
inline int auditCounts[AuditSlots]={};
inline int auditChecks=0,auditLines=0;
// Per team and morphed form (T-814: one audit for all teams hid that the
// Scion team never reached a check at all), plus craft that never qualify.
constexpr int AuditTeams=16;
inline int auditTeam=-1;
inline bool auditMorphed=false;
inline int auditTeamChecks[AuditTeams]={},auditTeamLaunches[AuditTeams]={},auditTeamBlind[AuditTeams]={};
inline int auditMorphedChecks=0,auditMorphedLaunches=0,auditIneligible=0;
// Checks per audit line: 3000; test-hook builds read VRV_AIJET_AUDIT_EVERY so
// a 30 s probe gets lines (T-814).
inline int AuditEvery() {
#ifdef VRV_TEST_HOOKS
    static const int every=[] {char v[16]="";size_t n=0;
        return getenv_s(&n,v,sizeof(v),"VRV_AIJET_AUDIT_EVERY")==0 && v[0] && atoi(v)>0 ? atoi(v) : 3000;}();
    return every;
#else
    return 3000;
#endif
}
inline void Note(int slot) {
    if(GetCurWorld()!=0 || slot<0 || slot>=AuditSlots) return;
    ++auditCounts[slot];
    if(auditTeam>=0 && auditTeam<AuditTeams) {
        ++auditTeamChecks[auditTeam];
        if(slot==Launched) ++auditTeamLaunches[auditTeam];
        if(slot==AuditBlind) ++auditTeamBlind[auditTeam];
    }
    if(auditMorphed) {++auditMorphedChecks;if(slot==Launched) ++auditMorphedLaunches;}
    if(++auditChecks<AuditEvery() || auditLines>=48) return;
    ++auditLines;
    char teams[384]="";size_t used=0;
    for(int t=0;t<AuditTeams && used+32<sizeof(teams);++t) if(auditTeamChecks[t]) {
        const int wrote=sprintf_s(teams+used,sizeof(teams)-used,"%s%d %d/%d/%d",used?", ":"",t,auditTeamChecks[t],auditTeamLaunches[t],auditTeamBlind[t]);
        if(wrote>0) used+=static_cast<size_t>(wrote);
    }
    VrvLog("AI Jet audit: %d checks: launched %d; off %d, order without fight %d, no visible enemy %d, "
        "target over 220 m %d, not a fight %d, airborne %d, terrain wall %d, no tactic %d, flight refused %d; "
        "by team checks/launched/blind: %s; morphed %d/%d; not eligible %d",
        auditChecks,auditCounts[Launched],auditCounts[AuditOff],auditCounts[AuditOrder],auditCounts[AuditBlind],
        auditCounts[Far],auditCounts[NoFight],auditCounts[Airborne],auditCounts[Wall],auditCounts[NoUse],
        auditCounts[Flight]+auditCounts[Unset],used?teams:"none",auditMorphedChecks,auditMorphedLaunches,auditIneligible);
    auditChecks=0;auditMorphedChecks=auditMorphedLaunches=auditIneligible=0;
    for(int& count:auditCounts) count=0;
    for(int& count:auditTeamChecks) count=0;
    for(int& count:auditTeamLaunches) count=0;
    for(int& count:auditTeamBlind) count=0;
}
// A computer craft that fights its plan's target across the map (Scion game
// 10.11.2026: Attack targets 380-1200 m away, not one launch all game) fights
// the visible enemy within this reach instead when it considers a jump.
constexpr float NearFightRange=150;
inline bool Control(Handle ship,std::uintptr_t key,JetBoost::State state,
                    const JetBoost::Rules& rules,bool enabled,int elapsed) {
    if(hover::jetProtected.count(ship&0xfffff)) return false;
    if(!Eligible(ship)) {if(GetCurWorld()==0) ++auditIneligible;return false;}
    // A Scion craft morphs to fight (the engine's MorphTankAttack); its
    // assault form is still a hovercraft and may use Jet (T-814).
    auditTeam=GetTeamNum(ship);auditMorphed=IsDeployed(ship);
    if(!enabled || !rules.on) {Note(AuditOff);return false;}
    if(state.coolLeft>0 && !state.burnLeft) return false;
    Matrix pose;GetPosition(ship,pose);
    if(state.burnLeft>0) {
        const auto tilt=jet::physicsStates.Tilt(key,ship);
        const auto omega=GetOmega(ship);
        const auto desired=Angular({pose.up.x,pose.up.y,pose.up.z},tilt,
            {omega.x,omega.y,omega.z},static_cast<float>(elapsed)/jet::Micros);
        SetOmega(ship,Vector(desired.x,desired.y,desired.z));
        return true;
    }
    if(!state.armed) return false; // release once between burns
    const int command=GetCurrentCommand(ship);
    // Hold, Stop, deployed and idle units never abandon their order to fly.
    if(command!=CMD_ATTACK && command!=CMD_HUNT && command!=CMD_DEFEND && command!=CMD_PATROL) {Note(AuditOrder);return false;}
    const auto velocity=GetVelocity(ship);
    Situation s;
    s.position={pose.posit.x,pose.posit.y,pose.posit.z};
    s.velocity={velocity.x,velocity.y,velocity.z};s.up={pose.up.x,pose.up.y,pose.up.z};
    s.gravity=Vrv185GetGravity();
    const int team=GetTeamNum(ship);
    Handle target=GetTarget(ship);
    if(!target) target=GetCurrentWho(ship);
    const auto enemy=[team](Handle h) {return h && IsAround(h) && IsAlive2(h) &&
        GetTeamNum(h)>0 && GetTeamNum(h)!=team && !IsTeamAllied(team,GetTeamNum(h));};
    const auto isPilot=[](Handle h) {char c[64]="";return h && GetObjInfo(h,Get_GOClass,c) && !std::strcmp(c,"CLASS_PERSON");};
    if(!enemy(target) && (command==CMD_HUNT || command==CMD_ATTACK || command==CMD_DEFEND || command==CMD_PATROL))
        target=GetNearestEnemy(ship,true,false,NearFightRange);
    else if(enemy(target)) {
        const auto at=GetPosition(target);
        if(isPilot(target) || std::hypot(at.x-pose.posit.x,at.z-pose.posit.z)>220) {
            const Handle nearer=GetNearestEnemy(ship,true,false,NearFightRange);
            if(enemy(nearer) && IsVisibleTo(nearer,team)) target=nearer;
        }
    }
    const bool hostile=enemy(target);
    // T-824: the per-team sight bit this physics hook reads can be 0 for a
    // computer team that fights (owner game 12.11.2026: Scion team 6 held
    // Attack on enemies within 150 m, 0 launches all game; T-814 lab: both
    // teams read 0 here while Execute read 1). A craft whose own engine target
    // is that enemy is shooting at it: it sees it. Game state only (MPI safe).
    const bool engaged=hostile && GetTarget(ship)==target;
#ifdef VRV_TEST_HOOKS
    // T-814 lab only: objects a mission builds get no per-team visibility bit
    // by the time this hook runs (the engine resets it after Execute), so a
    // lab fight is blind on both teams. VRV_AIJET_SEE_ALL=1 lets it see.
    static const bool seeAll=[] {char v[8]="";size_t n=0;return getenv_s(&n,v,sizeof(v),"VRV_AIJET_SEE_ALL")==0 && v[0]=='1';}();
#else
    constexpr bool seeAll=false;
#endif
    if(hostile && (seeAll || engaged || IsVisibleTo(target,team))) {
        auto p=GetPosition(target);const auto v=GetVelocity(target);
        // A short lead avoids chasing the position an airborne player left.
        p.x+=v.x*0.4f;p.z+=v.z*0.4f;
        s.goal={p.x,p.y,p.z};s.combat=true;
    } else if(command==CMD_GO || command==CMD_FOLLOW || command==CMD_PATROL || command==CMD_FORMATION) {
        const auto p=target && IsAround(target)?GetPosition(target):GetCurrentCommandWhere(ship);
        s.goal={p.x,p.y,p.z};
        const float dx=p.x-s.position.x,dz=p.z-s.position.z,distance=std::hypot(dx,dz);
        if(distance>180) {
            s.goal.x=s.position.x+dx*120/distance;s.goal.z=s.position.z+dz*120/distance;
            s.goal.y=TerrainFindFloor(s.goal.x,s.goal.z)+3;
        }
    } else {
#ifdef VRV_TEST_HOOKS
        // T-814 lab: what the physics hook sees when it finds no visible enemy.
        static int blindLogged=0;
        if(GetCurWorld()==0 && blindLogged<24 && AuditEvery()<3000) {
            ++blindLogged;const auto at=target?GetPosition(target):Vector(0,0,0);
            VrvLog("AI Jet blind: unit %d team %d command %d target %d hostile %d visible %d at %.0fm; who %d, engine target %d",
                ship,team,command,target,hostile?1:0,target?(IsVisibleTo(target,team)?1:0):-1,
                target?std::hypot(at.x-pose.posit.x,at.z-pose.posit.z):-1.0f,GetCurrentWho(ship),GetTarget(ship));
        }
#endif
        Note(AuditBlind);return false;
    }
    // Use current-world objects, including allied vehicles and structures.
    // A bridge/roof is also an obstacle: clearing terrain alone is not enough.
    // Share one object snapshot per (world, native turn) across all fighting AI
    // craft (exact PilotRetreat T-820 pattern) instead of re-enumerating every unit.
    auto& obstacleRadii=ObstacleStore().obstacleRadii;
    auto& scanCache=ObstacleStore().slots;
    const int curWorld=GetCurWorld();
    const int cacheIdx=(curWorld>=0 && curWorld<3)?curWorld:0;
    const int nativeTurn=physics::NativeJetTurn(reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr)));
    const double simTime=GetTime();
    auto& cache=scanCache[cacheIdx];
    if(cache.world!=curWorld || cache.turn!=nativeTurn || cache.simTime!=simTime) {
        cache.items.clear();
        size_t count=0;GetAllGameObjectHandles(count,nullptr);
        if(count>4096) return false;
        static std::vector<Handle> objects;
        objects.resize(count);
        if(count && !GetAllGameObjectHandles(count,objects.data())) return false;
        cache.items.reserve(count);
        for(size_t i=0;i<count;++i) {
            const Handle h=objects[i];
            if(!h || !IsAlive2(h)) continue;
            const bool building=IsBuilding(h)!=0;
            if(!building && !IsCraftOrPerson(h)) continue;
            const auto p=GetPosition(h);
            float radius=building?20.0f:7.5f;
            char cfg[64]="",value[64]="";
            if(GetObjInfo(h,Get_CFG,cfg)) {
                if(char* colon=strchr(cfg,':')) *colon=0;
                const size_t len=strlen(cfg);
                if(len>=4 && !_stricmp(cfg+len-4,".odf")) cfg[len-4]=0;
                for(char* c=cfg;*c;++c) if(*c>='A' && *c<='Z') *c=static_cast<char>(*c-'A'+'a');
                if(cfg[0]) {
                    auto found=obstacleRadii.find(cfg);
                    if(found==obstacleRadii.end()) {
                        float declared=0;
                        if(GetODFStringInherited(cfg,"GameObjectClass","collisionRadius",value,sizeof(value))) {
                            const float parsed=static_cast<float>(atof(value));
                            if(std::isfinite(parsed) && parsed>0 && parsed<500) declared=parsed;
                        }
                        found=obstacleRadii.emplace(cfg,declared).first;
                    }
                    if(found->second>0) radius=found->second;
                }
            }
            cache.items.push_back({h,{p.x,p.y,p.z},radius,building});
        }
        cache.world=curWorld;cache.turn=nativeTurn;cache.simTime=simTime;
    }
    for(const auto& item:cache.items) {
        if(item.h==ship || item.h==target) continue;
        const float dx=item.pos.x-s.position.x,dz=item.pos.z-s.position.z;
        if(dx*dx+dz*dz>260.0f*260.0f) continue;
        // Only a structure screens a firing line. Another craft is a hull to
        // miss in flight, never a reason to hop: the native attack run brings
        // a craft straight back to its firing spot, so scouts stacked on one
        // target hopped out and back over and over (T-863, owner 13.11.2026).
        s.obstacles.push_back({item.pos,item.radius,item.building});
    }
    const auto plan=Choose(s,rules,[](float x,float z) {return TerrainFindFloor(x,z);});
    Note(plan.why);
    if(!plan.launch) return false;
    jet::physicsStates.Tilt(key,ship,plan.tilt);
    if(GetCurWorld()==0) {
        static int logged=0;
        char cfg[64]="";if(!GetObjInfo(ship,Get_CFG,cfg)) cfg[0]=0;
        if(logged++<128) VrvLog("AI Jet: unit %d %s%s team %d tactic %d, thrust %d burn %.1f s; (%.0f,%.0f,%.0f) -> (%.0f,%.0f,%.0f), checked landing %.1f s",
            ship,cfg[0]?cfg:"?",auditMorphed?" (morphed)":"",team,static_cast<int>(plan.tactic),rules.thrust,rules.burn*0.1f,
            s.position.x,s.position.y,s.position.z,s.goal.x,s.goal.y,s.goal.z,plan.landingTime);
    }
    return true;
}
} }
