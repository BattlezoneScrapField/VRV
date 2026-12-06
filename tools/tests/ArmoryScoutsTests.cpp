#include "ArmoryScouts.h"
#include "WorldObjectIndex.h"
#include <map>
#include <string>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <cmath>
using Handle=int;
enum {CMD_NONE,MAX_TEAMS=16,Get_CFG,Get_GOClass,DLL_TEAM_SLOT_ARMORY};
static const int kBUILD_PRIORITY=1;
struct Vector {float x=0,y=0,z=0;};
struct Matrix {Vector posit,front,right;};
struct Object {std::string config="armory",kind="CLASS_ARMORY";int team=1;char race='i';bool pilot=false;Vector pos;};
static std::map<int,Object> objects;
static int made=0,world=0,checks=0,spawned=0,placed=0,ringLow=0,ringHigh=0;
static bool bayBlocked=false;
static bool IsAround(Handle h){return objects.count(h)!=0;}
static bool IsAlive2(Handle h){return IsAround(h);}
static bool HasPilot(Handle h){return objects.at(h).pilot;}
static int GetTeamNum(Handle h){return objects.at(h).team;}
static char GetRace(Handle h){return objects.at(h).race;}
static void GetPosition(Handle h,Vector& out){out=objects.at(h).pos;}
static void GetPosition(Handle h,Matrix& out){out.posit=objects.at(h).pos;out.front=Vector{0,0,1};out.right=Vector{1,0,0};}
static void SetPosition(Handle h,Matrix& m){objects.at(h).pos=m.posit;++placed;}
static float TerrainFindFloor(float,float){return 0;}
static void GetObjInfo(Handle h,int field,char* out){strcpy_s(out,64,(field==Get_CFG?objects.at(h).config:objects.at(h).kind).c_str());}
static void CleanODFName(char*){}
static int GetCurWorld(){return world;}
static Handle GetObjectByTeamSlot(int,int){return 0;}
static bool DoesODFExist(const char* name){return strstr(name,"vrv_armory_")!=nullptr;}
static bool GetAllGameObjectHandles(size_t& count,Handle* out){count=0;for(const auto& o:objects){if(out)out[count]=o.first;++count;}return true;}
// T-910: the free empty scout is an unpiloted craft handed out of the
// Armory's front bay. A native Build order is not an Armory production path
// (the engine drops it even for the Armory's own stock items), so the bay
// spawn is the delivery.
static Handle BuildEmptyCraftNear(Handle bay,const char* odf,int team,float low,float high){
    ringLow=static_cast<int>(low);ringHigh=static_cast<int>(high);
    if(low==14.f && high==18.f && bayBlocked)return 0;
    ++spawned;
    Object scout=objects.at(bay);scout.config=odf;scout.kind="CLASS_WINGMAN";scout.team=team;scout.pilot=false;
    // public185 derives the race from the object's own CFG, not its parent
    // ODF or the nearby producer (native armorymines probe, T-872).
    scout.race=odf[0];
    const int h=100+made++;objects[h]=scout;return h;
}
static void VrvLog(const char*,...){}
class UnitOrders {public:int m_TurnCounter=0;vrv::armoryscouts::State m_ArmoryScouts;void FreeArmoryScouts(int);};
namespace vrv { namespace satrts { static void KeepProductionSelection(){} static void RestoreProductionSelection(){} } }
#include "armory_scouts_impl.inc"
static void Check(bool pass,const char* why){++checks;if(!pass){std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
int main(){
    Check(vrv::armoryscouts::IsStock("ivrv_armory_i"),"race-preserving Armory alias recognized");
    Check(vrv::armoryscouts::IsStock("vrv_armory_i"),"legacy Armory stock still counts after load");
    Check(!vrv::armoryscouts::IsStock("fvrv_armory_i"),"mismatched race alias is not stock");
    Check(!vrv::armoryscouts::IsStock("vrv_armory_i_extra"),"prefix collisions are not stock");
    Check(!vrv::armoryscouts::IsStock("ivscoutm_vsr"),"recycler alias is not Armory stock");
    // T-910: an empty scout leaves through the Armory's front bay instead of
    // appearing in the open 25-50 m ring.
    {
        objects={{1,Object()}};made=0;world=0;spawned=0;placed=0;bayBlocked=false;UnitOrders orders;
        orders.m_TurnCounter=0;orders.FreeArmoryScouts(10);
        Check(spawned==1 && placed==1,"a new Armory hands its empty scout out of the bay");
        Check(ringLow==14 && ringHigh==18,"the bay spawn ring hugs the building");
        Check(std::fabs(objects[100].pos.x)<0.01f && std::fabs(objects[100].pos.z-16.f)<0.01f,
            "the launched scout stands at the Armory's front bay");
    }
    {
        objects={{1,Object()}};made=0;world=0;spawned=0;placed=0;bayBlocked=true;UnitOrders orders;
        orders.m_TurnCounter=0;orders.FreeArmoryScouts(10);
        Check(spawned==1 && placed==0 && ringLow==25 && ringHigh==50,
            "a blocked bay falls back to the nearby spawn");
    }
    for(int tps:{10,20,30,60})for(char race:{'i','f','e','c'}) {
        objects={{1,Object()}};objects[1].race=race;made=0;world=0;bayBlocked=false;UnitOrders orders;
        Object recyclerEmpty;recyclerEmpty.config="ivscout_vsr";recyclerEmpty.kind="CLASS_WINGMAN";
        for(int i=0;i<10;++i)objects[10+i]=recyclerEmpty;
        for(int second=0;second<300;++second){orders.m_TurnCounter=second*tps;orders.FreeArmoryScouts(tps);}
        Check(made==1,"new Armory immediately supplies its bonus scout; recycler empties are independent");
        for(int n=1;n<=6;++n){orders.m_TurnCounter=n*300*tps;orders.FreeArmoryScouts(tps);}
        Check(made==5,"five free nearby Armory empties are the cap");
        Check(objects[100].race==race && objects[100].config.find("vrv_armory_")!=std::string::npos && !objects[100].pilot,"native empty build preserves race and Armory provenance");
        objects[100].pilot=true;orders.m_TurnCounter=2100*tps;orders.FreeArmoryScouts(tps);Check(made==6,"boarding an Armory empty frees one stock slot");
        objects[101].pos.x=500;orders.m_TurnCounter=2400*tps;orders.FreeArmoryScouts(tps);Check(made==7,"a scout outside the local stock radius no longer consumes a slot");
        objects.erase(102);world=1;orders.m_TurnCounter=2700*tps;orders.FreeArmoryScouts(tps);Check(made==7,"prediction world never creates duplicate scouts");
        world=0;orders.FreeArmoryScouts(tps);Check(made==8,"destroyed stock is replenished on a later period");
        std::vector<int> bytes;auto write=[&](int* p,int n){bytes.insert(bytes.end(),p,p+n);return true;};
        Check(orders.m_ArmoryScouts.TransferState(false,write),"Armory timer serializes");
        vrv::armoryscouts::State joined;size_t cursor=0;auto read=[&](int* p,int n){if(cursor+n>bytes.size())return false;std::copy_n(bytes.data()+cursor,n,p);cursor+=n;return true;};
        Check(joined.TransferState(true,read) && cursor==bytes.size() && joined.timers[0].next==orders.m_ArmoryScouts.timers[0].next,"load/join preserves the exact remaining cooldown");
        joined.ConvertHandles([](int h){return h+200;});Check(joined.timers[0].handle==201,"join converts the producer handle");
        const int before=made;objects[1].team=2;orders.m_TurnCounter=2701*tps;orders.FreeArmoryScouts(tps);
        Check(made==before,"capturing an existing Armory does not grant another construction bonus");
    }
    std::printf("PASS: %d production Armory scout cadence, race, cap, bay delivery, ownership and save/join checks\n",checks);
}
