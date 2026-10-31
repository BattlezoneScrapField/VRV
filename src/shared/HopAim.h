#pragma once
// Keeping the aim across a hop-out (T-492, SRC-442 #3). The pilot's crosshair
// is the view, and the engine re-seats it from the pilot's own facing, so in
// 2.0.185 leaving a craft throws the aim away where BZ1 kept it. VRV remembers
// the view direction while the local player still sits in a craft and puts the
// pilot's facing on it in the first person ticks after the hop, so the view
// that follows keeps pointing where the ship aimed (snipe-hop).
//
// This header is only the decision: no SDK types, no engine calls. The host
// glue lives in DllBase.cpp (DLLAPI Update), which every mission DLL builds.
// The window is short on purpose: a direction remembered before a pause or a
// respawn must never turn a later pilot.
//
// Pure code for tools\tests\HopAimTests.cpp.
#include <cmath>

namespace vrv { namespace hopaim {

// ~1 s at the game's 30 ticks a second: long enough for the engine to make the
// pilot and run one frame, short enough that a stale view never applies.
static const int kMAX_TICKS = 30;

struct Direction
{
	float x = 0.0f, y = 0.0f, z = 0.0f;
};

struct Saved
{
	bool armed = false;
	int team = -1;
	int ticks = 0;
	Direction dir;
};

// A view direction is usable only when it has a real length and no NaN/inf.
static inline bool Usable(const Direction &d)
{
	if (!(d.x == d.x) || !(d.y == d.y) || !(d.z == d.z)) return false; // NaN
	const float length2 = d.x * d.x + d.y * d.y + d.z * d.z;
	return length2 > 1e-6f && length2 < 1e12f;
}

static inline void Clear(Saved &s)
{
	s.armed = false;
	s.team = -1;
	s.ticks = 0;
	s.dir = Direction{};
}

// Called every tick while the local player still owns a craft: the newest view
// direction wins, and the window restarts from that tick.
static inline bool Arm(Saved &s, int team, const Direction &dir)
{
	if (!Usable(dir)) return false;
	s.armed = true;
	s.team = team;
	s.ticks = 0;
	s.dir = dir;
	return true;
}

// Called after the engine's own update: apply only for the same local team, on
// a person, inside the window.
static inline bool Due(const Saved &s, int localTeam, bool localIsPerson)
{
	return s.armed && localIsPerson && s.team == localTeam && s.ticks <= kMAX_TICKS;
}

// One tick passes; an expired direction is forgotten rather than kept warm.
static inline void Advance(Saved &s)
{
	if (!s.armed) return;
	if (++s.ticks > kMAX_TICKS) Clear(s);
}

}} // namespace vrv::hopaim
