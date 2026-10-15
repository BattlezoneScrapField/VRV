#include "CpuDirector.h"
#include "MapUtils.h"
#include "VrvLog.h"

#include <AiCmds.h>
#include <stdio.h>
#include <string.h>

// Distance from a computer recycler (or factory) within which enemies
// count as a siege.
static const float kfSIEGE_DISTANCE = 250.0f;

// A spawnpoint closer than this to an already chosen base, or to a human
// base, is not used for another computer base. When the map runs out of
// such spawnpoints, the next distance down is tried.
static const float kfBASE_SEPARATIONS[] = { 150.0f, 75.0f, 40.0f };

// MPI: turns between the +10 scrap reinforcements of a large computer force.
static const int kCPU_REINFORCEMENT_TURNS = 2000;

// A recycler still on one deploy order after this many 5-second checks is
// sent to deploy somewhere else.
static const int kDEPLOY_STUCK_CHECKS = 4;

static const char *kStockAIPBase = "stock_";

static const char *kAIPTypeExtensions = "0123als"; // AIPType enum is offset in this string table

static int Clamp(int x, int lo, int hi)
{
	return (x < lo) ? lo : ((x > hi) ? hi : x);
}

static bool IsClass(const char *ObjClass, const char *Name)
{
	return _stricmp(ObjClass, Name) == 0;
}

static bool IsScavClass(const char *ObjClass)
{
	return IsClass(ObjClass, "CLASS_SCAVENGER") || IsClass(ObjClass, "CLASS_SCAVENGERH");
}

static bool IsCommBunkerClass(const char *ObjClass)
{
	return IsClass(ObjClass, "CLASS_COMMBUNKER") || IsClass(ObjClass, "CLASS_COMMTOWER");
}


CpuDirector::CpuDirector(void)
{
	Init();
}

void CpuDirector::Init(void)
{
	memset(&b_first, 0, (&b_last - &b_first) * sizeof(bool));
	memset(&h_first, 0, (&h_last - &h_first) * sizeof(Handle));
	memset(&i_first, 0, (&i_last - &i_first) * sizeof(int));
	for(int k = 0; k < MAX_CPUS; ++k)
	{
		m_CPULastPlan[k] = -1;
		m_CPUGroup[k] = 2;
	}
	m_HumanGroup = 1;
	m_HumanTurretSkill = -1;
	m_HumanSkill = -1;
	m_NumHumans = 1;
	m_FirstAIPSwitch = DEFAULT_FIRST_AIP_SWITCH;
}

int CpuDirector::FindCPU(int Team) const
{
	for(int k = 0; k < m_NumCPUs; ++k)
		if(m_CPUTeamNum[k] == Team)
			return k;
	return -1;
}

bool CpuDirector::IsHumanTeam(int Team) const
{
	for(int j = 0; j < m_NumHumanTeams; ++j)
		if(m_HumanTeams[j] == Team)
			return true;
	return false;
}


// --------------------------------------------------------------------------
// Setup

void CpuDirector::CopyCommonSettings(const Settings &s)
{
	strcpy_s(AIPBase(), sizeof(m_AIPBaseInts), (s.AIPBase != NULL) ? s.AIPBase : "");
	strcpy_s(RecyclerODF(), sizeof(m_RecyclerODFInts), (s.RecyclerODF != NULL) ? s.RecyclerODF : "");
	strcpy_s(Variant(), sizeof(m_VariantInts), (s.Variant != NULL) ? s.Variant : "");
	m_HumanRace = s.HumanRace;
	m_MpiRules = s.MpiRules;
	m_Force = Clamp(s.Force, 0, 3);
	m_TurretSkill = Clamp(s.TurretSkill, 0, 3);
	m_Skill = Clamp(s.Skill, 0, 3);
	m_HumanTurretSkill = Clamp(s.HumanTurretSkill, -1, 3);
	m_HumanSkill = Clamp(s.HumanSkill, -1, 3);
	m_NumHumans = (s.NumHumans > 0) ? s.NumHumans : 1;
	m_Ai.SetNumHumans(m_NumHumans);
	m_Ai.SetCommanderOption(s.AiCommander);
	m_FirstAIPSwitch = (s.FirstAIPSwitch == 0) ? DEFAULT_FIRST_AIP_SWITCH : s.FirstAIPSwitch;
	m_HumanGroup = s.HumanGroup;
	m_SetAlliances = s.SetAlliances;
	m_NumHumanTeams = Clamp(s.NumHumanTeams, 0, MAX_TEAMS);
	for(int j = 0; j < m_NumHumanTeams; ++j)
		m_HumanTeams[j] = s.HumanTeams[j];
}

void CpuDirector::SetupSingle(int Team, int Race, const Settings &s)
{
	Init();
	CopyCommonSettings(s);
	m_SetAlliances = false;

	m_NumCPUs = 1;
	m_CPUTeamNum[0] = Team;
	m_CPURace[0] = Race;
	m_CPUGroup[0] = s.HumanGroup + 1;
	SetupCommanders();
}

