#ifndef OBJECT_SCAN_H__
#define OBJECT_SCAN_H__

#include <ScriptUtils.h>
#include "WorldObjectIndex.h"
#include "TurretPriority.h"

#include <vector>
#include <algorithm>
#include <cmath>
#include <string.h>

// Searches over game objects using the per-world Phase II spatial candidate
// index when armed, while preserving 100% exact candidate eligibility, float
// distance math, deterministic tie-breaking, RNG consumption, and nested-query
// safety (no shared static result buffers).

inline float DistanceSquared3(const Vector &a, const Vector &b)
{
	const float dx = a.x - b.x;
	const float dy = a.y - b.y;
	const float dz = a.z - b.z;
	return dx * dx + dy * dy + dz * dz;
}

namespace VrvObjectScan
{
struct Candidate { Handle h; int team; Vector pos; char cls[64]; };
inline bool Before(const Candidate &a, const Candidate &b)
{
	if(a.team != b.team) return a.team < b.team;
	if(a.pos.x != b.pos.x) return a.pos.x < b.pos.x;
	if(a.pos.z != b.pos.z) return a.pos.z < b.pos.z;
	if(a.pos.y != b.pos.y) return a.pos.y < b.pos.y;
	return strcmp(a.cls, b.cls) < 0;
}
inline bool Same(const Candidate &a, const Candidate &b)
{
	return !Before(a, b) && !Before(b, a);
}
inline bool HostileNear(Handle h, int Team, const Vector &Where, float RangeSquared, Handle Exclude, Candidate &out)
{
	if(h == Exclude || !IsCraftOrPerson(h) || !IsAlive2(h)) return false;
	const int team = GetTeamNum(h);
	if(team == 0 || team == Team || IsTeamAllied(team, Team)) return false;
	Vector pos(0, 0, 0);
	GetPosition(h, pos);
	const float d = DistanceSquared3(pos, Where);
	if(!std::isfinite(d) || d > RangeSquared) return false;
	out.h = h; out.team = team; out.pos = pos;
	return true;
}
inline bool GatherSpatialCandidates(const Vector &Where, float Range, std::vector<Handle> &candidates)
{
	return vrv::worldindex::QuerySpatialCandidates<Handle>(
		Where.x, Where.z, Range, candidates,
		[](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); },
		[](Handle h) { return IsCraftOrPerson(h); },
		[](Handle h, float &x, float &z) {
			Vector pos(0, 0, 0);
			GetPosition(h, pos);
			x = pos.x;
			z = pos.z;
			return true;
		});
}

inline bool RankBefore(const Candidate &a, const Candidate &b)
{
	if(Before(a, b)) return true;
	if(Before(b, a)) return false;
	// Coincident twins need the same order on each peer: the low twenty bits
	// are the shared object sequence, as in CpuTactics and UnitDefense::Scan.
	return (static_cast<unsigned>(a.h) & 0xfffffu) < (static_cast<unsigned>(b.h) & 0xfffffu);
}

inline void CopyClass(char (&Dst)[64], const char *Src)
{
	size_t i = 0;
	if(Src) while((i < sizeof(Dst) - 1) && Src[i]) { Dst[i] = Src[i]; ++i; }
	Dst[i] = '\0';
}
}

// A target's position/team/class ranks it, never its local handle or scan
// index. Equal keys defer retargeting until the craft separate; callers keep
// their existing target. Presence queries below still report the danger.
// Random searches keep one game-random draw and uniform per-object weighting.
inline Handle EnemyNear(int Team, const Vector &Where, float Range, Handle Exclude, bool Random)
{
	using namespace VrvObjectScan;
	std::vector<Handle> candidates;
	if(!GatherSpatialCandidates(Where, Range, candidates))
		return 0;

	std::vector<Candidate> found;
	Candidate best = {};
	bool ambiguous = false;
	const float rangeSq = Range * Range;
	float bestDist = rangeSq;
	const size_t count = candidates.size();
	for(size_t i = 0; i < count; ++i)
	{
		Candidate candidate = {};
		if(!HostileNear(candidates[i], Team, Where, rangeSq, Exclude, candidate)) continue;
		const float d = DistanceSquared3(candidate.pos, Where);
		if(!Random && d > bestDist) continue;
		GetObjInfo(candidate.h, Get_GOClass, candidate.cls);
		if(Random) found.push_back(candidate);
		else if(!best.h || d < bestDist || (d == bestDist && Before(candidate, best)))
		{
			bestDist = d;
			best = candidate;
			ambiguous = false;
		}
		else if(d == bestDist && Same(candidate, best)) ambiguous = true;
	}
	if(!Random) return ambiguous ? 0 : best.h;
	if(found.empty()) return 0;
	std::sort(found.begin(), found.end(), Before);
	size_t pick = (size_t)GetRandomFloat((float)found.size());
	if(pick >= found.size())
		pick = found.size() - 1;
	if((pick && Same(found[pick - 1], found[pick])) ||
		(pick + 1 < found.size() && Same(found[pick], found[pick + 1]))) return 0;
	return found[pick].h;
}

