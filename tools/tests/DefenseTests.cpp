#include "TerrainEscape.h"
#include "WorldObjectIndex.h"
#include "DefendReach.h"
#include <chrono>
#include <cmath>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <set>
#include <algorithm>
#include "BaseLayout.h"
#define private public
#include "UnitDefense.h"
#include "AiDispatch.h"
#undef private
#include "ControllerFixtureInit.h"
#include "NativeHover.h"
#include "MotionTrace.h"
#include "PocketService.h"
static int GetCurWorld() {return 0;}
enum { CMD_NONE, CMD_GO, CMD_ATTACK, CMD_DEFEND, CMD_FOLLOW, CMD_FORMATION, CMD_HUNT, CMD_STOP, CMD_DEPLOY, CMD_UNDEPLOY,
    CMD_GET_REPAIR, CMD_GET_RELOAD, CMD_MORPH_SETDEPLOYED, CMD_MORPH_SETUNDEPLOYED, CMD_MORPH_UNLOCK, CMD_DONE, CMD_BUILD, CMD_DROPOFF };
enum { DLL_TEAM_SLOT_RECYCLER, DLL_TEAM_SLOT_FACTORY, DLL_TEAM_SLOT_ARMORY, DLL_TEAM_SLOT_SERVICE,
	Get_GOClass, Get_CFG, Get_Weapon0Config, Get_Weapon1Config, Get_Weapon2Config, Get_Weapon3Config, Get_Weapon4Config };
struct Object { Vector pos,where; int team,cmd,who; bool deployed; float weaponRange, physicalRange; const char *cls; };
static Object objects[4096];
static Vector objectVelocity[4096];
static float unitHealth[4096];
static float unitAmmo[4096];
static int unitMaxAmmo[4096];
static bool unpowered[4096];
static int bases[MAX_TEAMS][4], terrain, impulses, checks, failures;
static int terrainCalls;
static int classReads,positionReads;
static int definitionReads;
static const char *objectConfigs[4096];
static std::map<std::string,std::string> collisionRadii;
static int collisionReads;
static bool reverseHandles;
static char lastMessage[256];
static bool delayedStop;
static bool delayedGoto;
static std::vector<float> edgePath;
static std::map<std::string,Vector> sitePaths;
static std::map<std::string,std::string> layoutFiles;
struct CpuLayoutFixture {
    int m_NumCPUs=1,m_CPUTeamNum[14]={1},m_TurnCounter=0;bool m_CPUDefeated[14]={};Handle m_CPURecycler[14]={3};
    Vector BaseFront(int Team,const Vector &Home) const;
    bool PrepareBaseLayout(int k,const char *AIPFile);
};
struct LayoutOdf {bool exists=true,isBuilding=true;char baseClassLabel[32];};
typedef LayoutOdf CachedODFInfo;
static const CachedODFInfo *GetCachedODFInfo(const char *odf) {
    static CachedODFInfo info;info.exists=!strcmp(odf,"tower")||!strcmp(odf,"factory")||!strcmp(odf,"fbdowe_vsr");
    strcpy_s(info.baseClassLabel,!strcmp(odf,"tower")?"turret":!strcmp(odf,"fbdowe_vsr")?"armory":"factory");return &info;
}
static float minX=-2500,maxX=2500,minZ=-2500,maxZ=2500;
static int randomChoice;
static int RandomIndex(int count) { return randomChoice % count; }
static float portable_cos(float a) { return cosf(a); }
static float portable_sin(float a) { return sinf(a); }
static float GetTerrainMinX() { return minX; }
static float GetTerrainMaxX() { return maxX; }
static float GetTerrainMinZ() { return minZ; }
static float GetTerrainMaxZ() { return maxZ; }
static bool GetPathPoints(const char *name,size_t &count,float *out) {
    if(strcmp(name,"edge_path")) {const auto point=sitePaths.find(name);count=point==sitePaths.end()?0:1;
        if(out&&count) {out[0]=point->second.x;out[1]=point->second.z;}return count!=0;}
    count=edgePath.size()/2;if(out) memcpy(out,edgePath.data(),edgePath.size()*sizeof(float));return true;
}
static bool SetPathPoint(const char *name,int,float x,float z) {sitePaths[name]=Vector(x,0,z);return true;}
static int AddPathPoint(const char *name,float x,float z) {sitePaths[name]=Vector(x,0,z);return 1;}
// A path has to be created before points go on it: AddPathPoint returns -1
// for an unknown name (ScriptUtils.h), which is what a call site that invents
// a name and expects it to exist gets.
static bool CreatePath(const char *name,float x,float z) {
    if(sitePaths.count(name)) return false;
    sitePaths[name]=Vector(x,0,z);return true;
}
static bool LoadFile(const char *name,char *out,size_t &bytes) {
    const auto file=layoutFiles.find(name);if(file==layoutFiles.end()) {bytes=0;return false;}
    if(!out) {bytes=file->second.size();return false;}memcpy(out,file->second.data(),file->second.size());bytes=file->second.size();return true;
}
static float TerrainFindFloor(float x,float z) {
    ++terrainCalls;
    if(terrain==1) return x>20 ? 80.0f : 0.0f; // Flat ledge behind a vertical wall.
    if(terrain==2) return 2*x; // No usable ground anywhere.
    if(terrain==3) return x*0.1f; // Ordinary climbable slope.
    if(terrain==4) return x>170 ? 80.0f : 0.0f; // Long approach to a cliff-top plateau.
    if(terrain==5) return x < -20 ? 80.0f : 0.0f; // Home backed directly onto a cliff.
    if(terrain==6) return (x>100 && x<120 && z>40) ? 80.0f : 0.0f; // A ridge north of an open lane.
    if(terrain==7) return (x>1000 && x<1040) ? 80.0f : 0.0f; // A ridge between a pool and the far enemy base.
    if(terrain==8) return (x>500 && x<700 && z>80 && z<100) ? 80.0f : 0.0f;
    if(terrain==9) return ((x-2000)*(x-2000)+z*z<2500) ? 80.0f : 0.0f; // Recycler on a mesa; exits below remain visible.
    if(terrain==10) return fabsf(z)>70.0f?120.0f:0.0f; // A narrow, walkable valley approaching the hostile base.
    if(terrain==11) return x*1.2f; // A 50 degree climb between home and the pool.
    if(terrain==13) return std::max(0.0f,std::min(100.0f,x*1.5f)); // A bridge-side slope with a driveable valley floor.
    // T-743: TerrainFindFloor over a building reads its collision mesh, so
    // at the base centre it is the recycler's roof, 14 m up, 18 m across.
    if(terrain==14) return (x*x+z*z<18.0f*18.0f) ? 14.0f : 0.0f;
    if(terrain==15) return (x*x+z*z<60.0f*60.0f) ? 80.0f : 0.0f; // A base on a real mesa.
    return 0;
}
// Only terrain 12 has water, east of the lake shore at x = 300.
static bool TerrainIsWater(float x,float) { return terrain==12 && x>300.0f; }
static Vector GroundNear(const Vector &v,float,float) { return v; }
static void GetPosition(Handle h,Vector &v) {++positionReads;v=objects[h].pos; }
static bool IsAround(Handle h) { return h>0 && h<4096 && objects[h].team!=0; }
static int aliveReads;
static bool IsAlive2(Handle h) { ++aliveReads; return IsAround(h); }
static int buildingReads, poweredReads, alliedReads, slotReads;
static bool IsBuilding(Handle h) { ++buildingReads; return IsAround(h) && objects[h].cls && (!strcmp(objects[h].cls,"CLASS_BUILDING")||!strcmp(objects[h].cls,"CLASS_TURRET")||!strcmp(objects[h].cls,"CLASS_ARMORY")); }
static bool IsCraftButNotPerson(Handle h) {return IsAround(h) && !IsBuilding(h) && (!objects[h].cls || (strcmp(objects[h].cls,"CLASS_DEPOSIT") && strcmp(objects[h].cls,"CLASS_SCRAP") && strcmp(objects[h].cls,"CLASS_PERSON")));}
static bool IsPowerup(Handle h) {return objects[h].cls && (!strcmp(objects[h].cls,"CLASS_SCRAP") || !strncmp(objects[h].cls,"CLASS_POWERUP_",14));}
static bool IsPowered(Handle h) { ++poweredReads; return IsBuilding(h) && !unpowered[h]; }
static bool GetAllGameObjectHandles(size_t &count,Handle *out) {
    count=0; for(int h=1;h<4096;++h) if(IsAround(h)) { if(out) out[count]=h; ++count; }
    if(out&&reverseHandles)std::reverse(out,out+count);return true;
}
static bool IsPlayer(Handle) { return false; }
static float CraftSpeed(Handle) { return 24.0f; }
static bool IsHeavyCraft(const char *,float) { return false; }
static int GetTeamNum(Handle h) { return objects[h].team; }
static bool IsTeamAllied(int a,int b) { ++alliedReads; return a==b || (a==1 && b==3) || (a==3 && b==1); }
static Handle playerOf[MAX_TEAMS];
static Handle GetPlayerHandle(int t) { return t==1 ? 1 : playerOf[t]; }
// Teamplay joins teams 1 and 2 into one allied block, the way a real mission
// does; a human ship on either team makes the whole block human.
static bool teamplayOn=false;
static bool IsTeamplayOn() { return teamplayOn; }
static int GetFirstAlliedTeam(int t) { return (teamplayOn && t>=1 && t<=2) ? 1 : t; }
static int GetLastAlliedTeam(int t) { return (teamplayOn && t>=1 && t<=2) ? 2 : t; }
static int GetLocalPlayerTeamNumber() { return 1; }
static Handle GetObjectByTeamSlot(int t,int s) { ++slotReads; return bases[t][s]; }
static int GetCurrentCommand(Handle h) { return objects[h].cmd; }
static Handle GetCurrentWho(Handle h) { return objects[h].who; }
static Vector GetCurrentCommandWhere(Handle h) { return objects[h].where; }
static float shotAt[4096]; static Handle shooterOf[4096], nearestFoe; static float gameTime;
static float GetLastEnemyShot(Handle h) { return shotAt[h]; }
static Handle GetWhoShotMe(Handle h) { return shooterOf[h]; }
static float GetTime() { return gameTime; }
static Handle GetNearestEnemy(Handle,bool,bool,float) { return nearestFoe; }
static bool IsDeployed(Handle h) { return objects[h].deployed; }
static float GetHealth(Handle h) { return unitHealth[h]; }
static float GetAmmo(Handle h) { return unitAmmo[h]; }
static int GetMaxAmmo(Handle h) { return unitMaxAmmo[h]; }
static bool GetObjInfo(Handle h,int field,char *out) {
    if(field==Get_GOClass)++classReads;
    out[0]='\0';
    if(field==Get_GOClass) strcpy_s(out,64,objects[h].cls?objects[h].cls:"CLASS_WINGMAN");
    if(field==Get_CFG && objectConfigs[h]) strcpy_s(out,64,objectConfigs[h]);
    // A changed equipped range denotes a different immutable weapon ODF.
    if(field==Get_Weapon0Config && objects[h].weaponRange>0)
        sprintf_s(out,64,"weapon%d_%.0f_%.0f",h,objects[h].weaponRange,objects[h].physicalRange);
    return out[0]!='\0';
}
static bool GetODFStringInherited(const char *odf,const char *section,const char *key,char *out,size_t size) {
    ++definitionReads;
    if(!strcmp(key,"collisionRadius")) {
        ++collisionReads;
        std::string name=odf;name=name.substr(0,name.find(':'));
        if(name.size()>=4 && name.substr(name.size()-4)==".odf") name.resize(name.size()-4);
        const auto radius=collisionRadii.find(name);
        if(radius!=collisionRadii.end()) {strcpy_s(out,size,radius->second.c_str());return true;}
    }
    int actor=0;float range=0,physical=0;
    if(!strncmp(odf,"weapon",6)) sscanf_s(odf,"weapon%d_%f_%f",&actor,&range,&physical);
    else if(!strncmp(odf,"ord",3)) sscanf_s(odf,"ord%d_%f_%f",&actor,&range,&physical);
    if(!strncmp(odf,"weapon",6) && !strcmp(section,"WeaponClass") && !strcmp(key,"aiRange")) {
        sprintf_s(out,size,"%.0f",range); return true;
    }
    if(!strncmp(odf,"weapon",6) && !strcmp(key,"ordName") && physical>0) {
        sprintf_s(out,size,"ord%d_%.0f_%.0f",actor,range,physical); return true;
    }
    if(!strncmp(odf,"ord",3) && physical>0) {
        if(!strcmp(key,"lifeSpan")) { strcpy_s(out,size,"2"); return true; }
        if(!strcmp(key,"shotSpeed")) { sprintf_s(out,size,"%.0f",physical/2); return true; }
    }
    out[0]='\0'; return false;
}
static void AddToMessagesBox(const char *message) { strcpy_s(lastMessage,message); }
static void ShowVrvMessage(const char *message) { AddToMessagesBox(message); }
static void VrvLog(const char*,...) {}
// T-866: the engine's name over an object (GameObject+4, 65 bytes), which a
// MorphTank's morph rewrites with its class unitName.
static char objectNames[4096][65];
static int nameWrites;
static const char *GetObjectiveName(Handle h) { return objectNames[h]; }
static void SetObjectiveName(Handle h,const char *n) { ++nameWrites;strncpy_s(objectNames[h],n,_TRUNCATE); }
// Audit XI P0-08: canonical ordered trace of every native command emitted by
// the fixture. %a prints the exact IEEE bits of each float, so two builds can
// be compared byte-for-byte.
#if defined(VRV_DEFENSE_TRACE)
static void TraceCmd(const char *op, Handle h, const Vector *v = nullptr, Handle who = 0, int value = 0) {
    if(v) std::printf("TRACE %s h=%d x=%a y=%a z=%a who=%d v=%d\n", op, h, (double)v->x, (double)v->y, (double)v->z, who, value);
    else std::printf("TRACE %s h=%d who=%d v=%d\n", op, h, who, value);
}
#else
static void TraceCmd(const char*, Handle, const Vector* = nullptr, Handle = 0, int = 0) {}
#endif
static void Goto(Handle h,const Vector &v,int) { if(!delayedGoto) { TraceCmd("goto",h,&v); objects[h].cmd=CMD_GO; objects[h].where=v; objects[h].who=0; } }
static void Stop(Handle h,int) { if(!delayedStop) { TraceCmd("stop",h); objects[h].cmd=CMD_NONE; objects[h].who=0; } }
static void Attack(Handle h,Handle who,int) { TraceCmd("attack",h,nullptr,who); objects[h].cmd=CMD_ATTACK; objects[h].who=who; }
static int standFire=0;
static Handle targetOf[4096];
static Handle GetTarget(Handle h) {return targetOf[h];}
static void FireAt(Handle h,Handle target,bool) {TraceCmd("fireat",h,nullptr,target);++standFire;targetOf[h]=target;}
struct VehicleControls {char fire=0;};
static std::set<Handle> fireHeld;
static void SetControls(Handle h,const VehicleControls&controls,unsigned long mask) {
    if(mask==(1UL<<8) && !controls.fire){TraceCmd("firehold",h);fireHeld.insert(h);}
}
static void Defend2(Handle h,Handle who,int) { TraceCmd("defend",h,nullptr,who); objects[h].cmd=CMD_DEFEND; objects[h].who=who; }
static bool selected[4096]; static bool network;
static bool IsSelected(Handle h) { return h>0 && h<4096 && selected[h]; }
static bool IsNetworkOn() { return network; }
static void SetCommand(Handle h,int cmd,int) { TraceCmd("setcommand",h,nullptr,0,cmd); objects[h].cmd=cmd; }
static void SetCommand(Handle h,int cmd,int,Handle) { TraceCmd("setcommand",h,nullptr,0,cmd); objects[h].cmd=cmd; }
static void Deploy(Handle h) { TraceCmd("deploy",h); objects[h].deployed=true; }
static Vector GetVelocity(Handle h) { return objectVelocity[h]; }
static void SetVelocity(Handle h,const Vector&) { TraceCmd("velocity",h); ++impulses; }
static float DistanceSquared3(const Vector&a,const Vector&b) { return (a.x-b.x)*(a.x-b.x)+(a.y-b.y)*(a.y-b.y)+(a.z-b.z)*(a.z-b.z); }
UnitDefense::UnitDefense() { InitDefenseFixture(*this); m_Turn=100; m_TPS=10; m_TurretSecureShare=100; }
AiDispatch::AiDispatch() { memset(this,0,sizeof(*this)); }
AiDispatch::~AiDispatch() {vrv::hover::ForgetPrediction(this);}
Handle AiDispatch::RandomScrap() { return 10; }
void UnitDefense::Scan() {} // Tests seed the scan snapshot explicitly.
struct ScanFixture : UnitDefense {void ScanNow();};
// The differential harness also compiles this fixture against the git HEAD
// UnitDefense, which has no per-turn threat snapshot. Only the current
// implementation runs the snapshot-reuse check.
template<class T> struct HasThreatSnapshot {
    template<class U> static char probe(decltype(&U::m_ThreatSnapTurn)*);
    template<class U> static long probe(...);
    static constexpr bool value = sizeof(probe<T>(nullptr)) == 1;
};