// AI Commander: each computer's commander ODF, the race's "*vcmdr" in the
// starting variant (written by tools/New-AiOverrides.ps1), else its scout.
void CpuDirector::SetupCommanders(void)
{
	if(!m_Ai.CommanderOption())
		return;
	for(int k = 0; k < m_NumCPUs; ++k)
	{
		char odf[64];
		if(!RaceVariantODF(odf, sizeof(odf), m_CPURace[k], "*vcmdr", Variant()) &&
			!RaceVariantODF(odf, sizeof(odf), m_CPURace[k], "*vscout", Variant()))
			continue;
		m_Ai.SetCommanderODF(m_CPUTeamNum[k], odf);
		if(m_CPURecycler[k] != 0)
		{
			Vector where;
			GetPosition(m_CPURecycler[k], where);
			m_Ai.SetCommanderBase(m_CPUTeamNum[k], where);
		}
		VrvLog("Computer #%d (team %d): commander %s", k + 1, m_CPUTeamNum[k], odf);
	}
}

void CpuDirector::SetRecycler(int k, Handle h)
{
	if((k >= 0) && (k < m_NumCPUs) && (h != 0))
	{
		m_CPURecycler[k] = h;
		Vector where;
		GetPosition(h, where);
		m_Ai.SetCommanderBase(m_CPUTeamNum[k], where);
	}
}

void CpuDirector::Setup(const Settings &s)
{
	Init();
	CopyCommonSettings(s);

	// Keep only computers whose race has a recycler.
	int race[MAX_CPUS];
	int group[MAX_CPUS];
	int numWanted = 0;
	for(int k = 0; (k < s.NumWanted) && (k < MAX_CPUS); ++k)
	{
		if(s.WantedRace[k] == 0)
			continue;
		char recy[64];
		RaceODF(recy, sizeof(recy), s.WantedRace[k], RecyclerODF()[0] ? RecyclerODF() : "*vrecycpu", "*vrecy");
		if(!DoesODFExist(recy))
		{
			VrvLog("Computer race %c has no recycler '%s'; skipped", (char)s.WantedRace[k], recy);
			continue;
		}
		race[numWanted] = s.WantedRace[k];
		group[numWanted] = (s.WantedGroup[k] > 0) ? s.WantedGroup[k] : (s.HumanGroup + 1);
		++numWanted;
	}

	// FFA skirmishes can use the player bases too; team 1 stays human.
	// Multiplayer MPI and ordinary strategy maps keep teams 6..15.
	const int firstCpuTeam = s.FfaSkirmish ? 2 : FIRST_CPU_TEAM;
	// Bases in team order, preferring Enemy_<team>, then free spawnpoints.
	Vector basePos[MAX_CPUS];
	int baseTeam[MAX_CPUS];
	int numBases = 0;
	bool teamUsed[MAX_TEAMS] = { false };
	for(int j = 0; j < m_NumHumanTeams; ++j)
		if((m_HumanTeams[j] >= 0) && (m_HumanTeams[j] < MAX_TEAMS))
			teamUsed[m_HumanTeams[j]] = true;

	for(int team = firstCpuTeam; (team < MAX_TEAMS) && (numBases < numWanted); ++team)
	{
		if(teamUsed[team])
			continue;
		char pathName[32];
		sprintf_s(pathName, "Enemy_%d", team);
		if(!PathExists(pathName) && s.FfaSkirmish)
			sprintf_s(pathName, "Player_%d", team);
		if(!PathExists(pathName))
			continue;
		basePos[numBases] = PathStart(pathName);
		baseTeam[numBases] = team;
		teamUsed[team] = true;
		++numBases;
	}

	if(numBases < numWanted)
	{
		SpawnpointInfo* pInfo = NULL;
		const size_t count = GetAllSpawnpoints(pInfo, 0);
		const size_t usable = (count < 64) ? count : 64;
		bool taken[64] = { false };

		for(size_t tier = 0; tier < sizeof(kfBASE_SEPARATIONS) / sizeof(kfBASE_SEPARATIONS[0]); ++tier)
		while(numBases < numWanted)
		{
			const float separation = kfBASE_SEPARATIONS[tier];
			int best = -1;
			float bestDist = -1.0f;
			for(size_t sp = 0; sp < usable; ++sp)
			{
				if(taken[sp])
					continue;
				const Vector &p = pInfo[sp].m_Position;

				// Distance to the nearest human base.
				float dHuman = 1.0e30f;
				for(int b = 0; b < s.NumHumanBases; ++b)
				{
					const float d = DistanceXZ(p, s.HumanBases[b]);
					if(d < dHuman)
						dHuman = d;
				}
				if(dHuman < separation)
					continue;

				bool tooClose = false;
				for(int b = 0; b < numBases; ++b)
					if(DistanceXZ(p, basePos[b]) < separation)
						tooClose = true;
				if(tooClose)
					continue;

				if(dHuman > bestDist)
				{
					bestDist = dHuman;
					best = (int)sp;
				}
			}
			if(best < 0)
				break;
			taken[best] = true;

			int team = firstCpuTeam;
			while((team < MAX_TEAMS) && teamUsed[team])
				++team;
			if(team >= MAX_TEAMS)
				break;
			teamUsed[team] = true;

			basePos[numBases] = pInfo[best].m_Position;
			baseTeam[numBases] = team;
			++numBases;
		}
	}

	if(numBases < numWanted)
	{
		char msg[128];
		sprintf_s(msg, "This map has room for %d computer base(s); %d requested.", numBases, numWanted);
		AddToMessagesBox(msg);
	}

	m_NumCPUs = (numBases < numWanted) ? numBases : numWanted;
	for(int k = 0; k < m_NumCPUs; ++k)
	{
		m_CPUTeamNum[k] = baseTeam[k];
		m_CPURace[k] = race[k];
		m_CPUGroup[k] = group[k];
		m_CPULastPlan[k] = -1;
	}

	// Alliance groups only mean something with two or more computers. A
	// lone computer, or computers all grouped with the human, would leave
	// nobody to fight: then every computer is an enemy.
	bool anyHostile = false;
	for(int k = 0; k < m_NumCPUs; ++k)
		if(m_CPUGroup[k] != m_HumanGroup)
			anyHostile = true;
	if((m_NumCPUs == 1) || !anyHostile)
	{
		if((m_NumCPUs > 1) && !anyHostile)
			AddToMessagesBox("Every computer was allied with you; they all fight you instead.");
		for(int k = 0; k < m_NumCPUs; ++k)
			if(m_CPUGroup[k] == m_HumanGroup)
				m_CPUGroup[k] = m_HumanGroup + 1;
	}

	ApplyAlliances();

	VrvLog("Skirmish (%s rules): %d computer(s) requested, %d placed; human group %d; force %d, skill %d/%d, "
		"human skill %d/%d, first AIP switch %d s, variant '%s'",
		m_MpiRules ? "MPI" : "IA", numWanted, m_NumCPUs, m_HumanGroup, m_Force, m_TurretSkill, m_Skill,
		m_HumanTurretSkill, m_HumanSkill, m_FirstAIPSwitch, Variant());
	for(int k = 0; k < m_NumCPUs; ++k)
	{
		VrvLog("Computer #%d: team %d, race %c, group %d, base (%.0f, %.0f)", k + 1, m_CPUTeamNum[k],
			(char)m_CPURace[k], m_CPUGroup[k], basePos[k].x, basePos[k].z);

		// The first plan's settings (difficulty weapons, idle turrets)
		// already apply to the starting force.
		char aip[256];
		const bool customBase = (AIPBase()[0] != '\0');
		if(FindAIPFile(aip, sizeof(aip), customBase ? AIPBase() : kStockAIPBase, k, AIPType0) ||
			(customBase && FindAIPFile(aip, sizeof(aip), kStockAIPBase, k, AIPType0)))
			m_Ai.SetTeamPlan(m_CPUTeamNum[k], aip);

		BuildStartingForce(k, basePos[k]);
	}
	SetupCommanders();
}

