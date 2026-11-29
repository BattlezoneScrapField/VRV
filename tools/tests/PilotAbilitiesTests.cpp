#include "JetBoost.h"
#include "ShieldCore.h"
#include "HostPolicy.h"
#include <map>
#include <cstdio>
#include <cstdlib>
#include <cstring>
using Handle=int;
enum {Get_GOClass};
static int checks=0,glints=0;
static void Check(bool value,const char* label) {++checks;if(!value){std::fprintf(stderr,"FAIL: %s\n",label);std::exit(1);}}
static bool IsPerson(Handle h) {return h==2 || h==3;}
static bool IsPlayer(Handle h) {return h==1 || h==2;}
static bool IsCraftButNotPerson(Handle h) {return h==1;}
static int GetMaxHealth(Handle h) {return IsPerson(h)?200:1000;}
static bool GetObjInfo(Handle h,int,char* name) {
    strcpy_s(name,64,h==1?"CLASS_HOVER":h==5?"CLASS_COMMVEHICLE":h==6?"CLASS_COMMVEHICLEH":
        h==7?"CLASS_MORPHTANK":h==8?"CLASS_ASSAULTHOVER":"CLASS_BUILDING");return true;
}
namespace vrv { namespace untouchable { inline void NoteDamage(Handle) {} } }
class UnitOrders {
public:
    int m_LastTPS=10;
    std::map<Handle,Shield::State> m_Shields,m_VisualShields;
    Shield::State& ShieldOf(Handle);
    Shield::State& VisualShieldOf(Handle);
    float ShieldDamage(int,Handle,float,bool);
    void ShieldShimmer(Handle,int count) {glints+=count;}
};
#include "pilot_abilities.inc"
int main() {
    Check(JetCraft(1)&&JetCraft(2),"player pilot and hover craft are Jet-capable");
    Check(!JetCraft(0)&&!JetCraft(3)&&!JetCraft(4),"AI persons and unsupported objects do not gain player input");
    Check(JetCraft(5)&&JetCraft(6),"both native Camera Pod classes qualify for the player's Jet");
    Check(JetCraft(7)&&JetCraft(8),"morphed Scion tanks and assault hover craft qualify for the player's Jet (T-1029)");
    for(const auto& heading: {std::pair<float,float>{1.f,0.f},{0.f,1.f},{-1.f,0.f},{0.f,-1.f},{3.f,4.f}}) {
        const float up[]={.6f,.8f,0},front[]={heading.first,99,heading.second};float impulse[3];
        Check(JetBoost::Impulse(true,36,up,front,impulse),"pilot heading produces an impulse");
        Check(std::fabs(std::sqrt(impulse[0]*impulse[0]+impulse[2]*impulse[2])-impulse[1])<0.0001f,
            "pilot impulse is 45 degrees above horizontal in every heading");
        Check(std::fabs(std::sqrt(impulse[0]*impulse[0]+impulse[1]*impulse[1]+impulse[2]*impulse[2])-36)<0.0001f,
            "pilot and craft impulses have the same magnitude");
        Check(JetBoost::Impulse(false,10,up,front,impulse)&&impulse[0]==6&&impulse[1]==8&&impulse[2]==0,
            "craft own-up direction is unchanged");
    }
    const float up[]={0,1,0},badFront[]={0,0,0};float impulse[3];
    Check(!JetBoost::Impulse(true,10,up,badFront,impulse),"unknown heading cannot create an invalid impulse");
    UnitOrders orders;
    Check(orders.ShieldDamage(0,2,5,false)==0&&orders.m_Shields.at(2).capacity==20&&orders.m_Shields.at(2).points==15,
        "pilot shield absorbs damage using ten percent of pilot max health");
    Check(orders.ShieldDamage(1,2,10,false)==0&&orders.m_Shields.at(2).points==15&&orders.m_VisualShields.at(2).points==5,
        "predicted pilot shield consumes its own copied state");
    const int oldGlints=glints;
    Check(orders.ShieldDamage(2,2,30,false)==25&&glints==oldGlints,"prediction never generates authoritative shield glints");
    Check(orders.ShieldDamage(0,2,30,true)==30&&orders.m_Shields.at(2).points==15,"scripted pilot damage preserves its bypass");
    Check(orders.ShieldDamage(0,4,30,false)==30&&!orders.m_Shields.count(4),"building damage still bypasses craft shields");
    Check(orders.ShieldDamage(0,2,30,false)==15&&orders.m_Shields.at(2).points==0,"damage beyond pilot shield reaches the hull");
    std::printf("PASS: %d production pilot Jet/shield checks.\n",checks);
}
