// Engine side of IdleMines.h (T-335, SRC-299/SRC-300). Every half second, in
// the lockstep world: the traffic every side sees, the craft at work, then
// idle craft with combat mines. Decisions read only synchronized state; the
// craft are visited sorted by position, never by handle value, so a machine
// that joined (other handles) decides the same.
#include "IdleMinesHost.h"
#include "WeaponChoiceHost.h"
#include "VrvLog.h"

#include <AiCmds.h>
#include <algorithm>
#include <vector>
#include <math.h>
#include <string.h>

using namespace vrv::idlemines;

namespace {

// Log lines per session.
constexpr int kLOG_LINES = 64;
// Marker of the saved block ("IMN1").
constexpr int kBLOCK_TAG = 0x314E4D49;

struct Craft {
	Handle h = 0;
	int team = 0;
	float x = 0.f, y = 0.f, z = 0.f, vx = 0.f, vz = 0.f;
	bool player = false;
};

struct MineSpot {
	int team = 0;
	float x = 0.f, z = 0.f;
};

// This step's view of the world (rebuilt every step, never saved).
std::vector<Craft> s_Craft;
std::vector<MineSpot> s_Mines;
std::vector<Spot> s_Dangers[kTEAMS];
bool s_DangersBuilt[kTEAMS];

bool Enemies(int a, int b) { return a != b && a != 0 && b != 0 && !IsTeamAllied(a, b); }
bool Friends(int a, int b) { return a == b || (a != 0 && b != 0 && IsTeamAllied(a, b)); }

bool Before(const Craft &a, const Craft &b) {
	if (a.x != b.x) return a.x < b.x;
	if (a.z != b.z) return a.z < b.z;
	if (a.y != b.y) return a.y < b.y;
	return a.team < b.team;
}

void Scan(void) {
	s_Craft.clear();
	s_Mines.clear();
	memset(s_DangersBuilt, 0, sizeof(s_DangersBuilt));
	static std::vector<Handle> handles;
	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	if (count == 0) return;
	handles.resize(count);
	if (!GetAllGameObjectHandles(count, &handles[0])) return;
	for (size_t i = 0; i < count; ++i) {
		const Handle h = handles[i];
		if (!IsAround(h)) continue;
		Vector pos;
		if (IsCraftButNotPerson(h)) {
			if (!IsAlive2(h)) continue;
			Craft c;
			c.h = h;
			c.team = GetTeamNum(h);
			GetPosition(h, pos);
			c.x = pos.x; c.y = pos.y; c.z = pos.z;
			const Vector v = GetVelocity(h);
			c.vx = v.x; c.vz = v.z;
			c.player = IsPlayer(h);
			s_Craft.push_back(c);
		} else if (!IsCraftOrPerson(h) && !IsBuilding(h) && vrv::weaponchoice::MineSpacingOf(h) > 0.f) {
			MineSpot m;
			m.team = GetTeamNum(h);
			GetPosition(h, pos);
			m.x = pos.x; m.z = pos.z;
			s_Mines.push_back(m);
		}
	}
	std::sort(s_Craft.begin(), s_Craft.end(), Before);
}

// The enemy craft team `t` sees now.
const std::vector<Spot> &Dangers(int t) {
	if (t < 0 || t >= kTEAMS) t = 0;
	if (!s_DangersBuilt[t]) {
		s_DangersBuilt[t] = true;
		s_Dangers[t].clear();
		for (const Craft &c : s_Craft)
			if (Enemies(t, c.team) && IsVisibleTo(c.h, t)) s_Dangers[t].push_back(Spot{ c.x, c.z });
	}
	return s_Dangers[t];
}

bool EnemyNear(int team, float x, float z) {
	const std::vector<Spot> &d = Dangers(team);
	return !d.empty() && Near(d.data(), (int)d.size(), x, z, kFIGHT);
}

// The team's recycler, else its factory.
bool BaseOf(int team, float &x, float &z) {
	Handle home = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_RECYCLER);
	if (!home || !IsAround(home)) home = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_FACTORY);
	if (!home || !IsAround(home)) return false;
	Vector pos;
	GetPosition(home, pos);
	x = pos.x; z = pos.z;
	return true;
}

