#include "HealAll.h"
#include "MapUtils.h"
#include "ObjectScan.h"
#include "UnitDefense.h"
#include "VrvLog.h"

#include <AiCmds.h>

#include <math.h>
#include <string.h>

#include <vector>

// Orders to a player's truck use priority 0, so that it stays the player's
// (priority 1 takes it out of the unit list until the order ends). Its
// reports for Service and Follow are silent in VRV's ODF copies
// (tools/New-AiOverrides.ps1).
static const int kPLAYER_PRIORITY = 0;
// At this health a target counts as repaired.
static const float kHEALED = 0.98f;
// Base mode: targets with an enemy craft this close, or this close to an
// enemy recycler or factory, are left out.
static const float kHEAL_DANGER = 150.0f;
static const float kHEAL_ENEMY_BASE = 400.0f;
// Base mode: damaged units this close to the truck are serviced when no
// building is.
static const float kHEAL_UNITS_NEAR = 150.0f;
// A friendly service truck below this health and this close comes first:
// the trucks keep each other going.
static const float kHEAL_TRUCK_HURT = 0.75f;
static const float kHEAL_TRUCKS_NEAR = 400.0f;
// A truck this close to its recycler is home.
static const float kHEAL_HOME = 60.0f;
// Base mode: seconds between looks.
static const int kHEAL_LOOK_SECONDS = 5;

// Medics: the trucks of a team are shared out every this many seconds, and
// each one looks around every kMEDIC_LOOK_SECONDS.
static const int kPLAN_SECONDS = 2;
static const int kMEDIC_LOOK_SECONDS = 1;
// A medic repairs units of its side this close to it (its patient from
// anywhere). It leaves another unit for its patient when that is this far.
static const float kMEDIC_RANGE = 120.0f;
static const float kMEDIC_LEASH = 250.0f;
// A good medic dies last (the owner: medics were often left behind in a
// fight). A medic sees the enemy craft and gun towers this close to it and
// its side's fighters as close; outnumbered, alone with them, or nearer the
// enemy than any fighter of its side, it falls back behind its side's front
// (beyond the fighters within kMEDIC_FRONT of it, else toward its recycler)
// and holds there kMEDIC_RETREAT_SECONDS before it looks again. It repairs
// nobody an enemy is kMEDIC_SAFE_TARGET from, and follows a patient that
// fights (an enemy within kMEDIC_FIGHT of it) from kMEDIC_BEHIND behind.
static const float kMEDIC_DANGER = 140.0f;
static const float kMEDIC_FRONT = 400.0f;
static const float kMEDIC_SAFE_TARGET = 70.0f;
static const float kMEDIC_FIGHT = 160.0f;
static const float kMEDIC_BEHIND = 60.0f;
static const float kMEDIC_FALL_BACK = 60.0f;
static const int kMEDIC_RETREAT_SECONDS = 6;
// A craft this close to its recycler, on no Attack or Hunt, is at the base;
// one with a medic only within this share of it.
static const float kAT_BASE = 300.0f;
static const float kAT_BASE_KEEP = 0.6f;
// Heavy craft in the field get this many medics each before the others.
static const int kHEAVY_FIRST = 2;
static const float kMEDIC_AMMO = 0.85f;
static const float kMEDIC_AMMO_FULL = 0.95f;

static const char *const kMODE_NAME[] = { "Medics", "Defend medics", "Base" };
// Truck::order of a truck taken over from a save before HealAll's own.
static const int kORDER_ADOPT = -1;
// No order from Heal All yet (m_OrderTurn): never inside the handoff window.
static const int kNO_ORDER_TURN = -1000000;

static bool IsClass(const char *ObjClass, const char *Name)
{
	return _stricmp(ObjClass, Name) == 0;
}

static bool IsServiceClass(const char *ObjClass)
{
	return IsClass(ObjClass, "CLASS_SERVICE") || IsClass(ObjClass, "CLASS_SERVICEH");
}

// Craft that fight and can be followed (turrets stand still: left out).
static bool IsPatientClass(const char *ObjClass)
{
	return IsClass(ObjClass, "CLASS_WINGMAN") || IsClass(ObjClass, "CLASS_HOVER") ||
		IsClass(ObjClass, "CLASS_ASSAULTTANK") || IsClass(ObjClass, "CLASS_ASSAULTHOVER") ||
		IsClass(ObjClass, "CLASS_WALKER") || IsClass(ObjClass, "CLASS_MORPHTANK") || IsClass(ObjClass, "CLASS_ARTILLERY");
}

static Vector PositionOf(Handle h)
{
	Vector pos;
	GetPosition(h, pos);
	return pos;
}

static VrvObjectScan::Candidate HealObjectKey(Handle h)
{
	VrvObjectScan::Candidate key={};key.h=h;key.team=GetTeamNum(h);key.pos=PositionOf(h);
	GetObjInfo(h,Get_GOClass,key.cls);return key;
}

static bool HealObjectBefore(Handle a,Handle b)
{
	return VrvObjectScan::Before(HealObjectKey(a),HealObjectKey(b));
}

struct HealChoice
{
	Handle h=0;float score;bool ambiguous=false;VrvObjectScan::Candidate key={};
	explicit HealChoice(float limit=1.0e30f):score(limit) {}
	void Offer(Handle candidate,float value)
	{
		if(!candidate||!std::isfinite(value)||value>score||(!h&&value>=score)) return;
		const auto next=HealObjectKey(candidate);
		if(!std::isfinite(next.pos.x)||!std::isfinite(next.pos.y)||!std::isfinite(next.pos.z)) return;
		if(!h||value<score||(value==score&&VrvObjectScan::Before(next,key))) {
			h=candidate;score=value;key=next;ambiguous=false;
		} else if(candidate!=h&&value==score&&VrvObjectScan::Same(next,key)) ambiguous=true;
	}
	Handle Value() const {return ambiguous?0:h;}
};

static float Distance(Handle a, Handle b)
{
	return sqrtf(DistanceSquared3(PositionOf(a), PositionOf(b)));
}

static bool Friendly(int Team, Handle h)
{
	const int t = GetTeamNum(h);
	return (t != 0) && ((t == Team) || IsTeamAllied(Team, t));
}

// A Thug has its own craft but normally shares the commander's buildings.
// Prefer a valid owned slot, then the nearest allied slot in canonical order.
static Handle FriendlyBaseSlot(int Team, int Slot, const Vector &Near)
{
	if(Team <= 0 || Team >= MAX_TEAMS) return 0;
	const Handle own = GetObjectByTeamSlot(Team,Slot);
	if(own && IsAround(own) && IsAlive2(own) && GetTeamNum(own) == Team) return own;
	HealChoice choice;
	for(int t = 1; t < MAX_TEAMS; ++t)
	{
		if(t == Team || !IsTeamAllied(Team,t)) continue;
		const Handle h = GetObjectByTeamSlot(t,Slot);
		if(h && IsAround(h) && IsAlive2(h) && GetTeamNum(h) == t)
			choice.Offer(h,DistanceSquared3(PositionOf(h),Near));
	}
	return choice.Value();
}

static const char *OdfOf(Handle h, char *Out, size_t OutSize)
{
	Out[0] = '\0';
	GetObjInfo(h, Get_CFG, Out);
	Out[OutSize - 1] = '\0';
	return Out;
}

// Heavy or not, by handle: reading the ODF for every craft at every plan
// is slow, the answer never changes.
static bool IsHeavy(Handle h, const char *ObjClass)
{
	enum { CACHE = 256 };
	static Handle s_Handle[CACHE];
	static bool s_Heavy[CACHE];
	const int slot = (int)(((unsigned int)h * 2654435761u) % CACHE);
	if(s_Handle[slot] != h)
	{
		s_Handle[slot] = h;
		s_Heavy[slot] = IsHeavyCraft(ObjClass, CraftSpeed(h));
	}
	return s_Heavy[slot];
}

