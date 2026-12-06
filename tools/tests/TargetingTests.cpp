#include "WorldObjectIndex.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
#define private public
#include "UnitOrders.h"
#undef private
#include "ControllerFixtureInit.h"
#include "NativeOrderStream.h"
static bool IsNetworkOn() {return false;}
enum {Get_GOClass,Get_CFG};
struct Object {Vector pos;int team=0;bool alive=true,powered=true,visible=true,scout=false,objective=false;
    const char *cls="CLASS_WINGMAN";float range=150;int damp=2,scanner=3;
    Handle shotBy=0,target=0;float shotAt=0;};
static Object objects[16];static int locks,painted,checks,failures;static Handle userTarget;
static bool IsAround(Handle h) {return h>0&&h<16&&objects[h].team!=0&&objects[h].alive;}
static bool IsAlive2(Handle h) {return IsAround(h);}
static bool IsPowered(Handle h) {return objects[h].powered;}
static int GetTeamNum(Handle h) {return objects[h].team;}
static int GetCurHealth(Handle h) {return IsAround(h)?100:0;}
static Handle playerHandle=1;
static Handle GetPlayerHandle(int) {return playerHandle;}
static Handle GetUserTarget(int) {return userTarget;}
static void SetUserTarget(int,Handle h) {userTarget=h;++locks;}
static void GetPosition(Handle h,Vector &p) {p=objects[h].pos;}
static void GetLookFront(Handle,Vector &p) {p=Vector(1,0,0);}
static float gameTime=100;
static float GetTime() {return gameTime;}
static Handle GetWhoShotMe(Handle h) {return objects[h].shotBy;}
static float GetLastEnemyShot(Handle h) {return objects[h].shotAt;}
static bool IsTeamAllied(int a,int b) {return a==b||(a==2&&b==3)||(a==3&&b==2);}
static bool IsVisibleTo(Handle h,int) {return objects[h].visible;}
static void SetVisibleTo(Handle h,int,bool visible) {objects[h].visible=visible;++painted;}
static bool IsBuilding(Handle h) {return !strcmp(objects[h].cls,"CLASS_JAMMER");}
static bool IsCraftButNotPerson(Handle h) {return !IsBuilding(h);}
static Handle GetTarget(Handle h) {return objects[h].target;}
static Handle GetCurrentWho(Handle) {return 0;}
static bool IsObjectiveOn(Handle h,int) {return objects[h].objective;}
static unsigned objectiveTeams[16];
static void SetObjectiveOn(Handle h,int team) {objectiveTeams[h]|=1u<<team;objects[h].objective=true;}
static void SetObjectiveOff(Handle h,int team) {objectiveTeams[h]&=~(1u<<team);objects[h].objective=objectiveTeams[h]!=0;}
static bool IsScoutODF(const char *cfg) {return !strcmp(cfg,"scout");}
static bool GetObjInfo(Handle h,int field,char *out) {
    if(field==Get_GOClass) strcpy_s(out,64,objects[h].cls);
    else if(IsBuilding(h)) sprintf_s(out,64,"jam%d",h);
    else strcpy_s(out,64,objects[h].scout?"scout":"tank");return true;
}
static float playerRadar;
static bool GetODFStringInherited(const char *cfg,const char *section,const char *key,char *out,size_t size) {
    if(!strcmp(cfg,"tank")&&!strcmp(section,"CraftClass")&&!strcmp(key,"rangeScan")&&playerRadar>0) {sprintf_s(out,size,"%.1f",playerRadar);return true;}
    if(strncmp(cfg,"jam",3)||strcmp(section,"JammerTowerClass")) return false;
    const Object &jammer=objects[atoi(cfg+3)];
    if(!strcmp(key,"jammerRange")) sprintf_s(out,size,"%.1f",jammer.range);
    else if(!strcmp(key,"DampTeamFilter")) sprintf_s(out,size,"%d",jammer.damp);
    else if(!strcmp(key,"JamScannerTeamFilter")) sprintf_s(out,size,"%d",jammer.scanner);
    else return false;return true;
}
static bool GetAllGameObjectHandles(size_t &count,Handle *out) {
    count=0;for(int h=1;h<16;++h) if(IsAround(h)) {if(out) out[count]=h;++count;}return true;
}
static float DistanceSquared3(const Vector &a,const Vector &b) {return (a.x-b.x)*(a.x-b.x)+(a.y-b.y)*(a.y-b.y)+(a.z-b.z)*(a.z-b.z);}
static float DistanceXZ(const Vector &a,const Vector &b) {return sqrtf((a.x-b.x)*(a.x-b.x)+(a.z-b.z)*(a.z-b.z));}
static void VrvLog(const char *,...) {}
UnitDefense::UnitDefense() {InitDefenseFixture(*this);}
HealAll::HealAll() {memset(this,0,sizeof(*this));}
UnitOrders::UnitOrders() {InitOrdersFixture(*this);m_AutoTarget=1;m_AutoTargetTurn=-1000;for(int& turn:m_ScoutPaintTurn) turn=-1000;m_TurnCounter=100;}
UnitOrders::~UnitOrders() {}
#include "AutoTargetPick.h"
#include "targeting_impl.inc"
static void Check(bool pass,const char *label) {++checks;if(!pass) {++failures;fprintf(stderr,"FAIL: %s\n",label);} }
static void Reset(UnitOrders &u,bool jammer=true) {
    for(Object &object:objects) object=Object();u=UnitOrders();locks=painted=0;userTarget=0;gameTime=100;
    memset(objectiveTeams,0,sizeof(objectiveTeams));playerHandle=1;playerRadar=0;
    objects[1].team=1;objects[2].team=2;objects[2].pos=Vector(80,0,0);
    if(jammer) {objects[4].team=2;objects[4].cls="CLASS_JAMMER";objects[4].pos=Vector(200,0,0);}
}
int main() {
    UnitOrders u;Reset(u,false);u.UpdateAutoTarget(1,10);Check(userTarget==2&&locks==1,"unprotected visible enemy is targeted normally");
    Reset(u);for(int i=0;i<10;++i) {u.m_TurnCounter+=40;u.UpdateAutoTarget(1,10);}
    Check(locks==0,"target in an allied powered Jammer field is never repeatedly acquired");
    objects[5].team=2;objects[5].pos=Vector(-150,0,0);u.m_TurnCounter+=5;u.UpdateAutoTarget(1,10);
    Check(userTarget==5,"Auto Target chooses an unprotected alternative instead of flickering on the jammed enemy");
    Reset(u);objects[4].powered=false;u.UpdateAutoTarget(1,10);Check(userTarget==2,"unpowered Jammer does not suppress targeting");
    Reset(u);objects[4].alive=false;u.UpdateAutoTarget(1,10);Check(userTarget==2,"destroyed Jammer does not suppress targeting");
    Reset(u);objects[4].team=3;u.UpdateAutoTarget(1,10);Check(locks==0,"Jammer allied with the target's team protects that target too");
    Reset(u);objects[4].team=1;objects[4].range=400;u.UpdateAutoTarget(1,10);
    Check(userTarget==2,"observer's own default Jammer does not protect enemy targets or jam its owner's scanner");
    Reset(u);objects[4].range=100;u.UpdateAutoTarget(1,10);Check(userTarget==2,"target outside configured jammerRange remains eligible");
    Reset(u);objects[4].range=400;u.UpdateAutoTarget(1,10);Check(locks==0,"custom inherited Jammer range is honored");
    Reset(u);objects[4].team=3;objects[4].damp=1;u.UpdateAutoTarget(1,10);
    Check(userTarget==2,"same-team-only damping does not extend to an allied target");
    Reset(u);objects[4].pos=Vector(20,0,0);objects[4].range=40;u.UpdateAutoTarget(1,10);
    Check(locks==0,"enemy Jammer can suppress the observer scanner even when the target is outside the damping bubble");
    objects[4].scanner=1;u.m_TurnCounter+=5;u.UpdateAutoTarget(1,10);Check(userTarget==2,"scanner filter permits unjammed opposing observers");
    Reset(u);objects[4].range=0;u.UpdateAutoTarget(1,10);Check(userTarget==2,"zero Jammer range disables its effect");
    Reset(u,false);objects[2].visible=false;u.UpdateAutoTarget(1,10);Check(locks==0,"native radar visibility still gates automatic targeting");
    Reset(u,false);playerRadar=100;objects[2].pos=Vector(120,0,0);u.UpdateAutoTarget(1,10);Check(locks==0,"Auto Target never reaches past the pilot's own radar");
    Reset(u,false);playerRadar=100;objects[2].pos=Vector(80,0,0);u.UpdateAutoTarget(1,10);Check(userTarget==2,"an enemy inside the pilot's radar is still targeted");
    Reset(u,false);playerRadar=400;objects[2].pos=Vector(400,0,0);u.UpdateAutoTarget(1,10);Check(userTarget==2,"the full current craft radar range is reachable");
    Reset(u,false);playerRadar=400;objects[2].pos=Vector(401,0,0);u.UpdateAutoTarget(1,10);Check(locks==0,"targets outside the current radar remain excluded");
    // A lock the engine drops at once teaches the reach and bans that target a while.
    Reset(u,false);objects[2].pos=Vector(150,0,0);u.UpdateAutoTarget(1,10);
    Check(userTarget==2&&u.m_AutoTargetDist>149,"a visible enemy at 150 m is picked");
    userTarget=0;u.m_TurnCounter+=10;u.UpdateAutoTarget(1,10);
    Check(u.m_AutoTargetReach>0&&u.m_AutoTargetReach<150&&userTarget==0,"the engine's drop teaches a shorter reach and the dropped target is not taken again");
    objects[3].team=2;objects[3].pos=Vector(100,0,0);u.m_TurnCounter+=10;u.UpdateAutoTarget(1,10);
    Check(userTarget==3,"an enemy inside the learned reach is still picked");
    objects[7].team=1;playerHandle=7;playerRadar=400;objects[2].pos=Vector(350,0,0);
    objects[2].shotBy=7;objects[2].shotAt=99.5f;u.UpdateAutoTarget(1,10);
    Check(userTarget==2&&u.m_AutoTargetReach==0,"boarding another craft discards the old learned range and rejected-target ban");
    playerRadar=0;
    Reset(u);objects[2].pos=Vector(-100,0,0);u.UpdateAutoTarget(1,10);Check(userTarget==2,"target can be acquired after leaving the Jammer field");
    Reset(u);objects[3].team=1;objects[3].scout=true;u.UpdateScoutPaint(1,10);
    Check(painted==0&&locks==0,"scout painting does not force visibility through active Jammer fields");
    objects[4].powered=false;u.m_TurnCounter+=10;u.UpdateScoutPaint(1,10);
    Check(painted>0&&objects[2].objective,"scout painting resumes when Jammer loses power");
    Check(objectiveTeams[2]==(1u<<1),"scout objective belongs only to the observing team");
    objects[5].team=3;objects[5].scout=true;objects[5].pos=Vector(10,0,0);
    u.UpdateScoutPaint(3,10);
    Check((objectiveTeams[3]&(1u<<3))!=0,"another team's scouting executes on the same turn independently");
    const unsigned otherMarks=objectiveTeams[3];
    objects[3].alive=false;u.m_TurnCounter+=10;u.UpdateScoutPaint(1,10);
    Check(objectiveTeams[2]==0&&objectiveTeams[3]==otherMarks,"losing one team's scout clears only that team's owned marks");
    Reset(u,false);objects[3].team=1;objects[3].scout=true;
    objects[2].objective=true;objectiveTeams[2]=1u<<1;u.UpdateScoutPaint(1,10);
    objects[3].alive=false;u.m_TurnCounter+=10;u.UpdateScoutPaint(1,10);
    Check(objects[2].objective,"scouting never owns or clears pre-existing mission objectives");
    Reset(u,false);objects[3].team=1;objects[3].scout=true;u.UpdateScoutPaint(1,10);
    for(auto& object:objects) object.alive=false;
    u.m_TurnCounter+=10;u.UpdateScoutPaint(1,10);
    Check(u.m_ScoutPainted[1][0]==0,"an empty world retires stale scout ownership");
    // T-650: the one fighting most right now, combat units first.
    // 2 near and ahead, idle; 3 farther, hit a wingman (6) 1 s ago. (In
    // this fixture team 3 is the enemy's ally; the player has none.)
    Reset(u,false);objects[3].team=2;objects[3].pos=Vector(150,0,0);objects[6].team=1;objects[6].pos=Vector(140,0,10);
    objects[6].shotBy=3;objects[6].shotAt=99;u.UpdateAutoTarget(1,10);
    Check(userTarget==3,"an enemy hitting our side now beats a nearer idle one");
    Reset(u,false);objects[3].team=2;objects[3].pos=Vector(150,0,0);objects[6].team=1;objects[6].pos=Vector(140,0,10);
    objects[6].shotBy=3;objects[6].shotAt=90;u.UpdateAutoTarget(1,10);
    Check(userTarget==2,"a hit 10 s ago is no longer fighting now");
    // 3 hit a third team (4, everyone's enemy) out of reach: no fight with us.
    Reset(u,false);objects[3].team=2;objects[3].pos=Vector(150,0,0);objects[6].team=4;objects[6].pos=Vector(400,0,0);
    objects[6].shotBy=3;objects[6].shotAt=99;u.UpdateAutoTarget(1,10);
    Check(userTarget==2,"an enemy hitting another side is not fighting us");
    // The player's own attacker beats one hitting a wingman, both at work.
    Reset(u,false);objects[2].pos=Vector(60,0,0);objects[3].team=2;objects[3].pos=Vector(170,0,0);
    objects[6].team=1;objects[6].pos=Vector(50,0,5);objects[6].shotBy=2;objects[6].shotAt=99.5f;
    objects[1].shotBy=3;objects[1].shotAt=98.5f;u.UpdateAutoTarget(1,10);
    Check(userTarget==3,"the player's attacker comes first");
    objects[1].shotAt=90;userTarget=0;u.m_AutoTargetLast=0;u.m_TurnCounter+=40;u.UpdateAutoTarget(1,10);
    Check(userTarget==2,"an old hit on the player no longer counts, the wingman's attacker does");
    // More hits of ours outweigh one.
    Reset(u,false);objects[2].pos=Vector(60,0,0);objects[3].team=2;objects[3].pos=Vector(150,0,0);
    objects[6].team=1;objects[6].pos=Vector(50,0,5);objects[6].shotBy=2;objects[6].shotAt=99;
    objects[7].team=1;objects[7].pos=Vector(140,0,5);objects[7].shotBy=3;objects[7].shotAt=99;
    objects[8].team=1;objects[8].pos=Vector(140,0,-5);objects[8].shotBy=3;objects[8].shotAt=99;
    u.UpdateAutoTarget(1,10);Check(userTarget==3,"the enemy hitting two of ours beats the one hitting one");
    // Combat first: a near scavenger, an idle tank farther.
    Reset(u,false);objects[2].cls="CLASS_SCAVENGER";objects[2].pos=Vector(30,0,0);objects[3].team=2;objects[3].pos=Vector(-170,0,0);
    u.UpdateAutoTarget(1,10);Check(userTarget==3,"an idle combat unit behind beats a support craft ahead");
    objects[3].alive=false;userTarget=0;u.m_TurnCounter+=40;u.UpdateAutoTarget(1,10);
    Check(userTarget==2,"support craft are still picked when no combat unit is in reach");
    // Even a scavenger under our fire waits behind a combat unit.
    Reset(u,false);objects[2].cls="CLASS_SCAVENGER";objects[2].pos=Vector(30,0,0);objects[2].shotBy=1;objects[2].shotAt=99.5f;
    objects[3].team=2;objects[3].cls="CLASS_TURRETTANK";objects[3].pos=Vector(-170,0,0);u.UpdateAutoTarget(1,10);
    Check(userTarget==2,"the player's confirmed hit takes priority over an idle combat unit");
    Reset(u,false);objects[3].team=2;objects[3].pos=Vector(150,0,0);userTarget=2;
    u.UpdateAutoTarget(1,10);Check(userTarget==2&&locks==0,"a healthy existing lock is retained without a player hit");
    objects[3].shotBy=1;objects[3].shotAt=99.5f;u.m_TurnCounter+=5;u.UpdateAutoTarget(1,10);
    Check(userTarget==3&&locks==1,"a confirmed player hit switches an existing live lock");
    u.m_TurnCounter+=5;u.UpdateAutoTarget(1,10);Check(locks==1,"continued fire never reissues an unchanged target");
    objects[2].shotBy=1;objects[2].shotAt=99.8f;u.m_TurnCounter+=5;u.UpdateAutoTarget(1,10);
    Check(userTarget==2,"the newest confirmed player hit wins between two recently hit enemies");
    Reset(u,false);objects[3].team=2;objects[3].pos=Vector(150,0,0);userTarget=2;
    objects[3].shotBy=1;objects[3].shotAt=90;u.UpdateAutoTarget(1,10);
    Check(userTarget==2,"an expired player hit never steals a live lock");
    // A combat unit aiming at us or under fire is in the fight too.
    Reset(u,false);objects[2].pos=Vector(40,0,0);objects[3].team=2;objects[3].pos=Vector(-150,0,0);objects[3].target=1;
    u.UpdateAutoTarget(1,10);Check(userTarget==3,"a tank aiming at the player beats an idle one ahead");
    Reset(u,false);objects[2].pos=Vector(40,0,0);objects[3].team=2;objects[3].pos=Vector(-150,0,0);objects[3].target=5;objects[5].team=2;objects[5].pos=Vector(-400,0,0);
    u.UpdateAutoTarget(1,10);Check(userTarget==2,"aiming at its own side is not fighting us");
    Reset(u,false);objects[2].pos=Vector(40,0,0);objects[3].team=2;objects[3].pos=Vector(-150,0,0);objects[3].shotBy=6;objects[3].shotAt=99;
    objects[6].team=1;objects[6].pos=Vector(-160,0,0);u.UpdateAutoTarget(1,10);
    Check(userTarget==3,"a tank under a wingman's fire is in the fight");
    // A shot of time 0 means never, even in the first seconds of a mission.
    Reset(u,false);gameTime=2;objects[2].pos=Vector(40,0,0);objects[3].team=2;objects[3].pos=Vector(-150,0,0);
    objects[6].team=1;objects[6].pos=Vector(10,0,0);objects[6].shotBy=3;objects[6].shotAt=0;
    u.UpdateAutoTarget(1,10);Check(userTarget==2,"time 0 is no shot");
    // The pure ranking.
    {
        vrv::autotarget::Candidate a,b;a.combat=b.combat=true;a.distance=170;b.distance=20;b.facing=1;a.hitsDealt=1;
        Check(vrv::autotarget::Better(a,b)&&!vrv::autotarget::Better(b,a),"fighting combat unit outranks an idle one ahead");
        a.hitsDealt=9;Check(vrv::autotarget::Activity(a)==8,"hits count four at most");
        vrv::autotarget::Candidate s;s.distance=5;s.underFire=true;s.hitsDealt=4;
        Check(vrv::autotarget::Tier(s)==2&&vrv::autotarget::Better(b,s),"support stays behind combat whatever it does");
        Check(vrv::autotarget::Recent(97,100)&&!vrv::autotarget::Recent(95.9f,100)&&!vrv::autotarget::Recent(0,2)&&!vrv::autotarget::Recent(101,100),"recent means within 4 s before now");
    }
    printf("%s: %d production Jammer/Auto Target checks, %d failures.\n",failures?"FAIL":"PASS",checks,failures);return failures?1:0;
}