int CommandOf(const Jobs &j, int n, Handle h) {
	if (IsPlayer(h)) return kOTHER;
	const int command = GetCurrentCommand(h);
	if (command == CMD_NONE) return kIDLE;
	if (command == CMD_GO && Out(j, n)) {
		const Spot target = Target(j, n);
		const Vector where = GetCurrentCommandWhere(h);
		if (Distance(where.x, where.z, target.x, target.z) <= 8.f) return kOURS;
	}
	return kOTHER;
}

void GoTo(Handle h, const Spot &where) {
	Goto(h, Vector(where.x, TerrainFindFloor(where.x, where.z), where.z), 0);
}

// The mine of one hardpoint, now: the probe's way (T-335 evidence,
// Run-MineWeaponProbe.ps1): that hardpoint alone, fire, the mask back.
void Lay(Handle h, int slot) {
	const long mask = GetWeaponMask(h);
	SetWeaponMask(h, 1 << slot);
	FireAt(h, 0, false);
	SetWeaponMask(h, mask);
}

bool Finite(float v) { return v == v && v > -1.0e7f && v < 1.0e7f; }

} // namespace

void IdleMinesHost::Init(void)
{
	for (int t = 0; t < kTEAMS; ++t) Clear(m_Traffic[t]);
	Clear(m_Jobs);
	m_Logged = 0;
}

bool IdleMinesHost::OwnsOrder(Handle h, int Cmd) const
{
	const int n = Find(m_Jobs, h);
	return n >= 0 && Out(m_Jobs, n) && (Cmd == CMD_GO || Cmd == CMD_NONE);
}

void IdleMinesHost::Plan(int n, Handle h, int Turn, int TPS, int Slot, float Spacing, float Cost)
{
	const int team = m_Jobs.team[n];
	if (Working(m_Jobs, team) >= kTEAM_JOBS) { Rest(m_Jobs, n, Turn, TPS, kRETRY_SECONDS); return; }
	Vector pos;
	GetPosition(h, pos);
	SiteQuery q;
	q.x = pos.x; q.z = pos.z;
	q.ownBase = BaseOf(team, q.ownX, q.ownZ);
	float nearest = 0.f;
	for (int t = 1; t < kTEAMS; ++t) {
		float x = 0.f, z = 0.f;
		if (!Enemies(team, t) || !BaseOf(t, x, z)) continue;
		const float d = Distance(pos.x, pos.z, x, z);
		if (!q.enemyBase || d < nearest) { q.enemyBase = true; q.enemyX = x; q.enemyZ = z; nearest = d; }
	}
	const std::vector<Spot> &dangers = Dangers(team);
	std::vector<Spot> mines, claimed;
	for (const MineSpot &m : s_Mines) if (Friends(team, m.team)) mines.push_back(Spot{ m.x, m.z });
	for (int k = 0; k < kJOBS; ++k)
		if (k != n && Out(m_Jobs, k) && Friends(team, m_Jobs.team[k]))
			claimed.push_back(Spot{ CentreX(m_Jobs.site[k]), CentreZ(m_Jobs.site[k]) });
	q.dangers = dangers.data(); q.numDangers = (int)dangers.size();
	q.mines = mines.data(); q.numMines = (int)mines.size();
	q.claimed = claimed.data(); q.numClaimed = (int)claimed.size();
	Traffic &traffic = m_Traffic[team];
	float score = 0.f;
	const int best = BestSite(traffic, q, &score);
	if (best < 0) { Rest(m_Jobs, n, Turn, TPS, kRETRY_SECONDS); return; }
	const float sure = Sure(traffic, best);
	const bool crossing = Crossing(traffic, best);
	const int count = BatchSize((float)GetCurAmmo(h), (float)GetMaxAmmo(h), Cost, sure, crossing);
	if (count < kMIN_BATCH) { Rest(m_Jobs, n, Turn, TPS, kRETRY_SECONDS); return; }
	Spot points[kMAX_BATCH];
	DropPoints(traffic, best, count, Spacing, points);
	Start(m_Jobs, n, traffic.key[best], points, count, Slot, pos.x, pos.z, Turn);
	++traffic.batches[best];
	GoTo(h, points[0]);
	if (m_Logged < kLOG_LINES) {
		++m_Logged;
		char cfg[64] = "";
		GetObjInfo(h, Get_CFG, cfg);
		VrvLog("Idle mines: %s %d team %d lays %d at (%.0f, %.0f), %.0f m away, traffic %.1f%s%s, ammo %ld/%ld",
			cfg, h, team, count, CentreX(traffic.key[best]), CentreZ(traffic.key[best]),
			Distance(pos.x, pos.z, CentreX(traffic.key[best]), CentreZ(traffic.key[best])), sure,
			crossing ? " (crossing)" : "", q.ownBase ? "" : " (no base)", GetCurAmmo(h), GetMaxAmmo(h));
	}
}