HealAll::HealAll(void)
{
	Init();
}

void HealAll::Init(void)
{
	DefaultSettings(m_Settings);
	memset(m_Truck, 0, sizeof(m_Truck));
	m_NumTrucks = 0;
	memset(m_PlanTurn, 0, sizeof(m_PlanTurn));
	m_Turn = 0;
	m_TPS = 10;
	m_Loaded = false;
	for(int t = 0; t < MAX_TRUCKS; ++t)
	{
		m_OrderTurn[t] = kNO_ORDER_TURN;
		m_TruckMode[t] = -1;
	}
	m_NumPatients = 0;
}

void HealAll::DefaultSettings(Settings &S)
{
	S.Mode = MODE_BASE;
	S.RecyclerPercent = 65;
	S.FactoryPercent = 50;
	S.BuildingsPercent = 35;
	S.BaseShare = 50;
	S.PatientPercent = 90;
}

bool HealAll::CheckSettings(Settings &S)
{
	Settings d;
	DefaultSettings(d);
	bool ok = true;
	struct Range
	{
		static void Clamp(int &Value, int Min, int Max, int Default, bool &Ok)
		{
			if((Value < Min) || (Value > Max))
			{
				Value = Default;
				Ok = false;
			}
		}
	};
	Range::Clamp(S.Mode, 0, NUM_MODES - 1, d.Mode, ok);
	Range::Clamp(S.RecyclerPercent, 0, 95, d.RecyclerPercent, ok);
	Range::Clamp(S.FactoryPercent, 0, 95, d.FactoryPercent, ok);
	Range::Clamp(S.BuildingsPercent, 0, 95, d.BuildingsPercent, ok);
	Range::Clamp(S.BaseShare, 10, 100, d.BaseShare, ok);
	Range::Clamp(S.PatientPercent, 50, 100, d.PatientPercent, ok);
	return ok;
}

const char *HealAll::ModeName(int Mode)
{
	return ((Mode >= 0) && (Mode < NUM_MODES)) ? kMODE_NAME[Mode] : "?";
}

void HealAll::AddObject(Handle h, const char *ObjClass)
{
	if(!IsServiceClass(ObjClass))
		return;
	for(int i = 0; i < m_NumTrucks; ++i)
		if(m_Truck[i].h == h)
			return; // Periodic human-team discovery must preserve the truck's job.
	int t = 0;
	while((t < m_NumTrucks) && (m_Truck[t].h != 0) && IsAround(m_Truck[t].h))
		++t;
	if(t >= MAX_TRUCKS)
		return;
	if(t == m_NumTrucks)
		++m_NumTrucks;
	memset(&m_Truck[t], 0, sizeof(m_Truck[t]));
	m_Truck[t].h = h;
	m_OrderTurn[t] = kNO_ORDER_TURN;
	m_TruckMode[t] = -1;
}

void HealAll::SetTruckMode(Handle h, int Mode)
{
	if(!h || !IsAround(h))
		return;
	char objClass[64] = "";
	GetObjInfo(h, Get_GOClass, objClass);
	if(!IsServiceClass(objClass))
		return;
	AddObject(h, objClass);
	int t = -1;
	for(int i = 0; i < m_NumTrucks; ++i)
		if(m_Truck[i].h == h) { t = i; break; }
	if(t < 0)
		return;
	const int clamped = ((Mode >= 0) && (Mode < NUM_MODES)) ? Mode : -1;
	Truck &T = m_Truck[t];
	if(!T.job)
	{
		memset(&T, 0, sizeof(T));
		T.h = h;
		T.job = 1;
	}
	T.order = CMD_HUNT;
	T.orderWho = 0;
	T.goX = T.goZ = 0.0f;
	T.retreatUntil = 0;
	T.nextLook = m_Turn;
	m_OrderTurn[t] = m_Turn;
	m_TruckMode[t] = clamped;
	const int team = GetTeamNum(h);
	if((team > 0) && (team < MAX_TEAMS))
		m_PlanTurn[team] = 0;
}

int HealAll::TruckMode(Handle h) const
{
	for(int i = 0; i < m_NumTrucks; ++i)
		if(m_Truck[i].h == h)
			return m_TruckMode[i];
	return -1;
}

// --------------------------------------------------------------------------

void HealAll::Execute(int Turn, int TPS, const UnitDefense &Defense)
{
	m_Turn = Turn;
	m_TPS = (TPS > 0) ? TPS : 10;
	bool teams[MAX_TEAMS] = { false };
	for(int t = 0; t < m_NumTrucks; ++t)
	{
		Truck &T = m_Truck[t];
		if(T.h == 0)
			continue;
		if(!IsAround(T.h))
		{
			memset(&T, 0, sizeof(T));
			m_OrderTurn[t] = kNO_ORDER_TURN;
			m_TruckMode[t] = -1;
			continue;
		}
		// The player flies this truck now: no job, no orders of ours.
		if(IsPlayer(T.h))
		{
			const Handle h = T.h;
			memset(&T, 0, sizeof(T));
			T.h = h;
			m_OrderTurn[t] = kNO_ORDER_TURN;
			m_TruckMode[t] = -1;
			continue;
		}
		const int command = GetCurrentCommand(T.h);
		// A new "Heal All". A truck on the job goes back to its Hunt by itself
		// when a Service ends: it keeps its patient. While an order of ours may
		// still be queued, the visible command is stale: change nothing.
		const bool handoff = (m_Turn - m_OrderTurn[t] < (m_TPS + 1) / 2);
		if(!handoff)
		{
			if((command == CMD_HUNT) && T.job)
				T.order = CMD_HUNT;
			else if(command == CMD_HUNT)
			{
				const Handle h = T.h;
				memset(&T, 0, sizeof(T));
				T.h = h;
				T.job = 1;
				T.order = CMD_HUNT;
				m_OrderTurn[t] = kNO_ORDER_TURN;
				m_TruckMode[t] = -1;
			}
		}
		if(!T.job)
			continue;
		if(T.order == kORDER_ADOPT)
		{
			// Taken over from an older save: what it does is Heal All's.
			T.order = command;
			T.orderWho = ((command == CMD_SERVICE) || (command == CMD_FOLLOW)) ? GetCurrentWho(T.h) : 0;
		}
		if(PlayerOrder(t, command))
		{
			VrvLog("Heal All: truck %d got command %d, job off", T.h, command);
			const Handle h = T.h;
			memset(&T, 0, sizeof(T));
			T.h = h;
			m_OrderTurn[t] = kNO_ORDER_TURN;
			m_TruckMode[t] = -1;
			continue;
		}
		const int team = GetTeamNum(T.h);
		if((team > 0) && (team < MAX_TEAMS))
			teams[team] = true;
	}
	while((m_NumTrucks > 0) && (m_Truck[m_NumTrucks - 1].h == 0))
		--m_NumTrucks;

	for(int team = 1; team < MAX_TEAMS; ++team)
	{
		if(teams[team] && (Turn >= m_PlanTurn[team]))
		{
			m_PlanTurn[team] = Turn + ((TPS > 0) ? kPLAN_SECONDS * TPS : kPLAN_SECONDS);
			Plan(team, TPS, Defense);
		}
	}
	for(int t = 0; t < m_NumTrucks; ++t)
		if(m_Truck[t].job && (Turn >= m_Truck[t].nextLook))
			Look(t, TPS);
}