void CpuDirector::BuildStartingForce(int k, const Vector &Base)
{
	const int team = m_CPUTeamNum[k];
	const int race = m_CPURace[k];

	// minForce: built when the force is at least this. mpi: MPI rules only
	// (MPInstant adds these on top of the IA set).
	struct Unit { const char *odf1; const char *odf2; float minR; float maxR; int minForce; bool mpi; };
	// Units stand clear of the spot where the recycler deploys.
	static const Unit units[] = {
		{ "*vturr",  "*vturr",  70.0f, 100.0f, 0, false },
		{ "*vturr",  "*vturr",  70.0f, 100.0f, 0, false },
		{ "*bspir",  "*vturr",  80.0f, 120.0f, 1, false },
		{ "*bspir",  "*vturr",  80.0f, 120.0f, 1, false },
		{ "*vsent",  "*vscout", 60.0f, 100.0f, 1, false },
		{ "*vsent",  "*vscout", 60.0f, 100.0f, 1, false },
		{ "*bspir",  "*vturr",  80.0f, 120.0f, 2, false },
		{ "*bspir",  "*vturr",  80.0f, 120.0f, 2, false },
		{ "*vtank",  "*vtank",  60.0f, 100.0f, 2, false },
		{ "*vtank",  "*vtank",  60.0f, 100.0f, 2, false },
		{ "*vtank",  "*vtank",  60.0f, 100.0f, 2, false },
		{ "*vtank",  "*vtank",  60.0f, 100.0f, 2, false },
		{ "*vsent",  "*vscout", 60.0f, 100.0f, 2, false },
		{ "*vscav",  "*vscav",  50.0f,  80.0f, 0, false },
		{ "*vtank",  "*vtank",  60.0f, 100.0f, 1, true },
		{ "*vtank",  "*vtank",  60.0f, 100.0f, 1, true },
		{ "*vsent",  "*vscout", 60.0f, 100.0f, 1, true },
		{ "*vsent",  "*vscout", 60.0f, 100.0f, 1, true },
		{ "*vtank",  "*vtank",  60.0f, 100.0f, 2, true },
		{ "*vsent",  "*vscout", 60.0f, 100.0f, 2, true },
		{ "*vscav",  "*vscav",  50.0f,  80.0f, 0, true },
	};

	// Recycler: the configured one, then the stock CPU one, then the
	// plain one, each with the computer's race letter and in the starting
	// variant when there is one (fvrecycpu_vsr: its AIPs build _vsr units).
	char odf[64];
	const char *recyclers[] = { RecyclerODF(), "*vrecycpu", "*vrecy" };
	for(size_t r = 0; r < sizeof(recyclers) / sizeof(recyclers[0]); ++r)
		if(recyclers[r][0] && RaceVariantODF(odf, sizeof(odf), race, recyclers[r], Variant()))
			break;
	m_CPURecycler[k] = BuildObject(odf, team, GroundNear(Base, 0.0f, 0.0f));
	VrvLog("Computer #%d: recycler %s", k + 1, (m_CPURecycler[k] != 0) ? odf : "(none)");
	// Deployed by Execute(): an AIP with IdleAllCraft cancels any order
	// given before it loads.

	int built = 0;
	for(size_t u = 0; u < sizeof(units) / sizeof(units[0]); ++u)
	{
		if((m_Force < units[u].minForce) || (units[u].mpi && !m_MpiRules))
			continue;
		if(!RaceVariantODF(odf, sizeof(odf), race, units[u].odf1, Variant()))
			RaceVariantODF(odf, sizeof(odf), race, units[u].odf2, Variant());
		if(BuildObject(odf, team, GroundNear(Base, units[u].minR, units[u].maxR)) != 0)
			++built;
	}
	VrvLog("Computer #%d: %d starting unit(s)", k + 1, built);

	SetScrap(team, m_MpiRules ? 60 : 40);
}

