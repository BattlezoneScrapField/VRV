#include "AiDispatch.h"
#include "MapUtils.h"
#include "VrvLog.h"

#include <AiCmds.h>

#include <stdio.h>
#include <string.h>

// [Start] Difficulty 1..4 picks the "<Level>WeaponSlot<n>" sections.
static const char *kLevelNames[] = { "", "Easy", "Medium", "Hard", "Extreme" };
static const int kMAX_LEVEL = 4;
static const int kMAX_HARDPOINTS = 5;
static const int kMAX_CHOICES = 16;

// Service, hunting and idle turrets are looked at this often.
static const int kDISPATCH_SECONDS = 10;
// An idle turret moves after this many idle checks in a row.
static const int kTURRET_IDLE_CHECKS = 3;
// A unit at or below this ammo ratio counts as out of ammo.
static const float kOUT_OF_AMMO = 0.1f;

// Ideas from AI_Unit's BZCC Stock Expansion (docs/IDEAS_StockExpansion.md).
static const int kESCORTS_PER_ASSAULT = 2;
static const int kSERVICERS_PER_ASSAULT = 1;
static const float kESCORT_REPAIR_HEALTH = 0.4f;
static const float kESCORT_RELOAD_AMMO = 0.3f;
static const float kTOWER_REPAIR_HEALTH = 0.7f;
static const float kBASE_REPAIR_HEALTH = 0.8f;
static const float kSERVICE_RANGE = 300.0f;
static const float kLEASH_DISTANCE = 450.0f;
static const float kAPC_ENGAGE_RANGE = 200.0f;
static const int kAPC_MIN_WAIT = 30; // seconds between APC moves
static const int kAPC_MAX_WAIT = 90;
// A pool this close to an enemy recycler is the enemy's; turrets keep off.
static const float kENEMY_POOL_DISTANCE = 400.0f;
// Idle fighters, guarding escorts, the commander and lieutenants react to
// enemies this close; under kFALLBACK_HEALTH they fall back to the base
// edge instead, unless they are already within kHOME_DISTANCE of it.
static const float kREACT_RANGE = 200.0f;
static const float kFALLBACK_HEALTH = 0.3f;
static const float kHOME_DISTANCE = 100.0f;
// The commander and lieutenants are looked at this often.
static const int kLEADER_SECONDS = 2;
// A lost commander is replaced (with its lieutenants) after this long.
static const int kLEADER_RESPAWN_SECONDS = 120;
// Units built in these first turns, before their team has a plan (the
// computers' starting forces), join the dispatcher when the plan is set.
static const int kWAIT_TURNS = 300;
// An idle lieutenant defends the commander with this chance, else roams.
static const float kLT_DEFEND_CHANCE = 0.25f;

// Computer team and lieutenant names (AI_Unit's CPUNames).
static const char *kLeaderNames[] =
{
	"SIR BRAMBLEY", "GrizzlyOne95", "BlackDragon", "Spymaster",
	"Autarch Katherlyn", "blue_banana", "Zorn", "Gravey",
	"VTrider", "Ultraken", "Darkvale", "Econchump",
	"Sev", "TheBonelord", "Lithium", "Uncle Kunckles",
};
static const int kNUM_LEADER_NAMES = (int)(sizeof(kLeaderNames) / sizeof(kLeaderNames[0]));

static bool IsClass(const char *ObjClass, const char *Name)
{
	return _stricmp(ObjClass, Name) == 0;
}

// Units that fight: the ones the idle dispatcher may send to patrol or hunt.
static bool IsOffensiveClass(const char *ObjClass)
{
	return IsClass(ObjClass, "CLASS_WINGMAN") || IsClass(ObjClass, "CLASS_HOVER") ||
		IsClass(ObjClass, "CLASS_ASSAULTTANK") || IsClass(ObjClass, "CLASS_ASSAULTHOVER") ||
		IsClass(ObjClass, "CLASS_WALKER") || IsClass(ObjClass, "CLASS_MORPHTANK");
}

// A random index in 0..Count-1.
static int RandomIndex(int Count)
{
	int i = (int)GetRandomFloat((float)Count);
	return (i < 0) ? 0 : ((i >= Count) ? (Count - 1) : i);
}


AiDispatch::AiDispatch(void)
{
	Init();
	m_Taunt = NULL;
}

void AiDispatch::Init(void)
{
	memset(&b_first, 0, (&b_last - &b_first) * sizeof(bool));
	memset(&f_first, 0, (&f_last - &f_first) * sizeof(float));
	memset(&h_first, 0, (&h_last - &h_first) * sizeof(Handle));
	memset(&i_first, 0, (&i_last - &i_first) * sizeof(int));
}

void AiDispatch::SetTeamPlan(int Team, const char *AIPFile)
{
	if((Team <= 0) || (Team >= MAX_TEAMS) || (AIPFile == NULL) || !OpenODF(AIPFile))
		return;

	int difficulty = 0;
	bool unitsService = false;
	int maxPatrol = 0;
	int maxHunt = 0;
	GetODFInt(AIPFile, "Start", "Difficulty", &difficulty, 0);
	GetODFBool(AIPFile, "Start", "UnitsService", &unitsService, false);
	GetODFInt(AIPFile, "IdleDispatcher", "MaxPatrolUnits", &maxPatrol, 0);
	int maxEscort = 0;
	GetODFInt(AIPFile, "IdleDispatcher", "MaxEscortUnits", &maxEscort, 0);
	m_TeamMaxEscort[Team] = maxEscort;
	GetODFInt(AIPFile, "IdleDispatcher", "MaxHuntUnits", &maxHunt, 0);
	CloseODF(AIPFile);

	const bool firstPlan = !m_TeamHasPlan[Team];
	m_TeamHasPlan[Team] = true;
	if(m_CommanderOn && (m_TeamName[Team] == 0))
	{
		m_TeamName[Team] = 1 + RandomIndex(kNUM_LEADER_NAMES);
		VrvLog("Team %d is %s (AI Commander on, %d human(s))", Team, TeamName(Team), m_NumHumans);
	}
	m_TeamDifficulty[Team] = (difficulty < 0) ? 0 : ((difficulty > kMAX_LEVEL) ? kMAX_LEVEL : difficulty);
	m_TeamUnitsService[Team] = unitsService;
	m_TeamMaxPatrol[Team] = maxPatrol;
	m_TeamMaxHunt[Team] = maxHunt;
	VrvLog("Team %d plan %s: difficulty %d, units service %s, max patrol %d, max hunt %d", Team, AIPFile,
		m_TeamDifficulty[Team], unitsService ? "on" : "off", maxPatrol, maxHunt);

	if(firstPlan)
	{
		int joined = 0;
		int kept = 0;
		for(int w = 0; w < m_NumWaiting; ++w)
		{
			const Handle h = m_Waiting[w];
			if((h == 0) || !IsAround(h))
				continue;
			if(GetTeamNum(h) != Team)
			{
				m_Waiting[kept++] = h;
				continue;
			}
			char odf[64];
			char objClass[64];
			if(GetObjInfo(h, Get_CFG, odf) && GetObjInfo(h, Get_GOClass, objClass))
			{
				AddTeamUnit(h, odf, objClass, Team);
				++joined;
			}
		}
		for(int w = kept; w < m_NumWaiting; ++w)
			m_Waiting[w] = 0;
		m_NumWaiting = kept;
		if(joined > 0)
			VrvLog("Team %d: %d starting unit(s) join the dispatcher", Team, joined);
	}
}