// True when the truck has a command Heal All did not give it: the
// player's, which ends the job.
bool HealAll::PlayerOrder(int t, int Command) const
{
	if((t < 0) || (t >= MAX_TRUCKS))
		return false;
	const Truck &T = m_Truck[t];
	// A command given this recently may still be queued: the engine can show
	// the previous order for a few turns. Do not mistake that for the
	// player's command and end the job.
	if(m_Turn - m_OrderTurn[t] < (m_TPS + 1) / 2)
		return false;
	if((Command == CMD_NONE) || (Command == CMD_HUNT))
		return false;
	if(Command != T.order)
		return (Command != CMD_STOP) || (T.order != CMD_NONE);
	if((Command == CMD_SERVICE) || (Command == CMD_FOLLOW))
		return GetCurrentWho(T.h) != T.orderWho;
	if((Command == CMD_GO) && (T.order == CMD_GO))
	{
		// A medic's own Go To (GoMedic) goes where it was sent.
		if((T.goX != 0.0f) || (T.goZ != 0.0f))
			return DistanceXZ(GetCurrentCommandWhere(T.h), Vector(T.goX, 0.0f, T.goZ)) > 20.0f;
		// LookBase drives a truck with nothing to repair to a point beside its
		// recycler (within 40 m) and marks that order as its own. Any other
		// Go To is the player's and ends the job.
		const Handle recy = FriendlyBaseSlot(GetTeamNum(T.h), DLL_TEAM_SLOT_RECYCLER, PositionOf(T.h));
		if((recy == 0) || !IsAround(recy))
			return true;
		return DistanceXZ(GetCurrentCommandWhere(T.h), PositionOf(recy)) > 45.0f;
	}
	return false;
}

bool HealAll::IsAutonomousOrder(Handle h, int Cmd) const
{
	for(int t = 0; t < m_NumTrucks; ++t)
	{
		if(m_Truck[t].h != h)
			continue;
		return (m_Truck[t].job != 0) && !PlayerOrder(t, Cmd);
	}
	return false;
}

void HealAll::Give(int t, int Command, Handle Who)
{
	Truck &T = m_Truck[t];
	switch(Command)
	{
	case CMD_SERVICE:
		Service(T.h, Who, kPLAYER_PRIORITY);
		break;
	case CMD_FOLLOW:
		Follow(T.h, Who, kPLAYER_PRIORITY);
		break;
	case CMD_STOP:
		Stop(T.h, kPLAYER_PRIORITY);
		Command = CMD_NONE;
		break;
	}
	T.order = Command;
	T.orderWho = Who;
	T.goX = T.goZ = 0.0f; // GoMedic sets them after
	if((t >= 0) && (t < MAX_TRUCKS))
		m_OrderTurn[t] = m_Turn;
}

// --------------------------------------------------------------------------
// Sharing the trucks out

// Buildings of Team and its allies that call for trucks: recyclers first,
// the factory, then the others from the lowest health. A building stays
// called until it is whole while a truck is on it.
int HealAll::BaseCalls(int Team, Handle *Calls, int Max) const
{
	const Settings settings=SettingsForTeam(Team);
	struct Called
	{
		static bool By(const HealAll &H, int Team, Handle B)
		{
			for(int t = 0; t < H.m_NumTrucks; ++t)
				if(H.m_Truck[t].job && (H.m_Truck[t].role == ROLE_BASE) && (H.m_Truck[t].call == B) &&
					Friendly(Team,H.m_Truck[t].h))
					return true;
			return false;
		}
	};
	int n = 0;
	std::vector<Handle> mains;
	static const int slots[] = { DLL_TEAM_SLOT_RECYCLER, DLL_TEAM_SLOT_FACTORY };
	const int percents[2] = { settings.RecyclerPercent, settings.FactoryPercent };
	for(int m = 0; m < 2; ++m)
	for(int pass = 0; pass < 2; ++pass)
	for(int owner = 1; owner < MAX_TEAMS; ++owner)
	{
		if(pass == 0 ? owner != Team : (owner == Team || !IsTeamAllied(Team,owner))) continue;
		const Handle b = GetObjectByTeamSlot(owner,slots[m]);
		if((b == 0) || !IsAround(b) || !IsAlive2(b) || (GetTeamNum(b) != owner))
			continue;
		mains.push_back(b);
		const float health = GetHealth(b);
		if((n < Max) && (health > 0.0f) && (((percents[m] > 0) && (health * 100.0f < (float)percents[m])) ||
			((health < kHEALED) && Called::By(*this, Team, b))))
			Calls[n++] = b;
	}

	static std::vector<Handle> handles;
	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	handles.resize(count);
	if((count == 0) || !GetAllGameObjectHandles(count, &handles[0]))
		count = 0;
	const int first = n;
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		if(std::find(mains.begin(),mains.end(),h) != mains.end() || !Friendly(Team,h) || !IsAlive2(h) || !IsBuilding(h))
			continue;
		const float health = GetHealth(h);
		if((health <= 0.0f) || !(((settings.BuildingsPercent > 0) && (health * 100.0f < (float)settings.BuildingsPercent)) ||
			((health < kHEALED) && Called::By(*this, Team, h))))
			continue;
		// Lowest health first; the list keeps at most Max.
		int at = n;
		while((at > first) && ((GetHealth(Calls[at - 1]) > health) ||
			(GetHealth(Calls[at - 1]) == health && HealObjectBefore(h,Calls[at - 1]))))
			--at;
		if(at >= Max)
			continue;
		if(n < Max)
			++n;
		for(int k = n - 1; k > at; --k)
			Calls[k] = Calls[k - 1];
		Calls[at] = h;
	}
	return n;
}

// Friendly combat craft that this team's medics can stick to, with their tier.
int HealAll::FindPatients(int Team, const UnitDefense &Defense, int Mode)
{
	m_NumPatients = 0;
	static std::vector<Handle> handles;
	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	handles.resize(count);
	if((count == 0) || !GetAllGameObjectHandles(count, &handles[0]))
		return 0;
	struct RankedPatient {Patient patient;VrvObjectScan::Candidate key;};
	std::vector<RankedPatient> ranked;
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		if(!Friendly(Team,h) || !IsCraftButNotPerson(h) || !IsAlive2(h) || IsPlayer(h))
			continue;
		char objClass[64] = "";
		GetObjInfo(h, Get_GOClass, objClass);
		if(!IsPatientClass(objClass))
			continue;
		if((Mode == MODE_DEFEND) && !Defense.HasJob(h))
			continue;
		const Vector pos = PositionOf(h);
		if(!std::isfinite(pos.x)||!std::isfinite(pos.y)||!std::isfinite(pos.z)) continue;
		const Handle recy = FriendlyBaseSlot(GetTeamNum(h), DLL_TEAM_SLOT_RECYCLER, pos);
		const bool haveBase = recy != 0;
		const Vector base = haveBase ? PositionOf(recy) : Vector();
		const int command = GetCurrentCommand(h);
		// A craft with a medic stays in the field until it is well inside
		// the base, so that its medics do not swap at the edge.
		bool tended = false;
		for(int t = 0; (t < m_NumTrucks) && !tended; ++t)
			tended = m_Truck[t].job && (m_Truck[t].role == ROLE_MEDIC) && (m_Truck[t].patient == h);
		const float atBase = tended ? kAT_BASE * kAT_BASE_KEEP : kAT_BASE;
		const bool field = !haveBase || (command == CMD_ATTACK) || (command == CMD_HUNT) ||
			(DistanceXZ(pos, base) > atBase);
		const bool heavy = IsHeavy(h, objClass);
		RankedPatient candidate={};
		candidate.key.h=h;candidate.key.team=GetTeamNum(h);candidate.key.pos=pos;
		strcpy_s(candidate.key.cls,objClass);
		Patient &P = candidate.patient;
		P.h = h;
		P.tier = field ? (heavy ? TIER_HEAVY_FIELD : TIER_FIELD) : (heavy ? TIER_HEAVY_BASE : TIER_BASE);
		P.need = 0;
		P.have = 0;
		P.x = pos.x;
		P.z = pos.z;
		ranked.push_back(candidate);
	}
	const auto before=[](const RankedPatient& a,const RankedPatient& b) {
		if(a.patient.tier!=b.patient.tier) return a.patient.tier<b.patient.tier;
		return VrvObjectScan::Before(a.key,b.key);
	};
	std::sort(ranked.begin(),ranked.end(),before);
	for(size_t first=0;first<ranked.size()&&m_NumPatients<MAX_PATIENTS;)
	{
		size_t end=first+1;
		while(end<ranked.size()&&!before(ranked[first],ranked[end])&&!before(ranked[end],ranked[first])) ++end;
		// As in EnemyNear, do not choose between indistinguishable overlapping
		// objects using a peer-local handle. They can be ranked after separating.
		if(end==first+1) m_Patient[m_NumPatients++]=ranked[first].patient;
		first=end;
	}
	return m_NumPatients;
}