void CpuDirector::ApplyAlliances(void)
{
	if(!m_SetAlliances)
		return;

	for(int k = 0; k < m_NumCPUs; ++k)
	{
		const int cpuTeam = m_CPUTeamNum[k];

		for(int j = 0; j < m_NumHumanTeams; ++j)
		{
			const int humanTeam = m_HumanTeams[j];
			if(m_CPUGroup[k] == m_HumanGroup)
			{
				Ally(cpuTeam, humanTeam);
				Ally(humanTeam, cpuTeam);
			}
			else
			{
				UnAlly(cpuTeam, humanTeam);
				UnAlly(humanTeam, cpuTeam);
			}
		}

		for(int m = k + 1; m < m_NumCPUs; ++m)
		{
			const int otherTeam = m_CPUTeamNum[m];
			if(m_CPUGroup[k] == m_CPUGroup[m])
			{
				Ally(cpuTeam, otherTeam);
				Ally(otherTeam, cpuTeam);
			}
			else
			{
				UnAlly(cpuTeam, otherTeam);
				UnAlly(otherTeam, cpuTeam);
			}
		}
	}
}


// --------------------------------------------------------------------------
// AIP plans

bool CpuDirector::FindAIPFile(char *AIPFile, size_t AIPFileSize, const char *Base, int k, AIPType Type) const
{
	const char ext = kAIPTypeExtensions[Type];
	const char cpuRace = (char)m_CPURace[k];

	// One plan per computer team, e.g. VSR_f6_0.aip.
	sprintf_s(AIPFile, AIPFileSize, "%s%c%d_%c.aip", Base, cpuRace, m_CPUTeamNum[k], ext);
	if(DoesFileExist(AIPFile))
		return true;

	// A plan that only cares about the CPU race. -GBD 6/15/17
	sprintf_s(AIPFile, AIPFileSize, "%s%c%c.aip", Base, cpuRace, ext);
	if(DoesFileExist(AIPFile))
		return true;

	// Stock 1.3 naming: CPU race, human race, type.
	sprintf_s(AIPFile, AIPFileSize, "%s%c%c%c.aip", Base, cpuRace, (char)m_HumanRace, ext);
	if(DoesFileExist(AIPFile))
		return true;

	// VSR's MPI sets supply team plans starting at team 6.
	// Additional FFA teams 2..5 use that template when their own and
	// generic names are absent; SetPlan still runs it for the real team.
	if((m_CPUTeamNum[k] >= 2) && (m_CPUTeamNum[k] < FIRST_CPU_TEAM))
	{
		sprintf_s(AIPFile, AIPFileSize, "%s%c%d_%c.aip", Base, cpuRace, FIRST_CPU_TEAM, ext);
		return DoesFileExist(AIPFile);
	}
	return false;
}