// --------------------------------------------------------------------------
// Unit configuration

// "<odf>_config", else "<classLabel>_config", else "<baseName>_config".
bool AiDispatch::FindConfig(const char *ODFName, char *Config, size_t ConfigSize) const
{
	if((ODFName == NULL) || (ODFName[0] == '\0'))
		return false;

	sprintf_s(Config, ConfigSize, "%s_config", ODFName);
	if(DoesODFExist(Config))
		return true;

	char file[96];
	sprintf_s(file, "%s.odf", ODFName);
	if(!OpenODF(file))
		return false;
	bool found = false;
	static const char *keys[] = { "classLabel", "baseName" };
	for(size_t k = 0; (k < sizeof(keys) / sizeof(keys[0])) && !found; ++k)
	{
		char name[64];
		name[0] = '\0';
		if(GetODFString(file, "GameObjectClass", keys[k], sizeof(name), name, "") && name[0])
		{
			sprintf_s(Config, ConfigSize, "%s_config", name);
			found = DoesODFExist(Config);
		}
	}
	CloseODF(file);
	return found;
}

// A value of the difficulty's sections; the first hardpoint that has it wins.
float AiDispatch::ConfigFloat(const char *Config, int Difficulty, const char *Name) const
{
	if((Difficulty <= 0) || (Difficulty > kMAX_LEVEL))
		return 0.0f;

	char file[96];
	sprintf_s(file, "%s.odf", Config);
	if(!OpenODF(file))
		return 0.0f;
	float value = 0.0f;
	for(int slot = 1; slot <= kMAX_HARDPOINTS; ++slot)
	{
		char section[64];
		sprintf_s(section, "%sWeaponSlot%d", kLevelNames[Difficulty], slot);
		if(GetODFFloat(file, section, Name, &value, 0.0f))
			break;
		value = 0.0f;
	}
	CloseODF(file);
	return value;
}

void AiDispatch::RandomizeWeapons(Handle h, const char *Config, int Difficulty) const
{
	char file[96];
	sprintf_s(file, "%s.odf", Config);
	if(!OpenODF(file))
		return;

	int masks[kMAX_CHOICES];
	int numMasks = 0;
	int minMask = 0;
	bool haveMinMask = false;

	for(int slot = 1; slot <= kMAX_HARDPOINTS; ++slot)
	{
		char section[64];
		sprintf_s(section, "%sWeaponSlot%d", kLevelNames[Difficulty], slot);

		// weaponName<n> are weapon powerups (apstabvsr); the powerup names
		// the weapon to mount.
		char choices[kMAX_CHOICES][64];
		int numChoices = 0;
		for(int n = 1; n <= kMAX_CHOICES; ++n)
		{
			char key[32];
			sprintf_s(key, "weaponName%d", n);
			choices[numChoices][0] = '\0';
			if(GetODFString(file, section, key, sizeof(choices[numChoices]), choices[numChoices], "") && choices[numChoices][0])
				++numChoices;
		}
		if(numChoices > 0)
		{
			const char *powerup = choices[RandomIndex(numChoices)];
			char powerupFile[96];
			char weapon[64];
			weapon[0] = '\0';
			sprintf_s(powerupFile, "%s.odf", powerup);
			if(OpenODF(powerupFile))
			{
				GetODFString(powerupFile, "WeaponPowerupClass", "weaponName", sizeof(weapon), weapon, "");
				CloseODF(powerupFile);
			}
			if(weapon[0])
				GiveWeapon(h, slot - 1, weapon);
		}

		// WeaponMask<n> and MinWeaponMask: the first hardpoint that has them.
		if(numMasks == 0)
		{
			for(int n = 1; n <= kMAX_CHOICES; ++n)
			{
				char key[32];
				int mask = 0;
				sprintf_s(key, "WeaponMask%d", n);
				if(GetODFInt(file, section, key, &mask, 0))
					masks[numMasks++] = mask;
			}
		}
		if(!haveMinMask)
			haveMinMask = (GetODFInt(file, section, "MinWeaponMask", &minMask, 0) != 0);
	}
	CloseODF(file);

	const int mask = ((numMasks > 0) ? masks[RandomIndex(numMasks)] : 0) | (haveMinMask ? minMask : 0);
	if(mask != 0)
		SetWeaponMask(h, mask);
}


// --------------------------------------------------------------------------
// Objects

