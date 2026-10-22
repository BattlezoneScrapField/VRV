#include <vector>
#include <set>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define private public
#include "HuntTactics.h"
#include "UnitDefense.h"
#undef private
#include "ControllerFixtureInit.h"
enum { CMD_NONE, CMD_HUNT, CMD_GO, CMD_ATTACK, CMD_GET_REPAIR, CMD_GET_RELOAD, CMD_STOP, CMD_DONE };
enum { Get_GOClass, DLL_TEAM_SLOT_RECYCLER, DLL_TEAM_SLOT_FACTORY };
struct Object {
    int team=1,cmd=CMD_HUNT; Handle who=0; bool alive=true,player=false;
    const char *cls="CLASS_WINGMAN"; float speed=36,health=1,ammo=1;
    Vector pos,goal;
};
static std::vector<Object> world(1);
static std::vector<unsigned char> bytes;
static size_t cursor;
static int checks,failures;
static bool blocked,repairAvailable;
static std::vector<Vector> edgePath;
static float terrainMin=-2000,terrainMax=2000,groundShift;
static void Check(bool good,const char *name) { ++checks; if(!good) { ++failures; fprintf(stderr,"FAIL: %s\n",name); } }
static Handle Add(int team,const char *cls,float x,float z) { Object o; o.team=team; o.cls=cls; o.pos=Vector(x,0,z); world.push_back(o); return (int)world.size()-1; }
static bool IsAround(Handle h) { return h>0 && h<(int)world.size() && world[h].alive; }
static bool IsAlive2(Handle h) { return IsAround(h); }
static bool IsPlayer(Handle h) { return world[h].player; }
static int GetTeamNum(Handle h) { return world[h].team; }
static bool IsTeamAllied(int a,int b) { return a==b || (a==1 && b==3); }
static void GetPosition(Handle h,Vector &p) { p=world[h].pos; }
static void GetObjInfo(Handle h,int,char *c) { strcpy_s(c,64,world[h].cls); }
static int GetCurrentCommand(Handle h) { return world[h].cmd; }
static Handle GetCurrentWho(Handle h) { return world[h].who; }
static Vector GetCurrentCommandWhere(Handle h) { return world[h].goal; }
static void Goto(Handle h,const Vector &p,int) { world[h].cmd=CMD_GO; world[h].who=0; world[h].goal=p; }
static void Attack(Handle h,Handle who,int) { world[h].cmd=CMD_ATTACK; world[h].who=who; }
static bool GetAllGameObjectHandles(size_t &count,Handle *out) { count=world.size()-1; if(out) for(size_t i=0;i<count;++i) out[i]=(int)i+1; return true; }
static float GetTerrainMinX() { return terrainMin; } static float GetTerrainMaxX() { return terrainMax; }
static float GetTerrainMinZ() { return terrainMin; } static float GetTerrainMaxZ() { return terrainMax; }
static bool GetPathPoints(const char *name,size_t &count,float *data) {
    if(strcmp(name,"edge_path")) { count=0; return false; }
    const size_t capacity=count; count=edgePath.size();
    if(!data || capacity<count || !count) return false;
    for(size_t i=0;i<count;++i) { data[2*i]=edgePath[i].x; data[2*i+1]=edgePath[i].z; }
    return true;
}
// A cliff east of cliffX: the ground rises 3 m per metre up to a 60 m ridge.
static float cliffX=1.0e9f;
static float TerrainFindFloor(float x,float) { return x>cliffX ? ((x-cliffX)*3.0f<60.0f ? (x-cliffX)*3.0f : 60.0f) : 0.0f; }
static Vector SafeGroundNear(float x,float z,float) { return Vector(x+groundShift,0,z+groundShift); }
static bool IsFlatGround(float,float) { return !blocked; }
static float DistanceXZ(const Vector&a,const Vector&b) { const float x=a.x-b.x,z=a.z-b.z; return sqrtf(x*x+z*z); }
static float CraftSpeed(Handle h) { return world[h].speed; }
static bool IsHeavyCraft(const char *c,float speed) { return speed<20 || !strcmp(c,"CLASS_ASSAULTTANK") || !strcmp(c,"CLASS_ARTILLERY"); }
static int GetMaxAmmo(Handle) { return 100; }
static float GetAmmo(Handle h) { return world[h].ammo; }
static float GetHealth(Handle h) { return world[h].health; }
static Handle homeSlot;
static Handle GetObjectByTeamSlot(int,int slot) { return slot==DLL_TEAM_SLOT_RECYCLER?homeSlot:0; }
static void VrvLog(const char*,...) {}
static bool Write(const void*p,int n) { const auto*b=(const unsigned char*)p; bytes.insert(bytes.end(),b,b+n); return true; }
static bool Read(void*p,int n) { if(n<0 || cursor+n>bytes.size()) return false; memcpy(p,bytes.data()+cursor,n); cursor+=n; return true; }
template<class T> static bool Write(T*p,int n) { return Write((const void*)p,n*(int)sizeof(T)); }
template<class T> static bool Read(T*p,int n) { return Read((void*)p,n*(int)sizeof(T)); }
static void ConvertHandles(Handle*p,int n) { for(int i=0;i<n;++i) if(p[i]) p[i]+=10000; }
UnitDefense::UnitDefense() { InitDefenseFixture(*this); }
void UnitDefense::Cancel(Handle) {}
bool UnitDefense::NearEnemyBase(int team,const Vector&p,float range) const {
    for(size_t i=1;i<world.size();++i) if(world[i].team!=team && !strcmp(world[i].cls,"CLASS_RECYCLER") && DistanceXZ(p,world[i].pos)<range) return true;
    return false;
}
bool UnitDefense::UnblockLineOfFire(Handle,Handle,Vector&) const { return false; }
Handle UnitDefense::RepairSpot(int,const Vector&,float,bool &depot,bool,bool) const { depot=false; return repairAvailable?(int)world.size()-1:0; }
void UnitDefense::SendForRepair(Handle h,Handle spot,bool) { world[h].cmd=CMD_GET_REPAIR; world[h].who=spot; }
#include "hunt_impl.inc"
static void Reset() { world.assign(1,Object()); bytes.clear(); cursor=0; blocked=repairAvailable=false; homeSlot=0; edgePath.clear(); terrainMin=-2000; terrainMax=2000; groundShift=0; cliffX=1.0e9f; }
static void DunesArea() { terrainMin=-2048; terrainMax=2048; edgePath={Vector(-868.213f,0,-956.440f),Vector(794.800f,0,796.997f)}; }
static bool InDunes(const Vector &p) { return p.x>=-868.213f && p.x<=794.800f && p.z>=-956.440f && p.z<=796.997f; }
int main() {
    UnitDefense defense;
    Reset(); HuntTactics hunt;
    std::vector<Handle> selection;
    for(int i=0;i<512;++i) selection.push_back(Add(1,i%5?"CLASS_WINGMAN":"CLASS_ASSAULTTANK",-1000+(float)(i%20),-1000+(float)(i/20)));
    Handle prey=Add(2,"CLASS_SCAVENGER",0,0),base=Add(2,"CLASS_RECYCLER",1500,1500);
    Check(hunt.Start(1,selection,HuntTactics::CHAOS,0,10,defense,10)==512,"all 512 selected units are accepted atomically");
    bool all=true; std::set<int> goals;
    for(Handle h:selection) { all=all && world[h].cmd==CMD_GO && hunt.HasJob(h); goals.insert((int)world[h].goal.x*4000+(int)world[h].goal.z); }
    Check(all,"every selected heavy and light craft gets an immediate movement order");
    Check(goals.size()>10,"Chaos spreads excess hunters across map sectors while prey is claimed");
    for(int turn=10;turn<=100;turn+=10) hunt.Execute(turn,10,defense,10);
    Check(hunt.Size()==512,"successive ticks never truncate the large selection");
    world[selection[0]].cmd=CMD_STOP; hunt.Execute(110,10,defense,10);
    Check(!hunt.HasJob(selection[0]) && hunt.Size()==511,"manual order cancels only its own craft");
    std::vector<Handle> pair={selection[1],selection[2]};
    hunt.Start(1,pair,HuntTactics::GROUP,120,10,defense,10); int first=hunt.Cohort(pair[0]);
    Check(first==hunt.Cohort(pair[1]),"F1+F2 together become one cohort");
    hunt.Start(1,{selection[3]},HuntTactics::GROUP,130,10,defense,10);
    Check(hunt.Cohort(selection[3])!=first && hunt.Cohort(pair[0])==first,"independent orders retain separate cohorts");
    world[prey].alive=false; hunt.Execute(140,10,defense,10);
    Check(hunt.m_Groups.back().target==base,"groups advance to enemy base after field prey is exhausted");
    bytes.clear(); Check(hunt.Save(),"dynamic cohorts serialize"); const auto saved=bytes;
    HuntTactics loaded; cursor=0; Check(loaded.Load() && loaded.Size()==hunt.Size() && cursor==bytes.size(),"all members and cohorts restore with exact byte consumption");
    loaded.PostLoad(); Check(loaded.HasJob(pair[0]+10000) && loaded.Cohort(pair[0]+10000)==first,"saved handles remap without merging cohorts");
    bytes=saved; bytes.pop_back(); cursor=0; HuntTactics bad;
    Check(!bad.Load(),"truncated dynamic save is rejected");
    Reset(); hunt.Init(); selection.clear();
    for(int i=0;i<8;++i) selection.push_back(Add(1,i==7?"CLASS_ASSAULTTANK":"CLASS_WINGMAN",0,0));
    Add(2,"CLASS_SCAVENGER",0,1000);
    hunt.Start(1,selection,HuntTactics::ADAPTIVE,0,10,defense,10);
    Check(hunt.m_Members[0].role==1 && hunt.m_Members[1].role==2 && hunt.m_Members[7].role==0,"Adaptive assigns scouts, flankers and heavy main force");
    Check(world[selection[0]].goal.z>world[selection[7]].goal.z && fabsf(world[selection[1]].goal.x)>fabsf(world[selection[7]].goal.x),"scouts lead, flankers spread, heavies form the main force");
    world[selection[0]].health=0.05f; repairAvailable=true;
    hunt.Execute(10,10,defense,10);
    Check(world[selection[0]].cmd==CMD_GET_REPAIR,"wounded scout temporarily resupplies");
    world[selection[0]].health=1; hunt.Execute(20,10,defense,10);
    Check(hunt.HasJob(selection[0]) && world[selection[0]].cmd!=CMD_GET_REPAIR,"repaired scout resumes its original cohort");
    // A wounded hunter with no pod or bay drives home, and takes a pod as
    // soon as one is there instead of waiting at home for good.
    Reset(); hunt.Init(); Handle wounded=Add(1,"CLASS_WINGMAN",600,600); homeSlot=Add(1,"CLASS_RECYCLER",-600,-600);
    hunt.Start(1,{wounded},HuntTactics::GROUP,0,10,defense,10);
    world[wounded].health=0.05f; hunt.Execute(10,10,defense,10);
    Check(world[wounded].cmd==CMD_GO && hunt.m_Members[0].repairDepot==2,"a wounded hunter without pods or a bay drives home");
    world[wounded].pos=Vector(-580,0,-580); hunt.Execute(150,10,defense,10);
    Check(hunt.m_Members[0].repairDepot==2 && world[wounded].cmd!=CMD_GET_REPAIR,"at home with nothing to repair at, it waits");
    Handle pod=Add(0,"CLASS_POWERUP",-560,-600); repairAvailable=true; hunt.Execute(400,10,defense,10);
    Check(world[wounded].cmd==CMD_GET_REPAIR && world[wounded].who==pod && hunt.HasJob(wounded),"a pod built at home is taken at the next look");
    Reset(); hunt.Init(); Handle player=Add(1,"CLASS_WINGMAN",0,0); world[player].player=true;
    Handle allied=Add(3,"CLASS_WINGMAN",0,0),medic=Add(1,"CLASS_SERVICE",0,0),unit=Add(1,"CLASS_WINGMAN",0,0);
    Check(hunt.Start(1,{player,allied,medic,unit,unit},HuntTactics::GROUP,0,10,defense,10)==1,"player, allies, medics and duplicate handles are excluded");
    const auto initial=world[unit].goal;
    hunt.Execute(100,10,defense,10);
    Check(DistanceXZ(initial,world[unit].goal)>10,"stationary hunter receives a recovery destination");
    Reset(); hunt.Init(); unit=Add(1,"CLASS_ASSAULTTANK",0,0); prey=Add(2,"CLASS_WINGMAN",0,120);
    hunt.Start(1,{unit},HuntTactics::GROUP,0,10,defense,10);
    Check(world[unit].cmd==CMD_ATTACK,"nearby enemy immediately receives attack");
    for(int turn=10;turn<=70;turn+=10) hunt.Execute(turn,10,defense,10);
    Check(world[unit].cmd==CMD_GO && hunt.HasJob(unit),"stalled native Attack gets a movement recovery while retaining Hunt");
    Reset(); hunt.Init(); unit=Add(1,"CLASS_WINGMAN",0,0); prey=Add(2,"CLASS_WINGMAN",0,120);
    hunt.Start(1,{unit},HuntTactics::GROUP,0,10,defense,10);
    for(int turn=10;turn<=100;turn+=10) { world[prey].health-=0.01f; hunt.Execute(turn,10,defense,10); }
    Check(world[unit].cmd==CMD_ATTACK,"a stationary unit dealing damage is allowed to continue firing");
    Reset(); hunt.Init(); selection.clear();
    for(int i=0;i<2048;++i) selection.push_back(Add(1,"CLASS_WINGMAN",(float)(i%50),(float)(i/50)));
    hunt.Start(1,selection,HuntTactics::GROUP,0,10,defense,10);
    hunt.Execute(10,10,defense,10); all=true;
    for(Handle h:selection) all=all && hunt.HasJob(h) && world[h].cmd==CMD_GO;
    Check(all && hunt.Size()==2048,"2048-member group keeps every craft active on successive ticks");
    Reset(); hunt.Init(); std::vector<Handle> fighting,travelling;
    for(int i=0;i<512;++i) fighting.push_back(Add(1,"CLASS_WINGMAN",0,0));
    for(int i=0;i<512;++i) travelling.push_back(Add(1,"CLASS_ASSAULTTANK",-1400,-1400));
    prey=Add(2,"CLASS_WINGMAN",0,120); Add(2,"CLASS_SCAVENGER",-400,-400);
    hunt.Start(1,fighting,HuntTactics::GROUP,0,10,defense,10);
    hunt.Start(1,travelling,HuntTactics::GROUP,0,10,defense,10);
    for(int turn=10;turn<=50;turn+=10) {
        world[prey].health-=0.01f; hunt.Execute(turn,10,defense,10);
        bool fightingActive=true,travelActive=true;
        for(Handle h:fighting) fightingActive=fightingActive && hunt.HasJob(h) && world[h].cmd==CMD_ATTACK;
        for(Handle h:travelling) travelActive=travelActive && hunt.HasJob(h) && world[h].cmd==CMD_GO;
        Check(fightingActive && travelActive,"all 512 travelling units remain active while an independent 512-member cohort fights");
    }
    world[prey].alive=false; hunt.Execute(60,10,defense,10); all=true;
    for(Handle h:fighting) all=all && hunt.HasJob(h) && world[h].cmd==CMD_GO;
    Check(all && hunt.Size()==1024,"every fighter resumes advancing after its prey dies without dropping the other cohort");
    Reset(); hunt.Init(); DunesArea(); selection.clear();
    for(int i=0;i<48;++i) selection.push_back(Add(1,"CLASS_WINGMAN",0,0));
    hunt.Start(1,selection,HuntTactics::CHAOS,0,10,defense,10);
    all=true; int quadrants=0; std::set<int> firstRoute;
    for(int turn=10;turn<=320;turn+=10) {
        for(Handle h:selection) {
            all=all && InDunes(world[h].goal) && world[h].cmd==CMD_GO;
            const Vector p=world[h].goal;
            quadrants|=1<<((p.x>-36.7065f?1:0)+(p.z>-79.7215f?2:0));
            world[h].pos=p;
        }
        firstRoute.insert((int)world[selection[0]].goal.x*4000+(int)world[selection[0]].goal.z);
        hunt.Execute(turn,10,defense,10);
    }
    Check(all,"Dunes authored edge_path contains every circulating Chaos goal despite larger terrain extents");
    Check(quadrants==15 && firstRoute.size()>=12,"circulation covers every direction and advances around a loop instead of a fixed grid column");
    Reset(); hunt.Init(); DunesArea(); unit=Add(1,"CLASS_WINGMAN",0,0); base=Add(2,"CLASS_RECYCLER",600,600);
    hunt.Start(1,{unit},HuntTactics::CHAOS,0,10,defense,10);
    Check(hunt.m_Members[0].target!=base && world[unit].who!=base && DistanceXZ(world[unit].goal,world[base].pos)>240,"Chaos circulates around field positions rather than advancing to an enemy base when no prey exists");
    Reset(); hunt.Init(); DunesArea(); unit=Add(1,"CLASS_WINGMAN",0,0); prey=Add(2,"CLASS_SCAVENGER",0,100); base=Add(2,"CLASS_RECYCLER",600,600);
    hunt.Start(1,{unit},HuntTactics::CHAOS,0,10,defense,10);
    Check(world[unit].cmd==CMD_ATTACK && world[unit].who==prey,"circulating Chaos aggressively intercepts nearby field prey");
    world[prey].alive=false; hunt.Execute(10,10,defense,10);
    Check(world[unit].cmd==CMD_GO && hunt.m_Members[0].target!=base && InDunes(world[unit].goal),"after a kill Chaos resumes circulation without switching to a base assault");
    Reset(); hunt.Init(); DunesArea(); unit=Add(1,"CLASS_WINGMAN",0,0); prey=Add(2,"CLASS_WINGMAN",0,100);
    hunt.Start(1,{unit},HuntTactics::CHAOS,0,10,defense,10); world[prey].pos=Vector(1600,0,0); hunt.Execute(10,10,defense,10);
    Check(world[unit].cmd==CMD_GO && InDunes(world[unit].goal) && hunt.m_Members[0].target!=prey,"a target leaving the playable area cannot pull its hunter out after it");
    Reset(); hunt.Init(); DunesArea(); unit=Add(1,"CLASS_WINGMAN",1600,0);
    hunt.Start(1,{unit},HuntTactics::CHAOS,0,10,defense,10);
    Check(InDunes(world[unit].goal) && world[unit].pos.x==1600 && hunt.HasJob(unit),"already escaped hunters drive back inside while preserving the job and physical position");
    hunt.m_Members[0].goal=Vector(1800,0,1800); hunt.Restore(unit);
    Check(InDunes(world[unit].goal),"restoring a legacy off-map destination clamps it to current playable bounds");
    Reset(); hunt.Init(); DunesArea(); groundShift=5000; unit=Add(1,"CLASS_WINGMAN",0,0);
    hunt.Start(1,{unit},HuntTactics::CHAOS,0,10,defense,10);
    Check(InDunes(world[unit].goal),"ground-search adjustment is clamped again before a movement order");
    for(int mode=HuntTactics::GROUP;mode<=HuntTactics::ADAPTIVE;++mode) {
        Reset(); hunt.Init(); DunesArea(); selection.clear();
        for(int i=0;i<64;++i) selection.push_back(Add(1,"CLASS_WINGMAN",0,0));
        Add(2,"CLASS_WINGMAN",700,700);
        hunt.Start(1,selection,mode,0,10,defense,10); all=true;
        for(int turn=10;turn<=100;turn+=10) {
            for(Handle h:selection) { all=all && InDunes(world[h].goal); world[h].pos=world[h].goal; }
            hunt.Execute(turn,10,defense,10);
        }
        Check(all,"Group and Adaptive formation offsets also respect authored playable bounds");
    }
    Reset(); hunt.Init(); DunesArea(); unit=Add(1,"CLASS_WINGMAN",0,0); Add(1,"CLASS_SERVICE",1600,0);
    world[unit].health=0.05f; repairAvailable=true;
    hunt.Start(1,{unit},HuntTactics::CHAOS,0,10,defense,10);
    Check(world[unit].cmd!=CMD_GET_REPAIR && InDunes(world[unit].goal),"an off-map repair station cannot pull a circulating hunter out of bounds");
    {
        // A Chaos hunter drawn up a cliff wall by a target on the ridge (seen
        // in play): it leaves that target, goes down the way the ground falls,
        // and leaves it alone while it stands above; once it comes down, the
        // hunter takes it again.
        Reset(); hunt.Init(); cliffX=100.0f;
        const Handle climber=Add(1,"CLASS_WINGMAN",60,0);
        const Handle ridge=Add(2,"CLASS_WINGMAN",150,0); world[ridge].pos.y=60.0f;
        hunt.Start(1,{climber},HuntTactics::CHAOS,0,10,defense,10);
        Check(world[climber].cmd==CMD_ATTACK && world[climber].who==ridge,"a Chaos hunter takes the enemy on the ridge");
        world[climber].pos=Vector(110,32,0); hunt.Execute(10,10,defense,10);
        Check(world[climber].cmd==CMD_GO && world[climber].goal.x<100.0f && hunt.m_Members[0].target==0 && hunt.m_Members[0].avoid==ridge,
            "a hunter on a cliff wall leaves its target and goes down the way the ground falls");
        world[climber].pos=Vector(60,0,0); hunt.Execute(20,10,defense,10);
        Check(!(world[climber].cmd==CMD_ATTACK && world[climber].who==ridge) && hunt.m_Members[0].avoid==ridge,
            "the target on the ridge is left alone while it stands above");
        bytes.clear(); hunt.Save(); cursor=0; HuntTactics wall; Check(wall.Load() && cursor==bytes.size(),"the left-alone target is saved");
        wall.PostLoad(); Check(wall.m_Members[0].avoid==ridge+10000,"and converted on a load or a join");
        world[ridge].pos=Vector(90,0,0); hunt.Execute(30,10,defense,10);
        Check(world[climber].cmd==CMD_ATTACK && world[climber].who==ridge && hunt.m_Members[0].avoid==0,
            "come down, the target is hunted again");
        world[climber].pos=Vector(60,30,0); hunt.Execute(40,10,defense,10);
        Check(world[climber].cmd==CMD_ATTACK,"a hunter in the air above the plain is no wall climber");
    }
    printf("%s: %d executed Hunt checks.\n",failures?"FAIL":"PASS",checks);
    return failures?1:0;
}
