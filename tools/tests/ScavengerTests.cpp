#include <cmath>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
#define private public
#include "UnitOrders.h"
#include "HostPolicy.h"
#undef private
#include "ControllerFixtureInit.h"
enum { CMD_NONE, CMD_GO, CMD_SCAVENGE, CMD_HUNT, CMD_DEFEND, CMD_FOLLOW, CMD_DEPLOY, CMD_UNDEPLOY, CMD_GET_REPAIR };
enum { Get_GOClass };
enum { DLL_TEAM_SLOT_RECYCLER };
struct Object { Vector pos,goal; int cmd,team; float health; bool deployed; };
static Object objects[50];
static bool danger,enemyBase,looseScrap,homeScrap;
static Handle recycler;
static int deployments,idleCalls,checks,failures;
static bool IsAround(Handle h) { return h>0 && h<50 && objects[h].team!=0; }
static int GetTeamNum(Handle h) { return objects[h].team; }
static bool IsHumanTeam(int team) { return team==1; }
static bool IsDeployed(Handle h) { return objects[h].deployed; }
static int GetCurrentCommand(Handle h) { return objects[h].cmd; }
static Vector GetCurrentCommandWhere(Handle h) { return objects[h].goal; }
static void GetPosition(Handle h,Vector &v) { v=objects[h].pos; }
static void GetObjInfo(Handle,int,char *out) { strcpy_s(out,64,"CLASS_SCAVENGER"); }
static Handle GetObjectByTeamSlot(int team,int) { return team==1?recycler:0; }
static float DistanceXZ(const Vector&a,const Vector&b) { return sqrtf((a.x-b.x)*(a.x-b.x)+(a.z-b.z)*(a.z-b.z)); }
static float DistanceTo(Handle a,Handle b) { return DistanceXZ(objects[a].pos,objects[b].pos); }
static float GetHealth(Handle h) { return objects[h].health; }
static bool EnemyPresentNear(int,const Vector&,float) { return danger; }
static Vector SafeGroundNear(float x,float z,float) { return Vector(x,0,z); }
static void Goto(Handle h,const Vector &v,int) { objects[h].cmd=CMD_GO; objects[h].goal=v; }
static void SetCommand(Handle h,int cmd,int) { objects[h].cmd=cmd; }
static void Stop(Handle h,int) { objects[h].cmd=CMD_DEFEND; }
static void Deploy(Handle h) { objects[h].cmd=CMD_DEPLOY; objects[h].deployed=true; ++deployments; }
static void VrvLog(const char*,...) {}
static Handle repairSpot;
Handle UnitDefense::RepairSpot(int,const Vector&,float,bool &depot,bool,bool) const { depot=false; return repairSpot; }
void UnitDefense::SendForRepair(Handle h,Handle spot,bool,bool) { objects[h].cmd=CMD_GO; objects[h].goal=objects[spot].pos; }
UnitDefense::UnitDefense() { InitDefenseFixture(*this); }
HealAll::HealAll() { memset(this,0,sizeof(*this)); }
UnitOrders::UnitOrders() { InitOrdersFixture(*this); ResetTail(); }
UnitOrders::~UnitOrders() {}
void UnitOrders::ScavIdle(int,int,bool) { ++idleCalls; }
bool UnitDefense::EnemyNear(int,const Vector&,float) const { return danger; }
bool UnitDefense::NearEnemyBase(int,const Vector&,float) const { return enemyBase; }
int UnitDefense::ScavsNearScrap(int,const Vector&,float,Handle) const { return looseScrap?3:0; }
// Loose scrap: a field far out (30) and, with homeScrap, one by the base (31).
Handle UnitDefense::PickScrapZone(int,Handle,const Vector&,int) const { return homeScrap?31:(looseScrap?30:0); }
bool UnitDefense::ScrapNear(const Vector &where,float range) const { return homeScrap && DistanceXZ(where,objects[31].pos)<range; }
#include "scavenger_impl.inc"
static void Check(bool good,const char *label) { ++checks; if(!good) { ++failures; fprintf(stderr,"FAIL: %s\n",label); } }
static void QueueWaypoint(UnitOrders &u,Handle h) {
    const int one=h; const vrv::satrts::Vec3 at{200,0,200};
    u.m_Waypoints.EnqueueGroup(&one,&at,1,1,vrv::satrts::WP_ATTACK,at,0,false);
}
// Three scavengers on Scavenge that found no scrap for a long while (out of
// scrap), a free pool 60 m out.
static void Reset(UnitOrders &u) {
    memset(objects,0,sizeof(objects)); danger=enemyBase=looseScrap=homeScrap=false; deployments=0; idleCalls=0; recycler=0;
    u=UnitOrders(); u.m_TurnCounter=1000; u.m_NumScavs=3; u.m_NumPools=1; u.m_Pool[0]=10;
    objects[10].team=1; objects[10].pos=Vector(60,0,0); objects[30].team=1; objects[30].pos=Vector(500,0,0);
    objects[31].team=1; objects[31].pos=Vector(-80,0,40);
    for(int i=0;i<3;++i) { u.m_Scav[i]=i+1; u.m_ScavPool[i]=-1; objects[i+1].team=1; objects[i+1].cmd=CMD_SCAVENGE; objects[i+1].health=1; objects[i+1].pos=Vector((float)i*2,0,0); }
}
static int Assigned(const UnitOrders &u) { int n=0; for(int i=0;i<3;++i) if(u.m_ScavPool[i]>=0) ++n; return n; }
int main() {
    UnitOrders u; Reset(u); u.ScavAutonomy(10);
    Check(Assigned(u)==1,"enabled autonomy sends one scavenger out of scrap to the free pool");
    int chosen=-1; for(int i=0;i<3;++i) if(u.m_ScavPool[i]>=0) chosen=i;
    Check(chosen>=0 && objects[u.m_Scav[chosen]].cmd==CMD_GO && objects[u.m_Scav[chosen]].goal.x==60,"chosen scavenger gets an actual pool approach order");
    if(chosen>=0) { objects[u.m_Scav[chosen]].pos=objects[10].pos; u.UpdateScav(chosen,10); }
    Check(deployments==1,"autonomous scavenger deploys after reaching the pool");
    if(chosen>=0) u.UpdateScav(chosen,10);
    u.m_TurnCounter+=30; u.ScavAutonomy(10);
    Check(Assigned(u)==0 && deployments==1,"deployed pool does not attract the remaining scavengers");
    // Scavenge is a job: scavengers collecting scrap (the player's order or
    // autonomy's) are never sent to a pool.
    Reset(u); for(int i=0;i<3;++i) u.m_Tail.scavMovedTurn[i]=u.m_TurnCounter-50; u.ScavAutonomy(10);
    Check(Assigned(u)==0,"scavengers collecting scrap on Scavenge are not sent to a pool");
    Check(objects[1].cmd==CMD_SCAVENGE && objects[2].cmd==CMD_SCAVENGE && objects[3].cmd==CMD_SCAVENGE,"and keep their Scavenge");
    Reset(u); for(int i=0;i<3;++i) u.m_Tail.scavMovedTurn[i]=u.m_TurnCounter-50; objects[2].cmd=CMD_NONE; u.ScavAutonomy(10);
    Check(Assigned(u)==1 && u.m_ScavPool[1]>=0,"a scavenger standing about takes the free pool");
    Reset(u); looseScrap=true; u.ScavAutonomy(10);
    Check(Assigned(u)==1,"crowded loose-scrap work does not starve a nearby free pool");
    bool poolGoal=Assigned(u)==1;
    for(int i=0;i<3;++i) if(u.m_ScavPool[i]>=0) poolGoal=poolGoal && objects[u.m_Scav[i]].goal.x==60;
    Check(poolGoal,"pool choice is not overwritten by scrap redistribution");
    // Loose scrap by the base and nobody on it: the free scavenger nearest the
    // base collects it before anyone takes a pool; with it there, the next
    // free one takes the pool.
    Reset(u); recycler=20; objects[20].team=1; homeScrap=true;
    for(int i=0;i<3;++i) objects[i+1].cmd=CMD_NONE;
    objects[1].pos=Vector(-300,0,0); objects[2].pos=Vector(30,0,0); objects[3].pos=Vector(200,0,0);
    u.ScavAutonomy(10);
    Check(objects[2].cmd==CMD_GO && DistanceXZ(objects[2].goal,objects[31].pos)<30 && u.m_ScavPool[1]<0,
        "the free scavenger nearest the base drives to the scrap by it");
    Check(Assigned(u)==0,"before any free scavenger takes a pool");
    u.m_TurnCounter+=30; u.ScavAutonomy(10);
    Check(Assigned(u)==1 && u.m_ScavPool[1]<0,"with one collecting by the base, the next free scavenger takes the pool");
    Reset(u); recycler=20; objects[20].team=1; homeScrap=true; for(int i=0;i<3;++i) objects[i+1].cmd=CMD_NONE;
    objects[1].cmd=CMD_SCAVENGE; objects[1].pos=Vector(-60,0,20); u.m_Tail.scavMovedTurn[0]=u.m_TurnCounter-50;
    u.ScavAutonomy(10);
    Check(objects[2].cmd==CMD_GO || objects[3].cmd==CMD_GO,"one already collecting by the base: nobody else is pulled off");
    Check(Assigned(u)==1,"and a free one takes the pool");
    Reset(u); objects[1].cmd=CMD_DEFEND; objects[2].cmd=CMD_GO; objects[3].cmd=CMD_FOLLOW; u.ScavAutonomy(10);
    Check(Assigned(u)==0 && objects[1].cmd==CMD_DEFEND && objects[2].cmd==CMD_GO && objects[3].cmd==CMD_FOLLOW,"manual Hold, Go To and Follow remain authoritative");
    // A Satellite waypoint is a manual task too: autonomy never reserves a
    // pool for it, and an automatic pool job is cancelled instead of driving
    // the craft on after its own goal.
    Reset(u); QueueWaypoint(u,1); u.ScavAutonomy(10);
    Check(u.m_ScavPool[0]<0,"a manual Satellite waypoint keeps autonomy from reserving that scavenger's pool");
    Check(objects[1].cmd==CMD_SCAVENGE,"and the manual waypoint keeps its native command");
    Reset(u); objects[1].cmd=CMD_HUNT; QueueWaypoint(u,1); u.AssignPools();
    Check(u.m_ScavPool[0]<0 && objects[1].cmd==CMD_HUNT,"a manual Satellite waypoint keeps a native Find Pool from claiming the scavenger");
    Reset(u); u.m_ScavPool[0]=0; u.m_Tail.scavAuto[0]=SCAV_POOL; u.m_ScavStarted[0]=u.m_TurnCounter; objects[1].cmd=CMD_GO; QueueWaypoint(u,1);
    u.UpdateScav(0,10);
    Check(u.m_ScavPool[0]<0,"a manual Satellite waypoint cancels an automatic pool job");
    Check(objects[1].cmd==CMD_GO,"without touching the waypoint's native command");
    Reset(u); u.m_Tail.scavAuto[0]=SCAV_REPAIR; u.m_Tail.scavResumePool[0]=0; u.m_Tail.scavRepairSpot[0]=20; objects[20].team=1; objects[1].cmd=CMD_GO; QueueWaypoint(u,1);
    u.UpdateScav(0,10);
    Check(u.m_Tail.scavAuto[0]==SCAV_NONE && u.m_Tail.scavResumePool[0]<0,"a manual Satellite waypoint abandons an automatic repair trip");
    Check(objects[1].cmd==CMD_GO,"cancelling the old repair trip preserves the manual waypoint command");
    u.m_Waypoints.RemoveUnit(1);
    Check(!u.ScavRepair(0,10) && u.m_ScavPool[0]<0 && objects[1].cmd==CMD_GO,
        "after the manual queue ends, the old repair trip cannot resume its pool job");
    // The same rule for a low-health repair trip: it must not start, and one
    // already under way is dropped rather than continuing as a Go To.
    Reset(u); u.m_Tail.settings.RepairPercent=50; objects[1].health=.2f; objects[1].cmd=CMD_SCAVENGE; repairSpot=20; objects[20].team=1; QueueWaypoint(u,1);
    Check(!u.ScavRepair(0,10),"a manual Satellite waypoint blocks an automatic repair trip");
    Check(u.m_Tail.scavAuto[0]==SCAV_NONE && objects[1].cmd==CMD_SCAVENGE,"and keeps the manual command");
    Reset(u); objects[1].health=.2f; u.m_Tail.scavAuto[0]=SCAV_REPAIR; u.m_Tail.scavRepairSpot[0]=20; objects[20].team=1; objects[1].cmd=CMD_GO; QueueWaypoint(u,1);
    Check(!u.ScavRepair(0,10) && u.m_Tail.scavAuto[0]==SCAV_NONE,"a manual Satellite waypoint ends an automatic repair trip");
    Reset(u); recycler=20; objects[20].team=1; homeScrap=true; objects[1].cmd=CMD_DEFEND; objects[2].cmd=CMD_GO; objects[3].cmd=CMD_FOLLOW;
    u.ScavAutonomy(10);
    Check(objects[1].cmd==CMD_DEFEND && objects[2].cmd==CMD_GO && objects[3].cmd==CMD_FOLLOW,"scrap by the base never overrides Hold, Go To or Follow");
    Reset(u); u.m_Tail.settings.ScavAuto=0; u.ScavAutonomy(10); Check(Assigned(u)==0,"disabled autonomy does not reserve a pool");
    Reset(u); u.m_NumExtractors=1; u.m_Extractor[0]=20; objects[20].team=1; objects[20].pos=objects[10].pos;
    u.ScavAutonomy(10); Check(Assigned(u)==0,"occupied pool remains excluded");
    Reset(u); danger=true; u.ScavAutonomy(10); Check(Assigned(u)==0,"defended pool remains excluded");
    Reset(u); enemyBase=true; u.ScavAutonomy(10); Check(Assigned(u)==0,"enemy base pool remains excluded");
    Reset(u); for(int h=1;h<=3;++h) objects[h].health=.49f; u.ScavAutonomy(10); Check(Assigned(u)==0,"damaged scavengers are not sent to deploy");
    Reset(u); u.m_Tail.poolRetry[0]=5000; u.ScavAutonomy(10); Check(Assigned(u)==0,"unreachable pool cooldown is respected");
    Reset(u); u.m_NumPools=2; u.m_Pool[1]=11; objects[11].team=1; objects[11].pos=Vector(90,0,0);
    u.ScavAutonomy(10); Check(Assigned(u)==1,"one deployment is selected per team per pass");
    u.m_TurnCounter+=30; u.ScavAutonomy(10);
    Check(Assigned(u)==2,"next pass reserves a different free pool");
    Check(u.m_ScavPool[0]!=u.m_ScavPool[1],"two automatic deployments never reserve the same pool");
    for(bool reversed : {false,true}) {
        Reset(u); u.m_NumPools=2; u.m_Pool[0]=10; u.m_Pool[1]=11;
        objects[10].pos=Vector(60,0,0); objects[11].team=1; objects[11].pos=Vector(-60,0,0);
        if(reversed) std::swap(u.m_Pool[0],u.m_Pool[1]);
        const int p=u.FindPool(1);
        Check(p>=0 && u.m_Pool[p]==11,"equidistant Find Pool chooses synchronized place across reversed pool registration");

        Reset(u); objects[10].pos=Vector(0,0,100); looseScrap=true;
        objects[1].pos=Vector(-20,0,0); objects[2].pos=Vector(20,0,0); objects[3].pos=Vector(1000,0,0);
        if(reversed) std::reverse(u.m_Scav,u.m_Scav+u.m_NumScavs);
        for(int s=0;s<u.m_NumScavs;++s) u.m_Tail.scavMovedX[s]=objects[u.m_Scav[s]].pos.x;
        u.ScavAutonomy(10);
        int selected=0; for(int s=0;s<u.m_NumScavs;++s) if(u.m_ScavPool[s]>=0) selected=u.m_Scav[s];
        Check(selected==1,"equal pool scores choose the same scavenger after registration reversal");
        Check(objects[2].cmd==CMD_GO && objects[2].goal.x==500,
            "a candidate replaced by the final pool winner still receives its independent scrap order");

        Reset(u); recycler=20; objects[20].team=1; homeScrap=true; u.m_NumPools=0;
        objects[1].pos=Vector(-30,0,0); objects[2].pos=Vector(30,0,0); objects[3].pos=Vector(1000,0,0);
        for(int h=1;h<=3;++h) objects[h].cmd=CMD_NONE;
        if(reversed) std::reverse(u.m_Scav,u.m_Scav+u.m_NumScavs);
        u.ScavAutonomy(10);
        Check(objects[1].cmd==CMD_SCAVENGE && objects[2].cmd==CMD_NONE,
            "equal-distance base scrap keeper is the same craft after registration reversal");

        Reset(u); u.m_NumScavs=2; objects[10].pos=Vector(0,0,100);
        objects[1].pos=Vector(-20,0,0); objects[2].pos=Vector(20,0,0);
        objects[1].cmd=objects[2].cmd=CMD_HUNT;
        if(reversed) std::reverse(u.m_Scav,u.m_Scav+u.m_NumScavs);
        u.AssignPools();
        Check(objects[1].cmd==CMD_GO && objects[1].goal.z==100 && objects[2].cmd==CMD_SCAVENGE,
            "native Find Pool batch chooses the same closest pair before assigning the remaining jobs");
    }
    Reset(u); u.m_NumScavs=2; objects[2].pos=objects[1].pos; u.ScavAutonomy(10);
    Check(Assigned(u)==0,"indistinguishable scavengers defer a pool reservation rather than choosing a local winner");
    objects[2].pos.x=1; u.m_TurnCounter+=30; u.ScavAutonomy(10);
    Check(Assigned(u)==1,"a deferred reservation resumes when the scavengers separate");
    Reset(u); u.m_NumPools=2; u.m_Pool[1]=11; objects[11].team=1; objects[11].pos=objects[10].pos;
    Check(u.FindPool(1)==-1,"coincident pool identities defer instead of reserving a peer-local identity");
    Reset(u); u.m_NumScavs=2; objects[2].pos=objects[1].pos;
    objects[1].cmd=objects[2].cmd=CMD_HUNT; u.AssignPools();
    Check(Assigned(u)==0 && objects[1].cmd==CMD_HUNT && objects[2].cmd==CMD_HUNT,
        "ambiguous native Find Pool requests remain pending without a partial assignment");
    Reset(u); u.m_NumScavs=2; u.m_NumPools=0; recycler=20; objects[20].team=1; homeScrap=true;
    objects[2].pos=objects[1].pos; objects[1].cmd=objects[2].cmd=CMD_NONE; u.ScavAutonomy(10);
    Check(objects[1].cmd==CMD_NONE && objects[2].cmd==CMD_NONE,"coincident base keepers do not acquire different jobs from a local array order");
    // Starting scavengers on large maps (e.g. stiswar: closest pools 390-640 m from
    // spawn) must still deploy on free safe pools instead of falling back to Scavenge.
    Reset(u); u.m_NumPools=3; u.m_Pool[0]=10; u.m_Pool[1]=11; u.m_Pool[2]=12;
    objects[10].team=1; objects[10].pos=Vector(-144,0,-176);
    objects[11].team=1; objects[11].pos=Vector(-368,0,-528);
    objects[12].team=1; objects[12].pos=Vector(592,0,-208);
    for(int i=0;i<3;++i) {
        objects[i+1].cmd=CMD_NONE; objects[i+1].pos=Vector(32.0f+i*15.0f,0,-525.0f);
        u.m_Tail.scavIdleSince[i]=u.m_TurnCounter-100;
    }
    u.ScavAutonomy(10);
    Check(Assigned(u)==1 && idleCalls==0,"opening scavengers take free pools beyond 350 m without dumping siblings to ScavIdle");
    u.m_TurnCounter+=30; u.ScavAutonomy(10);
    Check(Assigned(u)==2 && idleCalls==0,"second pass takes the second opening pool beyond 350 m");
    u.m_TurnCounter+=30; u.ScavAutonomy(10);
    Check(Assigned(u)==3 && idleCalls==0,"third pass takes the third opening pool beyond 350 m");
    // Once all free pools are taken, an extra standing scavenger falls back to ScavIdle.
    u.m_NumScavs=4; u.m_Scav[3]=4; u.m_ScavPool[3]=-1;
    objects[4].team=1; objects[4].cmd=CMD_NONE; objects[4].health=1; objects[4].pos=Vector(32,0,-540);
    u.m_Tail.scavIdleSince[3]=u.m_TurnCounter-100;
    u.m_TurnCounter+=30; u.ScavAutonomy(10);
    Check(Assigned(u)==3 && idleCalls==1,"leftover idle scavenger enters ScavIdle once no free pool remains");
    // Long pool drive (100 s < kGIVE_UP_SECONDS) must not abort before reaching the pool.
    u.m_TurnCounter+=1000;
    u.UpdateScav(0,10);
    Check(u.m_ScavPool[0]>=0,"long autonomous pool approach stays active past 90 s");
    printf("%s: %d executed scavenger selection/deployment checks, %d failures.\n",failures?"FAIL":"PASS",checks,failures);
    return failures?1:0;
}
