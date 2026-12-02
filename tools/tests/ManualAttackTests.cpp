#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>
#define private public
#include "UnitOrders.h"
#undef private
#include "ControllerFixtureInit.h"
#include "HostPolicy.h"

enum {CMD_NONE=0,CMD_STOP=2,CMD_GO=3,CMD_ATTACK=4,CMD_FOLLOW=5,CMD_FORMATION=6,CMD_DEFEND=17,CMD_HUNT=9,CMD_GET_REPAIR=12,CMD_GET_RELOAD=13};
enum {Get_GOClass};
struct Object {int command=CMD_NONE;Handle who=0;bool alive=true;Vector pos;Vector goal;float health=1,ammo=1;};
static std::map<Handle,Object> objects;
static int checks=0,gotos=0,attacks=0,unblocks=0;
static bool blocked=true;
static Handle fixtureBase=0,fixtureService=0;
static void Check(bool ok,const char* why){++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
static int GetTeamNum(Handle h){return h==1 || h==fixtureBase || h==fixtureService?1:6;}
static bool IsTeamAllied(int a,int b){return a==b;}
static int GetCurrentCommand(Handle h){return objects.at(h).command;}
static Handle GetCurrentWho(Handle h){return objects.at(h).who;}
static bool IsAround(Handle h){return objects.count(h) && objects.at(h).alive;}
static bool IsAlive2(Handle h){return IsAround(h);}
static float GetHealth(Handle h){return objects.at(h).health;}
static float GetMaxAmmo(Handle){return 100;}
static float GetAmmo(Handle h){return objects.at(h).ammo;}
static void GetPosition(Handle h,Vector& p){p=objects.at(h).pos;}
static float DistanceTo(Handle,Handle){return 100;}
static float DistanceXZ(const Vector& a,const Vector& b){return std::hypot(a.x-b.x,a.z-b.z);}
static float TerrainFindFloor(float,float){return 0;}
static Vector SafeGroundNear(float x,float z,float){return Vector(x,0,z);}
static Handle GetObjectByTeamSlot(int,int){return fixtureBase;}
enum {DLL_TEAM_SLOT_RECYCLER,DLL_TEAM_SLOT_FACTORY};
static void Attack(Handle h,Handle target,int){++attacks;objects.at(h).command=CMD_ATTACK;objects.at(h).who=target;}
static void Goto(Handle h,const Vector& p,int){++gotos;objects.at(h).command=CMD_GO;objects.at(h).who=0;objects.at(h).goal=p;}
static void Goto(Handle h,Handle target,int priority){Goto(h,objects.at(target).pos,priority);}
static void Follow(Handle h,Handle target,int){objects.at(h).command=CMD_FOLLOW;objects.at(h).who=target;}
static void Defend2(Handle h,Handle target,int){objects.at(h).command=CMD_DEFEND;objects.at(h).who=target;}
static void Defend(Handle h,int priority){Defend2(h,0,priority);}
static void Stop(Handle h,int){objects.at(h).command=CMD_NONE;}
static void SetCommand(Handle h,int command,int){objects.at(h).command=command;}
static void SetCommand(Handle h,int command,int priority,Handle target,const Vector& where){
    SetCommand(h,command,priority);
    objects.at(h).who=target;
    objects.at(h).goal=where;
}
static Vector GetCurrentCommandWhere(Handle h){return objects.at(h).goal;}
static Handle GetTarget(Handle h){return GetCurrentWho(h);}
static void VrvLog(const char*,...){}
UnitDefense::UnitDefense(){InitDefenseFixture(*this);}
HealAll::HealAll(){memset(this,0,sizeof(*this));}
UnitOrders::UnitOrders(){InitOrdersFixture(*this);m_ReactiveGoto=true;m_NumFighters=1;m_Fighter[0]=1;m_Tail.settings.RepairPercent=25;}
UnitOrders::~UnitOrders(){}
static bool IsHumanTeam(int team){return team==1;}
static bool IsTurretCraft(Handle){return false;}
bool UnitOrders::HuntNearest(int){return false;}
bool UnitOrders::HuntStands(int,int){return false;}
bool UnitOrders::HuntLookAround(int,Handle){return false;}
bool UnitDefense::HasJob(Handle)const{return false;}
Handle UnitDefense::RepairSpot(int,const Vector&,float,bool& depot,bool,bool)const{depot=true;return fixtureService;}
void UnitDefense::SendForRepair(Handle h,Handle target,bool,bool){objects.at(h).command=CMD_GET_REPAIR;objects.at(h).who=target;}
bool UnitDefense::UnblockLineOfFire(Handle,Handle,Vector& p)const{++unblocks;p=Vector(24,0,0);return blocked;}
Handle HealAll::FieldMedic(Handle)const{return 0;}
#include <ManualAttackImpl.inc>

int main(){
    objects.emplace(1,Object{CMD_ATTACK,2,true,Vector(0,0,0),{}});
    objects.emplace(2,Object{CMD_NONE,0,true,Vector(100,0,0),{}});
    objects.emplace(3,Object{CMD_NONE,0,true,Vector(110,0,0),{}});
    UnitOrders order;
    for(int tps:{10,20,30,60}){
        order.m_TurnCounter=10*tps;order.m_HuntDriven[0]=0;order.m_HuntTarget[0]=0;order.m_HuntFlankUntil[0]=0;
        objects[1].command=CMD_ATTACK;objects[1].who=2;gotos=attacks=unblocks=0;
        for(int second=0;second<12;++second){order.m_TurnCounter+=tps;order.UpdateHunter(0,tps);}
        Check(!gotos && !unblocks && objects[1].command==CMD_ATTACK && objects[1].who==2,
              "direct player Attack on a tower survives a permanently rejected coarse firing lane");
        // Old Hunt state must not grant ownership of a newly ordered target.
        order.m_HuntDriven[0]=1;order.m_HuntTarget[0]=3;
        order.UpdateHunter(0,tps);
        Check(!gotos && objects[1].command==CMD_ATTACK && objects[1].who==2,"stale Hunt target cannot authorize a flank of a new manual target");
        order.m_HuntDriven[0]=1;order.m_HuntTarget[0]=2;
        order.UpdateHunter(0,tps);
        Check(gotos==1 && unblocks==1 && order.m_HuntFlankUntil[0]>order.m_TurnCounter,"an owned autonomous Hunt still clears blocked lines");
        order.m_TurnCounter=order.m_HuntFlankUntil[0];order.UpdateHunter(0,tps);
        Check(objects[1].command==CMD_ATTACK && objects[1].who==2 && attacks==1,"owned flank returns to the same Hunt target");
        order.m_HuntFlankUntil[0]=order.m_TurnCounter+2*tps;order.m_HuntDriven[0]=1;order.m_HuntTarget[0]=2;
        objects[1].command=CMD_ATTACK;objects[1].who=3;
        order.UpdateHunter(0,tps);
        Check(objects[1].command==CMD_ATTACK && objects[1].who==3 && !order.m_HuntFlankUntil[0] && !order.m_HuntTarget[0],
              "new explicit Attack cancels an old pending flank before it can restore another target");
        order.m_HuntFlankUntil[0]=order.m_TurnCounter+2*tps;order.m_HuntDriven[0]=1;order.m_HuntTarget[0]=2;
        objects[1].command=CMD_DEFEND;objects[1].who=0;
        order.UpdateHunter(0,tps);
        Check(objects[1].command==CMD_DEFEND && !order.m_HuntFlankUntil[0] && attacks==1,
              "explicit Hold cancels a pending flank without restoring its attack");
    }
    auto& fighter=objects.at(1);
    fixtureBase=3;
    Follow(1,2,1);
    fighter.health=0.26f;
    Check(!order.UpdateFighterResupply(0,20) && fighter.command==CMD_FOLLOW,"healthy fighter follows");
    fighter.health=0.25f;
    Check(order.UpdateFighterResupply(0,20) && fighter.command==CMD_GO && fighter.goal.x==110,
          "critical hull on Follow returns to base even before service is available");
    order.m_TurnCounter=order.m_HuntRepairRetry[0];
    objects.emplace(4,Object{CMD_NONE,0,true,Vector(111,0,0),{}});
    fixtureService=4;
    Check(order.UpdateFighterResupply(0,20) && fighter.command==CMD_GET_REPAIR && fighter.who==4,
          "the waiting fighter takes the new service");
    fighter.health=0.9f;
    Check(order.UpdateFighterResupply(0,20) && fighter.command==CMD_FOLLOW && fighter.who==2,
          "Follow resumes after hull repair");
    Goto(1,Vector(33,0,76),1);
    fighter.ammo=0.08f;
    Check(order.UpdateFighterResupply(0,20) && fighter.command==CMD_GET_REPAIR,"critical ammo interrupts Go To");
    fighter.ammo=0.85f;
    Check(order.UpdateFighterResupply(0,20) && fighter.command==CMD_GO && fighter.goal.x==33 && fighter.goal.z==76,
          "Go To resumes only after reload");
    Attack(1,2,1);
    fighter.health=0.1f;
    Check(order.UpdateFighterResupply(0,20) && fighter.command==CMD_GET_REPAIR,"critical hull interrupts Attack");
    Attack(1,3,1);
    Check(order.UpdateFighterResupply(0,20) && fighter.command==CMD_GET_REPAIR,"a forced new Attack waits for repair");
    fighter.health=1;
    Check(order.UpdateFighterResupply(0,20) && fighter.command==CMD_ATTACK && fighter.who==3,"newest Attack resumes");
    SetCommand(1,CMD_FORMATION,1,2,Vector(20,0,40));
    fighter.health=0.15f;
    fighter.ammo=0.05f;
    Check(order.UpdateFighterResupply(0,20) && fighter.command==CMD_GET_REPAIR,"critical hull and ammo interrupt Formation");
    fighter.health=1;
    Check(order.UpdateFighterResupply(0,20) && fighter.command==CMD_GET_REPAIR,"Formation still waits for ammo after hull repair");
    fighter.ammo=1;
    Check(order.UpdateFighterResupply(0,20) && fighter.command==CMD_FORMATION && fighter.who==2 &&
          fighter.goal.x==20 && fighter.goal.z==40,"Formation resumes with the same target and position");
    SetCommand(1,CMD_HUNT,1);
    fighter.health=0.1f;
    Check(order.UpdateFighterResupply(0,20) && fighter.command==CMD_GET_REPAIR,"critical hull interrupts newly issued Hunt");
    fighter.health=1;
    Check(order.UpdateFighterResupply(0,20) && fighter.command==CMD_HUNT,"newly issued Hunt resumes without a saved Hunt marker");
    printf("PASS: %d production manual Attack and critical resupply checks\n",checks);
}
