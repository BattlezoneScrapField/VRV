// The size of every record a VRV save writes from a member range or a raw
// struct (tools/Test-SaveShape.ps1 compares them with SaveShape.expected).
// The game reads a save record by record and refuses one of another size;
// a record that grew without a new tail tag cost every older save all of
// VRV after it (the Defend turret in 0.3.11, Heal All's trucks in 0.3.14).
#include <cstddef>
#include <cstdio>
#include <vector>
#include <map>
#include <set>
#include <string>
#include <memory>
#include <functional>
#include <algorithm>
#define private public
#define protected public
#include "shared/CpuDirector.h"
#include "shared/HealAll.h"
#include "shared/UnitDefense.h"
#include "shared/CpuTactics.h"
#include "shared/HoverAces.h"
#include "shared/PlayerRestore.h"
#include "strategy/VRVStrat.h"
#include "instant/InstantMission.h"
#undef private
#undef protected

#define RANGE(T, P, E) printf("%-16s %c %d\n", #T, #P[0], (int)((offsetof(T, P##_last) - offsetof(T, P##_first)) / sizeof(E)) - 1)
#define SIZE(N, X) printf("%-16s %s %d\n", N, #X, (int)sizeof(X))

int main()
{
	RANGE(CpuDirector, b, bool); RANGE(CpuDirector, h, Handle); RANGE(CpuDirector, i, int);
	RANGE(AiDispatch, b, bool); RANGE(AiDispatch, f, float); RANGE(AiDispatch, h, Handle); RANGE(AiDispatch, i, int);
	RANGE(PlayerRestore, f, float); RANGE(PlayerRestore, h, Handle); RANGE(PlayerRestore, i, int);
	RANGE(Portals, f, float); RANGE(Portals, h, Handle); RANGE(Portals, i, int);
	RANGE(Carriers, f, float); RANGE(Carriers, h, Handle); RANGE(Carriers, i, int);
	RANGE(Attachments, f, float); RANGE(Attachments, h, Handle); RANGE(Attachments, i, int);
	RANGE(WorldRules, b, bool); RANGE(WorldRules, f, float); RANGE(WorldRules, h, Handle); RANGE(WorldRules, i, int);
	RANGE(UnitOrders, f, float); RANGE(UnitOrders, h, Handle); RANGE(UnitOrders, i, int);
	RANGE(Strategy02, b, bool); RANGE(Strategy02, f, float); RANGE(Strategy02, h, Handle); RANGE(Strategy02, i, int);
	RANGE(instantMission, b, bool); RANGE(instantMission, f, float); RANGE(instantMission, h, Handle); RANGE(instantMission, i, int);
	SIZE("UnitOrders", UnitOrders::m_Tail); SIZE("UnitOrders", UnitOrders::m_Build);
	SIZE("HealAll", HealAll::Settings); SIZE("HealAll", HealAll::m_Truck); SIZE("HealAll", HealAll::m_OrderTurn);
	SIZE("UnitDefense", UnitDefense::m_Unit[0]); SIZE("UnitDefense", UnitDefense::m_Turret[0]); SIZE("UnitDefense", UnitDefense::m_Foe[0]);
	SIZE("UnitDefense", UnitDefense::m_ScavEntry[0]); SIZE("UnitDefense", UnitDefense::m_Gun[0]); SIZE("UnitDefense", UnitDefense::m_Soft[0]);
	SIZE("UnitDefense", UnitDefense::m_Pod[0]); SIZE("UnitDefense", UnitDefense::m_ScrapZone[0]);
	SIZE("CpuTactics", CpuTactics::m_Ops);
	SIZE("Strategy02", Strategy02::ThugScavengerClass); SIZE("Strategy02", Strategy02::ThugPilotClass);
	return 0;
}
