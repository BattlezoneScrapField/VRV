#include <cstdio>
#include <cstring>
enum { MAX_TEAMS=16, TEAMCOLOR_TYPE_DEFAULT };
struct CpuDirector {
    int m_NumCPUs=0,m_HumanRace='i',m_HumanGroup=1,m_NumHumanTeams=1;
    bool m_MpiRules=false;
    int m_CPURace[14]={},m_CPUGroup[14]={},m_CPUTeamNum[14]={},m_HumanTeams[16]={1};
    void ApplyInstantTeamColors() const;
};
static int colors[16][3],calls,checks,failures;
static bool network;
static bool IsNetworkOn() { return network; }
static void VrvLog(const char*,...) {}
static void GetFFATeamColor(int,int team,int &r,int &g,int &b) { r=team*13;g=255-team*11;b=team*7; }
static void SetTeamColor(int team,int r,int g,int b) { colors[team][0]=r;colors[team][1]=g;colors[team][2]=b; }
static void SetFFATeamColors(int) { ++calls; for(int t=1;t<16;++t) GetFFATeamColor(0,t,colors[t][0],colors[t][1],colors[t][2]); }
#include "team_colors_impl.inc"
static void Check(bool pass,const char *label) { ++checks;if(!pass) {++failures;fprintf(stderr,"FAIL: %s\n",label);} }
static bool Same(int a,int b) {return !memcmp(colors[a],colors[b],sizeof(colors[a]));}
int main() {
    CpuDirector d;d.m_NumCPUs=1;d.m_CPURace[0]='i';d.m_CPUGroup[0]=2;d.m_CPUTeamNum[0]=6;
    d.ApplyInstantTeamColors();Check(calls==1&&!Same(1,6),"IA ISDF versus ISDF forces distinct native colors");
    Check(colors[1][2]>colors[1][0]&&colors[1][2]>colors[1][1],"player side is blue");
    Check(colors[6][0]>colors[6][1]&&colors[6][0]>colors[6][2]&&colors[6][2]<64,"primary enemy is red rather than pink");
    calls=0;d.m_CPURace[0]='f';d.ApplyInstantTeamColors();Check(calls==1,"different opposing races use the same requested colors");
    d.m_CPURace[0]='i';d.m_CPUGroup[0]=1;d.ApplyInstantTeamColors();Check(Same(1,6),"same-race allies share player blue");
    d.m_NumCPUs=3;d.m_CPURace[1]=d.m_CPURace[2]='f';d.m_CPUGroup[1]=2;d.m_CPUGroup[2]=3;d.m_CPUTeamNum[1]=7;d.m_CPUTeamNum[2]=8;
    d.m_NumHumanTeams=2;d.m_HumanTeams[1]=3;d.ApplyInstantTeamColors();
    Check(!Same(7,8),"CPU versus CPU mirror races receive distinct opposing colors");
    Check(Same(1,3)&&Same(1,6),"pilot/commander and allied CPU share their side's color");
    d.m_CPUGroup[2]=2;d.m_CPURace[1]=d.m_CPURace[2]='i';d.ApplyInstantTeamColors();
    Check(Same(7,8)&&!Same(1,7),"allied CPUs share a color distinct from the opposing human group");
    const int saved=colors[7][0];colors[7][0]=999;d.ApplyInstantTeamColors();
    Check(colors[7][0]==saved,"reapplying saved races and groups restores colors after load");
    network=true;const int before=calls;d.ApplyInstantTeamColors();Check(calls==before,"network colors remain under native multiplayer control");
    d.m_MpiRules=true;d.ApplyInstantTeamColors();
    Check(calls==before+1&&Same(1,3)&&!Same(1,7),"MPI gives the human side blue and hostile CPUs red");
    printf("%s: %d mirror-race color checks, %d failures.\n",failures?"FAIL":"PASS",checks,failures);return failures?1:0;
}
