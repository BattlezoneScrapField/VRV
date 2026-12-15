#include <cstdio>
#include <cstring>
#include <initializer_list>

using Handle = int;
struct Vector { float x=0, y=0, z=0; };

static int pathChecks, builds, checks;
static bool authoredSite, buildingSite, missingFallback;
static char built[64];
static Vector point;

static bool RaceVariantODF(char* out, size_t size, int race, const char* odf, const char*)
{
    strcpy_s(out,size,odf);
    out[0]=static_cast<char>(race);
    return race=='x' && std::strcmp(out,"xvsent")!=0 &&
        !(missingFallback && std::strcmp(out,"xvturr")==0);
}
static bool IsBuildingODF(const char* odf) { return std::strcmp(odf,"xbspir")==0; }
static bool PathExists(const char*) { ++pathChecks; return authoredSite; }
static Handle BuildObject(const char* odf,int,const char*) { strcpy_s(built,odf); return ++builds; }
static Handle BuildObject(const char* odf,int,const Vector& pos) { point=pos; return BuildObject(odf,0,""); }
static void GetPosition(Handle,Vector& p) { p={100,0,200}; }
static bool TryBuildingGroundNear(const Vector& center,float,float max,Vector& p)
{
    p={center.x,0,center.z+max};
    return buildingSite;
}
// MapUtils StartGroundNear on flat ground: the first random spot is start ground (T-1096).
static Vector StartGroundNear(const Vector& center,float min,float) { return {center.x+min,5,center.z}; }

struct instantMission {
    Handle BuildStartingVehicleNear(int,int,const char*,const char*,const char*,Handle,float,float);
};

struct CpuDirector {
    enum { AIPType1=1, AIPTypeA=4, AIPTypeL=5 };
    bool m_LateGame=false;
    int m_NumCPUs=3;
    bool m_CPUDefeated[3]={};
    bool m_CPUSiegeOn[3]={false,false,true};
    bool m_CPUAntiAssault[3]={true,true,true};
    int m_CPULastPlan[3]={AIPType1,AIPTypeA,AIPTypeA};
    bool bunker[3]={false,true,true};
    int selections[3]={};
    bool SetPlan(int k,int type) {
        if(!bunker[k]) return false;
        ++selections[k];
        m_CPULastPlan[k]=type;
        return true;
    }
    bool StartLateGame();
    bool ApplyLateGamePlan(int k);
};

constexpr int MAX_TEAMS=16, ScoreForWinning=10000;
constexpr float endDelta=10.0f;
constexpr float FRIENDLY_SPAWNPOINT_MAX_ALLY=100, FRIENDLY_SPAWNPOINT_MIN_ENEMY=400, RANDOM_SPAWNPOINT_MIN_ENEMY=450;
static bool alliances[MAX_TEAMS][MAX_TEAMS]={};
static int score[MAX_TEAMS]={};
static Handle winningPlayer=0;
static bool IsTeamAllied(int a,int b) { return alliances[a][b]; }
static Handle GetPlayerHandle(int team) { return team; }
static void AddScore(Handle h,int delta) { score[h]+=delta; }
static void NoteGameoverByLastWithBase(Handle winner) { winningPlayer=winner; }
static void DoGameover(float) {}
static const char* terrain=nullptr;
static bool terrainAvailable=false;
static bool rockEnemyOverride=false;
static int terrainCloses=0;
static const char* GetMapTRNFilename() { return terrain; }
static bool OpenODF(const char* name) { return terrainAvailable && name==terrain; }
static void CloseODF(const char*) { ++terrainCloses; }
static void GetODFFloat(const char* name,const char*,const char* key,float* value,float fallback)
{
    *value=fallback;
    if(std::strcmp(name,"actual-map.trn")==0 && std::strcmp(key,"FriendlySpawnpointMaxAllyRange")==0)
        *value=25;
    if(rockEnemyOverride && std::strcmp(key,"FriendlySpawnpointMinEnemyRange")==0)
        *value=215;
}
static void GetODFBool(const char*,const char*,const char*,bool* value,bool) { *value=true; }
struct StratCTF {
    bool m_GameOver=false;
    bool m_TeamIsSetUp[MAX_TEAMS]={};
    bool m_RespawnAtLowAltitude=false;
    float m_FriendlySpawnMaxAlly=0,m_FriendlySpawnMinEnemy=0,m_RandomSpawnMinEnemy=0;
    void CheckFfaWinner(const bool* functioning);
    void ReadMapSpawnSettings(bool readRespawnAltitude);
};

#include "gbd_mission_impl.inc"

static bool Check(bool ok,const char* message)
{
    ++checks;
    if(!ok) std::fprintf(stderr,"FAIL: %s\n",message);
    return ok;
}

