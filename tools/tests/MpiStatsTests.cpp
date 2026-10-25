#include <cstdio>
#include <climits>
#include <initializer_list>
typedef int Handle;
enum { MAX_TEAMS=16 };
struct Stats { int score,kills,deaths; };
static Stats records[MAX_TEAMS];
static Handle players[MAX_TEAMS];
static int world,reads,writes,logs,checks,failures;
static int GetCurWorld() { return world; }
static Handle GetPlayerHandle(int team) { return players[team]; }
static int GetScore(Handle h) { ++reads; return records[h].score; }
static int GetKills(Handle h) { ++reads; return records[h].kills; }
static int GetDeaths(Handle h) { ++reads; return records[h].deaths; }
static void SetScore(Handle h,int value) { ++writes; records[h].score=value; }
static void SetKills(Handle h,int value) { ++writes; records[h].kills=value; }
static void SetDeaths(Handle h,int value) { ++writes; records[h].deaths=value; }
static void VrvLog(const char*,...) { ++logs; }
#include "mpi_stats_impl.inc"
static void Check(bool good,const char *label) { ++checks; if(!good) { ++failures; std::fprintf(stderr,"FAIL: %s\n",label); } }
int main() {
    players[1]=1; players[6]=6;
    records[1]={INT_MIN+1,-1,3}; records[6]={0,0,0};
    ResetUnsetPlayerStats();
    Check(records[1].score==0,"the exact score shown in the owner screenshot is repaired");
    Check(records[1].kills==-1 && records[1].deaths==3,"repairing a score preserves real teamkills and deaths");
    Check(records[6].score==0 && records[6].kills==0 && records[6].deaths==0,"the unaffected CPU record stays unchanged");
    Check(writes==1 && logs==1,"one corrupt field produces one write and a diagnostic snapshot");
    ResetUnsetPlayerStats();
    Check(writes==1 && logs==1,"a repaired record needs no further writes or diagnostics");
    records[1]={-1000001,-101,7}; ResetUnsetPlayerStats();
    Check(records[1].score==-1000001 && records[1].kills==-101 && records[1].deaths==7,
        "large negative scores and kill counts are not guessed to be uninitialized");
    for(int value : {-7,0,INT_MAX}) {
        records[1]={value,-1,2}; ResetUnsetPlayerStats();
        Check(records[1].score==value && records[1].kills==-1 && records[1].deaths==2,"normal scoring and teamkill penalties are preserved");
    }
    records[1]={INT_MIN+1,-1,0}; const int oldWrites=writes,oldReads=reads;
    world=1; ResetUnsetPlayerStats(); world=2; ResetUnsetPlayerStats();
    Check(writes==oldWrites && reads==oldReads && records[1].score==INT_MIN+1,"prediction worlds neither inspect nor mutate shared statistics");
    world=0; ResetUnsetPlayerStats();
    Check(records[1].score==0 && logs==2,"another occurrence is diagnosed, including across match reuse");
    players[1]=players[6]=0; const int noPlayersReads=reads,noPlayersWrites=writes;
    ResetUnsetPlayerStats();
    Check(reads==noPlayersReads && writes==noPlayersWrites,"empty player slots never query or write handle zero");
    std::printf("%s: %d MPI statistics checks, %d failures.\n",failures?"FAIL":"PASS",checks,failures);
    return failures?1:0;
}