void IdleMinesHost::Execute(int Turn, int TPS, CapFn Cap, void *Context)
{
	if (TPS <= 0) return;
	const int every = TPS / 2 > 0 ? TPS / 2 : 1;
	if (Turn % every != 3 % every) return;
	Scan();
	// The traffic, every 2 s: each side notes the moving enemy craft it sees.
	if ((Turn / every) % 4 == 0) {
		for (int t = 1; t < kTEAMS; ++t) {
			Decay(m_Traffic[t]);
			for (const Craft &c : s_Craft) {
				if (!Enemies(t, c.team) || c.vx * c.vx + c.vz * c.vz < kMOVING * kMOVING) continue;
				if (IsVisibleTo(c.h, t)) Note(m_Traffic[t], c.x, c.z, c.vx, c.vz);
			}
		}
	}
	// The craft at work.
	for (int n = 0; n < kJOBS; ++n) {
		if (m_Jobs.phase[n] == kFREE) continue;
		const Handle h = m_Jobs.handle[n];
		const int team = m_Jobs.team[n];
		Seen s;
		s.alive = h != 0 && IsAround(h) && IsAlive2(h) && GetTeamNum(h) == team;
		int slot = m_Jobs.slot[n];
		float spacing = 0.f, cost = 0.f;
		if (s.alive) {
			Vector pos;
			GetPosition(h, pos);
			s.x = pos.x; s.z = pos.z;
			s.command = CommandOf(m_Jobs, n, h);
			s.enemyNear = EnemyNear(team, pos.x, pos.z);
			// A hovering craft must not spend a mine in mid-air; the engine's
			// own proximity-mine gate uses the same six-metre floor margin.
			s.airborne = fabsf(pos.y - TerrainFindFloor(pos.x, pos.z)) > 6.f;
			s.ammo = (int)GetCurAmmo(h);
			s.maxAmmo = (int)GetMaxAmmo(h);
			// Ownership and the difficulty cap may change after watching began.
			// A waiting controller can own the craft even while its command is idle.
			const int allowed = Cap ? Cap(Context, h) : 31;
			if ((m_Busy && m_Busy(m_BusyOwner, h)) ||
				(Out(m_Jobs, n) && !vrv::weaponchoice::MineSlot(h, allowed & (1 << slot), slot, spacing, cost)))
				s.command = kOTHER;
		}
		const bool wasOut = Out(m_Jobs, n);
		const int laid = m_Jobs.laid[n], planned = m_Jobs.count[n];
		const Act act = Step(m_Jobs, n, s, Turn, TPS, cost);
		if (wasOut && (m_Jobs.phase[n] == kREST || m_Jobs.phase[n] == kFREE) && m_Logged < kLOG_LINES) {
			++m_Logged;
		VrvLog("Idle mines: %d team %d done, laid %d of %d%s", h, team, laid, planned,
			!s.alive ? " (lost)" : (s.command == kOTHER ? " (another order)" :
			(s.airborne ? " (airborne)" : (s.enemyNear ? " (enemy near)" : ""))));
		}
		switch (act) {
		case kGOTO: GoTo(h, Target(m_Jobs, n)); break;
		case kFIRE: Lay(h, m_Jobs.slot[n]); break;
		case kPLAN: {
			const int allowed = Cap ? Cap(Context, h) : 31;
			if (vrv::weaponchoice::MineSlot(h, allowed, slot, spacing, cost)) Plan(n, h, Turn, TPS, slot, spacing, cost);
			else Free(m_Jobs, n);
			break;
		}
		default: break;
		}
	}
	// Idle craft with mines start to be watched.
	for (const Craft &c : s_Craft) {
		if (c.team <= 0 || c.team >= kTEAMS || c.player) continue;
		if (c.vx * c.vx + c.vz * c.vz > 2.25f || GetCurrentCommand(c.h) != CMD_NONE) continue;
		// A craft held in the air is not standing over a place to mine.
		if (fabsf(c.y - TerrainFindFloor(c.x, c.z)) > 6.f) continue;
		if (Find(m_Jobs, c.h) >= 0) continue;
		if (m_Busy && m_Busy(m_BusyOwner, c.h)) continue;
		int slot = 0;
		float spacing = 0.f, cost = 0.f;
		const int allowed = Cap ? Cap(Context, c.h) : 31;
		if (!vrv::weaponchoice::MineSlot(c.h, allowed, slot, spacing, cost)) continue;
		if (BatchSize((float)GetCurAmmo(c.h), (float)GetMaxAmmo(c.h), cost, 0.f, false) < kMIN_BATCH) continue;
		if (EnemyNear(c.team, c.x, c.z)) continue;
		const int n = Open(m_Jobs);
		if (n < 0) break;
		Watch(m_Jobs, n, c.h, c.team, Turn);
	}
}