// How many of Medics trucks each patient gets: one to every heavy craft in
// the field, a second one to each, one to every other craft in the field,
// then to the heavy and the other craft at the base; then round after round
// over all of them, the field's heavy craft one ahead. Within a round the
// craft that already have a medic come first (they keep it), then the ones
// nearest a truck of the team.
void HealAll::Share(int Medics)
{
	int left = Medics;
	struct Give
	{
		static void Round(HealAll &H, int Tier, int UpTo, int &Left)
		{
			for(int p = 0; (p < H.m_NumPatients) && (Left > 0); ++p)
			{
				Patient &P = H.m_Patient[p];
				if((P.tier == Tier) && (P.need < UpTo))
				{
					++P.need;
					--Left;
				}
			}
		}
	};
	Give::Round(*this, TIER_HEAVY_FIELD, 1, left);
	Give::Round(*this, TIER_HEAVY_FIELD, kHEAVY_FIRST, left);
	Give::Round(*this, TIER_FIELD, 1, left);
	Give::Round(*this, TIER_HEAVY_BASE, 1, left);
	Give::Round(*this, TIER_BASE, 1, left);
	for(int round = 2; (left > 0) && (m_NumPatients > 0); ++round)
	{
		Give::Round(*this, TIER_HEAVY_FIELD, round + kHEAVY_FIRST - 1, left);
		Give::Round(*this, TIER_FIELD, round, left);
		Give::Round(*this, TIER_HEAVY_BASE, round, left);
		Give::Round(*this, TIER_BASE, round, left);
	}
}

void HealAll::Plan(int Team, int TPS, const UnitDefense &Defense)
{
	const Settings settings=SettingsForTeam(Team);
	int medics[MAX_TRUCKS];
	int numMedics = 0;
	for(int t = 0; t < m_NumTrucks; ++t)
		if(m_Truck[t].job && IsAround(m_Truck[t].h) && IsAlive2(m_Truck[t].h) && (GetTeamNum(m_Truck[t].h) == Team))
		{
			const Vector pos=PositionOf(m_Truck[t].h);
			if(std::isfinite(pos.x)&&std::isfinite(pos.y)&&std::isfinite(pos.z)) medics[numMedics++]=t;
		}
	if(numMedics == 0)
		return;
	// Equal-distance pairs must not depend on local truck registration order.
	// Keep storage indices and saved handoff timers intact; rank only this plan.
	std::stable_sort(medics,medics+numMedics,[&](int a,int b) {
		return HealObjectBefore(m_Truck[a].h,m_Truck[b].h);
	});
	int roleBefore[MAX_TRUCKS];
	Handle whoBefore[MAX_TRUCKS];
	for(int m = 0; m < numMedics; ++m)
	{
		const Truck &T = m_Truck[medics[m]];
		roleBefore[m] = T.role;
		whoBefore[m] = (T.role == ROLE_BASE) ? T.call : ((T.role == ROLE_MEDIC) ? T.patient : 0);
	}
	int truckMode[MAX_TRUCKS];
	int assignedTier[MAX_TRUCKS];
	int nMedicsMode = 0;
	bool free[MAX_TRUCKS];
	for(int m = 0; m < numMedics; ++m)
	{
		free[m] = true;
		assignedTier[m] = 0;
		truckMode[m] = EffectiveMode(medics[m], settings.Mode);
		if(truckMode[m] == MODE_MEDICS) ++nMedicsMode;
	}
	int heavyReserve=0;
	if(nMedicsMode > 0)
	{
		const int medicPatients = FindPatients(Team, Defense, MODE_MEDICS);
		for(int p = 0; p < medicPatients && heavyReserve < nMedicsMode; ++p)
			if(m_Patient[p].tier == TIER_HEAVY_FIELD) ++heavyReserve;
	}

	// Base calls: BaseShare of the trucks, the ones on a call first, then
	// MODE_BASE trucks before field medics, nearest first, spread over the
	// calls (the most urgent first).
	Handle calls[MAX_CALLS];
	const int numCalls = BaseCalls(Team, calls, MAX_CALLS);
	if(numCalls > 0)
	{
		int forBase = (numMedics * settings.BaseShare + 99) / 100;
		if(forBase < 1)
			forBase = 1;
		if(forBase > numMedics - heavyReserve) forBase = numMedics - heavyReserve;
		int need[MAX_CALLS];
		int have[MAX_CALLS];
		const int used = (numCalls < forBase) ? numCalls : forBase;
		for(int c = 0; c < used; ++c)
		{
			need[c] = forBase / used + ((c < forBase % used) ? 1 : 0);
			have[c] = 0;
		}
		int medicsOnBase = 0;
		for(int m = 0; m < numMedics; ++m)
		{
			const Truck &T = m_Truck[medics[m]];
			if(T.role != ROLE_BASE)
				continue;
			if(truckMode[m] == MODE_MEDICS && medicsOnBase >= nMedicsMode - heavyReserve)
				continue;
			for(int c = 0; c < used; ++c)
				if((T.call == calls[c]) && (have[c] < need[c]))
				{
					++have[c];
					free[m] = false;
					if(truckMode[m] == MODE_MEDICS) ++medicsOnBase;
					break;
				}
		}
		for(int pass = 0; pass < 2; ++pass)
		{
			for(;;)
			{
				int bestM = -1, bestC = -1;
				float bestD = 1.0e30f;
				for(int c = 0; c < used; ++c)
				{
					if(have[c] >= need[c])
						continue;
					const Vector at = PositionOf(calls[c]);
					for(int m = 0; m < numMedics; ++m)
					{
						if(!free[m])
							continue;
						if(pass == 0 && truckMode[m] != MODE_BASE)
							continue;
						if(truckMode[m] == MODE_MEDICS && medicsOnBase >= nMedicsMode - heavyReserve)
							continue;
						const float d = DistanceSquared3(PositionOf(m_Truck[medics[m]].h), at);
						if(d < bestD)
						{
							bestD = d;
							bestM = m;
							bestC = c;
						}
					}
				}
				if(bestM < 0)
					break;
				Truck &T = m_Truck[medics[bestM]];
				T.role = ROLE_BASE;
				T.call = calls[bestC];
				++have[bestC];
				free[bestM] = false;
				if(truckMode[bestM] == MODE_MEDICS) ++medicsOnBase;
			}
		}
	}

	// The rest: medics per truck mode (MODE_MEDICS or MODE_DEFEND), or the base job.
	Vector medicPos[MAX_TRUCKS];
	for(int m = 0; m < numMedics; ++m)
		medicPos[m] = PositionOf(m_Truck[medics[m]].h);
	for(int targetMode : { MODE_MEDICS, MODE_DEFEND })
	{
		int numField = 0;
		for(int m = 0; m < numMedics; ++m)
			if(free[m] && (truckMode[m] == targetMode))
				++numField;
		if(numField == 0)
			continue;
		const int patients = FindPatients(Team, Defense, targetMode);
		if(patients <= 0)
			continue;
		// The order within a round: the craft with the most medics now first,
		// so that every truck keeps its patient while nothing changes; then
		// the craft nearest a free truck.
		static float key[MAX_PATIENTS];
		static int now[MAX_PATIENTS];
		for(int p = 0; p < m_NumPatients; ++p)
		{
			key[p] = 1.0e30f;
			now[p] = 0;
			for(int m = 0; m < numMedics; ++m)
			{
				if(!free[m] || (truckMode[m] != targetMode))
					continue;
				const Truck &T = m_Truck[medics[m]];
				if((T.role == ROLE_MEDIC) && (T.patient == m_Patient[p].h))
					++now[p];
				const float dx = medicPos[m].x - m_Patient[p].x;
				const float dz = medicPos[m].z - m_Patient[p].z;
				if(dx * dx + dz * dz < key[p])
					key[p] = dx * dx + dz * dz;
			}
		}
		for(int p = 1; p < m_NumPatients; ++p)
		{
			const Patient P = m_Patient[p];
			const float k = key[p];
			const int n = now[p];
			int q = p;
			for(; (q > 0) && ((now[q - 1] < n) || ((now[q - 1] == n) && (key[q - 1] > k))); --q)
			{
				m_Patient[q] = m_Patient[q - 1];
				key[q] = key[q - 1];
				now[q] = now[q - 1];
			}
			m_Patient[q] = P;
			key[q] = k;
			now[q] = n;
		}
		Share(numField);
		// Trucks keep their patient while it has room, nearest first.
		for(;;)
		{
			int bestM = -1, bestP = -1;
			float bestD = 1.0e30f;
			for(int m = 0; m < numMedics; ++m)
			{
				const Truck &T = m_Truck[medics[m]];
				if(!free[m] || (truckMode[m] != targetMode) || (T.role != ROLE_MEDIC))
					continue;
				for(int p = 0; p < m_NumPatients; ++p)
				{
					const Patient &P = m_Patient[p];
					if((P.h != T.patient) || (P.have >= P.need))
						continue;
					const Vector pos = medicPos[m];
					const float d = (pos.x - P.x) * (pos.x - P.x) + (pos.z - P.z) * (pos.z - P.z);
					if(d < bestD)
					{
						bestD = d;
						bestM = m;
						bestP = p;
					}
				}
			}
			if(bestM < 0)
				break;
			++m_Patient[bestP].have;
			assignedTier[bestM] = m_Patient[bestP].tier;
			free[bestM] = false;
		}
		// The others: the nearest pair of a free truck and a patient with
		// room, again and again.
		for(;;)
		{
			int bestM = -1, bestP = -1;
			float bestD = 1.0e30f;
			for(int m = 0; m < numMedics; ++m)
			{
				if(!free[m] || (truckMode[m] != targetMode))
					continue;
				const Vector pos = medicPos[m];
				for(int p = 0; p < m_NumPatients; ++p)
				{
					const Patient &P = m_Patient[p];
					if(P.have >= P.need)
						continue;
					const float d = (pos.x - P.x) * (pos.x - P.x) + (pos.z - P.z) * (pos.z - P.z);
					if(d < bestD)
					{
						bestD = d;
						bestM = m;
						bestP = p;
					}
				}
			}
			if(bestM < 0)
				break;
			Truck &T = m_Truck[medics[bestM]];
			T.role = ROLE_MEDIC;
			T.patient = m_Patient[bestP].h;
			T.call = 0;
			++m_Patient[bestP].have;
			assignedTier[bestM] = m_Patient[bestP].tier;
			free[bestM] = false;
		}
	}
	for(int m = 0; m < numMedics; ++m)
	{
		Truck &T = m_Truck[medics[m]];
		if(free[m])
		{
			T.role = ROLE_NONE;
			T.patient = 0;
			T.call = 0;
		}
		else if(T.role == ROLE_BASE)
			T.patient = 0;
		const Handle who = (T.role == ROLE_BASE) ? T.call : ((T.role == ROLE_MEDIC) ? T.patient : 0);
		if((T.role == roleBefore[m]) && (who == whoBefore[m]))
			continue;
		// A new job: look now.
		T.nextLook = m_Turn;
		char odf[64];
		if(T.role == ROLE_BASE)
			VrvLog("Heal All: truck %d answers the base call of %s (%.0f %%)", T.h, OdfOf(who, odf, sizeof(odf)),
				100.0f * GetHealth(who));
		else if(T.role == ROLE_MEDIC)
		{
			int medicsOn = 0;
			for(int k = 0; k < numMedics; ++k)
				if((m_Truck[medics[k]].role == ROLE_MEDIC) && (m_Truck[medics[k]].patient == who))
					++medicsOn;
			static const char *const kTIER_NAME[] = { "heavy, field", "field", "heavy, base", "base" };
			VrvLog("Heal All: truck %d is medic of %s %d (%s, %d medic(s))", T.h, OdfOf(who, odf, sizeof(odf)), who,
				kTIER_NAME[assignedTier[m]], medicsOn);
		}
		else
			VrvLog("Heal All: truck %d has no patient, repairs the base", T.h);
	}
	(void)TPS;
}

