#include "AiDispatch.h"
#include "MapUtils.h"
#include "MinePath.h"
#include "UnitDefense.h"
#include "VrvLog.h"
#include "NativeHover.h"
#include "TerrainEscape.h"
#include "ArcNoMorph.h"
#include "WorldObjectIndex.h"
#include "ObjectScan.h"

#include <AiCmds.h>

#include <stdio.h>
#include <string.h>
#include <math.h>
#include <vector>
#include <set>
#include <map>
#include <string>

// [Start] Difficulty 1..4 picks the "<Level>WeaponSlot<n>" sections.
static const char *kLevelNames[] = { "", "Easy", "Medium", "Hard", "Extreme" };
static const int kMAX_LEVEL = 4;
static const int kMAX_HARDPOINTS = 5;
static const int kMAX_CHOICES = 16;

// Service, hunting and idle turrets are looked at this often.
static const int kDISPATCH_SECONDS = 10;
// Hunters look around every second: an enemy this close is attacked on the
// way, and one this much closer than the enemy being attacked takes over.
static const float kHUNT_SCAN_RANGE = 250.0f;
static const float kHUNT_SWITCH_SHARE = 0.6f;
// A hunter's scrap stop: flat ground this far from the piece of scrap
// (T-1104; SafeGroundNear falls back to the scrap's own spot).
static const float kHUNT_SCRAP_MIN = 25.0f;
static const float kHUNT_SCRAP_MAX = 45.0f;
// An idle turret moves after this many idle checks in a row.
static const int kTURRET_IDLE_CHECKS = 3;
// A turret fires only deployed, so one on the move is easy prey. Hit on its
// way, or with an enemy this close, it stops at once: it attacks a foe within
// its gun reach, else it stands and deploys. The fight ends when the foe is
// gone or out of reach, or after the longest fight, kTURRET_QUIET_SECONDS
// after the last hit; then it drives on to the place it was going to.
static const float kTURRET_STOP_RANGE = 150.0f;
static const float kTURRET_GUN_REACH = 190.0f;
static const float kTURRET_LEAVE_RANGE = 240.0f;
static const int kTURRET_QUIET_SECONDS = 12;
static const int kTURRET_FIGHT_MAX_SECONDS = 60;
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
// An idle APC circles above the spot where it stopped, the way gulls wheel
// over one point: the engine's APC process holds it in the air but never
// moves it, so the mission DLL adds the horizontal motion itself. APCs that
// stop at the same point share it as the centre of concentric circles, one
// ring each, so a group keeps wheeling over the very point it was sent to;
// a short-range repulsion handles the moments a craft changes rings.
static const float kAPC_ORBIT_RADIUS = 32.0f;      // metres, innermost ring
static const float kAPC_ORBIT_RADIUS_STEP = 18.0f; // per ring, wider than a collision
static const int kAPC_ORBIT_RINGS = 5;             // rings around one point
static const float kAPC_FLOCK_JOIN = 45.0f;        // stopping this close joins that point
static const float kAPC_ORBIT_SPEED = 12.0f;       // metres per second
static const float kAPC_ORBIT_MAX_SPEED = 18.0f;   // with separation push
static const float kAPC_ORBIT_STEER = 0.6f;        // radial correction gain
static const float kAPC_COLLISION = 14.0f;         // craft collisionRadius 7 each
static const float kAPC_SEPARATION = 24.0f;        // metres, transient clearing
static const float kAPC_SEPARATION_GAIN = 1.2f;
// The orbit velocity is set directly, so the craft would slide sideways or
// backwards round its circle. Its yaw is turned with the flight instead:
// the circle's own turn rate plus a correction towards the direction of
// travel, through native angular velocity (pitch and roll stay native).
static const float kAPC_YAW_GAIN = 1.5f;          // per radian of heading error
static const float kAPC_YAW_MAX = 1.2f;           // radians per second
// The rings of one point are also stacked in height: ring 0 flies the
// native altitude, each ring further out this much above it, so circling
// craft are apart vertically as well as across.
static const float kAPC_RING_LIFT = 12.0f;        // metres per ring
static const float kAPC_LIFT_GAIN = 0.5f;          // per metre of height error
static const float kAPC_LIFT_MAX = 3.0f;           // metres per second
// A Go To is flown natively until the craft is this close to the ordered
// point; the mission DLL then stops it there, before the engine starts its
// landing, and the orbit takes the ordered point as its anchor. The margin
// covers a whole turn at the craft's top speed.
static const float kAPC_HOLD_STOP = 60.0f;
// An air assault: every APC on one target takes its own side of it (the
// first its own approach side, each next one the middle of the widest free
// gap), flies round on an outer ring to that side and only then turns in to
// land on its station, so the soldiers come down all around the target
// instead of the craft streaming at one point.
static const float kAPC_DROP_RADIUS = 55.0f;
static const float kAPC_DROP_ARRIVE = 12.0f;
static const float kAPC_FLANK_RADIUS = 140.0f;   // the outer ring of the approach
static const float kAPC_FLANK_STEP = 1.1f;       // radians of that ring per leg
static const float kAPC_FLANK_ARRIVE = 45.0f;    // next leg before the Go To can end
static const float kAPC_FLANK_FINAL = 0.35f;     // radians off its side: turn in
static const float kAPC_STATION_MOVED = 15.0f;   // a moving target re-aims the drop
static const float kAPC_GROUND_SECONDS = 20.0f;  // down with soldiers still aboard: take off
// The longest stay while its soldiers fight is the player's choice:
// ApcWaitSeconds(), Esc > VRV Heal All.
static const float kAPC_DROP_CLEAR = 120.0f;     // enemies this close keep the soldiers out
static const float kAPC_BOARD_SECONDS = 25.0f;   // soldiers called back: longest wait for them
static const float kAPC_STATION_RISE = 12.0f;    // station ground this close in height to the target's
// Air Raid (Hunt on a human team's APCs): the selected craft split into
// squads of two or three, and each squad takes a target of its own, so the
// raid falls on many buildings at once instead of twenty craft on one. Seen
// buildings come first (extractors at half their distance), then heavy or
// slow units, then any unit, then buildings out of sight. A target that
// kAPC_RAID_MAX_SQUADS squads already raid drops behind every other choice,
// and among those each squad on it costs kAPC_RAID_CLAIM more.
static const float kAPC_RAID_TIER = 100000.0f;
static const float kAPC_RAID_CLAIM = 20000.0f;
static const int kAPC_RAID_MAX_SQUADS = 1;
static const float kAPC_RAID_EXTRACTOR = 0.5f;
// A raider back from refilling its soldiers rejoins with this much aboard.
static const float kAPC_RAID_REARM = 0.99f;
// Targets this close to the playable edge, or past it, are never raided.
static const float kAPC_RAID_EDGE = 40.0f;
// Anchors are placed so the two orbit circles keep this gap between their
// rims: the circles never cross, so two APCs on their own circles never
// meet even when both are in the air.
static const float kAPC_CIRCLE_GAP = 16.0f;
// A pool this close to an enemy recycler is the enemy's; turrets keep off.
static const float kENEMY_POOL_DISTANCE = 400.0f;
// Idle fighters, guarding escorts, the commander and lieutenants react to
// enemies this close; under kFALLBACK_HEALTH they fall back to the base
// edge instead, unless they are already within kHOME_DISTANCE of it.
static const float kREACT_RANGE = 200.0f;
static const float kFALLBACK_HEALTH = 0.38f;
static const float kHOME_DISTANCE = 75.0f;
// The commander and lieutenants are looked at this often.
static const int kLEADER_SECONDS = 2;
// A computer craft under a moving order that has made no kUNSTICK_DISTANCE of
// progress for this long on ground too steep to drive is stuck (Unstick).
static const int kUNSTICK_SECONDS = 8;
static const float kUNSTICK_DISTANCE = 15.0f;
// A craft under Attack or Hunt that has stood that long on flat ground, slower
// than kSTALL_SPEED, with its target beyond kSTALL_REACH, takes a visible enemy
// within kREACT_RANGE; after kSTALL_RESTART_SECONDS its Attack is given again.
// The plan's own start takes 7.5-10.5 s (Scion game 10.11.2026), so the
// restart does not cut a group that is still forming up.
static const float kSTALL_SPEED = 2.0f;
// A craft stood that long and turning faster than this (rad/s, ~57 deg/s) is
// logged as turning in place (T-741).
static const float kSPIN_OMEGA = 1.0f;
static const float kSTALL_REACH = 160.0f;
static const int kSTALL_RESTART_SECONDS = 15;
// A craft waiting on a who-0 service order within this of its team's service
// bay is being served there; elsewhere it is let go (T-846).
static const float kSERVICE_BAY_REACH = 60.0f;
// A lost commander is replaced (with its lieutenants) after this long.
static const int kLEADER_RESPAWN_SECONDS = 120;
// Units built in these first turns, before their team has a plan (the
// computers' starting forces), join the dispatcher when the plan is set.
static const int kWAIT_TURNS = 300;
// An idle lieutenant defends the commander with this chance, else roams.
static const float kLT_DEFEND_CHANCE = 0.25f;

// The dispatcher's own attack picks are ranked, never nearest-any: combat
// units first, then service craft, then buildings, with pilots last (the
// engine's combat-target hook keeps pilots for when nothing else is in reach).
static Handle PriorityEnemy(Handle h, float Range)
{
	Vector pos(0, 0, 0);
	GetPosition(h, pos);
	return PriorityEnemyNear(GetTeamNum(h), pos, Range, h);
}

