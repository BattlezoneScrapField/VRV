#include "TerrainEscape.h"
#include <vector>
#include <set>
#include <algorithm>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "MotionTrace.h"
#include "WorldObjectIndex.h"
#include "HostPolicy.h"
#include <string>
#define private public
#include "HuntTactics.h"
#include "UnitDefense.h"
#include "HealAll.h"
#undef private
#include "ControllerFixtureInit.h"
enum { CMD_NONE, CMD_HUNT, CMD_GO, CMD_ATTACK, CMD_FOLLOW, CMD_FORMATION, CMD_DEFEND, CMD_GET_REPAIR, CMD_GET_RELOAD, CMD_STOP, CMD_DONE };
enum { Get_GOClass, DLL_TEAM_SLOT_RECYCLER, DLL_TEAM_SLOT_FACTORY };
struct Object {
    int team=1,cmd=CMD_HUNT; Handle who=0; bool alive=true,player=false;
    const char *cls="CLASS_WINGMAN"; float speed=36,health=1,ammo=1;
    Vector pos,goal,front{0,0,1};
};
static std::vector<Object> world(1);
static std::vector<std::string> nativeOrders;
static bool reverseEnumeration;
static std::vector<unsigned char> bytes;
static size_t cursor;
static int checks,failures;
static bool blocked,repairAvailable;
static Handle fieldMedic;
static std::vector<Vector> edgePath;
static float terrainMin=-2000,terrainMax=2000,groundShift;
static void Check(bool good,const char *name) { ++checks; if(!good) { ++failures; fprintf(stderr,"FAIL: %s\n",name); } }
static Handle Add(int team,const char *cls,float x,float z) { Object o; o.team=team; o.cls=cls; o.pos=Vector(x,0,z); world.push_back(o); return (int)world.size()-1; }
static bool IsAround(Handle h) { return h>0 && h<(int)world.size() && world[h].alive; }
static bool IsAlive2(Handle h) { return IsAround(h); }
static bool IsPlayer(Handle h) { return world[h].player; }
static bool IsBuilding(Handle h) { return !strcmp(world[h].cls,"CLASS_ARMORY") || !strcmp(world[h].cls,"CLASS_GUNTOWER") || !strcmp(world[h].cls,"CLASS_POWERED"); }
static int GetCurWorld() {return 0;}
static int GetTeamNum(Handle h) { return world[h].team; }
static bool IsTeamAllied(int a,int b) { return a==b || (a==1 && b==3); }
static void GetPosition(Handle h,Vector &p) { p=world[h].pos; }
static void GetFront(Handle h,Vector &f) { f=world[h].front; }
static void GetObjInfo(Handle h,int,char *c) { strcpy_s(c,64,world[h].cls); }
static int GetCurrentCommand(Handle h) { return world[h].cmd; }
static Handle GetCurrentWho(Handle h) { return world[h].who; }
static Vector GetCurrentCommandWhere(Handle h) { return world[h].goal; }
static void Goto(Handle h,const Vector &p,int) {
    char line[160];sprintf_s(line,"go %d %.9g %.9g %.9g",h,p.x,p.y,p.z);nativeOrders.push_back(line);
    world[h].cmd=CMD_GO; world[h].who=0; world[h].goal=p;
}
static void Attack(Handle h,Handle who,int) {
    char line[80];sprintf_s(line,"attack %d %d",h,who);nativeOrders.push_back(line);
    world[h].cmd=CMD_ATTACK; world[h].who=who;
}
static int moveFireCount=0;
static Handle moveFireTarget[4096];
static void FireAt(Handle h,Handle target,bool) { ++moveFireCount; if(h>=0 && h<4096) moveFireTarget[h]=target; }
static void Stop(Handle h,int) {world[h].cmd=CMD_STOP;world[h].who=0;}
static bool GetAllGameObjectHandles(size_t &count,Handle *out) { count=world.size()-1; if(out) for(size_t i=0;i<count;++i) out[i]=reverseEnumeration?(int)count-(int)i:(int)i+1; return true; }
static float GetTerrainMinX() { return terrainMin; } static float GetTerrainMaxX() { return terrainMax; }
static float GetTerrainMinZ() { return terrainMin; } static float GetTerrainMaxZ() { return terrainMax; }
static bool GetPathPoints(const char *name,size_t &count,float *data) {
    if(strcmp(name,"edge_path")) { count=0; return false; }
    const size_t capacity=count; count=edgePath.size();
    if(!data || capacity<count || !count) return false;
    for(size_t i=0;i<count;++i) { data[2*i]=edgePath[i].x; data[2*i+1]=edgePath[i].z; }
    return true;
}
// A cliff east of cliffX: the ground rises 3 m per metre up to a 60 m ridge.
static float cliffX=1.0e9f;
static bool finiteWall=false;
static float floorSlope=0;
static float TerrainFindFloor(float x,float z) {
    if(floorSlope!=0) return floorSlope*x;
    if(finiteWall) return x>100 && x<180 && fabsf(z)<200?60.0f:0.0f;
    return x>cliffX ? ((x-cliffX)*3.0f<60.0f ? (x-cliffX)*3.0f : 60.0f) : 0.0f;
}
static Vector SafeGroundNear(float x,float z,float) { return Vector(x+groundShift,0,z+groundShift); }
static bool IsFlatGround(float,float) { return !blocked; }
static float DistanceXZ(const Vector&a,const Vector&b) { const float x=a.x-b.x,z=a.z-b.z; return sqrtf(x*x+z*z); }
static float CraftSpeed(Handle h) { return world[h].speed; }
static bool IsHeavyCraft(const char *c,float speed) { return speed<20 || !strcmp(c,"CLASS_ASSAULTTANK") || !strcmp(c,"CLASS_WALKER") || !strcmp(c,"CLASS_ARTILLERY"); }
static int GetMaxAmmo(Handle) { return 100; }
static float GetAmmo(Handle h) { return world[h].ammo; }
static float GetHealth(Handle h) { return world[h].health; }
static Handle homeSlot;
static Handle GetObjectByTeamSlot(int,int slot) { return slot==DLL_TEAM_SLOT_RECYCLER?homeSlot:0; }
static void VrvLog(const char*,...) {}
static bool Write(const void*p,int n) { const auto*b=(const unsigned char*)p; bytes.insert(bytes.end(),b,b+n); return true; }
static bool Read(void*p,int n) { if(n<0 || cursor+n>bytes.size()) return false; memcpy(p,bytes.data()+cursor,n); cursor+=n; return true; }
template<class T> static bool Write(T*p,int n) { return Write((const void*)p,n*(int)sizeof(T)); }
template<class T> static bool Read(T*p,int n) { return Read((void*)p,n*(int)sizeof(T)); }
static void ConvertHandles(Handle*p,int n) { for(int i=0;i<n;++i) if(p[i]) p[i]+=10000; }
UnitDefense::UnitDefense() { InitDefenseFixture(*this); }
void UnitDefense::Cancel(Handle) {}
bool UnitDefense::NearEnemyBase(int team,const Vector&p,float range) const {
    for(size_t i=1;i<world.size();++i) if(world[i].team!=team && !strcmp(world[i].cls,"CLASS_RECYCLER") && DistanceXZ(p,world[i].pos)<range) return true;
    return false;
}
bool UnitDefense::UnblockLineOfFire(Handle,Handle,Vector&) const { return false; }
Handle UnitDefense::RepairSpot(int,const Vector&,float,bool &depot,bool,bool) const { depot=false; return repairAvailable?(int)world.size()-1:0; }
void UnitDefense::SendForRepair(Handle h,Handle spot,bool,bool) { world[h].cmd=CMD_GET_REPAIR; world[h].who=spot; }
HealAll::HealAll() {}
Handle HealAll::FieldMedic(Handle) const { return fieldMedic; }
#include "hunt_impl.inc"
static void Reset() { world.assign(1,Object()); bytes.clear(); cursor=0; blocked=repairAvailable=false; reverseEnumeration=false; homeSlot=fieldMedic=0; moveFireCount=0; memset(moveFireTarget,0,sizeof(moveFireTarget)); edgePath.clear(); terrainMin=-2000; terrainMax=2000; groundShift=0; cliffX=1.0e9f; finiteWall=false; floorSlope=0; }
static HuntTactics::Member &MemberOf(HuntTactics &hunt,Handle h) {
    for(auto &m:hunt.m_Members) if(m.h==h) return m;
    static HuntTactics::Member missing; return missing;
}
// What a cohort told each craft to do: seat, role and destination.
struct Job { int slot,role; float x,z; };
static bool JobLess(const Job &a,const Job &b) {
    if(a.slot!=b.slot) return a.slot<b.slot;
    if(a.role!=b.role) return a.role<b.role;
    if(a.x!=b.x) return a.x<b.x;
    return a.z<b.z;
}
static bool JobSame(const Job &a,const Job &b) {
    return a.slot==b.slot && a.role==b.role && fabsf(a.x-b.x)<0.01f && fabsf(a.z-b.z)<0.01f;
}
static std::vector<Job> JobsOf(HuntTactics &hunt,const std::vector<Handle> &units) {
    std::vector<Job> out;
    for(Handle h:units) {
        const HuntTactics::Member &m=MemberOf(hunt,h);
        out.push_back({m.slot,m.role,world[h].goal.x,world[h].goal.z});
    }
    std::sort(out.begin(),out.end(),JobLess);
    return out;
}
static void DunesArea() { terrainMin=-2048; terrainMax=2048; edgePath={Vector(-868.213f,0,-956.440f),Vector(794.800f,0,796.997f)}; }
static bool InDunes(const Vector &p) { return p.x>=-868.213f && p.x<=794.800f && p.z>=-956.440f && p.z<=796.997f; }
static void DestroyScenarios(UnitDefense &defense) {
    // Numeric3 also runs against the original implementation: no new enum is
    // needed to demonstrate its refusal of the requested fourth mode.
    Reset(); HuntTactics hunt;
    std::vector<Handle> squad;
    for(int n=0;n<512;++n) squad.push_back(Add(1,n%2?"CLASS_WINGMAN":"CLASS_ASSAULTTANK",-(float)n/10,0));
    const Handle base=Add(2,"CLASS_RECYCLER",1500,0);
    Add(2,"CLASS_WINGMAN",0,500); Add(2,"CLASS_WINGMAN",-200,0); Add(3,"CLASS_RECYCLER",100,0);
    if(hunt.Start(1,squad,3,0,10,defense,50)!=512) {Check(false,"Destroy accepts all512 craft as fourth mode");return;}
    bool direct=true;
    for(Handle h:squad) direct=direct && world[h].cmd==CMD_ATTACK && world[h].who==base;
    Check(direct,"Destroy immediately attacks the distant enemy base with every light and heavy craft");
    nativeOrders.clear(); repairAvailable=true;fieldMedic=squad[0];homeSlot=Add(1,"CLASS_RECYCLER",-1000,0);
    finiteWall=true;
    for(int turn=10;turn<=300;turn+=10) hunt.Execute(turn,10,defense,true);
    direct=nativeOrders.empty();
    for(Handle h:squad) direct=direct && world[h].cmd==CMD_ATTACK && world[h].who==base && MemberOf(hunt,h).repairSpot==0;
    Check(direct,"healthy Destroy units keep native base Attack through terrain and stalled ticks");
    bytes.clear();Check(hunt.Save(),"Destroy cohort saves in the existing HGT4 layout");const auto saved=bytes;
    HuntTactics restored;cursor=0;Check(restored.Load() && cursor==bytes.size() && restored.Size()==512 && restored.m_Groups[0].mode==3,
        "save/join restores Destroy and every cohort member");
    bytes.clear();Check(restored.Save() && bytes==saved,"Destroy state roundtrips byte for byte");
    restored.Execute(310,10,defense,true);Check(nativeOrders.empty(),"restored Destroy keeps the same native orders without staging");
    world[squad[0]].cmd=CMD_STOP;restored.Execute(320,10,defense,true);
    Check(!restored.HasJob(squad[0]) && restored.Size()==511,"manual Stop cancels only its own Destroy member");
    world[squad[2]].health=0.01f;restored.Execute(324,10,defense,true);
    Check(world[squad[2]].cmd==CMD_GET_REPAIR && MemberOf(restored,squad[2]).repairSpot!=0,
        "a critically damaged Destroy member interrupts Attack for service");
    world[squad[2]].health=0.9f;restored.Execute(325,10,defense,true);
    Check(world[squad[2]].cmd==CMD_ATTACK && world[squad[2]].who==base,
        "the repaired Destroy member resumes base Attack");
    fieldMedic=0;world[squad[1]].ammo=0.0f;restored.Execute(326,10,defense,true);
    Check(world[squad[1]].cmd==CMD_GET_REPAIR && MemberOf(restored,squad[1]).repairSpot!=0,
        "Destroy breaks off combat to reload when ammo is empty instead of attacking with nothing");
    world[squad[1]].ammo=1.0f;restored.Execute(328,10,defense,true);
    Check(world[squad[1]].cmd==CMD_ATTACK && world[squad[1]].who==base && MemberOf(restored,squad[1]).repairSpot==0,
        "reloaded Destroy member resumes base Attack");
    Check(hunt.Start(1,{squad[1]},4,330,10,defense,25)==0,"mode4 remains invalid");

    Reset();hunt.Init();
    const Handle scout=Add(1,"CLASS_WINGMAN",0,0),recycler=Add(2,"CLASS_RECYCLER",1000,0);
    const Handle gun=Add(2,"CLASS_GUNTOWER",130,0),armory=Add(2,"CLASS_ARMORY",60,5);
    const Handle side=Add(2,"CLASS_WINGMAN",50,180),rear=Add(2,"CLASS_WINGMAN",-30,0);
    Add(3,"CLASS_GUNTOWER",20,0);Add(0,"CLASS_ARMORY",10,0);
    hunt.Start(1,{scout},3,0,10,defense,25);
    Check(world[scout].cmd==CMD_ATTACK && world[scout].who==armory,"Destroy clears enemy infrastructure directly in its forward corridor");
    world[armory].alive=false;hunt.Execute(10,10,defense,true);
    Check(world[scout].who==gun,"Destroy advances to the next forward defense after destroying its blocker");
    world[gun].pos=Vector(-20,0,0);hunt.Execute(20,10,defense,true);
    Check(world[scout].who==recycler,"a blocker moving behind the assault cannot draw Destroy into a chase");
    const Handle factory=Add(2,"CLASS_FACTORY",1200,0),power=Add(2,"CLASS_POWERED",1400,0);
    world[recycler].alive=false;hunt.Execute(30,10,defense,true);
    Check(world[scout].who==factory,"after recycler destruction Destroy immediately assaults the next enemy base");
    world[factory].alive=false;world[gun].alive=false;hunt.Execute(40,10,defense,true);
    Check(world[scout].who==power,"after all enemy bases fall Destroy clears remaining infrastructure");
    world[power].alive=false;hunt.Execute(50,10,defense,true);
    Check(world[scout].who==rear || world[scout].who==side,"after infrastructure falls Destroy finishes surviving enemies");
    world[rear].alive=world[side].alive=false;hunt.Execute(60,10,defense,true);
    Check(world[scout].cmd==CMD_STOP && hunt.HasJob(scout),"no remaining enemy means a quiet stop, never exploration loops");
    world[recycler].alive=true;hunt.Execute(70,10,defense,true);
    Check(world[scout].cmd==CMD_ATTACK && world[scout].who==recycler,"a surviving cohort resumes when an enemy base appears again");

    std::vector<std::string> first;
    for(bool reverse:{false,true}) {
        Reset();hunt.Init();reverseEnumeration=reverse;nativeOrders.clear();
        const Handle a=Add(1,"CLASS_WINGMAN",0,-10),b=Add(1,"CLASS_ASSAULTTANK",0,10);
        const Handle enemy=Add(2,"CLASS_RECYCLER",1000,0);
        const Handle left=Add(2,"CLASS_GUNTOWER",100,-30),right=Add(2,"CLASS_GUNTOWER",100,30);
        std::vector<Handle> selected={a,b};if(reverse) std::reverse(selected.begin(),selected.end());
        hunt.Start(1,selected,3,0,10,defense,25);
        world[left].alive=false;hunt.Execute(10,10,defense,true);
        world[right].alive=false;hunt.Execute(20,10,defense,true);
        Check(world[a].who==enemy && world[b].who==enemy,"both Destroy seats resume the common base assault after blockers");
        if(!reverse) first=nativeOrders;
        else Check(first==nativeOrders,"Destroy issues identical orders with reversed object enumeration and selection");
    }
}
int main() {
    UnitDefense defense;
    DestroyScenarios(defense);
    Reset(); HuntTactics hunt;
    std::vector<Handle> selection;
    for(int i=0;i<512;++i) selection.push_back(Add(1,i%5?"CLASS_WINGMAN":"CLASS_ASSAULTTANK",-1000+(float)(i%20),-1000+(float)(i/20)));
    Handle prey=Add(2,"CLASS_SCAVENGER",0,0),base=Add(2,"CLASS_RECYCLER",1500,1500);
    Check(hunt.Start(1,selection,HuntTactics::CHAOS,0,10,defense,10)==512,"all 512 selected units are accepted atomically");
    bool all=true; std::set<int> goals;
    for(Handle h:selection) { all=all && world[h].cmd==CMD_GO && hunt.HasJob(h); goals.insert((int)world[h].goal.x*4000+(int)world[h].goal.z); }
    Check(all,"every selected heavy and light craft gets an immediate movement order");
    Check(goals.size()>10,"Chaos spreads excess hunters across map sectors while prey is claimed");
    for(int turn=10;turn<=100;turn+=10) hunt.Execute(turn,10,defense);
    Check(hunt.Size()==512,"successive ticks never truncate the large selection");
    world[selection[0]].cmd=CMD_STOP; hunt.Execute(110,10,defense);
    Check(!hunt.HasJob(selection[0]) && hunt.Size()==511,"manual order cancels only its own craft");
    std::vector<Handle> pair={selection[1],selection[2]};
    hunt.Start(1,pair,HuntTactics::GROUP,120,10,defense,10); int first=hunt.Cohort(pair[0]);
    Check(first==hunt.Cohort(pair[1]),"F1+F2 together become one cohort");
    hunt.Start(1,{selection[3]},HuntTactics::GROUP,130,10,defense,10);
    Check(hunt.Cohort(selection[3])!=first && hunt.Cohort(pair[0])==first,"independent orders retain separate cohorts");
    world[prey].alive=false; hunt.Execute(140,10,defense);
    Check(hunt.m_Groups.back().target==base,"groups advance to enemy base after field prey is exhausted");
    bytes.clear(); Check(hunt.Save(),"dynamic cohorts serialize"); const auto saved=bytes;
    HuntTactics loaded; cursor=0; Check(loaded.Load() && loaded.Size()==hunt.Size() && cursor==bytes.size(),"all members and cohorts restore with exact byte consumption");
    loaded.PostLoad(); Check(loaded.HasJob(pair[0]+10000) && loaded.Cohort(pair[0]+10000)==first,"saved handles remap without merging cohorts");
    bytes=saved; bytes.pop_back(); cursor=0; HuntTactics bad;
    Check(!bad.Load(),"truncated dynamic save is rejected");
    Reset(); hunt.Init(); selection.clear();
    // Seven wingmen on distinct spots plus one assault tank: seats now come
    // from synchronized craft state, so the heavy sorts to seat 0 whatever
    // order the selection arrived in.
    Handle heavy=0;
    for(int i=0;i<8;++i) {
        const Handle h=Add(1,i==7?"CLASS_ASSAULTTANK":"CLASS_WINGMAN",40.0f*i,0);
        selection.push_back(h);
        if(i==7) heavy=h;
    }
    Handle preyAdaptive=Add(2,"CLASS_SCAVENGER",0,1000);
    hunt.Start(1,selection,HuntTactics::ADAPTIVE,0,10,defense,10);
    const HuntTactics::Member &mainForce=MemberOf(hunt,heavy);
    Check(mainForce.role==0,"Adaptive gives the heavy the main force");
    const auto jobs=JobsOf(hunt,selection);
    bool scout=false,flanker=false;
    for(const Job &j:jobs) { if(j.role==1) scout=true; if(j.role==2) flanker=true; }
    Check(scout&&flanker,"Adaptive seats scouts and flankers among the light craft");
    Check(mainForce.slot==0,"the heavy takes the first seat by its class, not by its place in the list");
    (void)preyAdaptive;
    world[selection[0]].health=0.05f; repairAvailable=true;
    hunt.Execute(10,10,defense);
    Check(world[selection[0]].cmd==CMD_GET_REPAIR,"wounded scout temporarily resupplies");
    world[selection[0]].health=1; hunt.Execute(20,10,defense);
    Check(hunt.HasJob(selection[0]) && world[selection[0]].cmd!=CMD_GET_REPAIR,"repaired scout resumes its original cohort");
    // Two peers enumerate the same craft in different orders. Seats, roles and
    // destinations must be identical anyway: nothing may read a list index.
    {
        std::vector<Handle> ordered, reversedOrder;
        Reset(); hunt.Init();
        Add(2,"CLASS_SCAVENGER",0,1400);
        for(int i=0;i<12;++i) {
            const Handle h=Add(1,i%3?"CLASS_WINGMAN":"CLASS_ASSAULTTANK",100.0f*(i%4),-100.0f*(i/4));
            world[h].speed=(i%3)?34.0f:14.0f;
            world[h].front=Vector((i%2)?1.0f:0.0f,0,(i%2)?0.0f:1.0f);
            ordered.push_back(h);
        }
        reversedOrder=ordered; std::reverse(reversedOrder.begin(),reversedOrder.end());
        hunt.Start(1,ordered,HuntTactics::ADAPTIVE,0,10,defense,10);
        const auto forwardJobs=JobsOf(hunt,ordered);
        hunt.Init();
        hunt.Start(1,reversedOrder,HuntTactics::ADAPTIVE,0,10,defense,10);
        const auto reverseJobs=JobsOf(hunt,ordered);
        Check(forwardJobs.size()==reverseJobs.size() &&
            std::equal(forwardJobs.begin(),forwardJobs.end(),reverseJobs.begin(),JobSame),
            "enumeration order cannot change a cohort's seats, roles or destinations");
    }
    // Coincident craft are interchangeable, so they share one seat and one
    // destination instead of a peer-local tie choosing between them.
    {
        Reset(); hunt.Init();
        Add(2,"CLASS_SCAVENGER",0,1400);
        const Handle firstTwin=Add(1,"CLASS_WINGMAN",50,50), secondTwin=Add(1,"CLASS_WINGMAN",50,50);
        hunt.Start(1,{firstTwin,secondTwin},HuntTactics::ADAPTIVE,0,10,defense,10);
        const HuntTactics::Member &a=MemberOf(hunt,firstTwin), &b=MemberOf(hunt,secondTwin);
        Check(a.slot==b.slot && a.role==b.role && fabsf(world[firstTwin].goal.x-world[secondTwin].goal.x)<0.01f &&
            fabsf(world[firstTwin].goal.z-world[secondTwin].goal.z)<0.01f,
            "coincident craft share one seat and one destination");
    }
    // A wounded hunter with no pod or bay drives home, and takes a pod as
    // soon as one is there instead of waiting at home for good.
    Reset(); hunt.Init(); Handle wounded=Add(1,"CLASS_WINGMAN",600,600); homeSlot=Add(1,"CLASS_RECYCLER",-600,-600);
    hunt.Start(1,{wounded},HuntTactics::GROUP,0,10,defense,10);
    world[wounded].health=0.05f; hunt.Execute(10,10,defense);
    Check(world[wounded].cmd==CMD_GO && hunt.m_Members[0].repairDepot==2,"a wounded hunter without pods or a bay drives home");
    world[wounded].pos=Vector(-580,0,-580); hunt.Execute(150,10,defense);
    Check(hunt.m_Members[0].repairDepot==2 && world[wounded].cmd!=CMD_GET_REPAIR,"at home with nothing to repair at, it waits");
    Handle pod=Add(0,"CLASS_POWERUP",-560,-600); repairAvailable=true; hunt.Execute(400,10,defense);
    Check(world[wounded].cmd==CMD_GET_REPAIR && world[wounded].who==pod && hunt.HasJob(wounded),"a pod built at home is taken at the next look");
    Reset(); hunt.Init(); Handle player=Add(1,"CLASS_WINGMAN",0,0); world[player].player=true;
    Handle allied=Add(3,"CLASS_WINGMAN",0,0),medic=Add(1,"CLASS_SERVICE",0,0),unit=Add(1,"CLASS_WINGMAN",0,0);
    Check(hunt.Start(1,{player,allied,medic,unit,unit},HuntTactics::GROUP,0,10,defense,10)==1,"player, allies, medics and duplicate handles are excluded");
    const auto initial=world[unit].goal;
    hunt.Execute(100,10,defense);
    Check(DistanceXZ(initial,world[unit].goal)>10,"stationary hunter receives a recovery destination");
    Reset(); hunt.Init(); unit=Add(1,"CLASS_ASSAULTTANK",0,0); prey=Add(2,"CLASS_WINGMAN",0,120);
    hunt.Start(1,{unit},HuntTactics::GROUP,0,10,defense,10);
    Check(world[unit].cmd==CMD_ATTACK,"nearby enemy immediately receives attack");
    for(int turn=10;turn<=70;turn+=10) hunt.Execute(turn,10,defense);
    Check(world[unit].cmd==CMD_GO && hunt.HasJob(unit),"stalled native Attack gets a movement recovery while retaining Hunt");
    Reset(); hunt.Init(); unit=Add(1,"CLASS_WINGMAN",0,0); prey=Add(2,"CLASS_WINGMAN",0,120);
    hunt.Start(1,{unit},HuntTactics::GROUP,0,10,defense,10);
    for(int turn=10;turn<=100;turn+=10) { world[prey].health-=0.01f; hunt.Execute(turn,10,defense); }
    Check(world[unit].cmd==CMD_ATTACK,"a stationary unit dealing damage is allowed to continue firing");
    Reset(); hunt.Init(); selection.clear();
    for(int i=0;i<2048;++i) selection.push_back(Add(1,"CLASS_WINGMAN",(float)(i%50),(float)(i/50)));
    hunt.Start(1,selection,HuntTactics::GROUP,0,10,defense,10);
    hunt.Execute(10,10,defense); all=true;
    for(Handle h:selection) all=all && hunt.HasJob(h) && world[h].cmd==CMD_GO;
    Check(all && hunt.Size()==2048,"2048-member group keeps every craft active on successive ticks");
    Reset(); hunt.Init(); std::vector<Handle> fighting,travelling;
    for(int i=0;i<512;++i) fighting.push_back(Add(1,"CLASS_WINGMAN",0,0));
    for(int i=0;i<512;++i) travelling.push_back(Add(1,"CLASS_ASSAULTTANK",-1400,-1400));
    prey=Add(2,"CLASS_WINGMAN",0,120); Add(2,"CLASS_SCAVENGER",-400,-400);
    hunt.Start(1,fighting,HuntTactics::GROUP,0,10,defense,10);
    hunt.Start(1,travelling,HuntTactics::GROUP,0,10,defense,10);
    for(int turn=10;turn<=50;turn+=10) {
        world[prey].health-=0.01f; hunt.Execute(turn,10,defense);
        bool fightingActive=true,travelActive=true;
        for(Handle h:fighting) fightingActive=fightingActive && hunt.HasJob(h) && world[h].cmd==CMD_ATTACK;
        for(Handle h:travelling) travelActive=travelActive && hunt.HasJob(h) && world[h].cmd==CMD_GO;
        Check(fightingActive && travelActive,"all 512 travelling units remain active while an independent 512-member cohort fights");
    }
    world[prey].alive=false; hunt.Execute(60,10,defense); all=true;
    for(Handle h:fighting) all=all && hunt.HasJob(h) && world[h].cmd==CMD_GO;
    Check(all && hunt.Size()==1024,"every fighter resumes advancing after its prey dies without dropping the other cohort");
    Reset(); hunt.Init(); DunesArea(); selection.clear();
    for(int i=0;i<48;++i) selection.push_back(Add(1,"CLASS_WINGMAN",0,0));
    hunt.Start(1,selection,HuntTactics::CHAOS,0,10,defense,10);
    all=true; int quadrants=0; std::set<int> firstRoute;
    for(int turn=10;turn<=320;turn+=10) {
        for(Handle h:selection) {
            all=all && InDunes(world[h].goal) && world[h].cmd==CMD_GO;
            const Vector p=world[h].goal;
            quadrants|=1<<((p.x>-36.7065f?1:0)+(p.z>-79.7215f?2:0));
            world[h].pos=p;
        }
        firstRoute.insert((int)world[selection[0]].goal.x*4000+(int)world[selection[0]].goal.z);
        hunt.Execute(turn,10,defense);
    }
    Check(all,"Dunes authored edge_path contains every circulating Chaos goal despite larger terrain extents");
    Check(quadrants==15 && firstRoute.size()>=12,"circulation covers every direction and advances around a loop instead of a fixed grid column");
    Reset(); hunt.Init(); DunesArea(); unit=Add(1,"CLASS_WINGMAN",0,0); base=Add(2,"CLASS_RECYCLER",600,600);
    hunt.Start(1,{unit},HuntTactics::CHAOS,0,10,defense,10);
    Check(hunt.m_Members[0].target!=base && world[unit].who!=base && DistanceXZ(world[unit].goal,world[base].pos)>240,"Chaos circulates around field positions rather than advancing to an enemy base when no prey exists");
    Reset(); hunt.Init(); DunesArea(); unit=Add(1,"CLASS_WINGMAN",0,0); prey=Add(2,"CLASS_SCAVENGER",0,100); base=Add(2,"CLASS_RECYCLER",600,600);
    hunt.Start(1,{unit},HuntTactics::CHAOS,0,10,defense,10);
    Check(world[unit].cmd==CMD_ATTACK && world[unit].who==prey,"circulating Chaos aggressively intercepts nearby field prey");
    world[prey].alive=false; hunt.Execute(10,10,defense);
    Check(world[unit].cmd==CMD_GO && hunt.m_Members[0].target!=base && InDunes(world[unit].goal),"after a kill Chaos resumes circulation without switching to a base assault");
    Reset(); hunt.Init(); DunesArea(); unit=Add(1,"CLASS_WINGMAN",0,0); prey=Add(2,"CLASS_WINGMAN",0,100);
    hunt.Start(1,{unit},HuntTactics::CHAOS,0,10,defense,10); world[prey].pos=Vector(1600,0,0); hunt.Execute(10,10,defense);
    Check(world[unit].cmd==CMD_GO && InDunes(world[unit].goal) && hunt.m_Members[0].target!=prey,"a target leaving the playable area cannot pull its hunter out after it");
    Reset(); hunt.Init(); DunesArea(); unit=Add(1,"CLASS_WINGMAN",1600,0);
    hunt.Start(1,{unit},HuntTactics::CHAOS,0,10,defense,10);
    Check(InDunes(world[unit].goal) && world[unit].pos.x==1600 && hunt.HasJob(unit),"already escaped hunters drive back inside while preserving the job and physical position");
    hunt.m_Members[0].goal=Vector(1800,0,1800); hunt.Restore(unit);
    Check(InDunes(world[unit].goal),"restoring a legacy off-map destination clamps it to current playable bounds");
    Reset(); hunt.Init(); DunesArea(); groundShift=5000; unit=Add(1,"CLASS_WINGMAN",0,0);
    hunt.Start(1,{unit},HuntTactics::CHAOS,0,10,defense,10);
    Check(InDunes(world[unit].goal),"ground-search adjustment is clamped again before a movement order");
    for(int mode=HuntTactics::GROUP;mode<=HuntTactics::ADAPTIVE;++mode) {
        Reset(); hunt.Init(); DunesArea(); selection.clear();
        for(int i=0;i<64;++i) selection.push_back(Add(1,"CLASS_WINGMAN",0,0));
        Add(2,"CLASS_WINGMAN",700,700);
        hunt.Start(1,selection,mode,0,10,defense,10); all=true;
        for(int turn=10;turn<=100;turn+=10) {
            for(Handle h:selection) { all=all && InDunes(world[h].goal); world[h].pos=world[h].goal; }
            hunt.Execute(turn,10,defense);
        }
        Check(all,"Group and Adaptive formation offsets also respect authored playable bounds");
    }
    Reset(); hunt.Init(); DunesArea(); unit=Add(1,"CLASS_WINGMAN",0,0); Add(1,"CLASS_SERVICE",1600,0);
    world[unit].health=0.05f; repairAvailable=true;
    hunt.Start(1,{unit},HuntTactics::CHAOS,0,10,defense,10);
    Check(world[unit].cmd!=CMD_GET_REPAIR && InDunes(world[unit].goal),"an off-map repair station cannot pull a circulating hunter out of bounds");
    {
        // A Chaos hunter drawn up a cliff wall by a target on the ridge (seen
        // in play): it leaves that target, goes down the way the ground falls,
        // and leaves it alone while it stands above; once it comes down, the
        // hunter takes it again.
        Reset(); hunt.Init(); cliffX=100.0f;
        const Handle climber=Add(1,"CLASS_WINGMAN",60,0);
        const Handle ridge=Add(2,"CLASS_WINGMAN",150,0); world[ridge].pos.y=60.0f;
        hunt.Start(1,{climber},HuntTactics::CHAOS,0,10,defense,10);
        Check(world[climber].cmd==CMD_GO && HuntLeg(world[climber].pos,world[climber].goal),
            "Chaos approaches a ridge target along checked ground before handing it to native Attack");
        world[climber].pos=Vector(110,32,0); hunt.Execute(10,10,defense);
        Check(world[climber].cmd==CMD_GO && world[climber].goal.x<100.0f && hunt.m_Members[0].target==0 && hunt.m_Members[0].avoid==ridge,
            "a hunter on a cliff wall leaves its target and goes down the way the ground falls");
        world[climber].pos=Vector(60,0,0); hunt.Execute(20,10,defense);
        Check(!(world[climber].cmd==CMD_ATTACK && world[climber].who==ridge) && hunt.m_Members[0].avoid==ridge,
            "the target on the ridge is left alone while it stands above");
        bytes.clear(); hunt.Save(); cursor=0; HuntTactics wall; Check(wall.Load() && cursor==bytes.size(),"the left-alone target is saved");
        wall.PostLoad(); Check(wall.m_Members[0].avoid==ridge+10000,"and converted on a load or a join");
        world[ridge].pos=Vector(90,0,0); hunt.Execute(30,10,defense);
        Check(world[climber].cmd==CMD_ATTACK && world[climber].who==ridge && hunt.m_Members[0].avoid==0,
            "come down, the target is hunted again");
        world[climber].pos=Vector(60,30,0); hunt.Execute(40,10,defense);
        Check(world[climber].cmd==CMD_ATTACK,"a hunter in the air above the plain is no wall climber");
    }
    for(bool reversed : {false,true}) {
        Reset(); hunt.Init(); reverseEnumeration=reversed;
        const Handle hunter=Add(1,"CLASS_WINGMAN",0,0);
        const Handle scavenger=Add(2,"CLASS_SCAVENGER",0,120);
        Add(2,"CLASS_WINGMAN",0,120);
        hunt.Start(1,{hunter},HuntTactics::CHAOS,0,10,defense,10);
        Check(world[hunter].who==scavenger,
            "overlapping enemy kinds use the same class tie-break across reversed object scans");

        Reset(); hunt.Init(); reverseEnumeration=reversed;
        const Handle secondHunter=Add(1,"CLASS_WINGMAN",0,0);
        Add(2,"CLASS_WINGMAN",0,120);
        const Handle woundedPrey=Add(2,"CLASS_WINGMAN",0,120); world[woundedPrey].health=0.5f;
        hunt.Start(1,{secondHunter},HuntTactics::CHAOS,0,10,defense,10);
        Check(world[secondHunter].who==woundedPrey,
            "overlapping same-kind prey use synchronized health to break a position tie");

        Reset(); hunt.Init(); reverseEnumeration=reversed;
        const Handle thirdHunter=Add(1,"CLASS_WINGMAN",0,0);
        Add(2,"CLASS_WINGMAN",0,120); Add(2,"CLASS_WINGMAN",0,120);
        hunt.Start(1,{thirdHunter},HuntTactics::CHAOS,0,10,defense,10);
        Check(world[thirdHunter].cmd==CMD_GO && world[thirdHunter].who==0,
            "indistinguishable prey defer a new target instead of choosing a peer-local identity");

        Reset(); hunt.Init(); reverseEnumeration=reversed;
        const Handle fourthHunter=Add(1,"CLASS_WINGMAN",0,0), retained=Add(2,"CLASS_WINGMAN",0,120);
        hunt.Start(1,{fourthHunter},HuntTactics::GROUP,0,10,defense,10);
        Add(2,"CLASS_WINGMAN",0,120);
        hunt.Execute(10,10,defense);
        Check(world[fourthHunter].cmd==CMD_ATTACK && world[fourthHunter].who==retained,
            "a later coincident twin does not cancel an already valid synchronized target");
        Add(2,"CLASS_SCAVENGER",0,140);
        hunt.Execute(20,10,defense);
        Check(world[fourthHunter].cmd==CMD_ATTACK && world[fourthHunter].who==retained,
            "a farther unique threat cannot replace a closer retained target just because its key becomes ambiguous");
        const Handle closer=Add(2,"CLASS_SCAVENGER",0,80);
        hunt.Execute(30,10,defense);
        Check(world[fourthHunter].cmd==CMD_ATTACK && world[fourthHunter].who==closer,
            "retaining an ambiguous old target still allows a genuinely closer unique threat to interrupt it");
    }
    {
        std::vector<std::string> expectedOrders;
        std::vector<unsigned char> expectedSave;
        for(bool observe : {false,true}) {
            Reset();hunt.Init();nativeOrders.clear();vrv::motion::trace.Reset(observe);
            std::vector<Handle> group;
            for(int i=0;i<6;++i) group.push_back(Add(1,"CLASS_WINGMAN",static_cast<float>(i*20),0));
            Check(hunt.Start(1,group,HuntTactics::GROUP,0,10,defense,10)==6,"diagnostic parity scenario starts a real six-unit Group cohort");
            for(int turn=10;turn<=100;turn+=10) {
                for(Handle h:group) {
                    const Vector p=world[h].pos,g=world[h].goal;
                    world[h].pos=Vector(p.x+(g.x-p.x)*0.2f,p.y,p.z+(g.z-p.z)*0.2f);
                }
                hunt.Execute(turn,10,defense);
            }
            bytes.clear();hunt.Save();
            if(!observe) {expectedOrders=nativeOrders;expectedSave=bytes;}
            else {
                Check(!expectedOrders.empty() && nativeOrders==expectedOrders,"enabling Group diagnostics preserves every native order and destination");
                Check(bytes==expectedSave,"enabling diagnostics does not enter or alter the saved Hunt state");
                vrv::motion::Batch observed;vrv::motion::trace.Drain(observed,true);
                int tracked=0,issued=0;
                for(int i=0;i<observed.count;++i) {
                    if(observed.events[i].kind==vrv::motion::Kind::Track && observed.events[i].mode==HuntTactics::GROUP) ++tracked;
                    if(observed.events[i].kind==vrv::motion::Kind::Order && observed.events[i].mode==HuntTactics::GROUP) ++issued;
                }
                Check(tracked==6 && issued>0,"actual production Group command path emits tracked identities and issued destinations");
            }
        }
        vrv::motion::trace.Reset(false);
    }
    // Empty heavies hold in the field with a nearby Medics truck, then rejoin.
    {
        HealAll medics;
        Reset();hunt.Init();
        const Handle heavy=Add(1,"CLASS_WALKER",600,600);
        fieldMedic=Add(1,"CLASS_SERVICE",620,600);
        homeSlot=Add(1,"CLASS_RECYCLER",-600,-600);
        world[heavy].ammo=0;
        hunt.Start(1,{heavy},HuntTactics::GROUP,0,10,defense,10,&medics);
        Check(MemberOf(hunt,heavy).repairDepot==3 && MemberOf(hunt,heavy).repairSpot==fieldMedic &&
            DistanceXZ(world[heavy].goal,world[heavy].pos)<1,
            "an empty walker holds its ground with its medic instead of driving home");
        bytes.clear();Check(hunt.Save(),"a field-medic service state saves");
        HuntTactics loaded;cursor=0;
        Check(loaded.Load()&&MemberOf(loaded,heavy).repairDepot==3&&MemberOf(loaded,heavy).repairSpot==fieldMedic,
            "field service and the original cohort survive save/load");
        world[heavy].ammo=.9f;hunt.Execute(10,10,defense,false,&medics);
        Check(!MemberOf(hunt,heavy).repairSpot && hunt.HasJob(heavy),"a rearmed heavy resumes the same Hunt cohort");
        world[heavy].ammo=0;hunt.Execute(20,10,defense,false,&medics);
        fieldMedic=0;hunt.Execute(30,10,defense,false,&medics);
        Check(MemberOf(hunt,heavy).repairDepot==2,"losing its medic restores the normal service route");
        Reset();hunt.Init();
        const Handle stalled=Add(1,"CLASS_ASSAULTTANK",600,600);
        fieldMedic=Add(1,"CLASS_SERVICE",620,600);homeSlot=Add(1,"CLASS_RECYCLER",-600,-600);
        world[stalled].ammo=0;hunt.Start(1,{stalled},HuntTactics::GROUP,0,10,defense,10,&medics);
        hunt.Execute(610,10,defense,false,&medics);
        Check(MemberOf(hunt,stalled).repairDepot==2,"unsuccessful field service falls back after a bounded minute");
        bytes.clear();Check(hunt.Save(),"the failed field-service cooldown saves");
        const auto cooldownSave=bytes;
        const auto cooldownWorld=world;
        const int retry=MemberOf(hunt,stalled).medicRetry;
        HuntTactics restored;cursor=0;
        Check(restored.Load() && cursor==bytes.size() && MemberOf(restored,stalled).medicRetry==retry,
            "a joining peer retains the exact field-medic retry turn");
        nativeOrders.clear();
        hunt.Execute(620,10,defense,false,&medics);
        Check(MemberOf(hunt,stalled).repairDepot==2,"the failed medic is not immediately selected again");
        const auto uninterruptedOrders=nativeOrders;
        const int uninterruptedCommand=world[stalled].cmd;
        const Handle uninterruptedWho=world[stalled].who;
        const Vector uninterruptedGoal=world[stalled].goal;
        bytes.clear();Check(hunt.Save(),"uninterrupted continuation saves");const auto continuedSave=bytes;
        world=cooldownWorld;nativeOrders.clear();
        restored.Execute(620,10,defense,false,&medics);
        Check(MemberOf(restored,stalled).repairDepot==2 && world[stalled].cmd==uninterruptedCommand &&
            world[stalled].who==uninterruptedWho && DistanceXZ(world[stalled].goal,uninterruptedGoal)<0.001f &&
            nativeOrders==uninterruptedOrders,"restored and uninterrupted peers issue identical native orders after a failed medic");
        bytes.clear();Check(restored.Save() && bytes==continuedSave,"restored and uninterrupted peers produce identical next Hunt state");
        // This single-member fixture has a fixed header, one 36-byte group,
        // and a member whose new HGT4 cooldown follows the HGT3 fields.
        // Build genuine older layouts, not a new record with only its tag changed.
        for(int version=1;version<=3;++version) {
            bytes=cooldownSave;bytes.resize(bytes.size()-sizeof(int));
            const int oldTag=0x30544748+version*0x1000000;
            memcpy(bytes.data(),&oldTag,sizeof(oldTag));
            if(version==1) bytes.erase(bytes.begin()+40,bytes.begin()+44); // HGT1 has no group repair threshold.
            cursor=0;HuntTactics legacy;
            Check(legacy.Load() && cursor==bytes.size() && legacy.HasJob(stalled) &&
                MemberOf(legacy,stalled).medicRetry==0,"HGT1/2/3 remain readable with the historical retry default");
        }
        bytes=cooldownSave;const int invalidRetry=-1;memcpy(bytes.data()+bytes.size()-sizeof(int),&invalidRetry,sizeof(int));
        cursor=0;HuntTactics invalidCooldown;Check(!invalidCooldown.Load(),"negative field-medic retry turn is rejected");
        Reset();hunt.Init();
        const Handle light=Add(1,"CLASS_WINGMAN",600,600);
        fieldMedic=Add(1,"CLASS_SERVICE",620,600);homeSlot=Add(1,"CLASS_RECYCLER",-600,-600);
        world[light].ammo=0;hunt.Start(1,{light},HuntTactics::GROUP,0,10,defense,10,&medics);
        Check(MemberOf(hunt,light).repairDepot==2,"light hunters retain their existing empty-ammo route");
        Reset();hunt.Init();
        const Handle stranded=Add(1,"CLASS_WINGMAN",0,0);Add(2,"CLASS_WINGMAN",120,0);
        world[stranded].ammo=0;hunt.Start(1,{stranded},HuntTactics::CHAOS,0,10,defense,10);
        Check(world[stranded].cmd==CMD_STOP && hunt.HasJob(stranded),
            "empty-ammo hunter with no pod, bay or home base stops instead of attacking with nothing");
    }
    for(int mode:{HuntTactics::GROUP,HuntTactics::ADAPTIVE}) {
        Reset();hunt.Init();cliffX=100;
        const Handle hunter=Add(1,"CLASS_WINGMAN",60,0);
        const Handle ridge=Add(2,"CLASS_WINGMAN",150,0);world[ridge].pos.y=60;
        const Handle floorPrey=Add(2,"CLASS_WINGMAN",-250,0);
        hunt.Start(1,{hunter},mode,0,10,defense,10);
        Check(hunt.m_Groups[0].target==floorPrey && world[hunter].who!=ridge,
            "formation hunts prefer reachable floor prey over a closer enemy above a cliff");
        hunt.m_Groups[0].anchor=Vector(160,60,0);
        hunt.Execute(10,10,defense,true);
        Check(hunt.m_Groups[0].anchor.x<=100 && world[hunter].goal.x<=100,
            "a saved or advanced group anchor beyond a cliff is projected back to its actual floor");
    }
    {
        std::vector<std::string> firstPeer;
        for(bool reverse:{false,true}) {
            Reset();hunt.Init();finiteWall=true;reverseEnumeration=reverse;nativeOrders.clear();
            std::vector<Handle> squad;
            for(int n=0;n<6;++n) squad.push_back(Add(1,"CLASS_WINGMAN",40.0f-3*n,20.0f*n));
            const Handle prey=Add(2,"CLASS_WINGMAN",350,0);
            if(reverse) std::reverse(squad.begin(),squad.end());
            hunt.Start(1,squad,HuntTactics::GROUP,0,10,defense,10);
            bool around=false;
            for(int tick=1;tick<=60;++tick) {
                for(Handle h:squad) if(world[h].cmd==CMD_GO) {
                    const Vector from=world[h].pos,to=world[h].goal;
                    bool safe=true;float previous=TerrainFindFloor(from.x,from.z);
                    const int samples=(std::max)(1,(int)ceilf(DistanceXZ(from,to)/4));
                    for(int step=1;step<=samples;++step) {
                        const float t=(float)step/samples;
                        const float height=TerrainFindFloor(from.x+(to.x-from.x)*t,from.z+(to.z-from.z)*t);
                        if(fabsf(height-previous)>8) safe=false;
                        previous=height;
                    }
                    Check(safe,"every actual Group Go To segment stays off a vertical wall, including flat ridge endpoints");
                    // An impassable segment never moves in this world, matching
                    // the owner's units held against the canyon wall.
                    if(safe) {world[h].pos=to;world[h].cmd=CMD_NONE;}
                }
                hunt.Execute(tick*10,10,defense,true);
                for(Handle h:squad) if(world[h].cmd==CMD_ATTACK && world[h].who==prey && world[h].pos.x>180) around=true;
            }
            if(!around) for(Handle h:squad) std::fprintf(stderr,"detour unit %d pos %.1f %.1f goal %.1f %.1f command %d\n",
                h,world[h].pos.x,world[h].pos.z,world[h].goal.x,world[h].goal.z,world[h].cmd);
            Check(around,"Group makes a bounded detour around a finite wall and resumes combat on the far side");
            if(!reverse) firstPeer=nativeOrders;
            else Check(nativeOrders==firstPeer,"wall steering and native orders are identical with reversed selection and enumeration");
        }
    }
    {
        Reset();hunt.Init();floorSlope=0.4f;
        const Handle hunter=Add(1,"CLASS_WINGMAN",0,0),enemy=Add(2,"CLASS_WINGMAN",600,0);
        world[enemy].pos.y=240;hunt.Start(1,{hunter},HuntTactics::GROUP,0,10,defense,10);
        Check(hunt.m_Groups[0].target==enemy && world[hunter].cmd==CMD_GO && world[hunter].goal.x>0,
            "ordinary climbable slopes retain uphill targets and forward movement");
        blocked=true;hunt.Execute(10,10,defense,true);
        Check(world[hunter].cmd==CMD_STOP,"no safe local floor stops the old autonomous move instead of retaining it");
        hunt.Execute(20,10,defense,true);Check(hunt.HasJob(hunter),"a controller-issued safety stop preserves its cohort for retry");
        blocked=false;hunt.Execute(30,10,defense,true);
        Check(hunt.HasJob(hunter) && world[hunter].cmd==CMD_GO,"safe movement resumes when the local route becomes available");
        world[hunter].cmd=CMD_STOP;hunt.Execute(40,10,defense,true);
        Check(!hunt.HasJob(hunter),"an independent manual Stop still cancels Group Hunt");
        Reset();cliffX=100;float downX=0,downZ=0;
        Check(!OnWall(Vector(98,0,0),downX,downZ),"the foot of a cliff is not repeatedly mistaken for a climber on its wall");
    }
    {
        Reset();hunt.Init();const Handle hunter=Add(1,"CLASS_WINGMAN",0,0);
        hunt.Start(1,{hunter},HuntTactics::CHAOS,0,10,defense,10);
        const Vector ordinaryGoal=world[hunter].goal;
        Reset();hunt.Init();const Handle searching=Add(1,"CLASS_WINGMAN",ordinaryGoal.x,ordinaryGoal.z);
        homeSlot=Add(1,"CLASS_RECYCLER",ordinaryGoal.x,ordinaryGoal.z);
        hunt.Start(1,{searching},HuntTactics::CHAOS,0,10,defense,10);
        bool outsideHome=true;std::set<int> sectors;
        for(int turn=10;turn<=240;turn+=10) {
            outsideHome=outsideHome && world[searching].cmd==CMD_GO &&
                DistanceXZ(world[searching].goal,world[homeSlot].pos)>=300;
            sectors.insert((int)world[searching].goal.x*4000+(int)world[searching].goal.z);
            world[searching].pos=world[searching].goal;hunt.Execute(turn,10,defense,true);
        }
        Check(outsideHome,"Chaos exploration excludes the empty friendly base perimeter across successive search sectors");
        Check(sectors.size()>=12,"excluding the friendly base still searches a broad range of map sectors");
        world[searching].pos=world[homeSlot].pos;
        const Handle raider=Add(2,"CLASS_WINGMAN",ordinaryGoal.x+50,ordinaryGoal.z);
        hunt.Execute(250,10,defense,true);
        Check(world[searching].cmd==CMD_ATTACK && world[searching].who==raider,
            "the Chaos search exclusion does not prevent fighting a real enemy at the friendly base");
    }
    {
        Reset();hunt.Init();finiteWall=true;
        const Handle searching=Add(1,"CLASS_WINGMAN",0,0);
        hunt.Start(1,{searching},HuntTactics::CHAOS,0,10,defense,10);
        bool checked=true,reachedOtherSide=false;
        for(int turn=10;turn<=240;turn+=10) {
            checked=checked && world[searching].cmd==CMD_GO && HuntLeg(world[searching].pos,world[searching].goal);
            reachedOtherSide=reachedOtherSide || world[searching].goal.x>180;
            world[searching].pos=world[searching].goal;hunt.Execute(turn,10,defense,true);
        }
        Check(checked,"Chaos exploration checks each cliff-crossing leg instead of driving into the wall");
        Check(reachedOtherSide,"Chaos contour steering still reaches the field beyond a finite wall");
    }
    {
        Reset();hunt.Init();
        const Handle heavyTank=Add(1,"CLASS_ASSAULTTANK",0,0);
        const Handle foe=Add(2,"CLASS_WINGMAN",140,0);
        hunt.Start(1,{heavyTank},HuntTactics::GROUP,0,10,defense,10);
        world[heavyTank].cmd=CMD_GO;world[heavyTank].goal=Vector(60,0,40);
        MemberOf(hunt,heavyTank).lastCmd=CMD_GO;MemberOf(hunt,heavyTank).flankUntil=20;MemberOf(hunt,heavyTank).target=foe;
        hunt.Execute(5,10,defense,false);
        Check(world[heavyTank].cmd==CMD_GO && moveFireTarget[heavyTank]==foe && moveFireCount==1,
            "a heavy Hunt tank executing a CMD_GO flank/reposition fires on the move between ticks");
        const Handle ridgeFoe=Add(2,"CLASS_WINGMAN",150,20);cliffX=100;
        MemberOf(hunt,heavyTank).target=ridgeFoe;world[foe].alive=false;moveFireTarget[heavyTank]=0;
        hunt.Execute(6,10,defense,false);
        Check(moveFireTarget[heavyTank]==0,"a heavy Hunt unit does not shoot through a mountain ridge on CMD_GO");
        // T-1003: Walkers and Treaded also fire during CMD_FOLLOW/CMD_FORMATION/CMD_DEFEND up to 200 m.
        Reset();hunt.Init();
        const Handle walker=Add(1,"CLASS_WALKER",0,0);
        const Handle nearFoe=Add(2,"CLASS_ASSAULTTANK",190,0);
        hunt.Start(1,{walker},HuntTactics::GROUP,0,10,defense,10);
        for(int cmd : {CMD_FOLLOW, CMD_FORMATION, CMD_DEFEND}) {
            world[walker].cmd=cmd;moveFireTarget[walker]=0;
            hunt.HeavyMoveFire();
            Check(moveFireTarget[walker]==nearFoe,"a Hunt Walker fires during CMD_FOLLOW/FORMATION/DEFEND within 200 m");
        }
    }
    {
        Reset();hunt.Init();
        const Handle heavy=Add(1,"CLASS_ASSAULTTANK",0,0);
        Add(2,"CLASS_WINGMAN",120,0);Add(2,"CLASS_WINGMAN",120,0);
        hunt.Start(1,{heavy},HuntTactics::GROUP,0,10,defense,10);
        world[heavy].cmd=CMD_GO;world[heavy].goal=Vector(60,0,40);
        MemberOf(hunt,heavy).lastCmd=CMD_GO;MemberOf(hunt,heavy).target=0;
        moveFireTarget[heavy]=0;moveFireCount=0;
        hunt.HeavyMoveFire();
        Check(moveFireCount==0 && moveFireTarget[heavy]==0,
            "HeavyMoveFire defers coincident indistinguishable targets instead of choosing by scan order");
    }
    printf("%s: %d executed Hunt checks.\n",failures?"FAIL":"PASS",checks);
    return failures?1:0;
}
