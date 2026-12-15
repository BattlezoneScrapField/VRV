#include "CpuDirector.h"
#include "HostPolicy.h"
#include "AiScriptPause.h"
#include "MapUtils.h"
#include "SkirmishLayout.h"
#include "VrvLog.h"
#include "VrvMessages.h"
#include "BaseLayout.h"
#include "NativeOrderStream.h"
#include "VrvPreferences.h"
#include "MotionTrace.h"
#include "GamePrefsHost.h"
#include "WeaponChoiceHost.h"
#include "DeployWatch.h"
#include "WorldObjectIndex.h"
#include "MapFogSave.h"

#include <AiCmds.h>
#include <stdio.h>
#include <string.h>

// Distance from a computer recycler (or factory) within which enemies
// count as a siege.
static const float kfSIEGE_DISTANCE = 250.0f;

// A spawnpoint closer than this to an already chosen base, or to a human
// base, is not used for another computer base. When the map runs out of
// such spawnpoints, the next distance down is tried.
static const float kfBASE_SEPARATIONS[] = { SkirmishLayout::kDistinctBaseSeparation, 150.0f, 75.0f, 40.0f };

// MPI: turns between the +10 scrap reinforcements of a large computer force.
static const int kCPU_REINFORCEMENT_TURNS = 2000;

// A recycler still on one deploy order after this many 5-second checks is
// sent to deploy somewhere else.

// m_TailVersion of a save that has SaveTail() data ("VRVT").
static const int kTAIL_VERSION = 0x54565256;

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


// UnitOrders asks this whether an order on one of the side's craft is the
// APC controller's own (the radio keeps those off the air).
static bool ApcOwnsOrder(const void *Owner, Handle h, int Cmd, Handle Who)
{
	return static_cast<const CpuDirector *>(Owner)->OwnsAutonomousOrder(h, Cmd, Who);
}

bool CpuDirector::OwnsAutonomousOrder(Handle h, int Cmd, Handle Who) const
{
	return m_Ai.OwnsApcOrder(h, Cmd, Who) || m_Mines.OwnsOrder(h, Cmd);
}

// T-335: the idle mine planner takes only craft no one else runs.
static bool MinesBusy(const void *Owner, Handle h)
{
	return static_cast<const CpuDirector *>(Owner)->MineCraftBusy(h);
}

bool CpuDirector::MineCraftBusy(Handle h) const
{
	if(m_Tactics.Owns(h) || m_Tactics.IsRetreating(h) || (!m_Ai.IsUnassigned(h) && !m_Ai.IsMinelayer(h)))
		return true;
	// Exclude the external owner callback: it includes this mine planner.
	return m_Orders.HasDefendJob(h) || m_Orders.IsAutonomousOrder(h, CMD_NONE, 0, false);
}

// AiDispatch leaves the units of CpuTactics' operations and active retreats alone,
// and CpuTactics takes only units the dispatcher has no job for.
static bool TacticsOwns(const void *Owner, Handle h)
{
	const CpuTactics *t = static_cast<const CpuTactics *>(Owner);
	return t->Owns(h) || t->IsRetreating(h);
}

static bool DispatcherFree(const void *Owner, Handle h)
{
	return static_cast<const AiDispatch *>(Owner)->IsUnassigned(h);
}

// Computer turrets take the player's turret jobs: Defend posts of their base,
// or (Medium and Hard, some of them) Secure Pools.
static bool DefendTurret(const void *Owner, Handle h, bool Start)
{
	CpuDirector *director = const_cast<CpuDirector *>(static_cast<const CpuDirector *>(Owner));
	return director->DefendTurret(h, Start);
}

bool CpuDirector::DefendTurret(Handle h, bool Start)
{
	if(!Start)
		return m_Orders.HasDefendJob(h);
	int brain = m_Tactics.GetBrain();
	if((brain < 0) || (brain >= CpuTactics::NUM_BRAINS))
		brain = CpuTactics::MEDIUM;
	// A share of them secures the pools, but not in the opening: the base's
	// first turrets all stand on its Defend posts (the owner saw a Hard
	// computer's starting turrets out at the pools). The synced random draw
	// decides, so every machine of a network game hands the same turret the
	// same job.
	static const float kSecureShare[CpuTactics::NUM_BRAINS] = { 0.0f, 0.25f, 0.35f };
	static const float kOPENING_SECONDS = 240.0f;
	const bool opening = (float)GetTime() < kOPENING_SECONDS;
	if(!opening && (GetRandomFloat(1.0f) < kSecureShare[brain]) && m_Orders.StartComputerSecure(GetTeamNum(h), h))
	{
		VrvLog("CPU turret %d: Secure Pools", h);
		return true;
	}
	// The rest stand on Defend posts. The depth follows the game: further
	// out the stronger the brain and the better the team does, close in
	// when it is behind or its base is attacked.
	static const int kDeepness[CpuTactics::NUM_BRAINS] = { 40, 70, 90 };
	int posture = 0;
	bool threatened = false;
	m_Tactics.Look(GetTeamNum(h), posture, threatened);
	int deepness = kDeepness[brain] + ((posture > 0) ? 15 : ((posture < 0) ? -20 : 0));
	if(threatened)
		deepness = 25;
	deepness = Clamp(deepness, 20, 100);
	// A map whose far posts have no ground or route keeps the turret nearer
	// (seen: a Hard turret's 75 % refused, it went to the pools instead).
	for(int depth = deepness; depth >= 20; depth -= 15)
		if(m_Orders.StartComputerTurret(h, depth))
		{
			VrvLog("CPU turret %d: Defend post of its base, depth %d %%%s", h, depth, opening ? " (opening)" : "");
			return true;
		}
	return false;
}

