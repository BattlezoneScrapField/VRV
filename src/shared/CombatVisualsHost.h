#pragma once
#include <ScriptUtils.h>
#include "CombatVisualsProfile.h"
#include "CombatVisualGeometry.h"
#include "CombatDecalCache.h"
#include "CombatSurfaceCache.h"
#include "CombatCaptureBudget.h"
#include "CombatBatch.h"
#include "CombatEvents.h"
#include "EngineThirdPerson.h"
#include "VrvLog.h"
#include "MeshSurface.h"
#include "WorldObjectIndex.h"
#include "MeshSkinSurface.h"
#include "EngineMeshPose.h"
#include "DeathRagdollHost.h"
#include "MapUtils.h"
#include "MortarLadder.h"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstring>
#include <memory>
#include <set>
#include <unordered_map>
#include <utility>
#include <vector>

namespace vrv { namespace combatvisuals {
inline unsigned char* image=nullptr;
inline engine185::EventHook explosionHook;
inline std::map<const void*,Blast> impactClasses;
// Some packs register their ExplosionClass after the mission's Begin: a name
// the finder cannot resolve then is retried in Turn, so a weapon from such a
// pack leaves the same holes as one already loaded at the start.
inline std::set<std::string> pendingImpactNames;
inline unsigned impactBindTurn=0;
inline bool started=false;
inline bool liveSkin=false;
inline bool directTerrain=false;
inline unsigned impactSequence=0;
inline CaptureBudget captureBudget;
// Objects carrying holes (by mark parent id) and the turn count of the repair
// check; read in world 0 only, the simulation is never touched.
inline std::map<unsigned,HoleHolder> holders;
inline int holderTurn=0;
// The surfaces models show, by ODF (T-829, T-830); read in Turn, never in
// Impact. A null shape: none a hole can follow (no mesh, or one not read).
inline std::mutex shapeMutex;
inline std::map<std::string,std::shared_ptr<const meshsurface::Shape>> shapes;
inline std::set<std::string> wantedShapes;
// Craft (not pilots) and their ODFs, maintained incrementally on AddObject /
// DeleteObject with bounded periodic reconciliation for morph/ODF/load (P1-A07).
inline std::vector<std::pair<Handle,std::string>> bodies,grounds;
inline std::vector<std::pair<Handle,std::shared_ptr<const meshsurface::Shape>>> padGrounds;
inline std::unordered_map<Handle,std::shared_ptr<const meshsurface::Shape>> holderShapes;
inline bool padGroundsDirty=true;
inline std::vector<Handle> pilots;
enum class BodyRole:unsigned char {None=0,Craft=1,Building=2,Pilot=3};
struct BodyMembership {BodyRole role=BodyRole::None;size_t index=0;};
inline std::unordered_map<Handle,BodyMembership> bodyMembership;
inline bool bodiesNeedFullSync=true;
inline int bodiesTurn=0;

// P1-A01 & P1-A08 / Audit IX P1-04: Deep low-overhead Combat Visuals profiling
// & strict lock-owned telemetry.
// Lock hierarchy (strict total order, never reversed):
//   drawSubmitMutex -> stateMutex -> shapeMutex
// - drawSubmitMutex serializes Draw() (including post-stateMutex native D3D11
//   submission and draw-counter updates) against End() / Begin() / Remove(),
//   while allowing simulation producers (Impact / Forget / Turn / Damage) to
//   acquire stateMutex without waiting on native VB/IB submission.
// - shapeTelemetry is owned exclusively by shapeMutex.
// - drawTelemetry's draw fields are owned by drawSubmitMutex (accumulated into
//   stack-local counters during Nearby and committed once per frame); producer
//   wait and medic fields are owned by stateMutex.
inline std::mutex drawSubmitMutex;
inline std::atomic<bool> telemetryEnabled{true};

struct ShapeTelemetry {
    std::uint64_t readShapesNativeUs=0,readShapesParseUs=0;
    std::uint64_t listBodiesFullScans=0,listBodiesIncAdds=0,listBodiesIncRemovals=0,listBodiesReconciles=0;
    void Reset(){*this={};}
};
inline ShapeTelemetry shapeTelemetry{};

struct DrawTelemetry {
    std::uint64_t mutexAcquires=0,mutexContended=0;
    std::uint64_t mutexWaitUs=0,mutexHoldUs=0;
    std::uint64_t textureBindUs=0,attachedTraverseUs=0,groundTraverseUs=0;
    std::uint64_t skinPoseUs=0,geomEmitUs=0,nativeSubmitUs=0;
    std::uint64_t attachedMarksVisited=0,groundMarksVisited=0;
    std::uint64_t parentLookups=0,parentVisible=0,parentRejected=0,parentMarksSkipped=0;
    std::uint64_t profileRejected=0,fadeRejected=0,rangeRejected=0,frustumRejected=0;
    std::uint64_t skinPosesRead=0,skinPointsEval=0;
    std::uint64_t medicScans=0,medicSpatialReuses=0;
    std::uint64_t coherenceHits=0;
    unsigned long drawThreadId=0;
    unsigned long producerThreadId=0;
    std::uint64_t producerWaitUs=0,producerContended=0;
    void Reset(){*this={};}
};
inline DrawTelemetry drawTelemetry{};

struct DrawFrameCounts {
    std::uint64_t attachedMarksVisited=0,groundMarksVisited=0;
    std::uint64_t parentLookups=0,parentVisible=0,parentRejected=0,parentMarksSkipped=0;
    std::uint64_t profileRejected=0,fadeRejected=0,rangeRejected=0,frustumRejected=0;
    std::uint64_t skinPosesRead=0,skinPointsEval=0;
    std::uint64_t skinPoseUs=0,geomEmitUs=0;
};

inline bool TelemetryEnabled() noexcept {
    return telemetryEnabled.load(std::memory_order_relaxed);
}
inline void SetTelemetryEnabled(bool enabled) noexcept {
    telemetryEnabled.store(enabled, std::memory_order_relaxed);
}

inline std::uint64_t NowUs() {
    return static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count());
}
inline void NoteProducerLockWait(std::uint64_t waitUs) {
    // Caller holds stateMutex.
    drawTelemetry.producerThreadId=GetCurrentThreadId();
    drawTelemetry.producerWaitUs+=waitUs;
    if(waitUs>=50)++drawTelemetry.producerContended;
}
// T-839: per ODF, where the blasts on its collision went; logged at the end of
// the mission, so a building the owner sees without holes names the reason
// (owner, gram 12.11.2026: "bullet holes do not stay on Power").
struct KindTally {unsigned walls=0,pads=0,edges=0,noWall=0,noSurface=0,unread=0,hidden=0;};
inline std::map<std::string,KindTally> kindTally;
inline unsigned missingLogged=0,unfoldLogged=0;
inline void Tally(const std::string& kind,unsigned KindTally::*field) {
    if(kind.empty())return;
    std::lock_guard<std::mutex> lock(shapeMutex);
    if(kindTally.size()<256 || kindTally.count(kind))++(kindTally[kind].*field);
}
// T-826: the hole atlas, a texture of VRV's package (Data/vrv_holes.dds).
// 0 not looked for this mission, 1 loaded, -1 none (flat holes as before).
inline int atlasState=0;
inline unsigned atlasFrames=0;
// T-833: the metal hole atlases (Data/vrv_mhole1.dds, vrv_mhole2.dds).
inline int metalState=0;
inline unsigned metalFrames=0,metalCaptured=0,metalShown=0;
// T-832: the ground decal atlas, and when each pilot last left blood.
inline int decalState=0;
inline unsigned clippedDecals=0,lastVisited=0;
inline std::map<int,double> bloodSeen;
inline double shapeMs=0;
inline Point From(Vector p){return {p.x,p.y,p.z};}
inline Point Local(Point p,const Matrix& m,bool direction=false) {
    if(!direction)p=Add(p,Scale(From(m.posit),-1));
    return {Dot(p,From(m.right)),Dot(p,From(m.up)),Dot(p,From(m.front))};
}
inline Point World(Point p,const Matrix& m,bool direction=false) {
    Point out=Add(Add(Scale(From(m.right),p.x),Scale(From(m.up),p.y)),Scale(From(m.front),p.z));
    return direction?out:Add(out,From(m.posit));
}
inline const unsigned char* Entity(Handle handle) {
    if(!image || !handle)return nullptr;
    return reinterpret_cast<const unsigned char*(__fastcall*)(Handle)>(image+0x1f0eb1)(handle);
}
inline bool Visible(Handle h) {
    const int team=GetLocalPlayerTeamNumber();return h && team>0 && IsAround(h) && IsVisibleTo(h,team);
}
inline bool HoleSurface(Handle h){return h && IsAround(h) && CarriesHoles(GetTeamNum(h),Visible(h));}
inline Point NumberBirth(Handle h);
inline void Damage(int owner,int victim,long before,long maximum,float requested) {
    ++measured;
    if(!started || GetCurWorld()!=0 || !victim)return;
    const int team=GetLocalPlayerTeamNumber();
    const Settings settings=Current();
    bool eligible=settings.numbers && Visible(victim) && owner && IsAround(owner) && team>0;
    if(eligible) {
        const int sourceTeam=GetTeamNum(owner),targetTeam=GetTeamNum(victim);
        const bool friendly=sourceTeam==targetTeam || IsTeamAllied(sourceTeam,targetTeam);
        if(requested>0)eligible=!friendly;
        else if(requested<0)eligible=friendly;
        if(settings.scope==0) {
            // Also show an allied medic's actual restoration of another ally.
            char kind[64]="";const bool medic=requested<0 && sourceTeam>0 &&
                (sourceTeam==team || IsTeamAllied(team,sourceTeam)) && GetObjInfo(owner,Get_GOClass,kind) &&
                (!strcmp(kind,"CLASS_SERVICE") || !strcmp(kind,"CLASS_SERVICEH"));
            eligible=eligible && (owner==GetPlayerHandle(team) || medic);
        } else if(settings.scope==1)eligible=eligible && (sourceTeam==team || IsTeamAllied(team,sourceTeam));
    }
    const Point position=eligible?NumberBirth(victim):Point{};
    std::lock_guard<std::mutex> lock(stateMutex);
    state.numbers.Observe(victim,before,maximum,requested,position,eligible,GetTime(),state.settings);
}
inline bool SameOrAlliedHandles(Handle a,Handle b) {
    if(!a || !b || a==b || !IsAround(a) || !IsAround(b))return false;
    const int aTeam=GetTeamNum(a),bTeam=GetTeamNum(b);
    return SameOrAlliedTeams(aTeam,bTeam,IsTeamAllied(aTeam,bTeam));
}
inline Handle ResolveAttackerHandle(const unsigned char* owner) {
    return messages::Readable(owner,0x2e4)?*reinterpret_cast<const Handle*>(owner+0x2e0):0;
}
inline void EmitHitBlood(const Mark& mark) {
    if(state.settings.holes && state.settings.bloodDrops &&
       state.marks.PushBlood(mark,state.settings.holeLimit,state.settings.bloodStack))++bloodMarks;
}
inline void CacheIdentity(Handle victim);
inline void DamageOutcome(int world,int owner,int victim,float finalDamage,bool friendlyFireDamage) {
    (void)friendlyFireDamage;
    if(!started || world!=0 || GetCurWorld()!=0 || victim<=0)return;
    const Settings settings=Current();if(!settings.holes || !settings.bloodDrops)return;
    const long hp=IsAround(victim)?GetCurHealth(victim):0;
    const bool allied=owner>0 && owner!=victim && SameOrAlliedHandles(owner,victim);
    const double now=GetTime();
    std::lock_guard<std::mutex> lock(stateMutex);
    CacheIdentity(victim);
    if(started)state.alliedBlood.NoteDamage(victim,owner,finalDamage,hp,allied,now);
}
// The pure terrain heightmap at 2 m cell vertices (0x27254d), without building collision meshes.
__declspec(noinline) inline float DirectCellHeight(int gx,int gz) {
    const void* function=image+0x27254d;float height=0;
    __asm {
        mov ecx,gx
        mov edx,gz
        call function
        movss height,xmm0
    }
    return height;
}
inline bool DirectTerrainHeightAndNormal(float x,float z,float& y,Point& normal) {
    if(!directTerrain || !image || !std::isfinite(x) || !std::isfinite(z))return false;
    const float sx=x*.5f,sz=z*.5f;
    if(!(sx>=-2048.f && sx<2047.f && sz>=-2048.f && sz<2047.f))return false;
    const int gx=static_cast<int>(std::floor(sx)),gz=static_cast<int>(std::floor(sz));
    if(static_cast<unsigned>(gx+0x800)>0xffeu || static_cast<unsigned>(gz+0x800)>0xffeu)return false;
    const float h00=DirectCellHeight(gx,gz),h10=DirectCellHeight(gx+1,gz);
    const float h01=DirectCellHeight(gx,gz+1),h11=DirectCellHeight(gx+1,gz+1);
    if(!std::isfinite(h00) || !std::isfinite(h10) || !std::isfinite(h01) || !std::isfinite(h11))return false;
    const float fx=sx-static_cast<float>(gx),fz=sz-static_cast<float>(gz);
    y=(h00+(h10-h00)*fx)*(1.f-fz)+(h01+(h11-h01)*fx)*fz;
    const float dhdx=((h10-h00)*(1.f-fz)+(h11-h01)*fz)*.5f;
    const float dhdz=((h01-h00)*(1.f-fx)+(h11-h10)*fx)*.5f;
    normal={-dhdx,1.f,-dhdz};
    if(!Unit(normal))normal={0,1,0};
    return std::isfinite(y);
}
inline bool DirectTerrainHeight(float x,float z,float& y) {
    Point normal{};return DirectTerrainHeightAndNormal(x,z,y,normal);
}
// The ground's height for a decal's 5x5 grid: reads the pure terrain heightmap so
// decals never climb onto invisible building collision meshes (fallback: TerrainFindFloor).
inline bool GroundHeight(float x,float z,float& y) {
    if(DirectTerrainHeight(x,z,y))return true;
    const float h=TerrainFindFloor(x,z);if(!std::isfinite(h))return false;y=h;return true;
}
inline bool FlattenDecalGrid(Mark& mark) {
    if(!mark.grid)return false;
    for(signed char v:mark.lift)if(v<-1 || v>1)return true;
    mark.grid=false;return false;
}
inline void FinalizeHitBlood(Mark mark) {
    mark.radius*=HitBloodSizeScale(mark.hitDamage,state.settings);
    if(!std::isfinite(mark.radius) || mark.radius<=.01f)return;
    if(!mark.parent) {
        mark.grid=mark.radius>kDECAL_FLAT && DecalLifts(mark.point,mark.normal,mark.radius,mark.seed,GroundHeight,mark.lift);
        FlattenDecalGrid(mark);
    }
    EmitHitBlood(mark);
}
struct CachedIdentity {unsigned char race=0;int team=0;unsigned char teamRgb[3]={};bool hasTeamRgb=false;};
inline std::map<Handle,CachedIdentity> cachedIdentities;
inline std::map<std::string,unsigned char> odfRaces;
inline unsigned char ResolveOdfRace(const char* odf) {
    if(!odf || !odf[0])return 0;
    char clean[64]="";
    std::snprintf(clean,sizeof(clean),"%s",odf);
    CleanODFName(clean);
    if(!clean[0])return 0;
    for(char* p=clean;*p;++p)if(*p>='A' && *p<='Z')*p=static_cast<char>(*p-'A'+'a');
    const auto known=odfRaces.find(clean);
    if(known!=odfRaces.end())return known->second;
    char raceVal[16]="",cls[64]="";
    if(!GetODFStringInherited(clean,"GameObjectClass","race",raceVal,sizeof(raceVal)))raceVal[0]=0;
    if(!GetODFStringInherited(clean,"GameObjectClass","classLabel",cls,sizeof(cls)))cls[0]=0;
    const unsigned char r=RaceFromOdfFields(clean,raceVal,cls);
    if(odfRaces.size()<2048)odfRaces.emplace(clean,r);
    return r;
}
inline unsigned char VictimRace(Handle victim) {
    if(!victim)return 0;
    if(IsAround(victim) && !IsPerson(victim) && HasPilot(victim)) {
        const char* pilot=GetPilotClass(victim);
        if(pilot)if(const unsigned char r=ResolveOdfRace(pilot))return r;
    }
    if(const unsigned char r=NormalizeRaceLetter(GetRace(victim)))return r;
    char cfg[64]="";
    if(GetObjInfo(victim,Get_CFG,cfg))if(const unsigned char r=ResolveOdfRace(cfg))return r;
    const int team=GetTeamNum(victim);
    if(team>0)if(const unsigned char r=NormalizeRaceLetter(GetRaceOfTeam(team)))return r;
    const auto cached=cachedIdentities.find(victim);
    return cached!=cachedIdentities.end()?cached->second.race:0;
}
inline bool ReadLiveTeamRgb(int team,unsigned char* out) {
    if(team<=0)return false;
    int r=0,g=0,b=0;
    GetFFATeamColor(TEAMCOLOR_TYPE_CURRENT,team,r,g,b);
    if(r>0 || g>0 || b>0) {
        out[0]=static_cast<unsigned char>((std::clamp)(r,0,255));
        out[1]=static_cast<unsigned char>((std::clamp)(g,0,255));
        out[2]=static_cast<unsigned char>((std::clamp)(b,0,255));
        return true;
    }
    return false;
}
inline CachedIdentity& CacheIdentityEntry(Handle victim) {
    auto& id=cachedIdentities[victim];
    if(const unsigned char r=VictimRace(victim))id.race=r;
    const int t=GetTeamNum(victim);
    if(t>0 && t<16) {
        id.team=t;
        if(ReadLiveTeamRgb(t,id.teamRgb))id.hasTeamRgb=true;
    }
    return id;
}
inline void CacheIdentity(Handle victim) {
    if(victim)CacheIdentityEntry(victim);
}
inline void AssignMarkTeamColor(Mark& mark,Handle victim) {
    if(!victim) {
        mark.race=0;mark.team=0;
        for(int c=0;c<3;++c)mark.teamRgb[c]=kBLOOD_TEAM_RGB[0][c];
        return;
    }
    const CachedIdentity& cached=CacheIdentityEntry(victim);
    mark.race=cached.race;
    const int t=(std::clamp)(cached.team,0,15);
    mark.team=static_cast<unsigned char>(t);
    if(cached.hasTeamRgb) {
        for(int c=0;c<3;++c)mark.teamRgb[c]=cached.teamRgb[c];
        return;
    }
    for(int c=0;c<3;++c)mark.teamRgb[c]=kBLOOD_TEAM_RGB[t][c];
}
inline bool PadSurface(Point ground,float rim,Mark& mark,Handle& holder,float span=1.5f,float offset=.025f,bool countTally=true);
// Places blood either on a building's real drawn pad or on real terrain (never on invisible collision meshes).
inline bool PlaceBloodSurface(Point sampleAt,float probeY,float maxY,float maxDropFromSample,Mark& mark,int bloodOn=0) {
    float terrainY=0;Point terrainNormal{0,1,0};
    const bool hasTerrain=DirectTerrainHeightAndNormal(sampleAt.x,sampleAt.z,terrainY,terrainNormal);
    if(bloodOn!=1) {
        const Point padQuery={sampleAt.x,hasTerrain?(std::min)(terrainY,sampleAt.y):sampleAt.y,sampleAt.z};
        Handle holder=0;
        if(PadSurface(padQuery,mark.radius*.6f,mark,holder,4.f,0.f,false)) {
            if(std::isfinite(mark.point.y) && mark.point.y<=maxY &&
               (maxDropFromSample<=0 || std::fabs(sampleAt.y-mark.point.y)<=maxDropFromSample)) {
                mark.parentHandle=holder;mark.grid=false;return true;
            }
            mark.parent=0;mark.parentHandle=0;mark.localPoint={};mark.localNormal={};
        }
    }
    if(bloodOn==2)return false;
    float engineY=0;Vector engineUp(0,1,0);
    Vector probeVec(sampleAt.x,probeY,sampleAt.z);
    const bool hasEngine=TerrainGetHeightAndNormal(probeVec,engineY,engineUp,false) && std::isfinite(engineY);
    float floor=0;Point normal{0,1,0};
    if(hasTerrain) {
        if(hasEngine && std::fabs(engineY-terrainY)<=.35f) {
            floor=engineY;normal=From(engineUp);if(!Unit(normal))normal=terrainNormal;
        } else {
            floor=terrainY;normal=terrainNormal;
        }
    } else {
        if(!hasEngine)return false;
        floor=engineY;normal=From(engineUp);if(!Unit(normal))normal={0,1,0};
    }
    if(!std::isfinite(floor) || floor>maxY)return false;
    if(maxDropFromSample>0 && std::fabs(sampleAt.y-floor)>maxDropFromSample)return false;
    mark.point={sampleAt.x,floor,sampleAt.z};mark.normal=normal;
    mark.parent=0;mark.parentHandle=0;return true;
}
// T-832: where a pilot died, blood on the ground or building pad under him (one of the
// owner's two pictures). ObjectKilled and a delete at no health both come
// here: once per pilot. Positions: GetPosition2 (GetPosition is 0 there).
inline void Blood(int victim) {
    if(!started || GetCurWorld()!=0 || !victim || decalState<=0)return;
    if(IsNetworkOn() && !Visible(victim))return;
    const Settings settings=Current();if(!settings.holes || !settings.blood)return;
    char goClass[64]="";if(!GetObjInfo(victim,Get_GOClass,goClass) || !IsPersonClass(goClass))return;
    const double now=GetTime();
    {std::lock_guard<std::mutex> lock(stateMutex);const auto seen=bloodSeen.find(victim);if(seen!=bloodSeen.end() && now-seen->second<5)return;bloodSeen[victim]=now;}
    Vector where(0,0,0);GetPosition2(victim,where);Point at=From(where);
    if(!Finite(at) || (at.x==0 && at.y==0 && at.z==0)) {GetPosition(victim,where);at=From(where);}
    if(!Finite(at) || (at.x==0 && at.y==0 && at.z==0))return;
    Mark mark;mark.decal=kBLOOD_MARK;mark.profile=BloodProfile();mark.seed=++impactSequence;mark.radius=BloodRadius(mark.seed)*settings.pilotSize;
    if(!PlaceBloodSurface(at,at.y,at.y+4.f,4.f,mark,0))return;
    mark.born=now;
    AssignMarkTeamColor(mark,victim);
    if(!mark.parent) {
        mark.grid=mark.radius>kDECAL_FLAT && DecalLifts(mark.point,mark.normal,mark.radius,mark.seed,GroundHeight,mark.lift);
        FlattenDecalGrid(mark);
    }
    std::lock_guard<std::mutex> lock(stateMutex);if(state.marks.Push(mark,state.settings.holeLimit))++bloodMarks;
}
inline void Kill(int victim) {
    Blood(victim);
    if(!started || GetCurWorld()!=0)return;
    const long after=victim?GetCurHealth(victim):0;
    const bool exists=victim && IsAround(victim);
    const bool alive=exists && IsAlive(victim);
    const double now=GetTime();
    std::lock_guard<std::mutex> lock(stateMutex);
    state.alliedBlood.ResolveVictim(victim,after,exists,alive,now,[](const Mark& m){FinalizeHitBlood(m);},state.settings.bloodCooldown);
    state.numbers.Resolve(victim,0,now,state.settings);
}
inline void UntrackObjectLocked(Handle h) {
    const auto it=bodyMembership.find(h);
    if(it==bodyMembership.end())return;
    const BodyMembership entry=it->second;
    bodyMembership.erase(it);
    if(entry.role==BodyRole::Craft && entry.index<bodies.size()) {
        const size_t last=bodies.size()-1;
        if(entry.index!=last) {
            bodies[entry.index]=std::move(bodies[last]);
            bodyMembership[bodies[entry.index].first].index=entry.index;
        }
        bodies.pop_back();
    } else if(entry.role==BodyRole::Building && entry.index<grounds.size()) {
        const size_t last=grounds.size()-1;
        if(entry.index!=last) {
            grounds[entry.index]=std::move(grounds[last]);
            bodyMembership[grounds[entry.index].first].index=entry.index;
        }
        grounds.pop_back();
        padGroundsDirty=true;
    } else if(entry.role==BodyRole::Pilot && entry.index<pilots.size()) {
        const size_t last=pilots.size()-1;
        if(entry.index!=last) {
            pilots[entry.index]=pilots[last];
            bodyMembership[pilots[entry.index]].index=entry.index;
        }
        pilots.pop_back();
    }
    ++shapeTelemetry.listBodiesIncRemovals;
}
inline std::string Kind(Handle h);
inline void TrackObject(int handle) {
    if(!started || GetCurWorld()!=0 || !handle)return;
    const Handle h=static_cast<Handle>(handle);
    if(!IsAround(h))return;
    const bool person=IsPerson(h)!=0;
    const bool craft=!person && IsCraftButNotPerson(h)!=0;
    const bool building=!person && !craft && IsBuilding(h)!=0;
    if(!person && !craft && !building)return;
    if(person || craft)CacheIdentity(h);
    std::string kind;
    if(craft || building) {
        kind=Kind(h);
        if(kind.empty())return;
    }
    std::lock_guard<std::mutex> slock(shapeMutex);
    const auto existing=bodyMembership.find(h);
    if(existing!=bodyMembership.end()) {
        if((person && existing->second.role==BodyRole::Pilot) ||
           (craft && existing->second.role==BodyRole::Craft && bodies[existing->second.index].second==kind) ||
           (building && existing->second.role==BodyRole::Building && grounds[existing->second.index].second==kind)) {
            return;
        }
        UntrackObjectLocked(h);
        holderShapes.erase(h);
    }
    if(person) {
        bodyMembership.emplace(h,BodyMembership{BodyRole::Pilot,pilots.size()});
        pilots.push_back(h);
    } else if(craft) {
        if(!shapes.count(kind))wantedShapes.insert(kind);
        bodyMembership.emplace(h,BodyMembership{BodyRole::Craft,bodies.size()});
        bodies.emplace_back(h,std::move(kind));
    } else {
        if(!shapes.count(kind))wantedShapes.insert(kind);
        bodyMembership.emplace(h,BodyMembership{BodyRole::Building,grounds.size()});
        grounds.emplace_back(h,std::move(kind));
        padGroundsDirty=true;
    }
    ++shapeTelemetry.listBodiesIncAdds;
}
inline void ResyncBodies() {
    std::lock_guard<std::mutex> slock(shapeMutex);
    bodiesNeedFullSync=true;
    padGroundsDirty=true;
}
inline void Forget(int victim) {
    if(GetCurWorld()!=0)return;
    if(victim && GetCurHealth(victim)<=0)Blood(victim);
    cachedIdentities.erase(victim);
    {std::lock_guard<std::mutex> slock(shapeMutex);holderShapes.erase(victim);UntrackObjectLocked(static_cast<Handle>(victim));}
    const double now=GetTime();
    const bool prof=TelemetryEnabled();
    const auto waitStart=prof?NowUs():0ULL;
    std::lock_guard<std::mutex> lock(stateMutex);
    if(prof)NoteProducerLockWait(NowUs()-waitStart);
    state.alliedBlood.ResolveVictim(victim,0,false,false,now,[](const Mark& m){FinalizeHitBlood(m);},state.settings.bloodCooldown);
    state.numbers.Forget(victim);
    state.marks.DropParent(static_cast<unsigned>(victim)&0xfffff);holders.erase(static_cast<unsigned>(victim)&0xfffff);
}
// Four times a second: a holder whose hull is whole again loses its holes.
inline void DropHealed() {
    if(++holderTurn%5)return;
    for(auto at=holders.begin();at!=holders.end();) {
        const Handle h=at->second.handle;
        if(!IsAround(h)){at=holders.erase(at);continue;}
        // A model that deployed or folded since is no longer the pose its holes sit on.
        if(Refolded(at->second,IsDeployed(h))){state.marks.DropParent(at->first);at=holders.erase(at);continue;}
        if(Healed(at->second,GetCurHealth(h),GetMaxHealth(h))) {
            const int gone=state.marks.DropParent(at->first);
            if(gone>0){++healedObjects;healedMarks+=static_cast<unsigned>(gone);}
            at=holders.erase(at);continue;
        }
        ++at;
    }
}
// Medics and the units near them, listed once a second; hulls read every turn.
inline std::vector<Handle> medics,mendable;
inline double medicsAt=-1;
inline constexpr float kMEND_RANGE=25,kMEND_LIST_RANGE=80;
inline bool IsMedic(Handle h) {
    char kind[64]="";
    return GetObjInfo(h,Get_GOClass,kind) && (!strcmp(kind,"CLASS_SERVICE") || !strcmp(kind,"CLASS_SERVICEH"));
}
inline float Apart(Handle a,Handle b){const auto p=GetPosition(a),q=GetPosition(b);return std::hypot(p.x-q.x,p.z-q.z);}
inline void ListMedics() {
    medics.clear();mendable.clear();
    ++drawTelemetry.medicScans;
    static std::vector<Handle> all;
    if(!vrv::worldindex::CopyHandles(all,[](size_t &c,Handle *p){return GetAllGameObjectHandles(c,p);}))return;
    for(Handle h:all)if(h && IsAround(h) && GetTeamNum(h)>0 && IsMedic(h))medics.push_back(h);
    if(medics.empty())return;
    // P1-A07: Reuse WorldObjectIndex spatial candidate grid when active instead of
    // scanning every world handle per medic (O(M * nearby) vs O(M * N)).
    static std::vector<Handle> candidates;
    std::set<Handle> seen;
    for(Handle m:medics) {
        const Vector mp=GetPosition(m);
        candidates.clear();
        const bool ok=vrv::worldindex::QuerySpatialCandidates(
            mp.x,mp.z,kMEND_LIST_RANGE,candidates,
            [](size_t &c,Handle *p){return GetAllGameObjectHandles(c,p);},
            [](Handle h){return h && IsAround(h) && GetMaxHealth(h)>0 && !IsPerson(h);},
            [](Handle h,float &x,float &z){const Vector p=GetPosition(h);x=p.x;z=p.z;return true;},
            false,vrv::worldindex::SpatialClass::MendableNonPerson);
        if(ok)++drawTelemetry.medicSpatialReuses;
        for(Handle h:candidates) {
            if(!h || h==m || !IsAround(h) || GetMaxHealth(h)<=0 || IsPerson(h))continue;
            if(Apart(m,h)<=kMEND_LIST_RANGE && seen.insert(h).second)mendable.push_back(h);
        }
    }
}
// Visual only: reads hull in world 0, changes nothing in the simulation.
inline void ScanMedics(double now) {
    const Settings& s=state.settings;
    if(!s.numbers || !s.healing){medics.clear();mendable.clear();medicsAt=-1;return;}
    if(medicsAt<0 || now<medicsAt || now-medicsAt>=1){ListMedics();medicsAt=now;}
    const int team=GetLocalPlayerTeamNumber();if(team<=0)return;
    const auto friendly=[](int a,int b){return a>0 && b>0 && (a==b || IsTeamAllied(a,b));};
    const auto report=[&](Handle medic,Handle unit) {
        if(!unit || unit==medic || !IsAround(unit) || !Visible(unit))return;
        const int medicTeam=GetTeamNum(medic),unitTeam=GetTeamNum(unit);
        if(s.scope<2 && !(friendly(team,medicTeam) && friendly(medicTeam,unitTeam)))return;
        state.numbers.Mending(unit,GetCurHealth(unit),GetMaxHealth(unit),NumberBirth(unit),now,s);
    };
    for(Handle medic:medics) {
        if(!IsAround(medic))continue;
        // A building's centre can stand farther off than a craft's.
        const Handle who=GetCurrentCommand(medic)==CMD_SERVICE?GetCurrentWho(medic):0;
        if(who && IsAround(who) && Apart(medic,who)<=kMEND_LIST_RANGE)report(medic,who);
        for(Handle unit:mendable)if(Apart(medic,unit)<=kMEND_RANGE)report(medic,unit);
    }
}
inline std::string Kind(Handle h) {
    char cfg[64]="";if(!h || !GetObjInfo(h,Get_CFG,cfg))return {};
    CleanODFName(cfg);std::string out(cfg);
    for(char& c:out)c=static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return out;
}
inline std::string GameBytes(const std::string& name) {
    size_t n=0;if(!DoesFileExist(name.c_str()))return {};LoadFile(name.c_str(),nullptr,n);if(!n || n>64*1024*1024)return {};
    std::string out(n,'\0');if(!LoadFile(name.c_str(),&out[0],n))return {};out.resize(n);return out;
}
inline std::shared_ptr<const meshsurface::Shape> LoadShape(const std::string& kind,std::string& why,std::uint64_t* outNativeUs=nullptr,std::uint64_t* outParseUs=nullptr) {
    const bool prof=(outNativeUs || outParseUs) && TelemetryEnabled();
    const auto t0=prof?NowUs():0ULL;
    char geometry[128]="",scale[32]="";
    if(!GetODFStringInherited(kind.c_str(),"GameObjectClass","geometryName",geometry,sizeof(geometry))){why="no geometryName";if(prof && outNativeUs)*outNativeUs+=NowUs()-t0;return nullptr;}
    float size=1;
    if(GetODFStringInherited(kind.c_str(),"GameObjectClass","geometryScale",scale,sizeof(scale))) {
        size=static_cast<float>(atof(scale));if(!(size>0) || !std::isfinite(size))size=1;
    }
    const std::string mesh=meshicon::Stem(geometry)+".msh";
    const std::string bytes=GameBytes(mesh);
    const auto t1=prof?NowUs():0ULL;
    if(prof && outNativeUs)*outNativeUs+=t1-t0;
    auto shape=std::make_shared<meshsurface::Shape>();
    if(bytes.empty()){why=mesh+" not found";return nullptr;}
    if(!meshsurface::Read(bytes,size,*shape)){if(prof && outParseUs)*outParseUs+=NowUs()-t1;why=mesh+" has no still drawn surface";return nullptr;}
    if(shape->skinned && !meshsurface::PrepareSkin(bytes,size,*shape))why=mesh+" skin weights do not bind to its drawn surface";
    if(!shape->skin && shape->unfolds && !shape->deployed)why=mesh+" unfolds (deploy animation) and its deployed pose is not known (a bone or no key on the last frame): holes only while folded";
    if(prof && outParseUs)*outParseUs+=NowUs()-t1;
    return shape;
}
inline bool LoadRagdollSkin(const std::string& kind, meshskin::Model& skin) {
    char geometry[128] = "";
    if(!GetODFStringInherited(kind.c_str(), "GameObjectClass", "geometryName", geometry, sizeof(geometry))) return false;
    const auto bytes = GameBytes(meshicon::Stem(geometry) + ".msh");
    if(!meshskin::Read(bytes, skin)) return false;
    meshsurface::Shape shape;
    std::vector<meshskin::Vertex> rigid;
    if(!meshsurface::Read(bytes, 1.0f, shape, &rigid)) return true;
    std::vector<std::array<meshskin::Point, 3>> corners(shape.triangles.size());
    for(size_t i = 0; i < shape.triangles.size(); ++i) {
        const auto& triangle = shape.triangles[i];
        for(int j = 0; j < 3; ++j) {
            corners[i][0][j] = triangle.a[j];
            corners[i][1][j] = triangle.a[j] + triangle.e1[j];
            corners[i][2][j] = triangle.a[j] + triangle.e2[j];
        }
    }
    const auto bound = meshskin::Bind(skin, corners);
    if(std::getenv("VRV_RAGDOLL_RIG"))
        VrvLog("Death ragdoll rig: %s visible triangles bound %zu/%zu", kind.c_str(), bound, corners.size());
    // Prefer the vertices of the surface the game draws. Hidden collision
    // or effect vertices can suspend the visible hull above the terrain.
    if(bound * 4 >= corners.size() * 3) {
        std::vector<bool> visible(skin.vertices.size());
        for(const auto& face : skin.triangles)
            if(face[0] != meshskin::kNONE) for(const auto index : face) visible[index] = true;
        std::vector<meshskin::Vertex> samples;
        for(size_t i = 0; i < visible.size(); ++i)
            if(visible[i]) samples.push_back(std::move(skin.vertices[i]));
        skin.vertices = std::move(samples);
    } else if(!rigid.empty() && static_cast<unsigned>(shape.nodes) == skin.bones) {
        // Rigid walkers can store their foot and armour vertices directly
        // on each visible node, with no match in the combined bind pose.
        skin.vertices = std::move(rigid);
    }
    skin.triangles.clear();
    return true;
}
// T-843: the surface the object shows now. A model that unfolds is drawn at
// its deploy animation's last frame once deployed, and a building always is
// (a built extractor stands unfolded); null when that pose is not known, or
// a deployed craft whose model has no deploy animation (as before T-843).
inline const meshsurface::Shape* Showing(const meshsurface::Shape& shape,Handle h) {
    if(IsBuilding(h))return shape.unfolds?shape.deployed.get():&shape;
    if(IsDeployed(h))return shape.unfolds?shape.deployed.get():nullptr;
    return &shape;
}
inline const meshsurface::Shape* PadShape(const meshsurface::Shape& shape,Handle h) {
    if(const auto* shown=Showing(shape,h))return shown;
    return IsBuilding(h) && shape.pads && !shape.padMovedOnDeploy?&shape:nullptr;
}
// T-852: animated skins use the engine's bone matrices of the last drawn
// frame, including morph/deploy, brought into model space through bone 0, so
// the drawn-versus-simulation body does not shift them. A failed snapshot
// keeps the original refusal (no still surface).
inline std::mutex skinLogMutex;
inline std::set<const void*> skinLoggedShapes;
inline SkinSurfaceCache skinSurfaces;
inline std::shared_ptr<const meshsurface::Shape> DrawnSurface(const std::shared_ptr<const meshsurface::Shape>& shape,Handle h) {
    if(!shape)return nullptr;
    if(!shape->skin){const auto* shown=Showing(*shape,h);return shown?std::shared_ptr<const meshsurface::Shape>(shape,shown):nullptr;}
    std::vector<meshskin::Matrix> bones;float worst=0;
    if(!liveSkin || !meshpose::Read(Entity(h),shape->skin->bones,bones))return nullptr;
    auto posed=skinSurfaces.Get(h,shape,std::move(bones),&worst);if(!posed)return nullptr;
    // Once a model: how far its live pose stands from the file's rest pose
    // (centimetres in an idle stance; metres would mean a wrong bone frame).
    bool first=false;
    {std::lock_guard<std::mutex> lock(skinLogMutex);first=skinLoggedShapes.insert(shape.get()).second;}
    if(first){const std::string kind=Kind(h);size_t bound=0;for(const auto& t:shape->skin->triangles)bound+=t[0]!=meshskin::kNONE;
        VrvLog("Combat visuals: %s skin follows %u engine bones: %zu of %zu triangles, live pose within %.2f m of rest",
            kind.c_str(),shape->skin->bones,bound,shape->triangles.size(),worst);}
    return posed;
}
inline Point NumberBirth(Handle h) {
    if(!h || !IsAround(h))return {};
    Matrix pose;GetPosition(h,pose);const Point origin=From(pose.posit);
    const std::string kind=Kind(h);std::shared_ptr<const meshsurface::Shape> shape;bool known=false;
    {std::lock_guard<std::mutex> lock(shapeMutex);const auto at=shapes.find(kind);if(at!=shapes.end()){shape=at->second;known=true;}}
    if(!known && !kind.empty()) {
        std::string why;shape=LoadShape(kind,why);
        std::lock_guard<std::mutex> lock(shapeMutex);shapes[kind]=shape;
    }
    if(!shape)return Add(origin,{0,2,0}); // unavailable model: retain a safe finite fallback
    auto drawn=DrawnSurface(shape,h);
    if(!drawn)drawn=shape;
    return AboveBounds(origin,From(pose.right),From(pose.up),From(pose.front),drawn->lo,drawn->hi);
}
inline void SkinBinding(Mark& mark,const meshsurface::Shape& shape,const meshsurface::Hit& hit) {
    mark.skinTriangle=-1;
    if(!shape.skin || hit.triangle<0 || static_cast<size_t>(hit.triangle)>=shape.skin->triangles.size() ||
       shape.skin->triangles[hit.triangle][0]==meshskin::kNONE)return;
    mark.skinTriangle=hit.triangle;mark.skinU=hit.u;mark.skinV=hit.v;mark.skinSide=hit.side;
}
struct SkinFrame {std::shared_ptr<const meshsurface::Shape> shape;meshskin::TrianglePose pose;};
// A generous whole-object bound rejects offscreen/distant hulls before bone
// snapshots. Include both known deploy poses, skin motion and interpolation
// slack. Unknown surfaces retain the ordinary per-mark path.
inline std::shared_ptr<const meshsurface::Shape> ShapeForHolder(Handle h) {
    if(!h)return nullptr;
    std::lock_guard<std::mutex> lock(shapeMutex);
    const auto cached=holderShapes.find(h);
    if(cached!=holderShapes.end())return cached->second;
    const auto at=shapes.find(Kind(h));
    if(at==shapes.end())return nullptr;
    if(holderShapes.size()<2048)holderShapes.emplace(h,at->second);
    return at->second;
}
inline bool HolderBounds(Handle h,Matrix& body,float& radius){
    const auto shape=ShapeForHolder(h);
    if(!shape)return false;
    radius=16+2*(std::max)(shape->radius,shape->deployed?shape->deployed->radius:0.f);
    if(!std::isfinite(radius) || radius<16)return false;
    GetPosition(h,body);return Finite(From(body.posit));
}
inline bool QueryShapeBounds(int handle,float lo[3],float hi[3]) {
    if(!handle || !lo || !hi)return false;
    const Handle h=static_cast<Handle>(handle);
    if(!IsAround(h))return false;
    std::shared_ptr<const meshsurface::Shape> shape;
    {
        std::lock_guard<std::mutex> lock(shapeMutex);
        const auto cached=holderShapes.find(h);
        if(cached!=holderShapes.end())shape=cached->second;
        else {
            const std::string kind=Kind(h);
            if(kind.empty())return false;
            const auto at=shapes.find(kind);
            if(at!=shapes.end()){shape=at->second;if(holderShapes.size()<2048)holderShapes.emplace(h,shape);}
            else if(wantedShapes.size()<256)wantedShapes.insert(kind);
        }
    }
    if(!shape)return false;
    const auto* shown=Showing(*shape,h);
    if(!shown)shown=shape.get();
    for(int axis=0;axis<3;++axis)
        if(!std::isfinite(shown->lo[axis])||!std::isfinite(shown->hi[axis])||shown->lo[axis]>shown->hi[axis])return false;
    std::copy_n(shown->lo,3,lo);
    std::copy_n(shown->hi,3,hi);
    return true;
}
inline SkinFrame ReadSkinFrame(Handle h,meshpose::ReadableRegions& regions) {
    SkinFrame frame;if(!liveSkin)return frame;
    frame.shape=ShapeForHolder(h);
    std::vector<meshskin::Matrix> bones;
    if(!frame.shape || !frame.shape->skin || !meshpose::ReadWith(Entity(h),frame.shape->skin->bones,bones,regions))frame.shape.reset();
    else frame.pose.Reset(*frame.shape->skin,std::move(bones));
    return frame;
}
inline SkinFrame ReadSkinFrame(Handle h) {
    meshpose::ReadableRegions regions;
    return ReadSkinFrame(h,regions);
}
inline bool SkinPoint(const Mark& mark,const SkinFrame& frame,Point& point,Point& normal) {
    if(!frame.shape || !frame.shape->skin || mark.skinTriangle<0)return false;
    std::array<meshskin::Point,3> triangle;meshskin::Point p{},n{};
    const auto index=static_cast<unsigned>(mark.skinTriangle);
#ifdef VRV_TEST_HOOKS
    const bool valid=testDirectSkinTriangles?frame.pose.Direct(index,triangle):frame.pose.Get(index,triangle);
    if(testCompareSkinTriangles && (++testSkinCalls%64)==0) {
        std::array<meshskin::Point,3> direct{},cached{};
        const bool a=frame.pose.Direct(index,direct),b=frame.pose.Get(index,cached);++testSkinChecks;
        if(a!=b || (a && std::memcmp(direct.data(),cached.data(),sizeof(direct))))++testSkinMismatch;
    }
#else
    const bool valid=frame.pose.Get(index,triangle);
#endif
    if(!valid || !meshskin::Anchor(triangle,mark.skinU,mark.skinV,mark.skinSide,p,n))return false;
    point={p[0],p[1],p[2]};normal={n[0],n[1],n[2]};
    if(mark.decal)point=Add(point,Scale(normal,-.025f));
    return true;
}
inline bool SkinMarkPoint(const Mark& mark,int handle,Point& point) {
    Point normal{};return SkinPoint(mark,ReadSkinFrame(static_cast<Handle>(handle)),point,normal);
}
// Two a turn at most, and one after a slow one: a building's mesh can take
// milliseconds to read.
inline void ReadShapes() {
    std::vector<std::string> wanted;
    {std::lock_guard<std::mutex> lock(shapeMutex);for(const auto& kind:wantedShapes){if(wanted.size()>=2)break;wanted.push_back(kind);}}
    for(const auto& kind:wanted) {
        const auto began=std::chrono::steady_clock::now();
        std::string why;std::uint64_t nativeUs=0,parseUs=0;
        auto shape=LoadShape(kind,why,&nativeUs,&parseUs);
        const double ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-began).count();
        if(!why.empty() && missingLogged<24){++missingLogged;VrvLog("Combat visuals: %s carries no holes on its walls: %s",kind.c_str(),why.c_str());}
        else if(shape && shape->deployed && unfoldLogged<24){++unfoldLogged;VrvLog("Combat visuals: %s unfolds; its holes follow the deployed pose (%d nodes moved, %zu triangles)",
            kind.c_str(),shape->deployed->posed,shape->deployed->triangles.size());}
        std::lock_guard<std::mutex> lock(shapeMutex);
        shapeTelemetry.readShapesNativeUs+=nativeUs;
        shapeTelemetry.readShapesParseUs+=parseUs;
        wantedShapes.erase(kind);shapeMs+=ms;
        if(shape)++shapesRead;else ++shapesMissing;
        if(shape && (shape->pads || (shape->deployed && shape->deployed->pads)))padGroundsDirty=true;
        shapes[kind]=std::move(shape);
        if(ms>3)break;
    }
}
inline void RebuildPadGroundsLocked() {
    padGrounds.clear();
    for(const auto& body:grounds) {
        const auto known=shapes.find(body.second);
        if(known==shapes.end() || !known->second)continue;
        if(known->second->pads || (known->second->deployed && known->second->deployed->pads))
            padGrounds.emplace_back(body.first,known->second);
    }
    padGroundsDirty=false;
}
// P1-A07: Event-driven incremental membership with bounded periodic
// reconciliation (covers morphing, deployment, class/ODF identity changes,
// handle reuse, save/load, and world reset without scanning every handle twice
// a second or allocating temporary vectors on unchanged worlds).
inline void ListBodies() {
    const bool forceFull=bodiesNeedFullSync;
    const int turn=bodiesTurn++;
    if(!forceFull && (turn%40)!=0) {
        if(padGroundsDirty) {
            std::lock_guard<std::mutex> lock(shapeMutex);
            if(padGroundsDirty)RebuildPadGroundsLocked();
        }
        return;
    }
    static std::vector<Handle> all;
    vrv::worldindex::CopyHandles(all,[](size_t &c,Handle *p){return GetAllGameObjectHandles(c,p);});
    const size_t count=all.size()<=4096?all.size():0;
    if(forceFull) {
        std::vector<std::pair<Handle,std::string>> found,standing;
        std::vector<Handle> people;
        std::unordered_map<Handle,BodyMembership> nextMap;
        found.reserve(64);standing.reserve(64);people.reserve(32);nextMap.reserve(count/2+16);
        for(size_t i=0;i<count && i<all.size();++i) {
            const Handle h=all[i];if(!h || !IsAround(h))continue;
            if(IsPerson(h)){CacheIdentity(h);nextMap.emplace(h,BodyMembership{BodyRole::Pilot,people.size()});people.push_back(h);continue;}
            const bool craft=IsCraftButNotPerson(h)!=0;if(!craft && !IsBuilding(h))continue;
            if(craft)CacheIdentity(h);
            std::string kind=Kind(h);if(kind.empty())continue;
            if(craft){nextMap.emplace(h,BodyMembership{BodyRole::Craft,found.size()});found.emplace_back(h,std::move(kind));}
            else{nextMap.emplace(h,BodyMembership{BodyRole::Building,standing.size()});standing.emplace_back(h,std::move(kind));}
        }
        std::lock_guard<std::mutex> lock(shapeMutex);
        ++shapeTelemetry.listBodiesFullScans;
        for(const auto& body:found)if(!shapes.count(body.second))wantedShapes.insert(body.second);
        for(const auto& body:standing)if(!shapes.count(body.second))wantedShapes.insert(body.second);
        bodies=std::move(found);grounds=std::move(standing);pilots=std::move(people);
        bodyMembership=std::move(nextMap);
        bodiesNeedFullSync=false;
        RebuildPadGroundsLocked();
        return;
    }
    // Bounded periodic reconciliation (every 2 s): prune stale/removed handles and
    // catch any morphed/ODF-changed or missed handles in place.
    {
        std::lock_guard<std::mutex> lock(shapeMutex);
        ++shapeTelemetry.listBodiesReconciles;
        for(size_t i=0;i<bodies.size();) {
            const Handle h=bodies[i].first;
            if(!IsAround(h) || !IsCraftButNotPerson(h)){holderShapes.erase(h);UntrackObjectLocked(h);continue;}
            const std::string kind=Kind(h);
            if(kind.empty()){holderShapes.erase(h);UntrackObjectLocked(h);continue;}
            if(kind!=bodies[i].second) {
                bodies[i].second=kind;holderShapes.erase(h);
                if(!shapes.count(kind))wantedShapes.insert(kind);
            }
            ++i;
        }
        for(size_t i=0;i<grounds.size();) {
            const Handle h=grounds[i].first;
            if(!IsAround(h) || !IsBuilding(h)){holderShapes.erase(h);UntrackObjectLocked(h);continue;}
            const std::string kind=Kind(h);
            if(kind.empty()){holderShapes.erase(h);UntrackObjectLocked(h);continue;}
            if(kind!=grounds[i].second) {
                grounds[i].second=kind;holderShapes.erase(h);padGroundsDirty=true;
                if(!shapes.count(kind))wantedShapes.insert(kind);
            }
            ++i;
        }
        for(size_t i=0;i<pilots.size();) {
            const Handle h=pilots[i];
            if(!IsAround(h) || !IsPerson(h)){UntrackObjectLocked(h);continue;}
            ++i;
        }
    }
    for(size_t i=0;i<count && i<all.size();++i) {
        const Handle h=all[i];
        if(!h)continue;
        bool known=false;
        {std::lock_guard<std::mutex> lock(shapeMutex);known=bodyMembership.count(h)!=0;}
        if(!known)TrackObject(static_cast<int>(h));
    }
    std::lock_guard<std::mutex> lock(shapeMutex);
    if(padGroundsDirty)RebuildPadGroundsLocked();
}
// The sprite table's own loader (0x2c2310, cdecl: 0, 0, name, 0x5b, 1, 0;
// sprite.stb's sheets go through it) finds a texture in the engine's cache
// by name or reads <name>.dds; the object is usable while +0x90 is set.
// Render-thread cache is thread_local, keyed by RenderLifecycleEpoch() (bumped
// on mission start/end, hook removal, and DXGI swap-chain/device/occlusion
// resets), and validates +0x90 via frameRegions before dereferencing (P1-04).
inline int AtlasSlot(const char* name) {
    if(!name || !std::strcmp(name,"vrv_holes.tga"))return 0;
    if(!std::strcmp(name,"vrv_mhole1.tga"))return 1;
    if(!std::strcmp(name,"vrv_mhole2.tga"))return 2;
    if(!std::strcmp(name,"vrv_decals.tga"))return 3;
    return -1;
}
inline int AtlasTextureDirect(const char* name="vrv_holes.tga") {
    if(!image)return 0;
    const auto load=reinterpret_cast<void*(__cdecl*)(int,int,const char*,int,int,int)>(image+0x2c2310);
    const auto* texture=static_cast<const unsigned char*>(load(0,0,name,0x5b,1,0));
    if(!texture || !messages::Readable(texture+0x90,4) || !*reinterpret_cast<const int*>(texture+0x90))return 0;
    return static_cast<int>(reinterpret_cast<std::uintptr_t>(texture));
}
inline int AtlasTextureFrame(meshpose::ReadableRegions& regions,const char* name="vrv_holes.tga") {
    if(!image)return 0;
    struct LocalAtlasCache {
        unsigned long long epoch=0;
        unsigned char* img=nullptr;
        const unsigned char* slots[4]={};
    };
    static thread_local LocalAtlasCache cache;
    const auto epoch=vrv::perf::RenderLifecycleEpoch();
    if(cache.epoch!=epoch || cache.img!=image) {
        cache={epoch,image,{}};
    }
    const int slot=AtlasSlot(name);
    if(slot>=0 && cache.slots[slot]) {
        const auto* cached=cache.slots[slot];
        if(regions(cached+0x90,4) && *reinterpret_cast<const int*>(cached+0x90))
            return static_cast<int>(reinterpret_cast<std::uintptr_t>(cached));
        cache.slots[slot]=nullptr;
    }
    const auto load=reinterpret_cast<void*(__cdecl*)(int,int,const char*,int,int,int)>(image+0x2c2310);
    const auto* texture=static_cast<const unsigned char*>(load(0,0,name,0x5b,1,0));
    if(!texture || !regions(texture+0x90,4) || !*reinterpret_cast<const int*>(texture+0x90))return 0;
    if(slot>=0)cache.slots[slot]=texture;
    return static_cast<int>(reinterpret_cast<std::uintptr_t>(texture));
}
inline int AtlasTexture(const char* name="vrv_holes.tga") {
    return AtlasTextureDirect(name);
}
// Read once a mission here, outside the frame; Draw then finds it in the
// cache by name every frame, so it always holds the engine's current object.
inline void LoadAtlas() {
    if(atlasState || !image)return;
    atlasState=-1;
    if(!DoesFileExist("vrv_holes.dds")){VrvLog("Combat visuals: no hole atlas vrv_holes.dds, holes stay flat");return;}
    const int texture=AtlasTexture();if(texture)atlasState=1;
    VrvLog(texture?"Combat visuals: hole atlas vrv_holes.dds loaded":"Combat visuals: hole atlas vrv_holes.dds did not load, holes stay flat");
}
inline void LoadMetal() {
    if(metalState || !image)return;
    metalState=-1;
    if(!DoesFileExist("vrv_mhole1.dds") || !DoesFileExist("vrv_mhole2.dds")){VrvLog("Combat visuals: no metal hole atlases vrv_mhole1/2.dds, hulls and buildings keep the plain holes");return;}
    const int one=AtlasTexture("vrv_mhole1.tga"),two=AtlasTexture("vrv_mhole2.tga");if(one && two)metalState=1;
    VrvLog(metalState>0?"Combat visuals: metal hole atlases vrv_mhole1/2.dds loaded":"Combat visuals: metal hole atlases vrv_mhole1/2.dds did not load, hulls and buildings keep the plain holes");
}
inline void LoadDecals() {
    if(decalState || !image)return;
    decalState=-1;
    if(!DoesFileExist("vrv_decals.dds")){VrvLog("Combat visuals: no decal atlas vrv_decals.dds, no scorch marks or blood");return;}
    if(AtlasTexture("vrv_decals.tga"))decalState=1;
    VrvLog(decalState>0?"Combat visuals: decal atlas vrv_decals.dds loaded":"Combat visuals: decal atlas vrv_decals.dds did not load, no scorch marks or blood");
}
// T-833: craft and the races' buildings wear metal holes, props and the
// terrain the plain ones (CombatVisuals.h MetalObject).
inline bool MetalHolder(Handle h) {
    if(!h || !IsAround(h))return false;
    char goClass[64]="",cfg[64]="";GetObjInfo(h,Get_GOClass,goClass);GetObjInfo(h,Get_CFG,cfg);
    return MetalObject(IsCraftButNotPerson(h),IsBuilding(h),GetTeamNum(h),goClass,cfg);
}
// Bind every installed name the engine has registered so far. Whatever the
// finder did not resolve stays pending and is retried while the mission runs.
inline unsigned BindImpactClasses(bool all) {
    if(!image)return 0;
    const auto finder=reinterpret_cast<void*(__fastcall*)(const char*)>(image+0x238a36);
    std::lock_guard<std::mutex> lock(stateMutex);
    std::vector<std::string> names;
    if(all) names=state.impactNames;
    else for(const auto& name:pendingImpactNames) names.push_back(name);
    unsigned added=0;
    for(const auto& name:names) {
        const auto* kind=finder(name.c_str());
        if(!kind) { if(!all)continue; pendingImpactNames.insert(name); continue; }
        const auto at=state.blasts.find(name);
        impactClasses[kind]=at==state.blasts.end()?Blast{}:at->second;
        pendingImpactNames.erase(name);
        ++added;
    }
    return added;
}
inline void Turn() {
    if(!started || GetCurWorld()!=0)return;
    static int hasHealVars=-1;
    if(hasHealVars<0)hasHealVars=DoesFileExist("vrv_heal_vars.cfg")?1:0;
    const bool expRagdoll=!IsNetworkOn() && hasHealVars==1 && IFace_GetInteger("vrv.exp.ragdoll")==1;
    // Experimental batched dirty-bounds recompute (off by default, vrv.exp.markbatch).
    // Test builds may also force it with VRV_MARK_BATCH=1 for live A/B probes.
    bool expMarkBatch=hasHealVars==1 && IFace_GetInteger("vrv.exp.markbatch")==1;
#ifdef VRV_TEST_HOOKS
    if(!expMarkBatch) {
        static const bool fromEnv=[](){
            char text[8]="";size_t size=0;
            return getenv_s(&size,text,sizeof(text),"VRV_MARK_BATCH")==0 && text[0]=='1';
        }();
        expMarkBatch=fromEnv;
    }
#endif
    ragdoll::Turn({state.settings.pilotRagdoll || expRagdoll,state.settings.walkerRagdoll || expRagdoll,state.settings.pilotKick,state.settings.walkerKick}, LoadRagdollSkin);
    if(state.settings.holes){LoadAtlas();if(state.settings.metal)LoadMetal();if(state.settings.scorch || state.settings.blood || state.settings.bloodDrops)LoadDecals();}
    ListBodies();ReadShapes();
    mortarladder::Turn();
    // Once a second while any class is unresolved: a pack loaded mid-mission
    // then gets its impacts captured (Hadean Particle Gun and the like).
    if(!pendingImpactNames.empty() && ++impactBindTurn>=5) { impactBindTurn=0; BindImpactClasses(false); }
    const bool prof=TelemetryEnabled();
    const auto turnWait0=prof?NowUs():0ULL;
    std::lock_guard<std::mutex> lock(stateMutex);
    if(prof)NoteProducerLockWait(NowUs()-turnWait0);
    const bool wasMarkBatch=state.marks.DeferredBounds();
    state.marks.SetDeferredBounds(expMarkBatch);
    if(wasMarkBatch!=expMarkBatch)VrvLog("Combat visuals: batched dirty-bounds %s (experimental, vrv.exp.markbatch)",expMarkBatch?"on":"off");
    const double now=GetTime();
    state.numbers.Turn(now,state.settings,[](int h,long& hp){if(!IsAround(h))return false;hp=GetCurHealth(h);return true;});
    state.alliedBlood.Resolve(now,true,[](int h,long& hp,bool& alive){if(!IsAround(h)){alive=false;return false;}hp=GetCurHealth(h);alive=IsAlive(h);return true;},[](const Mark& m){FinalizeHitBlood(m);},state.settings.bloodCooldown);
    ScanMedics(now);
    state.marks.Expire(now,state.settings.decalLife);
    DropHealed();
}
inline void End() {
    ragdoll::Reset();
    if(started) mortarladder::End();
    // Strict lock order: drawSubmitMutex -> stateMutex -> shapeMutex.
    // Guarantees no Draw() is inside post-unlock native submission or counter
    // updates while End() logs totals, resets state, or clears texture epochs.
    std::lock_guard<std::mutex> submitLock(drawSubmitMutex);
    std::lock_guard<std::mutex> lock(stateMutex);
    vrv::perf::BumpRenderLifecycleEpoch();
    if(started)VrvLog("Combat visuals: capture budget: %llu accepted, %llu dense repeats and %llu excess burst events skipped before tracing",captureBudget.accepted,captureBudget.repeated,captureBudget.limited);
    captureBudget.Clear();
    if(started)VrvLog("Combat visuals: impact skin cache: %llu surfaces built, %llu reused; %zu entries, %zu bytes",skinSurfaces.builds,skinSurfaces.hits,skinSurfaces.Size(),skinSurfaces.Bytes());
    skinSurfaces.Clear();
    if(started)VrvLog("Combat visuals: %u surface impacts captured, %u mark and %u number submissions, %u rejected batches; "
        "%u frames drawn (%u with the hole atlas), %.2f ms per frame, slowest %.1f ms; %u holes of %u repaired objects cleared",captured,drawn,drawnNumbers,failedBatches,
        drawFrames,atlasFrames,drawFrames?drawMs/drawFrames:0.0,drawMaxMs,healedMarks,healedObjects);
    if(started)VrvLog("Combat visuals: metal holes: %u on craft and buildings, %u mark draws, %u frames with the metal atlases, blend %d",
        metalCaptured,metalShown,metalFrames,state.settings.metalBlend);
    if(started)VrvLog("Combat visuals: animated skins (T-852): %u holes following bones, %u draws without a bone pose; skin poses %s",
        skinHoles,skinUnposed,liveSkin?"read":"unavailable");
    if(started)VrvLog("Combat visuals: ground decals: %u scorch marks, %u mortar cracks, %u pilots' blood; %u decal draws, %u frames with the decal atlas",
        scorchMarks,stompMarks,bloodMarks,decalShown,decalFrames);
    if(started)VrvLog("Combat visuals: %u offscreen ground decals skipped before geometry submission",clippedDecals);
    if(started)VrvLog("Combat visuals: terrain geometry cache: %llu built, %llu reused, %llu uncached; %zu slots, %zu geometry bytes",
        groundGeometry.builds,groundGeometry.hits,groundGeometry.bypassed,groundGeometry.Size(),groundGeometry.Bytes());
#ifdef VRV_TEST_HOOKS
    {
        const auto& g = TestPoolSnapshot();
        if (started) VrvLog("BATCHPOOL TEST: budget=%llu retained=%llu total=%llu peakRetained=%llu peakTotal=%llu peakSlot=%llu peakBusy=%llu peakRetainedSlots=%llu acquire=%llu failures=%llu release=%llu allocations=%llu reallocations=%llu copiedBytes=%llu evictions=%llu budgetEvictions=%llu idleAgeEvictions=%llu workloadShrinks=%llu oversizeReleases=%llu",
            static_cast<unsigned long long>(g.budget.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(g.retained.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(g.total.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(g.peakRetained.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(g.peakTotal.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(g.peakSlotCapacityBytes.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(g.peakBusySlots.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(g.peakRetainedSlots.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(g.acquireCalls.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(g.acquireFailures.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(g.releaseCalls.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(g.allocations.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(g.reallocations.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(g.copiedBytes.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(g.evictions.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(g.budgetEvictions.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(g.idleAgeEvictions.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(g.workloadShrinks.load(std::memory_order_relaxed)),
            static_cast<unsigned long long>(g.oversizeReleases.load(std::memory_order_relaxed)));
    }
#endif
    if(started)VrvLog("Combat visuals profile (ms): mutexWait=%.2f mutexHold=%.2f (acq=%llu cont=%llu drawTid=%lu prodTid=%lu prodWait=%.2f prodCont=%llu) texBind=%.2f attached=%.2f ground=%.2f skin=%.2f geomEmit=%.2f nativeSubmit=%.2f",
        drawTelemetry.mutexWaitUs/1000.0,drawTelemetry.mutexHoldUs/1000.0,
        static_cast<unsigned long long>(drawTelemetry.mutexAcquires),static_cast<unsigned long long>(drawTelemetry.mutexContended),
        drawTelemetry.drawThreadId,drawTelemetry.producerThreadId,
        drawTelemetry.producerWaitUs/1000.0,static_cast<unsigned long long>(drawTelemetry.producerContended),
        drawTelemetry.textureBindUs/1000.0,drawTelemetry.attachedTraverseUs/1000.0,drawTelemetry.groundTraverseUs/1000.0,
        drawTelemetry.skinPoseUs/1000.0,drawTelemetry.geomEmitUs/1000.0,drawTelemetry.nativeSubmitUs/1000.0);
    if(started)VrvLog("Combat visuals counts: attVisited=%llu gndVisited=%llu parents(look=%llu vis=%llu rej=%llu skip=%llu) cull(prof=%llu fade=%llu rng=%llu frust=%llu regRej=%llu cellRej=%llu cohHits=%llu) skin(poses=%llu pts=%llu) bounds(recomp=%llu vis=%llu) deferred=%s",
        static_cast<unsigned long long>(drawTelemetry.attachedMarksVisited),static_cast<unsigned long long>(drawTelemetry.groundMarksVisited),
        static_cast<unsigned long long>(drawTelemetry.parentLookups),static_cast<unsigned long long>(drawTelemetry.parentVisible),
        static_cast<unsigned long long>(drawTelemetry.parentRejected),static_cast<unsigned long long>(drawTelemetry.parentMarksSkipped),
        static_cast<unsigned long long>(drawTelemetry.profileRejected),static_cast<unsigned long long>(drawTelemetry.fadeRejected),
        static_cast<unsigned long long>(drawTelemetry.rangeRejected),static_cast<unsigned long long>(drawTelemetry.frustumRejected),
        static_cast<unsigned long long>(state.marks.RegionRejects()),static_cast<unsigned long long>(state.marks.CellRejects()),
        static_cast<unsigned long long>(state.marks.CoherenceHits()),
        static_cast<unsigned long long>(drawTelemetry.skinPosesRead),static_cast<unsigned long long>(drawTelemetry.skinPointsEval),
        static_cast<unsigned long long>(state.marks.BoundsRecomputes()),static_cast<unsigned long long>(state.marks.BoundsVisitedMarks()),state.marks.DeferredBounds()?"on":"off");
    ShapeTelemetry shapeSnap{};
    {
        std::lock_guard<std::mutex> shapeLock(shapeMutex);
        shapeSnap=shapeTelemetry;
        shapeTelemetry.Reset();
        if(started)VrvLog("Combat visuals submit: draws=%llu quads=%llu verts=%llu bytes=%llu fail(room=%llu vb=%llu ib=%llu item=%llu large=%llu fbChunks=%llu) discovery(full=%llu incAdd=%llu incRem=%llu rec=%llu shapeNative=%.1fms shapeParse=%.1fms medics=%llu spReuse=%llu)",
            static_cast<unsigned long long>(marker::submitStats.drawCalls),static_cast<unsigned long long>(marker::submitStats.quadsSubmitted),
            static_cast<unsigned long long>(marker::submitStats.verticesSubmitted),static_cast<unsigned long long>(marker::submitStats.bytesCopied),
            static_cast<unsigned long long>(marker::submitStats.roomFailures),static_cast<unsigned long long>(marker::submitStats.vbAllocFailures),
            static_cast<unsigned long long>(marker::submitStats.ibAllocFailures),static_cast<unsigned long long>(marker::submitStats.itemAllocFailures),
            static_cast<unsigned long long>(marker::submitStats.largeSubmitFailures),static_cast<unsigned long long>(marker::submitStats.fallbackChunks),
            static_cast<unsigned long long>(shapeSnap.listBodiesFullScans),static_cast<unsigned long long>(shapeSnap.listBodiesIncAdds),
            static_cast<unsigned long long>(shapeSnap.listBodiesIncRemovals),static_cast<unsigned long long>(shapeSnap.listBodiesReconciles),
            shapeSnap.readShapesNativeUs/1000.0,shapeSnap.readShapesParseUs/1000.0,
            static_cast<unsigned long long>(drawTelemetry.medicScans),static_cast<unsigned long long>(drawTelemetry.medicSpatialReuses));
        if(started)VrvLog("Combat visuals: drawn surfaces of %u models read, %u without one, %.1f ms; %u holes on craft hulls, %u on drawn walls, "
            "%u blasts with no drawn wall behind the collision, %u before the model was read",shapesRead,shapesMissing,shapeMs,craftHoles,wallHoles,wallMisses,unreadHoles);
        if(started)VrvLog("Combat visuals: %u holes on building pads; refused %u over an edge or a moving part, %u on objects without a still drawn surface; "
            "%u holes not drawn at the eye or on the cockpit's own hull",padHoles,edgeMisses,surfaceMisses,eyeCuts);
        std::vector<std::pair<unsigned,std::string>> order;
        for(const auto& kind:kindTally) {
            const auto& t=kind.second;order.emplace_back(t.walls+t.pads+t.edges+t.noWall+t.noSurface+t.unread+t.hidden,kind.first);
        }
        std::sort(order.begin(),order.end(),[](const auto& a,const auto& b){return a.first>b.first;});
        for(size_t i=0;started && i<order.size() && i<16;++i) {
            const auto& t=kindTally[order[i].second];
            VrvLog("Combat visuals: %s: %u blasts on its collision, %u holes on walls, %u on its pad; refused %u over an edge, %u with no drawn wall behind, "
                "%u with no still drawn surface, %u before the model was read, %u while the player did not see it",
                order[i].second.c_str(),order[i].first,t.walls,t.pads,t.edges,t.noWall,t.noSurface,t.unread,t.hidden);
        }
        kindTally.clear();missingLogged=unfoldLogged=0;
        shapes.clear();wantedShapes.clear();bodies.clear();grounds.clear();padGrounds.clear();holderShapes.clear();bodyMembership.clear();padGroundsDirty=true;bodiesNeedFullSync=true;pilots.clear();bodiesTurn=0;
        shapesRead=shapesMissing=craftHoles=wallHoles=wallMisses=unreadHoles=0;shapeMs=0;
        padHoles=edgeMisses=surfaceMisses=eyeCuts=0;
    }
    cachedIdentities.clear();odfRaces.clear();
    healedMarks=healedObjects=0;holders.clear();holderTurn=0;
    drawFrames=0;drawMs=drawMaxMs=0;slowDrawAt=-1;atlasState=0;atlasFrames=0;
    metalState=0;metalFrames=metalCaptured=metalShown=0;skinHoles=skinUnposed=0;
    {std::lock_guard<std::mutex> skinLock(skinLogMutex);skinLoggedShapes.clear();}
    decalState=0;scorchMarks=stompMarks=bloodMarks=decalShown=decalFrames=clippedDecals=0;bloodSeen.clear();
    started=false;state.marks.Clear();state.marks.ResetStats();state.numbers.Clear();state.alliedBlood.Clear();impactClasses.clear();pendingImpactNames.clear();impactBindTurn=0;medics.clear();mendable.clear();medicsAt=-1;
    groundGeometry.Clear();
    drawTelemetry.Reset();
    marker::submitStats.Reset();
}
inline void Begin() {
    if(GetCurWorld()!=0)return;
    End();ReadProfile();
    mortarladder::Begin();
    pendingImpactNames.clear();impactBindTurn=0;
    BindImpactClasses(true);
    {std::lock_guard<std::mutex> lock(stateMutex);
    unsigned strong=0,mortars=0;for(const auto& kind:impactClasses){strong+=kind.second.damage>0;mortars+=kind.second.mortar;}
    VrvLog("Combat visuals: %u impact classes with a strength from the ODFs, %u of mortars; scorch %s, blood %s",strong,mortars,
        state.settings.scorch?"on":"off",state.settings.blood?"on":"off");}
    captured=drawn=drawnNumbers=failedBatches=impactSequence=measured=0;started=true;
    VrvLog("Combat visuals: holes %s, %.0fs life / %.0fs fade, %d stored / %d drawn; %zu impact classes; numbers %s",
        state.settings.holes?"on":"off",state.settings.holeLife,state.settings.holeFade,state.settings.holeLimit,state.settings.holeDraw,
        impactClasses.size(),state.settings.numbers?"on":"off");
}
// A round explodes on a craft's collision sphere (a sphere for ordnance: GBD
// ODF.md, boxCollide is false for craft), in the air before the drawn hull,
// and the scene trace never meets craft (T-830, measured: blasts 5.2 m from
// an ivtank's centre). The hole goes where the round's flight meets the drawn
// hull of the craft around the blast; a round that only clipped the sphere,
// on the line from the blast to the model's middle. The nearest such point to
// the blast wins. Caller: a blast in the air, not on the ground or a roof.
inline bool CraftSurface(Point blast,Point travel,bool flight,float rim,Mark& mark,Handle& holder) {
    std::lock_guard<std::mutex> lock(shapeMutex);
    float best=1e30f,scale=1;bool found=false;
    for(const auto& body:bodies) {
        const Handle h=body.first;
        const Point gap=Add(blast,Scale(From(GetPosition(h)),-1));const float apart=Dot(gap,gap);
        if(apart>40*40)continue;
        const auto known=shapes.find(body.second);
        if(known==shapes.end()){wantedShapes.insert(body.second);continue;}
        if(!known->second || !IsAround(h))continue;
        // A skin is posed only near enough to be hit (a bent limb may reach
        // past its rest box).
        if(known->second->skin){const float bent=known->second->radius*2+4;if(apart>bent*bent || !HoleSurface(h))continue;}
        Matrix pose;GetPosition(h,pose);
        const auto shape=DrawnSurface(known->second,h);if(!shape)continue;
        const float reach=shape->radius+2;
        if(apart>reach*reach || !HoleSurface(h))continue;
        const Point local=Local(blast,pose),heading=flight?Local(travel,pose,true):Scale(local,-1);
        const float from[3]={local.x,local.y,local.z},along[3]={heading.x,heading.y,heading.z};
        float point[3];meshsurface::Hit hit;
        if(!meshsurface::Meet(*shape,from,along,2,2*shape->radius+2,true,hit,point))continue;
        // T-831: the hole's width must lie on the still hull, not over its edge;
        // a curved small hull holds a smaller one.
        const float fit=meshsurface::Fit(*shape,point,hit.normal,rim,kHOLD_DEPTH);if(!fit){++edgeMisses;continue;}
        const Point surface{point[0],point[1],point[2]},normal{hit.normal[0],hit.normal[1],hit.normal[2]};
        const Point off=Add(surface,Scale(local,-1));const float away=Dot(off,off);
        if(away>=best)continue;
        best=away;found=true;holder=h;scale=fit;
        mark.localNormal=normal;mark.localPoint=Add(surface,Scale(normal,.025f));
        mark.point=World(mark.localPoint,pose);mark.normal=World(normal,pose,true);
        mark.parent=static_cast<unsigned>(h)&0xfffff;
        SkinBinding(mark,*shape,hit);
    }
    if(found){++craftHoles;mark.radius*=scale;}
    return found;
}
// A round on the ground under a building's drawn pad (T-831): the scene trace
// meets the terrain below the pad, and a hole there is drawn under it. The
// hole goes on the pad straight above, on the building.
inline bool PadSurface(Point ground,float rim,Mark& mark,Handle& holder,float span,float offset,bool countTally) {
    std::lock_guard<std::mutex> lock(shapeMutex);
    if(padGroundsDirty)RebuildPadGroundsLocked();
    for(const auto& body:padGrounds) {
        const Handle h=body.first;
        if(!body.second || !IsAround(h))continue;
        const meshsurface::Shape* shape=PadShape(*body.second,h);if(!shape || !shape->pads)continue;
        const Point gap=Add(ground,Scale(From(GetPosition(h)),-1));
        if(gap.x*gap.x+gap.z*gap.z>(shape->radius+2)*(shape->radius+2) || !HoleSurface(h))continue;
        Matrix pose;GetPosition(h,pose);
        const Point local=Local(ground,pose);
        const float at[3]={local.x,local.y,local.z};float point[3];meshsurface::Hit hit;
        // A pad below the ground there is hidden by it: the hole stays on the ground.
        if(!meshsurface::Pad(*shape,at,span,hit,point) || point[1]<local.y-.05f)continue;
        const float fit=meshsurface::Fit(*shape,point,hit.normal,rim,kHOLD_DEPTH,true);if(!fit){if(countTally)++edgeMisses;continue;}
        mark.radius*=fit;
        const Point normal{hit.normal[0],hit.normal[1],hit.normal[2]};
        mark.localNormal=normal;mark.localPoint=Add(Point{point[0],point[1],point[2]},Scale(normal,offset));
        mark.point=World(mark.localPoint,pose);mark.normal=World(normal,pose,true);
        mark.parent=static_cast<unsigned>(h)&0xfffff;holder=h;if(countTally)++padHoles;return true;
    }
    return false;
}
// T-946: Counter-Strike 1.6 style hit splatter behind/under living mobile targets
// (combat craft, walkers, pilots). Static buildings and props never bleed.
inline Handle LivingHitTarget(Point blast,Handle holder,const unsigned char* owner,int targetMode=0) {
    const Handle attacker=ResolveAttackerHandle(owner);
    const auto living=[&](Handle h){
        return h && h!=attacker && IsAround(h) && IsAlive(h) &&
            BloodTargetMatch(IsCraftButNotPerson(h)!=0,IsPerson(h)!=0,IsBuilding(h)!=0,targetMode);
    };
    if(living(holder))return holder;
    Handle best=0;float bestDist2=25.f;
    std::lock_guard<std::mutex> lock(shapeMutex);
    for(const auto& body:bodies) {
        const Handle h=body.first;if(!living(h))continue;
        float r=3.5f;
        const auto known=shapes.find(body.second);
        if(known!=shapes.end() && known->second)r=(std::max)(2.5f,known->second->radius+1.f);
        const Point gap=Add(blast,Scale(From(GetPosition(h)),-1));
        const float d2=Dot(gap,gap);
        if(d2<=r*r && d2<bestDist2){bestDist2=d2;best=h;}
    }
    for(Handle h:pilots) {
        if(!living(h))continue;
        const Point gap=Add(blast,Scale(From(GetPosition(h)),-1));
        const float d2=Dot(gap,gap);
        if(d2<=4.f && d2<bestDist2){bestDist2=d2;best=h;}
    }
    return best;
}

struct NearbyBloodPad { std::shared_ptr<const meshsurface::Shape> shape; Matrix pose; };
inline void CollectNearbyPads(const BloodRay& ray,float maxD,std::vector<NearbyBloodPad>& out) {
    out.clear();
    std::lock_guard<std::mutex> lock(shapeMutex);
    if(padGroundsDirty)RebuildPadGroundsLocked();
    if(padGrounds.empty())return;
    const float latMargin=std::fabs(ray.lateral)*6.f;
    for(const auto& body:padGrounds) {
        const Handle h=body.first;
        if(!body.second || !IsAround(h))continue;
        const auto* shape=PadShape(*body.second,h);
        if(!shape || !shape->pads || !HoleSurface(h))continue;
        Matrix pose;GetPosition(h,pose);
        // Closest point on the ray's horizontal segment [0..maxD] to the pad centre.
        const float rx=pose.posit.x-ray.origin.x,rz=pose.posit.z-ray.origin.z;
        const float along=(std::clamp)(rx*ray.fx+rz*ray.fz,0.f,maxD);
        const float cx=rx-ray.fx*along,cz=rz-ray.fz*along;
        const float limit=shape->radius+latMargin+2.5f;
        if(cx*cx+cz*cz<=limit*limit)
            out.push_back({std::shared_ptr<const meshsurface::Shape>(body.second,shape),pose});
    }
}
inline bool SampleNearbyPadY(Point ground,const std::vector<NearbyBloodPad>& pads,float maxY,float& outY) {
    for(const auto& entry:pads) {
        const auto* shape=entry.shape.get();
        const Point gap=Add(ground,Scale(From(entry.pose.posit),-1));
        if(gap.x*gap.x+gap.z*gap.z>(shape->radius+2)*(shape->radius+2))continue;
        const Point local=Local(ground,entry.pose);
        const float at[3]={local.x,local.y,local.z};float point[3];meshsurface::Hit hit;
        if(!meshsurface::Pad(*shape,at,4.f,hit,point) || point[1]<local.y-.05f)continue;
        if(!meshsurface::Fit(*shape,point,hit.normal,.1f,kHOLD_DEPTH,true))continue;
        const Point world=World(Point{point[0],point[1],point[2]},entry.pose);
        if(!std::isfinite(world.y) || world.y>maxY)return false;
        outY=world.y;return true;
    }
    return false;
}
inline bool SampleBloodSurfaceY(float x,float z,float probeY,float maxY,int bloodOn,const std::vector<NearbyBloodPad>& pads,float& outY) {
    float terrainY=0;bool hasG=false;
    if(bloodOn!=2) {
        hasG=DirectTerrainHeight(x,z,terrainY);
        if(!hasG) {
            float ey=0;Vector up(0,1,0);
            if(TerrainGetHeightAndNormal(Vector(x,probeY,z),ey,up,false) && std::isfinite(ey)){terrainY=ey;hasG=true;}
        }
    }
    bool found=hasG;
    if(found)outY=terrainY;
    if(bloodOn!=1 && !pads.empty()) {
        const Point padQuery={x,hasG?terrainY:probeY,z};
        float padY=0;
        if(SampleNearbyPadY(padQuery,pads,maxY,padY)) {
            if(!found || padY>=terrainY-.05f){outY=padY;found=true;}
        }
    }
    return found;
}
inline bool TraceBloodRay(const BloodRay& ray,Point targetCenter,const Settings& s,Mark& blood) {
    const float maxDrop=(std::clamp)(ray.maxHeight,1.f,30.f);
    const float maxD=(std::min)(ray.maxReach,maxDrop/(std::max)(ray.tanAngle,.01f));
    std::vector<NearbyBloodPad> nearbyPads;
    if(s.bloodOn!=1)CollectNearbyPads(ray,maxD,nearbyPads);
    const auto sampleAt=[&](float d,float& x,float& z,float& surfY){
        const float lat=ray.lateral*(std::min)(d,6.f);
        x=ray.origin.x+ray.fx*d-ray.fz*lat;z=ray.origin.z+ray.fz*d+ray.fx*lat;
        return SampleBloodSurfaceY(x,z,targetCenter.y,ray.origin.y+1.5f,s.bloodOn,nearbyPads,surfY);
    };
    if(ray.angleDeg>=85.f || maxD<.4f) {
        float x=ray.origin.x,z=ray.origin.z,surfY=0;
        if(!sampleAt(0.f,x,z,surfY))return false;
        if(!PlaceBloodSurface({x,surfY,z},targetCenter.y,ray.origin.y+1.5f,0.f,blood,s.bloodOn))return false;
        const float dropped=ray.origin.y-blood.point.y;
        return std::isfinite(dropped) && dropped>=-1.5f && dropped<=maxDrop;
    }
    const float step=(std::max)(.4f,maxD/48.f);
    float prevD=0.f,prevDiff=0.f;bool hasPrev=false;
    for(int i=0;i<=52;++i) {
        const float d=(std::min)(i*step,maxD);
        const float rayY=ray.origin.y-d*ray.tanAngle;
        float x=0,z=0,surfY=0;
        if(sampleAt(d,x,z,surfY)) {
            const float diff=rayY-surfY;
            if(i==0 && diff<=0.f) {
                if(-diff>1.5f)return false;
                float sx=0,sz=0,sy=0;
                const float hitD=(std::min)(.25f,maxD);
                if(sampleAt(hitD,sx,sz,sy) && PlaceBloodSurface({sx,sy,sz},targetCenter.y,ray.origin.y+1.5f,0.f,blood,s.bloodOn)) {
                    const float dropped=ray.origin.y-blood.point.y;
                    if(std::isfinite(dropped) && dropped>=-1.5f && dropped<=maxDrop)return true;
                }
                return false;
            }
            if(hasPrev && prevDiff>0.f && diff<=0.f) {
                const float t=prevDiff/(prevDiff-diff);
                const float hitD=prevD+(d-prevD)*t;
                const float lat=ray.lateral*(std::min)(hitD,6.f);
                const float hx=ray.origin.x+ray.fx*hitD-ray.fz*lat,hz=ray.origin.z+ray.fz*hitD+ray.fx*lat;
                const float hy=ray.origin.y-hitD*ray.tanAngle;
                if(!PlaceBloodSurface({hx,hy,hz},targetCenter.y,ray.origin.y+1.5f,0.f,blood,s.bloodOn))return false;
                const float dropped=ray.origin.y-blood.point.y;
                return std::isfinite(dropped) && dropped>=-1.5f && dropped<=maxDrop;
            }
            prevD=d;prevDiff=diff;hasPrev=true;
        } else {
            hasPrev=false;
        }
        if(d>=maxD)break;
    }
    return false;
}
inline float VictimExitRadius(Handle victim) {
    if(IsPerson(victim))return .35f;
    const std::string kind=Kind(victim);
    if(!kind.empty()) {
        std::lock_guard<std::mutex> lock(shapeMutex);
        const auto known=shapes.find(kind);
        if(known!=shapes.end() && known->second && known->second->radius>0)
            return (std::clamp)(known->second->radius*.45f,.45f,2.2f);
    }
    return .8f;
}
inline void HitBlood(Point hitPos,Point shotDir,bool hasShotDir,Point hullNormal,bool hasHullNormal,const Blast& blast,Handle candidate,const unsigned char* owner,unsigned baseSeed,const Settings& settings) {
    if(!settings.holes || !settings.bloodDrops || decalState<=0)return;
    Handle victim=LivingHitTarget(hitPos,candidate,owner,settings.bloodTarget);
    if(!victim)return;
    const Handle attacker=ResolveAttackerHandle(owner);
    const bool allied=attacker!=0 && attacker!=victim && SameOrAlliedHandles(attacker,victim);
    const bool sessionFfOff=FriendlyFireOffForSession(IsNetworkOn(),GetVarItemInt("network.session.ivar32"));
    if(allied && sessionFfOff)return;
    const double now=GetTime();
    {
        std::lock_guard<std::mutex> lock(stateMutex);
        if((allied && state.alliedBlood.BlockedNow(victim,attacker,now)) ||
           state.alliedBlood.OnCooldown(victim,now,settings.bloodCooldown))return;
    }
    const bool directHit=(candidate!=0 && candidate==victim);
    const long hp=GetCurHealth(victim);
    const bool aliveNow=IsAlive(victim);
    const bool lethal=!aliveNow || hp<=0 || (blast.damage>0 && hp<=static_cast<long>(std::ceil(blast.damage)));
    if(!HitBloodAllowed(settings.bloodWhen,directHit,lethal))return;
    const Point targetCenter=From(GetPosition(victim));
    if(!hasShotDir) {
        shotDir=Add(targetCenter,Scale(hitPos,-1));
        shotDir.y=0;
        hasShotDir=Unit(shotDir);
    }
    BloodRay ray{};
    if(!BuildBloodRay(hitPos,targetCenter,shotDir,hasShotDir,baseSeed,VictimExitRadius(victim),settings,ray,hullNormal,hasHullNormal))return;
    Mark blood;
    blood.decal=kHIT_BLOOD_MARK;
    blood.profile=BloodProfile();
    blood.seed=baseSeed*1664525u+1013904223u+static_cast<unsigned>(victim);
    blood.radius=HitBloodBaseRadius(blood.seed,IsPerson(victim)!=0);
    if(!TraceBloodRay(ray,targetCenter,settings,blood))return;
    blood.born=now;
    AssignMarkTeamColor(blood,victim);
    std::lock_guard<std::mutex> lock(stateMutex);
    const float fallbackDamage=std::isfinite(blast.damage) && blast.damage>0.f?blast.damage:0.f;
    const auto outcome=state.alliedBlood.TryAcceptOrQueue(blood,victim,attacker,hp,aliveNow,now,allied,sessionFfOff,fallbackDamage,state.settings.bloodCooldown);
    if(outcome==AlliedBloodTracker::EmitNow)FinalizeHitBlood(blood);
}

// The original ExplosionClass::Build still owns construction and particles.
// Observe its public185 entry only; no replayed worlds or simulation changes.
inline void __cdecl Impact(const engine185::Registers* registers) {
    if(!started || !registers || GetCurWorld()!=0 || !thirdperson::sceneTrace)return;
    const auto kindAt=impactClasses.find(reinterpret_cast<const void*>(registers->ecx));if(kindAt==impactClasses.end())return;
    const Blast blast=kindAt->second;
    const Settings settings=Current();
    if(!settings.holes && !ragdoll::Enabled())return;
    // After the prologue: [ebp+4] return, [ebp+8] pose, [ebp+0xc] owner.
    meshpose::ReadableRegions impactRegions;
    const auto* args=reinterpret_cast<const unsigned*>(registers->ebp+4);
    if(!impactRegions(args,16))return;
    const auto* pose=reinterpret_cast<const float*>(args[1]);
    if(!impactRegions(pose,64) || !thirdperson::FinitePose(pose))return;
    const Point center{pose[12],pose[13],pose[14]};if(!Finite(center))return;
    ragdoll::OnBlast(Vector(center.x,center.y,center.z),blast.radius,blast.damage);
    if(!settings.holes)return;
    if(!captureBudget.Accept(center,blast.source,GetTime()))return;
    const auto* owner=reinterpret_cast<const unsigned char*>(args[2]);
    Point axes[7]={{0,1,0},{1,0,0},{-1,0,0},{0,0,1},{0,0,-1},{0,-1,0},{0,1,0}};
    bool flight=false;
    if(owner && impactRegions(owner,0x90)) {
        const auto* origin=reinterpret_cast<const float*>(owner+0x80);
        Point incoming{origin[0]-center.x,origin[1]-center.y,origin[2]-center.z};
        if(Unit(incoming)){axes[0]=incoming;flight=true;}
    }
    Mark mark;bool found=false;void* parent=nullptr;Handle holder=0;const char* how="nothing within 6 m";
    bool onCraft=false,onPad=false;
    // The hole's size, known before its place: how wide a surface must hold it.
    mark.seed=++impactSequence;mark.radius=.18f+static_cast<float>(mark.seed%11)*.007f;
    // T-842: plain or metal is known only with the holder: the wider of the two.
    const float rim=HoldReach(mark.radius,(std::max)(ProfileOf(settings,HoleProfile(blast,false)).size,ProfileOf(settings,HoleProfile(blast,true)).size));
    // On the ground or a building's roof (TerrainFindFloor reads a building's
    // collision there) the round met that, not a craft.
    const float floor=TerrainFindFloor(center.x,center.z);
    if(center.y-floor>.25f && CraftSurface(center,Scale(axes[0],-1),flight,rim,mark,holder)){found=true;onCraft=true;how="craft hull";}
    Point along{0,-1,0};
    if(!found)for(Point outward:axes) {
        const Point start=Add(center,Scale(outward,3));const Point ray=Scale(outward,-1);
        float distance=6;Point normal{};void* hit=nullptr;
        if(!thirdperson::Trace(start,ray,distance,normal,const_cast<unsigned char*>(owner),&hit) ||
            !std::isfinite(distance) || distance<0 || distance>6 || !Unit(normal))continue;
        const Point point=Add(start,Scale(ray,distance));
        const Point delta=Add(point,Scale(center,-1));if(Dot(delta,delta)>4)continue;
        mark.point=Add(point,Scale(normal,.025f));mark.normal=normal;parent=hit;found=true;along=ray;how="terrain";break;
    }
    bool keep=found;Handle who=holder;
    if(found && !parent && !holder && PadSurface(Add(mark.point,Scale(mark.normal,-.025f)),rim,mark,holder)){who=holder;onPad=true;how="building pad";}
    if(found && parent && !holder) {
        keep=false;how="collision of an object without holes";
        if(impactRegions(parent,0x2e4)) {
            const auto handle=*reinterpret_cast<const Handle*>(static_cast<const unsigned char*>(parent)+0x2e0);who=handle;
            const std::string kind=IsAround(handle)?Kind(handle):std::string();
            if(!HoleSurface(handle))Tally(kind,&KindTally::hidden);
            else {
                std::shared_ptr<const meshsurface::Shape> shape;bool known=false;
                {
                    std::lock_guard<std::mutex> lock(shapeMutex);
                    const auto at=shapes.find(kind);
                    if(at!=shapes.end()){known=true;shape=at->second;}else if(!kind.empty())wantedShapes.insert(kind);
                }
                Matrix body;GetPosition(handle,body);
                // T-843: a built extractor stands at its deploy's last frame.
                const auto shown=DrawnSurface(shape,handle);
                if(!known){++unreadHoles;how="model not read yet";Tally(kind,&KindTally::unread);}
                else if(shown) {
                    const meshsurface::Shape& surface=*shown;
                    // The collision mesh stands off the drawn walls (T-829): on
                    // along the flight to the wall the model shows, or none.
                    const Point at=Local(Add(mark.point,Scale(mark.normal,-.025f)),body),d=Local(along,body,true);
                    const float from[3]={at.x,at.y,at.z},dir[3]={d.x,d.y,d.z};float point[3];meshsurface::Hit hit;
                    const bool met=meshsurface::Meet(surface,from,dir,4,6,false,hit,point);
                    float fit=met?meshsurface::Fit(surface,point,hit.normal,rim,kHOLD_DEPTH):0;bool pad=false;
                    // T-831: a round falling on a building's pad meets its
                    // collision just above it, and a flat flight along the pad
                    // finds no wall: the hole goes on the pad under the blast
                    // (the same for a blast at a wall's foot whose hole would
                    // hang below the wall).
                    if(!fit && surface.pads && meshsurface::Pad(surface,from,1.5f,hit,point)) {
                        fit=meshsurface::Fit(surface,point,hit.normal,rim,kHOLD_DEPTH,true);pad=fit>0;
                    }
                    if(!fit) {
                        if(met){++edgeMisses;how="the hole would hang over the drawn wall's edge";Tally(kind,&KindTally::edges);}
                        else {++wallMisses;how="no drawn wall behind the collision";Tally(kind,&KindTally::noWall);}
                    } else {
                        mark.radius*=fit;
                        const Point normal{hit.normal[0],hit.normal[1],hit.normal[2]};
                        mark.localNormal=normal;mark.localPoint=Add(Point{point[0],point[1],point[2]},Scale(normal,.025f));
                        mark.point=World(mark.localPoint,body);mark.normal=World(normal,body,true);
                        SkinBinding(mark,surface,hit);
                        keep=true;
                        if(pad){++padHoles;onPad=true;how="building pad";Tally(kind,&KindTally::pads);}else{++wallHoles;how="drawn wall";Tally(kind,&KindTally::walls);}
                    }
                } else {
                    // No drawn surface known to stay put (no mesh read, or a
                    // model that unfolds into an unknown pose): the collision stands off the walls,
                    // a hole on it would hang in the air (T-831).
                    ++surfaceMisses;how="no still drawn surface";Tally(kind,&KindTally::noSurface);
                }
                if(keep){mark.parent=static_cast<unsigned>(handle)&0xfffff;holder=handle;}
            }
        }
    }
#ifdef VRV_TEST_HOOKS
    // T-828/T-830 probe: VRV_HOLE_TRACE=1 logs each blast and where its hole
    // went (test DLL only).
    {static int traced=0;char flag[8]="";size_t size=0;
    if(traced<400 && getenv_s(&size,flag,sizeof(flag),"VRV_HOLE_TRACE")==0 && flag[0]=='1') {
        ++traced;char kind[64]="-";if(who && (!IsAround(who) || !GetObjInfo(who,Get_CFG,kind)))strcpy_s(kind,"?");
        Handle by=0;char byKind[64]="-";float byAway=-1;
        if(messages::Readable(owner,0x2e4)){by=*reinterpret_cast<const Handle*>(owner+0x2e0);
            if(IsAround(by)){GetObjInfo(by,Get_CFG,byKind);const Vector p=GetPosition(by);byAway=std::hypot(p.x-center.x,p.z-center.z);}}
        float fromCentre=-1;if(who && IsAround(who)){const Point gap=Add(center,Scale(From(GetPosition(who)),-1));fromCentre=std::sqrt(Dot(gap,gap));}
        const Point gap=Add(mark.point,Scale(center,-1));
        VrvLog("TEST hole trace: blast %.1f %.1f %.1f, %.1f above the floor: %s%s, object %d %s %.1f m from its centre, hole %.2f m from the blast, local %.2f %.2f %.2f; "
            "owner %d %s %.1f m away",center.x,center.y,center.z,center.y-floor,how,keep?"":" (none)",who,kind,fromCentre,found?std::sqrt(Dot(gap,gap)):-1.f,
            mark.localPoint.x,mark.localPoint.y,mark.localPoint.z,by,byKind,byAway);
    }}
#endif
    HitBlood(onCraft && keep?mark.point:center,Scale(axes[0],-1),flight,onCraft && keep?mark.normal:Point{},onCraft && keep,blast,who,owner,mark.seed,settings);
    if(!keep)return; // An air burst cannot leave a hole hanging in empty space.
    mark.parentHandle=holder;
    mark.born=GetTime();
    mark.metal=holder && MetalHolder(holder);
    // T-842: the category's own settings; a kind it turned off is not kept.
    mark.profile=HoleProfile(blast,mark.metal);
    const bool holed=ProfileOf(settings,mark.metal && settings.metal?mark.profile:PlainOf(mark.profile)).on;
    // T-832: a blast on the ground or a building's pad scorches it, as wide as
    // the round is strong; a mortar's leaves its crack (GARGSTOMP).
    const auto& ground=ProfileOf(settings,GroundProfile(blast));
    Mark scorch;const bool scorched=settings.scorch && ground.on && decalState>0 && !onCraft && (onPad || !parent);
    if(scorched) {
        scorch=mark;scorch.metal=false;scorch.decal=BlastDecal(blast);scorch.profile=GroundProfile(blast);scorch.seed=mark.seed*2654435761u+7;
        scorch.radius=ScorchRadius(blast)*ground.size;
        scorch.point=Add(mark.point,Scale(mark.normal,-.025f));
        if(scorch.parent)scorch.localPoint=Add(mark.localPoint,Scale(mark.localNormal,-.025f));
        else {scorch.grid=scorch.radius>kDECAL_FLAT && DecalLifts(scorch.point,scorch.normal,scorch.radius,scorch.seed,GroundHeight,scorch.lift);FlattenDecalGrid(scorch);}
    }
    const bool open=holder && IsDeployed(holder);
    const bool prof=TelemetryEnabled();
    const auto impactWait0=prof?NowUs():0ULL;
    std::lock_guard<std::mutex> lock(stateMutex);
    if(prof)NoteProducerLockWait(NowUs()-impactWait0);
    // T-843: holes of the other pose (put on before it deployed or folded) go first.
    // T-852: a skin's holes follow its bones through any pose.
    const bool skin=mark.skinTriangle>=0;
    if(holder && !skin){const auto held=holders.find(mark.parent);
        if(held!=holders.end() && held->second.handle==holder && Refolded(held->second,open)){state.marks.DropParent(mark.parent);holders.erase(held);}}
    if(scorched && state.marks.PushSparse(scorch,state.settings.holeLimit)){if(scorch.decal==kSTOMP_MARK)++stompMarks;else ++scorchMarks;}
    if(holed && state.marks.PushSparse(mark,state.settings.holeLimit)) {
        ++captured;if(mark.metal)++metalCaptured;if(skin)++skinHoles;
        if(holder)Hold(holders[mark.parent],holder,GetCurHealth(holder),GetMaxHealth(holder),open,skin);
    }
}

inline bool Billboard(unsigned char* camera,Point point,Point& right,Point& up,float& cell,const Settings& s) {
    if(!camera)return false;
    // Cache camera Right/Up axes per view matrix so 4 native viewTransform calls
    // execute once per frame instead of once per floating HP number.
    static thread_local bool axisCached=false;
    static thread_local float cachedMat[12]={};
    static thread_local Point cachedRight{},cachedUp{};
    const auto* mat=reinterpret_cast<const float*>(camera+0x1a0);
    if(!axisCached || std::memcmp(cachedMat,mat,sizeof(cachedMat))) {
        using Transform=void(__thiscall*)(void*,Point*,const Point*);
        const auto transform=reinterpret_cast<Transform>(thirdperson::viewTransform);
        Point zero{},origin{},axes[3];transform(camera+0x1a0,&origin,&zero);
        const Point worldAxes[]={{1,0,0},{0,1,0},{0,0,1}};
        for(int n=0;n<3;++n){transform(camera+0x1a0,&axes[n],&worldAxes[n]);axes[n]=Add(axes[n],Scale(origin,-1));}
        Point r={axes[0].x,axes[1].x,axes[2].x},u={axes[0].y,axes[1].y,axes[2].y};
        if(!Unit(r) || !Unit(u))return false;
        std::memcpy(cachedMat,mat,sizeof(cachedMat));
        cachedRight=r;cachedUp=u;axisCached=true;
    }
    right=cachedRight;up=cachedUp;
    Point pixel{},above{};if(!thirdperson::ProjectWith(camera,point,pixel) || !thirdperson::ProjectWith(camera,Add(point,up),above))return false;
    const float pixels=std::hypot(above.x-pixel.x,above.y-pixel.y);
    if(!std::isfinite(pixels) || pixels<.01f)return false;
    cell=(std::clamp)(3*s.numberSize/pixels,.002f,20.f);return true;
}

// The view's focal length in pixels (what one metre spans one metre ahead),
// from two points 100 m ahead of the eye; 0 when it cannot be measured.
inline float Focal(unsigned char* view,Point eye) {
    using Transform=void(__thiscall*)(void*,Point*,const Point*);
    const auto transform=reinterpret_cast<Transform>(thirdperson::viewTransform);
    Point zero{},origin{},axes[3];transform(view+0x1a0,&origin,&zero);
    const Point worldAxes[]={{1,0,0},{0,1,0},{0,0,1}};
    for(int n=0;n<3;++n){transform(view+0x1a0,&axes[n],&worldAxes[n]);axes[n]=Add(axes[n],Scale(origin,-1));}
    Point up{axes[0].y,axes[1].y,axes[2].y},ahead{axes[0].z,axes[1].z,axes[2].z};
    if(!Unit(up) || !Unit(ahead))return 0;
    const Point p=Add(eye,Scale(ahead,100));Point a{},b{};
    if(!thirdperson::ProjectWith(view,p,a) || !thirdperson::ProjectWith(view,Add(p,up),b))return 0;
    const float pixels=std::hypot(b.x-a.x,b.y-a.y)*100;
    return std::isfinite(pixels) && pixels>0?pixels:0;
}

// P1-A03: Reusable epoch-stamped open-addressing parent frame cache (zero
// per-frame heap allocations; O(1) epoch invalidation; preserves SkinFrame buffers).
struct ParentFrame {
    std::uint64_t epoch=0;
    int handle=0;
    bool visible=false,rigidRead=false,skinRead=false,bodyRead=false;
    float bound=0,distance=0;
    Matrix body{};
    SkinFrame skin;
};
struct ParentFrameTable {
    static constexpr size_t kSize=256; // power of two
    std::array<ParentFrame,kSize> slots{};
    std::vector<ParentFrame> overflow;
    std::uint64_t epoch=1;
    void BeginFrame() {
        ++epoch;
        if(epoch==0){epoch=1;for(auto& s:slots)s.epoch=0;}
        overflow.clear();
    }
    ParentFrame& FindOrCreate(int handle,bool& isNew) {
        std::uint32_t h=static_cast<std::uint32_t>(handle);
        h^=h>>16;h*=0x85ebca6bu;h^=h>>13;
        const size_t mask=kSize-1;
        size_t pos=h&mask;
        for(size_t probe=0;probe<16;++probe) {
            auto& slot=slots[pos];
            if(slot.epoch!=epoch) {
                slot.epoch=epoch;slot.handle=handle;
                slot.visible=slot.rigidRead=slot.skinRead=slot.bodyRead=false;
                slot.bound=slot.distance=0.f;slot.skin.shape.reset();
                isNew=true;return slot;
            }
            if(slot.handle==handle){isNew=false;return slot;}
            pos=(pos+1)&mask;
        }
        for(auto& s:overflow)if(s.handle==handle){isNew=false;return s;}
        overflow.emplace_back();
        auto& slot=overflow.back();
        slot.epoch=epoch;slot.handle=handle;isNew=true;
        return slot;
    }
};

inline std::uint64_t ComputeDrawCoherenceKey(Point camera,float range,bool clipDecals,float maxLookScale,const DecalClip& clip) {
    std::uint64_t h=14695981039346656037ULL;
    const auto mix=[&](const void* data,size_t len){
        const auto* p=static_cast<const unsigned char*>(data);
        for(size_t i=0;i<len;++i){h^=p[i];h*=1099511628211ULL;}
    };
    mix(&camera,sizeof(camera));
    mix(&range,sizeof(range));
    const unsigned char flags=static_cast<unsigned char>((clipDecals?1:0)|(clip.valid?2:0));
    mix(&flags,1);
    mix(&maxLookScale,sizeof(maxLookScale));
    if(clipDecals && clip.valid)mix(clip.planes,sizeof(clip.planes));
    return h?h:1ULL;
}

inline void __cdecl Draw() {
    if(!image || !started || !marker::markerImage || !marker::cameraPosition || !thirdperson::viewTransform)return;
    // Strict lock order: drawSubmitMutex -> stateMutex -> shapeMutex.
    // drawSubmitMutex protects post-unlock native submission and draw counters
    // against End()/Begin()/Remove() without blocking simulation producers.
    std::unique_lock<std::mutex> submitLock(drawSubmitMutex);
    const bool prof=TelemetryEnabled();
    const auto waitBeganUs=prof?NowUs():0ULL;
    std::unique_lock<std::mutex> lock(stateMutex);
    const auto lockAcquiredUs=prof?NowUs():0ULL;
    if(prof) {
        ++drawTelemetry.mutexAcquires;
        const std::uint64_t waitUs=lockAcquiredUs-waitBeganUs;
        drawTelemetry.mutexWaitUs+=waitUs;
        if(waitUs>=50)++drawTelemetry.mutexContended;
        drawTelemetry.drawThreadId=GetCurrentThreadId();
    }
    if(!started || !HasDrawWork(state)){
        if(prof)drawTelemetry.mutexHoldUs+=NowUs()-lockAcquiredUs;
        return;
    }
    groundGeometry.BeginFrame();
    const auto began=std::chrono::steady_clock::now();
    const auto texBeganUs=prof?NowUs():0ULL;
    // Share one frame-scoped readable-region cache across the sprite table,
    // atlas texture validity checks, rigid hulls and skinned bone snapshots.
    meshpose::ReadableRegions frameRegions;
    const int sprites=*reinterpret_cast<const int*>(image+0xa8b2ecc);
    if(marker::whiteSprite<0)marker::whiteSprite=reinterpret_cast<int(__fastcall*)(const char*)>(marker::backend.findSprite)("square.1");
    if(marker::whiteSprite<0 || marker::whiteSprite>=sprites){
        if(prof)drawTelemetry.mutexHoldUs+=NowUs()-lockAcquiredUs;
        return;
    }
    const auto* sprite=image+0xa8b5ed0+marker::whiteSprite*48;if(!frameRegions(sprite,48)){
        if(prof)drawTelemetry.mutexHoldUs+=NowUs()-lockAcquiredUs;
        return;
    }
    Batch batch{*reinterpret_cast<const int*>(sprite),*reinterpret_cast<const unsigned*>(sprite+44),
        (*reinterpret_cast<const float*>(sprite+4)+*reinterpret_cast<const float*>(sprite+20))*.5f,
        (*reinterpret_cast<const float*>(sprite+12)+*reinterpret_cast<const float*>(sprite+28))*.5f};
    // The surface-coloured part of every hole (T-827), drawn before the plain one.
    Batch multiply{batch.texture,MultiplyFlags(batch.flags),batch.u,batch.v};
    // T-826: textured holes from VRV's atlas, the same two passes; without
    // it the flat holes above.
    const int atlas=atlasState>0?AtlasTextureFrame(frameRegions):0;
    Batch atlasMultiply{atlas,MultiplyFlags(batch.flags),0,0},atlasPlain{atlas,batch.flags,0,0};
    if(atlas)++atlasFrames;
    // T-833: metal holes, in the blend the player is trying; T-842: each
    // category's metal holes may have a blend of their own, one pass each.
    const auto& looks=state.settings;
    const int metalOne=metalState>0 && looks.metal?AtlasTextureFrame(frameRegions,"vrv_mhole1.tga"):0,metalTwo=metalOne?AtlasTextureFrame(frameRegions,"vrv_mhole2.tga"):0;
    const bool metal=metalOne && metalTwo;
    Batch metalMultiply{metalOne,MultiplyFlags(batch.flags),0,0},metalPlain{metalOne,batch.flags,0,0};
    Batch metalPasses[]={{metalOne,0,0,0},{metalOne,0,0,0},{metalOne,0,0,0},{metalOne,0,0,0}};
    static_assert(kMETAL_BLENDS-1==4,"one pass for each metal blend");
    for(int mode=1;mode<kMETAL_BLENDS;++mode){metalPasses[mode-1].texture=MetalAtlas(mode)==2?metalTwo:metalOne;metalPasses[mode-1].flags=MetalFlags(batch.flags,mode);}
    if(metal)++metalFrames;
    // T-832: ground decals, before the holes so a hole lies on its scorch.
    const int decals=decalState>0 && (looks.scorch || looks.blood || looks.bloodDrops)?AtlasTextureFrame(frameRegions,"vrv_decals.tga"):0;
    Batch decalPass{decals,batch.flags,0,0};
    if(decals)++decalFrames;
    if(prof)drawTelemetry.textureBindUs+=NowUs()-texBeganUs;
    Point camera{};marker::cameraPosition(camera);const double now=GetTime();
    const auto& s=state.settings;
    // P1-A06: Sync precomputed settings-revision invariants (O(1) when unchanged).
    static thread_local ResolvedDrawSettings resolved;
    resolved.Sync(s,state.settingsRevision,metal,decals!=0);
    unsigned visited=0,shown=0;
    // One readable check of the view camera per frame, not one per mark.
    auto* view=thirdperson::ViewCamera();
    const DecalClip decalClip=view?DecalClip(reinterpret_cast<const float*>(view+0x1a0),reinterpret_cast<const float*>(view+0x160)):DecalClip{};
    // Sample micro-stage clocks 1 in 16 frames only when telemetry is enabled.
    const bool sampleMicro=prof && ((drawFrames&15u)==0);
    if(s.holes && state.marks.Count() && view) {
#ifdef VRV_TEST_HOOKS
        const bool clipDecals=!testDrawAllDecals;
        const bool budgeted=!testDrawNoBudget;
#else
        constexpr bool clipDecals=true;
        constexpr bool budgeted=true;
#endif
        // A hole under a pixel across cannot be seen; it would still cost a
        // projection and four quads (T-787). 0 = unknown: no such cut.
        const float focal=Focal(view,camera);
        static thread_local ParentFrameTable parentTable;
        parentTable.BeginFrame();
        ParentFrame* activeParent=nullptr;
        DrawFrameCounts fc{};
        int total=0;
        const float maxLookScale=resolved.maxLookScale;
        // T-831: from the cockpit the player's own hull is not drawn, so its
        // holes would hang before the eye.
        const unsigned own=thirdperson::Current()<0?static_cast<unsigned>(GetPlayerHandle())&0xfffff:0;
        const auto acceptCell=[&](float x0,float y0,float z0,float x1,float y1,float z1,float maxR,bool hasGrid,int terrainCount) {
            if(!clipDecals || !decalClip.valid)return true;
            const float pad=(std::max)(DecalBound(maxR,hasGrid),maxR*maxLookScale*kATLAS_QUAD+.25f);
            if(decalClip.OutsideBox(x0-pad,y0-pad,z0-pad,x1+pad,y1+pad,z1+pad)) {
                clippedDecals+=static_cast<unsigned>(terrainCount);
                return false;
            }
            return true;
        };
        // P0-01 / P1-A03: Fast pre-visit parent rejection for own hull and invalid
        // handles; live-object visibility (HoleSurface / HolderBounds) runs lazily
        // only after a mark's cheap profile/age check passes, then caches rejection
        // in Marks's groupEval_ so all subsequent marks of that parent skip in O(1).
        bool rejectParentFlag=false;
        const auto acceptParent=[&](unsigned parent,int parentHandle,int count,float) {
            if(own && parent==own){
                ++fc.parentLookups;
                eyeCuts+=static_cast<unsigned>(count);
                ++fc.parentRejected;
                fc.parentMarksSkipped+=static_cast<std::uint64_t>(count);
                return false;
            }
            if(!parentHandle){
                ++fc.parentLookups;
                ++fc.parentRejected;
                fc.parentMarksSkipped+=static_cast<std::uint64_t>(count);
                return false;
            }
            return true;
        };
        const std::uint64_t coherenceKey=ComputeDrawCoherenceKey(camera,s.decalRange,clipDecals,maxLookScale,decalClip);
        const std::uint64_t prevCohHits=state.marks.CoherenceHits();
        const auto walkBeganUs=prof?NowUs():0ULL;
        std::uint64_t groundPhaseStartUs=0;
        bool inGroundPhase=false;
        state.marks.Nearby(camera,s.decalRange,[&](int id,const Mark& mark){
            ++visited;
            if(mark.parent) {
                ++fc.attachedMarksVisited;
            } else {
                if(!inGroundPhase){inGroundPhase=true;if(prof)groundPhaseStartUs=NowUs();}
                ++fc.groundMarksVisited;
            }
            if(own && mark.parent==own){++eyeCuts;return true;}
            // P1-A06: Precomputed profile/blood invariants keyed by settingsRevision.
            const bool isPilotBlood=mark.decal==kBLOOD_MARK,isHitBlood=mark.decal==kHIT_BLOOD_MARK;
            const bool asMetal=metal && mark.metal;
            const unsigned rawProf=static_cast<unsigned>(mark.profile)<static_cast<unsigned>(decals::Profiles)?mark.profile:static_cast<unsigned>(decals::Profiles-1);
            const unsigned profIdx=(mark.decal || asMetal)?rawProf:resolved.plainMap[rawProf];
            const auto& look=resolved.profiles[profIdx];
            if(mark.decal && !decals){++fc.profileRejected;return true;}
            float alpha=0.f,decalRange=0.f,decalRangeSq=0.f,decalFastCut=0.f,decalFastCutSq=0.f,decalQuarter=0.f;
            if(isPilotBlood) {
                const auto& b=resolved.pilotBlood;
                if(!b.enabled){++fc.profileRejected;return true;}
                alpha=FadeFast(now-mark.born,b.life,b.clampedFade,b.holdEnd)*b.alpha;
                decalRange=b.range;decalRangeSq=b.rangeSq;decalFastCut=b.fastCut;decalFastCutSq=b.fastCutSq;decalQuarter=b.quarterRange;
            } else if(isHitBlood) {
                const auto& b=resolved.hitBlood;
                if(!b.enabled){++fc.profileRejected;return true;}
                alpha=FadeFast(now-mark.born,b.life,b.clampedFade,b.holdEnd)*(b.alpha*resolved.HitBloodOpacity(mark.hitDamage));
                decalRange=b.range;decalRangeSq=b.rangeSq;decalFastCut=b.fastCut;decalFastCutSq=b.fastCutSq;decalQuarter=b.quarterRange;
            } else {
                if(!look.on || (mark.decal && !s.scorch)){++fc.profileRejected;return true;}
                alpha=FadeFast(now-mark.born,look.life,look.clampedFade,look.holdEnd)*look.alpha;
                decalRange=look.range;decalRangeSq=look.rangeSq;decalFastCut=look.fastCut;decalFastCutSq=look.fastCutSq;decalQuarter=look.quarterRange;
            }
            if(alpha<=.005f){++fc.fadeRejected;return true;}
            Point point=mark.point,normal=mark.normal;
            if(mark.parent) {
                ParentFrame* framePtr=activeParent;
                if(!framePtr || framePtr->handle!=mark.ParentHandle()) {
                    Handle h=mark.ParentHandle();if(!h)return true;
                    bool isNew=false;
                    framePtr=&parentTable.FindOrCreate(static_cast<int>(h),isNew);
                    if(isNew) {
                        ++fc.parentLookups;
                        framePtr->visible=HoleSurface(h) && IsAlive(h);
                        if(framePtr->visible && (framePtr->bodyRead=HolderBounds(h,framePtr->body,framePtr->bound))){
                            const Point center=From(framePtr->body.posit),delta=Add(center,Scale(camera,-1));
                            framePtr->distance=std::sqrt(Dot(delta,delta));
                            if(decalClip.Outside(center,framePtr->bound))framePtr->visible=false;
                            else {
                                const float nearest=(std::max)(0.f,framePtr->distance-framePtr->bound);
                                if(nearest>s.decalRange)framePtr->visible=false;
                            }
                        }
                        if(framePtr->visible)++fc.parentVisible;
                        else ++fc.parentRejected;
                    }
                    if(!framePtr->visible){rejectParentFlag=true;return true;}
                    activeParent=framePtr;
                }
                auto& frame=*framePtr;
                const Handle h=static_cast<Handle>(frame.handle);
                if(frame.bodyRead){
                    const float nearest=(std::max)(0.f,frame.distance-frame.bound);
                    const float diameter=2*mark.radius*(mark.decal?1.f:look.size)*focal;
                    if(nearest>decalRange || (focal>0 && nearest>diameter)){++fc.rangeRejected;return true;}
                }
                if(mark.skinTriangle>=0) {
                    const auto skinT0=sampleMicro?NowUs():0ULL;
                    if(!frame.skinRead){frame.skin=ReadSkinFrame(h,frameRegions);frame.skinRead=true;++fc.skinPosesRead;}
                    ++fc.skinPointsEval;
                    const bool okSkin=SkinPoint(mark,frame.skin,point,normal);
                    if(sampleMicro)fc.skinPoseUs+=(NowUs()-skinT0)*16ULL;
                    if(!okSkin){++skinUnposed;return true;}
                } else {
                    if(!frame.rigidRead) {
                        if(!frame.bodyRead)GetPosition(h,frame.body);
                        const auto* object=Entity(h);float rendered[16];
                        if(object && frameRegions(object,0x148) && thirdperson::RenderedBody(object,*reinterpret_cast<const float*>(image+0x48c8dc),rendered))std::memcpy(&frame.body,rendered,64);
                        frame.rigidRead=true;
                    }
                    point=World(mark.localPoint,frame.body);normal=World(mark.localNormal,frame.body,true);
                }
            }
            const Point delta=Add(point,Scale(camera,-1));Point pixel{};const float distance=Dot(delta,delta);
            if(mark.decal) {
                const float wide=2*mark.radius*focal;
                if(distance>decalRangeSq || (focal>0 && wide*wide<distance)){++fc.rangeRejected;return true;}
                alpha*=VisibilityFadeFast(distance,wide,focal,decalRange,decalRangeSq,decalFastCut,decalFastCutSq,decalQuarter);
                if(alpha<=.005f){++fc.fadeRejected;return true;}
                if(Dot(normal,delta)>=0){++fc.frustumRejected;return true;}
                if(clipDecals && decalClip.Outside(point,DecalBound(mark.radius,mark.grid))) {
                    ++clippedDecals;++fc.frustumRejected;
                    return ++total<s.holeDraw;
                }
                const auto emitT0=sampleMicro?NowUs():0ULL;
                float colour[4];
                if(isPilotBlood) ResolvedDrawSettings::ResolveBloodColour(resolved.pilotBlood,alpha,mark.team,mark.teamRgb,mark.race,colour);
                else if(isHitBlood) ResolvedDrawSettings::ResolveBloodColour(resolved.hitBlood,alpha,mark.team,mark.teamRgb,mark.race,colour);
                else {
                    const float clampedA=std::isfinite(alpha)?(std::clamp)(alpha,0.f,1.f):0.f;
                    colour[0]=0.f;colour[1]=0.f;colour[2]=0.f;
                    colour[3]=clampedA*(mark.decal==kSTOMP_MARK?1.f:.9f);
                }
                if(!mark.parent)groundGeometry.Emit(id,mark,colour,decalPass);
                else Decal(decalPass,point,normal,mark.radius,colour,mark.seed,mark.decal,mark.grid?mark.lift:nullptr);
                if(sampleMicro)fc.geomEmitUs+=(NowUs()-emitT0)*16ULL;
                ++decalPass.marks;++decalShown;++shown;
                if(budgeted && clipDecals && shown>=256 && (shown&127)==0 &&
                    std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-began).count()>=6.0)return false;
                return ++total<s.holeDraw;
            }
            const float radius=mark.radius*look.size,across=2*radius*focal;
            if(distance>look.rangeSq || (focal>0 && across*across<distance)){++fc.rangeRejected;return true;}
            alpha*=VisibilityFadeFast(distance,across,focal,look.range,look.rangeSq,look.fastCut,look.fastCutSq,look.quarterRange);
            if(alpha<=.005f){++fc.fadeRejected;return true;}
            if(AtEye(distance,radius)){++eyeCuts;return true;}
            if(Dot(normal,delta)>=0 || (clipDecals && decalClip.Outside(point,radius*kATLAS_QUAD)) || !thirdperson::ProjectWith(view,point,pixel)){++fc.frustumRejected;return true;}
            const auto emitT0=sampleMicro?NowUs():0ULL;
            if(asMetal) {
                ++metalShown;
                const int metalMode=look.metalMode;
                if(metalMode==kMETAL_MULTIPLY) {
                    const HoleShade shade=AtlasShade(alpha,look.tint);
                    if(shade.multiply[3]>.001f){
                        if(mark.parent)AtlasHole(metalMultiply,point,normal,radius,shade.multiply,mark.seed,kMETAL_CELLS);
                        else groundGeometry.Emit(id,mark,shade.multiply,metalMultiply,3,radius);
                        ++metalMultiply.marks;
                    }
                    if(shade.plain[3]>.001f){
                        if(mark.parent)AtlasHole(metalPlain,point,normal,radius,shade.plain,mark.seed,kMETAL_CELLS);
                        else groundGeometry.Emit(id,mark,shade.plain,metalPlain,3,radius);
                        if(shade.multiply[3]<=.001f)++metalPlain.marks;
                    }
                } else {
                    float colour[4];MetalColour(metalMode,alpha,colour);
                    if(mark.parent)AtlasHole(metalPasses[metalMode-1],point,normal,radius,colour,mark.seed,kMETAL_CELLS);
                    else groundGeometry.Emit(id,mark,colour,metalPasses[metalMode-1],3,radius);
                    ++metalPasses[metalMode-1].marks;
                }
            } else if(atlas) {
                const HoleShade shade=AtlasShade(alpha,look.tint);
                if(shade.multiply[3]>.001f){
                    if(mark.parent)AtlasHole(atlasMultiply,point,normal,radius,shade.multiply,mark.seed);
                    else groundGeometry.Emit(id,mark,shade.multiply,atlasMultiply,2,radius);
                    ++atlasMultiply.marks;
                }
                if(shade.plain[3]>.001f){
                    if(mark.parent)AtlasHole(atlasPlain,point,normal,radius,shade.plain,mark.seed);
                    else groundGeometry.Emit(id,mark,shade.plain,atlasPlain,2,radius);
                    if(shade.multiply[3]<=.001f)++atlasPlain.marks;
                }
            } else {
                const HoleShade shade=Shade(alpha,look.tint);
                if(shade.multiply[3]>.001f){
                    if(mark.parent)Hole(multiply,point,normal,radius,shade.multiply,mark.seed);
                    else groundGeometry.Emit(id,mark,shade.multiply,multiply,1,radius);
                    ++multiply.marks;
                }
                if(shade.plain[3]>.001f){
                    if(mark.parent)Hole(batch,point,normal,radius,shade.plain,mark.seed);
                    else groundGeometry.Emit(id,mark,shade.plain,batch,1,radius);
                    if(shade.multiply[3]<=.001f)++batch.marks;
                }
            }
            if(sampleMicro)fc.geomEmitUs+=(NowUs()-emitT0)*16ULL;
            ++shown;
            if(budgeted && clipDecals && shown>=256 && (shown&127)==0 &&
                std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-began).count()>=6.0)return false;
            return ++total<s.holeDraw;
        },acceptCell,acceptParent,coherenceKey,&rejectParentFlag);
        const auto walkEndUs=prof?NowUs():0ULL;
        if(state.marks.CoherenceHits()>prevCohHits) {
            clippedDecals+=state.marks.LastCachedClippedTerrain();
            if(prof)++drawTelemetry.coherenceHits;
        }
        if(prof) {
            drawTelemetry.attachedMarksVisited+=fc.attachedMarksVisited;
            drawTelemetry.groundMarksVisited+=fc.groundMarksVisited;
            drawTelemetry.parentLookups+=fc.parentLookups;
            drawTelemetry.parentVisible+=fc.parentVisible;
            drawTelemetry.parentRejected+=fc.parentRejected;
            drawTelemetry.parentMarksSkipped+=fc.parentMarksSkipped;
            drawTelemetry.profileRejected+=fc.profileRejected;
            drawTelemetry.fadeRejected+=fc.fadeRejected;
            drawTelemetry.rangeRejected+=fc.rangeRejected;
            drawTelemetry.frustumRejected+=fc.frustumRejected;
            drawTelemetry.skinPosesRead+=fc.skinPosesRead;
            drawTelemetry.skinPointsEval+=fc.skinPointsEval;
            drawTelemetry.skinPoseUs+=fc.skinPoseUs;
            drawTelemetry.geomEmitUs+=fc.geomEmitUs;
            if(inGroundPhase) {
                drawTelemetry.attachedTraverseUs+=groundPhaseStartUs-walkBeganUs;
                drawTelemetry.groundTraverseUs+=walkEndUs-groundPhaseStartUs;
            } else {
                drawTelemetry.attachedTraverseUs+=walkEndUs-walkBeganUs;
            }
        }
    }
    if(s.numbers)for(const auto& number:state.numbers.Visible()) {
        const Point point=Animated(number,now,s),delta=Add(point,Scale(camera,-1));
        if(Dot(delta,delta)>s.numberRange*s.numberRange)continue;
        const float alpha=Fade(now-number.born,s.numberLife,s.numberLife*s.fade)*s.alpha;if(alpha<=0)continue;
        Point right{},up{};float cell=0;if(!Billboard(view,point,right,up,cell,s))continue;
        char text[32];sprintf_s(text,"%c%ld",number.healing?'+':'-',number.amount);
        const float* rgb=number.healing?s.healColor:s.damageColor;const float color[]={rgb[0],rgb[1],rgb[2],alpha},black[]={0,0,0,alpha};
        // Glyph() draws down from the pen: keep its bottom above the model roof.
        Point pen=Add(Add(point,Scale(up,7*cell)),Scale(right,-static_cast<float>(strlen(text)*6-1)*cell*.5f));
        for(const char* ch=text;*ch;++ch) {
            if(s.outline)for(Point offset:{Scale(right,-cell*.25f),Scale(right,cell*.25f),Scale(up,-cell*.25f),Scale(up,cell*.25f)})Glyph(batch,*ch,Add(pen,offset),right,up,cell,black);
            Glyph(batch,*ch,pen,right,up,cell,color);pen=Add(pen,Scale(right,6*cell));
        }
        ++batch.numbers;
    }
    const int storedMarks=state.marks.Count(),attachedMarks=state.marks.Attached();
    const size_t visibleNumbers=state.numbers.Visible().size();
    // P1-A08 / P1-04: Release stateMutex before ANY native D3D11 VB/IB lock &
    // submission (Batch never flushes early while stateMutex is held).
    // drawSubmitMutex stays held through Flush & draw-counter commit so End() /
    // Remove() can never race with native submission or counter resets.
    if(prof)drawTelemetry.mutexHoldUs+=NowUs()-lockAcquiredUs;
    lock.unlock();
    const auto submitBeganUs=prof?NowUs():0ULL;
    decalPass.Flush();atlasMultiply.Flush();atlasPlain.Flush();metalMultiply.Flush();metalPlain.Flush();
    for(auto& pass:metalPasses)pass.Flush();
    multiply.Flush();batch.Flush();FlushCombined();
    if(prof)drawTelemetry.nativeSubmitUs+=NowUs()-submitBeganUs;
    const double ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-began).count();
    lastVisited=visited;
    ++drawFrames;drawMs+=ms;if(ms>drawMaxMs)drawMaxMs=ms;
    if(ms>=20 && (slowDrawAt<0 || now<slowDrawAt || now-slowDrawAt>=10)) {
        slowDrawAt=now;
        VrvLog("Combat visuals: slow frame, drawing took %.1f ms (%d holes stored, %d on hulls, %u visited, %u drawn, %zu numbers)",
            ms,storedMarks,attachedMarks,visited,shown,visibleNumbers);
    }
}
inline void __cdecl DrawFrame() {
    vrv::perf::BumpRenderFrameEpoch();
    if(started) {
        marker::DrawGroundOrders();
        mortarladder::Draw();
        combat::NotifyRenderObservers();
    }
    Draw();
}
inline bool Install(HMODULE module) {
    if(image)return true;
    auto* base=messages::VerifiedImage(module);if(!base || !marker::markerImage || !thirdperson::image)return false;
    // The entry 0x238dd1..0x238dd9 is an EngineApiProfile site that every
    // engine185::Install re-verifies (a .bzn with mission data runs Load
    // after InitialSetup). A patch there failed that check and removed every
    // event adapter, PreDamage included. Observe after the prologue instead:
    // xor eax,esp; mov [esp+0x54],eax -- position independent, ECX and EBP set.
    constexpr unsigned char entry[]={0x55,0x8b,0xec,0x83,0xe4,0xf0,0x83,0xec,0x58,0xa1};
    constexpr unsigned char observed[kImpactObservedSize]={0x33,0xc4,0x89,0x44,0x24,0x54};
    if(!messages::Readable(base+kImpactEntry,sizeof(entry)) || memcmp(base+kImpactEntry,entry,sizeof(entry)))return false;
    if(!explosionHook.Install(module,kImpactObserved,observed,sizeof(observed),&Impact))return false;
    constexpr unsigned char terrainGet[]={0x56,0x57,0x8b,0xf2,0x8b,0xf9,0xe8};
    directTerrain=messages::Readable(base+0x27254d,sizeof(terrainGet)) && !memcmp(base+0x27254d,terrainGet,sizeof(terrainGet));
    image=base;combat::healthObservers={&Damage,&Kill,&Forget,&Begin,&Turn,&End,&TrackObject,&ResyncBodies};
    combat::DamageOutcomeHook()=&DamageOutcome;
    combat::BoundsQueryHook()=&QueryShapeBounds;
    liveSkin=meshpose::Compatible(module);skinMarkPoint=&SkinMarkPoint;
    VrvLog("Combat visuals: animated skin surfaces %s; direct terrain %s",liveSkin?"active":"unavailable (native pose signature)",directTerrain?"active":"unavailable");
    reinterpret_cast<void(__fastcall*)(void(__cdecl*)())>(image+0x14f032)(&DrawFrame);return true;
}
inline bool Remove() {
    const bool ragdollRemoved=ragdoll::Remove();
    if(!image)return ragdollRemoved;
    End();combat::healthObservers={};combat::DamageOutcomeHook()=nullptr;combat::BoundsQueryHook()=nullptr;
    reinterpret_cast<void(__fastcall*)(void(__cdecl*)())>(image+0x14f047)(&DrawFrame);
    const bool ok=explosionHook.Remove();liveSkin=false;directTerrain=false;skinMarkPoint=nullptr;if(ok)image=nullptr;return ok && ragdollRemoved;
}
} }
