#include "WorldObjectIndex.h"
#include <vector>
#include <algorithm>
#include <cmath>
#include <string>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#define private public
#include "UnitOrders.h"
#undef private
#include "ControllerFixtureInit.h"
#include "SkirmishLayout.h"

struct Object { int team, group; const char *cls; const char *odf; Vector pos; bool player=false; };
static std::vector<Object> objects;
static bool remappedHandles, reverseEnumeration;
static Handle HandleAt(int index) { return remappedHandles ? 70000-index*17 : index+1; }
static int IndexOf(Handle h) { return remappedHandles ? (70000-h)/17 : h-1; }
static bool teamplay = true;
static bool network = true;
static bool IsNetworkOn() { return network; }
static int checks;
static void Check(bool Pass, const char *What)
{
	++checks;
	if(!Pass) { fprintf(stderr, "FAIL: %s\n", What); exit(1); }
}
static Handle Add(const char *Class, const char *ODF, int Group, int Team = 1, Vector Pos = Vector())
{
	objects.push_back({ Team, Group, Class, ODF, Pos });
	return HandleAt((int)objects.size()-1);
}
static bool IsAround(Handle h) { const int i=IndexOf(h); return i>=0 && (size_t)i<objects.size() && HandleAt(i)==h; }
static bool IsAlive2(Handle h) { return IsAround(h); }
static bool IsPlayer(Handle h) { return objects[IndexOf(h)].player; }
static bool IsDeployed(Handle) { return false; }
static bool IsBuilding(Handle h) { return !_stricmp(objects[IndexOf(h)].cls, "CLASS_RECYCLER"); }
static bool IsCraftButNotPerson(Handle h) { return IsAround(h) && !IsBuilding(h); }
static bool IsTeamplayOn() { return teamplay; }
static int GetTeamNum(Handle h) { return objects[IndexOf(h)].team; }
static int GetGroup(Handle h) { return objects[IndexOf(h)].group; }
static void SetGroup(Handle h, int Group) { objects[IndexOf(h)].group = Group; }
void GetPosition(Handle h, Vector &out) { out=objects[IndexOf(h)].pos; }
enum { Get_GOClass, Get_CFG };
static void GetObjInfo(Handle h, int Kind, char *Out) { strcpy_s(Out, 64, Kind == Get_CFG ? objects[IndexOf(h)].odf : objects[IndexOf(h)].cls); }
static bool GetAllGameObjectHandles(size_t &Count, Handle *Out)
{
	Count = objects.size();
	if(Out) for(size_t i = 0; i < Count; ++i) Out[i] = HandleAt((int)(reverseEnumeration?Count-1-i:i));
	return true;
}
static void CleanODFName(char *) {} // Fixture ODF names already have no path or extension.
// Team 1 has a human player; team 2 is a computer (IsHumanTeam).
static Handle GetPlayerHandle(int Team) { return Team == 1 ? 99999 : 0; }
static int GetFirstAlliedTeam(int Team) { return Team; }
static int GetLastAlliedTeam(int Team) { return Team; }
static void VrvLog(const char *, ...) {}
HealAll::HealAll() { memset(this, 0, sizeof(*this)); }
UnitDefense::UnitDefense() { InitDefenseFixture(*this); }
UnitOrders::UnitOrders() { InitOrdersFixture(*this); m_Tail.settings.StackGroups = 1; m_LastTPS = 20; }
UnitOrders::~UnitOrders() {}
#include "group_orders_impl.inc"

