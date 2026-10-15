#ifndef OBJECT_SCAN_H__
#define OBJECT_SCAN_H__

#include <ScriptUtils.h>

#include <vector>

// Searches over every game object. Slow on a busy map: call it now and
// then, not for every unit every turn.

inline float DistanceSquared3(const Vector &a, const Vector &b)
{
	const float dx = a.x - b.x;
	const float dy = a.y - b.y;
	const float dz = a.z - b.z;
	return dx * dx + dy * dy + dz * dz;
}

// A living craft or pilot hostile to Team within Range of Where, other than
// Exclude: the nearest one, or with Random a random one (game random
// numbers, so lockstep-safe). 0 when there is none.
inline Handle EnemyNear(int Team, const Vector &Where, float Range, Handle Exclude, bool Random)
{
	static std::vector<Handle> handles;
	static std::vector<Handle> found;
	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	if(count == 0)
		return 0;
	handles.resize(count);
	if(!GetAllGameObjectHandles(count, &handles[0]))
		return 0;

	found.clear();
	Handle best = 0;
	float bestDist = Range * Range;
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		if((h == Exclude) || !IsCraftOrPerson(h) || !IsAlive2(h))
			continue;
		const int team = GetTeamNum(h);
		if((team == 0) || (team == Team) || IsTeamAllied(team, Team))
			continue;
		Vector pos;
		GetPosition(h, pos);
		const float d = DistanceSquared3(pos, Where);
		if(d > Range * Range)
			continue;
		found.push_back(h);
		if(d < bestDist)
		{
			bestDist = d;
			best = h;
		}
	}
	if(!Random || found.empty())
		return best;
	size_t pick = (size_t)GetRandomFloat((float)found.size());
	if(pick >= found.size())
		pick = found.size() - 1;
	return found[pick];
}

#endif // OBJECT_SCAN_H__
