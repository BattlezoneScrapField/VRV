#include "SkirmishLayout.h"

#include <stdio.h>
#include <stdlib.h>

static int checks;
static void Check(bool Pass, const char *What)
{
	++checks;
	if(!Pass) { fprintf(stderr, "FAIL: %s\n", What); exit(1); }
}

int main()
{
	using namespace SkirmishLayout;
	Check(LastSquadGroup(true) == 5, "teamplay reserves teammate slots");
	Check(LastSquadGroup(false) == 9, "human group indices stop at nine");
	bool used[16]={};
	for(int t=1;t<=5;++t) used[t]=true;
	Check(FreeComputerTeam(6,used,16)==6,"Enemy_11 base uses free engine Team 6");
	for(int t=6;t<=10;++t) used[t]=true;
	Check(FreeComputerTeam(6,used,16)==11,"extended CPU teams remain available when ordinary slots are occupied");
	for(int t=11;t<16;++t) used[t]=true;
	Check(FreeComputerTeam(6,used,16)<0,"full team reservation cannot overwrite a human slot");
	int count[11] = {};
	bool matching[11] = {};
	bool compatible[11]={};for(int g=1;g<=10;++g) compatible[g]=true;
	Check(ChooseSquadGroup(5, count, matching) == 1, "first command group is usable");
	count[1] = 3; count[3] = 4; matching[3] = true;
	Check(ChooseSquadGroup(5, count, matching) == 3, "same role precedes an empty group");
	count[3] = 10;
	Check(ChooseSquadGroup(5, count, matching) == 2, "full matching group must not overflow");
	for(int g = 1; g <= 5; ++g) { count[g] = 10; matching[g] = false; }
	count[4] = 9;
	Check(ChooseSquadGroup(5, count, matching,compatible) == 4, "a unit shares the last compatible visible vacancy");
	compatible[4]=false;
	Check(ChooseSquadGroup(5,count,matching,compatible)==-1,"a vacancy in another category does not authorize mixing");
	compatible[4]=true;
	count[4] = 10;
	Check(ChooseSquadGroup(5, count, matching) == -1, "full MPI groups never spill into slot seven");
	Check(ChooseSquadGroup(9, count, matching) == 6, "FFA can use the next group");

	// Huge force: more unit types than MPI command groups. All trucks
	// remain controllable even when each combat type already owns a group.
	for(int g = 0; g <= 10; ++g) { count[g] = 0; matching[g] = false; }
	for(int unit = 0; unit < 50; ++unit)
	{
		const int g = ChooseSquadGroup(5, count, matching,compatible);
		Check((g >= 1) && (g <= 5), "Huge force stays in visible groups");
		++count[g];
		Check(count[g] <= 10, "Huge force does not overfill a group");
	}
	Check(ChooseSquadGroup(5, count, matching) < 0, "capacity exhaustion is explicit");

	const Point humans[] = { {0, 0}, {1000, 0} };
	const Point candidates[] = { {0, 0}, {200, 0}, {800, 0}, {500, 0}, {1000, 0} };
	Point bases[5] = {};
	int chosen = ChooseComputerBase(candidates, 5, humans, 2, bases, 0, 150);
	Check(chosen == 3, "distance to every human base determines placement");
	bases[0] = candidates[chosen];
	chosen = ChooseComputerBase(candidates, 5, humans, 2, bases, 1, 150);
	Check(chosen == 1, "fallback chooses another base and breaks ties consistently");
	bases[1] = candidates[chosen];
	chosen = ChooseComputerBase(candidates, 5, humans, 2, bases, 2, 150);
	Check(chosen == 2, "unused Player base remains available");
	bases[2] = candidates[chosen];
	Check(ChooseComputerBase(candidates, 5, humans, 2, bases, 3, 40) == -1,
		"aliases and occupied human bases cannot be reused");
	const Point close[] = { {80, 0} };
	Check(ChooseComputerBase(close, 1, humans, 2, bases, 0, 150) < 0, "first separation tier can fail");
	Check(ChooseComputerBase(close, 1, humans, 2, bases, 0, 75) == 0, "smaller separation can recover a base");
	Point many[129] = {};
	many[128] = {500, 0};
	Check(ChooseComputerBase(many, 129, humans, 2, bases, 0, 150) == 128,
		"spawnpoints after the first 64 must not disappear");
	Check(ChooseComputerBase(NULL, 0, humans, 2, bases, 0, 40) < 0, "empty map is handled");
	// T-532: ground4.bzn 4-corner FFA geometry where Enemy_11..13 MPI aliases lie
	// 65..74 m inside Player_2..4 bases; never stack enemy and allied bases.
	{
		const Point g4Human[] = { { 695.0f, -722.0f } };
		const Point g4Paths[] = {
			{ 718.0f, 709.0f },   // Player_2 (top-right)
			{ -723.0f, 681.0f },  // Player_3 (top-left)
			{ -769.0f, -720.0f }, // Player_4 (bottom-left)
			{ -715.0f, -770.0f }, // Enemy_11 (73.7 m inside bottom-left)
			{ 698.0f, 641.0f },   // Enemy_12 (71.3 m inside top-right)
			{ -680.0f, 730.0f },  // Enemy_13 (65.4 m inside top-left)
		};
		Point g4Bases[6] = {};
		int n = 0;
		for(int i = 0; i < 6; ++i)
		{
			if(ChooseComputerBase(&g4Paths[i], 1, g4Human, 1, g4Bases, n, kDistinctBaseSeparation) >= 0)
				g4Bases[n++] = g4Paths[i];
		}
		Check(n == 3, "FFA distinct base separation accepts 3 corner bases and rejects all 3 same-base MPI aliases");
		Check(ChooseComputerBase(g4Paths, 6, g4Human, 1, g4Bases, n, kDistinctBaseSeparation) < 0,
			"FFA fallback never stacks a 4th computer into an occupied corner base");
		const int baseGroups[] = { 1, 2 };
		const Point teamBases[] = { { -769.0f, -720.0f }, { -723.0f, 681.0f } };
		const Point aliasInAllyBase[] = { { -715.0f, -770.0f } }; // 73.7 m from group 1 ally
		Check(ChooseComputerBaseGrouped(aliasInAllyBase, 1, g4Human, 1, 1, teamBases, baseGroups, 2, 3, 40.0f, kDistinctBaseSeparation) < 0,
			"hostile alliance group cannot share an allied base perimeter even in tight fallback tiers");
		Check(ChooseComputerBaseGrouped(aliasInAllyBase, 1, g4Human, 1, 1, teamBases, baseGroups, 2, 1, 40.0f, kDistinctBaseSeparation) == 0,
			"same alliance group can still use tight fallback on non-FFA maps when clear of enemies");
	}
	printf("PASS: %d executed group and spawn checks.\n", checks);
}
