#include "WorldObjectIndex.h"
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <vector>
#define private public
#include "UnitOrders.h"
#undef private
#include "ControllerFixtureInit.h"
enum { DLL_TEAM_SLOT_RECYCLER,DLL_TEAM_SLOT_FACTORY,DLL_TEAM_SLOT_SERVICE,Get_GOClass,Get_CFG };
enum { CMD_NONE,CMD_DONE,CMD_GO,CMD_DROPOFF,CMD_DEPLOY,CMD_BUILD,CMD_STOP };
struct Object { bool alive=true,busy=false,powered=true,deployed=false;int cmd=0,group=0,team=1,hp=100;const char *cls="CLASS_RECYCLER",*cfg="recycler"; };
struct CachedODFInfo {
    bool exists=true,isBuilding=false,isScout=false;
    int scrapCost=5;
    char baseClassLabel[32]="wingman";
    char buildItems[11][64]={};
    char upgradedBuildItems[11][64]={};
};
static Object objects[24];static int bases[3]={1,0,0},basesB[3]={4,5,0};
static int extraObjectCount=0;
static bool pairedAutomation=false;
static CachedODFInfo recycler,factory,scout,tank,scav,midTank,cheapBike,heavyTank;
static bool selected,groupSelected,liveScav=true,squadSpace=true,buildable=true;
static const char *lockedODF=NULL;
static int scavCount=2;
static float gameClock=30.0f;
static float GetTime() {return gameClock;}
static bool commandPanel;
static int panelTakeovers;
static int scrap=50,cap=50,builtProducer,buildCalls,checks,failures;
static Vector recyclerPos,dropoffPos,navPos,servicePos;
static int navCalls,navRemoved,navMoves;
static const char *navName;
static char builtODF[64];
static int GetLocalPlayerTeamNumber() {return 1;}
static int GetCommanderTeam(int team) {return team;}
static Handle GetObjectByTeamSlot(int team,int slot) {return team==2?basesB[slot]:bases[slot];}
static bool IsHumanTeam(int team) {return team==1 || (pairedAutomation && team==2);}
static int GetTeamNum(Handle h) {return objects[h].team;}
static int GetGroup(Handle h) {return objects[h].group;}
static bool IsSelected(Handle h) {return selected && h==2;}
static bool GetAllGameObjectHandles(size_t &count,Handle *out) {
    std::vector<Handle> list={1,2};
    if(objects[6].alive) list.push_back(6);
    if(extraObjectCount>0) {
        for(int i=0;i<extraObjectCount;++i) list.push_back(8+i);
    } else {
        int slot=8;
        for(int i=0;i<scavCount;++i) {
            objects[slot]=Object();objects[slot].cls="CLASS_SCAVENGER";objects[slot].cfg="scav";objects[slot].team=1;
            list.push_back(slot++);
        }
        if(pairedAutomation) for(int i=0;i<scavCount;++i) {
            objects[slot]=Object();objects[slot].cls="CLASS_SCAVENGER";objects[slot].cfg="scav";objects[slot].team=2;
            list.push_back(slot++);
        }
    }
    count=list.size();
    if(out) for(size_t i=0;i<count;++i) out[i]=list[i];
    return true;
}
static int IFace_GetInteger(const char *name) {return groupSelected && !strcmp(name,"control.group.select2") ? 1 : 0;}
static bool IFace_IsVisible(const char *name) {return commandPanel && !strcmp(name,"|CommandPanel");}
static bool IsAround(Handle h) {return h>0&&h<24&&objects[h].alive;}
static bool IsAlive2(Handle h) {return IsAround(h);}
static long GetCurHealth(Handle h) {return IsAround(h)?objects[h].hp:0;}
static bool IsDeployed(Handle h) {return IsAround(h)&&objects[h].deployed;}
static bool IsBuilding(Handle) {return true;}
static bool IsPowered(Handle h) {return objects[h].powered;}
static bool IsBusy(Handle h) {return objects[h].busy;}
static int GetCurrentCommand(Handle h) {return objects[h].cmd;}
static void GetObjInfo(Handle h,int field,char *out) {strcpy_s(out,64,field==Get_CFG?objects[h].cfg:objects[h].cls);}
static void GetPosition(Handle h,Vector &p) {p=h==3?navPos:h==6?servicePos:recyclerPos;}
static void GetPosition(Handle h,Matrix &m) {m=Matrix{};GetPosition(h,m.posit);}
static void SetPosition(Handle h,Matrix &m) {if(h!=3) abort();navPos=m.posit;++navMoves;}
static Vector GetCurrentCommandWhere(Handle) {return dropoffPos;}
static float TerrainFindFloor(float,float) {return 5.0f;}
static float DistanceXZ(const Vector &a,const Vector &b) {return hypotf(a.x-b.x,a.z-b.z);}
static Handle BuildObject(const char *odf,int team,const Vector &p) {
    if(strcmp(odf,"ibnav")||team!=1) abort();
    ++navCalls;navPos=p;objects[3]=Object();objects[3].cls="CLASS_NAVBEACON";return 3;
}
static void RemoveObject(Handle h) {if(h!=3) abort();++navRemoved;objects[h].alive=false;}
static void SetObjectiveName(Handle h,const char *name) {if(h!=3) abort();navName=name;}
static int GetScrap(int) {return scrap;}
static int GetMaxScrap(int) {return cap;}
static bool CanTeamBuildODF(int,const char *s) {return buildable && (!lockedODF || !s || strcmp(s,lockedODF)!=0);}
static bool IsCombatClassLabelName(const char *s) {return !strcmp(s,"wingman");}
static const CachedODFInfo *GetCachedODFInfo(const char *s) {
    if(!strcmp(s,"recycler")) return &recycler;if(!strcmp(s,"factory")) return &factory;
    if(!strcmp(s,"scout")) return &scout;if(!strcmp(s,"tank")) return &tank;if(!strcmp(s,"scav")) return &scav;
    if(!strcmp(s,"midtank")) return &midTank;if(!strcmp(s,"cheapbike")) return &cheapBike;if(!strcmp(s,"heavytank")) return &heavyTank;
    if(!strcmp(s,"fvscout_vsr")) return &tank;return NULL;
}
static bool GetODFStringInherited(const char*,const char*,const char*,char *out,size_t size) {strcpy_s(out,size,"5");return true;}
static bool PodODF(Handle h,char *out,size_t size) {if(!IsAround(h)) return false;strcpy_s(out,size,"pod");return true;}
static void TellOwner(Handle,const char*) {}
static void AddToMessagesBox(const char*) {}
static int objectiveCalls;
static float lastShowTime;
static bool messageNetwork;
enum { WHITE=0xffffff };
static bool IsNetworkOn() {return messageNetwork;}
static void AddObjective(const char*,long,float showTime) {++objectiveCalls;lastShowTime=showTime;}
#include "VrvMessages.h"
#include "AutoBuildOpening.h"
static void VrvLog(const char*,...) {}
static void TakeBuildPanel() {if(commandPanel) {++panelTakeovers;commandPanel=false;}}
static void Build(Handle h,const char *odf,int priority) {TakeBuildPanel();builtProducer=h;strcpy_s(builtODF,odf);++buildCalls;if(priority!=1) abort();}
static void SetCommand(Handle h,int cmd,int priority) {TakeBuildPanel();objects[h].cmd=cmd;objects[h].busy=true;if(priority!=1) abort();}
static int productionSelectionGuards;
namespace vrv {namespace satrts {static void KeepProductionSelection(){++productionSelectionGuards;}static void RestoreProductionSelection(){}}}
// Production's helper is file-local; mirror the same local/network rule here.
static bool LocalCommandPanelOpen() {return commandPanel && !messageNetwork;}
UnitDefense::UnitDefense() {InitDefenseFixture(*this);}
int UnitDefense::PodsNear(const Vector&,float) const {return 0;}
HealAll::HealAll() {memset(this,0,sizeof(*this));}
// Select Scout explicitly to exercise a non-default Recycler choice; fresh
// Scavenger defaults execute the production constructor in PreferencesTests.
UnitOrders::UnitOrders() {InitOrdersFixture(*this);ResetTail();m_Build.producer=AUTOBUILD_FACTORY;m_Build.item=3;m_AutoRecyclerItem=2;m_AutoFactoryItem=3;m_AutoBuildNext=AUTOBUILD_FACTORY;}
UnitOrders::~UnitOrders() {}
bool UnitOrders::HasLiveScavenger(int) const {return liveScav;}
bool UnitOrders::HasSquadSpace(int) const {return squadSpace;}
int UnitOrders::SelectedOnDone(int,Handle,int &count) const {count=0;return 0;}
#include "automation_impl.inc"
static void Check(bool pass,const char *label) {++checks;if(!pass) {++failures;fprintf(stderr,"FAIL: %s\n",label);} }
static void Reset(UnitOrders &u) {
    pairedAutomation=false;objects[1]=Object();objects[2]=Object();objects[2].cls="CLASS_FACTORY";objects[2].cfg="factory";objects[2].group=1;
    objects[6]=Object();objects[6].alive=false;bases[2]=0;navMoves=0;extraObjectCount=0;
    bases[0]=1;bases[1]=0;selected=groupSelected=false;messageNetwork=false;liveScav=squadSpace=buildable=true;lockedODF=NULL;cap=scrap=50;buildCalls=0;builtODF[0]=0;
    scavCount=2;gameClock=30.0f;
    commandPanel=false;panelTakeovers=0;
    recycler=CachedODFInfo();factory=CachedODFInfo();tank=CachedODFInfo();scout=CachedODFInfo();scout.isScout=true;scav=CachedODFInfo();
    midTank=CachedODFInfo();cheapBike=CachedODFInfo();heavyTank=CachedODFInfo();
    strcpy_s(scav.baseClassLabel,"scavenger");strcpy_s(recycler.buildItems[1],"scav");strcpy_s(recycler.buildItems[2],"scout");strcpy_s(factory.buildItems[3],"tank");
    u=UnitOrders();u.m_TurnCounter=100;u.m_CapFullTurn=-1; // Init gives a fresh game no cap wait
}
int main() {
    // Local automatic production waits while the command panel is open, so
    // it cannot take the order the player is composing. A network game must
    // not use this local UI fact: every peer runs the same automation.
    for(bool mpi:{false,true}) for(int automatic:{0,1,2,3,4}) {
        UnitOrders guarded;Reset(guarded);messageNetwork=mpi;commandPanel=true;
        if(automatic==1) {guarded.m_Build.producer=UnitOrders::AUTOBUILD_OFF;guarded.m_ImmediateBuild[0]=1;scrap=20;}
        if(automatic==2) {bases[1]=2;guarded.m_ImmediateBuild[1]=1;scrap=20;}
        if(automatic==3) {liveScav=false;scrap=20;}
        const int guards=productionSelectionGuards;
        if(automatic==4) {scrap=20;guarded.m_Tail.podTeam=1;guarded.m_Tail.podNext=100;guarded.AutoPods(10);}
        else guarded.AutoBuildStep(10);
        if(!mpi) {
            Check(buildCalls==0 && productionSelectionGuards==guards,"local automatic production waits while the command panel is open");
            commandPanel=false;
            if(automatic==4) guarded.AutoPods(10);else guarded.AutoBuildStep(10);
        }
        Check(buildCalls==1 && productionSelectionGuards==guards+1,"automatic production queues after the panel closes and protects its current selection");
        commandPanel=!mpi;++guarded.m_TurnCounter;
        if(automatic==4) guarded.AutoPodDone();else guarded.AutoBuildDone();
        if(!mpi) {
            Check(objects[builtProducer].cmd!=CMD_DONE,"local Start Build waits while the command panel is open");
            commandPanel=false;
            if(automatic==4) guarded.AutoPodDone();else guarded.AutoBuildDone();
        }
        Check(objects[builtProducer].cmd==CMD_DONE && productionSelectionGuards==guards+2,"native Start Build runs after the panel closes and protects that page's selection");
        if(automatic==4) guarded.AutoPodDone();else guarded.AutoBuildDone();
        Check(productionSelectionGuards==guards+2,"a completed native Start Build is not replayed");
    }
    UnitOrders immediate;Reset(immediate);bases[1]=2;scrap=20;cap=50;tank.scrapCost=20;immediate.m_ImmediateBuild[1]=1;
    immediate.AutoBuildStep(10);
    Check(buildCalls==1&&builtProducer==2&&!strcmp(builtODF,"tank"),"Factory immediate AutoBuild starts its chosen Tank at its cost below Cap");
    Reset(immediate);bases[1]=2;scrap=19;tank.scrapCost=20;immediate.m_ImmediateBuild[1]=1;immediate.AutoBuildStep(10);
    Check(buildCalls==0,"Factory immediate AutoBuild with nothing cheaper waits when one scrap short");
    // T-1096 (owner's screenshot): Tank (65) chosen, the team's scrap cap 60, 57 in hand,
    // Mortar Bike and MSL Scout (45) ranked below it: the Factory builds the next one down
    // instead of nothing at all, both when the Tank is above the cap and when only short.
    for(int tankCap : {60,100}) {
        Reset(immediate);bases[1]=2;scrap=57;cap=tankCap;cheapBike.scrapCost=45;scout.scrapCost=45;tank.scrapCost=65;heavyTank.scrapCost=70;
        strcpy_s(factory.buildItems[1],"cheapbike");strcpy_s(factory.buildItems[2],"scout");strcpy_s(factory.buildItems[3],"tank");
        strcpy_s(factory.buildItems[5],"heavytank");immediate.m_AutoFactoryItem=3;immediate.m_ImmediateBuild[1]=1;
        immediate.AutoBuildStep(10);
        Check(buildCalls==1&&builtProducer==2&&!strcmp(builtODF,"scout"),"T-1096: immediate Factory short of its Tank builds the unit ranked just below it");
    }
    Reset(immediate);bases[1]=2;scrap=65;cap=100;cheapBike.scrapCost=45;scout.scrapCost=45;tank.scrapCost=65;
    strcpy_s(factory.buildItems[1],"cheapbike");strcpy_s(factory.buildItems[2],"scout");strcpy_s(factory.buildItems[3],"tank");
    immediate.m_AutoFactoryItem=3;immediate.m_ImmediateBuild[1]=1;immediate.AutoBuildStep(10);
    Check(buildCalls==1&&!strcmp(builtODF,"tank"),"T-1096: once the scrap pays for the Tank, immediate AutoBuild builds the Tank itself");
    Reset(immediate);bases[1]=2;scrap=40;cap=100;cheapBike.scrapCost=45;scout.scrapCost=45;tank.scrapCost=65;
    strcpy_s(factory.buildItems[1],"cheapbike");strcpy_s(factory.buildItems[2],"scout");strcpy_s(factory.buildItems[3],"tank");
    immediate.m_AutoFactoryItem=3;immediate.m_ImmediateBuild[1]=1;immediate.AutoBuildStep(10);
    Check(buildCalls==0,"T-1096: with nothing affordable the Factory waits, it never builds above its scrap");
    // T-1014: when the configured immediate unit is tech-locked (unavailable),
    // fall back to the highest-cost available combat unit ranked below it.
    Reset(immediate);bases[1]=2;scrap=68;cap=100;
    scout.scrapCost=50;midTank.scrapCost=60;tank.scrapCost=65;
    strcpy_s(factory.buildItems[1],"scout");strcpy_s(factory.buildItems[2],"midtank");strcpy_s(factory.buildItems[3],"tank");
    lockedODF="tank";immediate.m_AutoFactoryItem=3;immediate.m_ImmediateBuild[1]=1;
    immediate.AutoBuildStep(10);
    Check(buildCalls==1&&builtProducer==2&&!strcmp(builtODF,"midtank"),"T-1014: locked immediate slot 3 (65) falls back to slot 2 (60) over slot 1 (50)");
    Reset(immediate);bases[1]=2;scrap=55;cap=100;
    scout.scrapCost=50;midTank.scrapCost=60;tank.scrapCost=65;
    strcpy_s(factory.buildItems[1],"scout");strcpy_s(factory.buildItems[2],"midtank");strcpy_s(factory.buildItems[3],"tank");
    lockedODF="tank";immediate.m_AutoFactoryItem=3;immediate.m_ImmediateBuild[1]=1;
    immediate.AutoBuildStep(10);
    Check(buildCalls==1&&!strcmp(builtODF,"scout"),"T-1096: locked immediate slot 3 short of slot 2 (60) builds slot 1 (50) at 55 instead of idling");
    Reset(immediate);bases[1]=2;scrap=68;cap=100;
    scout.scrapCost=50;midTank.scrapCost=60;cheapBike.scrapCost=50;heavyTank.scrapCost=80;
    strcpy_s(factory.buildItems[1],"scout");strcpy_s(factory.buildItems[2],"midtank");strcpy_s(factory.buildItems[8],"cheapbike");strcpy_s(factory.buildItems[9],"heavytank");
    factory.buildItems[3][0]=0;lockedODF="heavytank";immediate.m_AutoFactoryItem=9;immediate.m_ImmediateBuild[1]=1;
    immediate.AutoBuildStep(10);
    Check(buildCalls==1&&builtProducer==2&&!strcmp(builtODF,"midtank"),"T-1014: locked immediate slot 9 (80) picks slot 2 (60) over cheaper higher-slot combat unit slot 8 (50)");
    Reset(immediate);bases[1]=2;scrap=68;cap=100;
    scout.scrapCost=50;midTank.scrapCost=60;tank.scrapCost=65;
    strcpy_s(factory.buildItems[1],"scout");strcpy_s(factory.buildItems[2],"midtank");strcpy_s(factory.buildItems[3],"tank");
    lockedODF=NULL;immediate.m_AutoFactoryItem=3;immediate.m_ImmediateBuild[1]=1;
    immediate.AutoBuildStep(10);
    Check(buildCalls==1&&builtProducer==2&&!strcmp(builtODF,"tank"),"T-1014: once slot 3 unlocks, immediate AutoBuild resumes slot 3");
    Reset(immediate);bases[1]=2;scrap=68;cap=100;
    scav.scrapCost=20;tank.scrapCost=65;
    strcpy_s(factory.buildItems[2],"scav");strcpy_s(factory.buildItems[3],"tank");
    lockedODF="tank";immediate.m_AutoFactoryItem=3;immediate.m_ImmediateBuild[1]=1;
    immediate.AutoBuildStep(10);
    Check(buildCalls==0,"T-1014: locked immediate slot never falls back to non-combat units");
    // Factory with a Drop Off rally point (CMD_DROPOFF) and !busy is idle and must still build.
    Reset(immediate);bases[1]=2;scrap=68;cap=100;midTank.scrapCost=60;
    strcpy_s(factory.buildItems[2],"midtank");objects[2].cmd=CMD_DROPOFF;
    immediate.m_AutoFactoryItem=2;immediate.m_ImmediateBuild[1]=1;
    immediate.AutoBuildStep(10);
    Check(buildCalls==1&&builtProducer==2&&!strcmp(builtODF,"midtank"),"T-1014: factory with CMD_DROPOFF rally point still runs immediate AutoBuild");
    // Dual immediate AutoBuild starvation guard: Factory (60) turn holds at scrap 55 so Recycler (50) cannot steal scrap forever.
    // (Its only other unit, the Tank, ranks above the Midtank: nothing cheaper to build.)
    Reset(immediate);bases[1]=2;scrap=55;cap=140;scout.scrapCost=50;midTank.scrapCost=60;tank.scrapCost=70;
    strcpy_s(factory.buildItems[2],"midtank");
    immediate.m_AutoFactoryItem=2;immediate.m_AutoRecyclerItem=2;
    immediate.m_ImmediateBuild[0]=immediate.m_ImmediateBuild[1]=1;
    immediate.m_AutoBuildNext=UnitOrders::AUTOBUILD_FACTORY;
    immediate.AutoBuildStep(10);
    Check(buildCalls==0,"T-1014: dual immediate AutoBuild holds Factory turn at 55 scrap instead of letting Recycler (50) starve it");
    scrap=60;immediate.AutoBuildStep(10);
    Check(buildCalls==1&&builtProducer==2&&!strcmp(builtODF,"midtank")&&immediate.m_AutoBuildNext==UnitOrders::AUTOBUILD_RECYCLER,"T-1014: once scrap hits 60, Factory builds and hands turn to Recycler");
    // If Factory's unit exceeds maxScrap (unaffordable even at full Cap), Recycler is not starved.
    // (No Factory unit ranks below it: its Tank costs more, 120.)
    Reset(immediate);bases[1]=2;scrap=55;cap=80;scout.scrapCost=50;heavyTank.scrapCost=100;tank.scrapCost=120;
    strcpy_s(factory.buildItems[9],"heavytank");
    immediate.m_AutoFactoryItem=9;immediate.m_AutoRecyclerItem=2;
    immediate.m_ImmediateBuild[0]=immediate.m_ImmediateBuild[1]=1;
    immediate.m_AutoBuildNext=UnitOrders::AUTOBUILD_FACTORY;
    immediate.AutoBuildStep(10);
    Check(buildCalls==1&&builtProducer==1&&!strcmp(builtODF,"scout"),"T-1014: Factory item above maxScrap does not block Recycler");
    // T-912: a craft keeps its weapon modifications because AutoBuild queues
    // the configured ODF name itself (the weapon slots come from that name's
    // _config.odf when the unit joins the world); a variant must not be
    // normalized, stripped or replaced by its base.
    Reset(immediate);bases[1]=2;scrap=20;tank.scrapCost=20;immediate.m_ImmediateBuild[1]=1;
    strcpy_s(factory.buildItems[3],"fvscout_vsr");immediate.AutoBuildStep(10);
    Check(buildCalls==1&&builtProducer==2&&!strcmp(builtODF,"fvscout_vsr"),"AutoBuild queues the configured ODF name itself, so the built craft keeps its weapon modifications");
    for(bool atCap : {false, true}) {
        Reset(immediate);bases[1]=2;scrap=atCap?50:19;tank.scrapCost=15;heavyTank.scrapCost=20;
        strcpy_s(factory.buildItems[6],"tank");factory.buildItems[3][0]=0; // nothing ranked below: it waits
        strcpy_s(factory.upgradedBuildItems[6],"heavytank");
        immediate.m_AutoFactoryItem=6;
        immediate.m_ImmediateBuild[1]=atCap?0:1;
        immediate.AutoBuildStep(10);
        if(!atCap) {
            Check(buildCalls==0,"immediate AutoBuild waits for the upgraded submenu item's cost");
            scrap=20;immediate.AutoBuildStep(10);
        }
        Check(buildCalls==1&&builtProducer==2&&!strcmp(builtODF,"heavytank"),"both AutoBuild modes queue the upgraded submenu ODF");
    }
    Reset(immediate);bases[1]=2;tank.scrapCost=15;heavyTank.scrapCost=20;midTank.scrapCost=16;
    strcpy_s(factory.buildItems[6],"tank");strcpy_s(factory.upgradedBuildItems[6],"heavytank");
    strcpy_s(factory.buildItems[3],"midtank");lockedODF="heavytank";immediate.m_AutoFactoryItem=6;
    immediate.AutoBuildStep(10);
    Check(buildCalls==1&&!strcmp(builtODF,"midtank"),"a locked upgrade chooses the ranked fallback instead of building the standard version of its group");
    Reset(immediate);scrap=10;scout.scrapCost=10;immediate.m_Build.producer=UnitOrders::AUTOBUILD_OFF;
    immediate.m_ImmediateBuild[0]=1;immediate.AutoBuildStep(10);
    Check(buildCalls==1&&builtProducer==1&&!strcmp(builtODF,"scout"),"Recycler immediate AutoBuild is independent of Cap mode and missing Factory");
    Reset(immediate);scrap=10;scout.scrapCost=10;immediate.AutoBuildStep(10);
    Check(buildCalls==0,"both immediate switches start off and Cap behavior is retained");
    Reset(immediate);scrap=10;scout.scrapCost=10;immediate.m_ImmediateBuild[0]=1;selected=true;immediate.AutoBuildStep(10);
    Check(buildCalls==1,"immediate production runs while a unit is selected");
    Reset(immediate);bases[1]=2;scrap=20;tank.scrapCost=20;immediate.m_ImmediateBuild[1]=1;objects[2].busy=true;immediate.AutoBuildStep(10);
    Check(buildCalls==0&&objects[2].busy,"immediate Factory mode never interrupts a manual job or enables Recycler below Cap");
    Reset(immediate);bases[1]=2;scrap=40;tank.scrapCost=20;scout.scrapCost=10;
    immediate.m_ImmediateBuild[0]=immediate.m_ImmediateBuild[1]=1;
    immediate.AutoBuildStep(10);++immediate.m_TurnCounter;immediate.AutoBuildDone();immediate.AutoBuildStep(10);immediate.AutoBuildStep(10);
    Check(buildCalls==2&&builtProducer==1&&objects[2].busy,"both immediate producers can build below Cap without cancelling the first job");
    // T-929: a command menu that stays open cannot own production for good.
    Reset(immediate);bases[1]=2;scrap=20;tank.scrapCost=20;commandPanel=true;immediate.m_ImmediateBuild[1]=1;
    immediate.m_TurnCounter=149;immediate.AutoBuildStep(10);
    Check(buildCalls==0,"a composing command menu holds automatic production");
    immediate.m_TurnCounter=150;immediate.AutoBuildStep(10);
    Check(buildCalls==1&&builtProducer==2,"production resumes after a command menu stays open (T-929)");
    immediate.m_TurnCounter=151;immediate.AutoBuildDone();
    Check(objects[2].cmd==CMD_DONE&&immediate.m_Build.state==UnitOrders::BUILD_DONE_SENT,"paired CMD_DONE runs immediately after 15 s menu breakthrough instead of deadlocking");
    // Menu opening right after Build() holds briefly, then flushes within 2 s before the native queue cancels.
    Reset(immediate);bases[1]=2;scrap=20;tank.scrapCost=20;immediate.m_ImmediateBuild[1]=1;
    immediate.m_TurnCounter=100;immediate.AutoBuildStep(10);
    commandPanel=true;immediate.m_TurnCounter=101;immediate.AutoBuildDone();
    Check(objects[2].cmd!=CMD_DONE&&immediate.m_Build.state==UnitOrders::BUILD_QUEUED,"newly opened menu briefly holds CMD_DONE");
    immediate.m_TurnCounter=120;immediate.AutoBuildDone();
    Check(objects[2].cmd==CMD_DONE&&immediate.m_Build.state==UnitOrders::BUILD_DONE_SENT,"CMD_DONE flushes after 2 s even if menu stays open");
    // Producer with CMD_GO / CMD_STOP rally point and !busy is idle and must still build.
    for(int rallyCmd : {CMD_GO, CMD_STOP}) {
        Reset(immediate);bases[1]=2;scrap=20;tank.scrapCost=20;objects[2].cmd=rallyCmd;immediate.m_ImmediateBuild[1]=1;
        immediate.AutoBuildStep(10);
        Check(buildCalls==1&&builtProducer==2&&!strcmp(builtODF,"tank"),"factory with CMD_GO/CMD_STOP rally point still runs AutoBuild");
    }
    // BUILD_QUEUED timeout recovers to BUILD_IDLE if CMD_DONE never runs.
    Reset(immediate);bases[1]=2;scrap=20;tank.scrapCost=20;immediate.m_ImmediateBuild[1]=1;
    immediate.m_TurnCounter=100;immediate.AutoBuildStep(10);
    immediate.m_TurnCounter=200;immediate.AutoBuildStep(10);
    Check(buildCalls==2&&immediate.m_Build.state==UnitOrders::BUILD_QUEUED,"stale BUILD_QUEUED recovers after kBUILD_START_SECONDS and requeues");
    // Post-scavenger grace avoids double-queuing a scavenger on the tick the previous one finishes.
    Reset(immediate);scavCount=0;immediate.m_MinScavengers=1;immediate.AutoBuildStep(10);
    ++immediate.m_TurnCounter;immediate.AutoBuildDone();immediate.AutoBuildStep(10);
    objects[1].busy=false;objects[1].cmd=CMD_NONE;immediate.AutoBuildStep(10);
    ++immediate.m_TurnCounter;immediate.AutoBuildStep(10);
    Check(strcmp(builtODF,"scav")!=0,"post-scavenger grace prevents immediate duplicate scavenger before new unit registers");
    UnitOrders u;Reset(u);u.AutoBuildStep(10);
    Check(buildCalls==1&&builtProducer==1&&!strcmp(builtODF,"scout"),"missing factory at Cap queues recycler Scout2");
    Check(u.m_Build.producer==UnitOrders::AUTOBUILD_FACTORY&&u.m_Build.item==3&&u.m_Build.kind==UnitOrders::AUTOBUILD_RECYCLER,"fallback retains selected Factory Tank while saving actual recycler producer");
    ++u.m_TurnCounter;u.AutoBuildDone();u.AutoBuildStep(10);objects[1].busy=false;objects[1].cmd=CMD_NONE;u.AutoBuildStep(10);
    bases[1]=2;u.AutoBuildStep(10);Check(builtProducer==2&&!strcmp(builtODF,"tank"),"configured Factory Tank resumes once factory exists");
    Reset(u);scrap=49;u.AutoBuildStep(10);    Check(buildCalls==0,"Scout fallback waits for full Cap");
    UnitOrders waits;Reset(waits);bases[1]=2;waits.m_BuildDelay=10;waits.AutoBuildStep(10);
    Check(buildCalls==0,"Cap wait holds the full scrap at once");
    waits.m_TurnCounter=199;waits.AutoBuildStep(10);
    Check(buildCalls==0,"Cap wait still holds just before its seconds are up");
    waits.m_TurnCounter=200;waits.AutoBuildStep(10);
    Check(buildCalls==1&&!strcmp(builtODF,"tank"),"Cap wait spends after its seconds are up");
    Reset(waits);bases[1]=2;waits.m_BuildDelay=10;waits.m_ImmediateBuild[1]=1;scrap=20;waits.AutoBuildStep(10);
    Check(buildCalls==1&&!strcmp(builtODF,"tank"),"Immediate AutoBuild ignores the cap wait");
    Reset(u);liveScav=false;u.AutoBuildStep(10);Check(!strcmp(builtODF,"scav"),"no scavenger left: one first, also with the scrap full");
    // T-660 / T-990: configurable minimum automatically built scavengers (0..10, default 1).
    Reset(u);scavCount=0;u.AutoBuildStep(10);Check(!strcmp(builtODF,"scav"),"opening: default minimum 1 builds the first scavenger");
    Reset(u);scavCount=1;u.AutoBuildStep(10);Check(!strcmp(builtODF,"scout"),"opening: default minimum 1 is satisfied by one scavenger");
    Reset(u);scavCount=0;liveScav=false;u.m_MinScavengers=0;u.AutoBuildStep(10);Check(!strcmp(builtODF,"scout"),"minimum 0 disables automatic scavengers even when none is alive");
    Reset(u);scavCount=1;u.m_MinScavengers=2;u.AutoBuildStep(10);Check(!strcmp(builtODF,"scav"),"opening: minimum 2 builds the second scavenger");
    Reset(u);scavCount=2;u.m_MinScavengers=2;u.AutoBuildStep(10);Check(!strcmp(builtODF,"scout"),"opening over at minimum 2: the capped unit");
    Reset(u);scavCount=1;u.m_MinScavengers=2;bases[1]=2;objects[1].busy=true;u.AutoBuildStep(10);Check(buildCalls==0,"opening: recycler busy below minimum, the factory waits too");
    Reset(u);scavCount=1;u.m_MinScavengers=2;bases[1]=2;scrap=10;scav.scrapCost=20;u.m_ImmediateBuild[1]=1;tank.scrapCost=5;u.AutoBuildStep(10);Check(buildCalls==0,"opening: no scrap for the scavenger below minimum, nothing else takes it");
    Reset(u);scavCount=1;gameClock=601.0f;u.AutoBuildStep(10);Check(!strcmp(builtODF,"scout"),"after the opening default minimum 1 lets capped unit build when 1 scavenger exists");
    Reset(u);scavCount=1;gameClock=601.0f;u.m_MinScavengers=3;u.AutoBuildStep(10);Check(!strcmp(builtODF,"scav"),"after the opening minimum 3 still rebuilds up to 3 scavengers");
    Reset(u);scavCount=0;liveScav=false;u.m_MinScavengers=0;gameClock=601.0f;u.AutoBuildStep(10);Check(!strcmp(builtODF,"scout"),"after the opening minimum 0 never forces a scavenger");
    // T-994: CountScavengers counts only mobile, non-deployed scavengers (excludes deployed extractors and deployed scavengers).
    Reset(u);extraObjectCount=6;
    objects[8]=Object();objects[8].cls="CLASS_SCAVENGER";objects[8].deployed=false;
    objects[9]=Object();objects[9].cls="CLASS_SCAVENGERH";objects[9].deployed=false;
    objects[10]=Object();objects[10].cls="CLASS_EXTRACTOR";objects[10].deployed=true;
    objects[11]=Object();objects[11].cls="CLASS_EXTRACTOR";objects[11].deployed=false;
    objects[12]=Object();objects[12].cls="CLASS_SCAVENGER";objects[12].deployed=true;
    objects[13]=Object();objects[13].cls="CLASS_SCAVENGER";objects[13].team=2;
    Check(u.CountScavengers(1)==2,"CountScavengers counts only alive mobile team scavengers and excludes extractors and deployed scavengers");
    u.m_MinScavengers=3;u.AutoBuildStep(10);
    Check(buildCalls==1&&!strcmp(builtODF,"scav"),"with 2 deployed extractors and 2 mobile scavengers, minimum 3 builds a 3rd mobile scavenger");
    Reset(u);extraObjectCount=4;
    objects[8]=Object();objects[8].cls="CLASS_SCAVENGER";objects[8].deployed=false;
    objects[9]=Object();objects[9].cls="CLASS_EXTRACTOR";objects[9].deployed=true;
    objects[10]=Object();objects[10].cls="CLASS_EXTRACTOR";objects[10].deployed=true;
    objects[11]=Object();objects[11].cls="CLASS_EXTRACTOR";objects[11].deployed=true;
    u.m_MinScavengers=3;gameClock=601.0f;u.AutoBuildStep(10);
    Check(buildCalls==1&&!strcmp(builtODF,"scav"),"after opening, 3 deployed extractors do not satisfy minimum 3 mobile scavengers");
    Reset(u);scavCount=0;liveScav=false;u.m_Build.producer=UnitOrders::AUTOBUILD_OFF;u.AutoBuildStep(10);Check(buildCalls==0,"Cap off: no change");
    // T-995: Factory slot 10 (e.g. Hadean Krahanos) builds on Immediate and Cap AutoBuild,
    // and an unbuildable/unaffordable Factory must never starve an enabled Recycler.
    Reset(u);bases[1]=2;u.m_AutoFactoryItem=10;strcpy_s(factory.buildItems[10],"tank");u.m_ImmediateBuild[1]=1;scrap=20;tank.scrapCost=20;
    u.AutoBuildStep(10);
    Check(buildCalls==1&&builtProducer==2&&!strcmp(builtODF,"tank"),"factory slot 10 builds immediately when scrap reaches cost");
    Reset(u);bases[1]=2;u.m_AutoBuildNext=UnitOrders::AUTOBUILD_FACTORY;u.m_AutoFactoryItem=9;u.m_AutoRecyclerItem=2;
    u.m_ImmediateBuild[0]=1;u.m_ImmediateBuild[1]=1;scrap=30;scout.scrapCost=20;tank.scrapCost=80;
    strcpy_s(factory.buildItems[9],"tank");
    u.AutoBuildStep(10);
    Check(buildCalls==1&&builtProducer==1&&!strcmp(builtODF,"scout"),"when Factory cannot afford its immediate item, enabled Recycler still builds instead of starving");
    Reset(u);bases[1]=2;u.m_AutoBuildNext=UnitOrders::AUTOBUILD_FACTORY;u.m_AutoFactoryItem=9;u.m_AutoRecyclerItem=2;
    u.m_ImmediateBuild[0]=1;u.m_ImmediateBuild[1]=1;scrap=50;scout.scrapCost=20;factory.buildItems[9][0]=0;
    u.AutoBuildStep(10);
    Check(buildCalls==1&&builtProducer==1&&!strcmp(builtODF,"scout"),"when Factory item slot is empty/locked, enabled Recycler still builds instead of starving");
    Reset(u);liveScav=false;scrap=20;u.AutoBuildStep(10);Check(!strcmp(builtODF,"scav"),"missing scavenger still recovers below Cap");
    Reset(u);u.m_Build.producer=UnitOrders::AUTOBUILD_OFF;u.AutoBuildStep(10);Check(buildCalls==0,"explicit AutoBuild Off does not queue fallback Scouts");
    Reset(u);selected=true;u.AutoBuildStep(10);Check(buildCalls==1,"fallback no longer stalls while the player keeps a unit selected");
    Reset(u);messageNetwork=groupSelected=true;u.AutoBuildStep(10);
    Check(buildCalls==1,"MPI group selection no longer stops automatic production");
    Reset(u);messageNetwork=groupSelected=true;objects[2].group=2;u.AutoBuildStep(10);
    Check(buildCalls==1,"an empty selected group does not block an unrelated build");
    Reset(u);u.AutoBuildStep(10);++u.m_TurnCounter;selected=true;u.AutoBuildDone();
    Check(u.m_Build.state==UnitOrders::BUILD_DONE_SENT&&objects[1].cmd==CMD_DONE,"a squad selected after queueing does not defer Start Build");
    selected=false;u.AutoBuildDone();
    Check(u.m_Build.state==UnitOrders::BUILD_DONE_SENT&&objects[1].cmd==CMD_DONE,"the queued build starts after selection clears");
    Reset(u);u.m_Tail.podTeam=1;u.m_PodDoneTurn=101;u.m_TurnCounter=101;messageNetwork=groupSelected=true;u.AutoPodDone();
    Check(u.m_PodDoneTurn==0&&objects[1].cmd==CMD_DONE,"a selected MPI squad does not defer automatic pod Start Build");
    groupSelected=false;u.AutoPodDone();
    Check(u.m_PodDoneTurn==0&&objects[1].cmd==CMD_DONE,"automatic pod starts when the group selection clears");
    Reset(u);u.m_Tail.podTeam=1;u.m_PodDoneTurn=101;u.m_TurnCounter=101;bases[0]=0;selected=true;u.AutoPodDone();
    Check(u.m_PodDoneTurn==0&&objects[1].cmd==CMD_NONE,"lost recycler clears its pending pod even while a squad is selected");
    Reset(u);objects[1].busy=true;u.AutoBuildStep(10);Check(buildCalls==0,"fallback does not interrupt a manual recycler build");
    Reset(u);squadSpace=false;u.AutoBuildStep(10);Check(buildCalls==0,"fallback respects squad capacity");
    Reset(u);recycler.buildItems[2][0]=0;u.AutoBuildStep(10);Check(buildCalls==0,"missing Scout2 never falls through to scavenger spam");
    Reset(u);bases[1]=2;objects[2].alive=false;u.AutoBuildStep(10);Check(builtProducer==1&&!strcmp(builtODF,"scout"),"destroyed factory slot triggers the same Scout fallback");
    Reset(u);bases[1]=2;objects[2].busy=true;u.AutoBuildStep(10);
    Check(builtProducer==1&&!strcmp(builtODF,"scout")&&objects[2].busy,"busy factory lets recycler produce in parallel without cancelling native factory work");
    Reset(u);bases[1]=2;u.m_AutoRecyclerItem=7;strcpy_s(recycler.buildItems[7],"tank");objects[2].busy=true;u.AutoBuildStep(10);
    Check(builtProducer==1&&!strcmp(builtODF,"tank"),"recycler fallback uses its independent selected unit instead of a hardcoded Scout");
    Reset(u);bases[1]=2;u.m_Build.producer=UnitOrders::AUTOBUILD_RECYCLER;u.m_AutoBuildNext=UnitOrders::AUTOBUILD_RECYCLER;u.AutoBuildStep(10);
    Check(builtProducer==1&&u.m_AutoBuildNext==UnitOrders::AUTOBUILD_FACTORY,"Recycler-first chooses Recycler for the first Cap and Factory next");
    ++u.m_TurnCounter;u.AutoBuildDone();u.AutoBuildStep(10);u.AutoBuildStep(10);
    Check(builtProducer==2&&!strcmp(builtODF,"tank")&&objects[1].busy,"next Cap starts Factory while automatic Recycler build continues");
    Reset(u);bases[1]=2;u.AutoBuildStep(10);++u.m_TurnCounter;u.AutoBuildDone();u.AutoBuildStep(10);u.AutoBuildStep(10);
    Check(builtProducer==1&&objects[2].busy,"next Cap can start Recycler while automatic Factory build continues");
    Reset(u);bases[0]=0;u.AutoPods(10);Check(u.m_Tail.podTeam==-1,"default Auto Pod waits until recycler exists");
    bases[0]=1;u.AutoPods(10);Check(u.m_Tail.podTeam==1&&buildCalls==0,"Auto Pod defaults on and waits its configured first interval");
    u.m_TurnCounter=u.m_Tail.podNext;u.AutoPods(10);Check(buildCalls==0,"selected AutoBuild unit has priority over a pod at full Cap");
    scrap=40;u.m_TurnCounter=u.m_Tail.podNext;u.AutoPods(10);Check(buildCalls==1&&!strcmp(builtODF,"pod"),"default Auto Pod actually queues the pod at its interval below Cap");
    u.ToggleAutoPods();u.m_TurnCounter+=1000;u.AutoPods(10);Check(u.m_Tail.podTeam==0&&buildCalls==1,"manual Auto Pod Off is not reenabled by later updates");
    Reset(u);u.ToggleAutoPods();u.AutoPods(10);Check(u.m_Tail.podTeam==0&&buildCalls==0,"toggling before first simulation update disables the pending default");
    objectiveCalls=0;ShowVrvMessage("first");Check(objectiveCalls==1&&lastShowTime==7,"IA notification explicitly expires after7 seconds");
    ShowVrvMessage("second");Check(objectiveCalls==2&&lastShowTime==7,"each new notice renews the native7-second display time");
    messageNetwork=true;ShowVrvMessage("chat");Check(objectiveCalls==2,"network notification uses chat without opening an objective panel");
    Reset(u);u.m_AutoBaseNav=1;navCalls=navRemoved=0;navName="";
    recyclerPos=Vector(20,3,30);dropoffPos=Vector(120,99,130);objects[1].cmd=CMD_DROPOFF;
    u.UpdateBaseNav();
    Check(navCalls==1&&navPos.x==120&&navPos.z==130&&navPos.y==5&&!strcmp(navName,"Base"),"Base nav uses initial recycler Drop Off target and terrain height");
    recyclerPos=Vector(900,0,900);dropoffPos=Vector(800,0,800);u.UpdateBaseNav();
    Check(navCalls==1&&u.m_BaseNavPosition[3]==120,"repeated updates and recycler movement neither duplicate nor move the initial marker");
    objects[6]=Object();objects[6].cls="CLASS_SUPPLYDEPOT";objects[6].cfg="servicebay";bases[2]=6;servicePos=Vector(225,17,235);
    u.UpdateBaseNav();Check(navMoves==1&&navPos.x==225&&navPos.y==5&&navPos.z==235,"existing Base moves to the powered Service Bay's ground position (T-740)");
    u.UpdateBaseNav();Check(navMoves==1,"unchanged repair building does not repeatedly move the beacon");
    objects[6].powered=false;u.UpdateBaseNav();Check(navMoves==2&&navPos.x==120,"unpowered repair building falls back to the initial base");
    objects[6].powered=true;bases[2]=0;objects[6].cfg="fbdowe";u.UpdateBaseNav();
    Check(navMoves==3&&navPos.x==225,"Scion Dower is found by its repair class even before the service team slot fills");
    objects[6].team=2;u.UpdateBaseNav();Check(navMoves==4&&navPos.x==120,"enemy repair building never takes over Base");
    objects[6].alive=false;
    objects[3].alive=false;u.UpdateBaseNav();
    Check(navCalls==2&&navPos.x==120,"destroyed Base nav returns at the captured base");
    u.m_AutoBaseNav=0;u.UpdateBaseNav();u.UpdateBaseNav();
    Check(navRemoved==1&&navCalls==2&&u.m_BaseNav[1]==0,"Off removes only its generated beacon once and stops rebuilding");
    u.m_AutoBaseNav=1;u.UpdateBaseNav();
    Check(navCalls==3&&navPos.x==120,"reenabling AutoBaseNav retains the original base anchor");
    objects[3].cls="CLASS_RECYCLER";u.m_AutoBaseNav=0;u.UpdateBaseNav();
    Check(navRemoved==1,"invalid loaded nav handle never deletes a non-nav object");
    Reset(u);u.m_AutoBaseNav=0;navCalls=0;recyclerPos=Vector(0,0,0);objects[1].cmd=CMD_NONE;u.UpdateBaseNav();
    Check(navCalls==0&&u.m_BaseNavKnown[1],"Off still captures a valid base at map origin without spawning");
    u.m_AutoBaseNav=1;recyclerPos=Vector(200,0,200);u.UpdateBaseNav();
    Check(navCalls==1&&navPos.x==0&&navPos.z==0,"enabling later uses the initial recycler position even at map origin");
    Reset(u);u.m_AutoBaseNav=1;bases[0]=0;navCalls=0;u.UpdateBaseNav();
    Check(navCalls==0&&!u.m_BaseNavKnown[1],"missing recycler waits for initial base creation");
    bases[0]=1;objects[1].cmd=CMD_DEPLOY;dropoffPos=Vector(NAN,0,0);u.UpdateBaseNav();
    Check(navCalls==0&&!u.m_BaseNavKnown[1],"invalid deployment coordinates never create a nav");
    for(bool mpi:{false,true}) for(int kind:{UnitOrders::AUTOBUILD_RECYCLER,UnitOrders::AUTOBUILD_FACTORY}) {
        Reset(u);messageNetwork=mpi;bases[1]=2;u.m_Build.producer=u.m_AutoBuildNext=kind;
        u.AutoBuildStep(10);const Handle producer=kind==UnitOrders::AUTOBUILD_RECYCLER?1:2;
        Check(builtProducer==producer&&u.m_Build.state==UnitOrders::BUILD_QUEUED,"automatic producer queued before a later manual start");
        ++u.m_TurnCounter;objects[producer].busy=true;objects[producer].cmd=CMD_BUILD;
        u.AutoBuildDone();
        Check(objects[producer].cmd==CMD_BUILD,"queued automatic Start Build must not replace a newly running native/manual job");
        objects[producer].busy=false;objects[producer].cmd=CMD_NONE;u.AutoBuildDone();
        Check(objects[producer].cmd==CMD_NONE,"an abandoned automatic start cannot replay after the manual build completes");
    }
    for(bool mpi:{false,true}) {
        Reset(u);messageNetwork=mpi;u.m_Tail.podTeam=1;u.m_PodDoneTurn=101;u.m_TurnCounter=101;
        objects[1].busy=true;objects[1].cmd=CMD_BUILD;u.AutoPodDone();
        Check(objects[1].cmd==CMD_BUILD&&u.m_PodDoneTurn==0,"a manual Recycler job wins over an older pending Auto Service Pod start");
        objects[1].busy=false;objects[1].cmd=CMD_NONE;u.AutoPodDone();
        Check(objects[1].cmd==CMD_NONE,"the older pod start does not fire after the manual job finishes");
    }
    Reset(u);pairedAutomation=true;messageNetwork=true;bases[1]=2;commandPanel=true;
    objects[4]=Object();objects[4].team=2;
    objects[5]=Object();objects[5].team=2;objects[5].cls="CLASS_FACTORY";objects[5].cfg="factory";
    for(int team:{1,2}) {auto& s=u.m_NetworkAuto[team];s=UnitOrders::NetworkAutomation{};s.build.producer=2;s.build.item=3;}
    u.m_NetworkAuto[1].selected=1;u.m_NetworkAuto[2].selected=0;
    u.NetworkAutomationStep(10);
    Check(buildCalls==2 && builtProducer==5 && u.m_NetworkAuto[1].build.state==UnitOrders::BUILD_QUEUED &&
        u.m_NetworkAuto[2].build.state==UnitOrders::BUILD_QUEUED,"both teams build independently even when the local team keeps its menu selected");
    u.m_TurnCounter+=2;u.NetworkAutomationStep(10);
    Check(objects[5].cmd==CMD_DONE && objects[2].cmd==CMD_DONE,"remote native Start Build completes independently of the local factory");
    u.m_NetworkAuto[1].selected=0;u.m_TurnCounter=110;u.NetworkAutomationStep(10);
    Check(buildCalls==2 && u.m_NetworkAuto[1].build.state!=UnitOrders::BUILD_IDLE,
        "clearing the local selection does not restart an already running automatic job");
    Check(u.m_NetworkAuto[1].podTeam==1 && u.m_NetworkAuto[2].podTeam==2 && u.m_AutomationTeam==0,
        "default pod ownership and temporary producer context remain independent for both teams");
    // Factory & Recycler weapon customization: AutoBuild resolves "<odf>:%X" team clones
    // and respects live modified customCost without altering base m_Build.odf cache keys.
    {
        Reset(u);bases[1]=2;u.m_Build.producer=u.m_AutoBuildNext=UnitOrders::AUTOBUILD_FACTORY;
        u.m_ImmediateBuild[1]=1;cap=100;scrap=60;tank.scrapCost=55;
        vrv::autobuild::TestResolver() = [](const char *teamOdf, int &outCost) -> bool {
            if(!strcmp(teamOdf,"tank:1")) { outCost=66; return true; }
            if(!strcmp(teamOdf,"scout:1")) { outCost=48; return true; }
            return false;
        };
        u.AutoBuildStep(10);
        Check(buildCalls==0,
            "customized Factory Tank (customCost 66) waits when team only holds 60 scrap instead of failing Build");
        scrap=66;
        u.AutoBuildStep(10);
        Check(buildCalls==1 && builtProducer==2 && !strcmp(builtODF,"tank:1") && !strcmp(u.m_Build.odf,"tank"),
            "Factory AutoBuild queues team-cloned tank:1 to preserve customized weapons while keeping base m_Build.odf");
        Reset(u);bases[1]=2;u.m_Build.producer=u.m_AutoBuildNext=UnitOrders::AUTOBUILD_RECYCLER;
        u.m_AutoRecyclerItem=2;u.m_ImmediateBuild[0]=1;cap=100;scrap=48;scout.scrapCost=40;
        u.AutoBuildStep(10);
        Check(buildCalls==1 && builtProducer==1 && !strcmp(builtODF,"scout:1") && !strcmp(u.m_Build.odf,"scout"),
            "Recycler AutoBuild queues team-cloned scout:1 to preserve customized weapons");
        vrv::autobuild::TestResolver() = nullptr;
    }
    printf("%s: %d production automation checks, %d failures.\n",failures?"FAIL":"PASS",checks,failures);return failures?1:0;
}
