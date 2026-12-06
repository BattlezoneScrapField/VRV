#define NOMINMAX
#include <Windows.h>
#include "SatelliteRts.h"
#include "SatelliteRtsHost.h"
#include "OrderFormation.h"
#include "HostPolicy.h"
#include "CommandMarker.h"
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <set>
#include <string>
#include <vector>
using namespace vrv::satrts;
using Handle=int;
constexpr int MAX_TEAMS=16,kPLAYER_PRIORITY=0;
enum {CMD_NONE=0,CMD_STOP=2,CMD_GO=3,CMD_ATTACK=4,CMD_FOLLOW=5,CMD_UNDEPLOY=9,CMD_DEPLOY=10,CMD_DEFEND=17,CMD_SCAVENGE=20,CMD_SERVICE=29};
enum ObjectInfoType {Get_GOClass,Get_CFG};
struct Vector {float x=0,y=0,z=0;Vector()=default;Vector(float a,float b,float c):x(a),y(b),z(c){}};
struct Unit {int team=1,cmd=CMD_NONE,who=0;Vector pos;bool alive=true,player=false,visible=true;std::string cls="CLASS_WINGMAN";float lastShot=0;int shooter=0;};
struct Call {int unit,cmd,who;Vector where;};
std::map<int,Unit> units;
std::vector<Call> calls;
int checks=0,world=0,enemyReads=0;bool network=false;
// The order publisher paces its per-frame visual refresh with Trace::Now();
// advance a fake monotonic clock so the fixture exercises both the due and
// the throttled branches of the pacer.
namespace vrv { namespace motion { class Trace { public:
    static std::uint64_t Now() { static std::uint64_t t=0; return t+=50000; }
}; enum class Phase { OverlayPublish }; class Scope { public: Scope(Phase,int,int){} }; }}
bool IsNetworkOn(){return network;}int GetCurWorld(){return world;}int GetLocalPlayerTeamNumber(){return 1;}
bool IsAround(int h){return units.count(h)!=0;}bool IsAlive2(int h){return IsAround(h)&&units.at(h).alive;}
bool IsPlayer(int h){return IsAround(h)&&units.at(h).player;}
bool IsCraftButNotPerson(int h){return IsAround(h)&&units.at(h).cls!="CLASS_BUILDING"&&units.at(h).cls!="CLASS_SPAWNBUOY";}
bool IsCraftOrPerson(int h){return IsCraftButNotPerson(h);}
bool IsBuilding(int h){return IsAround(h)&&units.at(h).cls=="CLASS_BUILDING";}
bool IsDeployed(int h){return IsBuilding(h);}
std::vector<std::string> logLines;
void VrvLog(const char*format,...){char line[512];va_list a;va_start(a,format);vsnprintf(line,sizeof line,format,a);va_end(a);logLines.push_back(line);}
bool Logged(const char*text){for(const auto&l:logLines)if(l.find(text)!=std::string::npos)return true;return false;}
int GetTeamNum(int h){return IsAround(h)?units.at(h).team:0;}
bool IsTeamAllied(int a,int b){return a==b;}
bool IsVisibleTo(int h,int){return IsAround(h)&&units.at(h).visible;}
Handle GetHandle(int h){return IsAround(h)?h:0;}
Vector GetPosition(int h){return units.at(h).pos;}void GetPosition(int h,Vector&out){out=GetPosition(h);}
int GetCurrentCommand(int h){return units.at(h).cmd;}int GetCurrentWho(int h){return units.at(h).who;}
int GetTarget(int h){return GetCurrentWho(h);}
float GetMaxAmmo(int){return 10.f;}
float GetAmmo(int){return 10.f;}
float GetLastEnemyShot(int h){return IsAround(h)?units.at(h).lastShot:0.f;}
int GetWhoShotMe(int h){return IsAround(h)?units.at(h).shooter:0;}
Vector GetCurrentCommandWhere(int h){for(auto i=calls.rbegin();i!=calls.rend();++i)if(i->unit==h)return i->where;return {};}
bool GetObjInfo(int h,ObjectInfoType,char*out){if(!IsAround(h))return false;strcpy_s(out,64,units.at(h).cls.c_str());return true;}
float TerrainFindFloor(float,float){return 0;}
float GetTerrainMinX(){return -2048;}
float GetTerrainMinZ(){return -2048;}
float GetTerrainMaxX(){return 2048;}
float GetTerrainMaxZ(){return 2048;}
void ShowVrvMessage(const char*){}
float DistanceTo(int a,int b){const auto p=GetPosition(a),q=GetPosition(b);const float x=p.x-q.x,z=p.z-q.z;return std::sqrt(x*x+z*z);}
int GetNearestEnemy(int h,bool,bool,float range){++enemyReads;int nearest=0;for(const auto&u:units)if(IsAlive2(u.first)&&u.second.team!=GetTeamNum(h)){const float d=DistanceTo(h,u.first);if(d<=range){range=d;nearest=u.first;}}return nearest;}
void Record(int h,int cmd,int who,const Vector&where,int priority){if(priority!=kPLAYER_PRIORITY)std::abort();calls.push_back({h,cmd,who,where});units[h].cmd=cmd;units[h].who=who;}
void Goto(int h,const Vector&p,int priority){Record(h,CMD_GO,0,p,priority);}
void Attack(int h,int who,int priority){Record(h,CMD_ATTACK,who,{},priority);}
void Follow(int h,int who,int priority){Record(h,CMD_FOLLOW,who,{},priority);}
void Defend2(int h,int who,int priority){Record(h,CMD_DEFEND,who,{},priority);}
void Defend(int h,int priority){Record(h,CMD_DEFEND,0,{},priority);}
void Service(int h,int who,int priority){Record(h,CMD_SERVICE,who,{},priority);}
void Stop(int h,int priority){Record(h,CMD_STOP,0,{},priority);}
void SetCommand(int h,int cmd,int priority,int who,const Vector&p,int=0){Record(h,cmd,who,p,priority);}
void SetCommand(int h,int cmd,int priority=0,int who=0,const char* =nullptr,int=0){Record(h,cmd,who,{},priority);}
namespace vrv {namespace satrts {
void PublishOverlayState(const WaypointPlanner&,int){}
std::vector<PoolOrderCue> publishedPools;
void PublishPoolOrders(const PoolOrderCue* cues,int count){publishedPools.assign(cues,cues+count);}
void NoteVrvGoto(int,Vec3){}
void NoteFormationOrigin(Vec3){}
bool FormationReachable(Vec3,Vec3,float){return true;}
int PathRefreshDivisor(int TPS){return (std::max)(1,TPS/8);}
bool PathRefreshDue(int,int,std::uint64_t nowUs){
    // Mirrors the production default (Paths 8/s) with the fixture's clock.
    static std::uint64_t last=0;
    if(last!=0&&nowUs>=last&&nowUs-last<125000)return false;
    last=nowUs;return true;
}
}}
namespace vrv::marker {
std::vector<Point> orderPulses;
[[maybe_unused]] static void NoteGroundOrder(Point point) {orderPulses.push_back(point);}
}
struct Jobs {void Cancel(int){} bool FieldMedic(int)const{return false;}};
class UnitOrders {public:WaypointPlanner m_Waypoints;int m_TurnCounter=0;Jobs m_Hunt,m_Defense;
 Jobs m_Heal;
 int m_NumFighters=0;Handle m_Fighter[1]={};Handle m_HuntRepairSpot[1]={};
 void ApplyWaypointNetPacket(int,const WaypointPlanner::NetPacket&);void Run(int);
 void ApplyFormationOrder(int,const std::vector<int>&,bool);
 static constexpr int MAX_SCAVS=4;
 int m_NumScavs=0,m_NumPools=0;
 Handle m_Scav[MAX_SCAVS]{},m_Pool[4]{};
 int m_ScavPool[MAX_SCAVS]{};
 void PublishOrderVisuals(int team);
};
#include "satellite_orders_impl.inc"
#ifndef VRV_TEST_POOL_VISUALS
void UnitOrders::PublishOrderVisuals(int team){PublishOverlayState(m_Waypoints,team);}
#endif
void Check(bool ok,const char*why){++checks;if(!ok){std::fprintf(stderr,"FAIL Satellite orders: %s\n",why);std::exit(1);}}
void Scene(){units.clear();calls.clear();vrv::marker::orderPulses.clear();world=0;network=false;enemyReads=0;units[1]=Unit{};units[2]=Unit{};units[2].team=2;units[2].pos={80,0,0};units[3]=Unit{};units[3].pos={40,0,40};}
void Order(UnitOrders&o,WaypointKind kind,Vector pos,int target=0,int unit=1,bool append=false){WaypointPlanner::NetPacket p{};p.op=append?NET_WP_APPEND:NET_WP_REPLACE;p.team=1;p.kind=kind;p.pos={pos.x,pos.y,pos.z};p.targetHandle=target;p.unitCount=1;p.units[0]=unit;o.ApplyWaypointNetPacket(1,p);}
void Tick(UnitOrders&o,int tick){o.m_TurnCounter=tick;o.Run(20);}
bool Last(int unit,int cmd,int target=-1){for(auto i=calls.rbegin();i!=calls.rend();++i)if(i->unit==unit)return i->cmd==cmd&&(target<0||i->who==target);return false;}
int main(){
#ifdef VRV_TEST_POOL_VISUALS
 {
  Scene();
  UnitOrders orders;
  orders.m_NumScavs=1;orders.m_Scav[0]=1;orders.m_ScavPool[0]=0;
  orders.m_NumPools=2;orders.m_Pool[0]=9;orders.m_Pool[1]=10;
  units[9]=Unit{};units[10]=Unit{};
  units[1].cmd=CMD_DEPLOY;units[1].who=10;
  orders.PublishOrderVisuals(1);
  Check(publishedPools.size()==1&&publishedPools[0].pool==10,"the scavenger's new explicit pool takes priority over its old reservation");
  units[1].who=0;
  orders.PublishOrderVisuals(1);
  Check(publishedPools.size()==1&&publishedPools[0].pool==9,"an automatic deployment without an explicit target keeps the reserved pool");
  units.erase(9);units[10].pos={50,0,50};
  orders.PublishOrderVisuals(1);
  Check(publishedPools.empty(),"a removed reservation cannot produce a pool route");
 }
#endif
#ifdef VRV_TEST_FORMATION_ORDERS
 {
  namespace form=vrv::formation;
  const auto packet=[](form::Order mode) {
   std::vector<int> words{form::kNetTag,mode,2,100000,0};
   for(const auto& setting:form::settings) words.push_back(setting.initial);
   words.insert(words.end(),{3,1,2});
   return words;
  };
  form::Settings cfg{};
  for(int i=0;i<form::SettingCount;++i) cfg[i]=form::settings[i].initial;
  cfg[form::Facing]=1;
  const form::Bounds bounds{-100,100,-100,100};
  const std::vector<form::Member> squad{{1,{-25,0,-60}},{3,{-14,0,-60}},{4,{-6,0,-60}},{5,{-8,0,-44}}};
  const auto cliff=[](float x,float){return (std::max)(0.0f,x)*6.0f;};
  const auto reachable=[](Vec3,Vec3 point,float){return point.x<0.0f;};
  const auto places=form::Plan(squad,{-5,0,0},cfg,bounds,cliff,reachable);
  Check(places.size()==squad.size(),"a steep hillside reroutes blocked seats without dropping the squad");
  for(size_t i=0;i<places.size();++i) {
   Check(places[i].destination.x<0&&places[i].destination.y==0,"no seat touches the steep hillside");
   for(size_t j=0;j<i;++j) Check(form::DistanceSq(places[i].destination,places[j].destination)>=200,
     "a repaired seat preserves separation from the rest of the formation");
  }
  Check(form::Plan(squad,{0,0,0},cfg,bounds,cliff,[](Vec3,Vec3,float){return false;}).empty(),
        "an unreachable order never falls back to the common click point");
  for(auto mode:{form::AttackMove,form::ForcedMove,form::Move}) {
   Scene();
   UnitOrders formation;
   Goto(1,{1000,0,0},kPLAYER_PRIORITY);Goto(3,{1000,0,0},kPLAYER_PRIORITY);
   formation.ApplyFormationOrder(1,packet(mode),true);
   const auto* first=formation.m_Waypoints.Find(1);
   const auto* second=formation.m_Waypoints.Find(3);
   Check(first&&second&&!formation.m_Waypoints.Find(2),"formation replay assigns only units owned by the sender");
   const auto seat=first->nodes[0].pos;
   Check(form::DistanceSq(seat,second->nodes[0].pos)>=200,"two craft get separate seats");
   Tick(formation,1);
   Check(Last(1,mode==form::AttackMove?CMD_ATTACK:CMD_GO),"Attack-move engages; Forced and Reactive Go To keep moving before being hit");
   if(mode==form::Move) {
    units[1].lastShot=5.0f;units[1].shooter=2;
    Tick(formation,2);
    Check(Last(1,CMD_ATTACK,2),"Reactive formation Go To retaliates against the shooter once hit");
   }
   units[2].alive=false;
   Tick(formation,3);
   Check(Last(1,CMD_GO)&&GetCurrentCommandWhere(1).x==seat.x&&GetCurrentCommandWhere(1).z==seat.z,
         "after combat the unit goes to its own assigned seat");
  }
 }
#endif
#ifdef VRV_TEST_GROUND_ORDER_PACKET
 Scene();UnitOrders pulse;
 Order(pulse,WP_MOVE,{1000,0,40});
 const auto& pulses = vrv::marker::orderPulses;
 Check(pulses.size()==1 && pulses.front().x==1000 && pulses.front().z==40,
       "an accepted local ground order pulses at its clicked position");
 Tick(pulse,1);
 Check(pulses.size()==1,"executing the queued ground order does not repeat its pulse");
 Order(pulse,WP_ATTACK,{80,0,0},2);
 Check(pulses.size()==1,"an object-target order does not pulse on the ground");
 WaypointPlanner::NetPacket remote{};
 remote.op=NET_WP_REPLACE;remote.team=2;remote.kind=WP_MOVE;remote.pos={900,0,30};
 remote.unitCount=1;remote.units[0]=2;
 pulse.ApplyWaypointNetPacket(2,remote);
 Check(pulses.size()==1,"another team's accepted ground order does not draw a local pulse");
#endif
 Scene();UnitOrders attack;Order(attack,WP_ATTACK,{1000,0,0});Order(attack,WP_MOVE,{1500,0,0},0,1,true);Tick(attack,1);
 Check(Last(1,CMD_ATTACK,2),"ground Q engages an encountered enemy before reaching the destination");
 const auto engaged=calls.size();Tick(attack,150);Check(attack.m_Waypoints.Find(1)&&attack.m_Waypoints.Find(1)->count==2,"fighting longer than the movement stall timeout preserves the route");
 Check(calls.size()==engaged,"an unchanged engagement does not spam native attack orders");
 units[2].alive=false;units[1].cmd=CMD_NONE;Tick(attack,151);Check(Last(1,CMD_GO)&&GetCurrentCommandWhere(1).x==1000,"the original destination resumes after the enemy dies");
 units[1].pos={1000,0,0};Tick(attack,152);Check(Last(1,CMD_GO)&&GetCurrentCommandWhere(1).x==1500,"the next queued destination runs only after the resumed leg arrives");
 Scene();UnitOrders move;Order(move,WP_MOVE,{1000,0,0});Tick(move,1);Check(Last(1,CMD_GO),"G retains a normal move instead of becoming attack-move");
 Scene();UnitOrders resupply;Order(resupply,WP_MOVE,{1000,0,0});Order(resupply,WP_MOVE,{1500,0,0},0,1,true);Tick(resupply,1);
 resupply.m_NumFighters=1;resupply.m_Fighter[0]=1;resupply.m_HuntRepairSpot[0]=3;
 Record(1,CMD_GO,0,{40,0,40},kPLAYER_PRIORITY);
 const auto trips=calls.size();Tick(resupply,160);
 Check(calls.size()==trips&&resupply.m_Waypoints.Find(1)&&resupply.m_Waypoints.Find(1)->count==2,
       "a service trip pauses both waypoints past the normal timeout");
 resupply.m_HuntRepairSpot[0]=0;Tick(resupply,161);
 Check(Last(1,CMD_GO)&&GetCurrentCommandWhere(1).x==1000,"the original Satellite leg resumes after service");
 Scene();UnitOrders delayed;Order(delayed,WP_ATTACK,{1000,0,0});Tick(delayed,1);units[1].cmd=CMD_GO;units[1].who=0;Tick(delayed,2);Tick(delayed,8);
 Check(delayed.m_Waypoints.HasActiveQueue(1),"native command delivery lag does not look like a newer player order");
 units[1].cmd=CMD_ATTACK;units[1].who=2;Tick(delayed,12);Check(delayed.m_Waypoints.HasActiveQueue(1),"the queued attack becomes current within its delivery grace period");
 Scene();UnitOrders hidden;units[2].visible=false;Order(hidden,WP_ATTACK,{1000,0,0});Tick(hidden,1);Check(Last(1,CMD_GO),"attack-move does not acquire an unseen unit from the native spatial lookup");
 Scene();UnitOrders leash;Order(leash,WP_ATTACK,{1000,0,0});Tick(leash,1);units[2].pos={500,0,0};Tick(leash,2);Check(Last(1,CMD_GO)&&leash.m_Waypoints.HasActiveQueue(1),"an enemy fleeing beyond the engagement leash does not drag the route across the map");
 Scene();UnitOrders patrol;Order(patrol,WP_PATROL,{1000,0,0},0,1,true);Tick(patrol,1);Check(Last(1,CMD_ATTACK,2),"Z patrol engages nearby enemies along its route");
 Tick(patrol,150);Check(patrol.m_Waypoints.Find(1)&&patrol.m_Waypoints.Find(1)->count==1,"patrol retains its clicked route during combat");
 units[2].alive=false;units[1].cmd=CMD_NONE;Tick(patrol,151);Check(Last(1,CMD_GO)&&GetCurrentCommandWhere(1).x==1000,"the patrol leg resumes after the enemy dies");
 Scene();units[2].alive=false;UnitOrders loop;Order(loop,WP_PATROL,{1000,0,0},0,1,true);Order(loop,WP_PATROL,{1600,0,0},0,1,true);Tick(loop,1);Check(GetCurrentCommandWhere(1).x==1000,"the first patrol click is the first leg, not the unit's feet");
 units[1].pos={1000,0,0};Tick(loop,2);Check(GetCurrentCommandWhere(1).x==1600,"the second patrol click follows the first");
 units[1].pos={1600,0,0};Tick(loop,3);Check(GetCurrentCommandWhere(1).x==1000,"the loop returns to the first click and never the starting spot");
 Scene();units[2].alive=false;UnitOrders guard;Order(guard,WP_DEFEND,{1000,0,0});Tick(guard,1);Check(Last(1,CMD_GO),"ground F approaches its guard position first");
 units[1].pos={1000,0,0};Tick(guard,2);Check(Last(1,CMD_DEFEND,0),"ground F starts guarding after arrival");
 Tick(guard,1000);Check(guard.m_Waypoints.HasActiveQueue(1)&&Last(1,CMD_DEFEND),"guard remains a guard after the movement timeout");
 Scene();UnitOrders escort;Order(escort,WP_FOLLOW,{40,0,40},3);Tick(escort,1);Check(Last(1,CMD_FOLLOW,3),"E follows the chosen friendly unit");
 Order(escort,WP_MOVE,{800,0,0},0,1,true);units[3].alive=false;Tick(escort,2);Check(Last(1,CMD_GO),"a lost escort target advances to the queued fallback");
 Scene();units[1].cls="CLASS_SCAVENGER";UnitOrders scav;Order(scav,WP_ATTACK,{1000,0,0},2);Tick(scav,1);Check(Last(1,CMD_GO),"scavenger Q approaches its resource area without attacking a pointed enemy");
 units[1].pos={1000,0,0};Tick(scav,2);Check(Last(1,CMD_SCAVENGE),"scavenger Q issues real Scavenge here, never the Mine/lay-mines command");
 Tick(scav,150);Check(scav.m_Waypoints.HasActiveQueue(1)&&Last(1,CMD_SCAVENGE),"manual scavenging is not mistaken for stalled movement");
 Scene();UnitOrders mixed;units[3].cls="CLASS_SCAVENGERH";WaypointPlanner::NetPacket group{};group.op=NET_WP_REPLACE;group.team=1;group.kind=WP_ATTACK;group.pos={1000,0,0};group.unitCount=2;group.units[0]=1;group.units[1]=3;
 mixed.ApplyWaypointNetPacket(1,group);Tick(mixed,1);Check(Last(1,CMD_ATTACK,2)&&Last(3,CMD_GO),"one mixed-selection Q gives combat and scavenger units their own supported actions");
 const auto*sq=mixed.m_Waypoints.Find(3);units[3].pos={sq->nodes[0].pos.x,0,sq->nodes[0].pos.z};Tick(mixed,2);Check(Last(3,CMD_SCAVENGE),"mixed-selection scavenger retains its own formation-adjusted resource destination");
 Scene();units[1].cls="CLASS_WINGMAN";units[3].cls="CLASS_SCAVENGERH";UnitOrders mixedGuard;WaypointPlanner::NetPacket guardGroup{};guardGroup.op=NET_WP_REPLACE;guardGroup.team=1;guardGroup.kind=WP_DEFEND;guardGroup.pos={1000,0,0};guardGroup.unitCount=2;guardGroup.units[0]=1;guardGroup.units[1]=3;
 mixedGuard.ApplyWaypointNetPacket(1,guardGroup);Tick(mixedGuard,1);Check(Last(1,CMD_GO)&&Last(3,CMD_GO),"one mixed-selection F moves every craft to the guard point first");
 const auto*cg=mixedGuard.m_Waypoints.Find(1);const auto*sg=mixedGuard.m_Waypoints.Find(3);units[1].pos={cg->nodes[0].pos.x,0,cg->nodes[0].pos.z};units[3].pos={sg->nodes[0].pos.x,0,sg->nodes[0].pos.z};Tick(mixedGuard,2);
 Check(Last(1,CMD_DEFEND,0)&&Last(3,CMD_STOP),"on arrival the combat craft guards while the scavenger holds the point");
 Scene();units[2].alive=false;units[1].cls="CLASS_WINGMAN";units[3].cls="CLASS_SERVICE";units[4]=Unit{};units[4].cls="CLASS_SERVICE";units[4].team=1;units[4].pos={10,0,0};
 UnitOrders mixedAlly;WaypointPlanner::NetPacket allyGroup{};allyGroup.op=NET_WP_REPLACE;allyGroup.team=1;allyGroup.kind=WP_ATTACK;allyGroup.pos={units[3].pos.x,units[3].pos.y,units[3].pos.z};allyGroup.targetHandle=3;allyGroup.unitCount=2;allyGroup.units[0]=1;allyGroup.units[1]=4;
 mixedAlly.ApplyWaypointNetPacket(1,allyGroup);Tick(mixedAlly,1);Check(Last(1,CMD_GO)&&Last(4,CMD_SERVICE,3),"mixed Q on a friendly target moves the combat craft and sends the service craft to repair it");
 Scene();units[2].alive=false;units[1].cls="CLASS_WINGMAN";units[4]=Unit{};units[4].cls="CLASS_SERVICE";units[4].team=1;units[4].pos={10,0,0};
 UnitOrders mixedFollow;WaypointPlanner::NetPacket followGroup{};followGroup.op=NET_WP_REPLACE;followGroup.team=1;followGroup.kind=WP_FOLLOW;followGroup.pos={units[3].pos.x,units[3].pos.y,units[3].pos.z};followGroup.targetHandle=3;followGroup.unitCount=2;followGroup.units[0]=1;followGroup.units[1]=4;
 mixedFollow.ApplyWaypointNetPacket(1,followGroup);Tick(mixedFollow,1);Check(Last(1,CMD_FOLLOW,3)&&Last(4,CMD_FOLLOW,3),"mixed E has every craft follow the chosen friendly unit");
 Scene();units[1].cls="CLASS_SERVICE";UnitOrders medic;Order(medic,WP_ATTACK,{40,0,40},3);Tick(medic,1);Check(Last(1,CMD_SERVICE,3),"service-unit Q services a friendly target");
 Scene();units[1].cls="CLASS_CONSTRUCTIONRIG";UnitOrders builder;Order(builder,WP_ATTACK,{1000,0,0},2);Tick(builder,1);Check(Last(1,CMD_GO),"a constructor receives movement rather than an unsupported attack");
 Scene();UnitOrders ownership;Order(ownership,WP_ATTACK,{80,0,0},2);units[2].team=1;Tick(ownership,1);Check(!Last(1,CMD_ATTACK),"an enemy becoming friendly cannot receive the queued attack");
 Scene();UnitOrders manual;Order(manual,WP_MOVE,{1000,0,0});Tick(manual,1);units[1].cmd=CMD_FOLLOW;units[1].who=3;const auto before=calls.size();Tick(manual,200);
 Check(!manual.m_Waypoints.HasActiveQueue(1)&&calls.size()==before,"a new native manual command supersedes the old Satellite route");
 Scene();UnitOrders cancel;Order(cancel,WP_MOVE,{1000,0,0});Tick(cancel,1);WaypointPlanner::NetPacket pop{};pop.op=NET_WP_POP;pop.team=1;pop.unitCount=1;pop.units[0]=1;cancel.ApplyWaypointNetPacket(1,pop);
 Check(!cancel.m_Waypoints.HasActiveQueue(1)&&Last(1,CMD_STOP),"Backspace cancels the active command when it removes the final waypoint");
 Scene();UnitOrders tail;Order(tail,WP_MOVE,{1000,0,0});Order(tail,WP_MOVE,{1500,0,0},0,1,true);Tick(tail,1);const auto tailCalls=calls.size();tail.ApplyWaypointNetPacket(1,pop);
 Check(tail.m_Waypoints.Find(1)&&tail.m_Waypoints.Find(1)->count==1&&calls.size()==tailCalls,"Backspace removes a future point without stopping the current leg");
 pop.op=NET_WP_CLEAR;pop.targetHandle=-2;tail.ApplyWaypointNetPacket(1,pop);Check(!tail.m_Waypoints.HasActiveQueue(1)&&Last(1,CMD_STOP),"X stops and clears the full selected route");
 Scene();UnitOrders captured;Order(captured,WP_MOVE,{1000,0,0});Tick(captured,1);units[1].team=2;Tick(captured,2);Check(!captured.m_Waypoints.HasActiveQueue(1),"ownership changes remove stale player orders");
 Scene();UnitOrders hopped;Order(hopped,WP_MOVE,{1000,0,0});Tick(hopped,1);units[1].player=true;Tick(hopped,2);Check(!hopped.m_Waypoints.HasActiveQueue(1),"hopping into a queued craft releases it immediately");
 Scene();UnitOrders replay;Order(replay,WP_ATTACK,{1000,0,0});world=1;network=true;Tick(replay,1);Check(calls.empty(),"prediction worlds do not issue duplicate native orders");
 // T-839: a team's spawn point (alive, with a team, no craft) nearer than
 // the enemy is no fight: Q on the ground goes on to its point.
 Scene();units[4]=Unit{};units[4].team=2;units[4].cls="CLASS_SPAWNBUOY";units[4].pos={10,0,0};
 UnitOrders buoy;Order(buoy,WP_ATTACK,{1000,0,0});Tick(buoy,1);
 Check(Last(1,CMD_GO)&&!Last(1,CMD_ATTACK),"an enemy spawn point beside the craft is not engaged by Q on the ground");
 // T-837: VRV.log says why an order ended before its goal.
 logLines.clear();Scene();UnitOrders left;Order(left,WP_MOVE,{1000,0,0});Tick(left,1);units[1].player=true;Tick(left,2);
 Check(Logged("Satellite order: CLASS_WINGMAN 1 dropped")&&Logged("it left the order"),"a craft hopped into while on an order is logged");
 logLines.clear();Scene();UnitOrders idle;Order(idle,WP_MOVE,{1000,0,0});
 for(int t=1;t<=60;++t){Tick(idle,t);units[1].cmd=CMD_NONE;}
 Check(Logged("stayed idle")&&!idle.m_Waypoints.HasActiveQueue(1),"a craft that never takes the order is dropped and logged");
 logLines.clear();Scene();UnitOrders native;Order(native,WP_MOVE,{1000,0,0});Tick(native,1);units[1].cmd=CMD_FOLLOW;Tick(native,20);
 Check(Logged("another order took it")&&Logged("command 5, sent 3"),"a native order taking the craft is logged with both commands");
 // T-1025: HostPolicy SatelliteOrders off blocks both packet application and stepping in MPI.
 {
  Scene();network=true;
  vrv::hostpolicy::Mask m=vrv::hostpolicy::DefaultMask;
  vrv::hostpolicy::Set(m,vrv::hostpolicy::SatelliteOrders,false);
  vrv::hostpolicy::SyncSession(true,vrv::hostpolicy::Encode(m).c_str());
  UnitOrders gated;Order(gated,WP_MOVE,{1000,0,0});Tick(gated,1);
  Check(!gated.m_Waypoints.HasActiveQueue(1)&&calls.empty(),"HostPolicy SatelliteOrders off blocks Satellite waypoint packets and stepping in MPI");
  vrv::hostpolicy::ResetSession();network=false;
 }
 // Signed negative 32-bit BZCC handles must work identically to positive handles in group orders.
 {
  Scene();
  const Handle negA=-588245465, negB=-1413471552, posC=946875097;
  units[negA]=Unit{};units[negA].team=1;units[negA].cls="CLASS_SCAVENGER";units[negA].pos={10,0,0};
  units[negB]=Unit{};units[negB].team=1;units[negB].cls="CLASS_SCAVENGER";units[negB].pos={20,0,0};
  units[posC]=Unit{};units[posC].team=1;units[posC].cls="CLASS_SCAVENGER";units[posC].pos={30,0,0};
  UnitOrders negGroup;
  WaypointPlanner::NetPacket pkt{};
  pkt.op=NET_WP_REPLACE;pkt.team=1;pkt.kind=WP_MOVE;pkt.pos={1000,0,0};
  pkt.unitCount=3;pkt.units[0]=negA;pkt.units[1]=negB;pkt.units[2]=posC;
  negGroup.ApplyWaypointNetPacket(1,pkt);
  Tick(negGroup,1);
  Check(negGroup.m_Waypoints.HasActiveQueue(negA)&&negGroup.m_Waypoints.HasActiveQueue(negB)&&negGroup.m_Waypoints.HasActiveQueue(posC),
        "ApplyWaypointNetPacket queues all group units including negative handles");
  Check(Last(negA,CMD_GO)&&Last(negB,CMD_GO)&&Last(posC,CMD_GO),
        "ProcessSatelliteWaypoints dispatches CMD_GO to all group units including negative handles");
 }
 std::printf("PASS: %d production Satellite order checks.\n",checks);
}