CpuDirector::CpuDirector(void)
{
	Init();
	m_Orders.SetOrderOwner(ApcOwnsOrder, this);
	m_Mines.SetBusy(MinesBusy, this);
	m_Orders.SetAirRaidHandler([](void* owner,int team,const std::vector<Handle>& units) {
		return static_cast<AiDispatch*>(owner)->RequestAirRaid(team,units);
	},&m_Ai);
	m_Ai.SetUnitOwner(TacticsOwns, &m_Tactics);
	m_Ai.SetTurretDefender(::DefendTurret, this);
	m_Tactics.SetFreeCheck(DispatcherFree, &m_Ai);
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
	m_TailVersion = kTAIL_VERSION;
	m_LoadTail = false;
	m_ApcLoaded = false;
	m_TacticsLoaded = false;
	m_MinesLoaded = false;
	m_RegenLoaded = false;
	m_Mines.Init();
	m_Regen.Init();
	m_Aces.Init();
	m_Tactics.Init();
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

void CpuDirector::ApplyInstantTeamColors(void) const
{
	if(IsNetworkOn() && !m_MpiRules) return;
	// The mission defaults must not compete with the player's explicit palette.
	if(vrv::gameprefs::LiveValue("teams.colours")!=-1 ||
		vrv::gameprefs::LiveValue("TeamColorTeamA")!=1 ||
		vrv::gameprefs::LiveValue("TeamColorTeamB")!=0 ||
		vrv::gameprefs::LiveValue("ScrambleTeamplayColors")!=0) return;
	// Use a readable blue human side and red primary opponent in IA and MPI
	// race pairing; additional hostile alliances retain distinct native colors.
	// Native startup/options can replace the table after initial setup. Repair
	// only changed entries; resetting the whole table loses unrelated colors.
	int repaired=0;
	const auto applyTeam=[&](int team,int r,int g,int b) {
		int currentR=0,currentG=0,currentB=0;
		GetFFATeamColor(TEAMCOLOR_TYPE_CURRENT,team,currentR,currentG,currentB);
		if(currentR==r && currentG==g && currentB==b) return;
		SetTeamColor(team,r,g,b);++repaired;
	};
	const int human = m_NumHumanTeams > 0 ? m_HumanTeams[0] : 1;
	int red = 32, green = 96, blue = 255;
	for(int j = 0; j < m_NumHumanTeams; ++j) applyTeam(m_HumanTeams[j],red,green,blue);
	int primary = -1;
	for(int k = 0; k < m_NumCPUs; ++k)
		if(m_CPUGroup[k] != m_HumanGroup) { primary = k; break; }
	for(int k = 0; k < m_NumCPUs; ++k)
	{
		int source = human;
		if(m_CPUGroup[k] != m_HumanGroup)
		{
			int first = k;
			for(int j = 0; j < k; ++j)
				if(m_CPUGroup[j] == m_CPUGroup[k]) { first = j; break; }
			source = m_CPUTeamNum[first];
		}
		GetFFATeamColor(TEAMCOLOR_TYPE_DEFAULT,source,red,green,blue);
		if(m_CPUGroup[k] == m_HumanGroup) { red = 32; green = 96; blue = 255; }
		else if(primary >= 0 && m_CPUGroup[k] == m_CPUGroup[primary]) { red = 255; green = 32; blue = 32; }
		applyTeam(m_CPUTeamNum[k],red,green,blue);
	}
	if(repaired) VrvLog("%s: blue human side, red primary enemy (%d CPU teams, %d palette entries repaired)",
		m_MpiRules ? "MPI" : "IA",m_NumCPUs,repaired);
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
	m_Ai.SetEnhanceWeaponsOption(s.EnhanceAIWeapons);
	VrvLog("Enhance AI weapons: %s (the player's switch before the game; an AIP can still ask for it)", s.EnhanceAIWeapons ? "on" : "off");
	m_Aces.SetSettings(HoverAces::ENEMY, s.Hover);
	m_Aces.SetSettings(HoverAces::ALLY, s.HoverAlly);
	m_FirstAIPSwitch = (s.FirstAIPSwitch == 0) ? DEFAULT_FIRST_AIP_SWITCH : s.FirstAIPSwitch;
	m_HumanGroup = s.HumanGroup;
	m_SetAlliances = s.SetAlliances;
	m_NumHumanTeams = Clamp(s.NumHumanTeams, 0, MAX_TEAMS);
	for(int j = 0; j < m_NumHumanTeams; ++j)
		m_HumanTeams[j] = s.HumanTeams[j];
	// The computers' brain: Difficulty in Instant Action, else their skill.
	const int brain = (s.Brain > 0) ? (s.Brain - 1) : Clamp(m_Skill - 1, CpuTactics::EASY, CpuTactics::HARD);
	m_Tactics.Configure(brain, (s.ScrapLevel > 0) ? (s.ScrapLevel - 1) : CpuTactics::SCRAP_LEGACY);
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
	m_Tactics.AddTeam(Team);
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
	// Team numbers and map positions are separate resources. A map may
	// expose Player_N bases without matching Enemy_N paths.
	Vector basePos[MAX_CPUS];
	SkirmishLayout::Point bases[MAX_CPUS], humans[MAX_TEAMS];
	const int numHumans = Clamp(s.NumHumanBases, 0, MAX_TEAMS);
	for(int h = 0; h < numHumans; ++h)
		humans[h] = { s.HumanBases[h].x, s.HumanBases[h].z };
	int baseTeam[MAX_CPUS];
	int numBases = 0;
	bool teamUsed[MAX_TEAMS] = { false };
	for(int j = 0; j < m_NumHumanTeams; ++j)
		if((m_HumanTeams[j] > 0) && (m_HumanTeams[j] < MAX_TEAMS))
			teamUsed[m_HumanTeams[j]] = true;

	for(int team = firstCpuTeam; (team < MAX_TEAMS) && (numBases < numWanted); ++team)
	{
		if(teamUsed[team])
			continue;
		char pathName[32];
		if(s.FfaSkirmish)
		{
			sprintf_s(pathName, "Player_%d", team);
			if(!PathExists(pathName))
				sprintf_s(pathName, "Enemy_%d", team);
		}
		else
			sprintf_s(pathName, "Enemy_%d", team);
		if(!PathExists(pathName))
			continue;
		const Vector pos = PathStart(pathName);
		const SkirmishLayout::Point candidate = { pos.x, pos.z };
		if(SkirmishLayout::ChooseComputerBase(&candidate, 1, humans, numHumans, bases, numBases, SkirmishLayout::kDistinctBaseSeparation) < 0)
			continue; // Duplicate or same-base MPI alias paths must not share one base.
		basePos[numBases] = pos;
		bases[numBases] = candidate;
		const int owner = s.MpiRules && !s.FfaSkirmish ?
			SkirmishLayout::FreeComputerTeam(firstCpuTeam,teamUsed,MAX_TEAMS) : team;
		if(owner<0) break;
		baseTeam[numBases++] = owner;
		teamUsed[owner] = true;
	}

	if(numBases < numWanted)
	{
		std::vector<Vector> positions;
		SpawnpointInfo *info = NULL;
		const size_t count = GetAllSpawnpoints(info, 0);
		if(info != NULL)
			for(size_t sp = 0; sp < count; ++sp)
				positions.push_back(info[sp].m_Position);
		for(int team = 1; team < MAX_TEAMS; ++team)
		{
			char pathName[32];
			if(s.FfaSkirmish)
			{
				sprintf_s(pathName, "Player_%d", team);
				if(PathExists(pathName))
					positions.push_back(PathStart(pathName));
			}
			sprintf_s(pathName, "Enemy_%d", team);
			if(PathExists(pathName))
				positions.push_back(PathStart(pathName));
			if(!s.FfaSkirmish)
			{
				sprintf_s(pathName, "Player_%d", team);
				if(PathExists(pathName))
					positions.push_back(PathStart(pathName));
			}
		}
		std::vector<SkirmishLayout::Point> candidates;
		for(size_t i = 0; i < positions.size(); ++i)
			candidates.push_back({ positions[i].x, positions[i].z });

		for(size_t tier = 0; tier < sizeof(kfBASE_SEPARATIONS) / sizeof(kfBASE_SEPARATIONS[0]); ++tier)
		{
			if(s.FfaSkirmish && (kfBASE_SEPARATIONS[tier] < SkirmishLayout::kDistinctBaseSeparation))
				break;
			while((numBases < numWanted) && !candidates.empty())
			{
				int team = firstCpuTeam;
				while((team < MAX_TEAMS) && teamUsed[team])
					++team;
				if(team >= MAX_TEAMS)
					break;
				const int best = s.FfaSkirmish
					? SkirmishLayout::ChooseComputerBase(&candidates[0], (int)candidates.size(),
						humans, numHumans, bases, numBases, kfBASE_SEPARATIONS[tier])
					: SkirmishLayout::ChooseComputerBaseGrouped(&candidates[0], (int)candidates.size(),
						humans, numHumans, s.HumanGroup, bases, group, numBases, group[numBases],
						kfBASE_SEPARATIONS[tier], SkirmishLayout::kDistinctBaseSeparation);
				if(best < 0)
					break;
				teamUsed[team] = true;
				basePos[numBases] = positions[best];
				bases[numBases] = candidates[best];
				baseTeam[numBases++] = team;
			}
		}
	}
	if(numBases < numWanted)
	{
		char msg[128];
		sprintf_s(msg, "This map has room for %d computer base(s); %d requested.", numBases, numWanted);
		ShowVrvMessage(msg);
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
			ShowVrvMessage("Every computer was allied with you; they all fight you instead.");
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
		m_Tactics.AddTeam(m_CPUTeamNum[k]);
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

	int built = 0, defenseSlot = 0;
	const Vector front=BaseFront(team,Base);
	for(size_t u = 0; u < sizeof(units) / sizeof(units[0]); ++u)
	{
		if((m_Force < units[u].minForce) || (units[u].mpi && !m_MpiRules))
			continue;
		if(!RaceVariantODF(odf, sizeof(odf), race, units[u].odf1, Variant()))
			RaceVariantODF(odf, sizeof(odf), race, units[u].odf2, Variant());
		Vector spawnPos;
		const CachedODFInfo *info=GetCachedODFInfo(odf);
		const bool defense=info && vrv::layout::BuildingRole(info->baseClassLabel)==vrv::layout::DEFENSE;
		if(defense)
		{
			std::vector<Handle> handles;
			std::vector<Vector> occupied;
			if(vrv::worldindex::CopyHandles(handles, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); }))
				for(Handle other:handles) if(IsAround(other)) {Vector p;GetPosition(other,p);occupied.push_back(p);}
			if(!UnitDefense::BaseBuildingSite(Base,front,vrv::layout::DEFENSE,defenseSlot++,occupied,spawnPos)) continue;
			if(!IsBuildingODF(odf)) spawnPos.y+=kfSPAWN_HEIGHT;
		}
		else if(IsBuildingODF(odf))
		{
			if(!TryBuildingGroundNear(Base, units[u].minR, units[u].maxR, spawnPos))
			{
				if(!RaceVariantODF(odf, sizeof(odf), race, units[u].odf2, Variant()))
					continue;
				spawnPos = GroundNearForODF(odf, Base, units[u].minR, units[u].maxR);
			}
		}
		else
		{
			spawnPos = StartGroundNear(Base, units[u].minR, units[u].maxR);
		}
		if(BuildObject(odf, team, spawnPos) != 0)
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

Vector CpuDirector::BaseFront(int Team, const Vector &Home) const
{
	Vector toward(0.5f*(GetTerrainMinX()+GetTerrainMaxX()),0,0.5f*(GetTerrainMinZ()+GetTerrainMaxZ()));
	float nearest=1.0e30f;
	// The nearest enemy recycler or factory; an enemy player's craft only when
	// no enemy has a base. The layout is made again every 10 s, and a front
	// that followed a flying player turned the whole base round with the craft.
	for(int pass=0;pass<2 && nearest>=1.0e30f;++pass)
		for(int team=1;team<MAX_TEAMS;++team)
		{
			if(team==Team || IsTeamAllied(Team,team)) continue;
			Handle base=GetObjectByTeamSlot(team,DLL_TEAM_SLOT_RECYCLER);
			if(!base || !IsAround(base) || !IsAlive2(base)) base=GetObjectByTeamSlot(team,DLL_TEAM_SLOT_FACTORY);
			if(!base || !IsAround(base) || !IsAlive2(base)) base=pass ? GetPlayerHandle(team) : 0;
			if(!base || !IsAround(base)) continue;
			Vector p;GetPosition(base,p);const float distance=DistanceXZ(Home,p);
			if(distance<nearest) {nearest=distance;toward=p;}
		}
	const float distance=DistanceXZ(Home,toward);
	return distance>1.0f ? Vector((toward.x-Home.x)/distance,0,(toward.z-Home.z)/distance) : Vector(0,0,1);
}

bool CpuDirector::PrepareBaseLayout(int k, const char *AIPFile)
{
	vrv::motion::Scope timing(vrv::motion::Phase::BaseLayout,vrv::motion::trace.Enabled()?GetCurWorld():-1,m_TurnCounter);
	if(!AIPFile || !AIPFile[0] || k<0 || k>=m_NumCPUs || m_CPUDefeated[k]) return false;
	const int team=m_CPUTeamNum[k];
	Handle base=GetObjectByTeamSlot(team,DLL_TEAM_SLOT_RECYCLER);
	if(!base || !IsAround(base)) base=GetObjectByTeamSlot(team,DLL_TEAM_SLOT_FACTORY);
	if(!base || !IsAround(base)) base=m_CPURecycler[k];
	if(!base || !IsAround(base)) return false;
	size_t bytes=0;LoadFile(AIPFile,NULL,bytes);
	if(!bytes || bytes>vrv::runtime::MaxFileBytes) return false;
	std::string text(bytes,'\0');if(!LoadFile(AIPFile,&text[0],bytes)) return false;
	text.resize(bytes);if(!text.empty() && text.back()=='\0') text.pop_back();
	const auto sites=vrv::layout::Sites(text,team);
	if(sites.empty()) return false;
	std::vector<Handle> handles;
	std::vector<Vector> occupied;
	if(!vrv::worldindex::CopyHandles(handles, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); })) return false;
	for(Handle h:handles) if(IsAround(h) && IsBuilding(h)) {Vector p;GetPosition(h,p);occupied.push_back(p);}
	Vector home;GetPosition(base,home);const Vector front=BaseFront(team,home);
	std::vector<Vector> places;
	int slots[7]={};
	for(const auto &site:sites)
	{
		const CachedODFInfo *info=GetCachedODFInfo(site.odf.c_str());
		if(!info || !info->exists || !info->isBuilding) return false;
		const auto role=vrv::layout::BuildingRole(info->baseClassLabel);Vector place(0,0,0);
		bool reserved=false;
		if(role==vrv::layout::ARMORY) {
			// An armory is a team singleton (Scion Dower included). Moving its
			// buildLoc away from the completed building makes BaseBuildMinimums
			// request another foundation instead of counting the existing one.
			float nearest=1.0e30f;
			for(Handle h:handles) if(IsAround(h) && IsAlive2(h) && GetTeamNum(h)==team) {
				char cls[64]="";GetObjInfo(h,Get_GOClass,cls);
				if(!IsClass(cls,"CLASS_ARMORY")) continue;
				Vector at;GetPosition(h,at);const float distance=DistanceXZ(home,at);
				if(!reserved || distance<nearest || (distance==nearest &&
					(at.x<place.x || (at.x==place.x && at.z<place.z)))) {place=at;nearest=distance;reserved=true;}
			}
		}
		// Keep a site while a constructor travels to it or builds there. A
		// refresh must not pull an assigned foundation out from under the rig.
		if(!reserved) {
			size_t points=0;GetPathPoints(site.name.c_str(),points,NULL);
			float coordinates[2]={};
			if(points==1 && GetPathPoints(site.name.c_str(),points,coordinates)) {
				const Vector previous(coordinates[0],TerrainFindFloor(coordinates[0],coordinates[1]),coordinates[1]);
				for(Handle h:handles) if(IsAround(h) && IsAlive2(h) && GetTeamNum(h)==team && !IsPlayer(h)) {
					char cls[64]="";GetObjInfo(h,Get_GOClass,cls);
					if(!IsClass(cls,"CLASS_CONSTRUCTIONRIG") && !IsClass(cls,"CLASS_CONSTRUCTIONRIGT")) continue;
					const int command=GetCurrentCommand(h);
					if((command==CMD_GO || command==CMD_BUILD || command==CMD_DEPLOY || command==CMD_DROPOFF) &&
						DistanceXZ(GetCurrentCommandWhere(h),previous)<60.0f) {place=previous;reserved=true;break;}
				}
			}
		}
		const int slot=slots[role]++;
		if(!reserved && !UnitDefense::BaseBuildingSite(home,front,role,slot,occupied,place)) return false;
		places.push_back(place);occupied.push_back(place);
	}
	// Publish only a complete placement, retaining the previous valid path
	// set if terrain or occupied foundations leave no useful layout.
	// AddPathPoint adds to an existing path only (the SDK returns -1 for one
	// that does not exist), so a site path is created on its first use.
	for(size_t i=0;i<sites.size();++i)
	{
		const char *name=sites[i].name.c_str();
		size_t points=0;GetPathPoints(name,points,NULL);
		if(points) SetPathPoint(name,0,places[i].x,places[i].z);
		else if(!CreatePath(name,places[i].x,places[i].z)) AddPathPoint(name,places[i].x,places[i].z);
	}
	return true;
}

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

	const auto layout=vrv::layout::AipName(AIPFile,m_CPUTeamNum[k]);
	if(layout.size()<sizeof(AIPFile) && DoesFileExist(layout.c_str()) && PrepareBaseLayout(k,layout.c_str()))
		strcpy_s(AIPFile,layout.c_str());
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

	// Keep the request in the saved state. A CPU that still needs a
	// CommBunker can switch later without another artillery or bomber.
	m_LateGame = true;
	bool changed = false;
	for(int k = 0; k < m_NumCPUs; ++k)
		changed = ApplyLateGamePlan(k) || changed;
	return changed;
}

