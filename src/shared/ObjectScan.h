#ifndef OBJECT_SCAN_H__
#define OBJECT_SCAN_H__

#include <ScriptUtils.h>

#include <vector>
#include <algorithm>
#include <cmath>
#include <string.h>

// Searches over every game object. Slow on a busy map: call it now and
// then, not for every unit every turn.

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
}

// A target's position/team/class ranks it, never its local handle or scan
// index. Equal keys defer retargeting until the craft separate; callers keep
// their existing target. Presence queries below still report the danger.
// Random searches keep one game-random draw and uniform per-object weighting.
inline Handle EnemyNear(int Team, const Vector &Where, float Range, Handle Exclude, bool Random)
{
	using namespace VrvObjectScan;
	static std::vector<Handle> handles;
	static std::vector<Candidate> found;
	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	if(count == 0)
		return 0;
	handles.resize(count);
	if(!GetAllGameObjectHandles(count, &handles[0]))
		return 0;

	found.clear();
	Candidate best = {};
	bool ambiguous = false;
	float bestDist = Range * Range;
	for(size_t i = 0; i < count; ++i)
	{
		Candidate candidate = {};
		if(!HostileNear(handles[i], Team, Where, Range * Range, Exclude, candidate)) continue;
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
	static std::vector<Handle> handles;
	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	if(!count) return false;
	handles.resize(count);
	if(!GetAllGameObjectHandles(count, handles.data())) return false;
	VrvObjectScan::Candidate candidate = {};
	for(size_t i = 0; i < count; ++i)
		if(VrvObjectScan::HostileNear(handles[i], Team, Where, Range * Range, 0, candidate)) return true;
	return false;
}

#endif // OBJECT_SCAN_H__