static std::vector<unsigned char> saveBytes;
static size_t saveCursor;
static std::map<Handle,Handle> convertedHandles;
static void ConvertHandles(Handle *handles,int count) {
    for(int i=0;i<count;++i) {
        const auto mapped=convertedHandles.find(handles[i]);
        if(mapped!=convertedHandles.end()) handles[i]=mapped->second;
    }
}
static bool Write(const void *p,int n) { const auto *b=(const unsigned char*)p; saveBytes.insert(saveBytes.end(),b,b+n); return true; }
static bool Write(void *p,int n) { return Write((const void*)p,n); }
static bool Read(void *p,int n) { if(n<0 || saveCursor+n>saveBytes.size()) return false; memcpy(p,saveBytes.data()+saveCursor,n); saveCursor+=n; return true; }
template<class T> static bool Write(T *p,int n) { return Write((const void*)p,n*(int)sizeof(T)); }
template<class T> static bool Read(T *p,int n) { return Read((void*)p,n*(int)sizeof(T)); }
// T-1096: the engine's A* route (FindAiPath). With no script the engine gives
// no path, so every earlier scenario keeps the straight-line plan; a script
// returns the AiPath image the 2.0.185 export hands back (count at +0x8, XZ
// pairs at +0xc, type 3 = BAD_PATH).
class AiPath;
struct FixtureAiPath { void *vtable; const char *name; int count; const float *points; int type; int stamp; std::vector<float> xz; };
static bool (*routeScript)(const Vector &from,const Vector &to,std::vector<float> &xz,int &type)=nullptr;
static int routeCalls;
inline AiPath *FindAiPath(const Vector &from,const Vector &to) {
    ++routeCalls;
    if(!routeScript) return nullptr;
    auto *path=new FixtureAiPath{};
    if(!routeScript(from,to,path->xz,path->type)) {delete path;return nullptr;}
    path->count=(int)path->xz.size()/2;path->points=path->xz.data();
    return reinterpret_cast<AiPath*>(path);
}
inline void FreeAiPath(AiPath *path) { delete reinterpret_cast<FixtureAiPath*>(path); }
// T-1104: AiDispatch::Hunt's ranked enemy pick, and the object Goto a hunter
// used before (kept so the old Hunt still builds and fails its check).
static Handle priorityEnemy=0;
static Handle PriorityEnemy(Handle,float) { return priorityEnemy; }
static void Goto(Handle h,Handle who,int) { TraceCmd("gotoobject",h,nullptr,who); objects[h].cmd=CMD_GO; objects[h].where=objects[who].pos; objects[h].who=who; }
#include "defense_impl.inc"
static void Check(bool good,const char *label) { ++checks; if(!good) { ++failures; fprintf(stderr,"FAIL: %s\n",label); } }
static void Reset(UnitDefense &d) {
    vrv::pocket::Reset();
    memset(objectConfigs,0,sizeof(objectConfigs));collisionRadii.clear();collisionReads=0;
    reverseHandles=false;
    memset(targetOf,0,sizeof(targetOf));
    std::fill(unitHealth,unitHealth+4096,1.0f);
    std::fill(unitAmmo,unitAmmo+4096,1.0f);memset(unitMaxAmmo,0,sizeof(unitMaxAmmo));
    memset(unpowered,0,sizeof(unpowered));
    memset(selected,0,sizeof(selected)); network=false;
    memset(objects,0,sizeof(objects)); memset(bases,0,sizeof(bases)); terrain=impulses=0; memset(shotAt,0,sizeof(shotAt)); memset(shooterOf,0,sizeof(shooterOf)); nearestFoe=0; gameTime=100; lastMessage[0]='\0'; delayedStop=delayedGoto=false;
    buildingReads=poweredReads=alliedReads=slotReads=0;
    for(auto& velocity:objectVelocity) velocity=Vector();
    edgePath.clear();sitePaths.clear();layoutFiles.clear();minX=minZ=-2500;maxX=maxZ=2500;
    routeScript=nullptr;routeCalls=0;
    d=UnitDefense(); static int turn=100; turn+=100; d.m_Turn=turn;
    d.SetTurretDefendShare(100); // Existing placement scenarios dispatch every fixture turret.
    objects[1].team=objects[2].team=objects[3].team=1;
    objects[4].team=objects[5].team=2;
    objects[4].pos=Vector(2000,0,0); bases[1][0]=3; bases[2][0]=4;
    d.m_NumUnits=d.m_NumTurrets=1; d.m_Unit[0].h=1; d.m_Turret[0].h=2;
    objects[2].cls="CLASS_TURRETTANK";
    objects[3].cls="CLASS_RECYCLER"; // The team slot points at it; the object scan must find it too.
    objects[10].team=1; objects[10].pos=Vector(650,0,0); d.m_Deposit[0]=10; d.m_NumDeposits=1;
}
static void Secure(UnitDefense &d,bool turret) {
    const Handle h=turret?2:1;
    int n=turret?d.StartSecureTurrets(1,&h,1,d.m_Deposit,d.m_NumDeposits):d.StartSecureUnits(1,&h,1,d.m_Deposit,d.m_NumDeposits);
    Check(n==1,"secure or defense fallback consumes the selected order");
}
static bool Securing(const UnitDefense& d,bool t) { return t ? d.m_Turret[0].job>=TURRET_SECURE_MOVING : d.m_Unit[0].role==ROLE_SECURE; }
static void TestUncoveredBaseExtractor(UnitDefense &d) {
    Reset(d);objects[1].cls="CLASS_WINGMAN";
    objects[6].team=1;objects[6].cls="CLASS_WINGMAN";objects[6].pos=Vector(25,0,0);
    objects[20].team=2;objects[20].cls="CLASS_EXTRACTOR";objects[20].pos=Vector(-200,0,0);
    d.m_NumScavEntries=1;d.m_ScavEntry[0]={20,2,objects[20].pos,true};
    const Handle squad[]={1,6};
    Check(d.StartSecureUnits(1,squad,2,d.m_Deposit,d.m_NumDeposits)==2,
        "Secure Pools accepts both craft when a hostile extractor is behind the base");
    const bool firstAttacks=objects[1].cmd==CMD_ATTACK && objects[1].who==20;
    const bool secondAttacks=objects[6].cmd==CMD_ATTACK && objects[6].who==20;
    Check(firstAttacks!=secondAttacks,
        "Secure Pools sends one craft to clear the uncovered hostile extractor before securing the forward pool");
    const Handle other=firstAttacks?6:1;
    Check(objects[other].cmd==CMD_GO && DistanceXZ(objects[other].where,objects[10].pos)<100,
        "the second craft still secures the forward pool after the local extractor is covered");
}
// One craft's assignment, keyed by the craft itself: two peers may list the
// same craft in any order, but this record must come out the same.
struct Assignment { Handle h; int role, slot; Handle post; float goalX, goalZ; };
static bool SameAssignment(const Assignment &a,const Assignment &b) {
    return a.h==b.h && a.role==b.role && a.slot==b.slot && a.post==b.post &&
        fabsf(a.goalX-b.goalX)<0.01f && fabsf(a.goalZ-b.goalZ)<0.01f;
}
// Defend the same craft in the given registration order and return what each
// craft was told to do, sorted by craft.
static std::vector<Assignment> DefendInOrder(const std::vector<Handle> &order) {
    UnitDefense d; Reset(d);
    UnitDefense::TeamView view={};
    view.hasBase=true; view.basePos=Vector(0,0,0); view.enemyDir=Vector(1,0,0);
    view.numPosts=view.numFarPosts=2;
    for(int p=0;p<2;++p) {
        objects[10+p].team=1; objects[10+p].cls="CLASS_EXTRACTOR"; objects[10+p].pos=Vector(600.0f+300.0f*p,0,120.0f-240.0f*p);
        view.posts[p].h=10+p; view.posts[p].pos=objects[10+p].pos; view.posts[p].fixedDefenses=2;
    }
    for(Handle h:order) {
        objects[h].team=1;
        // A craft's place belongs to the craft, not to the position it holds
        // in the list handed to StartDefend.
        const int k=h-200;
        objects[h].pos=Vector(120.0f+70.0f*k,0,90.0f*(k%3)-90.0f);
        d.StartDefend(h);
    }
    d.m_Dirty[1]=true;
    d.AssignRoles(1,view);
    // The seat on the patrol circle is counted from canonical place; ask each
    // craft for the point it was actually sent to.
    for(int u=0;u<d.m_NumUnits;++u)
        if(d.m_Unit[u].job) d.Patrol(u,view,10);
    std::vector<Assignment> out;
    for(Handle h:order) {
        int u=0; while((u<d.m_NumUnits)&&(d.m_Unit[u].h!=h)) ++u;
        if(u>=d.m_NumUnits) continue;
        Assignment a{h,d.m_Unit[u].role,d.m_Unit[u].slot,d.m_Unit[u].post,0.0f,0.0f};
        if(objects[h].cmd==CMD_GO) { a.goalX=objects[h].where.x; a.goalZ=objects[h].where.z; }
        out.push_back(a);
    }
    std::sort(out.begin(),out.end(),[](const Assignment &a,const Assignment &b){ return a.h<b.h; });
    return out;
}
// T-737: a dry computer craft leaves the fight instead of turning on an
// enemy it cannot hurt.
static void TestDryWithdraw() {
    memset(objects,0,sizeof(objects));memset(unitAmmo,0,sizeof(unitAmmo));
    memset(unitMaxAmmo,0,sizeof(unitMaxAmmo));memset(bases,0,sizeof(bases));
    objects[1].team=1;objects[1].pos=Vector(600,0,0);objects[3].team=1;
    bases[1][DLL_TEAM_SLOT_RECYCLER]=3;unitMaxAmmo[1]=100;unitAmmo[1]=50;
    objects[1].cmd=CMD_ATTACK;
    Check(!WithdrawDry(1) && objects[1].cmd==CMD_ATTACK,"a computer craft with ammo keeps its attack");
    unitAmmo[1]=0.05f;
    Check(WithdrawDry(1),"a dry computer craft withdraws instead of attacking");
    Check(objects[1].cmd==CMD_GO && DistanceXZ(objects[1].where,objects[3].pos)<=100.0f,
        "the dry craft drives to its base's edge");
    objects[1].where=Vector(5,0,0);const int before=checks;
    Check(WithdrawDry(1) && checks==before,"a Go To already aimed home is not re-issued every turn");
    objects[1].pos=Vector(50,0,0);objects[1].cmd=CMD_NONE;
    Check(WithdrawDry(1) && objects[1].cmd==CMD_NONE,"a dry craft waiting at home is not sent again");
    objects[1].cmd=CMD_GET_RELOAD;
    Check(WithdrawDry(1) && objects[1].cmd==CMD_GET_RELOAD,"a service trip already ordered keeps the craft");
    bases[1][DLL_TEAM_SLOT_RECYCLER]=0;objects[1].cmd=CMD_ATTACK;unitAmmo[1]=0;
    Check(WithdrawDry(1) && objects[1].cmd==CMD_NONE,"a dry craft with no base stops instead of attacking");
}
// T-743: Defend adapts to a base that is already protected enough: the base
// line takes what the base needs, the spare pickets stand on a forward line
// further out, and an attack on the base brings them all back to it.
struct PicketLines { int base=0,forward=0,escorts=0,guards=0;bool baseSlotsDistinct=true; };
static PicketLines CountLines(const UnitDefense &d) {
    PicketLines out;bool seen[64]={};
    for(int u=0;u<d.m_NumUnits;++u) {
        const auto &U=d.m_Unit[u];
        if(!U.job) continue;
        if(U.role==ROLE_ESCORT) ++out.escorts;
        else if(U.role==ROLE_GUARD) ++out.guards;
        else if(U.role==ROLE_PICKET) {
            if(U.slot>=kNUM_PICKET_SLOTS) ++out.forward;
            else {++out.base;if(U.slot>=0&&U.slot<64) {if(seen[U.slot]) out.baseSlotsDistinct=false;seen[U.slot]=true;}}
        }
    }
    return out;
}
static void TestAdaptiveDefend() {
    UnitDefense d;UnitDefense::TeamView view={};
    Reset(d);view.hasBase=true;view.enemyDir=Vector(1,0,0);
    for(int h=50;h<70;++h) {objects[h].team=1;objects[h].pos=Vector(10.0f*(h-50),0,0);d.StartDefend(h);}
    d.AssignRoles(1,view);PicketLines l=CountLines(d);
    Check(l.base==7&&l.forward==13&&l.baseSlotsDistinct,"an unfortified base keeps one picket per place on its line, the other 13 take the forward line");
    std::vector<int> before;for(int u=0;u<d.m_NumUnits;++u) before.push_back(d.m_Unit[u].slot);
    d.AssignRoles(1,view);bool same=true;for(int u=0;u<d.m_NumUnits;++u) same=same&&before[u]==d.m_Unit[u].slot;
    Check(same,"a second assignment keeps every picket on its place");
    view.numBaseFoes=1;view.baseFoes[0]=4;d.AssignRoles(1,view);l=CountLines(d);
    Check(l.base==20&&l.forward==0,"an enemy at the base brings the forward line back to the base line");
    view.numBaseFoes=0;d.AssignRoles(1,view);l=CountLines(d);
    Check(l.base==7&&l.forward==13,"the base quiet again, the spare pickets go forward again");
    view.fixedDefenses=2;d.AssignRoles(1,view);l=CountLines(d);
    Check(l.base==4&&l.forward==16,"two fixed guns halve what the base line needs and free more units forward");
    view.fixedDefenses=4;d.AssignRoles(1,view);l=CountLines(d);
    Check(l.base==0&&l.forward==20,"a fully fortified base sends every Defend unit to the forward line");
    // A small force is not split: all of it holds the base line.
    Reset(d);view={};view.hasBase=true;view.enemyDir=Vector(1,0,0);
    for(int h=50;h<55;++h) {objects[h].team=1;d.StartDefend(h);}
    d.AssignRoles(1,view);l=CountLines(d);
    Check(l.base==5&&l.forward==0,"five defenders of an unfortified base all stay on the base line");
    // A roaming scavenger keeps its two escorts; the spare still goes forward.
    Reset(d);view={};view.hasBase=true;view.enemyDir=Vector(1,0,0);view.numRoamers=1;view.roamers[0]=30;
    objects[30].team=1;objects[30].pos=Vector(-400,0,0);view.roamerPos[0]=objects[30].pos;
    for(int h=50;h<70;++h) {objects[h].team=1;objects[h].pos=Vector(10.0f*(h-50),0,0);d.StartDefend(h);}
    d.AssignRoles(1,view);l=CountLines(d);
    Check(l.escorts==2&&l.base==7&&l.forward==11,"the scavenger keeps two escorts, seven hold the base line, eleven go forward");
    // Forward places stand further toward the enemy, but short of its base.
    Reset(d);view={};view.hasBase=true;view.enemyDir=Vector(1,0,0);
    const Vector baseSlot=d.PicketPlace(view,0),forwardSlot=d.PicketPlace(view,kNUM_PICKET_SLOTS);
    Check(forwardSlot.x>=baseSlot.x+kFORWARD_STEP-1.0f,"the forward line stands kFORWARD_STEP beyond the base line");
    for(int slot=kNUM_PICKET_SLOTS;slot<2*kNUM_PICKET_SLOTS;++slot) {
        const Vector f=d.PicketPlace(view,slot),b=d.PicketPlace(view,slot-kNUM_PICKET_SLOTS);
        Check(DistanceXZ(f,view.basePos)>DistanceXZ(b,view.basePos)+100.0f&&f.x>0&&DefenseArea().Inside(f),"every forward place is further out than its base line place, toward the enemy");
    }
    view.enemyDistance=800.0f;
    Check(d.PicketPlace(view,kNUM_PICKET_SLOTS).x<=800.0f-kFORWARD_ENEMY_GAP+1.0f,"the forward line stops kFORWARD_ENEMY_GAP short of the enemy base");
    view.enemyDistance=600.0f;
    Check(fabsf(d.PicketPlace(view,kNUM_PICKET_SLOTS).x-baseSlot.x)<1.0f,"with the enemy base close, the forward line is the base line, never nearer the base");
    // The recycler's own roof at the base centre does not close the lanes:
    // every place is out on the line and both sides of the enemy axis are held.
    Reset(d);view={};view.hasBase=true;view.enemyDir=Vector(1,0,0);terrain=14;
    bool out=true,left=false,right=false;
    for(int slot=0;slot<2*kNUM_PICKET_SLOTS;++slot) {
        const Vector p=d.PicketPlace(view,slot);
        out=out&&DistanceXZ(p,view.basePos)>=250.0f&&p.x>0;
        left=left||p.z>100.0f;right=right||p.z<-100.0f;
    }
    Check(out&&left&&right,"the recycler's roof under the base centre does not keep pickets home or on one side");
    terrain=15;
    bool held=true;
    for(int slot=0;slot<2*kNUM_PICKET_SLOTS;++slot) held=held&&DistanceXZ(d.PicketPlace(view,slot),view.basePos)<60.0f;
    Check(held,"a base on a real mesa still sends no picket down its cliff");
    terrain=0;
}
#if !defined(VRV_DEFENSE_TRACE) && !defined(VRV_LEGACY_DEFENSE_SOURCE)
// T-1096: a base turret holds the side the enemy's road leaves the base by,
// and never takes a post the engine reaches only by a detour across the map.
static bool EnemyGoal(const Vector &to) { return DistanceXZ(to,Vector(2000,0,0))<50.0f; }
static void Line(const Vector &from,const Vector &to,std::vector<float> &xz) { xz={from.x,from.z,to.x,to.z}; }
static bool RoadNorth(const Vector &from,const Vector &to,std::vector<float> &xz,int &type) {
    type=0;
    if(EnemyGoal(to)) xz={0,0, 0,400, 800,400, 2000,0}; // Out of the base northward, round a ridge.
    else Line(from,to,xz);
    return true;
}
static bool NorthIsDetour(const Vector &from,const Vector &to,std::vector<float> &xz,int &type) {
    type=0;
    if(EnemyGoal(to) || to.z<0.0f) Line(from,to,xz);
    else xz={from.x,from.z, 900,900, to.x,to.z}; // The engine goes round the far side of the map.
    return true;
}
static bool AllDetours(const Vector &from,const Vector &to,std::vector<float> &xz,int &type) {
    type=0;
    if(EnemyGoal(to)) Line(from,to,xz);
    else xz={from.x,from.z, 900,900, to.x,to.z};
    return true;
}
static bool BadPaths(const Vector &from,const Vector &to,std::vector<float> &xz,int &type) {
    type=3; Line(from,to,xz); return true; // BAD_PATH: the engine's line through the obstruction.
}
static void TestRoadFront() {
    UnitDefense d;
    Reset(d);
    Check(d.StartBaseTurret(2,40),"with no engine route a base turret still takes a post");
    const Vector straight=objects[2].where;
    Check(straight.x>fabsf(straight.z),"with no engine route the post faces the straight bearing to the enemy base");
    Reset(d);routeScript=RoadNorth;
    Check(d.StartBaseTurret(2,40),"a base turret takes a post when the enemy's road leaves northward");
    Check(objects[2].where.z>fabsf(objects[2].where.x),
        "the post holds the side the enemy's road leaves the base by, not the straight bearing");
    Reset(d);routeScript=BadPaths;
    Check(d.StartBaseTurret(2,40)&&DistanceXZ(objects[2].where,straight)<0.01f,
        "BAD_PATH from the engine keeps the straight-line plan");
    Reset(d);routeScript=NorthIsDetour;
    Check(d.StartBaseTurret(2,40),"a base turret still takes a post when its best posts are detours");
    Check(objects[2].where.z<0.0f,"a post the engine reaches only round the far side of the map is passed over");
    Check(routeCalls<=1+12,"the engine route is asked for at most the twelve best posts");
    Reset(d);routeScript=AllDetours;objects[2].cmd=CMD_FOLLOW;
    Check(!d.StartBaseTurret(2,40)&&objects[2].cmd==CMD_FOLLOW,
        "with every post a detour the turret keeps its order instead of crossing the map");
}
// T-1095: Defend holds the own half of the field; standing defences that
// hold it move the line on toward the enemy base. Secure Pools with no pool
// left free closes the enemy base instead of going home.
static void TestDefendReach() {
    using vrv::defendreach::Post; using vrv::defendreach::Reach;
    Check(Reach(0,0,1,0,700,1600,nullptr,0)==700,"no standing defence: Defend reaches mid-map at most");
    std::vector<Post> line;
    for(int i=0;i<6;++i) line.push_back({300.0f+70.0f*i,(i%2)?60.0f:-60.0f}); // 300..650 m, each next to the last
    const float out=sqrtf(650.0f*650.0f+60.0f*60.0f)+vrv::defendreach::kSTEP;
    Check(fabsf(Reach(0,0,1,0,700,1600,line.data(),6)-out)<0.5f,"six linked defences out to 650 m move the line one step past them");
    Check(Reach(0,0,1,0,700,1600,line.data(),5)==700,"five are a thin line: mid-map stays the limit");
    Check(Reach(0,0,1,0,700,760,line.data(),6)==760,"the line stops at the edge of the enemy base's ground");
    std::vector<Post> behind=line; for(auto &p:behind) p.x=-p.x;
    Check(Reach(0,0,1,0,700,1600,behind.data(),6)==700,"defences behind the base hold no front");
    std::vector<Post> lone=line; lone[5]={1200,0};
    Check(Reach(0,0,1,0,700,1600,lone.data(),6)==700,"a lone tower far out holds nothing and does not drag the line");
    std::vector<Post> shortLine; for(int i=0;i<8;++i) shortLine.push_back({150.0f+35.0f*i,(i%2)?50.0f:-50.0f});
    Check(Reach(0,0,1,0,700,1600,shortLine.data(),8)==700,"a line that stops short of mid-map keeps mid-map");
    // In play: the base at 0, the enemy base 2000 m east (mid-map 700 m).
    UnitDefense d;
    auto towers=[&](int n) {
        Reset(d);
        for(int i=0;i<n;++i) {
            const Handle t=40+i; objects[t].team=1; objects[t].cls="CLASS_TURRET"; objects[t].pos=Vector(line[i].x,0,line[i].z);
            d.m_Gun[d.m_NumGuns++]={t,1,objects[t].pos}; // the scan snapshot sees them
        }
        Check(d.StartBaseTurret(2,100),"Defend 100 % behind a line of towers takes a post");
        return DistanceXZ(Vector(d.m_Turret[0].x,0,d.m_Turret[0].z),objects[3].pos);
    };
    const float thin=towers(5);
    Check(thin>600.0f && thin<=700.0f+1.0f,"behind five towers the post stands out at mid-map, never past it");
    const float held=towers(6);
    Check(held>700.0f+1.0f && held<=out+1.0f,"six towers holding the own half move the next post past mid-map, one step past the line");
    Check(d.m_Turret[0].x<2000.0f-400.0f,"the late post still keeps out of the enemy base's ground");
    // Secure Pools: the only pool carries our extractor.
    for(int i=0;i<6;++i) objects[40+i].team=0;
    for(int mode=UnitDefense::SECURE_SIDE;mode<=UnitDefense::SECURE_MID;++mode) {
        Reset(d); d.SetSecureMode(1,mode);
        objects[20].team=1; objects[20].cls="CLASS_EXTRACTOR"; objects[20].pos=objects[10].pos;
        d.m_NumScavEntries=1; d.m_ScavEntry[0].h=20; d.m_ScavEntry[0].team=1; d.m_ScavEntry[0].deployed=true; d.m_ScavEntry[0].pos=objects[20].pos;
        Secure(d,true);
        Check(d.m_Turret[0].job==TURRET_RING_MOVING && d.m_Turret[0].pool==4,
            "every pool taken: Secure Pools sends the turret to a post round the enemy base");
        Check(strstr(lastMessage,"close the enemy base")!=NULL,"the owner is told the turrets close the enemy base");
    }
    // The enemy holds more of the pools: they are not secured yet.
    Reset(d); d.SetSecureMode(1,UnitDefense::SECURE_SIDE);
    objects[20].team=1; objects[20].cls="CLASS_EXTRACTOR"; objects[20].pos=objects[10].pos;
    d.m_NumScavEntries=3; d.m_ScavEntry[0].h=20; d.m_ScavEntry[0].team=1; d.m_ScavEntry[0].deployed=true; d.m_ScavEntry[0].pos=objects[20].pos;
    for(int i=0;i<2;++i) {
        const Handle pool=12+i, ext=21+i; const Vector at(1750.0f,0,i?250.0f:-250.0f);
        objects[pool].team=1; objects[pool].pos=at; d.m_Deposit[1+i]=pool;
        objects[ext].team=2; objects[ext].cls="CLASS_EXTRACTOR"; objects[ext].pos=at;
        d.m_ScavEntry[1+i].h=ext; d.m_ScavEntry[1+i].team=2; d.m_ScavEntry[1+i].deployed=true; d.m_ScavEntry[1+i].pos=at;
    }
    d.m_NumDeposits=3; Secure(d,true);
    Check(d.m_Turret[0].job!=TURRET_RING_MOVING,"with the enemy holding more pools the turret does not go round the enemy base");
    // A free pool under enemy guns is not taken yet: Defend waits for it.
    Reset(d); d.SetSecureMode(1,UnitDefense::SECURE_SIDE); objects[10].pos=Vector(1800,0,0);
    Secure(d,true);
    Check(d.m_Turret[0].job!=TURRET_RING_MOVING,"a free pool still under enemy guns keeps the turret off the enemy base");
}
#endif
// Heavy units repositioning (FormationPlace / flank / transit CMD_GO) continue
// firing at clear in-reach enemies while driving, every simulation check.
static void TestHeavyMoveFire(UnitDefense &d, UnitDefense::TeamView &view) {
    Reset(d);
    objects[5].team=0;
    objects[1].team=1;objects[1].cls="CLASS_ASSAULTTANK";objects[1].pos=Vector(0,0,0);objects[1].weaponRange=180;
    objects[2].team=1;objects[2].cls="CLASS_ASSAULTTANK";objects[2].pos=Vector(0,0,2); // crowds heavy 1 -> FormationPlace CMD_GO
    objects[20].team=2;objects[20].cls="CLASS_WINGMAN";objects[20].pos=Vector(120,0,0);
    auto& u0=d.m_Unit[0];u0={};u0.h=1;u0.job=true;u0.heavy=1;u0.role=ROLE_GUARD;u0.state=STATE_RESPOND;u0.target=20;
    auto& u1=d.m_Unit[1];u1={};u1.h=2;u1.job=true;u1.heavy=1;u1.role=ROLE_GUARD;u1.state=STATE_PATROL;
    d.m_NumUnits=2;d.m_NumFoes=1;d.m_Foe[0]={20,2,objects[20].pos,false};
    view={};view.hasBase=true;view.basePos=objects[3].pos;view.enemyDir=Vector(1,0,0);
    standFire=0;targetOf[1]=0;
    d.UpdateUnit(0,view,10);d.HeavyMoveFire();
    Check(objects[1].cmd==CMD_GO && targetOf[1]==20 && standFire==1,
        "a heavy defender stepping into spread formation (CMD_GO) fires simultaneously at its clear enemy");
    const int intermediate=d.m_Turn+2;
    d.m_NextTick=d.m_Turn+10;d.m_Turn=intermediate;d.Execute(intermediate,10);
    Check(objects[1].cmd==CMD_GO && standFire==2,
        "a heavy defender keeps firing on intermediate ticks while finishing its CMD_GO reposition");
    objects[6].team=1;objects[6].cls="CLASS_BUILDING";objects[6].pos=Vector(60,0,0);
    d.m_NumSoft=1;d.m_Soft[0]={6,1,objects[6].pos,false};
    targetOf[1]=0;d.HeavyMoveFire();
    Check(targetOf[1]==0,"a heavy unit on CMD_GO never fires through an allied building blocking its line");
    // T-1003: Walkers and Treaded keep firing during CMD_FOLLOW/CMD_FORMATION/CMD_DEFEND,
    // fall back to live scan when m_ScanTurn is stale, and do not drop active clear-lane
    // CMD_ATTACK just to shuffle into a wide FormationPlace berth when not overlapping.
    d.m_NumSoft=0;
    objects[1].cls="CLASS_WALKER";
    for(int cmd : {CMD_FOLLOW, CMD_FORMATION, CMD_DEFEND}) {
        objects[1].cmd=cmd;targetOf[1]=0;
        Check(d.ClearMoveTarget(1,20)==20,"Walker fires at clear threat during reposition command");
    }
    d.m_NumFoes=0;d.m_ScanTurn=0;d.m_Turn=50;d.m_TPS=10;
    objects[1].cls="CLASS_ASSAULTTANK";objects[1].cmd=CMD_FOLLOW;
    Check(d.ClearMoveTarget(1,0)==20,"Treaded unit falls back to live scan when defense scan is stale");
    Reset(d);
    objects[5].team=0;
    objects[1].team=1;objects[1].cls="CLASS_WALKER";objects[1].pos=Vector(0,0,0);objects[1].weaponRange=200;objects[1].cmd=CMD_ATTACK;objects[1].who=20;
    objects[2].team=1;objects[2].cls="CLASS_WALKER";objects[2].pos=Vector(0,0,18); // inside 33m berth, NOT overlapping (<12m)
    objects[20].team=2;objects[20].cls="CLASS_ASSAULTTANK";objects[20].pos=Vector(140,0,0);
    u0={};u0.h=1;u0.job=true;u0.heavy=1;u0.role=ROLE_GUARD;u0.state=STATE_RESPOND;u0.target=20;u0.orderCmd=CMD_ATTACK;u0.orderWho=20;
    u1={};u1.h=2;u1.job=true;u1.heavy=1;u1.role=ROLE_GUARD;u1.state=STATE_RESPOND;u1.target=20;u1.orderCmd=CMD_ATTACK;u1.orderWho=20;
    d.m_NumUnits=2;d.m_NumFoes=1;d.m_Foe[0]={20,2,objects[20].pos,false};
    d.UpdateUnit(0,view,10);
    Check(objects[1].cmd==CMD_ATTACK && objects[1].who==20,
        "non-overlapping Walker actively firing at a clear in-range enemy does not drop Attack for slow formation shuffling");
    // Secure heavy unit attacking enemy extractor (STATE_PATROL, target via U.post / GetCurrentWho) also keeps Attack.
    u0.role=ROLE_SECURE;u0.state=STATE_PATROL;u0.post=20;u0.target=0;objects[1].cmd=CMD_ATTACK;objects[1].who=20;
    d.UpdateUnit(0,view,10);
    Check(objects[1].cmd==CMD_ATTACK && objects[1].who==20,
        "non-overlapping Secure Walker actively attacking an enemy extractor does not drop Attack for formation shuffling");
}
int main() {
    {
        auto *openingStorage=new UnitDefense;auto &opening=*openingStorage;
        Reset(opening);opening.m_NumScavEntries=0;objects[2].cmd=CMD_HUNT;
        opening.StartTurrets(1);
        Check(lastMessage[0]=='\0',"normal opening with no outlying extractor does not emit automatic Defend Pools complaints");
        delete openingStorage;
    }
    TestDryWithdraw();
    TestAdaptiveDefend();
    // T-1096 scenarios emit commands the git HEAD source plans differently;
    // the differential trace compares legacy and current line by line.
#if !defined(VRV_DEFENSE_TRACE) && !defined(VRV_LEGACY_DEFENSE_SOURCE)
    TestRoadFront();
    TestDefendReach();
#endif
    UnitDefense d; UnitDefense::TeamView view={};
    {
        Reset(d);objects[1].cls="CLASS_WINGMAN";
        objects[4].pos=Vector(600,0,0);objects[5].team=0;
        const Vector goal(1200,0,0);Vector via;
        Check(!d.SecurePoolSafe(1,objects[1].pos,goal,10,UnitDefense::SECURE_AGGRESSIVE,true),
            "Secure combat routes cannot cross the hostile recycler exclusion zone");
        Check(d.SecureRoute(1,objects[1].pos,goal,10,via,UnitDefense::SECURE_AGGRESSIVE,true) &&
            (via.x!=0 || via.z!=0) &&
            d.SecurePoolSafe(1,objects[1].pos,via,10,UnitDefense::SECURE_AGGRESSIVE,true) &&
            d.SecurePoolSafe(1,via,goal,10,UnitDefense::SECURE_AGGRESSIVE,true),
            "a scout or tank takes a safe flank around an enemy base to reach an outer pool");
        terrain=10;
        Check(!d.BeginSecureUnit(0,4,-1,goal),
            "perimeter fallback never delegates a route through an enemy base to native pathfinding");
        Reset(d);objects[1].cls="CLASS_WINGMAN";objects[10].pos=Vector(1950,0,0);
        objects[11].team=1;objects[11].cls="CLASS_DEPOSIT";objects[11].pos=Vector(1400,0,650);
        d.m_NumDeposits=2;d.m_Deposit[1]=11;
        objects[5].cls="CLASS_TURRET";objects[5].weaponRange=250;objects[5].pos=Vector(1920,0,0);
        d.m_NumGuns=1;d.m_Gun[0]={5,2,objects[5].pos};Secure(d,false);
        Check(d.m_Unit[0].role==ROLE_SECURE && d.m_Unit[0].post==11,
            "Secure rejects a fortified forward pool and selects a reachable outer pool");
        Reset(d);objects[1].cls="CLASS_WINGMAN";d.m_Unit[0].role=ROLE_SECURE;d.m_Unit[0].job=true;
        objects[4].pos=objects[5].pos=Vector(300,0,0);objects[4].cls="CLASS_SCAVENGER";
        objects[5].cls="CLASS_TURRET";objects[5].weaponRange=200;
        d.m_NumGuns=1;d.m_Gun[0]={5,2,objects[5].pos};d.GiveAttack(0,4);
        Check(objects[1].cmd!=CMD_ATTACK,"a lone Secure unit cannot pursue an extractor into its protecting tower");
        d.m_Unit[0].state=STATE_RESPOND;d.m_Unit[0].target=4;
        d.m_Unit[0].post=10;d.m_Unit[0].slot=0;objects[10].pos=Vector(-400,0,0);
        d.m_Unit[0].orderCmd=CMD_ATTACK;d.m_Unit[0].orderWho=4;Attack(1,4,0);
        d.UpdateSecureUnit(0,view,10);
        Check(objects[1].cmd!=CMD_ATTACK,"Secure also interrupts an existing pursuit when the target becomes tower-protected");
        d.m_NumFoes=2;
        for(int i=0;i<2;++i) {objects[6+i].team=1;objects[6+i].cls="CLASS_WINGMAN";objects[6+i].pos=Vector(0,0,20.0f*i);
            d.m_Foe[i]={6+i,1,objects[6+i].pos,false};}
        d.GiveAttack(0,4);Check(objects[1].cmd==CMD_ATTACK,"Secure may attack a protected target with sufficient nearby combat support");
        // T-995: A gun spire behind a ridge (!TerrainView) does not block attacking a nearby enemy harvester,
        // and Secure units engage nearby unguarded enemy harvesters within 145m.
        Reset(d);objects[1].cls="CLASS_WINGMAN";objects[1].pos=Vector(0,0,0);
        d.m_Unit[0].role=ROLE_GUARD;d.m_Unit[0].job=true;
        objects[4].pos=Vector(80,0,0);objects[4].cls="CLASS_SCAVENGER";objects[4].team=2;
        objects[5].pos=Vector(260,0,0);objects[5].cls="CLASS_TURRET";objects[5].team=2;objects[5].weaponRange=240;
        d.m_NumGuns=1;d.m_Gun[0]={5,2,objects[5].pos};
        terrain=4; // Ridge blocks line of sight between gun spire and valley harvester.
        d.GiveAttack(0,4);
        Check(objects[1].cmd==CMD_ATTACK,"a gun spire screened by terrain does not stop a unit from attacking a nearby enemy harvester");
        terrain=0;
        Reset(d);objects[1].cls="CLASS_WINGMAN";objects[1].pos=Vector(0,0,0);
        d.m_Unit[0].role=ROLE_SECURE;d.m_Unit[0].job=true;d.m_Unit[0].post=10;d.m_Unit[0].slot=0;
        objects[10].pos=Vector(-400,0,0);
        objects[4].pos=Vector(80,0,0);objects[4].cls="CLASS_SCAVENGER";objects[4].team=2;
        d.m_NumFoes=1;d.m_Foe[0]={4,2,objects[4].pos,true};
        d.UpdateSecureUnit(0,view,10);
        Check(objects[1].cmd==CMD_ATTACK && objects[1].who==4,"Secure unit attacks a nearby unguarded enemy harvester within 145m");
        Reset(d);objects[1].cls="CLASS_WINGMAN";d.m_NumDeposits=0;Secure(d,false);
        Check(d.m_Unit[0].slot<0,"a clear enemy perimeter still receives a Secure patrol");
        const Vector center=d.SecureUnitCenter(d.m_Unit[0]);
        bool clear=true;
        for(int quarter=0;quarter<4;++quarter) {
            const float angle=quarter*1.57079633f;
            const Vector point(center.x+(kPATROL_RADIUS+15)*sinf(angle),0,center.z+(kPATROL_RADIUS+15)*cosf(angle));
            clear=clear && d.SecurePoolSafe(1,center,point,4,UnitDefense::SECURE_AGGRESSIVE,true);
        }
        Check(clear,"the whole perimeter patrol circle stays outside the hostile producer envelope");
        // T-1080: the secure safety replay reads threat eligibility from the
        // per-turn snapshot instead of native queries for every candidate.
        Reset(d);
        objects[1].cls="CLASS_WINGMAN"; objects[1].pos=Vector(0,0,0);
        for(int i=0;i<24;++i) {
            objects[100+i].team=2; objects[100+i].cls="CLASS_WINGMAN";
            objects[100+i].pos=Vector(300.0f+3.0f*i,0,600.0f);
        }
        static_cast<ScanFixture&>(d).ScanNow();
        const int b0=buildingReads,p0=poweredReads,a0=alliedReads,s0=slotReads;
        for(int i=0;i<50;++i)
            d.SecurePoolSafe(1,Vector(0,0,0),Vector(700.0f+7.0f*i,0,0),10,UnitDefense::SECURE_SIDE,false,false);
        if constexpr(HasThreatSnapshot<UnitDefense>::value) {
            const int eligibility=(buildingReads-b0)+(poweredReads-p0)+(alliedReads-a0)+(slotReads-s0);
            Check(eligibility<=4,"50 safety replays reuse the per-turn threat snapshot instead of native eligibility reads");
        }
        Reset(d);edgePath={-600,-600,600,-600,600,600,200,600,200,-200,-200,-200,-200,600,-600,600};
        const Vector left(-400,0,300),right(400,0,300);
        Check(DefenseArea().Inside(left)&&DefenseArea().Inside(right),"concave map regression starts and ends on playable ground");
        Check(!CraftTravelGround(left,right),"craft routes cannot cut across the outside of a concave edge_path");
        Reset(d);edgePath={-300,-300,300,300};
        objects[20].team=objects[21].team=1;objects[20].pos=Vector(400,0,0);objects[21].pos=Vector(-200,0,0);
        d.m_NumPods=2;d.m_Pod[0]={20,objects[20].pos,true,true};d.m_Pod[1]={21,objects[21].pos,true,true};
        bool depot=false;
        Check(d.RepairSpot(1,Vector(250,0,0),750,depot,true,false)==21,
            "resupply ignores a nearer pod outside the playable edge_path");
        Reset(d);edgePath={-300,-300,300,300};objects[1].pos=Vector(400,0,0);d.BeginDefend(0);
        d.UpdateUnit(0,view,10);
        Check(objects[1].cmd==CMD_GO && DefenseArea().Inside(objects[1].where),
            "an autonomous craft that native navigation took out of bounds is directed back inside");
    }
    Reset(d);objects[3].cls="CLASS_BUILDING";CpuLayoutFixture planner;
    const std::string basePlan="[Plan1]\nplanType=\"BaseBuildMinimums\"\nbuildType1=\"tower\"\nbuildType2=\"factory\"\n";
    layoutFiles["test.aip"]=vrv::layout::ProjectAip(basePlan,1);
    Check(planner.PrepareBaseLayout(0,"test.aip")&&sitePaths.size()==2,"production CPU planner publishes a complete set of AIP buildLoc paths");
    Check(sitePaths[vrv::layout::SiteName("tower",1)].x>0&&sitePaths[vrv::layout::SiteName("factory",1)].x<0,
        "production CPU planner places defenses toward the actual enemy recycler and production behind home");
    playerOf[4]=7;objects[7].team=4;objects[7].pos=Vector(0,0,-300);
    {const Vector front=planner.BaseFront(1,Vector());
     Check(front.x>0.99f,"the base faces the nearest enemy recycler, not an enemy player flying closer");}
    playerOf[4]=0;objects[7].team=0;
    const auto acceptedPaths=sitePaths;terrain=2;
    Check(!planner.PrepareBaseLayout(0,"test.aip")&&sitePaths.size()==acceptedPaths.size()&&
        sitePaths[vrv::layout::SiteName("tower",1)].x==acceptedPaths.at(vrv::layout::SiteName("tower",1)).x,
        "failed native layout re-evaluation preserves previously accepted waypoints");
    terrain=5;Check(planner.PrepareBaseLayout(0,"test.aip")&&sitePaths[vrv::layout::SiteName("factory",1)].x<=0,
        "a CPU base backed onto a cliff places production on a safe flank instead of discarding its logical layout");
    Reset(d);std::vector<Vector> foundations={Vector()};Vector site;
    {
        const std::string plan="[Plan6]\nplanType=\"BaseBuildMinimums\"\nbuildType1=\"fbdowe_vsr\"\n";
        const auto path=vrv::layout::SiteName("fbdowe_vsr",1);
        Reset(d);layoutFiles["dower.aip"]=vrv::layout::ProjectAip(plan,1);
        Check(planner.PrepareBaseLayout(0,"dower.aip"),"Scion Dower receives its initial valid foundation");
        const Vector original=sitePaths[path];objects[20].team=1;objects[20].cls="CLASS_ARMORY";objects[20].pos=original;
        for(int turn=0;turn<5;++turn) {
            objects[4].pos=Vector(2000.0f,0,200.0f*turn);
            Check(planner.PrepareBaseLayout(0,"dower.aip") && DistanceXZ(sitePaths[path],original)<0.01f,
                "completed own Dower remains the AIP site instead of requesting a second armory elsewhere");
        }
        objects[20].team=2;
        Check(planner.PrepareBaseLayout(0,"dower.aip") && DistanceXZ(sitePaths[path],original)>50,
            "enemy armory does not satisfy the team's one Dower reservation");
        objects[20].team=0;
        Check(planner.PrepareBaseLayout(0,"dower.aip"),"destroyed armory releases its location for rebuilding");
        const Vector pending=sitePaths[path];
        objects[30].team=1;objects[30].cls="CLASS_CONSTRUCTIONRIG";objects[30].where=pending;
        objects[21].team=1;objects[21].cls="CLASS_BUILDING";objects[21].pos=Vector(pending.x+40,0,pending.z);
        for(int command:{CMD_GO,CMD_BUILD,CMD_DEPLOY,CMD_DROPOFF}) {
            objects[30].cmd=command;
            Check(planner.PrepareBaseLayout(0,"dower.aip") && DistanceXZ(sitePaths[path],pending)<0.01f,
                "a constructor's assigned or active foundation never moves during layout refresh");
        }
        objects[30].cmd=CMD_STOP;
        Check(planner.PrepareBaseLayout(0,"dower.aip") && DistanceXZ(sitePaths[path],pending)>50,
            "cancelled construction releases its reservation and retains building clearance");
    }
    Reset(d);
    for(int role=vrv::layout::DEFENSE;role<=vrv::layout::OTHER;++role) {
        Check(UnitDefense::BaseBuildingSite(Vector(),Vector(1,0,0),role,0,foundations,site),"logical CPU base site finds a clear flat foundation");
        Check(role==vrv::layout::DEFENSE?site.x>0:site.x<0,"CPU defenses face the enemy while production, power and tech stay behind");
        for(const Vector &other:foundations) Check(DistanceXZ(site,other)>=59.9f,"logical base layout preserves building clearance");
        foundations.push_back(site);
    }
    // An ISDF base as its AIP builds it, five power plants among the rest: each
    // copy takes the nearest free spot behind (seen in play: plants 180 m out
    // on the flanks and one in front of the base).
    {
        Reset(d);std::vector<Vector> built={Vector()};bool behind=true,compact=true;
        const int order[]={vrv::layout::FACTORY,vrv::layout::ARMORY,vrv::layout::SERVICE,vrv::layout::POWER,vrv::layout::POWER,
            vrv::layout::TECH,vrv::layout::POWER,vrv::layout::POWER,vrv::layout::OTHER,vrv::layout::POWER};
        for(int role:order) {
            Check(UnitDefense::BaseBuildingSite(Vector(),Vector(1,0,0),role,0,built,site),"every building of the base finds a foundation");
            behind=behind&&site.x<=-30.0f;
            if(role==vrv::layout::POWER) compact=compact&&fabsf(site.z)<=125.0f;
            built.push_back(site);
        }
        Check(behind,"every core building of the base stands behind the recycler's line");
        Check(compact,"the power plants stay within two lanes of the base's rear axis");
    }
    terrain=2;Check(!UnitDefense::BaseBuildingSite(Vector(),Vector(1,0,0),vrv::layout::DEFENSE,0,{},site),"no flat foundation declines layout rather than deforming a slope");
    Reset(d);edgePath={600,-600,600,600,-600,600};
    Check(!DefenseArea().Inside(Vector(-400,0,-400))&&DefenseArea().Inside(Vector(400,0,400)),
        "polygon edge_path rejects points outside its shape even inside its bounding rectangle");
    Reset(d); terrain=4; AiDispatch cpu; cpu.m_Unit[0]=2;cpu.m_UnitTeam[0]=1;cpu.m_Pools[0]=10;
    Check(!cpu.GotoTurret(0,Vector(300,80,0)),"CPU turret rejects a distant flat plateau behind a cliff");
    Vector cpuPool;randomChoice=0;
    Check(!cpu.PoolForTurret(0,cpuPool),"CPU pool station cannot use an unchecked cliff-top fallback");
    edgePath={-300,-300,300,300};
    Check(!cpu.GotoTurret(0,Vector(500,0,0)),"CPU turret rejects destinations outside playable edge_path");
    objects[2].cmd=CMD_GO;objects[2].where=Vector(300,80,0);randomChoice=1;cpu.CheckTurretTerrain(0);
    Check(objects[2].cmd!=CMD_GO||objects[2].where.x<=170,"active native/AIP turret order to a wall is cancelled or safely replanned");
    terrain=0;objects[2].cmd=CMD_GO;objects[2].where=Vector(100,0,0);cpu.CheckTurretTerrain(0);
    Check(objects[2].cmd==CMD_GO&&objects[2].where.x==100,"valid native/AIP turret movement remains in force");
    // A destination checked at the start stays in force while the turret
    // drives round: from a point on the way the straight line may cross a
    // ridge the route goes round (seen in play: turrets re-planned mid-route).
    Reset(d);terrain=6;{AiDispatch lane;lane.m_Unit[0]=2;lane.m_UnitTeam[0]=1;objects[2].pos=Vector(0,0,0);
        Check(lane.GotoTurret(0,Vector(200,0,0))&&objects[2].cmd==CMD_GO&&objects[2].where.x==200,"CPU turret takes an open lane");
        objects[2].pos=Vector(60,0,100);Vector probe;
        Check(!UnitDefense::ReachableGround(objects[2].pos,Vector(200,0,0),probe)||DistanceXZ(probe,Vector(200,0,0))>=1.0f,
            "the straight line from the detour crosses the ridge");
        lane.CheckTurretTerrain(0);
        Check(objects[2].cmd==CMD_GO&&objects[2].where.x==200,"a turret on its way keeps the destination checked at the start");
        objects[2].where=Vector(300,0,-300);objects[2].pos=Vector(0,0,0);lane.CheckTurretTerrain(0);
        Check(objects[2].cmd==CMD_GO&&objects[2].where.x==300,"a new AIP destination is checked again and kept when open");
        objects[2].pos=Vector(60,0,100);objects[2].where=Vector(200,0,-80);lane.CheckTurretTerrain(0);
        Check(objects[2].cmd!=CMD_GO||objects[2].where.x!=200||objects[2].where.z!=-80,"a new destination behind the ridge is still refused");}
    // T-1104: a computer hunter's scrap is a place to drive to, never the object
    // of its order: a Goto on the piece sent combat craft straight at loose scrap.
    Reset(d);{AiDispatch cpu;cpu.m_Unit[0]=2;cpu.m_UnitTeam[0]=6;cpu.m_NumUnits=1;objects[2].team=6;objects[2].pos=Vector(0,0,0);
        objects[2].cmd=CMD_NONE;objects[2].who=0;objects[10].team=0;objects[10].pos=Vector(300,0,-200);
        cpu.Hunt(0);
        Check(objects[2].cmd==CMD_GO&&objects[2].who==0,"a computer hunter's order never names the piece of scrap");
        Check(objects[2].where.x==300&&objects[2].where.z==-200,"the hunter drives to the scrap's ground (the fixture GroundNear keeps the point)");}
    // A computer turret fires only deployed: hit on its way, it stops to fight
    // at once, and once the fight is over it drives on to the same place.
    Reset(d);{AiDispatch cpu;cpu.m_Unit[0]=2;cpu.m_UnitTeam[0]=6;cpu.m_NumUnits=1;objects[2].team=6;objects[2].pos=Vector(0,0,0);
        objects[2].cmd=CMD_GO;objects[2].where=Vector(600,0,0);objects[9].team=1;objects[9].pos=Vector(120,0,0);
        Check(!cpu.TurretUnderFire(0,10),"an unhurt turret with nobody near drives on");
        shotAt[2]=101;shooterOf[2]=9;cpu.m_TurnCounter=10;
        Check(cpu.TurretUnderFire(0,10)&&objects[2].cmd==CMD_ATTACK&&objects[2].who==9,"hit on its way, the turret stops and fights the shooter");
        Check(cpu.m_TurretGoalSet[0]&&cpu.m_TurretGoal[0]==600,"it remembers where it was going");
        gameTime=120;cpu.m_TurnCounter=200;
        Check(cpu.TurretUnderFire(0,10)&&objects[2].cmd==CMD_ATTACK,"the fight goes on while the shooter is there");
        objects[9].team=0;gameTime=140;cpu.m_TurnCounter=220;
        Check(cpu.TurretUnderFire(0,10)&&objects[2].cmd==CMD_GO&&objects[2].where.x==600,"the shooter gone, it drives on to its place");
        Check(cpu.m_TurretFight[0]==0,"the fight is over");
        objects[10].team=1;objects[10].pos=Vector(250,0,0);nearestFoe=10;
        Check(cpu.TurretUnderFire(0,10)&&objects[2].cmd==CMD_NONE,"an enemy close but out of reach: it stops and deploys instead of driving into it");
        objects[2].cmd=CMD_FOLLOW;
        Check(!cpu.TurretUnderFire(0,10)&&cpu.m_TurretFight[0]==0,"another order ends the fight and is left alone");}
    Reset(d);view={};view.hasBase=true;view.enemyDir=Vector(1,0,0);
    view.fixedDefenses=3;const Vector ordinaryPicket=d.PicketPlace(view,0);
    view.fixedDefenses=4;const Vector boldPicket=d.PicketPlace(view,0);
    Check(boldPicket.x>ordinaryPicket.x+40,"each additional fixed defense gradually pushes combat pickets farther toward the enemy");
    for(int g=0;g<4;++g) {objects[100+g].team=1;objects[100+g].cls="CLASS_TURRET";objects[100+g].pos=Vector(-100,0,(g-2)*65.0f);d.m_Gun[g]={100+g,1,objects[100+g].pos};}
    d.m_NumGuns=4;Check(d.BaseFortifications(1,Vector())==4,"Gun Tower/Spire/Defender stationary turret class counts toward fortified base");
    Check(d.StartBaseTurret(2,100)&&objects[2].where.x>250,"fortified base expands new turret stations forward within accepted depth");
    objects[103].cls="CLASS_TURRETTANK";Check(d.BaseFortifications(1,Vector())==3,"mobile turret does not masquerade as a fourth fixed building");
    objects[103].cls="CLASS_TURRET";objects[103].team=2;Check(d.BaseFortifications(1,Vector())==3,"enemy emplacement does not count toward friendly fortification");
    objects[103].team=1;objects[103].pos=Vector(-1000,0,0);Check(d.BaseFortifications(1,Vector())==3,"distant outpost does not count as home-base protection");
    Reset(d);view={};view.hasBase=true;view.enemyDir=Vector(1,0,0);view.numPosts=view.numFarPosts=1;view.posts[0].h=10;view.posts[0].pos=objects[10].pos;
    for(int h=50;h<60;++h) {objects[h].team=1;d.StartDefend(h);}
    d.AssignRoles(1,view);int ordinaryGuards=0;for(int u=0;u<d.m_NumUnits;++u) if(d.m_Unit[u].role==ROLE_GUARD) ++ordinaryGuards;
    view.fixedDefenses=4;d.AssignRoles(1,view);int fortifiedGuards=0;for(int u=0;u<d.m_NumUnits;++u) if(d.m_Unit[u].role==ROLE_GUARD) ++fortifiedGuards;
    Check(fortifiedGuards>ordinaryGuards,"fortified home releases mobile base allocation to outlying economy defense");
    Reset(d);view={};view.hasBase=true;view.enemyDir=Vector(1,0,0);view.numPosts=view.numFarPosts=1;view.posts[0].h=10;view.posts[0].pos=objects[10].pos;
    for(int h=50;h<90;++h) {objects[h].team=1;d.StartDefend(h);}
    int previousGuards=-1;
    for(int guns=0;guns<=4;++guns) {
        view.fixedDefenses=guns;d.AssignRoles(1,view);int guards=0;
        for(int u=0;u<d.m_NumUnits;++u) if(d.m_Unit[u].role==ROLE_GUARD) ++guards;
        Check(guards>previousGuards,"each of the first four home emplacements progressively frees mobile defenders for unprotected economy");
        previousGuards=guards;
    }
    Reset(d);view={};view.numPosts=view.numFarPosts=5;std::vector<int> guardMembers;
    for(int p=0;p<5;++p) {objects[10+p].team=1;objects[10+p].pos=Vector(500.0f+100.0f*p,0,0);view.posts[p].h=10+p;view.posts[p].pos=objects[10+p].pos;view.posts[p].fixedDefenses=p;}
    for(int h=50;h<82;++h) {objects[h].team=1;d.StartDefend(h);const int u=d.m_NumUnits-1;d.m_Unit[u].role=ROLE_GUARD;guardMembers.push_back(u);}
    d.AssignPosts(guardMembers.data(),(int)guardMembers.size(),view);int zoneCounts[5]={};
    for(int u:guardMembers) for(int p=0;p<5;++p) if(d.m_Unit[u].post==view.posts[p].h) ++zoneCounts[p];
    Check(zoneCounts[0]>zoneCounts[1]&&zoneCounts[1]>zoneCounts[2]&&zoneCounts[2]>zoneCounts[3]&&zoneCounts[4]==0,
        "mobile guards are evenly weighted across zones by0/1/2/3/4 static defenses, with four needing no idle guards");
    view.posts[0].fixedDefenses=4;d.AssignPosts(guardMembers.data(),(int)guardMembers.size(),view);int remaining=0;
    for(int u:guardMembers) if(d.m_Unit[u].post==view.posts[0].h) ++remaining;
    Check(remaining==0,"new static coverage releases guards already assigned to that zone");
    view.posts[0].threat=5;d.AssignPosts(guardMembers.data(),(int)guardMembers.size(),view);int responders=0;
    for(int u:guardMembers) if(d.m_Unit[u].post==view.posts[0].h) ++responders;
    Check(responders>0,"an active attack restores help demand even at a fortified zone");
    Reset(d);view={};view.hasBase=true;view.fixedDefenses=1;view.numPosts=view.numFarPosts=1;view.posts[0].h=10;view.posts[0].pos=objects[10].pos;
    d.StartDefend(1);d.AssignRoles(1,view);
    Check(d.m_Unit[0].role==ROLE_GUARD,"even one emplacement lowers home priority for a lone defender when an unprotected outpost needs it more");
    // Two peers register the same craft in different orders (a join converts
    // handles, and each client enumerates its own objects). Roles, posts and
    // the patrol seat must still come out identical.
    {
        std::vector<Handle> forward={200,201,202,203,204,205,206,207};
        std::vector<Handle> reversed(forward.rbegin(),forward.rend());
        const auto a=DefendInOrder(forward), b=DefendInOrder(reversed);
        bool same=a.size()==b.size();
        for(size_t i=0;same&&i<a.size();++i) same=SameAssignment(a[i],b[i]);
        Check(same,"registration order cannot change a defend role, post or patrol seat");
        bool assigned=!a.empty();
        for(const Assignment &x:a) assigned=assigned&&(x.role!=ROLE_NONE);
        Check(assigned,"every craft of a defend cohort gets a role");
    }
    Reset(d); objects[2].cmd=CMD_HUNT; delayedGoto=true;
    Check(d.StartBaseTurret(2,40),"perimeter accepts a turret whose previous Defend Pools Hunt is still visible");
    const float assignedX=d.m_Turret[0].x,assignedZ=d.m_Turret[0].z;
    d.m_Turn+=2;d.StartTurrets(1);
    Check(d.m_Turret[0].job==TURRET_BASE_MOVING&&d.m_Turret[0].x==assignedX&&d.m_Turret[0].z==assignedZ,
        "old Hunt cannot replace perimeter Defend while the engine queues its Go To");
    d.m_Turn+=4*d.m_TPS;d.StartTurrets(1);
    Check(d.m_Turret[0].job!=TURRET_BASE_MOVING,"a later manual Hunt can still replace perimeter Defend");
    // Fresh from the factory, the engine gives a turret its way out again
    // after the job's own Go To (seen in play: every new turret's Defend
    // dropped, and the next turrets took the same free posts).
    // A computer's turret that gets no safe pool takes a Defend post of its
    // base, not Defend Pools (the owner saw a Hard computer's turret out by
    // the pools).
    Reset(d);objects[2].team=2;objects[2].pos=Vector(1900,0,60);objects[4].cls="CLASS_RECYCLER";
    d.ResumeTurretDefend(0);
    Check(d.m_Turret[0].job==TURRET_BASE_MOVING,"a computer turret without a pool takes its base's Defend");
    Reset(d);
    Check(d.StartBaseTurret(2,40),"a new turret takes perimeter Defend");
    const Vector station(d.m_Turret[0].x,0,d.m_Turret[0].z);
    objects[2].cmd=CMD_GO; objects[2].where=Vector(-400,0,-300);
    d.m_Turn+=d.m_TPS; d.UpdateTurret(0,10);
    Check(d.m_Turret[0].job==TURRET_NONE,"a Go To far elsewhere is the player's and ends the job at once");
    // T-161: shot on its way, a turret stops where it is and deploys there
    // instead of driving on through the fire to its post.
    Reset(d);
    Check(d.StartBaseTurret(2,40),"a new turret takes a post to drive to");
    {
        const Vector post(d.m_Turret[0].x,0,d.m_Turret[0].z);
        const Vector onTheWay(0.5f*post.x,0,0.5f*post.z);
        objects[2].pos=onTheWay; objects[2].cmd=CMD_GO; objects[2].where=post;
        d.m_Turret[0].orderCmd=CMD_GO; d.m_Turret[0].shotSeen=0;
        d.UpdateTurret(0,10);
        Check(fabsf(d.m_Turret[0].x-post.x)<0.01f&&fabsf(d.m_Turret[0].z-post.z)<0.01f,
            "an unhurt turret keeps driving to its post");
        objects[9].team=2; objects[9].pos=Vector(onTheWay.x+60.0f,0,onTheWay.z);
        shotAt[2]=1; shooterOf[2]=9;
        d.UpdateTurret(0,10);
        Check(fabsf(d.m_Turret[0].x-onTheWay.x)<0.01f&&fabsf(d.m_Turret[0].z-onTheWay.z)<0.01f,
            "shot on its way, the turret takes the ground it stands on as its post");
        Check(objects[2].cmd!=CMD_GO,"the dig-in stops the drive at once");
        objects[2].where=post; d.m_Turn+=10; d.UpdateTurret(0,10);
        Check(objects[2].cmd!=CMD_GO,"the dug-in turret does not drive on to the old post");
        d.m_Turn+=20*10; d.UpdateTurret(0,10);
        Check(objects[2].deployed,"the dug-in turret deploys where it stopped");
    }
    Reset(d);
    Check(d.StartBaseTurret(2,40),"a new turret takes perimeter Defend again");
    objects[2].cmd=CMD_GO; objects[2].where=Vector(objects[2].pos.x+25,0,objects[2].pos.z);
    d.m_Turn+=10*d.m_TPS; d.UpdateTurret(0,10);
    Check(d.m_Turret[0].job==TURRET_BASE_MOVING,"the way out of the factory, a Go To a few metres off, keeps the job");
    objects[2].cmd=CMD_NONE; d.m_Turn+=d.m_TPS; d.UpdateTurret(0,10);
    Check(d.m_Turret[0].job==TURRET_BASE_MOVING&&objects[2].cmd==CMD_GO&&fabsf(objects[2].where.x-station.x)<1.0f&&fabsf(objects[2].where.z-station.z)<1.0f,
        "out of the factory, the job sends it on to its post");
    Reset(d);
    Check(d.StartBaseTurret(2,10),"turret Defend accepts near-base depth");
    Check(DistanceSquared3(objects[2].where,objects[3].pos)<=85.1f*85.1f,"10 percent stays beside the recycler");
    std::vector<Vector> stations={objects[2].where};
    for(int h=50;h<52;++h) {
        objects[h].team=1; objects[h].cls="CLASS_TURRETTANK";
        Check(d.StartBaseTurret(h,10),"sequential turrets reserve distinct near-base positions");
        for(const Vector &p:stations) Check(DistanceSquared3(p,objects[h].where)>=55.0f*55.0f,"turret stations never bunch together");
        stations.push_back(objects[h].where);
    }
    d.m_Turn+=10; objects[2].pos=objects[2].where; objects[2].deployed=true;
    d.UpdateTurret(0,10);
    Check(d.m_Turret[0].job==TURRET_BASE_ON_STATION,"base turret settles without looking for a scrap pool");
    objects[2].cmd=CMD_FOLLOW; objects[2].who=1; d.UpdateTurret(0,10);
    Check(d.m_Turret[0].job==TURRET_NONE,"Follow me cancels perimeter Defend immediately");
    Reset(d); terrain=2; objects[2].cmd=CMD_FOLLOW;
    Check(!d.StartBaseTurret(2,100)&&objects[2].cmd==CMD_FOLLOW,"no safe terrain preserves previous manual order");
    Reset(d); terrain=1;
    Check(!d.StartBaseTurret(2,10)||objects[2].where.x<=20,"perimeter rejects an inaccessible flat ledge instead of filling the rear");
    Reset(d); terrain=4;
    objects[2].pos=Vector(520,80,0);
    objects[20].team=1; objects[20].cls="CLASS_FACTORY"; objects[20].pos=Vector(500,80,0);
    bases[1][DLL_TEAM_SLOT_FACTORY]=20;
    Check(d.StartBaseTurret(2,10) && d.m_Turret[0].pool==20 && objects[2].where.x>500,
        "a Guardian at a separate Forge defends the reachable factory perimeter on its side of the cliff");
    Reset(d); objects[20].team=1; objects[20].cls="CLASS_BUILDING"; objects[20].pos=Vector(70,0,0);
    Check(d.StartBaseTurret(2,10)&&DistanceSquared3(objects[2].where,objects[20].pos)>=38.0f*38.0f,"perimeter avoids a building footprint");
    Reset(d);
    Check(d.StartBaseTurret(2,100),"maximum depth finds safe unfortified perimeter");
    const float unfortified=DistanceXZ(objects[2].where,objects[3].pos);
    Reset(d);
    for(int g=0;g<8;++g) {
        const float a=g*0.78539816f;
        objects[100+g].team=1; objects[100+g].pos=Vector(200*cosf(a),0,200*sinf(a));
        d.m_Gun[g]={100+g,1,objects[100+g].pos};
    }
    d.m_NumGuns=8;
    Check(d.StartBaseTurret(2,100),"well protected base accepts an outer station");
    Check(DistanceXZ(objects[2].where,objects[3].pos)>unfortified+200,"balanced existing defenses allow useful outward expansion");
    // T-941: a line of guns alone, with no lane fully covered, still counts
    // as ground held and pushes the next station forward.
    Reset(d);
    for(int g=0;g<3;++g) {
        objects[100+g].team=1; objects[100+g].cls="CLASS_TURRET";
        objects[100+g].pos=Vector(-100,0,(g-1)*65.0f);
        d.m_Gun[g]={100+g,1,objects[100+g].pos};
    }
    d.m_NumGuns=3;
    Check(d.StartBaseTurret(2,100),"a gun line behind the base still accepts an outer station");
    Check(DistanceXZ(objects[2].where,objects[3].pos)>unfortified+120,"standing guns push the next station forward, not to the perimeter");
    Check(!d.NearEnemyBase(1,objects[2].where,320),"maximum depth never enters enemy base territory");
    Check(!d.StartBaseTurret(2,9)&&!d.StartBaseTurret(2,101),"out of range Deepness refuses without clamping to an unsafe order");
    Reset(d); bases[1][0]=0;
    Check(d.StartBaseTurret(2,40),"an empty team slot still finds the live recycler by object scan");
    Check(DistanceXZ(objects[2].where,objects[3].pos)<=220.0f,"the scanned recycler anchors the first Defend of the match");
    Reset(d); bases[1][0]=0; objects[3].team=0;
    Check(!d.StartBaseTurret(2,40),"a team with no recycler or factory at all refuses perimeter assignment");
    // A Thug owns its turrets, while the commander owns their shared base.
    Reset(d); objects[2].team=3; playerOf[3]=30; objects[30].team=3;
    Check(d.BaseAnchor(3,Vector())==3,"a baseless Thug uses the allied commander's recycler");
    int thugAccepted=0;
    for(int n=0;n<10;++n) {
        const Handle turret=200+n;
        objects[turret].team=3;objects[turret].cls="CLASS_TURRETTANK";
        if(d.StartBaseTurret(turret,100)) ++thugAccepted;
    }
    Check(thugAccepted==10,"all ten selected Thug turrets accept perimeter Defend at the allied base");
    Check(objects[200].team==3&&objects[200].cmd==CMD_GO,"allied-base Defend retains the Thug's ownership");
    bases[1][0]=0;
    Check(d.BaseAnchor(3,Vector())==3,"Thug base fallback scans an allied recycler before its team slot registers");
    objects[31].team=3;objects[31].cls="CLASS_FACTORY";objects[31].pos=Vector(200,0,0);
    Check(d.BaseAnchor(3,Vector())==31,"an owned scanned factory takes precedence over an allied recycler");
    objects[31].team=0;objects[3].team=0;
    objects[32].team=1;objects[32].cls="CLASS_FACTORY";bases[1][1]=32;
    Check(d.BaseAnchor(3,Vector())==32,"Thug Defend falls back to the allied factory after recycler loss");
    objects[32].team=0;
    Check(d.BaseAnchor(3,Vector())==0,"a Thug never anchors Defend at a hostile recycler");
    playerOf[3]=0;
    for(int bearing=0;bearing<8;++bearing) {
        Reset(d);
        const float angle=bearing*0.78539816f;
        objects[3].pos=objects[2].pos=Vector(-400,0,300);
        objects[4].pos=Vector(-400+1800*cosf(angle),0,300+1800*sinf(angle));
        objects[6].team=3; bases[3][0]=6; objects[6].pos=Vector(-400-200*cosf(angle),0,300-200*sinf(angle));
        std::vector<Vector> frontStations;
        for(int n=0;n<8;++n) {
            const Handle turret=n?50+n:2;
            objects[turret].team=1; objects[turret].cls="CLASS_TURRETTANK"; objects[turret].pos=objects[3].pos;
            Check(d.StartBaseTurret(turret,40),"a group of eight turrets finds layered front stations");
            const Vector p(objects[turret].where);
            Check((p.x+400)*cosf(angle)+(p.z-300)*sinf(angle)>0,"all stations face the enemy for every compass bearing");
            for(const Vector &prior:frontStations) Check(DistanceXZ(p,prior)>=54.9f,"front station reservations retain spacing");
            frontStations.push_back(p);
        }
    }
    Reset(d); objects[4].team=0; objects[6].team=2; bases[2][1]=6; objects[6].pos=Vector(0,0,-1600);
    Check(d.StartBaseTurret(2,40)&&objects[2].where.z<0,"destroyed recycler falls back to the enemy factory bearing");
    Reset(d); objects[7].team=4; bases[4][0]=7; objects[7].pos=Vector(0,0,-1100);
    Check(d.StartBaseTurret(2,40)&&objects[2].where.z<0,"nearest hostile base defines the defense front in a multi-CPU match");
    Reset(d); edgePath={-300,-300,300,300}; objects[3].pos=objects[2].pos=Vector(0,0,220); objects[4].pos=Vector(2000,0,220);
    Check(d.StartBaseTurret(2,100)&&DefenseArea().Inside(objects[2].where),"edge_path limits stations inside larger terrain bounds");
    Check(objects[2].where.x>0,"a base beside the map edge still deploys toward the enemy");
    Reset(d); terrain=4;
    objects[20].team=1; objects[20].cls="CLASS_BUILDING"; objects[20].pos=Vector(-200,0,0);
    Check(!d.StartBaseTurret(2,100)||objects[2].where.x<=170,"long approaches never select a cliff-top plateau");
    Reset(d); d.StartBaseTurret(2,40); d.m_Turn+=10;
    d.m_Turret[0].x=-150; d.m_Turret[0].z=0; objects[2].where=Vector(-150,0,0);
    d.UpdateTurret(0,10);
    Check(d.m_Turret[0].job==TURRET_BASE_MOVING&&objects[2].where.x>0,"legacy rear-facing Defend is replanned after load");
    d.m_Turn+=10; edgePath={-300,-300,300,300};
    d.m_Turret[0].x=600; objects[2].where=Vector(600,0,0); d.UpdateTurret(0,10);
    Check(d.m_Turret[0].job==TURRET_BASE_MOVING&&DefenseArea().Inside(objects[2].where),"legacy out-of-bounds Defend is replanned inside edge_path");
    d.m_Turn+=10; objects[4].pos=Vector(0,0,-1800); d.UpdateTurret(0,10);
    Check(objects[2].where.z<0,"moving enemy base causes a now-rear-facing station to be reassigned");
    d.m_Turn+=10; objects[2].where=Vector(-700,0,0); d.UpdateTurret(0,10);
    Check(d.m_Turret[0].job==TURRET_NONE&&objects[2].where.x==-700,"manual Go To wins over automatic front and boundary recovery");
    Reset(d); view={}; view.hasBase=true; view.enemyDir=Vector(1,0,0);
    for(int slot=0;slot<30;++slot) {
        const Vector p=d.PicketPlace(view,slot);
        Check(p.x>0&&DefenseArea().Inside(p),"every combat picket slot is on the enemy side and inside the map");
    }
    terrain=4;
    for(int slot=0;slot<10;++slot) {
        const Vector p=d.PicketPlace(view,slot);
        Check(p.x<=170&&DefenseTravelGround(view.basePos,p),"distant picket cannot climb a flat plateau behind a cliff");
    }
    Reset(d); edgePath={-300,-300,300,300}; view={}; view.hasBase=true; view.basePos=Vector(0,0,220); view.enemyDir=Vector(1,0,0);
    objects[1].pos=view.basePos; d.BeginDefend(0); d.m_Unit[0].role=ROLE_PICKET;
    d.GiveGoto(0,Vector(-100,0,700)); d.m_Quiet=true; d.m_Unit[0].nextPatrol=100000;
    d.UpdateUnit(0,view,10);
    Check(DefenseArea().Inside(objects[1].where)&&objects[1].where.x>=0,"quiet loaded defender replaces a rear/out-of-bounds Go To immediately");
    Reset(d); d.SetSecureMode(1,UnitDefense::SECURE_MID); objects[10].pos=Vector(900,0,0);
    Secure(d,true); const Vector held(d.m_Turret[0].x,0,d.m_Turret[0].z); const int acceptedSlot=d.m_Turret[0].slot;
    objects[2].pos=held; objects[2].deployed=true; objects[2].cmd=CMD_NONE; d.UpdateTurret(0,10);
    d.SetSecureMode(1,UnitDefense::SECURE_SIDE); d.SetTurretSecureShare(10); d.m_NumDeposits=0;
    d.m_Turn+=100; d.UpdateTurret(0,10);
    Check(d.m_Turret[0].job==TURRET_SECURE_ON_STATION&&d.m_Turret[0].slot==acceptedSlot&&
        d.m_Turret[0].x==held.x&&d.m_Turret[0].z==held.z,"settled Secure turret retains its accepted mode when menu mode/share or candidate list changes");
    objects[2].cmd=CMD_HUNT; d.StartTurrets(1); d.UpdateTurret(0,10);
    Check(d.m_Turret[0].job==TURRET_SECURE_ON_STATION,"native Hunt left on a deployed turret cannot steal a held Secure station");
    Reset(d); d.StartBaseTurret(2,85); const int acceptedDepth=d.m_Turret[0].slot;
    const Vector baseHeld(d.m_Turret[0].x,0,d.m_Turret[0].z);
    objects[2].pos=baseHeld; objects[2].deployed=true; objects[2].cmd=CMD_NONE; d.m_Turn+=10;
    d.SetSecureMode(1,UnitDefense::SECURE_AGGRESSIVE); d.UpdateTurret(0,10);
    Check(d.m_Turret[0].job==TURRET_BASE_ON_STATION&&d.m_Turret[0].slot==acceptedDepth&&d.m_Turret[0].x==baseHeld.x&&
        d.m_Turret[0].z==baseHeld.z,"settled Defend keeps its accepted depth independently of current Secure settings");
    for(int previous : {CMD_GO,CMD_ATTACK,CMD_FOLLOW,CMD_HUNT}) {
        Reset(d); delayedStop=true; objects[1].cmd=previous;objects[1].who=4;objects[1].where=Vector(100,0,0);
        Check(d.StartDefend(1),"Defend starts while the engine still reports its previous order");
        d.m_Turn+=2;
        Check(d.CheckOrders(0),"first Defend controller pass survives the queued Stop handoff");
        Check(d.CheckOrders(0),"another unit forcing a second scan cannot cancel an unacknowledged starting order");
        d.m_Turn+=d.m_TPS;
        Check(!d.CheckOrders(0),"handoff grace expires and cannot suppress later manual orders");
        d.GiveGoto(0,Vector(300,0,0));
        Check(d.CheckOrders(0),"controller accepts its first real Defend destination");
        objects[1].where=Vector(900,0,0);
        Check(!d.CheckOrders(0),"a subsequent manual Go To still cancels Defend immediately");
    }
    // T-742: the engine's own Attack steps aside with a target-less Go To for
    // a second or two (probe gotowhere, 11.11.2026); Defend keeps its job.
    for(int net=0;net<2;++net) {
        Reset(d); network=net!=0; objects[1].pos=Vector(0,0,0); objects[4].pos=Vector(110,0,0);
        Check(d.StartDefend(1),"T-742: Defend starts"); d.m_Turn+=2*d.m_TPS;
        d.m_Unit[0].state=STATE_RESPOND; d.m_Unit[0].target=4; d.GiveAttack(0,4);
        Check(d.CheckOrders(0),"T-742: Defend's Attack is its own");
        objects[1].cmd=CMD_GO; objects[1].who=0; objects[1].where=Vector(-20,0,-25);
        Check(d.CheckOrders(0),"T-742: the engine's target-less step during Defend's Attack keeps the job");
        Check(d.IsAutonomousOrder(1,CMD_GO,0),"T-742: other modules see the step as Defend's");
        UnitDefense::TeamView home={}; home.hasBase=true; home.basePos=objects[3].pos;
        d.m_Unit[0].respondBase=true; d.m_Unit[0].flankUntil=0; d.UpdateUnit(0,home,10);
        Check(objects[1].cmd==CMD_GO && objects[1].who==0,"T-742: Defend lets the engine's step run instead of a new Attack");
        objects[1].where=Vector(-150,0,-150); d.m_Unit[0].flankUntil=0; d.UpdateUnit(0,home,10);
        Check(objects[1].cmd==CMD_ATTACK && objects[1].who==4 && d.m_Unit[0].job && d.CheckOrders(0),
            "T-742: a target-less Go To 212 m off during Defend's Attack: Defend keeps the job and attacks again");
        objects[1].cmd=CMD_GO; objects[1].who=0; objects[1].where=Vector(-20,0,-25);
        objects[4].team=0; d.m_Turn+=d.m_TPS; d.UpdateUnit(0,home,10);
        Check(d.m_Unit[0].state!=STATE_RESPOND && d.m_Unit[0].orderCmd!=CMD_ATTACK && d.CheckOrders(0),
            "T-742: the target dead during a step, Defend takes the craft back with an order of its own");
        objects[4].team=2; d.m_Unit[0].state=STATE_RESPOND; d.m_Unit[0].target=4; d.GiveAttack(0,4);
        objects[1].cmd=CMD_GO; objects[1].who=0; objects[1].where=Vector(-20,0,-25);
        objects[1].who=7;
        Check(!d.CheckOrders(0),"T-742: a Go To with a target (Go To Nav) during Defend's Attack is the player's");
        objects[1].who=0; selected[1]=true;
        Check(d.CheckOrders(0)==(net!=0),"T-742: a selected craft's step is the player's in a local game, not in a network game");
        selected[1]=false; d.GiveGoto(0,Vector(300,0,0)); objects[1].where=Vector(900,0,0);
        Check(!d.CheckOrders(0),"T-742: a manual Go To away from Defend's own Go To still ends the job");
    }
    network=false;
    Reset(d);delayedGoto=true;objects[1].cmd=CMD_GO;objects[1].where=Vector(-900,0,0);
    Secure(d,false);d.m_Turn+=2;
    Check(d.CheckOrders(0),"Secure survives the old destination while its new Go To is queued by the engine");
    d.m_Turn+=d.m_TPS;
    Check(!d.CheckOrders(0),"an unacknowledged Secure destination is not trusted indefinitely");
    Reset(d); terrain=1; objects[1].pos=Vector();
    d.BeginDefend(0); d.m_Unit[0].role=ROLE_GUARD; d.m_Unit[0].post=10;
    objects[10].pos=Vector(60,80,0); view.numPosts=1; view.posts[0].h=10; view.posts[0].pos=objects[10].pos;
    d.Patrol(0,view,10);
    Check(objects[1].cmd!=CMD_GO || TerrainFindFloor(objects[1].where.x,objects[1].where.z)<1,"patrol never selects ledge above nearby wall");
    // A craft may keep to its own contour instead of stopping, but it must
    // never be posted on ground it cannot climb to.
    Reset(d); terrain=2; d.BeginDefend(0); d.Patrol(0,view,10);
    Check(objects[1].cmd!=CMD_GO || DistanceXZ(objects[1].where,objects[10].pos)>5.0f,
        "patrol never posts a craft on ground it cannot climb to instead of returning a rejected wall");
    Reset(d); terrain=3; d.BeginDefend(0); UnitDefense::TeamView empty={}; d.Patrol(0,empty,10);
    Check(objects[1].cmd==CMD_GO,"ordinary slopes retain patrol movement");
    Reset(d); d.BeginDefend(0); d.GiveGoto(0,Vector(100,0,0)); d.m_Turn+=80; d.UpdateUnit(0,empty,10);
    Check(impulses==0,"stuck defender never receives upward velocity");
    Check(d.m_Unit[0].movedTurn==d.m_Turn,"new ground order starts a fresh progress window");
    d.m_Turn+=30; d.GiveGoto(0,Vector(200,0,0));
    Check(d.m_Unit[0].movedTurn==d.m_Turn,"changed destination does not inherit an expired stuck timer");
    Reset(d); Secure(d,false); d.m_Turn+=80; d.UpdateSecureUnit(0,empty,10);
    Check(impulses==0,"stuck Secure Pools unit never receives upward velocity");
    for(int t=0;t<2;++t) {
        Reset(d); Secure(d,t!=0); Check(Securing(d,t!=0),"safe neutral pool remains eligible");
        Reset(d); objects[11].team=2; objects[11].pos=objects[10].pos; d.m_NumScavEntries=1;
        d.m_ScavEntry[0].h=11; d.m_ScavEntry[0].team=2; d.m_ScavEntry[0].deployed=true; d.m_ScavEntry[0].pos=objects[11].pos;
        Secure(d,t!=0); Check(Securing(d,t!=0),"isolated undefended enemy extractor remains eligible");
        Reset(d); objects[10].pos=Vector(1800,0,0); Secure(d,t!=0);
        Check(t ? !Securing(d,true) : Securing(d,false),"turrets avoid enemy bases while combat craft accept the contested objective");
        Reset(d); d.m_NumGuns=1; d.m_Gun[0].h=5; d.m_Gun[0].team=2; d.m_Gun[0].pos=Vector(650,0,80); Secure(d,t!=0);
        Check(t ? !Securing(d,true) : Securing(d,false),"guarded pools remain turret exclusions but are combat objectives");
        Reset(d); d.m_NumFoes=1; d.m_Foe[0].h=5; d.m_Foe[0].team=2; d.m_Foe[0].pos=Vector(320,0,0); Secure(d,t!=0);
        if(Securing(d,t!=0)) {
            Vector via=t?Vector(d.m_Turret[0].viaX,0,d.m_Turret[0].viaZ):Vector(d.m_Unit[0].viaX,0,d.m_Unit[0].viaZ);
            Check(!t || ((via.x!=0 || via.z!=0) && !d.PathDangerous(1,Vector(),via) && !d.PathDangerous(1,via,objects[10].pos)),"turrets bypass fighter fire while combat craft may fight through it");
        } else Check(true,"unroutable fighter approach falls back to defense");
        Reset(d); objects[4].pos=Vector(900,0,0); objects[10].pos=Vector(1700,0,0); Secure(d,t!=0);
        Check(Securing(d,t!=0),"safe remote pool is reached by a detour around an enemy base");
        {
            Vector via=t?Vector(d.m_Turret[0].viaX,0,d.m_Turret[0].viaZ):Vector(d.m_Unit[0].viaX,0,d.m_Unit[0].viaZ);
            Check(via.x!=0 || via.z!=0,"base-crossing Secure missions give both turrets and combat craft a safe flank waypoint");
        }
        Reset(d); objects[10].pos=Vector(100,0,0); Secure(d,t!=0);
        Check(Securing(d,t!=0),"empty safe pool near the friendly base is not excluded");
        Reset(d); objects[10].pos=Vector(1800,0,0); objects[12].team=1; objects[12].pos=Vector(-650,0,0);
        d.m_Deposit[1]=12; d.m_NumDeposits=2; Secure(d,t!=0);
        Check(Securing(d,t!=0) && (!t || d.m_Turret[0].pool==12),"turrets select the safe pool while combat craft retain a Secure objective");
        Reset(d); objects[6].team=2; objects[6].pos=Vector(650,0,0); bases[2][1]=6; Secure(d,t!=0);
        Check(t ? !Securing(d,true) : Securing(d,false),"enemy factory excludes a turret occupation but permits a combat assault");
        Reset(d); objects[4].team=3; bases[2][0]=0; bases[3][0]=4; objects[4].pos=Vector(650,0,0); Secure(d,t!=0);
        Check(Securing(d,t!=0),"allied base does not prohibit securing");
        Reset(d); Secure(d,t!=0); d.m_NumGuns=1; d.m_Gun[0].h=5; d.m_Gun[0].team=2; d.m_Gun[0].pos=Vector(650,0,0);
        if(t) d.UpdateTurret(0,10); else d.UpdateSecureUnit(0,empty,10);
        Check(t ? !Securing(d,true) : Securing(d,false),"new defenses divert turrets while combat craft keep securing");
        Check(!t || (objects[2].cmd==CMD_GO && objects[2].where.x<200),"an aborted turret mission actually heads home");
        Reset(d); Secure(d,t!=0); objects[12].team=1; objects[12].pos=Vector(-650,0,0); d.m_Deposit[1]=12; d.m_NumDeposits=2;
        objects[5].cls="CLASS_TURRET";objects[5].weaponRange=200;objects[5].pos=Vector(650,0,0);
        d.m_NumGuns=1; d.m_Gun[0].h=5; d.m_Gun[0].team=2; d.m_Gun[0].pos=Vector(650,0,0);
        if(t) d.UpdateTurret(0,10); else d.UpdateSecureUnit(0,empty,10);
        Check(Securing(d,t!=0) && (t ? d.m_Turret[0].pool==12 : d.m_Unit[0].post==12),"turrets and unsupported combat craft both reassign to the safe alternative pool");
        Reset(d); Secure(d,t!=0);
        if(t) { d.m_Turret[0].viaX=300; d.m_Turret[0].viaZ=300; objects[2].where=Vector(300,0,300); }
        else { d.m_Unit[0].viaX=300; d.m_Unit[0].viaZ=300; }
        d.m_NumGuns=1; d.m_Gun[0].h=5; d.m_Gun[0].team=2; d.m_Gun[0].pos=Vector(600,0,100);
        if(t) d.UpdateTurret(0,10); else d.UpdateSecureUnit(0,empty,10);
        Check(t ? !Securing(d,true) : Securing(d,false),"a threatened second leg aborts turret travel but preserves combat Secure");
        Reset(d); objects[11].team=2; objects[11].pos=Vector(1800,0,0); d.m_NumScavEntries=1;
        d.m_ScavEntry[0].h=11; d.m_ScavEntry[0].team=2; d.m_ScavEntry[0].deployed=true; d.m_ScavEntry[0].pos=objects[11].pos;
        objects[10].pos=Vector(1800,0,0); Secure(d,t!=0); Check(t ? !Securing(d,true) : Securing(d,false),"turrets avoid occupied enemy bases and combat craft can secure their extractors");
    }
    for(int share : {10,50,100}) {
        Reset(d);d.SetTurretDefendShare(share);d.m_NumTurrets=4;
        objects[11].team=1;objects[11].pos=Vector(0,0,350);objects[11].deployed=true;
        d.m_NumScavEntries=1;d.m_ScavEntry[0].h=11;d.m_ScavEntry[0].team=1;d.m_ScavEntry[0].deployed=true;d.m_ScavEntry[0].pos=objects[11].pos;
        for(int i=0;i<4;++i) {const int h=i?6+i:2;objects[h].team=1;objects[h].cls="CLASS_TURRETTANK";objects[h].cmd=CMD_HUNT;d.m_Turret[i].h=h;}
        d.StartTurrets(1);int sent=0;
        for(int i=0;i<4;++i) if(d.m_Turret[i].job==TURRET_MOVING) ++sent;
        Check(sent==(4*share+99)/100,"Defend Pools dispatches its configured fraction, including every turret at100 percent");
    }
    for(int share : {10,50,100}) {
        Reset(d);d.SetTurretSecureShare(share);d.m_NumTurrets=4;
        const Handle turrets[4]={2,6,7,8};
        for(int i=0;i<4;++i) {objects[turrets[i]].team=1;objects[turrets[i]].cls="CLASS_TURRETTANK";d.m_Turret[i].h=turrets[i];}
        const int ordered=d.StartSecureTurrets(1,turrets,4,d.m_Deposit,d.m_NumDeposits,UnitDefense::SECURE_SIDE);
        int sent=0;
        for(int i=0;i<4;++i) if(d.m_Turret[i].job==TURRET_SECURE_MOVING) ++sent;
        Check(sent==std::max(1,(4*share+50)/100),"Secure Pools dispatches its configured turret share and never drops below one");
        Check(ordered==4,"Secure Pools accounts for every selected turret, dispatched or sent home");
    }
    // Enemy craft are answered, not fled from: they were weighed when the pool
    // was chosen. Only fixed guns and producers (the cases above) move a
    // turret off an accepted Secure or Defend place.
    for(int mode=UnitDefense::SECURE_SIDE;mode<=UnitDefense::SECURE_MID;++mode) {
        Reset(d); d.SetSecureMode(1,mode); Secure(d,true);
        objects[2].pos=Vector(d.m_Turret[0].x,0,d.m_Turret[0].z); objects[2].deployed=true; objects[2].cmd=CMD_NONE;
        d.m_Turret[0].job=TURRET_SECURE_ON_STATION; d.m_Turret[0].viaX=d.m_Turret[0].viaZ=0;
        objects[5].pos=Vector(d.m_Turret[0].x+70,0,d.m_Turret[0].z+30); objects[5].weaponRange=200;
        d.m_NumFoes=1; d.m_Foe[0].h=5; d.m_Foe[0].team=2; d.m_Foe[0].pos=objects[5].pos;
        d.m_Turn+=10; d.UpdateTurret(0,10);
        Check(d.m_Turret[0].job==TURRET_SECURE_ON_STATION && d.m_Turret[0].pool==10 && objects[2].cmd!=CMD_GO,
            "a deployed Secure turret holds its pool when enemy craft arrive");
        Reset(d); d.SetSecureMode(1,mode); Secure(d,true); objects[2].pos=Vector(300,0,0);
        objects[5].pos=Vector(700,0,40); objects[5].weaponRange=200;
        d.m_NumFoes=1; d.m_Foe[0].h=5; d.m_Foe[0].team=2; d.m_Foe[0].pos=objects[5].pos;
        d.m_Turn+=10; d.UpdateTurret(0,10);
        Check(d.m_Turret[0].job==TURRET_SECURE_MOVING && d.m_Turret[0].pool==10,
            "a Secure turret on its way keeps its pool when enemy craft pass near it");
    }
    Reset(d); d.m_NumFoes=3;
    for(int i=0;i<3;++i) {
        const Handle foe=60+i; objects[foe].team=2; objects[foe].weaponRange=150;
        objects[foe].pos=Vector(110.0f,0,(i-1)*70.0f); d.m_Foe[i].h=foe; d.m_Foe[i].team=2; d.m_Foe[i].pos=objects[foe].pos;
    }
    Check(d.StartBaseTurret(2,40) && d.m_Turret[0].job==TURRET_BASE_MOVING,
        "Defend sends a turret to its base station while raiders are at the base");
    Reset(d);d.SetTurretSecureShare(0);Check(d.GetTurretSecureShare()==10,"Secure Pools clamps a share below ten percent");
    d.SetTurretSecureShare(500);Check(d.GetTurretSecureShare()==100,"Secure Pools clamps a share above one hundred percent");
    Reset(d);terrain=1;Secure(d,false);
    Check(!Securing(d,false),"combat Secure still rejects physically unreachable pool terrain");
    Reset(d); Secure(d,true); Goto(2,Vector(-700,0,0),0); objects[4].pos=Vector(650,0,0); d.UpdateTurret(0,10);
    Check(d.m_Turret[0].job==TURRET_NONE && objects[2].where.x==-700,"manual turret order is preserved when old secure objective becomes unsafe");
    Reset(d); Secure(d,true);
    objects[11].team=objects[12].team=1; objects[11].pos=Vector(0,0,80); objects[12].pos=Vector(0,0,300);
    d.m_NumScavEntries=2;
    for(int i=0;i<2;++i) { d.m_ScavEntry[i].h=11+i; d.m_ScavEntry[i].team=1; d.m_ScavEntry[i].deployed=true; d.m_ScavEntry[i].pos=objects[11+i].pos; }
    objects[4].pos=Vector(650,0,0); d.UpdateTurret(0,10);
    Check(d.m_Turret[0].job==TURRET_MOVING && d.m_Turret[0].pool==12,"aborted turret chooses an outlying friendly pool for Defend Pools");
    Reset(d); objects[10].pos=Vector(1800,0,0); objects[11].team=3; objects[11].pos=Vector(0,0,300);
    d.m_NumScavEntries=1; d.m_ScavEntry[0].h=11; d.m_ScavEntry[0].team=3; d.m_ScavEntry[0].deployed=true; d.m_ScavEntry[0].pos=objects[11].pos;
    Secure(d,true);
    Check(d.m_Turret[0].job==TURRET_MOVING && d.m_Turret[0].pool==11,"no safe forward pool makes turret defend an allied pool");
    Check(strstr(lastMessage,"Defend Pools")!=NULL,"turret fallback explicitly reports Defend Pools");
    UnitDefense::Post ownOnly[4];
    Check(d.CollectPosts(1,ownOnly,4)==0,"including allied turret posts does not expand combat Defend roles");
    objects[11].team=0; objects[12].team=3; objects[12].pos=Vector(0,0,300); d.m_ScavEntry[0].h=12;
    d.UpdateTurret(0,10);
    Check(d.m_Turret[0].pool==12,"turret retains an allied pool when its extractor upgrades");
    // With a base to defend, a turret Secure Pools sends nowhere takes Defend
    // at the next Deepness (seen in play: Defend Pools put half of a group in
    // a row by the pool next to the base).
    Reset(d); d.m_NumDeposits=0; d.SetDefendDepth(60);
    Secure(d,true);
    Check(d.m_Turret[0].job==TURRET_BASE_MOVING && d.m_Turret[0].slot==60 && strstr(lastMessage,"take Defend")!=NULL,
        "no safe pool: the turret takes a Defend post of its base at the next Deepness");
    Reset(d); objects[10].pos=Vector(1800,0,0); objects[11].team=1; objects[11].pos=Vector(0,0,350);
    d.m_NumScavEntries=1; d.m_ScavEntry[0].h=11; d.m_ScavEntry[0].team=1; d.m_ScavEntry[0].deployed=true; d.m_ScavEntry[0].pos=objects[11].pos;
    Secure(d,true);
    Check(d.m_Turret[0].job==TURRET_MOVING && d.m_Turret[0].pool==11,"single outlying friendly pool is not mistaken for a base pool");
    for(int mode=UnitDefense::SECURE_SIDE;mode<=UnitDefense::SECURE_MID;++mode) {
        Reset(d); d.SetSecureMode(1,mode); objects[10].pos=Vector(750,0,650); objects[12].team=1; objects[12].pos=Vector(900,0,0);
        d.m_Deposit[1]=12; d.m_NumDeposits=2; Secure(d,true);
        Check(d.m_Turret[0].pool==(mode==UnitDefense::SECURE_SIDE?10:12),"Side prefers flanks while Mid includes and advances through the center");
        Reset(d); d.SetSecureMode(1,mode); objects[10].pos=Vector(750,0,650); objects[12].team=1; objects[12].pos=Vector(900,0,0);
        d.m_Deposit[1]=12; d.m_NumDeposits=2; Secure(d,false);
        Check(d.m_Unit[0].post==(mode==UnitDefense::SECURE_SIDE?10:12),"combat Secure Pools follows the same selected routing mode");
    }
    // Aggressive watches only an enemy near the pool: a far base behind a
    // ridge left no place anywhere (seen in play: no turret went out). Without
    // a hostile base to close there is no perimeter, so the pool takes it.
    Reset(d); d.SetSecureMode(1,UnitDefense::SECURE_AGGRESSIVE); terrain=7;
    objects[4].team=0; bases[2][0]=0;
    Secure(d,true);
    Check(Securing(d,true) && d.m_Turret[0].pool==10,"Aggressive takes a pool whose far enemy base is out of view");
    // A pool with no place to stand (its enemy gun is behind a ridge, never in
    // view): the turret takes the next pool, not Defend.
    Reset(d); d.SetSecureMode(1,UnitDefense::SECURE_AGGRESSIVE); terrain=7; objects[4].team=0; bases[2][0]=0;
    objects[12].team=1; objects[12].pos=Vector(300,0,600);
    d.m_Deposit[1]=12; d.m_NumDeposits=2;
    d.m_NumGuns=1; d.m_Gun[0].h=5; d.m_Gun[0].team=2; d.m_Gun[0].pos=objects[5].pos=Vector(1050,0,0); objects[5].weaponRange=150;
    Secure(d,true);
    Check(Securing(d,true) && d.m_Turret[0].pool==12,"a turret with no place at one pool goes to another");
    // The pool orders of Side and Mid: a deeper forward pool is preferred
    // over a rear one, and a guarded pool is never occupied.
    Reset(d); d.SetSecureMode(1,UnitDefense::SECURE_MID); objects[10].pos=Vector(900,0,0); objects[12].team=1; objects[12].pos=Vector(1250,0,0);
    d.m_Deposit[1]=12; d.m_NumDeposits=2; Secure(d,true);
    Check(d.m_Turret[0].pool==12,"Mid selects the deeper safe pool over the rear one");
    Check(DistanceXZ(Vector(d.m_Turret[0].x,0,d.m_Turret[0].z),objects[4].pos)>=400,"the pool station keeps Mid's exclusion around the enemy producer");
    // Small/repeated orders must spread the blockade, respect the share and
    // use safe approaches rather than driving straight through the recycler.
    for(int share : {10,50,100}) {
        Reset(d); d.SetTurretSecureShare(share); d.m_NumTurrets=4;
        const Handle group[]={30,31,32,33};
        for(int i=0;i<4;++i) { objects[group[i]].team=1; objects[group[i]].cls="CLASS_TURRETTANK"; d.m_Turret[i].h=group[i]; }
        Check(d.StartSecureTurrets(1,group,4,d.m_Deposit,d.m_NumDeposits,UnitDefense::SECURE_AGGRESSIVE)==4,
            "Aggressive consumes the whole selection including turrets sent to Defend");
        int ringed=0;
        for(int i=0;i<4;++i) if(d.m_Turret[i].job==TURRET_RING_MOVING) ++ringed;
        Check(ringed==std::max(1,(4*share+50)/100),"Aggressive respects the selected deployment percentage");
    }
    {
        Reset(d); d.m_NumTurrets=2; objects[6].team=1; objects[6].cls="CLASS_TURRETTANK"; d.m_Turret[1].h=6;
        const Handle pair[]={2,6};
        d.StartSecureTurrets(1,pair,2,d.m_Deposit,d.m_NumDeposits,UnitDefense::SECURE_AGGRESSIVE);
        Check(DistanceXZ(Vector(d.m_Turret[0].x,0,d.m_Turret[0].z),Vector(d.m_Turret[1].x,0,d.m_Turret[1].z))>290,
            "two Aggressive turrets cover opposite approaches instead of neighboring posts");
        bool safe=true;
        for(int i=0;i<2;++i) {
            const auto &T=d.m_Turret[i]; const Vector goal(T.x,0,T.z);
            const bool via=T.viaX!=0 || T.viaZ!=0; const Vector first=via?Vector(T.viaX,0,T.viaZ):goal;
            safe=safe && d.SecurePoolSafe(1,objects[T.h].pos,first,4,UnitDefense::SECURE_AGGRESSIVE) &&
                (!via || d.SecurePoolSafe(1,first,goal,4,UnitDefense::SECURE_AGGRESSIVE));
        }
        Check(safe,"every leg to a perimeter post avoids the enemy producer's exclusion zone");
        objects[2].pos=Vector(d.m_Turret[0].x,0,d.m_Turret[0].z); objects[2].deployed=true;
        objects[2].cmd=CMD_NONE; d.m_Turret[0].job=TURRET_RING_ON_STATION;
        Check(d.IsAutonomousOrder(2,CMD_ATTACK,5),"a ring turret's own attack does not cancel its post");
        const Vector held(objects[2].pos); d.SetTurretSecureShare(50);
        d.StartSecureTurrets(1,pair,2,d.m_Deposit,d.m_NumDeposits,UnitDefense::SECURE_AGGRESSIVE);
        Check(d.m_Turret[0].job==TURRET_RING_ON_STATION && DistanceXZ(held,Vector(d.m_Turret[0].x,0,d.m_Turret[0].z))<1,
            "a share-limited repeat order preserves a deployed perimeter post first");
    }
    {
        Reset(d); d.m_NumTurrets=2; objects[6].team=1; objects[6].cls="CLASS_TURRETTANK"; d.m_Turret[1].h=6;
        const Handle first=2, next=6;
        d.StartSecureTurrets(1,&first,1,d.m_Deposit,d.m_NumDeposits,UnitDefense::SECURE_AGGRESSIVE);
        const Vector held(d.m_Turret[0].x,0,d.m_Turret[0].z);
        d.StartSecureTurrets(1,&next,1,d.m_Deposit,d.m_NumDeposits,UnitDefense::SECURE_AGGRESSIVE);
        Check(DistanceXZ(held,Vector(d.m_Turret[1].x,0,d.m_Turret[1].z))>290,
            "a later one-turret order fills the opposite sector and respects existing reservations");
        objects[4].team=0; d.m_Turn+=10; Goto(2,Vector(-500,0,-500),0);
        d.UpdateTurret(0,10);
        Check(d.m_Turret[0].job==TURRET_NONE && objects[2].where.x==-500,
            "a manual order wins even when the old perimeter base disappears");
    }
    {
        Reset(d); objects[4].weaponRange=600;
        const Handle h=2; d.StartSecureTurrets(1,&h,1,d.m_Deposit,d.m_NumDeposits,UnitDefense::SECURE_AGGRESSIVE);
        Check(d.m_Turret[0].job!=TURRET_RING_MOVING ||
            DistanceXZ(Vector(d.m_Turret[0].x,0,d.m_Turret[0].z),objects[4].pos)>=640,
            "a long-range base never gets a post clamped inside its weapons");
    }
    {
        // A hostile gun covers the whole approach: the post itself is safe to
        // hold, but no safe detour reaches it. An aggressive order must still
        // push the turret out instead of leaving it at home (T-379).
        Reset(d); d.SetSecureMode(1,UnitDefense::SECURE_AGGRESSIVE);
        d.m_NumGuns=1; d.m_Gun[0].h=5; d.m_Gun[0].team=2;
        d.m_Gun[0].pos=objects[5].pos=Vector(1000,0,0); objects[5].weaponRange=400;
        const Handle h=2;
        d.StartSecureTurrets(1,&h,1,d.m_Deposit,d.m_NumDeposits,UnitDefense::SECURE_AGGRESSIVE);
        Check(d.m_Turret[0].job==TURRET_RING_MOVING && objects[2].cmd==CMD_GO,
            "a safe post behind a covered approach is still taken by an aggressive order");
        const bool direct=d.m_Turret[0].viaX==0.0f && d.m_Turret[0].viaZ==0.0f;
        Vector via(0.0f,0.0f,0.0f);
        Check(direct || d.SecureRoute(1,objects[2].pos,Vector(d.m_Turret[0].x,0,d.m_Turret[0].z),0,via,UnitDefense::SECURE_AGGRESSIVE),
            "a pushed turret either carries a validated waypoint or drives straight at its post");
        Check(DistanceXZ(Vector(d.m_Turret[0].x,0,d.m_Turret[0].z),objects[2].pos)>100.0f,
            "the pushed turret gets a forward post, not its own ground");
    }
    // Aggressive (the default) closes the enemy base's perimeter instead: one
    // turret per post on a ring just outside its guns, spread evenly, so every
    // way out of the base is covered. Pools take what is left over.
    {
        UnitDefense fresh;
        InitDefenseFixture(fresh);
        fresh.Init();
        Check(fresh.GetSecureMode(1)==UnitDefense::SECURE_AGGRESSIVE,
            "Secure Pools is Aggressive unless the player picks another mode");
        Check(fresh.GetSecureMode(0)==UnitDefense::SECURE_AGGRESSIVE,
            "a team that never set a mode is Aggressive too");
    }
    {
        Reset(d);
        d.m_NumTurrets=(int)kRING_POSTS;
        Handle ring[kRING_POSTS];
        for(int i=0;i<(int)kRING_POSTS;++i) {
            ring[i]=30+i; objects[ring[i]].team=1; objects[ring[i]].cls="CLASS_TURRETTANK"; d.m_Turret[i].h=ring[i];
        }
        Check(d.StartSecureTurrets(1,ring,(int)kRING_POSTS,d.m_Deposit,d.m_NumDeposits,UnitDefense::SECURE_AGGRESSIVE)==(int)kRING_POSTS,
            "Aggressive sends every turret of the order out to the enemy perimeter");
        std::vector<float> angles; std::set<int> posts; bool onRing=true;
        for(int i=0;i<(int)kRING_POSTS;++i) {
            const UnitDefense::Turret &T=d.m_Turret[i];
            const float fromBase=DistanceXZ(Vector(T.x,0,T.z),objects[4].pos);
            Check(T.job==TURRET_RING_MOVING && T.pool==4,"Aggressive post closes the enemy base, not a pool");
            if(fromBase<kRING_MIN-1.0f || fromBase>kRING_MAX+1.0f) onRing=false;
            posts.insert(T.slot);
            angles.push_back(atan2f(T.z-objects[4].pos.z,T.x-objects[4].pos.x));
        }
        Check(onRing,"every Aggressive post stands on the ring around the enemy base");
        Check((int)posts.size()==(int)kRING_POSTS,"one turret per perimeter post, never two on the same");
        std::sort(angles.begin(),angles.end());
        bool even=true;
        for(size_t i=0;i<angles.size();++i) {
            float gap=angles[(i+1)%angles.size()]-angles[i];
            if(i+1==angles.size()) gap+=6.28318531f;
            if(gap<0.55f || gap>0.85f) even=false; // 45 degrees, within five
        }
        Check(even,"the perimeter posts spread evenly all the way around the base");
        Check(d.m_Turret[0].job==TURRET_RING_MOVING,"the empty pool is second priority while the ring still has posts");
        saveBytes.clear(); saveCursor=0;
        Check(d.TransferRuntime(false),"production defense transfer writes every perimeter post and route");
        UnitDefense joined; joined.Init();
        Check(joined.TransferRuntime(true) && saveCursor==saveBytes.size(),"production defense transfer reads the exact saved/join byte stream");
        bool same=true;
        for(int i=0;i<kRING_POSTS;++i) {
            const auto &a=d.m_Turret[i], &b=joined.m_Turret[i];
            same=same && a.h==b.h && a.job==b.job && a.pool==b.pool && a.slot==b.slot &&
                a.x==b.x && a.z==b.z && a.viaX==b.viaX && a.viaZ==b.viaZ;
        }
        Check(same,"save/join preserves the blockade assignments and their safe waypoints");
    }
    {
        // More turrets than posts: the ring takes its share, the rest go on to
        // the pools.
        Reset(d);
        const int total=(int)kRING_POSTS+2;
        d.m_NumTurrets=total;
        Handle many[kRING_POSTS+2];
        for(int i=0;i<total;++i) {
            many[i]=30+i; objects[many[i]].team=1; objects[many[i]].cls="CLASS_TURRETTANK"; d.m_Turret[i].h=many[i];
        }
        d.StartSecureTurrets(1,many,total,d.m_Deposit,d.m_NumDeposits,UnitDefense::SECURE_AGGRESSIVE);
        int ringed=0, pooled=0;
        for(int i=0;i<total;++i) {
            if(d.m_Turret[i].job==TURRET_RING_MOVING) ++ringed;
            if(d.m_Turret[i].job==TURRET_SECURE_MOVING) ++pooled;
        }
        Check(ringed==total && pooled==0,
            "Aggressive expands the blockade past eight posts before considering pools");
    }
    {
        Reset(d);terrain=10;
        std::vector<Handle> squad;
        d.m_NumTurrets=15;
        for(int n=0;n<15;++n) {
            const Handle h=200+n;squad.push_back(h);objects[h].team=1;objects[h].cls="CLASS_TURRETTANK";d.m_Turret[n].h=h;
        }
        Check(d.StartSecureTurrets(1,squad.data(),15,nullptr,0,UnitDefense::SECURE_AGGRESSIVE)==15,
            "an aggressive order consumes the full fifteen-turret valley squad");
        int dispatched=0;
        for(int n=0;n<15;++n) if(d.m_Turret[n].job==TURRET_RING_MOVING) {
            ++dispatched;
            Check(fabsf(d.m_Turret[n].z)<=70.0f && d.m_Turret[n].x>1200,
                "additional blockade posts stay on reachable forward valley ground");
        }
        Check(dispatched==15,"terrain-limited sectors expand into enough safe posts for the whole squad");
    }
    {
        // The ring stands just outside the base's own guns: their reach plus a
        // margin, so the post covers the exit without standing in the fire.
        Reset(d); d.SetSecureMode(1,UnitDefense::SECURE_AGGRESSIVE);
        objects[4].weaponRange=200;
        Handle single[1]={2};
        d.StartSecureTurrets(1,single,1,d.m_Deposit,d.m_NumDeposits);
        const float fromBase=DistanceXZ(Vector(d.m_Turret[0].x,0,d.m_Turret[0].z),objects[4].pos);
        Check(d.m_Turret[0].job==TURRET_RING_MOVING && fromBase>=240.0f && fromBase<=330.0f,
            "the perimeter post stands just outside the base gun range with a safety margin");
        objects[4].weaponRange=600; d.m_Turn+=10;
        objects[2].pos=Vector(d.m_Turret[0].x,0,d.m_Turret[0].z); d.UpdateTurret(0,10);
        Check(d.m_Turret[0].job!=TURRET_RING_ON_STATION,"a post inside a grown gun reach is given up");
    }
    {
        // The base it closes is gone: the post looks at nothing, so the turret
        // leaves it.
        Reset(d); d.SetSecureMode(1,UnitDefense::SECURE_AGGRESSIVE);
        Handle single[1]={2};
        d.StartSecureTurrets(1,single,1,d.m_Deposit,d.m_NumDeposits);
        Check(d.m_Turret[0].job==TURRET_RING_MOVING,"an Aggressive turret starts out on the perimeter ring");
        objects[4].team=0; d.m_Turn+=10;
        objects[2].pos=Vector(d.m_Turret[0].x,0,d.m_Turret[0].z); d.UpdateTurret(0,10);
        Check(d.m_Turret[0].job!=TURRET_RING_ON_STATION,"a lost enemy base ends the perimeter post");
    }
    {
        // Side and Mid keep their pool orders: the ring belongs to Aggressive.
        for(int mode=UnitDefense::SECURE_SIDE;mode<=UnitDefense::SECURE_MID;++mode) {
            Reset(d); d.SetSecureMode(1,mode);
            Handle single[1]={2};
            d.StartSecureTurrets(1,single,1,d.m_Deposit,d.m_NumDeposits);
            Check(d.m_Turret[0].job==TURRET_SECURE_MOVING,"Side and Mid still send their turrets to pools");
        }
    }
    Reset(d); objects[11].team=2; objects[11].pos=objects[10].pos; d.m_NumScavEntries=1;
    d.m_ScavEntry[0].h=11; d.m_ScavEntry[0].team=2; d.m_ScavEntry[0].deployed=true; d.m_ScavEntry[0].pos=objects[11].pos;
    objects[2].weaponRange=150; Secure(d,true); objects[2].pos=Vector(650,0,100); d.UpdateTurret(0,10);
    Check(objects[2].cmd!=CMD_ATTACK,"a Secure turret does not stop short on an Attack 100 m from the extractor it clears");
    objects[2].pos=Vector(d.m_Turret[0].x,0,d.m_Turret[0].z); objects[2].deployed=true; objects[2].cmd=CMD_NONE; d.UpdateTurret(0,10);
    Check(d.m_Turret[0].job==TURRET_SECURE_ON_STATION,"the turret deploys at its place");
    standFire=0; d.UpdateTurret(0,10);
    Check(d.m_Turret[0].fight==11 && targetOf[2]==11 && standFire==1 && objects[2].cmd!=CMD_ATTACK,
        "secure turret on its place actively clears its isolated enemy extractor, without an order that could pack it up");
    for(int i=0;i<80;++i) { d.m_Turn+=10; d.UpdateTurret(0,10); }
    Check(d.m_Turret[0].job==TURRET_SECURE_ON_STATION && d.m_Turret[0].fight==11,
        "a turret still able to fire stays on the job past the 60 s fight limit");
    unitMaxAmmo[2]=100; unitAmmo[2]=0; d.m_Turn+=610; d.UpdateTurret(0,10);
    Check(d.m_Turret[0].job==TURRET_SECURE_ON_STATION && objects[2].cmd!=CMD_GO,"a turret out of ammo beside the extractor stays: its ammo comes back");
    {
        // T-655: the place it clears from. Owner: "turret does not stand even in the kill zone".
        const auto extractor=[&]() {
            Reset(d); objects[11].team=2; objects[11].pos=objects[10].pos; objects[11].cls="CLASS_EXTRACTOR"; d.m_NumScavEntries=1;
            d.m_ScavEntry[0].h=11; d.m_ScavEntry[0].team=2; d.m_ScavEntry[0].deployed=true; d.m_ScavEntry[0].pos=objects[11].pos;
        };
        const auto xyz=[](const Vector &a,const Vector &b) { const float x=a.x-b.x,y=a.y-b.y,z=a.z-b.z; return sqrtf(x*x+y*y+z*z); };
        Vector place,via;
        for(float range : {150.0f,120.0f,60.0f}) {
            extractor(); objects[2].weaponRange=range;
            Check(d.SecureStation(1,2,10,objects[10].pos,place,via,UnitDefense::SECURE_AGGRESSIVE) && xyz(place,objects[11].pos)<=range*0.95f-10.0f,
                "Aggressive picks a place within the turret's own reach of the extractor, less its stopping margin");
        }
        extractor(); objects[2].weaponRange=30;
        Check(d.SecureStation(1,2,10,objects[10].pos,place,via,UnitDefense::SECURE_AGGRESSIVE),"a turret too short for any ring still gets a place");
        // terrain 8: a wall north of the pool from x 500 to 700, z 80 to 100, so no line from beyond it.
        extractor(); objects[2].weaponRange=150; terrain=8; objects[2].pos=Vector(650,0,300);
        Check(d.SecureStation(1,2,10,objects[10].pos,place,via,UnitDefense::SECURE_AGGRESSIVE) && (place.z<=80),
            "a place with a ridge between it and the extractor is refused, however near the turret");
        // Nine turrets from one side, more than the first ring holds: nobody in another's line.
        extractor(); d.m_NumTurrets=9;
        const Handle guards[]={2,6,7,30,31,32,33,34,35};
        for(int i=0;i<9;++i) { objects[guards[i]].team=1; objects[guards[i]].cls="CLASS_TURRETTANK"; objects[guards[i]].weaponRange=150;
            objects[guards[i]].pos=Vector(650.0f-300.0f,0,(float)i); d.m_Turret[i].h=guards[i]; }
        Vector places[9];
        for(int i=0;i<9;++i) {
            Check(d.SecureStation(1,guards[i],10,objects[10].pos,places[i],via,UnitDefense::SECURE_AGGRESSIVE),"each of nine turrets finds a place");
            d.m_Turret[i].x=places[i].x; d.m_Turret[i].z=places[i].z; d.m_Turret[i].job=TURRET_SECURE_MOVING; d.m_Turret[i].pool=10;
        }
        const auto lane=[](const Vector &p,const Vector &a,const Vector &b) {
            const float dx=b.x-a.x,dz=b.z-a.z,t=std::max(0.0f,std::min(1.0f,((p.x-a.x)*dx+(p.z-a.z)*dz)/(dx*dx+dz*dz)));
            const float ex=a.x+t*dx-p.x,ez=a.z+t*dz-p.z; return sqrtf(ex*ex+ez*ez);
        };
        bool spread=true;
        for(int i=0;i<9;++i) for(int j=0;j<9;++j) if(i!=j && lane(places[j],places[i],objects[11].pos)<12.0f) spread=false;
        Check(spread,"nine turrets from one side take places with no friend in each other's line of fire");
        // A turret already further out: the new place does not stand in its line.
        extractor(); objects[2].weaponRange=150; objects[2].pos=Vector(350,0,0); d.m_NumTurrets=2;
        objects[30].team=1; objects[30].cls="CLASS_TURRETTANK"; objects[30].pos=Vector(580,0,0); d.m_Turret[1].h=30;
        d.m_Turret[1].x=580; d.m_Turret[1].z=0; d.m_Turret[1].job=TURRET_SECURE_ON_STATION; d.m_Turret[1].pool=10;
        Check(d.SecureStation(1,2,10,objects[10].pos,place,via,UnitDefense::SECURE_AGGRESSIVE) && lane(place,objects[30].pos,objects[11].pos)>=12.0f,
            "a place in another turret's line is refused");
        // A friendly tower on the near side: the place is not behind it.
        extractor(); objects[2].weaponRange=150; objects[2].pos=Vector(350,0,0);
        d.m_NumGuns=1; d.m_Gun[0].h=6; d.m_Gun[0].team=1; d.m_Gun[0].pos=Vector(630,0,0); objects[6].team=1;
        Check(d.SecureStation(1,2,10,objects[10].pos,place,via,UnitDefense::SECURE_AGGRESSIVE) && lane(d.m_Gun[0].pos,place,objects[11].pos)>=12.0f,
            "a place behind a friendly tower is refused");
        // A building on the near side: the same.
        extractor(); objects[2].weaponRange=150; objects[2].pos=Vector(350,0,0);
        objects[6].team=1; objects[6].cls="CLASS_BUILDING"; objects[6].pos=Vector(620,0,0); d.m_NumSoft=1; d.m_Soft[0].h=6;
        Check(d.SecureStation(1,2,10,objects[10].pos,place,via,UnitDefense::SECURE_AGGRESSIVE) && lane(objects[6].pos,place,objects[11].pos)>=20.0f,
            "a place behind a building is refused");
        // Every lane screened: a place in reach still beats none.
        // The near side of the first ring is taken and a nearer second ring beckons, out of its reach.
        extractor(); objects[2].weaponRange=60; objects[2].pos=Vector(350,0,0);
        d.m_NumGuns=1; d.m_Gun[0].h=6; d.m_Gun[0].team=1; d.m_Gun[0].pos=objects[10].pos; objects[6].team=1;
        d.m_NumTurrets=4;
        const Vector near3[]={Vector(612,0,0),Vector(631,0,33),Vector(631,0,-33)};
        for(int i=0;i<3;++i) { objects[30+i].team=1; objects[30+i].cls="CLASS_TURRETTANK"; objects[30+i].pos=near3[i]; d.m_Turret[1+i].h=30+i;
            d.m_Turret[1+i].x=near3[i].x; d.m_Turret[1+i].z=near3[i].z; d.m_Turret[1+i].job=TURRET_SECURE_ON_STATION; d.m_Turret[1+i].pool=10; }
        Check(d.SecureStation(1,2,10,objects[10].pos,place,via,UnitDefense::SECURE_AGGRESSIVE) && xyz(place,objects[11].pos)<=47.0f,
            "a turret with no free line still stands within reach");
        // A place out of reach (an extractor built after the turret got there): after a while it moves.
        extractor(); objects[2].weaponRange=120; d.m_Turret[0].job=TURRET_SECURE_ON_STATION; d.m_Turret[0].pool=10;
        d.m_Turret[0].x=650; d.m_Turret[0].z=135; objects[2].pos=Vector(650,0,135); objects[2].deployed=true; objects[2].cmd=CMD_NONE;
        gameTime=500; d.m_Turret[0].started=d.m_Turn; d.m_NextTick=0;
        d.UpdateTurret(0,10);
        Check(d.m_Turret[0].job==TURRET_SECURE_ON_STATION,"it does not pack up at the first look");
        d.m_Turn+=110; d.UpdateTurret(0,10);
        Check(d.m_Turret[0].job==TURRET_SECURE_MOVING && objects[2].cmd==CMD_GO &&
            xyz(Vector(d.m_Turret[0].x,0,d.m_Turret[0].z),objects[11].pos)<=104.0f,"a turret out of reach of the extractor moves to a place within reach");
        // Under fire it stays dug in.
        extractor(); objects[2].weaponRange=120; d.m_Turret[0].job=TURRET_SECURE_ON_STATION; d.m_Turret[0].pool=10;
        d.m_Turret[0].x=650; d.m_Turret[0].z=135; objects[2].pos=Vector(650,0,135); objects[2].deployed=true; objects[2].cmd=CMD_NONE;
        gameTime=500; shotAt[2]=495; d.m_NextTick=0; d.UpdateTurret(0,10); d.m_Turn+=110; d.UpdateTurret(0,10);
        Check(d.m_Turret[0].job==TURRET_SECURE_ON_STATION,"a turret being shot at does not pack up to look for a better place");
        // A friend in its line, deployed for good: it holds fire, then moves out of the column.
        extractor(); objects[2].weaponRange=150; d.m_Turret[0].job=TURRET_SECURE_ON_STATION; d.m_Turret[0].pool=10;
        d.m_Turret[0].x=650; d.m_Turret[0].z=100; objects[2].pos=Vector(650,0,100); objects[2].deployed=true; objects[2].cmd=CMD_NONE;
        objects[6].team=1; objects[6].cls="CLASS_TURRETTANK"; objects[6].pos=Vector(650,0,60); objects[6].deployed=true;
        d.m_NumFoes=1; d.m_Foe[0].h=6; d.m_Foe[0].team=1; d.m_Foe[0].pos=objects[6].pos;
        gameTime=500; d.m_NextTick=0; standFire=0; d.UpdateTurret(0,10); d.m_Turn+=110; d.UpdateTurret(0,10);
        Check(standFire==0 && d.m_Turret[0].job==TURRET_SECURE_MOVING &&
            lane(objects[6].pos,Vector(d.m_Turret[0].x,0,d.m_Turret[0].z),objects[11].pos)>=7.5f,"a turret behind a friend moves out of the column");
    }
    Reset(d); objects[11].team=2; objects[11].pos=objects[10].pos; d.m_NumScavEntries=1;
    d.m_ScavEntry[0].h=11; d.m_ScavEntry[0].team=2; d.m_ScavEntry[0].deployed=true; d.m_ScavEntry[0].pos=objects[11].pos;
    Secure(d,true); objects[11].team=0; d.UpdateTurret(0,10);
    Check(d.m_Turret[0].pool==10,"cleared extractor becomes a held deposit objective");
    {
        // A craft drives over a hill the engine's navigation routes around; only
        // a turret station needs the flat, wall-free placement rule. Secure Pools
        // sent every combat unit back to Defend on a hilly map (play, T-377).
        Reset(d); terrain=11;
        Secure(d,false);
        Check(d.m_Unit[0].role==ROLE_SECURE && objects[1].cmd==CMD_GO,
            "Secure Pools sends a combat unit up a 50 degree climb to its pool");
        Reset(d); terrain=11;
        Secure(d,true);
        Check(d.m_Turret[0].job!=TURRET_SECURE_MOVING,
            "the same climb still keeps a turret station off that pool");
        Reset(d); terrain=12;
        Secure(d,false);
        Check(d.m_Unit[0].role!=ROLE_SECURE,
            "Secure Pools never posts a combat unit on water");
    }
    Reset(d); d.SetSecureMode(1,UnitDefense::SECURE_MID); objects[10].pos=Vector(750,0,650); objects[12].team=1; objects[12].pos=Vector(900,0,0);
    d.m_Deposit[1]=12; d.m_NumDeposits=2; objects[6].team=1; d.m_NumTurrets=2; d.m_Turret[1].h=6;
    const Handle pair[]={2,6}; Check(d.StartSecureTurrets(1,pair,2,d.m_Deposit,2)==2,"Mid accepts a multi-turret order");
    Check(d.m_Turret[0].pool!=d.m_Turret[1].pool,"Mid spreads across forward and central pools before stacking one objective");
    {
        const int mode=UnitDefense::SECURE_MID;
        Reset(d); d.SetSecureMode(1,mode);
        objects[10].pos=Vector(900,0,0); objects[12].team=1; objects[12].pos=Vector(1250,0,850);
        d.m_Deposit[1]=12; d.m_NumDeposits=2;
        objects[11].team=3; objects[11].pos=Vector(1100,0,0); objects[11].deployed=true;
        d.m_NumScavEntries=1; d.m_ScavEntry[0].h=11; d.m_ScavEntry[0].team=3;
        d.m_ScavEntry[0].pos=objects[11].pos; d.m_ScavEntry[0].deployed=true;
        Secure(d,true);
        Check(d.m_Turret[0].pool==12,"forward turret modes prioritize safe pools beyond the allied economy even when a rear pool is closer");
        d.m_NumGuns=1; d.m_Gun[0].h=5; d.m_Gun[0].team=2; d.m_Gun[0].pos=objects[12].pos;
        d.m_Turret[0].job=TURRET_NONE; objects[2].cmd=CMD_NONE;
        Secure(d,true);
        Check(d.m_Turret[0].pool!=12,"forward priority never bypasses hostile guard safety");
    }
    // Existing public API, same oracle on original fixed arrays and new storage.
    Reset(d); std::vector<Handle> large;
    bool allDefended=true;
    for(int i=0;i<512;++i) {
        const Handle h=100+i; objects[h].team=1;
        d.AddObject(h,"CLASS_WINGMAN"); large.push_back(h);
        allDefended=d.StartDefend(h)&&allDefended;
    }
    Check(allDefended&&d.m_NumUnits==513,"all512 combat craft enter Defend beyond the old192 global registry");
    Check(d.StartSecureUnits(1,large.data(),(int)large.size(),d.m_Deposit,d.m_NumDeposits)==512,
        "all512 combat craft receive Secure without an old registry prefix");
    Reset(d); large.clear();
    for(int i=0;i<200;++i) {
        const Handle h=800+i; objects[h].team=1; objects[h].cls="CLASS_TURRETTANK";
        d.AddObject(h,"CLASS_TURRETTANK"); large.push_back(h);
    }
    Check(d.StartSecureTurrets(1,large.data(),(int)large.size(),d.m_Deposit,d.m_NumDeposits)==200,
        "all200 turrets receive Secure beyond the old96 global registry");
#ifndef VRV_LEGACY_CAPACITY_ONLY
    Reset(d);
    Check(d.CanAcceptOrder(1,std::vector<Handle>({1}),false),"complete owning combat selection passes preflight");
    Check(d.CanAcceptOrder(1,std::vector<Handle>({1,2}),true),"compatible mixed selection passes Secure preflight");
    Check(!d.CanAcceptOrder(1,std::vector<Handle>({1,2}),false),"turret mixed into Defend refuses before jobs change");
    Check(!d.CanAcceptOrder(1,std::vector<Handle>({1,4}),true),"mixed-owner order refuses before registry mutation");
    Check(!d.CanAcceptOrder(1,std::vector<Handle>({1,1}),true),"duplicate order refuses as a whole");
    Check(!d.CanAcceptOrder(1,std::vector<Handle>(),true),"empty order cannot reserve jobs");
    // In teamplay the human ship may sit on any team of the alliance. Orders
    // for the whole allied block must pass preflight, exactly as UnitOrders
    // judges the same team; outside teamplay only the ship's own team does.
    {
        Reset(d); objects[5].cls="CLASS_WINGMAN"; playerOf[2]=0;
        teamplayOn=true;
        Check(d.CanAcceptOrder(2,std::vector<Handle>({5}),false),
            "teamplay: an allied team with the human ship accepts Defend orders");
        teamplayOn=false;
        Check(!d.CanAcceptOrder(2,std::vector<Handle>({5}),false),
            "no teamplay: a team without a human ship refuses Defend orders");
    }
    const int oldCount=d.m_NumUnits;
    Check(!d.PrepareOrder(1,std::vector<Handle>({1,4}),true)&&d.m_NumUnits==oldCount&&!d.m_Unit[0].job,
        "invalid preparation preserves existing registry and jobs");
    Check(d.PrepareOrder(1,std::vector<Handle>({1,2}),true)&&!d.m_Unit[0].job&&d.m_Turret[0].job==TURRET_NONE,
        "preparing a whole valid order does not start any job");
#endif
    // A far extractor under fire: combat units on any Defend job answer it,
    // but an escort stays with a threatened scavenger, pickets while the base
    // is attacked, and nobody leaves a fight already under way.
    Reset(d);
    UnitDefense::TeamView far={};
    far.hasBase=true;
    d.m_Unit[0].job=true;
    d.m_Unit[0].state=STATE_PATROL;
    d.m_Unit[0].role=ROLE_GUARD;
    Check(d.CanHelpPost(d.m_Unit[0],far),"a guard leaves its place for a burning extractor");
    d.m_Unit[0].role=ROLE_PICKET;
    Check(d.CanHelpPost(d.m_Unit[0],far),"a picket answers a far post while the base is quiet");
    far.numBaseFoes=1;
    Check(!d.CanHelpPost(d.m_Unit[0],far),"a picket stays at the base while the base is attacked");
    far.numBaseFoes=0;
    d.m_Unit[0].role=ROLE_ESCORT;
    d.m_Unit[0].post=20;
    far.numRoamers=1;
    far.roamers[0]=20;
    Check(d.CanHelpPost(d.m_Unit[0],far),"an escort answers while its scavenger is safe");
    far.roamerThreat[0]=7;
    Check(!d.CanHelpPost(d.m_Unit[0],far),"an escort stays with a threatened scavenger");
    far.roamerThreat[0]=0;
    d.m_Unit[0].state=STATE_RESPOND;
    Check(!d.CanHelpPost(d.m_Unit[0],far),"a unit already fighting elsewhere stays there");
    d.m_Unit[0].state=STATE_PATROL;
    d.m_Unit[0].role=ROLE_SECURE;
    Check(!d.CanHelpPost(d.m_Unit[0],far),"a Secure unit keeps its pool");
    // An extractor right next to the base, burned by one enemy the base's own
    // foe sweep does not pick up: the guards have to answer it, not watch.
    Reset(d);
    d.m_Unit[0].job=true; d.m_Unit[0].role=ROLE_GUARD; d.m_Unit[0].state=STATE_PATROL;
    objects[20].team=2; objects[20].pos=Vector(700,0,0);
    UnitDefense::TeamView burning={};
    burning.hasBase=true; burning.basePos=objects[3].pos;
    burning.numPosts=1; burning.posts[0].h=10; burning.posts[0].pos=Vector(650,0,0);
    burning.posts[0].atBase=true; burning.posts[0].threat=20; burning.numBaseFoes=0;
    d.HelpPosts(1,burning,1);
    Check(d.m_Unit[0].state==STATE_RESPOND&&d.m_Unit[0].respondPost==10&&objects[1].cmd==CMD_ATTACK&&objects[1].who==20,
        "a quiet base does not stop the sweep from answering its own extractor");
    Reset(d);
    d.m_Unit[0].job=true; d.m_Unit[0].role=ROLE_GUARD; d.m_Unit[0].state=STATE_PATROL;
    burning={}; burning.hasBase=true; burning.basePos=objects[3].pos;
    burning.numPosts=1; burning.posts[0].h=10; burning.posts[0].pos=Vector(650,0,0);
    burning.posts[0].atBase=true; burning.posts[0].threat=20; burning.numBaseFoes=1;
    d.HelpPosts(1,burning,1);
    Check(d.m_Unit[0].state==STATE_PATROL,"DefendBase keeps ownership of a base post while base foes exist");
    // T-783: the live scene had six Defend craft, one already fighting beside
    // a damaged mobile scavenger, an escort on a healthy scavenger and four
    // idle rear craft. The global alarm must recruit the nearest free helper.
    for(bool reversed:{false,true}) {
        Reset(d); d.m_NumUnits=0;
        UnitDefense::TeamView mobile={};
        mobile.hasBase=true; mobile.basePos=Vector(0,0,0);
        mobile.numRoamers=2;
        for(int r=0;r<2;++r) {
            mobile.roamers[r]=10+r; objects[10+r].team=1;
            objects[10+r].cls="CLASS_SCAVENGER";
            objects[10+r].pos=mobile.roamerPos[r]=Vector(650,0,200.0f*r);
        }
        unitHealth[10]=0.33f;
        for(int h:{20,21}) {objects[h].team=2;objects[h].pos=Vector(695,0,0);}
        mobile.roamerThreat[0]=20;
        int indices[6]={};
        for(int n=0;n<6;++n) {
            const int k=reversed?5-n:n,h=100+k;
            objects[h].team=1;
            objects[h].pos=Vector(k==0?670.0f:k==1?470.0f:50.0f-100.0f*k,0,0);
            const int u=d.Register(h,"CLASS_WINGMAN"); indices[k]=u;
            auto &unit=d.m_Unit[u];unit.job=true;unit.state=STATE_PATROL;
            unit.role=k==1?ROLE_ESCORT:ROLE_GUARD;unit.post=k==1?11:3;
            unit.movedTurn=d.m_Turn;
        }
        auto &local=d.m_Unit[indices[0]];
        local.state=STATE_RESPOND;local.target=21;local.respondPost=0;
        objects[100].cmd=CMD_ATTACK;objects[100].who=21;
        d.HelpPosts(1,mobile,6);
        const auto &helper=d.m_Unit[indices[1]];
        Check(helper.state==STATE_RESPOND&&helper.respondPost==10&&helper.target==20&&
            objects[101].cmd==CMD_ATTACK&&objects[101].who==20,
            "mobile scavenger alarm recruits the nearest idle or safe-scav escort in either registration order");
        Check(helper.role==ROLE_ESCORT&&helper.post==11&&local.target==21&&local.respondPost==0,
            "temporary mobile help preserves the original escort job and the existing local fight");
        int idle=0;for(int k=2;k<6;++k) idle+=d.m_Unit[indices[k]].state==STATE_PATROL;
        Check(idle==4,"the existing local fighter counts toward the one-third reinforcement budget");
        d.HelpPosts(1,mobile,6);
        idle=0;for(int k=2;k<6;++k) idle+=d.m_Unit[indices[k]].state==STATE_PATROL;
        Check(idle==4,"repeated mobile alarms do not accumulate extra responders");
        objects[20].team=objects[21].team=0;mobile.roamerThreat[0]=0;
        d.UpdateUnit(indices[1],mobile,10);
        Check(d.m_Unit[indices[1]].state==STATE_PATROL&&d.m_Unit[indices[1]].respondPost==0&&
            objects[101].cmd==CMD_GO&&DistanceXZ(objects[101].where,objects[11].pos)<1,
            "a helper returns to its healthy scavenger when the mobile alarm clears");
    }
    Reset(d);
    objects[10].cls="CLASS_SCAVENGER";
    objects[20].team=2;objects[20].pos=Vector(695,0,0);
    UnitDefense::TeamView moving={};moving.numRoamers=1;
    moving.roamers[0]=10;moving.roamerPos[0]=objects[10].pos;moving.roamerThreat[0]=20;
    auto &distant=d.m_Unit[0];distant.job=true;distant.role=ROLE_GUARD;distant.state=STATE_PATROL;
    distant.post=3;distant.movedTurn=d.m_Turn;objects[1].pos=Vector(-100,0,0);
    d.HelpPosts(1,moving,1);d.UpdateUnit(0,moving,10);
    Check(distant.state==STATE_RESPOND&&distant.respondPost==10&&objects[1].cmd==CMD_ATTACK&&objects[1].who==20,
        "a distant helper keeps approaching an attacked mobile scavenger beyond the fixed-post return radius");
    objects[20].pos=Vector(1500,0,0);d.UpdateUnit(0,moving,10);
    Check(distant.state!=STATE_RESPOND&&distant.target==0,
        "mobile help still drops an attacker that leaves the scavenger's leash");
    // Its own assigned escort must be counted before looking for extra help.
    Reset(d);d.m_NumUnits=0;
    for(int h:{100,101,102}) {
        objects[h].team=1;objects[h].pos=Vector(600,0,10.0f*(h-100));
        const int u=d.Register(h,"CLASS_WINGMAN");auto &unit=d.m_Unit[u];
        unit.job=true;unit.role=h==100?ROLE_ESCORT:ROLE_GUARD;unit.post=h==100?10:3;
        unit.state=STATE_PATROL;
    }
    objects[20].team=2;objects[20].pos=Vector(695,0,0);
    d.HelpPosts(1,moving,3);
    Check(d.m_Unit[0].state==STATE_RESPOND&&d.m_Unit[0].respondPost==10&&
        d.m_Unit[1].state==STATE_PATROL&&d.m_Unit[2].state==STATE_PATROL,
        "a mobile scavenger's own escort responds and fills the reinforcement budget first");
    // Existing eligibility rules also apply to a mobile alarm.
    for(int protectedJob=0;protectedJob<6;++protectedJob) {
        Reset(d);auto &unit=d.m_Unit[0];unit.job=true;unit.role=ROLE_GUARD;unit.state=STATE_PATROL;
        moving.numBaseFoes=1;unit.post=3;
        if(protectedJob==0) unit.job=false;
        if(protectedJob==1) unit.state=STATE_REPAIR;
        if(protectedJob==2) unit.role=ROLE_SECURE;
        if(protectedJob==3) unit.role=ROLE_BASE;
        if(protectedJob==4) {unit.state=STATE_RESPOND;unit.target=30;}
        if(protectedJob==5) unit.role=ROLE_PICKET;
        objects[20].team=objects[21].team=objects[30].team=2;
        objects[20].pos=Vector(695,0,0);objects[30].pos=Vector(-1000,0,0);
        const int state=unit.state,role=unit.role;const Handle post=unit.post;
        d.HelpPosts(1,moving,3);
        Check(unit.state==state&&unit.role==role&&unit.post==post&&objects[1].cmd==CMD_NONE,
            "mobile reinforcements preserve manual, repair, Secure, base, existing fight and base-pressure jobs");
    }
    // The alarm band: an enemy parked past kPOST_THREAT but inside its own
    // weapon range is a threat; ordinary traffic further out is not.
    Reset(d);
    objects[10].cls="CLASS_EXTRACTOR";
    d.m_NumScavEntries=1; d.m_ScavEntry[0].h=10; d.m_ScavEntry[0].team=1;
    d.m_ScavEntry[0].pos=objects[10].pos; d.m_ScavEntry[0].deployed=true;
    objects[20].team=2; objects[20].pos=Vector(850,0,0); objects[20].weaponRange=200;
    d.m_NumFoes=1; d.m_Foe[0].h=20; d.m_Foe[0].team=2; d.m_Foe[0].pos=objects[20].pos; d.m_Foe[0].soft=false;
    UnitDefense::TeamView seen={};
    d.BuildView(1,seen);
    Check(seen.numPosts==1&&seen.posts[0].threat==20,"an attacker inside its own range of a post raises the alarm past 150 m");
    objects[20].pos=Vector(890,0,0); d.m_Foe[0].pos=objects[20].pos; d.m_Turn+=1;
    d.BuildView(1,seen);
    Check(seen.posts[0].threat==0,"an enemy outside the alarm band of a post is not a threat");
    objects[20].pos=Vector(835,0,0); objects[20].weaponRange=100; d.m_Foe[0].pos=objects[20].pos; d.m_Turn+=1;
    d.BuildView(1,seen);
    Check(seen.posts[0].threat==0,"a short-range enemy inside the alarm band but out of its reach is not a threat");
    // A raid ends for every raider when the base itself is attacked, not only
    // for pickets: guards and escorts are part of the half the base relies on.
    Reset(d);
    d.m_Unit[0].job=true; d.m_Unit[0].role=ROLE_GUARD; d.m_Unit[0].state=STATE_STRIKE;
    d.m_Unit[0].target=20; d.m_Unit[0].strikeLeash=550;
    objects[20].team=2; objects[20].pos=Vector(150,0,0);
    UnitDefense::TeamView raided={};
    raided.hasBase=true; raided.basePos=objects[3].pos;
    d.UpdateUnit(0,raided,10);
    Check(d.m_Unit[0].state==STATE_STRIKE,"a guard keeps raiding while the base is quiet");
    raided.numBaseFoes=1; raided.baseFoes[0]=20;
    d.m_Turn+=1; d.UpdateUnit(0,raided,10);
    Check(d.m_Unit[0].state!=STATE_STRIKE,"a guard comes home while the base is attacked");
    Reset(d);
    d.m_Unit[0].job=true; d.m_Unit[0].role=ROLE_ESCORT; d.m_Unit[0].state=STATE_STRIKE;
    d.m_Unit[0].target=20; d.m_Unit[0].strikeLeash=550;
    objects[20].team=2; objects[20].pos=Vector(150,0,0);
    raided={}; raided.hasBase=true; raided.basePos=objects[3].pos; raided.numBaseFoes=1; raided.baseFoes[0]=20;
    d.UpdateUnit(0,raided,10);
    Check(d.m_Unit[0].state!=STATE_STRIKE,"an escort comes home while the base is attacked");
    // Only this team's raiders count against the raid cap: the registry spans
    // every team in the match.
    Reset(d);
    d.m_NumUnits=3;
    d.m_Unit[0].job=true; d.m_Unit[0].role=ROLE_GUARD; d.m_Unit[0].state=STATE_PATROL;
    for(int i=1;i<3;++i) {
        const Handle h=4+i;
        objects[h].team=2; objects[h].pos=Vector(-500-100*i,0,0);
        d.m_Unit[i].h=h; d.m_Unit[i].job=true; d.m_Unit[i].role=ROLE_GUARD;
        d.m_Unit[i].state=STATE_STRIKE; d.m_Unit[i].target=20;
    }
    objects[20].team=2; objects[20].pos=Vector(150,0,0);
    d.m_NumSoft=1; d.m_Soft[0].h=20; d.m_Soft[0].team=2; d.m_Soft[0].pos=objects[20].pos; d.m_Soft[0].deployed=true;
    UnitDefense::TeamView raidView={}; raidView.hasBase=true; raidView.basePos=objects[3].pos;
    d.AssignStrikes(1,raidView,2);
    Check(d.m_Unit[0].state==STATE_STRIKE&&d.m_Unit[0].target==20,
        "another team's raiders do not consume this team's raid slots");
    Reset(d);
    d.m_NumUnits=3;
    d.m_Unit[0].job=true; d.m_Unit[0].role=ROLE_GUARD; d.m_Unit[0].state=STATE_PATROL;
    for(int i=1;i<3;++i) {
        objects[4+i].team=1; objects[4+i].pos=Vector(-500-100*i,0,0);
        d.m_Unit[i].h=4+i; d.m_Unit[i].job=true; d.m_Unit[i].role=ROLE_SECURE;
        d.m_Unit[i].state=STATE_STRIKE; d.m_Unit[i].target=20;
    }
    objects[20].team=2; objects[20].pos=Vector(150,0,0);
    d.m_NumSoft=1; d.m_Soft[0].h=20; d.m_Soft[0].team=2; d.m_Soft[0].pos=objects[20].pos; d.m_Soft[0].deployed=true;
    d.AssignStrikes(1,raidView,2);
    Check(d.m_Unit[0].state==STATE_STRIKE&&d.m_Unit[0].target==20,
        "Secure units are never counted as raiders");
    // A deployed turret pushed off its station drives back; the deployed
    // flag is not a reason to leave it there.
    Reset(d);
    Check(d.StartBaseTurret(2,40),"turret takes a base station before it is pushed off");
    const Vector baseStation(d.m_Turret[0].x,0,d.m_Turret[0].z);
    objects[2].pos=baseStation; objects[2].deployed=true; objects[2].cmd=CMD_NONE;
    d.m_Turn+=10; d.UpdateTurret(0,10);
    Check(d.m_Turret[0].job==TURRET_BASE_ON_STATION,"deployed turret at its station is done");
    objects[2].pos=Vector(baseStation.x+100,0,baseStation.z);
    d.m_Turn+=10; d.UpdateTurret(0,10);
    Check(d.m_Turret[0].job==TURRET_BASE_MOVING&&objects[2].cmd==CMD_GO,
        "a deployed turret pushed off its place drives back");
    // Deployed turrets obey the global repair threshold when Defend is given
    // once pocket service charges are exhausted, retain their reserved station
    // and return after recovery.
    for(bool deployed:{false,true}) {
        Reset(d);vrv::pocket::Of(2).charges=0;d.SetRepairRatio(0.25f);unitHealth[2]=0.1f;objects[2].deployed=deployed;
        bases[1][DLL_TEAM_SLOT_SERVICE]=7;objects[7].team=1;objects[7].cls="CLASS_SERVICE";objects[7].pos=Vector(0,0,-200);
        Check(d.StartBaseTurret(2,60),"a hurt turret accepts Defend before resupply");
        Check(d.m_Turret[0].repairSpot==7 && d.m_Turret[0].repairDepot==1,
            "deployed and mobile hurt turrets both start the real repair trip");
        const Vector post(d.m_Turret[0].x,0,d.m_Turret[0].z);
        Check(objects[2].cmd==CMD_GO && DistanceXZ(objects[2].where,objects[7].pos)<40,
            "Defend sends the hurt turret toward the repair bay instead of its station");
        d.m_Turn+=10;objects[2].pos=objects[7].pos;objects[2].cmd=CMD_NONE;unitHealth[2]=0.5f;
        d.UpdateTurret(0,10);
        Check(d.m_Turret[0].repairSpot==7 && objects[2].cmd==CMD_GET_REPAIR,"partial healing waits at the bay until the common recovery threshold");
        unitHealth[2]=0.95f;d.m_Turn+=10;d.UpdateTurret(0,10);
        Check(d.m_Turret[0].repairSpot==0 && DistanceXZ(post,Vector(d.m_Turret[0].x,0,d.m_Turret[0].z))<1,
            "a repaired turret keeps its original Defend station");
        Check(objects[2].cmd==CMD_GO,"a repaired turret drives back to the reserved post");
    }
    {
        Reset(d);vrv::pocket::Of(2).charges=0;d.SetRepairRatio(0.25f);unitHealth[2]=0.1f;
        bases[1][DLL_TEAM_SLOT_SERVICE]=7;objects[7].team=1;objects[7].cls="CLASS_SERVICE";objects[7].pos=Vector(0,0,-200);
        d.StartBaseTurret(2,60);d.m_Turn+=10;
        Goto(2,Vector(-500,0,500),0);d.UpdateTurret(0,10);
        Check(d.m_Turret[0].job==TURRET_NONE && objects[2].where.x==-500,"a manual GoTo interrupts the repair/return trip without being overwritten");
        Reset(d);vrv::pocket::Of(2).charges=0;d.SetRepairRatio(0);unitHealth[2]=0.1f;objects[2].deployed=true;
        Check(d.StartBaseTurret(2,60) && d.m_Turret[0].repairSpot==0,"global repair Off also applies to deployed turrets");
        Reset(d);vrv::pocket::Of(2).charges=0;d.SetRepairRatio(0.25f);unitHealth[2]=0.1f;objects[2].deployed=true;
        Check(d.StartBaseTurret(2,60) && d.m_Turret[0].repairSpot==0,"without a repair destination Defend retains a valid station");
    }
    // Damage after arrival must trigger the same repair/return trip as
    // damage at the instant Defend was issued, at every supported TPS,
    // once pocket service charges are spent.
    for(int tps:{10,20,30,60}) for(int job:{TURRET_ON_STATION,TURRET_SECURE_ON_STATION,TURRET_BASE_ON_STATION,TURRET_RING_ON_STATION}) {
        Reset(d);vrv::pocket::Of(2).charges=0;d.m_TPS=tps;d.SetRepairRatio(0.25f);
        Check(d.StartBaseTurret(2,60),"a healthy turret reserves a post before later damage");
        const Vector post(d.m_Turret[0].x,0,d.m_Turret[0].z);
        const int moving=job==TURRET_BASE_ON_STATION?TURRET_BASE_MOVING:job==TURRET_RING_ON_STATION?TURRET_RING_MOVING:
            job==TURRET_SECURE_ON_STATION?TURRET_SECURE_MOVING:TURRET_MOVING;
        objects[2].pos=post;objects[2].deployed=true;objects[2].cmd=CMD_NONE;d.m_Turret[0].job=job;
        if(job==TURRET_RING_ON_STATION)d.m_Turret[0].pool=4; // Ring jobs reserve a hostile base, not our recycler.
        d.m_Turn+=tps;unitHealth[2]=0.14f;
        // No aid yet: keep the station and retry when a bay appears.
        d.UpdateTurret(0,tps);
        Check(!d.m_Turret[0].repairSpot && d.m_Turret[0].job==job,"without aid a hurt stationed turret keeps defending");
        bases[1][DLL_TEAM_SLOT_SERVICE]=7;objects[7].team=1;objects[7].cls="CLASS_SERVICE";objects[7].pos=Vector(0,0,-200);
        d.m_Turn+=tps;d.UpdateTurret(0,tps);
        Check(d.m_Turret[0].repairSpot==7 && d.m_Turret[0].job==moving && objects[2].cmd==CMD_GO,
            "a turret hurt after stationing packs up for repair in every defense mode");
        Check(DistanceXZ(post,Vector(d.m_Turret[0].x,0,d.m_Turret[0].z))<0.01f,"the repair trip preserves the reserved post");
        objects[2].deployed=false;objects[2].pos=Vector(0,0,-100);
        objects[9].team=2;objects[9].pos=Vector(60,0,-100);shotAt[2]=1;shooterOf[2]=9;
        const Vector repairWhere=objects[2].where;
        d.m_Turn+=tps;d.UpdateTurret(0,tps);
        Check(objects[2].cmd==CMD_GO && DistanceXZ(repairWhere,objects[2].where)<0.01f && d.m_Turret[0].repairSpot==7,
            "incoming fire does not turn a repair trip into a new dig-in post");
        Check(DistanceXZ(post,Vector(d.m_Turret[0].x,0,d.m_Turret[0].z))<0.01f,"incoming fire on repair preserves the return station");
        objects[2].pos=objects[7].pos;objects[2].cmd=CMD_NONE;d.m_Turn+=tps;d.UpdateTurret(0,tps);
        Check(objects[2].cmd==CMD_GET_REPAIR && d.m_Turret[0].repairSpot==7,"arrival asks the bay to repair the stationed turret");
        unitHealth[2]=0.95f;d.m_Turn+=tps;d.UpdateTurret(0,tps);
        Check(!d.m_Turret[0].repairSpot && d.m_Turret[0].job==moving && objects[2].cmd==CMD_GO && DistanceXZ(objects[2].where,post)<0.01f,
            "recovery resumes the original defense mode and post");
        objects[2].pos=Vector(0.5f*post.x,0,0.5f*post.z);d.m_Turn+=tps;d.UpdateTurret(0,tps);
        Check(DistanceXZ(post,Vector(d.m_Turret[0].x,0,d.m_Turret[0].z))<0.01f,
            "shots already received during repair do not dig in on the return trip");
        objects[2].pos=post;objects[2].deployed=true;objects[2].cmd=CMD_NONE;d.m_Turn+=tps;d.UpdateTurret(0,tps);
        Check(d.m_Turret[0].job==job,"the repaired turret returns to station duty");
    }
    for(int cmd:{CMD_GO,CMD_DEFEND,CMD_FOLLOW}) {
        Reset(d);vrv::pocket::Of(2).charges=0;d.SetRepairRatio(0.25f);d.StartBaseTurret(2,60);
        const Vector post(d.m_Turret[0].x,0,d.m_Turret[0].z);
        objects[2].pos=post;objects[2].deployed=true;objects[2].cmd=CMD_NONE;d.m_Turret[0].job=TURRET_BASE_ON_STATION;
        bases[1][DLL_TEAM_SLOT_SERVICE]=7;objects[7].team=1;objects[7].cls="CLASS_SERVICE";objects[7].pos=Vector(0,0,-200);
        unitHealth[2]=0.14f;objects[2].cmd=cmd;objects[2].where=Vector(-500,0,500);d.m_Turn+=10;d.UpdateTurret(0,10);
        Check(d.m_Turret[0].job==TURRET_NONE && objects[2].cmd==cmd && !d.m_Turret[0].repairSpot,
            "a new manual order wins over station repair");
    }
    Reset(d);vrv::pocket::Of(2).charges=0;d.SetRepairRatio(0);d.StartBaseTurret(2,60);unitHealth[2]=0.14f;
    objects[2].pos=Vector(d.m_Turret[0].x,0,d.m_Turret[0].z);objects[2].deployed=true;objects[2].cmd=CMD_NONE;
    d.m_Turret[0].job=TURRET_BASE_ON_STATION;
    bases[1][DLL_TEAM_SLOT_SERVICE]=7;objects[7].team=1;objects[7].cls="CLASS_SERVICE";objects[7].pos=Vector(0,0,-200);
    d.m_Turn+=10;d.UpdateTurret(0,10);
    Check(d.m_Turret[0].job==TURRET_BASE_ON_STATION && !d.m_Turret[0].repairSpot,"repair Off also keeps a damaged stationed turret on duty");
    Reset(d);vrv::pocket::Of(2).charges=0;d.SetRepairRatio(0.25f);d.StartBaseTurret(2,60);
    {
        const Vector post(d.m_Turret[0].x,0,d.m_Turret[0].z);
        objects[2].pos=post;objects[2].deployed=true;objects[2].cmd=CMD_NONE;d.m_Turret[0].job=TURRET_BASE_ON_STATION;
        unitHealth[2]=0.14f;objects[20].team=1;objects[20].pos=Vector(65,0,20);
        d.m_NumPods=1;d.m_Pod[0]={20,objects[20].pos,true,true};
        d.m_NextTick=1;d.m_TPS=30;
        for(int turn=0;turn<30 && !d.m_Turret[0].repairSpot;++turn) {++d.m_Turn;d.UpdateTurret(0,30);}
        Check(d.m_Turret[0].repairSpot==20 && !d.m_Turret[0].repairDepot && objects[2].cmd==CMD_GO && DistanceXZ(objects[2].where,objects[20].pos)<0.01f,
            "staggered repair polling finds a friendly pod for a hurt stationed turret within one second");
        objects[2].pos=objects[20].pos;objects[20].team=0;unitHealth[2]=0.95f;objects[2].cmd=CMD_NONE;d.m_Turn+=30;d.UpdateTurret(0,30);
        Check(!d.m_Turret[0].repairSpot && objects[2].cmd==CMD_GO && DistanceXZ(objects[2].where,post)<0.01f,
            "a consumed repair pod sends the recovered turret back to its post");
    }
    // Dead or foreign team-slot objects never anchor Secure or repair.
    Reset(d);
    bases[2][0]=5; objects[5].team=2; objects[5].cls="CLASS_RECYCLER"; objects[5].pos=Vector(100,0,0);
    Check(!d.SecurePoolSafe(1,Vector(100,0,0),Vector(100,0,0),10,UnitDefense::SECURE_SIDE,false),
        "a live enemy base excludes a Secure pool");
    objects[5].team=0;
    Check(d.SecurePoolSafe(1,Vector(100,0,0),Vector(100,0,0),10,UnitDefense::SECURE_SIDE,false),
        "a dead enemy base slot no longer excludes the pool");
    bases[1][DLL_TEAM_SLOT_SERVICE]=7;
    objects[7].team=1; objects[7].cls="CLASS_SERVICE"; objects[7].pos=Vector(50,0,0);
    bool depot=false;
    Check(d.RepairSpot(1,Vector(0,0,0),750,depot,true,false)==7&&depot,"a live service bay is a repair spot");
    objects[7].team=0;
    depot=false;
    Check(d.RepairSpot(1,Vector(0,0,0),750,depot,true,false)==0&&!depot,"a dead service bay is not a repair spot");
    // Covering structures free the mobile force for unfortified allied pools.
    for(int condition=0;condition<6;++condition) {
        Reset(d);
        objects[310].team=3;objects[310].cls="CLASS_TURRET";
        objects[310].pos=Vector(600,0,160);objects[310].weaponRange=250;
        d.m_NumGuns=1;d.m_Gun[0]={310,3,objects[310].pos};
        d.m_NumScavEntries=2;
        for(int p=0;p<2;++p) {
            const Handle h=302+p;objects[h].team=p?3:1;objects[h].cls="CLASS_EXTRACTOR";
            objects[h].pos=p?Vector(900,0,600):Vector(600,0,0);
            d.m_ScavEntry[p]={h,objects[h].team,objects[h].pos,true};
        }
        objects[2].pos=Vector(550,0,0);objects[2].cmd=CMD_HUNT;
        if(condition==1) unpowered[310]=true;
        if(condition==2) objects[310].team=0;
        if(condition==3) objects[310].weaponRange=75;
        if(condition==4) objects[310].team=2; // The cached team is stale.
        if(condition==5) terrain=8;
        d.StartTurrets(1);
        Check(d.m_Turret[0].job==TURRET_MOVING && d.m_Turret[0].pool==(condition==0?303:302),
            "Defend Pools skips allied tower coverage only when live power, ownership, range and terrain allow it");
    }
    {
        Reset(d);d.m_NumDeposits=0;objects[4].weaponRange=350;
        const Handle h=2;d.StartSecureTurrets(1,&h,1,NULL,0,UnitDefense::SECURE_AGGRESSIVE);
        const auto &T=d.m_Turret[0];const Vector goal(T.x,0,T.z);
        Check(T.job==TURRET_RING_MOVING && DistanceXZ(goal,objects[4].pos)>=390,
            "Aggressive blockades a fortified base beyond the old 320m cap even with no empty pools");
        const Vector first=(T.viaX||T.viaZ)?Vector(T.viaX,0,T.viaZ):goal;
        Check(d.SecurePoolSafe(1,objects[h].pos,first,0,UnitDefense::SECURE_AGGRESSIVE,false,true) &&
            d.SecurePoolSafe(1,first,goal,0,UnitDefense::SECURE_AGGRESSIVE,false,true),
            "the wider blockade still routes outside fixed gun reach");
    }
    {
        Reset(d);d.m_NumDeposits=0;objects[5].pos=objects[4].pos;objects[5].weaponRange=600;
        d.m_NumFoes=1;d.m_Foe[0]={5,2,objects[5].pos,false};
        const Handle h=2;d.StartSecureTurrets(1,&h,1,NULL,0,UnitDefense::SECURE_AGGRESSIVE);
        Check(d.m_Turret[0].job==TURRET_RING_MOVING,
            "passing enemy combat craft do not turn Aggressive into Defend before dispatch");
        Check(!d.SecurePoolSafe(1,objects[5].pos,objects[5].pos,0,UnitDefense::SECURE_SIDE),
            "Side retains its cautious policy against field combat");
    }
    {
        Reset(d);d.m_NumDeposits=0;terrain=9;objects[4].pos.y=80;
        const Handle h=2;d.StartSecureTurrets(1,&h,1,NULL,0,UnitDefense::SECURE_AGGRESSIVE);
        const auto &T=d.m_Turret[0];
        Check(T.job==TURRET_RING_MOVING && !TerrainView(Vector(T.x,0,T.z),objects[4].pos),
            "Aggressive covers visible exits when a mesa hides the recycler itself");
    }
    // Spare turrets move on as soon as a working tower covers their pool.
    Reset(d);{
        objects[300].team=1;objects[300].cls="CLASS_RECYCLER";bases[1][DLL_TEAM_SLOT_RECYCLER]=300;
        objects[301].team=2;objects[301].cls="CLASS_RECYCLER";objects[301].pos=Vector(2000,0,0);bases[2][DLL_TEAM_SLOT_RECYCLER]=301;
        const Vector pools[3]={Vector(600,0,0),Vector(900,0,300),Vector(300,0,-400)};
        d.m_NumScavEntries=3;
        for(int i=0;i<3;++i) {objects[302+i].team=1;objects[302+i].cls="CLASS_EXTRACTOR";objects[302+i].pos=pools[i];
            d.m_ScavEntry[i].h=302+i;d.m_ScavEntry[i].team=1;d.m_ScavEntry[i].deployed=true;d.m_ScavEntry[i].pos=pools[i];}
        objects[310].team=1;objects[310].cls="CLASS_TURRET";objects[310].pos=Vector(620,0,30);
        d.m_NumGuns=1;d.m_Gun[0].h=310;d.m_Gun[0].team=1;d.m_Gun[0].pos=objects[310].pos;
        d.m_NumTurrets=3;
        for(int k=0;k<3;++k) {const Handle h=320+k;objects[h].team=1;objects[h].cls="CLASS_TURRETTANK";objects[h].pos=Vector(640.0f+10*k,0,-30);
            d.m_Turret[k]={};d.m_Turret[k].h=h;d.m_Turret[k].job=TURRET_ON_STATION;d.m_Turret[k].pool=302;d.m_Turret[k].slot=k;
            d.m_Turret[k].x=objects[h].pos.x;d.m_Turret[k].z=objects[h].pos.z;d.m_Turret[k].started=d.m_Turn-1000;}
        objects[320].deployed=true;
        unpowered[310]=true;d.RebalancePoolTurrets(1);
        Check(d.m_Turret[0].pool==302&&d.m_Turret[1].pool==302&&d.m_Turret[2].pool==302,
            "a tower losing power cannot release the pool's guards");
        unpowered[310]=false;
        objects[350].team=2;objects[350].pos=pools[0];d.m_NumFoes=1;d.m_Foe[0]={350,2,objects[350].pos,false};
        d.RebalancePoolTurrets(1);
        Check(d.m_Turret[0].pool==302&&d.m_Turret[1].pool==302&&d.m_Turret[2].pool==302,
            "a covered pool under attack retains its mobile support");
        d.m_NumFoes=0;objects[350].team=0;
        d.RebalancePoolTurrets(1);
        Check(d.m_Turret[0].job==TURRET_MOVING&&d.m_Turret[0].pool!=302,"one working tower releases the deployed guard for an unfortified pool too");
        Check(d.m_Turret[1].job==TURRET_MOVING&&d.m_Turret[2].job==TURRET_MOVING&&d.m_Turret[1].pool!=302&&d.m_Turret[2].pool!=302,
            "the two spare turrets move on");
        Check(d.m_Turret[1].pool==303,"the first goes to the undefended pool nearest the enemy");
        Check(d.m_Turret[2].pool==304,"the next to the pool that has nobody yet");
        objects[311].team=1;objects[311].cls="CLASS_TURRET";objects[311].pos=Vector(580,0,-30);
        d.m_NumGuns=2;d.m_Gun[1].h=311;d.m_Gun[1].team=1;d.m_Gun[1].pos=objects[311].pos;
        d.RebalancePoolTurrets(1);
        Check(d.m_Turret[0].job==TURRET_MOVING&&d.m_Turret[0].pool!=302,"with two towers, the last turret moves on too");
        Reset(d);
        bases[1][DLL_TEAM_SLOT_RECYCLER]=300;objects[300].team=1;objects[300].cls="CLASS_RECYCLER";
        bases[2][DLL_TEAM_SLOT_RECYCLER]=301;objects[301].team=2;objects[301].cls="CLASS_RECYCLER";objects[301].pos=Vector(2000,0,0);
        d.m_NumScavEntries=2;
        for(int i=0;i<2;++i) {objects[302+i].team=1;objects[302+i].cls="CLASS_EXTRACTOR";objects[302+i].pos=pools[i];
            d.m_ScavEntry[i].h=302+i;d.m_ScavEntry[i].team=1;d.m_ScavEntry[i].deployed=true;d.m_ScavEntry[i].pos=pools[i];}
        d.m_NumTurrets=2;
        for(int k=0;k<2;++k) {const Handle h=320+k;objects[h].team=1;objects[h].cls="CLASS_TURRETTANK";objects[h].pos=Vector(640.0f+10*k,0,-30);
            d.m_Turret[k]={};d.m_Turret[k].h=h;d.m_Turret[k].job=TURRET_ON_STATION;d.m_Turret[k].pool=302;d.m_Turret[k].started=d.m_Turn-1000;}
        d.m_NumGuns=0;
        d.RebalancePoolTurrets(1);
        Check(d.m_Turret[0].pool==302&&d.m_Turret[1].pool==302&&d.m_Turret[0].job==TURRET_ON_STATION,"no tower at the pool: its turrets stay");
    }
    {
        Reset(d);standFire=0;
        auto& guard=d.m_Unit[0];guard.job=1;guard.role=ROLE_PICKET;guard.state=STATE_RESPOND;guard.target=4;
        objects[1].weaponRange=400;objects[4].pos=objects[5].pos=Vector(300,0,0);
        objects[4].cls="CLASS_WINGMAN";objects[5].cls="CLASS_TURRET";objects[5].weaponRange=200;
        d.m_NumGuns=1;d.m_Gun[0]={5,2,objects[5].pos};
        UnitDefense::TeamView view={};view.hasBase=true;
        Attack(1,4,0);guard.orderCmd=CMD_ATTACK;guard.orderWho=4;
        d.UpdateUnit(0,view,10);
        Check(objects[1].cmd!=CMD_ATTACK && standFire==1,"an unsupported Defend unit fires at range without native pursuit into a gun tower");
        objects[1].pos=Vector(120,0,0);++d.m_Turn;d.UpdateUnit(0,view,10);
        Check(objects[1].cmd==CMD_GO && DistanceXZ(objects[1].where,objects[5].pos)>=240,
            "a guard already inside tower coverage retreats outside the actual gun reach");
        objects[1].pos=Vector(0,0,0);objects[1].weaponRange=100;++d.m_Turn;standFire=0;d.UpdateUnit(0,view,10);
        Check(objects[1].cmd!=CMD_ATTACK && standFire==0,"short range never causes a lone guard to close into a protected target");
        d.m_NumFoes=2;
        for(int i=0;i<2;++i) {objects[6+i].team=1;objects[6+i].cls="CLASS_WINGMAN";objects[6+i].pos=Vector(0,0,20.0f*i);
            d.m_Foe[i]={6+i,1,objects[6+i].pos,false};}
        ++d.m_Turn;d.GiveAttack(0,4);
        Check(objects[1].cmd==CMD_ATTACK,"three nearby combat craft may attack one protected target together");
        objects[7].cls="CLASS_SERVICE";++d.m_Turn;d.GiveAttack(0,4);
        Check(objects[1].cmd!=CMD_ATTACK,"a medic does not count as combat support for a tower assault");
        objects[7].cls="CLASS_WINGMAN";objects[7].pos=Vector(-500,0,0);++d.m_Turn;d.GiveAttack(0,4);
        Check(objects[1].cmd!=CMD_ATTACK,"distant friendly combat does not authorize a solo assault");
        objects[7].pos=Vector();objects[8].team=2;objects[8].cls="CLASS_TURRET";objects[8].weaponRange=200;objects[8].pos=Vector(310,0,30);
        objects[9]=objects[8];objects[9].pos.z=-30;d.m_NumGuns=3;d.m_Gun[1]={8,2,objects[8].pos};d.m_Gun[2]={9,2,objects[9].pos};
        ++d.m_Turn;d.GiveAttack(0,4);
        Check(objects[1].cmd!=CMD_ATTACK,"three craft do not rush a battery of three defensive guns");
        d.m_NumGuns=0;++d.m_Turn;d.GiveAttack(0,4);
        Check(objects[1].cmd==CMD_ATTACK,"ordinary field combat retains native attack behavior");
    }
    {
        Reset(d);terrain=1; // The engine can path around a ridge our straight probe rejects.
        auto &post=d.m_Turret[0];post.job=TURRET_RING_MOVING;post.pool=4;
        post.x=1800;post.z=0;post.started=d.m_Turn-10;post.orderCmd=CMD_GO;
        Goto(2,OnGround(post.x,post.z),1);
        d.UpdateTurret(0,10);
        Check(post.job==TURRET_RING_MOVING&&post.x==1800&&post.z==0,
            "an accepted aggressive engine route survives the next defense tick instead of being repeatedly reassigned");
    }
    {
        Reset(d);terrain=10;terrainCalls=0;d.m_NumTurrets=15;
        Handle squad[15];for(int n=0;n<15;++n) {squad[n]=200+n;objects[squad[n]].team=1;objects[squad[n]].cls="CLASS_TURRETTANK";d.m_Turret[n].h=squad[n];}
        const auto planStart=std::chrono::steady_clock::now();
        d.StartSecureTurrets(1,squad,15,nullptr,0,UnitDefense::SECURE_AGGRESSIVE);
        const auto planUs=std::chrono::duration_cast<std::chrono::microseconds>(
            std::chrono::steady_clock::now()-planStart).count();
        printf("Perimeter terrain probes: %d (%lld us for the 15-turret order)\n",terrainCalls,
            static_cast<long long>(planUs));
        Check(terrainCalls<300000,"a fifteen-turret valley order bounds terrain probes instead of nesting full route searches per candidate");
    }
    // Player Nav ownership, independent switches and near/far order. These
    // execute the production allocator and subsequent update, not a model.
    for(bool turret:{false,true}) for(int priority:{0,1}) {
        Reset(d);vrv::orders::teamRules={};
        int settings[4]={turret?1:0,priority,turret?0:1,priority};d.SetSecureNav(1,settings);
        for(int n=0;n<2;++n) {objects[100+n].team=1;objects[100+n].cls="CLASS_NAVBEACON";objects[100+n].pos=Vector(1200.0f+300*n,0,0);}
        objects[102]=objects[101];objects[102].team=3;objects[102].pos.x=1700;
        objects[103]=objects[101];objects[103].team=2;objects[103].pos.x=1800;
        Secure(d,turret);
        Check((turret?d.m_Turret[0].pool:d.m_Unit[0].post)==(priority?100:101),"Nav priority uses player distance and only their own markers");
        Check((turret?d.m_Turret[0].slot:d.m_Unit[0].slot)>=kSECURE_NAV_SLOT,"Nav job retains its identity in the saved secure slot");
        d.m_Turn+=120;UnitDefense::TeamView navView={};
        if(turret) d.UpdateTurret(0,10);else d.UpdateSecureUnit(0,navView,10);
        Check((turret?d.m_Turret[0].pool:d.m_Unit[0].post)==(priority?100:101),"Nav assignment survives controller updates");
    }
    for(bool turret:{false,true}) {
        Reset(d);vrv::orders::teamRules={};
        int settings[4]={1,0,1,0};d.SetSecureNav(1,settings);d.SetSecureNav(3,settings);
        objects[100].team=1;objects[100].cls="CLASS_NAVBEACON";objects[100].pos=Vector(1500,0,0);
        objects[101].team=3;objects[101].cls="CLASS_NAVBEACON";objects[101].pos=Vector(1700,0,100);
        objects[200].team=objects[201].team=3;playerOf[3]=200;
        objects[200].cls="CLASS_WINGMAN";objects[201].cls="CLASS_TURRETTANK";
        d.m_Unit[1].h=200;d.m_NumUnits=2;d.m_Turret[1].h=201;d.m_NumTurrets=2;
        Secure(d,turret);
        Check((turret?d.m_Turret[0].pool:d.m_Unit[0].post)==100,"commander Secure Pools ignores the allied Thug's farther Nav");
        const Handle thug=turret?201:200;
        const int accepted=turret?d.StartSecureTurrets(3,&thug,1,nullptr,0,UnitDefense::SECURE_AGGRESSIVE):d.StartSecureUnits(3,&thug,1,nullptr,0);
        Check(accepted==1&&(turret?d.m_Turret[1].pool:d.m_Unit[1].post)==101,"Thug Secure Pools uses its own Nav while sharing the commander's base");
        Check(d.SecureNavTier(1,101)==3&&d.SecureNavTier(3,100)==3,"alliance never grants reciprocal ownership of Nav points");
        int off[4]={0,1,0,1};d.SetSecureNav(3,off);
        Check(d.m_SecureNav[1][0]==1&&d.m_SecureNav[1][2]==1&&d.m_SecureNav[3][0]==0&&d.m_SecureNav[3][2]==0,
            "Thug Nav switches and priorities leave the commander's policy unchanged");
        playerOf[3]=0;
    }
    for(bool turret:{false,true}) {
        Reset(d);int settings[4]={turret?0:1,0,turret?1:0,0};d.SetSecureNav(1,settings);
        objects[100].team=1;objects[100].cls="CLASS_NAVBEACON";objects[100].pos=Vector(1500,0,0);
        Secure(d,turret);
        Check((turret?d.m_Turret[0].pool:d.m_Unit[0].post)!=100,"each Nav toggle is independent of the other unit class");
    }
    for(bool turret:{false,true}) {
        Reset(d);int settings[4]={1,0,1,0};d.SetSecureNav(1,settings);
        Handle group[10];
        d.m_NumUnits=turret?1:10;d.m_NumTurrets=turret?10:1;
        for(int n=0;n<10;++n) {group[n]=200+n;objects[200+n].team=1;objects[200+n].cls=turret?"CLASS_TURRETTANK":"CLASS_WINGMAN";
            if(turret)d.m_Turret[n].h=200+n;else d.m_Unit[n].h=200+n;}
        for(int n=0;n<3;++n) {objects[100+n].team=1;objects[100+n].cls="CLASS_NAVBEACON";objects[100+n].pos=Vector(n?1400.0f+200*n:100.0f,0,0);}
        // Explicitly exclude AutoBaseNav even when threatened.
        d.SetBaseNav(1,102);
        if(turret) d.StartSecureTurrets(1,group,10,nullptr,0,UnitDefense::SECURE_AGGRESSIVE);
        else d.StartSecureUnits(1,group,10,nullptr,0);
        int nav=0,perimeter=0,rear=0;
        for(int n=0;n<10;++n) {
            if(turret) {nav+=d.m_Turret[n].pool==101;perimeter+=d.m_Turret[n].job==TURRET_RING_MOVING;
                rear+=d.m_Turret[n].pool==100 || d.m_Turret[n].pool==102;}
            else {nav+=d.m_Unit[n].post==101;perimeter+=d.m_Unit[n].job && d.m_Unit[n].slot<0;
                rear+=d.m_Unit[n].post==100 || d.m_Unit[n].post==102;}
        }
        Check(nav==4 && perimeter==6 && rear==0,"few useful Nav points keep their coverage; all surplus closes the enemy perimeter");
    }
    {
        Reset(d);int settings[4]={0,0,1,0};d.SetSecureNav(1,settings);
        for(int n=0;n<3;++n) {objects[100+n].team=1;objects[100+n].cls="CLASS_NAVBEACON";objects[100+n].pos=Vector(1200.0f+250*n,0,0);}
        Handle squad[3]={200,201,202};
        for(int n=0;n<3;++n) {objects[squad[n]].team=1;objects[squad[n]].cls="CLASS_WINGMAN";}
        Check(d.StartSecureUnits(1,squad,3,nullptr,0)==3,"a multi-unit Nav order is fully consumed");
        std::set<Handle> assigned;
        for(int u=0;u<d.m_NumUnits;++u) if(d.m_Unit[u].slot>=kSECURE_NAV_SLOT) assigned.insert(d.m_Unit[u].post);
        Check(assigned.size()==3,"each unoccupied useful Nav gets one unit before any gets two");
        objects[203].team=1;objects[203].cls="CLASS_WINGMAN";Handle later=203;
        d.StartSecureUnits(1,&later,1,nullptr,0);
        int count[3]={};for(int u=0;u<d.m_NumUnits;++u) if(d.m_Unit[u].job && d.m_Unit[u].post>=100 && d.m_Unit[u].post<=102) ++count[d.m_Unit[u].post-100];
        Check(count[0]==1 && count[1]==1 && count[2]==2,"later orders count existing Nav reservations and break ties far first");
        objects[102].team=0;d.m_Turn+=120;UnitDefense::TeamView navView={};
        for(int u=0;u<d.m_NumUnits;++u) if(d.m_Unit[u].job)d.UpdateSecureUnit(u,navView,10);
        bool deleted=false;for(int u=0;u<d.m_NumUnits;++u) if(d.m_Unit[u].job && d.m_Unit[u].post==102)deleted=true;
        Check(!deleted,"deleted Nav markers release their units for useful assignments");
    }
    {
        Reset(d);int settings[4]={0,0,1,0};d.SetSecureNav(1,settings);
        objects[100].team=1;objects[100].cls="CLASS_NAVBEACON";objects[100].pos=Vector(600,0,0);
        Secure(d,false);Check(d.m_Unit[0].post==100,"an unclaimed forward zone is useful before a nearer enemy front appears");
        objects[101]=objects[100];objects[101].pos=Vector(1600,0,0);d.m_Turn+=120;
        UnitDefense::TeamView navView={};d.UpdateSecureUnit(0,navView,10);
        Check(d.m_Unit[0].post==101,"secure units advance from an old marker when a useful frontline Nav appears");
        objects[20].team=1;objects[20].cls="CLASS_EXTRACTOR";objects[20].pos=objects[101].pos;
        d.m_NumScavEntries=1;d.m_ScavEntry[0]={20,1,objects[20].pos,true};
        Check(d.SecureNavTier(1,101)==0,"a friendly extractor on the active enemy perimeter does not dismiss combat work");
        saveBytes.clear();saveCursor=0;Check(d.TransferRuntime(false),"Nav and combat perimeter jobs save without changing defense records");
        UnitDefense joined;Check(joined.TransferRuntime(true)&&joined.m_Unit[0].post==101&&joined.m_Unit[0].slot>=kSECURE_NAV_SLOT,
            "save/join retains Nav identity and the current assignment");
    }
    vrv::orders::teamRules={};
    // A nominal pool is not a usable objective: the owner saw all eight
    // accepted Secure orders demoted to Defend instead of trying exits.
    for(int mode:{UnitDefense::SECURE_SIDE,UnitDefense::SECURE_MID,UnitDefense::SECURE_AGGRESSIVE}) {
        Reset(d);terrain=12;objects[4].pos=Vector(-1800,0,0);
        objects[1].cls="CLASS_WINGMAN";d.SetSecureMode(1,mode);
        Secure(d,false);
        Check(d.m_Unit[0].role==ROLE_SECURE && d.m_Unit[0].slot<0 && d.m_Unit[0].post==4 && objects[1].cmd==CMD_GO,
            "inaccessible remaining pool sends combat units to enemy exits in every routing mode");
        Check(!TerrainIsWater(objects[1].where.x,objects[1].where.z),"perimeter fallback never weakens terrain safety");
    }
    {
        std::vector<Assignment> firstPeer;
        for(bool reverse:{false,true}) {
            Reset(d);terrain=12;objects[4].pos=Vector(-1800,0,0);d.m_NumUnits=8;
            Handle squad[8];
            for(int n=0;n<8;++n) {
                const int h=200+n;objects[h].team=1;objects[h].cls="CLASS_WINGMAN";
                objects[h].pos=Vector(-10.0f*n,0,20.0f*n);
                d.m_Unit[reverse?7-n:n].h=h;squad[n]=reverse?207-n:h;
            }
            Check(d.StartSecureUnits(1,squad,8,d.m_Deposit,d.m_NumDeposits)==8,"all eight accepted Secure orders receive jobs");
            std::vector<Assignment> assigned;std::set<int> sectors;
            for(int u=0;u<8;++u) {
                const auto& unit=d.m_Unit[u];const auto& craft=objects[unit.h];
                Check(unit.role==ROLE_SECURE && unit.slot<0 && unit.post==4 && craft.cmd==CMD_GO,
                    "entire squad patrols the perimeter when its final pool is inaccessible");
                sectors.insert(unit.slot);assigned.push_back({unit.h,unit.role,unit.slot,unit.post,craft.where.x,craft.where.z});
            }
            Check(sectors.size()==8,"surplus squad spreads over distinct enemy exit posts");
            std::sort(assigned.begin(),assigned.end(),[](const Assignment& a,const Assignment& b){return a.h<b.h;});
            if(!reverse) firstPeer=assigned;
            else for(size_t n=0;n<assigned.size();++n) Check(SameAssignment(assigned[n],firstPeer[n]),
                "opposite peer registration and selection order produce identical perimeter jobs");
        }
    }
    TestUncoveredBaseExtractor(d);
    {
        Reset(d);objects[1].cls="CLASS_WINGMAN";Secure(d,false);
        Check(d.m_Unit[0].role==ROLE_SECURE && d.m_Unit[0].post==10,"reachable pool keeps priority before it is captured");
        objects[20].team=1;objects[20].cls="CLASS_EXTRACTOR";objects[20].pos=objects[10].pos;objects[20].deployed=true;
        d.m_NumScavEntries=1;d.m_ScavEntry[0]={20,1,objects[20].pos,true};
        UnitDefense::TeamView view={};d.UpdateSecureUnit(0,view,10);
        Check(d.m_Unit[0].role==ROLE_SECURE && d.m_Unit[0].slot<0 && d.m_Unit[0].post==4,
            "allied capture releases Secure unit to enemy perimeter instead of a permanent extractor guard");
    }
    {
        Reset(d);objects[1].cls="CLASS_WINGMAN";
        objects[20].team=1;objects[20].cls="CLASS_EXTRACTOR";objects[20].pos=objects[10].pos;objects[20].deployed=true;
        d.m_NumScavEntries=1;d.m_ScavEntry[0]={20,1,objects[20].pos,true};
        Secure(d,false);Check(d.m_Unit[0].slot<0 && d.m_Unit[0].post==4,"all pools captured starts an enemy perimeter patrol");
        d.SetQuiet(true);UnitDefense::TeamView view={};
        objects[1].pos=objects[1].where;objects[1].cmd=CMD_NONE;
        d.UpdateSecureUnit(0,view,10);const Vector first=objects[1].where;
        objects[1].pos=first;objects[1].cmd=CMD_NONE;d.m_Turn=d.m_Unit[0].nextPatrol+1;
        d.UpdateSecureUnit(0,view,10);
        Check(DistanceXZ(first,objects[1].where)>10 && objects[1].cmd==CMD_GO,
            "Defend Quiet never freezes an arrived Secure perimeter patrol");
        Check(d.m_Unit[0].post==4 && d.m_Unit[0].role==ROLE_SECURE,"patrol retains its enemy exit assignment");
        saveBytes.clear();saveCursor=0;Check(d.TransferRuntime(false),"active perimeter patrol saves in the existing layout");
        auto joined=std::make_unique<UnitDefense>();Check(joined->TransferRuntime(true) && joined->m_Unit[0].slot==d.m_Unit[0].slot &&
            joined->m_Unit[0].nextPatrol==d.m_Unit[0].nextPatrol,"late join preserves current perimeter patrol and cadence");
    }
    {
        Reset(d);d.BeginDefend(0);unitMaxAmmo[1]=1000;unitAmmo[1]=0;
        d.m_Unit[0].state=STATE_RESPOND;d.m_Unit[0].target=4;
        Attack(1,4,0);d.m_Unit[0].orderCmd=CMD_ATTACK;d.m_Unit[0].orderWho=4;
        UnitDefense::TeamView homeView={};homeView.hasBase=true;homeView.basePos=Vector();homeView.enemyDir=Vector(1,0,0);
        d.UpdateUnit(0,homeView,10);
        Check(d.m_Unit[0].job&&d.m_Unit[0].state==STATE_REPAIR&&objects[1].cmd!=CMD_ATTACK,
            "empty Defend scout retreats and waits while no service resource exists instead of attacking");
        d.GiveAttack(0,4);
        Check(objects[1].cmd!=CMD_ATTACK&&d.m_Unit[0].state==STATE_REPAIR,"a defense alarm cannot recall an empty-ammo scout into combat");
        objects[20].team=1;objects[20].pos=Vector(-1200,0,0);d.m_NumPods=1;d.m_Pod[0]={20,objects[20].pos,false,true};
        d.m_Turn+=60;d.UpdateUnit(0,homeView,10);
        Check(d.m_Unit[0].repairSpot==20&&objects[1].cmd==CMD_GO,"an empty scout finds a safe ammo pod beyond the old750m cutoff");
        shotAt[1]=gameTime;shooterOf[1]=4;d.m_Turn+=2;d.UpdateUnit(0,homeView,10);
        Check(d.m_Unit[0].state==STATE_REPAIR&&objects[1].cmd!=CMD_ATTACK,"incoming fire does not replace the active reload trip with an empty attack");
        unitAmmo[1]=0.9f;objects[1].pos=objects[20].pos;objects[1].cmd=CMD_NONE;
        d.m_Turn+=2;d.UpdateUnit(0,homeView,10);
        Check(d.m_Unit[0].job&&d.m_Unit[0].state!=STATE_REPAIR,"a reloaded scout resumes its original Defend job");
    }
    {
        Reset(d);d.BeginDefend(0);d.SetRepairRatio(0.25f);unitHealth[1]=0.6f;unitMaxAmmo[1]=1000;unitAmmo[1]=0;
        objects[30].team=3;objects[30].cls="CLASS_ARMORY";bases[3][DLL_TEAM_SLOT_ARMORY]=30;
        Check(d.UpdateRepair(0,10)&&d.m_Unit[0].repairSpot==30&&objects[1].cmd==CMD_GET_RELOAD,
            "an ammo-only trip uses the allied armory's native reload order");
        unitAmmo[1]=0.9f;d.m_Turn+=2;
        Check(!d.UpdateRepair(0,10)&&d.m_Unit[0].job,"an armory refill does not wait for health the armory cannot repair");
    }
    {
        ScanFixture scan;Reset(scan);objects[20].team=2;objects[20].cls="CLASS_BUILDING";objects[20].pos=Vector(80,0,20);
        scan.ScanNow();bool found=false;
        for(int i=0;i<scan.m_NumSoft;++i) if(scan.m_Soft[i].h==20) found=true;
        Check(found,"the production scan includes hostile structures beyond extractors and support craft");
    }
    {
        Reset(d);objects[1].pos=Vector(1900,0,0);objects[4].cls="CLASS_BUILDING";
        d.BeginDefend(0);d.m_Unit[0].role=ROLE_PICKET;
        d.m_NumSoft=1;d.m_Soft[0]={4,2,objects[4].pos,false};d.m_NumFoes=2;
        for(int i=0;i<2;++i) {objects[6+i].team=1;objects[6+i].cls="CLASS_WINGMAN";objects[6+i].pos=Vector(1900,0,20.0f*i);
            d.m_Foe[i]={6+i,1,objects[6+i].pos,false};}
        UnitDefense::TeamView view={};view.hasBase=true;view.basePos=Vector();
        d.UpdateUnit(0,view,10);
        Check(objects[1].cmd==CMD_ATTACK&&objects[1].who==4,"a locally superior Defend force attacks an adjacent enemy building before leaving for distant posts");
        objects[7].cls="CLASS_SERVICE";d.BeginDefend(0);d.m_Unit[0].role=ROLE_PICKET;d.UpdateUnit(0,view,10);
        Check(objects[1].cmd!=CMD_ATTACK,"a medic does not turn a small patrol into a base assault");
        objects[7].cls="CLASS_WINGMAN";view.numBaseFoes=1;view.baseFoes[0]=5;
        d.BeginDefend(0);d.m_Unit[0].role=ROLE_PICKET;d.UpdateUnit(0,view,10);
        Check(objects[1].cmd!=CMD_ATTACK,"an attacked home base still takes precedence over local building opportunities");
    }
    {
        Reset(d);objects[4].pos=Vector(60,0,0);objects[4].cls="CLASS_WINGMAN";
        objects[20].team=2;objects[20].cls="CLASS_BUILDING";objects[20].pos=Vector(80,0,30);
        d.m_NumSoft=1;d.m_Soft[0]={20,2,objects[20].pos,false};d.m_NumFoes=5;d.m_NumUnits=4;
        const Handle force[]={1,6,7,8};
        for(int i=0;i<4;++i) {const Handle h=force[i];objects[h].team=1;objects[h].cls="CLASS_WINGMAN";objects[h].pos=Vector(0,0,10.0f*i);
            d.m_Foe[i]={h,1,objects[h].pos,false};d.m_Unit[i]={};d.m_Unit[i].h=h;d.BeginDefend(i);
            auto& u=d.m_Unit[i];u.role=ROLE_PICKET;u.state=STATE_RESPOND;u.target=u.orderWho=4;u.orderCmd=CMD_ATTACK;Attack(h,4,0);}
        d.m_Foe[4]={4,2,objects[4].pos,false};UnitDefense::TeamView view={};
        for(int i=0;i<4;++i)d.UpdateUnit(i,view,10);
        int onBuilding=0,onFighter=0;for(Handle h:force){onBuilding+=objects[h].who==20;onFighter+=objects[h].who==4;}
        Check(onBuilding>0&&onFighter>0,"an overwhelming Defend force splits pressure between a nearby structure and the spawned fighter");
    }
    {
        Reset(d);auto& turret=d.m_Turret[0];turret.job=TURRET_ON_STATION;turret.pool=3;turret.x=turret.z=0;
        objects[2].deployed=true;objects[2].weaponRange=200;objects[4].pos=Vector(150,0,0);objects[4].cls="CLASS_WINGMAN";
        objects[6].team=1;objects[6].cls="CLASS_BUILDING";objects[6].pos=Vector(75,0,0);
        objects[7].team=2;objects[7].cls="CLASS_BUILDING";objects[7].pos=Vector(0,0,80);
        d.m_NumSoft=2;d.m_Soft[0]={6,1,objects[6].pos,false};d.m_Soft[1]={7,2,objects[7].pos,false};
        d.m_NumFoes=1;d.m_Foe[0]={4,2,objects[4].pos,false};targetOf[2]=4;
        const int start=d.m_Turn;d.UpdateTurret(0,10);d.m_Turn=start+49;d.UpdateTurret(0,10);
        Check(targetOf[2]==7,"a screened current target yields immediately to an exposed target, without five seconds of wasted fire");
        d.m_Turn=start+50;d.UpdateTurret(0,10);
        Check(targetOf[2]==7,"after five seconds without a hit a turret selects the exposed hostile building instead of a screened target");
        Check(turret.job==TURRET_ON_STATION&&turret.pool==3&&objects[2].deployed&&objects[2].cmd!=CMD_GO,
            "retargeting keeps the turret deployed at its assigned station");
        saveBytes.clear();saveCursor=0;Check(d.TransferRuntime(false),"stationary fire progress saves through the existing defense records");
        UnitDefense joined;Check(joined.TransferRuntime(true)&&joined.m_Turret[0].fight==7&&joined.m_Turret[0].fightStarted==turret.fightStarted,
            "a restored peer retains the target and its no-hit deadline");
        objects[2].pos=Vector(100,0,0);objects[2].cmd=CMD_NONE;turret.fight=7;d.m_Turn+=10;d.UpdateTurret(0,10);
        Check(turret.job==TURRET_MOVING&&turret.fight==0,"leaving a displaced station clears stationary hit tracking before transit resumes");
        d.m_Turn+=1;d.UpdateTurret(0,10);
        Check(turret.job==TURRET_MOVING,"station recovery is not cancelled as an unrelated transit Attack");
        objects[2].pos=Vector();turret.job=TURRET_ON_STATION;
        objects[2].cmd=CMD_ATTACK;objects[2].who=4;turret.fight=0;targetOf[2]=4;d.m_Turn+=100;d.UpdateTurret(0,10);
        Check(targetOf[2]==4,"a manual Attack order is not replaced by stationary fire recovery");
    }
    {
        Reset(d);auto& turret=d.m_Turret[0];turret.job=TURRET_ON_STATION;turret.pool=3;
        objects[2].deployed=true;objects[2].weaponRange=200;objects[4].pos=Vector(100,0,0);objects[4].cls="CLASS_WINGMAN";
        objects[7].team=2;objects[7].cls="CLASS_BUILDING";objects[7].pos=Vector(0,0,80);
        d.m_NumSoft=1;d.m_Soft[0]={7,2,objects[7].pos,false};d.m_NumFoes=1;d.m_Foe[0]={4,2,objects[4].pos,false};targetOf[2]=4;
        const int start=d.m_Turn;d.UpdateTurret(0,10);d.m_Turn=start+40;shotAt[4]=101;shooterOf[4]=2;d.UpdateTurret(0,10);
        d.m_Turn=start+50;d.UpdateTurret(0,10);
        Check(targetOf[2]==4,"confirmed hits from this turret reset its no-hit deadline");
        d.m_Turn=start+90;shotAt[4]=102;shooterOf[4]=6;d.UpdateTurret(0,10);
        Check(targetOf[2]==7,"another shooter's hits cannot keep this turret stuck on a target it never hits");
    }
    {
        const auto targets=[&](bool reverse) {
            Reset(d);d.m_NumUnits=0;d.m_NumTurrets=3;
            objects[4].pos=Vector(150,0,0);objects[4].cls="CLASS_WINGMAN";
            objects[6].team=1;objects[6].cls="CLASS_BUILDING";objects[6].pos=Vector(75,0,0);
            objects[7].team=objects[10].team=2;objects[7].cls=objects[10].cls="CLASS_BUILDING";
            objects[7].pos=Vector(0,0,80);objects[10].pos=Vector(0,0,-80);
            d.m_NumSoft=3;d.m_Soft[0]={6,1,objects[6].pos,false};d.m_Soft[1]={7,2,objects[7].pos,false};d.m_Soft[2]={10,2,objects[10].pos,false};
            d.m_NumFoes=1;d.m_Foe[0]={4,2,objects[4].pos,false};
            const Handle group[]={2,8,9};for(int i=0;i<3;++i) {
                const Handle h=group[i];objects[h].team=1;objects[h].cls="CLASS_TURRETTANK";objects[h].deployed=true;
                objects[h].weaponRange=200;objects[h].pos=Vector(0,0,10.0f*i);targetOf[h]=4;
                auto& t=d.m_Turret[i];t={};t.h=h;t.job=TURRET_ON_STATION;t.pool=3;t.z=10.0f*i;
            }
            if(reverse) {std::reverse(d.m_Turret.begin(),d.m_Turret.begin()+3);std::reverse(d.m_Soft,d.m_Soft+3);}
            const int start=d.m_Turn;d.Execute(start,10);d.Execute(start+50,10);
            return std::vector<Handle>{targetOf[2],targetOf[8],targetOf[9]};
        };
        const auto first=targets(false),second=targets(true);
        Check(first==second,"production Execute assigns identical fire targets with reversed peer registries");
        Check(first[0]!=4&&first[1]!=4&&first[0]!=first[1],"deployed turrets share reachable alternatives instead of all fixing on the same blocked unit");
    }
    for(const bool onStation : {false, true}) {
        Reset(d);
        d.m_NumUnits = 0;
        d.m_Turret[0].job = onStation ? TURRET_ON_STATION : TURRET_NONE;
        if(onStation) d.m_Turret[0].pool = 3;
        objects[2].deployed = true;
        objects[2].weaponRange = 200;
        objects[4].pos = Vector(80,0,0);
        objects[5].pos = Vector(0,0,80);
        objects[7].team = 2;
        objects[7].pos = Vector(-80,0,0);
        targetOf[2] = 4;
        const int start = d.m_Turn;
        d.m_NextTick = start + 1000;
        const auto step = [&](int elapsed, Handle shooter = 0, float damage = 0.0f) {
            gameTime = 100.0f + elapsed / 10.0f;
            if(shooter) {
                shotAt[2] = gameTime;
                shooterOf[2] = shooter;
                unitHealth[2] -= damage;
            }
            d.Execute(start + elapsed, 10);
        };
        step(0);
        shotAt[4] = 100.0f;
        shooterOf[4] = 2;
        step(1,5,0.05f);
        Check(targetOf[2]==5,"a deployed turret immediately answers a reachable attacker even when its old target is taking hits");
        step(10,7,0.18f);
        Check(targetOf[2]==5,"a second attacker cannot interrupt the minimum target hold");
        step(15,5,0.04f);
        step(25,7,0.08f);
        Check(targetOf[2]==5,"alternating hits do not flip the turret's target");
        if(onStation) {
            saveBytes.clear(); saveCursor=0;
            Check(d.SaveTail(false),"active turret retaliation saves through the defense tail");
            UnitDefense joined;
            Check(joined.LoadTail(false) && saveCursor==saveBytes.size(),"the defense tail restores the active turret's threat history");
            objects[17]=objects[7]; convertedHandles[7]=17;
            Check(joined.PostLoadTail(false),"retaliation handles convert on save/join");
            convertedHandles.clear();
            joined.Execute(start+29,10);
            Check(targetOf[2]==5,"a loaded turret keeps its remaining target hold");
            joined.Execute(start+31,10);
            Check(targetOf[2]==17,"the loaded turret retaliates against the higher-priority attacker after handle conversion");
            objects[17].team=0;
        }
        step(31);
        Check(targetOf[2]==7,"the stronger attacker takes priority after the hold even if no new hit arrives");
        step(35,5,0.04f);
        Check(targetOf[2]==7,"a weaker attacker does not steal the new target");
        step(62,5,0.04f);
        Check(targetOf[2]==7,"similarly dangerous attackers do not take over when the target hold ends");
        objects[7].pos = Vector(-230,0,0);
        step(63);
        Check(targetOf[2]==5,"an out-of-range attacker is passed over for a reachable one");
        objects[7].pos = Vector(-80,0,0);
        objects[6].team = 1;
        objects[6].cls = "CLASS_BUILDING";
        objects[6].pos = Vector(0,0,40);
        d.m_Soft[0] = {6,1,objects[6].pos,false};
        d.m_NumSoft = 1;
        step(64);
        Check(targetOf[2]==7,"a blocked firing lane releases the target hold immediately");
        objects[2].cmd = CMD_ATTACK;
        objects[2].who = targetOf[2] = 4;
        step(65,5,0.1f);
        Check(targetOf[2]==4 && objects[2].who==4,"retaliation respects a player's explicit Attack order");
    }
    {
        Reset(d);auto&t=d.m_Turret[0];t.job=TURRET_ON_STATION;t.pool=3;
        objects[2].deployed=true;objects[2].weaponRange=200;objects[4].pos=Vector(150,0,0);objects[4].cls="CLASS_WINGMAN";
        objects[6].team=1;objects[6].cls="CLASS_BUILDING";objects[6].pos=Vector(75,0,0);
        d.m_NumSoft=1;d.m_Soft[0]={6,1,objects[6].pos,false};d.m_NumFoes=1;d.m_Foe[0]={4,2,objects[4].pos,false};targetOf[2]=4;
        const int fired=standFire;d.StationFire(0,10);
        Check(standFire==fired,"a newly acquired target behind a friendly building never gets forced fire during the five-second grace period");
        t.job=TURRET_NONE;d.m_NextTick=d.m_Turn+1000;fireHeld.clear();d.Execute(d.m_Turn+1,10);
        Check(fireHeld.count(2)!=0,"autonomous turret without a VRV job holds its trigger behind a friendly building");
        Check(targetOf[2]==4 && objects[2].deployed,"holding fire preserves native target and deployment");
        objects[6].pos.z=80;fireHeld.clear();d.Execute(d.m_Turn+1,10);
        Check(fireHeld.empty(),"a clear lane releases the trigger override without issuing an Attack order");
        objects[6].pos=Vector(75,0,0);objects[6].cls="CLASS_WINGMAN";objects[6].team=3;
        d.m_NumSoft=0;d.m_NumFoes=2;d.m_Foe[1]={6,3,objects[6].pos,false};
        fireHeld.clear();d.Execute(d.m_Turn+1,10);
        Check(fireHeld.count(2)!=0,"allied craft crossing a turret's lane also holds fire");
        objects[2].cmd=CMD_ATTACK;objects[2].who=4;fireHeld.clear();d.Execute(d.m_Turn+1,10);
        Check(fireHeld.count(2)!=0 && objects[2].who==4,"explicit Attack orders retain their target while the friendly-fire gate holds the trigger");
        objects[6].pos.y=-50;fireHeld.clear();d.Execute(d.m_Turn+1,10);
        Check(fireHeld.empty(),"an allied craft below the firing line does not block it");
        objects[6].pos=Vector(200,0,0);fireHeld.clear();d.Execute(d.m_Turn+1,10);
        Check(fireHeld.empty(),"an ally beyond the target cannot block the segment");
        objects[6].pos=Vector(75,0,0);objects[6].team=2;fireHeld.clear();d.Execute(d.m_Turn+1,10);
        Check(fireHeld.empty(),"intervening hostile craft is a legitimate shot, not a friendly-fire hold");
    }
    {
        const auto scanOrder=[&](bool reverse,bool coincident=false) {
            ScanFixture scan;Reset(scan);
            objects[1].pos=Vector(-1000,0,-1000);objects[5].pos=Vector(2100,0,100);
            for(int n=0;n<256;++n) {objects[100+n].team=1;objects[100+n].cls="CLASS_WINGMAN";
                objects[100+n].pos=Vector(float((n*73)%997),0,float((n*31)%991));}
            if(coincident) objects[354].pos=objects[355].pos=Vector(10,0,10);
            size_t count=0;GetAllGameObjectHandles(count,nullptr);classReads=positionReads=0;reverseHandles=reverse;
            scan.ScanNow();
            printf("Scan native reads: class=%d position=%d objects=%zu\n",classReads,positionReads,count);
            Check(classReads<=6*int(count)&&positionReads<=6*int(count),"one defense scan reads native sort keys linearly instead of once per comparison");
            std::vector<Handle> order;for(int i=0;i<scan.m_NumFoes;++i)order.push_back(scan.m_Foe[i].h);
            return order;
        };
        const auto first=scanOrder(false),second=scanOrder(true);
        Check(first==second,"cached defense sort keys preserve canonical scan order across reversed native enumeration");
        Check(scanOrder(false,true)==scanOrder(true,true),
            "coincident same-class craft retain canonical scan order across reversed peer enumeration");
    }
    {
        Reset(d);auto& t=d.m_Turret[0];t.job=TURRET_RING_ON_STATION;t.pool=4;t.x=1800;t.z=0;
        objects[2].pos=Vector(1800,0,0);objects[2].deployed=true;objects[2].cmd=CMD_NONE;
        const int start=d.m_Turn;d.m_NextTick=start+1000;terrainCalls=0;
        for(int turn=0;turn<30;turn+=2) {d.m_Turn=start+turn;d.UpdateTurret(0,30);}
        printf("Station terrain probes per second: %d\n",terrainCalls);
        Check(t.job==TURRET_RING_ON_STATION&&objects[2].cmd!=CMD_GO,"stable turret validation keeps its exact assigned station");
        Check(terrainCalls<=60,"station terrain safety is checked on a bounded spread cadence instead of every simulation poll");
    }
    {
        Reset(d);d.Init();objects[2].weaponRange=200;objects[2].physicalRange=600;definitionReads=0;
        Check(WeaponReach(2,1)==600,"weapon reach retains the larger physical projectile range");
        const int firstReads=definitionReads;
        for(int turn=2;turn<32;++turn) Check(WeaponReach(2,turn)==600,"cached immutable weapon data preserves each turn's range");
        printf("Weapon definition reads over 31 turns: %d (first turn %d)\n",definitionReads,firstReads);
        Check(definitionReads==firstReads,"stationary fire control does not reopen identical weapon definitions every turn");
        objects[2].weaponRange=300;objects[2].physicalRange=0;
        Check(WeaponReach(2,32)==300,"changing the equipped definition updates reach on the next poll");
        objects[2].weaponRange=0;
        Check(WeaponReach(2,33)==0,"removing the last equipped weapon clears the actor range");
        Reset(d);d.Init();objects[2].weaponRange=200;objects[2].physicalRange=600;definitionReads=0;
        Check(WeaponReach(2,1)==600 && definitionReads>0,"mission reset discards prior resource definitions");
    }
    {
        Reset(d);ScanFixture snapshot;
        objects[20].team=1;objects[20].cls="CLASS_SCRAP";objects[20].pos=Vector(50,0,25);
        snapshot.m_Turn=100;snapshot.m_ScanTurn=-1;snapshot.ScanNow();
        Check(snapshot.m_NumScrapZones==1,"scrap classified as a native powerup still enters the scrap scan");
        Check(snapshot.ScrapNear(Vector(),300),"loose scrap near base can retain a scavenger instead of sending everyone to pools");
    }
    {
        Reset(d);objects[1].pos=Vector(80,0,0);objects[4].pos=Vector(1600,0,0);
        Check(d.StartBaseReturn(1)&&d.ReturningToBase(1),"an explicit Base order starts the persistent home assignment");
        UnitDefense::TeamView v={};d.BuildView(1,v);
        d.UpdateBaseUnit(0,v,10);
        Check(objects[1].cmd==CMD_GO && DistanceXZ(objects[1].where,objects[3].pos)>80 && DistanceXZ(objects[1].where,objects[3].pos)<261,
            "healthy light craft patrol a spaced base perimeter instead of driving into the recycler");
        const Vector first=objects[1].where;d.m_Turn+=110;d.UpdateBaseUnit(0,v,10);
        Check(DistanceXZ(first,objects[1].where)>20,"healthy mobile defenders advance their base patrol");
        for(int h=30;h<34;++h) {objects[h].team=1;objects[h].pos=Vector(40,0,0);unitHealth[h]=unitAmmo[h]=1;
            d.StartBaseReturn(h);for(int u=0;u<d.m_NumUnits;++u)if(d.m_Unit[u].h==h){d.m_Unit[u].heavy=true;d.UpdateBaseUnit(u,v,10);}}
        for(int a=30;a<34;++a) for(int b=a+1;b<34;++b)
            Check(DistanceXZ(objects[a].where,objects[b].where)>=28,"heavy home defenders reserve distinct positions");
        saveBytes.clear();saveCursor=0;Check(d.TransferRuntime(false),"base return assignments save in the existing record format");
        UnitDefense restored;Check(restored.TransferRuntime(true)&&restored.ReturningToBase(1),"base repair and patrol jobs survive save/join");
        d.AssignRoles(1,v);Check(d.ReturningToBase(1),"remote escort role allocation leaves explicit home defenders at base");
        d.StartDefend(1);Check(!d.ReturningToBase(1),"a new Defend command releases the explicit Base assignment");
        d.StartBaseReturn(1);unitHealth[1]=0.7f;
        objects[20].team=1;objects[20].pos=Vector(65,0,20);d.m_NumPods=1;d.m_Pod[0]={20,objects[20].pos,true,true};
        d.UpdateBaseUnit(0,v,10);
        Check(d.m_Unit[0].state==STATE_REPAIR && d.m_Unit[0].repairSpot==20,"explicit return repairs a moderately damaged craft before defending");
        objects[20].team=0;
        d.UpdateRepair(0,10);
        Check(objects[1].cmd!=CMD_GO && !d.m_Unit[0].repairSpot,"a consumed repair pod clears its native positional Go To immediately");
    }
    {
        Reset(d);Vector flank;
        objects[1].pos=Vector();objects[1].weaponRange=500;objects[5].pos=Vector(350,0,0);
        d.m_NumFoes=1;d.m_Foe[0]={2,1,Vector(40,0,0),false};objects[2].pos=Vector(40,0,0);
        Check(d.UnblockLineOfFire(1,5,flank)&&fabsf(flank.z)>15,"an allied blocker is cleared at long firing distance beyond the old220m limit");
        Check(DefenseArea().Inside(flank)&&CraftTravelGround(objects[1].pos,flank),"the firing sidestep remains on reachable playable ground");
        d.m_NumFoes=2;objects[30].team=1;objects[30].pos=flank;d.m_Foe[1]={30,1,flank,false};
        Check(d.UnblockLineOfFire(1,5,flank)&&DistanceXZ(flank,objects[30].pos)>=14,"a second blocked flank is rejected instead of driving into another ally");
        d.m_NumFoes=0;objects[5].cls="CLASS_BUILDING";objects[1].weaponRange=150;++d.m_Turn;
        Check(d.UnblockLineOfFire(1,5,flank)&&DistanceXZ(flank,objects[5].pos)<150,"a stationary attacker outside weapon range chooses a reachable firing position");
    }
    {
        Reset(d);d.m_NumUnits=4;
        const Handle force[]={1,6,7,8};
        for(int i=0;i<4;++i) {
            objects[force[i]].team=1;objects[force[i]].cls="CLASS_ASSAULTTANK";objects[force[i]].pos=Vector(0,0,static_cast<float>(i));
            auto& u=d.m_Unit[i];u={};u.h=force[i];u.job=true;u.heavy=1;u.role=ROLE_BASE;
            d.GiveGoto(i,Vector(100,0,100));
        }
        for(int i=0;i<4;++i) for(int j=0;j<i;++j) {
            const auto& a=d.m_Unit[i];const auto& b=d.m_Unit[j];
            Check(a.orderCmd==CMD_GO && DistanceXZ(Vector(a.orderX,0,a.orderZ),Vector(b.orderX,0,b.orderZ))>=33,
                "heavy formation reserves separated ground berths instead of a shared pile");
        }
        d.m_Turn+=30;const int progressed=d.m_Unit[0].movedTurn;
        d.GiveGoto(0,Vector(d.m_Unit[0].orderX,0,d.m_Unit[0].orderZ));
        Check(d.m_Unit[0].movedTurn==progressed,"an identical Go To cannot erase the stalled-movement timer");
    }
    {
        Reset(d);d.Init();d.m_NumUnits=40;d.m_Unit.resize(40);
        for(int i=0;i<40;++i) {
            const Handle h=100+i;objects[h].team=1;objects[h].pos=Vector(0,0,static_cast<float>(i));
            objectConfigs[h]=i%2?"crowd_heavy.odf:1":"crowd_light.odf:2";
            auto& u=d.m_Unit[i];u={};u.h=h;u.job=true;u.heavy=i%2;u.role=ROLE_BASE;
        }
        // Missing collisionRadius is common and must be cached too.
        collisionRadii["crowd_heavy"]="22";
        for(int i=0;i<40;++i) d.GiveGoto(i,Vector(100,0,100));
        Check(collisionReads<=2,"40 crowded defenders resolve each hull ODF only once, including missing radii");
        Check(d.m_Unit[0].orderCmd==CMD_GO && d.m_Unit[1].orderCmd==CMD_GO &&
            DistanceXZ(objects[100].where,objects[101].where)>=34.5f,
            "cached hull radius keeps light and heavy berth spacing");
        const int warmReads=collisionReads;
        for(int i=0;i<40;++i) {Vector out;d.FormationPlace(i,Vector(100,0,100),out);}
        printf("Crowded formation hull definition reads: cold=%d, warm=%d (40 craft, 2 definitions)\n",warmReads,collisionReads-warmReads);
        Check(collisionReads==warmReads,"warm formation search never reopens hull definitions");
        objects[101].pos=objects[100].where;Vector relocated;
        Check(!d.FormationPlace(0,objects[100].where,relocated) || DistanceXZ(relocated,objects[101].pos)>=34.5f,
            "hull caching still observes a blocker moving into a reserved berth");
        objectConfigs[100]="crowd_changed";collisionRadii["crowd_changed"]="30";
        const Vector berth(1000,0,1000);objects[101].pos=berth;
        Check(d.FormationPlace(0,berth,relocated) && DistanceXZ(relocated,berth)>=57,
            "a changed hull definition takes its own radius without stale handle data");
        collisionReads=0;d.Init();d.m_Unit.resize(1);d.m_NumUnits=1;d.m_Unit[0].h=100;
        d.FormationPlace(0,Vector(),relocated);
        Check(collisionReads==1,"mission init clears the hull definition cache");
    }
    {
        Reset(d);terrain=13;auto& unit=d.m_Unit[0];unit.job=true;unit.role=ROLE_SECURE;unit.post=3;
        objects[unit.h].pos=Vector(20,33,0);unit.movedTurn=0;d.m_Turn=100;
        UnitDefense::TeamView view={};d.UpdateUnit(0,view,10);
        Check(objects[unit.h].cmd==CMD_GO && unit.orderX<20 && unit.post==3,
            "a scout stranded below a bridge escapes downhill while keeping its Secure objective");
        const int cooldown=unit.flankUntil;d.m_Turn+=10;d.UpdateUnit(0,view,10);
        Check(unit.flankUntil==cooldown,"bridge recovery is not restarted every update");
    }
    {
        Reset(d);objects[1].cls="CLASS_WINGMAN";Secure(d,false);
        objects[20].team=2;objects[20].cls="CLASS_WINGMAN";objects[20].pos=Vector(100,0,0);
        objects[2].pos=Vector(50,0,0);d.m_NumFoes=2;
        d.m_Foe[0]={20,2,objects[20].pos,false};d.m_Foe[1]={2,1,objects[2].pos,false};
        UnitDefense::TeamView combatView={};d.UpdateSecureUnit(0,combatView,10);
        Check(objects[1].cmd==CMD_GO && fabsf(objects[1].where.z)>15,
            "a nearby Secure opponent cannot bypass the friendly-blocker sidestep");
        const Vector sidestep=objects[1].where;const int until=d.m_Unit[0].flankUntil;
        d.m_Turn+=5;d.UpdateSecureUnit(0,combatView,10);
        Check(objects[1].cmd==CMD_GO && DistanceXZ(objects[1].where,sidestep)<1 && d.m_Unit[0].flankUntil==until,
            "reacquiring the same nearby opponent preserves the active firing sidestep");
    }
    {
        Reset(d);objects[1].cls="CLASS_WINGMAN";objects[1].weaponRange=175;Secure(d,false);
        objects[20].team=2;objects[20].cls="CLASS_WINGMAN";objects[20].pos=Vector(8,0,0);
        d.m_NumFoes=1;d.m_Foe[0]={20,2,objects[20].pos,false};
        auto& unit=d.m_Unit[0];unit.state=STATE_RESPOND;unit.target=unit.orderWho=20;unit.orderCmd=CMD_ATTACK;
        Attack(1,20,0);unit.movedTurn=d.m_Turn-5*10;
        UnitDefense::TeamView combatView={};d.UpdateSecureUnit(0,combatView,10);
        Check(objects[1].cmd==CMD_GO && DistanceXZ(objects[1].where,objects[1].pos)>18,
            "a point-blank stationary Secure attack without hits changes firing position instead of repeating Attack forever");
        Reset(d);objects[1].cls="CLASS_WINGMAN";objects[1].weaponRange=175;Secure(d,false);
        objects[20].team=2;objects[20].cls="CLASS_WINGMAN";objects[20].pos=Vector(26,0,0);
        d.m_NumFoes=1;d.m_Foe[0]={20,2,objects[20].pos,false};
        auto& firing=d.m_Unit[0];firing.state=STATE_RESPOND;firing.target=firing.orderWho=20;firing.orderCmd=CMD_ATTACK;
        Attack(1,20,0);firing.movedTurn=d.m_Turn-5*10;shotAt[20]=gameTime;shooterOf[20]=1;
        d.UpdateSecureUnit(0,combatView,10);
        Check(objects[1].cmd==CMD_ATTACK,"recent confirmed hits keep a productive stationary attack");
    }
    {
        Reset(d);terrain=13;auto& unit=d.m_Unit[0];unit.job=true;unit.role=ROLE_SECURE;unit.post=3;
        objects[unit.h].pos=Vector(20,33,0);unit.movedTurn=d.m_Turn-5*10;
        objectVelocity[unit.h]=Vector(0,0,12); // thrust/sliding against the wall, not useful progress
        UnitDefense::TeamView slopeView={};d.UpdateUnit(0,slopeView,10);
        Check(objects[unit.h].cmd==CMD_GO && unit.orderX<20 && unit.post==3 && unit.flankUntil>d.m_Turn,
            "nonzero speed against a wall cannot disable a stalled Secure downhill recovery");
        // A longer checked leg continues across the flat valley floor.
        // The shortest candidate can already be within the arrival radius
        // as soon as the slope ends, which is a legitimate completion.
        const Vector escape(-80,0,0);d.GiveGoto(0,escape);
        objects[unit.h].pos=Vector(0,3,0);d.m_Turn+=10;d.UpdateUnit(0,slopeView,10);
        Check(objects[unit.h].cmd==CMD_GO && DistanceXZ(objects[unit.h].where,escape)<1,
            "a downhill recovery reaches its checked endpoint before Secure restores the uphill objective");
        objects[unit.h].pos=escape;d.m_Turn+=10;d.UpdateUnit(0,slopeView,10);
        Check(unit.role==ROLE_SECURE && unit.post==3,"downhill recovery retains the Secure assignment after arrival");
        vrv::aijet::Vec out;
        const auto steep=[](float x,float) {return std::max(0.f,std::min(200.f,x*10));};
        Check(vrv::terrainescape::Find({20,203,0},out,steep) && out.x<0,
            "a steep wall with a long safe diagonal descent is recoverable");
    }
    {
        Reset(d);terrain=13;objects[1].cls="CLASS_WINGMAN";objects[1].pos=Vector(20,33,0);
        auto& unit=d.m_Unit[0];unit.job=true;unit.role=ROLE_SECURE;unit.post=3;unit.nextPatrol=d.m_Turn+1000;
        d.GiveGoto(0,Vector(200,100,0));const int started=d.m_Turn;
        UnitDefense::TeamView slopeView={};
        for(int tick=1;tick<=4;++tick) {
            objects[1].pos.z=20.0f*tick;d.m_Turn=started+tick*10;d.UpdateUnit(0,slopeView,10);
        }
        Check(unit.flankUntil>d.m_Turn && unit.orderX<20,
            "sliding sideways on a wall cannot reset the Go To progress clock forever");
    }
    // T-744: losing the available pools is a temporary Defend fallback,
    // not a replacement for the commander's Secure Pools order.
    const auto secureRunning=[](const UnitDefense& defense,bool turret) {
        if(!turret) return defense.m_Unit[0].role==ROLE_SECURE;
        const int job=defense.m_Turret[0].job;
        return job==TURRET_SECURE_MOVING || job==TURRET_SECURE_ON_STATION ||
            job==TURRET_RING_MOVING || job==TURRET_RING_ON_STATION;
    };
    for(int turret=0;turret<2;++turret) {
        Reset(d);objects[1].cls="CLASS_WINGMAN";d.SetSecureMode(1,UnitDefense::SECURE_SIDE);
        bases[2][0]=0;objects[4].team=0;
        d.m_NumDeposits=0;Secure(d,turret!=0);
        Check(!secureRunning(d,turret!=0),"without pools Secure temporarily takes a Defend job");
        saveBytes.clear();saveCursor=0;Check(d.SaveTail(false),"fallback defense state saves");
        UnitDefense restored;Check(restored.LoadTail(false)&&restored.PostLoadTail(false)&&saveCursor==saveBytes.size(),"fallback defense state restores exactly");
        restored.SetSecureMode(1,UnitDefense::SECURE_SIDE);
        restored.m_NumDeposits=1;restored.m_Deposit[0]=10;
        restored.Execute(restored.m_Turn+120,10);
        Check(secureRunning(restored,turret!=0),"saved Secure intent resumes when a reachable pool appears");
        const int started=turret?restored.m_Turret[0].started:restored.m_Unit[0].startTurn;
        restored.Execute(restored.m_Turn+120,10);
        Check((turret?restored.m_Turret[0].started:restored.m_Unit[0].startTurn)==started,
            "a valid Secure assignment is not restarted by the retry timer");

        Reset(d);objects[1].cls="CLASS_WINGMAN";d.SetSecureMode(1,UnitDefense::SECURE_SIDE);
        bases[2][0]=0;objects[4].team=0;
        d.m_NumDeposits=0;Secure(d,turret!=0);
        Check(turret?d.StartBaseTurret(2,40):d.StartDefend(1),"a new explicit Defend order is accepted during fallback");
        d.m_NumDeposits=1;d.m_Deposit[0]=10;d.Execute(d.m_Turn+120,10);
        Check(!secureRunning(d,turret!=0),"explicit Defend cancels the earlier Secure intent");

        Reset(d);objects[1].cls="CLASS_WINGMAN";d.SetSecureMode(1,UnitDefense::SECURE_SIDE);
        bases[2][0]=0;objects[4].team=0;
        d.m_NumDeposits=0;Secure(d,turret!=0);
        Goto(turret?2:1,Vector(-1500,0,1200),1);
        d.m_NumDeposits=1;d.m_Deposit[0]=10;d.Execute(d.m_Turn+120,10);
        Check(!secureRunning(d,turret!=0),"a different native Go To cancels Secure before retrying");

        Reset(d);objects[1].cls="CLASS_WINGMAN";d.SetSecureMode(1,UnitDefense::SECURE_SIDE);
        bases[2][0]=0;objects[4].team=0;d.m_NumDeposits=0;Secure(d,turret!=0);
        d.Cancel(turret?2:1);d.m_NumDeposits=1;d.Execute(d.m_Turn+120,10);
        Check(!secureRunning(d,turret!=0),"an explicit cancellation prevents later automatic Secure reactivation");

        Reset(d);objects[1].cls="CLASS_WINGMAN";d.SetSecureMode(1,UnitDefense::SECURE_SIDE);
        bases[2][0]=0;objects[4].team=0;Secure(d,turret!=0);
        Check(secureRunning(d,turret!=0),"a reachable pool initially receives the Secure assignment");
        d.m_NumDeposits=0;objects[10].team=0;d.Execute(d.m_Turn+120,10);
        Check(!secureRunning(d,turret!=0),turret?"losing the active turret pool falls back to Defend":"losing the active combat pool falls back to Defend");
        d.m_NumDeposits=1;objects[10].team=1;d.Execute(d.m_Turn+120,10);
        Check(secureRunning(d,turret!=0),"the original Secure command survives losing and regaining its objective");
    }
    {
        Reset(d);d.SetSecureMode(1,UnitDefense::SECURE_SIDE);d.SetTurretSecureShare(50);
        bases[2][0]=0;objects[4].team=0;d.m_NumDeposits=0;
        objects[20]=objects[2];objects[20].pos.z=80;d.Register(20,"CLASS_TURRETTANK");
        const Handle turrets[]={2,20};
        Check(d.StartSecureTurrets(1,turrets,2,nullptr,0)==2,"a two-turret Secure order accepts the configured share");
        d.m_NumDeposits=1;d.Execute(d.m_Turn+120,10);
        int securing=0;
        for(int t=0;t<d.m_NumTurrets;++t) if(d.m_Turret[t].job==TURRET_SECURE_MOVING || d.m_Turret[t].job==TURRET_SECURE_ON_STATION) ++securing;
        Check(securing==1,"fallback retries preserve the original turret dispatch share");
    }
    {
        Reset(d);objects[1].cls="CLASS_WINGMAN";d.SetSecureMode(1,UnitDefense::SECURE_SIDE);
        bases[2][0]=0;objects[4].team=0;d.m_NumDeposits=0;Secure(d,false);
        saveBytes.clear();saveCursor=0;Check(d.SaveTail(false),"Secure intent writes through the versioned save API");
        UnitDefense restored;Check(restored.LoadTail(false),"versioned Secure intent reads through the save API");
        objects[21]=objects[1];objects[1].team=0;convertedHandles[1]=21;
        Check(restored.PostLoadTail(false),"Secure intent converts native handles after a load/join");convertedHandles.clear();
        restored.SetSecureMode(1,UnitDefense::SECURE_SIDE);restored.m_NumDeposits=1;restored.m_Deposit[0]=10;
        restored.Execute(restored.m_Turn+120,10);
        Check(restored.m_Unit[0].h==21 && secureRunning(restored,false),"the remapped unit, not its stale pre-load handle, resumes Secure");

        // Both older formats must stop exactly at the next mission record.
        Reset(d);
        for(int tag : {0x33464544, 0x34464544}) {
            saveBytes.clear(); saveCursor=0;
            Check(Write(&tag,1) && d.TransferRuntime(false,false,false,tag==0x34464544),"legacy defense save writes");
            const size_t legacyEnd=saveBytes.size(); const int following=0x12345678; Write(&following,1);
            UnitDefense legacy;
            Check(legacy.LoadTail(false) && saveCursor==legacyEnd,"legacy defense load stops before the next mission tail");
            int next=0; Check(Read(&next,1) && next==following,"legacy defense load preserves the next mission record");
        }
    }
#ifdef VRV_LEADER_LABELS
    {
        // T-866: a Scion commander's morph gave it the ODF's "Commander";
        // the dispatcher puts "Cmd. <team>" back, lieutenants likewise.
        AiDispatch leaders;leaders.m_CommanderOn=true;leaders.m_TeamName[6]=2;leaders.m_NumUnits=3;
        for(int u=0;u<3;++u) {leaders.m_Unit[u]=40+u;leaders.m_UnitTeam[u]=6;objects[40+u].team=6;}
        leaders.m_UnitRole[0]=AiDispatch::ROLE_COMMANDER;
        leaders.m_UnitRole[1]=AiDispatch::ROLE_LIEUTENANT;leaders.m_UnitName[1]=3;
        leaders.m_UnitRole[2]=AiDispatch::ROLE_NONE;
        char commander[64],lieutenant[64];
        leaders.LeaderLabel(0,commander,sizeof(commander));leaders.LeaderLabel(1,lieutenant,sizeof(lieutenant));
        Check(!strncmp(commander,"Cmd. ",5) && strcmp(commander+5,"Computer") && !strncmp(lieutenant,"Lt. ",4),
            "leader labels name the team's commander and a lieutenant");
        SetObjectiveName(40,commander);SetObjectiveName(41,lieutenant);SetObjectiveName(42,"Scout");
        nameWrites=0;leaders.KeepLeaderLabels();
        Check(nameWrites==0,"labels that are still there are not written again every turn");
        SetObjectiveName(40,"Commander");SetObjectiveName(41,"Scout");nameWrites=0;
        leaders.KeepLeaderLabels();
        Check(!strcmp(GetObjectiveName(40),commander),"a morph's 'Commander' becomes the commander's label again");
        Check(!strcmp(GetObjectiveName(41),lieutenant),"a lieutenant's morph name becomes its label again");
        Check(!strcmp(GetObjectiveName(42),"Scout") && nameWrites==2,"a craft that leads nothing keeps its own name");
        objects[40].team=1;SetObjectiveName(40,"Commander");nameWrites=0;leaders.KeepLeaderLabels();
        Check(nameWrites==0,"a captured commander is not given its old team's label");
        for(int u=0;u<3;++u) objects[40+u].team=0;
    }
#endif
	{
        Reset(d);auto *leaderStorage=new AiDispatch;auto &leader=*leaderStorage;
        leader.m_NumUnits=1;leader.m_Unit[0]=40;leader.m_UnitTeam[0]=6;
        objects[40].team=6;objects[40].cmd=CMD_ATTACK;objects[40].who=50;objects[50].team=1;
        for(float distance:{30.f,100.f,180.f})for(float health:{1.f,.5f})for(int turn:{20,40,60}) {
            objects[50].pos=Vector(distance,0,0);unitHealth[40]=health;
            objectVelocity[40]=Vector(4,2,7);leader.m_TurnCounter=turn;
            Check(!leader.LeaderManeuver(0,50),"leader keeps an active native fight");
            Check(impulses==0 && objects[40].cmd==CMD_ATTACK && objects[40].who==50,"commander attack steering is never overwritten by periodic sideways impulses");
        }
        delete leaderStorage;
    }
    // T-947: base turrets accept Defend when enemy base is ~321 m away and
    // survive subsequent validation ticks instead of refusing all candidates.
    {
        Reset(d);
        objects[3].pos=Vector(174.6f,0,-104.3f);
        objects[4].pos=Vector(-143.8f,0,-144.9f);
        objects[2].pos=Vector(180.0f,0,-150.0f);
        objects[6].team=1;objects[6].cls="CLASS_TURRETTANK";objects[6].pos=Vector(190.0f,0,-155.0f);
        d.m_NumTurrets=2;d.m_Turret[1].h=6;
        Check(d.StartBaseTurret(2,100) && d.m_Turret[0].job==TURRET_BASE_MOVING,
            "T-947: first base turret finds a perimeter post when bases are 321 m apart");
        Check(d.StartBaseTurret(6,100) && d.m_Turret[1].job==TURRET_BASE_MOVING,
            "T-947: second base turret also reserves a distinct post when bases are 321 m apart");
        d.m_Turn+=20;d.UpdateTurret(0,10);d.UpdateTurret(1,10);
        Check(d.m_Turret[0].job==TURRET_BASE_MOVING && d.m_Turret[1].job==TURRET_BASE_MOVING,
            "T-947: close-base perimeter stations survive periodic UpdateTurret revalidation");
    }
    // T-948: units in an enemy base 321 m away do not paralyze base defenders,
    // engine-clipped Go To coordinates do not drop Defend, and held/patrolling
    // scouts engage reachable nearby enemies.
    {
        Reset(d);
        objects[3].pos=Vector(174.6f,0,-104.3f);
        objects[4].pos=Vector(-143.8f,0,-144.9f);
        objects[20].team=2;objects[20].cls="CLASS_CONSTRUCTIONRIG";objects[20].pos=Vector(-98.8f,0,-99.6f);
        objects[21].team=2;objects[21].cls="CLASS_WINGMAN";objects[21].pos=Vector(-110.0f,0,-120.0f);
        d.m_NumFoes=2;
        d.m_Foe[0]={20,2,objects[20].pos,true};
        d.m_Foe[1]={21,2,objects[21].pos,false};
        UnitDefense::TeamView closeView={};
        d.BuildView(1,closeView);
        Check(closeView.numBaseFoes==0,
            "T-948: enemy constructor and units sitting inside a close enemy base are not classified as base attackers");

        Reset(d);
        objects[1].pos=Vector(151.0f,0,-330.0f);
        Check(d.StartDefend(1),"T-948: scout starts Defend");
        d.m_Turn+=20;
        d.GiveGoto(0,Vector(35.0f,0,-333.0f));
        objects[1].cmd=CMD_GO;objects[1].who=0;objects[1].where=Vector(64.2f,0,-332.9f);
        Check(d.IsAutonomousOrder(1,CMD_GO,0) && d.CheckOrders(0) && d.m_Unit[0].job,
            "T-948: engine pathfinder clipping a Defend Go To along the ray does not cancel the Defend job");

        Reset(d);
        objects[1].pos=Vector(100.0f,0,0.0f);objects[1].weaponRange=120.0f;
        Check(d.StartDefend(1),"T-948: patrolling scout starts Defend");
        d.m_Turn+=20;
        objects[20].team=2;objects[20].cls="CLASS_WINGMAN";objects[20].pos=Vector(160.0f,0,0.0f);
        d.m_NumFoes=1;d.m_Foe[0]={20,2,objects[20].pos,false};
        UnitDefense::TeamView patrolView={};patrolView.hasBase=true;patrolView.basePos=objects[3].pos;patrolView.enemyDir=Vector(1,0,0);
        d.UpdateUnit(0,patrolView,10);
        Check(d.m_Unit[0].state==STATE_RESPOND && objects[1].cmd==CMD_ATTACK && objects[1].who==20,
            "T-948: patrolling Defend scout engages an enemy fighter within self-defense range without waiting to be hit");
    }
    // T-949: RepairSpot reaches service pods sitting behind/beside the recycler's
    // collision mesh, and Scion passive ammo regen above kLOW_AMMO_RATIO releases
    // a unit waiting without a pod instead of freezing for 4 minutes.
    {
        Reset(d);terrain=14; // Recycler roof collision mesh at (0,0), 14 m high, 18 m radius.
        objects[1].pos=Vector(120.0f,0,0.0f);
        objects[20].team=1;objects[20].pos=Vector(-16.0f,0,0.0f);
        d.m_NumPods=1;d.m_Pod[0]={20,objects[20].pos,true,true};
        bool depot=false;
        Check(!CraftTravelGround(objects[1].pos,objects[20].pos),
            "T-949: straight line across the recycler roof mesh fails raw CraftTravelGround");
        Check(d.RepairSpot(1,objects[1].pos,750.0f,depot,true,false)==20 && !depot,
            "T-949: RepairSpot still reaches a service pod sitting beside/behind the recycler collision mesh");
        d.BeginDefend(0);d.SetRepairRatio(0.25f);unitHealth[1]=0.13f;
        Check(d.UpdateRepair(0,10) && d.m_Unit[0].state==STATE_REPAIR && d.m_Unit[0].repairSpot==20 && objects[1].cmd==CMD_GO,
            "T-949: damaged Scion scout drives to the recycler service pod to heal");

        Reset(d);d.BeginDefend(0);unitMaxAmmo[1]=1000;unitAmmo[1]=0.06f;
        Check(d.UpdateRepair(0,10) && d.m_Unit[0].state==STATE_REPAIR && d.m_Unit[0].repairSpot==0,
            "T-949: low-ammo scout with no pod waits on safe ground while below kLOW_AMMO_RATIO");
        unitAmmo[1]=0.12f;d.m_Turn+=60;
        Check(!d.UpdateRepair(0,10) && d.m_Unit[0].state==STATE_PATROL,
            "T-949: Scion passive ammo regen above kLOW_AMMO_RATIO releases the scout when no pod exists");
    }
    // T-1025: HostPolicy AutoRepair off passes m_RepairRatio=0.0f; synced MPI teamRules
    // must NOT override 0.0f and trigger repair trips in UnitDefense.
    {
        Reset(d);
        objects[1].pos=Vector(120.0f,0,0.0f);
        objects[20].team=1;objects[20].pos=Vector(100.0f,0,0.0f);
        d.m_NumPods=1;d.m_Pod[0]={20,objects[20].pos,true,true};
        d.BeginDefend(0);
        vrv::orders::teamRules[1].ready=1;
        vrv::orders::teamRules[1].values[1]=40;
        d.SetRepairRatio(0.0f);
        unitHealth[1]=0.10f;
        Check(!d.UpdateRepair(0,10) && d.m_Unit[0].state!=STATE_REPAIR,
            "T-1025: SetRepairRatio(0) blocks Defend health repair even when MPI teamRules has 40%");
        d.SetRepairRatio(0.25f);
        Check(d.UpdateRepair(0,10) && d.m_Unit[0].state==STATE_REPAIR,
            "T-1025: positive repair ratio restores teamRules threshold in MPI");
        vrv::orders::teamRules={};
    }
    // 0.4.9: RelocateIdleTurret must not undeploy, move, or drop Secure state
    // when the best available base post is already within 60 m of the turret.
    {
        Reset(d);
        Check(d.StartBaseTurret(2, 40), "idle-relocate setup: turret takes a base station");
        const float postX = d.m_Turret[0].x, postZ = d.m_Turret[0].z;
        objects[2].pos = Vector(postX, 0.0f, postZ);
        objects[2].deployed = true;
        objects[2].cmd = CMD_DEPLOY;
        d.m_Turret[0].job = TURRET_ON_STATION;
        d.m_Turret[0].repairSpot = 0;
        d.m_Turret[0].fight = 0;
        Check(!d.RelocateIdleTurret(2, 40),
            "RelocateIdleTurret declines relocation when the best post is within 60 m");
        Check(d.m_Turret[0].job == TURRET_ON_STATION && objects[2].cmd == CMD_DEPLOY && objects[2].deployed,
            "declined RelocateIdleTurret leaves the stationed turret deployed with no Goto command");
        // Move turret far behind the base (> 200 m away from front post): now it must relocate.
        objects[2].pos = Vector(-300.0f, 0.0f, 0.0f);
        Check(d.RelocateIdleTurret(2, 40) && d.m_Turret[0].job == TURRET_BASE_MOVING && objects[2].cmd == CMD_GO,
            "RelocateIdleTurret relocates a backline turret when a front post is more than 60 m away");
    }
    // Pilot-last priority across UnitDefense & AiDispatch: pilots are ALWAYS lowest priority.
    {
        Reset(d);
        // 1. RetaliationTarget ignores CLASS_PERSON shooters so turrets never lock onto shooting pilots.
        objects[2].pos = Vector(0.0f, 0.0f, 0.0f);
        objects[2].deployed = true;
        objects[2].weaponRange = 200.0f;
        objects[2].cmd = CMD_NONE;
        objects[10].team = 2; objects[10].pos = Vector(40.0f, 0.0f, 0.0f); objects[10].cls = "CLASS_PERSON";
        objects[11].team = 2; objects[11].pos = Vector(120.0f, 0.0f, 0.0f); objects[11].cls = "CLASS_SCAVENGER";
        objects[12].team = 2; objects[12].pos = Vector(140.0f, 0.0f, 0.0f); objects[12].cls = "CLASS_WINGMAN";
        d.m_Turret[0].h = 2; d.m_Turret[0].job = TURRET_ON_STATION;
        d.m_NumTurrets = 1;
        d.m_TurretRetaliation.clear();
        d.m_Turn = 100;
        gameTime = 10.0f;
        shotAt[2] = 9.5f;
        shooterOf[2] = 10; // enemy pilot shoots the turret
        Check(d.RetaliationTarget(0, 10) == 0,
            "RetaliationTarget ignores enemy pilot (CLASS_PERSON) shooters");

        // 2. StationFire immediately preempts a locked pilot with a NonCombat scavenger or Combat unit.
        targetOf[2] = 10; // turret currently aimed at enemy pilot
        d.m_Turret[0].fight = 10;
        d.m_Turret[0].fightStarted = d.m_Turn;
        d.m_NumFoes = 0; d.m_NumGuns = 0;
        d.m_NumSoft = 1; d.m_Soft[0] = { 11, 2, objects[11].pos };
        d.StationFire(0, 10);
        Check(targetOf[2] == 11 && d.m_Turret[0].fight == 11,
            "StationFire immediately preempts a locked pilot when a NonCombat enemy is in range");
        d.m_NumFoes = 1; d.m_Foe[0] = { 12, 2, objects[12].pos, false };
        d.StationFire(0, 10);
        Check(targetOf[2] == 12 && d.m_Turret[0].fight == 12,
            "StationFire preempts NonCombat target when a Combat enemy enters range");

        // T-1079 checks use the new PriorityTarget/m_SoftTier API and emit
        // their own native commands; the differential trace runs compare the
        // legacy and current sources line by line, so they stay out of it.
#if !defined(VRV_DEFENSE_TRACE) && !defined(VRV_LEGACY_DEFENSE_SOURCE)
        // T-1079: the requested order is combat > service > building > pilot.
        // A locked pilot is preempted by a building too; a service craft is
        // never downgraded to a building; a locked building yields to service.
        objects[13].team = 2; objects[13].pos = Vector(0.0f, 0.0f, 60.0f); objects[13].cls = "CLASS_BUILDING";
        targetOf[2] = 10; d.m_Turret[0].fight = 10; d.m_Turret[0].fightStarted = d.m_Turn;
        d.m_NumFoes = 0; d.m_NumGuns = 0; d.m_NumSoft = 1;
        d.m_Soft[0] = { 13, 2, objects[13].pos }; d.m_SoftTier[0] = 2;
        d.StationFire(0, 10);
        Check(targetOf[2] == 13 && d.m_Turret[0].fight == 13,
            "StationFire preempts a locked pilot with a building (building outranks pilot)");
        targetOf[2] = 11; d.m_Turret[0].fight = 11; d.m_Turret[0].fightStarted = d.m_Turn;
        d.m_NumSoft = 2; d.m_Soft[0] = { 11, 2, objects[11].pos }; d.m_SoftTier[0] = 1;
        d.m_Soft[1] = { 13, 2, objects[13].pos }; d.m_SoftTier[1] = 2;
        d.StationFire(0, 10);
        Check(targetOf[2] == 11 && d.m_Turret[0].fight == 11,
            "StationFire keeps a service craft over a building (service outranks building)");
        targetOf[2] = 13; d.m_Turret[0].fight = 13; d.m_Turret[0].fightStarted = d.m_Turn - 10 * 10;
        d.m_NumSoft = 2; d.m_Soft[0] = { 11, 2, objects[11].pos }; d.m_SoftTier[0] = 1;
        d.m_Soft[1] = { 13, 2, objects[13].pos }; d.m_SoftTier[1] = 2;
        d.StationFire(0, 10);
        Check(targetOf[2] == 11 && d.m_Turret[0].fight == 11,
            "StationFire replaces a stale building target with a service craft");

        // T-1079: PriorityTarget ranks combat > service > building; distance
        // only breaks a tie inside one tier.
        d.m_NumFoes = 1; d.m_Foe[0] = { 12, 2, Vector(300.0f, 0.0f, 0.0f), false };
        d.m_NumGuns = 0; d.m_NumSoft = 2;
        d.m_Soft[0] = { 11, 2, Vector(30.0f, 0.0f, 0.0f) }; d.m_SoftTier[0] = 1;
        d.m_Soft[1] = { 13, 2, Vector(10.0f, 0.0f, 0.0f) }; d.m_SoftTier[1] = 2;
        Check(d.PriorityTarget(1, Vector(0.0f, 0.0f, 0.0f), 500.0f) == 12,
            "PriorityTarget takes combat over service and a closer building");
        d.m_NumFoes = 0;
        Check(d.PriorityTarget(1, Vector(0.0f, 0.0f, 0.0f), 500.0f) == 11,
            "PriorityTarget takes service over a closer building");
        d.m_NumSoft = 1; d.m_Soft[0] = { 13, 2, Vector(10.0f, 0.0f, 0.0f) }; d.m_SoftTier[0] = 2;
        Check(d.PriorityTarget(1, Vector(0.0f, 0.0f, 0.0f), 500.0f) == 13,
            "PriorityTarget falls through to the building");

        // Restore the pre-existing scenario for the checks below.
        d.m_NumFoes = 1; d.m_Foe[0] = { 12, 2, objects[12].pos, false };
        d.m_NumGuns = 0; d.m_NumSoft = 1;
        d.m_Soft[0] = { 11, 2, objects[11].pos }; d.m_SoftTier[0] = 1;
#endif

        // T-1080: a busy base's StationFire must not rescan every turret for
        // every candidate. 48 in-range candidates and 48 other turrets used to
        // cost one IsAlive2 read per (candidate, turret) pair; the pressure
        // snapshot makes it one pass over the turrets. The differential trace
        // runs compare command streams, so the measurement stays out of them.
#if !defined(VRV_DEFENSE_TRACE)
        {
            for(int i = 0; i < 48; ++i) { objects[200+i].team = 1; objects[200+i].pos = Vector(-600.0f - 10.0f * i, 0.0f, 0.0f); }
            objects[2].pos = Vector(0.0f, 0.0f, 0.0f); objects[2].deployed = true;
            objects[2].weaponRange = 300.0f; objects[2].cmd = CMD_NONE;
            targetOf[2] = 0;
            d.m_NumTurrets = 48;
            for(int i = 0; i < 48; ++i) {
                d.m_Turret[(size_t)i].h = (i == 0) ? 2 : (200 + i);
                d.m_Turret[(size_t)i].job = TURRET_ON_STATION;
                d.m_Turret[(size_t)i].fight = (i == 0) ? 0 : 900;
            }
            d.m_Turret[0].fightStarted = d.m_Turn - 10 * 20;
            d.m_NumFoes = 0; d.m_NumGuns = 0; d.m_NumSoft = 48;
            for(int i = 0; i < 48; ++i) {
                const float a = 6.2831853f * (float)i / 48.0f;
                objects[300+i].team = 2;
                objects[300+i].cls = "CLASS_SCAVENGER";
                objects[300+i].pos = Vector(std::cos(a) * 140.0f, 0.0f, std::sin(a) * 140.0f);
                d.m_Soft[(size_t)i] = { 300 + i, 2, objects[300+i].pos };
            }
            aliveReads = 0;
            d.StationFire(0, 10);
            const int reads = aliveReads;
            Check(reads < 48 * 48 / 4,
                "StationFire busy base: target pressure is a per-call snapshot, not a turret rescan per candidate");
            Check(targetOf[2] != 0, "StationFire busy base still picks a target");
            printf("StationFire busy base: %d alive reads (48 candidates, 48 turrets)\n", reads);
        }
#endif
        // Restore the pilot-last scenario state.
        d.m_NumTurrets = 1; d.m_Turret[0].h = 2; d.m_Turret[0].job = TURRET_ON_STATION;
        d.m_Turret[0].fight = 12; d.m_Turret[0].fightStarted = d.m_Turn;
        d.m_NumFoes = 1; d.m_Foe[0] = { 12, 2, objects[12].pos, false };
        d.m_NumGuns = 0; d.m_NumSoft = 1;
        d.m_Soft[0] = { 11, 2, objects[11].pos };
#if !defined(VRV_LEGACY_DEFENSE_SOURCE)
        d.m_SoftTier[0] = 1;
#endif

        // 3. ClearMoveTarget demotes Preferred/current pilot below non-pilot enemies, falling back only if alone.
        objects[1].team = 1; objects[1].pos = Vector(0.0f, 0.0f, 0.0f); objects[1].cmd = CMD_GO; objects[1].weaponRange = 200.0f;
        targetOf[1] = 10;
        d.m_ScanTurn = d.m_Turn;
        Check(d.ClearMoveTarget(1, 10) == 11 || d.ClearMoveTarget(1, 10) == 12,
            "ClearMoveTarget skips Preferred/current pilot when non-pilot enemies have clear lanes");
        d.m_NumFoes = 0; d.m_NumSoft = 0; d.m_NumGuns = 0;
        Check(d.ClearMoveTarget(1, 10) == 10,
            "ClearMoveTarget falls back to pilot only when zero non-pilot enemies are available");

        // 4. AiDispatch::TurretUnderFire prefers non-pilot enemy over a CLASS_PERSON shooter.
        AiDispatch pilotCpu;
        pilotCpu.m_NumUnits = 1; pilotCpu.m_Unit[0] = 2; pilotCpu.m_UnitTeam[0] = 1;
        pilotCpu.m_TurretFight[0] = 0; pilotCpu.m_TurretShot[0] = 0.0f; pilotCpu.m_TurretGoalSet[0] = 0;
        objects[2].cmd = CMD_GO; objects[2].deployed = false;
        shotAt[2] = 11.0f; shooterOf[2] = 10; // pilot shot turret
        objects[12].pos = Vector(90.0f, 0.0f, 0.0f); // enemy tank inside stop range
        nearestFoe = 12;
        Check(pilotCpu.TurretUnderFire(0, 10) && pilotCpu.m_TurretFight[0] == 12 && objects[2].who == 12,
            "AiDispatch::TurretUnderFire engages nearby non-pilot enemy over shooting pilot");
        // If already fighting a pilot, entering non-pilot immediately preempts it.
        pilotCpu.m_TurretFight[0] = 10; objects[2].cmd = CMD_ATTACK; objects[2].who = 10;
        Check(pilotCpu.TurretUnderFire(0, 10) && pilotCpu.m_TurretFight[0] == 12 && objects[2].who == 12,
            "AiDispatch::TurretUnderFire preempts locked pilot fight when non-pilot enters reach");
    }
    // Pocket Service Pod hold-ground rules for turrets (managed & free-deployed):
    // while charges > 0, turrets at critical HP or empty ammo stay in place waiting
    // for pocket cooldown / hit-block; once charges == 0 they drive to repair/reload.
    {
        Reset(d);
        d.SetRepairRatio(0.25f);
        bases[1][DLL_TEAM_SLOT_SERVICE] = 7;
        objects[7].team = 1; objects[7].cls = "CLASS_SERVICE"; objects[7].pos = Vector(0, 0, -200);
        // 1. PlaceBaseTurret: hurt turret WITH pocket charges goes to its Defend post, not the service bay.
        unitHealth[2] = 0.10f;
        vrv::pocket::Of(2).charges = 1;
        vrv::pocket::Of(2).cooldown = 45.0; // on cooldown: must still hold / take post, not drive to bay
        Check(d.StartBaseTurret(2, 60) && d.m_Turret[0].repairSpot == 0 && d.m_Turret[0].job == TURRET_BASE_MOVING,
            "turret with pocket charges on cooldown takes Defend post instead of driving to service bay");

        // 2. UpdateTurret: stationed turret at critical HP or dry ammo stays deployed while charges > 0.
        const Vector post(d.m_Turret[0].x, 0, d.m_Turret[0].z);
        objects[2].pos = post; objects[2].deployed = true; objects[2].cmd = CMD_NONE;
        d.m_Turret[0].job = TURRET_BASE_ON_STATION;
        unitHealth[2] = 0.10f; unitMaxAmmo[2] = 1000; unitAmmo[2] = 0.0f;
        d.m_Turn += 20;
        d.UpdateTurret(0, 10);
        Check(d.m_Turret[0].job == TURRET_BASE_ON_STATION && d.m_Turret[0].repairSpot == 0 && objects[2].deployed,
            "stationed turret with pocket charges stays deployed at critical HP/ammo waiting for pocket CD");
        // Once charges drop to 0, it immediately packs up and drives to the service bay.
        vrv::pocket::Of(2).charges = 0;
        d.m_Turn += 20;
        d.UpdateTurret(0, 10);
        Check(d.m_Turret[0].repairSpot == 7 && d.m_Turret[0].job == TURRET_BASE_MOVING && objects[2].cmd == CMD_GO,
            "stationed turret drives to service bay once pocket charges reach 0");

        // 3. Free manually-deployed turret: holds ground with pocket charges, repairs when charges == 0.
        Reset(d);
        d.SetRepairRatio(0.25f);
        bases[1][DLL_TEAM_SLOT_SERVICE] = 7;
        objects[7].team = 1; objects[7].cls = "CLASS_SERVICE"; objects[7].pos = Vector(0, 0, -200);
        objects[2].pos = Vector(150, 0, 50); objects[2].deployed = true; objects[2].cmd = CMD_NONE;
        d.m_Turret[0].job = TURRET_NONE;
        unitHealth[2] = 0.12f;
        vrv::pocket::Of(2).charges = 2;
        d.m_Turn += 20;
        d.UpdateFreeTurretReload(0, 10);
        Check(objects[2].cmd == CMD_NONE && (d.m_TurretRetaliation.empty() || d.m_TurretRetaliation[0].reloadState == 0),
            "free deployed turret with pocket charges stays in place at critical HP");
        vrv::pocket::Of(2).charges = 0;
        d.m_Turn += 20;
        d.UpdateFreeTurretReload(0, 10);
        Check(objects[2].cmd == CMD_GO && !d.m_TurretRetaliation.empty() && d.m_TurretRetaliation[0].reloadSpot == 7,
            "free deployed turret with 0 pocket charges drives to service bay for critical HP repair");
    }
    // Guardian/turret sitting inside a Recycler/Matriarch roof collision mesh (terrain 14):
    // Defend must route it out to its perimeter post instead of stalling on the pad.
    {
        Reset(d);
        terrain = 14; // 14 m roof collision mesh over recycler at (0,0), radius 18 m.
        objects[3].pos = Vector(0, 0, 0);
        objects[2].pos = Vector(2.0f, 1.0f, 2.0f); // parked under Matriarch canopy at floor height
        unitHealth[2] = 0.55f;
        Check(d.StartBaseTurret(2, 60) && d.m_Turret[0].job == TURRET_BASE_MOVING && objects[2].cmd == CMD_GO,
            "Guardian parked inside Matriarch canopy leaves pad on Defend instead of stalling");

        Reset(d);
        terrain = 14;
        objects[3].pos = Vector(0, 0, 0);
        objects[2].pos = Vector(0.0f, 14.0f, 0.0f); // GetPosition reported on roof mesh
        unitHealth[2] = 0.55f;
        Check(d.StartBaseTurret(2, 60) && d.m_Turret[0].job == TURRET_BASE_MOVING && objects[2].cmd == CMD_GO,
            "Guardian with roof-height position on Matriarch leaves pad on Defend");

        // Real 60 m-radius, 80 m-high mesa (terrain 15) must NOT be treated as a building roof.
        Reset(d);
        terrain = 15;
        objects[3].pos = Vector(0, 80.0f, 0);
        objects[2].pos = Vector(0, 80.0f, 0);
        Check(!DefenseTravelGround(BuildingExitStart(objects[2].pos, Vector(200, 0, 0), &objects[3].pos), Vector(200, 0, 0)),
            "real 80 m mesa cliff is still rejected by BuildingExitStart + DefenseTravelGround");
    }
#if defined(VRV_DEFENSE_NO_PLAN_CACHE) || !defined(VRV_DEFENSE_PLAN_SCOPE)
    // -NoPlanCache builds the same source with the planning cache inert,
    // so repeated ground queries intentionally repeat their native probes.
#else
    // Audit XI P0-07(A): exact whole-result DefenseGround/CraftGround memo.
    // Within one planning batch a repeated (From, Wanted) query must return the
    // same exact point and make zero further native terrain probes; a verified
    // failure is memoized the same way. Run at 1/5/15/50 repeats.
    {
        const int workloads[] = {1, 5, 15, 50};
        for(int w = 0; w < 4; ++w) {
            const int n = workloads[w];
            Reset(d);
            terrain = 0;
            terrainCalls = 0;
            {
                DefensePlanScope scope;
                Vector first[50], second[50];
                bool ok1[50], ok2[50];
                for(int i = 0; i < n; ++i) {
                    const Vector from((float)(100 + i * 7), 0.0f, (float)(120 + i * 5));
                    const Vector wanted((float)(-120 + i * 11), 0.0f, (float)(240 - i * 9));
                    ok1[i] = UnitDefense::ReachableGround(from, wanted, first[i]);
                }
                const int firstPass = terrainCalls;
                for(int i = 0; i < n; ++i) {
                    const Vector from((float)(100 + i * 7), 0.0f, (float)(120 + i * 5));
                    const Vector wanted((float)(-120 + i * 11), 0.0f, (float)(240 - i * 9));
                    ok2[i] = UnitDefense::ReachableGround(from, wanted, second[i]);
                }
                const int secondPass = terrainCalls - firstPass;
                for(int i = 0; i < n; ++i) {
                    Check(ok1[i] == ok2[i], "ground memo preserves the success/failure result");
                    Check(first[i].x == second[i].x && first[i].y == second[i].y && first[i].z == second[i].z,
                        "ground memo returns the same exact point bit-for-bit");
                }
                Check(secondPass < (firstPass / 4), "repeated whole-result ground queries make far fewer native probes than the first pass");
                printf("Ground memo N=%d: first pass %d probe(s), repeat %d (saved %d)\n", n, firstPass, secondPass, firstPass - secondPass);
            }
        }
        Reset(d);
        terrain = 0;
    }
#endif

#if defined(VRV_DEFENSE_PLAN_SCOPE)
    // Audit XI P1-09: a periodic retry check with no eligible request is not
    // a refused placement decision.
    {
        Reset(d);
        d.m_SecureRequests.clear();
        const unsigned long long before = Totals().refused;
        d.RetrySecure(10);
        Check(Totals().refused == before, "no-eligible retry is not counted as a refused placement");
        d.m_SecureRequests.clear();
    }
#endif

    TestHeavyMoveFire(d,view);
	printf("%s: %d defense movement and Secure Pools checks, %d failures.\n",failures?"FAIL":"PASS",checks,failures);
    return failures?1:0;
}