void AiDispatch::AddObject(Handle h, const char *ODFName, const char *ObjClass)
{
	// Scrap: hunting units and idle turrets go there.
	if(IsClass(ObjClass, "CLASS_SCRAP"))
	{
		if(m_NumScrap < MAX_SCRAP)
			m_Scrap[m_NumScrap++] = h;
		return;
	}

	const int team = GetTeamNum(h);
	if((team < 0) || (team >= MAX_TEAMS) || (ODFName == NULL) || (ODFName[0] == '\0'))
		return;

	// Escorts guard the team's newest constructor.
	if(IsClass(ObjClass, "CLASS_CONSTRUCTIONRIG") || IsClass(ObjClass, "CLASS_CONSTRUCTIONRIGT"))
		m_TeamConstructor[team] = h;
	// Pools for turrets to guard.
	if(IsClass(ObjClass, "CLASS_DEPOSIT"))
		Track(m_Pools, MAX_POOLS, h);

	// ODF-driven features, any team.
	char file[96];
	char label[64];
	label[0] = '\0';
	sprintf_s(file, "%s.odf", ODFName);
	if(OpenODF(file))
	{
		int perceived = -1;
		GetODFInt(file, "GameObjectClass", "PerceivedTeam", &perceived, -1);
		if((perceived >= 0) && (perceived < MAX_TEAMS))
			SetPerceivedTeam(h, perceived);
		GetODFString(file, "GameObjectClass", "BZCClasslabel", sizeof(label), label, "");

		// ReplaceExplode = false: watched, so it is replaced as soon as it is
		// destroyed.
		char replace[64];
		bool afterExplosion = false;
		replace[0] = '\0';
		GetODFString(file, "GameObjectClass", "ReplaceOnDeath", sizeof(replace), replace, "");
		GetODFBool(file, "GameObjectClass", "ReplaceExplode", &afterExplosion, false);
		CloseODF(file);
		if((replace[0] != '\0') && !afterExplosion)
		{
			int r = 0;
			while((r < m_NumReplaceable) && IsAround(m_Replaceable[r]))
				++r;
			if(r < MAX_REPLACEABLE)
			{
				if(r == m_NumReplaceable)
					++m_NumReplaceable;
				m_Replaceable[r] = h;
				m_ReplaceableDone[r] = 0;
			}
		}
	}
	int labelRole = ROLE_NONE;
	if(_stricmp(label, "DLLPatrolship") == 0)
		labelRole = ROLE_PATROL;
	else if(_stricmp(label, "DLLMinelayer") == 0)
		labelRole = ROLE_MINELAYER;
	else if(_stricmp(label, "DLLHuntUnit") == 0)
		labelRole = ROLE_HUNT;
	if(labelRole != ROLE_NONE)
	{
		const int u = AddUnit(h, team);
		if(u >= 0)
		{
			m_UnitRole[u] = labelRole;
			m_UnitIdleChecks[u] = -1; // ordered on the next turn
		}
		return;
	}

	if(team == 0)
		return;
	if(!m_TeamHasPlan[team])
	{
		// A starting unit: it joins when the team gets its plan.
		if((m_TurnCounter < kWAIT_TURNS) && (m_NumWaiting < MAX_WAITING))
			m_Waiting[m_NumWaiting++] = h;
		return;
	}
	AddTeamUnit(h, ODFName, ObjClass, team);
}

// A unit of a computer team that runs a plan: assault units and gun towers
// for escorts and service trucks, then its role and weapons.
void AiDispatch::AddTeamUnit(Handle h, const char *ODFName, const char *ObjClass, int team)
{
	if(FindUnit(h) >= 0)
		return; // a leader built by SpawnLeaders() is already in
	if(IsClass(ObjClass, "CLASS_ASSAULTTANK") || IsClass(ObjClass, "CLASS_ASSAULTHOVER") || IsClass(ObjClass, "CLASS_WALKER"))
		Track(m_Assault, MAX_ASSAULT, h);
	else if(IsClass(ObjClass, "CLASS_TURRET"))
		Track(m_Towers, MAX_TOWERS, h);
	char file[96];
	sprintf_s(file, "%s.odf", ODFName);

	// Service trucks and APCs of a computer team get their own jobs.
	if(IsClass(ObjClass, "CLASS_SERVICE") || IsClass(ObjClass, "CLASS_SERVICEH") || IsClass(ObjClass, "CLASS_APC"))
	{
		const int u = AddUnit(h, team);
		if(u >= 0)
			m_UnitRole[u] = IsClass(ObjClass, "CLASS_APC") ? ROLE_APC : ROLE_SERVICER;
		return;
	}

	const bool isTurret = IsClass(ObjClass, "CLASS_TURRETTANK");
	const bool isOffensive = IsOffensiveClass(ObjClass);
	if(!isTurret && !isOffensive)
		return;

	char config[64];
	const bool haveConfig = FindConfig(ODFName, config, sizeof(config));
	const int difficulty = m_TeamDifficulty[team];
	if(haveConfig && (difficulty > 0))
		RandomizeWeapons(h, config, difficulty);

	const int u = AddUnit(h, team);
	if(u < 0)
		return;
	m_UnitRole[u] = isTurret ? ROLE_TURRET : ROLE_NONE;
	m_UnitServiceChance[u] = haveConfig ? ConfigFloat(config, difficulty, "AIServiceChance") : 0.0f;

	if(OpenODF(file))
	{
		bool canRepair = true;
		bool canReload = true;
		GetODFBool(file, "GameObjectClass", "CanAIRepair", &canRepair, true);
		GetODFBool(file, "GameObjectClass", "CanAIReload", &canReload, true);
		GetODFFloat(file, "GameObjectClass", "AIRepairHealthRatio", &m_UnitRepairRatio[u], 0.15f);
		CloseODF(file);
		m_UnitFlags[u] = (canRepair ? UNIT_CAN_REPAIR : 0) | (canReload ? UNIT_CAN_RELOAD : 0);
	}

	// Patrol or hunt, with the unit's chances, while the team is below
	// its maximum. The order goes out on the next turn, once the unit
	// is in the world.
	if(isOffensive && haveConfig)
	{
		char path[32];
		if((CountRole(team, ROLE_PATROL) < m_TeamMaxPatrol[team]) &&
			(GetRandomFloat(1.0f) < ConfigFloat(config, difficulty, "AIPatrolChance")) &&
			PickPath(team, "Patrol", path, sizeof(path)))
		{
			m_UnitRole[u] = ROLE_PATROL;
		}
		else if((CountRole(team, ROLE_HUNT) < m_TeamMaxHunt[team]) &&
			(GetRandomFloat(1.0f) < ConfigFloat(config, difficulty, "AIHuntChance")))
		{
			m_UnitRole[u] = ROLE_HUNT;
		}
		else if((CountRole(team, ROLE_ESCORT) < m_TeamMaxEscort[team]) &&
			(GetRandomFloat(1.0f) < ConfigFloat(config, difficulty, "AIEscortChance")))
		{
			m_UnitRole[u] = ROLE_ESCORT;
		}
		if(m_UnitRole[u] != ROLE_NONE)
			m_UnitIdleChecks[u] = -1;
	}
}