CpuDirector::PlanResult CpuDirector::TryPlan(int k, AIPType Type)
{
	if((k < 0) || (k >= m_NumCPUs) || m_CPUDefeated[k])
		return PLAN_BLOCKED;

	// Clamp to legal value if not in range
	if((Type < 0) || (Type >= MAX_AIP_TYPE))
		Type = AIPType3;

	// Try to keep AI from getting hung up if user rushes them - NM 7/15/05
	if(((Type > AIPType3) && (m_CPUCommBunkerCount[k] == 0)) && (m_CPULastPlan[k] <= AIPType3))
		return PLAN_BLOCKED;

	// A type already known to be missing is not looked up (and logged)
	// again; the siege logic asks for it every turn.
	const int typeBit = 1 << Type;
	if(m_CPUMissingPlans[k] & typeBit)
		return PLAN_MISSING;

	char AIPFile[256];
	const bool customBase = (AIPBase()[0] != '\0');
	const char *base = customBase ? AIPBase() : kStockAIPBase;

	bool found = FindAIPFile(AIPFile, sizeof(AIPFile), base, k, Type);

	// A computer that has no plan at all yet gets a stock one rather than
	// sitting idle.
	if(!found && customBase && (m_CPULastPlan[k] < 0))
		found = FindAIPFile(AIPFile, sizeof(AIPFile), kStockAIPBase, k, Type);

	// Sets that ship fewer stages (VSR has stage 0 only) keep their
	// current plan instead of jumping to a missing file.
	if(!found)
	{
		m_CPUMissingPlans[k] |= typeBit;
		VrvLog("Computer #%d (team %d): no '%s' AIP of type %c, keeping the current plan",
			k + 1, m_CPUTeamNum[k], base, kAIPTypeExtensions[Type]);
		return PLAN_MISSING;
	}

	VrvLog("Computer #%d (team %d): AIP %s", k + 1, m_CPUTeamNum[k], AIPFile);
	::SetPlan(AIPFile, m_CPUTeamNum[k]);
	m_Ai.SetTeamPlan(m_CPUTeamNum[k], AIPFile);
	m_CPULastPlan[k] = Type;
	return PLAN_SET;
}

bool CpuDirector::SetPlan(int k, AIPType Type)
{
	return TryPlan(k, Type) == PLAN_SET;
}

bool CpuDirector::SetAllPlans(AIPType Type)
{
	bool any = false;
	for(int k = 0; k < m_NumCPUs; ++k)
		any = SetPlan(k, Type) || any;
	return any;
}

bool CpuDirector::Start(void)
{
	if(m_PastAIP0)
		return false;

	// A human recycler building already on the map: skip AIP 0.
	for(int j = 0; j < m_NumHumanTeams; ++j)
	{
		Handle recy = GetObjectByTeamSlot(m_HumanTeams[j], DLL_TEAM_SLOT_RECYCLER);
		if(recy == 0)
			continue;
		char ObjClass[64];
		GetObjInfo(recy, Get_GOClass, ObjClass);
		if(IsClass(ObjClass, "CLASS_RECYCLER"))
			return FirstSwitch();
	}
	return SetAllPlans(AIPType0);
}

// The computers leave AIP 0 for stage 1 or 3, picked by the turn number.
bool CpuDirector::FirstSwitch(void)
{
	m_PastAIP0 = true;
	return SetAllPlans((m_TurnCounter % 2) ? AIPType3 : AIPType1);
}

bool CpuDirector::StartLateGame(void)
{
	if(m_LateGame)
		return false;
	m_LateGame = true;
	return SetAllPlans(AIPTypeL);
}


// --------------------------------------------------------------------------
// Objects

