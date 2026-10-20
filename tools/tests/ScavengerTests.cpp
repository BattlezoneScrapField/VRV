#include <cmath>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <vector>
#define private public
#include "UnitOrders.h"
#undef private
#include "ControllerFixtureInit.h"
enum { CMD_NONE, CMD_GO, CMD_SCAVENGE, CMD_HUNT, CMD_DEFEND, CMD_FOLLOW, CMD_DEPLOY, CMD_UNDEPLOY };
enum { Get_GOClass };
struct Object { Vector pos,goal; int cmd,team; float health; bool deployed; };
static Object objects[50];
static bool danger,enemyBase,looseScrap;
static int deployments,checks,failures;
static bool IsAround(Handle h) { return h>0 && h<50 && objects[h].team!=0; }
static int GetTeamNum(Handle h) { return objects[h].team; }
static bool IsHumanTeam(int team) { return team==1; }
static bool IsDeployed(Handle h) { return objects[h].deployed; }
static int GetCurrentCommand(Handle h) { return objects[h].cmd; }
static void GetPosition(Handle h,Vector &v) { v=objects[h].pos; }
static void GetObjInfo(Handle,int,char *out) { strcpy_s(out,64,"CLASS_SCAVENGER"); }
static float DistanceXZ(const Vector&a,const Vector&b) { return sqrtf((a.x-b.x)*(a.x-b.x)+(a.z-b.z)*(a.z-b.z)); }
static float DistanceTo(Handle a,Handle b) { return DistanceXZ(objects[a].pos,objects[b].pos); }
static float GetHealth(Handle h) { return objects[h].health; }
static Handle EnemyNear(int,const Vector&,float,Handle,bool) { return danger?40:0; }
static Vector SafeGroundNear(float x,float z,float) { return Vector(x,0,z); }
static void Goto(Handle h,const Vector &v,int) { objects[h].cmd=CMD_GO; objects[h].goal=v; }
static void SetCommand(Handle h,int cmd,int) { objects[h].cmd=cmd; }
static void Deploy(Handle h) { objects[h].cmd=CMD_DEPLOY; objects[h].deployed=true; ++deployments; }
static void VrvLog(const char*,...) {}
UnitDefense::UnitDefense() { InitDefenseFixture(*this); }
HealAll::HealAll() { memset(this,0,sizeof(*this)); }
UnitOrders::UnitOrders() { InitOrdersFixture(*this); ResetTail(); }
UnitOrders::~UnitOrders() {}
bool UnitOrders::ScavRepair(int,int) { return false; }
void UnitOrders::ScavIdle(int,int,bool) {}
bool UnitDefense::EnemyNear(int,const Vector&,float) const { return danger; }
bool UnitDefense::NearEnemyBase(int,const Vector&,float) const { return enemyBase; }
int UnitDefense::ScavsNearScrap(int,const Vector&,float,Handle) const { return looseScrap?3:0; }
Handle UnitDefense::PickScrapZone(int,Handle,const Vector&,int) const { return looseScrap?30:0; }
#include "scavenger_impl.inc"
static void Check(bool good,const char *label) { ++checks; if(!good) { ++failures; fprintf(stderr,"FAIL: %s\n",label); } }
static void Reset(UnitOrders &u) {
    memset(objects,0,sizeof(objects)); danger=enemyBase=looseScrap=false; deployments=0;
    u=UnitOrders(); u.m_TurnCounter=100; u.m_NumScavs=3; u.m_NumPools=1; u.m_Pool[0]=10;
    objects[10].team=1; objects[10].pos=Vector(60,0,0); objects[30].team=1; objects[30].pos=Vector(500,0,0);
    for(int i=0;i<3;++i) { u.m_Scav[i]=i+1; u.m_ScavPool[i]=-1; objects[i+1].team=1; objects[i+1].cmd=CMD_SCAVENGE; objects[i+1].health=1; }
}
static int Assigned(const UnitOrders &u) { int n=0; for(int i=0;i<3;++i) if(u.m_ScavPool[i]>=0) ++n; return n; }
int main() {
    UnitOrders u; Reset(u); u.ScavAutonomy(10);
    Check(Assigned(u)==1,"enabled autonomy sends one scavenging unit to the free pool");
    int chosen=-1; for(int i=0;i<3;++i) if(u.m_ScavPool[i]>=0) chosen=i;
    Check(chosen>=0 && objects[u.m_Scav[chosen]].cmd==CMD_GO && objects[u.m_Scav[chosen]].goal.x==60,"chosen scavenger gets an actual pool approach order");
    if(chosen>=0) { objects[u.m_Scav[chosen]].pos=objects[10].pos; u.UpdateScav(chosen,10); }
    Check(deployments==1,"autonomous scavenger deploys after reaching the pool");
    if(chosen>=0) u.UpdateScav(chosen,10);
    u.m_TurnCounter+=30; u.ScavAutonomy(10);
    Check(Assigned(u)==0 && deployments==1,"deployed pool does not attract the remaining scavengers");
    Reset(u); looseScrap=true; u.ScavAutonomy(10);
    Check(Assigned(u)==1,"crowded loose-scrap work does not starve a nearby free pool");
    bool poolGoal=Assigned(u)==1;
    for(int i=0;i<3;++i) if(u.m_ScavPool[i]>=0) poolGoal=poolGoal && objects[u.m_Scav[i]].goal.x==60;
    Check(poolGoal,"pool choice is not overwritten by scrap redistribution");
    Reset(u); objects[1].cmd=CMD_DEFEND; objects[2].cmd=CMD_GO; objects[3].cmd=CMD_FOLLOW; u.ScavAutonomy(10);
    Check(Assigned(u)==0 && objects[1].cmd==CMD_DEFEND && objects[2].cmd==CMD_GO && objects[3].cmd==CMD_FOLLOW,"manual Hold, Go To and Follow remain authoritative");
    Reset(u); u.m_Tail.settings.ScavAuto=0; u.ScavAutonomy(10); Check(Assigned(u)==0,"disabled autonomy does not reserve a pool");
    Reset(u); u.m_NumExtractors=1; u.m_Extractor[0]=20; objects[20].team=1; objects[20].pos=objects[10].pos;
    u.ScavAutonomy(10); Check(Assigned(u)==0,"occupied pool remains excluded");
    Reset(u); danger=true; u.ScavAutonomy(10); Check(Assigned(u)==0,"defended pool remains excluded");
    Reset(u); enemyBase=true; u.ScavAutonomy(10); Check(Assigned(u)==0,"enemy base pool remains excluded");
    Reset(u); for(int h=1;h<=3;++h) objects[h].health=.49f; u.ScavAutonomy(10); Check(Assigned(u)==0,"damaged scavengers are not sent to deploy");
    Reset(u); u.m_Tail.poolRetry[0]=500; u.ScavAutonomy(10); Check(Assigned(u)==0,"unreachable pool cooldown is respected");
    Reset(u); u.m_NumPools=2; u.m_Pool[1]=11; objects[11].team=1; objects[11].pos=Vector(90,0,0);
    u.ScavAutonomy(10); Check(Assigned(u)==1,"one deployment is selected per team per pass");
    u.m_TurnCounter+=30; u.ScavAutonomy(10);
    Check(Assigned(u)==2,"next pass reserves a different free pool");
    Check(u.m_ScavPool[0]!=u.m_ScavPool[1],"two automatic deployments never reserve the same pool");
    printf("%s: %d executed scavenger selection/deployment checks, %d failures.\n",failures?"FAIL":"PASS",checks,failures);
    return failures?1:0;
}
