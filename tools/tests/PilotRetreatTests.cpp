#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <cmath>
#include <cstddef>
using Handle=int;
struct Vector {float x=0,y=0,z=0;Vector(float X=0,float Y=0,float Z=0):x(X),y(Y),z(Z){}};
struct Matrix {Vector right{1,0,0},up{0,1,0},front{0,0,1},posit{0,1,0};};
enum {CMD_NONE,CMD_RECYCLE,CMD_GO,CMD_ATTACK,CMD_STOP};
enum ObjectInfoType {Get_GOClass,Get_CFG,Get_Weapon0Config,Get_Weapon1Config,Get_Weapon2Config,Get_Weapon3Config,Get_Weapon4Config,
    Get_Weapon0GOClass,Get_Weapon1GOClass,Get_Weapon2GOClass,Get_Weapon3GOClass,Get_Weapon4GOClass};
static const int DLL_TEAM_SLOT_RECYCLER=1;
static Handle fixturePilot=1,fixtureRecycler=3,fixtureHome=3,fixtureEnemy=6,fixtureSlot=3;
static int fixtureCommand=CMD_NONE,shots=0,checks=0,terrain=0,reads=0;
static bool player=false,person=true,alive=true,homeAlive=true,allied=false,aimed=false;
static int enemyTeam=2;static Handle gone=0;
static long mask=1;
static Matrix fixturePose;
static Vector fixtureBase{0,1,200},fixtureTarget{0,1,-40},fixtureVelocity;
static bool IsPlayer(Handle h){return h==fixturePilot && player;}
static bool IsPerson(Handle h){return h==fixturePilot && person;}
static bool IsAlive2(Handle h){return h && h!=gone && (h!=fixturePilot || alive) && (h!=fixtureRecycler || homeAlive);}
static bool IsAround(Handle h){return h!=0;}
static int GetTeamNum(Handle h){return h==fixtureEnemy?enemyTeam:1;}
static int GetCurrentCommand(Handle){return fixtureCommand;}
static Handle GetCurrentWho(Handle){return fixtureHome;}
static Handle GetObjectByTeamSlot(int,int){return fixtureSlot;}
static void GetPosition(Handle,Matrix& out){out=fixturePose;}
static Vector GetPosition(Handle h){return h==fixtureRecycler?fixtureBase:fixtureTarget;}
static Vector GetVelocity(Handle){return fixtureVelocity;}
static float TerrainFindFloor(float,float z){return z>4?(terrain==1?20.f:terrain==2?-20.f:0.f):0.f;}
static long GetWeaponMask(Handle){return mask;}
static bool GetAllGameObjectHandles(size_t& count,Handle* data){
    const Handle all[]={fixturePilot,fixtureRecycler,fixtureEnemy};
    if(!data){count=3;return true;}
    if(count<3)return false;
    std::memcpy(data,all,sizeof(all));count=3;return true;
}
static bool IsTeamAllied(int,int){return allied;}
static bool GetObjInfo(Handle h,ObjectInfoType type,char* out){
    const char* text="";
    if(type==Get_GOClass)text=h==fixtureRecycler?"CLASS_RECYCLER":"CLASS_PERSON";
    else if(type==Get_CFG)text="enemy_ship.odf:2";
    else if(type==Get_Weapon0Config)text="rifle.odf:1";
    strcpy_s(out,64,text);return true;
}
static bool GetODFStringInherited(const char* file,const char*,const char* key,char* out,size_t size){
    ++reads;
    if(file && !strncmp(file,"stub",4))return false; // a stub names its body elsewhere
    const char* value=!strcmp(key,"aiRange")?"150":!strcmp(key,"ordName")?"round":
        !strcmp(key,"lifeSpan")?"2":!strcmp(key,"shotSpeed")?"60":nullptr;
    if(!value)return false;
    strcpy_s(out,size,value);return true;
}
static void FireAt(Handle,Handle,bool aim){++shots;aimed=aim;}
#include "PilotRetreat.h"
static void Check(bool ok,const char* text){++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",text);std::exit(1);}}
static bool Clear(const Vector&,const Vector&){return true;}
int main(){
    using namespace vrv::pilotretreat;
    Check(Definition("RIFLE.odf:5")=="rifle","native equipment suffixes share immutable definition cache");
    // The live state of a real ejection: no order, no destination, own team's
    // recycler slot. Combat takes over the shot only; the native walk stays.
    person=true;fixtureCommand=CMD_NONE;fixtureSlot=fixtureRecycler;fixtureHome=fixtureRecycler;
    Check(Control(fixturePilot,Clear) && shots==1 && aimed,"an ejected pilot with no order fires while its native walk goes on");
    Check(reason==kFIRED,"the accepted case reports its own reason code");
    fixtureSlot=0;Check(!Control(fixturePilot,Clear) && reason==kNO_RECYCLER,"without a live own recycler the pilot stays native");
    fixtureSlot=fixtureRecycler;
    // An explicit native order to the own recycler keeps working the same way.
    for(int command:{CMD_RECYCLE,CMD_GO}){
        fixtureCommand=command;Check(Control(fixturePilot,Clear),"a native recycle or go-to order to the recycler still fires");
    }
    for(int command:{CMD_ATTACK,CMD_STOP}){fixtureCommand=command;Check(!Control(fixturePilot,Clear),"manual and unrelated orders stay native");}
    fixtureCommand=CMD_NONE;
    fixtureCommand=CMD_GO;fixtureHome=fixtureEnemy;Check(!Control(fixturePilot,Clear),"a Go To a non-recycler destination is not a retreat anchor");
    fixtureHome=fixtureRecycler;fixtureCommand=CMD_NONE;
    const int warmed=reads;
    for(int i=0;i<10;++i)Check(Control(fixturePilot,Clear),"the same fight continues without a new order");
    Check(reads==warmed,"repeated native steps do not reopen weapon or missing collision-radius definitions");
    const int before=shots;
    player=true;Check(!Control(fixturePilot,Clear) && reason==kPLAYER,"player pilots keep their input");player=false;
    person=false;Check(!Control(fixturePilot,Clear) && reason==kNOT_PERSON,"craft and workers do not acquire pilot retreat");person=true;
    alive=false;Check(!Control(fixturePilot,Clear) && reason==kNOT_ALIVE,"a dead pilot does not fire");alive=true;
    homeAlive=false;Check(!Control(fixturePilot,Clear) && reason==kNO_RECYCLER,"a destroyed recycler cannot be a retreat anchor");homeAlive=true;
    fixtureBase.z=20;Check(!Control(fixturePilot,Clear) && reason==kARRIVED,"the final recycler approach finishes without combat distraction");fixtureBase.z=200;
    fixtureVelocity.y=-10;Check(!Control(fixturePilot,Clear) && reason==kFALLING,"a falling pilot does not fight as though grounded");fixtureVelocity.y=0;
    terrain=1;Check(!Control(fixturePilot,Clear) && reason==kLEG,"a wall returns movement to native pathfinding");
    terrain=2;Check(!Control(fixturePilot,Clear) && reason==kLEG,"a cliff cannot become a shortcut during firing");terrain=0;
    Check(!Control(fixturePilot,[](const Vector&,const Vector&){return false;}) && reason==kBLOCKED,"a blocked local retreat leg is left to the native planner");
    int segments=0;
    Check(!Control(fixturePilot,[&](const Vector&,const Vector&){return ++segments==1;}) && reason==kNO_LINE,"an intervening object prevents friendly or blind fire");
    // The engine's per-team visibility bit read 0 for every enemy in the live
    // probe, so the shot must not depend on it; the line below still can stop it.
    allied=true;Check(!Control(fixturePilot,Clear),"an allied target is not fired on");allied=false;
    enemyTeam=0;Check(!Control(fixturePilot,Clear),"neutral targets are not enemies");enemyTeam=2;
    fixtureTarget.z=-221;Check(!Control(fixturePilot,Clear) && reason==kNO_TARGET,"an enemy beyond the pilot's sight is not scanned");
    fixtureTarget.z=-199;fixtureTarget.y=200;Check(!Control(fixturePilot,Clear) && reason==kTOO_FAR,"a target far above the ground is out of the shot");fixtureTarget.y=1;fixtureTarget.z=-40;
    mask=0;Check(!Control(fixturePilot,Clear) && reason==kNO_WEAPON,"an unarmed pilot continues home");mask=1;
    Check(shots==before,"every refused situation leaves the trigger to the native pilot");
    {
        // A known turn bounds the per-substep physics hook (T-820).
        const int fired=shots;const unsigned scanned=scans;
        Check(Control(fixturePilot,Clear,0,8) && shots==fired+1,"a decision turn fires");
        Check(!Control(fixturePilot,Clear,0,8) && reason==kWAIT && shots==fired+1,"later substeps of the same turn reuse the decision");
        Check(!Control(fixturePilot,Clear,0,9) && reason==kWAIT && scans==scanned+1,"turns between decisions do no work");
        const Handle first=fixturePilot;fixturePilot=2;
        Check(Control(fixturePilot,Clear,0,8) && scans==scanned+1,"every pilot of one world and turn shares one object scan");
        Check(Control(fixturePilot,Clear,1,8) && scans==scanned+2,"another world keeps its own scan");
        fixturePilot=first;
        Check(Control(fixturePilot,Clear,0,12) && scans==scanned+3,"the next decision turn scans again");
        homeAlive=true;const Handle enemy=fixtureEnemy;
        Check(Control(fixturePilot,Clear,0,16),"a scanned enemy is fired on");
        gone=enemy;fixturePilot=4;
        Check(!Control(fixturePilot,Clear,0,16) && reason==kNO_TARGET,"an enemy gone since this turn's scan is not a target");
        gone=0;fixturePilot=first;
        const unsigned uncached=scans;Control(fixturePilot,Clear);Control(fixturePilot,Clear);
        Check(scans==uncached+2,"an unknown turn still decides on every call");
    }
    fixturePilot=-3;fixtureEnemy=-6;fixtureSlot=-3;fixtureRecycler=-3;fixtureHome=-3;Check(Control(fixturePilot,Clear),"negative native pilot and enemy handles remain valid");
    std::printf("PASS: %d native pilot retreat/fire policy checks.\n",checks);
}