// Computer team and lieutenant names (AI_Unit's CPUNames).
static const char *kLeaderNames[] =
{
	"Panoramis",
	"Sesilion",
	"Lernanto",
	"Korpethi",
	"Galgueiro",
	"Mirabellchen",
	"Berserker Becker",
	"Earania",
	"Anuma",
	"Tildusk",
	"Xonerax",
	"Thyreos",
	"Kilburn",
	"Fra Villen",
	"Panflam",
	"Xenodron",
	"Jamy",
	"Ryko",
	"Shoroune",
	"Zigmo",
	"Ozmeli",
	"Legonaft",
	"Joss",
	"Kineza",
	"Scaletta",
	"Vintem/Vontam",
	"Wonderwall",
	"Etennaya",
	"Garinit",
	"Naeron",
	"Rohrostahl",
	"Leitnessen",
	"Falazur",
	"Newroth",
	"Thanture",
	"Loth Vorus",
	"Blacien",
	"Slaw",
	"Niriun",
	"Alvelon",
	"Lyfasuna",
	"Ulfbert",
	"Zenova",
	"Elinalissa",
	"Unabinesco",
	"Chaumet",
	"Lagres",
	"Ludicross",
	"Tenchev",
	"Abcarion",
	"Etlina",
	"Rayha",
	"Melyssea",
	"Koipador",
	"Alta",
	"Neophyte",
	"Taenar",
	"Bersebius",
	"Juanki",
	"Halios",
	"Asarid",
	"Eslok",
	"Sarma",
	"Nerves",
	"Jarman",
	"Esparda",
	"Elderon",
	"Merylwayn",
	"Zhee",
	"Morgoth",
	"Herrgran",
	"Irusou",
	"Zavion",
	"Madalax",
	"Kapac",
	"Ildissdra",
	"Silentron",
	"Nefinime",
	"Gitzen",
	"Luno",
	"Baekheo",
	"Kensuka",
	"Garrota",
	"Kleinstat",
	"Brennows",
	"Jacknub",
	"Myrani",
	"Laerula",
	"Hargneux",
	"Neisior",
	"Toji/Tojiu",
	"Malfred",
	"Nisseki",
	"Rimuru",
	"Elizyum",
	"Jubeka",
	"Nicolox",
	"Endast",
	"Aorar",
	"Daemin",
	"Handelana",
	"Valegan",
	"Ximya",
	"Muramanu",
	"Rekioz",
	"Fulbi",
	"Gabyzer",
	"Myleven",
	"Eostres",
	"Alerasim",
	"Creokelshy",
	"Siamimi",
	"Larkky",
	"Jubel",
	"Jiggyny",
	"Marsupilami",
	"Pervymelissa",
	"Zilonas Hourfart",
	"Zilentio Clockberg",
	"Mirotshnik",
	"Bellido",
	"Kaybd",
	"Sallweth",
	"Fettlana",
	"Rushward",
	"Amrithis",
	"Gattox",
	"Badeanstalt",
	"Urias",
	"Rocomat",
	"Zizzo",
	"Letrix",
	"Ryborg",
	"Jhep",
	"Troundroth",
	"Tapou",
	"Janis",
	"Lord Ladivan",
	"Polisson",
	"Seaweed",
	"Kyspy",
	"Byfler",
	"Nelwyrr",
	"Zaraki Rekshaishi",
	"Thymwell",
	"Schmichler",
	"Taphel",
	"Byaak",
	"Luun",
	"Elisleigh",
	"Parteas",
	"Sengo Muramasa",
	"Zetzitoune",
	"Keythos",
	"Ghechik",
	"Mumargi",
	"Sploshua",
	"Didomon",
	"Namaya",
	"Xientist",
	"Nubenegra",
	"Oryanui",
	"Jasilo Cocodrilo",
	"Lendesmain",
	"Kase",
	"Sanctus",
	"Asaewin",
	"Blooka",
	"Shuviya",
	"Ensiarix",
	"Luitel",
	"Kirlua",
	"Nezumi",
	"Nordlund",
	"Swacripant",
	"Vaerisvictus",
	"Tarsios",
	"Fatalis",
	"Gezzman",
	"Misumo",
	"Swys",
	"Tribanas",
	"Katari",
	"Shaymin",
	"Lukira T",
	"Vossitu",
	"Alsein",
	"Arsilol",
	"Catamite",
	"Kussock",
	"Korchi",
	"Kadine",
	"Nosai",
	"Whairen",
	"Zenrax",
	"Giuseppe",
	"Bantra",
	"Jotaro",
	"Lael Raffles",
	"Xypyxe",
	"Scherzo",
	"Jhined",
	"Magnalulf",
	"Kairi",
	"Pepitoz",
	"Tanou",
	"Akumetsu",
	"Fhiser",
	"Nyxeth",
	"Baltzersen",
	"Cercidia",
	"Valjussi",
	"Beleborian",
	"Hewyn",
	"Toupak",
	"Ucheat",
	"Broxidur",
	"Shmutz",
	"Chiyokoo",
	"Jiputski",
	"Candarush",
	"Broski",
	"Balenchy",
	"Victrix",
	"Tino",
	"Zinyxx",
	"Thoilan",
	"Fodien",
	"Gitzen",
	"Nyvan",
	"Dantoraz",
	"Niixtys",
	"Gragussy",
	"Qyowir",
	"Qwir",
	"Chef Retsukaio",
	"Xtian",
	"Arylesis",
	"Trenogron",
	"Nephrin",
	"Dardasova",
	"Kazzuola",
	"Recaylin",
	"Krachas",
	"Yukirin",
	"Avakuro",
	"Louisky",
	"Trabogo",
	"Franzen",
	"Wensien",
	"Lappadam",
	"Kelmi",
	"Solur",
	"Santero",
	"Nito",
	"Hembryz",
	"Encysth",
	"Arathis",
	"Tintia",
	"Bisumir",
	"Splender",
	"Mathhy",
	"Hieon",
	"Tigentil",
	"Swengo",
	"Limeracy",
	"Lamsen",
	"Anna Leindringen",
	"Qyomi",
	"Lawilyet",
	"Jiad",
	"Johan Liebert",
	"Branabus",
	"Zaretu",
	"Sinzey",
	"Ginnorum",
	"Ciaravon",
	"Gittig",
	"Nejha",
	"Lisaura",
	"Wohli",
	"Cecel",
	"Xesrim",
	"Nekorum",
	"Ruzova",
	"Ilex",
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

AiDispatch::~AiDispatch(void)
{
	vrv::hover::ForgetPrediction(this);
}

void AiDispatch::Init(void)
{
	vrv::hover::ForgetPrediction(this);
	for(auto& plan:m_OrbitSource) plan={};
	for(auto& world:m_OrbitPrediction) for(auto& plan:world) plan={};
	m_OrbitLastTurn[0]=m_OrbitLastTurn[1]=-1;
	memset(&b_first, 0, (&b_last - &b_first) * sizeof(bool));
	memset(m_TeamEnhanceWeapons,0,sizeof(m_TeamEnhanceWeapons));
	m_EnhanceWeaponsOption = false;
	memset(&f_first, 0, (&f_last - &f_first) * sizeof(float));
	memset(&h_first, 0, (&h_last - &h_first) * sizeof(Handle));
	memset(&i_first, 0, (&i_last - &i_first) * sizeof(int));
	// APC state lives outside the saved ranges (SaveApcs writes it). Every
	// field is cleared: SaveApcs writes all MAX_UNITS slots, and stale memory
	// in an unused slot once made a save unreadable ("Damaged save file").
	memset(m_ApcAnchor, 0, sizeof(m_ApcAnchor));
	memset(m_ApcPhase, 0, sizeof(m_ApcPhase));
	memset(m_ApcRadius, 0, sizeof(m_ApcRadius));
	memset(m_ApcStation, 0, sizeof(m_ApcStation));
	memset(m_ApcBearing, 0, sizeof(m_ApcBearing));
	memset(m_ApcWaypoint, 0, sizeof(m_ApcWaypoint));
	memset(m_ApcSeen, 0, sizeof(m_ApcSeen));
	memset(m_ApcMode, 0, sizeof(m_ApcMode));
	memset(m_ApcTarget, 0, sizeof(m_ApcTarget));
	memset(m_ApcDropped, 0, sizeof(m_ApcDropped));
	memset(m_ApcRing, 0, sizeof(m_ApcRing));
	memset(m_ApcRaid, 0, sizeof(m_ApcRaid));
	memset(m_ApcSquad, 0, sizeof(m_ApcSquad));
	m_ApcWaitSeconds = APC_WAIT_DEFAULT;
	memset(m_LeaderHandle, 0, sizeof(m_LeaderHandle));
	memset(m_LeaderAnchor, 0, sizeof(m_LeaderAnchor));
	memset(m_LeaderAnchorTurn, 0, sizeof(m_LeaderAnchorTurn));
	memset(m_TurretGoal, 0, sizeof(m_TurretGoal));
	memset(m_TurretGoalSet, 0, sizeof(m_TurretGoalSet));
	memset(m_TurretFight, 0, sizeof(m_TurretFight));
	memset(m_MorphTarget, 0, sizeof(m_MorphTarget));
	memset(m_TurretShot, 0, sizeof(m_TurretShot));
	memset(m_TurretFightTurn, 0, sizeof(m_TurretFightTurn));
}

// T-739: random starting weapon upgrades when the plan asks for them or the
// player switched them on before the game; otherwise the computer starts with
// the same stock weapons as the player.
void AiDispatch::ApplyWeaponPolicy(int Team, bool PlanKey)
{
	if((Team <= 0) || (Team >= MAX_TEAMS))
		return;
	m_TeamEnhanceWeapons[Team] = PlanKey || m_EnhanceWeaponsOption;
}

void AiDispatch::SetApcWaitSeconds(int Seconds)
{
	if((Seconds < APC_WAIT_MIN) || (Seconds > APC_WAIT_MAX) || (Seconds == m_ApcWaitSeconds))
		return;
	m_ApcWaitSeconds = Seconds;
	VrvLog("APC: wait on the ground after a drop up to %d s", Seconds);
}

void AiDispatch::SetTeamPlan(int Team, const char *AIPFile)
{
	if((Team <= 0) || (Team >= MAX_TEAMS) || (AIPFile == NULL) || !OpenODF(AIPFile))
		return;

	int difficulty = 0;
	bool unitsService = false;
	bool enhanceWeapons = false;
	int maxPatrol = 0;
	int maxHunt = 0;
	GetODFInt(AIPFile, "Start", "Difficulty", &difficulty, 0);
	// A plan that says nothing about it gets the service: a computer's hurt
	// or empty craft goes for repair/reload instead of into the next fight.
	GetODFBool(AIPFile, "Start", "UnitsService", &unitsService, true);
	// T-739: the old random starting weapon upgrades are opt-in. AIPs that
	// do not ask for them (all VRV AIPs) give the computer the stock unit
	// and let it earn its upgrades in play, unless the player turned on
	// "Enhance AI weapons" before the game (ApplyWeaponPolicy).
	GetODFBool(AIPFile, "Start", "EnhanceAIWeapons", &enhanceWeapons, false);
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
	ApplyWeaponPolicy(Team, enhanceWeapons);
	m_TeamMaxPatrol[Team] = maxPatrol;
	m_TeamMaxHunt[Team] = maxHunt;
	VrvLog("Team %d plan %s: difficulty %d, units service %s, enhance AI weapons %s, max patrol %d, max hunt %d", Team, AIPFile,
		m_TeamDifficulty[Team], unitsService ? "on" : "off",
		m_TeamEnhanceWeapons[Team] ? (enhanceWeapons ? "on (plan)" : "on (player's switch)") : "off", maxPatrol, maxHunt);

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

// "<odf>_config", else "<classLabel>_config" / "<baseName>_config" through
// ODF inheritance (e.g. fvcmdr_vsr -> fvscout_vsr -> fvscout -> fvscout_config).
bool AiDispatch::FindConfig(const char *ODFName, char *Config, size_t ConfigSize) const
{
	if((ODFName == NULL) || (ODFName[0] == '\0'))
		return false;

	char current[64];
	strcpy_s(current, ODFName);
	CleanODFName(current);
	if(current[0] == '\0')
		return false;

	for(int depth = 0; depth < 8; ++depth)
	{
		sprintf_s(Config, ConfigSize, "%s_config", current);
		if(DoesODFExist(Config))
			return true;

		char file[96];
		sprintf_s(file, "%s.odf", current);
		if(!OpenODF(file))
			return false;
		char label[64] = "";
		char base[64] = "";
		GetODFString(file, "GameObjectClass", "classLabel", sizeof(label), label, "");
		GetODFString(file, "GameObjectClass", "baseName", sizeof(base), base, "");
		CloseODF(file);
		CleanODFName(label);
		CleanODFName(base);

		if(base[0] != '\0')
		{
			sprintf_s(Config, ConfigSize, "%s_config", base);
			if(DoesODFExist(Config))
				return true;
		}
		if((label[0] != '\0') && (_stricmp(label, current) != 0) && DoesODFExist(label))
		{
			strcpy_s(current, label);
			continue;
		}
		if((base[0] != '\0') && (_stricmp(base, current) != 0) && DoesODFExist(base))
		{
			strcpy_s(current, base);
			continue;
		}
		break;
	}
	return false;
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

int AiDispatch::WeaponCap(Handle h) const
{
	const int all = (1 << kMAX_HARDPOINTS) - 1;
	const int team = GetTeamNum(h);
	if((team <= 0) || (team >= MAX_TEAMS))
		return all;
	const int difficulty = m_TeamDifficulty[team];
	if((difficulty <= 0) || (difficulty > kMAX_LEVEL))
		return all;
	char odf[64] = "";
	GetObjInfo(h, Get_CFG, odf);
	CleanODFName(odf);
	if(odf[0] == '\0')
		return all;
	// ODF facts by name and level: the same on every machine.
	static std::map<std::string, int> s_Caps;
	char key[80];
	sprintf_s(key, "%s|%d", odf, difficulty);
	_strlwr_s(key);
	const auto known = s_Caps.find(key);
	if(known != s_Caps.end())
		return known->second;
	int cap = all;
	char config[64];
	char file[96];
	if(FindConfig(odf, config, sizeof(config)))
	{
		sprintf_s(file, "%s.odf", config);
		if(OpenODF(file))
		{
			int masks = 0;
			for(int slot = 1; slot <= kMAX_HARDPOINTS; ++slot)
			{
				char section[64];
				sprintf_s(section, "%sWeaponSlot%d", kLevelNames[difficulty], slot);
				for(int n = 0; n <= kMAX_CHOICES; ++n)
				{
					char name[32];
					if(n == 0) strcpy_s(name, "MinWeaponMask");
					else sprintf_s(name, "WeaponMask%d", n);
					int mask = 0;
					if(GetODFInt(file, section, name, &mask, 0))
						masks |= mask;
				}
			}
			CloseODF(file);
			if((masks & all) != 0)
				cap = masks & all;
		}
	}
	if(s_Caps.size() < 1024)
		s_Caps.emplace(key, cap);
	return cap;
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
	// T-912: what this unit actually got, for the log (the owner's check that
	// a craft keeps its configured weapons).
	char applied[512] = "";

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
			{
				GiveWeapon(h, slot - 1, weapon);
				char entry[96];
				sprintf_s(entry, "%sslot %d %s", applied[0] ? ", " : "", slot, weapon);
				strcat_s(applied, entry);
			}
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
	// T-912: the craft keeps its configured weapons whichever path built it
	// (the engine's production, AutoBuild's Build order or a spawn); this is
	// the line that shows it in VRV.log.
	if(applied[0] || (mask != 0))
	{
		char maskText[32] = "";
		if(mask != 0)
			sprintf_s(maskText, "; mask %d", mask);
		VrvLog("Weapons: team %d unit %d from %s gets %s%s", GetTeamNum(h), h, Config,
			applied[0] ? applied : "its mask only", maskText);
	}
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

	// APCs of any side are tracked: an idle one circles its spot in the air
	// (MoveApcs), whichever team owns it. No plan is needed for that, so
	// they are taken before the starting-unit waiting list.
	if((team > 0) && IsClass(ObjClass, "CLASS_APC"))
	{
		const int u = AddUnit(h, team);
		if(u >= 0)
		{
			m_UnitRole[u] = ROLE_APC;
			m_UnitIdleChecks[u] = 0;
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
	// An APC that waited for its team's plan in an older save still circles.
	if(IsClass(ObjClass, "CLASS_APC"))
	{
		const int u = AddUnit(h, team);
		if(u >= 0)
			m_UnitRole[u] = ROLE_APC;
		return;
	}
	if(IsClass(ObjClass, "CLASS_ASSAULTTANK") || IsClass(ObjClass, "CLASS_ASSAULTHOVER") || IsClass(ObjClass, "CLASS_WALKER"))
		Track(m_Assault, MAX_ASSAULT, h);
	else if(IsClass(ObjClass, "CLASS_TURRET"))
		Track(m_Towers, MAX_TOWERS, h);
	char file[96];
	sprintf_s(file, "%s.odf", ODFName);

	// Service trucks of a computer team get their own job. APCs were taken by
	// AddObject already (ROLE_APC), because any side's idle APC circles.
	if(IsClass(ObjClass, "CLASS_SERVICE") || IsClass(ObjClass, "CLASS_SERVICEH"))
	{
		const int u = AddUnit(h, team);
		if(u >= 0)
			m_UnitRole[u] = ROLE_SERVICER;
		return;
	}

	const bool isTurret = IsClass(ObjClass, "CLASS_TURRETTANK");
	const bool isOffensive = IsOffensiveClass(ObjClass);
	if(!isTurret && !isOffensive)
		return;

	char config[64];
	const bool haveConfig = FindConfig(ODFName, config, sizeof(config));
	const int difficulty = m_TeamDifficulty[team];
	if(haveConfig && (difficulty > 0) && m_TeamEnhanceWeapons[team])
		RandomizeWeapons(h, config, difficulty);

	const int u = AddUnit(h, team);
	if(u < 0)
		return;
	m_UnitRole[u] = isTurret ? ROLE_TURRET : ROLE_NONE;
	m_UnitServiceChance[u] = haveConfig ? ConfigFloat(config, difficulty, "AIServiceChance") : 1.0f;

	if(OpenODF(file))
	{
		bool canRepair = true;
		bool canReload = true;
		GetODFBool(file, "GameObjectClass", "CanAIRepair", &canRepair, true);
		GetODFBool(file, "GameObjectClass", "CanAIReload", &canReload, true);
		GetODFFloat(file, "GameObjectClass", "AIRepairHealthRatio", &m_UnitRepairRatio[u], 0.35f);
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
	m_UnitServiceChance[u] = 1.0f;
	m_UnitRepairRatio[u] = 0.35f;
	m_UnitFlags[u] = UNIT_CAN_REPAIR | UNIT_CAN_RELOAD;
	m_UnitName[u] = 0;
	m_ApcSeen[u] = 0;
	m_ApcMode[u] = APC_NATIVE;
	m_ApcTarget[u] = 0;
	m_ApcDropped[u] = 0;
	m_ApcRaid[u] = APC_RAID_NONE;
	m_ApcSquad[u] = 0;
	m_LeaderHandle[u] = 0;
	m_TurretGoalSet[u] = 0;
	m_TurretFight[u] = 0;
	m_MorphTarget[u] = 0;
	m_TurretShot[u] = GetLastEnemyShot(h);
	m_TurretFightTurn[u] = 0;
	return u;
}

bool AiDispatch::IsUnassigned(Handle h) const
{
	const int u = FindUnit(h);
	return (u < 0) || (m_UnitRole[u] == ROLE_NONE);
}

bool AiDispatch::IsMinelayer(Handle h) const
{
	const int u = FindUnit(h);
	return (u >= 0) && (m_UnitRole[u] == ROLE_MINELAYER);
}

int AiDispatch::CountRole(int Team, int Role) const
{
	int count = 0;
	for(int u = 0; u < m_NumUnits; ++u)
		if((m_UnitTeam[u] == Team) && (m_UnitRole[u] == Role) && IsAround(m_Unit[u]))
			++count;
	return count;
}

// A mine belt belongs on the enemy's way to our base, not on any random path
// (T-709: mines appeared along a path far from every approach). The pure
// choice lives in MinePath.h; here the routes are read from the map and the
// winner is laid. Without our base or an enemy base the old random pick stays.
bool AiDispatch::PickMinePath(int Team, char *Path, size_t PathSize) const
{
	int found[8];
	int numFound = 0;
	for(int n = 1; n <= 8; ++n)
	{
		sprintf_s(Path, PathSize, "%dMLay%d", Team, n);
		if(PathExists(Path))
			found[numFound++] = n;
	}
	if(numFound == 0)
		return false;
	sprintf_s(Path, PathSize, "%dMLay%d", Team, found[RandomIndex(numFound)]);
	if(!m_TeamHasBase[Team])
		return true;
	const Vector ours(m_TeamBase[3 * Team], 0.0f, m_TeamBase[3 * Team + 2]);
	Vector theirs(0.0f, 0.0f, 0.0f);
	bool haveEnemyBase = false;
	float nearest = 0.0f;
	for(int t = 1; t < MAX_TEAMS; ++t)
	{
		if((t == Team) || !m_TeamHasBase[t])
			continue;
		const Vector base(m_TeamBase[3 * t], 0.0f, m_TeamBase[3 * t + 2]);
		const float dist = DistanceXZ(ours, base);
		if(!haveEnemyBase || (dist < nearest))
		{
			nearest = dist;
			theirs = base;
			haveEnemyBase = true;
		}
	}
	if(!haveEnemyBase)
		return true;
	static const int kMINE_POINTS = 128;
	vrv::mine::Point points[8][kMINE_POINTS];
	const vrv::mine::Point *routes[8];
	int counts[8];
	int numbers[8];
	int usable = 0;
	for(int n = 0; n < numFound; ++n)
	{
		char name[32];
		sprintf_s(name, "%dMLay%d", Team, found[n]);
		size_t count = 0;
		GetPathPoints(name, count, NULL);
		if((count < 2) || (count > kMINE_POINTS))
			continue;
		float flat[2 * kMINE_POINTS];
		if(!GetPathPoints(name, count, flat) || (count < 2))
			continue;
		for(size_t i = 0; i < count; ++i)
			points[usable][i] = vrv::mine::Point(flat[2 * i], flat[2 * i + 1]);
		routes[usable] = points[usable];
		counts[usable] = (int)count;
		numbers[usable] = found[n];
		++usable;
	}
	if(usable == 0)
		return true;
	float score = 0.0f;
	const int best = vrv::mine::Best(routes, counts, usable,
		vrv::mine::Point(ours.x, ours.z), vrv::mine::Point(theirs.x, theirs.z), &score);
	if(best < 0)
		return true;
	sprintf_s(Path, PathSize, "%dMLay%d", Team, numbers[best]);
	VrvLog("Minelayer: team %d lays along %s (%.0f m off the enemy approach)", Team, Path, score);
	return true;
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
// A computer craft with nothing left to fire leaves the fight: no player
// will bring it back, and the native AI keeps an Attack order on an enemy
// it can no longer hurt. It drives to its own base's edge, where a pod or
// the service bay can reload it, and waits there. A service trip already
// ordered keeps the craft. True while the unit is dry: the caller then
// gives no Attack of its own. (T-737: the owner's empty scout stood at a
// base and kept turning to attack.)
static bool WithdrawDry(Handle h)
{
	if((GetMaxAmmo(h) <= 0) || (GetAmmo(h) > kOUT_OF_AMMO))
		return false;
	const int command = GetCurrentCommand(h);
	if((command == CMD_GET_RELOAD) || (command == CMD_GET_REPAIR))
		return true;
	const int team = GetTeamNum(h);
	Handle home = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_RECYCLER);
	if((home == 0) || !IsAround(home))
		home = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_FACTORY);
	if((home == 0) || !IsAround(home))
	{
		if((command == CMD_ATTACK) || (command == CMD_GO))
			Stop(h, 0);
		return true;
	}
	Vector pos, base;
	GetPosition(h, pos);
	GetPosition(home, base);
	if(DistanceXZ(pos, base) <= kHOME_DISTANCE)
	{
		if((command == CMD_ATTACK) || (command == CMD_GO))
			Stop(h, 0);
		return true;
	}
	// A Go To already aimed at home is left alone: re-issuing it every
	// second would restart the route.
	const bool headingHome = (command == CMD_GO) &&
		(DistanceXZ(GetCurrentCommandWhere(h), base) <= kHOME_DISTANCE + 40.0f);
	if(!headingHome)
		Goto(h, GroundNear(base, 40.0f, 60.0f), 0);
	return true;
}

void AiDispatch::OrderUnit(int u)
{
	if(WithdrawDry(m_Unit[u]))
		return;
	if((m_UnitRole[u] == ROLE_HUNT || m_UnitRole[u] == ROLE_PATROL ||
		m_UnitRole[u] == ROLE_MINELAYER || m_UnitRole[u] == ROLE_ESCORT) && FallBack(u))
		return;
	char path[32];
	switch(m_UnitRole[u])
	{
	case ROLE_PATROL:
		if(PickPath(m_UnitTeam[u], "Patrol", path, sizeof(path)))
			Patrol(m_Unit[u], path, 1);
		break;
	case ROLE_MINELAYER:
		if(PickMinePath(m_UnitTeam[u], path, sizeof(path)))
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
	const int command = GetCurrentCommand(h);
	// Already on its way to service: the same order again would restart
	// the trip every dispatch.
	if((command == CMD_GET_REPAIR) || (command == CMD_GET_RELOAD))
		return;
	// Service only where the team has a bay or a truck; without one the
	// order ends at once and the escort would never guard again.
	const bool service = (GetObjectByTeamSlot(team, DLL_TEAM_SLOT_SERVICE) != 0) || (CountRole(team, ROLE_SERVICER) > 0);
	if(GetHealth(h) < kFALLBACK_HEALTH)
	{
		if(service)
			SetCommand(h, CMD_GET_REPAIR, 0);
		else
			FallBack(u);
		return;
	}
	if(service && (GetHealth(h) < kESCORT_REPAIR_HEALTH))
	{
		SetCommand(h, CMD_GET_REPAIR, 0);
		return;
	}
	if(service && (GetAmmo(h) < kESCORT_RELOAD_AMMO))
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
	if((command == CMD_DEFEND) && (GetCurrentWho(h) == who))
		return; // guarding it already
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

// APC: fight what is near. An idle one keeps circling its own spot in the
// air (MoveApcs); an attack is an approach to a station of this APC's own on
// a ring around the target, so several APCs put soldiers down all around it.
void AiDispatch::MoveApc(int u)
{
	// A player's APC circles too, but picks no fights of its own.
	if(!m_TeamHasPlan[m_UnitTeam[u]])
		return;
	const Handle h = m_Unit[u];
	// Troop unloading owns the craft; a landed APC takes no new attack.
	if(IsDeployed(h) || IsDeploying(h) || IsUnDeploying(h))
		return;
	// An empty APC has no soldiers left to put down.
	if(GetAmmo(h) <= kOUT_OF_AMMO)
		return;
	const Handle enemy = GetNearestEnemy(h, true, false, kAPC_ENGAGE_RANGE);
	if(enemy != 0)
		StartApcAttack(u, enemy);
}

static float ApcWrap(float Angle)
{
	while(Angle > 3.14159265359f) Angle -= 6.28318530718f;
	while(Angle <= -3.14159265359f) Angle += 6.28318530718f;
	return Angle;
}

// Put the soldiers down: the APC's own attack on the target, from the
// station it has flown to. The native process lands within 50 m of the
// target and sends its soldiers out; a bare Deploy() or a deploy order only
// lands the craft with every soldier still aboard (seen in play).
static void DropApc(Handle h, Handle Target)
{
	Attack(h, Target, 0);
}

// The landing station on this APC's side of the target, where it is now.
// Its soldiers walk to the target and back aboard, so the station is the
// first point on this side, from the drop ring in and out, whose ground is
// within kAPC_STATION_RISE of the target's (seen in play: a craft down on a
// ledge above its soldiers); failing that, the closest in height.
Vector AiDispatch::ApcStation(int u, const Vector &Target) const
{
	static const float radii[] = { kAPC_DROP_RADIUS, 45.0f, 65.0f, 35.0f, 80.0f };
	const float ground = TerrainFindFloor(Target.x, Target.z);
	Vector best(0.0f, 0.0f, 0.0f);
	float bestRise = -1.0f;
	for(float radius : radii)
	{
		const float x = Target.x + cosf(m_ApcBearing[u]) * radius;
		const float z = Target.z + sinf(m_ApcBearing[u]) * radius;
		const float y = TerrainFindFloor(x, z);
		const float rise = fabsf(y - ground);
		if(rise <= kAPC_STATION_RISE)
			return Vector(x, y, z);
		if((bestRise < 0.0f) || (rise < bestRise))
		{
			bestRise = rise;
			best = Vector(x, y, z);
		}
	}
	return best;
}

// Off the ground without waiting for anyone: a raider flies on to its next
// target, any other craft wheels close by.
void AiDispatch::LiftApc(int u)
{
	const Handle h = m_Unit[u];
	m_ApcDropped[u] = 0;
	Vector at;
	GetPosition(h, at);
	if(!((m_ApcRaid[u] == APC_RAID_ON) && RaidNext(u)))
		Goto(h, Vector(at.x + 40.0f, TerrainFindFloor(at.x + 40.0f, at.z), at.z), 0);
}

// Each APC on a target takes a side of its own. The first keeps the side it
// comes from; each next one takes the middle of the widest gap left between
// the sides already taken, so any number of craft ends up evenly all around.
void AiDispatch::StartApcAttack(int u, Handle target)
{
	const Handle h = m_Unit[u];
	Vector where, pos;
	GetPosition(target, where);
	GetPosition(h, pos);
	float taken[MAX_UNITS];
	int numTaken = 0;
	for(int v = 0; v < m_NumUnits; ++v)
	{
		if((v == u) || (m_UnitRole[v] != ROLE_APC) || (m_ApcTarget[v] != target) ||
			((m_ApcMode[v] != APC_ATTACK) && (m_ApcMode[v] != APC_FLANK)))
			continue;
		// Sorted on insertion: the gap search below walks them in order.
		int k = numTaken++;
		while((k > 0) && (taken[k - 1] > m_ApcBearing[v]))
		{
			taken[k] = taken[k - 1];
			--k;
		}
		taken[k] = m_ApcBearing[v];
	}
	float bearing = atan2f(pos.z - where.z, pos.x - where.x);
	if(numTaken > 0)
	{
		float widest = -1.0f;
		for(int k = 0; k < numTaken; ++k)
		{
			const float next = (k + 1 < numTaken) ? taken[k + 1] : taken[0] + 6.28318530718f;
			const float gap = next - taken[k];
			if(gap > widest + 0.0001f)
			{
				widest = gap;
				bearing = ApcWrap(taken[k] + 0.5f * gap);
			}
		}
	}
	m_ApcTarget[u] = target;
	m_ApcBearing[u] = bearing;
	m_ApcSeen[u] = 0;
	VrvLog("APC %d: assault on %d from %.0f deg (%d other APC(s) on it)", h, target, bearing * 57.2957795f, numTaken);
	FlankApc(u, pos);
}

// One leg of the approach: round the outer ring towards this APC's side, at
// most kAPC_FLANK_STEP per leg so the path bends round the target instead of
// crossing it, then in to the station, where the craft lands and unloads.
void AiDispatch::FlankApc(int u, const Vector &Pos)
{
	const Handle h = m_Unit[u];
	Vector where;
	GetPosition(m_ApcTarget[u], where);
	const Vector station = ApcStation(u, where);
	m_ApcStation[2 * u + 0] = station.x;
	m_ApcStation[2 * u + 1] = station.z;
	const float side = atan2f(Pos.z - where.z, Pos.x - where.x);
	const float turn = ApcWrap(m_ApcBearing[u] - side);
	if(fabsf(turn) <= kAPC_FLANK_FINAL)
	{
		m_ApcMode[u] = APC_ATTACK;
		if(DistanceXZ(Pos, station) <= kAPC_DROP_ARRIVE)
		{
			DropApc(h, m_ApcTarget[u]); // already on station
			m_ApcDropped[u] = 1;
			m_ApcPhase[u] = 0.0f;
			m_ApcMode[u] = APC_NATIVE;
			VrvLog("APC %d: unloads at (%.0f, %.0f)", h, Pos.x, Pos.z);
		}
		else
		{
			Goto(h, station, 0);
			VrvLog("APC %d: turns in to its station (%.0f, %.0f)", h, station.x, station.z);
		}
		return;
	}
	const float leg = side + ((turn > 0.0f) ? ((turn < kAPC_FLANK_STEP) ? turn : kAPC_FLANK_STEP)
		: ((turn > -kAPC_FLANK_STEP) ? turn : -kAPC_FLANK_STEP));
	const float x = where.x + cosf(leg) * kAPC_FLANK_RADIUS;
	const float z = where.z + sinf(leg) * kAPC_FLANK_RADIUS;
	m_ApcMode[u] = APC_FLANK;
	m_ApcWaypoint[2 * u + 0] = x;
	m_ApcWaypoint[2 * u + 1] = z;
	Goto(h, Vector(x, TerrainFindFloor(x, z), z), 0);
}

// The enemy buildings a raid of this team could go for.
int AiDispatch::RaidTargetCount(int Team) const
{
	static std::vector<Handle> objects;
	if(!vrv::worldindex::CopyHandles(objects, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); }))
		return 0;
	const size_t count = objects.size();
	int n = 0;
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = objects[i];
		if(!h || !IsAround(h) || !IsAlive2(h) || !IsBuilding(h))
			continue;
		const int other = GetTeamNum(h);
		if((other > 0) && (other != Team) && !IsTeamAllied(Team, other))
			++n;
	}
	return n;
}

// How many raid squads of the team other than Squad are on Target.
int AiDispatch::RaidClaims(int Team, Handle Target, int Squad) const
{
	int squads[MAX_UNITS];
	int n = 0;
	for(int v = 0; v < m_NumUnits; ++v)
	{
		if((m_UnitRole[v] != ROLE_APC) || (m_UnitTeam[v] != Team) || (m_ApcRaid[v] != APC_RAID_ON) ||
			(m_ApcTarget[v] != Target) || (m_ApcSquad[v] == Squad))
			continue;
		bool counted = false;
		for(int k = 0; (k < n) && !counted; ++k)
			counted = squads[k] == m_ApcSquad[v];
		if(!counted)
			squads[n++] = m_ApcSquad[v];
	}
	return n;
}

// Inside the playable area: the map's edge_path within the terrain, less a
// margin (seen in play: soldiers dropped at a building past the edge never
// fired at it). Without either bound everything counts as inside.
struct RaidBounds
{
	float minX = 0.0f, maxX = 0.0f, minZ = 0.0f, maxZ = 0.0f;
	bool valid = false;
	RaidBounds()
	{
		minX = GetTerrainMinX(); maxX = GetTerrainMaxX();
		minZ = GetTerrainMinZ(); maxZ = GetTerrainMaxZ();
		size_t count = 0;
		GetPathPoints("edge_path", count, NULL);
		if((count >= 2) && (count <= 1024))
		{
			std::vector<float> points(2 * count);
			if(GetPathPoints("edge_path", count, points.data()))
			{
				float left = points[0], right = points[0], bottom = points[1], top = points[1];
				for(size_t i = 1; i < count; ++i)
				{
					left = (points[2 * i] < left) ? points[2 * i] : left;
					right = (points[2 * i] > right) ? points[2 * i] : right;
					bottom = (points[2 * i + 1] < bottom) ? points[2 * i + 1] : bottom;
					top = (points[2 * i + 1] > top) ? points[2 * i + 1] : top;
				}
				if((right > left) && (top > bottom))
				{
					minX = (left > minX) ? left : minX;
					maxX = (right < maxX) ? right : maxX;
					minZ = (bottom > minZ) ? bottom : minZ;
					maxZ = (top < maxZ) ? top : maxZ;
				}
			}
		}
		valid = (maxX > minX) && (maxZ > minZ);
	}
	bool Inside(const Vector &Pos) const
	{
		if(!valid) return true;
		return (Pos.x >= minX + kAPC_RAID_EDGE) && (Pos.x <= maxX - kAPC_RAID_EDGE) &&
			(Pos.z >= minZ + kAPC_RAID_EDGE) && (Pos.z <= maxZ - kAPC_RAID_EDGE);
	}
};

// A target for a raider's squad, from where it is now (kAPC_RAID_TIER and
// the claims above): 0 when the enemy has nothing left to raid.
Handle AiDispatch::PickRaidTarget(int u, const Vector &From) const
{
	const int team = m_UnitTeam[u];
	// What a team sees is not the same on every machine of a network game:
	// there the raid goes by what is there, so every machine picks alike.
	const bool everything = IsNetworkOn();
	static std::vector<Handle> objects;
	if(!vrv::worldindex::CopyHandles(objects, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); }))
		return 0;
	const size_t count = objects.size();
	const RaidBounds raidBounds;
	Handle best = 0;
	float bestScore = 0.0f;
	Vector bestPos(0.0f, 0.0f, 0.0f);
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = objects[i];
		if(!h || !IsAround(h) || !IsAlive2(h))
			continue;
		const int other = GetTeamNum(h);
		if((other <= 0) || (other == team) || IsTeamAllied(team, other))
			continue;
		const bool building = IsBuilding(h);
		if(!building && !IsCraftButNotPerson(h))
			continue;
		const bool seen = everything || IsVisibleTo(h, team);
		if(!building && !seen)
			continue;
		char objClass[64] = "";
		GetObjInfo(h, Get_GOClass, objClass);
		int tier = building ? (seen ? 0 : 3) : (IsHeavyCraft(objClass, CraftSpeed(h)) ? 1 : 2);
		Vector pos;
		GetPosition(h, pos);
		if(!raidBounds.Inside(pos))
			continue;
		float distance = DistanceXZ(From, pos);
		if(IsClass(objClass, "CLASS_EXTRACTOR"))
			distance *= kAPC_RAID_EXTRACTOR;
		const int claims = RaidClaims(team, h, m_ApcSquad[u]);
		if(claims >= kAPC_RAID_MAX_SQUADS)
			tier += 4;
		const float score = (float)tier * kAPC_RAID_TIER + (float)claims * kAPC_RAID_CLAIM + distance;
		// Ties go by synchronized place, then shared sequence; local handles differ after a join.
		const unsigned sa = static_cast<unsigned>(h) & 0xfffffu, sb = static_cast<unsigned>(best) & 0xfffffu;
		const bool tieBefore = (pos.x < bestPos.x) || ((pos.x == bestPos.x) &&
			((pos.z < bestPos.z) || ((pos.z == bestPos.z) &&
			((pos.y < bestPos.y) || ((pos.y == bestPos.y) && (sa != sb ? sa < sb : h < best))))));
		if((best == 0) || (score < bestScore) || ((score == bestScore) && tieBefore))
		{
			best = h;
			bestScore = score;
			bestPos = pos;
		}
	}
	return best;
}

// A raider's next assault: its own target while that stands, else the one a
// squad mate is on, else a new one for the squad. False when nothing is left.
bool AiDispatch::RaidNext(int u)
{
	const int team = m_UnitTeam[u];
	Handle target = 0;
	for(int pass = 0; (pass < 2) && (target == 0); ++pass)
		for(int v = 0; (v < m_NumUnits) && (target == 0); ++v)
		{
			if(((pass == 0) != (v == u)) || (m_UnitRole[v] != ROLE_APC) || (m_UnitTeam[v] != team) ||
				(m_ApcRaid[v] != APC_RAID_ON) || (m_ApcSquad[v] != m_ApcSquad[u]))
				continue;
			const Handle t = m_ApcTarget[v];
			const int other = ((t != 0) && IsAround(t) && IsAlive2(t)) ? GetTeamNum(t) : 0;
			if((other > 0) && (other != team) && !IsTeamAllied(team, other))
				target = t;
		}
	Vector pos;
	GetPosition(m_Unit[u], pos);
	if(target == 0)
		target = PickRaidTarget(u, pos);
	if(target == 0)
		return false;
	StartApcAttack(u, target);
	return true;
}

// The craft given Hunt this turn form a raid of their team. They split into
// squads of two or three, pairs while the enemy has a building for every
// pair, threes otherwise, and squad after squad picks a target of its own.
int AiDispatch::RequestAirRaid(int Team,const std::vector<Handle>& Units)
{
	if(GetCurWorld()!=0 || Team<=0 || Team>=MAX_TEAMS || Units.empty() || Units.size()>MAX_UNITS) return 0;
	std::set<Handle> seen;int missing=0;
	for(Handle h:Units) {
		if(!h || !IsAround(h) || !IsAlive2(h) || IsPlayer(h) || GetTeamNum(h)!=Team || !seen.insert(h).second) return 0;
		char cls[64]="";GetObjInfo(h,Get_GOClass,cls);if(!IsClass(cls,"CLASS_APC")) return 0;
		if(FindUnit(h)<0) ++missing;
	}
	int free=MAX_UNITS-m_NumUnits;
	for(int u=0;u<m_NumUnits;++u) if(!IsAround(m_Unit[u])) ++free;
	if(missing>free) return 0;
	// All ownership/type/capacity checks precede any controller or game order.
	for(Handle h:Units) {
		int u=FindUnit(h);if(u<0) u=AddUnit(h,Team);
		m_UnitRole[u]=ROLE_APC;m_UnitTeam[u]=Team;
		m_ApcRaid[u]=APC_RAID_JOIN;m_ApcMode[u]=APC_NATIVE;m_ApcSeen[u]=0;
	}
	StartRaids();
	return static_cast<int>(Units.size());
}
void AiDispatch::StartRaids(void)
{
	for(int team = 1; team < MAX_TEAMS; ++team)
	{
		int joined[MAX_UNITS];
		int n = 0;
		for(int u = 0; u < m_NumUnits; ++u)
			if((m_UnitRole[u] == ROLE_APC) && (m_UnitTeam[u] == team) && (m_ApcRaid[u] == APC_RAID_JOIN))
				joined[n++] = u;
		if(n == 0)
			continue;
		int squads = 1;
		if(n > 3)
			squads = (RaidTargetCount(team) >= n / 2) ? (n / 2) : ((n + 2) / 3);
		for(int s = 0, k = 0; s < squads; ++s)
		{
			// Even sizes: the first n % squads squads take one craft more.
			const int size = n / squads + ((s < n % squads) ? 1 : 0);
			for(int i = 0; i < size; ++i, ++k)
			{
				const int u = joined[k];
				m_ApcRaid[u] = APC_RAID_ON;
				m_ApcSquad[u] = m_TurnCounter * 128 + s + 1;
				m_ApcTarget[u] = 0;
				m_ApcDropped[u] = 0;
				m_ApcSeen[u] = 0;
			}
		}
		VrvLog("APC raid: team %d sends %d craft in %d squad(s)", team, n, squads);
		for(int k = 0; k < n; ++k)
		{
			const int u = joined[k];
			if(RaidNext(u))
				continue;
			// Nothing to raid yet: the craft circles and looks again.
			Stop(m_Unit[u], 0);
			m_ApcMode[u] = APC_HELD;
		}
	}
}

// Where a player's Go To takes the craft. Go To Nav (or Go To on any
// object) names that object, and GetCurrentCommandWhere() then moves along
// with the craft itself (seen in play: APCs sent to a nav were stopped at
// once and circled where they were). The object's own place is the
// destination then. Only a place that rides with the craft is taken for
// that: after the controller's own Go To to a point, the engine may still
// name the assault target (an attack's Who outlives it).
static const float kAPC_GOTO_RIDES = 20.0f;
static Vector ApcGotoPoint(Handle h, const Vector &Pos)
{
	const Vector where = GetCurrentCommandWhere(h);
	const Handle who = GetCurrentWho(h);
	if((who != 0) && (who != h) && IsAround(who) && (DistanceXZ(where, Pos) <= kAPC_GOTO_RIDES))
	{
		Vector at;
		GetPosition(who, at);
		return at;
	}
	return where;
}

void AiDispatch::PublishApcOrbit(int u, int TPS)
{
	NativeOrbit plan;
	if(u<m_NumUnits && m_UnitRole[u]==ROLE_APC && m_Unit[u] && IsAround(m_Unit[u]) &&
		GetTeamNum(m_Unit[u])==m_UnitTeam[u]) {
		plan.sequence=m_Unit[u]&0xfffff;plan.team=m_UnitTeam[u];plan.tps=TPS;
		plan.x=m_ApcAnchor[2*u];plan.z=m_ApcAnchor[2*u+1];
		plan.radius=m_ApcRadius[u];plan.phase=m_ApcPhase[u];plan.ring=m_ApcRing[u];
		plan.active=m_ApcSeen[u]!=0;
	}
	m_OrbitSource[u]=plan;
}

void AiDispatch::CopyNativeApcs(int Sequence, int World)
{
	if(World<1 || World>2) return;
	// Clear old entries for a removed/reused authoritative slot as well as
	// refreshing this craft. A snapshot never reads later live job changes.
	for(int u=0;u<MAX_UNITS;++u) {
		if(m_OrbitPrediction[World-1][u].sequence==Sequence) m_OrbitPrediction[World-1][u]={};
		if(m_OrbitSource[u].sequence==Sequence) m_OrbitPrediction[World-1][u]=m_OrbitSource[u];
	}
	m_OrbitLastTurn[World-1]=-1;
}

void AiDispatch::PredictNativeApcs(int World, int NativeTurn)
{
	if(World<1 || World>2 || m_OrbitLastTurn[World-1]==NativeTurn) return;
	m_OrbitLastTurn[World-1]=NativeTurn;
	auto* plans=m_OrbitPrediction[World-1];
	for(int u=0;u<MAX_UNITS;++u) {
		auto& plan=plans[u];
		if(!plan.active || !plan.sequence || plan.tps<=0 || plan.radius<=0) continue;
		const Handle h=GetHandle(plan.sequence);
		if(!h || (h&0xfffff)!=plan.sequence || !IsAround(h) || !IsAlive2(h) ||
			GetTeamNum(h)!=plan.team || IsPlayer(h) || IsDeployed(h) || IsDeploying(h) || IsUnDeploying(h)) {
			plan.active=false;continue;
		}
		if(GetCurrentCommand(h)!=CMD_NONE || !IsIdle(h)) {
			Vector velocity=GetVelocity(h);velocity.x=velocity.z=0;SetVelocity(h,velocity);
			Vector omega=GetOmega(h);omega.y=0;SetOmega(h,omega);
			plan.active=false;continue;
		}
		Vector pos;GetPosition(h,pos);
		if(pos.y-TerrainFindFloor(pos.x,pos.z)<10) {plan.active=false;continue;}
		plan.phase+=(kAPC_ORBIT_SPEED/plan.radius)/static_cast<float>(plan.tps);
		if(plan.phase>6.28318530718f) plan.phase-=6.28318530718f;
		FlyApcOrbit(h,plan,plans);
	}
}

void AiDispatch::FlyApcOrbit(Handle h, const NativeOrbit &Plan, const NativeOrbit *Plans)
{
	const float radius=Plan.radius;
	Vector pos;GetPosition(h,pos);
	// Tangential speed around the anchor, plus a pull back to the circle.
	const float ax = Plan.x;
	const float az = Plan.z;
	float rx = pos.x - ax, rz = pos.z - az;
	float rd = sqrtf(rx * rx + rz * rz);
	if(rd < 0.01f)
	{
		rx = cosf(Plan.phase);
		rz = sinf(Plan.phase);
		rd = 1.0f;
	}
	rx /= rd;
	rz /= rd;
	float radial = (radius - rd) * kAPC_ORBIT_STEER;
	if(radial > kAPC_ORBIT_SPEED)
		radial = kAPC_ORBIT_SPEED;
	if(radial < -kAPC_ORBIT_SPEED)
		radial = -kAPC_ORBIT_SPEED;
	float vx = -rz * kAPC_ORBIT_SPEED + rx * radial;
	float vz = rx * kAPC_ORBIT_SPEED + rz * radial;

	// Keep clear of every other APC in the dispatch list.
	for(int v = 0; v < MAX_UNITS; ++v)
	{
		if(!Plans[v].sequence || Plans[v].sequence == Plan.sequence)
			continue;
		const Handle other = GetHandle(Plans[v].sequence);
		if((other == 0) || !IsAround(other) || (GetTeamNum(other) != Plans[v].team))
			continue;
		Vector where;
		GetPosition(other, where);
		float dx = pos.x - where.x, dz = pos.z - where.z;
		const float d = sqrtf(dx * dx + dz * dz);
		if((d <= 0.01f) || (d >= kAPC_SEPARATION))
			continue;
		const float push = (kAPC_SEPARATION - d) * kAPC_SEPARATION_GAIN;
		vx += dx / d * push;
		vz += dz / d * push;
	}
	const float speed = sqrtf(vx * vx + vz * vz);
	if(speed > kAPC_ORBIT_MAX_SPEED)
	{
		vx *= kAPC_ORBIT_MAX_SPEED / speed;
		vz *= kAPC_ORBIT_MAX_SPEED / speed;
	}

	// Ring 0 keeps the native altitude: the APC process holds it and owns
	// lift-off and landing. An outer ring holds its place in the stack
	// above the ring-0 craft of the same point; with none there it too
	// stays native.
	Vector vel = GetVelocity(h);
	vel.x = vx;
	vel.z = vz;
	if(Plan.ring > 0)
	{
		for(int v = 0; v < MAX_UNITS; ++v)
		{
			if(!Plans[v].sequence || Plans[v].sequence == Plan.sequence || !Plans[v].active || Plans[v].ring != 0 ||
				(fabsf(Plans[v].x - ax) >= 0.5f) || (fabsf(Plans[v].z - az) >= 0.5f))
				continue;
			const Handle leader = GetHandle(Plans[v].sequence);
			if((leader == 0) || !IsAround(leader))
				continue;
			Vector top;
			GetPosition(leader, top);
			float climb = (top.y + kAPC_RING_LIFT * (float)Plan.ring - pos.y) * kAPC_LIFT_GAIN;
			if(climb > kAPC_LIFT_MAX) climb = kAPC_LIFT_MAX;
			if(climb < -kAPC_LIFT_MAX) climb = -kAPC_LIFT_MAX;
			vel.y = climb;
			break;
		}
	}
	SetVelocity(h, vel);

	// Nose along the flight path. Headings are measured from +z towards
	// +x; in the game a positive omega.y turns the nose the other way, to
	// the left seen from above (observed in play: the opposite sign left
	// every APC flying tail first). A counter-clockwise circle turns left
	// at speed/radius; a heading error to the right asks for a right turn.
	Vector front(0.0f, 0.0f, 1.0f);
	GetFront(h, front);
	const float flight = sqrtf(vx * vx + vz * vz);
	const float level = sqrtf(front.x * front.x + front.z * front.z);
	if((flight > 1.0f) && (level > 0.1f))
	{
		const float error = ApcWrap(atan2f(vx, vz) - atan2f(front.x, front.z));
		float yaw = kAPC_ORBIT_SPEED / radius - kAPC_YAW_GAIN * error;
		if(yaw > kAPC_YAW_MAX) yaw = kAPC_YAW_MAX;
		if(yaw < -kAPC_YAW_MAX) yaw = -kAPC_YAW_MAX;
		Vector omega = GetOmega(h);
		omega.y = yaw;
		SetOmega(h, omega);
	}
}

// Per turn: an APC with no work of its own circles above the place where it
// last stood idle, whichever team owns it. Velocity only; the native APC
// process keeps the altitude and the craft's own attitude. Only game state
// and the synced turn counter go in, so every machine flies the same circles.
//
// A Go To never ends on the ground: the craft is stopped short of the
// ordered point and circles that point instead, so only an attack approach
// (APC_ATTACK) is allowed to put down.
void AiDispatch::MoveApcs(int TPS)
{
	if(TPS <= 0)
		return;
	if(IsNetworkOn())
		vrv::hover::RegisterPrediction(this,
			[](void* owner,int world,int turn) {static_cast<AiDispatch*>(owner)->PredictNativeApcs(world,turn);},
			[](void* owner,int sequence,int world) {static_cast<AiDispatch*>(owner)->CopyNativeApcs(sequence,world);});
	for(int u=0;u<MAX_UNITS;++u) PublishApcOrbit(u,TPS);
	const float dt = 1.0f / (float)TPS;
	for(int u = 0; u < m_NumUnits; ++u)
	{
		// Every exit publishes an inactive plan when a native order, deploy,
		// death or pilot takeover returns ownership to the engine.
		struct Publish {
			AiDispatch* owner;int unit,tps;
			~Publish() {owner->PublishApcOrbit(unit,tps);}
		} publish{this,u,TPS};
		const Handle h = m_Unit[u];
		if((m_UnitRole[u] != ROLE_APC) || (h == 0) || !IsAround(h) || (GetTeamNum(h) != m_UnitTeam[u]))
		{
			m_ApcSeen[u] = 0;
			m_ApcMode[u] = APC_NATIVE;
			m_ApcRaid[u] = APC_RAID_NONE;
			continue;
		}
		// A craft a human is flying is never moved or ordered by the mission
		// DLL; an APC he has merely ordered follows the same rules as a
		// computer team's, so a stopped one circles instead of sitting still.
		if(IsPlayer(h))
		{
			m_ApcSeen[u] = 0;
			m_ApcMode[u] = APC_NATIVE;
			m_ApcDropped[u] = 0;
			m_ApcRaid[u] = APC_RAID_NONE;
			continue;
		}
		// Hunt on a human team's APC is the Air Raid. A craft already raiding
		// keeps its place while the engine catches up with our own order.
		const bool raidOrder = (GetCurrentCommand(h) == CMD_HUNT) && !m_TeamHasPlan[m_UnitTeam[u]];
		if(raidOrder && !((m_ApcRaid[u] == APC_RAID_ON) && ((m_ApcMode[u] == APC_HELD) ||
			(m_ApcMode[u] == APC_ATTACK) || (m_ApcMode[u] == APC_FLANK))))
		{
			m_ApcRaid[u] = APC_RAID_JOIN;
			m_ApcMode[u] = APC_NATIVE;
			m_ApcSeen[u] = 0;
			continue;
		}
		if(raidOrder)
		{
			m_ApcSeen[u] = 0;
			continue;
		}
		// The craft has put its soldiers down for one of our attacks: it takes
		// off again and goes back to circling, so the ground is only ever
		// touched for a drop. A deploy the player ordered is left alone.
		if(IsDeployed(h))
		{
			m_ApcSeen[u] = 0;
			// A raider that went to refill takes off again with a full load.
			if((m_ApcRaid[u] == APC_RAID_RELOAD) && (GetAmmo(h) >= kAPC_RAID_REARM) && IsIdle(h))
			{
				SetCommand(h, CMD_UNDEPLOY, 0);
				m_ApcRaid[u] = APC_RAID_ON;
				VrvLog("APC %d: refilled, back to raid squad %d", h, m_ApcSquad[u]);
				continue;
			}
			// A craft that stood on the ground when its assault began still
			// shows deployed while our Go To lifts it: that is the way up, not
			// the drop.
			if(((m_ApcMode[u] == APC_ATTACK) || (m_ApcMode[u] == APC_FLANK)) && (GetCurrentCommand(h) == CMD_GO))
				continue;
			// Down for our drop with the Go To still standing: the soldiers
			// stay aboard until the deploy order is given again.
			if(m_ApcDropped[u] && (GetCurrentCommand(h) == CMD_GO) && (((m_TurnCounter + u) % TPS) == 0))
			{
				DropApc(h, m_ApcTarget[u]);
				continue;
			}
			// The engine lands a craft whose Go To finishes, so an APC on an
			// attack approach may be down before the DLL issues its Deploy.
			// Either way the drop belongs to our attack and it goes back up.
			if(((m_ApcMode[u] == APC_ATTACK) || (m_ApcMode[u] == APC_FLANK)) && !m_ApcDropped[u])
			{
				m_ApcDropped[u] = 1;
				m_ApcPhase[u] = 0.0f;
			}
			m_ApcMode[u] = APC_NATIVE;
			// The ground is only a drop stop: the craft goes up once its
			// soldiers have fought (target down or m_ApcWaitSeconds), and
			// after kAPC_GROUND_SECONDS if none got out (seen in play: craft
			// that landed with nobody out sat there for good, ramps open).
			// m_ApcPhase, the orbit's, times it meanwhile.
			// Soldiers called back: those who cannot reach the craft (it
			// sits on a ledge above them, seen in play) are left to walk
			// home after kAPC_BOARD_SECONDS, and the craft takes off.
			if(m_ApcDropped[u] == APC_BOARDING)
			{
				m_ApcPhase[u] += dt;
				if(m_ApcPhase[u] >= kAPC_BOARD_SECONDS)
				{
					LiftApc(u);
					VrvLog("APC %d: soldiers did not board within %.0f s, takes off", h, kAPC_BOARD_SECONDS);
				}
				continue;
			}
			if(m_ApcDropped[u])
			{
				m_ApcPhase[u] += dt;
				// Its soldiers fight the target while it stands, and any enemy
				// still within kAPC_DROP_CLEAR after it, up to m_ApcWaitSeconds:
				// taking off calls them back aboard. A clear field: they board,
				// and the craft goes up to circle the spot (or raid on).
				const Handle target = m_ApcTarget[u];
				const bool fighting = (((target != 0) && IsAround(target) && IsAlive2(target)) ||
					(GetNearestEnemy(h, true, false, kAPC_DROP_CLEAR) != 0)) && (m_ApcPhase[u] < (float)m_ApcWaitSeconds);
				// Our drop's own attack keeps the craft busy; it ends with the fight.
				const bool ourAttack = (GetCurrentCommand(h) == CMD_ATTACK) && (GetCurrentWho(h) == target);
				if((GetAmmo(h) <= kOUT_OF_AMMO) && (IsIdle(h) || ourAttack) && !fighting)
				{
					SetCommand(h, CMD_UNDEPLOY, 0);
					m_ApcDropped[u] = APC_BOARDING;
					m_ApcPhase[u] = 0.0f;
				}
				else if((GetAmmo(h) > kOUT_OF_AMMO) && (m_ApcPhase[u] >= kAPC_GROUND_SECONDS))
				{
					// A craft with nobody to put down never answers Undeploy
					// (seen in play: Undeploy for minutes, still down); a Go To
					// lifts it. A raider flies on, any other wheels close by.
					LiftApc(u);
					VrvLog("APC %d: no drop after %.0f s on the ground, takes off", h, kAPC_GROUND_SECONDS);
				}
			}
			continue;
		}
		if(IsDeploying(h) || IsUnDeploying(h))
		{
			m_ApcSeen[u] = 0;
			continue;
		}
		if(m_ApcDropped[u] == APC_BOARDING)
			m_ApcDropped[u] = 0; // in the air again

		Vector pos;
		GetPosition(h, pos);
		const int command = GetCurrentCommand(h);

		// An assault is the one order that ends on the ground: round the
		// outer ring to this APC's own side, then in to its station and down.
		if((m_ApcMode[u] == APC_ATTACK) || (m_ApcMode[u] == APC_FLANK))
		{
			const Handle target = m_ApcTarget[u];
			if((target == 0) || !IsAround(target) || !IsAlive2(target))
			{
				// Nothing left to surround: a raider flies on to its squad's
				// next target, any other craft wheels where it is.
				m_ApcMode[u] = APC_NATIVE;
				m_ApcSeen[u] = 0;
				if((m_ApcRaid[u] == APC_RAID_ON) && (GetAmmo(h) > kOUT_OF_AMMO) && RaidNext(u))
					continue;
				if(command == CMD_GO)
					Stop(h, 0);
				continue;
			}
			const bool flank = m_ApcMode[u] == APC_FLANK;
			const Vector goal = flank ? Vector(m_ApcWaypoint[2 * u + 0], 0.0f, m_ApcWaypoint[2 * u + 1]) :
				Vector(m_ApcStation[2 * u + 0], 0.0f, m_ApcStation[2 * u + 1]);
			if(command == CMD_GO)
			{
				const Vector where = GetCurrentCommandWhere(h);
				const bool ownGoal = (fabsf(where.x - goal.x) <= 2.0f) && (fabsf(where.z - goal.z) <= 2.0f);
				if(!ownGoal)
				{
					m_ApcMode[u] = APC_NATIVE; // a new order replaced the assault
					m_ApcRaid[u] = APC_RAID_NONE;
				}
				else if(flank)
				{
					if(DistanceXZ(pos, goal) <= kAPC_FLANK_ARRIVE)
						FlankApc(u, pos);
				}
				else if(DistanceXZ(pos, goal) <= kAPC_DROP_ARRIVE)
				{
					DropApc(h, m_ApcTarget[u]);
					m_ApcDropped[u] = 1;
					m_ApcPhase[u] = 0.0f;
					m_ApcMode[u] = APC_NATIVE;
					VrvLog("APC %d: unloads at (%.0f, %.0f)", h, pos.x, pos.z);
				}
				else
				{
					// A target on the move takes its ring of stations with it.
					Vector at;
					GetPosition(target, at);
					const Vector station = ApcStation(u, at);
					if(DistanceXZ(station, goal) > kAPC_STATION_MOVED)
					{
						m_ApcStation[2 * u + 0] = station.x;
						m_ApcStation[2 * u + 1] = station.z;
						Goto(h, station, 0);
					}
				}
				m_ApcSeen[u] = 0;
				continue;
			}
			if((command == CMD_NONE) || (command == CMD_STOP))
			{
				// The Go To ended before the next leg was given: on the
				// station the craft unloads now, otherwise it flies on.
				if(!flank && (DistanceXZ(pos, goal) <= kAPC_DROP_ARRIVE))
				{
					DropApc(h, m_ApcTarget[u]);
					m_ApcDropped[u] = 1;
					m_ApcPhase[u] = 0.0f;
					m_ApcMode[u] = APC_NATIVE;
				}
				else
				{
					FlankApc(u, pos);
				}
				m_ApcSeen[u] = 0;
				continue;
			}
			m_ApcMode[u] = APC_NATIVE; // service, deploy, follow... take over
		}

		// A Go To is a place to hover over, never a place to land. The craft
		// is stopped short of the destination, before the engine starts its
		// landing, and the ordered point becomes the orbit anchor.
		if(command == CMD_GO)
		{
			m_ApcRaid[u] = APC_RAID_NONE; // the player's own Go To
			const Vector where = ApcGotoPoint(h, pos);
			const bool sameStation = (fabsf(where.x - m_ApcStation[2 * u + 0]) <= 1.0f) &&
				(fabsf(where.z - m_ApcStation[2 * u + 1]) <= 1.0f);
			// Our Stop has been sent and the engine has not caught up yet:
			// wait it out instead of sending the same order every turn.
			if(m_ApcMode[u] == APC_HELD)
			{
				if(sameStation)
				{
					m_ApcSeen[u] = 0;
					continue;
				}
				m_ApcMode[u] = APC_HOLD; // a new Go To replaced the held one
			}
			if((m_ApcMode[u] != APC_HOLD) || !sameStation)
			{
				m_ApcMode[u] = APC_HOLD;
				m_ApcStation[2 * u + 0] = where.x;
				m_ApcStation[2 * u + 1] = where.z;
			}
			if(DistanceXZ(pos, where) > kAPC_HOLD_STOP)
			{
				m_ApcSeen[u] = 0; // still flying there natively
				continue;
			}
			Stop(h, 0);
			m_ApcMode[u] = APC_HELD;
			m_ApcSeen[u] = 0;
			continue;
		}

		// Our drop is the APC's own attack on the target: left to the engine.
		if((command == CMD_ATTACK) && m_ApcDropped[u] && (GetCurrentWho(h) == m_ApcTarget[u]))
		{
			m_ApcSeen[u] = 0;
			continue;
		}
		// A hand-issued attack becomes the same assault from every side.
		if(command == CMD_ATTACK)
		{
			m_ApcRaid[u] = APC_RAID_NONE;
			const Handle target = GetCurrentWho(h);
			if((target != 0) && IsAround(target) && IsAlive2(target))
				StartApcAttack(u, target);
			else
				Stop(h, 0);
			m_ApcSeen[u] = 0;
			continue;
		}

		// Every other order (service, deploy, follow, hunt...) stays native.
		// A raider keeps its raid through its own stop, take-off, drop and
		// refill; any other order is the player's and ends the raid.
		if(command != CMD_NONE)
		{
			// An orbit writes velocity and yaw directly. Release both once when a
			// native order takes over, or Get Ammo can keep circling in place.
			if(m_ApcSeen[u])
			{
				Vector vel = GetVelocity(h);
				vel.x = vel.z = 0.0f;
				SetVelocity(h, vel);
				Vector omega = GetOmega(h);
				omega.y = 0.0f;
				SetOmega(h, omega);
			}
			m_ApcSeen[u] = 0;
			if((command != CMD_STOP) && (command != CMD_UNDEPLOY) && (command != CMD_DEPLOY) &&
				!((command == CMD_GET_RELOAD) && (m_ApcRaid[u] == APC_RAID_RELOAD)))
				m_ApcRaid[u] = APC_RAID_NONE;
			if(command != CMD_STOP) // the stop of a hold is ours
				m_ApcMode[u] = APC_NATIVE;
			continue;
		}
		if(!IsIdle(h))
		{
			m_ApcSeen[u] = 0;
			continue;
		}

		// On the ground the native process owns the craft; only a flying APC
		// circles.
		if((pos.y - TerrainFindFloor(pos.x, pos.z)) < 10.0f)
		{
			m_ApcSeen[u] = 0;
			continue;
		}

		// A raider with nothing to do, looked at when it comes free and then
		// once a second: on to the next target, or off to refill its
		// soldiers when none are left (that order again every ten seconds
		// while it waits empty in the air).
		if((m_ApcRaid[u] != APC_RAID_NONE) && (!m_ApcSeen[u] || (((m_TurnCounter + u) % TPS) == 0)))
		{
			const float load = GetAmmo(h);
			if((m_ApcRaid[u] == APC_RAID_RELOAD) && (load >= kAPC_RAID_REARM))
				m_ApcRaid[u] = APC_RAID_ON;
			if(load <= kOUT_OF_AMMO)
			{
				if((m_ApcRaid[u] == APC_RAID_ON) || (((m_TurnCounter + u) % (10 * TPS)) == 0))
				{
					SetCommand(h, CMD_GET_RELOAD, 0);
					m_ApcRaid[u] = APC_RAID_RELOAD;
					m_ApcSeen[u] = 0;
					VrvLog("APC %d: raid squad %d goes to refill its soldiers", h, m_ApcSquad[u]);
					continue;
				}
			}
			else if((m_ApcRaid[u] == APC_RAID_ON) && RaidNext(u))
			{
				m_ApcSeen[u] = 0;
				continue;
			}
		}
		if(!m_ApcSeen[u])
		{
			m_ApcSeen[u] = 1;
			m_ApcPhase[u] = (float)(m_TurnCounter % 628) * 0.01f + (float)(u % 8) * 0.78539816339f;
			float ax = pos.x, az = pos.z;
			if(((m_ApcMode[u] == APC_HOLD) || (m_ApcMode[u] == APC_HELD)) &&
				(DistanceXZ(pos, Vector(m_ApcStation[2 * u + 0], 0.0f, m_ApcStation[2 * u + 1])) <= kAPC_HOLD_STOP + kAPC_ORBIT_RADIUS))
			{
				// The craft was stopped on its own Go To: circle the ordered
				// point, not the spot where it happened to stop. A station left
				// behind by an order that no longer belongs to this craft is
				// too far away to pass this test and is ignored.
				ax = m_ApcStation[2 * u + 0];
				az = m_ApcStation[2 * u + 1];
			}
			m_ApcMode[u] = APC_NATIVE;
			// Join the nearest point other APCs already wheel over, on the
			// first ring nobody there flies; a full point is left alone.
			int flock = -1;
			float flockDistance = kAPC_FLOCK_JOIN;
			for(int v = 0; v < m_NumUnits; ++v)
			{
				if((v == u) || !m_ApcSeen[v] || (m_UnitRole[v] != ROLE_APC))
					continue;
				const float d = DistanceXZ(Vector(ax, 0.0f, az), Vector(m_ApcAnchor[2 * v + 0], 0.0f, m_ApcAnchor[2 * v + 1]));
				if(d <= flockDistance)
				{
					flock = v;
					flockDistance = d;
				}
			}
			int ring = 0;
			if(flock >= 0)
			{
				const float fx = m_ApcAnchor[2 * flock + 0], fz = m_ApcAnchor[2 * flock + 1];
				for(ring = 0; ring < kAPC_ORBIT_RINGS; ++ring)
				{
					bool used = false;
					for(int v = 0; (v < m_NumUnits) && !used; ++v)
						used = (v != u) && m_ApcSeen[v] && (m_UnitRole[v] == ROLE_APC) && (m_ApcRing[v] == ring) &&
							(fabsf(m_ApcAnchor[2 * v + 0] - fx) < 0.5f) && (fabsf(m_ApcAnchor[2 * v + 1] - fz) < 0.5f);
					if(!used)
						break;
				}
				if(ring < kAPC_ORBIT_RINGS)
				{
					ax = fx;
					az = fz;
				}
				else
				{
					ring = 0;
					flock = -1;
				}
			}
			m_ApcRing[u] = ring;
			m_ApcRadius[u] = kAPC_ORBIT_RADIUS + (float)ring * kAPC_ORBIT_RADIUS_STEP;
			const float ownRadius = m_ApcRadius[u];
			// A circle round a new point clears every other point's circles:
			// centres at least the two radii plus a gap apart. A few passes
			// settle a crowd instead of one push per neighbour.
			if(flock < 0)
				for(int pass = 0; pass < 4; ++pass)
					for(int v = 0; v < m_NumUnits; ++v)
					{
						if((v == u) || !m_ApcSeen[v] || (m_UnitRole[v] != ROLE_APC))
							continue;
						const float required = ownRadius + m_ApcRadius[v] + kAPC_CIRCLE_GAP;
						float dx = ax - m_ApcAnchor[2 * v + 0];
						float dz = az - m_ApcAnchor[2 * v + 1];
						float d = sqrtf(dx * dx + dz * dz);
						if(d >= required)
							continue;
						if(d < 0.01f)
						{
							dx = cosf((float)(u % 16) * 0.3926990817f);
							dz = sinf((float)(u % 16) * 0.3926990817f);
							d = 1.0f;
						}
						const float push = required - d;
						ax += dx / d * push;
						az += dz / d * push;
					}
			m_ApcAnchor[2 * u + 0] = ax;
			m_ApcAnchor[2 * u + 1] = az;
			VrvLog("APC %d: wheels over (%.0f, %.0f), ring %d (%.0f m)", h, ax, az, ring, ownRadius);
		}

		const float radius = m_ApcRadius[u];
		m_ApcPhase[u] += (kAPC_ORBIT_SPEED / radius) * dt;
		if(m_ApcPhase[u] > 6.28318530718f)
			m_ApcPhase[u] -= 6.28318530718f;

		PublishApcOrbit(u,TPS);
		FlyApcOrbit(h,m_OrbitSource[u],m_OrbitSource);
	}
	StartRaids();
}

// True when (Cmd, Who) on h is the APC controller's own order: an assault
// leg or station, the stop that holds a Go To in the air, the take-off after
// a drop, or the idle circle. The radio stays quiet for these.
bool AiDispatch::OwnsApcOrder(Handle h, int Cmd, Handle Who) const
{
	for(int u = 0; u < m_NumUnits; ++u)
	{
		if((m_Unit[u] != h) || (m_UnitRole[u] != ROLE_APC))
			continue;
		// A raider's refill and its take-off after it are the raid's own.
		if(((m_ApcRaid[u] == APC_RAID_RELOAD) && (Cmd == CMD_GET_RELOAD)) ||
			((m_ApcRaid[u] != APC_RAID_NONE) && (Cmd == CMD_UNDEPLOY)))
			return true;
		const int mode = m_ApcMode[u];
		if((mode == APC_FLANK) || (mode == APC_ATTACK))
		{
			if((Cmd == CMD_NONE) || (Cmd == CMD_STOP) || (Cmd == CMD_DEPLOY))
				return true;
			if(Cmd == CMD_GO)
			{
				const Vector where = GetCurrentCommandWhere(h);
				const float gx = (mode == APC_FLANK) ? m_ApcWaypoint[2 * u + 0] : m_ApcStation[2 * u + 0];
				const float gz = (mode == APC_FLANK) ? m_ApcWaypoint[2 * u + 1] : m_ApcStation[2 * u + 1];
				return (fabsf(where.x - gx) <= 2.0f) && (fabsf(where.z - gz) <= 2.0f);
			}
			return false;
		}
		if(mode == APC_HELD)
			return (Cmd == CMD_STOP) || (Cmd == CMD_NONE);
		if(m_ApcDropped[u] && ((Cmd == CMD_UNDEPLOY) || (Cmd == CMD_DEPLOY) || ((Cmd == CMD_ATTACK) && (Who == m_ApcTarget[u]))))
			return true;
		return m_ApcSeen[u] && (Cmd == CMD_NONE);
	}
	return false;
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

// A hurt unit falls back to its service bay, base, or away from attackers.
// Returns true while the craft is below kFALLBACK_HEALTH and disengaging.
bool AiDispatch::FallBack(int u)
{
	const Handle h = m_Unit[u];
	if((h == 0) || !IsAround(h) || (GetHealth(h) >= kFALLBACK_HEALTH))
		return false;
	const int cmd = GetCurrentCommand(h);
	if((cmd == CMD_GET_REPAIR) || (cmd == CMD_GET_RELOAD))
		return true;
	const int team = m_UnitTeam[u];
	Vector pos;
	GetPosition(h, pos);
	const Handle bay = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_SERVICE);
	if((bay != 0) && IsAround(bay) && IsAlive2(bay))
	{
		Vector bpos;
		GetPosition(bay, bpos);
		if(DistanceXZ(pos, bpos) <= 55.0f)
		{
			SetCommand(h, CMD_GET_REPAIR, 1);
			return true;
		}
		const bool headingBay = (cmd == CMD_GO) && (DistanceXZ(GetCurrentCommandWhere(h), bpos) <= 65.0f);
		if(!headingBay)
			Goto(h, GroundNear(bpos, 20.0f, 35.0f), 1);
		return true;
	}
	Handle home = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_RECYCLER);
	if((home == 0) || !IsAround(home))
		home = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_FACTORY);
	if((home != 0) && IsAround(home))
	{
		Vector base;
		GetPosition(home, base);
		if(DistanceXZ(pos, base) >= kHOME_DISTANCE)
		{
			const bool headingHome = (cmd == CMD_GO) && (DistanceXZ(GetCurrentCommandWhere(h), base) <= kHOME_DISTANCE + 30.0f);
			if(!headingHome)
				Goto(h, GroundNear(base, 35.0f, 55.0f), 1);
			return true;
		}
	}
	// Already near home or no home left: disengage 200 m away from the nearest enemy/shooter.
	Handle enemy = GetNearestEnemy(h, true, false, 280.0f);
	if(enemy == 0)
	{
		const Handle shooter = GetWhoShotMe(h);
		if((shooter != 0) && IsAround(shooter) && IsAlive2(shooter))
		{
			const int st = GetTeamNum(shooter);
			if((st > 0) && (st != team) && !IsTeamAllied(team, st))
				enemy = shooter;
		}
	}
	if((enemy != 0) && IsAround(enemy))
	{
		Vector epos;
		GetPosition(enemy, epos);
		const float dx = pos.x - epos.x, dz = pos.z - epos.z;
		const float len = sqrtf(dx * dx + dz * dz);
		if(len > 1.0f)
		{
			if(cmd == CMD_GO)
			{
				const Vector curGoal = GetCurrentCommandWhere(h);
				if(DistanceXZ(curGoal, epos) > DistanceXZ(pos, epos) + 50.0f && DistanceXZ(pos, curGoal) > 30.0f)
					return true;
			}
			const float tx = pos.x + (dx / len) * 200.0f;
			const float tz = pos.z + (dz / len) * 200.0f;
			const Vector away = SafeGroundNear(tx, tz, 55.0f);
			if(DistanceXZ(pos, away) > 30.0f)
			{
				Goto(h, away, 1);
				return true;
			}
		}
	}
	return false;
}

