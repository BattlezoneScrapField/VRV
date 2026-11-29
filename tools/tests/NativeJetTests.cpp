#include "NativeJet.h"
#include "AirRoll.h"
#include "JetPhysics.h"
#include "JetTrace.h"
#include "HostPolicy.h"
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
    using namespace vrv::airroll;
    for(unsigned native=0; native<32; ++native)
        for(unsigned jet=0; jet<2; ++jet)
            for(unsigned char roll=0; roll<4; ++roll) {
                const auto wire=PackTurnInput(static_cast<unsigned char>(native | 0xe0),jet!=0,roll);
                Check((wire&0x1fu)==native && ReadTurnInput(wire)==(static_cast<unsigned>(roll)<<1 | jet),
                    "air roll round-trips without changing Jet or any stock input bit");
            }
    Settings rollRules;
    constexpr float rollStep=1.0f/30.0f;
    Check(RollAuthority(4.93f,0.0f,1.2f,rollRules)==0.0f &&
        RollAuthority(110.0f,100.0f,2.0f,rollRules)==0.0f,
        "the measured stock jump and exact height threshold have no roll authority");
    const float low=RollAuthority(10.1f,0.0f,1.2f,rollRules);
    const float half=RollAuthority(17.5f,0.0f,1.2f,rollRules);
    const float full=RollAuthority(25.0f,0.0f,1.2f,rollRules);
    Check(low>0 && low<0.001f && half==0.5f && full==1.0f,
        "roll authority eases in from zero and reaches full strength at the configured rise");
    Check(RollAuthority(14.0f,0.0f,6.0f,rollRules)==0.0f &&
        RollAuthority(20.0f,0.0f,-1.0f,rollRules)==0.0f,
        "tall or invalid hover cushions do not make a grounded craft roll");
    rollRules.progressive=false;
    Check(RollAuthority(10.1f,0.0f,1.2f,rollRules)==1.0f &&
        RollAuthority(4.93f,0.0f,1.2f,rollRules)==0.0f,
        "the gradual switch changes flight response and retains short-hop protection");
    rollRules.progressive=true;
    const float rollLeft=StepOmegaZ(0,0,1,rollStep,Input::Left,rollRules);
    const float rollRight=StepOmegaZ(0,0,1,rollStep,Input::Right,rollRules);
    Check(rollLeft<0 && rollRight==-rollLeft, "Q and E command opposite turns about local Z");
    const float gentle=StepOmegaZ(0,0,1,rollStep,Input::Right,rollRules,half);
    Check(gentle>0 && gentle<rollRight && StepOmegaZ(0,0,1,rollStep,Input::Right,rollRules,0)==0,
        "height changes the actual angular response");
    rollRules.responseMs=280;
    Check(StepOmegaZ(0,0,1,rollStep,Input::Right,rollRules)<rollRight,
        "more smoothing makes a direction press gentler");
    rollRules.responseMs=140;
    rollRules.enabled=false;
    Check(RollAuthority(80.0f,0.0f,1.2f,rollRules)==0.0f &&
        StepOmegaZ(0,0,1,rollStep,Input::Right,rollRules)==0.0f,
        "disabling air roll stops input even high in flight");
    rollRules.enabled=true;
    Check(StepOmegaZ(rollLeft,0,1,rollStep,Input::Idle,rollRules)==rollLeft,
        "idle input keeps the engine's angular motion");
    Check(StepOmegaZ(0,0.5f,0.86f,rollStep,Input::Level,rollRules)>0,
        "release leveling corrects a left bank");
    rollRules.levelOnRelease=false;
    Check(StepOmegaZ(0,0.5f,0.86f,rollStep,Input::Level,rollRules)==0,
        "leveling can be disabled without disabling roll input");
    float rollOmega=0,bank=0;
    for(int i=0;i<120;++i) {
        rollOmega=StepOmegaZ(rollOmega,std::sin(bank),std::cos(bank),rollStep,Input::Left,rollRules);
        bank-=rollOmega*rollStep;
    }
    Check(std::fabs(bank-55*RadiansPerDegree)<0.03f, "bank mode settles at its chosen angle");
    rollRules.continuous=true;
    Check(StepOmegaZ(0,0,0,rollStep,Input::Left,rollRules)<0, "full-roll mode works even with a vertical nose");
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
