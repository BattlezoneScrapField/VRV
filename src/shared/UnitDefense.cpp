#include <algorithm>
#include "UnitDefense.h"
#include "DefensePlanTelemetry.h"
#include "MapUtils.h"
#include "ObjectScan.h"
#include "VrvLog.h"
#include "VrvMessages.h"
#include "BaseLayout.h"
#include "TerrainEscape.h"
#include "PocketService.h"
#include "DefendReach.h"

#include <AiCmds.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <chrono>
#include <set>

// T-786: which call inside a Defend job eats a slow turn. The block "units"
// held 2.1 s of a 2.1 s turn (DefWatch below), so the calls UpdateUnit makes
// are counted here: total microseconds and number of calls per turn.
enum SubSlot { kNEARBY, kLANE, kREPAIR, kPATROL, kSECURE, kBASE, kFORMATION, kSUBS };
static unsigned long long g_subUs[kSUBS] = {};
static unsigned long long g_subCalls[kSUBS] = {};
static const char *SubName(int i)
{
	static const char *const names[kSUBS] = {"nearby", "firelane", "repair", "patrol", "secure", "base", "formation"};
	return ((i >= 0) && (i < kSUBS)) ? names[i] : "?";
}
struct SubAcc
{
	int slot;
	std::chrono::steady_clock::time_point at;
	explicit SubAcc(int s) : slot(s), at(std::chrono::steady_clock::now()) {}
	~SubAcc()
	{
		g_subUs[slot] += (unsigned long long)std::chrono::duration_cast<std::chrono::microseconds>(
			std::chrono::steady_clock::now() - at).count();
		++g_subCalls[slot];
	}
};
#include <map>

// Orders to a player's unit use priority 0 (see UnitOrders.cpp).
static const int kPLAYER_PRIORITY = 0;

// ---------------------------------------------------------------------------
// Audit X (P0-A01/A02/A04): planning-snapshot cache and decision telemetry.
//
// Terrain height, flatness, line of travel, terrain visibility and map-boundary
// tests are pure functions of the synchronized map. Inside one planning batch
// (one authoritative turn, or one batch of player orders issued between turns)
// the map cannot change, so an exact result may be reused. Every key is the
// exact IEEE-754 bit pattern of its input coordinates and every cached value is
// exactly what the native query returned: sampling coordinates, their order and
// all floating-point results stay identical, only repeated evaluation is
// skipped. The batch is dropped at its end; construction flattening, mission
// script terrain edits, save/load and map changes all happen between batches,
// and Init()/PostLoadTail() invalidate explicitly as well.
// ---------------------------------------------------------------------------
namespace
{
const int kPLAN_FLOOR_SLOTS  = 8192;
const int kPLAN_FLAT_SLOTS   = 4096;
const int kPLAN_TRAVEL_SLOTS = 1024;
const int kPLAN_VIEW_SLOTS   = 1024;
const int kPLAN_INSIDE_SLOTS = 4096;
const int kPLAN_LEG_SLOTS    = 1024;

// The offline differential harness (Test-Defense.ps1 -NoPlanCache) builds the
// same production source with the cache inert, so the ordered decisions of the
// legacy path and the cached path can be compared and the terrain-query
// reduction measured. The shipping builds never define this.
#if defined(VRV_DEFENSE_NO_PLAN_CACHE)
const bool kPLAN_CACHE_BUILD = false;
#else
const bool kPLAN_CACHE_BUILD = true;
#endif

struct PlanFloorSlot { unsigned x, z, epoch; float y; };
struct PlanBoolSlot  { unsigned x, z, epoch; unsigned char value; };
// Audit XI P0-07: exact whole-result memo for DefenseGround/CraftGround.
// Success stores the selected point bit-for-bit; a verified failure stores
// ok=0. Both are batch-scoped (epoch) exactly like the other plan tables.
struct PlanGroundSlot { unsigned fx, fz, wx, wz, epoch; unsigned char kind, ok; float ox, oy, oz; };
struct PlanTravelSlot { unsigned fx, fz, tx, tz, epoch; unsigned char combat, value; };
struct PlanViewSlot  { unsigned fx, fy, fz, tx, ty, tz, epoch; unsigned char value; };

struct PlanCache
{
	unsigned epoch = 0;
	int depth = 0;
	int watchDepth = 0;
	bool areaBuilt = false;
	unsigned long long floorQ = 0, floorHit = 0;
	unsigned long long flatQ = 0, flatHit = 0;
	unsigned long long travelQ = 0, travelHit = 0;
	unsigned long long viewQ = 0, viewHit = 0;
	unsigned long long insideQ = 0, insideHit = 0;
	unsigned long long legQ = 0, legHit = 0;
	unsigned long long groundQ = 0, groundHit = 0;
	unsigned long long threatChecks = 0;
	PlanFloorSlot floor[kPLAN_FLOOR_SLOTS];
	PlanBoolSlot flat[kPLAN_FLAT_SLOTS];
	PlanTravelSlot travel[kPLAN_TRAVEL_SLOTS];
	PlanViewSlot view[kPLAN_VIEW_SLOTS];
	PlanBoolSlot inside[kPLAN_INSIDE_SLOTS];
	PlanGroundSlot ground[1024];
};

PlanCache &Plan()
{
	static thread_local PlanCache cache;
	return cache;
}

inline unsigned PlanBits(float value)
{
	unsigned bits = 0;
	memcpy(&bits, &value, sizeof(bits));
	return bits;
}

// Fibonacci hashing: one multiply per key word, high bits as the index. The
// tables are direct-mapped, so a miss costs one hash and one slot write; a
// query that repeats exactly hits the same slot.
inline unsigned PlanHash2(unsigned a, unsigned b)
{
	unsigned long long h = (static_cast<unsigned long long>(a) << 32) | b;
	h *= 0x9E3779B97F4A7C15ull;
	return static_cast<unsigned>(h >> 32);
}

inline unsigned PlanHash4(unsigned a, unsigned b, unsigned c, unsigned d)
{
	unsigned long long h = (static_cast<unsigned long long>(a) << 32) | b;
	h ^= ((static_cast<unsigned long long>(c) << 32) | d) * 0xC2B2AE3D27D4EB4Full;
	h *= 0x9E3779B97F4A7C15ull;
	return static_cast<unsigned>(h >> 32);
}

inline unsigned PlanHash6(unsigned a, unsigned b, unsigned c, unsigned d, unsigned e, unsigned f)
{
	unsigned long long h = (static_cast<unsigned long long>(a) << 32) | b;
	h ^= ((static_cast<unsigned long long>(c) << 32) | d) * 0xC2B2AE3D27D4EB4Full;
	h ^= ((static_cast<unsigned long long>(e) << 32) | f) * 0x165667B19E3779F9ull;
	h *= 0x9E3779B97F4A7C15ull;
	return static_cast<unsigned>(h >> 32);
}

float PlanFloor(float x, float z)
{
	PlanCache &p = Plan();
	if(kPLAN_CACHE_BUILD && p.depth > 0)
	{
		++p.floorQ;
		const unsigned xb = PlanBits(x), zb = PlanBits(z);
		PlanFloorSlot &slot = p.floor[PlanHash2(xb, zb) & (kPLAN_FLOOR_SLOTS - 1)];
		if((slot.epoch == p.epoch) && (slot.x == xb) && (slot.z == zb))
		{
			++p.floorHit;
			return slot.y;
		}
		const float y = TerrainFindFloor(x, z);
		slot.x = xb; slot.z = zb; slot.epoch = p.epoch; slot.y = y;
		return y;
	}
	return TerrainFindFloor(x, z);
}

bool PlanBoolGet(PlanBoolSlot *table, unsigned slots, unsigned hash, float x, float z, bool &out)
{
	PlanCache &p = Plan();
	if(!kPLAN_CACHE_BUILD || p.depth <= 0) return false;
	const unsigned xb = PlanBits(x), zb = PlanBits(z);
	const PlanBoolSlot &slot = table[hash & (slots - 1)];
	if((slot.epoch != p.epoch) || (slot.x != xb) || (slot.z != zb)) return false;
	out = slot.value != 0;
	return true;
}

void PlanBoolPut(PlanBoolSlot *table, unsigned slots, unsigned hash, float x, float z, bool value)
{
	PlanCache &p = Plan();
	if(p.depth <= 0) return;
	const unsigned xb = PlanBits(x), zb = PlanBits(z);
	PlanBoolSlot &slot = table[hash & (slots - 1)];
	slot.x = xb; slot.z = zb; slot.epoch = p.epoch; slot.value = value ? 1 : 0;
}

bool PlanFlat(float x, float z)
{
	PlanCache &p = Plan();
	const unsigned hash = PlanHash2(PlanBits(x), PlanBits(z));
	bool value = false;
	if(p.depth > 0)
	{
		++p.flatQ;
		if(PlanBoolGet(p.flat, kPLAN_FLAT_SLOTS, hash, x, z, value))
		{
			++p.flatHit;
			return value;
		}
	}
	value = IsFlatGround(x, z);
	PlanBoolPut(p.flat, kPLAN_FLAT_SLOTS, hash, x, z, value);
	return value;
}

bool PlanTravelGet(bool combat, const Vector &from, const Vector &to, bool &out)
{
	PlanCache &p = Plan();
	if(!kPLAN_CACHE_BUILD || p.depth <= 0) return false;
	++p.travelQ;
	const unsigned fx = PlanBits(from.x), fz = PlanBits(from.z);
	const unsigned tx = PlanBits(to.x), tz = PlanBits(to.z);
	const PlanTravelSlot &slot = p.travel[(PlanHash4(fx, fz, tx, tz) ^ (combat ? 0x9E37u : 0u)) & (kPLAN_TRAVEL_SLOTS - 1)];
	if((slot.epoch != p.epoch) || (slot.fx != fx) || (slot.fz != fz) ||
		(slot.tx != tx) || (slot.tz != tz) || (slot.combat != (combat ? 1 : 0))) return false;
	out = slot.value != 0;
	++p.travelHit;
	return true;
}

void PlanTravelPut(bool combat, const Vector &from, const Vector &to, bool value)
{
	PlanCache &p = Plan();
	if(p.depth <= 0) return;
	const unsigned fx = PlanBits(from.x), fz = PlanBits(from.z);
	const unsigned tx = PlanBits(to.x), tz = PlanBits(to.z);
	PlanTravelSlot &slot = p.travel[(PlanHash4(fx, fz, tx, tz) ^ (combat ? 0x9E37u : 0u)) & (kPLAN_TRAVEL_SLOTS - 1)];
	slot.fx = fx; slot.fz = fz; slot.tx = tx; slot.tz = tz;
	slot.epoch = p.epoch; slot.combat = combat ? 1 : 0; slot.value = value ? 1 : 0;
}

// kind 0 = DefenseGround (turret station), 1 = CraftGround (craft post).
bool PlanGroundGet(int kind, const Vector &from, const Vector &wanted, bool &ok, Vector &out)
{
	PlanCache &p = Plan();
	if(!kPLAN_CACHE_BUILD || p.depth <= 0) return false;
	++p.groundQ;
	const unsigned fx = PlanBits(from.x), fz = PlanBits(from.z);
	const unsigned wx = PlanBits(wanted.x), wz = PlanBits(wanted.z);
	const PlanGroundSlot &slot = p.ground[(PlanHash4(fx, fz, wx, wz) ^ (kind ? 0x85EBu : 0x9E37u)) & 1023u];
	if((slot.epoch != p.epoch) || (slot.kind != (unsigned char)kind) ||
		(slot.fx != fx) || (slot.fz != fz) || (slot.wx != wx) || (slot.wz != wz)) return false;
	ok = slot.ok != 0;
	out = Vector(slot.ox, slot.oy, slot.oz);
	++p.groundHit;
	return true;
}

void PlanGroundPut(int kind, const Vector &from, const Vector &wanted, bool ok, const Vector &out)
{
	PlanCache &p = Plan();
	if(p.depth <= 0) return;
	const unsigned fx = PlanBits(from.x), fz = PlanBits(from.z);
	const unsigned wx = PlanBits(wanted.x), wz = PlanBits(wanted.z);
	PlanGroundSlot &slot = p.ground[(PlanHash4(fx, fz, wx, wz) ^ (kind ? 0x85EBu : 0x9E37u)) & 1023u];
	slot.fx = fx; slot.fz = fz; slot.wx = wx; slot.wz = wz; slot.epoch = p.epoch;
	slot.kind = (unsigned char)kind; slot.ok = ok ? 1 : 0;
	slot.ox = out.x; slot.oy = out.y; slot.oz = out.z;
}

bool PlanViewGet(const Vector &from, const Vector &to, bool &out)
{
	PlanCache &p = Plan();
	if(!kPLAN_CACHE_BUILD || p.depth <= 0) return false;
	++p.viewQ;
	const unsigned fx = PlanBits(from.x), fy = PlanBits(from.y), fz = PlanBits(from.z);
	const unsigned tx = PlanBits(to.x), ty = PlanBits(to.y), tz = PlanBits(to.z);
	const PlanViewSlot &slot = p.view[PlanHash6(fx, fy, fz, tx, ty, tz) & (kPLAN_VIEW_SLOTS - 1)];
	if((slot.epoch != p.epoch) || (slot.fx != fx) || (slot.fy != fy) || (slot.fz != fz) ||
		(slot.tx != tx) || (slot.ty != ty) || (slot.tz != tz)) return false;
	out = slot.value != 0;
	++p.viewHit;
	return true;
}

void PlanViewPut(const Vector &from, const Vector &to, bool value)
{
	PlanCache &p = Plan();
	if(p.depth <= 0) return;
	const unsigned fx = PlanBits(from.x), fy = PlanBits(from.y), fz = PlanBits(from.z);
	const unsigned tx = PlanBits(to.x), ty = PlanBits(to.y), tz = PlanBits(to.z);
	PlanViewSlot &slot = p.view[PlanHash6(fx, fy, fz, tx, ty, tz) & (kPLAN_VIEW_SLOTS - 1)];
	slot.fx = fx; slot.fy = fy; slot.fz = fz; slot.tx = tx; slot.ty = ty; slot.tz = tz;
	slot.epoch = p.epoch; slot.value = value ? 1 : 0;
}

bool PlanInsideGet(const Vector &point, bool &out)
{
	PlanCache &p = Plan();
	if(!kPLAN_CACHE_BUILD || p.depth <= 0) return false;
	++p.insideQ;
	const unsigned hash = PlanHash2(PlanBits(point.x), PlanBits(point.z));
	if(PlanBoolGet(p.inside, kPLAN_INSIDE_SLOTS, hash, point.x, point.z, out))
	{
		++p.insideHit;
		return true;
	}
	return false;
}

void PlanInsidePut(const Vector &point, bool value)
{
	PlanCache &p = Plan();
	PlanBoolPut(p.inside, kPLAN_INSIDE_SLOTS, PlanHash2(PlanBits(point.x), PlanBits(point.z)), point.x, point.z, value);
}

// LegInside needs both endpoints; keep its own four-word key table so the
// two-word bool table stays shared with point tests.
struct PlanLegSlotEx { unsigned fx, fz, tx, tz, epoch; unsigned char value; };
// Audit XI P0-06: the leg table must share the thread_local PlanCache's
// ownership contract. A process-global table keyed by a thread-local epoch let
// two planning threads (or two world epochs) admit each other's stale hits.
thread_local PlanLegSlotEx gPlanLeg[kPLAN_LEG_SLOTS];

bool PlanLegGetEx(const Vector &from, const Vector &to, bool &out)
{
	PlanCache &p = Plan();
	if(!kPLAN_CACHE_BUILD || p.depth <= 0) return false;
	++p.legQ;
	const unsigned fx = PlanBits(from.x), fz = PlanBits(from.z);
	const unsigned tx = PlanBits(to.x), tz = PlanBits(to.z);
	const PlanLegSlotEx &slot = gPlanLeg[PlanHash4(fx, fz, tx, tz) & (kPLAN_LEG_SLOTS - 1)];
	if((slot.epoch != p.epoch) || (slot.fx != fx) || (slot.fz != fz) ||
		(slot.tx != tx) || (slot.tz != tz)) return false;
	out = slot.value != 0;
	++p.legHit;
	return true;
}

void PlanLegPutEx(const Vector &from, const Vector &to, bool value)
{
	PlanCache &p = Plan();
	if(p.depth <= 0) return;
	const unsigned fx = PlanBits(from.x), fz = PlanBits(from.z);
	const unsigned tx = PlanBits(to.x), tz = PlanBits(to.z);
	PlanLegSlotEx &slot = gPlanLeg[PlanHash4(fx, fz, tx, tz) & (kPLAN_LEG_SLOTS - 1)];
	slot.fx = fx; slot.fz = fz; slot.tx = tx; slot.tz = tz;
	slot.epoch = p.epoch; slot.value = value ? 1 : 0;
}

struct PlanCounters
{
	unsigned long long floorQ, floorHit, flatQ, flatHit;
	unsigned long long travelQ, travelHit, viewQ, viewHit;
	unsigned long long insideQ, insideHit, legQ, legHit, threats;
};

PlanCounters PlanTakeCounters()
{
	const PlanCache &p = Plan();
	PlanCounters c;
	c.floorQ = p.floorQ; c.floorHit = p.floorHit;
	c.flatQ = p.flatQ; c.flatHit = p.flatHit;
	c.travelQ = p.travelQ; c.travelHit = p.travelHit;
	c.viewQ = p.viewQ; c.viewHit = p.viewHit;
	c.insideQ = p.insideQ; c.insideHit = p.insideHit;
	c.legQ = p.legQ; c.legHit = p.legHit;
	c.threats = p.threatChecks;
	return c;
}

// Per-mission totals and a bounded ring for the tail percentiles.
struct PlanTotals
{
	unsigned long long decisions = 0, totalUs = 0, maxUs = 0;
	unsigned long long retries = 0, refused = 0;
	unsigned long long floorQ = 0, floorHit = 0, flatQ = 0, flatHit = 0;
	unsigned long long travelQ = 0, travelHit = 0, viewQ = 0, viewHit = 0;
	unsigned long long insideQ = 0, insideHit = 0, legQ = 0, legHit = 0;
	int ring[128] = {};
	int ringCount = 0, ringNext = 0;
	unsigned long long lastAggregateUs = 0;
	unsigned long long pending = 0;
};
PlanTotals &Totals()
{
	static PlanTotals totals;
	return totals;
}


unsigned long long PlanNowUs()
{
	return static_cast<unsigned long long>(std::chrono::duration_cast<std::chrono::microseconds>(
		std::chrono::steady_clock::now().time_since_epoch()).count());
}

// Audit XI P1-09: bounded inclusive latency for every nested planning stage.
// Cumulative mission counters live beside a 30 s rolling window; the aggregate
// line prints and resets the window, while Init() clears both.
enum PlanStage
{
	PSTAGE_STATION, PSTAGE_ROUTE, PSTAGE_SAFE, PSTAGE_GROUND, PSTAGE_CRAFT_GROUND,
	PSTAGE_DEF_TRAVEL, PSTAGE_CRAFT_TRAVEL, PSTAGE_NEAR_BASE, PSTAGE_VIEW,
	PSTAGE_REACH, PSTAGE_RETRY, PSTAGE_PLACE, PSTAGE_COUNT
};
struct PlanStageSlot
{
	unsigned long long calls = 0, totalUs = 0, maxUs = 0;
	unsigned long long winCalls = 0, winUs = 0, winMaxUs = 0;
};
struct PlanStageTable { PlanStageSlot s[PSTAGE_COUNT]; };
PlanStageTable &Stages()
{
	static PlanStageTable table;
	return table;
}
void ResetPlanStages()
{
	PlanStageTable &t = Stages();
	for(int i = 0; i < PSTAGE_COUNT; ++i) t.s[i] = PlanStageSlot{};
}
class PlanStageScope
{
public:
	explicit PlanStageScope(PlanStage stage) : idx(stage), started(PlanNowUs())
	{
		PlanStageSlot &t = Stages().s[idx];
		++t.calls;
		++t.winCalls;
	}
	~PlanStageScope()
	{
		const unsigned long long now = PlanNowUs();
		const unsigned long long us = now >= started ? now - started : 0;
		PlanStageSlot &t = Stages().s[idx];
		t.totalUs += us;
		t.winUs += us;
		if(us > t.maxUs) t.maxUs = us;
		if(us > t.winMaxUs) t.winMaxUs = us;
	}
	PlanStageScope(const PlanStageScope &) = delete;
	PlanStageScope &operator=(const PlanStageScope &) = delete;
private:
	int idx;
	unsigned long long started;
};
const char *PlanStageName(int stage)
{
	static const char *names[PSTAGE_COUNT] = {
		"station", "route", "safe", "ground", "craftground", "deftravel",
		"crafttravel", "nearbase", "view", "reach", "retry", "place"
	};
	return (stage >= 0 && stage < PSTAGE_COUNT) ? names[stage] : "?";
}

void PlanInvalidate()
{
	PlanCache &p = Plan();
	++p.epoch;
	if(p.epoch == 0) p.epoch = 1;
	p.areaBuilt = false;
}

class PlanDecision
{
public:
	explicit PlanDecision(const char *name_) : name(name_), before(PlanTakeCounters())
	{
		PlanCache &p = Plan();
		top = (p.watchDepth == 0);
		++p.watchDepth;
		started = PlanNowUs();
	}
	~PlanDecision()
	{
		PlanCache &p = Plan();
		--p.watchDepth;
		if(!top) return;
		const unsigned long long now = PlanNowUs();
		const unsigned long long us = now >= started ? now - started : 0;
		const PlanCounters after = PlanTakeCounters();
		PlanTotals &t = Totals();
		++t.decisions;
		t.totalUs += us;
		if(us > t.maxUs) t.maxUs = us;
		t.ring[t.ringNext] = static_cast<int>(us > 2000000000ull ? 2000000000ull : us);
		t.ringNext = (t.ringNext + 1) % 128;
		if(t.ringCount < 128) ++t.ringCount;
		t.floorQ += after.floorQ - before.floorQ; t.floorHit += after.floorHit - before.floorHit;
		t.flatQ += after.flatQ - before.flatQ; t.flatHit += after.flatHit - before.flatHit;
		t.travelQ += after.travelQ - before.travelQ; t.travelHit += after.travelHit - before.travelHit;
		t.viewQ += after.viewQ - before.viewQ; t.viewHit += after.viewHit - before.viewHit;
		t.insideQ += after.insideQ - before.insideQ; t.insideHit += after.insideHit - before.insideHit;
		t.legQ += after.legQ - before.legQ; t.legHit += after.legHit - before.legHit;
		if(scored && accepted == 0) ++t.refused;
		++t.pending;
		// A single expensive decision is the profile the audit asks for; the
		// aggregate below keeps a bounded periodic record of the rest.
		if(us >= 20000ull)
		{
			static unsigned long long lastDetail = 0;
			static unsigned detailLines = 0;
			if(detailLines < 3 || now - lastDetail >= 1000000ull)
			{
				lastDetail = now;
				++detailLines;
				VrvLog("Defense plan: %s %.1f ms, %u candidate(s), %u accepted, rejects ground %u spacing %u route %u view %u, threats %llu; terrain q=%llu h=%llu, flat q=%llu h=%llu, travel q=%llu h=%llu, view q=%llu h=%llu, area q=%llu h=%llu",
					name, static_cast<double>(us) / 1000.0, candidates, accepted,
					groundRejected, spacingRejected, routeRejected, viewRejected,
					static_cast<unsigned long long>(after.threats - before.threats),
					static_cast<unsigned long long>(after.floorQ - before.floorQ),
					static_cast<unsigned long long>(after.floorHit - before.floorHit),
					static_cast<unsigned long long>(after.flatQ - before.flatQ),
					static_cast<unsigned long long>(after.flatHit - before.flatHit),
					static_cast<unsigned long long>(after.travelQ - before.travelQ),
					static_cast<unsigned long long>(after.travelHit - before.travelHit),
					static_cast<unsigned long long>(after.viewQ - before.viewQ),
					static_cast<unsigned long long>(after.viewHit - before.viewHit),
					static_cast<unsigned long long>(after.insideQ - before.insideQ),
					static_cast<unsigned long long>(after.insideHit - before.insideHit));
			}
		}
		if(t.lastAggregateUs == 0) t.lastAggregateUs = now;
		if((now - t.lastAggregateUs >= 30000000ull) && t.pending > 0)
		{
			t.lastAggregateUs = now;
			t.pending = 0;
			int sorted[128];
			const int n = t.ringCount;
			for(int i = 0; i < n; ++i) sorted[i] = t.ring[i];
			for(int i = 1; i < n; ++i)
			{
				const int value = sorted[i];
				int j = i - 1;
				for(; j >= 0 && sorted[j] > value; --j) sorted[j + 1] = sorted[j];
				sorted[j + 1] = value;
			}
			const int p50 = n ? sorted[(n * 50) / 100] : 0;
			const int p95 = n ? sorted[(n * 95) / 100 < n ? (n * 95) / 100 : n - 1] : 0;
			VrvLog("Defense plan: %llu decision(s), median %.1f ms, p95 %.1f ms, max %.1f ms, total %.1f ms; saved by cache terrain %llu flat %llu travel %llu view %llu area %llu; retries %llu, refused %llu",
				t.decisions, static_cast<double>(p50) / 1000.0, static_cast<double>(p95) / 1000.0,
				static_cast<double>(t.maxUs) / 1000.0, static_cast<double>(t.totalUs) / 1000.0,
				t.floorHit, t.flatHit, t.travelHit, t.viewHit, t.insideHit, t.retries, t.refused);
			{
				char text[512] = "";
				int off = 0;
				bool any = false;
				for(int i = 0; i < PSTAGE_COUNT; ++i)
				{
					PlanStageSlot &stage = Stages().s[i];
					if(!stage.winCalls) continue;
					any = true;
					off += snprintf(text + off, sizeof(text) - (size_t)off,
						"%s%s %llu/%.1f/%.1f", off ? ", " : "", PlanStageName(i),
						stage.winCalls,
						static_cast<double>(stage.winUs) / 1000.0 / static_cast<double>(stage.winCalls),
						static_cast<double>(stage.winMaxUs) / 1000.0);
					if(off >= (int)sizeof(text) - 8) break;
				}
				if(any)
					VrvLog("Defense stages 30s (incl ms calls/avg/max): %s", text);
				for(int i = 0; i < PSTAGE_COUNT; ++i)
				{
					PlanStageSlot &stage = Stages().s[i];
					stage.winCalls = 0;
					stage.winUs = 0;
					stage.winMaxUs = 0;
				}
			}
		}
	}
	void Candidates(unsigned count) { candidates = count; }
	void Accepted(unsigned count) { accepted = count; }
	// An ineligible periodic check is not a failed placement decision.
	void Noop() { scored = false; }
	void Rejected(unsigned ground, unsigned spacing, unsigned route, unsigned view)
	{
		groundRejected = ground; spacingRejected = spacing; routeRejected = route; viewRejected = view;
	}
	void Retried() { ++Totals().retries; }
private:
	const char *name;
	bool top;
	unsigned long long started;
	PlanCounters before;
	unsigned candidates = 0, accepted = 0;
	bool scored = true;
	unsigned groundRejected = 0, spacingRejected = 0, routeRejected = 0, viewRejected = 0;
};
} // namespace

// Audit XI P1-05: bounded read of the recent top-level decision ring.
int VrvRecentPlanDurations(unsigned long long *outUs, int capacity)
{
	if(!outUs || capacity <= 0) return 0;
	PlanTotals &t = Totals();
	const int n = (t.ringCount < capacity) ? t.ringCount : capacity;
	for(int i = 0; i < n; ++i)
	{
		const int idx = (t.ringNext - 1 - i + 128) % 128;
		outUs[i] = (t.ring[idx] > 0) ? static_cast<unsigned long long>(t.ring[idx]) : 0ull;
	}
	return n;
}

DefensePlanScope::DefensePlanScope()
{
	if(!kPLAN_CACHE_BUILD) return;
	PlanCache &p = Plan();
	if(p.depth == 0)
	{
		PlanInvalidate();
		p.depth = 1;
	}
	else ++p.depth;
}

DefensePlanScope::~DefensePlanScope()
{
	if(!kPLAN_CACHE_BUILD) return;
	PlanCache &p = Plan();
	if(p.depth > 0) --p.depth;
}

// Defend: looked at once a second; roles and posts every few seconds.
static const float kTICK_SECONDS = 1.0f;
static const int kASSIGN_SECONDS = 4;

// One emplacement removes one quarter of the zone's mobile guard demand.
// An actual attack restores demand independently of existing static guns.
static int DefenseDemand(int Guns, bool Threat = false)
{
	return Threat ? 4 : Guns >= 4 ? 0 : Guns <= 0 ? 4 : 4-Guns;
}
// An enemy this close to a post or a scavenger is a threat to it.
static const float kPOST_THREAT = 150.0f;
// A post is watched this far: an attacker stops at its weapon range, which is
// often beyond kPOST_THREAT, so the guard has to look further out. The band
// ends where a shot on the post would otherwise be the first sign of trouble.
static const float kPOST_ALARM = 350.0f;
static const float kROAMER_THREAT = 120.0f;
// The one who shot a post counts from this far away (artillery, mortars).
static const float kSHOOTER_RANGE = 350.0f;
// The Hold that Shift+4 also gives arrives after Defend has started; a Hold
// this soon after the start is that one, not the player's next order.
static const int kHOLD_GRACE_SECONDS = 3;
// A turret's job keeps through a Go To this close to the turret this soon
// after the job began: the engine's way out of the factory (UpdateTurret).
static const int kWAY_OUT_SECONDS = 20;
static const float kWAY_OUT_DISTANCE = 60.0f;
// An escort this close to an attacked post helps it.
static const float kESCORT_HELP = 200.0f;
// A unit fights at most this far from what it defends, then goes back.
static const float kLEASH = 250.0f;
// The enemy burning a post can shoot it from its own weapon range, past
// kLEASH: a post's defender follows that far before giving up.
static const float kPOST_LEASH = kSHOOTER_RANGE + 10.0f;
// A unit answers fire from this close to itself.
static const float kSELF_DEFENSE = 250.0f;
// Strikes: an idle unit goes for defenseless enemy economy this close to it
// and this close to what it defends, two units per target; a target with an
// enemy combat craft, turret or gun tower this close is not defenseless.
static const float kSTRIKE_RANGE = 280.0f;
static const float kSTRIKE_LEASH = 420.0f;
static const int kSTRIKERS = 2;
static const float kSOFT_GUARD_RADIUS = 220.0f;
// Raids: extractors and deployed scavengers are struck from further away,
// only when genuinely isolated and the path has no enemy fighters/turrets.
static const float kRAID_RANGE = 420.0f;
static const float kRAID_LEASH = 550.0f;
// Guards circle their post at about this distance, moving on every few
// seconds (heavy craft less often).
static const float kPATROL_RADIUS = 55.0f;
static const int kPATROL_SECONDS = 12;
static const int kPATROL_SECONDS_HEAVY = 25;
// Quiet (SetQuiet): a unit whose Go To ended within this much of its patrol
// circle is in place and gets no new point.
static const float kQUIET_PLACE = 30.0f;
// Escorts per roaming scavenger at most (the rest guard).
static const int kESCORTS_PER_SCAV = 2;
// A deployed scavenger this close to another post is the same post.
static const float kSAME_POST = 20.0f;
// The base: posts this close to the recycler (else the factory) are left to
// the base; scavengers this close to it need no escort.
static const float kBASE_RADIUS = 220.0f;
static const float kESCORT_FREE_RADIUS = 120.0f;
// Pickets patrol this far out from the base toward the enemy, at these
// angles (degrees) from that direction, this wide around their place.
static const float kPICKET_DISTANCE = 300.0f;
static const float kPICKET_ANGLES[] = { 0.0f, 25.0f, -25.0f, 50.0f, -50.0f, 70.0f, -70.0f };
static const int kNUM_PICKET_SLOTS = sizeof(kPICKET_ANGLES) / sizeof(kPICKET_ANGLES[0]);
static const float kPICKET_PATROL = 40.0f;
// T-743: the ground check of a picket's lane starts this far out from the base.
// TerrainFindFloor over a building reads its collision mesh: from the base
// centre the walk began on the recycler, and a step up its own structure
// (ibrecy: 103.5 -> 110-113 m within 8 m on the bearings 30-150 degrees, the
// probe of 11.11.2026) closed every lane on that side, so all pickets stood
// on one side of the enemy axis. A real mesa under the base is wider than
// this and still closes the lanes down its cliff.
static const float kPICKET_LEG_START = 40.0f;
// T-743: the base line needs this many pickets per quarter of uncovered base
// demand (at most one per place). While no enemy is at the base, pickets
// beyond that (escorts are full by then) stand on the forward line:
// picket slots kNUM_PICKET_SLOTS and up, kFORWARD_STEP beyond the base line
// and never closer than kFORWARD_ENEMY_GAP to the nearest enemy base.
static const int kBASE_LINE_PER_DEMAND = 2;
static const float kFORWARD_STEP = 150.0f;
static const float kFORWARD_ENEMY_GAP = 450.0f;
static int BaseLineNeed(int Guns, bool Threat)
{
	if(Threat)
		return 1 << 20; // an attack keeps every picket on the base line
	const int need = kBASE_LINE_PER_DEMAND*DefenseDemand(Guns);
	return (need < kNUM_PICKET_SLOTS) ? need : kNUM_PICKET_SLOTS;
}
// An enemy this close to the base attacks it; defenders chase it this far
// from the base.
static const float kBASE_THREAT = 350.0f;
static const float kBASE_LEASH = 450.0f;
// A unit on a Go To that moved less than this radial distance in this long is stuck.
static const float kSTUCK_DISTANCE = 16.0f;
static const int kSTUCK_SECONDS = 7;
// An escort further than this from its scavenger drives after it.
static const float kESCORT_CHASE = 150.0f;
// Repair: service/ammo pods this close count; a unit this healthy is repaired;
// a trip ends after this long; a unit approaches the bay via Goto until within
// kDEPOT_APPROACH, then waits at the bay within kREPAIR_AT_DEPOT;
// after a trip that did not repair it, or with nowhere to go, it tries again
// after these.
static const float kREPAIR_POD_RANGE = 750.0f;
static const float kREPAIRED = 0.9f;
static const float kLOW_AMMO_RATIO = 0.08f;
static const int kREPAIR_MAX_SECONDS = 60;
static const float kDEPOT_APPROACH = 55.0f;
static const float kREPAIR_AT_DEPOT = 40.0f;
static const int kREPAIR_AGAIN_SECONDS = 5;
static const int kREPAIR_RETRY_SECONDS = 20;
// A service pod with an enemy this close is not safe to drive to.
static const float kPOD_DANGER = 140.0f;
// Loose scrap pieces within this radius belong to the same scrap cluster.
static const float kSCRAP_CLUSTER_RADIUS = 95.0f;

// Defend Pools: turrets and gun towers this close to a pool defend it.
static const float kPOOL_DEFENSE_RADIUS = 90.0f;
// A place this close to a turret or tower is taken.
static const float kPLACE_TAKEN = 15.0f;
// Turrets stand this far from the extractor, toward the enemy.
static const float kSTATION_DISTANCE = 38.0f;
// Secure Pools, Aggressive: an enemy base or gun this close to the pool is
// watched from its reach edge; a farther one is not.
static const float kOBSERVE_RANGE = 450.0f;
// T-655: an enemy extractor this close to a pool is what a Secure turret came
// to clear. It clears it from its place, deployed, so the place must reach it:
// within this share of the weapon's reach, less how far short of the place the
// turret may stop. The engine's AI holds fire while a friendly is in the line
// (ODF FireWhenCanHitFriends, default false): three Guards in a column were one
// firing, so a place keeps this far from the line of another turret.
static const float kCLEAR_EXTRACTOR_RANGE = 45.0f;
static const float kCLEAR_REACH_SHARE = 0.95f;
static const float kCLEAR_LANE_WIDTH = 12.0f;
static const float kCLEAR_BUILDING_WIDTH = 20.0f;
// A turret on its place that cannot hit the extractor for this long, and is
// not being shot at, tries another place.
static const int kCLEAR_REPLAN_SECONDS = 10;
static const float kCLEAR_QUIET_SECONDS = 12.0f;
// A turret this close to its place stops there (and deploys); deployed
// this close it is done.
static const float kSTATION_ARRIVE = 10.0f;
static const float kSTATION_STOPPED = 30.0f;
static const float kSTATION_OK = 25.0f;
// A turret stopped at its place this long without deploying gets a deploy
// order, repeated as often. Turrets deploy by themselves and take 8 s
// (ivturr timeDeploy); Deploy() works the deploy control like a key, so an
// earlier one stops a deploy under way.
static const int kDEPLOY_SECONDS = 20;
// A turret not deployed after this long deploys where it is.
static const int kTURRET_GIVE_UP_SECONDS = 150;
// A turret shot on its way fights the shooter at most this long, then goes
// on to its place.
static const int kTURRET_FIGHT_SECONDS = 60;
// Turrets at the same pool fan out by these angles (degrees) around the
// direction of the enemy.
static const float kSLOT_ANGLES[] = { 0.0f, 35.0f, -35.0f, 70.0f, -70.0f, 105.0f, -105.0f, 140.0f, -140.0f, 180.0f };
static const int kNUM_SLOTS = sizeof(kSLOT_ANGLES) / sizeof(kSLOT_ANGLES[0]);

// Marker of the SaveTail() block ("DEF1").
static const int kTAIL_TAG = 0x31464544;
// DEF2 stores the exact job and scheduling state; DEF1 only restarted jobs.
static const int kTAIL_TAG2 = 0x32464544;
static const int kTAIL_TAG3 = 0x33464544; // DEF3: expanded counted unit/turret registries.
static const int kTAIL_TAG4 = 0x34464544; // DEF4: Secure command intent after the unchanged DEF3 records.
static const int kTAIL_TAG5 = 0x35464544; // DEF5: deployed turret retaliation after DEF4.

enum { ROLE_NONE, ROLE_GUARD, ROLE_ESCORT, ROLE_PICKET, ROLE_SECURE, ROLE_BASE, NUM_ROLES };
enum { STATE_PATROL, STATE_RESPOND, STATE_STRIKE, STATE_REPAIR };
enum { TURRET_NONE, TURRET_MOVING, TURRET_ON_STATION, TURRET_SECURE_MOVING, TURRET_SECURE_ON_STATION,
	TURRET_BASE_MOVING, TURRET_BASE_ON_STATION, TURRET_RING_MOVING, TURRET_RING_ON_STATION };

// Aggressive Secure Pools rings each enemy base with this many posts, evenly
// spread, so one turret per post closes every way out.
static const int kRING_POSTS = 8;
// The ring stands just outside the base's own guns (WeaponReach + margin), as
// deep as that allows: this floor and ceiling keep posts on the map.
static const float kRING_MIN = 150.0f;
static const float kRING_MAX = 700.0f;
static const float kRING_REACH_MARGIN = 45.0f;
// Reuse the versioned secure records: positive marked slots are Nav jobs;
// negative combat slots encode the sector/layer of an enemy perimeter.
static const int kSECURE_NAV_SLOT = 1000000;

static bool TurretHuntHandoff(int Job,int Age,int TPS)
{
	return Age>=0 && Age<=kHOLD_GRACE_SECONDS*TPS &&
		(Job==TURRET_BASE_MOVING || Job==TURRET_RING_MOVING || Job==TURRET_SECURE_MOVING);
}

// A turret job as saved.
struct SavedTurret
{
	Handle h;
	int job;
	Handle pool;
	int slot;
	float x, z;
};
static SavedTurret s_LoadedTurrets[UnitDefense::LEGACY_MAX_TURRETS];
static int s_NumLoadedTurrets = 0;

static bool IsClass(const char *ObjClass, const char *Name)
{
	return _stricmp(ObjClass, Name) == 0;
}

static bool IsDefendClass(const char *ObjClass)
{
	return IsClass(ObjClass, "CLASS_WINGMAN") || IsClass(ObjClass, "CLASS_HOVER") ||
		IsClass(ObjClass, "CLASS_ASSAULTTANK") || IsClass(ObjClass, "CLASS_ASSAULTHOVER") ||
		IsClass(ObjClass, "CLASS_WALKER") || IsClass(ObjClass, "CLASS_MORPHTANK") ||
		IsClass(ObjClass, "CLASS_ARTILLERY");
}

// A Scion morph craft: its native Defend order deploys it into a turret, so
// VRV's jobs must never hand one out (T-1037, SRC-908).
static bool IsMorphTank(Handle h)
{
	char objClass[64] = "";
	return GetObjInfo(h, Get_GOClass, objClass) && IsClass(objClass, "CLASS_MORPHTANK");
}

// Economy: what a strike goes for.
static bool IsSoftClass(const char *ObjClass)
{
	return IsClass(ObjClass, "CLASS_SCAVENGER") || IsClass(ObjClass, "CLASS_SCAVENGERH") ||
		IsClass(ObjClass, "CLASS_EXTRACTOR") || IsClass(ObjClass, "CLASS_SERVICE") || IsClass(ObjClass, "CLASS_SERVICEH") ||
		IsClass(ObjClass, "CLASS_CONSTRUCTIONRIG") || IsClass(ObjClass, "CLASS_CONSTRUCTIONRIGT");
}

// A team a human plays (computer teams follow their AI plan). In teamplay a
// human ship may sit on any team of the alliance, so the whole allied block
// counts, exactly as UnitOrders decides the same question.
static bool IsHumanTeam(int Team)
{
	if((Team <= 0) || (Team >= MAX_TEAMS))
		return false;
	if(GetPlayerHandle(Team) != 0)
		return true;
	if(IsTeamplayOn())
	{
		const int first = GetFirstAlliedTeam(Team), last = GetLastAlliedTeam(Team);
		for(int t = first; (t > 0) && (t < MAX_TEAMS) && (t <= last); ++t)
			if(GetPlayerHandle(t) != 0)
				return true;
	}
	return false;
}

static Vector PositionOf(Handle h)
{
	Vector pos;
	GetPosition(h, pos);
	return pos;
}

static Vector OnGround(float x, float z)
{
	return Vector(x, PlanFloor(x, z), z);
}

// edge_path is the playable boundary; terrain may extend far beyond it.
// This is rebuilt from synchronized map data, never cached across missions,
// and shared across nested DefenseArea queries within the same call tree.
struct DefenseAreaData
{
	float minX = 0.0f, maxX = 0.0f, minZ = 0.0f, maxZ = 0.0f;
	std::vector<float> edge;
	void Build()
	{
		minX = GetTerrainMinX(); maxX = GetTerrainMaxX();
		minZ = GetTerrainMinZ(); maxZ = GetTerrainMaxZ();
		edge.clear();
		size_t count = 0; GetPathPoints("edge_path", count, NULL);
		if(count >= 2 && count <= 1024)
		{
			std::vector<float> points(2 * count);
			if(GetPathPoints("edge_path", count, points.data()))
			{
				float left = points[0], right = left, bottom = points[1], top = bottom;
				bool valid = true;
				for(size_t i = 0; i < count; ++i)
				{
					const float x = points[2*i], z = points[2*i+1];
					if(!(fabsf(x) < 1000000 && fabsf(z) < 1000000)) { valid = false; break; }
					if(x < left) left = x; if(x > right) right = x;
					if(z < bottom) bottom = z; if(z > top) top = z;
				}
				if(valid && right > left && top > bottom)
				{
					if(left > minX) minX = left; if(right < maxX) maxX = right;
					if(bottom > minZ) minZ = bottom; if(top < maxZ) maxZ = top;
					float area = 0;
					for(size_t i = 0, j = count-1; i < count; j = i++)
						area += points[2*j]*points[2*i+1]-points[2*i]*points[2*j+1];
					if(count >= 3 && fabsf(area) > 1.0f) edge.swap(points);
				}
			}
		}
		minX += 40.0f; maxX -= 40.0f; minZ += 40.0f; maxZ -= 40.0f;
	}
	bool Inside(const Vector &p) const
	{
		if(!(p.x >= minX && p.x <= maxX && p.z >= minZ && p.z <= maxZ)) return false;
		if(edge.empty()) return true;
		bool inside = false;
		const size_t count = edge.size()/2;
		for(size_t i = 0, j = count-1; i < count; j = i++)
		{
			const float ax=edge[2*j], az=edge[2*j+1], bx=edge[2*i], bz=edge[2*i+1];
			const float dx=bx-ax, dz=bz-az, length2=dx*dx+dz*dz;
			float t=length2>0 ? ((p.x-ax)*dx+(p.z-az)*dz)/length2 : 0;
			if(t<0) t=0; if(t>1) t=1;
			const float ex=p.x-ax-t*dx, ez=p.z-az-t*dz;
			if(ex*ex+ez*ez < 40.0f*40.0f) return false;
			if((az>p.z)!=(bz>p.z) && p.x < ax+(p.z-az)*dx/dz) inside=!inside;
		}
		return inside;
	}
	bool InsideCached(const Vector &p) const
	{
		bool cached = false;
		if(PlanInsideGet(p, cached)) return cached;
		const bool value = Inside(p);
		PlanInsidePut(p, value);
		return value;
	}
	bool LegInside(const Vector &from,const Vector &to) const
	{
		if(!InsideCached(to)) return false;
		if(edge.empty()) return true; // Rectangles are convex, including re-entry from outside.
		const float distance=DistanceXZ(from,to);
		if(!(distance<1000000.0f)) return false;
		const int steps=1+static_cast<int>(distance/8.0f);
		bool entered=InsideCached(from);
		for(int step=1;step<=steps;++step) {
			const float t=static_cast<float>(step)/steps;
			const bool inside=InsideCached(Vector(from.x+t*(to.x-from.x),0,from.z+t*(to.z-from.z)));
			if(entered && !inside) return false;
			entered=entered || inside;
		}
		return entered;
	}
};

// The map-boundary data lives for the planning batch when one is open, so a
// transient DefenseArea() no longer rebuilds it for every candidate point.
static DefenseAreaData &PlanAreaStorage()
{
	static thread_local DefenseAreaData area;
	return area;
}

struct DefenseArea
{
	static const DefenseAreaData *&Active()
	{
		static thread_local const DefenseAreaData *p = nullptr;
		return p;
	}
	const DefenseAreaData *prev;
	const DefenseAreaData *ref;
	DefenseAreaData owned;
	float minX, maxX, minZ, maxZ;
	DefenseArea() : prev(Active()), ref(prev)
	{
		if(!ref)
		{
			if(kPLAN_CACHE_BUILD && Plan().depth > 0)
			{
				if(!Plan().areaBuilt)
				{
					PlanAreaStorage().Build();
					Plan().areaBuilt = true;
				}
				ref = &PlanAreaStorage();
			}
			else
			{
				owned.Build();
				ref = &owned;
			}
			Active() = ref;
		}
		minX = ref->minX; maxX = ref->maxX; minZ = ref->minZ; maxZ = ref->maxZ;
	}
	~DefenseArea() { Active() = prev; }
	DefenseArea(const DefenseArea &) = delete;
	DefenseArea &operator=(const DefenseArea &) = delete;
	bool Inside(const Vector &p) const
	{
		bool cached = false;
		if(PlanInsideGet(p, cached)) return cached;
		const bool value = ref->Inside(p);
		PlanInsidePut(p, value);
		return value;
	}
	bool LegInside(const Vector &from,const Vector &to) const
	{
		bool cached = false;
		if(PlanLegGetEx(from,to,cached)) return cached;
		const bool value = ref->LegInside(from,to);
		PlanLegPutEx(from,to,value);
		return value;
	}
};

// A flat destination on the rim of a canyon is still unreachable. Check
// the whole approach, including long moves, instead of only its last 160m.
static bool DefenseTravelGroundUncached(const Vector &From, const Vector &To)
{
	if(!DefenseArea().LegInside(From,To)) return false;
	const float distance = DistanceXZ(From, To);
	if(!(distance < 1000000.0f)) return false;
	const int steps = 1 + (int)(distance / 8.0f);
	float last = PlanFloor(From.x, From.z);
	for(int i = 1; i <= steps; ++i)
	{
		const float t = (float)i / steps;
		const float y = PlanFloor(From.x + t*(To.x-From.x), From.z + t*(To.z-From.z));
		if(!(fabsf(y-last) <= (distance / steps)*0.65f + 0.5f)) return false;
		last = y;
	}
	return true;
}

static bool DefenseTravelGround(const Vector &From, const Vector &To)
{
	PlanStageScope stage(PSTAGE_DEF_TRAVEL);
	bool cached = false;
	if(PlanTravelGet(false, From, To, cached)) return cached;
	const bool value = DefenseTravelGroundUncached(From, To);
	PlanTravelPut(false, From, To, value);
	return value;
}

// T-1096: the engine's own ground route, as the 2.0.185 FindAiPath export
// hands it back (count at +0x8, XZ pairs at +0xc; type 3 is BAD_PATH, the
// two-point line through the obstruction). A turret drives this route, not the
// straight line DefenseTravelGround samples, and a raid reaches the base along
// it. Returns 1 for a usable route, 0 for BAD_PATH, -1 when the engine gave
// no path at all.
struct DefenseAiPathView { void *vtable; const char *name; int count; const float *points; int type; int stamp; };
static int DefenseEngineRoute(const Vector &From, const Vector &To, std::vector<Vector> &Route)
{
	Route.clear();
	AiPath *path = FindAiPath(OnGround(From.x, From.z), OnGround(To.x, To.z));
	if(!path) return -1;
	const DefenseAiPathView *view = reinterpret_cast<const DefenseAiPathView *>(path);
	const bool usable = (view->type != 3) && (view->count >= 2) && (view->count <= 4096) && (view->points != nullptr);
	if(usable)
		for(int i = 0; i < view->count; ++i)
			Route.push_back(Vector(view->points[2*i], 0.0f, view->points[2*i+1]));
	FreeAiPath(path);
	return usable ? 1 : 0;
}

// Where a route from Home first crosses the circle of Radius about it: the
// side of the base the enemy's road leaves by. False when the route never
// gets that far out.
static bool RoadBearing(const std::vector<Vector> &Route, const Vector &Home, float Radius, Vector &Bearing)
{
	for(size_t i = 1; i < Route.size(); ++i)
	{
		const float d = DistanceXZ(Home, Route[i]);
		if(d < Radius) continue;
		const float d0 = DistanceXZ(Home, Route[i-1]);
		float t = (d - d0 > 0.01f) ? (Radius - d0) / (d - d0) : 1.0f;
		if(t < 0.0f) t = 0.0f;
		if(t > 1.0f) t = 1.0f;
		const Vector p(Route[i-1].x + t*(Route[i].x - Route[i-1].x), 0.0f, Route[i-1].z + t*(Route[i].z - Route[i-1].z));
		const float length = DistanceXZ(Home, p);
		if(length < 1.0f) return false;
		Bearing = Vector((p.x - Home.x)/length, 0.0f, (p.z - Home.z)/length);
		return true;
	}
	return false;
}

// Driven length of a route from From to To, the legs to and from its ends
// included, and how far from Home it strays.
static float RouteLength(const std::vector<Vector> &Route, const Vector &From, const Vector &To, const Vector &Home, float &Farthest)
{
	Farthest = std::max(DistanceXZ(Home, From), DistanceXZ(Home, To));
	if(Route.empty()) return DistanceXZ(From, To);
	float length = DistanceXZ(From, Route.front()) + DistanceXZ(Route.back(), To);
	for(size_t i = 0; i < Route.size(); ++i)
	{
		if(i > 0) length += DistanceXZ(Route[i-1], Route[i]);
		Farthest = std::max(Farthest, DistanceXZ(Home, Route[i]));
	}
	return length;
}

// A craft is not a turret station. A turret has to shoot from where it stands,
// so its station needs flat ground; a craft drives up a hill and the engine's
// navigation follows the slope. The turret rule (any step over 0.65 of its own
// length, about 33 degrees) refused real hills: Secure Pools sent 7 of 8 combat
// units back to Defend on a hilly map, and searching 60 waypoints instead of the
// straight line starved the simulation in MPI. A craft still cannot climb a
// cliff wall, and it cannot stand on water.
static bool CraftTravelGroundUncached(const Vector &From, const Vector &To)
{
	if(!DefenseArea().LegInside(From,To)) return false;
	// Audit XI P0-07(D): the same exact XZ length feeds the bound, the step
	// count and every slope tolerance; hoisting it changes no float result.
	const float distance = DistanceXZ(From, To);
	if(!(distance < 1000000.0f)) return false;
	if(TerrainIsWater(To.x, To.z)) return false;
	const int steps = 1 + (int)(distance / 8.0f);
	float last = PlanFloor(From.x, From.z);
	for(int i = 1; i <= steps; ++i)
	{
		const float t = (float)i / steps;
		const float y = PlanFloor(From.x + t*(To.x-From.x), From.z + t*(To.z-From.z));
		if(!(fabsf(y-last) <= (distance / steps) * 1.5f + 0.5f)) return false;
		last = y;
	}
	return true;
}

static bool CraftTravelGround(const Vector &From, const Vector &To)
{
	PlanStageScope stage(PSTAGE_CRAFT_TRAVEL);
	bool cached = false;
	if(PlanTravelGet(true, From, To, cached)) return cached;
	const bool value = CraftTravelGroundUncached(From, To);
	PlanTravelPut(true, From, To, value);
	return value;
}

// T-743 / Matriarch roof escape: TerrainFindFloor over a building reads its
// collision mesh (+14..18 m canopy on fbrecy/ibrecy), so a craft sitting on a
// recycler/factory/bay pad sees a vertical cliff drop on step 1 of any travel
// walk. When From is directly under an overhead roof mesh, or sits on a local
// building roof peak near Anchor (<= 30 m above level ground on both sides),
// begin the terrain walk just outside the building footprint (kPICKET_LEG_START)
// toward To. Real mesas (60 m+ wide, 60-120 m high) and rising cliffs fail.
static Vector BuildingExitStart(const Vector &From, const Vector &To, const Vector *Anchor = nullptr)
{
	const float dist = DistanceXZ(From, To);
	if(!(dist > 1.0f)) return From;
	const float yFrom = PlanFloor(From.x, From.z);
	const bool underRoof = yFrom > From.y + 2.5f;
	const bool onAnchor = (Anchor != nullptr) && (DistanceXZ(From, *Anchor) < kPICKET_LEG_START);
	if(!underRoof && !onAnchor) return From;
	const Vector origin = onAnchor ? *Anchor : From;
	const float odx = To.x - origin.x, odz = To.z - origin.z;
	const float olen = sqrtf(odx * odx + odz * odz);
	if(!(olen > kPICKET_LEG_START)) return From;
	const float ux = odx / olen, uz = odz / olen;
	const Vector exitPt = OnGround(origin.x + kPICKET_LEG_START * ux, origin.z + kPICKET_LEG_START * uz);
	if(underRoof)
	{
		if(fabsf(exitPt.y - From.y) <= 20.0f) return exitPt;
		return From;
	}
	// Anchor roof peak check: drop from roof to surrounding ground is 2.5..30 m,
	// and opposite side of the building sits at compatible ground elevation.
	const float drop = yFrom - exitPt.y;
	if((drop > 2.5f) && (drop <= 30.0f))
	{
		const float yOpp = PlanFloor(origin.x - kPICKET_LEG_START * ux, origin.z - kPICKET_LEG_START * uz);
		if(fabsf(exitPt.y - yOpp) <= 16.0f) return exitPt;
	}
	return From;
}

static bool SameSecurePool(Handle a, Handle b)
{
	return (a == b) || ((a != 0) && (b != 0) && IsAround(a) && IsAround(b) &&
		(DistanceXZ(PositionOf(a), PositionOf(b)) < 35.0f));
}

struct ThreatReach { Handle h; int turn; float range; };
static ThreatReach s_ThreatReach[768];
static std::map<std::string,float> s_WeaponReach;
// Hull definitions are immutable during a mission. Cache missing radii too:
// reopening an inherited ODF for every berth/blocker held a turn for seconds.
static std::map<std::string,float> s_FormationRadii;
static std::map<std::string,float> s_CollisionRadii;

// Definitions stay fixed for a mission; equipment on an actor can change.
// Keep native equipment reads live while resolving each definition only once.
static float WeaponDefinitionReach(const char *Weapon)
{
	char weapon[64];strcpy_s(weapon,Weapon);CleanODFName(weapon);_strlwr_s(weapon);
	const auto known=s_WeaponReach.find(weapon);
	if(known!=s_WeaponReach.end()) return known->second;
	char value[64]="",ordnance[64]="";float range=0.0f;
	if(GetODFStringInherited(weapon,"WeaponClass","aiRange",value,sizeof(value))) range=(float)atof(value);
	if(GetODFStringInherited(weapon,"WeaponClass","ordName",ordnance,sizeof(ordnance))) {
		float life=0.0f,speed=0.0f;
		if(GetODFStringInherited(ordnance,"OrdnanceClass","lifeSpan",value,sizeof(value))) life=(float)atof(value);
		if(GetODFStringInherited(ordnance,"OrdnanceClass","shotSpeed",value,sizeof(value))) speed=(float)atof(value);
		const float physical=life*speed;
		if(physical>range && physical<100000.0f) range=physical;
	}
	if(s_WeaponReach.size()<4096) s_WeaponReach.emplace(weapon,range);
	return range;
}

// The actual equipped weapons, including upgrades. Unknown ranges use a
// conservative caller fallback. No random input or local-player state.
static float WeaponReach(Handle h, int Turn)
{
	ThreatReach &cache = s_ThreatReach[(unsigned int)h % 768];
	if((cache.h == h) && (cache.turn == Turn)) return cache.range;
	PlanStageScope stage(PSTAGE_REACH);
	float reach = 0.0f;
	for(int slot = 0; slot < 5; ++slot)
	{
		char weapon[64] = "";
		switch(slot)
		{
		case 0: GetObjInfo(h, Get_Weapon0Config, weapon); break;
		case 1: GetObjInfo(h, Get_Weapon1Config, weapon); break;
		case 2: GetObjInfo(h, Get_Weapon2Config, weapon); break;
		case 3: GetObjInfo(h, Get_Weapon3Config, weapon); break;
		default: GetObjInfo(h, Get_Weapon4Config, weapon); break;
		}
		if(weapon[0] == '\0') continue;
		CleanODFName(weapon);
		const float range=WeaponDefinitionReach(weapon);
		if((range > reach) && (range < 100000.0f)) reach = range;
	}
	cache.h = h; cache.turn = Turn; cache.range = reach;
	return reach;
}

// A unit answers fire from a shooter this far away: its own self-defense
// range, or the shooter's reach, since artillery lands hits from past 250 m.
static float AnswerReach(Handle Shooter, int Turn)
{
	float reach = WeaponReach(Shooter, Turn) + 20.0f;
	if(reach < kSELF_DEFENSE)
		reach = kSELF_DEFENSE;
	if(reach > kPOST_LEASH)
		reach = kPOST_LEASH;
	return reach;
}

static float SegmentDistance(const Vector &Point, const Vector &From, const Vector &To)
{
	const float dx = To.x - From.x, dz = To.z - From.z, len2 = dx * dx + dz * dz;
	float t = (len2 > 1.0f) ? ((Point.x - From.x) * dx + (Point.z - From.z) * dz) / len2 : 0.0f;
	if(t < 0.0f) t = 0.0f;
	if(t > 1.0f) t = 1.0f;
	return DistanceXZ(Point, Vector(From.x + t * dx, 0.0f, From.z + t * dz));
}

static bool TerrainView(const Vector &From, const Vector &To)
{
	PlanStageScope stage(PSTAGE_VIEW);
	bool cached = false;
	if(PlanViewGet(From, To, cached)) return cached;
	const int steps = 1 + (int)(DistanceXZ(From, To) / 16.0f);
	bool clear = true;
	for(int i = 1; i < steps; ++i)
	{
		const float t = (float)i / steps;
		if(PlanFloor(From.x + t * (To.x - From.x), From.z + t * (To.z - From.z)) >
			From.y + 5.0f + t * (To.y - From.y)) { clear = false; break; }
	}
	PlanViewPut(From, To, clear);
	return clear;
}

// T-655: can a turret with this reach hit To from From? A shot flies in 3-D, so
// the height between them counts. Margin is how far short of From it may stop.
static bool CanHitFrom(const Vector &From, const Vector &To, float Reach, float Margin)
{
	const float dx = To.x - From.x, dy = To.y - From.y, dz = To.z - From.z;
	const float limit = Reach * kCLEAR_REACH_SHARE - Margin;
	return (limit > 0.0f) && ((dx * dx + dy * dy + dz * dz) <= (limit * limit)) && TerrainView(From, To);
}

// Local patrol moves must not select a flat ledge above a canyon wall.
// Endpoints must be inside the playable area and every approach is sampled;
// a distant flat plateau must not bypass the short-approach slope check.
static bool DefenseGround(const Vector &From, const Vector &Wanted, Vector &Out)
{
	PlanStageScope stage(PSTAGE_GROUND);
	bool cached = false;
	Vector cachedOut;
	if(PlanGroundGet(0, From, Wanted, cached, cachedOut)) { if(cached) Out = cachedOut; return cached; }
	const DefenseArea area;
	for(int ring = 0; ring <= 3; ++ring)
	{
		const int count = ring ? 16 : 1;
		for(int i = 0; i < count; ++i)
		{
			const float angle = (float)i * 0.39269908f;
			const Vector p = OnGround(Wanted.x + ring * 20.0f * cosf(angle), Wanted.z + ring * 20.0f * sinf(angle));
			if(!area.Inside(p) || !PlanFlat(p.x, p.z) || !DefenseTravelGround(From,p))
				continue;
			Out = p; PlanGroundPut(0, From, Wanted, true, Out); return true;
		}
	}
	PlanGroundPut(0, From, Wanted, false, Vector(0.0f, 0.0f, 0.0f));
	return false; // Never return the rejected wall as a fallback.
}

// A post or patrol point for a craft: inside the playable area and on land.
// The slope and ledge rules above belong to turret stations, which have to
// shoot from where they stand.
static bool CraftGround(const Vector &From, const Vector &Wanted, Vector &Out)
{
	PlanStageScope stage(PSTAGE_CRAFT_GROUND);
	bool cached = false;
	Vector cachedOut;
	if(PlanGroundGet(1, From, Wanted, cached, cachedOut)) { if(cached) Out = cachedOut; return cached; }
	const DefenseArea area;
	for(int ring = 0; ring <= 3; ++ring)
	{
		const int count = ring ? 16 : 1;
		for(int i = 0; i < count; ++i)
		{
			const float angle = (float)i * 0.39269908f;
			const Vector p = OnGround(Wanted.x + ring * 20.0f * cosf(angle), Wanted.z + ring * 20.0f * sinf(angle));
			if(!area.Inside(p) || !CraftTravelGround(From, p)) continue;
			Out = p; PlanGroundPut(1, From, Wanted, true, Out); return true;
		}
	}
	PlanGroundPut(1, From, Wanted, false, Vector(0.0f, 0.0f, 0.0f));
	return false;
}

static Vector DefenseHomeApproach(Handle h, Handle Base)
{
	const Vector from = PositionOf(h), base = PositionOf(Base);
	const float distance = DistanceXZ(from, base);
	const float dx = (distance > 1.0f) ? (from.x - base.x) / distance : 1.0f;
	const float dz = (distance > 1.0f) ? (from.z - base.z) / distance : 0.0f;
	return OnGround(base.x + 70.0f * dx, base.z + 70.0f * dz);
}

bool UnitDefense::ReachableGround(const Vector &From, const Vector &Wanted, Vector &Out)
{
	return DefenseGround(From,Wanted,Out);
}

bool UnitDefense::BaseBuildingSite(const Vector &Home, const Vector &Front, int Role, int Slot,
	const std::vector<Vector> &Occupied, Vector &Out)
{
	const DefenseArea area;
	for(int attempt=0;attempt<35;++attempt)
	{
		const auto offset=vrv::layout::Candidate(static_cast<vrv::layout::Role>(Role),Slot,attempt);
		const Vector point=OnGround(Home.x+offset.forward*Front.x+offset.lateral*Front.z,
			Home.z+offset.forward*Front.z-offset.lateral*Front.x);
		if(point.y<0 || !area.Inside(point) || !PlanFlat(point.x,point.z) ||
			BuildingFootprintDelta(point.x,point.z,16.0f)>1.25f || !DefenseTravelGround(Home,point)) continue;
		bool clear=true;
		for(const Vector &other:Occupied) if(DistanceXZ(other,point)<60.0f) {clear=false;break;}
		if(clear) {Out=point;return true;}
	}
	return false;
}

static void TellOwner(Handle h, const char *Text)
{
	if(GetTeamNum(h) == GetLocalPlayerTeamNumber())
		ShowVrvMessage(Text);
}

// Slot in Array (Count entries used) that is free or whose object is gone.
template<class T> static int FreeEntry(T *Array, int &Count, int Max)
{
	int i = 0;
	while((i < Count) && (Array[i].h != 0) && IsAround(Array[i].h))
		++i;
	if(i >= Max)
		return -1;
	if(i == Count)
		++Count;
	return i;
}

template<class T> static int FreeEntry(std::vector<T> &Array, int &Count, int Max)
{
	int i = 0;
	while((i < Count) && (Array[i].h != 0) && IsAround(Array[i].h)) ++i;
	if(i >= Max) return -1;
	if(i == Count)
	{
		if((size_t)Count == Array.size()) Array.push_back(T());
		++Count;
	}
	return i;
}


UnitDefense::UnitDefense(void)
{
	Init();
}

void UnitDefense::Init(void)
{
	memset(m_SecureNav, 0, sizeof(m_SecureNav));
	memset(m_BaseNav, 0, sizeof(m_BaseNav));
	for(int team = 0; team < MAX_TEAMS; ++team)
		m_SecureMode[team] = SECURE_AGGRESSIVE;
	memset(s_ThreatReach, 0, sizeof(s_ThreatReach));
	PlanInvalidate();
	ResetPlanStages();
	s_WeaponReach.clear();
	s_FormationRadii.clear();
	s_CollisionRadii.clear();
	m_Unit.clear();
	m_Turret.clear();
	m_TurretRetaliation.clear();
	m_SecureRequests.clear();
	m_RetrySecure = false;
	m_AdoptSecure = false;
	memset(m_Foe, 0, sizeof(m_Foe));
	memset(m_Dirty, 0, sizeof(m_Dirty));
	memset(m_NextAssign, 0, sizeof(m_NextAssign));
	memset(m_LineLog, 0, sizeof(m_LineLog));
	memset(m_ShotPost, 0, sizeof(m_ShotPost));
	memset(m_ShotTime, 0, sizeof(m_ShotTime));
	memset(m_ScrapZone, 0, sizeof(m_ScrapZone));
	memset(m_Deposit, 0, sizeof(m_Deposit));
	m_NumUnits = 0;
	m_NumTurrets = 0;
	m_NumFoes = 0;
	m_Turn = 0;
	m_NextTick = 0;
	m_NumShotPosts = 0;
	m_NumScavEntries = 0;
	m_NumGuns = 0;
	m_NumSoft = 0;
	m_NumPods = 0;
	m_NumScrapZones = 0;
	m_NumDeposits = 0;
	m_ScanTurn = -1;
	m_ThreatSnapTurn = -1;
	m_HoldTeam = 0;
	m_HoldUntil = -1;
	m_SecureTeam = 0;
	m_SecureUntil = -1;
	m_RepairRatio = 0.0f;
	m_TurretSecureShare = 100;
	m_TurretDefendShare = 100;
	m_DefendDepth = 40;
	m_Quiet = false;
	m_TPS = 10;
	m_NumLoadedUnits = 0;
	m_RuntimeLoaded = false;
	s_NumLoadedTurrets = 0;
	m_FallbackScanTurn = -1;
	m_FallbackScanAll.clear();
}

void UnitDefense::BeginDefend(int u)
{
	Unit &U = m_Unit[u];
	const int team = GetTeamNum(U.h);
	const Vector pos = PositionOf(U.h);
	U.job = true;
	U.role = ROLE_NONE;
	U.post = 0;
	U.slot = -1;
	U.state = STATE_PATROL;
	U.target = 0;
	U.respondPost = 0;
	U.respondBase = false;
	U.orderCmd = CMD_NONE;
	U.viaX = 0.0f;
	U.viaZ = 0.0f;
	U.nextPatrol = 0;
	U.shotSeen = GetLastEnemyShot(U.h);
	U.startTurn = m_Turn;
	U.movedX = pos.x;
	U.movedZ = pos.z;
	U.movedTurn = m_Turn;
	U.repairRetry = 0;
	U.repairSpot = 0;
	U.flankUntil = 0;
	m_Dirty[team] = true;
	m_NextTick = 0; // orders at the next look
	VrvLog("Defend: team %d unit %d (%s, %.0f m/s)", team, U.h, U.heavy ? "heavy" : "fast", U.speed);
}

bool UnitDefense::StartBaseTurret(Handle h, int Deepness, bool Computer)
{
	if(!PlaceBaseTurret(h, Deepness, Computer)) return false;
	ForgetSecure(h); // A new Defend order replaces the commander's Secure order.
	return true;
}

bool UnitDefense::PlaceBaseTurret(Handle h, int Deepness, bool Computer, float MinRelocateDistance)
{
	PlanStageScope stage(PSTAGE_PLACE);
	DefensePlanScope planScope;
	PlanDecision decision("PlaceBaseTurret");
	if(Deepness < 10 || Deepness > 100 || !IsAround(h) || !IsAlive2(h)) return false;
	const int team = GetTeamNum(h);
	if(!Computer && !IsHumanTeam(team)) return false;
	char cls[64] = ""; GetObjInfo(h, Get_GOClass, cls);
	if(!IsClass(cls, "CLASS_TURRETTANK")) return false;
	const int index = Register(h, cls);
	if(index < 0) return false;
	// The engine fills the team slot when the base object registers. An order
	// in the same tick the match's recycler appears still sees it empty, and
	// refusing there left the first Defend of a game without a station.
	const Handle slotRecycler = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_RECYCLER);
	const Handle slotFactory = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_FACTORY);
	const bool factoryLive = slotFactory && IsAround(slotFactory) && IsAlive2(slotFactory) &&
		GetTeamNum(slotFactory) == team;
	const bool slotLive = ((slotRecycler != 0) && IsAround(slotRecycler) && IsAlive2(slotRecycler)) ||
		factoryLive;
	const Vector from = PositionOf(h);
	Handle base = BaseAnchor(team, from);
	// A turret at a separated factory can defend that base even when the
	// recycler's perimeter is across a cliff.
	if(factoryLive && (!base || DistanceXZ(from,PositionOf(slotFactory)) < DistanceXZ(from,PositionOf(base))))
		base = slotFactory;
	if(base == 0) { VrvLog("Defend base: turret %d has no live recycler/factory anchor",h); return false; }
	if(!slotLive)
		VrvLog("Defend base: team %d turret %d uses friendly base %d (own team slots empty)", team, h, base);
	Scan();
	const Vector home = PositionOf(base);
	const DefenseArea area;
	const Handle enemyBase = EnemyBase(team, home);
	// With no live hostile producer, stay by home and face into the map.
	// A passing enemy scout must not rotate the entire defensive front.
	const Vector enemy = enemyBase ? PositionOf(enemyBase) :
		Vector(0.5f*(area.minX+area.maxX), 0, 0.5f*(area.minZ+area.maxZ));
	const float enemyDistance = DistanceXZ(home, enemy);
	Vector direction = enemyDistance > 1.0f ?
		Vector((enemy.x-home.x)/enemyDistance, 0, (enemy.z-home.z)/enemyDistance) : Vector(0,0,1);
	std::vector<Handle> objects;
	vrv::worldindex::CopyHandles(objects, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); });
	std::vector<Vector> obstacles;
	std::vector<Vector> fixedGuns;
	float extent = 50.0f;
	// Even at maximum Deepness, defend our half of the field, within
	// supporting distance of home. The enemy base defines the forward axis.
	float frontier = enemyBase ? (enemyDistance * 0.45f) : 180.0f;
	if(frontier > 700.0f) frontier = 700.0f;
	for(Handle object : objects)
	{
		if(object == h || !IsAround(object)) continue;
		if(IsBuilding(object))
		{
			const Vector p = PositionOf(object);
			obstacles.push_back(p);
			const int owner = GetTeamNum(object);
			char objectClass[64] = ""; GetObjInfo(object,Get_GOClass,objectClass);
			if((owner == team || IsTeamAllied(team,owner)) && IsClass(objectClass,"CLASS_TURRET") && IsAlive2(object) && IsPowered(object))
				fixedGuns.push_back(p);
			const float distance = DistanceXZ(home, p);
			if((owner == team || IsTeamAllied(team, owner)) && distance < 240.0f && distance + 40.0f > extent)
				extent = distance + 40.0f;
		}
	}
	// Even maximum depth stays outside every hostile base's territory.
	float enemyClearance = (enemyBase && (enemyDistance > 0.0f))
		? std::min(400.0f, std::max(140.0f, enemyDistance * 0.55f))
		: 400.0f;
	// T-1095: the edge of the nearest hostile base's ground, where a late
	// game line may reach once the own half is held.
	float late = enemyBase ? (enemyDistance - enemyClearance) : frontier;
	for(int hostile = 1; hostile < MAX_TEAMS; ++hostile)
	{
		if(hostile == team || IsTeamAllied(team, hostile)) continue;
		for(int slot : { DLL_TEAM_SLOT_RECYCLER, DLL_TEAM_SLOT_FACTORY })
		{
			const Handle b = GetObjectByTeamSlot(hostile, slot);
			if(!b || !IsAround(b) || !IsAlive2(b)) continue;
			const float d = DistanceXZ(home, PositionOf(b));
			const float clearance = std::min(400.0f, std::max(140.0f, d * 0.55f));
			if(clearance < enemyClearance) enemyClearance = clearance;
			const float limit = d - clearance;
			if(limit < frontier) frontier = limit;
			if(limit < late) late = limit;
		}
	}
	if(frontier < 55.0f) return false;
	// T-1095: Defend holds the own half of the field, out to the frontier.
	// Standing defences that already hold that half (powered gun towers and
	// turrets deployed at their posts) let the line move on toward the enemy
	// base, one step past the farthest of them (DefendReach.h).
	std::vector<vrv::defendreach::Post> standing;
	for(const Vector &g : fixedGuns) standing.push_back({g.x, g.z});
	for(int t = 0; t < m_NumTurrets; ++t)
	{
		const Turret &other = m_Turret[t];
		if(other.h == h || !IsAround(other.h) || !IsDeployed(other.h)) continue;
		if(other.job != TURRET_ON_STATION && other.job != TURRET_SECURE_ON_STATION &&
			other.job != TURRET_BASE_ON_STATION && other.job != TURRET_RING_ON_STATION) continue;
		const int owner = GetTeamNum(other.h);
		if(owner != team && !IsTeamAllied(team, owner)) continue;
		const Vector p = PositionOf(other.h);
		standing.push_back({p.x, p.z});
	}
	const float reach = vrv::defendreach::Reach(home.x, home.z, direction.x, direction.z, frontier, late,
		standing.data(), static_cast<int>(standing.size()));
	if(reach > frontier)
		VrvLog("Defend base: team %d holds its half with %d standing defences; the line moves out to %.0f m (mid-map %.0f m)",
			team, static_cast<int>(standing.size()), reach, frontier);
	const int baseSafeMode = (enemyClearance < 400.0f) ? SECURE_AGGRESSIVE : SECURE_SIDE;
	const float depth = (Deepness - 10) / 90.0f;
	const float maximum = (reach < 85.0f) ? reach : 85.0f + depth * (reach - 85.0f);
	// T-1096: the front of the base is the side the enemy's road leaves it by,
	// not the straight bearing to the enemy base. On a canyon map the straight
	// line points at a cliff while raids come round another side, and the
	// turrets held the wrong border. The engine's own route is what every
	// raider drives; with none, the straight bearing stays.
	std::vector<Vector> leg;
	if(enemyBase && (DefenseEngineRoute(home, enemy, leg) > 0))
	{
		Vector road(0,0,0);
		const float roadRadius = std::min(maximum, std::max(85.0f, extent + 65.0f));
		if(RoadBearing(leg, home, roadRadius, road))
		{
			const float turn = acosf(std::max(-1.0f, std::min(1.0f, road.x*direction.x + road.z*direction.z)));
			if(turn > 0.1745f)
				VrvLog("Defend base: turret %d holds the side the enemy's road leaves by, %.0f deg off the straight bearing",
					h, turn * 57.29578f);
			direction = road;
		}
	}
	std::vector<Vector> guns;
	bool covered[5] = {};
	for(int g = 0; g < m_NumGuns; ++g)
	{
		const Gun &gun = m_Gun[g];
		if(gun.h == h || !IsAround(gun.h) || !(gun.team == team || IsTeamAllied(team, gun.team))) continue;
		Vector p = gun.pos;
		for(int t = 0; t < m_NumTurrets; ++t)
			if(m_Turret[t].h == gun.h && m_Turret[t].job != TURRET_NONE)
				p = OnGround(m_Turret[t].x, m_Turret[t].z);
		guns.push_back(p);
	}
	// Reservations count immediately, including turrets ordered one at a time
	// before the next world scan has discovered them as guns.
	for(int t = 0; t < m_NumTurrets; ++t)
	{
		const Turret &other = m_Turret[t];
		if(other.h == h || !IsAround(other.h) || other.job == TURRET_NONE) continue;
		const int owner = GetTeamNum(other.h);
		if(owner != team && !IsTeamAllied(team, owner)) continue;
		bool known = false;
		for(int g = 0; g < m_NumGuns; ++g) if(m_Gun[g].h == other.h) known = true;
		if(!known) guns.push_back(OnGround(other.x, other.z));
	}
	for(const Vector &p : guns)
	{
		const float distance = DistanceXZ(home,p);
		if(distance < 30.0f || distance > extent + 200.0f) continue;
		for(int lane = 0; lane < 5; ++lane)
		{
			const float angle = (lane-2)*0.62831853f;
			const float dx = direction.x*cosf(angle)-direction.z*sinf(angle);
			const float dz = direction.z*cosf(angle)+direction.x*sinf(angle);
			if(((p.x-home.x)*dx+(p.z-home.z)*dz)/distance > 0.95f) covered[lane] = true;
		}
	}
	int sectors = 0; for(bool c : covered) if(c) ++sectors;
	// The depth must count the guns themselves, not only complete lane
	// coverage. A base with a line of towers but no filled lane kept every
	// turret at the perimeter, however deep the brain asked (T-941): each
	// turret already standing is ground held, and the next one may stand
	// further out.
	int support = sectors;
	int gunSupport = 0;
	for(const Vector &g : guns)
		if((gunSupport < 5) && (DistanceXZ(home, g) <= maximum)) ++gunSupport;
	if(gunSupport > support) support = gunSupport;
	float preferred = extent + 65.0f;
	if(preferred > maximum) preferred = maximum;
	preferred += depth * (support / 5.0f) * (maximum - preferred);
	const int fortifications = BaseFortifications(team,home);
	preferred += 0.1f*(4-DefenseDemand(fortifications))*(maximum-preferred);
	float best = -1.0e30f;
	int groundRejected=0,spacingRejected=0,routeRejected=0,viewRejected=0,localApproach=0;
	int planCandidates=0;
	Vector place(0,0,0), via(0,0,0);
	struct StationChoice { float score; Vector place, via; };
	std::vector<StationChoice> ranked;
	const Vector *buildingAnchor = (DistanceXZ(from, home) < kPICKET_LEG_START) ? &home : nullptr;
	if(!buildingAnchor)
	{
		float nearObs = kPICKET_LEG_START;
		for(const Vector &o : obstacles)
		{
			const float d = DistanceXZ(from, o);
			if(d < nearObs) { nearObs = d; buildingAnchor = &o; }
		}
	}
	// Layer the front before expanding. Never fill gaps behind the base
	// merely because those points have more space or a nicer all-round view.
	// When outer rings at high Deepness hit crater walls, fall back to inner
	// rings down to 55 m instead of refusing the order completely.
	const float innerRing = std::max(55.0f, preferred - 105.0f);
	for(int pass = 0; (pass < 2) && (best == -1.0e30f); ++pass)
	for(int ring = 0; ring < (pass == 1 && innerRing == 55.0f ? 1 : 7); ++ring)
		for(int angle = 0; angle < 33; ++angle)
		{
			float radius = (pass == 0)
				? (preferred + (ring - 3) * 30.0f)
				: (innerRing - (innerRing - 55.0f) * ring / 6.0f);
			if(radius < 55.0f || radius > maximum) continue;
			++planCandidates;
			const float a = (angle-16) * 0.087266463f; // +/-80 degrees about the enemy bearing.
			const float dx = direction.x*cosf(a)-direction.z*sinf(a);
			const float dz = direction.z*cosf(a)+direction.x*sinf(a);
			const Vector p = OnGround(home.x + radius*dx, home.z + radius*dz);
			const Turret &old = m_Turret[index];
			if(old.job == TURRET_BASE_MOVING && m_Turn-old.started > kTURRET_GIVE_UP_SECONDS*m_TPS &&
				DistanceXZ(p,Vector(old.x,0,old.z)) < 80.0f) continue;
			// Cheap exact gates first (P0-A04): map bounds and enemy-base
			// clearance, then spacing, and only then the terrain samples that
			// flatness and travel need. All are AND-ed filters, so the accepted
			// candidates, their order and the chosen score are unchanged.
			if(!area.Inside(p) || NearEnemyBase(team,p,enemyClearance)) {++groundRejected;continue;}
			bool blocked = false;
			for(const Vector &o : obstacles) if(DistanceXZ(p,o) < 38.0f) { blocked=true; break; }
			float separation = 300.0f;
			for(const Vector &g : guns) { const float d=DistanceXZ(p,g); if(d < separation) separation=d; }
			if(blocked || separation < 55.0f) {++spacingRejected;continue;}
			if(!PlanFlat(p.x,p.z)) {++groundRejected;continue;}
			Vector route(0.0f,0.0f,0.0f);
			// A base station is a short drive to a point the ring already
			// cleared, not a map-wide Secure Pools approach: the long flank
			// search rejected most of the ring and left turrets sitting at
			// home. Keep the station itself clear of fire and enemy bases,
			// then let the local approach below prove the drive. Only fixed
			// guns and producers disqualify a base station: raiders at the
			// base are what the turret is sent to fight, and judging them
			// refused every station exactly while the base was attacked.
			if(!SecureRoute(team,from,p,0,route,baseSafeMode))
			{
				if(!SecurePoolSafe(team,p,p,0,baseSafeMode,false,true)) {++routeRejected;continue;}
				++localApproach;
			}
			const bool hasVia = route.x != 0 || route.z != 0;
			const Vector legFrom = BuildingExitStart(from, hasVia ? route : p, buildingAnchor);
			bool reachable = hasVia ? area.Inside(route) && DistanceXZ(home,route) <= maximum+80.0f &&
				DefenseTravelGround(legFrom,route) && DefenseTravelGround(route,p) : DefenseTravelGround(legFrom,p);
			// Search a local approach around canyon walls. A long map-wide
			// Secure Pools detour is inappropriate for a base-defense station.
			if(!reachable)
			{
				float shortest = 1.0e30f;
				const float offsets[] = { 60.0f, 120.0f, 200.0f, 300.0f };
				const float distance = DistanceXZ(from,p);
				if(distance > 1.0f)
					for(float offset : offsets)
						for(int side : {-1,1})
						{
							const Vector waypoint = OnGround(0.5f*(from.x+p.x)-side*offset*(p.z-from.z)/distance,
								0.5f*(from.z+p.z)+side*offset*(p.x-from.x)/distance);
							const float length = DistanceXZ(from,waypoint)+DistanceXZ(waypoint,p);
							const Vector wpFrom = BuildingExitStart(from, waypoint, buildingAnchor);
							if(length >= shortest || !area.Inside(waypoint) || DistanceXZ(home,waypoint)>maximum+80.0f ||
								fabsf(waypoint.x)+fabsf(waypoint.z)<1.0f || !PlanFlat(waypoint.x,waypoint.z) ||
								!DefenseTravelGround(wpFrom,waypoint) || !DefenseTravelGround(waypoint,p) ||
								!SecurePoolSafe(team,from,waypoint,0,baseSafeMode,false,true) ||
								!SecurePoolSafe(team,waypoint,p,0,baseSafeMode,false,true)) continue;
							reachable = true; shortest = length; route = waypoint;
						}
			}
			if(!reachable) {++routeRejected;continue;}
			int views = 0;
			for(int ray = 0; ray < 5; ++ray)
			{
				const float r = (ray-2)*0.34906585f;
				const Vector end = OnGround(p.x+130.0f*(direction.x*cosf(r)-direction.z*sinf(r)),
					p.z+130.0f*(direction.z*cosf(r)+direction.x*sinf(r)));
				if(!area.Inside(end)) continue;
				bool clear = TerrainView(p,end);
				for(const Vector &o : obstacles)
				{
					const float fraction = ((o.x-p.x)*(end.x-p.x)+(o.z-p.z)*(end.z-p.z))/(130.0f*130.0f);
					if(fraction <= 0 || fraction >= 1) continue;
					if(DistanceXZ(o,Vector(p.x+fraction*(end.x-p.x),0,p.z+fraction*(end.z-p.z))) < 30.0f)
						{ clear=false; break; }
				}
				if(clear) ++views;
			}
			if(views < 2) {++viewRejected;continue;}
			const float front = dx*direction.x+dz*direction.z;
			// Cap the spacing reward: an empty distant flank must not beat
			// an uncovered central approach simply for being far from all guns.
			const float spacing = separation < 140.0f ? separation : 140.0f;
			int coveredGuns=0;
			for(const Vector &gun : fixedGuns) if(DistanceXZ(gun,p)<kPOST_THREAT && TerrainView(gun,p)) ++coveredGuns;
			if(coveredGuns >= 4) continue;
			const float score = spacing + front*100.0f + views*15.0f - coveredGuns*35.0f -
				fabsf(radius-preferred)*1.5f - DistanceXZ(from,p)*0.1f;
			if(score > best) { best=score; place=p; via=route; }
			ranked.push_back({score, p, route});
		}
	// T-1096 (T-1092): the engine drives its own route to the station, not
	// the straight line judged above. A post it reaches only by a detour, out
	// past the base's half of the field or by an enemy base, is no base
	// station: the turrets crossed the map to it. Take the best post the engine
	// reaches directly; where the engine gives no route the scored order stands.
	int detours = 0;
	if(best != -1.0e30f)
	{
		auto detour = [&](const Vector &to, const Vector &way) -> bool
		{
			const bool hasWay = (way.x != 0) || (way.z != 0);
			std::vector<Vector> route;
			float length = 0.0f, farthest = 0.0f;
			Vector start = from;
			for(int part = 0; part < (hasWay ? 2 : 1); ++part)
			{
				const Vector end = (hasWay && (part == 0)) ? way : to;
				if(DefenseEngineRoute(start, end, route) <= 0) return false;
				float out = 0.0f;
				length += RouteLength(route, start, end, home, out);
				if(out > farthest) farthest = out;
				for(const Vector &r : route) if(NearEnemyBase(team, r, enemyClearance)) return true;
				start = end;
			}
			const float straight = hasWay ? (DistanceXZ(from, way) + DistanceXZ(way, to)) : DistanceXZ(from, to);
			const float reach = std::max(maximum + 150.0f, DistanceXZ(home, from) + 60.0f);
			return (length > 1.5f*straight + 120.0f) || (farthest > reach);
		};
		std::stable_sort(ranked.begin(), ranked.end(),
			[](const StationChoice &a, const StationChoice &b) { return a.score > b.score; });
		bool direct = false;
		for(size_t s = 0; (s < ranked.size()) && (s < 12); ++s)
		{
			if(detour(ranked[s].place, ranked[s].via)) { ++detours; continue; }
			place = ranked[s].place; via = ranked[s].via; direct = true;
			break;
		}
		if(!direct)
		{
			decision.Candidates(static_cast<unsigned>(planCandidates));
			decision.Accepted(0);
			VrvLog("Defend base: turret %d depth %d%% rejected; the engine reaches its %d best post(s) only by a detour",
				h, Deepness, detours);
			return false;
		}
	}
	decision.Candidates(static_cast<unsigned>(planCandidates));
	decision.Rejected(static_cast<unsigned>(groundRejected), static_cast<unsigned>(spacingRejected),
		static_cast<unsigned>(routeRejected), static_cast<unsigned>(viewRejected));
	if(best == -1.0e30f)
	{
		decision.Accepted(0);
		VrvLog("Defend base: turret %d depth %d%% rejected; ground/bounds/enemy %d, obstacles/spacing %d, route %d, view %d; radius %.0f/%.0f",
			h,Deepness,groundRejected,spacingRejected,routeRejected,viewRejected,preferred,maximum);
		return false; // Preserve the prior order when no safe position exists.
	}
	if((MinRelocateDistance > 0.0f) && (DistanceXZ(from, place) <= MinRelocateDistance))
		return false; // Already stationed close to the best post; keep current deployment intact.
	decision.Accepted(1);
	Turret &T = m_Turret[index];
	T.job=TURRET_BASE_MOVING; T.pool=base; T.slot=Deepness;
	T.x=place.x; T.z=place.z; T.viaX=via.x; T.viaZ=via.z;
	T.started=m_Turn; T.deployOrdered=0; T.fight=0; T.fightStarted=0;
	T.shotSeen=GetLastEnemyShot(h); T.orderCmd=CMD_GO;
	T.repairSpot=0;
	// Hurt below the global repair threshold with no Pocket Service Pod charges
	// left: drive to a pod/bay first, then back to the reserved post. Turrets
	// carrying Pocket charges keep their post and heal via Pocket Service Pod.
	const float health = GetHealth(h);
	const float repairRatio=(m_RepairRatio > 0.0f) ? vrv::orders::TeamPercent(team,1,m_RepairRatio) : 0.0f;
	if((repairRatio > 0.0f) && (health < repairRatio) && !vrv::pocket::HasCharges(h))
	{
		bool depot = false;
		const Handle spot = RepairSpot(team, from, kREPAIR_POD_RANGE, depot, true, false);
		if(spot != 0)
		{
			T.repairSpot=spot; T.repairDepot=depot ? 1 : 0; T.repairStarted=m_Turn; T.orderCmd=CMD_GET_REPAIR;
			SendForRepair(h, spot, depot);
			VrvLog("Defend base: turret %d at %.0f %% goes for repair first (%s), then to (%.0f, %.0f)",
				h,100.0f*health,depot ? "service bay" : "service pod",place.x,place.z);
			return true;
		}
	}
	Goto(h, (via.x!=0 || via.z!=0) ? via : place, kPLAYER_PRIORITY);
	VrvLog("Defend base: turret %d, depth %d%% -> (%.0f, %.0f), enemy base %d (%.0f, %.0f), covered front %d/5",
		h,Deepness,place.x,place.z,enemyBase,enemy.x,enemy.z,sectors);
	if(localApproach > 0)
		VrvLog("Defend base: turret %d stands on a local approach (%d candidate(s) refused the whole-map route gate)",
			h,localApproach);
	if(detours > 0)
		VrvLog("Defend base: turret %d passed over %d better post(s) the engine reaches only by a detour", h, detours);
	return true;
}

bool UnitDefense::StartDefend(Handle h)
{
	if((h == 0) || !IsAround(h) || !IsHumanTeam(GetTeamNum(h)))
		return false;
	int u = 0;
	while((u < m_NumUnits) && (m_Unit[u].h != h))
		++u;
	if(u >= m_NumUnits)
	{
		char objClass[64] = "";
		GetObjInfo(h, Get_GOClass, objClass);
		u = Register(h, objClass);
		if((u < 0) || (m_Unit[u].h != h))
			return false;
	}
	if(!m_Unit[u].job || (m_Unit[u].role == ROLE_SECURE) || (m_Unit[u].role == ROLE_BASE))
	{
		Stop(h, kPLAYER_PRIORITY);
		BeginDefend(u);
	}
	else
	{
		m_Unit[u].startTurn = m_Turn; // the Hold that comes with Shift+4 again
		if(m_Unit[u].state != STATE_REPAIR)
		{
			m_Unit[u].state = STATE_PATROL;
			m_Unit[u].target = 0;
			m_Unit[u].respondPost = 0;
			m_Unit[u].respondBase = false;
			m_Unit[u].nextPatrol = 0;
			m_Unit[u].repairRetry = 0;
		}
	}
	ForgetSecure(h);
	return true;
}

bool UnitDefense::ReturningToBase(Handle h) const
{
    for(const Unit &unit:m_Unit) if(unit.h==h && unit.job && unit.role==ROLE_BASE) return true;
    return false;
}

void UnitDefense::CollectRetreatTrips(std::vector<std::pair<Handle, Handle>> &out) const
{
	for(int u = 0; u < m_NumUnits; ++u)
	{
		const Unit &U = m_Unit[u];
		if(!U.h || !U.job) continue;
		if((U.repairSpot != 0) || (U.state == STATE_REPAIR))
			out.push_back(std::make_pair(U.h, U.repairSpot));
		else if(U.role == ROLE_BASE)
			out.push_back(std::make_pair(U.h, U.post));
	}
	for(int t = 0; t < m_NumTurrets; ++t)
	{
		const Handle th = m_Turret[t].h;
		if(!th) continue;
		if(m_Turret[t].job && (m_Turret[t].repairSpot != 0))
			out.push_back(std::make_pair(th, m_Turret[t].repairSpot));
		else if((t < static_cast<int>(m_TurretRetaliation.size())) && (m_TurretRetaliation[t].reloadState == 1))
			out.push_back(std::make_pair(th, m_TurretRetaliation[t].reloadSpot));
	}
}

bool UnitDefense::StartBaseReturn(Handle h)
{
    if(!StartDefend(h)) return false;
    for(int u=0;u<m_NumUnits;++u) if(m_Unit[u].h==h) {
        BeginDefend(u);m_Unit[u].role=ROLE_BASE;
        m_Unit[u].post=BaseAnchor(GetTeamNum(h),PositionOf(h));
        return true;
    }
    return false;
}

bool UnitDefense::RestoreDefendOrder(Handle h)
{
	if((h == 0) || !IsAround(h))
		return false;
	for(int u = 0; u < m_NumUnits; ++u)
	{
		Unit &U = m_Unit[u];
		if((U.h != h) || !U.job)
			continue;
		if((U.orderCmd == CMD_ATTACK) && (U.orderWho != 0) && IsAround(U.orderWho))
			Attack(h, U.orderWho, kPLAYER_PRIORITY);
		else if((U.orderCmd == CMD_DEFEND) && (U.orderWho != 0) && IsAround(U.orderWho) &&
			IsMorphTank(h))
			// T-1037: a morph craft's native Defend is its deploy order.
			// Restore the hold instead and let the job drive it.
			Stop(h, kPLAYER_PRIORITY);
		else if((U.orderCmd == CMD_DEFEND) && (U.orderWho != 0) && IsAround(U.orderWho))
			Defend2(h, U.orderWho, kPLAYER_PRIORITY);
		else if(U.orderCmd == CMD_GO)
			Goto(h, OnGround(U.orderX, U.orderZ), kPLAYER_PRIORITY);
		else
		{
			Stop(h, kPLAYER_PRIORITY);
			U.orderCmd = CMD_NONE;
			U.nextPatrol = 0;
		}
		m_NextTick = 0;
		return true;
	}
	for(int t = 0; t < m_NumTurrets; ++t)
	{
		Turret &T = m_Turret[t];
		if((T.h != h) || (T.job == TURRET_NONE))
			continue;
		if((T.job == TURRET_ON_STATION) || (T.job == TURRET_SECURE_ON_STATION) || (T.job == TURRET_BASE_ON_STATION) ||
			(T.job == TURRET_RING_ON_STATION))
			Deploy(h);
		else
		{
			const float gx = ((T.viaX != 0.0f) || (T.viaZ != 0.0f)) ? T.viaX : T.x;
			const float gz = ((T.viaX != 0.0f) || (T.viaZ != 0.0f)) ? T.viaZ : T.z;
			Goto(h, OnGround(gx, gz), kPLAYER_PRIORITY);
			T.orderCmd = CMD_GO;
		}
		return true;
	}
	return false;
}

void UnitDefense::Cancel(Handle h)
{
	ForgetSecure(h);
	for(int u = 0; u < m_NumUnits; ++u) if(m_Unit[u].h == h) m_Unit[u].job = 0;
	for(int t = 0; t < m_NumTurrets; ++t) if(m_Turret[t].h == h) m_Turret[t].job = TURRET_NONE;
	const int team = GetTeamNum(h);
	if(team > 0 && team < MAX_TEAMS) m_Dirty[team] = true;
}

void UnitDefense::ForgetSecure(Handle h)
{
	m_SecureRequests.erase(std::remove_if(m_SecureRequests.begin(), m_SecureRequests.end(),
		[h](const SecureRequest &r) { return r.h == h; }), m_SecureRequests.end());
}

void UnitDefense::RememberSecure(Handle h, int Team, int Mode)
{
	for(SecureRequest &r : m_SecureRequests) if(r.h == h) {
		r.team = Team; r.mode = Mode; r.retryTurn = m_Turn + 10 * m_TPS; return;
	}
	if(m_SecureRequests.size() < MAX_UNITS + MAX_TURRETS)
		m_SecureRequests.push_back({h, Team, Mode, m_Turn + 10 * m_TPS});
}

void UnitDefense::RememberSecureTurrets(int Team, const std::vector<int> &Fresh, int Count,
	const std::vector<char> &Done, int Budget, int Mode)
{
	// Only the dispatched share retains Secure intent. The remaining turrets
	// were deliberately assigned Defend, not stranded by a missing objective.
	int retained = 0;
	for(int i = 0; i < Count; ++i) {
		const Handle h = m_Turret[Fresh[i]].h;
		ForgetSecure(h);
		if(Done[i]) { RememberSecure(h, Team, Mode); ++retained; }
	}
	for(int i = 0; i < Count && retained < Budget; ++i)
		if(!Done[i]) { RememberSecure(m_Turret[Fresh[i]].h, Team, Mode); ++retained; }
}

void UnitDefense::RetrySecure(int TPS)
{
	PlanStageScope stage(PSTAGE_RETRY);
	DefensePlanScope planScope;
	PlanDecision decision("RetrySecure");
	// StartSecure may update the sidecar, so iterate an owned snapshot.
	const std::vector<SecureRequest> requests = m_SecureRequests;
	decision.Candidates(static_cast<unsigned>(requests.size()));
	bool acceptedAny = false;
	bool attempted = false;
	for(const SecureRequest &r : requests) {
		if(!IsAround(r.h) || !IsAlive2(r.h) || IsPlayer(r.h) || GetTeamNum(r.h) != r.team || !HasJob(r.h)) {
			ForgetSecure(r.h); continue;
		}
		bool waiting = false;
		if(r.mode < 0) {
			for(int u = 0; u < m_NumUnits; ++u) if(m_Unit[u].h == r.h)
				waiting = m_Unit[u].role != ROLE_SECURE && m_Unit[u].state != STATE_REPAIR;
		} else {
			for(int t = 0; t < m_NumTurrets; ++t) if(m_Turret[t].h == r.h) {
				const Turret &T = m_Turret[t];
				waiting = T.job != TURRET_SECURE_MOVING && T.job != TURRET_SECURE_ON_STATION &&
					T.job != TURRET_RING_MOVING && T.job != TURRET_RING_ON_STATION && !T.repairSpot;
			}
		}
		if(!waiting || m_Turn < r.retryTurn) continue;
		for(SecureRequest &live : m_SecureRequests) if(live.h == r.h) live.retryTurn = m_Turn + 10 * TPS;
		m_RetrySecure = true;
		attempted = true;
		decision.Retried();
		const int started = (r.mode < 0)
			? StartSecureUnits(r.team, &r.h, 1, m_Deposit, m_NumDeposits)
			: StartSecureTurrets(r.team, &r.h, 1, m_Deposit, m_NumDeposits, r.mode);
		if(started > 0) acceptedAny = true;
		// T-1081 FPS: one retry costs the owner's games 25-37 ms of planning
		// (terrain queries); a refused one waits 30 s, not 10, and the next
		// due request runs on a later turn, never two in one frame.
		else for(SecureRequest &live : m_SecureRequests) if(live.h == r.h) live.retryTurn = m_Turn + 30 * TPS;
		m_RetrySecure = false;
		break;
	}
	decision.Accepted(acceptedAny ? 1u : 0u);
	if(!attempted) decision.Noop();
}

bool UnitDefense::HasJob(Handle h) const
{
	for(int u = 0; u < m_NumUnits; ++u)
		if(m_Unit[u].h == h)
			return m_Unit[u].job;
	for(int t = 0; t < m_NumTurrets; ++t)
		if(m_Turret[t].h == h)
			return m_Turret[t].job != TURRET_NONE;
	return false;
}

// Adds h when it is a craft that can defend (returns its index in m_Unit)
// or a turret (index in m_Turret); -1 otherwise or when the list is full.
int UnitDefense::Register(Handle h, const char *ObjClass)
{
	if(IsDefendClass(ObjClass))
	{
		for(int u = 0; u < m_NumUnits; ++u)
			if(m_Unit[u].h == h)
				return u;
		const int u = FreeEntry(m_Unit, m_NumUnits, MAX_UNITS);
		if(u < 0)
			return -1;
		memset(&m_Unit[u], 0, sizeof(m_Unit[u]));
		m_Unit[u].h = h;
		m_Unit[u].lastCmd = -1;
		m_Unit[u].slot = -1;
		m_Unit[u].speed = CraftSpeed(h);
		m_Unit[u].heavy = IsHeavyCraft(ObjClass, m_Unit[u].speed);
		return u;
	}
	if(IsClass(ObjClass, "CLASS_TURRETTANK"))
	{
		for(int t = 0; t < m_NumTurrets; ++t)
			if(m_Turret[t].h == h)
				return t;
		const int t = FreeEntry(m_Turret, m_NumTurrets, MAX_TURRETS);
		if(t < 0)
			return -1;
		if((size_t)t < m_TurretRetaliation.size())
			m_TurretRetaliation[t] = {};
		memset(&m_Turret[t], 0, sizeof(m_Turret[t]));
		m_Turret[t].h = h;
		return t;
	}
	return -1;
}

void UnitDefense::AddObject(Handle h, const char *ObjClass)
{
	Register(h, ObjClass);
}

bool UnitDefense::CanAcceptOrder(int Team, const std::vector<Handle> &Units, bool AllowTurrets) const
{
	if(!IsHumanTeam(Team) || Units.empty() || Units.size() > MAX_UNITS) return false;
	int liveUnits = 0, liveTurrets = 0, newUnits = 0, newTurrets = 0;
	for(int u = 0; u < m_NumUnits; ++u) if(m_Unit[u].h && IsAround(m_Unit[u].h)) ++liveUnits;
	for(int t = 0; t < m_NumTurrets; ++t) if(m_Turret[t].h && IsAround(m_Turret[t].h)) ++liveTurrets;
	std::set<Handle> unique;
	for(Handle h : Units)
	{
		if(!h || !IsAround(h) || !IsAlive2(h) || IsPlayer(h) || GetTeamNum(h) != Team || !unique.insert(h).second) return false;
		char cls[64] = ""; GetObjInfo(h, Get_GOClass, cls);
		if(IsDefendClass(cls))
		{
			bool known = false;
			for(int u = 0; u < m_NumUnits && !known; ++u) known = m_Unit[u].h == h;
			if(!known) ++newUnits;
		}
		else if(AllowTurrets && IsClass(cls, "CLASS_TURRETTANK"))
		{
			bool known = false;
			for(int t = 0; t < m_NumTurrets && !known; ++t) known = m_Turret[t].h == h;
			if(!known) ++newTurrets;
		}
		else return false;
	}
	return newUnits <= MAX_UNITS - liveUnits && newTurrets <= MAX_TURRETS - liveTurrets;
}

bool UnitDefense::PrepareOrder(int Team, const std::vector<Handle> &Units, bool AllowTurrets)
{
	if(!CanAcceptOrder(Team, Units, AllowTurrets)) return false;
	size_t combat = 0, turrets = 0;
	for(Handle h : Units)
	{
		char cls[64] = ""; GetObjInfo(h, Get_GOClass, cls);
		if(IsDefendClass(cls)) ++combat; else ++turrets;
	}
	const size_t unitCapacity = (size_t)m_NumUnits + combat;
	const size_t turretCapacity = (size_t)m_NumTurrets + turrets;
	m_Unit.reserve(unitCapacity > MAX_UNITS ? MAX_UNITS : unitCapacity);
	m_Turret.reserve(turretCapacity > MAX_TURRETS ? MAX_TURRETS : turretCapacity);
	for(Handle h : Units)
	{
		char cls[64] = ""; GetObjInfo(h, Get_GOClass, cls);
		if(Register(h, cls) < 0) return false;
	}
	return true;
}

// --------------------------------------------------------------------------
// Enemies

// A live object of Team in an engine team slot. A destroyed building can keep
// answering the slot for a turn: never take a position from it.
static Handle LiveSlot(int Team, int Slot)
{
	const Handle h = GetObjectByTeamSlot(Team, Slot);
	return ((h != 0) && IsAround(h) && IsAlive2(h) && (GetTeamNum(h) == Team)) ? h : 0;
}

// One pass over every object, at most once a turn: living craft on a team
// (pilots left out) as possible enemies, every team's scavengers and
// extractors, service/repair/ammo pods, loose scrap clusters, and craft and
// turrets this class does not know yet (the objects of a loaded game).
void UnitDefense::Scan(void)
{
	if(m_ScanTurn == m_Turn)
		return;
	m_ScanTurn = m_Turn;
	m_NumFoes = 0;
	m_NumScavEntries = 0;
	m_NumGuns = 0;
	m_NumSoft = 0;
	m_NumPods = 0;
	m_NumScrapZones = 0;
	m_NumDeposits = 0;
	static std::vector<Handle> handles;
	if(!vrv::worldindex::CopyHandles(handles, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); }))
		return;
	size_t count = handles.size();
	// The scan feeds every peer's simulation and its arrays are consumed in
	// order (posts, pods, deposits). Enumeration order is peer-local, so sort
	// by each object's synchronized class and place first: two clients that
	// list the same world differently still build the same arrays. Only live
	// objects are ranked; one that dies mid-scan has no place to compare.
	struct Key {Handle h;Vector pos;char cls[64];};
	static std::vector<Key> keys;keys.clear();keys.reserve(handles.size());
	for(Handle h:handles) if(h && IsAround(h)) {
		Key key={};key.h=h;GetObjInfo(h,Get_GOClass,key.cls);GetPosition(h,key.pos);keys.push_back(key);
	}
	// Native metadata reads are linear; comparisons touch only this snapshot.
	std::sort(keys.begin(), keys.end(), [](const Key &a, const Key &b)
	{
		const int c = strcmp(a.cls, b.cls);
		if(c != 0) return c < 0;
		if(a.pos.x != b.pos.x) return a.pos.x < b.pos.x;
		if(a.pos.z != b.pos.z) return a.pos.z < b.pos.z;
		if(a.pos.y != b.pos.y) return a.pos.y < b.pos.y;
		// Coincident craft still need the same order on each peer. The low
		// twenty bits are the shared object sequence; upper slot bits are local.
		return (a.h & 0xfffff) < (b.h & 0xfffff);
	});
	handles.clear();for(const Key &key:keys) handles.push_back(key.h);
	count = handles.size();
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		if(IsPowerup(h))
		{
			char objClass[64] = "";
			GetObjInfo(h, Get_GOClass, objClass);
			const bool svc = IsClass(objClass, "CLASS_POWERUP_SERVICE");
			const bool rep = svc || IsClass(objClass, "CLASS_POWERUP_REPAIR");
			const bool amm = svc || IsClass(objClass, "CLASS_POWERUP_RELOAD"); // not _AMMO (ScriptUtils.h)
			if((rep || amm) && (m_NumPods < MAX_PODS))
			{
				Pod &p = m_Pod[m_NumPods++];
				p.h = h;
				p.pos = PositionOf(h);
				p.repair = rep;
				p.ammo = amm;
			}
			if(rep || amm) continue;
		}
		const bool craft = IsCraftButNotPerson(h);
		if(!craft && !IsBuilding(h))
		{
			char objClass[64] = "";
			GetObjInfo(h, Get_GOClass, objClass);
			if(IsClass(objClass, "CLASS_SCRAP"))
			{
				const Vector spos = PositionOf(h);
				int z = 0;
				while((z < m_NumScrapZones) && (DistanceXZ(m_ScrapZone[z].pos, spos) > kSCRAP_CLUSTER_RADIUS))
					++z;
				if(z < m_NumScrapZones)
					++m_ScrapZone[z].pieces;
				else if(m_NumScrapZones < MAX_SCRAP_ZONES)
				{
					ScrapZone &sz = m_ScrapZone[m_NumScrapZones++];
					sz.sample = h;
					sz.pos = spos;
					sz.pieces = 1;
				}
			}
			else if(IsClass(objClass, "CLASS_DEPOSIT") && (m_NumDeposits < MAX_POSTS))
				m_Deposit[m_NumDeposits++] = h;
			continue;
		}
		if(!IsAlive2(h))
			continue;
		const int team = GetTeamNum(h);
		if(team == 0)
			continue;
		Vector pos;
		GetPosition(h, pos);
		char objClass[64] = "";
		GetObjInfo(h, Get_GOClass, objClass);
		const bool soft = IsSoftClass(objClass);
		if(craft && (m_NumFoes < MAX_FOES))
		{
			Foe &f = m_Foe[m_NumFoes++];
			f.h = h;
			f.team = team;
			f.pos = pos;
			f.soft = soft;
		}
		if((soft || IsBuilding(h)) && (m_NumSoft < MAX_SOFT))
		{
			Soft &e = m_Soft[m_NumSoft++];
			e.h = h;
			e.team = team;
			e.pos = pos;
			e.deployed = IsClass(objClass, "CLASS_EXTRACTOR") || IsDeployed(h);
			m_SoftTier[m_NumSoft - 1] = IsBuilding(h) ? 2 : 1;
		}
		const bool scav = IsClass(objClass, "CLASS_SCAVENGER") || IsClass(objClass, "CLASS_SCAVENGERH");
		const bool extractor = IsClass(objClass, "CLASS_EXTRACTOR");
		if((scav || extractor) && (m_NumScavEntries < MAX_SCAV_ENTRIES))
		{
			ScavEntry &e = m_ScavEntry[m_NumScavEntries++];
			e.h = h;
			e.team = team;
			e.pos = pos;
			e.deployed = extractor || IsDeployed(h);
		}
		else if(craft)
			Register(h, objClass);
		if((IsClass(objClass, "CLASS_TURRETTANK") || IsClass(objClass, "CLASS_TURRET")) && (m_NumGuns < MAX_GUNS))
		{
			Gun &g = m_Gun[m_NumGuns++];
			g.h = h;
			g.team = team;
			g.pos = pos;
		}
	}

	// Safety-planner snapshot for this turn. The planner's per-candidate loops
	// read the same m_Foe/m_Gun arrays; precomputing their eligibility here
	// removes a native call per candidate and threat while keeping the same
	// per-turn snapshot semantics the positions and teams already have.
	for(int i = 0; i < m_NumFoes; ++i)
	{
		unsigned char snap = 0;
		if(IsBuilding(m_Foe[i].h))
		{
			snap |= 1;
			if(IsPowered(m_Foe[i].h)) snap |= 2;
		}
		m_FoeSnap[i] = snap;
		m_FoeReach[i] = m_Foe[i].soft ? 0.0f : WeaponReach(m_Foe[i].h, m_Turn);
	}
	for(int i = 0; i < m_NumGuns; ++i)
	{
		m_GunSnap[i] = IsPowered(m_Gun[i].h) ? 3 : 1;
		m_GunReach[i] = WeaponReach(m_Gun[i].h, m_Turn);
	}
	for(int t = 1; t < MAX_TEAMS; ++t)
	{
		for(int b = 0; b < 2; ++b)
		{
			const int idx = 2 * t + b;
			const Handle base = LiveSlot(t, (b == 0) ? DLL_TEAM_SLOT_RECYCLER : DLL_TEAM_SLOT_FACTORY);
			m_BaseSnapLive[idx] = (base != 0) ? 1 : 0;
			m_BaseSnapHandle[idx] = base;
			if(base != 0)
			{
				m_BaseSnapPos[idx] = PositionOf(base);
				m_BaseSnapKeep[idx] = WeaponReach(base, m_Turn) + 40.0f;
			}
		}
	}
	for(int a = 1; a < MAX_TEAMS; ++a)
		for(int b = 1; b < MAX_TEAMS; ++b)
			m_AlliedSnap[a][b] = ((a == b) || IsTeamAllied(a, b)) ? 1 : 0;
	m_ThreatSnapTurn = m_Turn;
}

// The nearest enemy craft of Team within Range of Where; 0 if none.
Handle UnitDefense::ThreatNear(int Team, const Vector &Where, float Range) const
{
	Handle best = 0;
	float bestDist = Range * Range;
	for(int i = 0; i < m_NumFoes; ++i)
	{
		const Foe &f = m_Foe[i];
		if((f.team == Team) || IsTeamAllied(Team, f.team))
			continue;
		const float d = DistanceSquared3(f.pos, Where);
		if(d < bestDist)
		{
			bestDist = d;
			best = f.h;
		}
	}
	return best;
}

// The nearest enemy craft that can already shoot Where from outside
// kPOST_THREAT: an attacker that parks beyond the close band would otherwise
// burn a post while every guard stood by. Passing traffic outside its own
// weapon range is not an alarm.
Handle UnitDefense::PostAlarm(int Team, const Vector &Where) const
{
	Handle best = 0;
	float bestDist = 0.0f;
	for(int i = 0; i < m_NumFoes; ++i)
	{
		const Foe &f = m_Foe[i];
		if(f.soft || (f.team == Team) || IsTeamAllied(Team, f.team))
			continue;
		const float d = DistanceXZ(f.pos, Where);
		if(d > kPOST_ALARM)
			continue;
		float reach = WeaponReach(f.h, m_Turn);
		if(reach < kPOST_THREAT)
			reach = kPOST_THREAT;
		if(d > reach + 20.0f)
			continue;
		if((best == 0) || (d < bestDist))
		{
			best = f.h;
			bestDist = d;
		}
	}
	return best;
}

static bool IsEnemyOf(int Team, Handle h)
{
	if((h == 0) || !IsAround(h) || !IsAlive2(h))
		return false;
	const int t = GetTeamNum(h);
	return (t != 0) && (t != Team) && !IsTeamAllied(Team, t);
}

bool UnitDefense::EnemyNear(int Team, const Vector &Where, float Range) const
{
	const float r2 = Range * Range;
	const bool snap = (m_ThreatSnapTurn == m_Turn);
	const auto allied = [&](int team) {
		return (snap && (Team > 0) && (Team < MAX_TEAMS) && (team > 0) && (team < MAX_TEAMS))
			? (m_AlliedSnap[Team][team] != 0) : IsTeamAllied(Team, team);
	};
	for(int i = 0; i < m_NumFoes; ++i)
	{
		const Foe &f = m_Foe[i];
		if(!f.soft && (f.team != Team) && !allied(f.team) && (DistanceSquared3(f.pos, Where) < r2))
			return true;
	}
	for(int g = 0; g < m_NumGuns; ++g)
	{
		const Gun &gun = m_Gun[g];
		if((gun.team != Team) && !allied(gun.team) && (DistanceSquared3(gun.pos, Where) < r2))
			return true;
	}
	return false;
}

bool UnitDefense::PathDangerous(int Team, const Vector &From, const Vector &To, Handle IgnoreTarget) const
{
	const float dx = To.x - From.x;
	const float dz = To.z - From.z;
	const float len2 = dx * dx + dz * dz;
	const bool snap = (m_ThreatSnapTurn == m_Turn);
	const auto allied = [&](int team) {
		return (snap && (Team > 0) && (Team < MAX_TEAMS) && (team > 0) && (team < MAX_TEAMS))
			? (m_AlliedSnap[Team][team] != 0) : IsTeamAllied(Team, team);
	};
	if(len2 < 1.0f)
		return EnemyNear(Team, To, 160.0f);
	const float corridor2 = 165.0f * 165.0f;
	for(int i = 0; i < m_NumFoes; ++i)
	{
		const Foe &f = m_Foe[i];
		if(f.soft || (f.h == IgnoreTarget) || (f.team == Team) || allied(f.team))
			continue;
		float t = ((f.pos.x - From.x) * dx + (f.pos.z - From.z) * dz) / len2;
		if(t < 0.0f) t = 0.0f;
		else if(t > 1.0f) t = 1.0f;
		const float px = From.x + t * dx - f.pos.x;
		const float pz = From.z + t * dz - f.pos.z;
		if(px * px + pz * pz < corridor2)
			return true;
	}
	for(int g = 0; g < m_NumGuns; ++g)
	{
		const Gun &gun = m_Gun[g];
		if((gun.h == IgnoreTarget) || (gun.team == Team) || allied(gun.team))
			continue;
		float t = ((gun.pos.x - From.x) * dx + (gun.pos.z - From.z) * dz) / len2;
		if(t < 0.0f) t = 0.0f;
		else if(t > 1.0f) t = 1.0f;
		const float px = From.x + t * dx - gun.pos.x;
		const float pz = From.z + t * dz - gun.pos.z;
		if(px * px + pz * pz < corridor2)
			return true;
	}
	return NearEnemyBase(Team, To, 280.0f);
}

Handle UnitDefense::PriorityTarget(int Team, const Vector &Where, float Range) const
{
	Handle best = 0;
	float bestD2 = Range * Range;
	int bestTier = 3;
	const auto consider = [&](Handle h, int team, const Vector &pos, int tier) {
		if((team == Team) || IsTeamAllied(Team, team) || !IsAround(h))
			return;
		const float d2 = DistanceSquared3(pos, Where);
		if(d2 > bestD2)
			return;
		if((tier < bestTier) || ((tier == bestTier) && ((best == 0) || (d2 < bestD2))))
		{
			best = h;
			bestD2 = d2;
			bestTier = tier;
		}
	};
	for(int i = 0; i < m_NumFoes; ++i)
		consider(m_Foe[i].h, m_Foe[i].team, m_Foe[i].pos, m_Foe[i].soft ? 1 : 0);
	for(int i = 0; i < m_NumGuns; ++i)
		consider(m_Gun[i].h, m_Gun[i].team, m_Gun[i].pos, 0);
	for(int i = 0; i < m_NumSoft; ++i)
		consider(m_Soft[i].h, m_Soft[i].team, m_Soft[i].pos, (m_SoftTier[i] == 2) ? 2 : 1);
	return best;
}


Handle UnitDefense::NearestEnemy(int Team, const Vector &Where) const
{
	Handle best = 0;
	float bestD2 = 0.0f;
	for(int i = 0; i < m_NumFoes + m_NumGuns; ++i)
	{
		const bool foe = (i < m_NumFoes);
		const Handle h = foe ? m_Foe[i].h : m_Gun[i - m_NumFoes].h;
		const int team = foe ? m_Foe[i].team : m_Gun[i - m_NumFoes].team;
		const Vector &pos = foe ? m_Foe[i].pos : m_Gun[i - m_NumFoes].pos;
		if((team == Team) || IsTeamAllied(Team, team) || !IsAround(h))
			continue;
		const float d2 = DistanceSquared3(pos, Where);
		if((best == 0) || (d2 < bestD2))
		{
			best = h;
			bestD2 = d2;
		}
	}
	return best;
}

bool UnitDefense::NearEnemyBase(int Team, const Vector &Where, float Range) const
{
	PlanStageScope stage(PSTAGE_NEAR_BASE);
	if(m_ThreatSnapTurn == m_Turn)
	{
		for(int t = 1; t < MAX_TEAMS; ++t)
		{
			if((t == Team) || ((Team > 0) && (Team < MAX_TEAMS) && (m_AlliedSnap[Team][t] != 0)))
				continue;
			for(int b = 0; b < 2; ++b)
			{
				const int idx = 2 * t + b;
				if(!m_BaseSnapLive[idx]) continue;
				if(DistanceXZ(m_BaseSnapPos[idx], Where) >= Range) continue;
				const Handle h = m_BaseSnapHandle[idx];
				if((h != 0) && IsAround(h) && IsAlive2(h) && (GetTeamNum(h) == t))
					return true;
			}
		}
		return false;
	}
	for(int t = 1; t < MAX_TEAMS; ++t)
	{
		if((t == Team) || IsTeamAllied(Team, t))
			continue;
		static const int slots[] = { DLL_TEAM_SLOT_RECYCLER, DLL_TEAM_SLOT_FACTORY };
		for(int b = 0; b < 2; ++b)
		{
			const Handle h = GetObjectByTeamSlot(t, slots[b]);
			if((h != 0) && IsAround(h) && IsAlive2(h) && GetTeamNum(h) == t && (DistanceXZ(PositionOf(h), Where) < Range))
				return true;
		}
	}
	return false;
}

// T-1036 (SRC-907): an enemy extractor right in front of a pool is a target,
// not scenery. The scan keeps economy objects out of the craft foe list, so
// ThreatsNear never named one and the units stood by it. Nearest wins; equal
// distances are settled by the object's own synchronized place, never by
// enumeration order, so both peers of a network game pick the same target.
Handle UnitDefense::SoftEnemyNear(int Team, const Vector &Where, float Range) const
{
	Handle best = 0;
	float bestD2 = Range * Range;
	Vector bestPos(0, 0, 0);
	for(int i = 0; i < m_NumScavEntries; ++i)
	{
		const ScavEntry &e = m_ScavEntry[i];
		if((e.h == 0) || !e.deployed || !IsAround(e.h) || !IsAlive2(e.h) || !IsEnemyOf(Team, e.h))
			continue;
		const float d = DistanceSquared3(e.pos, Where);
		if(d > bestD2)
			continue;
		if((best != 0) && (d == bestD2) &&
			!((e.pos.x < bestPos.x) || ((e.pos.x == bestPos.x) &&
				((e.pos.z < bestPos.z) || ((e.pos.z == bestPos.z) && (e.pos.y < bestPos.y))))))
			continue;
		best = e.h;
		bestD2 = d;
		bestPos = e.pos;
	}
	return best;
}

// T-1034 (SRC-905) and T-1035 (SRC-906): a turret craft the player ordered to
// Defend or Secure Pools must never stand idle because no VRV post was found.
// The engine's own Defend makes it hold its ground and fire at what comes.
bool UnitDefense::HoldTurretDefend(Handle h)
{
	char objClass[64] = "";
	if(!IsAround(h) || !IsAlive2(h) || !GetObjInfo(h, Get_GOClass, objClass) || !IsClass(objClass, "CLASS_TURRETTANK"))
		return false;
	const int t = Register(h, objClass);
	if(t < 0)
		return false;
	Turret &T = m_Turret[t];
	T.job = TURRET_NONE;
	T.fight = 0;
	T.fightStarted = 0;
	T.viaX = 0.0f;
	T.viaZ = 0.0f;
	T.deployOrdered = 0;
	SetCommand(h, CMD_DEFEND, kPLAYER_PRIORITY);
	VrvLog("Defend base: turret %d has no post to take; holds and defends where it stands", h);
	return true;
}

// A leg that starts inside a threat envelope is still allowed when it only
// moves away from that threat and ends outside it; otherwise a turret parked
// near an enemy could never leave its own spot.
static bool SecureEscapeLeg(const Vector &Threat, const Vector &From, const Vector &To, float Limit)
{
	if((DistanceXZ(Threat, From) >= Limit) || (DistanceXZ(Threat, To) < Limit)) return false;
	const float dx = To.x - From.x, dz = To.z - From.z;
	return ((Threat.x - From.x) * dx + (Threat.z - From.z) * dz) <= 0.0f;
}

// Safety is an eligibility rule, never a score that can be outweighed by
// an attractive enemy pool. Keep the approach outside both enemy producers.
// FixedOnly judges only what stays where it is (guns, towers, producers):
// enemy craft come and go, and a turret that already holds or approaches an
// accepted place answers them instead of giving the place up.
bool UnitDefense::SecurePoolSafe(int Team, const Vector &From, const Vector &To, Handle Pool, int Mode, bool Combat, bool FixedOnly) const
{
	PlanStageScope stage(PSTAGE_SAFE);
	// Combat craft also need an approach outside fixed guns and enemy bases.
	// Their aggressive field fights do not authorize a route through a base.
	if(!DefenseArea().Inside(To)) return false;
	const bool aggressive = (Mode >= 0 ? Mode : GetSecureMode(Team)) == SECURE_AGGRESSIVE;
	const bool snap = (m_ThreatSnapTurn == m_Turn);
	const auto allied = [&](int team) {
		return (snap && (Team > 0) && (Team < MAX_TEAMS) && (team > 0) && (team < MAX_TEAMS))
			? (m_AlliedSnap[Team][team] != 0) : IsTeamAllied(Team, team);
	};
	if(!aggressive && !FixedOnly && !Combat)
	{
		if(EnemyNear(Team, To, kSOFT_GUARD_RADIUS) || PathDangerous(Team, From, To, Pool)) return false;
	}
	{
		for(int i = 0; i < m_NumFoes + m_NumGuns; ++i)
		{
			++Plan().threatChecks;
			const bool craft = i < m_NumFoes;
			// Aggressive takes field fights. Passing craft must not veto a
			// blockade before it starts; deployed guns still count below.
			if(craft && (FixedOnly || aggressive || Combat)) continue;
			const Handle h = craft ? m_Foe[i].h : m_Gun[i - m_NumFoes].h;
			const int team = craft ? m_Foe[i].team : m_Gun[i - m_NumFoes].team;
			if((craft && m_Foe[i].soft) || (h == Pool) || (team == Team) || allied(team)) continue;
			if(!snap && (!IsAround(h) || !IsAlive2(h))) continue;
			if(snap)
			{
				// Scan() already read the building and power flags for this
				// turn. Liveness is checked only if this threat would veto the
				// leg below: a dead or deleted threat never did.
				const unsigned char entry = craft ? m_FoeSnap[i] : m_GunSnap[i - m_NumFoes];
				if((entry & 1) && !(entry & 2)) continue;
			}
			else if(IsBuilding(h) && !IsPowered(h)) continue;
			const Vector &pos = craft ? m_Foe[i].pos : m_Gun[i - m_NumFoes].pos;
			float reach = snap
				? (craft ? m_FoeReach[i] : m_GunReach[i - m_NumFoes])
				: WeaponReach(h, m_Turn);
			if((reach <= 0.0f) && !aggressive && !FixedOnly) continue;
			if(reach <= 0.0f) reach = craft ? 220.0f : 260.0f;
			if(SecureEscapeLeg(pos, From, To, reach + 40.0f)) continue;
			if(SegmentDistance(pos, From, To) >= reach + 40.0f) continue;
			if(snap && (!IsAround(h) || !IsAlive2(h))) continue;
			return false;
		}
	}
	const float dx = To.x - From.x, dz = To.z - From.z;
	const float length2 = dx * dx + dz * dz;
	for(int team = 1; team < MAX_TEAMS; ++team)
	{
		if((team == Team) || allied(team))
			continue;
		static const int slots[] = { DLL_TEAM_SLOT_RECYCLER, DLL_TEAM_SLOT_FACTORY };
		for(int b = 0; b < 2; ++b)
		{
			Handle base = 0;
			Vector pos(0, 0, 0);
			float armedReach = 0.0f;
			if(snap)
			{
				const int idx = 2 * team + b;
				if(!m_BaseSnapLive[idx]) continue;
				base = m_BaseSnapHandle[idx];
				pos = m_BaseSnapPos[idx];
				armedReach = m_BaseSnapKeep[idx];
			}
			else
			{
				base = LiveSlot(team, slots[b]);
				if(base == 0) continue;
				pos = PositionOf(base);
				armedReach = WeaponReach(base, m_Turn) + 40.0f;
			}
			++Plan().threatChecks;
			float t = (length2 > 1.0f) ? ((pos.x - From.x) * dx + (pos.z - From.z) * dz) / length2 : 0.0f;
			if(t < 0.0f) t = 0.0f;
			if(t > 1.0f) t = 1.0f;
			float keepOut = aggressive ? 140.0f : 400.0f;
			if(armedReach > keepOut) keepOut = armedReach;
			if(SecureEscapeLeg(pos, From, To, keepOut)) continue;
			if(DistanceXZ(pos, Vector(From.x + t * dx, 0.0f, From.z + t * dz)) >= keepOut)
				continue;
			// Deferred liveness: a dead or reflagged base never vetoed.
			if(snap && ((base == 0) || !IsAround(base) || !IsAlive2(base) || (GetTeamNum(base) != team)))
				continue;
			return false;
		}
	}
	return true;
}

bool UnitDefense::SecureStation(int Team, Handle Turret, Handle Pool, const Vector &Wanted, Vector &Place, Vector &Via, int Mode) const
{
	PlanStageScope stage(PSTAGE_STATION);
	const Vector from = PositionOf(Turret);
	if((Mode >= 0 ? Mode : GetSecureMode(Team)) != SECURE_AGGRESSIVE)
		return DefenseGround(from, Wanted, Place) && SecureRoute(Team, from, Place, Pool, Via, Mode);
	const Vector center = PositionOf(Pool);
	Handle clearing = 0;
	for(int i = 0; i < m_NumScavEntries; ++i)
		if(m_ScavEntry[i].deployed && IsEnemyOf(Team, m_ScavEntry[i].h) &&
			(DistanceXZ(m_ScavEntry[i].pos, center) < kCLEAR_EXTRACTOR_RANGE)) clearing = m_ScavEntry[i].h;
	Handle observe = 0;
	float nearest = 1.0e30f;
	for(int team = 1; team < MAX_TEAMS; ++team)
	{
		if((team == Team) || IsTeamAllied(Team, team)) continue;
		const Handle base = LiveSlot(team, DLL_TEAM_SLOT_RECYCLER);
		if((base != 0) && (DistanceXZ(center, PositionOf(base)) < nearest))
		{ observe = base; nearest = DistanceXZ(center, PositionOf(base)); }
	}
	for(int g = 0; g < m_NumGuns; ++g)
		if((m_Gun[g].team != Team) && !IsTeamAllied(Team, m_Gun[g].team) &&
			(DistanceXZ(center, m_Gun[g].pos) < nearest))
		{ observe = m_Gun[g].h; nearest = DistanceXZ(center, m_Gun[g].pos); }
	// Only an enemy near the pool is watched from its reach edge: one far
	// away is seldom in view over the hills, and every place failed for it
	// (Aggressive sent no turret anywhere, seen in play).
	if(nearest > kOBSERVE_RANGE)
		observe = 0;
	float best = 1.0e30f;
	const float rings[] = { 38.0f, 70.0f, 110.0f, 160.0f };
	// T-655, clearing: first a place that hits the extractor with nobody in the
	// line, then one that hits it once the line is free, and only then what is
	// left (hills on every side), which the turret leaves when it can.
	const float clearReach = (clearing != 0) ? WeaponReach(Turret, m_Turn) : 0.0f;
	const Vector clearAt = (clearing != 0) ? PositionOf(clearing) : center;
	for(int pass = (clearReach > 0.0f) ? 0 : 2; (pass < 3) && (best >= 1.0e30f); ++pass)
	{
		if((pass == 2) && (clearReach > 0.0f))
			VrvLog("Secure Pools: turret %d has no place within reach (%.0f m) of extractor %d", Turret, clearReach, clearing);
		for(int ring = 0; ring < 4; ++ring)
			for(int i = 0; i < 12; ++i)
			{
				if((ring == 3) && (clearing != 0)) continue;
				const float angle = i * 0.52359878f;
				Vector point, route(0.0f, 0.0f, 0.0f);
				if(!DefenseGround(from, OnGround(center.x + rings[ring] * sinf(angle), center.z + rings[ring] * cosf(angle)), point)) continue;
				if((clearing != 0) && (DistanceXZ(point, center) > kPOST_THREAT - 10.0f)) continue;
				if((pass < 2) && !CanHitFrom(point, clearAt, clearReach, kSTATION_ARRIVE)) continue;
				bool taken = false;
				for(int t = 0; t < m_NumTurrets; ++t)
					if((m_Turret[t].h != Turret) && (m_Turret[t].h != 0) && IsAround(m_Turret[t].h) && (m_Turret[t].job != TURRET_NONE))
					{
						const Vector other(m_Turret[t].x, 0.0f, m_Turret[t].z);
						if(DistanceXZ(point, other) < 22.0f) taken = true;
						// Neither in the other's line nor with the other in this one.
						if((pass == 0) && ((SegmentDistance(other, point, clearAt) < kCLEAR_LANE_WIDTH) ||
							((m_Turret[t].pool == Pool) && (SegmentDistance(point, other, clearAt) < kCLEAR_LANE_WIDTH)))) taken = true;
					}
				for(int g = 0; g < m_NumGuns; ++g)
					if((m_Gun[g].h != Turret) && ((m_Gun[g].team == Team) || IsTeamAllied(Team, m_Gun[g].team)) &&
						((DistanceXZ(point, m_Gun[g].pos) < kPLACE_TAKEN) ||
						((pass == 0) && (SegmentDistance(m_Gun[g].pos, point, clearAt) < kCLEAR_LANE_WIDTH)))) taken = true;
				if(pass == 0)
					for(int s = 0; s < m_NumSoft; ++s)
						if((m_Soft[s].h != clearing) && IsBuilding(m_Soft[s].h) &&
							(SegmentDistance(PositionOf(m_Soft[s].h), point, clearAt) < kCLEAR_BUILDING_WIDTH)) taken = true;
				if(taken || !SecureRoute(Team, from, point, Pool, route, Mode)) continue;
				float score = 0.25f * DistanceXZ(from, point) + ((clearing != 0) ? 0.5f : 0.2f) * DistanceXZ(center, point);
				if(observe != 0)
				{
					const Vector enemy = PositionOf(observe);
					const float reach = WeaponReach(observe, m_Turn);
					const float edge = (reach > 0.0f) ? reach + 55.0f : 185.0f;
					score += fabsf(DistanceXZ(point, enemy) - edge);
					if(!TerrainView(point, enemy)) continue;
				}
				if(score < best) { best = score; Place = point; Via = route; }
			}
	}
	return best < 1.0e30f;
}

// A dangerous straight line does not make the destination unsafe. Search
// both flanks, inside the map, and validate both legs before accepting one.
bool UnitDefense::SecureRoute(int Team, const Vector &From, const Vector &To, Handle Pool, Vector &Via, int Mode, bool Combat) const
{
	PlanStageScope stage(PSTAGE_ROUTE);
	Via = Vector(0.0f, 0.0f, 0.0f);
	const DefenseArea area;
	if(!area.Inside(To)) return false;
	if(!SecurePoolSafe(Team, To, To, Pool, Mode, Combat)) return false;
	const bool travel = Combat ? CraftTravelGround(From, To) : DefenseTravelGround(From, To);
	if(SecurePoolSafe(Team, From, To, Pool, Mode, Combat) && travel) return true;
	// A unit already inside a threat envelope should retreat, not circle it.
	if(!SecurePoolSafe(Team, From, From, Pool, Mode, Combat)) return false;
	const float distance = DistanceXZ(From, To);
	if(distance < 1.0f) return false;
	const float px = -(To.z - From.z) / distance, pz = (To.x - From.x) / distance;
	const float offsets[] = { 220.0f, 360.0f, 520.0f, 720.0f, 950.0f };
	float bestLength = 1.0e30f;
	for(int ring = 0; ring < (int)(sizeof(offsets)/sizeof(offsets[0])); ++ring)
		// A post behind the enemy needs a waypoint beyond its far side;
		// waypoints only between start and goal cut through the base's guns.
		for(int step = 1; step <= 6; ++step)
			for(int side = -1; side <= 1; side += 2)
			{
				const float fraction = 0.25f * step;
				// Audit XI P0-07(B): the exact XZ length is independent of the
				// ground height, so reject an over-long flank before the native
				// terrain, flatness, area and travel queries. Candidate order and
				// the best-length schedule are unchanged.
				const float wx = From.x + fraction * (To.x - From.x) + side * offsets[ring] * px;
				const float wz = From.z + fraction * (To.z - From.z) + side * offsets[ring] * pz;
				const float length = DistanceXZ(From, Vector(wx, From.y, wz)) + DistanceXZ(Vector(wx, To.y, wz), To);
				if((length >= bestLength) || (length > distance + 1200.0f)) continue;
				const Vector point = OnGround(wx, wz);
				if((fabsf(point.x) + fabsf(point.z)) < 1.0f) continue; // Zero is the saved direct-route sentinel.
				if(!PlanFlat(point.x, point.z)) continue;
				if(!area.Inside(point) || (Combat ? (!CraftTravelGround(From,point) || !CraftTravelGround(point,To)) :
					(!DefenseTravelGround(From,point) || !DefenseTravelGround(point,To)))) continue;
				if(!SecurePoolSafe(Team, From, point, Pool, Mode, Combat) || !SecurePoolSafe(Team, point, To, Pool, Mode, Combat)) continue;
				Via = point;
				bestLength = length;
				if((Mode>=0?Mode:GetSecureMode(Team))==SECURE_AGGRESSIVE) return true;
			}
	return bestLength < 1.0e30f;
}

void UnitDefense::ResumeDefend(int u)
{
	if(m_RetrySecure && m_Unit[u].job && m_Unit[u].role != ROLE_SECURE) return;
	const Handle h = m_Unit[u].h;
	VrvLog("Secure Pools: unit %d unsafe objective or approach, returning to Defend", h);
	Stop(h, kPLAYER_PRIORITY);
	BeginDefend(u); // Clears target, edge waypoint and all Secure scheduling.
	Handle base = BaseAnchor(GetTeamNum(h), PositionOf(h));
	Vector goal;
	if((base != 0) && CraftGround(PositionOf(h), DefenseHomeApproach(h, base), goal))
		GiveGoto(u, goal);
}

// A turret Secure Pools does not send to a pool (none safe, or beyond the
// share) takes Defend: a perimeter post of its base at the next Defend
// Deepness (the owner's call; Defend Pools before put half of a group in a
// row by the pool next to the base). A computer's takes a Defend post of
// its base too, half way out and nearer where that has no ground (the
// owner saw a computer's turrets standing out by the pools); one without a
// base does Defend Pools.
void UnitDefense::ResumeTurretDefend(int t)
{
	Turret &T = m_Turret[t];
	if(m_RetrySecure && T.job != TURRET_NONE && T.job != TURRET_SECURE_MOVING &&
		T.job != TURRET_SECURE_ON_STATION && T.job != TURRET_RING_MOVING && T.job != TURRET_RING_ON_STATION) return;
	const int team = GetTeamNum(T.h);
	T.job = TURRET_NONE;
	T.fight = 0;
	T.viaX = T.viaZ = 0.0f;
	if(IsHumanTeam(team) && PlaceBaseTurret(T.h, vrv::orders::TeamValue(team,17,m_DefendDepth), false))
	{
		VrvLog("Secure Pools: turret %d gets no pool, takes Defend (depth %d %%)", T.h, m_DefendDepth);
		return;
	}
	if(!IsHumanTeam(team))
		for(int depth = 50; depth >= 20; depth -= 15)
			if(PlaceBaseTurret(T.h, depth, true))
			{
				VrvLog("Secure Pools: computer turret %d gets no pool, takes Defend (depth %d %%)", T.h, depth);
				return;
			}
	VrvLog("Secure Pools: turret %d unsafe objective or approach, returning to Defend Pools", T.h);
	SetCommand(T.h, CMD_HUNT, kPLAYER_PRIORITY);
	StartTurrets(team);
	// With no outlying friendly pool, return to the base instead of stopping
	// at the abandoned enemy objective.
	if(T.job == TURRET_NONE)
	{
		Handle base = BaseAnchor(team, PositionOf(T.h));
		Vector goal;
		if((base != 0) && DefenseGround(PositionOf(T.h), DefenseHomeApproach(T.h, base), goal))
		{
			T.pool = base;
			T.x = goal.x; T.z = goal.z;
			T.job = TURRET_MOVING;
			T.started = m_Turn;
			T.deployOrdered = 0;
			Goto(T.h, goal, kPLAYER_PRIORITY);
			T.orderCmd = CMD_GO;
		}
		else
			// T-1035 (SRC-906): no pool, no post and no base road: the engine's
			// own Defend keeps the Guardian fighting where it stands. It never
			// stands idle with nothing to do.
			HoldTurretDefend(T.h);
	}
}

Handle UnitDefense::RepairSpot(int Team, const Vector &Where, float Range, bool &Depot, bool NeedHealth, bool NeedAmmo) const
{
	Depot = false;
	const DefenseArea area;
	const float maxD2 = Range * Range;
	// Pass 0: unclaimed pods first; Pass 1: any matching pod within Range.
	for(int pass = 0; pass < 2; ++pass)
	{
		Handle best = 0;
		float bestDist = maxD2;
		Vector bestPos(0, 0, 0);
		int bestTeam = 0;
		for(int p = 0; p < m_NumPods; ++p)
		{
			const Pod &pod = m_Pod[p];
			if(!IsAround(pod.h) || !area.Inside(pod.pos) || TerrainIsWater(pod.pos.x, pod.pos.z) || !area.LegInside(Where, pod.pos))
				continue;
			const Vector repairFrom = BuildingExitStart(Where, pod.pos, nullptr);
			Vector podApproach;
			bool podReachable = CraftTravelGround(repairFrom, pod.pos) || CraftGround(repairFrom, pod.pos, podApproach);
			if(!podReachable)
			{
				const float dist = DistanceXZ(repairFrom, pod.pos);
				const float offsets[] = { 60.0f, 120.0f, 180.0f };
				if(dist > 1.0f)
					for(float offset : offsets)
						for(int side : { -1, 1 })
						{
							if(podReachable) break;
							const Vector wp = OnGround(0.5f * (repairFrom.x + pod.pos.x) - side * offset * (pod.pos.z - repairFrom.z) / dist,
								0.5f * (repairFrom.z + pod.pos.z) + side * offset * (pod.pos.x - repairFrom.x) / dist);
							if(area.Inside(wp) && CraftTravelGround(repairFrom, wp) &&
								(CraftTravelGround(wp, pod.pos) || CraftGround(wp, pod.pos, podApproach)))
								podReachable = true;
						}
			}
			if(!podReachable)
				continue;
			if(NeedHealth && NeedAmmo)
			{
				if(!pod.repair && !pod.ammo)
					continue;
			}
			else if(NeedAmmo && !NeedHealth)
			{
				if(!pod.ammo)
					continue;
			}
			else if(!pod.repair)
				continue;
			const int t = GetTeamNum(pod.h);
			if((t != 0) && (t != Team) && !IsTeamAllied(Team, t))
				continue;
			if(pass == 0)
			{
				bool claimed = false;
				for(int u = 0; (u < m_NumUnits) && !claimed; ++u)
					claimed = m_Unit[u].job && (m_Unit[u].state == STATE_REPAIR) && (m_Unit[u].repairSpot == pod.h);
				if(claimed)
					continue;
			}
			const float d = DistanceSquared3(pod.pos, Where);
			if(d > bestDist || EnemyNear(Team, pod.pos, kPOD_DANGER))
				continue;
			// Equal distances are settled by the pod's own synchronized place,
			// not by the scan order: every peer must send a hunter to the same
			// pod or the two clients' repair trips part.
			if((d < bestDist) || (t < bestTeam) ||
				((t == bestTeam) && ((pod.pos.x < bestPos.x) ||
					((pod.pos.x == bestPos.x) && (pod.pos.z < bestPos.z || (pod.pos.z == bestPos.z && pod.pos.y < bestPos.y))))))
			{
				bestDist = d;
				best = pod.h;
				bestPos = pod.pos;
				bestTeam = t;
			}
		}
		if(best != 0)
			return best;
	}
	// The team's service bay (or armory for ammo), else an ally's.
	for(int pass = 0; pass < 2; ++pass)
	{
		for(int t = 1; t < MAX_TEAMS; ++t)
		{
			if((pass == 0) ? (t != Team) : ((t == Team) || !IsTeamAllied(Team, t)))
				continue;
			const Handle bay = LiveSlot(t, DLL_TEAM_SLOT_SERVICE);
			if(bay != 0 && area.Inside(PositionOf(bay)))
			{
				Depot = true;
				return bay;
			}
			if(NeedAmmo && !NeedHealth)
			{
				const Handle armory = LiveSlot(t, DLL_TEAM_SLOT_ARMORY);
				if(armory != 0 && area.Inside(PositionOf(armory)))
				{
					Depot = true;
					return armory;
				}
			}
		}
	}
	return 0;
}

int UnitDefense::PodsNear(const Vector &Where, float Range) const
{
	int n = 0;
	for(int p = 0; p < m_NumPods; ++p)
		if(IsAround(m_Pod[p].h) && (DistanceXZ(m_Pod[p].pos, Where) < Range))
			++n;
	return n;
}

void UnitDefense::SendForRepair(Handle h, Handle Spot, bool Depot, bool ReloadOnly)
{
	if(Depot)
	{
		const Vector bayPos = PositionOf(Spot);
		if(DistanceXZ(PositionOf(h), bayPos) > kDEPOT_APPROACH)
			Goto(h, SafeGroundNear(bayPos.x, bayPos.z, 35.0f), kPLAYER_PRIORITY);
		else
		{
			char cls[64] = "";
			GetObjInfo(Spot, Get_GOClass, cls);
			const int cmd = (ReloadOnly || !_stricmp(cls, "CLASS_ARMORY")) ? CMD_GET_RELOAD : CMD_GET_REPAIR;
			SetCommand(h, cmd, kPLAYER_PRIORITY, Spot);
		}
	}
	else
		Goto(h, PositionOf(Spot), kPLAYER_PRIORITY);
}

bool UnitDefense::ScrapNear(const Vector &Where, float Range) const
{
	for(int z = 0; z < m_NumScrapZones; ++z)
	{
		const ScrapZone &sz = m_ScrapZone[z];
		if((sz.sample != 0) && IsAround(sz.sample) && (DistanceXZ(sz.pos, Where) < Range))
			return true;
	}
	return false;
}

int UnitDefense::ScavsNearScrap(int Team, const Vector &Where, float Range, Handle Exclude) const
{
	int count = 0;
	for(int i = 0; i < m_NumScavEntries; ++i)
	{
		const ScavEntry &e = m_ScavEntry[i];
		if(e.deployed || (e.team != Team) || (e.h == Exclude) || (e.h == 0) || !IsAround(e.h))
			continue;
		if(DistanceXZ(e.pos, Where) < Range)
		{
			++count;
			continue;
		}
		const int cmd = GetCurrentCommand(e.h);
		if((cmd == CMD_SCAVENGE) || (cmd == CMD_GO))
		{
			const Handle who = GetCurrentWho(e.h);
			const Vector dest = ((who != 0) && IsAround(who)) ? PositionOf(who) : GetCurrentCommandWhere(e.h);
			if(DistanceXZ(dest, Where) < Range)
				++count;
		}
	}
	return count;
}

// The best loose scrap for Scav: few scavengers on it, many pieces, and the
// closer to the scavenger or to its base, the better.
Handle UnitDefense::PickScrapZone(int Team, Handle Scav, const Vector &From, int MaxPerZone) const
{
	Handle best = 0;
	float bestScore = 1.0e30f;
	Handle base = LiveSlot(Team, DLL_TEAM_SLOT_RECYCLER);
	if(base == 0)
		base = LiveSlot(Team, DLL_TEAM_SLOT_FACTORY);
	const bool haveHome = base != 0;
	const Vector home = haveHome ? PositionOf(base) : From;
	for(int pass = 0; pass < 2; ++pass)
	{
		for(int z = 0; z < m_NumScrapZones; ++z)
		{
			const ScrapZone &sz = m_ScrapZone[z];
			if((sz.sample == 0) || !IsAround(sz.sample))
				continue;
			if(EnemyNear(Team, sz.pos, 160.0f) || NearEnemyBase(Team, sz.pos, 260.0f))
				continue;
			const int assigned = ScavsNearScrap(Team, sz.pos, kSCRAP_CLUSTER_RADIUS + 25.0f, Scav);
			if((pass == 0) && (assigned >= MaxPerZone))
				continue;
			const float fromScav = DistanceXZ(From, sz.pos), fromHome = haveHome ? DistanceXZ(home, sz.pos) : fromScav;
			const float nearer = (fromScav < fromHome) ? fromScav : fromHome, further = (fromScav < fromHome) ? fromHome : fromScav;
			const float score = (float)assigned * 350.0f + 0.75f * nearer + 0.25f * further -
				(float)((sz.pieces < 8) ? sz.pieces : 8) * 12.0f;
			if((best == 0) || (score < bestScore))
			{
				best = sz.sample;
				bestScore = score;
			}
		}
		if(best != 0)
			return best;
	}
	return 0;
}

bool UnitDefense::UnblockLineOfFire(Handle h,Handle Target,Vector &OutFlankPos) const
{
    if(!h || !Target || !IsAlive2(h) || !IsAlive2(Target) || IsPlayer(h)) return false;
    const int team=GetTeamNum(h);const Vector pos=PositionOf(h),target=PositionOf(Target);
    const float distance=DistanceXZ(pos,target),reach=WeaponReach(h,m_Turn);
    if(distance<2.f || distance>std::max(900.f,reach+50.f)) return false;
    const auto clear=[&](const Vector &from) {
        if(!TerrainView(from,target)) return false;
        const float dx=target.x-from.x,dz=target.z-from.z,len2=dx*dx+dz*dz;
        const auto blocks=[&](Handle other,bool building) {
            if(other==h || other==Target || !IsAlive2(other)) return false;
            if(!building && GetTeamNum(other)!=team && !IsTeamAllied(team,GetTeamNum(other))) return false;
            const Vector p=PositionOf(other);
            const float along=len2>1?((p.x-from.x)*dx+(p.z-from.z)*dz)/len2:0;
            if(along<=0 || along>=1) return false;
            const float radius=building?20.f:10.f;
            return SegmentDistance(p,from,target)<radius && fabsf(p.y-(from.y+along*(target.y-from.y)))<radius;
        };
        for(int f=0;f<m_NumFoes;++f) if(blocks(m_Foe[f].h,false)) return false;
        for(int b=0;b<m_NumSoft;++b) if(IsBuilding(m_Soft[b].h) && blocks(m_Soft[b].h,true)) return false;
        return true;
    };
    const Vector velocity=GetVelocity(h);
    const bool approach=IsBuilding(Target) && reach>0 && distance>reach*0.95f &&
        velocity.x*velocity.x+velocity.z*velocity.z<1.f;
    bool stalled=false;
    if(GetCurrentCommand(h)==CMD_ATTACK && GetCurrentWho(h)==Target &&
        velocity.x*velocity.x+velocity.z*velocity.z<9.f) {
        for(int u=0;u<m_NumUnits;++u) {
            const Unit &unit=m_Unit[u];
            if(unit.h==h && unit.job && unit.orderCmd==CMD_ATTACK && unit.orderWho==Target &&
                m_Turn-unit.movedTurn>4*std::max(1,m_TPS)) {
                // Keep productive stationary fire. An Attack that never
                // connects must try another position even if our coarse
                // terrain/hull proxy reports a clear lane.
                const float hit=GetLastEnemyShot(Target);
                stalled=!(GetWhoShotMe(Target)==h && hit>0 && GetTime()-hit<4.f);
                break;
            }
        }
    }
    if(!approach && !stalled && clear(pos)) return false;
    const float fx=(target.x-pos.x)/distance,fz=(target.z-pos.z)/distance;
    const int preferred=(static_cast<unsigned>(h)&0xfffff)&1?1:-1;
    for(int ring=1;ring<=4;++ring) for(int attempt=0;attempt<2;++attempt) {
        const float side=static_cast<float>(attempt?-preferred:preferred);
        Vector wanted;
        if(approach) {
            const float angle=atan2f(pos.z-target.z,pos.x-target.x)+side*ring*0.20f;
            wanted=OnGround(target.x+reach*0.85f*cosf(angle),target.z+reach*0.85f*sinf(angle));
        } else wanted=OnGround(pos.x-fz*side*ring*24.f-fx*6.f,pos.z+fx*side*ring*24.f-fz*6.f);
        Vector goal;
        if(!CraftGround(pos,wanted,goal) || !clear(goal)) continue;
        bool free=true;
        for(int f=0;f<m_NumFoes && free;++f) if(m_Foe[f].h!=h && IsAlive2(m_Foe[f].h) &&
            DistanceXZ(goal,PositionOf(m_Foe[f].h))<14.f) free=false;
        for(int b=0;b<m_NumSoft && free;++b) if(m_Soft[b].h!=Target && IsBuilding(m_Soft[b].h) &&
            DistanceXZ(goal,PositionOf(m_Soft[b].h))<32.f) free=false;
        if(free && SecurePoolSafe(team,pos,goal,Target,-1,true,true)) {OutFlankPos=goal;return true;}
    }
    return false;
}

// --------------------------------------------------------------------------
// Defend

int UnitDefense::PostIndex(const TeamView &V, Handle h) const
{
	for(int p = 0; p < V.numPosts; ++p)
		if(V.posts[p].h == h)
			return p;
	return -1;
}

int UnitDefense::RoamerIndex(const TeamView &V, Handle h) const
{
	for(int r = 0; r < V.numRoamers; ++r)
		if(V.roamers[r] == h)
			return r;
	return -1;
}

// The team's deployed scavengers and extractors, one per spot.
int UnitDefense::CollectPosts(int Team, Post *Posts, int Max, bool IncludeAllies) const
{
	int n = 0;
	for(int i = 0; (i < m_NumScavEntries) && (n < Max); ++i)
	{
		const ScavEntry &e = m_ScavEntry[i];
		if(((e.team != Team) && (!IncludeAllies || !IsTeamAllied(Team, e.team))) || !e.deployed ||
			(e.h == 0) || !IsAround(e.h))
			continue;
		bool same = false;
		for(int p = 0; (p < n) && !same; ++p)
			same = DistanceXZ(Posts[p].pos, e.pos) < kSAME_POST;
		if(same)
			continue;
		Post &post = Posts[n++];
		post.h = e.h;
		post.pos = e.pos;
		post.threat = 0;
		post.guards = 0;
		post.shotSeen = 0.0f;
		post.atBase = false;
		post.fixedDefenses = 0;
	}
	return n;
}

// The team's base, its posts (extractors, deployed scavengers) with the ones
// at the base marked, its roaming scavengers away from the base, and what
// threatens each of them.
void UnitDefense::BuildView(int Team, TeamView &V)
{
	// The team slot can still be empty in the tick the base registers; the
	// nearest Defend unit is the reference point for the object scan.
	Vector anchorNear(0.0f, 0.0f, 0.0f);
	for(int u = 0; u < m_NumUnits; ++u)
		if((m_Unit[u].h != 0) && m_Unit[u].job && (GetTeamNum(m_Unit[u].h) == Team))
		{
			anchorNear = PositionOf(m_Unit[u].h);
			break;
		}
	const Handle base = BaseAnchor(Team, anchorNear);
	V.recycler = 0;
	if(base != 0)
	{
		char baseClass[64] = "";
		GetObjInfo(base, Get_GOClass, baseClass);
		if(IsClass(baseClass, "CLASS_RECYCLER") || IsClass(baseClass, "CLASS_RECYCLERVEHICLE"))
			V.recycler = base;
	}
	V.hasBase = (base != 0) && IsAround(base) && IsAlive2(base);
	V.basePos = V.hasBase ? PositionOf(base) : Vector(0.0f, 0.0f, 0.0f);
	V.enemyDir = V.hasBase ? EnemySide(Team, V.basePos) : Vector(0.0f, 0.0f, 1.0f);
	const Handle enemyBase = V.hasBase ? EnemyBase(Team, V.basePos) : 0;
	V.enemyDistance = (enemyBase != 0) ? DistanceXZ(PositionOf(enemyBase), V.basePos) : 0.0f;
	V.fixedDefenses = V.hasBase ? BaseFortifications(Team,V.basePos) : 0;
	V.numPosts = CollectPosts(Team, V.posts, MAX_POSTS);
	V.numFarPosts = 0;
	for(int p = 0; p < V.numPosts; ++p)
	{
		V.posts[p].atBase = V.hasBase && (DistanceXZ(V.posts[p].pos, V.basePos) < kBASE_RADIUS);
		V.posts[p].fixedDefenses = BaseFortifications(Team,V.posts[p].pos,kPOST_THREAT);
		if(!V.posts[p].atBase)
			++V.numFarPosts;
	}
	V.numRoamers = 0;
	for(int i = 0; (i < m_NumScavEntries) && (V.numRoamers < MAX_ROAMERS); ++i)
	{
		const ScavEntry &e = m_ScavEntry[i];
		if((e.team != Team) || e.deployed)
			continue;
		if(V.hasBase && (DistanceXZ(e.pos, V.basePos) < kESCORT_FREE_RADIUS))
			continue;
		V.roamers[V.numRoamers] = e.h;
		V.roamerPos[V.numRoamers] = e.pos;
		V.roamerThreat[V.numRoamers] = 0;
		++V.numRoamers;
	}

	// Threats: an enemy close by, an enemy parked inside its own weapon range
	// of the post, or whoever hit it since the last tick.
	for(int p = 0; p < V.numPosts; ++p)
	{
		Post &post = V.posts[p];
		post.threat = ThreatNear(Team, post.pos, kPOST_THREAT);
		if(post.threat == 0)
			post.threat = PostAlarm(Team, post.pos);
		const float shot = GetLastEnemyShot(post.h);
		int k = 0;
		while((k < m_NumShotPosts) && (m_ShotPost[k] != post.h))
			++k;
		if(k == m_NumShotPosts)
		{
			// A new entry, or reuse one whose object is gone.
			k = 0;
			while((k < m_NumShotPosts) && (m_ShotPost[k] != 0) && IsAround(m_ShotPost[k]))
				++k;
			if(k >= MAX_POSTS)
				continue;
			if(k == m_NumShotPosts)
				++m_NumShotPosts;
			m_ShotPost[k] = post.h;
			m_ShotTime[k] = shot;
			continue;
		}
		const bool hit = shot > m_ShotTime[k];
		m_ShotTime[k] = shot;
		if(hit && (post.threat == 0))
		{
			const Handle shooter = GetWhoShotMe(post.h);
			char scls[64] = "";
			const bool shooterIsPilot = (shooter != 0) && GetObjInfo(shooter, Get_GOClass, scls) && (strcmp(scls, "CLASS_PERSON") == 0);
			if(!shooterIsPilot && IsEnemyOf(Team, shooter) && (DistanceXZ(PositionOf(shooter), post.pos) < AnswerReach(shooter, m_Turn)))
				post.threat = shooter;
		}
	}
	for(int r = 0; r < V.numRoamers; ++r)
		V.roamerThreat[r] = ThreatNear(Team, V.roamerPos[r], kROAMER_THREAT);

	// Enemies at the base (near the recycler or factory, or near a post at
	// the base), nearest first.
	V.numBaseFoes = 0;
	if(!V.hasBase)
		return;
	const Handle factory = LiveSlot(Team, DLL_TEAM_SLOT_FACTORY);
	const Vector factoryPos = (factory != 0) ? PositionOf(factory) : V.basePos;
	const Vector enemyBasePos = (enemyBase != 0) ? PositionOf(enemyBase) : Vector(0.0f, 0.0f, 0.0f);
	float dist[MAX_BASE_FOES];
	for(int i = 0; i < m_NumFoes; ++i)
	{
		const Foe &f = m_Foe[i];
		if((f.team == Team) || IsTeamAllied(Team, f.team))
			continue;
		const float d = DistanceXZ(f.pos, V.basePos);
		const float dFactory = DistanceXZ(f.pos, factoryPos);
		const float dHome = (d < dFactory) ? d : dFactory;
		if(f.soft && (dHome > kPOST_THREAT))
			continue;
		if((enemyBase != 0) && (dHome > kPOST_THREAT) && (DistanceXZ(f.pos, enemyBasePos) + 25.0f < dHome))
			continue;
		bool near = (d < kBASE_THREAT) || (dFactory < kBASE_THREAT);
		for(int p = 0; (p < V.numPosts) && !near; ++p)
			near = V.posts[p].atBase && (DistanceXZ(f.pos, V.posts[p].pos) < kPOST_ALARM);
		if(!near)
			continue;
		int k = V.numBaseFoes;
		if(k == MAX_BASE_FOES)
		{
			if(dist[k - 1] <= d)
				continue;
			--k; // the farthest one makes room
		}
		else
			++V.numBaseFoes;
		while((k > 0) && (dist[k - 1] > d))
		{
			dist[k] = dist[k - 1];
			V.baseFoes[k] = V.baseFoes[k - 1];
			--k;
		}
		dist[k] = d;
		V.baseFoes[k] = f.h;
	}
}

// A picket's place: kPICKET_DISTANCE out from the base, the slot's angle off
// the direction of the enemy. Slots from kNUM_PICKET_SLOTS on are the forward
// line (T-743): kFORWARD_STEP further out, but not past kFORWARD_ENEMY_GAP
// short of the nearest enemy base and never nearer than the base line.
Vector UnitDefense::PicketPlace(const TeamView &V, int Slot) const
{
	const bool forward = Slot >= kNUM_PICKET_SLOTS;
	const int slot = (Slot >= 0) ? (Slot % kNUM_PICKET_SLOTS) : 0;
	const DefenseArea area;
	float distance = kPICKET_DISTANCE;
	distance += 50.0f*(4-DefenseDemand(V.fixedDefenses));
	if(forward)
	{
		float farthest = distance + kFORWARD_STEP;
		if((V.enemyDistance > 0.0f) && (farthest > V.enemyDistance - kFORWARD_ENEMY_GAP))
			farthest = V.enemyDistance - kFORWARD_ENEMY_GAP;
		if(farthest > distance)
			distance = farthest;
	}
	// Try the assigned lane, neighbouring lanes, then a closer defensive
	// line. Never use an unchecked SafeGroundNear fallback on a cliff rim.
	for(int ring = 0; ring < 8; ++ring)
		for(int lane = 0; lane < kNUM_PICKET_SLOTS; ++lane)
		{
			const float a = kPICKET_ANGLES[(slot+lane)%kNUM_PICKET_SLOTS]*0.017453293f;
			const float rx = V.enemyDir.x*cosf(a)-V.enemyDir.z*sinf(a);
			const float rz = V.enemyDir.x*sinf(a)+V.enemyDir.z*cosf(a);
			const float radius = distance-ring*55.0f;
			if(radius < 70.0f) continue;
			const Vector place = OnGround(V.basePos.x+radius*rx,V.basePos.z+radius*rz);
			const Vector start = OnGround(V.basePos.x+kPICKET_LEG_START*rx,V.basePos.z+kPICKET_LEG_START*rz);
			if(!area.Inside(place) || !PlanFlat(place.x,place.z) || !DefenseTravelGround(start,place)) continue;
			const float front = (place.x-V.basePos.x)*V.enemyDir.x+(place.z-V.basePos.z)*V.enemyDir.z;
			if(front > 20.0f) return place;
		}
	return OnGround(V.basePos.x,V.basePos.z);
}

// What a unit looks after: its post, its scavenger, its picket place; else
// where it is.
Vector UnitDefense::Home(const Unit &U, const TeamView &V) const
{
	if(U.role == ROLE_PICKET)
		return PicketPlace(V, U.slot);
	if((U.post != 0) && IsAround(U.post))
		return PositionOf(U.post);
	return PositionOf(U.h);
}

// Every Defend unit of Team gets a job. Roaming scavengers (escorts, at most
// kESCORTS_PER_SCAV each), posts away from the base (guards) and the base
// (pickets) each count as one thing to look after, and each job gets units
// in proportion. Units keep their job while their job keeps its share; free
// units take the job furthest below its share, fast ones escort and heavy
// ones guard first.
// Defend units of one team in the order every peer must agree on: escort
// preference (fast first, heavy last) and, between equals, the craft's own
// synchronized class and place. Registration order follows the object scan,
// which each client runs over its own enumeration, so it may not decide who
// takes a slot.
static int CompareCraftPlace(Handle a, Handle b)
{
	if(a == b) return 0;
	char ca[64] = "", cb[64] = "";
	GetObjInfo(a, Get_GOClass, ca);
	GetObjInfo(b, Get_GOClass, cb);
	const int c = strcmp(ca, cb);
	if(c != 0) return c;
	Vector pa(0, 0, 0), pb(0, 0, 0);
	GetPosition(a, pa);
	GetPosition(b, pb);
	if(pa.x != pb.x) return (pa.x < pb.x) ? -1 : 1;
	if(pa.z != pb.z) return (pa.z < pb.z) ? -1 : 1;
	if(pa.y != pb.y) return (pa.y < pb.y) ? -1 : 1;
	// Coincident same-class craft still need one order on every peer. The low
	// twenty bits are the shared object sequence; upper slot bits are local.
	const unsigned sa = static_cast<unsigned>(a) & 0xfffffu, sb = static_cast<unsigned>(b) & 0xfffffu;
	if(sa != sb) return (sa < sb) ? -1 : 1;
	return (a < b) ? -1 : 1;
}

// Two candidate places in the order every peer must agree on. Coincident
// places are ordered by the object they stand for, when the caller names it.
static int CompareGroundPlace(const Vector &a, const Vector &b, Handle ha = 0, Handle hb = 0)
{
	if(a.x != b.x) return (a.x < b.x) ? -1 : 1;
	if(a.z != b.z) return (a.z < b.z) ? -1 : 1;
	if(a.y != b.y) return (a.y < b.y) ? -1 : 1;
	if(ha != hb)
	{
		const unsigned sa = static_cast<unsigned>(ha) & 0xfffffu, sb = static_cast<unsigned>(hb) & 0xfffffu;
		if(sa != sb) return (sa < sb) ? -1 : 1;
		return (ha < hb) ? -1 : 1;
	}
	return 0;
}

void UnitDefense::AssignRoles(int Team, TeamView &V)
{
	std::vector<int> members((size_t)m_NumUnits);
	int n = 0;
	for(int u = 0; u < m_NumUnits; ++u)
		if(m_Unit[u].job && (m_Unit[u].role != ROLE_SECURE) && (m_Unit[u].role != ROLE_BASE) && (m_Unit[u].h != 0) && (GetTeamNum(m_Unit[u].h) == Team))
			members[n++] = u;
	if(n == 0)
		return;

	// Escort preference: fast first, heavy last; between equals the craft's own
	// class and place decide, never the registration index.
	struct Score
	{
		static float Of(const Unit &U) { return U.heavy ? (U.speed - 1000.0f) : U.speed; }
	};
	for(int i = 1; i < n; ++i)
	{
		const int m = members[i];
		int j = i;
		while((j > 0) && ((Score::Of(m_Unit[members[j - 1]]) < Score::Of(m_Unit[m])) ||
			((Score::Of(m_Unit[members[j - 1]]) == Score::Of(m_Unit[m])) &&
				(CompareCraftPlace(m_Unit[members[j - 1]].h, m_Unit[m].h) > 0))))
		{
			members[j] = members[j - 1];
			--j;
		}
		members[j] = m;
	}

	// The share of each job.
	// Allocate by uncovered demand at each zone, reducing it smoothly for
	// every stationary gun. Keep escort work at full weight.
	const int numR = 4*V.numRoamers;
	int numG=0;
	for(int p=0;p<V.numPosts;++p) if(!V.posts[p].atBase)
		numG += DefenseDemand(V.posts[p].fixedDefenses,V.posts[p].threat!=0);
	const int numB = V.hasBase ? DefenseDemand(V.fixedDefenses,V.numBaseFoes>0) : 0;
	const int things = numR + numG + numB;
	int want[NUM_ROLES];
	memset(want, 0, sizeof(want));
	if(things == 0)
		want[V.hasBase ? ROLE_PICKET : ROLE_GUARD] = n; // Covered zones release units to the forward line.
	else
	{
		const int escortCap = V.numRoamers * kESCORTS_PER_SCAV;
		int escorts = (numR > 0) ? ((n * numR + things / 2) / things) : 0;
		if((numR > 0) && (escorts < 1))
			escorts = 1;
		if((n == 1) && m_Unit[members[0]].heavy && (numG + numB > 0))
			escorts = 0;
		if(escorts > escortCap)
			escorts = escortCap;
		if(escorts > n)
			escorts = n;
		int pickets = (numB > 0) ? ((n * numB + things / 2) / things) : 0;
		if((numB > 0) && (pickets < 1) && numB >= numG)
			pickets = 1;
		if(pickets > n - escorts)
			pickets = n - escorts;
		int guards = n - escorts - pickets;
		if(numG == 0)
		{
			// No far posts: the base takes the rest, else the scavengers
			// (the ones over their share patrol where they are).
			if(V.hasBase)
			{
				pickets += guards;
				guards = 0;
			}
			else
			{
				const int more = (escortCap - escorts < guards) ? (escortCap - escorts) : guards;
				escorts += more;
				guards -= more;
			}
		}
		// T-743: whenever the pickets outnumber what the base line needs, the
		// escorts already have kESCORTS_PER_SCAV per roaming scavenger (the
		// share fills first; checked for up to 40 units and 4 scavengers):
		// the spare pickets take the forward line in AssignPosts.
		want[ROLE_ESCORT] = escorts;
		want[ROLE_PICKET] = pickets;
		want[ROLE_GUARD] = guards;
	}

	// Jobs over their share lose units: escorts their slowest, guards and
	// pickets their fastest.
	int have[NUM_ROLES];
	memset(have, 0, sizeof(have));
	for(int i = 0; i < n; ++i)
	{
		Unit &U = m_Unit[members[i]];
		if((U.role != ROLE_NONE) && (want[U.role] == 0))
			U.role = ROLE_NONE;
		if(U.role != ROLE_NONE)
			++have[U.role];
	}
	for(int r = ROLE_GUARD; r < NUM_ROLES; ++r)
	{
		for(int k = 0; (k < n) && (have[r] > want[r]); ++k)
		{
			const int i = (r == ROLE_ESCORT) ? (n - 1 - k) : k;
			Unit &U = m_Unit[members[i]];
			if(U.role != r)
				continue;
			U.role = ROLE_NONE;
			--have[r];
		}
	}
	for(int i = 0; i < n; ++i)
	{
		Unit &U = m_Unit[members[i]];
		if(U.role != ROLE_NONE)
			continue;
		int role = ROLE_NONE;
		if(!U.heavy && (have[ROLE_ESCORT] < want[ROLE_ESCORT]))
			role = ROLE_ESCORT;
		else if(U.heavy && (have[ROLE_GUARD] < want[ROLE_GUARD]))
			role = ROLE_GUARD;
		else
		{
			int gap = 0;
			static const int order[] = { ROLE_GUARD, ROLE_PICKET, ROLE_ESCORT };
			for(int k = 0; k < 3; ++k)
			{
				const int r = order[k];
				if(want[r] - have[r] > gap)
				{
					gap = want[r] - have[r];
					role = r;
				}
			}
			if(role == ROLE_NONE)
				role = ROLE_GUARD;
		}
		U.role = role;
		++have[role];
		U.post = 0;
		U.slot = -1;
		U.nextPatrol = 0;
		if(U.state == STATE_STRIKE)
			U.state = STATE_PATROL;
	}

	AssignPosts(members.data(), n, V);

	// T-743: say when the split between the base line, the forward line, the
	// escorts and the guards changes (log only).
	int onBase = 0, onForward = 0, escorting = 0, guarding = 0;
	for(int i = 0; i < n; ++i)
	{
		const Unit &U = m_Unit[members[i]];
		if(U.role == ROLE_PICKET)
			++((U.slot >= kNUM_PICKET_SLOTS) ? onForward : onBase);
		else if(U.role == ROLE_ESCORT)
			++escorting;
		else if(U.role == ROLE_GUARD)
			++guarding;
	}
	const int split = 1 + onBase + 100*onForward + 10000*escorting + 1000000*guarding;
	if((Team > 0) && (Team < MAX_TEAMS) && (m_LineLog[Team] != split))
	{
		m_LineLog[Team] = split;
		const int need = V.hasBase ? BaseLineNeed(V.fixedDefenses, V.numBaseFoes > 0) : 0;
		VrvLog("Defend: team %d base line %d (needs %d; %d fixed guns, %d enemies at the base), forward line %d, escorts %d for %d scavengers, guards %d",
			Team, onBase, (need > n) ? n : need, V.fixedDefenses, V.numBaseFoes, onForward, escorting, V.numRoamers, guarding);
	}
}

// Posts for guards and scavengers for escorts: the one with the fewest
// defenders, nearest first; then evened out one move at a time. Pickets each
// get their own place on the line.
void UnitDefense::AssignPosts(int *Members, int N, const TeamView &V)
{
	int guardCount[MAX_POSTS];
	int escortCount[MAX_ROAMERS];
	bool slotUsed[2*kNUM_PICKET_SLOTS];
	memset(guardCount, 0, sizeof(guardCount));
	memset(escortCount, 0, sizeof(escortCount));
	memset(slotUsed, 0, sizeof(slotUsed));
	// T-743: the base line takes the pickets the base needs; with no enemy at
	// the base the rest stand on the forward line (slots kNUM_PICKET_SLOTS..).
	int pickets = 0;
	for(int i = 0; i < N; ++i)
		if(m_Unit[Members[i]].role == ROLE_PICKET)
			++pickets;
	int baseLine = pickets;
	if(V.hasBase)
	{
		const int need = BaseLineNeed(V.fixedDefenses, V.numBaseFoes > 0);
		if(need < baseLine)
			baseLine = need;
	}
	const int forwardLine = pickets - baseLine;
	int onBase = 0, onForward = 0;
	for(int i = 0; i < N; ++i)
	{
		Unit &U = m_Unit[Members[i]];
		if(U.role == ROLE_GUARD)
		{
			const int p = PostIndex(V, U.post);
			if((p >= 0) && !V.posts[p].atBase && DefenseDemand(V.posts[p].fixedDefenses,V.posts[p].threat!=0)>0)
				++guardCount[p];
			else
				U.post = 0;
		}
		else if(U.role == ROLE_ESCORT)
		{
			const int r = RoamerIndex(V, U.post);
			if(r >= 0)
				++escortCount[r];
			else
				U.post = 0;
		}
		else if(U.role == ROLE_PICKET)
		{
			U.post = 0;
			// A picket keeps its place while its line still has room for it.
			const bool forward = U.slot >= kNUM_PICKET_SLOTS;
			if((U.slot >= 0) && (U.slot < 2*kNUM_PICKET_SLOTS) && !slotUsed[U.slot] &&
				(forward ? (onForward < forwardLine) : (onBase < baseLine)))
			{
				slotUsed[U.slot] = true;
				++(forward ? onForward : onBase);
			}
			else
				U.slot = -1;
		}
	}
	// Pickets left without a place take the first free one of the line that
	// still needs them (the line widens from the middle out); with more
	// pickets than places, they double up.
	int extraBase = 0, extraForward = 0;
	for(int i = 0; i < N; ++i)
	{
		Unit &U = m_Unit[Members[i]];
		if((U.role != ROLE_PICKET) || (U.slot >= 0))
			continue;
		const bool forward = onBase >= baseLine;
		const int first = forward ? kNUM_PICKET_SLOTS : 0;
		int s = first;
		while((s < first + kNUM_PICKET_SLOTS) && slotUsed[s])
			++s;
		if(s < first + kNUM_PICKET_SLOTS)
			slotUsed[s] = true;
		else
			s = first + ((forward ? extraForward++ : extraBase++) % kNUM_PICKET_SLOTS);
		++(forward ? onForward : onBase);
		U.slot = s;
		U.nextPatrol = 0;
	}

	for(int i = 0; i < N; ++i)
	{
		Unit &U = m_Unit[Members[i]];
		if((U.post != 0) || ((U.role != ROLE_GUARD) && (U.role != ROLE_ESCORT)))
			continue;
		const Vector pos = PositionOf(U.h);
		const bool guard = (U.role == ROLE_GUARD);
		const int count = guard ? V.numPosts : V.numRoamers;
		int best = -1;
		for(int k = 0; k < count; ++k)
		{
			if(guard && (V.posts[k].atBase || DefenseDemand(V.posts[k].fixedDefenses,V.posts[k].threat!=0)==0))
				continue;
			if(best < 0)
			{
				best = k;
				continue;
			}
			const int ck = guard ? guardCount[k] : escortCount[k];
			const int cb = guard ? guardCount[best] : escortCount[best];
			const int wk = guard ? DefenseDemand(V.posts[k].fixedDefenses,V.posts[k].threat!=0) : 4;
			const int wb = guard ? DefenseDemand(V.posts[best].fixedDefenses,V.posts[best].threat!=0) : 4;
			const Vector &pk = guard ? V.posts[k].pos : V.roamerPos[k];
			const Vector &pb = guard ? V.posts[best].pos : V.roamerPos[best];
			if(((ck+1)*wb < (cb+1)*wk) || (((ck+1)*wb == (cb+1)*wk) && (DistanceXZ(pos, pk) < DistanceXZ(pos, pb))))
				best = k;
		}
		if(best < 0)
			continue; // a guard with no post at all patrols where it is
		if(guard)
		{
			U.post = V.posts[best].h;
			++guardCount[best];
		}
		else
		{
			U.post = V.roamers[best];
			++escortCount[best];
		}
		U.nextPatrol = 0;
	}
	for(int pass = 0; pass < 2; ++pass)
	{
		const bool guard = (pass == 0);
		const int count = guard ? V.numPosts : V.numRoamers;
		int *counts = guard ? guardCount : escortCount;
		for(int moves = 0; moves < N; ++moves)
		{
			int hi = -1, lo = -1;
			for(int k = 0; k < count; ++k)
			{
				const int weight = guard ? DefenseDemand(V.posts[k].fixedDefenses,V.posts[k].threat!=0) : 4;
				if(guard && (V.posts[k].atBase || weight==0))
					continue;
				const int highWeight = hi>=0 && guard ? DefenseDemand(V.posts[hi].fixedDefenses,V.posts[hi].threat!=0) : 4;
				const int lowWeight = lo>=0 && guard ? DefenseDemand(V.posts[lo].fixedDefenses,V.posts[lo].threat!=0) : 4;
				if((hi < 0) || (counts[k]*highWeight > counts[hi]*weight))
					hi = k;
				if((lo < 0) || ((counts[k]+1)*lowWeight < (counts[lo]+1)*weight))
					lo = k;
			}
			if(hi<0 || lo<0 || hi==lo) break;
			const int highWeight = guard ? DefenseDemand(V.posts[hi].fixedDefenses,V.posts[hi].threat!=0) : 4;
			const int lowWeight = guard ? DefenseDemand(V.posts[lo].fixedDefenses,V.posts[lo].threat!=0) : 4;
			if(counts[hi]*lowWeight <= (counts[lo]+1)*highWeight)
				break;
			const Handle from = guard ? V.posts[hi].h : V.roamers[hi];
			const Vector &to = guard ? V.posts[lo].pos : V.roamerPos[lo];
			int pick = -1;
			for(int i = 0; i < N; ++i)
			{
				const Unit &U = m_Unit[Members[i]];
				if((U.role != (guard ? ROLE_GUARD : ROLE_ESCORT)) || (U.post != from) || (U.state == STATE_RESPOND))
					continue;
				if((pick < 0) || (DistanceXZ(PositionOf(U.h), to) < DistanceXZ(PositionOf(m_Unit[pick].h), to)))
					pick = Members[i];
			}
			if(pick < 0)
				break;
			m_Unit[pick].post = guard ? V.posts[lo].h : V.roamers[lo];
			m_Unit[pick].nextPatrol = 0;
			--counts[hi];
			++counts[lo];
		}
	}
}

bool UnitDefense::FormationPlace(int u,const Vector &Wanted,Vector &Out) const
{
	SubAcc acc(kFORMATION);
	const Unit &unit=m_Unit[u];const int team=GetTeamNum(unit.h);
	const Vector from=PositionOf(unit.h);
	const auto footprint=[&](Handle h,bool heavy) {
		float radius=heavy?14.0f:7.5f;char cfg[64]="",value[64]="";
		if(GetObjInfo(h,Get_CFG,cfg)) {
			CleanODFName(cfg);_strlwr_s(cfg);
			if(cfg[0]) {
				auto known=s_FormationRadii.find(cfg);
				if(known==s_FormationRadii.end()) {
					float declared=0;
					if(GetODFStringInherited(cfg,"GameObjectClass","collisionRadius",value,sizeof(value))) {
						const float parsed=static_cast<float>(atof(value));
						if(std::isfinite(parsed) && parsed>0 && parsed<100) declared=parsed;
					}
					known=s_FormationRadii.emplace(cfg,declared).first;
				}
				radius=std::max(radius,known->second);
			}
		}
		return radius;
	};
	const float own=footprint(unit.h,unit.heavy!=0);
	// Positions and reservations remain live between calls; snapshot once for
	// this search instead of querying every actor again for each candidate.
	struct Blocker { Vector pos,goal;float spacing;bool moving; };
	std::vector<Blocker> blockers;
	blockers.reserve(m_NumUnits);
	for(int i=0;i<m_NumUnits;++i) {
		const Unit &other=m_Unit[i];
		if(i==u || !other.job || !other.h || !IsAlive2(other.h) ||
			(GetTeamNum(other.h)!=team && !IsTeamAllied(team,GetTeamNum(other.h)))) continue;
		blockers.push_back({PositionOf(other.h),Vector(other.orderX,0,other.orderZ),
			own+footprint(other.h,other.heavy!=0)+5,other.orderCmd==CMD_GO});
	}
	const auto clear=[&](const Vector& p) {
		for(const Blocker &other:blockers) {
			if(DistanceXZ(p,other.pos)<other.spacing) return false;
			if(other.moving && DistanceXZ(p,other.goal)<other.spacing) return false;
		}
		return true;
	};
	if(clear(Wanted)) {Out=Wanted;return true;}
	const float distance=DistanceXZ(from,Wanted);
	const float fx=distance>1?(Wanted.x-from.x)/distance:0,fz=distance>1?(Wanted.z-from.z)/distance:1;
	// Lateral lanes first; stagger later rows instead of piling every hull
	// onto a target/base centre. Every candidate retains terrain/boundary checks.
	for(int row=1;row<=4;++row) for(int lane:{-1,1,-2,2}) {
		const float side=lane*(own*2+6),back=(row-1)*(own*2+8);
		const Vector wanted=OnGround(Wanted.x+fz*side-fx*back,Wanted.z-fx*side-fz*back);
		Vector point(0,0,0);
		if(DefenseArea().Inside(wanted) && CraftGround(from,wanted,point) && clear(point) &&
			(unit.role!=ROLE_SECURE || SecurePoolSafe(team,from,point,unit.post,SECURE_AGGRESSIVE,true,
				unit.slot<0 || unit.slot>=kSECURE_NAV_SLOT))) {Out=point;return true;}
	}
	return false;
}

void UnitDefense::GiveGoto(int u, const Vector &Where)
{
	Unit &U = m_Unit[u];
	const Vector pos = PositionOf(U.h);
	Vector destination=Where;
	// Recovery/service and narrow transit waypoints keep their precise route.
	const bool via=(U.viaX!=0 || U.viaZ!=0) && DistanceXZ(Where,OnGround(U.viaX,U.viaZ))<12;
	if(U.job && U.state!=STATE_REPAIR && !via) {
		Vector spread;
		if(FormationPlace(u,Where,spread)) destination=spread;
		else return; // no safe berth: keep the previous order, retry later
	}
	if(U.orderCmd==CMD_GO && GetCurrentCommand(U.h)==CMD_GO &&
		DistanceXZ(destination,Vector(U.orderX,0,U.orderZ))<3) return;
	U.movedX = pos.x;
	U.movedZ = pos.z;
	U.movedTurn = m_Turn;
	Goto(U.h, destination, kPLAYER_PRIORITY);
	U.orderCmd = CMD_GO;
	U.orderWho = 0;
	U.orderX = destination.x;
	U.orderZ = destination.z;
}

// Use the same conservative local support rule for opportunities and pursuit.
bool UnitDefense::LocalAdvantage(Handle h, Handle Enemy) const
{
	const int team=GetTeamNum(h);
	const Vector pos=PositionOf(h),target=PositionOf(Enemy);
	int guns=0,foes=0,friends=1;
	for(int g=0;g<m_NumGuns;++g) {
		const Handle gun=m_Gun[g].h;
		if(!IsEnemyOf(team,gun) || (!IsBuilding(gun) && !IsDeployed(gun)) || !IsPowered(gun)) continue;
		const float reach=WeaponReach(gun,m_Turn);
		if(reach>0 && (DistanceXZ(PositionOf(gun),target)<reach+80 || DistanceXZ(PositionOf(gun),pos)<reach+80)) ++guns;
	}
	for(int f=0;f<m_NumFoes;++f) {
		const Foe &craft=m_Foe[f];
		if(craft.h==h || !IsAlive2(craft.h) || craft.soft) continue;
		char cls[64]="";GetObjInfo(craft.h,Get_GOClass,cls);
		if(!IsDefendClass(cls)) continue;
		const int other=GetTeamNum(craft.h);
		if((other==team || IsTeamAllied(team,other)) && GetHealth(craft.h)>=0.35f &&
			(GetMaxAmmo(craft.h)<=0 || GetAmmo(craft.h)>kLOW_AMMO_RATIO) &&
			DistanceXZ(PositionOf(craft.h),pos)<160 && TerrainView(pos,PositionOf(craft.h))) ++friends;
		else if(IsEnemyOf(team,craft.h) && DistanceXZ(PositionOf(craft.h),target)<160) ++foes;
	}
	return friends>=3 && friends>=guns+foes+1;
}

// Terrain and intervening structures reject obviously screened shots. Actual
// per-shooter hit timestamps below also detect obstacles this proxy misses.
bool UnitDefense::ClearFireLane(Handle h, Handle Target) const
{
	SubAcc acc(kLANE);
	const Vector from=PositionOf(h),to=PositionOf(Target);
	if(!TerrainView(from,to)) return false;
	const float dx=to.x-from.x,dz=to.z-from.z,len2=dx*dx+dz*dz;
	if(len2<1) return true;
	const int team=GetTeamNum(h);
	const auto collisionRadius=[](Handle blocker,bool building) {
		float radius=building?20.0f:7.5f;
		char cfg[64]="";
		if(GetObjInfo(blocker,Get_CFG,cfg) && cfg[0]!='\0') {
			CleanODFName(cfg);_strlwr_s(cfg);
			if(cfg[0]!='\0') {
				auto known=s_CollisionRadii.find(cfg);
				if(known==s_CollisionRadii.end()) {
					float cached=0.0f;char value[64]="";
					if(GetODFStringInherited(cfg,"GameObjectClass","collisionRadius",value,sizeof(value))) {
						const float declared=(float)atof(value);
						if(std::isfinite(declared) && declared>0 && declared<500) cached=declared;
					}
					known=s_CollisionRadii.emplace(cfg,cached).first;
				}
				if(known->second>0.0f) radius=known->second;
			}
		}
		return radius;
	};
	const auto blocked=[&](Handle blocker,bool building) {
		if(blocker==h || blocker==Target || !IsAlive2(blocker)) return false;
		if(!building && GetTeamNum(blocker)!=team && !IsTeamAllied(team,GetTeamNum(blocker))) return false;
		const Vector p=PositionOf(blocker);
		const float along=((p.x-from.x)*dx+(p.z-from.z)*dz)/len2;
		if(along<=0 || along>=1) return false;
		const float cx=from.x+along*dx-p.x,cz=from.z+along*dz-p.z,dist2=cx*cx+cz*cz;
		const float lineY=from.y+5+along*(to.y-from.y);
		// Deterministic upper envelope (collisionRadius is capped at <500 m) before ODF lookup.
		constexpr float env=500.0f;
		if(dist2>=env*env || p.y+env<=lineY) return false;
		const float radius=collisionRadius(blocker,building);
		return dist2<radius*radius && p.y+radius>lineY;
	};
	for(int i=0;i<m_NumSoft;++i)if(IsBuilding(m_Soft[i].h) && blocked(m_Soft[i].h,true))return false;
	for(int i=0;i<m_NumFoes;++i)if(blocked(m_Foe[i].h,false))return false;
	return true;
}

// SetControls overrides only the fire input for the next simulation tick.
// Keep the native target/order/deployment: resume automatically as soon as
// the friendly blocker moves, without issuing an Attack or wasting ammo.
void UnitDefense::GateTurretFire(Handle h) const
{
	if(!h || !IsAlive2(h) || IsPlayer(h) || !IsDeployed(h))return;
	const bool dry=(GetMaxAmmo(h)>0.0f)&&(GetAmmo(h)<=0.02f);
	if(!dry) {
		const Handle target=GetCurrentCommand(h)==CMD_ATTACK?GetCurrentWho(h):GetTarget(h);
		if(!target || !IsAlive2(target) || ClearFireLane(h,target))return;
	}
#if defined(VRV_PUBLIC_185)
	Vrv185HoldFire(h);
#else
	VehicleControls controls={};SetControls(h,controls,1UL<<8);
#endif
}

Handle UnitDefense::ClearMoveTarget(Handle h, Handle Preferred) const
{
	if(!h || !IsAlive2(h) || IsPlayer(h)) return 0;
	const int cmd = GetCurrentCommand(h);
	if((cmd != CMD_GO) && (cmd != CMD_FOLLOW) && (cmd != CMD_FORMATION) && (cmd != CMD_DEFEND)) return 0;
	if((GetMaxAmmo(h) > 0.0f) && (GetAmmo(h) <= kLOW_AMMO_RATIO)) return 0;
	const int team = GetTeamNum(h);
	if(team <= 0) return 0;
	const Vector pos = PositionOf(h);
	const float ownReach = WeaponReach(h, m_Turn);
	const float range = (ownReach > 0.0f) ? (ownReach * 0.95f) : 185.0f;
	const auto isPilot = [](Handle x) {
		char c[64] = "";
		return (x != 0) && GetObjInfo(x, Get_GOClass, c) && (strcmp(c, "CLASS_PERSON") == 0);
	};
	Handle pilotFallback = 0;
	if(IsEnemyOf(team, Preferred) && (DistanceXZ(pos, PositionOf(Preferred)) <= range) && ClearFireLane(h, Preferred))
	{
		if(!isPilot(Preferred)) return Preferred;
		pilotFallback = Preferred;
	}
	const Handle current = GetTarget(h);
	if((current != Preferred) && IsEnemyOf(team, current) && (DistanceXZ(pos, PositionOf(current)) <= range) && ClearFireLane(h, current))
	{
		if(!isPilot(current)) return current;
		if(!pilotFallback) pilotFallback = current;
	}
	Handle best = 0; float bestScore = 0.0f;
	const float range2 = (range + 0.01f) * (range + 0.01f);
	const auto consider = [&](Handle candidate) {
		if(!IsEnemyOf(team, candidate) || isPilot(candidate)) return;
		const Vector cp = PositionOf(candidate);
		const float ddx = cp.x - pos.x, ddz = cp.z - pos.z;
		if((ddx * ddx + ddz * ddz) > range2) return;
		const float d = DistanceXZ(pos, cp);
		if(d > range) return;
		const float score = d - (IsBuilding(candidate) ? 20.0f : 0.0f);
		if(best && ((score > bestScore) || ((score == bestScore) && (CompareCraftPlace(candidate, best) >= 0)))) return;
		if(!ClearFireLane(h, candidate)) return;
		best = candidate; bestScore = score;
	};
	for(int i = 0; i < m_NumFoes; ++i) consider(m_Foe[i].h);
	for(int i = 0; i < m_NumSoft; ++i) consider(m_Soft[i].h);
	for(int i = 0; i < m_NumGuns; ++i) consider(m_Gun[i].h);
	const bool scanStale = (m_ScanTurn < 0) || ((m_Turn - m_ScanTurn) > std::max(1, m_TPS));
	if(!best && scanStale) {
		if(m_FallbackScanTurn != m_Turn) {
			m_FallbackScanTurn = m_Turn;
			vrv::worldindex::CopyHandles(m_FallbackScanAll, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); });
		}
		for(Handle candidate : m_FallbackScanAll) {
			if(!candidate || (!IsCraftButNotPerson(candidate) && !IsBuilding(candidate))) continue;
			consider(candidate);
		}
	}
	return best ? best : pilotFallback;
}

void UnitDefense::HeavyMoveFire()
{
	for(int u = 0; u < m_NumUnits; ++u)
	{
		const Unit &U = m_Unit[u];
		if(!U.job || (U.state == STATE_REPAIR) || !U.h || !IsAlive2(U.h)) continue;
		if(U.heavy) {
			const Handle target = ClearMoveTarget(U.h, U.target);
			if(target) FireAt(U.h, target, true);
		} else if((U.state == STATE_RESPOND || U.state == STATE_STRIKE) && U.orderCmd == CMD_NONE &&
			IsEnemyOf(GetTeamNum(U.h), U.target) && (GetMaxAmmo(U.h) <= 0.0f || GetAmmo(U.h) > kLOW_AMMO_RATIO)) {
			const float ownReach = WeaponReach(U.h, m_Turn);
			if(ownReach > 0.0f && DistanceXZ(PositionOf(U.h), PositionOf(U.target)) < ownReach * 0.95f &&
				ClearFireLane(U.h, U.target))
				FireAt(U.h, U.target, true);
		}
	}
}

Handle UnitDefense::NearbyDefendTarget(int u, const TeamView &V) const
{
	SubAcc acc(kNEARBY);
	const Unit &U=m_Unit[u];const int team=GetTeamNum(U.h);
	if(V.numBaseFoes>0 || (U.role==ROLE_SECURE || U.role==ROLE_BASE) || U.state==STATE_REPAIR) return 0;
	for(int i=0;i<m_NumUnits;++i) if(i!=u && m_Unit[i].job && m_Unit[i].h && IsAlive2(m_Unit[i].h) &&
		GetTeamNum(m_Unit[i].h)==team && CompareCraftPlace(U.h,m_Unit[i].h)==0) return 0;
	if(U.role==ROLE_ESCORT) {
		const int r=RoamerIndex(V,U.post);
		if(r<0 || V.roamerThreat[r] || DistanceXZ(PositionOf(U.h),V.roamerPos[r])>kESCORT_HELP) return 0;
	}
	const Vector pos=PositionOf(U.h);
	const float reach=WeaponReach(U.h,m_Turn),range=reach>0?std::min(180.0f,reach+30.0f):135.0f;
	if(U.state==STATE_RESPOND && IsEnemyOf(team,U.target) && !IsBuilding(U.target)) {
		bool targetBlocked=false;
		if((reach<=0 || DistanceXZ(pos,PositionOf(U.target))>=reach*0.95f) && !LocalAdvantage(U.h,U.target)) {
			for(int g=0;g<m_NumGuns && !targetBlocked;++g) {
				const Handle gh=m_Gun[g].h;
				if(IsEnemyOf(team,gh) && (IsBuilding(gh) || IsDeployed(gh)) && IsPowered(gh)) {
					const float gr=WeaponReach(gh,m_Turn);
					if(gr>0 && (DistanceXZ(PositionOf(gh),PositionOf(U.target))<gr+80 || DistanceXZ(PositionOf(gh),pos)<gr+80))
						targetBlocked=true;
				}
			}
		}
		if(!targetBlocked) {
			char cls[64]="";GetObjInfo(U.target,Get_GOClass,cls);
			int helping=0;for(int i=0;i<m_NumUnits;++i) {
				const Unit &other=m_Unit[i];if(i!=u && other.job && other.target==U.target && other.h && IsAlive2(other.h) && GetTeamNum(other.h)==team &&
					DistanceXZ(PositionOf(other.h),PositionOf(U.target))<kSELF_DEFENSE) ++helping;
			}
			if(!IsSoftClass(cls) && helping<2) return 0; // Keep a response to the immediate mobile threat.
		}
	}
	Handle best=0;float bestScore=0;bool ambiguous=false;
	for(int s=0;s<m_NumSoft;++s) {
		const Soft &candidate=m_Soft[s];if(!IsEnemyOf(team,candidate.h)) continue;
		const Vector target=PositionOf(candidate.h);const float distance=DistanceXZ(pos,target);
		if(distance>range || !ClearFireLane(U.h,candidate.h)) continue;
		const bool superiority=LocalAdvantage(U.h,candidate.h);
		if(!superiority && (Defended(candidate) || NearEnemyBase(team,target,280))) continue;
		if(!superiority && DistanceXZ(Home(U,V),target)>kSTRIKE_LEASH) continue;
		int pressure=0;for(int i=0;i<m_NumUnits;++i) {
			const Unit &other=m_Unit[i];if(i!=u && other.job && other.target==candidate.h && other.h && IsAlive2(other.h) && GetTeamNum(other.h)==team &&
				DistanceXZ(PositionOf(other.h),target)<kSELF_DEFENSE) ++pressure;
		}
		const float score=distance+75.0f*pressure-(IsBuilding(candidate.h)?40.0f:0.0f)-(candidate.h==U.target?35.0f:0.0f);
		if(!best || score<bestScore || (score==bestScore && CompareCraftPlace(candidate.h,best)<0)) {best=candidate.h;bestScore=score;ambiguous=false;}
		else if(candidate.h!=best && score==bestScore && CompareCraftPlace(candidate.h,best)==0) ambiguous=true;
	}
	return ambiguous?0:best;
}

// Native Attack may pursue past its initial firing position. A lone Defend
// guard must not chase into fixed guns merely because its response leash is
// still valid. Count live nearby combat support, then hold outside every gun.
bool UnitDefense::HoldDefendDistance(int u, Handle Enemy)
{
	Unit &U=m_Unit[u];
	if(!IsEnemyOf(GetTeamNum(U.h),Enemy)) return false;
	const int team=GetTeamNum(U.h);
	const Vector pos=PositionOf(U.h),target=PositionOf(Enemy);
	int guns=0;
	for(int g=0;g<m_NumGuns;++g) {
		const Handle h=m_Gun[g].h;
		if(!IsEnemyOf(team,h) || (!IsBuilding(h) && !IsDeployed(h)) || !IsPowered(h)) continue;
		const float reach=WeaponReach(h,m_Turn);
		if(reach<=0) continue;
		const Vector gunPos=PositionOf(h);
		const bool coversTarget=DistanceXZ(gunPos,target)<reach+45 && TerrainView(gunPos,target);
		const bool coversPos=DistanceXZ(gunPos,pos)<reach+25 && TerrainView(gunPos,pos);
		if(coversTarget || coversPos) ++guns;
	}
	if(!guns) return false;
	if(LocalAdvantage(U.h,Enemy)) return false;
	Vector wanted=pos;
	for(int pass=0;pass<4;++pass) for(int g=0;g<m_NumGuns;++g) {
		const Handle h=m_Gun[g].h;
		if(!IsEnemyOf(team,h) || (!IsBuilding(h) && !IsDeployed(h)) || !IsPowered(h)) continue;
		const float reach=WeaponReach(h,m_Turn);
		if(reach<=0) continue;
		const Vector gun=PositionOf(h);
		float dx=wanted.x-gun.x,dz=wanted.z-gun.z,d=sqrtf(dx*dx+dz*dz);
		if(d>=reach+45) continue;
		if(d<0.01f) {dx=pos.x-target.x;dz=pos.z-target.z;d=sqrtf(dx*dx+dz*dz);}
		if(d<0.01f) {dx=-1;dz=0;d=1;}
		wanted=OnGround(gun.x+dx/d*(reach+45),gun.z+dz/d*(reach+45));
	}
	Vector place;
	bool safe=CraftGround(pos,wanted,place) && DefenseArea().Inside(place);
	for(int g=0;g<m_NumGuns && safe;++g) {
		const Handle h=m_Gun[g].h;
		if(IsEnemyOf(team,h) && (IsBuilding(h) || IsDeployed(h)) && IsPowered(h)) {
			const float reach=WeaponReach(h,m_Turn);
			if(reach>0 && DistanceXZ(PositionOf(h),place)<reach+40) safe=false;
		}
	}
	if(safe && DistanceXZ(pos,place)>12) GiveGoto(u,place);
	else {
		if(GetCurrentCommand(U.h)!=CMD_NONE) Stop(U.h,kPLAYER_PRIORITY);
		U.orderCmd=CMD_NONE;U.orderWho=0;
	}
	U.target=Enemy;
	const float ownReach=WeaponReach(U.h,m_Turn);
	if(ownReach>0 && DistanceXZ(pos,target)<ownReach*0.95f && ClearFireLane(U.h,Enemy)) FireAt(U.h,Enemy,true);
	return true;
}

void UnitDefense::GiveAttack(int u, Handle Enemy)
{
	Unit &U = m_Unit[u];
	if(GetMaxAmmo(U.h)>0 && GetAmmo(U.h)<=kLOW_AMMO_RATIO)
	{ UpdateRepair(u,m_TPS>0?m_TPS:10);return; }
	if(HoldDefendDistance(u,Enemy)) return;
	if((U.orderCmd == CMD_ATTACK) && (U.orderWho == Enemy) && (GetCurrentCommand(U.h) == CMD_ATTACK))
		return;
	if(U.orderCmd!=CMD_ATTACK || U.orderWho!=Enemy) {
		const Vector pos=PositionOf(U.h);
		U.movedX=pos.x;U.movedZ=pos.z;U.movedTurn=m_Turn;
	}
	Attack(U.h, Enemy, kPLAYER_PRIORITY);
	U.orderCmd = CMD_ATTACK;
	U.orderWho = Enemy;
	U.target = Enemy;
}

void UnitDefense::GiveDefend(int u, Handle Who)
{
	Unit &U = m_Unit[u];
	// T-1037 (SRC-908): a Scion morph craft's native Defend order is its
	// deploy/morph command, so Defend sent every morph tank into its turret
	// form instead of defending. Keep the craft mobile: the job's own Go To,
	// Attack and FireAt drive it and no native CMD_DEFEND goes out.
	if(IsMorphTank(U.h))
	{
		if(GetCurrentCommand(U.h) != CMD_NONE)
			Stop(U.h, kPLAYER_PRIORITY);
		U.orderCmd = CMD_NONE;
		U.orderWho = 0;
		return;
	}
	Defend2(U.h, Who, kPLAYER_PRIORITY);
	U.orderCmd = CMD_DEFEND;
	U.orderWho = Who;
}

// False when the player gave the unit an order of their own: the job is off.
bool UnitDefense::CheckOrders(int u)
{
	Unit &U = m_Unit[u];
	// Player-priority commands are queued by the engine. Another new unit can
	// force a scan before this job's Stop/Go To has arrived. Give only a newly
	// started job half a second to hand off; ordinary manual orders still end
	// established jobs, and movement never extends this fixed start window.
	if(m_Turn >= U.startTurn && m_Turn - U.startTurn < (m_TPS + 1) / 2) return true;
	const int command = GetCurrentCommand(U.h);
	switch(command)
	{
	case CMD_NONE:
	case CMD_STOP:
	case CMD_GET_REPAIR:
	case CMD_GET_RELOAD:
	case CMD_DEPLOY:
	case CMD_UNDEPLOY:
	case CMD_MORPH_SETDEPLOYED:
	case CMD_MORPH_SETUNDEPLOYED:
	case CMD_MORPH_UNLOCK:
	case CMD_DONE: // no order for a unit (seen when a producer got CMD_DONE)
		return true;
	case CMD_GO:
		if(U.orderCmd != CMD_GO)
			return EngineAttackStep(U, command, GetCurrentWho(U.h));
		if(UnitGotoIsJobs(U))
		{
			const Vector where = GetCurrentCommandWhere(U.h);
			if((fabsf(where.x - U.orderX) >= 10.0f) || (fabsf(where.z - U.orderZ) >= 10.0f))
			{
				U.orderX = where.x;
				U.orderZ = where.z;
			}
			return true;
		}
		return false;
	case CMD_ATTACK:
		{
			const Handle who = GetCurrentWho(U.h);
			if((U.orderCmd == CMD_ATTACK) && (who == U.orderWho))
				return true;
			// The unit's own AI may pick a new target near what it defends or near itself.
			if(IsEnemyOf(GetTeamNum(U.h), who) && (U.post != 0) && IsAround(U.post) &&
				(DistanceXZ(PositionOf(who), PositionOf(U.post)) < kPOST_LEASH))
			{
#ifdef VRV_TEST_HOOKS
				VrvLog("Defend test: unit %d takes its own target %d near its post", U.h, who);
#endif
				U.orderCmd = CMD_ATTACK;
				U.orderWho = who;
				U.target = who;
				U.state = STATE_RESPOND;
				if((U.respondPost == 0) && !U.respondBase)
					U.respondPost = U.post;
				return true;
			}
			if(IsEnemyOf(GetTeamNum(U.h), who) && (DistanceXZ(PositionOf(who), PositionOf(U.h)) < kSELF_DEFENSE))
			{
#ifdef VRV_TEST_HOOKS
				VrvLog("Defend test: unit %d takes its own target %d near itself", U.h, who);
#endif
				U.orderCmd = CMD_ATTACK;
				U.orderWho = who;
				U.target = who;
				if(U.state != STATE_RESPOND)
				{
					U.state = STATE_RESPOND;
					U.respondPost = 0;
					U.respondBase = false;
				}
				return true;
			}
			return false;
		}
	case CMD_DEFEND:
	case CMD_FOLLOW:
		{
			const Handle who = GetCurrentWho(U.h);
			if((U.orderCmd == CMD_DEFEND) && ((who == U.orderWho) || (who == 0)))
				return true;
			// The Hold of Shift+4: replaced by Defend's own orders.
			if((command == CMD_DEFEND) && (who == 0) && ((m_Turn - U.startTurn) <= kHOLD_GRACE_SECONDS * m_TPS))
			{
				U.orderCmd = CMD_NONE;
				U.nextPatrol = 0;
				return true;
			}
			return false;
		}
	case CMD_HUNT:
		if((U.role == ROLE_SECURE) && ((m_Turn - U.startTurn) <= kHOLD_GRACE_SECONDS * m_TPS))
		{
			U.orderCmd = CMD_NONE;
			U.nextPatrol = 0;
			return true;
		}
		return false;
	default:
		return false;
	}
}

// T-742: the engine's own Attack moves a craft in steps. For a second or two
// its command reads CMD_GO with no target, to a point near it, then
// CMD_ATTACK again (probe gotowhere, 11.11.2026: a scout ordered to attack at
// 103-120 m: Attack, then Go To 27-31 m off for 1.5-2 s, twice, Attack again).
// Defend took that step for the player's Go To and dropped the job; the craft
// drove on to the step's point and stood there. A Go To the player gives goes
// to craft the player has selected; selection is not shared state in a
// network game, so there every target-less Go To during Defend's Attack is
// the engine's (the leash of the fight still bounds it).
bool UnitDefense::EngineAttackStep(const Unit &U, int Cmd, Handle Who) const
{
#ifdef VRV_TEST_HOOKS
	// A/B probe only: VRV_DEFEND_OLD_STEP=1 takes every step for the player's order again.
	static const bool oldStep=[]{char v[8]="";size_t n=0;return getenv_s(&n,v,sizeof(v),"VRV_DEFEND_OLD_STEP")==0 && v[0]=='1';}();
	if(oldStep) return false;
#endif
	return (U.orderCmd == CMD_ATTACK) && (Cmd == CMD_GO) && (Who == 0) && (IsNetworkOn() || !IsSelected(U.h));
}

// T-742: a step of the engine's own Attack is short (probe gotowhere: 23-31 m
// off, 1.5-2 s), and Defend lets it run. A target-less Go To further off
// during Defend's Attack was not the player's either (owner's log 08.11.2026:
// a Defend scout's job ended on Go Tos 190-330 m behind the base, into the pit
// south of it on Imposter, and it stood there): Defend keeps the job and
// gives its Attack again at once instead of following that Go To away.
bool UnitDefense::EngineStepNear(const Unit &U) const
{
	static const float kENGINE_STEP_RANGE = 60.0f;
	if(!EngineAttackStep(U, GetCurrentCommand(U.h), GetCurrentWho(U.h)))
		return false;
	const Vector where = GetCurrentCommandWhere(U.h), at = PositionOf(U.h);
	const float off = DistanceXZ(where, at);
	if(off <= kENGINE_STEP_RANGE)
		return true;
	// Once per craft in 10 s: the log only, never the game.
	static std::map<Handle, int> logged;
	auto it = logged.find(U.h);
	if((it == logged.end()) || (m_Turn - it->second >= 10 * (m_TPS > 0 ? m_TPS : 10)) || (m_Turn < it->second))
	{
		logged[U.h] = m_Turn;
		VrvLog("Defend: unit %d was sent %.0f m off to (%.0f, %.0f) with no target during its Attack on %d; attacks again",
			U.h, off, where.x, where.z, U.orderWho);
	}
	return false;
}

bool UnitDefense::IsAutonomousOrder(Handle h, int Cmd, Handle Who) const
{
	for(int u = 0; u < m_NumUnits; ++u)
	{
		const Unit &U = m_Unit[u];
		if(U.h != h)
			continue;
		if(!U.job)
			return false;
		switch(Cmd)
		{
		case CMD_NONE:
		case CMD_STOP:
		case CMD_GET_REPAIR:
		case CMD_GET_RELOAD:
		case CMD_DEPLOY:
		case CMD_UNDEPLOY:
		case CMD_MORPH_SETDEPLOYED:
		case CMD_MORPH_SETUNDEPLOYED:
		case CMD_MORPH_UNLOCK:
		case CMD_DONE:
			return true;
		case CMD_GO:
			if(U.orderCmd != CMD_GO)
				return EngineAttackStep(U, Cmd, Who);
			return UnitGotoIsJobs(U);
		case CMD_ATTACK:
			if((U.orderCmd == CMD_ATTACK) && (Who == U.orderWho))
				return true;
			if(IsEnemyOf(GetTeamNum(U.h), Who) && (U.post != 0) && IsAround(U.post) &&
				(DistanceXZ(PositionOf(Who), PositionOf(U.post)) < kPOST_LEASH))
				return true;
			if(IsEnemyOf(GetTeamNum(U.h), Who) && (DistanceXZ(PositionOf(Who), PositionOf(U.h)) < kSELF_DEFENSE))
				return true;
			return false;
		case CMD_DEFEND:
		case CMD_FOLLOW:
			if((U.orderCmd == CMD_DEFEND) && ((Who == U.orderWho) || (Who == 0)))
				return true;
			if((Cmd == CMD_DEFEND) && (Who == 0) && ((m_Turn - U.startTurn) <= kHOLD_GRACE_SECONDS * m_TPS))
				return true;
			return false;
		case CMD_HUNT:
			return (U.role == ROLE_SECURE) && ((m_Turn - U.startTurn) <= kHOLD_GRACE_SECONDS * m_TPS);
		default:
			return false;
		}
	}
	for(int t = 0; t < m_NumTurrets; ++t)
	{
		const Turret &T = m_Turret[t];
		if(T.h != h)
			continue;
		if(T.job == TURRET_NONE)
			return false;
		if((T.job == TURRET_ON_STATION) || (T.job == TURRET_SECURE_ON_STATION) || (T.job == TURRET_BASE_ON_STATION) ||
			(T.job == TURRET_RING_ON_STATION))
			return (Cmd == CMD_NONE) || (Cmd == CMD_DEPLOY) || (Cmd == CMD_ATTACK) || (Cmd == CMD_UNDEPLOY) ||
				(Cmd == CMD_HUNT && IsDeployed(T.h));
		if((Cmd == CMD_NONE) || (Cmd == CMD_HUNT) || (Cmd == CMD_STOP) || (Cmd == CMD_DEPLOY) || (Cmd == CMD_UNDEPLOY))
			return true;
		if((Cmd == CMD_ATTACK) && (T.fight != 0) && (Who == T.fight))
			return true;
		if((Cmd == CMD_GO) && (T.orderCmd == CMD_GO))
			return TurretGotoIsJobs(T);
		return false;
	}
	return false;
}

bool UnitDefense::UnitGotoIsJobs(const Unit &U) const
{
	const Vector where = GetCurrentCommandWhere(U.h);
	if(((fabsf(where.x - U.orderX) < 10.0f) && (fabsf(where.z - U.orderZ) < 10.0f)) ||
		(((U.viaX != 0.0f) || (U.viaZ != 0.0f)) && (fabsf(where.x - U.viaX) < 10.0f) && (fabsf(where.z - U.viaZ) < 10.0f)))
		return true;
	const Vector pos = PositionOf(U.h);
	if(((m_Turn - U.startTurn) <= kWAY_OUT_SECONDS * m_TPS) && (DistanceXZ(pos, where) < kWAY_OUT_DISTANCE))
		return true;
	if((GetCurrentWho(U.h) == 0) && (IsNetworkOn() || !IsSelected(U.h)))
	{
		const Vector goal(U.orderX, 0.0f, U.orderZ);
		for(const Vector &from : { Vector(U.movedX, 0.0f, U.movedZ), pos })
		{
			const float dx = goal.x - from.x, dz = goal.z - from.z, len2 = dx * dx + dz * dz;
			if(len2 <= 100.0f)
				continue;
			const float along = ((where.x - from.x) * dx + (where.z - from.z) * dz) / len2;
			if((along > 0.05f) && (along < 1.0f) && (SegmentDistance(where, from, goal) < 18.0f))
				return true;
		}
	}
	return false;
}

// Whether the Go To a turret on its way shows is its job's: to its place or
// its waypoint; or, soon after the job began, a turret fresh from the factory
// getting its way out again (a Go To a few metres off: it ends there and the
// job sends it on). Seen in play: every new turret's Defend dropped ("got
// command 3, job off"), and with no reservation left the next turrets took
// the same posts.
bool UnitDefense::TurretGotoIsJobs(const Turret &T) const
{
	const Vector where = GetCurrentCommandWhere(T.h);
	if(((fabsf(where.x - T.x) < 10.0f) && (fabsf(where.z - T.z) < 10.0f)) ||
		(((T.viaX != 0.0f) || (T.viaZ != 0.0f)) && (fabsf(where.x - T.viaX) < 10.0f) && (fabsf(where.z - T.viaZ) < 10.0f)))
		return true;
	return ((m_Turn - T.started) <= kWAY_OUT_SECONDS * m_TPS) && (DistanceXZ(PositionOf(T.h), where) < kWAY_OUT_DISTANCE);
}

// A guard's or picket's next point around its post or place (or around
// itself without one).
void UnitDefense::Patrol(int u, const TeamView &V, int TPS)
{
	SubAcc acc(kPATROL);
	Unit &U = m_Unit[u];
	const int command = GetCurrentCommand(U.h);
	if((m_Turn < U.nextPatrol) && (command == CMD_GO))
		return;
	if((m_Turn < U.nextPatrol) && (command == CMD_NONE))
		return; // there, waiting a little

	Vector center;
	float radius = kPATROL_RADIUS;
	int slot = 0, slots = 1;
	const int p = PostIndex(V, U.post);
	if(U.role == ROLE_PICKET)
	{
		center = PicketPlace(V, U.slot);
		radius = kPICKET_PATROL;
	}
	else if((U.role == ROLE_SECURE) && (U.post != 0) && IsAround(U.post))
	{
		center = SecureUnitCenter(U);
		for(int k = 0; k < m_NumUnits; ++k)
		{
			const Unit &o = m_Unit[k];
			if(!o.job || ((o.role != ROLE_SECURE) && (o.role != ROLE_GUARD)) || (o.post != U.post) || (o.h == 0))
				continue;
			// The spread angle is counted from canonical place, not from the
			// registration index: two peers register the same craft in different
			// orders and would otherwise put them on different sides.
			if(CompareCraftPlace(o.h, U.h) < 0)
				++slot;
			if(o.h != U.h)
				++slots;
		}
	}
	else if(p >= 0)
	{
		center = V.posts[p].pos;
		// Guards of one post spread around it.
		for(int k = 0; k < m_NumUnits; ++k)
		{
			const Unit &o = m_Unit[k];
			if(!o.job || (o.role != ROLE_GUARD) || (o.post != U.post) || (o.h == 0))
				continue;
			if(CompareCraftPlace(o.h, U.h) < 0)
				++slot;
			if(o.h != U.h)
				++slots;
		}
	}
	else
		center = PositionOf(U.h);

	// Quiet: it stays where its last point took it while that is on the
	// circle (nextPatrol 0: stuck, or back from a fight or a new post).
	if(m_Quiet && U.role != ROLE_SECURE && (U.nextPatrol != 0) && (U.orderCmd == CMD_GO) && ((command == CMD_GO) || (command == CMD_NONE)) &&
		(DistanceXZ(Vector(U.orderX, 0.0f, U.orderZ), center) < radius + kQUIET_PLACE) &&
		DefenseArea().Inside(OnGround(U.orderX,U.orderZ)) && CraftTravelGround(PositionOf(U.h),OnGround(U.orderX,U.orderZ)))
		return;

	const float angle = (6.2831853f * (float)slot / (float)slots) + (1.5707963f * (float)U.patrolStep);
	radius += (U.patrolStep & 1) ? 15.0f : -10.0f;
	++U.patrolStep;
	Vector goal;
	bool placed = CraftGround(PositionOf(U.h), OnGround(center.x + radius * sinf(angle), center.z + radius * cosf(angle)), goal);
	if(placed && U.role == ROLE_PICKET && V.hasBase)
		placed = (goal.x-V.basePos.x)*V.enemyDir.x+(goal.z-V.basePos.z)*V.enemyDir.z > 20.0f;
	if(!placed && U.role == ROLE_PICKET) placed = CraftGround(PositionOf(U.h),center,goal);
	if(placed)
	{
		Vector via(0.0f, 0.0f, 0.0f);
		if((U.role == ROLE_SECURE) && !SecureRoute(GetTeamNum(U.h), PositionOf(U.h), goal, U.post, via,
			(U.slot < 0 || U.slot >= kSECURE_NAV_SLOT) ? SECURE_AGGRESSIVE : -1, true))
		{
			StartSecureUnits(GetTeamNum(U.h), &U.h, 1, m_Deposit, m_NumDeposits);
			return;
		}
		if((U.role == ROLE_SECURE) && ((via.x != 0.0f) || (via.z != 0.0f)))
		{
			U.viaX = via.x;
			U.viaZ = via.z;
			goal = via;
		}
		GiveGoto(u, goal);
	}
	else
	{
		Stop(U.h, kPLAYER_PRIORITY);
		U.orderCmd = CMD_NONE;
		U.orderWho = 0;
	}
	const int seconds = U.heavy ? kPATROL_SECONDS_HEAVY : kPATROL_SECONDS;
	// Staggered so a group does not move as one block. The phase comes from the
	// craft's own synchronized place and its canonical slot in the group, never
	// from the registration index: two peers list the same craft differently.
	const Vector here = PositionOf(U.h);
	int phase = (int)floorf(here.x / 37.0f) + (int)floorf(here.z / 41.0f) + slot;
	phase %= 5;
	if(phase < 0)
		phase += 5;
	U.nextPatrol = m_Turn + (seconds + phase) * TPS;
	U.state = STATE_PATROL;
	U.target = 0;
	U.respondPost = 0;
	U.respondBase = false;
}

// Low health or empty ammo: to a service/ammo pod or the service bay, then
// back to the job. True while the unit is on that trip.
bool UnitDefense::UpdateRepair(int u, int TPS)
{
	SubAcc acc(kREPAIR);
	Unit &U = m_Unit[u];
	const float health = GetHealth(U.h);
	const float repairRatio=(m_RepairRatio > 0.0f) ? vrv::orders::TeamPercent(GetTeamNum(U.h),1,m_RepairRatio) : 0.0f;
	const bool usesAmmo = GetMaxAmmo(U.h) > 0.0f;
	const float ammo = usesAmmo ? GetAmmo(U.h) : 1.0f;
	const bool needHealth = U.role==ROLE_BASE ? health<kREPAIRED : (repairRatio > 0.0f) && (health <= repairRatio);
	const bool lowAmmo = usesAmmo && (ammo <= kLOW_AMMO_RATIO);
	const bool needAmmo = usesAmmo && (lowAmmo || (U.state==STATE_REPAIR && ammo<0.85f));
	// No resupply object yet: keep Defend, wait on safe friendly ground and
	// retry. Returning false here let an empty scout keep issuing Attack.
	if(U.state==STATE_REPAIR && U.repairSpot==0)
	{
		if(!needHealth && !needAmmo) {U.state=STATE_PATROL;U.nextPatrol=0;U.repairRetry=0;return false;}
		if(m_Turn<U.repairRetry) return true;
		U.state=STATE_PATROL;U.repairRetry=0;
	}
	if(U.state != STATE_REPAIR)
	{
		if((!needHealth && !needAmmo) || (m_Turn < U.repairRetry && !needAmmo))
			return false;
		bool depot = false;
        const bool atBase=U.role==ROLE_BASE && U.post && IsAround(U.post);
        const Vector search=atBase?PositionOf(U.post):PositionOf(U.h);
        Handle spot=RepairSpot(GetTeamNum(U.h),search,atBase?350.f:kREPAIR_POD_RANGE,depot,needHealth,needAmmo);
		if(!spot && needAmmo && !atBase) spot=RepairSpot(GetTeamNum(U.h),PositionOf(U.h),1000000.0f,depot,needHealth,needAmmo);
		if(spot == 0)
		{
			U.repairRetry = m_Turn + kREPAIR_RETRY_SECONDS * TPS;
			if(needHealth || lowAmmo)
			{
				U.state=STATE_REPAIR;U.repairSpot=0;U.target=U.respondPost=0;U.respondBase=false;
				U.repairRetry=m_Turn+kREPAIR_AGAIN_SECONDS*TPS;
				const Handle home=BaseAnchor(GetTeamNum(U.h),PositionOf(U.h));
				Vector safe;
				if(home && CraftGround(PositionOf(U.h),DefenseHomeApproach(U.h,home),safe)) GiveGoto(u,safe);
				else {Stop(U.h,kPLAYER_PRIORITY);U.orderCmd=CMD_NONE;U.orderWho=0;}
				return true;
			}
			U.nextPatrol = 0;
			return false;
		}
		U.state = STATE_REPAIR;
		U.repairSpot = spot;
		U.repairDepot = depot;
		U.repairStarted = m_Turn;
		U.target = 0;
		U.respondPost = 0;
		U.respondBase = false;
		const Vector spotPos = PositionOf(spot);
		if(depot)
		{
			if(DistanceXZ(PositionOf(U.h), spotPos) > kDEPOT_APPROACH)
				GiveGoto(u, SafeGroundNear(spotPos.x, spotPos.z, 35.0f));
			else
			{
				const int request=needAmmo && !needHealth?CMD_GET_RELOAD:CMD_GET_REPAIR;
				SetCommand(U.h, request, kPLAYER_PRIORITY, spot);
				U.orderCmd = request;
				U.orderWho = spot;
			}
		}
		else
			GiveGoto(u, spotPos);
		VrvLog("Defend: unit %d (hp %.0f%%, ammo %.0f%%) goes for resupply (%s)", U.h, 100.0f * health, 100.0f * ammo,
			depot ? "service bay" : "pod");
		return true;
	}

	const int command = GetCurrentCommand(U.h);
	const bool healed = ((repairRatio <= 0.0f) && U.role!=ROLE_BASE) || (health >= kREPAIRED) || U.orderCmd==CMD_GET_RELOAD;
	const bool reloaded = !usesAmmo || (ammo >= 0.85f);
	const bool done = healed && reloaded;
	const bool gone = (U.repairSpot == 0) || !IsAround(U.repairSpot);
	const bool tooLong = (m_Turn - U.repairStarted) > kREPAIR_MAX_SECONDS * TPS;
	if(!done && !gone && !tooLong)
	{
		if(U.repairDepot)
		{
			const Vector bayPos = PositionOf(U.repairSpot);
			const float dist = DistanceXZ(PositionOf(U.h), bayPos);
			if(dist > kDEPOT_APPROACH)
			{
				if((command != CMD_GO) || ((m_Turn - U.movedTurn) > kSTUCK_SECONDS * TPS))
				{
					U.movedTurn = m_Turn;
					GiveGoto(u, SafeGroundNear(bayPos.x, bayPos.z, 35.0f));
				}
				return true;
			}
			// Within approach range of the bay: issue CMD_GET_REPAIR once, or
			// if CMD_GET_REPAIR stalls/circles, park directly beside the bay.
			if((U.orderCmd == CMD_GET_REPAIR || U.orderCmd == CMD_GET_RELOAD) && ((m_Turn - U.movedTurn) > 6 * TPS) && (dist > 28.0f))
			{
				U.movedTurn = m_Turn;
				GiveGoto(u, SafeGroundNear(bayPos.x, bayPos.z, 22.0f));
				return true;
			}
			if((U.orderCmd != CMD_GET_REPAIR) && (U.orderCmd != CMD_GET_RELOAD) && (command == CMD_NONE))
			{
				const int request=needAmmo && !needHealth?CMD_GET_RELOAD:CMD_GET_REPAIR;
				SetCommand(U.h, request, kPLAYER_PRIORITY, U.repairSpot);
				U.orderCmd = request;
				U.orderWho = U.repairSpot;
			}
			return true;
		}
		const Vector podPos = PositionOf(U.repairSpot);
		if((DistanceXZ(PositionOf(U.h), podPos) > 12.0f) &&
			((command != CMD_GO) || ((m_Turn - U.movedTurn) > kSTUCK_SECONDS * TPS)))
		{
			U.movedTurn = m_Turn;
			GiveGoto(u, podPos);
		}
		return true; // On its way or waiting for the pod's refill pulse.
	}
    // A consumed pod leaves a native positional Go To alive. End that trip
    // before clearing its ownership, even when no replacement is available.
    if(!done && (gone || tooLong)) {Stop(U.h,kPLAYER_PRIORITY);U.orderWho=0;}
	VrvLog("Defend: unit %d back from resupply (hp %.0f%%, ammo %.0f%%)", U.h, 100.0f * health, 100.0f * ammo);
	U.state = STATE_PATROL;
	U.nextPatrol = 0;
	U.orderCmd = CMD_NONE;
	U.repairSpot = 0;
	U.repairRetry = done ? 0 : (m_Turn + kREPAIR_AGAIN_SECONDS * TPS);
	if(!done && lowAmmo) {U.state=STATE_REPAIR;Stop(U.h,kPLAYER_PRIORITY);U.orderCmd=CMD_NONE;return true;}
	return false;
}

void UnitDefense::UpdateSecureUnit(int u, const TeamView &V, int TPS)
{
	SubAcc acc(kSECURE);
	Unit &U = m_Unit[u];
	const int team = GetTeamNum(U.h);
	const Vector pos = PositionOf(U.h);
	const bool nav=U.slot>=kSECURE_NAV_SLOT;
	const bool ring=U.slot<0;
	if((nav || ring) && ((U.post==0) || !IsAround(U.post) ||
		(nav && m_Turn-U.startTurn>=10*TPS && BetterSecureNav(team,U.post)) ||
		(ring && !IsEnemyOf(team,U.post))))
	{ StartSecureUnits(team,&U.h,1,m_Deposit,m_NumDeposits);return; }
	if((U.post != 0) && IsAround(U.post))
	{
		const Vector pool = SecureUnitCenter(U);
		const bool via = (U.viaX != 0.0f) || (U.viaZ != 0.0f);
		const Vector next = via ? OnGround(U.viaX, U.viaZ) : pool;
		const int mode=(nav || ring)?SECURE_AGGRESSIVE:-1;
		if(!SecurePoolSafe(team, pool, pool, U.post, mode, true,nav || ring) ||
			!SecurePoolSafe(team,pos,next,U.post,mode,true,nav || ring) ||
			(via && !SecurePoolSafe(team,next,pool,U.post,mode,true,nav || ring)))
		{
			// Reconsider every pool before giving up the whole Secure order.
			StartSecureUnits(team, &U.h, 1, m_Deposit, m_NumDeposits);
			return;
		}
	}
	const Vector progress(U.movedX,0,U.movedZ),destination(U.orderX,0,U.orderZ);
	if(DistanceXZ(pos,progress)>kSTUCK_DISTANCE &&
		(U.orderCmd!=CMD_GO || GetCurrentCommand(U.h)!=CMD_GO ||
		 DistanceXZ(progress,destination)-DistanceXZ(pos,destination)>kSTUCK_DISTANCE))
	{
		U.movedX = pos.x;
		U.movedZ = pos.z;
		U.movedTurn = m_Turn;
	}

	if(UpdateRepair(u, TPS))
		return;

	if(((U.viaX != 0.0f) || (U.viaZ != 0.0f)) && (DistanceXZ(pos, OnGround(U.viaX, U.viaZ)) <= 75.0f) &&
		SecurePoolSafe(team,pos,SecureUnitCenter(U),U.post,(nav || ring)?SECURE_AGGRESSIVE:-1,true))
	{
		U.viaX = 0.0f;
		U.viaZ = 0.0f;
		U.nextPatrol = 0;
		U.orderCmd = CMD_NONE;
	}

	// If an enemy extractor was destroyed, find the empty deposit beneath it so we stay and secure it.
	if((U.post == 0) || !IsAround(U.post))
	{
		for(int d = 0; d < m_NumDeposits; ++d)
		{
			const Handle dep = m_Deposit[d];
			if((dep != 0) && IsAround(dep) && (DistanceXZ(PositionOf(dep), pos) < 85.0f))
			{
				U.post = dep;
				U.state = STATE_PATROL;
				U.target = 0;
				U.nextPatrol = 0;
				U.orderCmd = CMD_NONE;
				break;
			}
		}
		if((U.post == 0) || !IsAround(U.post))
		{
			if(StartSecureUnits(team, &U.h, 1, m_Deposit, m_NumDeposits) > 0)
				return;
			U.role = ROLE_GUARD;
			m_Dirty[team] = true;
			Patrol(u, V, TPS);
			return;
		}
	}

	const Vector poolPos = SecureUnitCenter(U);

	// Check if a friendly or enemy scavenger/extractor has now deployed on this pool.
	for(int i = 0; i < m_NumScavEntries; ++i)
	{
		const ScavEntry &e = m_ScavEntry[i];
		if(nav || ring) break;
		if(!e.deployed || (e.h == 0) || !IsAround(e.h) || (DistanceXZ(e.pos, poolPos) > 40.0f))
			continue;
		if((e.team == team) || IsTeamAllied(team, e.team))
		{
			VrvLog("Secure Pools: unit %d pool captured by friendly extractor %d, selecting next objective", U.h, e.h);
			StartSecureUnits(team, &U.h, 1, m_Deposit, m_NumDeposits);
			return;
		}
		if(IsEnemyOf(team, e.h) && (U.post != e.h))
		{
			U.post = e.h;
			break;
		}
	}

	const auto isPilot = [](Handle x) {
		char c[64] = "";
		return (x != 0) && GetObjInfo(x, Get_GOClass, c) && (strcmp(c, "CLASS_PERSON") == 0);
	};
	// Engage any nearby enemy (combat or harvester/support) close to the unit.
	// HoldDefendDistance still prevents suiciding into a protecting tower.
	Handle nearFoe = ThreatNear(team, pos, 145.0f);
	// T-1036 (SRC-907): an enemy extractor in front of the pool is economy,
	// and economy objects never enter the craft foe list. Take the nearer of
	// the two so a deployed enemy extractor is fought, not stared at.
	const Handle nearSoft = SoftEnemyNear(team, pos, 145.0f);
	if((nearSoft != 0) && ((nearFoe == 0) ||
		(DistanceXZ(PositionOf(nearSoft), pos) < DistanceXZ(PositionOf(nearFoe), pos))))
		nearFoe = nearSoft;

	// Self-defense when shot at (pilots are strictly lowest priority).
	const float shot = GetLastEnemyShot(U.h);
	const bool hit = shot > U.shotSeen;
	U.shotSeen = shot;
	bool tookNonPilotHit = false;
	if(hit)
	{
		const Handle shooter = GetWhoShotMe(U.h);
		const bool shooterIsPilot = isPilot(shooter);
		const bool curIsNonPilot = (U.state == STATE_RESPOND) && IsEnemyOf(team, U.target) && !isPilot(U.target);
		if(IsEnemyOf(team, shooter) && (DistanceXZ(PositionOf(shooter), pos) < AnswerReach(shooter, m_Turn)))
		{
			if(!shooterIsPilot)
			{
				U.state = STATE_RESPOND;
				U.respondPost = U.post;
				U.respondBase = false;
				U.target = shooter;
				tookNonPilotHit = true;
			}
			else if(!curIsNonPilot && (nearFoe == 0))
			{
				U.state = STATE_RESPOND;
				U.respondPost = U.post;
				U.respondBase = false;
				U.target = shooter;
			}
		}
	}

	if(!tookNonPilotHit && (nearFoe != 0) && (nearFoe != U.post) &&
		(!hit || ((U.state == STATE_RESPOND) && isPilot(U.target)) || (U.state != STATE_RESPOND)))
	{
		U.state = STATE_RESPOND;
		U.respondPost = U.post;
		U.respondBase = false;
		U.target = nearFoe;
	}

	if(U.state == STATE_RESPOND)
	{
		const float dTarget = IsEnemyOf(team, U.target) ? DistanceXZ(PositionOf(U.target), pos) : 1.0e6f;
		const bool keep = IsEnemyOf(team, U.target) && (U.target != U.post) &&
			((DistanceXZ(PositionOf(U.target), poolPos) < kLEASH) || (dTarget < kSELF_DEFENSE));
		if(keep)
		{
			if(HoldDefendDistance(u,U.target)) return;
			if(m_Turn >= U.flankUntil)
			{
				Vector flankPos;
				if(UnblockLineOfFire(U.h, U.target, flankPos))
				{
					GiveGoto(u, flankPos);
					U.flankUntil = m_Turn + 2 * TPS;
					return;
				}
				if((GetCurrentCommand(U.h) != CMD_ATTACK || GetCurrentWho(U.h) != U.target) && !(U.orderWho == U.target && EngineStepNear(U)))
					GiveAttack(u, U.target);
			}
			return;
		}
		U.state = STATE_PATROL;
		U.target = 0;
		U.respondPost = 0;
		U.respondBase = false;
		U.nextPatrol = 0;
		U.orderCmd = CMD_NONE;
	}

	// Driving via an outer flank waypoint first.
	if((U.viaX != 0.0f) || (U.viaZ != 0.0f))
	{
		if((GetCurrentCommand(U.h) == CMD_GO) && (U.orderCmd == CMD_GO) && ((m_Turn - U.movedTurn) > kSTUCK_SECONDS * TPS))
		{
			U.viaX = 0.0f;
			U.viaZ = 0.0f;
			U.movedTurn = m_Turn;
		}
		else
		{
			const Vector viaGoal = OnGround(U.viaX, U.viaZ);
			const bool onVia = (GetCurrentCommand(U.h) == CMD_GO) && (U.orderCmd == CMD_GO) &&
				(fabsf(U.orderX - viaGoal.x) < 15.0f) && (fabsf(U.orderZ - viaGoal.z) < 15.0f);
			if(!onVia)
				GiveGoto(u, viaGoal);
			return;
		}
	}

	// If the target pool is an enemy deployed extractor/scavenger, attack it.
	if(!ring && !nav && IsEnemyOf(team, U.post))
	{
		if(m_Turn >= U.flankUntil)
		{
			Vector flankPos;
			if(UnblockLineOfFire(U.h, U.post, flankPos))
			{
				GiveGoto(u, flankPos);
				U.flankUntil = m_Turn + 2 * TPS;
				return;
			}
			if(((GetCurrentCommand(U.h) != CMD_ATTACK) || (GetCurrentWho(U.h) != U.post)) && !(U.orderWho == U.post && EngineStepNear(U)))
				GiveAttack(u, U.post);
		}
		return;
	}

	// Otherwise it's an empty pool: attack any enemy threatening the pool, else patrol around it.
	Handle poolThreat = ThreatNear(team, poolPos, kPOST_THREAT);
	if(poolThreat == 0)
		poolThreat = SoftEnemyNear(team, poolPos, kPOST_THREAT); // T-1036: an enemy extractor on the pool is the threat.
	if(poolThreat != 0)
	{
		U.state = STATE_RESPOND;
		U.respondPost = U.post;
		U.respondBase = false;
		GiveAttack(u, poolThreat);
		return;
	}

	if((GetCurrentCommand(U.h) == CMD_GO) && (U.orderCmd == CMD_GO) && ((m_Turn - U.movedTurn) > kSTUCK_SECONDS * TPS))
	{
		U.movedTurn = m_Turn;
		U.nextPatrol = 0;
	}
	Patrol(u, V, TPS);
}

// Explicit Go To Base is a persistent home assignment: resupply first, then
// mobile patrols and spaced heavy firing positions around the actual base.
void UnitDefense::UpdateBaseUnit(int u,const TeamView &V,int TPS)
{
    SubAcc acc(kBASE);
    Unit &U=m_Unit[u];const int team=GetTeamNum(U.h);
    const Vector pos=PositionOf(U.h);
    const Handle home=BaseAnchor(team,pos);
    const Vector center=home?PositionOf(home):V.basePos;
    U.post=home;
    const bool needHealth=GetHealth(U.h)<0.90f;
    const bool needAmmo=GetMaxAmmo(U.h)>0 && GetAmmo(U.h)<0.85f;
    if(U.state!=STATE_REPAIR && (needHealth || needAmmo) && m_Turn>=U.repairRetry) {
        bool depot=false;const Handle spot=RepairSpot(team,center,350.f,depot,needHealth,needAmmo);
        if(spot) {
            U.state=STATE_REPAIR;U.repairSpot=spot;U.repairDepot=depot;U.repairStarted=m_Turn;
            U.target=0;U.respondPost=0;U.respondBase=false;
            const Vector at=PositionOf(spot);
            if(!depot) GiveGoto(u,at);
            else if(DistanceXZ(pos,at)>kDEPOT_APPROACH) GiveGoto(u,SafeGroundNear(at.x,at.z,35.f));
            else {
                const int request=needAmmo && !needHealth?CMD_GET_RELOAD:CMD_GET_REPAIR;
                SetCommand(U.h,request,kPLAYER_PRIORITY,spot);U.orderCmd=request;U.orderWho=spot;
            }
            return;
        }
        U.repairRetry=m_Turn+5*TPS;
    }
    if(UpdateRepair(u,TPS)) return;
    const Handle enemy=ThreatNear(team,center,kBASE_THREAT);
    if(enemy && DistanceXZ(pos,center)<kBASE_LEASH) {
        U.state=STATE_RESPOND;U.target=enemy;
        if(HoldDefendDistance(u,enemy)) return;
        Vector flank;
        if(m_Turn>=U.flankUntil && UnblockLineOfFire(U.h,enemy,flank)) {
            GiveGoto(u,flank);U.flankUntil=m_Turn+2*TPS;return;
        }
        if(m_Turn>=U.flankUntil && (GetCurrentCommand(U.h)!=CMD_ATTACK || GetCurrentWho(U.h)!=enemy) &&
            !(U.orderWho==enemy && EngineStepNear(U))) GiveAttack(u,enemy);
        return;
    }
    if(U.state==STATE_RESPOND) {U.state=STATE_PATROL;U.target=0;U.nextPatrol=0;}
    if(U.nextPatrol && m_Turn<U.nextPatrol &&
        (GetCurrentCommand(U.h)==CMD_GO || GetCurrentCommand(U.h)==CMD_NONE)) return;
    int rank=0;
    for(int i=0;i<m_NumUnits;++i) {
        const Unit &other=m_Unit[i];
        if(i!=u && other.job && other.role==ROLE_BASE && other.h && IsAlive2(other.h) && GetTeamNum(other.h)==team &&
            (static_cast<unsigned>(other.h)&0xfffff)<(static_cast<unsigned>(U.h)&0xfffff)) ++rank;
    }
    const Vector front=EnemySide(team,center);
    const float facing=atan2f(front.z,front.x);
    Vector goal;bool found=false;
    for(int trial=0;trial<32 && !found;++trial) {
        const int slot=(rank+trial)%12,layer=rank/12+trial/12;
        const float angle=U.heavy ? facing+(slot%2?-1.f:1.f)*((slot+1)/2)*0.42f :
            facing+slot*0.52359878f+U.patrolStep*0.52359878f;
        const float radius=(U.heavy?100.f:145.f)+layer*35.f;
        const Vector wanted=OnGround(center.x+radius*cosf(angle),center.z+radius*sinf(angle));
        if(!CraftGround(pos,wanted,goal) || DistanceXZ(goal,center)>260.f) continue;
        bool clear=true;
        for(int b=0;b<m_NumSoft && clear;++b) if(IsBuilding(m_Soft[b].h) &&
            DistanceXZ(goal,PositionOf(m_Soft[b].h))<40.f) clear=false;
        for(int i=0;i<m_NumUnits && clear;++i) {
            const Unit &other=m_Unit[i];
            if(i!=u && other.job && other.role==ROLE_BASE && other.orderCmd==CMD_GO && other.h && GetTeamNum(other.h)==team &&
                DistanceXZ(goal,OnGround(other.orderX,other.orderZ))<28.f) clear=false;
        }
        found=clear;
    }
    if(found) {
        if(DistanceXZ(pos,goal)>18.f) GiveGoto(u,goal);
        else if(GetCurrentCommand(U.h)!=CMD_NONE) {Stop(U.h,kPLAYER_PRIORITY);U.orderCmd=CMD_NONE;U.orderWho=0;}
        if(!U.heavy) ++U.patrolStep;
        U.nextPatrol=m_Turn+(U.heavy?30:10)*TPS;
    } else {
        if(GetCurrentCommand(U.h)!=CMD_NONE) Stop(U.h,kPLAYER_PRIORITY);
        U.orderCmd=CMD_NONE;U.orderWho=0;U.nextPatrol=m_Turn+5*TPS;
    }
}

void UnitDefense::UpdateUnit(int u, const TeamView &V, int TPS)
{
	Unit &U = m_Unit[u];
	const Vector current=PositionOf(U.h);
	const DefenseArea area;
	if(U.job && !area.Inside(current)) {
		const Vector inward=OnGround(std::max(area.minX,std::min(area.maxX,current.x)),
			std::max(area.minZ,std::min(area.maxZ,current.z)));
		Vector goal;
		const Handle base=BaseAnchor(GetTeamNum(U.h),current);
		if(CraftGround(current,inward,goal) || (base && CraftGround(current,DefenseHomeApproach(U.h,base),goal))) {
			if(U.orderCmd!=CMD_GO || GetCurrentCommand(U.h)!=CMD_GO ||
				DistanceXZ(OnGround(U.orderX,U.orderZ),goal)>15.0f) {
				GiveGoto(u,goal);
				VrvLog("Defend/Secure Pools: unit %d outside playable boundary at (%.0f, %.0f), returns to (%.0f, %.0f)",U.h,current.x,current.z,goal.x,goal.z);
			}
		} else {Stop(U.h,kPLAYER_PRIORITY);U.orderCmd=CMD_NONE;U.orderWho=0;}
		return;
	}
	// A craft that fell below a bridge can retain a perfectly valid goal on
	// the opposite ridge. Recover downhill before asking that route again.
	if(U.job && U.state!=STATE_REPAIR) {
		// Finish the checked downhill leg even after reaching the flat valley
		// floor; restoring the uphill objective halfway down repeats the trap.
		if(U.flankUntil>m_Turn && U.orderCmd==CMD_GO && GetCurrentCommand(U.h)==CMD_GO &&
			PlanFloor(U.orderX,U.orderZ)<PlanFloor(U.movedX,U.movedZ)-3 &&
			DistanceXZ(current,Vector(U.orderX,0,U.orderZ))>12) return;
		vrv::aijet::Vec escape;
		if(vrv::terrainescape::Find({current.x,current.y,current.z},escape,
			[](float x,float z) {return PlanFloor(x,z);})) {
			// Sliding or continuing to thrust against a wall is not progress.
			if(m_Turn-U.movedTurn>3*TPS && area.LegInside(current,Vector(escape.x,escape.y,escape.z))) {
				GiveGoto(u,Vector(escape.x,escape.y,escape.z));U.flankUntil=m_Turn+5*TPS;
				VrvLog("Defend/Secure Pools: unit %d leaves a stranded slope via (%.0f, %.0f); objective kept",U.h,escape.x,escape.z);
				return;
			}
		}
	}
	const int formationCommand=GetCurrentCommand(U.h);
	if(U.job && U.state!=STATE_REPAIR && (U.state!=STATE_RESPOND || U.heavy) && m_Turn>=U.flankUntil &&
		(formationCommand==CMD_ATTACK || formationCommand==CMD_NONE ||
		 (formationCommand==CMD_GO && DistanceXZ(current,Vector(U.orderX,0,U.orderZ))<18))) {
		// T-1003: Walkers and Treaded actively engaging a clear in-range target keep
		// attacking unless physically overlapping another ally (<12 m) instead of
		// dropping Attack to slowly shuffle into a wide formation berth.
		bool skipCombatShuffle = false;
		if(U.heavy && formationCommand==CMD_ATTACK) {
			const int unitTeam = GetTeamNum(U.h);
			const Handle activeTarget = IsEnemyOf(unitTeam, GetCurrentWho(U.h)) ? GetCurrentWho(U.h) : U.target;
			if(IsEnemyOf(unitTeam, activeTarget) && ClearFireLane(U.h, activeTarget)) {
				const float ownReach = WeaponReach(U.h, m_Turn);
				const float engageRange = (ownReach > 0.0f) ? (ownReach * 0.95f) : 185.0f;
				if(DistanceXZ(current, PositionOf(activeTarget)) <= engageRange) {
					bool overlapping = false;
					for(int j = 0; j < m_NumUnits && !overlapping; ++j) {
						const Unit &other = m_Unit[j];
						if(j == u || !other.job || !other.h || !IsAlive2(other.h)) continue;
						if(GetTeamNum(other.h) != unitTeam && !IsTeamAllied(unitTeam, GetTeamNum(other.h))) continue;
						if(DistanceXZ(current, PositionOf(other.h)) < 12.0f) overlapping = true;
					}
					skipCombatShuffle = !overlapping;
				}
			}
		}
		Vector place;
		if(!skipCombatShuffle && FormationPlace(u,current,place) && DistanceXZ(current,place)>6) {
			GiveGoto(u,place);U.flankUntil=m_Turn+3*TPS;return;
		}
	}
	if(U.role==ROLE_BASE) {UpdateBaseUnit(u,V,TPS);return;}
	if(U.role == ROLE_SECURE)
	{
		UpdateSecureUnit(u, V, TPS);
		return;
	}
	const int team = GetTeamNum(U.h);
	const Vector pos = PositionOf(U.h);
	const Vector progress(U.movedX,0,U.movedZ),destination(U.orderX,0,U.orderZ);
	if(DistanceXZ(pos,progress)>kSTUCK_DISTANCE &&
		(U.orderCmd!=CMD_GO || GetCurrentCommand(U.h)!=CMD_GO ||
		 DistanceXZ(progress,destination)-DistanceXZ(pos,destination)>kSTUCK_DISTANCE))
	{
		U.movedX = pos.x;
		U.movedZ = pos.z;
		U.movedTurn = m_Turn;
	}

	if(UpdateRepair(u, TPS))
		return;
	const Handle opportunity=NearbyDefendTarget(u,V);
	if(opportunity) {
		U.state=STATE_RESPOND;U.respondPost=0;U.respondBase=false;
		GiveAttack(u,opportunity);return;
	}

	// Shot at: answer a shooter close to the unit immediately, even if the
	// unit was driving to a post, held outside fixed guns, or raiding.
	// Pilots are strictly lowest priority: never preempt or ignore non-pilot threats for a pilot.
	const float shot = GetLastEnemyShot(U.h);
	const bool hit = shot > U.shotSeen;
	U.shotSeen = shot;
	if(hit)
	{
		const auto isPilot = [](Handle x) {
			char c[64] = "";
			return (x != 0) && GetObjInfo(x, Get_GOClass, c) && (strcmp(c, "CLASS_PERSON") == 0);
		};
		Handle shooter = GetWhoShotMe(U.h);
		if(isPilot(shooter))
		{
			const Handle nearThreat = ThreatNear(team, pos, kSELF_DEFENSE);
			const Handle nearAlt = nearThreat ? nearThreat : SoftEnemyNear(team, pos, kSELF_DEFENSE);
			if(nearAlt)
				shooter = nearAlt;
			else if((U.state == STATE_RESPOND) && IsEnemyOf(team, U.target) && !isPilot(U.target))
				shooter = 0;
		}
		if(IsEnemyOf(team, shooter) && (DistanceXZ(PositionOf(shooter), pos) < AnswerReach(shooter, m_Turn)))
		{
			const bool curIsPilot = (U.state == STATE_RESPOND) && isPilot(U.target);
			const bool switchTarget = (U.state != STATE_RESPOND) || (U.target == 0) || !IsEnemyOf(team, U.target) ||
				(curIsPilot && !isPilot(shooter)) ||
				(DistanceXZ(PositionOf(shooter), pos) + 25.0f < DistanceXZ(PositionOf(U.target), pos));
			if(switchTarget)
			{
				const Vector at = Home(U, V);
				U.state = STATE_RESPOND;
				U.respondPost = ((U.role != ROLE_PICKET) && (DistanceXZ(PositionOf(shooter), at) < kPOST_LEASH)) ? U.post : 0;
				U.respondBase = false;
				GiveAttack(u, shooter);
				return;
			}
		}
	}

	if((U.state==STATE_RESPOND || U.state==STATE_STRIKE) && HoldDefendDistance(u,U.target))
	{
		const float ownReach = WeaponReach(U.h, m_Turn);
		const bool canReach = (ownReach > 0.0f) && IsEnemyOf(team, U.target) &&
			(DistanceXZ(pos, PositionOf(U.target)) < ownReach * 0.95f);
		if(!canReach && (U.orderCmd == CMD_NONE))
		{
			const Handle nearFoe = ThreatNear(team, pos, kSELF_DEFENSE);
			if((nearFoe != 0) && (nearFoe != U.target))
			{
				U.state = STATE_RESPOND;
				U.respondPost = 0;
				U.respondBase = false;
				GiveAttack(u, nearFoe);
				return;
			}
			if((m_Turn - U.movedTurn) > 3 * TPS)
			{
				U.state = STATE_PATROL;
				U.target = 0;
				U.respondPost = 0;
				U.respondBase = false;
				U.nextPatrol = 0;
			}
			else
				return;
		}
		else
			return;
	}

	if(U.state == STATE_PATROL)
	{
		const Handle nearFoe = ThreatNear(team, pos, kSELF_DEFENSE);
		if(nearFoe != 0)
		{
			const Vector at = Home(U, V);
			U.state = STATE_RESPOND;
			U.respondPost = ((U.role != ROLE_PICKET) && (DistanceXZ(PositionOf(nearFoe), at) < kPOST_LEASH)) ? U.post : 0;
			U.respondBase = false;
			GiveAttack(u, nearFoe);
			return;
		}
	}

	if(U.state == STATE_PATROL && U.orderCmd == CMD_GO && GetCurrentCommand(U.h) == CMD_GO)
	{
		const Vector ordered = OnGround(U.orderX,U.orderZ);
		const bool rear = U.role == ROLE_PICKET && V.hasBase &&
			(ordered.x-V.basePos.x)*V.enemyDir.x+(ordered.z-V.basePos.z)*V.enemyDir.z < 0;
		if(rear || !DefenseArea().Inside(ordered) || !CraftTravelGround(pos,ordered))
		{
			U.nextPatrol = 0;
			Patrol(u,V,TPS);
			return;
		}
	}

	// Responding: keep at it while the enemy is alive and near what it
	// defends (or within self-defense range); then the next enemy there,
	// else back to the post.
	if(U.state == STATE_RESPOND)
	{
		const Handle defended = ((U.respondPost != 0) && IsAround(U.respondPost)) ? U.respondPost : 0;
		const Vector at = U.respondBase ? V.basePos : ((defended != 0) ? PositionOf(defended) : Home(U, V));
		// A post is shot from the attacker's weapon range, often past kLEASH:
		// the guard has to reach it, not turn back halfway.
		const float leash = U.respondBase ? kBASE_LEASH : ((defended != 0) ? kPOST_LEASH : kLEASH);
		// Reinforcements can start far from a moving scavenger. Keep the
		// attacker's leash to that scavenger without cancelling the approach.
		const bool mobile = (defended != 0) && (RoamerIndex(V, defended) >= 0);
		const float dTarget = IsEnemyOf(team, U.target) ? DistanceXZ(PositionOf(U.target), pos) : 1.0e6f;
		const bool keep = IsEnemyOf(team, U.target) &&
			(((DistanceXZ(PositionOf(U.target), at) < leash) && (mobile || (DistanceXZ(pos, at) < leash + 100.0f))) || (dTarget < kSELF_DEFENSE));
		if(keep)
		{
			if(m_Turn >= U.flankUntil)
			{
				Vector flankPos;
				if(UnblockLineOfFire(U.h, U.target, flankPos))
				{
					GiveGoto(u, flankPos);
					U.flankUntil = m_Turn + 2 * TPS;
					return;
				}
				if((GetCurrentCommand(U.h) != CMD_ATTACK) && !(U.orderWho == U.target && EngineStepNear(U)))
					GiveAttack(u, U.target);
			}
			return;
		}
		// The second attacker at a post: the close band first, then the same
		// alarm the sweep uses, else the guard is back on patrol.
		Handle next = U.respondBase ? ((V.numBaseFoes > 0) ? V.baseFoes[0] : 0) : ThreatNear(team, at, kPOST_THREAT);
		if((next == 0) && !U.respondBase && (defended != 0))
			next = PostAlarm(team, at);
		if(next != 0)
		{
			GiveAttack(u, next);
			return;
		}
		U.state = STATE_PATROL;
		U.target = 0;
		U.respondPost = 0;
		U.respondBase = false;
		U.nextPatrol = 0;
		U.orderCmd = CMD_NONE;
	}

	// Raiding: abort if what it defends is attacked, if enemy fighters/guns
	// appear near the raid target, or if an enemy fighter intercepts us on
	// the way.
	if(U.state == STATE_STRIKE)
	{
		const int p = PostIndex(V, U.post);
		const int r = RoamerIndex(V, U.post);
		const bool baseAttacked = V.numBaseFoes > 0;
		// Every raider comes home while the base is attacked, not only pickets:
		// the raiders are part of the half of the force the base relies on.
		const bool home = ((p >= 0) && (V.posts[p].threat != 0)) || ((r >= 0) && (V.roamerThreat[r] != 0)) ||
			baseAttacked;
		const Vector at = Home(U, V);
		// If an enemy fighter is right next to us during a raid, engage it
		// (or abort if the raid target is now defended by turrets/fighters).
		if(!home && IsEnemyOf(team, U.target))
		{
			const Vector tpos = PositionOf(U.target);
			if(EnemyNear(team, pos, 155.0f))
			{
				const Handle fighter = ThreatNear(team, pos, 155.0f);
				if((fighter != 0) && (fighter != U.target))
				{
					U.state = STATE_RESPOND;
					U.respondPost = 0;
					U.respondBase = false;
					GiveAttack(u, fighter);
					return;
				}
			}
			const bool targetGuarded = EnemyNear(team, tpos, kSOFT_GUARD_RADIUS) || NearEnemyBase(team, tpos, 280.0f);
			if(!targetGuarded && (DistanceXZ(tpos, at) < U.strikeLeash))
			{
				if((GetCurrentCommand(U.h) != CMD_ATTACK) && !(U.orderWho == U.target && EngineStepNear(U)))
					GiveAttack(u, U.target);
				return;
			}
		}
		VrvLog("Defend: unit %d raid over (%s)", U.h, baseAttacked ? "the base is attacked" :
			(home ? "its post is attacked" : "target gone or defended"));
		U.state = STATE_PATROL;
		U.target = 0;
		U.nextPatrol = 0;
		U.orderCmd = CMD_NONE;
	}

	// While patrolling or driving to a post, never blindly drive past an
	// enemy combat craft within close range.
	if(EnemyNear(team, pos, 135.0f))
	{
		for(int i = 0; i < m_NumFoes; ++i)
		{
			const Foe &f = m_Foe[i];
			if(!f.soft && (f.team != team) && !IsTeamAllied(team, f.team) && (DistanceXZ(f.pos, pos) < 135.0f))
			{
				U.state = STATE_RESPOND;
				U.respondPost = 0;
				U.respondBase = false;
				GiveAttack(u, f.h);
				return;
			}
		}
	}

	if(U.role == ROLE_ESCORT)
	{
		const int r = RoamerIndex(V, U.post);
		if(r < 0)
			return; // reassigned at the next assignment
		if(V.roamerThreat[r] != 0)
		{
			U.state = STATE_RESPOND;
			U.respondPost = U.post;
			U.respondBase = false;
			GiveAttack(u, V.roamerThreat[r]);
			return;
		}
		// An attacked post close by.
		for(int p = 0; p < V.numPosts; ++p)
		{
			if((V.posts[p].threat != 0) && (DistanceXZ(pos, V.posts[p].pos) < kESCORT_HELP))
			{
				U.state = STATE_RESPOND;
				U.respondPost = V.posts[p].h;
				U.respondBase = false;
				GiveAttack(u, V.posts[p].threat);
				return;
			}
		}
		// Left behind (or stuck): drive after the scavenger, then guard it.
		const int command = GetCurrentCommand(U.h);
		if(DistanceXZ(pos, V.roamerPos[r]) > kESCORT_CHASE)
		{
			const bool chasing = (command == CMD_GO) && (U.orderCmd == CMD_GO) &&
				(fabsf(V.roamerPos[r].x - U.orderX) < 40.0f) && (fabsf(V.roamerPos[r].z - U.orderZ) < 40.0f);
			if(!chasing || ((m_Turn - U.movedTurn) > kSTUCK_SECONDS * TPS))
			{
				Vector goal;
				if(CraftGround(pos, V.roamerPos[r], goal))
					GiveGoto(u, goal);
				else
				{
					Stop(U.h, kPLAYER_PRIORITY);
					U.orderCmd = CMD_NONE;
				}
			}
			return;
		}
		const Handle who = GetCurrentWho(U.h);
		const bool guarding = ((command == CMD_DEFEND) || (command == CMD_FOLLOW)) && (U.orderCmd == CMD_DEFEND) &&
			(U.orderWho == U.post) && ((who == 0) || (who == U.post));
		if(!guarding)
			GiveDefend(u, U.post);
		return;
	}

	// Stuck on its way: choose another ground point, never launch into a wall.
	if((GetCurrentCommand(U.h) == CMD_GO) && (U.orderCmd == CMD_GO) && ((m_Turn - U.movedTurn) > kSTUCK_SECONDS * TPS))
	{
		VrvLog("Defend: unit %d stuck, new patrol point", U.h);
		U.movedTurn = m_Turn;
		U.nextPatrol = 0;
	}
	Patrol(u, V, TPS);
}

// An attacked post away from the base: its own guards, then the nearest
// combat units on any job, a third of all, go for the attacker. An escort
// stays with a threatened scavenger and pickets stay while the base itself
// is attacked; a unit already fighting somewhere else stays there.
bool UnitDefense::CanHelpPost(const Unit &U, const TeamView &V) const
{
	if(!U.job || (U.h == 0) || ((U.role == ROLE_SECURE) || (U.role == ROLE_BASE)) || (U.state == STATE_RESPOND) || (U.state == STATE_REPAIR))
		return false;
	if(U.role == ROLE_ESCORT)
	{
		const int r = RoamerIndex(V, U.post);
		if((r >= 0) && (V.roamerThreat[r] != 0))
			return false;
	}
	return !((U.role == ROLE_PICKET) && (V.numBaseFoes > 0));
}

// An attacked post or mobile scavenger: its own guards and the nearest
// combat units, a third of all, go for the attacker. Existing local responses
// count toward a scavenger's help, even if they started as self-defense.
// A post at the base usually belongs to DefendBase;
// only when the base's own foe list has nothing does it get this help, so one
// enemy at an extractor is never left burning while the guards stand by.
void UnitDefense::HelpPosts(int Team, const TeamView &V, int Members)
{
	const int need = (Members + 2) / 3;
	for(int p = 0; p < V.numPosts + V.numRoamers; ++p)
	{
		const bool mobile = p >= V.numPosts;
		Post post = {};
		if(mobile)
		{
			const int r = p - V.numPosts;
			post.h = V.roamers[r];
			post.pos = V.roamerPos[r];
			post.threat = V.roamerThreat[r];
		}
		else
			post = V.posts[p];
		if(post.threat == 0)
			continue;
		if(post.atBase && (V.numBaseFoes > 0))
			continue;
		int responding = 0;
		for(int u = 0; u < m_NumUnits; ++u)
		{
			Unit &U = m_Unit[u];
			if(!U.job || (U.h == 0) || (GetTeamNum(U.h) != Team))
				continue;
			if((U.state == STATE_RESPOND) && ((U.respondPost == post.h) ||
				(mobile && (U.role != ROLE_SECURE) && (U.role != ROLE_BASE) && IsEnemyOf(Team, U.target) &&
				 (DistanceXZ(PositionOf(U.target), post.pos) < kROAMER_THREAT) &&
				 (DistanceXZ(PositionOf(U.h), post.pos) < kPOST_LEASH))))
			{
				++responding;
				continue;
			}
			// Its own escort answers here before selecting reinforcements, so
			// CanHelpPost's protection of a threatened escort does not hide it.
			const bool ownEscort = mobile && (U.role == ROLE_ESCORT) && (U.post == post.h) &&
				(U.state != STATE_RESPOND) && (U.state != STATE_REPAIR);
			if(!ownEscort && !CanHelpPost(U, V))
				continue;
			if(U.post == post.h)
			{
				U.state = STATE_RESPOND;
				U.respondPost = post.h;
				U.respondBase = false;
				U.target = post.threat;
				GiveAttack(u, post.threat);
				++responding;
			}
		}
		while(responding < need)
		{
			int pick = -1;
			float pickDist = 0.0f;
			for(int u = 0; u < m_NumUnits; ++u)
			{
				const Unit &U = m_Unit[u];
				if((U.h == 0) || (GetTeamNum(U.h) != Team) || !CanHelpPost(U, V))
					continue;
				const float d = DistanceXZ(PositionOf(U.h), post.pos);
				// Equal distance: the craft's own place decides, so both peers
				// send the same one to the post.
				if((pick < 0) || (d < pickDist) ||
					((d == pickDist) && (CompareCraftPlace(U.h, m_Unit[pick].h) < 0)))
				{
					pick = u;
					pickDist = d;
				}
			}
			if(pick < 0)
				break;
			Unit &U = m_Unit[pick];
			U.state = STATE_RESPOND;
			U.respondPost = post.h;
			U.respondBase = false;
			U.target = post.threat;
			GiveAttack(pick, post.threat);
			++responding;
			VrvLog("Defend: unit %d helps %s %d at (%.0f, %.0f)", U.h,
				mobile ? "mobile scavenger" : "the post", post.h, post.pos.x, post.pos.z);
		}
	}
}

// An attack on the base: two defenders per attacker go for it, pickets
// first, then the nearest others on patrol; at most two thirds of all.
void UnitDefense::DefendBase(int Team, const TeamView &V, int Members)
{
	if(!V.hasBase || (V.numBaseFoes == 0))
		return;
	int responding = 0;
	for(int u = 0; u < m_NumUnits; ++u)
	{
		const Unit &U = m_Unit[u];
		if(U.job && (U.h != 0) && (GetTeamNum(U.h) == Team) && (U.state == STATE_RESPOND) && U.respondBase)
			++responding;
	}
	int need = 2 * V.numBaseFoes;
	const int cap = (2 * Members + 2) / 3;
	if(need > cap)
		need = cap;
	while(responding < need)
	{
		int pick = -1;
		float pickScore = 0.0f;
		for(int u = 0; u < m_NumUnits; ++u)
		{
			const Unit &U = m_Unit[u];
			if(!U.job || ((U.role == ROLE_SECURE) || (U.role == ROLE_BASE)) || (U.h == 0) || (GetTeamNum(U.h) != Team) || (U.state != STATE_PATROL))
				continue;
			const float score = DistanceXZ(PositionOf(U.h), V.basePos) - ((U.role == ROLE_PICKET) ? 100000.0f : 0.0f);
			if((pick < 0) || (score < pickScore) ||
				((score == pickScore) && (CompareCraftPlace(U.h, m_Unit[pick].h) < 0)))
			{
				pick = u;
				pickScore = score;
			}
		}
		if(pick < 0)
			break;
		Unit &U = m_Unit[pick];
		U.state = STATE_RESPOND;
		U.respondBase = true;
		U.respondPost = 0;
		GiveAttack(pick, V.baseFoes[responding % V.numBaseFoes]);
		VrvLog("Defend: unit %d intercepts %d at the base", U.h, U.target);
		++responding;
	}
}

// --------------------------------------------------------------------------
// Defend Pools

int UnitDefense::BaseFortifications(int Team, const Vector &Home, float Radius) const
{
	int count = 0;
	for(int g = 0; g < m_NumGuns; ++g)
	{
		const Handle h = m_Gun[g].h;
		if(!h || !IsAround(h) || !IsAlive2(h) || !IsPowered(h) || DistanceXZ(Home,PositionOf(h)) > Radius) continue;
		const int owner = GetTeamNum(h);
		if(owner != Team && !IsTeamAllied(Team,owner)) continue;
		char cls[64] = ""; GetObjInfo(h,Get_GOClass,cls);
		if(IsClass(cls,"CLASS_TURRET") && TerrainView(PositionOf(h),Home)) ++count;
	}
	return count;
}

// The base objects of a team: a recycler (also while it is still the
// vehicle), else a factory.
bool UnitDefense::IsBaseClass(const char *ObjClass) const
{
	return IsClass(ObjClass, "CLASS_RECYCLER") || IsClass(ObjClass, "CLASS_RECYCLERVEHICLE") ||
		IsClass(ObjClass, "CLASS_FACTORY");
}

// The engine's team slot is the authority, but it is filled only once the
// base object is registered: an order in that same tick finds it empty. Then
// scan the live owned objects, nearest to Near first. A baseless Thug uses
// a living allied base; an owned base always wins over that fallback.
Handle UnitDefense::BaseAnchor(int Team, const Vector &Near) const
{
	if(Team <= 0 || Team >= MAX_TEAMS) return 0;
	static const int slots[] = { DLL_TEAM_SLOT_RECYCLER, DLL_TEAM_SLOT_FACTORY };
	for(int s = 0; s < 2; ++s)
	{
		const Handle h = GetObjectByTeamSlot(Team, slots[s]);
		if((h != 0) && IsAround(h) && IsAlive2(h) && (GetTeamNum(h) == Team))
			return h;
	}
	std::vector<Handle> handles;
	if(!vrv::worldindex::CopyHandles(handles, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); }))
		return 0;
	const size_t count = handles.size();
	Handle recycler = 0, factory = 0;
	float recyclerDist = 1.0e30f, factoryDist = 1.0e30f;
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		if((h == 0) || !IsAround(h) || !IsAlive2(h) || (GetTeamNum(h) != Team))
			continue;
		char objClass[64] = "";
		GetObjInfo(h, Get_GOClass, objClass);
		if(!IsBaseClass(objClass))
			continue;
		const float d = DistanceXZ(PositionOf(h), Near);
		const bool recy = IsClass(objClass, "CLASS_RECYCLER") || IsClass(objClass, "CLASS_RECYCLERVEHICLE");
		if(recy ? (d < recyclerDist) : (d < factoryDist))
		{
			if(recy) { recycler = h; recyclerDist = d; }
			else { factory = h; factoryDist = d; }
		}
	}
	if(recycler || factory) return recycler ? recycler : factory;
	for(int s = 0; s < 2; ++s)
	{
		Handle best = 0;
		float nearest = 1.0e30f;
		for(int t = 1; t < MAX_TEAMS; ++t)
		{
			if(t == Team || !IsTeamAllied(Team,t)) continue;
			const Handle h = GetObjectByTeamSlot(t,slots[s]);
			if(!h || !IsAround(h) || !IsAlive2(h) || GetTeamNum(h) != t) continue;
			const float distance = DistanceXZ(PositionOf(h),Near);
			if(distance < nearest) {best=h;nearest=distance;}
		}
		if(best) return best;
	}
	// The commander's base can also be awaiting native slot registration.
	int recyclerTeam = MAX_TEAMS, factoryTeam = MAX_TEAMS;
	for(Handle h : handles)
	{
		if(!h || !IsAround(h) || !IsAlive2(h)) continue;
		const int owner = GetTeamNum(h);
		if(owner <= 0 || owner >= MAX_TEAMS || owner == Team || !IsTeamAllied(Team,owner)) continue;
		char cls[64] = ""; GetObjInfo(h,Get_GOClass,cls);
		if(!IsBaseClass(cls)) continue;
		const bool recy = IsClass(cls,"CLASS_RECYCLER") || IsClass(cls,"CLASS_RECYCLERVEHICLE");
		const float distance = DistanceXZ(PositionOf(h),Near);
		float &nearest = recy ? recyclerDist : factoryDist;
		int &bestTeam = recy ? recyclerTeam : factoryTeam;
		if(distance < nearest || (distance == nearest && owner < bestTeam))
		{
			(recy ? recycler : factory) = h;
			nearest = distance; bestTeam = owner;
		}
	}
	return recycler ? recycler : factory;
}

// Prefer a living recycler (including its vehicle form) for each enemy
// team, falling back to its factory. Destroyed and allied slots are ignored.
Handle UnitDefense::EnemyBase(int Team, const Vector &Where) const
{
	Handle best = 0;
	float nearest = 1.0e30f;
	for(int team = 1; team < MAX_TEAMS; ++team)
	{
		if(team == Team || IsTeamAllied(Team,team)) continue;
		Handle base = GetObjectByTeamSlot(team,DLL_TEAM_SLOT_RECYCLER);
		if(!base || !IsAround(base) || !IsAlive2(base) || GetTeamNum(base) != team)
			base = GetObjectByTeamSlot(team,DLL_TEAM_SLOT_FACTORY);
		if(!base || !IsAround(base) || !IsAlive2(base) || GetTeamNum(base) != team) continue;
		const float distance = DistanceXZ(Where,PositionOf(base));
		if(distance < nearest) { best = base; nearest = distance; }
	}
	return best;
}

// Face a living enemy base; with no hostile producer, face into the map.
Vector UnitDefense::EnemySide(int Team, const Vector &Pool) const
{
	const Handle base = EnemyBase(Team,Pool);
	const DefenseArea area;
	Vector target = base ? PositionOf(base) :
		Vector(0.5f*(area.minX+area.maxX),0,0.5f*(area.minZ+area.maxZ));
	const float distance = DistanceXZ(Pool,target);
	if(distance < 1.0f) return Vector(0,0,1);
	return Vector((target.x-Pool.x)/distance,0,(target.z-Pool.z)/distance);
}

// A nearby tower only replaces a mobile guard when it can actually cover
// the extractor: alive, powered, allied, within weapon reach and in view.
int UnitDefense::PoolFortifications(int Team, const Vector &Center) const
{
	int count = 0;
	for(int g = 0; g < m_NumGuns; ++g)
	{
		const Handle h = m_Gun[g].h;
		if(!h || !IsAround(h) || !IsAlive2(h) || !IsPowered(h) || !IsBuilding(h)) continue;
		const int owner = GetTeamNum(h);
		if(owner != Team && !IsTeamAllied(Team,owner)) continue;
		char cls[64] = ""; GetObjInfo(h,Get_GOClass,cls);
		if(!IsClass(cls,"CLASS_TURRET")) continue;
		const Vector pos = PositionOf(h);
		float reach = WeaponReach(h,m_Turn);
		if(reach <= 0.0f) reach = 260.0f;
		if(DistanceXZ(pos,Center) <= reach && TerrainView(pos,Center)) ++count;
	}
	return count;
}
// Turrets of Team that just got "Defend Pools": each to the deployed
// scavenger or extractor without covering structures first, then the least
// defense (nearby deployed turrets and turrets on their way there; the
// turrets being ordered do not count where they stand), the nearest
// turret-pool pair first; the one nearest the recycler (the base pool) left
// out.
void UnitDefense::StartTurrets(int Team)
{
	std::vector<int> fresh((size_t)m_NumTurrets);
	int numFresh = 0;
	for(int t = 0; t < m_NumTurrets; ++t)
	{
		const Handle h = m_Turret[t].h;
		if((h == 0) || !IsAround(h) || (GetTeamNum(h) != Team) || (GetCurrentCommand(h) != CMD_HUNT))
			continue;
		if(((m_Turret[t].job == TURRET_SECURE_MOVING) || (m_Turret[t].job == TURRET_BASE_MOVING) ||
			(m_Turret[t].job == TURRET_RING_MOVING)) &&
			((m_Turn - m_Turret[t].started) <= kHOLD_GRACE_SECONDS * m_TPS))
			continue;
		if(IsDeployed(h) && (m_Turret[t].job == TURRET_SECURE_ON_STATION || m_Turret[t].job == TURRET_BASE_ON_STATION ||
			m_Turret[t].job == TURRET_RING_ON_STATION))
			continue; // Native deployment may leave Hunt visible; explicit role orders cancel the job first.
		fresh[numFresh++] = t;
	}
	if(numFresh == 0)
		return;
	// A partial share holds the remainder in place. Prefer mobile turrets;
	// 100% has no hidden reserve. Keep their existing posts/orders intact.
	// Between equals the craft's synchronized place decides, so the reserve
	// kept back is the same on every peer.
	std::stable_sort(fresh.begin(), fresh.begin() + numFresh, [this](int a, int b) {
		const bool da = IsDeployed(m_Turret[a].h), db = IsDeployed(m_Turret[b].h);
		if(da != db) return !da;
		return CompareCraftPlace(m_Turret[a].h, m_Turret[b].h) < 0;
	});
	const int configuredShare=vrv::orders::TeamValue(Team,21,m_TurretDefendShare);
	const int share = configuredShare>=10 && configuredShare<=100 ? configuredShare : 100;
	const int dispatched = (numFresh * share + 99) / 100;
	for(int i = dispatched; i < numFresh; ++i)
		if(m_Turret[fresh[i]].job == TURRET_NONE) Stop(m_Turret[fresh[i]].h, kPLAYER_PRIORITY);
	numFresh = dispatched;
	for(int i = 0; i < numFresh; ++i)
		m_Turret[fresh[i]].job = TURRET_NONE;
	Scan();

	static Post posts[MAX_POSTS];
	const int numPosts = CollectPosts(Team, posts, MAX_POSTS, true);

	// The base pool: the post nearest the recycler (else the factory).
	Handle base = BaseAnchor(Team, PositionOf(m_Turret[fresh[0]].h));
	int basePost = -1;
	if(base != 0)
	{
		const Vector bpos = PositionOf(base);
		float bestDist = 1.0e30f;
		for(int p = 0; p < numPosts; ++p)
		{
			const float d = DistanceXZ(posts[p].pos, bpos);
			if((d < bestDist) && (d <= kBASE_RADIUS))
			{
				bestDist = d;
				basePost = p;
			}
		}
	}
	VrvLog("Defend Pools: team %d, %d turret(s), %d deployed pool(s), base pool %d", Team, numFresh, numPosts, basePost);
	if(numPosts - ((basePost >= 0) ? 1 : 0) <= 0)
	{
		for(int i = 0; i < numFresh; ++i)
			Stop(m_Turret[fresh[i]].h, kPLAYER_PRIORITY);
		// Native Hunt may arrive automatically on starting/built turrets.
		// No outlying extractor is normal here; keep it in the log above.
		return;
	}

	// Defense per pool before the new orders.
	int defense[MAX_POSTS], towers[MAX_POSTS];
	for(int c = 0; c < numPosts; ++c)
	{
		towers[c] = PoolFortifications(Team,posts[c].pos);
		defense[c] = 2*towers[c];
		if(c == basePost)
			continue;
		for(int g = 0; g < m_NumGuns; ++g)
		{
			const Gun &gun = m_Gun[g];
			if(!IsAround(gun.h) || !IsAlive2(gun.h) || IsBuilding(gun.h) ||
				((GetTeamNum(gun.h) != Team) && !IsTeamAllied(Team,GetTeamNum(gun.h))) ||
				!IsDeployed(gun.h) || (DistanceXZ(gun.pos, posts[c].pos) > kPOOL_DEFENSE_RADIUS))
				continue;
			bool ordered = false;
			for(int i = 0; (i < numFresh) && !ordered; ++i)
				ordered = (m_Turret[fresh[i]].h == gun.h);
			// One on its way somewhere else counts there, below.
			int k = 0;
			while((k < m_NumTurrets) && (m_Turret[k].h != gun.h))
				++k;
			const bool moving = (k < m_NumTurrets) && ((m_Turret[k].job == TURRET_MOVING) || (m_Turret[k].job == TURRET_SECURE_MOVING));
			const bool elsewhere = moving && (m_Turret[k].pool != posts[c].h);
			if(!ordered && !elsewhere)
				++defense[c];
		}
		for(int k = 0; k < m_NumTurrets; ++k)
		{
			const Turret &o = m_Turret[k];
			if(((o.job != TURRET_MOVING) && (o.job != TURRET_SECURE_MOVING)) || (o.pool != posts[c].h) || (o.h == 0) || !IsAround(o.h))
				continue;
			if(DistanceXZ(PositionOf(o.h), posts[c].pos) > kPOOL_DEFENSE_RADIUS)
				++defense[c];
		}
	}

	std::vector<bool> done((size_t)numFresh, false);
	for(int step = 0; step < numFresh; ++step)
	{
		// The least defended pool, and the nearest of the turrets left to it.
		int best = -1, bestTurret = -1;
		float bestDist = 0.0f;
		for(int c = 0; c < numPosts; ++c)
		{
			if(c == basePost)
				continue;
			// Fixed defenses already hold this pool. Spend the mobile force
			// on pools without structures before adding to a fortified one.
			if((best >= 0) && ((towers[c] > 0 && towers[best] == 0) ||
				((towers[c] > 0) == (towers[best] > 0) && defense[c] > defense[best])))
				continue;
			for(int i = 0; i < numFresh; ++i)
			{
				if(done[i])
					continue;
				const float d = DistanceXZ(PositionOf(m_Turret[fresh[i]].h), posts[c].pos);
				if((best < 0) || (towers[c] == 0 && towers[best] > 0) ||
					((towers[c] > 0) == (towers[best] > 0) &&
						(defense[c] < defense[best] || (defense[c] == defense[best] && d < bestDist))))
				{
					best = c;
					bestTurret = i;
					bestDist = d;
				}
			}
		}
		if((best < 0) || (bestTurret < 0))
			break;
		done[bestTurret] = true;
		if(SendToPoolPlace(fresh[bestTurret], posts[best].h, posts[best].pos, defense[best], Team))
			++defense[best];
	}
}

// A Defend Pools turret to the first free place at a pool: no turret on its
// way to it and no turret or tower standing on it. False (and the turret
// stopped) when the place is no ground to stand on.
bool UnitDefense::SendToPoolPlace(int t, Handle Pool, const Vector &Center, int Count, int Team)
{
	Turret &T = m_Turret[t];
	const Vector dir = EnemySide(Team, Center);
	int slot = 0;
	for(; slot < kNUM_SLOTS; ++slot)
	{
		bool used = false;
		for(int k = 0; (k < m_NumTurrets) && !used; ++k)
			used = (m_Turret[k].job != TURRET_NONE) && (m_Turret[k].pool == Pool) && ((m_Turret[k].slot % kNUM_SLOTS) == slot) &&
				(m_Turret[k].h != 0) && IsAround(m_Turret[k].h) && (k != t);
		const float sa = sinf(kSLOT_ANGLES[slot] * 0.017453293f), ca = cosf(kSLOT_ANGLES[slot] * 0.017453293f);
		const Vector place(Center.x + (dir.x * ca - dir.z * sa) * kSTATION_DISTANCE, 0.0f,
			Center.z + (dir.x * sa + dir.z * ca) * kSTATION_DISTANCE);
		for(int g = 0; (g < m_NumGuns) && !used; ++g)
			used = (m_Gun[g].h != T.h) && (DistanceXZ(m_Gun[g].pos, place) < kPLACE_TAKEN);
		if(!used)
			break;
	}
	if(slot >= kNUM_SLOTS)
		slot = Count % kNUM_SLOTS;

	const float a = kSLOT_ANGLES[slot] * 0.017453293f;
	const float ca = cosf(a), sa = sinf(a);
	const float rx = dir.x * ca - dir.z * sa;
	const float rz = dir.x * sa + dir.z * ca;
	Vector safePlace;
	if(!DefenseGround(PositionOf(T.h), OnGround(Center.x + rx * kSTATION_DISTANCE, Center.z + rz * kSTATION_DISTANCE), safePlace))
	{
		Stop(T.h, kPLAYER_PRIORITY);
		T.job = TURRET_NONE;
		return false;
	}
	T.job = TURRET_MOVING;
	T.pool = Pool;
	T.slot = slot;
	T.x = safePlace.x;
	T.z = safePlace.z;
	T.viaX = 0.0f;
	T.viaZ = 0.0f;
	T.started = m_Turn;
	T.deployOrdered = 0;
	T.shotSeen = GetLastEnemyShot(T.h);
	T.fight = 0;
	T.fightStarted = 0;
	// A deployed turret packs up for a Go To by itself (an undeploy
	// order leaves it standing deployed).
	Goto(T.h, OnGround(T.x, T.z), kPLAYER_PRIORITY);
	T.orderCmd = CMD_GO;
	VrvLog("Defend Pools: team %d turret %d -> pool at (%.0f, %.0f) (defense %d), place %d at (%.0f, %.0f)", Team, T.h,
		Center.x, Center.z, Count, slot, T.x, T.z);
	return true;
}

// Working towers make mobile guards spare when other pools lack structures.
// The spare ones (those not yet deployed first) move to the pool that needs them most:
// the least defended safe pool, the one nearest the enemy among equals.
void UnitDefense::RebalancePoolTurrets(int Team)
{
	static Post posts[MAX_POSTS];
	const int numPosts = CollectPosts(Team, posts, MAX_POSTS, true);
	if(numPosts < 2)
		return;
	int towers[MAX_POSTS], turrets[MAX_POSTS], defense[MAX_POSTS];
	const Handle base = BaseAnchor(Team, posts[0].pos);
	const Vector basePos = (base != 0) ? PositionOf(base) : Vector(1.0e9f, 0.0f, 1.0e9f);
	for(int c = 0; c < numPosts; ++c)
	{
		towers[c] = PoolFortifications(Team,posts[c].pos);
		turrets[c] = 0;
		for(int k = 0; k < m_NumTurrets; ++k)
			if(((m_Turret[k].job == TURRET_MOVING) || (m_Turret[k].job == TURRET_ON_STATION)) && (m_Turret[k].pool == posts[c].h) &&
				(m_Turret[k].h != 0) && IsAround(m_Turret[k].h) && (GetTeamNum(m_Turret[k].h) == Team))
				++turrets[c];
		defense[c] = 2 * towers[c] + turrets[c];
	}
	for(int c = 0; c < numPosts; ++c)
	{
		if(towers[c] == 0)
			continue;
		if(PostAlarm(Team,posts[c].pos) != 0)
			continue; // Do not pull support from a pool currently under attack.
		int spare = turrets[c];
		// Those still on their way or not deployed go first.
		for(int pass = 0; (pass < 2) && (spare > 0); ++pass)
			for(int k = 0; (k < m_NumTurrets) && (spare > 0); ++k)
			{
				Turret &T = m_Turret[k];
				if((T.pool != posts[c].h) || (T.h == 0) || !IsAround(T.h) || (GetTeamNum(T.h) != Team) ||
					((T.job != TURRET_MOVING) && (T.job != TURRET_ON_STATION)))
					continue;
				const bool settled = (T.job == TURRET_ON_STATION) && IsDeployed(T.h);
				if((pass == 0) == settled)
					continue;
				if((m_Turn - T.started) < 30 * m_TPS)
					continue; // just placed: give it time
				// The pool that needs it most, safe, toward the enemy.
				int best = -1;
				float bestScore = 1.0e30f;
				for(int d = 0; d < numPosts; ++d)
				{
					if((d == c) || (DistanceXZ(posts[d].pos, basePos) <= kBASE_RADIUS))
						continue;
					if(towers[d] > 0)
						continue;
					if(NearEnemyBase(Team, posts[d].pos, 400.0f) || EnemyNear(Team, posts[d].pos, 150.0f))
						continue;
					const Vector side = EnemySide(Team, posts[d].pos);
					// Toward the enemy: along the enemy direction from this pool.
					const float forward = (posts[d].pos.x - posts[c].pos.x) * side.x + (posts[d].pos.z - posts[c].pos.z) * side.z;
					const float score = (float)defense[d] * 1000.0f - forward * 0.5f +
						DistanceXZ(PositionOf(T.h), posts[d].pos) * 0.2f;
					if(score < bestScore)
					{
						bestScore = score;
						best = d;
					}
				}
				if(best < 0)
					continue; // another turret may have a reachable destination
				VrvLog("Defend Pools: team %d pool at (%.0f, %.0f) has %d tower(s), turret %d moves on", Team,
					posts[c].pos.x, posts[c].pos.z, towers[c], T.h);
				if(SendToPoolPlace(k, posts[best].h, posts[best].pos, defense[best], Team))
				{
					--turrets[c];
					--defense[c];
					++turrets[best];
					++defense[best];
					--spare;
				}
			}
	}
}

// Aggressive Secure Pools closes the enemy base instead of visiting its
// pools: every live enemy base gets a ring of kRING_POSTS posts just outside
// its own guns' reach, and the turrets take one post each in canonical order,
// so the spread around the base stays even whatever order the peers
// registered the craft in. A post watches the base or its local exit sector.
// Turrets left over after the ring go on to
// the pools (StartSecureTurrets below), so the pools are the second priority.
int UnitDefense::SecureNavTier(int Team, Handle Nav) const
{
	if(!IsAround(Nav) || GetTeamNum(Nav) != Team || Nav == m_BaseNav[Team]) return 3;
	char cls[64] = ""; GetObjInfo(Nav, Get_GOClass, cls);
	if(!IsClass(cls,"CLASS_NAVBEACON")) return 3;
	const Vector pos = PositionOf(Nav);
	if(!DefenseArea().Inside(pos) || TerrainIsWater(pos.x,pos.z)) return 3;
	if(EnemyNear(Team,pos,400.0f) || NearEnemyBase(Team,pos,900.0f)) return 0;
	const Handle home = BaseAnchor(Team,pos), enemy = EnemyBase(Team,pos);
	if(home && enemy)
	{
		const Vector a=PositionOf(home), b=PositionOf(enemy);
		const float dx=b.x-a.x,dz=b.z-a.z,span=dx*dx+dz*dz;
		if(span>1 && (pos.x-a.x)*dx+(pos.z-a.z)*dz>0.55f*span) return 0;
	}
	// A quiet owned zone has no new securing work. Threatened home markers
	// still win above; friendly ownership alone never dismisses an attack.
	if(home && DistanceXZ(pos,PositionOf(home))<kBASE_RADIUS) return 2;
	for(int s=0;s<m_NumScavEntries;++s)
		if(m_ScavEntry[s].deployed && IsAround(m_ScavEntry[s].h) &&
			(m_ScavEntry[s].team==Team || IsTeamAllied(Team,m_ScavEntry[s].team)) &&
			DistanceXZ(pos,m_ScavEntry[s].pos)<kPOOL_DEFENSE_RADIUS) return 2;
	if(BaseFortifications(Team,pos,kPOOL_DEFENSE_RADIUS)>0) return 2;
	return 1;
}

bool UnitDefense::BetterSecureNav(int Team, Handle Nav) const
{
	const int current=SecureNavTier(Team,Nav);
	if(current>=2) return true;
	if(current==0) return false;
	std::vector<Handle> handles;
	if(!vrv::worldindex::CopyHandles(handles, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); })) return false;
	const size_t count = handles.size();
	for(size_t i=0;i<count;++i) if(SecureNavTier(Team,handles[i])<current) return true;
	return false;
}

Vector UnitDefense::SecureUnitCenter(const Unit &U) const
{
	const Vector pos=PositionOf(U.post);
	if(U.slot>=0) return pos;
	const int slot=std::min(8*kRING_POSTS-1,std::max(0,-1-U.slot));
	float reach=WeaponReach(U.post,m_Turn);
	// Leave room for the whole patrol circle, including its alternating
	// radius, rather than putting its centre just outside the gun envelope.
	const float radius=std::max(kRING_MIN,reach+kRING_REACH_MARGIN)+kPATROL_RADIUS+40.0f+65.0f*(slot/kRING_POSTS);
	const float angle=(slot%kRING_POSTS)*(6.28318531f/kRING_POSTS);
	return OnGround(pos.x+radius*sinf(angle),pos.z+radius*cosf(angle));
}

bool UnitDefense::BeginSecureUnit(int u, Handle Post, int Slot, const Vector &Center)
{
	Unit &U=m_Unit[u]; const Vector from=PositionOf(U.h);
	Vector goal,via;
	if(!CraftGround(from,Center,goal)) return false;
	const int team=GetTeamNum(U.h);
	const bool fixed=Slot<0 || Slot>=kSECURE_NAV_SLOT;
	// Admission and the next update must test the same objective. Otherwise
	// a nearby projected endpoint is accepted, then its original unsafe centre
	// is rejected and assigned again every second (seen 1167 times in the log).
	if(!SecurePoolSafe(team,Center,Center,Post,SECURE_AGGRESSIVE,true,fixed)) return false;
	if(!SecureRoute(team,from,goal,Post,via,SECURE_AGGRESSIVE,true))
	{
		// Native pathfinding can negotiate terrain; it cannot make a leg
		// through a hostile base or battery safe for an unsupported craft.
		if(!DefenseArea().LegInside(from,goal) || !SecurePoolSafe(team,from,goal,Post,SECURE_AGGRESSIVE,true,true)) return false;
		via=Vector(0,0,0);
	}
	const bool hasVia=via.x!=0 || via.z!=0;
	if(!SecurePoolSafe(team,from,hasVia?via:Center,Post,SECURE_AGGRESSIVE,true,fixed) ||
		(hasVia && !SecurePoolSafe(team,via,Center,Post,SECURE_AGGRESSIVE,true,fixed))) return false;
	if(U.job && U.role==ROLE_SECURE && U.post==Post && U.slot==Slot && U.state!=STATE_REPAIR &&
		U.orderCmd==CMD_GO && GetCurrentCommand(U.h)==CMD_GO &&
		DistanceXZ(Vector(U.orderX,0,U.orderZ),hasVia?via:goal)<12) return true;
	U.job=true; U.role=ROLE_SECURE; U.post=Post; U.slot=Slot;
	U.state=STATE_PATROL; U.target=U.respondPost=U.orderWho=0; U.respondBase=false;
	U.viaX=via.x; U.viaZ=via.z; U.nextPatrol=0; U.patrolStep=0;
	U.shotSeen=GetLastEnemyShot(U.h); U.startTurn=m_Turn;
	U.movedX=from.x; U.movedZ=from.z; U.movedTurn=m_Turn;
	U.repairRetry=U.repairSpot=U.repairStarted=U.flankUntil=0; U.repairDepot=false;
	GiveGoto(u,(via.x!=0 || via.z!=0)?via:goal);
	return true;
}

int UnitDefense::StartSecureNav(int Team, const int *Idx, int Count, char *Done, int Limit, bool Turrets)
{
	const int option=Turrets?0:2;
	if(!vrv::orders::TeamValue(Team,74+option,m_SecureNav[Team][option])) return 0;
	const bool nearFirst=vrv::orders::TeamValue(Team,75+option,m_SecureNav[Team][option+1])==1;
	std::vector<Handle> all,navs;
	if(!vrv::worldindex::CopyHandles(all, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); })) return 0;
	const size_t count = all.size();
	int tier=2;
	for(size_t i=0;i<count;++i)
	{
		const int next=SecureNavTier(Team,all[i]);
		if(next<tier) {tier=next;navs.clear();}
		if(next==tier && next<2) navs.push_back(all[i]);
	}
	std::sort(navs.begin(),navs.end(),[](Handle a,Handle b) {return CompareCraftPlace(a,b)<0;});
	std::vector<Handle> distinct;
	for(Handle nav:navs)
	{
		bool duplicate=false;
		for(Handle other:distinct) if(DistanceXZ(PositionOf(nav),PositionOf(other))<35.0f) {duplicate=true;break;}
		if(!duplicate) distinct.push_back(nav);
	}
	navs.swap(distinct);
	std::set<Handle> selected;
	for(int i=0;i<Count;++i) selected.insert(Turrets?m_Turret[Idx[i]].h:m_Unit[Idx[i]].h);
	std::vector<int> load(navs.size(),0);
	for(size_t n=0;n<navs.size();++n)
	{
		for(int t=0;t<m_NumTurrets;++t) if(m_Turret[t].job!=TURRET_NONE && IsAround(m_Turret[t].h) &&
			!selected.count(m_Turret[t].h) && (GetTeamNum(m_Turret[t].h)==Team || IsTeamAllied(Team,GetTeamNum(m_Turret[t].h))) &&
			DistanceXZ(Vector(m_Turret[t].x,0,m_Turret[t].z),PositionOf(navs[n]))<120.0f) ++load[n];
		for(int u=0;u<m_NumUnits;++u) if(m_Unit[u].job && m_Unit[u].role==ROLE_SECURE && IsAround(m_Unit[u].h) &&
			!selected.count(m_Unit[u].h) && (GetTeamNum(m_Unit[u].h)==Team || IsTeamAllied(Team,GetTeamNum(m_Unit[u].h))) &&
			IsAround(m_Unit[u].post) && DistanceXZ(SecureUnitCenter(m_Unit[u]),PositionOf(navs[n]))<120.0f) ++load[n];
	}
	const Handle player=GetPlayerHandle(Team),base=BaseAnchor(Team,Vector(0,0,0));
	const Vector origin=IsAround(player)?PositionOf(player):IsAround(base)?PositionOf(base):
		PositionOf(Turrets?m_Turret[Idx[0]].h:m_Unit[Idx[0]].h);
	int started=0;
	for(int i=0;i<Count && started<Limit;++i)
	{
		if(Done[i]) continue;
		const Handle h=Turrets?m_Turret[Idx[i]].h:m_Unit[Idx[i]].h;
		std::vector<bool> blocked(navs.size(),false);
		for(size_t attempt=0;attempt<navs.size();++attempt)
		{
			int best=-1;float bestDistance=0;
			for(size_t n=0;n<navs.size();++n)
			{
				if(blocked[n] || load[n]>=4) continue; // Surplus closes the wider enemy perimeter.
				const float distance=DistanceXZ(origin,PositionOf(navs[n]));
				if(best<0 || load[n]<load[best] || (load[n]==load[best] &&
					(nearFirst?distance<bestDistance:distance>bestDistance))) {best=(int)n;bestDistance=distance;}
			}
			if(best<0) break;
			blocked[best]=true;
			const Vector center=PositionOf(navs[best]);
			const float angle=1.57079633f*load[best];
			const Vector want=OnGround(center.x+38.0f*sinf(angle),center.z+38.0f*cosf(angle));
			if(Turrets)
			{
				Vector place,via;
				if(!SecureStation(Team,h,navs[best],want,place,via,SECURE_AGGRESSIVE)) continue;
				Turret &T=m_Turret[Idx[i]];
				T.job=TURRET_SECURE_MOVING; T.pool=navs[best];
				T.slot=kSECURE_NAV_SLOT+(SECURE_AGGRESSIVE+1)*kNUM_SLOTS+load[best];
				T.x=place.x;T.z=place.z;T.viaX=via.x;T.viaZ=via.z;
				T.started=m_Turn;T.deployOrdered=T.fight=T.fightStarted=0;
				T.repairSpot=T.repairStarted=T.repairDepot=0;T.shotSeen=GetLastEnemyShot(h);
				Goto(h,(via.x!=0 || via.z!=0)?via:place,kPLAYER_PRIORITY);T.orderCmd=CMD_GO;
			}
			else if(!BeginSecureUnit(Idx[i],navs[best],kSECURE_NAV_SLOT+load[best],want)) continue;
			++load[best];Done[i]=true;++started;
			VrvLog("Secure Pools: team %d %s %d -> Nav %d, coverage %d, %s first",Team,Turrets?"turret":"unit",h,navs[best],load[best],nearFirst?"near":"far");
			break;
		}
	}
	return started;
}

int UnitDefense::StartRingUnits(int Team, const int *Idx, int Count, char *Done)
{
	struct RingPost {Handle base;int slot,load;Vector pos;};
	std::vector<RingPost> posts;
	for(int team=1;team<MAX_TEAMS;++team)
	{
		if(team==Team || IsTeamAllied(Team,team)) continue;
		Handle base=LiveSlot(team,DLL_TEAM_SLOT_RECYCLER);
		if(!base) base=LiveSlot(team,DLL_TEAM_SLOT_FACTORY);
		if(!base) continue;
		for(int slot=0;slot<8*kRING_POSTS;++slot)
		{
			Unit sample={};sample.post=base;sample.slot=-1-slot;
			const Vector goal=SecureUnitCenter(sample);
			if(DistanceXZ(goal,PositionOf(base))>kRING_MAX || !DefenseArea().Inside(goal) ||
				!SecurePoolSafe(Team,goal,goal,0,SECURE_AGGRESSIVE,true,true)) continue;
			int load=0;
			for(int u=0;u<m_NumUnits;++u) if(m_Unit[u].job && m_Unit[u].role==ROLE_SECURE && m_Unit[u].slot<0 &&
				IsAround(m_Unit[u].h) && m_Unit[u].post==base && GetTeamNum(m_Unit[u].h)==Team)
			{
				bool selected=false;for(int i=0;i<Count;++i) if(Idx[i]==u) {selected=true;break;}
				if(!selected && DistanceXZ(SecureUnitCenter(m_Unit[u]),goal)<100.0f) ++load;
			}
			posts.push_back({base,-1-slot,load,goal});
		}
	}
	int started=0;
	for(int i=0;i<Count;++i)
	{
		if(Done[i]) continue;
		const Vector from=PositionOf(m_Unit[Idx[i]].h);
		struct Candidate {int index;float distance;};
		std::vector<Candidate> candidates;
		for(size_t p=0;p<posts.size();++p)
		{
			Vector goal;
			if(CraftGround(from,posts[p].pos,goal)) candidates.push_back({static_cast<int>(p),DistanceXZ(from,goal)});
		}
		std::sort(candidates.begin(),candidates.end(),[&posts](const Candidate& a,const Candidate& b) {
			if(posts[a.index].load!=posts[b.index].load) return posts[a.index].load<posts[b.index].load;
			if(a.distance!=b.distance) return a.distance<b.distance;
			return a.index<b.index;
		});
		int best=-1;
		for(const auto& candidate:candidates) {
			const auto& post=posts[candidate.index];
			if(BeginSecureUnit(Idx[i],post.base,post.slot,post.pos)) {best=candidate.index;break;}
		}
		if(best<0) continue;
		for(auto &post:posts) if(DistanceXZ(post.pos,posts[best].pos)<100.0f) ++post.load;
		Done[i]=true;++started;
		VrvLog("Secure Pools: team %d unit %d -> enemy base %d perimeter patrol at (%.0f, %.0f)",
			Team,m_Unit[Idx[i]].h,posts[best].base,posts[best].pos.x,posts[best].pos.z);
	}
	return started;
}

int UnitDefense::StartRingTurrets(int Team, const int *Idx, int Count, char *Done, int Limit)
{
	if((Idx == NULL) || (Done == NULL) || (Count <= 0) || (Limit <= 0) || (Team <= 0) || (Team >= MAX_TEAMS))
		return 0;
	const DefenseArea area;
	int started = 0;
	// Keep deployed, still valid posts before spending a limited share on
	// mobile turrets. All other selected reservations may be reassigned.
	std::set<int> reassign;
	for(int i = 0; i < Count; ++i)
	{
		if(Idx[i] < 0 || Idx[i] >= m_NumTurrets) return 0;
		const Turret &T = m_Turret[Idx[i]];
		const Vector place(T.x, 0, T.z);
		if(!Done[i] && started < Limit && T.job == TURRET_RING_ON_STATION && IsDeployed(T.h) &&
			IsEnemyOf(Team, T.pool) && area.Inside(place) && PlanFlat(T.x,T.z) &&
			SecurePoolSafe(Team,place,place,0,SECURE_AGGRESSIVE,false,true))
		{ Done[i] = true; ++started; }
		if(!Done[i]) reassign.insert(Idx[i]);
	}
	if(started >= Limit) return started;
	enum { MAX_RING_POSTS = kRING_POSTS * MAX_TEAMS * 8 };
	Handle baseHandle[MAX_TEAMS];
	Vector basePos[MAX_TEAMS];
	int numBases = 0;
	for(int t = 1; t < MAX_TEAMS; ++t)
	{
		if((t == Team) || IsTeamAllied(Team, t))
			continue;
		Handle eb = LiveSlot(t, DLL_TEAM_SLOT_RECYCLER);
		if(eb == 0)
			eb = LiveSlot(t, DLL_TEAM_SLOT_FACTORY);
		if((eb == 0) || !IsAround(eb))
			continue;
		baseHandle[numBases] = eb;
		basePos[numBases] = PositionOf(eb);
		++numBases;
	}
	if(numBases == 0)
		return 0; // no base to close: the pools take the turrets
	Vector posts[MAX_RING_POSTS];
	Handle postBase[MAX_RING_POSTS];
	int postSlot[MAX_RING_POSTS];
	struct Reservation { Vector pos; Handle base; };
	std::vector<Reservation> reserved;
	for(int t = 0; t < m_NumTurrets; ++t)
	{
		const Turret &T = m_Turret[t];
		if(!reassign.count(t) && IsAround(T.h) &&
			(GetTeamNum(T.h) == Team || IsTeamAllied(Team,GetTeamNum(T.h))) &&
			(T.job == TURRET_RING_MOVING || T.job == TURRET_RING_ON_STATION))
			reserved.push_back(Reservation{Vector(T.x,0,T.z),T.pool});
	}
	int numPosts = 0;
	const int budget=std::min((int)MAX_RING_POSTS,std::max(Count,kRING_POSTS*numBases));
	// Generate useful endpoints once. Full route search for every radius/angle
	// candidate made one native turn take several seconds. Route only the
	// chosen post below; aggressive fallback uses the engine pathfinder.
	int probes=0;
	for(int pass=0;pass<2 && numPosts<budget && probes<8192;++pass)
	for(int layer=0;layer<8 && numPosts<budget;++layer)
	for(int b = 0; b < numBases && numPosts<budget; ++b)
	{
		float reach = WeaponReach(baseHandle[b], m_Turn);
		if(reach <= 0.0f)
			reach = kRING_MIN - kRING_REACH_MARGIN;
		float radius = reach + kRING_REACH_MARGIN;
		if(radius < kRING_MIN)
			radius = kRING_MIN;
		radius+=65.0f*layer;
		if(radius > kRING_MAX)
			continue; // never clamp a post back inside a long-range weapon
		const int sectors=layer==0?kRING_POSTS:4*kRING_POSTS;
		for(int i = 0; (i < sectors) && (numPosts < budget); ++i)
		{
			const float angle = (float)i * (6.28318531f / (float)sectors);
			Vector want(0.0f,0.0f,0.0f);
			bool safe = false;
			// Search the sector as well as its centre line. A fortified base
			// needs posts beyond 320m; a ridge hiding the recycler must not
			// discard a post that still watches the way out on this side.
			const float offsets[] = { 0.0f, -0.13089969f, 0.13089969f, -0.26179939f, 0.26179939f };
			for(float r = radius; r <= kRING_MAX && !safe && probes<8192; r += 25.0f)
				for(float offset : offsets)
				{
					if(++probes>8192) break;
					const float a = angle + offset;
					want = OnGround(basePos[b].x + r*sinf(a),basePos[b].z + r*cosf(a));
					const Vector exit = OnGround(basePos[b].x + (r-80.0f)*sinf(a),basePos[b].z + (r-80.0f)*cosf(a));
					if(!(area.Inside(want) && PlanFlat(want.x,want.z) &&
						(TerrainView(want,basePos[b]) || TerrainView(want,exit)) &&
						SecurePoolSafe(Team,want,want,0,SECURE_AGGRESSIVE,false,true))) continue;
					bool taken = false;
					for(int p = 0; (p < numPosts) && !taken; ++p)
						taken = DistanceXZ(posts[p], want) < 2.0f * kPLACE_TAKEN;
					for(int g = 0; (g < m_NumGuns) && !taken; ++g)
						taken = DistanceXZ(m_Gun[g].pos, want) < kPLACE_TAKEN;
					for(int t = 0; t < m_NumTurrets && !taken; ++t)
					{
						const Turret &T = m_Turret[t];
						if(!reassign.count(t) && T.job != TURRET_NONE && IsAround(T.h))
							taken = DistanceXZ(Vector(T.x,0,T.z),want) < 2*kPLACE_TAKEN;
					}
					if(taken)
						continue;
					if(pass==0)
					{
						Vector from=PositionOf(m_Turret[Idx[0]].h);
						for(int unit=1;unit<Count;++unit) {
							const Vector next=PositionOf(m_Turret[Idx[unit]].h);
							if(DistanceXZ(next,want)<DistanceXZ(from,want)) from=next;
						}
						if(!DefenseTravelGround(from,want)) continue;
					}
					safe=true;break;
				}
			if(!safe) continue;
			posts[numPosts] = want;
			postBase[numPosts] = baseHandle[b];
			postSlot[numPosts] = (layer*MAX_TEAMS+b)*4*kRING_POSTS+i;
			++numPosts;
		}
	}
	VrvLog("Secure Pools: team %d found %d reachable perimeter posts for %d turrets around %d bases",Team,numPosts,Count,numBases);
	if(numPosts == 0)
		return started;
	bool used[MAX_RING_POSTS];
	memset(used, 0, sizeof(used));
	for(int i = 0; i < Count && started < Limit; ++i)
	{
		if(Done[i])
			continue;
		Turret &T = m_Turret[Idx[i]];
		const Vector from = PositionOf(T.h);
		int best = -1;
		int bestLoad = MAX_TURRETS;
		float bestGap = -1.0f;
		float bestDist = 1.0e30f;
		Vector bestVia(0.0f,0.0f,0.0f);
		for(int p = 0; p < numPosts; ++p)
		{
			if(used[p])
				continue;
			const float d = DistanceXZ(from, posts[p]);
			int load = 0;
			float gap = 1.0e30f;
			for(size_t r = 0; r < reserved.size(); ++r)
				if(reserved[r].base == postBase[p])
				{
					++load;
					const float distance = DistanceXZ(reserved[r].pos,posts[p]);
					if(distance < gap) gap = distance;
				}
			// Fill the least covered base, then the widest uncovered sector.
			// Distance only breaks coverage ties; two turrets take opposite sides.
			if(best >= 0 && (load > bestLoad || (load == bestLoad &&
				(gap < bestGap-1.0f || (fabsf(gap-bestGap) <= 1.0f && d >= bestDist))))) continue;
			best = p;
			bestLoad = load;
			bestGap = gap;
			bestDist = d;
		}
		if(best < 0)
			continue; // no ring post at all: the pools take this one
		if(!SecureRoute(Team,from,posts[best],0,bestVia,SECURE_AGGRESSIVE))
			bestVia=Vector(0,0,0);
		used[best] = true;
		reserved.push_back(Reservation{posts[best],postBase[best]});
		// A previous Defend repair trip must not survive the new order.
		T.repairSpot = 0; T.repairStarted = 0; T.repairDepot = 0;
		T.job = TURRET_RING_MOVING;
		T.pool = postBase[best];
		T.slot = postSlot[best];
		T.x = posts[best].x;
		T.z = posts[best].z;
		T.viaX = bestVia.x;
		T.viaZ = bestVia.z;
		T.started = m_Turn;
		T.deployOrdered = 0;
		T.shotSeen = GetLastEnemyShot(T.h);
		T.fight = 0;
		T.fightStarted = 0;
		Goto(T.h, (T.viaX != 0 || T.viaZ != 0) ? bestVia : OnGround(T.x,T.z), kPLAYER_PRIORITY);
		T.orderCmd = CMD_GO;
		Done[i] = true;
		++started;
		VrvLog("Secure Pools: team %d turret %d -> enemy base %d perimeter post %d at (%.0f, %.0f)",
			Team, T.h, T.pool, best, T.x, T.z);
	}
	return started;
}

bool UnitDefense::PoolsSecured(int Team, const Handle *Pools, int NumPools) const
{
	int ours = 0, theirs = 0;
	for(int p = 0; Pools && p < NumPools; ++p)
	{
		if(!Pools[p] || !IsAround(Pools[p])) continue;
		const Vector pos = PositionOf(Pools[p]);
		int holder = 0;
		for(int s = 0; s < m_NumScavEntries && !holder; ++s)
		{
			const ScavEntry &e = m_ScavEntry[s];
			if(e.h && IsAround(e.h) && e.deployed && DistanceXZ(e.pos, pos) < 35.0f)
				holder = (e.team == Team || IsTeamAllied(Team, e.team)) ? 1 : 2;
		}
		if(!holder) return false; // a free pool is still to be taken
		if(holder == 1) ++ours; else ++theirs;
	}
	return ours > 0 && ours >= theirs;
}

int UnitDefense::StartSecureTurrets(int Team, const Handle *Turrets, int NumTurrets, const Handle *Pools, int NumPools, int Mode)
{
	DefensePlanScope planScope;
	PlanDecision decision("StartSecureTurrets");
	if((Turrets == NULL) || (NumTurrets <= 0) || (NumTurrets > MAX_TURRETS) || (Team <= 0) || (Team >= MAX_TEAMS))
		return 0;
	const int orderMode = Mode >= SECURE_SIDE && Mode <= SECURE_AGGRESSIVE ? Mode : GetSecureMode(Team);
	Scan();
	if((Pools == NULL) || (NumPools <= 0))
	{
		Pools = m_Deposit;
		NumPools = m_NumDeposits;
	}
	std::vector<int> fresh((size_t)NumTurrets);
	int numFresh = 0;
	for(int i = 0; (i < NumTurrets) && (numFresh < MAX_TURRETS); ++i)
	{
		const Handle h = Turrets[i];
		if((h == 0) || !IsAround(h) || (GetTeamNum(h) != Team))
			continue;
		const int t = Register(h, "CLASS_TURRETTANK");
		if((t < 0) || (m_Turret[t].h != h))
			continue;
		bool dup = false;
		for(int j = 0; j < numFresh; ++j)
			if(fresh[j] == t)
				dup = true;
		if(!dup)
			fresh[numFresh++] = t;
	}
	if(numFresh == 0)
		return 0;
	decision.Candidates(static_cast<unsigned>(numFresh));
	// Canonical order for the allocation below, as with the combat units.
	std::sort(fresh.begin(), fresh.begin() + numFresh, [this](int a, int b)
	{
		return CompareCraftPlace(m_Turret[a].h, m_Turret[b].h) < 0;
	});
	Handle base = LiveSlot(Team, DLL_TEAM_SLOT_RECYCLER);
	if(base == 0)
		base = LiveSlot(Team, DLL_TEAM_SLOT_FACTORY);
	const Vector homePos = (base != 0) ? PositionOf(base) : PositionOf(m_Turret[fresh[0]].h);

	// Aggressive closes the enemy's perimeter first: the turrets take the
	// posts on the ring around its base, and only the ones left over look for
	// pools. Pools are the second priority of this mode.
	std::vector<char> done((size_t)numFresh, 0);
	int startedCount = 0;
	int share = vrv::orders::TeamValue(Team,8,m_TurretSecureShare);
	if(share < 10 || share > 100) share = 100;
	const int dispatchBudget = std::max(1,(numFresh*share+50)/100);
	startedCount = StartSecureNav(Team,fresh.data(),numFresh,done.data(),dispatchBudget,true);
	if(startedCount>=dispatchBudget)
	{
		for(int i=0;i<numFresh;++i) if(!done[i]) ResumeTurretDefend(fresh[i]);
		RememberSecureTurrets(Team,fresh,numFresh,done,dispatchBudget,orderMode);
		m_Dirty[Team]=true;m_NextTick=0;
		decision.Accepted(static_cast<unsigned>(startedCount));
		return numFresh;
	}
	if(orderMode == SECURE_AGGRESSIVE)
	{
		const int ringed = StartRingTurrets(Team, fresh.data(), numFresh, done.data(), dispatchBudget-startedCount);
		if(ringed > 0)
		{
			startedCount += ringed;
			m_Dirty[Team] = true;
			m_NextTick = 0;
			if(startedCount >= dispatchBudget)
			{
				for(int i = 0; i < numFresh; ++i)
					if(!done[i]) ResumeTurretDefend(fresh[i]);
				RememberSecureTurrets(Team,fresh,numFresh,done,dispatchBudget,orderMode);
				decision.Accepted(static_cast<unsigned>(startedCount));
				return numFresh;
			}
		}
	}

	Vector enemyBases[MAX_TEAMS];
	int numEnemyBases = 0;
	for(int t = 1; t < MAX_TEAMS; ++t)
	{
		if((t == Team) || IsTeamAllied(Team, t))
			continue;
		Handle eb = LiveSlot(t, DLL_TEAM_SLOT_RECYCLER);
		if(eb == 0)
			eb = LiveSlot(t, DLL_TEAM_SLOT_FACTORY);
		if(eb != 0)
			enemyBases[numEnemyBases++] = PositionOf(eb);
	}
	if(numEnemyBases == 0)
	{
		const Handle foe = NearestEnemy(Team, homePos);
		if(foe != 0)
			enemyBases[numEnemyBases++] = PositionOf(foe);
		else if(DistanceXZ(homePos, Vector(0.0f, 0.0f, 0.0f)) > 80.0f)
			enemyBases[numEnemyBases++] = Vector(-homePos.x, homePos.y, -homePos.z);
		else
			enemyBases[numEnemyBases++] = Vector(homePos.x, homePos.y, homePos.z + 600.0f);
	}

	Handle candPool[MAX_POSTS];
	Vector candPos[MAX_POSTS];
	bool candScavEnRoute[MAX_POSTS];
	bool candIsEnemy[MAX_POSTS];
	int defense[MAX_POSTS];
	int numCands = 0;

	// A missing safe candidate falls back to defense; never relax these gates.
	{
		// 1. Empty scrap pools
		if(Pools != NULL)
		{
			for(int p = 0; (p < NumPools) && (numCands < MAX_POSTS); ++p)
			{
				const Handle pool = Pools[p];
				if((pool == 0) || !IsAround(pool))
					continue;
				const Vector pos = PositionOf(pool);
				if(!SecurePoolSafe(Team, pos, pos, pool, orderMode))
					continue;
				// Must be empty: no deployed extractor or deployed scavenger of any team on it.
				bool taken = false;
				bool enRoute = false;
				for(int s = 0; s < m_NumScavEntries; ++s)
				{
					const ScavEntry &e = m_ScavEntry[s];
					if((e.h == 0) || !IsAround(e.h))
						continue;
					if(e.deployed && (DistanceXZ(e.pos, pos) < 35.0f))
					{
						taken = true;
						break;
					}
					if(!e.deployed && ((e.team == Team) || IsTeamAllied(Team, e.team)))
					{
						const int scmd = GetCurrentCommand(e.h);
						if((scmd == CMD_GO) || (scmd == CMD_DEPLOY))
						{
							const Vector w = GetCurrentCommandWhere(e.h);
							if(DistanceXZ(w, pos) < 35.0f)
								enRoute = true;
						}
					}
				}
				if(taken)
					continue;

				const int c = numCands++;
				candPool[c] = pool;
				candPos[c] = pos;
				candScavEnRoute[c] = enRoute;
				candIsEnemy[c] = false;
				defense[c] = 0;

				for(int g = 0; g < m_NumGuns; ++g)
				{
					const Gun &gun = m_Gun[g];
					if(((gun.team != Team) && !IsTeamAllied(Team, gun.team)) || (DistanceXZ(gun.pos, pos) > kPOOL_DEFENSE_RADIUS))
						continue;
					bool ordered = false;
					for(int i = 0; (i < numFresh) && !ordered; ++i)
						ordered = (m_Turret[fresh[i]].h == gun.h);
					int k = 0;
					while((k < m_NumTurrets) && (m_Turret[k].h != gun.h))
						++k;
					const bool moving = (k < m_NumTurrets) &&
						((m_Turret[k].job == TURRET_MOVING) || (m_Turret[k].job == TURRET_SECURE_MOVING));
					const bool elsewhere = moving && (m_Turret[k].pool != pool);
					if(!ordered && !elsewhere)
						++defense[c];
				}
				for(int k = 0; k < m_NumTurrets; ++k)
				{
					const Turret &o = m_Turret[k];
					if(((o.job != TURRET_MOVING) && (o.job != TURRET_SECURE_MOVING)) || !SameSecurePool(o.pool, pool) ||
						(o.h == 0) || !IsAround(o.h))
						continue;
					bool ordered = false;
					for(int i = 0; (i < numFresh) && !ordered; ++i)
						ordered = (fresh[i] == k);
					if(!ordered && (DistanceXZ(PositionOf(o.h), pos) > kPOOL_DEFENSE_RADIUS))
						++defense[c];
				}
				for(int u = 0; u < m_NumUnits; ++u)
				{
					const Unit &unit = m_Unit[u];
					if(unit.job && (unit.role == ROLE_SECURE) && (unit.post == pool) && (unit.h != 0) && IsAround(unit.h) &&
						(GetTeamNum(unit.h) == Team))
						++defense[c];
				}
			}
		}

		// 2. Isolated deployed enemy scrap pools
		for(int s = 0; (s < m_NumScavEntries) && (numCands < MAX_POSTS); ++s)
		{
			const ScavEntry &e = m_ScavEntry[s];
			if((e.h == 0) || !IsAround(e.h) || !e.deployed || !IsEnemyOf(Team, e.h))
				continue;
			const Vector pos = e.pos;
			if(!SecurePoolSafe(Team, pos, pos, e.h, orderMode))
				continue;
			bool dup = false;
			for(int c = 0; c < numCands; ++c)
			{
				if(DistanceXZ(candPos[c], pos) < 35.0f)
				{
					dup = true;
					break;
				}
			}
			if(dup)
				continue;

			const int c = numCands++;
			candPool[c] = e.h;
			candPos[c] = pos;
			candScavEnRoute[c] = false;
			candIsEnemy[c] = true;
			defense[c] = 0;

			for(int g = 0; g < m_NumGuns; ++g)
			{
				const Gun &gun = m_Gun[g];
				if(((gun.team != Team) && !IsTeamAllied(Team, gun.team)) || (DistanceXZ(gun.pos, pos) > kPOOL_DEFENSE_RADIUS))
					continue;
				bool ordered = false;
				for(int i = 0; (i < numFresh) && !ordered; ++i)
					ordered = (m_Turret[fresh[i]].h == gun.h);
				int k = 0;
				while((k < m_NumTurrets) && (m_Turret[k].h != gun.h))
					++k;
				const bool moving = (k < m_NumTurrets) &&
					((m_Turret[k].job == TURRET_MOVING) || (m_Turret[k].job == TURRET_SECURE_MOVING));
				const bool elsewhere = moving && (m_Turret[k].pool != e.h);
				if(!ordered && !elsewhere)
					++defense[c];
			}
			for(int k = 0; k < m_NumTurrets; ++k)
			{
				const Turret &o = m_Turret[k];
				if(((o.job != TURRET_MOVING) && (o.job != TURRET_SECURE_MOVING)) || !SameSecurePool(o.pool, e.h) ||
					(o.h == 0) || !IsAround(o.h))
					continue;
				bool ordered = false;
				for(int i = 0; (i < numFresh) && !ordered; ++i)
					ordered = (fresh[i] == k);
				if(!ordered && (DistanceXZ(PositionOf(o.h), pos) > kPOOL_DEFENSE_RADIUS))
					++defense[c];
			}
			for(int u = 0; u < m_NumUnits; ++u)
			{
				const Unit &unit = m_Unit[u];
				if(unit.job && (unit.role == ROLE_SECURE) && (unit.post == e.h) && (unit.h != 0) && IsAround(unit.h) &&
					(GetTeamNum(unit.h) == Team))
					++defense[c];
			}
		}
	}

	// T-1095: once the pools are secured (none left free, the team and its
	// allies hold at least as many as everyone else) Secure Pools moves on to
	// the enemy bases: the turrets close their perimeter (as Aggressive does
	// first) instead of going home to Defend. A free pool still under enemy
	// guns, or an economy the enemy holds, keeps the old answer.
	const bool closeBases = (orderMode != SECURE_AGGRESSIVE) && PoolsSecured(Team, Pools, NumPools);
	if(numCands == 0)
	{
		int ringed = 0;
		if(closeBases && (startedCount < dispatchBudget))
		{
			ringed = StartRingTurrets(Team, fresh.data(), numFresh, done.data(), dispatchBudget - startedCount);
			startedCount += ringed;
		}
		for(int i = 0; i < numFresh; ++i)
		{
			if(done[i])
				continue;
			ResumeTurretDefend(fresh[i]);
		}
		const int job = m_Turret[fresh[0]].job;
		if(!m_RetrySecure && ringed > 0)
			TellOwner(m_Turret[fresh[0]].h, "Secure Pools: every pool is taken; turrets close the enemy base.");
		else if(!m_RetrySecure) TellOwner(m_Turret[fresh[0]].h, ((job == TURRET_BASE_MOVING) || (job == TURRET_BASE_ON_STATION)) ?
			"Secure Pools: no safe pools; turrets take Defend." : "Secure Pools: no safe pools; returning to Defend Pools.");
		RememberSecureTurrets(Team,fresh,numFresh,done,dispatchBudget,orderMode);
		decision.Accepted(0);
		return numFresh;
	}

	const int maxDispatch = dispatchBudget-startedCount;

	VrvLog("Secure Pools: team %d, %d turret(s) eligible, dispatching %d (%d%%), %d for pools, %d candidate pool(s)",
		Team, numFresh, dispatchBudget, share, maxDispatch, numCands);

	// A pool with no place to stand is out for the rest of this order.
	std::vector<bool> blocked((size_t)numCands, false);

	for(int step = 0; step < maxDispatch; ++step)
	{
		int best = -1, bestTurret = -1;
		float bestScore = 1.0e30f;
		bool bestForward = false;

		for(int c = 0; c < numCands; ++c)
		{
			if(blocked[c])
				continue;

			// Nearest enemy base to this candidate pool.
			Vector ebPos = enemyBases[0];
			float dEnemy = DistanceXZ(candPos[c], ebPos);
			for(int b = 1; b < numEnemyBases; ++b)
			{
				const float d = DistanceXZ(candPos[c], enemyBases[b]);
				if(d < dEnemy)
				{
					dEnemy = d;
					ebPos = enemyBases[b];
				}
			}

			const Vector mapMid(0.5f * (homePos.x + ebPos.x), 0.0f, 0.5f * (homePos.z + ebPos.z));
			const float spanX = ebPos.x - homePos.x;
			const float spanZ = ebPos.z - homePos.z;
			const float span = sqrtf(spanX * spanX + spanZ * spanZ);
			const float axisX = (span > 1.0f) ? (spanX / span) : 0.0f;
			const float axisZ = (span > 1.0f) ? (spanZ / span) : 1.0f;
			const float perpX = -axisZ;
			const float perpZ = axisX;

			const float lateral = fabsf((candPos[c].x - mapMid.x) * perpX + (candPos[c].z - mapMid.z) * perpZ);
			const float midDist = DistanceXZ(candPos[c], mapMid);
			const float forward = (candPos[c].x - homePos.x) * axisX + (candPos[c].z - homePos.z) * axisZ;
			const bool isMidPool = (span > 300.0f) && (lateral < 0.18f * span) && (midDist < 0.28f * span);
			const int mode = orderMode;
			float economyFront = 0.0f;
			for(int s = 0; s < m_NumScavEntries; ++s)
			{
				const ScavEntry &e = m_ScavEntry[s];
				if(!e.deployed || !e.h || !IsAround(e.h) || ((e.team != Team) && !IsTeamAllied(Team,e.team))) continue;
				const float progress = (e.pos.x-homePos.x)*axisX + (e.pos.z-homePos.z)*axisZ;
				if(progress > economyFront) economyFront = progress;
			}
			const bool forwardPool = (mode == SECURE_SIDE) || (forward > economyFront + 60.0f);
			if((best >= 0) && bestForward && !forwardPool) continue;
			if((best >= 0) && (forwardPool == bestForward) && (defense[c] > defense[best])) continue;

			for(int i = 0; i < numFresh; ++i)
			{
				if(done[i])
					continue;
				const Vector tpos = PositionOf(m_Turret[fresh[i]].h);
				const float dTurret = DistanceXZ(tpos, candPos[c]);
				float score = 0.55f * dEnemy + 0.35f * dTurret - 0.90f * lateral - 0.25f * midDist;
				if(mode != SECURE_SIDE)
					score = 0.65f * dTurret + 0.15f * lateral - ((mode == SECURE_AGGRESSIVE) ? 1.3f : 0.85f) * forward;
				if(candIsEnemy[c])
					score -= 150.0f;
				if(isMidPool && (mode == SECURE_SIDE))
					score += 700.0f;
				if(forward < -60.0f)
					score += 450.0f;
				if(candScavEnRoute[c])
					score += 120.0f;
				Vector route(0.0f,0.0f,0.0f);
				// The pool passed the candidate gate already. A missing
				// safe approach is not a reason to leave the turret at home:
				// keep the pair with a direct drive and let the station
				// search below choose where it stands.
				if(!SecureRoute(Team, tpos, candPos[c], candPool[c], route, orderMode) &&
					!SecurePoolSafe(Team, candPos[c], candPos[c], candPool[c], orderMode))
					continue;
				if((route.x != 0.0f) || (route.z != 0.0f))
					score += 0.35f * (DistanceXZ(tpos, route) + DistanceXZ(route, candPos[c]));
				if(IsDeployed(m_Turret[fresh[i]].h) || (m_Turret[fresh[i]].job == TURRET_ON_STATION) ||
					(m_Turret[fresh[i]].job == TURRET_SECURE_ON_STATION))
					score += 1200.0f;

				if((best < 0) || (forwardPool && !bestForward) ||
					((forwardPool == bestForward) && ((defense[c] < defense[best]) || (score < bestScore) ||
						((defense[c] == defense[best]) && (score == bestScore) &&
							(CompareGroundPlace(candPos[c], candPos[best], candPool[c], candPool[best]) < 0)))))
				{
					best = c;
					bestTurret = i;
					bestScore = score;
					bestForward = forwardPool;
				}
			}
		}
		if((best < 0) || (bestTurret < 0))
			break;
		done[bestTurret] = true;
		Turret &T = m_Turret[fresh[bestTurret]];
		const int bestCount = defense[best]++;
		Handle pool = candPool[best];
		const Vector center = candPos[best];
		const Vector dir = EnemySide(Team, center);
		// Keep the permanent deposit identity while clearing its extractor.
		if(candIsEnemy[best])
			for(int d = 0; d < m_NumDeposits; ++d)
				if(IsAround(m_Deposit[d]) && (DistanceXZ(PositionOf(m_Deposit[d]), center) < 35.0f))
				{ pool = m_Deposit[d]; break; }

		int slot = 0;
		for(; slot < kNUM_SLOTS; ++slot)
		{
			bool used = false;
			for(int k = 0; (k < m_NumTurrets) && !used; ++k)
				used = (m_Turret[k].job != TURRET_NONE) && (m_Turret[k].pool == pool) && ((m_Turret[k].slot % kNUM_SLOTS) == slot) &&
					(m_Turret[k].h != 0) && IsAround(m_Turret[k].h) && (k != fresh[bestTurret]);
			const float sa = sinf(kSLOT_ANGLES[slot] * 0.017453293f), ca = cosf(kSLOT_ANGLES[slot] * 0.017453293f);
			const Vector place(center.x + (dir.x * ca - dir.z * sa) * kSTATION_DISTANCE, 0.0f,
				center.z + (dir.x * sa + dir.z * ca) * kSTATION_DISTANCE);
			for(int g = 0; (g < m_NumGuns) && !used; ++g)
				used = (m_Gun[g].h != T.h) && (DistanceXZ(m_Gun[g].pos, place) < kPLACE_TAKEN);
			if(!used)
				break;
		}
		if(slot >= kNUM_SLOTS)
			slot = bestCount % kNUM_SLOTS;

		const float a = kSLOT_ANGLES[slot] * 0.017453293f;
		const float ca = cosf(a), sa = sinf(a);
		const float rx = dir.x * ca - dir.z * sa;
		const float rz = dir.x * sa + dir.z * ca;
		Vector safePlace, route;
		const Vector wanted = OnGround(center.x + rx * kSTATION_DISTANCE, center.z + rz * kSTATION_DISTANCE);
		// The ring slot can sit inside an enemy gun's reach while the pool
		// itself is clear. Stand at the edge of that reach, watching the pool,
		// instead of leaving the turret on its old order.
		if(!SecureStation(Team, T.h, pool, wanted, safePlace, route, orderMode))
		{
			if((orderMode == SECURE_AGGRESSIVE) ||
				!SecureStation(Team, T.h, pool, wanted, safePlace, route, SECURE_AGGRESSIVE))
			{
				// No place by this pool: the turret tries the next pool
				// (before, it took Defend at once and the next turret chose
				// the same pool, seen in play: none went anywhere).
				VrvLog("Secure Pools: turret %d has no place at the pool at (%.0f, %.0f), tries another", T.h, center.x, center.z);
				blocked[best] = true;
				--defense[best];
				done[bestTurret] = false;
				--step;
				continue;
			}
			VrvLog("Secure Pools: turret %d ring slot inside enemy reach, stands at the reach edge (%.0f, %.0f)",
				T.h, safePlace.x, safePlace.z);
		}

		T.viaX = route.x;
		T.viaZ = route.z;
		T.job = TURRET_SECURE_MOVING;
		T.pool = pool;
		T.slot = slot + (orderMode+1)*kNUM_SLOTS;
		T.x = safePlace.x;
		T.z = safePlace.z;
		T.started = m_Turn;
		T.deployOrdered = 0;
		T.shotSeen = GetLastEnemyShot(T.h);
		T.fight = 0;
		T.fightStarted = 0;
		const Vector firstGoal = ((T.viaX != 0.0f) || (T.viaZ != 0.0f)) ? OnGround(T.viaX, T.viaZ) : OnGround(T.x, T.z);
		Goto(T.h, firstGoal, kPLAYER_PRIORITY);
		T.orderCmd = CMD_GO;
		++startedCount;
		VrvLog("Secure Pools: team %d turret %d -> %s pool at (%.0f, %.0f) (safe route), place %d at (%.0f, %.0f)",
			Team, T.h, candIsEnemy[best] ? "enemy" : "empty", center.x, center.z, slot, T.x, T.z);
	}
	if(closeBases && (startedCount < dispatchBudget))
		startedCount += StartRingTurrets(Team, fresh.data(), numFresh, done.data(), dispatchBudget - startedCount);
	for(int i = 0; i < numFresh; ++i)
		if(!done[i]) { ResumeTurretDefend(fresh[i]); ++startedCount; }
	RememberSecureTurrets(Team,fresh,numFresh,done,dispatchBudget,orderMode);
	decision.Accepted(static_cast<unsigned>(startedCount));
	return startedCount;
}

int UnitDefense::StartSecureUnits(int Team, const Handle *Units, int NumUnits, const Handle *Pools, int NumPools)
{
	DefensePlanScope planScope;
	PlanDecision decision("StartSecureUnits");
	if((Units == NULL) || (NumUnits <= 0) || (NumUnits > MAX_UNITS) || (Team <= 0) || (Team >= MAX_TEAMS))
		return 0;
	Scan();
	if((Pools == NULL) || (NumPools <= 0))
	{
		Pools = m_Deposit;
		NumPools = m_NumDeposits;
	}
	std::vector<int> fresh((size_t)NumUnits);
	int numFresh = 0;
	for(int i = 0; (i < NumUnits) && (numFresh < MAX_UNITS); ++i)
	{
		const Handle h = Units[i];
		if((h == 0) || !IsAround(h) || (GetTeamNum(h) != Team))
			continue;
		char objClass[64] = "";
		GetObjInfo(h, Get_GOClass, objClass);
		if(!IsDefendClass(objClass))
			continue;
		const int u = Register(h, objClass);
		if((u < 0) || (m_Unit[u].h != h))
			continue;
		bool dup = false;
		for(int j = 0; j < numFresh; ++j)
			if(fresh[j] == u)
				dup = true;
		if(!dup)
			fresh[numFresh++] = u;
	}
	if(numFresh == 0)
		return 0;
	decision.Candidates(static_cast<unsigned>(numFresh));
	// Canonical order: the allocation below walks this list, so a peer that
	// registered the same craft in another order must still give the same pool
	// to the same craft.
	std::sort(fresh.begin(), fresh.begin() + numFresh, [this](int a, int b)
	{
		return CompareCraftPlace(m_Unit[a].h, m_Unit[b].h) < 0;
	});
	for(int i = 0; i < numFresh; ++i) RememberSecure(m_Unit[fresh[i]].h, Team, -1);

	Handle base = LiveSlot(Team, DLL_TEAM_SLOT_RECYCLER);
	if(base == 0)
		base = LiveSlot(Team, DLL_TEAM_SLOT_FACTORY);
	const Vector homePos = (base != 0) ? PositionOf(base) : PositionOf(m_Unit[fresh[0]].h);
	std::vector<char> done((size_t)numFresh,0);
	int startedCount=StartSecureNav(Team,fresh.data(),numFresh,done.data(),numFresh,false);
	const bool navEnabled=vrv::orders::TeamValue(Team,76,m_SecureNav[Team][2])!=0;
	if(navEnabled && startedCount<numFresh)
		startedCount+=StartRingUnits(Team,fresh.data(),numFresh,done.data());
	if(startedCount==numFresh) {m_Dirty[Team]=true;m_NextTick=0;return numFresh;}

	Vector enemyBases[MAX_TEAMS];
	int numEnemyBases = 0;
	for(int t = 1; t < MAX_TEAMS; ++t)
	{
		if((t == Team) || IsTeamAllied(Team, t))
			continue;
		Handle eb = LiveSlot(t, DLL_TEAM_SLOT_RECYCLER);
		if(eb == 0)
			eb = LiveSlot(t, DLL_TEAM_SLOT_FACTORY);
		if(eb != 0)
			enemyBases[numEnemyBases++] = PositionOf(eb);
	}
	if(numEnemyBases == 0)
	{
		const Handle foe = NearestEnemy(Team, homePos);
		if(foe != 0)
			enemyBases[numEnemyBases++] = PositionOf(foe);
		else if(DistanceXZ(homePos, Vector(0.0f, 0.0f, 0.0f)) > 80.0f)
			enemyBases[numEnemyBases++] = Vector(-homePos.x, homePos.y, -homePos.z);
		else
			enemyBases[numEnemyBases++] = Vector(homePos.x, homePos.y, homePos.z + 600.0f);
	}

	Handle candPool[MAX_POSTS];
	Vector candPos[MAX_POSTS];
	bool candScavEnRoute[MAX_POSTS];
	bool candIsEnemy[MAX_POSTS];
	int defense[MAX_POSTS];
	int numCands = 0;

	// A missing safe candidate falls back to defense; never relax these gates.
	{
		// 1. Empty scrap pools
		if(Pools != NULL)
		{
			for(int p = 0; (p < NumPools) && (numCands < MAX_POSTS); ++p)
			{
				const Handle pool = Pools[p];
				if((pool == 0) || !IsAround(pool))
					continue;
				const Vector pos = PositionOf(pool);
				if(!SecurePoolSafe(Team, pos, pos, pool, -1, true))
					continue;
				bool taken = false;
				bool enRoute = false;
				for(int s = 0; s < m_NumScavEntries; ++s)
				{
					const ScavEntry &e = m_ScavEntry[s];
					if((e.h == 0) || !IsAround(e.h))
						continue;
					if(e.deployed && (DistanceXZ(e.pos, pos) < 35.0f))
					{
						taken = true;
						break;
					}
					if(!e.deployed && ((e.team == Team) || IsTeamAllied(Team, e.team)))
					{
						const int scmd = GetCurrentCommand(e.h);
						if((scmd == CMD_GO) || (scmd == CMD_DEPLOY))
						{
							const Vector w = GetCurrentCommandWhere(e.h);
							if(DistanceXZ(w, pos) < 35.0f)
								enRoute = true;
						}
					}
				}
				if(taken)
					continue;

				const int c = numCands++;
				candPool[c] = pool;
				candPos[c] = pos;
				candScavEnRoute[c] = enRoute;
				candIsEnemy[c] = false;
				defense[c] = 0;

				for(int g = 0; g < m_NumGuns; ++g)
				{
					const Gun &gun = m_Gun[g];
					if(((gun.team == Team) || IsTeamAllied(Team, gun.team)) && (DistanceXZ(gun.pos, pos) <= kPOOL_DEFENSE_RADIUS))
						++defense[c];
				}
				for(int k = 0; k < m_NumTurrets; ++k)
				{
					const Turret &o = m_Turret[k];
					if(((o.job == TURRET_MOVING) || (o.job == TURRET_SECURE_MOVING)) && SameSecurePool(o.pool, pool) &&
						(o.h != 0) && IsAround(o.h) && (DistanceXZ(PositionOf(o.h), pos) > kPOOL_DEFENSE_RADIUS))
						++defense[c];
				}
				for(int u = 0; u < m_NumUnits; ++u)
				{
					const Unit &unit = m_Unit[u];
					if(!unit.job || (unit.role != ROLE_SECURE) || (unit.post != pool) || (unit.h == 0) || !IsAround(unit.h) ||
						(GetTeamNum(unit.h) != Team))
						continue;
					bool ordered = false;
					for(int i = 0; (i < numFresh) && !ordered; ++i)
						ordered = (fresh[i] == u);
					if(!ordered)
						++defense[c];
				}
			}
		}

		// 2. Deployed enemy scrap pools
		for(int s = 0; (s < m_NumScavEntries) && (numCands < MAX_POSTS); ++s)
		{
			const ScavEntry &e = m_ScavEntry[s];
			if((e.h == 0) || !IsAround(e.h) || !e.deployed || !IsEnemyOf(Team, e.h))
				continue;
			const Vector pos = e.pos;
			if(!SecurePoolSafe(Team, pos, pos, e.h, -1, true))
				continue;
			bool dup = false;
			for(int c = 0; c < numCands; ++c)
			{
				if(DistanceXZ(candPos[c], pos) < 35.0f)
				{
					dup = true;
					break;
				}
			}
			if(dup)
				continue;

			const int c = numCands++;
			candPool[c] = e.h;
			candPos[c] = pos;
			candScavEnRoute[c] = false;
			candIsEnemy[c] = true;
			defense[c] = 0;

			for(int g = 0; g < m_NumGuns; ++g)
			{
				const Gun &gun = m_Gun[g];
				if(((gun.team == Team) || IsTeamAllied(Team, gun.team)) && (DistanceXZ(gun.pos, pos) <= kPOOL_DEFENSE_RADIUS))
					++defense[c];
			}
			for(int k = 0; k < m_NumTurrets; ++k)
			{
				const Turret &o = m_Turret[k];
				if(((o.job == TURRET_MOVING) || (o.job == TURRET_SECURE_MOVING)) && (o.pool == e.h) &&
					(o.h != 0) && IsAround(o.h) && (DistanceXZ(PositionOf(o.h), pos) > kPOOL_DEFENSE_RADIUS))
					++defense[c];
			}
			for(int u = 0; u < m_NumUnits; ++u)
			{
				const Unit &unit = m_Unit[u];
				if(!unit.job || (unit.role != ROLE_SECURE) || (unit.post != e.h) || (unit.h == 0) || !IsAround(unit.h) ||
					(GetTeamNum(unit.h) != Team))
					continue;
				bool ordered = false;
				for(int i = 0; (i < numFresh) && !ordered; ++i)
					ordered = (fresh[i] == u);
				if(!ordered)
					++defense[c];
			}
		}
	}

	if(numCands == 0)
	{
		if(!navEnabled) startedCount+=StartRingUnits(Team,fresh.data(),numFresh,done.data());
		m_Dirty[Team]=true;m_NextTick=0;
		if(startedCount==numFresh) return numFresh;
		for(int i = 0; i < numFresh; ++i)
			if(!done[i]) ResumeDefend(fresh[i]);
		if(!m_RetrySecure) TellOwner(m_Unit[fresh[0]].h, "Secure Pools: no reachable pools; returning to Defend.");
		return numFresh;
	}

	VrvLog("Secure Pools: team %d, %d combat unit(s), %d candidate pool(s)", Team, numFresh, numCands);

	for(int step = 0; step < numFresh; ++step)
	{
		int best = -1, bestUnit = -1;
		float bestScore = 1.0e30f;
		int bestPriority = -1;

		for(int c = 0; c < numCands; ++c)
		{

			Vector ebPos = enemyBases[0];
			float dEnemy = DistanceXZ(candPos[c], ebPos);
			for(int b = 1; b < numEnemyBases; ++b)
			{
				const float d = DistanceXZ(candPos[c], enemyBases[b]);
				if(d < dEnemy)
				{
					dEnemy = d;
					ebPos = enemyBases[b];
				}
			}

			const Vector mapMid(0.5f * (homePos.x + ebPos.x), 0.0f, 0.5f * (homePos.z + ebPos.z));
			const float spanX = ebPos.x - homePos.x;
			const float spanZ = ebPos.z - homePos.z;
			const float span = sqrtf(spanX * spanX + spanZ * spanZ);
			const float axisX = (span > 1.0f) ? (spanX / span) : 0.0f;
			const float axisZ = (span > 1.0f) ? (spanZ / span) : 1.0f;
			const float perpX = -axisZ;
			const float perpZ = axisX;

			const float lateral = fabsf((candPos[c].x - mapMid.x) * perpX + (candPos[c].z - mapMid.z) * perpZ);
			const float midDist = DistanceXZ(candPos[c], mapMid);
			const float forward = (candPos[c].x - homePos.x) * axisX + (candPos[c].z - homePos.z) * axisZ;
			const bool isMidPool = (span > 300.0f) && (lateral < 0.18f * span) && (midDist < 0.28f * span);
			const int mode = GetSecureMode(Team);
			const bool forwardPool = (mode == SECURE_SIDE) || (forward > 60.0f);
			// Give an uncovered hostile extractor at home one responder before
			// spreading the rest of the group across the usual forward pools.
			const bool hostileAtBase = (base != 0) && candIsEnemy[c] && (defense[c] == 0) &&
				(DistanceXZ(homePos, candPos[c]) <= kBASE_THREAT);
			const int priority = hostileAtBase ? 2 : (forwardPool ? 1 : 0);
			if(priority < bestPriority) continue;
			if((priority == bestPriority) && (defense[c] > defense[best])) continue;

			for(int i = 0; i < numFresh; ++i)
			{
				if(done[i])
					continue;
				const Vector upos = PositionOf(m_Unit[fresh[i]].h);
				const float dUnit = DistanceXZ(upos, candPos[c]);
				float score = 0.55f * dEnemy + 0.35f * dUnit - 0.90f * lateral - 0.25f * midDist;
				if(mode != SECURE_SIDE)
					score = 0.65f * dUnit + 0.15f * lateral - ((mode == SECURE_AGGRESSIVE) ? 1.3f : 0.85f) * forward;
				if(candIsEnemy[c])
					score -= 180.0f;
				if(isMidPool && (mode == SECURE_SIDE))
					score += 700.0f;
				if(forward < -60.0f)
					score += 450.0f;
				if(candScavEnRoute[c])
					score += 120.0f;
				Vector route;
				if(!SecureRoute(Team, upos, candPos[c], candPool[c], route, -1, true))
					continue;
				if((route.x != 0.0f) || (route.z != 0.0f))
					score += 0.35f * (DistanceXZ(upos, route) + DistanceXZ(route, candPos[c]));

				if((priority > bestPriority) ||
					((priority == bestPriority) && ((defense[c] < defense[best]) || (score < bestScore) ||
						((defense[c] == defense[best]) && (score == bestScore) &&
							(CompareGroundPlace(candPos[c], candPos[best], candPool[c], candPool[best]) < 0)))))
				{
					best = c;
					bestUnit = i;
					bestScore = score;
					bestPriority = priority;
				}
			}
		}
		if((best < 0) || (bestUnit < 0))
			break;
		done[bestUnit] = true;
		const int u = fresh[bestUnit];
		Unit &U = m_Unit[u];
		const int bestCount = defense[best]++;
		const Handle pool = candPool[best];
		const Vector center = candPos[best];
		const Vector upos = PositionOf(U.h);

		U.job = true;
		U.role = ROLE_SECURE;
		U.post = pool;
		U.slot = bestCount;
		U.state = STATE_PATROL;
		U.target = 0;
		U.respondPost = 0;
		U.respondBase = false;
		U.orderCmd = CMD_NONE;
		U.viaX = 0.0f;
		U.viaZ = 0.0f;
		U.nextPatrol = 0;
		U.patrolStep = bestCount;
		U.shotSeen = GetLastEnemyShot(U.h);
		U.startTurn = m_Turn;
		U.movedX = upos.x;
		U.movedZ = upos.z;
		U.movedTurn = m_Turn;
		U.repairRetry = 0;
		U.repairSpot = 0;
		U.flankUntil = 0;

		Vector route;
		if(!SecureRoute(Team, upos, center, pool, route, -1, true))
		{
			done[bestUnit]=false; // Try the enemy perimeter after all pool assignments.
			continue;
		}
		U.viaX = route.x;
		U.viaZ = route.z;

		if((U.viaX != 0.0f) || (U.viaZ != 0.0f))
			GiveGoto(u, OnGround(U.viaX, U.viaZ));
		else if(candIsEnemy[best])
			GiveAttack(u, pool);
		else
		{
			const float angle = 1.5707963f * (float)bestCount;
			Vector goal;
			if(!CraftGround(upos, OnGround(center.x + kPATROL_RADIUS * sinf(angle), center.z + kPATROL_RADIUS * cosf(angle)), goal) ||
				!SecureRoute(Team, upos, goal, pool, route, -1, true))
			{
				done[bestUnit]=false;
				continue;
			}
			U.viaX = route.x;
			U.viaZ = route.z;
			GiveGoto(u, ((route.x != 0.0f) || (route.z != 0.0f)) ? route : goal);
			const int seconds = U.heavy ? kPATROL_SECONDS_HEAVY : kPATROL_SECONDS;
			// Same canonical phase as Patrol: place and pool slot, not the
			// registration index.
			int phase = (int)floorf(upos.x / 37.0f) + (int)floorf(upos.z / 41.0f) + bestCount;
			phase %= 5;
			if(phase < 0)
				phase += 5;
			U.nextPatrol = m_Turn + (seconds + phase) * m_TPS;
		}
		++startedCount;
		VrvLog("Secure Pools: team %d unit %d -> %s pool at (%.0f, %.0f) (safe route)",
			Team, U.h, candIsEnemy[best] ? "enemy" : "empty", center.x, center.z);
	}
	// A listed pool may have no usable approach for any selected craft. Its
	// mere presence must not skip the same perimeter fallback as zero pools.
	if(startedCount<numFresh) startedCount+=StartRingUnits(Team,fresh.data(),numFresh,done.data());
	for(int i = 0; i < numFresh; ++i)
		if(!done[i]) { ResumeDefend(fresh[i]); ++startedCount; }
	m_Dirty[Team] = true;
	m_NextTick = 0;
	decision.Accepted(static_cast<unsigned>(startedCount));
	return startedCount;
}

Handle UnitDefense::RetaliationTarget(int t, int TPS)
{
	constexpr float memorySeconds = 6.0f;
	constexpr int holdSeconds = 3;
	constexpr float switchRatio = 1.5f;
	const Handle turret = m_Turret[t].h;
	const int team = GetTeamNum(turret);
	if((size_t)t >= m_TurretRetaliation.size())
		m_TurretRetaliation.resize((size_t)t + 1);
	TurretRetaliation &state = m_TurretRetaliation[t];
	const float health = GetHealth(turret);
	const float damage = state.health >= 0.0f ? state.health - health : 0.0f;
	state.health = health;
	const float shot = GetLastEnemyShot(turret);
	const float age = GetTime() - shot;
	Handle exposed = shot > state.shot && age >= 0.0f && age < memorySeconds ? GetWhoShotMe(turret) : 0;
	if(exposed != 0)
	{
		char scls[64] = "";
		if(GetObjInfo(exposed, Get_GOClass, scls) && (strcmp(scls, "CLASS_PERSON") == 0))
			exposed = 0;
	}
	state.shot = shot;
	// T-1038 (SRC-909): the hull tells what the shot record did not. A hit
	// from a source the engine does not expose left the turret answering
	// nobody; the nearest enemy whose own reach already covers this post is
	// the attacker it can answer, and its pressure joins the same memory.
	Handle inferred = 0;
	if((exposed == 0) && (damage > 0.0f))
	{
		const Handle alarm = PostAlarm(team, PositionOf(turret));
		if((alarm != 0) && IsEnemyOf(team, alarm))
			inferred = alarm;
	}
	const Handle shooter = exposed ? exposed : inferred;
	// The engine exposes the last shooter for this turn. Estimate pressure from
	// the hull loss, discount old hits, and still answer hits masked by repair.
	const auto pressure = [&](const TurretThreat &threat) {
		const float remaining = 1.0f - (m_Turn - threat.hitTurn) / (memorySeconds * TPS);
		return threat.pressure * (std::max)(0.0f, remaining);
	};
	TurretThreat *hit = nullptr;
	TurretThreat *weakest = nullptr;
	bool hasThreat = false;
	for(TurretThreat &threat : state.threats)
	{
		if(threat.h && (pressure(threat) <= 0.0f || !IsEnemyOf(team, threat.h)))
			threat = {};
		hasThreat |= threat.h != 0;
		if(shooter && threat.h == shooter)
			hit = &threat;
		if((!threat.h || threat.h != state.target) && (!weakest || pressure(threat) < pressure(*weakest)))
			weakest = &threat;
	}
	if(shooter && IsEnemyOf(team, shooter))
	{
		hasThreat = true;
		const float weight = (std::max)(0.005f, damage);
		if(hit)
			*hit = {shooter, m_Turn, pressure(*hit) + weight};
		else if(weakest && weight > pressure(*weakest))
			*weakest = {shooter, m_Turn, weight};
	}

	Handle best = 0;
	if(hasThreat)
	{
		const Vector pos = PositionOf(turret);
		const float reach = WeaponReach(turret, m_Turn);
		const auto canFire = [&](Handle target) {
			return reach > 0.0f && DistanceXZ(pos, PositionOf(target)) <= reach && ClearFireLane(turret, target);
		};
		float switchPressure = 0.0f;
		for(const TurretThreat &threat : state.threats)
		{
			if(threat.h && threat.h == state.target && canFire(threat.h))
			{
				if(m_Turn - state.targetSince < holdSeconds * TPS)
					return state.target;
				best = state.target;
				switchPressure = pressure(threat) * switchRatio;
				break;
			}
		}
		float bestPressure = 0.0f;
		for(const TurretThreat &threat : state.threats)
		{
			const float score = pressure(threat);
			if(threat.h && score > switchPressure &&
				(score > bestPressure || (score == bestPressure && CompareCraftPlace(threat.h, best) < 0)) && canFire(threat.h))
			{
				best = threat.h;
				bestPressure = score;
			}
		}
	}
	if(state.target != best)
	{
		state.target = best;
		state.targetSince = m_Turn;
	}
	return best;
}

// Existing fight fields are synchronized/saved. On station they track this
// turret's own hit progress; transit fights retain their original meaning.
void UnitDefense::StationFire(int t, int TPS)
{
	Turret &T=m_Turret[t];
	if(!IsAlive2(T.h) || !IsDeployed(T.h) || IsPlayer(T.h) || (GetMaxAmmo(T.h)>0 && GetAmmo(T.h)<=kLOW_AMMO_RATIO)) return;
	const bool stationed = T.job != TURRET_NONE;
	const int command=GetCurrentCommand(T.h);
	if(command==CMD_ATTACK && !(stationed && T.orderCmd==CMD_ATTACK && T.fight && GetCurrentWho(T.h)==T.fight)) return;
	if(command!=CMD_NONE && command!=CMD_HUNT && command!=CMD_DEPLOY && command!=CMD_ATTACK) return;
	const Handle attacker = RetaliationTarget(t, TPS);
	if(!stationed)
	{
		if(attacker) FireAt(T.h, attacker, true);
		return;
	}
	if(attacker && attacker != T.fight && command == CMD_ATTACK)
	{
		Stop(T.h, kPLAYER_PRIORITY);
		T.orderCmd = CMD_NONE;
	}
	const int team=GetTeamNum(T.h);const Vector pos=PositionOf(T.h);
	const float reach=WeaponReach(T.h,m_Turn);
	if(reach<=0) return;
	auto isCombatTarget = [&](Handle h) -> bool {
		if(!h) return false;
		for(int i=0;i<m_NumFoes;++i) if(m_Foe[i].h==h && !m_Foe[i].soft) return true;
		for(int i=0;i<m_NumGuns;++i) if(m_Gun[i].h==h) return true;
		return false;
	};
	const auto isPilot = [](Handle x) -> bool {
		char c[64] = "";
		return (x != 0) && GetObjInfo(x, Get_GOClass, c) && (strcmp(c, "CLASS_PERSON") == 0);
	};
	Handle current = attacker ? attacker : (T.fight ? T.fight : GetTarget(T.h));
	if(!attacker && (!IsEnemyOf(team,current) || DistanceXZ(pos,PositionOf(current))>reach)) current=0;
	const bool currentIsCombat = isCombatTarget(current);
	const bool currentIsPilot = !currentIsCombat && isPilot(current);
	if(T.fight!=current) {T.fight=current;T.fightStarted=m_Turn;T.shotSeen=current?GetLastEnemyShot(current):0;}
	if(current) {
		const float hit=GetLastEnemyShot(current);
		if(hit>T.shotSeen && GetWhoShotMe(current)==T.h) {T.shotSeen=hit;T.fightStarted=m_Turn;}
		if(currentIsCombat && (attacker || (m_Turn-T.fightStarted<5*TPS && ClearFireLane(T.h,current)))) {FireAt(T.h,current,true);return;}
	} else if(m_Turn-T.fightStarted<TPS) return;
	for(int i=0;i<m_NumTurrets;++i) if(i!=t && m_Turret[i].job!=TURRET_NONE && m_Turret[i].h && IsAlive2(m_Turret[i].h) &&
		GetTeamNum(m_Turret[i].h)==team && CompareCraftPlace(T.h,m_Turret[i].h)==0) {T.fightStarted=m_Turn;return;}
	Handle best=0;float bestScore=0;int bestTier=2;bool ambiguous=false;
	const float maxDist=reach*0.95f, maxDist2=(maxDist+0.01f)*(maxDist+0.01f);
	// T-1080: pressure used to rescan every turret for every candidate, i.e.
	// O(turrets * candidates * turrets) in a busy base. The same counts are
	// snapshotted once per call: no turret's fight changes during this call,
	// so the values are identical, and the lookup is O(1). The small open-
	// addressed table falls back to the exact scan if it ever fills.
	enum { kPressureSlots = 2048 };
	Handle pressureKey[kPressureSlots] = {};
	int pressureCount[kPressureSlots] = {};
	int pressureUsed = 0;
	bool pressureOverflow = false;
	const auto pressureAdd = [&](Handle target) {
		if(pressureOverflow || target == 0) return;
		unsigned idx = (static_cast<unsigned>(target) * 2654435761u) & (kPressureSlots - 1);
		while(pressureKey[idx] != 0) {
			if(pressureKey[idx] == target) { ++pressureCount[idx]; return; }
			idx = (idx + 1) & (kPressureSlots - 1);
		}
		if(pressureUsed >= kPressureSlots - 1) { pressureOverflow = true; return; }
		pressureKey[idx] = target;
		pressureCount[idx] = 1;
		++pressureUsed;
	};
	for(int i=0;i<m_NumTurrets;++i) {
		const Turret &other=m_Turret[i];
		if(i!=t && other.h && IsAlive2(other.h) && GetTeamNum(other.h)==team) pressureAdd(other.fight);
	}
	const auto pressureOf = [&](Handle target) -> int {
		if(pressureOverflow) {
			int n=0;
			for(int i=0;i<m_NumTurrets;++i) {
				const Turret &other=m_Turret[i];
				if(i!=t && other.h && IsAlive2(other.h) && GetTeamNum(other.h)==team && other.fight==target) ++n;
			}
			return n;
		}
		unsigned idx = (static_cast<unsigned>(target) * 2654435761u) & (kPressureSlots - 1);
		while(pressureKey[idx] != 0) {
			if(pressureKey[idx] == target) return pressureCount[idx];
			idx = (idx + 1) & (kPressureSlots - 1);
		}
		return 0;
	};
	const auto consider=[&](Handle h, int tier) {
		if(h==current || h==best || !IsEnemyOf(team,h)) return;
		if(best && tier>bestTier) return;
		const Vector hp=PositionOf(h);const float ddx=hp.x-pos.x,ddz=hp.z-pos.z;
		if(ddx*ddx+ddz*ddz>maxDist2) return;
		const float distance=DistanceXZ(pos,hp);
		if(distance>maxDist) return;
		const float score=distance+60.0f*(float)pressureOf(h);
		const int cmp=best?CompareCraftPlace(h,best):-1;
		if(best && tier==bestTier && (score>bestScore || (score==bestScore && cmp>0))) return;
		if(!ClearFireLane(T.h,h)) return;
		if(!best || tier<bestTier || score<bestScore || (score==bestScore && cmp<0)) {best=h;bestTier=tier;bestScore=score;ambiguous=false;}
		else if(tier==bestTier && score==bestScore && cmp==0) ambiguous=true;
	};
	for(int i=0;i<m_NumFoes;++i) consider(m_Foe[i].h, m_Foe[i].soft ? 1 : 0);
	for(int i=0;i<m_NumGuns;++i) consider(m_Gun[i].h, 0);
	if(!current || currentIsCombat || currentIsPilot) {
		for(int i=0;i<m_NumSoft;++i) consider(m_Soft[i].h, m_SoftTier[i] == 2 ? 2 : 1);
	}
	if(current && !currentIsCombat) {
		// Rank the current target by the requested order (combat > service >
		// building > pilot): a better tier in reach preempts it, and the
		// stale-fight refresh below considers only same-or-better tiers, so a
		// service target is never replaced by a building and a pilot never
		// outranks anything.
		int currentTier = currentIsPilot ? 3 : 1;
		if(!currentIsPilot) {
			for(int i=0;i<m_NumSoft;++i) if(m_Soft[i].h==current) { currentTier = (m_SoftTier[i]==2) ? 2 : 1; break; }
		}
		const bool preempted = best && (bestTier < currentTier);
		if(!preempted) {
			if(m_Turn-T.fightStarted<5*TPS && ClearFireLane(T.h,current)) {FireAt(T.h,current,true);return;}
			if(!currentIsPilot) {
				for(int i=0;i<m_NumSoft;++i) {
					const int tier = (m_SoftTier[i]==2) ? 2 : 1;
					if(tier <= currentTier) consider(m_Soft[i].h, tier);
				}
			}
		}
	}
	T.fightStarted=m_Turn;
	if(!best || ambiguous) return; // No unique reachable alternative: never pack up or chase.
	if(command==CMD_ATTACK) {Stop(T.h,kPLAYER_PRIORITY);T.orderCmd=CMD_NONE;}
	T.fight=best;T.shotSeen=GetLastEnemyShot(best);
	FireAt(T.h,best,true);
	VrvLog("Turret fire: %d switches from %d to %s target %d",T.h,current,
		bestTier==0?"combat":(bestTier==1?"service":"building"),best);
}

// T-161 (SRC-141): a turret driving to its post was an easy kill. It answered
// the shooter but kept the Go To, so once the fight was over (or after the
// transit fight limit) it drove off again through the fire. The owner asked
// for the opposite: stop at once where it is shot at and deploy there. The
// place it guards becomes the ground it stands on, so the ordinary arrival
// path below stops it and deploys it after kDEPLOY_SECONDS; job, station and
// order stay the saved transit ones, so no save field is added and a loaded
// game digs in the same way. The Go To must still be the job's own: a player's
// order is never overridden.
bool UnitDefense::TurretDigInWhenShot(int t, const char *JobTag)
{
	Turret &T = m_Turret[t];
	if((T.job != TURRET_MOVING) && (T.job != TURRET_SECURE_MOVING) &&
		(T.job != TURRET_BASE_MOVING) && (T.job != TURRET_RING_MOVING))
		return false;
	if(IsDeployed(T.h))
		return false;
	const float shot = GetLastEnemyShot(T.h);
	if(shot <= T.shotSeen)
		return false;
	T.shotSeen = shot;
	const Handle shooter = GetWhoShotMe(T.h);
	const int team = GetTeamNum(T.h);
	if((shooter == 0) || !IsAround(shooter) || !IsAlive2(shooter) ||
		(GetTeamNum(shooter) == team) || IsTeamAllied(team, GetTeamNum(shooter)))
		return false;
	char scls[64] = "";
	if(GetObjInfo(shooter, Get_GOClass, scls) && (strcmp(scls, "CLASS_PERSON") == 0))
		return false;
	if((GetCurrentCommand(T.h) != CMD_GO) || !TurretGotoIsJobs(T))
		return false;
	const Vector pos = PositionOf(T.h);
	if(DistanceXZ(pos, OnGround(T.x, T.z)) <= kSTATION_ARRIVE)
		return false;
	const float postX = T.x, postZ = T.z;
	T.x = pos.x;
	T.z = pos.z;
	T.viaX = 0.0f;
	T.viaZ = 0.0f;
	T.started = m_Turn;
	T.deployOrdered = 0;
	T.fight = 0;
	T.fightStarted = 0;
	Stop(T.h, kPLAYER_PRIORITY);
	T.orderCmd = CMD_STOP;
	VrvLog("%s: turret %d shot on its way, stops where it is (%.0f, %.0f) instead of (%.0f, %.0f)",
		JobTag, T.h, pos.x, pos.z, postX, postZ);
	return true;
}

bool UnitDefense::HasIncomingServiceTruck(int Team, Handle Target)
{
	if(!Target || !IsAround(Target) || Team <= 0) return false;
	const Vector tp = PositionOf(Target);
	std::vector<Handle> all;
	if(!vrv::worldindex::CopyHandles(all, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); })) return false;
	const size_t count = all.size();
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = all[i];
		if(!h || h == Target || !IsAlive2(h)) continue;
		const int t = GetTeamNum(h);
		if(t != Team && !IsTeamAllied(Team, t)) continue;
		char cls[64] = "";
		if(!GetObjInfo(h, Get_GOClass, cls) ||
			(strcmp(cls, "CLASS_SERVICE") != 0 && strcmp(cls, "CLASS_SERVICEH") != 0))
			continue;
		if(GetCurrentWho(h) == Target && DistanceXZ(PositionOf(h), tp) <= 180.0f)
			return true;
	}
	return false;
}

bool UnitDefense::RelocateIdleTurret(Handle h, int Deepness)
{
	if(!h || !IsAround(h) || !IsAlive2(h) || IsPlayer(h)) return false;
	const int team = GetTeamNum(h);
	if(!IsHumanTeam(team)) return false;
	const Vector pos = PositionOf(h);
	int idx = -1;
	for(int t = 0; t < m_NumTurrets; ++t) if(m_Turret[t].h == h) { idx = t; break; }
	const bool hadStation = (idx >= 0 && m_Turret[idx].job != TURRET_NONE);
	if(hadStation)
	{
		const Turret &T = m_Turret[idx];
		// Only relocate a stationed turret that is already settled on a quiet
		// captured pool or backline post, never one already in transit or repairing.
		if(T.repairSpot != 0 || T.fight != 0) return false;
		if(T.job != TURRET_ON_STATION && T.job != TURRET_SECURE_ON_STATION) return false;
		if(T.pool && IsAround(T.pool))
		{
			const int pTeam = GetTeamNum(T.pool);
			if(pTeam != team && !IsTeamAllied(team, pTeam)) return false;
		}
		if(PlaceBaseTurret(h, Deepness, false, 60.0f))
		{
			ForgetSecure(h);
			return true;
		}
		return false;
	}
	if(StartBaseTurret(h, Deepness, false)) return true;
	SetCommand(h, CMD_HUNT, kPLAYER_PRIORITY);
	return true;
}

void UnitDefense::UpdateFreeTurretReload(int t, int TPS)
{
	Turret &T = m_Turret[t];
	if(!T.h || T.job != TURRET_NONE || !IsAlive2(T.h) || IsPlayer(T.h)) return;
	const int team = GetTeamNum(T.h);
	if(!IsHumanTeam(team)) return;
	if(m_TurretRetaliation.size() <= (size_t)t) m_TurretRetaliation.resize((size_t)t + 1);
	TurretRetaliation &R = m_TurretRetaliation[t];
	const int command = GetCurrentCommand(T.h);
	const Vector pos = PositionOf(T.h);
	const bool usesAmmo = GetMaxAmmo(T.h) > 0.0f;
	const float ammo = usesAmmo ? GetAmmo(T.h) : 1.0f;

	if(R.reloadState == 0)
	{
		const float repairRatio = (m_RepairRatio > 0.0f) ? vrv::orders::TeamPercent(team, 1, m_RepairRatio) : 0.0f;
		const bool needHealth = (repairRatio > 0.0f) && (GetHealth(T.h) < repairRatio);
		const bool needAmmo = usesAmmo && (ammo <= 0.02f);
		if((!needHealth && !needAmmo) || !IsDeployed(T.h) || m_Turn < R.reloadRetry) return;
		if(command != CMD_NONE && command != CMD_DEPLOY && command != CMD_DEFEND && command != CMD_HUNT) return;
		// While Pocket Service Pod charges remain, hold ground even at critical
		// HP and wait for cooldown/hit-block rather than undeploying to retreat.
		if(vrv::pocket::HasCharges(T.h)) { R.reloadRetry = m_Turn + 2 * TPS; return; }
		if(HasIncomingServiceTruck(team, T.h)) { R.reloadRetry = m_Turn + 3 * TPS; return; }
		const bool reloadOnly = needAmmo && !needHealth;
		bool depot = false;
		Handle spot = RepairSpot(team, pos, kREPAIR_POD_RANGE, depot, needHealth, needAmmo);
		if(spot == 0 && needAmmo) spot = RepairSpot(team, pos, 1000000.0f, depot, needHealth, true);
		if(spot == 0) { R.reloadRetry = m_Turn + kREPAIR_RETRY_SECONDS * TPS; return; }
		R.reloadState = 1;
		R.reloadSpot = spot;
		R.reloadDepot = depot ? 1 : 0;
		R.reloadOnly = reloadOnly ? 1 : 0;
		R.reloadStarted = m_Turn;
		R.reloadHomeX = pos.x;
		R.reloadHomeZ = pos.z;
		SendForRepair(T.h, spot, depot, reloadOnly);
		VrvLog("Turret %s: %d (hp %.0f%%, ammo %.0f%%) goes to %s, returns to (%.0f, %.0f)",
			reloadOnly ? "reload" : "repair", T.h, 100.0f * GetHealth(T.h), 100.0f * ammo,
			depot ? "service bay/armory" : "pod", R.reloadHomeX, R.reloadHomeZ);
		return;
	}

	if(R.reloadState == 1)
	{
		if(m_Turn - R.reloadStarted < (TPS + 1) / 2) return;
		if(command != CMD_GET_RELOAD && command != CMD_GET_REPAIR && command != CMD_GO &&
			command != CMD_NONE && command != CMD_STOP && command != CMD_UNDEPLOY)
		{
			R.reloadState = 0; R.reloadSpot = 0;
			return;
		}
		if((command == CMD_GET_RELOAD || command == CMD_GET_REPAIR) &&
			GetCurrentWho(T.h) != 0 && GetCurrentWho(T.h) != R.reloadSpot)
		{
			R.reloadState = 0; R.reloadSpot = 0;
			return;
		}
		if(command == CMD_GO && IsAround(R.reloadSpot) &&
			DistanceXZ(GetCurrentCommandWhere(T.h), PositionOf(R.reloadSpot)) > (R.reloadDepot ? kDEPOT_APPROACH + 10.0f : kSTATION_OK))
		{
			R.reloadState = 0; R.reloadSpot = 0;
			return;
		}
		const bool reloadOnly = (R.reloadOnly != 0);
		const bool healed = reloadOnly || (m_RepairRatio <= 0.0f) ||
			vrv::orders::TeamPercent(team, 1, m_RepairRatio) <= 0.0f || (GetHealth(T.h) >= kREPAIRED);
		const bool reloaded = !usesAmmo || ammo >= 0.85f;
		const bool gone = !R.reloadSpot || !IsAround(R.reloadSpot);
		const bool tooLong = (m_Turn - R.reloadStarted) > kREPAIR_MAX_SECONDS * TPS;
		if(!(healed && reloaded) && !gone && !tooLong)
		{
			if(R.reloadDepot && command != CMD_GET_RELOAD && command != CMD_GET_REPAIR && command != CMD_GO)
				SendForRepair(T.h, R.reloadSpot, true, reloadOnly);
			return;
		}
		R.reloadState = 2;
		R.reloadSpot = 0;
		R.reloadStarted = m_Turn;
		Goto(T.h, OnGround(R.reloadHomeX, R.reloadHomeZ), kPLAYER_PRIORITY);
		VrvLog("Turret %s: %d back (hp %.0f%%, ammo %.0f%%), returning to (%.0f, %.0f)",
			reloadOnly ? "reload" : "repair", T.h, 100.0f * GetHealth(T.h), 100.0f * ammo, R.reloadHomeX, R.reloadHomeZ);
		return;
	}

	// reloadState == 2: driving back to original deployed post, then re-deploying.
	if(m_Turn - R.reloadStarted < (TPS + 1) / 2) return;
	if(command != CMD_GO && command != CMD_NONE && command != CMD_STOP && command != CMD_DEPLOY)
	{
		R.reloadState = 0;
		return;
	}
	const Vector home = OnGround(R.reloadHomeX, R.reloadHomeZ);
	if(command == CMD_GO && DistanceXZ(GetCurrentCommandWhere(T.h), home) > kSTATION_OK * 2.0f)
	{
		R.reloadState = 0;
		return;
	}
	const float dist = DistanceXZ(pos, home);
	if(dist <= kSTATION_ARRIVE || command == CMD_NONE || (m_Turn - R.reloadStarted) > kTURRET_GIVE_UP_SECONDS * TPS)
	{
		if(!IsDeployed(T.h)) SetCommand(T.h, CMD_DEPLOY, kPLAYER_PRIORITY);
		R.reloadState = 0;
		R.reloadRetry = m_Turn + 5 * TPS;
		VrvLog("Turret reload: %d returned and re-deployed at (%.0f, %.0f)", T.h, pos.x, pos.z);
	}
}

void UnitDefense::UpdateTurret(int t, int TPS)
{
	Turret &T = m_Turret[t];
	// Expensive ground/route validation is spread across half a second.
	// Manual orders, lost anchors and transit deadlines still run every poll.
	const int period=std::max(2,(TPS+1)/2);
	const bool finite=std::isfinite(T.x) && std::isfinite(T.z);
	const unsigned phase=finite?(static_cast<unsigned>(fabsf(T.x)*3)+static_cast<unsigned>(fabsf(T.z)*5)+static_cast<unsigned>(T.slot))%period:0;
	const bool validate=!m_NextTick || !finite || (m_Turn+static_cast<int>(phase))%period<2;
	const int command = GetCurrentCommand(T.h);
	const Vector station = OnGround(T.x, T.z);
	const Vector pos = PositionOf(T.h);
	const float dist = DistanceXZ(pos, station);
	bool secure = (T.job == TURRET_SECURE_MOVING) || (T.job == TURRET_SECURE_ON_STATION);
	const bool perimeter = (T.job == TURRET_BASE_MOVING) || (T.job == TURRET_BASE_ON_STATION);
	const bool ring = (T.job == TURRET_RING_MOVING) || (T.job == TURRET_RING_ON_STATION);
	const char *jobTag = ring ? "Secure Pools perimeter" : perimeter ? "Defend base" : secure ? "Secure Pools" : "Defend Pools";
	// Repair belongs to the whole defense job, including a deployed post.
	// A new player order still wins. Decide before digging in: a repair trip
	// must keep its reserved post even when the turret is shot on the way.
	// Reuse the staggered half-second validation cadence for destination
	// searches; a hurt post with no available aid must not scan every poll.
	if((T.repairSpot == 0) && validate)
	{
		const int team = GetTeamNum(T.h);
		const float repairRatio = (m_RepairRatio > 0.0f) ? vrv::orders::TeamPercent(team, 1, m_RepairRatio) : 0.0f;
		// While Pocket Service Pod charges remain, a turret stays at its post
		// even at critical HP and waits for Pocket Pod cooldown/hit-block rather
		// than undeploying and retreating to a bay or pod.
		const bool hasPocket = vrv::pocket::HasCharges(T.h);
		const bool needHealth = (repairRatio > 0.0f) && (GetHealth(T.h) < repairRatio) && !hasPocket;
		const bool usesAmmo = GetMaxAmmo(T.h) > 0.0f;
		const bool needAmmo = usesAmmo && (GetAmmo(T.h) <= 0.02f) && !hasPocket && !HasIncomingServiceTruck(team, T.h);
		if((needHealth || needAmmo) &&
			IsAutonomousOrder(T.h, command, GetCurrentWho(T.h)))
		{
			bool depot = false;
			Handle spot = RepairSpot(team, pos, kREPAIR_POD_RANGE, depot, needHealth, needAmmo);
			if(spot == 0 && needAmmo)
				spot = RepairSpot(team, pos, 1000000.0f, depot, needHealth, true);
			if(spot != 0)
			{
				const bool reloadOnly = needAmmo && !needHealth;
				T.job = perimeter ? TURRET_BASE_MOVING : ring ? TURRET_RING_MOVING : secure ? TURRET_SECURE_MOVING : TURRET_MOVING;
				T.started = m_Turn;
				T.deployOrdered = 0;
				T.fight = 0;
				T.fightStarted = 0;
				T.shotSeen = GetLastEnemyShot(T.h);
				T.repairSpot = spot;
				T.repairDepot = depot ? 1 : 0;
				T.repairStarted = m_Turn;
				T.orderCmd = reloadOnly ? CMD_GET_RELOAD : CMD_GET_REPAIR;
				SendForRepair(T.h, spot, depot, reloadOnly);
				VrvLog("%s: turret %d (hp %.0f%%, ammo %.0f%%) goes for %s first, then to (%.0f, %.0f)",
					jobTag, T.h, 100.0f * GetHealth(T.h), usesAmmo ? 100.0f * GetAmmo(T.h) : 100.0f,
					reloadOnly ? "reload" : "repair", T.x, T.z);
				return;
			}
		}
	}
	if(T.repairSpot != 0)
	{
		// The repair/reload trip before its post. Another order (the player's) ends
		// the job; resupplied, or with the spot gone or the trip too long, it
		// drives on to its post.
		if(m_Turn-T.started < (TPS+1)/2) return;
		if((command != CMD_GET_REPAIR) && (command != CMD_GET_RELOAD) && (command != CMD_GO) &&
			(command != CMD_NONE) && (command != CMD_STOP) && (command != CMD_UNDEPLOY))
		{
			VrvLog("%s: turret %d got command %d on its resupply trip, job off", jobTag, T.h, command);
			T.job=TURRET_NONE; T.repairSpot=0; T.fight=0;
			return;
		}
		const bool otherRepair = (command==CMD_GET_REPAIR || command==CMD_GET_RELOAD) &&
			GetCurrentWho(T.h)!=0 && GetCurrentWho(T.h)!=T.repairSpot;
		const bool otherGoto = command==CMD_GO && IsAround(T.repairSpot) &&
			DistanceXZ(GetCurrentCommandWhere(T.h),PositionOf(T.repairSpot)) > (T.repairDepot ? kDEPOT_APPROACH+10.0f : kSTATION_OK);
		if(otherRepair || otherGoto) {T.job=TURRET_NONE;T.repairSpot=0;T.fight=0;return;}
		const float health = GetHealth(T.h);
		const bool reloadOnly = (T.orderCmd == CMD_GET_RELOAD);
		const bool healed = reloadOnly || (m_RepairRatio <= 0.0f) || vrv::orders::TeamPercent(GetTeamNum(T.h),1,m_RepairRatio)<=0.0f || health >= kREPAIRED;
		const bool usesAmmo = GetMaxAmmo(T.h) > 0.0f;
		const bool reloaded = !usesAmmo || (GetAmmo(T.h) >= 0.85f);
		const bool gone = !IsAround(T.repairSpot);
		const bool tooLong = (m_Turn-T.repairStarted) > kREPAIR_MAX_SECONDS*TPS;
		if(!(healed && reloaded) && !gone && !tooLong)
		{
			// At a bay: close in, then ask it for repair/reload.
			if(T.repairDepot && (command != CMD_GET_REPAIR) && (command != CMD_GET_RELOAD) && (command != CMD_GO))
				SendForRepair(T.h, T.repairSpot, true, reloadOnly);
			return;
		}
		VrvLog("%s: turret %d back from resupply (hp %.0f%%, ammo %.0f%%), on to its post",
			jobTag, T.h, 100.0f*health, usesAmmo ? 100.0f*GetAmmo(T.h) : 100.0f);
		T.repairSpot=0; T.started=m_Turn; T.orderCmd=CMD_GO;
		T.shotSeen=GetLastEnemyShot(T.h); // Shots during repair do not move the reserved return post.
		const bool hasVia = T.viaX != 0 || T.viaZ != 0;
		Goto(T.h, hasVia ? OnGround(T.viaX,T.viaZ) : station, kPLAYER_PRIORITY);
		return;
	}
	// T-161: other transit turrets stop and deploy when shot. Repairing
	// turrets have already returned above and keep heading for their aid.
	if(TurretDigInWhenShot(t, jobTag))
		return;
	if(perimeter)
	{
		// The engine can still expose the previous order for a few turns.
		if(m_Turn-T.started < (TPS+1)/2) return;
		if(!IsAutonomousOrder(T.h,command,GetCurrentWho(T.h))) { T.job=TURRET_NONE; T.fight=0; return; }
		const bool lost = !T.pool || !IsAround(T.pool) ||
			!(GetTeamNum(T.pool)==GetTeamNum(T.h) || IsTeamAllied(GetTeamNum(T.h),GetTeamNum(T.pool)));
		const bool stalled = T.job==TURRET_BASE_MOVING && dist>kSTATION_STOPPED &&
			(m_Turn-T.started > kTURRET_GIVE_UP_SECONDS*TPS);
		const DefenseArea area;
		const int team = GetTeamNum(T.h);
		const Vector home = lost ? pos : PositionOf(T.pool);
		const Handle enemyBase = EnemyBase(team,home);
		const Vector enemy = enemyBase ? PositionOf(enemyBase) :
			Vector(0.5f*(area.minX+area.maxX),0,0.5f*(area.minZ+area.maxZ));
		const float bearing = DistanceXZ(home,enemy), radius = DistanceXZ(home,station);
		const float forward = (station.x-home.x)*(enemy.x-home.x)+(station.z-home.z)*(enemy.z-home.z);
		const bool wrongSide = bearing > 1.0f && forward < 0.17f*bearing*radius;
		const bool hasVia = T.viaX != 0 || T.viaZ != 0;
		const Vector next = hasVia ? OnGround(T.viaX,T.viaZ) : station;
		// Revalidate saved stations and changed maps/bases too. Explicit player
		// orders were handled above and are never replaced by this recovery.
		const Vector legFrom = BuildingExitStart(pos, next, !lost ? &home : nullptr);
		const bool unsafe = validate && (!area.Inside(station) || !area.Inside(next) || !PlanFlat(station.x,station.z) ||
			!DefenseTravelGround(legFrom,next) || (hasVia && !DefenseTravelGround(next,station)));
		const float enemyClearance = (enemyBase && (bearing > 0.0f))
			? std::min(400.0f, std::max(140.0f, bearing * 0.55f))
			: 400.0f;
		if(lost || stalled || unsafe || (validate && (wrongSide || radius > 700.0f ||
			NearEnemyBase(team,station,enemyClearance))))
		{
			const Handle handle=T.h; const int depth=T.slot;
			if(!PlaceBaseTurret(handle,depth,false)) { m_Turret[t].job=TURRET_NONE; Stop(handle,kPLAYER_PRIORITY); }
			return;
		}
	}
	if(ring)
	{
		if(m_Turn-T.started < (TPS+1)/2) return;
		if(!IsAutonomousOrder(T.h,command,GetCurrentWho(T.h))) { T.job=TURRET_NONE; T.fight=0; return; }
		// The base the post closes is the whole point of the post: with the
		// base gone, or the ground gone (a changed map), the turret picks a
		// post again on the next ring, or goes back to Defend.
		const int team = GetTeamNum(T.h);
		const bool lost = (T.pool == 0) || !IsAround(T.pool) || !IsEnemyOf(team, T.pool);
		const bool stalled = (T.job == TURRET_RING_MOVING) && (dist > kSTATION_STOPPED) &&
			(m_Turn - T.started > kTURRET_GIVE_UP_SECONDS * TPS);
		const DefenseArea area;
		// A post inside the base's own guns is no blockade: its reach sets
		// the ring, so a weapon upgrade that now covers the post gives it up.
		const bool via = T.viaX != 0 || T.viaZ != 0;
		const Vector next = via ? OnGround(T.viaX,T.viaZ) : station;
		// An aggressive direct fallback delegates the approach to engine
		// pathfinding. Reapplying our straight-line travel gate on the next
		// tick cancelled exactly the order that fallback had just admitted.
		const bool unsafe = validate && (!area.Inside(station) || !PlanFlat(station.x,station.z) ||
			!SecurePoolSafe(team,station,station,0,SECURE_AGGRESSIVE,false,true) ||
			(T.job==TURRET_RING_ON_STATION && (!area.Inside(next) ||
			!DefenseTravelGround(pos,next) || (via && !DefenseTravelGround(next,station)))));
		if(lost || stalled || unsafe)
		{
			char taken = 0;
			// Release the invalid reservation before searching, including a
			// timed-out route; keeping an on-station job would preserve it.
			T.job = TURRET_NONE;
			if(!StartRingTurrets(team, &t, 1, &taken, 1))
				ResumeTurretDefend(t);
			return;
		}
	}
	if(secure)
	{
		const bool nav=T.slot>=kSECURE_NAV_SLOT;
		const int team=GetTeamNum(T.h);
		if(validate && nav && m_Turn-T.started>=10*TPS && IsAutonomousOrder(T.h,command,GetCurrentWho(T.h)) &&
			(BetterSecureNav(team,T.pool) || DistanceXZ(PositionOf(T.pool),station)>160.0f))
		{ StartSecureTurrets(team,&T.h,1,m_Deposit,m_NumDeposits);return; }
		// Store the accepted policy in the existing saved slot integer. Old
		// jobs have a plain angle slot; adopt their loaded policy once.
		if(T.slot < kNUM_SLOTS) T.slot += (GetSecureMode(GetTeamNum(T.h))+1)*kNUM_SLOTS;
		const int orderMode = (T.slot%kSECURE_NAV_SLOT)/kNUM_SLOTS-1;
		const bool via = (T.viaX != 0.0f) || (T.viaZ != 0.0f);
		const bool ourGoto = (command == CMD_GO) && (T.orderCmd == CMD_GO) && TurretGotoIsJobs(T);
		const bool ourFight = (command == CMD_ATTACK) && (T.fight != 0) && (GetCurrentWho(T.h) == T.fight);
		if(!ourGoto && !ourFight && (command != CMD_NONE) && (command != CMD_HUNT) &&
			(command != CMD_STOP) && (command != CMD_DEPLOY) && (command != CMD_UNDEPLOY))
		{
			T.job = TURRET_NONE; // A new player order takes precedence over retreat.
			T.fight = 0;
			return;
		}
		const Vector pool = ((T.pool != 0) && IsAround(T.pool)) ? PositionOf(T.pool) : station;
		const Vector next = via ? OnGround(T.viaX, T.viaZ) : station;
		// A turret in transit stands on its own approach leg, so testing that
		// leg from where it is now failed on every turn an enemy gun's reach
		// covered the road, and the turret was sent home before arriving.
		// While moving, judge the leg it is about to drive and keep going.
		// Enemy craft were weighed when the pool was chosen; after that only
		// fixed threats count. Judging every passing craft made a deployed
		// turret pack up and leave the moment the enemy it was sent against
		// arrived, and made a moving one swap pools back and forth.
		const bool roadSafe = !validate || ((T.job == TURRET_SECURE_MOVING)
			? SecurePoolSafe(GetTeamNum(T.h), next, pool, T.pool, orderMode, false, true)
			: (SecurePoolSafe(GetTeamNum(T.h), pos, next, T.pool, orderMode, false, true) &&
			   SecurePoolSafe(GetTeamNum(T.h), next, pool, T.pool, orderMode, false, true)));
		if(!roadSafe)
		{
			StartSecureTurrets(GetTeamNum(T.h), &T.h, 1, m_Deposit, m_NumDeposits, orderMode);
			return;
		}
	}

	if(!secure && !perimeter && !ring)
	{
		// Its pool's object is gone: a deployed scavenger or extractor at the
		// same spot is the same pool (an upgrade makes a new object); else the
		// pool is lost and the turret does Defend Pools again, to another one.
		if((T.pool == 0) || !IsAround(T.pool))
		{
			const int team = GetTeamNum(T.h);
			for(int i = 0; i < m_NumScavEntries; ++i)
			{
				const ScavEntry &e = m_ScavEntry[i];
				if(((e.team == team) || IsTeamAllied(team, e.team)) && e.deployed &&
					(e.h != 0) && IsAround(e.h) && (DistanceXZ(e.pos, station) < kSTATION_DISTANCE + 15.0f))
				{
					T.pool = e.h;
					break;
				}
			}
		}
		if((T.pool == 0) || !IsAround(T.pool))
		{
			if((command == CMD_NONE) || (command == CMD_GO) || (command == CMD_DEPLOY) || (command == CMD_STOP))
			{
				VrvLog("Defend Pools: turret %d lost its pool, looks for another", T.h);
				T.job = TURRET_NONE;
				T.fight = 0;
				SetCommand(T.h, CMD_HUNT, kPLAYER_PRIORITY);
				return;
			}
		}
	}
	else if(secure)
	{
		// For Secure Pools: if a friendly scavenger/extractor deployed here, switch to Defend Pools.
		const int team = GetTeamNum(T.h);
		const Vector center = ((T.pool != 0) && IsAround(T.pool)) ? PositionOf(T.pool) : station;
		for(int i = 0; i < m_NumScavEntries; ++i)
		{
			const ScavEntry &e = m_ScavEntry[i];
			if(((e.team == team) || IsTeamAllied(team, e.team)) && e.deployed &&
				(DistanceXZ(e.pos, center) < 45.0f))
			{
				if(T.slot>=kSECURE_NAV_SLOT) break; // Reassess its frontline value, retain the Nav identity.
				VrvLog("Secure Pools: turret %d pool is now friendly extractor %d, switching to Defend Pools", T.h, e.h);
				T.pool = e.h;
				T.job = (T.job == TURRET_SECURE_ON_STATION) ? TURRET_ON_STATION : TURRET_MOVING;
				secure = false;
				jobTag = "Defend Pools";
				break;
			}
		}
		// An enemy extractor killed here exposes the deposit underneath.
		if((T.pool != 0) && !IsAround(T.pool))
			for(int d = 0; d < m_NumDeposits; ++d)
				if(IsAround(m_Deposit[d]) && (DistanceXZ(PositionOf(m_Deposit[d]), station) < 200.0f))
				{ T.pool = m_Deposit[d]; break; }
		if(T.pool == 0 || !IsAround(T.pool)) {
			const int mode=(T.slot%kSECURE_NAV_SLOT)/kNUM_SLOTS-1;
			StartSecureTurrets(team,&T.h,1,m_Deposit,m_NumDeposits,mode);
			return;
		}
	}

	// Clear only the assigned isolated, deployed extractor. Never chase a
	// mobile scavenger off the zone.
	// T-655: from the turret's place, deployed: an Attack at first contact 150 m
	// out stopped turrets in a column short of their places, the rear ones with
	// a friendly in the line never fired, and 60 s later the fight limit took
	// them off the job beside a live extractor. StationFire does the firing and
	// never packs up. No limit here: out of ammo it stays, its ammo comes back
	// (measured: empty after ~90 s of fire, every round regained goes on firing).
	if(secure && (T.viaX == 0.0f) && (T.viaZ == 0.0f))
	{
		const Vector center = ((T.pool != 0) && IsAround(T.pool)) ? PositionOf(T.pool) : station;
		Handle clearTarget = 0;
		for(int i = 0; i < m_NumScavEntries; ++i)
			if(m_ScavEntry[i].deployed && IsEnemyOf(GetTeamNum(T.h), m_ScavEntry[i].h) &&
				(DistanceXZ(m_ScavEntry[i].pos, center) < kCLEAR_EXTRACTOR_RANGE)) clearTarget = m_ScavEntry[i].h;
		if((clearTarget == 0) && T.slot<kSECURE_NAV_SLOT && IsEnemyOf(GetTeamNum(T.h), T.pool))
		{ StartSecureTurrets(GetTeamNum(T.h), &T.h, 1, m_Deposit, m_NumDeposits); return; }
		if((clearTarget != 0) && (T.job == TURRET_SECURE_ON_STATION))
		{
			if(IsDeployed(T.h) && !IsPlayer(T.h))
			{
				const float reach = WeaponReach(T.h, m_Turn);
				const Vector clearAt = PositionOf(clearTarget);
				if(((reach <= 0.0f) || CanHitFrom(pos, clearAt, reach, 0.0f)) && ClearFireLane(T.h, clearTarget))
				{
					T.deployOrdered = 0;
					if(T.fight == 0)
					{
						VrvLog("Secure Pools: turret %d clears extractor %d from %.0f m", T.h, clearTarget, DistanceXZ(pos, clearAt));
						T.fight = clearTarget; T.fightStarted = m_Turn; T.shotSeen = GetLastEnemyShot(clearTarget);
					}
				}
				else if(T.deployOrdered == 0)
					// On its place this field has no other use: since when it cannot hit.
					T.deployOrdered = m_Turn;
				else if(validate && (reach > 0.0f) && ((m_Turn - T.deployOrdered) >= kCLEAR_REPLAN_SECONDS * TPS) &&
					((GetTime() - GetLastEnemyShot(T.h)) >= kCLEAR_QUIET_SECONDS) && (T.pool != 0) && IsAround(T.pool))
				{
					T.deployOrdered = m_Turn;
					Vector place, via;
					if(SecureStation(GetTeamNum(T.h), T.h, T.pool, station, place, via, SECURE_AGGRESSIVE) &&
						CanHitFrom(place, clearAt, reach, kSTATION_ARRIVE) && (DistanceXZ(place, pos) >= kPLACE_TAKEN))
					{
						VrvLog("Secure Pools: turret %d cannot hit extractor %d from here (%.0f m, reach %.0f), moves to (%.0f, %.0f)",
							T.h, clearTarget, DistanceXZ(pos, clearAt), reach, place.x, place.z);
						T.x = place.x; T.z = place.z; T.viaX = via.x; T.viaZ = via.z;
						T.job = TURRET_SECURE_MOVING;
						T.started = m_Turn;
						T.deployOrdered = 0;
						T.shotSeen = GetLastEnemyShot(T.h);
						T.fight = 0; T.fightStarted = 0;
						Goto(T.h, ((via.x != 0.0f) || (via.z != 0.0f)) ? OnGround(via.x, via.z) : OnGround(place.x, place.z), kPLAYER_PRIORITY);
						T.orderCmd = CMD_GO;
						return;
					}
				}
			}
		}
	}

	if((T.job == TURRET_ON_STATION) || (T.job == TURRET_SECURE_ON_STATION) || (T.job == TURRET_BASE_ON_STATION) ||
		(T.job == TURRET_RING_ON_STATION))
	{
		// Done; it counts for its pool until the player moves it. Pushed off
		// its place, it drives back.
		if((command != CMD_NONE) && (command != CMD_DEPLOY) && (command != CMD_ATTACK) && (command != CMD_UNDEPLOY) &&
			!(command == CMD_HUNT && IsDeployed(T.h)))
			T.job = TURRET_NONE;
		else if((dist > 3.0f * kSTATION_OK) && (command == CMD_NONE))
		{
			// A deployed turret pushed off its place packs up for this Go To
			// by itself, so the deployed flag is not a reason to stay away.
			VrvLog("%s: turret %d off its place (%.0f m), drives back", jobTag, T.h, dist);
			T.job = perimeter ? TURRET_BASE_MOVING : ring ? TURRET_RING_MOVING : secure ? TURRET_SECURE_MOVING : TURRET_MOVING;
			T.started = m_Turn;
			T.deployOrdered = 0;
			T.shotSeen = GetLastEnemyShot(T.h);
			T.fight=0;T.fightStarted=0;
			Goto(T.h, station, kPLAYER_PRIORITY);
			T.orderCmd = CMD_GO;
		}
		else StationFire(t,TPS);
		return;
	}

	const bool hasVia = (T.viaX != 0.0f) || (T.viaZ != 0.0f);
	if(hasVia && (DistanceXZ(pos, OnGround(T.viaX, T.viaZ)) <= 65.0f) &&
		(!ring || SecurePoolSafe(GetTeamNum(T.h),pos,station,0,SECURE_AGGRESSIVE,false,true)))
	{
		T.viaX = 0.0f;
		T.viaZ = 0.0f;
		if(T.fight == 0)
		{
			Goto(T.h, station, kPLAYER_PRIORITY);
			T.orderCmd = CMD_GO;
		}
	}
	const Vector nextGoal = ((T.viaX != 0.0f) || (T.viaZ != 0.0f)) ? OnGround(T.viaX, T.viaZ) : station;

	// Answering a shooter on its way: until the shooter is gone (or the fight
	// takes too long), then on to its place. Another order is the player's.
	if(T.fight != 0)
	{
		const bool onTarget = (command == CMD_ATTACK) && (GetCurrentWho(T.h) == T.fight);
		const bool tooLong = (m_Turn - T.fightStarted) > (kTURRET_FIGHT_SECONDS * TPS);
		if(onTarget && IsEnemyOf(GetTeamNum(T.h), T.fight) && !tooLong)
			return;
		if(!onTarget && (command != CMD_NONE) && (command != CMD_STOP) && (command != CMD_DEPLOY) && (command != CMD_UNDEPLOY))
		{
			VrvLog("%s: turret %d got command %d in its fight, job off", jobTag, T.h, command);
			T.job = TURRET_NONE;
			T.fight = 0;
			return;
		}
		T.fight = 0;
		T.shotSeen = GetLastEnemyShot(T.h);
		T.deployOrdered = 0;
		Goto(T.h, nextGoal, kPLAYER_PRIORITY);
		T.orderCmd = CMD_GO;
		VrvLog("%s: turret %d goes on to its place (%.0f m)", jobTag, T.h, dist);
		return;
	}
	// Shot on its way: answer the shooter at once.
	if((command == CMD_GO) && (T.orderCmd == CMD_GO))
	{
		const float shot = GetLastEnemyShot(T.h);
		if(shot > T.shotSeen)
		{
			T.shotSeen = shot;
			const Handle shooter = GetWhoShotMe(T.h);
			char scls[64] = "";
			const bool shooterIsPilot = (shooter != 0) && GetObjInfo(shooter, Get_GOClass, scls) && (strcmp(scls, "CLASS_PERSON") == 0);
			if(!shooterIsPilot && IsEnemyOf(GetTeamNum(T.h), shooter))
			{
				Attack(T.h, shooter, kPLAYER_PRIORITY);
				T.fight = shooter;
				T.fightStarted = m_Turn;
				VrvLog("%s: turret %d shot on its way, attacks %d", jobTag, T.h, shooter);
				return;
			}
		}
	}

	bool ours = (command == CMD_NONE) || (command == CMD_HUNT) || (command == CMD_STOP) ||
		(command == CMD_DEPLOY) || (command == CMD_UNDEPLOY);
	// A Go To of the player's own goes elsewhere.
	if((command == CMD_GO) && (T.orderCmd == CMD_GO))
		ours = TurretGotoIsJobs(T);
	if(!ours)
	{
		const Vector where = GetCurrentCommandWhere(T.h);
		VrvLog("%s: turret %d got command %d (to %.0f, %.0f), job off", jobTag, T.h, command, where.x, where.z);
		T.job = TURRET_NONE;
		return;
	}

	if(IsDeployed(T.h))
	{
		if((dist <= kSTATION_OK) || (T.deployOrdered != 0))
		{
			T.job = perimeter ? TURRET_BASE_ON_STATION : ring ? TURRET_RING_ON_STATION : secure ? TURRET_SECURE_ON_STATION : TURRET_ON_STATION;
			VrvLog("%s: turret %d deployed %.0f m from its place", jobTag, T.h, dist);
			return;
		}
		if(command != CMD_GO)
		{
			Goto(T.h, nextGoal, kPLAYER_PRIORITY);
			T.orderCmd = CMD_GO;
		}
		return;
	}

	// There: a turret deploys by itself once it stops; a deploy order only
	// if it has not after kDEPLOY_SECONDS (and again that often).
	const bool tooLong = (m_Turn - T.started) > (kTURRET_GIVE_UP_SECONDS * TPS);
	if((dist <= kSTATION_ARRIVE) || ((command == CMD_NONE) && (dist <= kSTATION_STOPPED)) || tooLong)
	{
		if(T.deployOrdered == 0)
		{
			T.deployOrdered = m_Turn;
			if(command != CMD_NONE)
			{
				Stop(T.h, kPLAYER_PRIORITY);
				T.orderCmd = CMD_STOP;
			}
		}
		else if((m_Turn - T.deployOrdered) >= kDEPLOY_SECONDS * TPS)
		{
			T.deployOrdered = m_Turn;
			Deploy(T.h);
			T.orderCmd = CMD_DEPLOY;
			VrvLog("%s: turret %d not deployed %.0f m from its place, deploy order", jobTag, T.h, dist);
		}
		return;
	}
	if((command == CMD_NONE) || (command == CMD_HUNT) || (command == CMD_STOP))
	{
		Goto(T.h, nextGoal, kPLAYER_PRIORITY);
		T.orderCmd = CMD_GO;
	}
}

// --------------------------------------------------------------------------

// T-786: where a slow turn goes. With Hunt-Destroy on 30+ units a turn held
// ~0.5 s in the Defend jobs (MotionTrace slow phase=defense), and every frame
// then made ten such turns. One line per slow turn: the first few, then every
// fiftieth, so the log stays readable.
namespace {
struct DefWatch
{
	using Clock = std::chrono::steady_clock;
	Clock::time_point start = Clock::now(), last = start;
	struct LapEntry { const char *name; unsigned long long us; } laps[12];
	int count = 0, turn = 0;
	DefWatch() { for(int i = 0; i < kSUBS; ++i) { g_subUs[i] = 0; g_subCalls[i] = 0; } }
	static unsigned long long Micros(Clock::time_point a, Clock::time_point b)
	{
		return (unsigned long long)std::chrono::duration_cast<std::chrono::microseconds>(b - a).count();
	}
	void Mark(const char *name)
	{
		const Clock::time_point now = Clock::now();
		if(count < 12) { laps[count].name = name; laps[count].us = Micros(last, now); ++count; }
		last = now;
	}
	~DefWatch()
	{
		const Clock::time_point now = Clock::now();
		const unsigned long long total = Micros(start, now);
		if(total < 20000) return;
		static int seen = 0;
		++seen;
		if((seen > 5) && (seen % 50)) return;
		char line[512];
		int n = snprintf(line, sizeof(line), "Defend: turn %d took %llu ms", turn, total / 1000);
		for(int i = 0; (i < count) && (n > 0) && (n < (int)sizeof(line) - 48); ++i)
			n += snprintf(line + n, sizeof(line) - n, ", %s %llu", laps[i].name, laps[i].us / 1000);
		if((n > 0) && (n < (int)sizeof(line) - 24))
			snprintf(line + n, sizeof(line) - n, ", rest %llu", Micros(last, now) / 1000);
		for(int i = 0; (i < kSUBS) && (n > 0) && (n < (int)sizeof(line) - 48); ++i)
			if(g_subCalls[i])
				n += snprintf(line + n, sizeof(line) - n, ", %s %llu/%llu", SubName(i), g_subUs[i] / 1000, g_subCalls[i]);
		VrvLog("%s", line);
	}
};
}

void UnitDefense::Execute(int Turn, int TPS)
{
	DefensePlanScope planScope;
	DefWatch watch;
	watch.turn = Turn;
	watch.Mark("setup");
	const DefenseArea turnArea;
	m_Turn = Turn;
	if(TPS <= 0)
		TPS = 10;
	m_TPS = TPS;

	// Jobs of a loaded game: back on, now that the objects exist.
	if((m_NumLoadedUnits > 0) || (s_NumLoadedTurrets > 0))
	{
		Scan();
		for(int i = 0; i < m_NumLoadedUnits; ++i)
		{
			const Handle h = m_LoadedUnits[i];
			if((h == 0) || !IsAround(h))
				continue;
			char objClass[64] = "";
			GetObjInfo(h, Get_GOClass, objClass);
			const int u = Register(h, objClass);
			if((u < 0) || (m_Unit[u].h != h) || m_Unit[u].job)
				continue;
			BeginDefend(u);
			// The order it has from the save is Defend's own (else the first
			// look takes it for the player's and ends the job).
			Unit &U = m_Unit[u];
			const Vector where = GetCurrentCommandWhere(h);
			U.orderCmd = GetCurrentCommand(h);
			if(U.orderCmd == CMD_FOLLOW)
				U.orderCmd = CMD_DEFEND; // an escort's Defend2
			U.orderWho = GetCurrentWho(h);
			U.orderX = where.x;
			U.orderZ = where.z;
		}
		for(int i = 0; i < s_NumLoadedTurrets; ++i)
		{
			const SavedTurret &s = s_LoadedTurrets[i];
			if((s.h == 0) || !IsAround(s.h))
				continue;
			const int t = Register(s.h, "CLASS_TURRETTANK");
			if((t < 0) || (m_Turret[t].h != s.h))
				continue;
			Turret &T = m_Turret[t];
			T.job = s.job;
			T.pool = s.pool;
			T.slot = s.slot;
			T.x = s.x;
			T.z = s.z;
			T.viaX = 0.0f;
			T.viaZ = 0.0f;
			// Saved on its way to a Secure Pools edge waypoint: that Go To is
			// still its own (the waypoint is not in the save).
			const Vector where = GetCurrentCommandWhere(s.h);
			if((s.job == TURRET_SECURE_MOVING) && (GetCurrentCommand(s.h) == CMD_GO) &&
				((fabsf(where.x - s.x) >= 10.0f) || (fabsf(where.z - s.z) >= 10.0f)))
			{
				T.viaX = where.x;
				T.viaZ = where.z;
			}
			T.started = m_Turn;
			T.deployOrdered = 0;
			T.orderCmd = ((s.job == TURRET_MOVING) || (s.job == TURRET_SECURE_MOVING) || (s.job == TURRET_RING_MOVING)) ? CMD_GO : CMD_NONE;
			T.shotSeen = GetLastEnemyShot(T.h);
			T.fight = 0;
		}
		VrvLog("Defend: %d unit(s) and %d turret(s) back on their jobs after loading", m_NumLoadedUnits, s_NumLoadedTurrets);
		m_NumLoadedUnits = 0;
		s_NumLoadedTurrets = 0;
	}

	// Legacy active jobs gain intent before a missing objective can replace
	// them with Defend during this turn's movement update.
	if(m_AdoptSecure) {
		m_AdoptSecure = false;
		for(int u = 0; u < m_NumUnits; ++u) if(m_Unit[u].job && m_Unit[u].role == ROLE_SECURE)
			RememberSecure(m_Unit[u].h, GetTeamNum(m_Unit[u].h), -1);
		for(int t = 0; t < m_NumTurrets; ++t) {
			const Turret &T = m_Turret[t];
			if(T.job == TURRET_SECURE_MOVING || T.job == TURRET_SECURE_ON_STATION ||
				T.job == TURRET_RING_MOVING || T.job == TURRET_RING_ON_STATION)
				RememberSecure(T.h, GetTeamNum(T.h), GetSecureMode(GetTeamNum(T.h)));
		}
	}

	// Shift+4: units of the marked team that just took a Hold order start
	// Defend. Shift+6: units of the marked team that just took a Hunt order
	// start Secure Pools. Every unit's command is noted for the next look.
	const bool marking = (m_HoldTeam > 0) && (m_Turn <= m_HoldUntil);
	const bool markingSecure = (m_SecureTeam > 0) && (m_Turn <= m_SecureUntil);
	if(marking || markingSecure)
		Scan();
	std::vector<Handle> secureUnits((size_t)m_NumUnits);
	int numSecureUnits = 0;
	for(int u = 0; u < m_NumUnits; ++u)
	{
		Unit &U = m_Unit[u];
		if(U.h == 0)
			continue;
		if(!IsAround(U.h))
		{
			U.h = 0;
			U.job = false;
			continue;
		}
		// The player jumped into it: the job is over, and no order of ours
		// may reach the player's own craft.
		if(IsPlayer(U.h))
		{
			if(U.job)
				VrvLog("Defend: unit %d is flown by the player now, job off", U.h);
			U.job = false;
			continue;
		}
		const int command = GetCurrentCommand(U.h);
		const int last = U.lastCmd;
		U.lastCmd = command;
		if(marking && !U.job && (command == CMD_DEFEND) && (last != CMD_DEFEND) && (GetCurrentWho(U.h) == 0) &&
			(GetTeamNum(U.h) == m_HoldTeam))
		{
			VrvLog("Defend: unit %d took the Hold order", U.h);
			StartDefend(U.h);
		}
		else if(markingSecure && (command == CMD_HUNT) && (last != CMD_HUNT) && (GetTeamNum(U.h) == m_SecureTeam) &&
			!(U.job && (U.role == ROLE_SECURE) && ((m_Turn - U.startTurn) <= TPS)))
		{
			if(numSecureUnits < MAX_UNITS)
				secureUnits[numSecureUnits++] = U.h;
		}
	}
	if(numSecureUnits > 0)
		StartSecureUnits(m_SecureTeam, secureUnits.data(), numSecureUnits, m_Deposit, m_NumDeposits);
	while((m_NumUnits > 0) && (m_Unit[m_NumUnits - 1].h == 0))
		--m_NumUnits;

	// Defend Pools (or Secure Pools during Shift+6): turrets that got the Hunt order.
	bool turretTeams[MAX_TEAMS];
	memset(turretTeams, 0, sizeof(turretTeams));
	std::vector<Handle> secureTurrets((size_t)m_NumTurrets);
	int numSecureTurrets = 0;
	for(int t = 0; t < m_NumTurrets; ++t)
	{
		Turret &T = m_Turret[t];
		if(T.h == 0)
			continue;
		if(!IsAround(T.h))
		{
			if((size_t)t < m_TurretRetaliation.size()) m_TurretRetaliation[t] = {};
			T.h = 0;
			T.job = TURRET_NONE;
			continue;
		}
		if(IsPlayer(T.h))
		{
			if((size_t)t < m_TurretRetaliation.size()) m_TurretRetaliation[t] = {};
			T.job = TURRET_NONE;
			T.fight = 0;
			continue;
		}
		const int team = GetTeamNum(T.h);
		const bool baseHandoff=TurretHuntHandoff(T.job,m_Turn-T.started,TPS);
		const bool heldStation=IsDeployed(T.h) && (T.job==TURRET_SECURE_ON_STATION || T.job==TURRET_BASE_ON_STATION ||
			T.job==TURRET_RING_ON_STATION);
		if((GetCurrentCommand(T.h) == CMD_HUNT) && (T.job != TURRET_MOVING) && !baseHandoff && !heldStation && IsHumanTeam(team))
		{
			if(markingSecure && (team == m_SecureTeam))
			{
				if((T.job != TURRET_SECURE_MOVING) && (T.job != TURRET_ON_STATION) &&
					(T.job != TURRET_SECURE_ON_STATION) && !IsDeployed(T.h) && (numSecureTurrets < MAX_TURRETS))
					secureTurrets[numSecureTurrets++] = T.h;
			}
			else if(!((T.job == TURRET_SECURE_MOVING) && ((m_Turn - T.started) <= kHOLD_GRACE_SECONDS * TPS)))
				turretTeams[team] = true;
		}
	}
	if(numSecureTurrets > 0)
		StartSecureTurrets(m_SecureTeam, secureTurrets.data(), numSecureTurrets, m_Deposit, m_NumDeposits);
	while((m_NumTurrets > 0) && (m_Turret[m_NumTurrets - 1].h == 0))
		--m_NumTurrets;
	if(m_TurretRetaliation.size() > (size_t)m_NumTurrets)
		m_TurretRetaliation.resize((size_t)m_NumTurrets);
	for(int team = 1; team < MAX_TEAMS; ++team)
		if(turretTeams[team])
			StartTurrets(team);
	std::vector<int> turretOrder;
	for(int t=0;t<m_NumTurrets;++t) if(m_Turret[t].h && m_Turret[t].job!=TURRET_NONE) turretOrder.push_back(t);
	std::sort(turretOrder.begin(),turretOrder.end(),[&](int a,int b) {return CompareCraftPlace(m_Turret[a].h,m_Turret[b].h)<0;});
	watch.Mark("turret-list");
	for(int t:turretOrder) UpdateTurret(t,TPS);
	watch.Mark("turret-update");
	// Native autonomous turrets also answer fire. Apply the lane gate last,
	// after any forced FireAt and for explicit Attack orders as well.
	for(int t = 0; t < m_NumTurrets; ++t)
	{
		const Turret &T = m_Turret[t];
		if(!T.h) continue;
		if(T.job == TURRET_NONE) { UpdateFreeTurretReload(t, TPS); StationFire(t, TPS); }
		GateTurretFire(T.h);
	}

	watch.Mark("turrets");
	// Once a tick: the scan (it also learns the craft of a loaded game) and
	// the Defend jobs. Heavy units repositioning on CMD_GO keep firing every tick.
	if(m_Turn < m_NextTick)
	{
		HeavyMoveFire();
		return;
	}
	m_NextTick = m_Turn + (int)(kTICK_SECONDS * TPS);
	Scan();
	watch.Mark("scan");
	// Spare turrets at pools that towers now guard move on (every 10 s).
	if((m_Turn % (10 * TPS)) < (int)(kTICK_SECONDS * TPS))
		for(int team = 1; team < MAX_TEAMS; ++team)
		{
			bool any = false;
			for(int t = 0; (t < m_NumTurrets) && !any; ++t)
				any = (m_Turret[t].h != 0) && ((m_Turret[t].job == TURRET_MOVING) || (m_Turret[t].job == TURRET_ON_STATION)) &&
					(GetTeamNum(m_Turret[t].h) == team) && IsHumanTeam(team);
			if(any)
				RebalancePoolTurrets(team);
		}

	bool teams[MAX_TEAMS];
	memset(teams, 0, sizeof(teams));
	bool any = false;
	for(int u = 0; u < m_NumUnits; ++u)
	{
		Unit &U = m_Unit[u];
		if((U.h == 0) || !U.job)
			continue;
		if(!CheckOrders(u))
		{
			// T-742: what the order is, against what Defend gave last, so a
			// job lost to the engine (not the player) shows in the owner's log.
			const Vector where = GetCurrentCommandWhere(U.h), at = PositionOf(U.h);
			VrvLog("Defend: unit %d got command %d (to %.0f, %.0f, who %d), job off; Defend gave %d (to %.0f, %.0f, who %d), "
				"job %.1f s old, role %d state %d slot %d, at (%.0f, %.0f)", U.h, GetCurrentCommand(U.h), where.x, where.z,
				GetCurrentWho(U.h), U.orderCmd, U.orderX, U.orderZ, U.orderWho,
				m_TPS > 0 ? static_cast<float>(m_Turn - U.startTurn) / m_TPS : 0.0f, U.role, U.state, U.slot, at.x, at.z);
			U.job = false;
			m_Dirty[GetTeamNum(U.h)] = true;
			continue;
		}
		const int team = GetTeamNum(U.h);
		if((team > 0) && (team < MAX_TEAMS))
			teams[team] = any = true;
	}
	watch.Mark("jobs");
	RetrySecure(TPS); // Ownership checks above must precede reissuing any saved intent.
	if(!any)
		return;

	static TeamView view;
	for(int team = 1; team < MAX_TEAMS; ++team)
	{
		if(!teams[team])
			continue;
		BuildView(team, view);
		if(m_Dirty[team] || (m_Turn >= m_NextAssign[team]))
		{
			watch.Mark("view");
		AssignRoles(team, view);
			m_Dirty[team] = false;
			m_NextAssign[team] = m_Turn + kASSIGN_SECONDS * TPS;
		}

		int members = 0;
		for(int u = 0; u < m_NumUnits; ++u)
		{
			const Unit &U = m_Unit[u];
			if(!U.job || ((U.role == ROLE_SECURE) || (U.role == ROLE_BASE)) || (U.h == 0) || (GetTeamNum(U.h) != team))
				continue;
			++members;
		}

		watch.Mark("roles");
		HelpPosts(team, view, members);
		watch.Mark("posts");
		DefendBase(team, view, members);
		watch.Mark("base");
		AssignStrikes(team, view, members);

		// Target pressure is consumed in canonical craft order on every peer.
		std::vector<int> unitOrder;
		for(int u=0;u<m_NumUnits;++u) if(m_Unit[u].job && m_Unit[u].h && GetTeamNum(m_Unit[u].h)==team) unitOrder.push_back(u);
		std::sort(unitOrder.begin(),unitOrder.end(),[&](int a,int b) {return CompareCraftPlace(m_Unit[a].h,m_Unit[b].h)<0;});
		watch.Mark("strikes");
		for(int u:unitOrder) UpdateUnit(u,view,TPS);
		watch.Mark("units");
	}
	HeavyMoveFire();
}

// True when an enemy combat craft, turret, gun tower or base of S's side is near S.
bool UnitDefense::Defended(const Soft &S) const
{
	const float r2 = kSOFT_GUARD_RADIUS * kSOFT_GUARD_RADIUS;
	for(int i = 0; i < m_NumFoes; ++i)
	{
		const Foe &f = m_Foe[i];
		if(f.soft || ((f.team != S.team) && !IsTeamAllied(f.team, S.team)))
			continue;
		if(DistanceSquared3(f.pos, S.pos) < r2)
			return true;
	}
	for(int g = 0; g < m_NumGuns; ++g)
	{
		const Gun &gun = m_Gun[g];
		if((gun.team != S.team) && !IsTeamAllied(gun.team, S.team))
			continue;
		if(DistanceSquared3(gun.pos, S.pos) < r2)
			return true;
	}
	for(int t = 1; t < MAX_TEAMS; ++t)
	{
		if((t != S.team) && !IsTeamAllied(t, S.team))
			continue;
		static const int slots[] = { DLL_TEAM_SLOT_RECYCLER, DLL_TEAM_SLOT_FACTORY };
		for(int b = 0; b < 2; ++b)
		{
			const Handle h = LiveSlot(t, slots[b]);
			if((h != 0) && (DistanceXZ(PositionOf(h), S.pos) < 280.0f))
				return true;
		}
	}
	return false;
}

// Idle Defend units of Team (on patrol) raid defenseless enemy economy:
// deployed scavengers and extractors first, from kRAID_RANGE (escorts stay
// within kSTRIKE_RANGE of their scavenger), then the rest from
// kSTRIKE_RANGE; the nearest units, kSTRIKERS per target, at most half of
// all units at once, only when the corridor is clear of enemy fighters/guns.
void UnitDefense::AssignStrikes(int Team, const TeamView &V, int Members)
{
	int raiding = 0;
	for(int u = 0; u < m_NumUnits; ++u)
	{
		const Unit &U = m_Unit[u];
		if(U.job && (U.role != ROLE_SECURE) && (U.role != ROLE_BASE) && (U.h != 0) && (GetTeamNum(U.h) == Team) && (U.state == STATE_STRIKE))
			++raiding;
	}
	const int maxRaiding = (Members > 1) ? (Members / 2) : 1;
	if(V.numBaseFoes > 0)
		return; // the base comes first
	for(int pass = 0; (pass < 2) && (raiding < maxRaiding); ++pass)
	{
		const bool deployed = (pass == 0);
		for(int s = 0; (s < m_NumSoft) && (raiding < maxRaiding); ++s)
		{
			const Soft &S = m_Soft[s];
			if((S.deployed != deployed) || !IsEnemyOf(Team, S.h) || Defended(S) || NearEnemyBase(Team, S.pos, 280.0f))
				continue;
			int strikers = 0;
			for(int u = 0; u < m_NumUnits; ++u)
			{
				const Unit &U = m_Unit[u];
				// Only this team's raiders count: the registry spans every team
				// in the match, and a Secure unit is never on a raid.
				if(U.job && (U.h != 0) && (GetTeamNum(U.h) == Team) && (U.role != ROLE_SECURE) && (U.role != ROLE_BASE) &&
					(U.state == STATE_STRIKE) && (U.target == S.h))
					++strikers;
			}
			while((strikers < kSTRIKERS) && (raiding < maxRaiding))
			{
				int pick = -1;
				float pickDist = 0.0f, pickLeash = 0.0f;
				for(int u = 0; u < m_NumUnits; ++u)
				{
					const Unit &U = m_Unit[u];
					if(!U.job || ((U.role == ROLE_SECURE) || (U.role == ROLE_BASE)) || (U.h == 0) || (GetTeamNum(U.h) != Team) || (U.state != STATE_PATROL) || (U.role == ROLE_NONE))
						continue;
					const bool escort = (U.role == ROLE_ESCORT);
					if(escort)
					{
						const int r = RoamerIndex(V, U.post);
						if((r < 0) || (V.roamerThreat[r] != 0))
							continue;
					}
					const Vector upos = PositionOf(U.h);
					const float range = (deployed && !escort) ? kRAID_RANGE : kSTRIKE_RANGE;
					const float leash = (deployed && !escort) ? kRAID_LEASH : kSTRIKE_LEASH;
					const float d = DistanceXZ(upos, S.pos);
					if((d > range) || (DistanceXZ(Home(U, V), S.pos) > leash))
						continue;
					if(PathDangerous(Team, upos, S.pos, S.h))
						continue;
					if((pick < 0) || (d < pickDist) ||
						((d == pickDist) && (CompareCraftPlace(U.h, m_Unit[pick].h) < 0)))
					{
						pick = u;
						pickDist = d;
						pickLeash = leash;
					}
				}
				if(pick < 0)
					break;
				Unit &U = m_Unit[pick];
				U.state = STATE_STRIKE;
				U.target = S.h;
				U.strikeLeash = pickLeash;
				GiveAttack(pick, S.h);
				++strikers;
				++raiding;
				char odf[64] = "";
				GetObjInfo(S.h, Get_CFG, odf);
				VrvLog("Defend: unit %d raids %s at (%.0f, %.0f), %.0f m", U.h, odf, S.pos.x, S.pos.z, pickDist);
			}
		}
	}
}

// --------------------------------------------------------------------------
// Load / save: the Defend units, then the turrets on Defend Pools.

// Counts and raw records contain no pointers. Check counts before reading a
// record array, and retain the cache order and scan schedule across a join.
template<class T>
static bool TransferDefenseList(bool Loading, T *Data, int &Count, int Max)
{
	if(!(Loading ? Read(&Count, 1) : Write(&Count, 1)) || (Count < 0) || (Count > Max))
		return false;
	const int recordBytes = Count * (int)sizeof(T);
	return (recordBytes == 0) || (Loading ? Read((void *)Data, recordBytes) : Write((void *)Data, recordBytes));
}

// Identical DEF2 records: count, then count raw element records. Container
// metadata is never serialized. Old fixed-array saves retain their byte shape.
template<class T>
static bool TransferDefenseList(bool Loading, std::vector<T> &Data, int &Count, int Max)
{
	if(!Loading)
	{
		if(Count < 0 || Count > Max || (size_t)Count > Data.size()) return false;
		return Write(&Count, 1) && ((Count == 0) || Write((void *)Data.data(), Count * (int)sizeof(T)));
	}
	int count = 0;
	if(!Read(&count, 1) || count < 0 || count > Max) return false;
	std::vector<T> next((size_t)count);
	if(count && !Read((void *)next.data(), count * (int)sizeof(T))) return false;
	Data.swap(next); Count = count;
	return true;
}

template<class T>
static bool TransferDefenseField(bool Loading, T *Data, int Count = 1)
{
	return Loading ? Read(Data, Count) : Write(Data, Count);
}

// A turret as VRV 0.3.10 and before saved it: the fields before the Defend
// base repair trip. VRV 0.3.11 added repairSpot, repairStarted and
// repairDepot to the saved record under the same DEF3 tag; a game saved
// with 0.3.8 to 0.3.10 lost everything of VRV after its turrets since
// ("SAVEGAME CORRUPT AT OFFSET" in the game's log). UnitOrders' tail tells
// the layout: older than HNTE, this one.
struct TurretBefore311
{
	Handle h;
	int job;
	Handle pool;
	int slot;
	float x, z, viaX, viaZ;
	int started, deployOrdered, orderCmd;
	float shotSeen;
	Handle fight;
	int fightStarted;
};
static_assert(sizeof(TurretBefore311) == 56, "the turret record of VRV 0.3.10");

bool UnitDefense::TransferRuntime(bool Loading, bool Legacy, bool TurretsBefore311, bool SecureIntent)
{
	bool ret = TransferDefenseList(Loading, m_Unit, m_NumUnits, Legacy ? LEGACY_MAX_UNITS : MAX_UNITS);
	if(Loading && TurretsBefore311)
	{
		std::vector<TurretBefore311> old;
		int count = 0;
		ret = ret && TransferDefenseList(true, old, count, Legacy ? LEGACY_MAX_TURRETS : MAX_TURRETS);
		if(ret)
		{
			std::vector<Turret> next((size_t)count);
			for(int i = 0; i < count; ++i)
			{
				const TurretBefore311 &o = old[(size_t)i];
				Turret &t = next[(size_t)i];
				memset(&t, 0, sizeof(t));
				t.h = o.h; t.job = o.job; t.pool = o.pool; t.slot = o.slot;
				t.x = o.x; t.z = o.z; t.viaX = o.viaX; t.viaZ = o.viaZ;
				t.started = o.started; t.deployOrdered = o.deployOrdered; t.orderCmd = o.orderCmd;
				t.shotSeen = o.shotSeen; t.fight = o.fight; t.fightStarted = o.fightStarted;
			}
			m_Turret.swap(next);
			m_NumTurrets = count;
		}
	}
	else
		ret = ret && TransferDefenseList(Loading, m_Turret, m_NumTurrets, Legacy ? LEGACY_MAX_TURRETS : MAX_TURRETS);
	ret = ret && TransferDefenseList(Loading, m_Foe, m_NumFoes, MAX_FOES);
	ret = ret && TransferDefenseList(Loading, m_ScavEntry, m_NumScavEntries, MAX_SCAV_ENTRIES);
	ret = ret && TransferDefenseList(Loading, m_Gun, m_NumGuns, MAX_GUNS);
	ret = ret && TransferDefenseList(Loading, m_Soft, m_NumSoft, MAX_SOFT);
	// The tier array is runtime only and not in the save: a loaded list uses
	// the service default until the next Scan classifies its entries anew.
	if(Loading)
		memset(m_SoftTier, 0, sizeof(m_SoftTier));
	ret = ret && TransferDefenseList(Loading, m_Pod, m_NumPods, MAX_PODS);
	ret = ret && TransferDefenseList(Loading, m_ScrapZone, m_NumScrapZones, MAX_SCRAP_ZONES);
	ret = ret && TransferDefenseList(Loading, m_Deposit, m_NumDeposits, MAX_POSTS);
	ret = ret && TransferDefenseList(Loading, m_ShotPost, m_NumShotPosts, MAX_POSTS);
	ret = ret && TransferDefenseField(Loading, m_ShotTime, m_NumShotPosts);
	ret = ret && TransferDefenseField(Loading, &m_ScanTurn);
	// Runtime only, never in the save: the first Scan after a load refills it.
	if(Loading)
		m_ThreatSnapTurn = -1;
	ret = ret && TransferDefenseField(Loading, &m_Turn);
	ret = ret && TransferDefenseField(Loading, &m_TPS);
	ret = ret && TransferDefenseField(Loading, &m_NextTick);
	ret = ret && TransferDefenseField(Loading, &m_HoldTeam);
	ret = ret && TransferDefenseField(Loading, &m_HoldUntil);
	ret = ret && TransferDefenseField(Loading, &m_SecureTeam);
	ret = ret && TransferDefenseField(Loading, &m_SecureUntil);
	ret = ret && TransferDefenseField(Loading, &m_RepairRatio);
	ret = ret && TransferDefenseField(Loading, &m_TurretSecureShare);
	ret = ret && TransferDefenseField(Loading, &m_Quiet);
	ret = ret && TransferDefenseField(Loading, m_Dirty, MAX_TEAMS);
	ret = ret && TransferDefenseField(Loading, m_NextAssign, MAX_TEAMS);
	if(SecureIntent) {
		int requests = (int)m_SecureRequests.size();
		ret = ret && TransferDefenseList(Loading, m_SecureRequests, requests, MAX_UNITS + MAX_TURRETS);
		if(Loading && ret) {
			std::set<Handle> unique;
			for(const SecureRequest &r : m_SecureRequests)
				if(!r.h || r.team <= 0 || r.team >= MAX_TEAMS || r.mode < -1 || r.mode > SECURE_AGGRESSIVE ||
					r.retryTurn < 0 || !unique.insert(r.h).second) { ret = false; break; }
		}
	} else if(Loading) m_SecureRequests.clear();
	if(Loading) {
		m_RuntimeLoaded = ret;
		m_AdoptSecure = ret && !SecureIntent;
	}
	return ret;
}

bool UnitDefense::SaveTail(bool missionSave)
{
	if(missionSave)
		return true;
	int count = (int)m_TurretRetaliation.size();
	int tag = count ? kTAIL_TAG5 : kTAIL_TAG4;
	return Write(&tag, 1) && TransferRuntime(false, false, false, true) &&
		(!count || TransferDefenseList(false, m_TurretRetaliation, count, m_NumTurrets));
}
bool UnitDefense::LoadTail(bool missionSave, bool TurretsBefore311)
{
	memset(s_ThreatReach, 0, sizeof(s_ThreatReach));
	PlanInvalidate();
	s_WeaponReach.clear();
	s_FormationRadii.clear();
	s_CollisionRadii.clear();
	m_TurretRetaliation.clear();
	m_RuntimeLoaded = false;
	m_NumLoadedUnits = 0;
	s_NumLoadedTurrets = 0;
	m_SecureRequests.clear();
	m_AdoptSecure = false;
	if(missionSave)
		return true;
	int tag = 0, count = 0, numTurrets = 0;
	if(!Read(&tag, 1))
		return false;
	if(tag == kTAIL_TAG5)
	{
		int retaliationCount = 0;
		m_RuntimeLoaded = TransferRuntime(true, false, false, true) &&
			TransferDefenseList(true, m_TurretRetaliation, retaliationCount, m_NumTurrets);
		return m_RuntimeLoaded;
	}
	if(tag == kTAIL_TAG2 || tag == kTAIL_TAG3 || tag == kTAIL_TAG4)
		return TransferRuntime(true, tag == kTAIL_TAG2, TurretsBefore311, tag == kTAIL_TAG4);
	if(tag != kTAIL_TAG)
		return false;
	if(!Read(&count, 1) || (count < 0) || (count > LEGACY_MAX_UNITS))
		return false;
	if((count > 0) && !Read(m_LoadedUnits, count))
		return false;
	if(!Read(&numTurrets, 1) || (numTurrets < 0) || (numTurrets > LEGACY_MAX_TURRETS))
		return false;
	if((numTurrets > 0) && !Read(s_LoadedTurrets, numTurrets * (int)sizeof(SavedTurret)))
		return false;
	m_NumLoadedUnits = count;
	s_NumLoadedTurrets = numTurrets;
	return true;
}

bool UnitDefense::PostLoadTail(bool missionSave)
{
	if(missionSave)
		return true;
	if(m_RuntimeLoaded)
	{
		for(int u = 0; u < m_NumUnits; ++u)
		{
			Unit &U = m_Unit[u];
			ConvertHandles(&U.h, 1);
			ConvertHandles(&U.post, 1);
			ConvertHandles(&U.target, 1);
			ConvertHandles(&U.respondPost, 1);
			ConvertHandles(&U.orderWho, 1);
			ConvertHandles(&U.repairSpot, 1);
		}
		for(int t = 0; t < m_NumTurrets; ++t)
		{
			ConvertHandles(&m_Turret[t].h, 1);
			ConvertHandles(&m_Turret[t].pool, 1);
			ConvertHandles(&m_Turret[t].fight, 1);
		}
		for(int i = 0; i < m_NumFoes; ++i) ConvertHandles(&m_Foe[i].h, 1);
		for(TurretRetaliation &state : m_TurretRetaliation)
		{
			ConvertHandles(&state.target, 1);
			for(TurretThreat &threat : state.threats) ConvertHandles(&threat.h, 1);
		}
		for(int i = 0; i < m_NumScavEntries; ++i) ConvertHandles(&m_ScavEntry[i].h, 1);
		for(int i = 0; i < m_NumGuns; ++i) ConvertHandles(&m_Gun[i].h, 1);
		for(int i = 0; i < m_NumSoft; ++i) ConvertHandles(&m_Soft[i].h, 1);
		for(int i = 0; i < m_NumPods; ++i) ConvertHandles(&m_Pod[i].h, 1);
		for(int i = 0; i < m_NumScrapZones; ++i) ConvertHandles(&m_ScrapZone[i].sample, 1);
		ConvertHandles(m_Deposit, m_NumDeposits);
		ConvertHandles(m_ShotPost, m_NumShotPosts);
		for(SecureRequest &r : m_SecureRequests) ConvertHandles(&r.h, 1);
		return true;
	}
	if(m_NumLoadedUnits > 0)
		ConvertHandles(m_LoadedUnits, m_NumLoadedUnits);
	for(int i = 0; i < s_NumLoadedTurrets; ++i)
	{
		ConvertHandles(&s_LoadedTurrets[i].h, 1);
		ConvertHandles(&s_LoadedTurrets[i].pool, 1);
	}
	return true;
}