// A ranked enemy picker for AI order decisions: combat craft/turrets first,
// then service craft (scavengers, constructors, service trucks, tugs, empty
// craft), then buildings, and pilots only when IncludePilots is set. Range is
// measured in the XZ plane like the engine's GetNearestEnemy. Equal tier and
// distance fall back to the synchronized key (team, x, z, y, class, object
// sequence), so both peers of a network game choose the same target.
inline Handle PriorityEnemyNear(int Team, const Vector &Where, float Range, Handle Exclude,
	bool IncludeBuildings = true, bool IncludePilots = false)
{
	using namespace VrvObjectScan;
	if((Team <= 0) || !(Range > 0.0f)) return 0;
	const float rangeSq = Range * Range;
	vrv::turretprio::Tier bestTier = vrv::turretprio::Tier::Pilot;
	Handle best = 0;
	float bestDist = 0.0f;
	Candidate bestKey = {};
	bool hasBest = false;

	const auto take = [&](Handle h, int team, const Vector &pos, const char *cls,
		vrv::turretprio::Tier tier, float d) {
		best = h;
		bestTier = tier;
		bestDist = d;
		bestKey = {};
		bestKey.h = h;
		bestKey.team = team;
		bestKey.pos = pos;
		CopyClass(bestKey.cls, cls);
		hasBest = true;
	};

	const auto consider = [&](Handle h, bool buildingLane) {
		if(!h || (h == Exclude) || !IsAround(h) || !IsAlive2(h)) return;
		const int team = GetTeamNum(h);
		if((team == 0) || (team == Team) || IsTeamAllied(Team, team)) return;
		if(buildingLane ? !IsBuilding(h) : !IsCraftOrPerson(h)) return;
		Vector pos(0, 0, 0);
		GetPosition(h, pos);
		const float d = DistanceSquared3(pos, Where);
		if(!std::isfinite(d) || (d > rangeSq)) return;
		char cls[64] = "";
		GetObjInfo(h, Get_GOClass, cls);
		const bool person = !buildingLane && IsPerson(h);
		const bool craft = !person && !buildingLane && IsCraftButNotPerson(h);
		const bool isBuilding = buildingLane || (!person && !craft && IsBuilding(h));
		const vrv::turretprio::Tier tier = vrv::turretprio::ClassifyClassLabel(cls, person, isBuilding, craft,
			craft && HasPilot(h));
		if((tier == vrv::turretprio::Tier::Pilot) && !IncludePilots) return;
		if(!hasBest) {
			take(h, team, pos, cls, tier, d);
			return;
		}
		const int cmpTier = static_cast<int>(tier) - static_cast<int>(bestTier);
		if(cmpTier < 0) {
			take(h, team, pos, cls, tier, d);
			return;
		}
		if(cmpTier > 0) return;
		if(d < bestDist) {
			take(h, team, pos, cls, tier, d);
			return;
		}
		if(d == bestDist) {
			Candidate cand = {};
			cand.h = h;
			cand.team = team;
			cand.pos = pos;
			CopyClass(cand.cls, cls);
			if(RankBefore(cand, bestKey)) take(h, team, pos, cls, tier, d);
		}
	};

	std::vector<Handle> candidates;
	if(GatherSpatialCandidates(Where, Range, candidates)) {
		const size_t count = candidates.size();
		for(size_t i = 0; i < count; ++i) consider(candidates[i], false);
	}
	if(IncludeBuildings && (!hasBest || (static_cast<int>(bestTier) > static_cast<int>(vrv::turretprio::Tier::Building)))) {
		// Buildings classify as Building, except gun towers/spires and deployed
		// turrets the classifier keeps in Combat. They only need a scan when no
		// combat or service craft is in reach, so the fallback is rare.
		std::vector<Handle> buildings;
		if(vrv::worldindex::QuerySpatialCandidates<Handle>(
			Where.x, Where.z, Range, buildings,
			[](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); },
			[](Handle h) { return h && IsAround(h) && IsBuilding(h); },
			[](Handle h, float &x, float &z) {
				Vector pos(0, 0, 0);
				GetPosition(h, pos);
				x = pos.x;
				z = pos.z;
				return true;
			},
			false, vrv::worldindex::SpatialClass::Building)) {
			const size_t count = buildings.size();
			for(size_t i = 0; i < count; ++i) consider(buildings[i], true);
		}
	}
	return best;
}

#define VRV_OBJECT_SCAN_PRESENCE 1
// A boolean danger query does not choose an object identity and needs no sort
// or ambiguity fallback. Stop at the first hostile craft, including twins.
inline bool EnemyPresentNear(int Team, const Vector &Where, float Range)
{
	std::vector<Handle> candidates;
	if(!VrvObjectScan::GatherSpatialCandidates(Where, Range, candidates))
		return false;
	const float rangeSq = Range * Range;
	VrvObjectScan::Candidate candidate = {};
	const size_t count = candidates.size();
	for(size_t i = 0; i < count; ++i)
		if(VrvObjectScan::HostileNear(candidates[i], Team, Where, rangeSq, 0, candidate)) return true;
	return false;
}

#endif // OBJECT_SCAN_H__
