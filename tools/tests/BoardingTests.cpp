#include <cstdio>
#include <cstdlib>
#include <cstring>

using Handle=int;
using PreGetInReturnCodes=int;
using TEAMRELATIONSHIP=int;
constexpr int PREGETIN_ALLOW=1;
constexpr int TEAMRELATIONSHIP_ALLIEDTEAM=2;
constexpr int TEAMRELATIONSHIP_SAMETEAM=1;
static int fixtureRelationship=TEAMRELATIONSHIP_ALLIEDTEAM,changes=0,pilotTeam=6;
static bool player=false;
static void Check(bool ok,const char* reason) {if(!ok){std::fprintf(stderr,"FAIL: %s\n",reason);std::exit(1);}}
static TEAMRELATIONSHIP GetTeamRelationship(Handle,Handle) {return fixtureRelationship;}
static bool IsPlayer(Handle) {return player;}
static int GetTeamNum(Handle h) {return h==7?7:pilotTeam;}
static void SetTeamNum(Handle h,int team) {Check(h==6,"only pilot changes teams");++changes;pilotTeam=team;}
[[maybe_unused]] static bool IsNetworkOn() {return true;}
[[maybe_unused]] static bool DoesFileExist(const char*) {return false;}
[[maybe_unused]] static void VrvLog(const char*,...) {}
struct Strategy02 {
    bool m_AlliedPilotTakesShip=false;
    int m_ElapsedGameTime=0,m_BoardingObserved=0;
    struct BoardingObservation {Handle pilot,craft;int checkTurn;};
    BoardingObservation m_BoardingObservation[8]={};
    PreGetInReturnCodes PreGetIn(int,Handle,Handle);
};
struct StratInstant {PreGetInReturnCodes PreGetIn(int,Handle,Handle);};
#include "boarding_impl.inc"

int main() {
    Strategy02 strategy;
    Check(strategy.PreGetIn(1,6,7)==PREGETIN_ALLOW && changes==0 && pilotTeam==6,
        "Strategy visual-world boarding cannot change the pilot team");
    Check(strategy.PreGetIn(0,6,7)==PREGETIN_ALLOW && changes==1 && pilotTeam==7,
        "Strategy lockstep boarding keeps the empty craft on its team");
    pilotTeam=6;changes=0;player=true;
    strategy.PreGetIn(0,6,7);
    Check(changes==0,"a human pilot retains normal entry ownership");
    player=false;strategy.m_AlliedPilotTakesShip=true;
    strategy.PreGetIn(0,6,7);
    Check(changes==0,"ivar55 permits the allied pilot to take the craft");
    strategy.m_AlliedPilotTakesShip=false;fixtureRelationship=TEAMRELATIONSHIP_SAMETEAM;
    strategy.PreGetIn(0,6,7);
    Check(changes==0,"same-team boarding needs no team mutation");
    fixtureRelationship=TEAMRELATIONSHIP_ALLIEDTEAM;StratInstant instant;
    instant.PreGetIn(2,6,7);
    Check(changes==0,"mpinstant visual-world boarding cannot change the pilot team");
    instant.PreGetIn(0,6,7);
    Check(changes==1 && pilotTeam==7,"mpinstant lockstep allied boarding retains its rule");
    std::puts("PASS: production Strategy and mpinstant boarding callbacks keep mutations in world zero.");
}
