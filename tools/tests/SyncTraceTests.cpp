#include <ScriptUtils.h>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
static int checks=0,reads=0;
static bool marker=false;
static std::string output;
static std::vector<Handle> objects;
static void Check(bool ok,const char* what) {++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",what);std::exit(1);}}
bool DoesFileExist(const char*) {return marker;}
bool GetAllGameObjectHandles(size_t& count,Handle* out) {
    ++reads;count=objects.size();if(out) for(size_t i=0;i<count;++i) out[i]=objects[i];return true;
}
bool IsAround(Handle h) {++reads;return h!=0;}
bool IsCraftOrPerson(Handle h) {++reads;return h!=99;}
void GetPosition(Handle h,Vector& p) {++reads;p=Vector(float(h&0xfffff),2,3);}
void GetPosition(Handle h,Matrix& p) {GetPosition(h,p.posit);p.right=Vector(1,0,0);p.up=Vector(0,1,0);p.front=Vector(0,0,1);}
Vector GetVelocity(Handle) {++reads;return Vector(1,0,0);}
Vector GetOmega(Handle) {++reads;return Vector();}
Handle GetTarget(Handle) {++reads;return 0;}
Vector GetCurrentCommandWhere(Handle) {++reads;return Vector(5,6,7);}
int GetTeamNum(Handle) {++reads;return 1;}
float GetHealth(Handle) {++reads;return 0.5f;}
float GetAmmo(Handle) {++reads;return 0.25f;}
long GetMaxAmmo(Handle) {++reads;return 2000;}
long GetWeaponMask(Handle) {++reads;return 5;}
float TerrainFindFloor(float,float) {++reads;return 1.5f;}
bool GetObjInfo(Handle,int,char* out) {++reads;std::snprintf(out,64,"ivscout");return true;}
int GetCurrentCommand(Handle) {++reads;return 2;}
Handle GetCurrentWho(Handle) {++reads;return (8<<20)|42;}
void VrvLog(const char* format,...) {
    char text[200000];va_list args;va_start(args,format);std::vsnprintf(text,sizeof(text),format,args);va_end(args);output+=text;
}
#include "SyncTrace.h"
// Execute the real native boundary with read-only SDK and network-motion
// shims, so an offline early return cannot hide behind observer-only tests.
static bool network=false;
static int nativeWorld=0,nativeTurn=30,worldReads=0,networkMotion=0;
static bool IsNetworkOn() {return network;}
int GetCurWorld() {++worldReads;return nativeWorld;}
static unsigned char* GetModuleHandleW(void*) {return nullptr;}
namespace vrv {
namespace physics {inline int NativeJetTurn(unsigned char*) {++worldReads;return nativeTurn;}}
namespace hover {inline void PredictWorld(int,int) {++networkMotion;}}
namespace motion {
enum class Phase {World};
struct Scope {Scope(Phase,int,int) {}};
inline void SampleWorld(int,int) {++networkMotion;}
}
}
static void UpdateClassicWrecks() {++networkMotion;}
static void UpdatePredictedClassicWrecks() {++networkMotion;}
#include "sync_boundary_impl.inc"
int main() {
    using namespace vrv::sync;
    Initialize();Observe(0,30);
    Check(reads==0 && output.empty(),"disabled synchronization observation performs no SDK reads or output");
    marker=true;Initialize();output.clear();objects={(3<<20)|8,(5<<20)|7,99,0};
    Observe(1,30);Observe(2,30);Observe(0,31);
    Check(reads==0 && output.empty(),"prediction worlds and unscheduled turns cannot enter peer comparisons");
    Observe(0,30);const std::string first=output;
    Check(first.find("seq=7")<first.find("seq=8"),"native enumeration is normalized by shared sequence");
    Check(first.find("who=42")!=std::string::npos && first.find("units=2 truncated=0")!=std::string::npos,
        "targets use shared sequence and the frame states its exact coverage");
    const int before=reads;Observe(0,30);
    Check(reads==before && output==first,"duplicate world-boundary callbacks do not repeat a frame");
    Initialize();output.clear();objects={0,99,(9<<20)|7,(8<<20)|8};Observe(0,30);
    Check(output==first,"different local slots and reversed enumeration preserve the complete authoritative record");
    Initialize();output.clear();objects.clear();for(int i=1;i<=300;++i) objects.push_back((1<<20)|i);
    Observe(0,60);
    Check(output.find("units=256 truncated=1")!=std::string::npos,"large worlds disclose the fixed observation bound");
    Initialize();output.clear();objects.clear();frames=1799;Observe(0,90);const int lastReads=reads;
    Observe(0,120);
    Check(frames==1800 && reads==lastReads,"the session frame budget stops all further native reads");
    Initialize();output.clear();objects={(3<<20)|7};NativeWorldMotion();
    Check(output.find("SyncTrace frame nativeTurn=30")!=std::string::npos && networkMotion==0,
        "enabled offline boundary records unit state without entering network motion");
    Check(output.find("weaponMask=5 ammoMax=2000 ground=1.5")!=std::string::npos,
        "unit records expose firing mask, ammo capacity and terrain height");
    network=true;Initialize();output.clear();NativeWorldMotion();
    Check(output.find("SyncTrace frame nativeTurn=30")!=std::string::npos && networkMotion==3,
        "network boundary keeps prediction, wreck and motion sampling alongside observation");
    network=false;marker=false;Initialize();output.clear();const int inactiveReads=reads;worldReads=0;
    NativeWorldMotion();
    Check(reads==inactiveReads && worldReads==0 && output.empty(),
        "disabled offline boundary performs no additional unit or world-clock reads");
    std::printf("PASS: %d authoritative synchronization observer checks.\n",checks);
}
