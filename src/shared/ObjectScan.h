#ifndef OBJECT_SCAN_H__
#define OBJECT_SCAN_H__

#include <ScriptUtils.h>
#include "WorldObjectIndex.h"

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
