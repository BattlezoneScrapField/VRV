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
	inline int FirstGroupWithRoom(int Last, const int *Count, int Needed = 1) {
		if(!Count || Last < 1 || Last > 9 || Needed < 1 || Needed > 10) return -1;
		for(int g = 1; g <= Last; ++g)
			if(Count[g] >= 0 && Count[g] <= 10 - Needed) return g;
		return -1;
	}

	// Keep exact types while space permits. Overflow may share only groups
	// explicitly known to contain the same combat/support category.
	inline int ChooseSquadGroup(int Last, const int *Count, const bool *Matching, const bool *Preferred = 0, int Needed = 1)
	{
		if(Needed < 1 || Needed > 10) return -1;
		const int limit = 10 - Needed;
		for(int g = 1; g <= Last; ++g)
			if(Matching[g] && (!Preferred || Preferred[g]) && (Count[g] > 0) && (Count[g] <= limit))
				return g;
		for(int g = 1; g <= Last; ++g)
			if(Count[g] == 0)
				return g;
		if(Preferred) for(int g=1;g<=Last;++g)
			if(Preferred[g] && Count[g]>0 && Count[g]<=limit) return g;
		return -1;
	}

	struct Point { float x, z; };
	// VSR FFA maps also author MPI Enemy_11..15 aliases 18..161 m inside Player_2..10
	// bases while starting defences extend 120 m out; distinct map bases are >= 228 m apart.
	constexpr float kDistinctBaseSeparation = 180.0f;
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

	// Enforces HostileSeparation against opposing alliance groups (including humans
	// when HumanGroup != CandidateGroup) so hostile forces never share one base.
	inline int ChooseComputerBaseGrouped(const Point *Candidates, int Count,
		const Point *Humans, int NumHumans, int HumanGroup,
		const Point *Bases, const int *BaseGroups, int NumBases,
		int CandidateGroup, float Separation, float HostileSeparation = kDistinctBaseSeparation)
	{
		const float minSame = Separation * Separation;
		const float effHostile = (HostileSeparation > Separation) ? HostileSeparation : Separation;
		const float minHostile = effHostile * effHostile;
		const float humanMin = (HumanGroup != CandidateGroup) ? minHostile : minSame;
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
			if(humanDistance < humanMin)
				continue;
			bool clear = true;
			for(int b = 0; b < NumBases; ++b)
			{
				const float needed = (BaseGroups && BaseGroups[b] != CandidateGroup) ? minHostile : minSame;
				if(DistanceSquared(Candidates[i], Bases[b]) < needed)
					clear = false;
			}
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