void CpuDirector::AddScav(int k, Handle scavHandle)
{
	Handle *scavList = m_CPUScavList[k];
	int &numScavs = m_NumCPUScavs[k];
	const int cpuTeam = m_CPUTeamNum[k];

	if(numScavs < MAX_CPU_SCAVS)
		scavList[numScavs++] = scavHandle;
	if(numScavs < MAX_CPU_SCAVS)
		return;

	// Cleanup time. First pass: cull dead ones, ones that changed teams,
	// or ones that aren't scavs anymore. Added by Nathan Mates 7/20/01.
	Handle newScavList[MAX_CPU_SCAVS];
	int newCount = 0;
	memset(newScavList, 0, sizeof(newScavList));
	for(int i = 0; i < numScavs; i++)
	{
		Handle checkScav = scavList[i];
		bool keepIt = false;
		if(IsAround(checkScav) && (GetTeamNum(checkScav) == cpuTeam))
		{
			char ObjClass[64];
			GetObjInfo(checkScav, Get_GOClass, ObjClass);
			keepIt = IsScavClass(ObjClass);
		}
		keepIt |= (checkScav == scavHandle);
		if(keepIt)
			newScavList[newCount++] = checkScav;
	}
	numScavs = newCount;
	memcpy(scavList, newScavList, sizeof(newScavList));

	// Still too many: remove the youngest (the oldest are furthest out).
	while(numScavs > MIN_CPU_SCAVS_AFTER_CLEANUP)
	{
		int i = numScavs - 1;
		while((i > 0) && (scavList[i] == scavHandle))
			--i;
		if(scavList[i] == scavHandle)
			break;

		// Don't generate a scrapfield the AI might try and
		// build more scavs to pick up and loop infinitely.
		SetNoScrapFlagByHandle(scavList[i]);
		SelfDamage(scavList[i], 1e28f);

		for(; i < numScavs - 1; ++i)
			scavList[i] = scavList[i + 1];
		--numScavs;
		scavList[numScavs] = 0;
	}
}

// Same rule as for any DLL AddObject(): never RemoveObject() here.
bool CpuDirector::AddObject(Handle h, const char *ObjClass, const char *ODFName, float RandomNum)
{
	m_Ai.AddObject(h, ODFName, ObjClass);
	m_Portals.AddObject(h, ODFName, ObjClass);
	m_Attachments.AddObject(h, ODFName);

	const int team = GetTeamNum(h);
	m_World.AddObject(h, ODFName, ObjClass, FindCPU(team) >= 0);
	m_Orders.AddObject(h, ObjClass);
	char label[32];
	if(GetODFStringInherited(ODFName, "GameObjectClass", "BZCClasslabel", label, sizeof(label)))
		m_Carriers.AddObject(h, ODFName, label);
	const bool isTurret = IsClass(ObjClass, "CLASS_TURRETTANK");

	if(IsHumanTeam(team))
	{
		const int skill = isTurret ? m_HumanTurretSkill : m_HumanSkill;
		if(skill >= 0)
			SetSkill(h, skill);

		// The human deployed a recycler: the computers move on from AIP 0.
		if(IsClass(ObjClass, "CLASS_RECYCLER"))
			return m_PastAIP0 ? false : FirstSwitch();

		if(IsClass(ObjClass, "CLASS_ASSAULTTANK") || IsClass(ObjClass, "CLASS_WALKER"))
			++m_AssaultCounter;
		return false;
	}

	const int k = FindCPU(team);
	if(k < 0)
		return false;

	if(IsCommBunkerClass(ObjClass))
		++m_CPUCommBunkerCount[k];

	if(IsClass(ObjClass, "CLASS_RECYCLERVEHICLE") && (m_CPURecycler[k] == 0))
		m_CPURecycler[k] = h;

	if(IsScavClass(ObjClass))
		AddScav(k, h);

	SetSkill(h, isTurret ? m_TurretSkill : m_Skill);

	if(IsClass(ObjClass, "CLASS_ARMORY"))
		m_CPUHaveArmory[k] = true;

	if(m_CPUHaveArmory[k])
	{
		if(_strnicmp(ODFName, "ivtank", 6) == 0)
			GiveWeapon(h, "gspstab_c");
		if(_strnicmp(ODFName, "fvtank", 6) == 0)
			GiveWeapon(h, "garc_c");   // what a crutch!

		// Randomize shields somewhat. - NM 5/24/03
		if(_strnicmp(ODFName, "fv", 2) == 0)
		{
			if(RandomNum < 0.3f)
				GiveWeapon(h, "gshield");
			else if(RandomNum < 0.6f)
				GiveWeapon(h, "gabsorb");
			else if(RandomNum < 0.9f)
				GiveWeapon(h, "gdeflect");
		}
	}
	return false;
}

void CpuDirector::DeleteObject(Handle h, const char *ObjClass)
{
	m_Ai.DeleteObject(h);

	const int team = GetTeamNum(h);

	if(IsHumanTeam(team))
	{
		if((IsClass(ObjClass, "CLASS_ASSAULTTANK") || IsClass(ObjClass, "CLASS_WALKER")) && (m_AssaultCounter > 0))
			--m_AssaultCounter;
		return;
	}

	const int k = FindCPU(team);
	if(k < 0)
		return;

	if(IsCommBunkerClass(ObjClass) && (m_CPUCommBunkerCount[k] > 0))
		--m_CPUCommBunkerCount[k];

	if(IsClass(ObjClass, "CLASS_ARMORY"))
		m_CPUHaveArmory[k] = false;
}


// --------------------------------------------------------------------------
// Per turn

