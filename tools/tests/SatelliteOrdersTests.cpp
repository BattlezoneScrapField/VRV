#define NOMINMAX
#include <Windows.h>
#include "SatelliteRts.h"
#include "HostPolicy.h"
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <set>
#include <string>
#include <vector>
using namespace vrv::satrts;
using Handle=int;
constexpr int MAX_TEAMS=16,kPLAYER_PRIORITY=0;
enum {CMD_NONE=0,CMD_STOP=2,CMD_GO=3,CMD_ATTACK=4,CMD_FOLLOW=5,CMD_DEFEND=17,CMD_SCAVENGE=20,CMD_SERVICE=29};
enum ObjectInfoType {Get_GOClass,Get_CFG};
struct Vector {float x=0,y=0,z=0;Vector()=default;Vector(float a,float b,float c):x(a),y(b),z(c){}};
struct Unit {int team=1,cmd=CMD_NONE,who=0;Vector pos;bool alive=true,player=false,visible=true;std::string cls="CLASS_WINGMAN";};
struct Call {int unit,cmd,who;Vector where;};
std::map<int,Unit> units;
std::vector<Call> calls;
int checks=0,world=0,enemyReads=0;bool network=false;
bool IsNetworkOn(){return network;}int GetCurWorld(){return world;}int GetLocalPlayerTeamNumber(){return 1;}
bool IsAround(int h){return units.count(h)!=0;}bool IsAlive2(int h){return IsAround(h)&&units.at(h).alive;}
bool IsPlayer(int h){return IsAround(h)&&units.at(h).player;}
bool IsCraftButNotPerson(int h){return IsAround(h)&&units.at(h).cls!="CLASS_BUILDING"&&units.at(h).cls!="CLASS_SPAWNBUOY";}
bool IsCraftOrPerson(int h){return IsCraftButNotPerson(h);}
bool IsBuilding(int h){return IsAround(h)&&units.at(h).cls=="CLASS_BUILDING";}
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
Vector GetCurrentCommandWhere(int h){for(auto i=calls.rbegin();i!=calls.rend();++i)if(i->unit==h)return i->where;return {};}
bool GetObjInfo(int h,ObjectInfoType,char*out){if(!IsAround(h))return false;strcpy_s(out,64,units.at(h).cls.c_str());return true;}
float TerrainFindFloor(float,float){return 0;}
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
namespace vrv {namespace satrts {void PublishOverlayState(const WaypointPlanner&,int){}}}
struct Jobs {void Cancel(int){}};
class UnitOrders {public:WaypointPlanner m_Waypoints;int m_TurnCounter=0;Jobs m_Hunt,m_Defense;
 void ApplyWaypointNetPacket(int,const WaypointPlanner::NetPacket&);void Run(int);
};
#include "satellite_orders_impl.inc"
void Check(bool ok,const char*why){++checks;if(!ok){std::fprintf(stderr,"FAIL Satellite orders: %s\n",why);std::exit(1);}}
void Scene(){units.clear();calls.clear();world=0;network=false;enemyReads=0;units[1]=Unit{};units[2]=Unit{};units[2].team=2;units[2].pos={80,0,0};units[3]=Unit{};units[3].pos={40,0,40};}
void Order(UnitOrders&o,WaypointKind kind,Vector pos,int target=0,int unit=1,bool append=false){WaypointPlanner::NetPacket p{};p.op=append?NET_WP_APPEND:NET_WP_REPLACE;p.team=1;p.kind=kind;p.pos={pos.x,pos.y,pos.z};p.targetHandle=target;p.unitCount=1;p.units[0]=unit;o.ApplyWaypointNetPacket(1,p);}
void Tick(UnitOrders&o,int tick){o.m_TurnCounter=tick;o.Run(20);}
bool Last(int unit,int cmd,int target=-1){for(auto i=calls.rbegin();i!=calls.rend();++i)if(i->unit==unit)return i->cmd==cmd&&(target<0||i->who==target);return false;}
int main(){
 Scene();UnitOrders attack;Order(attack,WP_ATTACK,{1000,0,0});Order(attack,WP_MOVE,{1500,0,0},0,1,true);Tick(attack,1);
 Check(Last(1,CMD_ATTACK,2),"ground Q engages an encountered enemy before reaching the destination");
 const auto engaged=calls.size();Tick(attack,150);Check(attack.m_Waypoints.Find(1)&&attack.m_Waypoints.Find(1)->count==2,"fighting longer than the movement stall timeout preserves the route");
 Check(calls.size()==engaged,"an unchanged engagement does not spam native attack orders");
 units[2].alive=false;units[1].cmd=CMD_NONE;Tick(attack,151);Check(Last(1,CMD_GO)&&GetCurrentCommandWhere(1).x==1000,"the original destination resumes after the enemy dies");
 units[1].pos={1000,0,0};Tick(attack,152);Check(Last(1,CMD_GO)&&GetCurrentCommandWhere(1).x==1500,"the next queued destination runs only after the resumed leg arrives");
 Scene();UnitOrders move;Order(move,WP_MOVE,{1000,0,0});Tick(move,1);Check(Last(1,CMD_GO),"G retains a normal move instead of becoming attack-move");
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
 std::printf("PASS: %d production Satellite order checks.\n",checks);
}
