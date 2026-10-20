#include <vector>
#include <string>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#define private public
#include "UnitOrders.h"
#undef private
#include "ControllerFixtureInit.h"
#include "SkirmishLayout.h"

struct Object { int team, group; const char *cls; const char *odf; };
static std::vector<Object> objects;
static bool teamplay = true;
static int checks;
static void Check(bool Pass, const char *What)
{
	++checks;
	if(!Pass) { fprintf(stderr, "FAIL: %s\n", What); exit(1); }
}
static Handle Add(const char *Class, const char *ODF, int Group, int Team = 1)
{
	objects.push_back({ Team, Group, Class, ODF });
	return (Handle)objects.size();
}
static bool IsAround(Handle h) { return h > 0 && (size_t)h <= objects.size(); }
static bool IsAlive2(Handle h) { return IsAround(h); }
static bool IsPlayer(Handle) { return false; }
static bool IsDeployed(Handle) { return false; }
static bool IsBuilding(Handle h) { return !_stricmp(objects[h - 1].cls, "CLASS_RECYCLER"); }
static bool IsCraftButNotPerson(Handle h) { return IsAround(h) && !IsBuilding(h); }
static bool IsTeamplayOn() { return teamplay; }
static int GetTeamNum(Handle h) { return objects[h - 1].team; }
static int GetGroup(Handle h) { return objects[h - 1].group; }
static void SetGroup(Handle h, int Group) { objects[h - 1].group = Group; }
enum { Get_GOClass, Get_CFG };
static void GetObjInfo(Handle h, int Kind, char *Out) { strcpy_s(Out, 64, Kind == Get_CFG ? objects[h - 1].odf : objects[h - 1].cls); }
static bool GetAllGameObjectHandles(size_t &Count, Handle *Out)
{
	Count = objects.size();
	if(Out) for(size_t i = 0; i < Count; ++i) Out[i] = (Handle)i + 1;
	return true;
}
static void CleanODFName(char *) {} // Fixture ODF names already have no path or extension.
static void VrvLog(const char *, ...) {}
HealAll::HealAll() { memset(this, 0, sizeof(*this)); }
UnitDefense::UnitDefense() { InitDefenseFixture(*this); }
UnitOrders::UnitOrders() { InitOrdersFixture(*this); m_Tail.settings.StackGroups = 1; m_LastTPS = 20; }
UnitOrders::~UnitOrders() {}
#include "group_orders_impl.inc"

int main()
{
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
		Check(GetGroup(rocket) == 4, "overflow combat units fill one combat group before spilling");
	}
	Handle walker = Add("CLASS_WALKER", "ivwalk_vsr", 0);
	orders.StackIntoSameGroup(walker);
	Check(GetGroup(walker) == 3 || GetGroup(walker) == 5, "a full ten-member combat group spills to another combat group");
	int counts[11] = { 0 };
	for(const Object &object : objects) if(object.group >= 1 && object.group <= 5) ++counts[object.group];
	Check(counts[1] == 3 && counts[4] == 10 && counts[GetGroup(walker)] == 2, "overflow never occupies medic slots or exceeds ten members");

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
	SetGroup(medics[0], 0);
	orders.ConsolidateGroups(1);
	Check(GetGroup(medics[0]) == 0, "manual grouping remains authoritative after startup allocation");
#else
	Check(false, "spawn-time group allocation is missing");
#endif
	printf("PASS: %d executed manual-group, starting-medic and combat-overflow checks.\n", checks);
}