// Until the computer's recycler has deployed once, keep ordering it to
// deploy where it stands. VSR AIPs load with IdleAllCraft = true, which
// cancels orders given before, and nothing else deploys a CPU recycler
// that starts as a vehicle away from a "baseLoc" path.
void CpuDirector::DeployRecycler(int k)
{
	Handle recy = GetObjectByTeamSlot(m_CPUTeamNum[k], DLL_TEAM_SLOT_RECYCLER);
	if(recy == 0)
		recy = m_CPURecycler[k];
	if((recy == 0) || !IsAround(recy))
		return;

	char ObjClass[64];
	GetObjInfo(recy, Get_GOClass, ObjClass);
	if(!IsClass(ObjClass, "CLASS_RECYCLERVEHICLE") || IsDeployed(recy))
	{
		m_CPUDeployed[k] = true;
		VrvLog("Computer #%d (team %d): recycler deployed after %d order(s)", k + 1, m_CPUTeamNum[k], m_CPUDeployTries[k]);
		return;
	}
	// Still on its way to deploy: give it time, then look for room
	// elsewhere (no room where it stands, or it is stuck).
	if((GetCurrentCommand(recy) == CMD_DEPLOY) && (++m_CPUDeployWaits[k] < kDEPLOY_STUCK_CHECKS))
		return;
	m_CPUDeployWaits[k] = 0;
	++m_CPUDeployTries[k];
	// A deploy order with a place lets the unit find room to build; a
	// plain Deploy() only tries where it stands.
	Vector where;
	GetPosition(recy, where);
	if(m_CPUDeployTries[k] > 2)
		where = GroundNear(where, 20.0f, 20.0f + 10.0f * (float)m_CPUDeployTries[k]);
	SetCommand(recy, CMD_DEPLOY, 1, 0, where, 0);
	if(m_CPUDeployTries[k] <= 12)
		VrvLog("Computer #%d (team %d): deploy order %d at (%.0f, %.0f)", k + 1, m_CPUTeamNum[k], m_CPUDeployTries[k], where.x, where.z);
}

// The enemy parked nearest to the computer's recycler, or to its factory
// when the recycler is gone or only scavs and pilots are near it.
Handle CpuDirector::NearestSiegeEnemy(int k) const
{
	const int team = m_CPUTeamNum[k];

	Handle recy = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_RECYCLER);
	Handle tracked = m_CPURecycler[k];
	if((recy == 0) && IsAlive(tracked))
		recy = tracked;
	if(recy != 0)
	{
		// Ignore scavs, pilots, and any craft > kfSIEGE_DISTANCE away.
		Handle enemy = GetNearestEnemy(recy, true, true, kfSIEGE_DISTANCE);
		if(enemy != 0)
			return enemy;
	}

	Handle factory = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_FACTORY);
	if(factory != 0)
		return GetNearestEnemy(factory, true, true, kfSIEGE_DISTANCE);
	return 0;
}

bool CpuDirector::Execute(int TPS)
{
	++m_TurnCounter;
	bool changed = false;

	m_Ai.Execute(TPS);
	m_Portals.Execute(TPS);
	m_Attachments.Execute();
	m_World.Execute(TPS);
	m_Carriers.Execute(TPS);
	m_Orders.Execute(TPS);

	// Scrap income. The base rate rises with the force (avoid a divide by
	// zero at force 3); MPI adds a bonus that shrinks with every human and
	// +10 every 2000 turns for a large force.
	int forceSkew = m_Force * TPS;
	if(forceSkew >= (3 * TPS))
		forceSkew = (3 * TPS) - 2;
	const int basePeriod = (3 * TPS) - forceSkew;
	const int humanBonusPeriod = TPS - m_NumHumans + 1;
	for(int k = 0; k < m_NumCPUs; ++k)
	{
		if(m_CPUDefeated[k])
			continue;
		const int team = m_CPUTeamNum[k];
		if((basePeriod > 0) && ((m_TurnCounter % basePeriod) == 0))
			AddScrap(team, 1);
		if(!m_MpiRules)
			continue;
		if((humanBonusPeriod > 0) && ((m_TurnCounter % humanBonusPeriod) == 0))
			AddScrap(team, 1);
		if((m_Force > 1) && ((m_TurnCounter % kCPU_REINFORCEMENT_TURNS) == 0))
			AddScrap(team, 10);
	}

	if((TPS > 0) && ((m_TurnCounter % (5 * TPS)) == 1))
		for(int k = 0; k < m_NumCPUs; ++k)
			if(!m_CPUDefeated[k] && !m_CPUDeployed[k])
				DeployRecycler(k);

	// Bored of waiting for the human to deploy: move on from AIP 0.
	if(!m_PastAIP0 && (m_FirstAIPSwitch > 0) && (m_TurnCounter > (m_FirstAIPSwitch * TPS)))
		changed = FirstSwitch() || changed;

	for(int k = 0; k < m_NumCPUs; ++k)
	{
		if(m_CPUDefeated[k])
			continue;

		// Siege: enemies parked at the base for 45 seconds.
		const Handle enemy = NearestSiegeEnemy(k);
		if(!m_CPUSiegeOn[k])
		{
			m_CPUSiegeCounter[k] = enemy ? (m_CPUSiegeCounter[k] + 1) : 0;
			if(m_CPUSiegeCounter[k] > (45 * TPS))
			{
				m_CPUSiegeOn[k] = true;
				changed = SetPlan(k, AIPTypeS) || changed;
			}
		}
		else if(enemy == 0)
		{
			// Move out only when the late plan was taken (or the set has
			// none); a blocked switch is retried next turn.
			const PlanResult r = TryPlan(k, AIPTypeL);
			if(r != PLAN_BLOCKED)
			{
				changed = (r == PLAN_SET) || changed;
				m_CPUSiegeOn[k] = false;
				m_CPUSiegeCounter[k] = 0;
			}
		}

		// Anti-assault: the human fields three or more assault tanks or walkers.
		if(!m_LateGame && !m_CPUSiegeOn[k] && !m_CPUAntiAssault[k] && (m_AssaultCounter > 2))
		{
			m_CPUAntiAssault[k] = true;
			changed = SetPlan(k, AIPTypeA) || changed;
		}
		else if(m_CPUAntiAssault[k] && (m_AssaultCounter < 3))
		{
			m_CPUAntiAssault[k] = false;
			changed = SetPlan(k, AIPTypeL) || changed;
		}
	}
	return changed;
}