// Idle fighter: attack an enemy that is close (or fall back when hurt),
// else stay near the base.
void AiDispatch::ReactIdle(int u)
{
	const Handle h = m_Unit[u];
	if(WithdrawDry(h) || FallBack(u))
		return;
	const Handle enemy = PriorityEnemy(h, kREACT_RANGE);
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
	if(WithdrawDry(h) || OwnedElsewhere(h) || FallBack(u))
		return;
	const Handle guarded = m_UnitTarget[u];
	const int command = GetCurrentCommand(h);
	if((guarded == 0) || !IsAround(guarded) || ((command != CMD_DEFEND) && (command != CMD_FOLLOW)))
		return;
	for(int a = 0; a < MAX_ASSAULT; ++a)
		if(m_Assault[a] == guarded)
			return;
	const Handle enemy = PriorityEnemy(guarded, kREACT_RANGE);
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
			const Handle h = BuildObject(odf, team, SafeGroundNear(where, 30.0f, 60.0f));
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
	SetSkill(h, 3);
	m_UnitServiceChance[u] = 1.0f;
	m_UnitRepairRatio[u] = 0.40f;
	m_UnitFlags[u] = UNIT_CAN_REPAIR | UNIT_CAN_RELOAD;

	char config[64];
	if(m_TeamEnhanceWeapons[Team] && FindConfig(LeaderODF(Team), config, sizeof(config)))
	{
		const int diff = (m_TeamDifficulty[Team] >= 3) ? m_TeamDifficulty[Team] : 3;
		RandomizeWeapons(h, config, diff);
	}

	if(IsCommander)
	{
		m_TeamCommander[Team] = h;
		m_UnitRole[u] = ROLE_COMMANDER;
		LeaderLabel(u, label, sizeof(label));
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
	LeaderLabel(u, label, sizeof(label));
	SetObjectiveName(h, label);
	VrvLog("Team %d: %s joins", Team, label);
}

// The name over a commander ("Cmd. <team>") or a lieutenant ("Lt. <name>").
void AiDispatch::LeaderLabel(int u, char *Label, size_t Size) const
{
	const int team = m_UnitTeam[u];
	if(m_UnitRole[u] == ROLE_COMMANDER)
		sprintf_s(Label, Size, "Cmd. %s", TeamName(team));
	else
		sprintf_s(Label, Size, "Lt. %s", ((m_UnitName[u] > 0) && (m_UnitName[u] <= kNUM_LEADER_NAMES)) ?
			kLeaderNames[m_UnitName[u] - 1] : TeamName(team));
}

// A Scion leader lost its label in play: the commander showed the ODF's
// "Commander" (T-866, owner's game 13.11.2026). The engine's MorphTank state
// switches write the class unitName over the object's name (2.0.185:
// image+0x1664ec to the assault form, image+0x16614c back; SetObjectiveName
// writes the same field, GameObject+4), and the computer morphs its Scion
// craft in combat. The label is put back the turn it is lost; a morph comes
// on the same turn in every world, so the label does too.
void AiDispatch::KeepLeaderLabels(void)
{
	static int s_Logged = 0;
	for(int u = 0; u < m_NumUnits; ++u)
	{
		if((m_UnitRole[u] != ROLE_COMMANDER) && (m_UnitRole[u] != ROLE_LIEUTENANT))
			continue;
		const Handle h = m_Unit[u];
		if((h == 0) || !IsAround(h) || (GetTeamNum(h) != m_UnitTeam[u]))
			continue;
		char label[64];
		LeaderLabel(u, label, sizeof(label));
		const char *name = GetObjectiveName(h);
		if((name != NULL) && (strcmp(name, label) == 0))
			continue;
		if(s_Logged++ < 8)
			VrvLog("Team %d: %s lost its name ('%s'), put back", m_UnitTeam[u], label, (name != NULL) ? name : "");
		SetObjectiveName(h, label);
	}
}

// Ground-stall recovery of AI leaders. Native attack steering and legal Jet
// own movement; periodic sideways velocity writes fought the attack run.
bool AiDispatch::LeaderManeuver(int u, Handle FightTarget)
{
	const Handle h = m_Unit[u];
	const int TurnCounter = m_TurnCounter;
	Vector pos;
	GetPosition(h, pos);
	if(m_LeaderHandle[u] != h)
	{
		m_LeaderHandle[u] = h;
		m_LeaderAnchor[2 * u + 0] = pos.x;
		m_LeaderAnchor[2 * u + 1] = pos.z;
		m_LeaderAnchorTurn[u] = TurnCounter;
	}
	else
	{
		const float dx = pos.x - m_LeaderAnchor[2 * u + 0];
		const float dz = pos.z - m_LeaderAnchor[2 * u + 1];
		if((dx * dx + dz * dz) > (15.0f * 15.0f))
		{
			m_LeaderAnchor[2 * u + 0] = pos.x;
			m_LeaderAnchor[2 * u + 1] = pos.z;
			m_LeaderAnchorTurn[u] = TurnCounter;
		}
		else if((GetCurrentCommand(h) != CMD_NONE) && (FightTarget == 0) && ((TurnCounter - m_LeaderAnchorTurn[u]) >= 60))
		{
			// The caller replans/falls back. Legal Jet owns every new upward
			// impulse; a leader cannot bypass its cooldown with a free hop.
			m_LeaderAnchorTurn[u] = TurnCounter;
			return true;
		}
	}

	return false;
}

// A computer craft stuck on a cliff wall (seen in play on Wireless: two tanks
// sliding down a canyon wall and driving up it again toward the same point):
// no kUNSTICK_DISTANCE of progress for kUNSTICK_SECONDS under an order that
// moves it, on ground too steep to drive. A sampled downhill detour replaces
// the old free velocity hop; Jet decides separately whether a legal burn is
// useful. The saved anchors retain the recovery timing across loads/joins.
void AiDispatch::Unstick(int u, int TPS)
{
	const int role = m_UnitRole[u];
	if((role == ROLE_TURRET) || (role == ROLE_APC) || (role == ROLE_COMMANDER) || (role == ROLE_LIEUTENANT))
		return;
	const Handle h = m_Unit[u];
	if(IsPlayer(h))
		return;
	char objClass[64] = "";
	GetObjInfo(h, Get_GOClass, objClass);
	if(IsClass(objClass, "CLASS_WALKER"))
		return;
	Vector pos;
	GetPosition(h, pos);
	const float dx = pos.x - m_LeaderAnchor[2 * u + 0], dz = pos.z - m_LeaderAnchor[2 * u + 1];
	if((m_LeaderHandle[u] != h) || ((dx * dx + dz * dz) > kUNSTICK_DISTANCE * kUNSTICK_DISTANCE))
	{
		m_LeaderHandle[u] = h;
		m_LeaderAnchor[2 * u + 0] = pos.x;
		m_LeaderAnchor[2 * u + 1] = pos.z;
		m_LeaderAnchorTurn[u] = m_TurnCounter;
		return;
	}
	if((m_TurnCounter - m_LeaderAnchorTurn[u]) < kUNSTICK_SECONDS * TPS)
		return;
	const int command = GetCurrentCommand(h);
	// T-741: the owner saw an enemy scout turn in place, and which order drove
	// it is not known. A craft that has stood here this long and turns is
	// written down with its order and whether the tactics run it. Log only.
	const Vector omega = GetOmega(h);
	if(fabsf(omega.y) > kSPIN_OMEGA)
	{
		static int spins = 0;
		if(spins < 64)
		{
			++spins;
			const Vector where = GetCurrentCommandWhere(h);
			const float wx = where.x - pos.x, wz = where.z - pos.z;
			char odf[64] = "";
			GetObjInfo(h, Get_CFG, odf);
			VrvLog("Turns in place: team %d unit %d %s within %.0f m for %d s, turning %.0f deg/s; command %d, who %d, where %.0f m off%s",
				m_UnitTeam[u], h, odf, kUNSTICK_DISTANCE, (TPS > 0) ? (m_TurnCounter - m_LeaderAnchorTurn[u]) / TPS : 0,
				omega.y * 57.29578f, command, GetCurrentWho(h), sqrtf(wx * wx + wz * wz), OwnedElsewhere(h) ? ", run by the tactics" : "");
		}
	}
	// T-846: a craft sent for service with who 0 (CheckService, Escort,
	// other native jobs) that stood here this long waits for service that
	// never arrives: the owner's Scions turned on the spot for several minutes.
	// It is let go. One by its team's service bay is left to the engine.
	if(((command == CMD_GET_RELOAD) || (command == CMD_GET_REPAIR)) && (GetCurrentWho(h) == 0) && !OwnedElsewhere(h))
	{
		const Handle bay = GetObjectByTeamSlot(m_UnitTeam[u], DLL_TEAM_SLOT_SERVICE);
		Vector at = pos;
		if(bay != 0)
			GetPosition(bay, at);
		const float bx = at.x - pos.x, bz = at.z - pos.z;
		if((bay == 0) || ((bx * bx + bz * bz) > kSERVICE_BAY_REACH * kSERVICE_BAY_REACH))
		{
			Stop(h, 0);
			m_LeaderAnchorTurn[u] = m_TurnCounter;
			static int waits = 0;
			if(waits < 64)
			{
				++waits;
				VrvLog("Service wait: team %d unit %d (command %d, who 0) stood %d s for a service that did not come; let go",
					m_UnitTeam[u], h, command, kUNSTICK_SECONDS);
			}
			return;
		}
	}
	// A look-at never moves the craft (T-943): counting it as a travel order
	// hid a mortar bike parked on one from the stall check on slopes.
	const bool looking = (command == CMD_LOOK_AT);
	const bool moving = (command != CMD_NONE) && (command != CMD_STOP) && (command != CMD_DEPLOY) && (command != CMD_UNDEPLOY) &&
		(command != CMD_BUILD);
	// A parked look is timed here and never takes the slope detour below: the
	// engine plan parks mortar bikes on one for good, so a looker that stood
	// this long has to be given something to do or left alone.
	const int seconds = (TPS > 0) ? (m_TurnCounter - m_LeaderAnchorTurn[u]) / TPS : 0;
	if(looking)
	{
		if(!RestartStalledFight(u, pos, command, seconds))
			m_LeaderAnchorTurn[u] = m_TurnCounter;
		return;
	}
	// Waiting or fighting where it stands on driveable ground is no trouble,
	// unless it is a fight that stalled far from its target.
	if(!moving || IsFlatGround(pos.x, pos.z))
	{
		if(!moving || !RestartStalledFight(u, pos, command, seconds))
			m_LeaderAnchorTurn[u] = m_TurnCounter;
		return;
	}
	m_LeaderAnchorTurn[u] = m_TurnCounter;
	if(OwnedElsewhere(h)) return;
	vrv::aijet::Vec safe;
	if(!vrv::terrainescape::Find({pos.x,pos.y,pos.z},safe,
		[](float x,float z) {return TerrainFindFloor(x,z);})) return;
	Goto(h,Vector(safe.x,safe.y,safe.z),0);
	VrvLog("Unstick: team %d unit %d (command %d) leaves slope via checked ground (%.0f, %.0f); no free impulse",
		m_UnitTeam[u],h,command,safe.x,safe.z);
}

// A fight that stalled (seen in play 10.11.2026, SyncTrace of a Scion game):
// Warriors and Sentries under the plan's Attack stood 15-18 s on flat ground
// with the target 380-1200 m away, one pair with the player's scavenger
// 62-80 m off, and some turned in place. Called by Unstick() once a craft has
// made no kUNSTICK_DISTANCE of progress for kUNSTICK_SECONDS. Returns true
// while the stall is only being timed, so the anchor keeps its turn.
// A look-at is the plan's own mortar-bike order (2.0.185 keeps the craft on
// it for good, T-943): it never moves and never ends, so a looker that has
// stood this long answers a hostile in reach and lets a dead look go.
bool AiDispatch::RestartStalledFight(int u, const Vector &Pos, int Command, int Seconds)
{
	if((Command != CMD_ATTACK) && (Command != CMD_HUNT) && (Command != CMD_LOOK_AT))
		return false;
	const Handle h = m_Unit[u];
	const Vector vel = GetVelocity(h);
	if((vel.x * vel.x + vel.z * vel.z) > kSTALL_SPEED * kSTALL_SPEED)
		return false;
	const bool looking = (Command == CMD_LOOK_AT);
	const Handle who = GetCurrentWho(h);
	const bool haveWho = (who != 0) && IsAround(who);
	float whoDistance = -1.0f;
	if(haveWho)
	{
		Vector at;
		GetPosition(who, at);
		const float dx = at.x - Pos.x, dz = at.z - Pos.z;
		whoDistance = sqrtf(dx * dx + dz * dz);
		// A looked-at point is not a fight, so it never excuses the stall.
		if((whoDistance <= kSTALL_REACH) && !looking)
			return false; // fighting from where it stands
	}
	if(OwnedElsewhere(h))
		return false;
	const int team = m_UnitTeam[u];
	const Handle enemy = GetNearestEnemy(h, true, false, kREACT_RANGE);
	const char *how = NULL;
	Handle to = 0;
	// A parked looker takes any hostile in reach, seen or not, even the thing
	// it was told to look at: nothing else would ever give it a fight.
	if((enemy != 0) && (looking || ((enemy != who) && IsVisibleTo(enemy, team))))
	{
		to = enemy;
		how = "takes the enemy in reach";
	}
	else if((Command == CMD_ATTACK) && haveWho && (Seconds >= kSTALL_RESTART_SECONDS))
	{
		to = who;
		how = "is given its Attack again";
	}
	else if(looking && (!haveWho || (Seconds >= kSTALL_RESTART_SECONDS)))
	{
		// A look-at that lost its target, or stood this long with no enemy
		// in reach, would hold the mortar bike on command 28 for good.
		Stop(h, 0);
		static int lets = 0;
		if(lets < 96)
		{
			++lets;
			VrvLog("Look at: team %d unit %d stood %d s (%s); let go",
				team, h, Seconds, haveWho ? "no enemy in reach" : "target gone");
		}
		return false;
	}
	if((to == 0) && (Command == CMD_HUNT) && (Seconds >= kSTALL_RESTART_SECONDS))
	{
		// A computer hunter that stood still this long with no enemy in reach
		// is stuck in place; release it so the dispatcher can re-assign it.
		Stop(h, 0);
		return false;
	}
	if(to == 0)
		return Seconds < kSTALL_RESTART_SECONDS;
	Attack(h, to, 0);
	static int logged = 0;
	if(logged < 96)
	{
		++logged;
		VrvLog("Stalled fight: team %d unit %d (command %d) stood %d s, target %d at %.0f m; %s (%d)",
			team, h, Command, Seconds, who, whoDistance, how, to);
	}
	return false;
}

// Commander: attack an enemy within reach (switching to closer threats,
// repairing/falling back when hurt), else roam
// safe flat ground near the pools.
void AiDispatch::Commander(int u)
{
	const Handle h = m_Unit[u];
	const int team = m_UnitTeam[u];
	SetSkill(h, 3);
	const int command = GetCurrentCommand(h);
	if((command == CMD_GET_REPAIR) || (command == CMD_GET_RELOAD))
	{
		if(LeaderManeuver(u, 0))
			FallBack(u);
		return; // on the way to service; it fights again afterwards
	}
	if(WithdrawDry(h))
		return;

	const float health = GetHealth(h);
	const bool lowAmmo = (GetMaxAmmo(h) > 0) && (GetAmmo(h) <= kOUT_OF_AMMO);
	if((health < 0.40f) || lowAmmo)
	{
		const Handle bay = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_SERVICE);
		if(bay != 0)
		{
			SetCommand(h, (health < 0.40f) ? CMD_GET_REPAIR : CMD_GET_RELOAD, 0);
			return;
		}
		if((health < kFALLBACK_HEALTH) && FallBack(u))
			return;
	}

	const auto isPilot = [](Handle x) {
		char c[64] = "";
		return (x != 0) && GetObjInfo(x, Get_GOClass, c) && (strcmp(c, "CLASS_PERSON") == 0);
	};
	Handle enemy = PriorityEnemy(h, kREACT_RANGE);
	const Handle shooter = GetWhoShotMe(h);
	if((shooter != 0) && IsAround(shooter) && IsAlive2(shooter))
	{
		const int st = GetTeamNum(shooter);
		if((st > 0) && (st != team) && !IsTeamAllied(team, st))
		{
			Vector pos, spos;
			GetPosition(h, pos);
			GetPosition(shooter, spos);
			// Pilots are strictly lowest priority: never overwrite a non-pilot enemy with a pilot shooter.
			if((DistanceXZ(pos, spos) < kREACT_RANGE) && (!isPilot(shooter) || (enemy == 0)))
				enemy = shooter;
		}
	}

	if(enemy != 0)
	{
		if((health < kFALLBACK_HEALTH) && FallBack(u))
			return;
		const Handle curTarget = (command == CMD_ATTACK) ? GetCurrentWho(h) : 0;
		if((command != CMD_ATTACK) || (curTarget == 0) || !IsAround(curTarget) ||
			(isPilot(curTarget) && !isPilot(enemy)))
		{
			if((m_Taunt != NULL) && IsPlayer(enemy))
				m_Taunt(TeamName(team));
			Attack(h, enemy, 0);
		}
		else if(curTarget != enemy)
		{
			Vector pos, epos, cpos;
			GetPosition(h, pos);
			GetPosition(enemy, epos);
			GetPosition(curTarget, cpos);
			if(DistanceXZ(pos, epos) < 0.65f * DistanceXZ(pos, cpos))
				Attack(h, enemy, 0);
		}
		LeaderManeuver(u, enemy);
		return;
	}

	if(LeaderManeuver(u, (command == CMD_ATTACK) ? GetCurrentWho(h) : 0))
	{
		Vector where;
		if(PoolToRoam(team, where))
			Goto(h, where, 0);
		else
			Leash(u);
		return;
	}
	if(!IsIdle(h))
		return;
	Vector where;
	if(PoolToRoam(team, where))
		Goto(h, where, 0);
}

