#include "AiJet.h"
#include "JetPhysics.h"
#include "TerrainEscape.h"
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <limits>
#include <cstring>
using namespace vrv;
using Handle=int;
struct Vector {float x=0,y=0,z=0;Vector(float X=0,float Y=0,float Z=0):x(X),y(Y),z(Z){}};
struct Matrix {Vector posit,up{0,1,0};};
enum {CMD_NONE,CMD_GO,CMD_ATTACK,CMD_FOLLOW,CMD_HUNT,CMD_STOP,CMD_DEFEND,CMD_PATROL,CMD_FORMATION};
static Matrix fixturePose;
static Vector fixtureSpeed,fixtureOmega,targetPosition{60,35,0},nearPosition{60,35,0};
static int fixtureNearest=2; // handle 4: a separate enemy near the craft
static int fixtureCommand=CMD_ATTACK,omegaWrites=0,fixtureTerrain=0;
static bool fixtureVisible=true,fixtureFriendly=false;
static const char* fixtureClass="CLASS_WINGMAN";
static const char* fixtureCfg="scout";
static bool fixtureAssault=false,fixtureCanAttack=true;
static float fixtureForward=30;
static int fixtureObjectCount=1,collisionReads=0;
static bool changedObstacle=false;
enum {Get_GOClass,Get_CFG};
static const char* fixtureTargetClass=nullptr;
static bool GetObjInfo(Handle h,int field,char* out) {
    const char* cls=(h==2 && fixtureTargetClass)?fixtureTargetClass:fixtureClass;
    const char* cfg=h>=3?(changedObstacle && h==3?"new_obstacle":h%2?"obstacle_a.odf:1":"obstacle_b.odf:2"):fixtureCfg;
    strcpy_s(out,64,field==Get_GOClass?cls:cfg);return true;
}
static bool GetODFStringInherited(const char*,const char*,const char* key,char* out,size_t size) {
    if(!strcmp(key,"isAssault")) {strcpy_s(out,size,fixtureAssault?"true":"false");return true;}
    if(!strcmp(key,"canAttack")) {strcpy_s(out,size,fixtureCanAttack?"true":"false");return true;}
    if(!strcmp(key,"velocForward")) {sprintf_s(out,size,"%f",fixtureForward);return true;}
    if(!strcmp(key,"collisionRadius")) {++collisionReads;return false;}
    return false;
}
static bool fixtureBuilding=false; // every neighbouring hull (handles 3 and up)
static bool IsBuilding(Handle h) {return h>=3 && fixtureBuilding;}
static bool IsCraftOrPerson(Handle) {return true;}
static int GetCurrentCommand(Handle) {return fixtureCommand;}
static void GetPosition(Handle,Matrix& out) {out=fixturePose;}
static Vector GetPosition(Handle h) {return h==4?nearPosition:targetPosition;}
static Vector GetVelocity(Handle h) {return h==1?fixtureSpeed:Vector();}
static Vector GetOmega(Handle) {return fixtureOmega;}
static void SetOmega(Handle,Vector v) {fixtureOmega=v;++omegaWrites;}
static int GetTeamNum(Handle h) {return h==1?1:2;}
// The craft's own engine target and its order's target (T-824).
static Handle fixtureEngineTarget=2,fixtureWho=0;
static Handle GetTarget(Handle) {return fixtureEngineTarget;}
static Handle GetCurrentWho(Handle) {return fixtureWho;}
static Handle GetNearestEnemy(Handle,bool,bool,float) {return fixtureNearest;}
static bool IsAround(Handle h) {return h!=0;}
static bool IsAlive2(Handle h) {return h!=0;}
static bool IsPlayer(Handle) {return false;}
static bool IsTeamAllied(int,int) {return fixtureFriendly;}
static bool IsVisibleTo(Handle,int) {return fixtureVisible;}
static bool fixtureDeployed=false;
static bool IsDeployed(Handle) {return fixtureDeployed;}
static Vector GetCurrentCommandWhere(Handle) {return targetPosition;}
static float Vrv185GetGravity() {return 12.5f;}
static int GetCurWorld() {return 0;}
static void VrvLog(const char*,...) {}
static float TerrainFindFloor(float x,float) {return fixtureTerrain==1 && x>30?15.0f:0.0f;}
static bool GetAllGameObjectHandles(size_t& count,Handle* out) {
    count=static_cast<size_t>(fixtureObjectCount);if(out)for(int i=0;i<fixtureObjectCount;++i)out[i]=i+1;return true;
}
static int fixtureTurn=1;
static double fixtureTime=1.0;
static void* GetModuleHandleW(const wchar_t*) {return nullptr;}
static double GetTime() {return fixtureTime;}
namespace vrv {namespace physics {inline unsigned char* JetActor(int) {return reinterpret_cast<unsigned char*>(100);} inline int NativeJetTurn(unsigned char*) {return fixtureTurn;}}}
#include "AiJetHost.h"
static int checks=0;
static void Check(bool ok,const char* what) {++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",what);std::exit(1);}}
int main() {
    auto rules=JetBoost::DefaultRules();
    aijet::Situation s;s.position={0,3,0};s.goal={65,18,0};s.velocity={10,0,0};s.gravity=12.5f;
    auto flat=[](float,float){return 0.0f;};
    auto ledge=[](float x,float){return x>30?15.0f:0.0f;};
    auto plan=aijet::Choose(s,rules,ledge);
    Check(!plan.launch,"a reachable ledge retains the ground detour instead of automatic wall climbing");
    s.combat=true;
    Check(!aijet::Choose(s,rules,ledge).launch,"a target on a raised ledge cannot turn a blocked route into a Jet hop");
    s.goal={65,3,0};
    Check(!aijet::Choose(s,rules,[](float x,float){return x>30 && x<45?15.0f:0.0f;}).launch,
        "a target beyond a low wall cannot trigger terrain jumping even with a flat landing");
    s.combat=false;
    s.goal={65,3,0};Check(!aijet::Choose(s,rules,flat).launch,"ordinary flat travel saves Jet");
    s.goal={60,35,0};s.combat=true;
    plan=aijet::Choose(s,rules,flat);
    Check(plan.launch,"counter an elevated player using the configured full burn");
    Check(plan.landingTime>rules.burn*0.1f,"landing is inspected after the full burn");
    Check(std::hypot(plan.tilt.x,plan.tilt.z)<=0.341f,"thrust direction stays inside the legal attitude envelope");
    s.goal={70,3,0};s.velocity={0,0,0};s.obstacles={{{25,3,0},7.5f}};
    Check(!aijet::FireClear(s.position,s.goal,s.obstacles,flat),"an ally ahead blocks the original firing line");
    Check(aijet::Choose(s,rules,flat).launch,"Jet exposes a checked firing line above a friendly blocker");
    s.obstacles={{{12,15,0},18}};
    Check(!aijet::Choose(s,rules,flat).launch,"an overhead roof rejects a firing-line jump");
    // T-863: scouts sharing one target screen each other. A hop that sees the
    // target only from mid-air lands back behind the same hull: no launch.
    s.obstacles={{{5,3,0},7.5f}};
    Check(!aijet::FireClear(s.position,s.goal,s.obstacles,flat),"a wingman right ahead screens the firing line");
    Check(!aijet::Choose(s,rules,flat).launch,"a hop that lands still screened never launches (the attack-hop-attack loop)");
    // The side hop lands ~30 m off the line; a screen there ends it behind
    // cover again (pre-T-863 code launched this one).
    s.goal={30,3,0};s.obstacles={{{20,3,-3},4}};
    Check(!aijet::FireClear(s.position,s.goal,s.obstacles,flat),"a structure beside the line screens the firing line");
    Check(!aijet::Choose(s,rules,flat).launch,"a clear-shot hop must land with the firing line clear, not only see it in mid-air");
    s.goal={70,3,0};
#ifndef AIJET_PRE_T863
    s.obstacles={{{5,3,0},7.5f,false}};
    Check(aijet::FireClear(s.position,s.goal,s.obstacles,flat),"another craft in the line does not screen it");
    Check(aijet::Choose(s,rules,flat).why==aijet::NoUse,"another craft in the firing line is no reason to hop");
#endif
    s.obstacles.clear();s.velocity={10,0,0};
    auto strong=rules;strong.thrust=80;strong.burn=30;
    s.goal={0,100,0};s.velocity={0,0,0};
    Check(aijet::Choose(s,strong,flat).launch,"long configured burns inspect their complete high-power flight instead of a fixed short horizon");
    s.goal={60,300,0};s.velocity={10,0,0};
    s.goal.y=300;Check(!aijet::Choose(s,rules,flat).launch,"unreachable airborne target never causes futile launches");
    s.goal={65,18,0};s.combat=false;
    Check(!aijet::Choose(s,rules,[](float x,float){return x>10?150.0f:0.0f;}).launch,"reject an impenetrable wall in the launch arc");
    Check(!aijet::Choose(s,rules,[](float x,float){return x>10?-150.0f:0.0f;}).launch,"reject a canyon fall after leaving a bridge");
    Check(!aijet::Choose(s,rules,[](float,float){return std::numeric_limits<float>::quiet_NaN();}).launch,"invalid fixtureTerrain fails closed");
    auto weak=rules;weak.thrust=10;Check(!aijet::Choose(s,weak,ledge).launch,"weak settings cannot borrow extra lift");
    auto off=rules;off.on=false;Check(!aijet::Choose(s,off,ledge).launch,"global Jet Off blocks AI launches");
    s.position.y=45;Check(!aijet::Choose(s,rules,flat).launch,"a falling craft does not chain navigation boosts");
    auto tilted=aijet::Angular({0,1,0},{0.3f,0,0},{0,1.2f,0},0.05f);
    Check(tilted.z<0 && tilted.y==1.2f,"gradual bank tilts thrust towards the goal and preserves native yaw");
    JetBoost::State state;JetBoost::Reset(state);rules.latch=true;
    float total=0;for(int i=0;i<12;++i) total+=jet::Advance(state,i==0,50000,rules);
    Check(std::fabs(total-36)<0.001f && state.burnLeft==0 && state.coolLeft==10000000,"full legal thrust and cooldown: no AI fuel cheat");
    Check(jet::Advance(state,true,50000,rules)==0,"cooldown refuses another tactical launch");
    jet::physicsStates.Clear();JetBoost::Reset(state);
    jet::physicsStates.Restore(100,1,state);jet::physicsStates.Tilt(100,1,{0.2f,0,-0.1f});
    jet::physicsStates.Copy(200,1,100,1);
    const auto copy=jet::physicsStates.Tilt(200,1);
    Check(copy.x==0.2f && copy.z==-0.1f,"prediction copies the chosen bank with fuel state");
    fixturePose.posit={0,3,0};fixtureSpeed={10,0,0};targetPosition={60,35,0};
    Check(aijet::Control(1,100,state,rules,true,50000),"production host chooses an airborne counter");
    for(int command:{CMD_GO,CMD_FOLLOW,CMD_FORMATION}) {
        fixtureCommand=command;
        Check(!aijet::Control(1,100,state,rules,true,50000),"ordinary movement keeps its ground route even with a visible elevated target");
    }
    fixtureCommand=CMD_ATTACK;fixtureTerrain=1;targetPosition={65,18,0};
    Check(!aijet::Control(1,100,state,rules,true,50000),"production host refuses to jump towards a target on a hillside");
    fixtureTerrain=0;targetPosition={60,35,0};
    fixtureCommand=CMD_DEFEND;
    Check(aijet::Control(1,100,state,rules,true,50000),"a defending hover can counter a visible airborne enemy without losing its guard order");
    fixtureCommand=CMD_PATROL;
    Check(aijet::Control(1,100,state,rules,true,50000),"a patrolling hover can counter an airborne enemy too");fixtureCommand=CMD_ATTACK;
    Check(!aijet::Control(1,100,state,rules,false,50000),"AI uses Jet Off is immediate");
    fixtureClass="CLASS_ASSAULTHOVER";Check(!aijet::Control(1,100,state,rules,true,50000),"heavy hover units cannot use Jet");
    fixtureClass="CLASS_TRACKED";Check(!aijet::Control(1,100,state,rules,true,50000),"tracked heavy tanks cannot use Jet");fixtureClass="CLASS_WINGMAN";
    fixtureCfg="assault:1";fixtureAssault=true;
    Check(!aijet::Eligible(1),"an inherited assault flag excludes even a hover class with a runtime suffix");fixtureAssault=false;
    fixtureCfg="slow_hover";fixtureForward=15;
    Check(!aijet::Eligible(1),"a slow heavy hover is excluded without an assault class name");fixtureForward=30;
    fixtureCfg="worker_hover";fixtureCanAttack=false;
    Check(!aijet::Eligible(1),"noncombat hover workers do not acquire Jet");fixtureCanAttack=true;fixtureCfg="scout";
    hover::jetProtected.insert(1);
    Check(!aijet::Control(1,100,state,rules,true,50000),"Hover Aces retain exclusive flight ownership");hover::jetProtected.clear();
    fixtureCommand=CMD_STOP;Check(!aijet::Control(1,100,state,rules,true,50000),"Hold/Stop never becomes an automatic attack run");fixtureCommand=CMD_ATTACK;
    // T-824: an Attack order's target the craft is not shooting at and its
    // team does not see; then the same enemy as the craft's own engine target.
    fixtureVisible=false;fixtureEngineTarget=0;fixtureWho=2;
    const int blindBefore=aijet::auditTeamBlind[1];
    Check(!aijet::Control(1,100,state,rules,true,50000) && aijet::auditTeamBlind[1]==blindBefore+1,
        "AI does not fly towards an unseen enemy it is not fighting, and the audit counts it blind under its team");
    fixtureEngineTarget=2;fixtureWho=0;
    Check(aijet::Control(1,100,state,rules,true,50000),"a craft whose own engine target is the enemy sees it even when its team's sight bit reads 0");
    fixtureVisible=true;
    fixtureFriendly=true;Check(!aijet::Control(1,100,state,rules,true,50000),"an allied target cannot trigger a counterattack");fixtureFriendly=false;
    // Scion game 10.11.2026: plan targets 380-1200 m away, not one launch.
    targetPosition={600,35,0};
    Check(!aijet::Control(1,100,state,rules,true,50000),"a plan target across the map alone is no reason to jump");
    Check(aijet::auditCounts[aijet::Far]>0,"the audit names a target beyond 220 m");
    fixtureNearest=4;
    Check(aijet::Control(1,100,state,rules,true,50000),"a visible elevated enemy in reach replaces the plan target across the map");
    fixtureVisible=false;
    Check(!aijet::Control(1,100,state,rules,true,50000),"an unseen near enemy does not replace it");fixtureVisible=true;
    Check(aijet::auditCounts[aijet::AuditBlind]>0,"the audit names a fight without a visible enemy");
    fixtureNearest=2;targetPosition={60,35,0};
    Check(aijet::auditCounts[aijet::Launched]>0 && aijet::auditCounts[aijet::AuditOff]>0 && aijet::auditCounts[aijet::AuditOrder]>0,
        "the audit counts launches, AI Jet Off and orders without a fight");
    // T-814: a computer Scion morphs to fight; its assault form is a hover.
    fixtureClass="CLASS_MORPHTANK";fixtureCfg="fvsent_vsr:3";fixtureDeployed=true;
    const int morphedBefore=aijet::auditMorphedChecks,morphedLaunches=aijet::auditMorphedLaunches;
    const int teamBefore=aijet::auditTeamChecks[1],teamLaunches=aijet::auditTeamLaunches[1];
    Check(aijet::Control(1,100,state,rules,true,50000),"a morphed Scion craft counters an elevated enemy with Jet");
    Check(aijet::auditMorphedChecks==morphedBefore+1 && aijet::auditMorphedLaunches==morphedLaunches+1 &&
        aijet::auditTeamChecks[1]==teamBefore+1 && aijet::auditTeamLaunches[1]==teamLaunches+1,"the audit counts the morphed launch under its team");
    fixtureDeployed=false;
    Check(aijet::Control(1,100,state,rules,true,50000) && aijet::auditMorphedChecks==morphedBefore+1,"the same Scion unmorphed is a plain hover check");
    const int ineligibleBefore=aijet::auditIneligible,teamNow=aijet::auditTeamChecks[1];fixtureClass="CLASS_TRACKED";
    Check(!aijet::Control(1,100,state,rules,true,50000) && aijet::auditIneligible==ineligibleBefore+1 && aijet::auditTeamChecks[1]==teamNow,
        "craft that never qualify are counted apart from the checks");
    fixtureClass="CLASS_WINGMAN";fixtureCfg="scout";
    state.burnLeft=100000;state.burnTotal=600000;state.burnUsed=500000;
    Check(aijet::Control(1,100,state,rules,true,50000) && omegaWrites==1,"active burn uses physical angular velocity");
    jet::physicsStates.Restore(100,1,state);jet::physicsStates.Tilt(100,1,{0.2f,0,-0.1f});
    const auto saved=aijet::Capture();Check(saved.size()==1 && saved[0].state.burnLeft==100000,"save captures AI microsecond clocks");
    jet::physicsStates.Clear();aijet::Restore(saved[0]);JetBoost::State reloaded{};
    Check(jet::physicsStates.Read(100,1,reloaded) && reloaded.burnLeft==100000 && jet::physicsStates.Tilt(100,1).z==-0.1f,"restore retains full burn and direction");
    aijet::Vec escape;
    const auto slope=[](float x,float) {return (std::clamp)(x*1.5f,0.0f,100.0f);};
    Check(terrainescape::Find({20,33,0},escape,slope) && escape.x<20 && escape.y<30,"a scout stranded below a bridge exits downhill onto checked ground");
    Check(!terrainescape::Find({20,80,0},escape,slope),"a scout still falling is left to native physics");
    Check(!terrainescape::Find({0,3,0},escape,flat),"ordinary flat movement is never rerouted");
    const auto precipice=[](float x,float){return x<0?-150.0f:30.0f;};
    Check(!terrainescape::Find({2,33,0},escape,precipice),"a tempting downhill endpoint across a precipice is refused");
    fixtureObjectCount=42;fixtureCommand=CMD_ATTACK;fixturePose.posit={0,3,0};targetPosition={60,35,0};
    JetBoost::Reset(state);collisionReads=0;
    for(int i=0;i<40;++i) {++fixtureTurn;aijet::Control(1,100,state,rules,true,50000);}
    const int coldReads=collisionReads;
    for(int i=0;i<40;++i) {++fixtureTurn;aijet::Control(1,100,state,rules,true,50000);}
    std::printf("AI Jet obstacle definition reads: cold=%d, warm=%d (40 obstacles, 40 physics calls)\n",coldReads,collisionReads-coldReads);
    Check(coldReads==2 && collisionReads==coldReads,"native AI physics resolves missing obstacle radii once per hull type");
    changedObstacle=true;++fixtureTurn;aijet::Control(1,100,state,rules,true,50000);
    Check(collisionReads==coldReads+1,"a changed obstacle hull resolves its own definition instead of reusing handle data");
    // T-863 host: a structure at a ground target screens every line to it,
    // and no hop can clear it (refused in flight planning); a craft there,
    // still or moving, screens nothing, so no hop is even considered.
    fixtureObjectCount=3;targetPosition={60,3,0};JetBoost::Reset(state);fixtureBuilding=true;++fixtureTurn;
    const int refusedBefore=aijet::auditCounts[aijet::Flight],unusedBefore=aijet::auditCounts[aijet::NoUse];
    Check(!aijet::Control(1,100,state,rules,true,50000) && aijet::auditCounts[aijet::Flight]==refusedBefore+1,
        "a structure at the target asks for a clear-shot hop that cannot clear it: refused");
    fixtureBuilding=false;++fixtureTurn;
    Check(!aijet::Control(1,100,state,rules,true,50000) && aijet::auditCounts[aijet::NoUse]==unusedBefore+1 &&
        aijet::auditCounts[aijet::Flight]==refusedBefore+1,"a craft at the target does not screen: no tactic, no hop");
    fixtureObjectCount=1;targetPosition={60,35,0};
    // Pilot-last priority in AiJetHost: when GetTarget(ship) is an airborne CLASS_PERSON and a ground
    // non-pilot enemy exists via GetNearestEnemy (handle 4 at nearPosition), AI Jet switches to the
    // ground non-pilot enemy instead of launching after the airborne pilot.
    fixtureEngineTarget=2;fixtureNearest=4;
    targetPosition={60,35,0}; // airborne target
    nearPosition={-60,3,0};   // ground non-pilot enemy
    fixturePose={};fixturePose.posit={0,3,0};fixturePose.up={0,1,0};fixtureSpeed={10,0,0};fixtureCommand=CMD_ATTACK;
    fixtureTargetClass="CLASS_WINGMAN";JetBoost::Reset(state);++fixtureTurn;
    Check(aijet::Control(1,100,state,rules,true,50000),
        "AiJetHost launches against an airborne non-pilot craft target");
    fixtureTargetClass="CLASS_PERSON";JetBoost::Reset(state);++fixtureTurn;
    Check(!aijet::Control(1,100,state,rules,true,50000),
        "AiJetHost switches away from an airborne CLASS_PERSON target when a non-pilot enemy is nearby");
    fixtureTargetClass=nullptr;fixtureNearest=2;nearPosition={60,35,0};
    std::printf("PASS: %d AI Jet trajectory, native host, snapshot and bridge recovery checks.\n",checks);
}