int CpuDirector::UpdateDefeats(void)
{
	for(int k = 0; k < m_NumCPUs; ++k)
	{
		if(m_CPUDefeated[k] || IsAlive(m_CPURecycler[k]))
			continue;

		// Fix for mantis #335 - track if recycler was upgraded or
		// otherwise changed handle.
		Handle tempH = GetObjectByTeamSlot(m_CPUTeamNum[k], DLL_TEAM_SLOT_RECYCLER);
		if(tempH == 0)
			tempH = GetObjectByTeamSlot(m_CPUTeamNum[k], DLL_TEAM_SLOT_FACTORY);
		if(tempH != 0)
		{
			m_CPURecycler[k] = tempH;
			continue;
		}

		m_CPUDefeated[k] = true;
		VrvLog("Computer #%d (team %d) defeated", k + 1, m_CPUTeamNum[k]);
		if(m_NumCPUs > 1)
		{
			char msg[128];
			sprintf_s(msg, "Computer #%d has lost its base.", k + 1);
			AddToMessagesBox(msg);
		}
	}

	bool anyHostile = false;
	int hostileLeft = 0;
	for(int k = 0; k < m_NumCPUs; ++k)
	{
		if(!IsHostile(k))
			continue;
		anyHostile = true;
		if(!m_CPUDefeated[k])
			++hostileLeft;
	}
	return anyHostile ? hostileLeft : -1;
}


// --------------------------------------------------------------------------
// Load / save

bool CpuDirector::Save(bool missionSave)
{
	if(missionSave)
		return true;
	bool ret = true;
	ret = ret && Write(&b_first + 1, (int)(&b_last - &b_first - 1));
	ret = ret && Write(&h_first + 1, (int)(&h_last - &h_first - 1));
	ret = ret && Write(&i_first + 1, (int)(&i_last - &i_first - 1));
	ret = ret && m_Ai.Save(missionSave);
	ret = ret && m_Portals.Save(missionSave);
	ret = ret && m_Attachments.Save(missionSave);
	ret = ret && m_World.Save(missionSave);
	ret = ret && m_Carriers.Save(missionSave);
	ret = ret && m_Orders.Save(missionSave);
	return ret;
}

bool CpuDirector::Load(bool missionSave)
{
	if(missionSave)
	{
		Init();
		return true;
	}
	bool ret = true;
	ret = ret && Read(&b_first + 1, (int)(&b_last - &b_first - 1));
	ret = ret && Read(&h_first + 1, (int)(&h_last - &h_first - 1));
	ret = ret && Read(&i_first + 1, (int)(&i_last - &i_first - 1));
	ret = ret && m_Ai.Load(missionSave);
	ret = ret && m_Portals.Load(missionSave);
	ret = ret && m_Attachments.Load(missionSave);
	ret = ret && m_World.Load(missionSave);
	ret = ret && m_Carriers.Load(missionSave);
	ret = ret && m_Orders.Load(missionSave);
	return ret;
}

bool CpuDirector::PostLoad(bool missionSave)
{
	if(missionSave)
		return true;
	ConvertHandles(&h_first + 1, (int)(&h_last - &h_first - 1));
	m_Ai.PostLoad(missionSave);
	m_Portals.PostLoad(missionSave);
	m_Attachments.PostLoad(missionSave);
	m_World.PostLoad(missionSave);
	m_Carriers.PostLoad(missionSave);
	m_Orders.PostLoad(missionSave);
	ApplyAlliances();
	return true;
}