// A slot for a unit: a free one, or one whose unit is gone. -1 when full.
int AiDispatch::AddUnit(Handle h, int Team)
{
	int u = 0;
	while((u < m_NumUnits) && IsAround(m_Unit[u]))
		++u;
	if(u >= MAX_UNITS)
		return -1;
	if(u == m_NumUnits)
		++m_NumUnits;

	m_Unit[u] = h;
	m_UnitTarget[u] = 0;
	m_UnitTeam[u] = Team;
	m_UnitRole[u] = ROLE_NONE;
	m_UnitIdleChecks[u] = 0;
	m_UnitServiceChance[u] = 0.0f;
	m_UnitRepairRatio[u] = 0.15f;
	m_UnitFlags[u] = UNIT_CAN_REPAIR | UNIT_CAN_RELOAD;
	m_UnitName[u] = 0;
	return u;
}

int AiDispatch::CountRole(int Team, int Role) const
{
	int count = 0;
	for(int u = 0; u < m_NumUnits; ++u)
		if((m_UnitTeam[u] == Team) && (m_UnitRole[u] == Role) && IsAround(m_Unit[u]))
			++count;
	return count;
}

// A random "<team><Kind><n>" path of the map (Kind Patrol or MLay, n = 1..8).
bool AiDispatch::PickPath(int Team, const char *Kind, char *Path, size_t PathSize) const
{
	int found[8];
	int numFound = 0;
	for(int n = 1; n <= 8; ++n)
	{
		sprintf_s(Path, PathSize, "%d%s%d", Team, Kind, n);
		if(PathExists(Path))
			found[numFound++] = n;
	}
	if(numFound == 0)
		return false;
	sprintf_s(Path, PathSize, "%d%s%d", Team, Kind, found[RandomIndex(numFound)]);
	return true;
}

// The standing order of a unit's role.
void AiDispatch::OrderUnit(int u)
{
	char path[32];
	switch(m_UnitRole[u])
	{
	case ROLE_PATROL:
		if(PickPath(m_UnitTeam[u], "Patrol", path, sizeof(path)))
			Patrol(m_Unit[u], path, 1);
		break;
	case ROLE_MINELAYER:
		if(PickPath(m_UnitTeam[u], "MLay", path, sizeof(path)))
			Mine(m_Unit[u], path, 1);
		break;
	case ROLE_HUNT:
		Hunt(u);
		break;
	case ROLE_ESCORT:
		Escort(u);
		break;
	default:
		break;
	}
}

// Keeps a handle in a small list (a free or dead slot).
void AiDispatch::Track(Handle *List, int Max, Handle h)
{
	for(int i = 0; i < Max; ++i)
	{
		if((List[i] == 0) || !IsAround(List[i]))
		{
			List[i] = h;
			return;
		}
	}
}

// How many units of Role look after Target.
int AiDispatch::CountGuards(Handle Target, int Role) const
{
	int count = 0;
	for(int u = 0; u < m_NumUnits; ++u)
		if((m_UnitTarget[u] == Target) && (m_UnitRole[u] == Role) && IsAround(m_Unit[u]))
			++count;
	return count;
}

// Escort: an assault unit of the team that has room for another escort,
// else the newest constructor, else the recycler. Hurt or empty escorts go
// for service first.
void AiDispatch::Escort(int u)
{
	const Handle h = m_Unit[u];
	const int team = m_UnitTeam[u];
	if(GetHealth(h) < kESCORT_REPAIR_HEALTH)
	{
		SetCommand(h, CMD_GET_REPAIR, 0);
		return;
	}
	if(GetAmmo(h) < kESCORT_RELOAD_AMMO)
	{
		SetCommand(h, CMD_GET_RELOAD, 0);
		return;
	}

	Handle who = m_UnitTarget[u];
	if((who == 0) || !IsAround(who) || (GetTeamNum(who) != team))
	{
		who = 0;
		m_UnitTarget[u] = 0;
		for(int a = 0; a < MAX_ASSAULT; ++a)
		{
			const Handle as = m_Assault[a];
			if((as != 0) && IsAround(as) && (GetTeamNum(as) == team) && (CountGuards(as, ROLE_ESCORT) < kESCORTS_PER_ASSAULT))
			{
				who = as;
				break;
			}
		}
	}
	if(who == 0)
	{
		who = m_TeamConstructor[team];
		if((who == 0) || !IsAround(who) || (GetTeamNum(who) != team))
		{
			m_TeamConstructor[team] = 0;
			who = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_RECYCLER);
		}
	}
	if(who == 0)
		return;
	m_UnitTarget[u] = who;
	Defend2(h, who, 0);
}

// Service truck: follow an assault unit that has none, else repair the
// team's gun towers and main buildings.
void AiDispatch::ServeAssault(int u)
{
	const Handle h = m_Unit[u];
	const int team = m_UnitTeam[u];
	Handle who = m_UnitTarget[u];
	if((who != 0) && IsAround(who) && (GetTeamNum(who) == team))
	{
		Follow(h, who, 0);
		return;
	}
	m_UnitTarget[u] = 0;
	for(int a = 0; a < MAX_ASSAULT; ++a)
	{
		const Handle as = m_Assault[a];
		if((as != 0) && IsAround(as) && (GetTeamNum(as) == team) && (CountGuards(as, ROLE_SERVICER) < kSERVICERS_PER_ASSAULT))
		{
			m_UnitTarget[u] = as;
			Follow(h, as, 0);
			return;
		}
	}

	Vector pos;
	GetPosition(h, pos);
	for(int t = 0; t < MAX_TOWERS; ++t)
	{
		const Handle tower = m_Towers[t];
		if((tower == 0) || !IsAround(tower) || (GetTeamNum(tower) != team) || (GetHealth(tower) >= kTOWER_REPAIR_HEALTH))
			continue;
		Vector tpos;
		GetPosition(tower, tpos);
		if(DistanceXZ(pos, tpos) < kSERVICE_RANGE)
		{
			Service(h, tower, 0);
			return;
		}
	}
	static const int slots[] = { DLL_TEAM_SLOT_RECYCLER, DLL_TEAM_SLOT_FACTORY, DLL_TEAM_SLOT_ARMORY };
	for(int b = 0; b < 3; ++b)
	{
		const Handle building = GetObjectByTeamSlot(team, slots[b]);
		if((building != 0) && (GetHealth(building) < kBASE_REPAIR_HEALTH))
		{
			Service(h, building, 0);
			return;
		}
	}
}

