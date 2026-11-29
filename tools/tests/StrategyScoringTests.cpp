#include <cstdio>
#include <climits>
#include <cstring>
#include <initializer_list>
#include <vector>
using Handle=int;
using EjectKillRetCodes=int;
enum {MAX_TEAMS=16,DLLHandled,DoEjectPilot};
enum TEAMRELATIONSHIP {TEAMRELATIONSHIP_ENEMY,TEAMRELATIONSHIP_SAMETEAM,TEAMRELATIONSHIP_ALLIEDTEAM};
enum {Get_CFG,Get_GOClass};
struct CachedODFInfo {bool exists;int scrapCost;};
struct Object {int team=1,rawCost=40,score=0,kills=0,deaths=0;bool player=false,person=false;};
static Object objects[8];
static CachedODFInfo odf={true,40};
static bool haveCfg=true;
static int world,checks,failures,diagnostics;
static char TempMsgString[256];
static constexpr int MaxSpawnKillTime=15,ScoreDecrementForSpawnKill=500,ScoreForWinning=10000;
static int GetTeamNum(Handle h) {return objects[h].team;}
static bool IsPlayer(Handle h) {return objects[h].player;}
static bool IsPerson(Handle h) {return objects[h].person;}
static TEAMRELATIONSHIP GetTeamRelationship(Handle a,Handle b) {
    return objects[a].team==objects[b].team?TEAMRELATIONSHIP_SAMETEAM:
        objects[a].team==3?TEAMRELATIONSHIP_ALLIEDTEAM:TEAMRELATIONSHIP_ENEMY;
}
static int GetActualScrapCost(Handle h) {return objects[h].rawCost;}
static const CachedODFInfo *GetCachedODFInfo(const char *cfg) {return cfg && *cfg?&odf:nullptr;}
static bool GetObjInfo(Handle,int kind,char *out) {strcpy_s(out,64,kind==Get_CFG?(haveCfg?"ivscout_vsr":""):"CLASS_WINGMAN");return haveCfg;}
static void VrvLog(const char*,...) {++diagnostics;}
static void AddScore(Handle h,int delta) {objects[h].score+=delta;}
static void AddKills(Handle h,int delta) {objects[h].kills+=delta;}
static void AddDeaths(Handle h,int delta) {objects[h].deaths+=delta;}
static int GetKills(Handle h) {return objects[h].kills;}
static int GetCurWorld() {return world;}
static int GetLocalPlayerTeamNumber(){return 1;}
static bool IsTeamAllied(int a,int b){return a==b||a==3||b==3;}
namespace vrv { namespace hitmarker {
static int killedVictim=0, killedBy=0;
static void ObserveKill(int victim,int killer) {killedVictim=victim;killedBy=killer;}
} }
namespace vrv { namespace announcer {
static int victimObserved=0,killerObserved=0;static bool snipeObserved=false;
static int resultCalls=0;static bool won=false;
static void ObserveKill(int victim,int killer,bool sniped=false){victimObserved=victim;killerObserved=killer;snipeObserved=sniped;}
static void ObserveResult(bool win){++resultCalls;won=win;}
} }
namespace vrv { namespace scrap {
static bool ObservePickup(int,int,int) {return false;}
} }
namespace vrv { namespace satrts {
static bool satelliteActive=false;
static int exitCalls=0;
static bool IsSatelliteActive() {return satelliteActive;}
static void ExitSatellite() {++exitCalls;satelliteActive=false;}
} }
static const char *GetPlayerName(Handle) {return "player";}
static Handle GetPlayerHandle(int team) {return team;}
static int RGB(int,int,int) {return 0;}
static void AddToMessagesBox(const char *) {}
static void AddToMessagesBox2(const char *,int) {}
static void NoteGameoverByKillLimit(Handle) {}
static void DoGameover(float) {}
struct Strategy02 {
    bool m_KillForAIKill=false,m_PointsForAIKill=false;
    int m_GameTPS=10,m_ElapsedGameTime=1000,m_SpawnedAtTime[MAX_TEAMS]={},m_KillLimit=0;
    EjectKillRetCodes RespawnPilot(Handle,int) {return DLLHandled;}
    EjectKillRetCodes DeadObject(int,int,bool,bool);
    EjectKillRetCodes PlayerEjected(Handle);
    EjectKillRetCodes ObjectKilled(int,int);
    EjectKillRetCodes ObjectSniped(int,int);
};
struct StratCTF {
    bool m_KillForAIKill=false,m_PointsForAIKill=false;
    int m_GameTPS=10,m_ElapsedGameTime=1000,m_SpawnedAtTime[MAX_TEAMS]={},m_KillLimit=0;
    Handle m_GoalHandle=4;
    EjectKillRetCodes RespawnPilot(Handle,int) {return DLLHandled;}
    EjectKillRetCodes DeadObject(int,int,bool,bool);
    EjectKillRetCodes PlayerEjected(Handle);
    EjectKillRetCodes ObjectKilled(int,int);
};
#include "strategy_scoring_impl.inc"
static void Check(bool good,const char *why) {++checks;if(!good){++failures;std::fprintf(stderr,"FAIL: %s\n",why);}}
static void Reset() {for(auto &o:objects)o=Object();objects[1].player=true;odf={true,40};haveCfg=true;world=diagnostics=0;}
int main() {
    Strategy02 mission;
    Reset();objects[2].team=2;mission.ObjectKilled(2,1);
    Check(vrv::hitmarker::killedVictim==2 && vrv::hitmarker::killedBy==1,
        "authoritative kill forwards the exact victim and killer to cosmetic feedback");
    Check(vrv::announcer::victimObserved==2 && vrv::announcer::killerObserved==1 && !vrv::announcer::snipeObserved,
        "announcer observes the actual kill before mission scoring and respawn");
    mission.ObjectSniped(2,1);
    Check(vrv::announcer::snipeObserved,"announcer observes explicit snipe provenance");
    for(int team:{1,3,2}) {
        Reset();objects[2].team=team;objects[2].rawCost=INT_MAX;
        mission.DeadObject(2,1,false,true);
        Check(objects[1].score==(team==2?40:-40),"death scoring uses inherited ODF cost instead of the invalid maximum SDK value");
        Check(objects[1].kills==(team==2?1:-1),"real enemy kills and allied-kill penalties remain intact");
        Check(objects[1].deaths==0,"an allied AI death never becomes the player's own death");
    }
    for(int cost:{0,20,175}) {
        Reset();objects[2].rawCost=cost;objects[1].score=500;
        mission.DeadObject(2,1,false,true);
        Check(objects[1].score==500-cost,"valid native customization costs are preserved");
    }
    for(int bad:{INT_MIN,-1,INT_MAX}) {
        Reset();objects[2].rawCost=bad;odf={false,0};
        mission.DeadObject(2,1,true,true);
        Check(objects[1].score==0 && objects[1].kills==-1,"an unpriced allied pilot cannot inject an extreme score");
        Reset();objects[2].rawCost=bad;odf={true,INT_MAX};
        mission.DeadObject(2,1,false,true);
        Check(objects[1].score==0,"invalid native and ODF costs contribute zero points");
    }
    Reset();objects[2].rawCost=INT_MAX;haveCfg=false;mission.DeadObject(2,1,false,true);
    Check(objects[1].score==0,"a failed ODF lookup cannot create a sentinel penalty");
    Reset();objects[1].rawCost=INT_MAX;objects[1].score=100;mission.PlayerEjected(1);
    Check(objects[1].score==60,"ejection uses the same validated unit cost");
    Check(objects[1].kills==0 && objects[1].deaths==0,"ejection keeps the existing no-kill/no-death semantics");
    for(bool points:{false,true}) for(bool kills:{false,true}) {
        Reset();objects[2].rawCost=INT_MAX;objects[3].player=false;
        mission.m_PointsForAIKill=points;mission.m_KillForAIKill=kills;
        mission.DeadObject(2,3,false,true);
        Check(objects[3].score==(points?-40:0),"AI scoring follows the existing points option with a bounded valid cost");
        Check(objects[3].kills==(kills?-1:0),"AI kill penalties follow the independent kills option");
    }
    for(int visual:{1,2}) {
        Reset();world=visual;objects[2].rawCost=INT_MAX;
        mission.ObjectKilled(2,1);mission.ObjectSniped(2,1);
        Check(objects[1].score==0 && objects[1].kills==0,"prediction death/snipe callbacks never change the shared score");
    }
    Reset();mission=Strategy02();mission.m_KillLimit=1;objects[2].team=2;vrv::announcer::resultCalls=0;
    mission.DeadObject(2,1,false,true);Check(vrv::announcer::resultCalls==1&&vrv::announcer::won,"local kill-limit victory reaches cosmetic result without changing scoring");
    Reset();mission=Strategy02();mission.m_KillLimit=1;objects[3].player=true;objects[3].team=2;vrv::announcer::resultCalls=0;
    mission.DeadObject(2,3,false,true);Check(vrv::announcer::resultCalls==1&&!vrv::announcer::won,"enemy kill-limit victory reports local defeat independently of score calculation");
    // GBD 2.0.200: dying as local pilot while logged into Satellite exits Satellite view cleanly.
    Reset();objects[1].person=true;objects[1].team=1;vrv::satrts::satelliteActive=true;vrv::satrts::exitCalls=0;
    mission.DeadObject(1,2,true,false);
    Check(vrv::satrts::exitCalls==1 && !vrv::satrts::satelliteActive,"local pilot death exits active Satellite view");
    Reset();objects[2].person=true;objects[2].team=2;objects[2].player=true;vrv::satrts::satelliteActive=true;vrv::satrts::exitCalls=0;
    mission.DeadObject(2,1,true,false);
    Check(vrv::satrts::exitCalls==0 && vrv::satrts::satelliteActive,"remote pilot death leaves local Satellite view active");
    StratCTF ctf;
    for(int team:{1,3,2}) {
        Reset();objects[2].team=team;objects[2].rawCost=INT_MAX;
        ctf.DeadObject(2,1,false,true);
        Check(objects[1].score==(team==2?40:-40) && objects[1].kills==(team==2?1:-1),
            "StrategyCTF applies Strategy scrap costs and allied kill penalties");
    }
    Reset();objects[2].player=true;objects[2].team=2;ctf.m_GameTPS=20;
    ctf.m_SpawnedAtTime[2]=ctf.m_ElapsedGameTime-299;
    ctf.DeadObject(2,1,true,false);
    Check(objects[1].score==40-500 && objects[1].kills==1 && objects[2].deaths==1,
        "StrategyCTF charges the spawn-kill penalty without reversing deaths or kills");
    Reset();objects[1].score=100;ctf.PlayerEjected(1);
    Check(objects[1].score==60 && objects[1].kills==0 && objects[1].deaths==0,
        "StrategyCTF ejection charges the craft cost");
    Reset();objects[4].team=0;ctf.ObjectKilled(4,1);
    Check(objects[1].score==-ScoreForWinning && objects[1].kills==0,
        "StrategyCTF applies the goal-destruction penalty to a neutral goal");
    Reset();objects[4].team=0;world=1;ctf.ObjectKilled(4,1);
    Check(objects[1].score==0,"prediction does not apply a second goal penalty");
    std::printf("%s: %d production Strategy scoring checks, %d failures.\n",failures?"FAIL":"PASS",checks,failures);
    return failures?1:0;
}