bool CpuDirector::ApplyLateGamePlan(int k)
{
	if(m_CPUDefeated[k] || m_CPUSiegeOn[k])
		return false;

	const bool changed = m_CPULastPlan[k] != AIPTypeL && SetPlan(k, AIPTypeL);
	if(m_CPULastPlan[k] == AIPTypeL)
		m_CPUAntiAssault[k] = false;
	return changed;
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

// World-0 damage boundary: note a hit on a tracked extractor (T-972).
void CpuDirector::ObserveExtractorDamage(Handle h, int TPS)
{
	m_Regen.ObserveDamage(h, TPS);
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
	if(IsClass(ObjClass, "CLASS_EXTRACTOR"))
		m_Regen.AddObject(h, ODFName);
	const bool isTurret = IsClass(ObjClass, "CLASS_TURRETTANK");

	if(IsHumanTeam(team))
	{
		const int skill = isTurret ? m_HumanTurretSkill : m_HumanSkill;
		if(skill >= 0)
			SetSkill(h, skill);
		m_Aces.AddObject(h, ObjClass, ODFName, HoverAces::ALLY);

		// The human deployed a recycler: the computers move on from AIP 0.
		if(IsClass(ObjClass, "CLASS_RECYCLER"))
			return m_PastAIP0 ? false : FirstSwitch();

		if(IsClass(ObjClass, "CLASS_ASSAULTTANK") || IsClass(ObjClass, "CLASS_WALKER"))
			++m_AssaultCounter;

		// GBD 2.0.200: trigger Late Game AIP when human fields artillery or bomber.
		if(!m_LateGame && (IsClass(ObjClass, "CLASS_ARTILLERY") || IsClass(ObjClass, "CLASS_BOMBER")))
			return StartLateGame();
		return false;
	}

	const int k = FindCPU(team);
	if(k < 0)
		return false;

	m_Aces.AddObject(h, ObjClass, ODFName, IsHostile(k) ? HoverAces::ENEMY : HoverAces::ALLY);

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
	// A new order only when this one has failed (DeployWatch.h): given too
	// early it restarts the drive, and the deployment if that has begun.
	Vector where;
	GetPosition(recy, where);
	const Vector velocity = GetVelocity(recy);
	const float speed = sqrtf(velocity.x * velocity.x + velocity.z * velocity.z);
	const int command = GetCurrentCommand(recy);
	const vrv::deploywatch::Next next = vrv::deploywatch::Check(m_CPUDeployWaits[k], command == CMD_DEPLOY, speed);
	if(m_CPUDeployTries[k] <= 3)
		VrvLog("Computer #%d (team %d): deploy check at (%.0f, %.0f), %.1f m/s, command %d, order %d, standing %d/%d",
			k + 1, m_CPUTeamNum[k], where.x, where.z, speed, command, m_CPUDeployTries[k],
			vrv::deploywatch::StandingChecks(m_CPUDeployWaits[k]), vrv::deploywatch::kSTILL_CHECKS);
	if(next == vrv::deploywatch::kWAIT)
		return;
	++m_CPUDeployTries[k];
	// A deploy order with a place lets the unit find room to build; a
	// plain Deploy() only tries where it stands.
	if(next == vrv::deploywatch::kNEW_PLACE)
		where = SafeGroundNear(where, vrv::deploywatch::kMIN_ELSEWHERE, vrv::deploywatch::ElsewhereRadius(m_CPUDeployTries[k]));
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

// AiDispatch::WeaponCap for the weapon choice.
static int WeaponCapOf(void *Ai, Handle h) { return static_cast<const AiDispatch *>(Ai)->WeaponCap(h); }

bool CpuDirector::Execute(int TPS)
{
	// Hold the AI's logical tick; the player's Jet, controls and automation
	// still run while the simulation and existing native orders continue.
	if(vrv::aiscript::Hold(IsNetworkOn(),[&]{m_Orders.Execute(TPS);}))return false;
	const int timingWorld=vrv::motion::trace.Enabled()?GetCurWorld():-1;
	vrv::motion::Scope timing(vrv::motion::Phase::Director,timingWorld,m_TurnCounter);
	++m_TurnCounter;
	bool changed = false;
	if(TPS>0 && m_TurnCounter%TPS==(1%TPS)) ApplyInstantTeamColors();
	if(TPS>0)
		for(int k=0;k<m_NumCPUs;++k) if(m_TurnCounter%(10*TPS)==(k+1)%(10*TPS))
			PrepareBaseLayout(k,GetPlan(m_CPUTeamNum[k]));
	if(IsNetworkOn() && GetCurWorld()==0) m_Orders.RefreshEscape();
	if(TPS>0 && m_TurnCounter%TPS==1)
		for(int k=0;k<m_NumCPUs;++k)
		{
			char name[64]; sprintf_s(name,"Computer %d (Team %d)",k+1,m_CPUTeamNum[k]);
			SetTeamNameForStat(m_CPUTeamNum[k],name);
		}
	// Live network rules are admitted by the native command history below.
	// Preserve lobby-selected hover settings as the initial shared baseline.
	if(IsNetworkOn() && GetCurWorld()==0 && !vrv::orders::rules.ready) {
		VrvPreferences::Defaults(vrv::orders::rules.values.data());
		for(int g=0;g<HoverAces::NUM_GROUPS;++g) {
			const auto s=m_Aces.GetSettings(g);
			const int fields[]={s.On,s.Chance,s.Height,s.Bob,s.HoverSeconds,s.RestSeconds,s.Range,s.Lift};
			for(int i=0;i<8;++i) vrv::orders::rules.values[56+g*8+i]=fields[i];
		}
		vrv::orders::rules.ready=1;
	}

	// Orders before this are the player's, the ones until AfterOrders VRV's.
	{vrv::motion::Scope phase(vrv::motion::Phase::Radio,timingWorld,m_TurnCounter);m_Radio.BeforeOrders(m_TurnCounter, TPS, m_Orders);}
	{vrv::motion::Scope phase(vrv::motion::Phase::AiDispatch,timingWorld,m_TurnCounter);m_Ai.Execute(TPS);}
	if(vrv::hostpolicy::SessionEffective(vrv::hostpolicy::CpuTactics)) {vrv::motion::Scope phase(vrv::motion::Phase::CpuTactics,timingWorld,m_TurnCounter);m_Tactics.Execute(m_TurnCounter, TPS);}
	{vrv::motion::Scope phase(vrv::motion::Phase::Portals,timingWorld,m_TurnCounter);m_Portals.Execute(TPS);}
	{vrv::motion::Scope phase(vrv::motion::Phase::Attachments,timingWorld,m_TurnCounter);m_Attachments.Execute();}
	{vrv::motion::Scope phase(vrv::motion::Phase::WorldRules,timingWorld,m_TurnCounter);m_World.Execute(TPS);}
	{vrv::motion::Scope phase(vrv::motion::Phase::Carriers,timingWorld,m_TurnCounter);m_Carriers.Execute(TPS);}
	// Easy computers: the pod marker for a hurt player (local games only).
	m_Orders.SetPodHint((m_Tactics.GetBrain() == CpuTactics::EASY) && m_Tactics.IsConfigured() && !IsNetworkOn());
	m_Orders.Execute(TPS);
	// Every computer-driven craft fires what suits its target (T-648), once a
	// second in the lockstep world, within its team's difficulty.
	if(TPS>0 && m_TurnCounter%TPS==(2%TPS) && (!IsNetworkOn() || GetCurWorld()==0))
		vrv::weaponchoice::Update(&WeaponCapOf, &m_Ai);
	if(!IsNetworkOn() || GetCurWorld()==0) vrv::weaponchoice::GateMines(&WeaponCapOf,&m_Ai);
	// Idle craft with combat mines lay a few where the enemy drives (T-335).
	if(!IsNetworkOn() || GetCurWorld()==0)
		m_Mines.Execute(m_TurnCounter, TPS, &WeaponCapOf, &m_Ai);
	// Extractors mend themselves 90 s after the last attack; an upgraded
	// extractor is a restoration aura for its side instead (T-972, T-980).
	if(!IsNetworkOn() || GetCurWorld()==0)
		m_Regen.Execute(TPS);
	// And the mortars of craft whose target stands, lobbed by the DLL.
	if(!IsNetworkOn() || GetCurWorld()==0)
		vrv::weaponchoice::Lob(m_TurnCounter, TPS, &WeaponCapOf, &m_Ai);
	if(IsNetworkOn() && GetCurWorld()==0 && vrv::orders::rules.ready)
		for(int g=0;g<HoverAces::NUM_GROUPS;++g) {
			const auto* s=vrv::orders::rules.values.data()+56+g*8;
			m_Aces.SetSettings(g,{s[0],s[1],s[2],s[3],s[4],s[5],s[6],s[7]});
		}
	// The Esc menu's APC ground wait (the local or sole-host menu only).
	m_Ai.SetApcWaitSeconds(m_Orders.ApcWaitSeconds());
	{vrv::motion::Scope phase(vrv::motion::Phase::Radio,timingWorld,m_TurnCounter);m_Radio.AfterOrders(m_TurnCounter, TPS, m_Orders);}
	if(vrv::hostpolicy::SessionEffective(vrv::hostpolicy::HoverAces))
	{
		vrv::motion::Scope phase(vrv::motion::Phase::Aces,timingWorld,m_TurnCounter);
		int group[MAX_TEAMS];
		for(int t = 0; t < MAX_TEAMS; ++t)
			group[t] = HoverAces::NO_GROUP;
		for(int j = 0; j < m_NumHumanTeams; ++j)
			if((m_HumanTeams[j] > 0) && (m_HumanTeams[j] < MAX_TEAMS))
				group[m_HumanTeams[j]] = HoverAces::ALLY;
		for(int k = 0; k < m_NumCPUs; ++k)
			if((m_CPUTeamNum[k] > 0) && (m_CPUTeamNum[k] < MAX_TEAMS))
				group[m_CPUTeamNum[k]] = IsHostile(k) ? HoverAces::ENEMY : HoverAces::ALLY;
		m_Aces.Execute(m_TurnCounter, TPS, group);
	}

	// Scrap income. The base rate rises with the force (avoid a divide by
	// zero at force 3); MPI adds a bonus that shrinks with every human and
	// +10 every 2000 turns for a large force.
	int forceSkew = m_Force * TPS;
	if(forceSkew >= (3 * TPS))
		forceSkew = (3 * TPS) - 2;
	const int basePeriod = (3 * TPS) - forceSkew;
	const int humanBonusPeriod = TPS - m_NumHumans + 1;
	// Computer Scrap (Instant Action): a steady income per level instead,
	// with no bonus or burst on top.
	const int scrapLevel = m_Tactics.GetScrapLevel();
	for(int k = 0; k < m_NumCPUs; ++k)
	{
		if(m_CPUDefeated[k])
			continue;
		const int team = m_CPUTeamNum[k];
		if(scrapLevel != CpuTactics::SCRAP_LEGACY)
		{
			const int due = CpuTactics::ScrapForTurn(scrapLevel, m_TurnCounter, TPS);
			if(due > 0)
				AddScrap(team, due);
			continue;
		}
		if((basePeriod > 0) && ((m_TurnCounter % basePeriod) == 0))
			AddScrap(team, 1);
		if(!m_MpiRules)
			continue;
		if((humanBonusPeriod > 0) && ((m_TurnCounter % humanBonusPeriod) == 0))
			AddScrap(team, 1);
		if((m_Force > 1) && ((m_TurnCounter % kCPU_REINFORCEMENT_TURNS) == 0))
			AddScrap(team, 10);
	}

	if((TPS > 0) && ((m_TurnCounter % (vrv::deploywatch::kCHECK_SECONDS * TPS)) == 1))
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
				// GBD 2.0.200: do not stall in Siege when CommBunker is missing (PLAN_BLOCKED).
				const PlanResult r = TryPlan(k, AIPTypeS);
				if(r != PLAN_BLOCKED)
				{
					m_CPUSiegeOn[k] = true;
					changed = (r == PLAN_SET) || changed;
				}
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

		// Late game requests wait for each CPU's CommBunker. Siege
		// takes precedence until the threat to that base is gone.
		if(m_LateGame && !m_CPUSiegeOn[k])
		{
			changed = ApplyLateGamePlan(k) || changed;
			continue;
		}

		// Anti-assault: the human fields three or more assault tanks or walkers.
		if(!m_LateGame && !m_CPUSiegeOn[k] && !m_CPUAntiAssault[k] && (m_AssaultCounter > 2))
		{
			const PlanResult r = TryPlan(k, AIPTypeA);
			if(r != PLAN_BLOCKED)
			{
				m_CPUAntiAssault[k] = true;
				changed = (r == PLAN_SET) || changed;
			}
		}
		else if(m_CPUAntiAssault[k] && !m_CPUSiegeOn[k] && (m_AssaultCounter < 3))
		{
			const PlanResult r = TryPlan(k, AIPTypeL);
			if(r != PLAN_BLOCKED)
			{
				m_CPUAntiAssault[k] = false;
				changed = (r == PLAN_SET) || changed;
			}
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
			ShowVrvMessage(msg);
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
	m_LoadTail = (m_TailVersion == kTAIL_VERSION);
	m_TailVersion = kTAIL_VERSION;
	ret = ret && m_Ai.Load(missionSave);
	ret = ret && m_Portals.Load(missionSave);
	ret = ret && m_Attachments.Load(missionSave);
	ret = ret && m_World.Load(missionSave);
	ret = ret && m_Carriers.Load(missionSave);
	ret = ret && m_Orders.Load(missionSave);
	return ret;
}

bool CpuDirector::SaveTail(bool missionSave)
{
	bool ret = m_Aces.Save(missionSave);
	ret = ret && m_Orders.SaveTail(missionSave);
	// The orders tail says HNTD, so a loader knows this block follows it;
	// the block's "TC" tag says the tactics follow the block.
	if(!missionSave)
	{
		ret = ret && m_Ai.SaveApcs();
		// The block's "TG" tag says the idle mine planner follows it.
		ret = ret && m_Mines.Save();
		ret = ret && m_Tactics.Save();
		// T-972: extractor regen is last, so an older tail simply ends here.
		// T-1105: its "REX3" tag says the explored map radar follows it.
		ret = ret && m_Regen.Save(true);
		ret = ret && vrv::mapfog::SaveBlock();
	}
	return ret;
}

bool CpuDirector::LoadTail(bool missionSave)
{
	m_ApcLoaded = false;
	m_TacticsLoaded = false;
	m_MinesLoaded = false;
	m_RegenLoaded = false;
	m_Regen.Init();
	m_Mines.Init();
	if(!missionSave && !m_LoadTail)
	{
		// A VRV 0.0.1 save ends here: clear the tail state, read nothing.
		m_Aces.Load(true);
		m_Orders.LoadTail(true);
		VrvLog("Save from VRV 0.0.1: no hover aces or hunt fights saved in it");
		return true;
	}
	bool ret = m_Aces.Load(missionSave);
	ret = ret && m_Orders.LoadTail(missionSave);
	m_ApcLoaded = ret && !missionSave && m_Orders.ApcTailFollows();
	if(m_ApcLoaded)
		ret = m_ApcLoaded = m_Ai.LoadApcs();
	// "TG": the idle mines (T-335) come before the tactics. Older blocks:
	// the planner starts with no traffic seen.
	if(ret && m_ApcLoaded && m_Ai.MinesFollow())
		ret = m_MinesLoaded = m_Mines.Load();
	m_TacticsLoaded = ret && m_ApcLoaded && m_Ai.TacticsFollow();
	// The tactics block is the last thing in the save. The first layout
	// (CTC1, development builds before 0.3.11) is read and dropped and costs
	// only the operations under way; any other block this build cannot read
	// stays unread, and the game then refuses the whole save.
	if(m_TacticsLoaded && !m_Tactics.Load())
	{
		m_TacticsLoaded = false;
		VrvLog("Load: the tactics block is from another build, the tactics start fresh");
	}
	if(!m_TacticsLoaded && !missionSave)
	{
		// A save from before the tactics (or with an APC block this build
		// cannot read): they start now, at the computers' skill, with the
		// income the save had.
		m_Tactics.Init();
		m_Tactics.Configure(Clamp(m_Skill - 1, CpuTactics::EASY, CpuTactics::HARD), CpuTactics::SCRAP_LEGACY);
		for(int k = 0; k < m_NumCPUs; ++k)
			m_Tactics.AddTeam(m_CPUTeamNum[k]);
	}
	// T-972: a trailing regen block is optional; an older save simply starts
	// the timers empty. A bad block costs only those timers, not the game.
	if(m_TacticsLoaded)
		m_RegenLoaded = m_Regen.Load();
	// T-1105: the explored map radar, only after a "REX3" regen block. Its
	// own block: a bad one leaves the map unexplored, the game loads.
	if(m_RegenLoaded && m_Regen.More() && !vrv::mapfog::LoadBlock())
		VrvLog("Load: the explored map radar block did not read; the map starts unexplored");
	// The loaded game keeps its own APC wait (the default in older saves).
	m_Orders.SetApcWaitSeconds(m_Ai.ApcWaitSeconds());
	if(!missionSave)
		VrvLog("Load: APC block %s, tactics %s%s", m_ApcLoaded ? "read" : (m_Orders.ApcTailFollows() ? "unreadable (older build)" : "absent"),
			m_TacticsLoaded ? "read" : "started fresh", ret ? "" : ", the save's tail did not read whole");
	return ret;
}

bool CpuDirector::PostLoadTail(bool missionSave)
{
	if(!missionSave && !m_LoadTail)
		return true;
	bool ret = m_Aces.PostLoad(missionSave);
	ret = m_Orders.PostLoadTail(missionSave) && ret;
	if(m_ApcLoaded)
		m_Ai.PostLoadApcs();
	if(m_MinesLoaded)
		m_Mines.PostLoad();
	if(m_TacticsLoaded)
		m_Tactics.PostLoad();
	if(m_RegenLoaded)
		m_Regen.PostLoad();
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
	for(int k=0;k<m_NumCPUs;++k) PrepareBaseLayout(k,GetPlan(m_CPUTeamNum[k]));
	return true;
}