// APC: fight what is near, else move about near the map center now and then.
void AiDispatch::MoveApc(int u)
{
	const Handle h = m_Unit[u];
	const Handle enemy = GetNearestEnemy(h, true, false, kAPC_ENGAGE_RANGE);
	if(enemy != 0)
	{
		Attack(h, enemy, 0);
		return;
	}
	// m_UnitIdleChecks: dispatch rounds left before the next move.
	if(m_UnitIdleChecks[u] > 0)
	{
		--m_UnitIdleChecks[u];
		return;
	}
	m_UnitIdleChecks[u] = (kAPC_MIN_WAIT + RandomIndex(kAPC_MAX_WAIT - kAPC_MIN_WAIT + 1)) / kDISPATCH_SECONDS;
	const float spread = 0.25f * (GetTerrainMaxX() - GetTerrainMinX());
	const Vector center(0.5f * (GetTerrainMinX() + GetTerrainMaxX()), 0.0f, 0.5f * (GetTerrainMinZ() + GetTerrainMaxZ()));
	Goto(h, GroundNear(center, 0.0f, (spread > 50.0f) ? spread : 500.0f), 0);
}

// Leash: an idle fighter far from its base goes back to the base's edge.
void AiDispatch::Leash(int u)
{
	const Handle h = m_Unit[u];
	const Handle recy = GetObjectByTeamSlot(m_UnitTeam[u], DLL_TEAM_SLOT_RECYCLER);
	if(recy == 0)
		return;
	Vector pos, base;
	GetPosition(h, pos);
	GetPosition(recy, base);
	if(DistanceXZ(pos, base) > kLEASH_DISTANCE)
		Goto(h, GroundNear(base, 50.0f, 75.0f), 0);
}

// A hurt unit falls back to its base's edge. False when it is healthy
// enough, has no base, or is already home (it fights there).
bool AiDispatch::FallBack(int u)
{
	const Handle h = m_Unit[u];
	if(GetHealth(h) >= kFALLBACK_HEALTH)
		return false;
	const Handle recy = GetObjectByTeamSlot(m_UnitTeam[u], DLL_TEAM_SLOT_RECYCLER);
	if(recy == 0)
		return false;
	Vector pos, base;
	GetPosition(h, pos);
	GetPosition(recy, base);
	if(DistanceXZ(pos, base) < kHOME_DISTANCE)
		return false;
	Goto(h, GroundNear(base, 40.0f, 60.0f), 0);
	return true;
}

// Idle fighter: attack an enemy that is close (or fall back when hurt),
// else stay near the base.
void AiDispatch::ReactIdle(int u)
{
	const Handle h = m_Unit[u];
	const Handle enemy = GetNearestEnemy(h, true, false, kREACT_RANGE);
	if(enemy == 0)
	{
		Leash(u);
		return;
	}
	if(!FallBack(u))
		Attack(h, enemy, 0);
}

// Busy escort: one that guards a building or constructor (not an assault
// unit) attacks enemies that come close to what it guards. Only while it
// is guarding, so a trip for repair or reload is not cut short.
void AiDispatch::WatchGuarded(int u)
{
	const Handle h = m_Unit[u];
	const Handle guarded = m_UnitTarget[u];
	const int command = GetCurrentCommand(h);
	if((guarded == 0) || !IsAround(guarded) || ((command != CMD_DEFEND) && (command != CMD_FOLLOW)))
		return;
	for(int a = 0; a < MAX_ASSAULT; ++a)
		if(m_Assault[a] == guarded)
			return;
	const Handle enemy = GetNearestEnemy(guarded, true, false, kREACT_RANGE);
	if(enemy != 0)
		Attack(h, enemy, 0);
}

const char *AiDispatch::TeamName(int Team) const
{
	const int n = ((Team > 0) && (Team < MAX_TEAMS)) ? m_TeamName[Team] : 0;
	return ((n > 0) && (n <= kNUM_LEADER_NAMES)) ? kLeaderNames[n - 1] : "Computer";
}

const char *AiDispatch::LeaderName(int Team) const
{
	return (m_CommanderOn && (Team > 0) && (Team < MAX_TEAMS) && (m_TeamName[Team] > 0)) ? TeamName(Team) : NULL;
}

void AiDispatch::SetCommanderODF(int Team, const char *ODF)
{
	if((Team <= 0) || (Team >= MAX_TEAMS) || (ODF == NULL))
		return;
	strncpy_s(LeaderODF(Team), 8 * sizeof(int), ODF, _TRUNCATE);
}

void AiDispatch::SetCommanderBase(int Team, const Vector &Where)
{
	if((Team <= 0) || (Team >= MAX_TEAMS))
		return;
	m_TeamBase[3 * Team] = Where.x;
	m_TeamBase[3 * Team + 1] = Where.y;
	m_TeamBase[3 * Team + 2] = Where.z;
	m_TeamHasBase[Team] = true;
}

int AiDispatch::FindUnit(Handle h) const
{
	for(int u = 0; u < m_NumUnits; ++u)
		if(m_Unit[u] == h)
			return u;
	return -1;
}

bool AiDispatch::IsLeaderAlive(Handle h, int Team) const
{
	return (h != 0) && IsAround(h) && (GetTeamNum(h) == Team);
}

// AI Commander: every team with a commander ODF gets its commander built at
// its recycler (else its factory), with one lieutenant per human player
// beyond the first. A lost commander comes back, with lieutenants up to
// that count, kLEADER_RESPAWN_SECONDS later.
void AiDispatch::SpawnLeaders(int TPS)
{
	for(int team = 1; team < MAX_TEAMS; ++team)
	{
		const char *odf = LeaderODF(team);
		if(!m_TeamHasPlan[team] || (odf[0] == '\0'))
			continue;
		const Handle commander = m_TeamCommander[team];
		if(IsLeaderAlive(commander, team))
			continue;
		if(commander != 0)
		{
			// Lost: the replacement waits (m_TeamLeaderTurn: when it may come).
			if(m_TeamLeaderTurn[team] == 0)
			{
				m_TeamLeaderTurn[team] = m_TurnCounter + kLEADER_RESPAWN_SECONDS * TPS;
				VrvLog("Team %d: Cmd. %s is down (%s)", team, TeamName(team),
					IsAround(commander) ? "changed team" : "destroyed");
			}
			if(m_TurnCounter < m_TeamLeaderTurn[team])
				continue;
		}
		Handle home = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_RECYCLER);
		if(home == 0)
			home = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_FACTORY);
		Vector where;
		if(home != 0)
			GetPosition(home, where);
		else if(m_TeamHasBase[team])
			where = Vector(m_TeamBase[3 * team], m_TeamBase[3 * team + 1], m_TeamBase[3 * team + 2]);
		else
			continue;

		const int lieutenants = m_NumHumans - 1 - CountRole(team, ROLE_LIEUTENANT);
		for(int n = -1; n < lieutenants; ++n)
		{
			const Handle h = BuildObject(odf, team, GroundNear(where, 30.0f, 60.0f));
			if(h == 0)
				break;
			int u = FindUnit(h);
			if(u < 0)
				u = AddUnit(h, team);
			if(u < 0)
				break;
			MakeLeader(u, team, n < 0);
		}
		m_TeamLeaderTurn[team] = 0;
	}
}

