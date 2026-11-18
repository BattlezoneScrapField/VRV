#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
using Handle=int;
enum {Get_CFG};
struct Object {std::string cfg;bool alive=true,craft=true,pilot=false,player=false;};
static std::map<int,Object> objects;
static int world=0,removed=0,checks=0;static bool network=false,editing=true;
int GetCurWorld(){return world;}bool IsNetworkOn(){return network;}bool IFace_IsActive(const char*){return editing;}
bool IsAround(int h){return objects.count(h) && objects[h].alive;}bool IsCraftButNotPerson(int h){return objects[h].craft;}
bool GetObjInfo(int h,int,char* cfg){strcpy_s(cfg,64,objects[h].cfg.c_str());return true;}
bool IsPlayer(int h){return objects[h].player;}bool HasPilot(int h){return objects[h].pilot;}
void RemovePilotAI(int h){++removed;objects[h].pilot=false;}
#include "EditorCameraPodsHost.h"
static void Check(bool ok,const char* why){++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
int main(){using namespace vrv::editorpods;
    for(char race:{'i','f','e'}){
        objects[1]={Alias(race)+".odf:1"};Add(1);objects[1].pilot=true;
        const int before=removed;editing=false;Tick();editing=true;
        Check(removed==before+1 && !HasPilot(1),"a placed alias becomes empty after construction, even after leaving the editor");
        Tick();Check(removed==before+1,"the empty craft is processed only once");
    }
    const int baseline=removed;
    objects[1]={Alias('i'),true,true,true,true};Add(1);Tick();Check(removed==baseline && HasPilot(1),"a human who already boarded is never removed");
    objects[1]={Alias('i'),true,true,true,false};Add(1);objects[1].cfg="ivcamr_vsr";Tick();Check(removed==baseline,"a replaced handle cannot affect a normal spectator pod");
    objects[1]={Alias('i'),true,true,true,false};world=1;Add(1);world=0;Tick();Check(removed==baseline,"prediction worlds do not queue cosmetic editor aliases");
    network=true;Add(1);Tick();network=false;Check(removed==baseline,"network games do not mutate craft through the editor helper");
    editing=false;Add(1);Tick();editing=true;Check(removed==baseline,"loading or building a pod outside editor placement leaves it alone");
    Add(1);pending.Clear();Tick();Check(removed==baseline,"mission reset clears pending placements");
    Check(!IsAlias("ivcamr_vsr") && !IsAlias("ivrv_cam_pod_fake") && !IsAlias(nullptr),"ordinary and malformed configurations are not editor aliases");
    std::printf("PASS: %d actual editor Camera Pod placement/emptying checks\n",checks);
}