// --------------------------------------------------------------------------
// What a truck does

void HealAll::Look(int t, int TPS)
{
	Truck &T = m_Truck[t];
	if(T.role == ROLE_BASE)
	{
		T.nextLook = m_Turn + kMEDIC_LOOK_SECONDS * TPS;
		const Handle b = T.call;
		if((b == 0) || !IsAround(b) || !IsAlive2(b) || !Friendly(GetTeamNum(T.h),b) || (GetHealth(b) >= kHEALED))
			return; // the next plan gives it another job
		T.target = b;
		if(!((GetCurrentCommand(T.h) == CMD_SERVICE) && (GetCurrentWho(T.h) == b)))
			Give(t, CMD_SERVICE, b);
		return;
	}
	if(T.role == ROLE_MEDIC)
	{
		T.nextLook = m_Turn + kMEDIC_LOOK_SECONDS * TPS;
		LookMedic(t);
		return;
	}
	LookBase(t, TPS);
}

// Service includes ammunition even when the hull is whole. Heavy patients
// come first, then the assigned patient, nearby hurt trucks and other craft.
// Below PatientPercent for hull repair; an active refill runs to 95% ammo.
Handle HealAll::HealNear(int t) const
{
	const Truck &T = m_Truck[t];
	const float below = (float)SettingsForTeam(GetTeamNum(T.h)).PatientPercent / 100.0f;
	const float heal = (below < kHEALED) ? below : kHEALED;
	const int team = GetTeamNum(T.h);
	const bool patientValid=T.patient!=0&&IsAlive2(T.patient)&&Friendly(team,T.patient);
	const auto needsService=[&](Handle h) {
		const float limit=(T.target==h)?kMEDIC_AMMO_FULL:kMEDIC_AMMO;
		return GetHealth(h)<heal || (GetMaxAmmo(h)>0 && GetAmmo(h)<limit);
	};
	const bool patientNeeds=patientValid && needsService(T.patient);
	char patientClass[64]="";
	if(patientValid) GetObjInfo(T.patient,Get_GOClass,patientClass);
	if(patientNeeds && IsHeavyCraft(patientClass,CraftSpeed(T.patient))) return T.patient;
	const Vector pos = PositionOf(T.h);
	if(patientValid && (Distance(T.h, T.patient) > kMEDIC_LEASH)) return patientNeeds?T.patient:0;
	static std::vector<Handle> handles;
	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	handles.resize(count);
	if((count == 0) || !GetAllGameObjectHandles(count, &handles[0]))
		return 0;
	HealChoice heavy,truck(kHEAL_TRUCK_HURT),unit;
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		if((h == T.h) || !Friendly(team, h) || !IsCraftButNotPerson(h) || !IsAlive2(h))
			continue;
		const float health = GetHealth(h);
		if(health <= 0.0f)
			continue;
		if(DistanceSquared3(PositionOf(h), pos) > kMEDIC_RANGE * kMEDIC_RANGE)
			continue;
		char objClass[64] = "";
		GetObjInfo(h, Get_GOClass, objClass);
		if(IsServiceClass(objClass))
		{
			truck.Offer(h,health);
		}
		else if(IsPatientClass(objClass))
		{
			if(!needsService(h)) continue;
			const float supply=GetMaxAmmo(h)>0?GetAmmo(h):1.0f;
			const float score=(health<supply)?health:supply;
			if(IsHeavyCraft(objClass,CraftSpeed(h))) heavy.Offer(h,score);
			else unit.Offer(h,score);
		}
	}
	if(heavy.Value()!=0) return heavy.Value();
	if(patientNeeds) return T.patient;
	return truck.Value()!=0?truck.Value():unit.Value();
}