// Names a unit of the team its commander or a lieutenant.
void AiDispatch::MakeLeader(int u, int Team, bool IsCommander)
{
	const Handle h = m_Unit[u];
	char label[64];
	m_UnitTarget[u] = 0;
	m_UnitIdleChecks[u] = 0;
	if(IsCommander)
	{
		m_TeamCommander[Team] = h;
		m_UnitRole[u] = ROLE_COMMANDER;
		sprintf_s(label, "Cmd. %s", TeamName(Team));
		SetObjectiveName(h, label);
		VrvLog("Team %d: %s takes the field (%s)", Team, label, LeaderODF(Team));
		return;
	}

	// A name that is neither the team's nor another lieutenant's.
	bool used[kNUM_LEADER_NAMES];
	memset(used, 0, sizeof(used));
	if(m_TeamName[Team] > 0)
		used[m_TeamName[Team] - 1] = true;
	for(int v = 0; v < m_NumUnits; ++v)
		if((v != u) && (m_UnitTeam[v] == Team) && (m_UnitRole[v] == ROLE_LIEUTENANT) && IsAround(m_Unit[v]) && (m_UnitName[v] > 0))
			used[m_UnitName[v] - 1] = true;
	int unused[kNUM_LEADER_NAMES];
	int numUnused = 0;
	for(int n = 0; n < kNUM_LEADER_NAMES; ++n)
		if(!used[n])
			unused[numUnused++] = n;
	m_UnitName[u] = (numUnused > 0) ? (1 + unused[RandomIndex(numUnused)]) : 0;
	m_UnitRole[u] = ROLE_LIEUTENANT;
	sprintf_s(label, "Lt. %s", (m_UnitName[u] > 0) ? kLeaderNames[m_UnitName[u] - 1] : TeamName(Team));
	SetObjectiveName(h, label);
	VrvLog("Team %d: %s joins", Team, label);
}

// Commander: attack an enemy within reach unless already attacking (a
// taunt when it goes for a player); idle, roam the pools.
void AiDispatch::Commander(int u)
{
	const Handle h = m_Unit[u];
	const int team = m_UnitTeam[u];
	const int command = GetCurrentCommand(h);
	if((command == CMD_GET_REPAIR) || (command == CMD_GET_RELOAD))
		return; // on the way to service; it fights again afterwards
	if(command != CMD_ATTACK)
	{
		const Handle enemy = GetNearestEnemy(h, true, false, kREACT_RANGE);
		if(enemy != 0)
		{
			if((m_Taunt != NULL) && IsPlayer(enemy))
				m_Taunt(TeamName(team));
			Attack(h, enemy, 0);
			return;
		}
	}
	if(!IsIdle(h))
		return;
	Vector where;
	if(PoolToRoam(team, where))
		Goto(h, where, 0);
}

// Lieutenant, when idle: attack an enemy within reach (fall back when
// hurt), defend the commander now and then, else roam the pools.
void AiDispatch::Lieutenant(int u)
{
	const Handle h = m_Unit[u];
	if(!IsIdle(h))
		return;
	const int team = m_UnitTeam[u];
	const Handle enemy = GetNearestEnemy(h, true, false, kREACT_RANGE);
	if(enemy != 0)
	{
		if(!FallBack(u))
			Attack(h, enemy, 0);
		return;
	}
	const Handle commander = m_TeamCommander[team];
	if((commander != 0) && IsAround(commander) && (GetTeamNum(commander) == team) &&
		(GetRandomFloat(1.0f) < kLT_DEFEND_CHANCE))
	{
		Defend2(h, commander, 0);
		return;
	}
	Vector where;
	if(PoolToRoam(team, where))
		Goto(h, where, 0);
}

// The pools (indices into m_Pools) not held by an enemy base of Team.
int AiDispatch::SafePools(int Team, int *Pools) const
{
	const int team = Team;
	int numPools = 0;
	for(int p = 0; p < MAX_POOLS; ++p)
	{
		if((m_Pools[p] == 0) || !IsAround(m_Pools[p]))
			continue;
		Vector ppos;
		GetPosition(m_Pools[p], ppos);
		bool enemyBase = false;
		for(int t = 1; (t < MAX_TEAMS) && !enemyBase; ++t)
		{
			if((t == team) || IsTeamAllied(team, t))
				continue;
			const Handle recy = GetObjectByTeamSlot(t, DLL_TEAM_SLOT_RECYCLER);
			if(recy == 0)
				continue;
			Vector rpos;
			GetPosition(recy, rpos);
			enemyBase = (DistanceXZ(ppos, rpos) < kENEMY_POOL_DISTANCE);
		}
		if(!enemyBase)
			Pools[numPools++] = p;
	}
	return numPools;
}

// A pool for a leader to roam to: a random one away from enemy bases.
bool AiDispatch::PoolToRoam(int Team, Vector &Where)
{
	int pools[MAX_POOLS];
	const int numPools = SafePools(Team, pools);
	if(numPools == 0)
		return false;
	GetPosition(m_Pools[pools[RandomIndex(numPools)]], Where);
	Where = GroundNear(Where, 30.0f, 50.0f);
	return true;
}

// A pool for an idle turret to guard: the closest, a random or the farthest
// of the pools not held by an enemy base.
bool AiDispatch::PoolForTurret(int u, Vector &Where)
{
	const Handle h = m_Unit[u];
	Vector pos;
	GetPosition(h, pos);

	int pools[MAX_POOLS];
	const int numPools = SafePools(m_UnitTeam[u], pools);
	if(numPools == 0)
		return false;

	int pick = 0;
	const int method = RandomIndex(3); // closest, random, farthest
	if(method == 1)
		pick = pools[RandomIndex(numPools)];
	else
	{
		float best = (method == 0) ? 1.0e30f : -1.0f;
		for(int i = 0; i < numPools; ++i)
		{
			Vector ppos;
			GetPosition(m_Pools[pools[i]], ppos);
			const float d = DistanceXZ(pos, ppos);
			if(((method == 0) && (d < best)) || ((method == 2) && (d > best)))
			{
				best = d;
				pick = pools[i];
			}
		}
	}
	GetPosition(m_Pools[pick], Where);
	Where = GroundNear(Where, 15.0f, 35.0f);
	return true;
}