bool IdleMinesHost::Save(void)
{
	int tag = kBLOCK_TAG;
	return Write(&tag, 1) &&
		Write(reinterpret_cast<int *>(m_Traffic), (int)(sizeof(m_Traffic) / sizeof(int))) &&
		Write(reinterpret_cast<int *>(&m_Jobs), (int)(sizeof(m_Jobs) / sizeof(int)));
}

bool IdleMinesHost::Load(void)
{
	Init();
	int tag = 0;
	if (!Read(&tag, 1) || tag != kBLOCK_TAG) return false;
	if (!Read(reinterpret_cast<int *>(m_Traffic), (int)(sizeof(m_Traffic) / sizeof(int))) ||
		!Read(reinterpret_cast<int *>(&m_Jobs), (int)(sizeof(m_Jobs) / sizeof(int)))) {
		Init();
		return false;
	}
	// Out-of-range values cost only that entry, never the save.
	for (int t = 0; t < kTEAMS; ++t) {
		Traffic &tr = m_Traffic[t];
		for (int i = 0; i < kCELLS; ++i) {
			if (!Finite(tr.heat[i]) || !Finite(tr.error[i]) || !Finite(tr.c[i]) || !Finite(tr.s[i]) ||
				tr.heat[i] < 0.f || tr.batches[i] < 0 || tr.batches[i] > 1000) {
				tr.key[i] = 0; tr.heat[i] = tr.error[i] = tr.c[i] = tr.s[i] = 0.f; tr.batches[i] = 0;
			}
		}
	}
	for (int n = 0; n < kJOBS; ++n) {
		bool bad = m_Jobs.phase[n] < kFREE || m_Jobs.phase[n] > kREST || m_Jobs.team[n] < 0 || m_Jobs.team[n] >= kTEAMS ||
			m_Jobs.count[n] < 0 || m_Jobs.count[n] > kMAX_BATCH || m_Jobs.next[n] < 0 || m_Jobs.next[n] > kMAX_BATCH ||
			m_Jobs.slot[n] < 0 || m_Jobs.slot[n] > 4 || !Finite(m_Jobs.home[2 * n]) || !Finite(m_Jobs.home[2 * n + 1]);
		for (int p = 0; p < 2 * kMAX_BATCH; ++p) bad = bad || !Finite(m_Jobs.point[2 * kMAX_BATCH * n + p]);
		if (bad) Free(m_Jobs, n);
	}
	return true;
}

void IdleMinesHost::PostLoad(void)
{
	ConvertHandles(m_Jobs.handle, kJOBS);
}