// The fight around At for Team: the enemy craft that fight and the gun
// towers within Radius (how many, their middle, the nearest), Team's
// fighters within kMEDIC_FRONT (their middle) and how many of them are
// within Radius, and whether one of them is nearer that nearest enemy than
// At is (covered). Self is left out.
struct Fight
{
	int enemies, friends, front;
	float enemyX, enemyZ, frontX, frontZ;
	Vector nearest;
	bool covered;
};
static Fight FightAround(int Team, const Vector &At, float Radius, Handle Self)
{
	Fight F = { 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, Vector(0.0f, 0.0f, 0.0f), false };
	static std::vector<Handle> handles;
	static std::vector<Vector> fighters;
	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	handles.resize(count);
	if((count == 0) || !GetAllGameObjectHandles(count, &handles[0]))
		return F;
	// The sums below are float additions, so their order must be the same on
	// every peer. Enumeration order is local; the shared object sequence is
	// not (T-945).
	std::sort(handles.begin(), handles.begin() + count, [](Handle a, Handle b) {
		const unsigned sa = static_cast<unsigned>(a) & 0xfffffu, sb = static_cast<unsigned>(b) & 0xfffffu;
		return (sa != sb) ? (sa < sb) : (a < b);
	});
	fighters.clear();
	float nearest = 1.0e30f;
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		if((h == Self) || (GetTeamNum(h) == 0) || !IsAlive2(h))
			continue;
		char objClass[64] = "";
		GetObjInfo(h, Get_GOClass, objClass);
		const bool fighter = (IsCraftButNotPerson(h) && IsPatientClass(objClass)) || IsClass(objClass, "CLASS_TURRETTANK");
		const Vector pos = PositionOf(h);
		const float d = DistanceSquared3(pos, At);
		if(!Friendly(Team, h))
		{
			if((!fighter && !IsClass(objClass, "CLASS_TURRET")) || (d > Radius * Radius))
				continue;
			++F.enemies;
			F.enemyX += pos.x;
			F.enemyZ += pos.z;
			if(d < nearest)
			{
				nearest = d;
				F.nearest = pos;
			}
		}
		else if(fighter && (d <= kMEDIC_FRONT * kMEDIC_FRONT))
		{
			fighters.push_back(pos);
			if(d <= Radius * Radius)
				++F.friends;
		}
	}
	if(F.enemies > 0)
	{
		F.enemyX /= (float)F.enemies;
		F.enemyZ /= (float)F.enemies;
		for(size_t f = 0; (f < fighters.size()) && !F.covered; ++f)
			F.covered = DistanceSquared3(fighters[f], F.nearest) < nearest;
	}
	// The front: the fighters on At's side of the enemy (one beyond it is in
	// the fight, not a line to fall back behind).
	for(const Vector &f : fighters)
	{
		if((F.enemies > 0) && ((f.x - F.enemyX) * (At.x - F.enemyX) + (f.z - F.enemyZ) * (At.z - F.enemyZ) <= 0.0f))
			continue;
		++F.front;
		F.frontX += f.x;
		F.frontZ += f.z;
	}
	if(F.front > 0)
	{
		F.frontX /= (float)F.front;
		F.frontZ /= (float)F.front;
	}
	return F;
}

static bool MedicUnderThreat(const Fight &Around)
{
	return Around.enemies>0 && (Around.friends==0 || Around.enemies>Around.friends || !Around.covered);
}

Handle HealAll::FieldMedic(Handle Patient) const
{
	if(!Patient || !IsAlive2(Patient) || IsPlayer(Patient)) return 0;
	char cls[64]=""; GetObjInfo(Patient,Get_GOClass,cls);
	if(!IsHeavyCraft(cls,CraftSpeed(Patient))) return 0;
	const int team=GetTeamNum(Patient);
	const Vector at=PositionOf(Patient);
	HealChoice nearest(kMEDIC_RANGE*kMEDIC_RANGE);
	for(int t=0;t<m_NumTrucks;++t)
	{
		const Truck &T=m_Truck[t];
		if(SettingsForTeam(GetTeamNum(T.h)).Mode!=MODE_MEDICS) continue;
		if(!T.job || T.role!=ROLE_MEDIC || !IsAlive2(T.h) || IsPlayer(T.h) ||
			!Friendly(team,T.h) || m_Turn<T.retreatUntil ||
			(T.patient!=Patient && T.target!=Patient) || PlayerOrder(t,GetCurrentCommand(T.h))) continue;
		if(MedicUnderThreat(FightAround(team,PositionOf(T.h),kMEDIC_DANGER,T.h))) continue;
		nearest.Offer(T.h,DistanceSquared3(PositionOf(T.h),at));
	}
	return nearest.Value();
}

// A unit direction on the ground from (FromX, FromZ) to (ToX, ToZ); Else
// when they are the same point.
static Vector Toward(float FromX, float FromZ, float ToX, float ToZ, const Vector &Else)
{
	const float dx = ToX - FromX, dz = ToZ - FromZ, length = sqrtf(dx * dx + dz * dz);
	return (length > 1.0f) ? Vector(dx / length, 0.0f, dz / length) : Else;
}