int main()
{
	{
		const int occupied[6]={0,2,4,3,8,1};
		const bool sameType[6]={false,false,false,false,false,true};
		Check(SkirmishLayout::ChooseSquadGroup(5,occupied,sameType)==5,
			"full command panel retains the exact unit type before considering other categories");
	}
	UnitOrders orders;
	orders.m_TurnCounter = 600;
	Handle first = Add("CLASS_SERVICE", "ivserv_vsr", 0);
	Handle second = Add("CLASS_SERVICE", "ivserv_vsr", 1);
	for(int i = 0; i < 20; ++i) orders.ConsolidateGroups(1);
	Check(GetGroup(first) == 0, "a manually ungrouped Service truck stays ungrouped");
	SetGroup(first, 3);
	for(int i = 0; i < 20; ++i) orders.ConsolidateGroups(1);
	Check(GetGroup(first) == 3 && GetGroup(second) == 1, "manual visible groups are never merged back by type");
	SetGroup(first, 7);
	orders.ConsolidateGroups(1);
	Check(GetGroup(first) >= 1 && GetGroup(first) <= 5, "inaccessible teammate slots are still recovered");
	Handle rig = Add("CLASS_CONSTRUCTIONRIG", "ivcons_vsr", 8);
	for(int i = 0; i < 20; ++i) orders.ConsolidateGroups(1);
	Check(GetGroup(rig) == 8, "constructors on F9 (group 8) are preserved and never reset");
	objects.clear();
	Add("CLASS_SERVICE", "ivserv_vsr", 1); Add("CLASS_SERVICE", "ivserv_vsr", 1); Add("CLASS_SERVICE", "ivserv_vsr", 1);
	Add("CLASS_SCAVENGER", "ivscav_vsr", 2);
	Add("CLASS_TURRETTANK", "ivturr_vsr", 3);
	for(int i = 0; i < 3; ++i) Add("CLASS_WINGMAN", "ivtank_vsr", 4);
	Add("CLASS_WINGMAN", "ivscout_vsr", 5);
	for(int i = 0; i < 7; ++i)
	{
		Handle rocket = Add("CLASS_ASSAULTTANK", "ivrocket_vsr", 0);
		orders.StackIntoSameGroup(rocket);
		Check(GetGroup(rocket) == 3, "combat overflow stays with combat and never enters the earlier service groups");
	}
	Handle walker = Add("CLASS_WALKER", "ivwalk_vsr", 0);
	orders.StackIntoSameGroup(walker);
	Check(GetGroup(walker) == 3, "another combat type can share the compatible combat group");
	int counts[11] = { 0 };
	for(const Object &object : objects) if(object.group >= 1 && object.group <= 5) ++counts[object.group];
	Check(counts[1] == 3 && counts[2] == 1 && counts[3] == 9 && counts[4] == 3, "combat overflow leaves support groups unchanged and stays below ten");
	Handle sameWalker=Add("CLASS_WALKER","ivwalk_vsr",0);orders.StackIntoSameGroup(sameWalker);
	Handle nextWalker=Add("CLASS_WALKER","ivwalk_vsr",0);orders.StackIntoSameGroup(nextWalker);
	Check(GetGroup(sameWalker)==3&&GetGroup(nextWalker)==4,"a full combat group spills only to the next combat group");
	Handle support=Add("CLASS_TUG","ivtug",0);orders.StackIntoSameGroup(support);
	Check(GetGroup(support)==1,"support overflow shares the support category instead of entering combat");
	objects.clear();
	for(int g=1;g<=5;++g) for(int i=0;i<(g==1?1:10);++i) Add(g==1?"CLASS_SERVICE":"CLASS_WINGMAN",g==1?"ivserv":"ivtank",g);
	Handle blockedCombat=Add("CLASS_ARTILLERY","ivartl",0);orders.StackIntoSameGroup(blockedCombat);
	Check(GetGroup(blockedCombat)==0,"combat waits when only support seats remain");
	objects.clear();
	Handle playerCraft=Add("CLASS_WINGMAN","ivscout",1);objects[IndexOf(playerCraft)].player=true;
	for(int g=2;g<=5;++g) Add("CLASS_SCAVENGER","ivscav",g);
	Handle playerSafe=Add("CLASS_TUG","ivtug",0);orders.StackIntoSameGroup(playerSafe);
	Check(GetGroup(playerCraft)==1&&GetGroup(playerSafe)==2,"the player's own combat craft reserves its category without being moved");

#if VRV_STARTING_GROUPS
	objects.clear();
	std::vector<Handle> starting;
	for(int i = 0; i < 5; ++i) starting.push_back(Add("CLASS_WINGMAN", i % 2 ? "ivtank_vsr" : "ivscout_vsr", i + 1));
	Handle medics[3];
	for(int i = 0; i < 3; ++i) { medics[i] = Add(i == 1 ? "CLASS_SERVICEH" : "CLASS_SERVICE", "ivserv_vsr", i + 1); starting.push_back(medics[i]); }
	Handle scav = Add("CLASS_SCAVENGER", "ivscav_vsr", 4); starting.push_back(scav);
	SetStartingSquadGroups(starting);
	Check(GetGroup(medics[0]) == GetGroup(medics[1]) && GetGroup(medics[1]) == GetGroup(medics[2]), "three starting medics share one group, including different service classes");
	Check(GetGroup(scav) != GetGroup(medics[0]), "starting scavengers have a separate group");
	const int battleGroup=GetGroup(starting[0]);
	for(int i=0;i<5;++i) Check(GetGroup(starting[i])==battleGroup,"MPI starting tanks and scouts share one battle group");
	Check(battleGroup!=GetGroup(scav) && battleGroup!=GetGroup(medics[0]),"MPI starting combat never mixes with medics or scavengers");
	SetGroup(medics[0],0);
	orders.ConsolidateGroups(1);
	Check(GetGroup(medics[0])==0,"manual grouping remains authoritative after startup allocation");
	for(bool net:{false,true}) {
		objects.clear(); network=net;
		std::vector<Handle> force;
		const Handle turret=Add("CLASS_TURRETTANK","ivturr",3); force.push_back(turret);
		const Handle human=Add("CLASS_WINGMAN","ivscout",1);objects[IndexOf(human)].player=true;force.push_back(human);
		for(int i=0;i<13;++i) force.push_back(Add(i%2?"CLASS_ASSAULTTANK":"CLASS_WINGMAN",i%2?"ivrocket":"ivscout",i%5+1));
		SetStartingSquadGroups(force);
		if(net) {
			const int group=GetGroup(force[2]);
			for(int i=2;i<11;++i) Check(GetGroup(force[i])==group,"mixed MPI start fills a common battle group before opening another");
			Check(GetGroup(force[11])!=group,"the player's craft counts toward the ten-seat capacity");
			for(int i=2;i<15;++i) Check(GetGroup(force[i])!=GetGroup(turret),"starting turrets retain their separate deployment group");
		} else Check(GetGroup(force[2])!=GetGroup(force[3]),"IA startup keeps exact-type groups");
		Check(GetGroup(human)==1,"startup grouping never moves the player's own craft");
		int seats[11]={};for(const auto &o:objects) if(o.group>0 && o.group<=5) ++seats[o.group];
		for(int g=1;g<=5;++g) Check(seats[g]<=10,"startup never overfills a visible command group");
	}
	network=true;
	objects.clear();
	const Handle manual=Add("CLASS_WINGMAN","ivscout",0);SetGroup(manual,4);
	orders.ConsolidateGroups(1);Check(GetGroup(manual)==4,"visible manual combat groups remain authoritative after startup");
#else
	Check(false, "spawn-time group allocation is missing");
#endif
	for(bool remapped : {false,true}) for(bool reversed : {true,false}) {
		objects.clear(); remappedHandles=remapped; reverseEnumeration=reversed; teamplay=true;
		const Handle scout=Add("CLASS_WINGMAN","ivscout_vsr",7);
		const Handle rocket=Add("CLASS_ASSAULTTANK","ivrocket_vsr",8);
		const Handle foreign=Add("CLASS_WINGMAN","ivtank_vsr",8,2);
		orders.ConsolidateGroups(1);
		Check(GetGroup(scout)==1 && GetGroup(rocket)==2,
			"recovery preserves the same old-group order across reversed scans and remapped peer handles");
		Check(GetGroup(foreign)==8,"recovery never changes another human team's groups");

		objects.clear();
		for(int i=0;i<9;++i) Add("CLASS_WINGMAN","ivscout_vsr",1);
		const Handle left=Add("CLASS_WINGMAN","ivscout_vsr",7,1,Vector(-20,0,0));
		const Handle right=Add("CLASS_WINGMAN","ivscout_vsr",7,1,Vector(20,0,0));
		orders.ConsolidateGroups(1);
		Check(GetGroup(left)==1 && GetGroup(right)==2,
			"same-kind recovery ties use synchronized place before filling the last matching vacancy");

		objects.clear();
		for(int i=0;i<9;++i) Add("CLASS_WINGMAN","ivscout_vsr",1);
		const Handle twinA=Add("CLASS_WINGMAN",remapped?"IVSCOUT_VSR":"ivscout_vsr",7);
		const Handle twinB=Add("CLASS_WINGMAN","ivscout_vsr",7);
		orders.ConsolidateGroups(1);
		Check(GetGroup(twinA)==2 && GetGroup(twinB)==2,
			"coincident recovery twins reserve one whole visible group instead of choosing who gets a last slot");
		orders.ConsolidateGroups(1);
		Check(GetGroup(twinA)==2 && GetGroup(twinB)==2,"repeated recovery preserves the now-visible twin group");
		int twinCounts[6]={}; for(const auto &o:objects) if(o.group>=1 && o.group<=5) ++twinCounts[o.group];
		Check(twinCounts[1]==9 && twinCounts[2]==2,"batch recovery neither fills a partial vacancy nor exceeds ten members");

		objects.clear();
		for(int g=1;g<=5;++g) for(int i=0;i<(g==1?9:10);++i) Add("CLASS_WINGMAN","ivscout_vsr",g);
		const Handle waitA=Add("CLASS_WINGMAN","ivscout_vsr",7),waitB=Add("CLASS_WINGMAN","ivscout_vsr",7);
		orders.ConsolidateGroups(1);
		Check(GetGroup(waitA)==7 && GetGroup(waitB)==7,
			"an indistinguishable batch with insufficient capacity defers without a peer-local partial winner");
		objects[IndexOf(waitB)].pos.x=1;
		orders.ConsolidateGroups(1);
		Check(GetGroup(waitA)==1 && GetGroup(waitB)==7,
			"once a batch separates, the same logical craft can use the remaining vacancy on both peers");

		objects.clear();
		for(int i=0;i<11;++i) Add("CLASS_WINGMAN","ivscout_vsr",7);
		orders.ConsolidateGroups(1);
		bool deferred=true; for(const auto &o:objects) deferred=deferred && o.group==7;
		Check(deferred,"an indistinguishable batch larger than one native squad never partially overflows a visible group");

		objects.clear(); teamplay=false;
		const Handle visibleSeven=Add("CLASS_WINGMAN","ivscout_vsr",7);
		const Handle visibleEight=Add("CLASS_ASSAULTTANK","ivrocket_vsr",8);
		const Handle invalidTen=Add("CLASS_WINGMAN","ivtank_vsr",10);
		orders.ConsolidateGroups(1);
		Check(GetGroup(visibleSeven)==7 && GetGroup(visibleEight)==8,"FFA preserves native visible groups seven and eight on either peer");
		Check(GetGroup(invalidTen)>=1 && GetGroup(invalidTen)<=9,"FFA still recovers a genuinely inaccessible group into its own visible range");
	}
	remappedHandles=reverseEnumeration=false;
#if VRV_BOARDED_GROUPS
	// T-785: the engine gives a craft a pilot of a human team gets into that
	// team's first empty group. VRV notes the group it had while empty and
	// puts it back there.
	{
		objects.clear(); teamplay=true; network=false;
		UnitOrders boarding; boarding.m_ReactiveGoto=1; boarding.m_TurnCounter=1234; boarding.m_NumNewUnits=0;
		const Handle a=Add("CLASS_MORPHTANK","fvscoutm_vsr",2), b=Add("CLASS_MORPHTANK","fvscoutm_vsr",2);
		const Handle pilot=Add("CLASS_PERSON","fspilo",0);
		boarding.NoteBoarding(pilot,a); boarding.NoteBoarding(pilot,a);
		Check(boarding.m_NumNewUnits==1 && boarding.m_NewUnit[0]==a && boarding.m_NewUnitTurn[0]==1234 &&
			boarding.m_NewUnitCmd[0]==kBOARDED_BASE-3,"a boarded craft is queued once with the group it had while empty");
		SetGroup(a,3); // the engine's choice: the first empty group
		boarding.RegroupBoarded(a,2);
		Check(GetGroup(a)==2 && GetGroup(b)==2,"a boarded craft goes back to the group of its fellows");
		boarding.RegroupBoarded(a,2);
		Check(GetGroup(a)==2,"regrouping a craft already in its group changes nothing");

		objects[IndexOf(pilot)].player=true; boarding.m_NumNewUnits=0;
		boarding.NoteBoarding(pilot,b);
		Check(boarding.m_NumNewUnits==0,"the player's own entry is not regrouped");
		objects[IndexOf(pilot)].player=false; objects[IndexOf(pilot)].team=2;
		boarding.NoteBoarding(pilot,b);
		Check(boarding.m_NumNewUnits==0,"a computer team's boarding is left to its AI");
		objects[IndexOf(pilot)].team=1; boarding.m_ReactiveGoto=0;
		boarding.NoteBoarding(pilot,b);
		Check(boarding.m_NumNewUnits==0,"without VRV automation a boarding is not noted");
		boarding.m_ReactiveGoto=1;
		const Handle foreign=Add("CLASS_MORPHTANK","fvscoutm_vsr",4,2);
		boarding.NoteBoarding(pilot,foreign);
		Check(boarding.m_NumNewUnits==1 && boarding.m_NewUnitCmd[0]==kBOARDED_BASE,"another team's group number is not kept");

		// Its fellows gone: it joins a group of its own type instead.
		objects.clear();
		const Handle alone=Add("CLASS_MORPHTANK","fvscoutm_vsr",3);
		Add("CLASS_WINGMAN","ivtank_vsr",1); Add("CLASS_MORPHTANK","fvscoutm_vsr",4);
		boarding.RegroupBoarded(alone,2);
		Check(GetGroup(alone)==4,"a boarded craft with an empty old group joins its own type");
		// The old group filled up meanwhile.
		objects.clear();
		const Handle late=Add("CLASS_MORPHTANK","fvscoutm_vsr",3);
		for(int i=0;i<10;++i) Add("CLASS_MORPHTANK","fvscoutm_vsr",2);
		boarding.RegroupBoarded(late,2);
		Check(GetGroup(late)!=2 && GetGroup(late)>=1 && GetGroup(late)<=5,"a boarded craft never overfills its old group");
		// Base group or ungrouped: the player's choice, never restored.
		objects.clear();
		const Handle based=Add("CLASS_MORPHTANK","fvscoutm_vsr",3);
		Add("CLASS_WINGMAN","ivtank_vsr",0); Add("CLASS_MORPHTANK","fvscoutm_vsr",5);
		boarding.RegroupBoarded(based,0);
		Check(GetGroup(based)==5,"group 0 is not restored; the craft joins its own type");
		network=true;
	}
#else
	Check(false, "boarded craft regrouping is missing");
#endif
	printf("PASS: %d executed manual-group, starting-medic and combat-overflow checks.\n", checks);
}
