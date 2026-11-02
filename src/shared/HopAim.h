#pragma once
// Keeping the aim across a hop-out (T-492 / T-539, SRC-470 #4).
// In stock 2.0.185, leaving a craft resets the view to the pilot's initial facing,
// losing the vehicle's aim orientation and introducing angular parallax offset.
//
// VRV captures the vehicle camera origin, view direction, and world target point,
// applies parallax compensation between vehicle camera and pilot eye positions,
// and orients the pilot and camera with pitch & yaw continuity upon ejection.
//
// Pure code for tools\tests\HopAimTests.cpp. No SDK types or engine calls in this header.
#include <cmath>

namespace vrv { namespace hopaim {

// ~1 s at the game's 30 ticks a second: long enough for the engine to make the
// pilot and run one frame, short enough that a stale view never applies.
static const int kMAX_TICKS = 30;

struct Direction
{
	float x = 0.0f, y = 0.0f, z = 0.0f;
};

struct Point
{
	float x = 0.0f, y = 0.0f, z = 0.0f;
};

struct Saved
{
	bool armed = false;
	int team = -1;
	int ticks = 0;
	Direction dir;
	Point camPos;
	bool hasTarget = false;
	Point targetPt;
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
	s.camPos = Point{};
	s.hasTarget = false;
	s.targetPt = Point{};
}

// Called every tick while the local player still owns a craft: the newest view
// direction wins, and the window restarts from that tick.
static inline bool Arm(Saved &s, int team, const Point &camPos, const Direction &dir, bool hasTarget = false, const Point &targetPt = Point{})
{
	if (!Usable(dir)) return false;
	s.armed = true;
	s.team = team;
	s.ticks = 0;
	s.dir = dir;
	s.camPos = camPos;
	s.hasTarget = hasTarget;
	s.targetPt = targetPt;
	return true;
}

static inline bool Arm(Saved &s, int team, const Direction &dir)
{
	return Arm(s, team, Point{}, dir, false, Point{});
}

// Parallax-aware arming alias
static inline bool ArmParallax(Saved &s, int team, const Point &camPos, const Direction &dir, bool hasTarget = false, const Point &targetPt = Point{})
{
	return Arm(s, team, camPos, dir, hasTarget, targetPt);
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

// Computes parallax-compensated pilot view direction from pilot eye to target point
static inline Direction ComputeParallaxAim(
	const Point &craftCamPos,
	const Direction &craftCamDir,
	const Point &pilotEyePos,
	float fallbackDistance = 100.0f,
	bool hasExplicitTarget = false,
	const Point &explicitTarget = Point{})
{
	if (!Usable(craftCamDir)) return Direction{ 0.0f, 0.0f, 1.0f };

	Point target;
	if (hasExplicitTarget) {
		target = explicitTarget;
	} else {
		if (fallbackDistance <= 0.1f) fallbackDistance = 100.0f;
		target.x = craftCamPos.x + craftCamDir.x * fallbackDistance;
		target.y = craftCamPos.y + craftCamDir.y * fallbackDistance;
		target.z = craftCamPos.z + craftCamDir.z * fallbackDistance;
	}

	float dx = target.x - pilotEyePos.x;
	float dy = target.y - pilotEyePos.y;
	float dz = target.z - pilotEyePos.z;
	const float lenSq = dx * dx + dy * dy + dz * dz;

	if (lenSq < 1e-4f) {
		return craftCamDir;
	}

	const float invLen = 1.0f / std::sqrt(lenSq);
	return Direction{ dx * invLen, dy * invLen, dz * invLen };
}

static inline float GetYaw(const Direction &d)
{
	return std::atan2(d.x, d.z);
}

static inline float GetPitch(const Direction &d)
{
	float y = d.y;
	if (y > 1.0f) y = 1.0f;
	if (y < -1.0f) y = -1.0f;
	return std::asin(y);
}

}} // namespace vrv::hopaim
