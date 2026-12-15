#pragma once

// T-1095: how far out a Defend turret may stand.
//
// Defend holds the team's own half of the field: its posts reach mid-map at
// most (the Frontier PlaceBaseTurret works out from the enemy base). Late in
// a game the defences themselves hold that half: kLATE_POSTS standing
// defences (powered gun towers and turrets deployed at their posts) ahead of
// the base, the farthest linked one at least kLATE_SHARE of the way to the
// frontier. Then a new post may stand kSTEP past the farthest linked defence,
// up to Late, the edge of the enemy base's own ground. Each post that goes
// up there moves the line on by one more step; a thin line keeps the old
// reach. Only positions decide, so every machine of a networked game agrees.

#include <cmath>

namespace vrv { namespace defendreach {

struct Post { float x, z; };

// A defence counts when it stands within 60 degrees of the front.
const float kFRONT_COS = 0.5f;
// Two defences this close cover each other; a lone one far out holds nothing.
const float kLINK = 220.0f;
// The line moves this far past the farthest linked defence.
const float kSTEP = 150.0f;
// The own half is held with this many defences ahead of the base ...
const int kLATE_POSTS = 6;
// ... the farthest linked one at least this share of the way to the frontier.
const float kLATE_SHARE = 0.75f;

inline float Reach(float HomeX, float HomeZ, float DirX, float DirZ, float Frontier, float Late,
	const Post *Posts, int Count)
{
	if(!(Late > Frontier) || !Posts || Count < kLATE_POSTS) return Frontier;
	int belt = 0;
	for(int i = 0; i < Count; ++i)
	{
		const float dx = Posts[i].x - HomeX, dz = Posts[i].z - HomeZ;
		const float d = std::sqrt(dx*dx + dz*dz);
		if(d < 1.0f || (dx*DirX + dz*DirZ) < kFRONT_COS*d) continue;
		if(d <= Frontier + kSTEP) ++belt;
	}
	if(belt < kLATE_POSTS) return Frontier;
	float farthest = 0.0f;
	for(int i = 0; i < Count; ++i)
	{
		const float dx = Posts[i].x - HomeX, dz = Posts[i].z - HomeZ;
		const float d = std::sqrt(dx*dx + dz*dz);
		if(d <= farthest || d < 1.0f || (dx*DirX + dz*DirZ) < kFRONT_COS*d) continue;
		bool linked = false;
		for(int j = 0; j < Count && !linked; ++j)
		{
			if(j == i) continue;
			const float ox = Posts[j].x - HomeX, oz = Posts[j].z - HomeZ;
			const float od = std::sqrt(ox*ox + oz*oz);
			if(od < 1.0f || (ox*DirX + oz*DirZ) < kFRONT_COS*od) continue;
			const float lx = Posts[j].x - Posts[i].x, lz = Posts[j].z - Posts[i].z;
			linked = (lx*lx + lz*lz) <= kLINK*kLINK;
		}
		if(linked) farthest = d;
	}
	if(farthest < kLATE_SHARE*Frontier) return Frontier;
	const float reach = farthest + kSTEP;
	return reach < Frontier ? Frontier : (reach > Late ? Late : reach);
}

} }