// Lieutenant: attack an enemy within reach (fall back when hurt), defend the
// commander now and then, else roam the pools.
void AiDispatch::Lieutenant(int u)
{
	const Handle h = m_Unit[u];
	const int team = m_UnitTeam[u];
	SetSkill(h, 3);
	const int command = GetCurrentCommand(h);
	if((command == CMD_GET_REPAIR) || (command == CMD_GET_RELOAD))
	{
		if(LeaderManeuver(u, 0))
			FallBack(u);
		return;
	}
	if(WithdrawDry(h) || FallBack(u))
		return;
	const Handle enemy = PriorityEnemy(h, kREACT_RANGE);
	if(enemy != 0)
	{
		if(FallBack(u))
			return;
		if(command != CMD_ATTACK)
			Attack(h, enemy, 0);
		LeaderManeuver(u, enemy);
		return;
	}
	if(LeaderManeuver(u, 0))
	{
		Vector where;
		if(PoolToRoam(team, where))
			Goto(h, where, 0);
		return;
	}
	if(!IsIdle(h))
		return;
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

// A pool for a leader to roam to: a random one away from enemy bases, on
// flat ground away from canyon cliff walls.
bool AiDispatch::PoolToRoam(int Team, Vector &Where)
{
	int pools[MAX_POOLS];
	const int numPools = SafePools(Team, pools);
	if(numPools == 0)
		return false;
	GetPosition(m_Pools[pools[RandomIndex(numPools)]], Where);
	Where = SafeGroundNear(Where, 24.0f, 45.0f);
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
	const Vector wanted = SafeGroundNear(Where, 15.0f, 35.0f);
	return UnitDefense::ReachableGround(pos,wanted,Where);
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

// A hunter between dispatches: it looks all around itself instead of
// driving past enemies to its scrap or its far target, and hunts on as soon
// as it is idle.
void AiDispatch::HuntLook(int u)
{
	const Handle h = m_Unit[u];
	if(OwnedElsewhere(h) || WithdrawDry(h) || FallBack(u))
		return;
	if(IsIdle(h))
	{
		OrderUnit(u);
		return;
	}
	const Handle enemy = PriorityEnemy(h, kHUNT_SCAN_RANGE);
	if(enemy == 0)
		return;
	Vector pos, epos;
	GetPosition(h, pos);
	GetPosition(enemy, epos);
	if(GetCurrentCommand(h) == CMD_ATTACK)
	{
		const Handle target = GetCurrentWho(h);
		if(target == enemy)
			return;
		if((target != 0) && IsAround(target))
		{
			Vector tpos;
			GetPosition(target, tpos);
			if(DistanceXZ(pos, epos) >= kHUNT_SWITCH_SHARE * DistanceXZ(pos, tpos))
				return;
		}
	}
	Attack(h, enemy, 1);
	VrvLog("Hunt: team %d unit %d attacks %d on its way (%.0f m)", m_UnitTeam[u], h, enemy, DistanceXZ(pos, epos));
}

// Hunt: a random piece of scrap, or the best-ranked enemy when there is none.
// T-1104: the hunter drives to the ground beside the scrap, never at the piece
// itself. A Goto on the scrap object made that loose scrap the object of a
// combat craft's order, and on Phazon the computers' scouts went straight at
// single pieces (5-scrap npscr1 among them), which reads as attacking them.
void AiDispatch::Hunt(int u)
{
	const Handle h = m_Unit[u];
	const Handle scrap = RandomScrap();
	if(scrap != 0)
	{
		Vector where;
		GetPosition(scrap, where);
		Goto(h, SafeGroundNear(where, kHUNT_SCRAP_MIN, kHUNT_SCRAP_MAX), 1);
		return;
	}
	const Handle enemy = PriorityEnemy(h, 5000.0f);
	if(enemy != 0)
		Attack(h, enemy, 1);
}

bool AiDispatch::GotoTurret(int u, const Vector &Wanted)
{
	Vector from, place;
	GetPosition(m_Unit[u],from);
	if(!UnitDefense::ReachableGround(from,Wanted,place)) return false;
	Goto(m_Unit[u],place,0);
	m_TurretGoal[2*u+0]=place.x; m_TurretGoal[2*u+1]=place.z; m_TurretGoalSet[u]=1;
	return true;
}

// Under fire or with an enemy close while driving (see kTURRET_STOP_RANGE):
// the turret stops to fight there, and once the fight is over it drives on
// to the place it was going to. True while it fights (nothing else to do).
bool AiDispatch::TurretUnderFire(int u, int TPS)
{
	const Handle h = m_Unit[u];
	const int team = m_UnitTeam[u];
	const int command = GetCurrentCommand(h);
	const float shot = GetLastEnemyShot(h);
	const bool hit = shot > m_TurretShot[u];
	m_TurretShot[u] = shot;
	Vector pos;
	GetPosition(h, pos);
	const auto isPilot = [](Handle x) {
		char c[64] = "";
		return (x != 0) && GetObjInfo(x, Get_GOClass, c) && (strcmp(c, "CLASS_PERSON") == 0);
	};
	const Handle shooter = hit ? GetWhoShotMe(h) : 0;
	const int shooterTeam = (shooter != 0) ? GetTeamNum(shooter) : 0;
	const bool hostileShooter = (shooter != 0) && IsAround(shooter) && IsAlive2(shooter) &&
		(shooterTeam > 0) && (shooterTeam != team) && !IsTeamAllied(team, shooterTeam);
	const bool shooterIsPilot = hostileShooter && isPilot(shooter);

	if(m_TurretFight[u] != 0)
	{
		// Another order (the AIP's or a player's) ends our fight.
		if((command != CMD_ATTACK) && (command != CMD_NONE) && (command != CMD_STOP) &&
			(command != CMD_DEPLOY) && (command != CMD_UNDEPLOY))
		{
			m_TurretFight[u] = 0;
			return false;
		}
		Handle foe = m_TurretFight[u];
		const int foeTeam = IsAround(foe) ? GetTeamNum(foe) : 0;
		bool live = IsAround(foe) && IsAlive2(foe) && (foeTeam > 0) && (foeTeam != team) && !IsTeamAllied(team, foeTeam);
		Vector at;
		if(live)
		{
			GetPosition(foe, at);
			live = DistanceXZ(pos, at) <= kTURRET_LEAVE_RANGE;
		}
		// Preempt a pilot target immediately if any non-pilot enemy enters reach.
		if(live && isPilot(foe))
		{
			const Handle nonPilot = GetNearestEnemy(h, true, false, kTURRET_GUN_REACH);
			if(nonPilot != 0)
			{
				foe = nonPilot;
				m_TurretFight[u] = foe;
				Attack(h, foe, 1);
			}
		}
		// A newer shooter in reach takes over from a foe that is gone (preferring non-pilot enemies).
		if(!live && hostileShooter)
		{
			const Handle nonPilot = shooterIsPilot ? GetNearestEnemy(h, true, false, kTURRET_GUN_REACH) : 0;
			if(nonPilot != 0)
			{
				foe = nonPilot;
				live = true;
				m_TurretFight[u] = foe;
				Attack(h, foe, 1);
			}
			else
			{
				Vector spos;
				GetPosition(shooter, spos);
				if(DistanceXZ(pos, spos) <= kTURRET_GUN_REACH)
				{
					foe = shooter;
					live = true;
					m_TurretFight[u] = foe;
					Attack(h, foe, 1);
				}
			}
		}
		// The longest fight ends only once nobody has hit it for a while.
		const bool quiet = (GetTime() - shot) >= (float)kTURRET_QUIET_SECONDS;
		const bool longest = (m_TurnCounter - m_TurretFightTurn[u]) >= kTURRET_FIGHT_MAX_SECONDS * TPS;
		if(live && !(longest && quiet))
			return true;
		// Over: on to the place it was going to.
		m_TurretFight[u] = 0;
		if(m_TurretGoalSet[u])
		{
			Goto(h, Vector(m_TurretGoal[2 * u + 0], TerrainFindFloor(m_TurretGoal[2 * u + 0], m_TurretGoal[2 * u + 1]), m_TurretGoal[2 * u + 1]), 0);
			VrvLog("CPU turret %d: fight over, drives on to (%.0f, %.0f)", h, m_TurretGoal[2 * u + 0], m_TurretGoal[2 * u + 1]);
		}
		else
			Stop(h, 0);
		return true;
	}

	if(command != CMD_GO)
		return false;
	Handle enemy = 0;
	if(hostileShooter && !shooterIsPilot)
		enemy = shooter;
	if(enemy == 0)
		enemy = GetNearestEnemy(h, true, false, kTURRET_STOP_RANGE);
	if((enemy == 0) && shooterIsPilot)
		enemy = shooter;
	if(enemy == 0)
		return false;
	// Remember where it was going (the AIP's own Go To included).
	Vector wanted = GetCurrentCommandWhere(h);
	const Handle target = GetCurrentWho(h);
	if((target != 0) && IsAround(target))
		GetPosition(target, wanted);
	m_TurretGoal[2 * u + 0] = wanted.x;
	m_TurretGoal[2 * u + 1] = wanted.z;
	m_TurretGoalSet[u] = 1;
	Vector at;
	GetPosition(enemy, at);
	if(DistanceXZ(pos, at) <= kTURRET_GUN_REACH)
		Attack(h, enemy, 1);
	else
		Stop(h, 1); // deploys by itself and fires at what comes into reach
	m_TurretFight[u] = enemy;
	m_TurretFightTurn[u] = m_TurnCounter;
	VrvLog("CPU turret %d: %s on its way, stops to fight %d (%.0f m)", h, hostileShooter ? "hit" : "enemy close", enemy, DistanceXZ(pos, at));
	return true;
}

// The sonic cannon morphs into the sonic wave, which does no damage at all;
// it only pushes craft away. The engine's MorphTankAttack morphs for any
// "assault" target, buildings first (seen in play: Scion craft waving at a
// base for nothing). A computer craft that carries one stays unmorphed,
// except to push a heavy ground craft (assault and rocket tanks, other
// tracked craft) close by. Our morph order breaks its attack off; the
// attack is given again once the morph is done.
static const float kSONIC_WAVE_RANGE = 110.0f;

static bool CarriesSonic(Handle h)
{
	for(int w = 0; w < 5; ++w)
	{
		char odf[64] = "";
		if(!GetObjInfo(h, static_cast<ObjectInfoType>(Get_Weapon0ODF + w), odf) || !odf[0])
			continue;
		if(_strnicmp(odf, "gsonic", 6) == 0)
			return true;
		const CachedODFInfo *info = GetCachedODFInfo(odf);
		for(int c = 0; (info != NULL) && info->exists && (c < info->numClassLabels); ++c)
			if(_strnicmp(info->classChain[c], "gsonic", 6) == 0)
				return true;
	}
	return false;
}

static bool CarriesArc(Handle h)
{
	for(int w = 0; w < 5; ++w)
	{
		char odf[64] = "";
		if(!GetObjInfo(h, static_cast<ObjectInfoType>(Get_Weapon0ODF + w), odf) || !odf[0])
			continue;
		if(vrv::arcnomorph::IsArcWeaponOdf(odf))
			return true;
		const CachedODFInfo *info = GetCachedODFInfo(odf);
		for(int c = 0; (info != NULL) && info->exists && (c < info->numClassLabels); ++c)
			if(vrv::arcnomorph::IsArcWeaponOdf(info->classChain[c]))
				return true;
	}
	return false;
}

void AiDispatch::SonicMorph(int u)
{
	const Handle h = m_Unit[u];
	const int team = m_UnitTeam[u];
	if(IsPlayer(h))
	{
		m_MorphTarget[u] = 0;
		return;
	}
	char cls[64] = "";
	GetObjInfo(h, Get_GOClass, cls);
	if(!IsClass(cls, "CLASS_MORPHTANK") || !CarriesSonic(h) || CarriesArc(h))
		return;
	const int command = GetCurrentCommand(h);
	if((command == CMD_MORPH_SETDEPLOYED) || (command == CMD_MORPH_SETUNDEPLOYED))
		return; // morphing
	const int priority = OwnedElsewhere(h) ? 1 : 0;
	// Our morph order is done: back on the target it broke off.
	const Handle resume = m_MorphTarget[u];
	m_MorphTarget[u] = 0;
	if((resume != 0) && ((command == CMD_NONE) || (command == CMD_STOP)) && IsAround(resume) && IsAlive2(resume))
	{
		Attack(h, resume, priority);
		return;
	}
	const Handle target = (command == CMD_ATTACK) ? GetCurrentWho(h) : GetTarget(h);
	bool heavy = false;
	if((target != 0) && IsAround(target) && IsAlive2(target))
	{
		const int other = GetTeamNum(target);
		char targetClass[64] = "";
		GetObjInfo(target, Get_GOClass, targetClass);
		Vector at, me;
		GetPosition(target, at);
		GetPosition(h, me);
		heavy = (other > 0) && (other != team) && !IsTeamAllied(team, other) &&
			(IsClass(targetClass, "CLASS_ASSAULTTANK") || IsClass(targetClass, "CLASS_TRACKEDVEHICLE")) &&
			(DistanceXZ(me, at) <= kSONIC_WAVE_RANGE);
	}
	const bool waving = IsDeployed(h);
	if(waving && !heavy)
	{
		SetCommand(h, CMD_MORPH_SETUNDEPLOYED, priority);
		m_MorphTarget[u] = (command == CMD_ATTACK) ? target : 0;
		VrvLog("CPU sonic %d: no wave at %d, back to the cannon", h, target);
	}
	else if(!waving && heavy && (command == CMD_ATTACK))
	{
		SetCommand(h, CMD_MORPH_SETDEPLOYED, priority);
		m_MorphTarget[u] = target;
		VrvLog("CPU sonic %d: waves heavy craft %d away", h, target);
	}
}

// A turret's Go To (ours, the AIP's or native) is checked once, from where
// the turret is when it is first seen: the straight line from a point on
// the way is no route (seen in play: destinations accepted at the start
// were rejected mid-route and the turret re-planned again and again).
void AiDispatch::CheckTurretTerrain(int u)
{
	const Handle h = m_Unit[u];
	if(GetCurrentCommand(h) != CMD_GO) return;
	Vector from, place;
	GetPosition(h,from);
	const Handle target = GetCurrentWho(h);
	Vector wanted = GetCurrentCommandWhere(h);
	if(target && IsAround(target)) GetPosition(target,wanted);
	if(m_TurretGoalSet[u] && (fabsf(wanted.x-m_TurretGoal[2*u+0])<=2.0f) && (fabsf(wanted.z-m_TurretGoal[2*u+1])<=2.0f)) return;
	if(UnitDefense::ReachableGround(from,wanted,place) && DistanceXZ(place,wanted)<1.0f)
	{
		m_TurretGoal[2*u+0]=wanted.x; m_TurretGoal[2*u+1]=wanted.z; m_TurretGoalSet[u]=1;
		return;
	}
	m_TurretGoalSet[u]=0;
	Stop(h,0);
	m_UnitIdleChecks[u] = 0;
	MoveTurret(u);
	VrvLog("CPU turret %d: rejected cliff or map-edge destination (%.0f, %.0f)",h,wanted.x,wanted.z);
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
		GotoTurret(u,where);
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
		if(!GotoTurret(u,GroundNear(where,40.0f,100.0f))) Stop(h,0);
		return;
	}
	case 1:
	{
		const Handle scrap = RandomScrap();
		if(scrap == 0)
			return;
		GetPosition(scrap, where);
		if(!GotoTurret(u,GroundNear(where,10.0f,40.0f))) Stop(h,0);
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
		if(!GotoTurret(u,GroundNear(where,150.0f,250.0f)))
		{
			const Handle base = GetObjectByTeamSlot(team,DLL_TEAM_SLOT_RECYCLER);
			if(base && IsAround(base))
			{
				GetPosition(base,where);
				if(GotoTurret(u,GroundNear(where,40.0f,100.0f))) return;
			}
			Stop(h,0);
		}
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

	const float ammo = (GetMaxAmmo(h) > 0.0f) ? GetAmmo(h) : 1.0f;
	if((m_UnitFlags[u] & UNIT_CAN_REPAIR) && (GetHealth(h) < m_UnitRepairRatio[u]))
	{
		VrvLog("Dispatch: team %d unit %d (hp %.0f%%, ammo %.0f%%) goes for repair", m_UnitTeam[u], h, 100.0f * GetHealth(h), 100.0f * ammo);
		SetCommand(h, CMD_GET_REPAIR, 1);
	}
	else if((m_UnitFlags[u] & UNIT_CAN_RELOAD) && (GetAmmo(h) <= kOUT_OF_AMMO))
	{
		VrvLog("Dispatch: team %d unit %d (hp %.0f%%, ammo %.0f%%) goes for ammo", m_UnitTeam[u], h, 100.0f * GetHealth(h), 100.0f * ammo);
		SetCommand(h, CMD_GET_RELOAD, 1);
	}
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

	MoveApcs(TPS);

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

	// A leader's morph renames it; the label comes back the same turn (T-866).
	KeepLeaderLabels();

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

	if((TPS > 0) && ((m_TurnCounter % TPS) == 0))
		for(int u = 0; u < m_NumUnits; ++u)
		{
			if((m_Unit[u] != 0) && IsAround(m_Unit[u]) && (GetTeamNum(m_Unit[u]) == m_UnitTeam[u]) && (m_UnitRole[u] != ROLE_TURRET) &&
				(m_UnitRole[u] != ROLE_APC))
			{
				SonicMorph(u);
				Unstick(u, TPS);
			}
			if((m_UnitRole[u] == ROLE_HUNT) && (m_Unit[u] != 0) && IsAround(m_Unit[u]) && (GetTeamNum(m_Unit[u]) == m_UnitTeam[u]) &&
				!OwnedElsewhere(m_Unit[u]))
				HuntLook(u);
			else if(m_UnitRole[u] == ROLE_TURRET && m_Unit[u] && IsAround(m_Unit[u]) && GetTeamNum(m_Unit[u]) == m_UnitTeam[u])
			{
				// On a Defend post the defender runs it, fights on the way included.
				if(Defended(m_Unit[u]))
					m_TurretFight[u] = 0;
				else if(!TurretUnderFire(u, TPS))
					CheckTurretTerrain(u);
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

		// CpuTactics runs this unit (a raid, patrol, ambush or build).
		if(OwnedElsewhere(h))
			continue;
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
			// A Defend post of the base (as the player's turrets get), held
			// until another order comes; the old wandering only without one
			// (seen in play: turrets moving a few metres again and again).
			if(Defended(h))
			{
				m_UnitIdleChecks[u] = 0;
				break;
			}
			// One look for a post each time it stands idle anew, and again
			// from where MoveTurret takes it: a turret no post would take
			// was tried every dispatch, four depths with their route
			// checks each time, and refused the same every 10 s (VRV.log,
			// test_1.sav: 59 refusals in 200 s on every machine).
			if(idle && (m_TurretFight[u] == 0) && (m_UnitIdleChecks[u] == 0) && Defend(h))
			{
				m_UnitIdleChecks[u] = 0;
				m_TurretGoalSet[u] = 0;
				break;
			}
			m_UnitIdleChecks[u] = (idle && (m_TurretFight[u] == 0)) ? (m_UnitIdleChecks[u] + 1) : 0;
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
	memset(m_TeamEnhanceWeapons,0,sizeof(m_TeamEnhanceWeapons));
	m_EnhanceWeaponsOption = false;
	if(missionSave)
		return true;
	// A save without SaveApcs() data: the first idle turn recaptures the
	// circles. LoadApcs() replaces this when the block is there.
	m_ApcWaitSeconds = APC_WAIT_DEFAULT;
	memset(m_LeaderHandle, 0, sizeof(m_LeaderHandle));
	memset(m_TurretGoalSet, 0, sizeof(m_TurretGoalSet));
	memset(m_TurretFight, 0, sizeof(m_TurretFight));
	memset(m_MorphTarget, 0, sizeof(m_MorphTarget));
	m_TacticsFollow = false;
	m_MinesFollow = false;
	memset(m_ApcSeen, 0, sizeof(m_ApcSeen));
	memset(m_ApcMode, 0, sizeof(m_ApcMode));
	memset(m_ApcTarget, 0, sizeof(m_ApcTarget));
	memset(m_ApcDropped, 0, sizeof(m_ApcDropped));
	memset(m_ApcRing, 0, sizeof(m_ApcRing));
	memset(m_ApcRaid, 0, sizeof(m_ApcRaid));
	memset(m_ApcSquad, 0, sizeof(m_ApcSquad));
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

// The APC block: the same field list writes and reads it. A network join
// gets exactly the circles and assaults the other machines fly.
template<class T>
static bool TransferApcField(bool Loading, T *Data, int Count)
{
	return Loading ? Read(Data, Count) : Write(Data, Count);
}

bool AiDispatch::TransferApcs(bool Loading)
{
	bool ret = TransferApcField(Loading, m_ApcAnchor, 2 * MAX_UNITS);
	ret = ret && TransferApcField(Loading, m_ApcPhase, MAX_UNITS);
	ret = ret && TransferApcField(Loading, m_ApcRadius, MAX_UNITS);
	ret = ret && TransferApcField(Loading, m_ApcStation, 2 * MAX_UNITS);
	ret = ret && TransferApcField(Loading, m_ApcBearing, MAX_UNITS);
	ret = ret && TransferApcField(Loading, m_ApcWaypoint, 2 * MAX_UNITS);
	ret = ret && TransferApcField(Loading, m_ApcSeen, MAX_UNITS);
	ret = ret && TransferApcField(Loading, m_ApcMode, MAX_UNITS);
	ret = ret && TransferApcField(Loading, m_ApcDropped, MAX_UNITS);
	ret = ret && TransferApcField(Loading, m_ApcRing, MAX_UNITS);
	ret = ret && TransferApcField(Loading, m_ApcTarget, MAX_UNITS);
	return ret;
}

// The block's leading count: MAX_UNITS alone before Air Raid, with this tag
// added when the raid state follows the fields above, and with the wait tag
// when the ground wait after a drop follows the raid state.
static const int kAPC_BLOCK_RAID = 0x52410000; // "RA"
static const int kAPC_BLOCK_WAIT = 0x57410000; // "WA"
static const int kAPC_BLOCK_LEAD = 0x444C0000; // "LD": leader anchors and turret goals follow the wait
static const int kAPC_BLOCK_TACT = 0x43540000; // "TC": LD, the turret fights, then CpuTactics' block
static const int kAPC_BLOCK_MORPH = 0x44540000; // "TD": TC with the sonic morph targets before CpuTactics' block
static const int kAPC_BLOCK_WEAPONS = 0x45540000; // "TE": TD plus opt-in AI starting weapon policy
static const int kAPC_BLOCK_OPTION = 0x46540000; // "TF": TE plus the player's Enhance AI weapons switch (T-739)
static const int kAPC_BLOCK_MINES = 0x47540000; // "TG": TF, then the idle mine planner's block before the tactics (T-335)

bool AiDispatch::SaveApcs(void)
{
	int count = MAX_UNITS + kAPC_BLOCK_MINES;
	return Write(&count, 1) && TransferApcs(false) &&
		TransferApcField(false, m_ApcRaid, MAX_UNITS) && TransferApcField(false, m_ApcSquad, MAX_UNITS) &&
		Write(&m_ApcWaitSeconds, 1) && TransferLeads(false) && TransferTurretFights(false) &&
		TransferApcField(false, m_MorphTarget, MAX_UNITS) && Write(m_TeamEnhanceWeapons,MAX_TEAMS) &&
		Write(&m_EnhanceWeaponsOption,1);
}

bool AiDispatch::TransferTurretFights(bool Loading)
{
	bool ret = TransferApcField(Loading, m_TurretFight, MAX_UNITS);
	ret = ret && TransferApcField(Loading, m_TurretShot, MAX_UNITS);
	ret = ret && TransferApcField(Loading, m_TurretFightTurn, MAX_UNITS);
	return ret;
}

bool AiDispatch::TransferLeads(bool Loading)
{
	bool ret = TransferApcField(Loading, m_LeaderHandle, MAX_UNITS);
	ret = ret && TransferApcField(Loading, m_LeaderAnchor, 2 * MAX_UNITS);
	ret = ret && TransferApcField(Loading, m_LeaderAnchorTurn, MAX_UNITS);
	ret = ret && TransferApcField(Loading, m_TurretGoal, 2 * MAX_UNITS);
	ret = ret && TransferApcField(Loading, m_TurretGoalSet, MAX_UNITS);
	return ret;
}

bool AiDispatch::LoadApcs(void)
{
	int count = 0;
	if(!Read(&count, 1) || ((count != MAX_UNITS) && (count != MAX_UNITS + kAPC_BLOCK_RAID) &&
		(count != MAX_UNITS + kAPC_BLOCK_WAIT) && (count != MAX_UNITS + kAPC_BLOCK_LEAD) &&
		(count != MAX_UNITS + kAPC_BLOCK_TACT) && (count != MAX_UNITS + kAPC_BLOCK_MORPH) &&
		(count != MAX_UNITS + kAPC_BLOCK_WEAPONS) && (count != MAX_UNITS + kAPC_BLOCK_OPTION) &&
		(count != MAX_UNITS + kAPC_BLOCK_MINES)) || !TransferApcs(true))
		return false;
	m_MinesFollow = count == MAX_UNITS + kAPC_BLOCK_MINES;
	const bool option = count == MAX_UNITS + kAPC_BLOCK_OPTION || m_MinesFollow;
	const bool weapons = count == MAX_UNITS + kAPC_BLOCK_WEAPONS || option;
	const bool morphs = count == MAX_UNITS + kAPC_BLOCK_MORPH || weapons;
	m_TacticsFollow = (count == MAX_UNITS + kAPC_BLOCK_TACT) || morphs;
	const bool leads = (count == MAX_UNITS + kAPC_BLOCK_LEAD) || m_TacticsFollow;
	// A block from before Air Raid: no craft is raiding.
	memset(m_ApcRaid, 0, sizeof(m_ApcRaid));
	memset(m_ApcSquad, 0, sizeof(m_ApcSquad));
	if((count != MAX_UNITS) &&
		!(TransferApcField(true, m_ApcRaid, MAX_UNITS) && TransferApcField(true, m_ApcSquad, MAX_UNITS)))
		return false;
	// A block from before the wait setting: the default wait.
	m_ApcWaitSeconds = APC_WAIT_DEFAULT;
	if(((count == MAX_UNITS + kAPC_BLOCK_WAIT) || leads) && (!Read(&m_ApcWaitSeconds, 1) ||
		(m_ApcWaitSeconds < APC_WAIT_MIN) || (m_ApcWaitSeconds > APC_WAIT_MAX)))
		return false;
	// A block from before: leaders take a fresh anchor and turret orders are
	// checked again, from where the craft stand now.
	memset(m_LeaderHandle, 0, sizeof(m_LeaderHandle));
	memset(m_LeaderAnchor, 0, sizeof(m_LeaderAnchor));
	memset(m_TurretGoal, 0, sizeof(m_TurretGoal));
	memset(m_TurretGoalSet, 0, sizeof(m_TurretGoalSet));
	memset(m_TurretFight, 0, sizeof(m_TurretFight));
	memset(m_TurretFightTurn, 0, sizeof(m_TurretFightTurn));
	if(leads && !TransferLeads(true))
		return false;
	// Older blocks: hits from before the load are not new hits.
	for(int u = 0; u < MAX_UNITS; ++u)
		m_TurretShot[u] = ((u < m_NumUnits) && (m_Unit[u] != 0)) ? 1.0e30f : 0.0f;
	if(m_TacticsFollow && !TransferTurretFights(true))
		return false;
	// A block from before: no morph order of ours is under way.
	memset(m_MorphTarget, 0, sizeof(m_MorphTarget));
	if(morphs && !TransferApcField(true, m_MorphTarget, MAX_UNITS))
		return false;
	memset(m_TeamEnhanceWeapons,0,sizeof(m_TeamEnhanceWeapons));
	if(weapons && !Read(m_TeamEnhanceWeapons,MAX_TEAMS)) return false;
	// A block from before the switch (TE and older): off, as it was in that game.
	m_EnhanceWeaponsOption = false;
	if(option && !Read(&m_EnhanceWeaponsOption,1)) return false;
	// Values out of range are cleared, never a reason to refuse the save: a
	// slot holding stale memory (unused, or written by a build that did not
	// clear it) only loses its circle, which the next idle turn takes again.
	int cleared = 0;
	for(int u = 0; u < MAX_UNITS; ++u)
	{
		bool bad = !(fabsf(m_LeaderAnchor[2 * u]) < 1.0e7f) || !(fabsf(m_LeaderAnchor[2 * u + 1]) < 1.0e7f) ||
			!(fabsf(m_TurretGoal[2 * u]) < 1.0e7f) || !(fabsf(m_TurretGoal[2 * u + 1]) < 1.0e7f) ||
			!(fabsf(m_TurretShot[u]) <= 1.0e30f);
		if(bad)
		{
			m_LeaderHandle[u] = 0;
			m_LeaderAnchor[2 * u] = m_LeaderAnchor[2 * u + 1] = 0.0f;
			m_TurretGoal[2 * u] = m_TurretGoal[2 * u + 1] = 0.0f;
			m_TurretGoalSet[u] = 0;
			m_TurretFight[u] = 0;
			m_TurretShot[u] = 0.0f;
		}
		const float values[] = { m_ApcAnchor[2 * u], m_ApcAnchor[2 * u + 1], m_ApcPhase[u], m_ApcRadius[u],
			m_ApcStation[2 * u], m_ApcStation[2 * u + 1], m_ApcBearing[u], m_ApcWaypoint[2 * u], m_ApcWaypoint[2 * u + 1] };
		bool apcBad = (m_ApcRaid[u] < APC_RAID_NONE) || (m_ApcRaid[u] > APC_RAID_RELOAD) ||
			(m_ApcMode[u] < APC_NATIVE) || (m_ApcMode[u] > APC_FLANK) || (m_ApcRing[u] < 0) ||
			(m_ApcRing[u] >= kAPC_ORBIT_RINGS) || (m_ApcDropped[u] < 0) || (m_ApcDropped[u] > APC_BOARDING);
		for(float v : values)
			apcBad = apcBad || !(fabsf(v) < 1.0e7f);
		if(apcBad)
		{
			m_ApcAnchor[2 * u] = m_ApcAnchor[2 * u + 1] = 0.0f;
			m_ApcPhase[u] = m_ApcRadius[u] = m_ApcBearing[u] = 0.0f;
			m_ApcStation[2 * u] = m_ApcStation[2 * u + 1] = 0.0f;
			m_ApcWaypoint[2 * u] = m_ApcWaypoint[2 * u + 1] = 0.0f;
			m_ApcSeen[u] = 0;
			m_ApcMode[u] = APC_NATIVE;
			m_ApcRing[u] = 0;
			m_ApcDropped[u] = 0;
			m_ApcTarget[u] = 0;
			m_ApcRaid[u] = APC_RAID_NONE;
			m_ApcSquad[u] = 0;
		}
		if(bad || apcBad)
			++cleared;
		m_ApcSeen[u] = m_ApcSeen[u] ? 1 : 0;
		// A join is settled in the turn it is asked for; never one in a save.
		if(m_ApcRaid[u] == APC_RAID_JOIN)
			m_ApcRaid[u] = APC_RAID_NONE;
	}
	if(cleared > 0)
		VrvLog("APC block: %d slot(s) held values out of range and were cleared", cleared);
	return true;
}

void AiDispatch::PostLoadApcs(void)
{
	ConvertHandles(m_ApcTarget, MAX_UNITS);
	ConvertHandles(m_LeaderHandle, MAX_UNITS);
	ConvertHandles(m_TurretFight, MAX_UNITS);
	ConvertHandles(m_MorphTarget, MAX_UNITS);
	// An older block: the hits a turret took before the save are seen now.
	for(int u = 0; u < MAX_UNITS; ++u)
		if(m_TurretShot[u] > 1.0e29f)
			m_TurretShot[u] = ((m_Unit[u] != 0) && IsAround(m_Unit[u])) ? GetLastEnemyShot(m_Unit[u]) : 0.0f;
}
