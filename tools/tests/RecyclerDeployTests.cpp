#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include <vector>
#include "RecyclerDeploy.h"

struct Body {
    std::string race="ISDF",kind="CLASS_RECYCLERVEHICLE";
    int team=1,command=CMD_NONE;
    bool alive=true,deployed=false,player=false;
};
static std::map<Handle,Body> bodies;
static std::vector<Handle> ordered;
static int world,checks;
static void Check(bool ok,const char *label) {
    ++checks;if(!ok) {std::fprintf(stderr,"FAIL: %s\n",label);std::exit(1);}
}
int GetCurWorld() {return world;}
bool IsAround(Handle h) {return bodies.count(h)!=0;}
bool IsAlive2(Handle h) {return bodies.at(h).alive;}
bool IsPlayer(Handle h) {return bodies.at(h).player;}
bool IsDeployed(Handle h) {return bodies.at(h).deployed;}
void GetObjInfo(Handle h,int,char *out) {strcpy_s(out,64,bodies.at(h).kind.c_str());}
int GetTeamNum(Handle h) {return bodies.at(h).team;}
void SetCommand(Handle h,int command,int priority) {
    Check(command==CMD_DEPLOY && priority==0,"explicit request enters native placement at player priority");
    ordered.push_back(h);bodies.at(h).command=command;
}
static void Reset() {bodies.clear();ordered.clear();world=0;}
static void Add(Handle h,int team=1) {Body body;body.team=team;bodies.emplace(h,body);}
int main() {
    for(const char *race:{"ISDF","Scion","Hadean","Cerberi"}) {
        Reset();Add(1);bodies[1].race=race;
        Check(vrv::recycler::Vehicle(1) && ordered.empty(),"selection eligibility never deploys the recycler");
        Check(vrv::recycler::Request(1,{1})==1 && ordered==std::vector<Handle>{1},"every race accepts one explicit deployment order");
        Check(!bodies[1].deployed,"VRV leaves actual placement and terrain clearance to the engine");
    }
    Reset();Add(1);bodies[1].kind="CLASS_RECYCLERVEHICLEH";
    Check(vrv::recycler::Request(1,{1})==1,"hover recycler uses the same explicit command");
    for(int w:{1,2}) {
        Reset();Add(1);world=w;
        Check(vrv::recycler::Request(1,{1})==0 && ordered.empty(),"visual worlds cannot issue simulation deployment");
    }
    for(int command:{CMD_NONE,CMD_STOP,CMD_GO,CMD_FOLLOW,CMD_ATTACK}) {
        Reset();Add(1);bodies[1].command=command;
        Check(ordered.empty(),"idle, Hold and existing movement never trigger implicit deployment");
        Check(vrv::recycler::Request(1,{1})==1,"player can choose when the recycler starts deployment");
        bodies[1].command=CMD_STOP;
        Check(ordered.size()==1,"a cancelled/rejected request has no VRV retry timer");
    }
    Reset();Add(1);Add(2,2);
    Check(vrv::recycler::Request(1,{1,2})==0 && ordered.empty(),"foreign unit rejects the captured selection atomically");
    for(int team:{0,MAX_TEAMS}) Check(vrv::recycler::Request(team,{1})==0,"invalid team is rejected");
    Check(vrv::recycler::Request(1,{})==0 && vrv::recycler::Request(1,{0})==0,"empty/stale selections are valid no-ops");
    for(int invalid=0;invalid<4;++invalid) {
        Reset();Add(1);Add(2);
        if(invalid==0) bodies[2].alive=false;
        if(invalid==1) bodies[2].player=true;
        if(invalid==2) bodies[2].deployed=true;
        if(invalid==3) bodies[2].kind="CLASS_WINGMAN";
        Check(vrv::recycler::Request(1,{1,2})==0 && ordered.empty(),"dead, occupied, deployed and non-recycler selections have no partial effects");
    }
    Reset();Add((9<<20)|7);Add((2<<20)|3);Add((4<<20)|11);
    Check(vrv::recycler::Request(1,{(9<<20)|7,(2<<20)|3,(4<<20)|11,(2<<20)|3})==3,"duplicates are dispatched once");
    std::vector<unsigned> left;for(Handle h:ordered) left.push_back(static_cast<unsigned>(h)&0xfffff);
    Reset();Add((1<<20)|11);Add((8<<20)|3);Add((3<<20)|7);
    vrv::recycler::Request(1,{(1<<20)|11,(8<<20)|3,(3<<20)|7});
    std::vector<unsigned> right;for(Handle h:ordered) right.push_back(static_cast<unsigned>(h)&0xfffff);
    Check(left==right && left==std::vector<unsigned>({3,7,11}),"MPI remapping preserves deterministic selected-unit order");
    std::printf("PASS: %d explicit recycler deployment checks.\n",checks);
}
