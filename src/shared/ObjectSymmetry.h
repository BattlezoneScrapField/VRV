#pragma once
// The map's objects copied round its centre (T-469), the way the Mirror tab
// copies the ground (TerrainShape.h): each object in the source slice goes
// to every other slice, turned or mirrored with it, as high above the ground
// there as it stood, and the objects that stood in the other slices go.
// Objects, unlike the ground, change in the running map, so this works on
// the editor's live objects (EditorTerrainHost.cpp) and the player's next
// Save keeps them. Paths, the editor's environment objects and water are not
// game objects and stay as they are.
#include <cmath>
#include <string>
#include <vector>
#include "TerrainShape.h"

namespace vrv { namespace terrain {

// An object's frame as the game keeps it (Matrix): right, up and front, and
// its position in metres.
struct Pose { double right[3], up[3], front[3], posit[3]; };

// The map from the source slice to slice k on the x, z of a vector (an
// offset from the centre or a direction): a turn, or for every other wedge
// of a mirror the reflection Fold undoes. True when it reflects.
static inline bool ToSlice(const Folder &f, int k, double &x, double &z)
{
	const double rad = 0.017453292519943295;
	const bool mirrored = f.mirror && ((k - f.source) & 1);
	double nx, nz;
	if(mirrored)
	{
		// Compass a -> c - a, c twice the mirror line's direction.
		const double c = (2.0 * f.seam + (k + f.source + 1) * f.width) * rad;
		nx = z * std::sin(c) - x * std::cos(c);
		nz = z * std::cos(c) + x * std::sin(c);
	}
	else
	{
		const double d = (k - f.source) * f.width * rad;
		nx = x * std::cos(d) + z * std::sin(d);
		nz = z * std::cos(d) - x * std::sin(d);
	}
	x = nx;
	z = nz;
	return mirrored;
}

// The map's centre in metres, and the slice of a world point (the centre
// itself is in the source).
static inline void Centre(const Grid &bounds, const Folder &f, double &x, double &z)
{
	x = (bounds.minX + f.cx) * 2.0;
	z = (bounds.minZ + f.cz) * 2.0;
}
static inline int SliceAt(const Grid &bounds, const Folder &f, double x, double z)
{
	double cx, cz;
	Centre(bounds, f, cx, cz);
	const double u = x - cx, v = z - cz;
	return (u * u + v * v < 1e-6) ? f.source : Slice(f, Compass(u, v));
}
static inline bool Inside(const Grid &bounds, double x, double z)
{
	return x >= bounds.minX * 2.0 && x <= (bounds.minX + bounds.width - 1) * 2.0 &&
		z >= bounds.minZ * 2.0 && z <= (bounds.minZ + bounds.depth - 1) * 2.0;
}

// A copy's pose in slice k; floor(x, z) gives the ground. A reflected frame
// would be left-handed, which no model can be, so its right vector turns
// round: the copy faces the mirrored way, as upright as the original.
template<class Floor> static inline Pose PoseIn(const Grid &bounds, const Folder &f, int k, const Pose &p, Floor floor)
{
	double cx, cz;
	Centre(bounds, f, cx, cz);
	Pose q = p;
	double x = p.posit[0] - cx, z = p.posit[2] - cz;
	ToSlice(f, k, x, z);
	q.posit[0] = cx + x;
	q.posit[2] = cz + z;
	q.posit[1] = floor(q.posit[0], q.posit[2]) + (p.posit[1] - floor(p.posit[0], p.posit[2]));
	bool mirrored = false;
	for(double *axis : { q.right, q.up, q.front }) mirrored = ToSlice(f, k, axis[0], axis[2]);
	if(mirrored)
		for(double &c : q.right) c = -c;
	return q;
}

// An object as the copy needs it: its kind, team, label and pose. fixed
// objects (the player's craft) are neither copied nor removed.
struct Thing { int id = 0; std::string odf, label; int team = 0; Pose pose = {}; bool fixed = false; };
struct Copy { size_t of; int slice; Pose pose; };
struct ObjectPlan
{
	std::vector<size_t> remove; // indexes of the objects outside the source slice
	std::vector<Copy> build;
	size_t source = 0, outside = 0, same = 0;
};
// The most copies a press builds, and how near (metres, across the ground)
// a copy is the same object: one on a mirror line is its own mirror image.
static const size_t kMAX_OBJECT_COPIES = 4096;
static const double kSAME_PLACE = 1.0;

static inline bool Near(const Pose &a, const Pose &b)
{
	const double dx = a.posit[0] - b.posit[0], dz = a.posit[2] - b.posit[2];
	return dx * dx + dz * dz < kSAME_PLACE * kSAME_PLACE;
}

// What a press does: the objects outside the source go, and each one in it
// gets a copy in every other slice that falls on the map and is not where
// the object or an earlier copy of it already is.
template<class Floor> static inline void PlanObjects(const Grid &bounds, const Folder &f, const std::vector<Thing> &things, Floor floor, ObjectPlan &plan)
{
	plan = ObjectPlan();
	for(size_t t = 0; t < things.size(); ++t)
	{
		const Thing &o = things[t];
		if(o.fixed || o.odf.empty()) continue;
		if(SliceAt(bounds, f, o.pose.posit[0], o.pose.posit[2]) != f.source) { plan.remove.push_back(t); continue; }
		++plan.source;
		const size_t first = plan.build.size();
		for(int k = 0; k < f.slices; ++k)
		{
			if(k == f.source) continue;
			const Pose q = PoseIn(bounds, f, k, o.pose, floor);
			if(!Inside(bounds, q.posit[0], q.posit[2])) { ++plan.outside; continue; }
			bool same = Near(q, o.pose);
			for(size_t c = first; !same && c < plan.build.size(); ++c) same = Near(q, plan.build[c].pose);
			if(same) { ++plan.same; continue; }
			plan.build.push_back({ t, k, q });
		}
	}
}

} }
