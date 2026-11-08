#pragma once
// T-709: where a mine belt belongs. Pure geometry, so the choice can be
// tested without the engine: among the team's "<team>MLay<n>" routes, the
// route closest to the line from our base to the nearest enemy base wins,
// and a route lying entirely inside our own base is the last choice, since
// those mines protect nothing.

#include <math.h>

namespace vrv { namespace mine {

struct Point
{
	float x, z;
	Point(float X = 0.0f, float Z = 0.0f) : x(X), z(Z) {}
};

inline float Distance(const Point &a, const Point &b)
{
	const float dx = a.x - b.x;
	const float dz = a.z - b.z;
	return sqrtf(dx * dx + dz * dz);
}

// Distance from P to the segment AB, in the ground plane.
inline float PointToSegment(const Point &P, const Point &A, const Point &B)
{
	const float abx = B.x - A.x;
	const float abz = B.z - A.z;
	const float ab = abx * abx + abz * abz;
	float t = 0.0f;
	if(ab > 0.0001f)
		t = ((P.x - A.x) * abx + (P.z - A.z) * abz) / ab;
	if(t < 0.0f)
		t = 0.0f;
	if(t > 1.0f)
		t = 1.0f;
	const float dx = P.x - (A.x + abx * t);
	const float dz = P.z - (A.z + abz * t);
	return sqrtf(dx * dx + dz * dz);
}

// A route this close to our own base, for its whole length, is wasted.
inline const float kBaseClear = 150.0f;
inline const float kInsideBasePenalty = 1000.0f;
// The middle of the enemy approach pulls the choice towards the front.
inline const float kMiddleWeight = 0.35f;

// Index of the best route, or -1 when none has two points. Score returns
// the winning score for the log.
inline int Best(const Point *const *routes, const int *counts, int num,
	const Point &ours, const Point &theirs, float *scoreOut = 0)
{
	const Point middle((ours.x + theirs.x) * 0.5f, (ours.z + theirs.z) * 0.5f);
	float bestScore = 0.0f;
	int best = -1;
	for(int r = 0; r < num; ++r)
	{
		const int count = counts[r];
		if(count < 2)
			continue;
		float closest = -1.0f;
		int inside = 0;
		Point mid;
		for(int i = 0; i < count; ++i)
		{
			const Point &p = routes[r][i];
			const float d = PointToSegment(p, ours, theirs);
			if((closest < 0.0f) || (d < closest))
				closest = d;
			if(Distance(p, ours) < kBaseClear)
				++inside;
			mid.x += p.x;
			mid.z += p.z;
		}
		mid.x /= (float)count;
		mid.z /= (float)count;
		const float score = closest + kMiddleWeight * Distance(mid, middle) +
			((inside == count) ? kInsideBasePenalty : 0.0f);
		if((best < 0) || (score < bestScore))
		{
			bestScore = score;
			best = r;
		}
	}
	if(scoreOut != 0)
		*scoreOut = bestScore;
	return best;
}

}} // namespace vrv::mine
