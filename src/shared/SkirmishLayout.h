#ifndef SKIRMISH_LAYOUT_H__
#define SKIRMISH_LAYOUT_H__

// Engine-independent placement rules, shared by the mission and its fixtures.
namespace SkirmishLayout
{
	// UI F1..F6 in teamplay; group 0 is the base, groups 1..5 are squads.
	// F7..F10 belong to teammates. In FFA, F2..F10 are squads (1..9).
	inline int LastSquadGroup(bool Teamplay) { return Teamplay ? 5 : 9; }
	// Authored Enemy_N paths describe places; they need not be team N.
	// Prefer ordinary engine team slots before the extended computer slots.
	inline int FreeComputerTeam(int First, const bool *Used, int Count) {
		for(int team=First;team<Count;++team) if(!Used[team]) return team;
		return -1;
	}

	// Ten units fit in a command group. Prefer the same role, then an empty
	// group, then share the least occupied group. Never use teammate slots.
	inline int ChooseSquadGroup(int Last, const int *Count, const bool *Matching, const bool *Preferred = 0, int Needed = 1)
	{
		if(Needed < 1 || Needed > 10) return -1;
		const int limit = 10 - Needed;
		for(int g = 1; g <= Last; ++g)
			if(Matching[g] && (Count[g] > 0) && (Count[g] <= limit))
				return g;
		for(int g = 1; g <= Last; ++g)
			if(Count[g] == 0)
				return g;
		int best = -1;
		// With every slot occupied, fill one existing combat squad before
		// spilling into another. Never consume a medic-only squad for this.
		if(Preferred)
		{
			for(int g = 1; g <= Last; ++g)
				if(Preferred[g] && Count[g] <= limit && ((best < 0) || Count[g] > Count[best]))
					best = g;
			if(best >= 0)
				return best;
		}
		for(int g = 1; g <= Last; ++g)
			if((Count[g] <= limit) && ((best < 0) || (Count[g] < Count[best])))
				best = g;
		return best;
	}

	struct Point { float x, z; };
	inline float DistanceSquared(const Point &A, const Point &B)
	{
		const float dx = A.x - B.x, dz = A.z - B.z;
		return dx * dx + dz * dz;
	}

	// Farthest from the nearest human base, with separation from every base.
	// Candidate order breaks ties, independent of the local player or RNG.
	inline int ChooseComputerBase(const Point *Candidates, int Count,
		const Point *Humans, int NumHumans, const Point *Bases, int NumBases, float Separation)
	{
		const float minimum = Separation * Separation;
		int best = -1;
		float bestDistance = -1.0f;
		for(int i = 0; i < Count; ++i)
		{
			float humanDistance = 1.0e30f;
			for(int h = 0; h < NumHumans; ++h)
			{
				const float d = DistanceSquared(Candidates[i], Humans[h]);
				if(d < humanDistance)
					humanDistance = d;
			}
			if(humanDistance < minimum)
				continue;
			bool clear = true;
			for(int b = 0; b < NumBases; ++b)
				if(DistanceSquared(Candidates[i], Bases[b]) < minimum)
					clear = false;
			if(clear && (humanDistance > bestDistance))
			{
				best = i;
				bestDistance = humanDistance;
			}
		}
		return best;
	}
}

#endif
