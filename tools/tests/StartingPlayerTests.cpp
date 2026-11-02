#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
static std::string original;
static bool readable=true;
static const int Get_CFG=1;
static bool GetObjInfo(int,int,char* out) {if(!readable) return false; strcpy_s(out,64,original.c_str());return true;}
struct Mission {
    bool m_Skirmish=false;
    int m_StratTeam=1,m_HumanTeamRace='i',m_SniperMode=1;
    void StartingODF(char* out,size_t size,int,int race,const char*,const char*) {sprintf_s(out,size,"%cvscout_vsr",race);}
    void PilotODF(char* out,size_t size,bool) {sprintf_s(out,size,"%csuser",m_HumanTeamRace);}
    std::string Choose() {
        const int PlayerH=1;
#include "starting_player_impl.inc"
        return NewPlayerODF;
    }
};
static int checks=0;
static void Check(bool good,const char* reason) {++checks;if(!good){fprintf(stderr,"FAIL: %s\n",reason);exit(1);}}
int main() {
    for(int race : {'i','f','e','c'}) {
        Mission m;m.m_HumanTeamRace=race;m.m_Skirmish=true;
        const std::string craft=std::string(1,(char)race)+"vscout_vsr";
        for(const char* old : {"ispilo","fsuser","espilo","cspilo","ivtank_vsr"}) {
            original=old;readable=true;
            Check(m.Choose()==craft,"Commander skirmish must start in its race scout even when the map embeds a pilot");
        }
        readable=false;
        Check(m.Choose()==craft,"unreadable original config retains the selected race scout");
        readable=true;m.m_Skirmish=false;original="ispilo";
        Check(m.Choose()==std::string(1,(char)race)+"suser","scripted IA keeps its intentional pilot start");
        original="ivtank";
        Check(m.Choose()==craft,"scripted IA craft start remains a scout of the selected race");
    }
    printf("PASS: %d production starting-player checks.\n",checks);
}