// ReplaceOnDeath: a destroyed object (no health left; a recycled,
// deployed or upgraded one keeps its health) leaves its replacement.
void AiDispatch::DeleteObject(Handle h)
{
	// Replaced already, before it exploded.
	for(int r = 0; r < m_NumReplaceable; ++r)
	{
		if(m_Replaceable[r] != h)
			continue;
		const bool done = (m_ReplaceableDone[r] != 0);
		m_Replaceable[r] = 0;
		m_ReplaceableDone[r] = 0;
		if(done)
			return;
		break;
	}

	if(GetHealth(h) > 0.0f)
		return;
	QueueReplacement(h, false);
}

// ReplaceExplode = false objects: replaced on the turn they are destroyed,
// and taken away before their explosion and scrap.
void AiDispatch::CheckReplaceable(void)
{
	for(int r = 0; r < m_NumReplaceable; ++r)
	{
		const Handle h = m_Replaceable[r];
		if((h == 0) || m_ReplaceableDone[r] || !IsAround(h) || IsAlive2(h))
			continue;
		if(QueueReplacement(h, true))
		{
			m_ReplaceableDone[r] = 1;
			RemoveObject(h);
		}
	}
	while((m_NumReplaceable > 0) && (m_Replaceable[m_NumReplaceable - 1] == 0))
		--m_NumReplaceable;
}

// Queues the ReplaceOnDeath object of h. BeforeExplosion: built this turn.
bool AiDispatch::QueueReplacement(Handle h, bool BeforeExplosion)
{
	if(m_NumReplace >= MAX_REPLACE)
		return false;

	char odf[64];
	if(!GetObjInfo(h, Get_CFG, odf))
		return false;
	char file[96];
	sprintf_s(file, "%s.odf", odf);
	if(!OpenODF(file))
		return false;
	char replace[64];
	int team = -1;
	float height = 0.0f;
	replace[0] = '\0';
	GetODFString(file, "GameObjectClass", "ReplaceOnDeath", sizeof(replace), replace, "");
	GetODFInt(file, "GameObjectClass", "ReplaceTeam", &team, -1);
	GetODFFloat(file, "GameObjectClass", "ReplaceHeight", &height, 0.0f);
	CloseODF(file);
	if((replace[0] == '\0') || (strlen(replace) >= 32) || !DoesODFExist(replace))
		return false;

	Vector pos;
	GetPosition(h, pos);
	const int r = m_NumReplace++;
	strcpy_s(reinterpret_cast<char *>(&m_ReplaceODFInts[8 * r]), 32, replace);
	m_ReplaceTeam[r] = ((team >= 0) && (team < MAX_TEAMS)) ? team : GetTeamNum(h);
	m_ReplacePos[3 * r + 0] = pos.x;
	m_ReplacePos[3 * r + 1] = pos.y + height;
	m_ReplacePos[3 * r + 2] = pos.z;
	if(BeforeExplosion)
		BuildReplacements();
	return true;
}

void AiDispatch::BuildReplacements(void)
{
	for(int r = 0; r < m_NumReplace; ++r)
	{
		const Vector pos(m_ReplacePos[3 * r + 0], m_ReplacePos[3 * r + 1], m_ReplacePos[3 * r + 2]);
		BuildObject(reinterpret_cast<const char *>(&m_ReplaceODFInts[8 * r]), m_ReplaceTeam[r], pos);
	}
	m_NumReplace = 0;
}

void AiDispatch::RemoveLooseScrap(void)
{
	int removed = 0;
	for(int s = 0; s < m_NumScrap; ++s)
	{
		if(IsAround(m_Scrap[s]))
		{
			RemoveObject(m_Scrap[s]);
			++removed;
		}
		m_Scrap[s] = 0;
	}
	m_NumScrap = 0;
	VrvLog("Removed %d piece(s) of starting scrap", removed);
}

Handle AiDispatch::RandomScrap(void)
{
	// Forget scrap that was picked up.
	int kept = 0;
	for(int s = 0; s < m_NumScrap; ++s)
		if(IsAround(m_Scrap[s]))
			m_Scrap[kept++] = m_Scrap[s];
	for(int s = kept; s < m_NumScrap; ++s)
		m_Scrap[s] = 0;
	m_NumScrap = kept;
	return (m_NumScrap > 0) ? m_Scrap[RandomIndex(m_NumScrap)] : 0;
}

// Hunt: a random piece of scrap, or the nearest enemy when there is none.
void AiDispatch::Hunt(int u)
{
	const Handle h = m_Unit[u];
	const Handle scrap = RandomScrap();
	if(scrap != 0)
	{
		Goto(h, scrap, 1);
		return;
	}
	const Handle enemy = GetNearestEnemy(h, true, false, 5000.0f);
	if(enemy != 0)
		Attack(h, enemy, 1);
}

// BZ1-style idle turret: defend the base, go to a scrap field, or move up
// near an enemy base.
void AiDispatch::MoveTurret(int u)
{
	const Handle h = m_Unit[u];
	const int team = m_UnitTeam[u];
	Vector where;

	// Guarding a pool first (Stock Expansion), then the old three.
	if((RandomIndex(5) < 2) && PoolForTurret(u, where))
	{
		Goto(h, where, 0);
		return;
	}
	switch(RandomIndex(3))
	{
	case 0:
	{
		const Handle recy = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_RECYCLER);
		if(recy == 0)
			return;
		GetPosition(recy, where);
		Goto(h, GroundNear(where, 40.0f, 100.0f), 0);
		return;
	}
	case 1:
	{
		const Handle scrap = RandomScrap();
		if(scrap == 0)
			return;
		GetPosition(scrap, where);
		Goto(h, GroundNear(where, 10.0f, 40.0f), 0);
		return;
	}
	default:
	{
		int enemies[MAX_TEAMS];
		int numEnemies = 0;
		for(int t = 1; t < MAX_TEAMS; ++t)
			if((t != team) && !IsTeamAllied(team, t) && (GetObjectByTeamSlot(t, DLL_TEAM_SLOT_RECYCLER) != 0))
				enemies[numEnemies++] = t;
		if(numEnemies == 0)
			return;
		GetPosition(GetObjectByTeamSlot(enemies[RandomIndex(numEnemies)], DLL_TEAM_SLOT_RECYCLER), where);
		Goto(h, GroundNear(where, 150.0f, 250.0f), 0);
		return;
	}
	}
}

