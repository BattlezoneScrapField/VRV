// T-1096: starting units are placed on their recycler's ground, never on a
// hill, a ridge or a cliff top beside it. Executes the production placement
// of src/shared/MapUtils.h (GroundNear, IsFlatGround, the start-ground checks,
// TryBuildingGroundNear, GroundNearForODF), sliced in by Test-StartGround.ps1,
// against a fixture terrain and a scripted GetPositionNear.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>

typedef int Handle;
struct Vector
{
	float x, y, z;
	Vector() : x(0), y(0), z(0) {}
	Vector(float X, float Y, float Z) : x(X), y(Y), z(Z) {}
};

// Terrain kinds: 0 canyon floor with a 60 m plateau past x = 110 (the wall
// rises over x 100..110); 1 floor with a 40 m hill of radius 20 at (60, 0);
// 2 floor with a thin 50 m ridge over x 50..56 (flat floor on both sides).
static int terrain = 0;
static float TerrainFindFloor(float x, float z)
{
	switch(terrain)
	{
	case 0:
		if(x <= 100.0f) return 0.0f;
		if(x >= 110.0f) return 60.0f;
		return (x - 100.0f) * 6.0f;
	case 1:
	{
		const float d = sqrtf((x - 60.0f) * (x - 60.0f) + z * z);
		return d < 20.0f ? 40.0f : (d < 30.0f ? (30.0f - d) * 4.0f : 0.0f);
	}
	default:
		return (x >= 50.0f && x <= 56.0f) ? 50.0f : 0.0f;
	}
}

// GetPositionNear hands out a scripted list of spots, then repeats the last.
static std::vector<Vector> spots;
static size_t spotCursor = 0;
static int nearCalls = 0;
static Vector GetPositionNear(const Vector &, float, float)
{
	++nearCalls;
	const Vector p = spots[spotCursor < spots.size() ? spotCursor : spots.size() - 1];
	if(spotCursor < spots.size()) ++spotCursor;
	return p;
}
static void Script(int kind, const std::vector<Vector> &list) { terrain = kind; spots = list; spotCursor = 0; nearCalls = 0; }

static bool GetAllGameObjectHandles(size_t &count, Handle *) { count = 0; return true; }
static bool IsAround(Handle) { return false; }
static void GetPosition(Handle, Vector &out) { out = Vector(); }
static bool buildingOdf = false;
static bool IsBuildingODF(const char *) { return buildingOdf; }

#include "start_ground_impl.inc"

static int failures = 0, checks = 0;
static void Check(bool ok, const char *what)
{
	++checks;
	if(!ok) { ++failures; printf("FAIL: %s\n", what); }
}
static bool Near(float a, float b) { return fabsf(a - b) < 0.01f; }

int main()
{
	const Vector recycler(0.0f, 0.0f, 0.0f);

	// The screenshot case: the first random spots are on the plateau above the
	// canyon (60 m up); a vehicle goes to the canyon floor spot after them.
	buildingOdf = false;
	Script(0, { Vector(115, 0, 0), Vector(118, 0, 20), Vector(40, 0, 30) });
	Vector v = GroundNearForODF("ivturr", recycler, 30.0f, 120.0f);
	Check(Near(v.x, 40.0f) && Near(v.z, 30.0f), "a starting vehicle skips the cliff-top plateau for the canyon floor");
	Check(TerrainFindFloor(v.x, v.z) < 1.0f, "the starting vehicle stands on the recycler's ground");
	Check(Near(v.y, 5.0f), "a starting vehicle keeps its 5 m drop height");

	// A spot on the cliff wall itself (steep) is refused as well.
	Script(0, { Vector(105, 0, 0), Vector(30, 0, -40) });
	v = GroundNearForODF("ivturr", recycler, 30.0f, 120.0f);
	Check(Near(v.x, 30.0f) && Near(v.z, -40.0f), "a starting vehicle never lands on the cliff wall");

	// A hill top beside the base is refused.
	Script(1, { Vector(60, 0, 0), Vector(-50, 0, 10) });
	v = GroundNearForODF("ivscav", recycler, 30.0f, 120.0f);
	Check(Near(v.x, -50.0f) && Near(v.z, 10.0f), "a starting vehicle skips a hill top");

	// Flat floor at the recycler's height, but behind a ridge: refused.
	Script(2, { Vector(80, 0, 0), Vector(-70, 0, 0) });
	v = GroundNearForODF("ivtank", recycler, 30.0f, 120.0f);
	Check(Near(v.x, -70.0f), "a starting vehicle never starts behind a ridge wall");

	// A good first spot is taken at once: one random draw, nothing else moves.
	Script(0, { Vector(45, 0, 45), Vector(115, 0, 0) });
	v = GroundNearForODF("ivtank", recycler, 30.0f, 120.0f);
	Check(Near(v.x, 45.0f) && Near(v.z, 45.0f) && nearCalls == 1, "open flat ground keeps the first random spot");

	// Nothing qualifies: the lowest of the spots seen, never the plateau.
	Script(0, { Vector(115, 0, 0), Vector(104, 0, 0) });
	v = GroundNearForODF("ivtank", recycler, 30.0f, 120.0f);
	Check(TerrainFindFloor(v.x, v.z) < 60.0f, "with no good spot the unit takes the one nearest the recycler's height");

	// Starting buildings: the flat plateau is refused, the floor taken.
	buildingOdf = true;
	Script(0, { Vector(130, 0, 0), Vector(125, 0, 10), Vector(-40, 0, -40) });
	Vector b;
	const bool found = TryBuildingGroundNear(recycler, 30.0f, 140.0f, b);
	Check(found && Near(b.x, -40.0f) && Near(b.z, -40.0f), "a starting building is never set on the plateau");
	Check(found && Near(b.y, 0.0f), "a starting building sits flush on the recycler's ground");

	// Determinism: the same terrain and draws give the same spot (lockstep).
	buildingOdf = false;
	Script(1, { Vector(60, 0, 0), Vector(-50, 0, 10) });
	const Vector first = GroundNearForODF("ivscav", recycler, 30.0f, 120.0f);
	Script(1, { Vector(60, 0, 0), Vector(-50, 0, 10) });
	const Vector second = GroundNearForODF("ivscav", recycler, 30.0f, 120.0f);
	Check(Near(first.x, second.x) && Near(first.z, second.z) && Near(first.y, second.y), "placement is deterministic");

	if(failures)
	{
		printf("FAIL: %d of %d start ground checks\n", failures, checks);
		return 1;
	}
	printf("PASS: %d start ground checks\n", checks);
	return 0;
}