void HealAll::LookMedic(int t)
{
	Truck &T = m_Truck[t];
	const int team = GetTeamNum(T.h);
	if(T.patient==0 || !IsAlive2(T.patient) || !Friendly(team,T.patient))
	{
		T.patient=0;
		if(m_Turn<T.retreatUntil) return;
		T.role=ROLE_NONE;
		LookBase(t,m_TPS);
		return;
	}
	if(m_Turn < T.retreatUntil)
		return; // falling back
	const Vector pos = PositionOf(T.h);
	// Left alone with the enemy, outnumbered, or ahead of every fighter of
	// its side: back behind its side's front, else home.
	const Fight around = FightAround(team, pos, kMEDIC_DANGER, T.h);
	if(MedicUnderThreat(around))
	{
		const Vector away = Toward(around.enemyX, around.enemyZ, pos.x, pos.z, Vector(0.0f, 0.0f, 1.0f));
		Vector to(pos.x + away.x * 150.0f, 0.0f, pos.z + away.z * 150.0f);
		const Handle recy = FriendlyBaseSlot(team, DLL_TEAM_SLOT_RECYCLER, pos);
		// Fighters of its side on its own side of the enemy (FightAround's
		// front, never beyond it through the fight): past their middle, away
		// from the enemy.
		if(around.front > 0)
		{
			const Vector back = Toward(around.enemyX, around.enemyZ, around.frontX, around.frontZ, away);
			to = Vector(around.frontX + back.x * kMEDIC_FALL_BACK, 0.0f, around.frontZ + back.z * kMEDIC_FALL_BACK);
		}
		else if((recy != 0) && IsAround(recy) && IsAlive2(recy))
		{
			const Vector home = PositionOf(recy);
			const Vector out = Toward(home.x, home.z, pos.x, pos.z, away);
			to = Vector(home.x + out.x * 40.0f, 0.0f, home.z + out.z * 40.0f);
		}
		to.y = TerrainFindFloor(to.x, to.z);
		GoMedic(t, to);
		T.target = 0;
		T.retreatUntil = m_Turn + kMEDIC_RETREAT_SECONDS * m_TPS;
		VrvLog("Heal All: medic %d falls back from %d enemies (%d fighters of its side near: %s) to (%.0f, %.0f)", T.h, around.enemies,
			around.friends, (around.friends == 0) ? "alone" : (!around.covered ? "ahead of them" : "outnumbered"), to.x, to.z);
		return;
	}
	const int command = GetCurrentCommand(T.h);
	const Handle who = GetCurrentWho(T.h);
	Handle heal = HealNear(t);
	// A covered medic may service the heavy holding its front during combat.
	// Other patients still need to leave close contact before service.
	if(heal != 0)
	{
		char cls[64]="";GetObjInfo(heal,Get_GOClass,cls);
		const bool heavy=SettingsForTeam(team).Mode==MODE_MEDICS && IsHeavyCraft(cls,CraftSpeed(heal));
		if(!heavy && FightAround(team,PositionOf(heal),kMEDIC_SAFE_TARGET,heal).enemies>0) heal=0;
	}
	if(heal != 0)
	{
		if((heal != T.target) || !((command == CMD_SERVICE) && (who == heal)))
		{
			Give(t, CMD_SERVICE, heal);
			if(heal != T.target)
			{
				char odf[64];
				VrvLog("Heal All: medic %d repairs %s %d (%.0f %%)", T.h, OdfOf(heal, odf, sizeof(odf)), heal, 100.0f * GetHealth(heal));
			}
		}
		T.target = heal;
		return;
	}
	T.target = 0;
	// Its patient in a fight: behind it, on the side away from the enemy,
	// not on its heels.
	const Vector at = PositionOf(T.patient);
	const Fight fight = FightAround(team, at, kMEDIC_FIGHT, T.patient);
	if(fight.enemies > 0)
	{
		const Vector back = Toward(fight.enemyX, fight.enemyZ, at.x, at.z, Toward(at.x, at.z, pos.x, pos.z, Vector(0.0f, 0.0f, -1.0f)));
		Vector to(at.x + back.x * kMEDIC_BEHIND, 0.0f, at.z + back.z * kMEDIC_BEHIND);
		to.y = TerrainFindFloor(to.x, to.z);
		if(!((command == CMD_GO) && (T.order == CMD_GO) && (DistanceXZ(Vector(T.goX, 0.0f, T.goZ), to) < 20.0f)))
			GoMedic(t, to);
		return;
	}
	if(!((command == CMD_FOLLOW) && (who == T.patient)))
		Give(t, CMD_FOLLOW, T.patient);
}

// Base: what Truck repairs next. Another badly hurt truck of its side near
// it; its recycler, factory and armory; then the friendly building nearest
// its base; then a damaged unit around it. Targets near enemies or an
// enemy base are left out. 0: none.
Handle HealAll::HealTarget(Handle Truck) const
{
	static std::vector<Handle> handles;
	static std::vector<Vector> dangers; // enemy craft
	static std::vector<Vector> bases;   // enemy recyclers and factories
	const int team = GetTeamNum(Truck);
	const Vector truckPos = PositionOf(Truck);

	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	handles.resize(count);
	if((count == 0) || !GetAllGameObjectHandles(count, &handles[0]))
		count = 0;

	dangers.clear();
	bases.clear();
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		const int t = GetTeamNum(h);
		if((t == 0) || (t == team) || IsTeamAllied(team, t) || !IsCraftOrPerson(h) || !IsAlive2(h))
			continue;
		dangers.push_back(PositionOf(h));
	}
	for(int t = 1; t < MAX_TEAMS; ++t)
	{
		if((t == team) || IsTeamAllied(team, t))
			continue;
		static const int slots[] = { DLL_TEAM_SLOT_RECYCLER, DLL_TEAM_SLOT_FACTORY };
		for(int b = 0; b < 2; ++b)
		{
			const Handle h = GetObjectByTeamSlot(t, slots[b]);
			if((h != 0) && IsAround(h) && IsAlive2(h) && (GetTeamNum(h) == t))
				bases.push_back(PositionOf(h));
		}
	}

	struct Safety
	{
		static bool Check(const Vector &Pos)
		{
			for(size_t d = 0; d < dangers.size(); ++d)
				if(DistanceSquared3(dangers[d], Pos) < kHEAL_DANGER * kHEAL_DANGER)
					return false;
			for(size_t b = 0; b < bases.size(); ++b)
				if(DistanceSquared3(bases[b], Pos) < kHEAL_ENEMY_BASE * kHEAL_ENEMY_BASE)
					return false;
			return true;
		}
	};

	// Another service truck of the side that is badly hurt, nearest first.
	{
		HealChoice truck(kHEAL_TRUCKS_NEAR*kHEAL_TRUCKS_NEAR);
		for(size_t i = 0; i < count; ++i)
		{
			const Handle h = handles[i];
			if((h == Truck) || !Friendly(team, h) || !IsAlive2(h))
				continue;
			const float health = GetHealth(h);
			if((health <= 0.0f) || (health >= kHEAL_TRUCK_HURT))
				continue;
			char objClass[64] = "";
			GetObjInfo(h, Get_GOClass, objClass);
			if(!IsServiceClass(objClass))
				continue;
			const Vector pos = PositionOf(h);
			const float d = DistanceSquared3(pos, truckPos);
			if(Safety::Check(pos)) truck.Offer(h,d);
		}
		if(truck.Value()!=0) return truck.Value();
	}

	// The main buildings, in order.
	static const int mainSlots[] = { DLL_TEAM_SLOT_RECYCLER, DLL_TEAM_SLOT_FACTORY, DLL_TEAM_SLOT_ARMORY };
	for(int m = 0; m < 3; ++m)
	{
		HealChoice main;
		for(int owner = 1; owner < MAX_TEAMS; ++owner)
		{
			if(owner != team && !IsTeamAllied(team,owner)) continue;
			const Handle h = GetObjectByTeamSlot(owner,mainSlots[m]);
			if(!h || !IsAround(h) || !IsAlive2(h) || GetTeamNum(h) != owner || GetHealth(h) >= kHEALED) continue;
			if(Safety::Check(PositionOf(h))) main.Offer(h,DistanceSquared3(PositionOf(h),truckPos));
		}
		if(main.Value()) return main.Value();
	}

	// The rest: buildings nearest the base, else units near the truck.
	Vector basePos = truckPos;
	const Handle recy = FriendlyBaseSlot(team, DLL_TEAM_SLOT_RECYCLER, truckPos);
	if((recy != 0) && IsAround(recy) && IsAlive2(recy))
		basePos = PositionOf(recy);
	HealChoice building,unit(kHEALED);
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		if((h == Truck) || !Friendly(team, h) || !IsAlive2(h))
			continue;
		const float health = GetHealth(h);
		if((health <= 0.0f) || (health >= kHEALED))
			continue;
		const bool isBuilding = IsBuilding(h);
		if(!isBuilding && !IsCraftButNotPerson(h))
			continue;
		const Vector pos = PositionOf(h);
		if(isBuilding)
		{
			const float d = DistanceSquared3(pos, basePos);
			if(Safety::Check(pos)) building.Offer(h,d);
		}
		else if((DistanceSquared3(pos, truckPos) < kHEAL_UNITS_NEAR * kHEAL_UNITS_NEAR) &&
			Safety::Check(pos))
		{
			unit.Offer(h,health);
		}
	}
	return building.Value()!=0?building.Value():unit.Value();
}