void AiDispatch::CheckService(int u)
{
	const Handle h = m_Unit[u];
	if(GetRandomFloat(1.0f) >= m_UnitServiceChance[u])
		return;
	const int command = GetCurrentCommand(h);
	if((command == CMD_GET_REPAIR) || (command == CMD_GET_RELOAD) || (command == CMD_SERVICE))
		return;

	if((m_UnitFlags[u] & UNIT_CAN_REPAIR) && (GetHealth(h) < m_UnitRepairRatio[u]))
		SetCommand(h, CMD_GET_REPAIR, 1);
	else if((m_UnitFlags[u] & UNIT_CAN_RELOAD) && (GetAmmo(h) <= kOUT_OF_AMMO))
		SetCommand(h, CMD_GET_RELOAD, 1);
}


// --------------------------------------------------------------------------
// Per turn

// VSR's base panel (vsrbasesetup.cfg, bzgame_base.cfg) shows the hull of
// the local side's base buildings from script.dll.base1hull..base9hull
// (0..1): 1 recycler, 2 factory, 3 armory, 4 comm tower. VSR's panel
// config creates the variables. Interface variables only, so this never
// touches lockstep game state.
static void UpdateBaseHulls(void)
{
	char name[64];
	int team = GetLocalPlayerTeamNumber();
	if(IsTeamplayOn() && (team > 0))
		team = GetCommanderTeam(team);
	static const int slots[] = { DLL_TEAM_SLOT_RECYCLER, DLL_TEAM_SLOT_FACTORY, DLL_TEAM_SLOT_ARMORY, DLL_TEAM_SLOT_COMMTOWER };
	for(int b = 0; b < 4; ++b)
	{
		const Handle h = ((team > 0) && (team < MAX_TEAMS)) ? GetObjectByTeamSlot(team, slots[b]) : 0;
		sprintf_s(name, "script.dll.base%dhull", b + 1);
		IFace_SetFloat(name, (h != 0) ? GetHealth(h) : 0.0f);
	}
}

void AiDispatch::Execute(int TPS)
{
	++m_TurnCounter;

	if((TPS > 0) && ((m_TurnCounter % ((TPS + 1) / 2)) == 0))
		UpdateBaseHulls();

	BuildReplacements();
	CheckReplaceable();

	// Orders for units added last turn.
	for(int u = 0; u < m_NumUnits; ++u)
	{
		if((m_UnitIdleChecks[u] >= 0) || !IsAround(m_Unit[u]))
			continue;
		m_UnitIdleChecks[u] = 0;
		OrderUnit(u);
	}

	if((TPS > 0) && ((m_TurnCounter % (kLEADER_SECONDS * TPS)) == 0))
	{
		if(m_CommanderOn)
			SpawnLeaders(TPS);
		for(int u = 0; u < m_NumUnits; ++u)
		{
			if(!IsAround(m_Unit[u]) || (GetTeamNum(m_Unit[u]) != m_UnitTeam[u]))
				continue;
			if(m_UnitRole[u] == ROLE_COMMANDER)
				Commander(u);
			else if(m_UnitRole[u] == ROLE_LIEUTENANT)
				Lieutenant(u);
		}
	}

	if((TPS <= 0) || ((m_TurnCounter % (kDISPATCH_SECONDS * TPS)) != 0))
		return;

	for(int u = 0; u < m_NumUnits; ++u)
	{
		Handle h = m_Unit[u];
		if((h == 0) || !IsAround(h) || (GetTeamNum(h) != m_UnitTeam[u]))
		{
			m_Unit[u] = 0;
			m_UnitRole[u] = ROLE_NONE;
			continue;
		}

		if(m_TeamUnitsService[m_UnitTeam[u]])
			CheckService(u);

		const bool idle = IsIdle(h);
		switch(m_UnitRole[u])
		{
		case ROLE_HUNT:
		case ROLE_PATROL:
		case ROLE_MINELAYER:
			if(idle)
				OrderUnit(u);
			break;
		case ROLE_ESCORT:
			if(idle || (GetHealth(h) < kESCORT_REPAIR_HEALTH))
				OrderUnit(u);
			else
				WatchGuarded(u);
			break;
		case ROLE_SERVICER:
			if(idle)
				ServeAssault(u);
			break;
		case ROLE_APC:
			if(idle)
				MoveApc(u);
			break;
		case ROLE_NONE:
			if(idle)
				ReactIdle(u);
			break;
		case ROLE_TURRET:
			m_UnitIdleChecks[u] = idle ? (m_UnitIdleChecks[u] + 1) : 0;
			if(m_UnitIdleChecks[u] >= kTURRET_IDLE_CHECKS)
			{
				m_UnitIdleChecks[u] = 0;
				MoveTurret(u);
			}
			break;
		default:
			break;
		}
	}

	// Drop finished slots from the end of the list.
	while((m_NumUnits > 0) && (m_Unit[m_NumUnits - 1] == 0))
		--m_NumUnits;
}


// --------------------------------------------------------------------------
// Load / save

bool AiDispatch::Save(bool missionSave)
{
	if(missionSave)
		return true;
	bool ret = true;
	ret = ret && Write(&b_first + 1, (int)(&b_last - &b_first - 1));
	ret = ret && Write(&f_first + 1, (int)(&f_last - &f_first - 1));
	ret = ret && Write(&h_first + 1, (int)(&h_last - &h_first - 1));
	ret = ret && Write(&i_first + 1, (int)(&i_last - &i_first - 1));
	return ret;
}

bool AiDispatch::Load(bool missionSave)
{
	if(missionSave)
		return true;
	bool ret = true;
	ret = ret && Read(&b_first + 1, (int)(&b_last - &b_first - 1));
	ret = ret && Read(&f_first + 1, (int)(&f_last - &f_first - 1));
	ret = ret && Read(&h_first + 1, (int)(&h_last - &h_first - 1));
	ret = ret && Read(&i_first + 1, (int)(&i_last - &i_first - 1));
	return ret;
}

bool AiDispatch::PostLoad(bool missionSave)
{
	if(missionSave)
		return true;
	ConvertHandles(&h_first + 1, (int)(&h_last - &h_first - 1));
	return true;
}
