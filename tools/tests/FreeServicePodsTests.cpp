#include <vector>
#include <algorithm>
#include <map>
#include <string>
#include <cstring>
#include <cstdio>
#include <cstdlib>
using Handle=int;
enum {MAX_TEAMS=16,Get_GOClass};
struct Vector {float x=0,y=0,z=0;};
struct Matrix {Vector right{1,0,0},up{0,1,0},front{0,0,1},posit;};
struct Object {std::string kind="CLASS_SUPPLYDEPOT";int team=1;bool alive=true,powered=true;Matrix pose;};
static std::map<Handle,Object> objects;
static int world=0,made=0,checks=0;static bool resource=true;
static bool IsAround(Handle h){return objects.count(h)&&objects.at(h).alive;}
static bool IsAlive2(Handle h){return IsAround(h);}
static bool IsPowered(Handle h){return objects.at(h).powered;}
static int GetCurWorld(){return world;}
static int GetTeamNum(Handle h){return objects.at(h).team;}
static bool DoesODFExist(const char*){return resource;}
static void GetObjInfo(Handle h,int,char* out){strcpy_s(out,64,objects.at(h).kind.c_str());}
static void GetPosition(Handle h,Vector& p){p=objects.at(h).pose.posit;}
static void GetPosition(Handle h,Matrix& p){p=objects.at(h).pose;}
static bool GetAllGameObjectHandles(size_t& count,Handle* out){count=0;for(const auto& o:objects)if(o.second.alive){if(out)out[count]=o.first;++count;}return true;}
static float TerrainFindFloor(float,float){return 8;}
static Handle BuildObject(const char*,int team,const Matrix& pose){const int h=100+made++;Object pod;pod.kind="CLASS_SERVICEPOD";pod.team=team;pod.pose=pose;objects[h]=pod;return h;}
class UnitOrders {public:int m_TurnCounter=0;void FreeServicePods(int);};
#include "free_pods_impl.inc"
static void Check(bool pass,const char* text){++checks;if(!pass){std::fprintf(stderr,"FAIL: %s\n",text);std::exit(1);}}
int main(){
    for(int tps:{10,20,30,60}) {
        objects={{1,Object()}};made=0;world=0;resource=true;UnitOrders orders;
        for(int turn=0;turn<60*tps;++turn){orders.m_TurnCounter=turn;orders.FreeServicePods(tps);}
        Check(made==0,"no free pod before the first mission minute");
        orders.m_TurnCounter=60*tps;orders.FreeServicePods(tps);
        Check(made==1&&objects.at(100).team==1&&objects.at(100).pose.posit.y==8.5f,"first minute makes one free terrain-aligned pod for the bay team");
        orders.m_TurnCounter=120*tps;orders.FreeServicePods(tps);Check(made==2,"second minute fills the two-pod cap");
        orders.m_TurnCounter=180*tps;orders.FreeServicePods(tps);Check(made==2,"a full bay never stacks a third pod");
        objects.at(100).alive=false;orders.m_TurnCounter=240*tps;orders.FreeServicePods(tps);Check(made==3,"a consumed pod is replaced at the next minute");
        objects.at(101).alive=false;objects.at(1).powered=false;orders.m_TurnCounter=300*tps;orders.FreeServicePods(tps);Check(made==3,"unpowered bay does not produce");
        objects.at(1).powered=true;world=1;orders.m_TurnCounter=360*tps;orders.FreeServicePods(tps);Check(made==3,"prediction world creates no duplicate pods");
        world=0;resource=false;orders.FreeServicePods(tps);Check(made==3,"missing native pod definition is a safe no-op");
        resource=true;objects.at(1).alive=false;orders.FreeServicePods(tps);Check(made==3,"destroyed bay does not produce");
    }
    objects={{1,Object()},{2,Object()}};made=0;world=0;resource=true;UnitOrders orders;
    orders.m_TurnCounter=600;orders.FreeServicePods(10);Check(made==2,"adjacent bays share the local two-pod cap even in the same turn");
    orders.m_TurnCounter=1200;orders.FreeServicePods(10);Check(made==2,"adjacent bays never exceed the shared local cap");
    for(bool swapped:{false,true}) {
        Object a,b,pod;a.team=1;b.team=2;b.pose.posit.x=1;
        pod.kind="CLASS_SERVICEPOD";
        objects={{1,swapped?b:a},{2,swapped?a:b},{3,pod}};made=0;
        orders.m_TurnCounter=600;orders.FreeServicePods(10);
        Check(made==1 && objects.at(100).team==1,"shared last slot has the same producer after handles change on join");
    }
    std::printf("PASS: %d production free-service-pod checks.\n",checks);
}