// Base mode, and a medic with no patient: repair what HealTarget finds,
// else wait at the recycler.
void HealAll::LookBase(int t, int TPS)
{
	Truck &T = m_Truck[t];
	const int command = GetCurrentCommand(T.h);
	const Handle target = T.target;
	const bool working = (target != 0) && IsAround(target) && IsAlive2(target) && Friendly(GetTeamNum(T.h),target) &&
		(GetHealth(target) < kHEALED) && (command == CMD_SERVICE);
	const Handle next = HealTarget(T.h);
	if(next != 0)
	{
		if((next != target) || !working)
		{
			Give(t, CMD_SERVICE, next);
			char odf[64];
			VrvLog("Heal All: truck %d repairs %s (%.0f %%)", T.h, OdfOf(next, odf, sizeof(odf)), 100.0f * GetHealth(next));
		}
		T.target = next;
		T.nextLook = m_Turn + kHEAL_LOOK_SECONDS * TPS;
		return;
	}

	// Nothing to repair: back to the recycler, then wait there.
	T.target = 0;
	T.nextLook = m_Turn + kHEAL_LOOK_SECONDS * TPS;
	const Handle recy = FriendlyBaseSlot(GetTeamNum(T.h), DLL_TEAM_SLOT_RECYCLER, PositionOf(T.h));
	if((recy != 0) && IsAround(recy) && IsAlive2(recy) && (Distance(T.h, recy) > kHEAL_HOME))
	{
		// A medic's own Go To elsewhere (it fell back) turns home too.
		if((command != CMD_GO) || (T.goX != 0.0f) || (T.goZ != 0.0f))
			Goto(T.h, GroundNear(PositionOf(recy), 25.0f, 40.0f), kPLAYER_PRIORITY);
		T.order = CMD_GO;
		T.orderWho = 0;
		T.goX = T.goZ = 0.0f;
		m_OrderTurn[t] = m_Turn;
		return;
	}
	if(command != CMD_NONE)
		Give(t, CMD_STOP, 0);
	else
		T.order = CMD_NONE;
}

// A medic's own Go To (falling back, or following a patient in a fight from
// behind): PlayerOrder knows it by where it goes.
void HealAll::GoMedic(int t, const Vector &To)
{
	Truck &T = m_Truck[t];
	Goto(T.h, To, kPLAYER_PRIORITY);
	Give(t, CMD_GO, 0);
	T.goX = To.x;
	T.goZ = To.z;
}

// --------------------------------------------------------------------------
// Load / save

void HealAll::Export(Handle *Trucks, Handle *Targets, int *Jobs, int *Orders, int *NextLooks, int &Count, int Max) const
{
	Count = (m_NumTrucks < Max) ? m_NumTrucks : Max;
	for(int t = 0; t < Max; ++t)
	{
		const bool used = t < Count;
		Trucks[t] = used ? m_Truck[t].h : 0;
		Targets[t] = used ? m_Truck[t].target : 0;
		Jobs[t] = used ? m_Truck[t].job : 0;
		Orders[t] = used ? m_Truck[t].order : 0;
		NextLooks[t] = used ? m_Truck[t].nextLook : 0;
	}
}

void HealAll::Import(const Handle *Trucks, const Handle *Targets, const int *Jobs, int Count)
{
	memset(m_Truck, 0, sizeof(m_Truck));
	for(int t = 0; t < MAX_TRUCKS; ++t)
	{
		m_OrderTurn[t] = kNO_ORDER_TURN;
		m_TruckMode[t] = -1;
	}
	m_NumTrucks = (Count < MAX_TRUCKS) ? Count : MAX_TRUCKS;
	for(int t = 0; t < m_NumTrucks; ++t)
	{
		m_Truck[t].h = Trucks[t];
		m_Truck[t].target = Targets[t];
		m_Truck[t].job = Jobs[t] ? 1 : 0;
		// The command it has at the first look is taken as Heal All's.
		m_Truck[t].order = kORDER_ADOPT;
	}
}

bool HealAll::SaveTail(bool missionSave)
{
	if(missionSave)
		return true;
	bool ret = Write(&m_Settings, (int)sizeof(m_Settings));
	ret = ret && Write(&m_NumTrucks, 1);
	ret = ret && Write(m_Truck, (int)sizeof(m_Truck));
	ret = ret && Write(m_PlanTurn, MAX_TEAMS);
	return ret;
}

// A truck as VRV 0.3.13 and before saved it: the fields before the
// medics' fall back (0.3.14 added retreatUntil, goX and goZ to the saved
// array without a new tag; a game saved with 0.3.8 to 0.3.13 lost
// everything of VRV after Heal All since, "SAVEGAME CORRUPT AT OFFSET" in the
// game's log). UnitOrders' tail tells the layout: older than HNTH, this one.
struct TruckBefore314
{
	Handle h;
	int job, role;
	Handle patient, call, target;
	int order;
	Handle orderWho;
	int nextLook;
};
static_assert(sizeof(TruckBefore314) == 36, "the truck record of VRV 0.3.13");

bool HealAll::LoadTail(bool missionSave, bool TrucksBefore314)
{
	m_Loaded = false;
	if(missionSave)
		return true;
	bool ok = Read(&m_Settings, (int)sizeof(m_Settings)) && Read(&m_NumTrucks, 1);
	if(ok && TrucksBefore314)
	{
		TruckBefore314 old[MAX_TRUCKS];
		ok = Read(old, (int)sizeof(old));
		for(int t = 0; ok && (t < MAX_TRUCKS); ++t)
		{
			Truck &T = m_Truck[t];
			memset(&T, 0, sizeof(T));
			T.h = old[t].h; T.job = old[t].job; T.role = old[t].role;
			T.patient = old[t].patient; T.call = old[t].call; T.target = old[t].target;
			T.order = old[t].order; T.orderWho = old[t].orderWho; T.nextLook = old[t].nextLook;
		}
	}
	else if(ok)
		ok = Read(m_Truck, (int)sizeof(m_Truck));
	if(!ok || !Read(m_PlanTurn, MAX_TEAMS))
	{
		Init();
		return false;
	}
	CheckSettings(m_Settings);
	if((m_NumTrucks < 0) || (m_NumTrucks > MAX_TRUCKS))
		m_NumTrucks = MAX_TRUCKS;
	for(int t = 0; t < MAX_TRUCKS; ++t)
	{
		m_OrderTurn[t] = kNO_ORDER_TURN;
		m_TruckMode[t] = -1;
	}
	m_Loaded = true;
	return true;
}

bool HealAll::TransferOrderTurns(bool Loading)
{
	return Loading ? Read(m_OrderTurn, MAX_TRUCKS) : Write(m_OrderTurn, MAX_TRUCKS);
}

bool HealAll::TransferTruckModes(bool Loading)
{
	if(!Loading)
		return Write(m_TruckMode, MAX_TRUCKS);
	if(!Read(m_TruckMode, MAX_TRUCKS))
		return false;
	for(int t = 0; t < MAX_TRUCKS; ++t)
		if((m_TruckMode[t] < -1) || (m_TruckMode[t] >= NUM_MODES))
			return false;
	return true;
}

bool HealAll::PostLoadTail(bool missionSave)
{
	if(missionSave || !m_Loaded)
		return true;
	for(int t = 0; t < MAX_TRUCKS; ++t)
	{
		Truck &T = m_Truck[t];
		ConvertHandles(&T.h, 1);
		ConvertHandles(&T.patient, 1);
		ConvertHandles(&T.call, 1);
		ConvertHandles(&T.target, 1);
		ConvertHandles(&T.orderWho, 1);
	}
	return true;
}
