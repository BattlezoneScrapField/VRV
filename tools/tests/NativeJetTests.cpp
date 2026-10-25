#include "NativeJet.h"
#include "JetPhysics.h"
#include "JetTrace.h"
#include <array>
#include <map>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <cstring>
using Handle=int;
enum {MAX_TEAMS=16};
enum ObjectInfoType {Get_Weapon0ODF,Get_Weapon1ODF,Get_Weapon2ODF,Get_Weapon3ODF,Get_Weapon4ODF,Get_CFG};
static int checks=0,world=0,writes=0,jetHudVisible=0,trails=0;
static int hudProbes=0,hudStates=0;
static bool nativeInputAvailable=true;
static int fixtureLocalTeam=1;
static Handle localDisplayHandle=101;
static bool traceMarker=true;
static bool DoesFileExist(const char* name) {return traceMarker && !std::strcmp(name,"vrv_jet_trace.enable.txt");}
static std::array<Handle,MAX_TEAMS> players;
struct Ship {bool hover=true,alive=true;std::array<std::string,5> slots;std::array<bool,5> hardpoints={};};
static std::map<Handle,Ship> ships;
static void Check(bool ok,const char* message) {++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",message);std::exit(1);}}
namespace vrv { namespace physics {
bool CraftSlotNodes(int handle,void* (&nodes)[5]) {
    for(int i=0;i<5;++i) nodes[i]=ships.at(handle).hardpoints[i]?reinterpret_cast<void*>(1):nullptr;
    return true;
}
bool ReadNativeJetState(int handle,JetBoost::State& state,bool create=false) {
    return ships.count(handle) && vrv::jet::physicsStates.Read(reinterpret_cast<std::uintptr_t>(&ships.at(handle)),handle,state,create);
}
void RestoreNativeJetState(int handle,const JetBoost::State& state) {
    vrv::jet::physicsStates.Restore(reinterpret_cast<std::uintptr_t>(&ships.at(handle)),handle,state);
}
[[maybe_unused]] bool CraftJetBurn(int,int) {return false;}
} }
static int GetCurWorld() {return world;}
[[maybe_unused]] static Handle GetPlayerHandle() {return localDisplayHandle;}
[[maybe_unused]] static int GetLocalPlayerTeamNumber() {return fixtureLocalTeam;}
static Handle GetPlayerHandle(int team) {return players.at(team);}
static bool JetCraft(Handle h) {return ships.count(h) && ships.at(h).hover;}
static bool IsAlive2(Handle h) {return ships.count(h) && ships.at(h).alive;}
[[maybe_unused]] static bool DoesODFExist(const char*) {return true;}
[[maybe_unused]] static void GetObjInfo(Handle h,ObjectInfoType slot,char* name) {
    if(slot==Get_CFG) strcpy_s(name,64,"craft");else strcpy_s(name,64,ships.at(h).slots.at(slot).c_str());
}
[[maybe_unused]] static bool SpecialWeapon(const char* name) {return !std::strcmp(name,"mine");}
[[maybe_unused]] static void GiveWeapon(Handle h,int slot,const char* name) {++writes;ships.at(h).slots.at(slot)=name;}
[[maybe_unused]] static float GetCurLocalAmmo(Handle,int) {return 1;}
static bool NativeJetInputReady() {return nativeInputAvailable;}
static bool BindNativeJetKeys(int,int) {return true;}
static int MenuValue(const char*,int,int) {return 18;}
[[maybe_unused]] static int IFace_GetInteger(const char*) {return 1;}
[[maybe_unused]] static bool IFace_IsActive(const char*) {return true;}
[[maybe_unused]] static const char* kJET_HUD_VAR="vrv.jet.hud";
static const char* kJET_VARS[7]={"","","","","","",""};
[[maybe_unused]] static void VrvLog(const char* format,...) {
    if(!std::strncmp(format,"JetHudProbe ",12)) ++hudProbes;
    if(!std::strncmp(format,"JetHudState ",12)) ++hudStates;
}
struct UnitOrders {
    bool m_HealVars=true;
    Handle m_JetShip[MAX_TEAMS]={};int m_JetCraft[MAX_TEAMS],m_JetBurnTurns[MAX_TEAMS]={};
    JetBoost::State m_Jets[MAX_TEAMS];
    UnitOrders() {for(int i=0;i<MAX_TEAMS;++i){m_JetCraft[i]=-1;JetBoost::Reset(m_Jets[i]);}}
    void JetHud(const JetBoost::State* state) {jetHudVisible=state?1:0;}
    void JetTrail(Handle,int) {++trails;}
    void NativePlayerJets(int TPS);
};
#include "native_jet.inc"
int main()
{
    players[1]=101;players[2]=202;
    ships[101].slots={"cannon","gun","gun","mine","shield"};
    ships[202].slots={"cannon","gun","gun","mortar","blink"};
    const auto original=ships;
    UnitOrders controller;
    controller.NativePlayerJets(20);
    Check(vrv::jet::jetTrace.Enabled(),"staged marker enables Jet trace after Steam has already started");
    Check(jetHudVisible==1,"all five occupied slots, including original Special, still have Jet");
    Check(writes==0 && ships.at(101).slots==original.at(101).slots && ships.at(202).slots==original.at(202).slots,
        "Jet never installs, replaces or borrows a weapon slot");
    Check(controller.m_JetCraft[1]==-2 && controller.m_JetCraft[2]==-2,"every player ability uses canonical native physics clocks");
    localDisplayHandle=294;
    controller.NativePlayerJets(20);
    Check(jetHudVisible==1,"local HUD survives distinct authoritative and display-world handles");
    fixtureLocalTeam=2;ships[101].hover=false;
    controller.NativePlayerJets(20);
    Check(jetHudVisible==1,"local team two HUD uses its own craft rather than the display-world handle");
    ships[202].alive=false;controller.NativePlayerJets(20);
    Check(jetHudVisible==0,"dead local player hides HUD even when another team has a live Jet");
    ships[101].hover=true;ships[202].alive=true;
    fixtureLocalTeam=0;controller.NativePlayerJets(20);
    Check(jetHudVisible==0,"spectator without a playable local team has no Jet HUD");
    fixtureLocalTeam=1;localDisplayHandle=101;
    JetBoost::State state;JetBoost::Reset(state);
    for(int rate:{10,20,30,60}) for(int used:{1,3,6}) {
        JetBoost::Reset(state);float impulse=0;
        const int total=used*100000,step=1000000/rate;
        for(int elapsed=0;elapsed<total;) {
            const int dt=total-elapsed<step?total-elapsed:step;
            impulse+=vrv::jet::Advance(state,true,dt,JetBoost::DefaultRules());elapsed+=dt;
        }
        Check(std::fabs(impulse-used*6.0f)<0.0001f,"own-up impulse integrates holding duration independently of physics step size");
        const int earned=state.coolTotal;
        Check(std::abs(earned-(10000000*used+5)/6)<=1,"tap earns its exact share of full cooldown");
        Check(vrv::jet::Advance(state,false,50000,JetBoost::DefaultRules())==0 && state.burnLeft==0,"release immediately stops ability");
        Check(state.coolTotal==earned,"release preserves proportional cooldown total");
    }
    JetBoost::Reset(state);
    for(int i=0;i<12;++i) vrv::jet::Advance(state,true,50000,JetBoost::DefaultRules());
    for(int i=0;i<220;++i) Check(vrv::jet::Advance(state,true,50000,JetBoost::DefaultRules())==0,"held key cannot retrigger after full burn/cooldown");
    vrv::jet::Advance(state,false,50000,JetBoost::DefaultRules());
    Check(vrv::jet::Advance(state,true,50000,JetBoost::DefaultRules())>0,"release rearms a ready Jet");
    vrv::physics::RestoreNativeJetState(101,state);controller.NativePlayerJets(20);
    Check(trails>0 && jetHudVisible==1 && controller.m_Jets[1].burnLeft==state.burnLeft,"HUD/trail mirror slot-free physics state");
    const int previousTrails=trails;world=1;controller.NativePlayerJets(20);
    Check(trails==previousTrails && writes==0,"mission callback remains presentation-only in prediction worlds");world=0;
    for(int i=0;i<100;++i) controller.NativePlayerJets(1);
    Check(hudProbes==30 && hudStates==30,"opt-in eligibility/state diagnostics stop after thirty samples");
    nativeInputAvailable=false;controller.NativePlayerJets(20);
    Check(!jetHudVisible && !writes,"unsupported native hook fails closed without changing any weapon");
    std::printf("PASS: %d slot-free native Jet capability and proportional physics checks.\n",checks);
}