int main()
{
    bool pass=true;
    instantMission mpi;
    pass &= Check(!mpi.BuildStartingVehicleNear(6,'x',"*vturr","*vsent",nullptr,0,70,110) && !builds,
        "a missing recycler cannot spawn units at the world origin");
    authoredSite=true;
    mpi.BuildStartingVehicleNear(6,'x',"*vsent","*vscout","SentryEnemy1",4,60,100);
    pass &= Check(std::strcmp(built,"xvscout")==0 && !pathChecks && point.x==160 && point.z==200,
        "mobile units use the faction fallback and the recycler perimeter even when a path exists");
    mpi.BuildStartingVehicleNear(6,'x',"*bspir","*vturr","gtow2",4,80,120);
    pass &= Check(std::strcmp(built,"xbspir")==0 && pathChecks==1,"static defenses keep authored sites");
    authoredSite=false;
    mpi.BuildStartingVehicleNear(6,'x',"*bspir","*vturr","gtow2",4,80,120);
    pass &= Check(std::strcmp(built,"xvturr")==0 && point.x==180,"unsafe building site uses a mobile defense");
    buildingSite=true;
    mpi.BuildStartingVehicleNear(6,'x',"*bspir","*vturr",nullptr,4,80,120);
    pass &= Check(std::strcmp(built,"xbspir")==0 && point.z==320,"safe radial building site is used");
    missingFallback=true;
    pass &= Check(!mpi.BuildStartingVehicleNear(6,'x',"*vsent","*vturr",nullptr,4,60,100) && builds==4,
        "missing faction definitions are skipped");

    CpuDirector cpu;
    pass &= Check(cpu.StartLateGame() && cpu.m_LateGame && cpu.selections[1]==1 &&
        !cpu.selections[0] && !cpu.selections[2],"ready CPUs transition while blocked and besieged CPUs wait");
    cpu.bunker[0]=true;
    pass &= Check(cpu.ApplyLateGamePlan(0) && cpu.selections[0]==1 && !cpu.m_CPUAntiAssault[0],
        "a deferred plan becomes active when the CPU gains a bunker");
    pass &= Check(!cpu.ApplyLateGamePlan(0) && !cpu.StartLateGame() && cpu.selections[0]==1,
        "the active late plan is applied once");
    cpu.m_CPUSiegeOn[2]=false;
    pass &= Check(cpu.ApplyLateGamePlan(2) && cpu.selections[2]==1,"late game resumes after siege");
    CpuDirector allBlocked;
    allBlocked.bunker[1]=false;
    pass &= Check(!allBlocked.StartLateGame() && allBlocked.m_LateGame,
        "the request is retained even if all CPUs are blocked");

    StratCTF ctf;
    bool functioning[MAX_TEAMS]={};
    for(int team : {1,7,9}) ctf.m_TeamIsSetUp[team]=true;
    functioning[1]=functioning[7]=functioning[9]=true;
    alliances[1][7]=alliances[7][1]=true;
    ctf.CheckFfaWinner(functioning);
    pass &= Check(!ctf.m_GameOver,"an unrelated surviving team keeps FFA running");
    functioning[9]=false;
    ctf.CheckFfaWinner(functioning);
    pass &= Check(ctf.m_GameOver && winningPlayer==1 && score[1]==ScoreForWinning &&
        score[7]==ScoreForWinning && score[9]==0,"FFA allies beyond the original four teams win together");
    StratCTF noOpponent;
    noOpponent.m_TeamIsSetUp[1]=noOpponent.m_TeamIsSetUp[7]=true;
    noOpponent.CheckFfaWinner(functioning);
    pass &= Check(!noOpponent.m_GameOver,"an ally-only lobby cannot win at startup");

    ctf.ReadMapSpawnSettings(true);
    pass &= Check(ctf.m_FriendlySpawnMaxAlly==100 && !ctf.m_RespawnAtLowAltitude && terrainCloses==0,
        "missing terrain uses the default map settings");
    terrain="actual-map.trn";
    terrainAvailable=true;
    ctf.ReadMapSpawnSettings(true);
    pass &= Check(ctf.m_FriendlySpawnMaxAlly==25 && ctf.m_FriendlySpawnMinEnemy==400 &&
        ctf.m_RandomSpawnMinEnemy==450 && ctf.m_RespawnAtLowAltitude && terrainCloses==1,
        "a custom terrain overrides its supplied values and defaults omitted keys");
    ctf.m_RespawnAtLowAltitude=false;
    ctf.ReadMapSpawnSettings(false);
    pass &= Check(ctf.m_FriendlySpawnMaxAlly==25 && !ctf.m_RespawnAtLowAltitude && terrainCloses==2,
        "load refreshes spawn ranges and preserves serialized respawn altitude");

    terrain="missions\\multiplayer/st/strock/STROCK.TRN";
    ctf.ReadMapSpawnSettings(false);
    pass &= Check(ctf.m_FriendlySpawnMaxAlly==100 && ctf.m_FriendlySpawnMinEnemy==150 &&
        ctf.m_RandomSpawnMinEnemy==150,"stock ST:Rock gets the beta spawn ranges when its TRN omits them");
    rockEnemyOverride=true;
    ctf.ReadMapSpawnSettings(false);
    pass &= Check(ctf.m_FriendlySpawnMinEnemy==215 && ctf.m_RandomSpawnMinEnemy==150,
        "an explicit ST:Rock range overrides only that key");
    rockEnemyOverride=false;
    terrain="my-strock.trn";
    ctf.ReadMapSpawnSettings(false);
    pass &= Check(ctf.m_FriendlySpawnMinEnemy==400 && ctf.m_RandomSpawnMinEnemy==450,
        "a different terrain with a similar name keeps the normal defaults");

    std::printf("%s: %d GBD mission checks.\n",pass?"PASS":"FAIL",checks);
    return pass?0:1;
}
