#pragma once
// Original ISDF Laser-Guided Rocket Launcher (T-540, SRC-470 #5; T-696).
// Half-Life 2 inspired laser RPG: the rocket follows the laser's surface
// point, not an object centre. 4.0 s life (half the stock Shadow's 8.0 s),
// 1.3 s cooldown (half the old rate), 25 % less damage.
//
// Pure header without SDK types or Windows headers. Executed by LaserRocketTests.cpp
// and integrated into VRV mission DLLs.
#include <cmath>
#include <cstdint>
#include <array>
#include <algorithm>

namespace vrv { namespace laserrocket {

// Guidance parameters
static constexpr float kDEFAULT_MAX_RANGE = 300.0f; // matches native 2.0.185 LaserMissile range
static constexpr float kLIFETIME_SECONDS = 4.0f;    // half the stock Shadow's 8.0 s
static constexpr int kMAX_GUIDANCE_TICKS = 120;     // 4.0 s @ 30 ticks/s
static constexpr float kROCKET_SPEED = 160.0f;       // baseline Shadow was 100.0f
static constexpr float kCOOLDOWN_SECONDS = 1.3f;     // old 0.65 s, halved rate

struct Vector3
{
	float x = 0.0f, y = 0.0f, z = 0.0f;

	Vector3 operator+(const Vector3 &o) const { return { x + o.x, y + o.y, z + o.z }; }
	Vector3 operator-(const Vector3 &o) const { return { x - o.x, y - o.y, z - o.z }; }
	Vector3 operator*(float s) const { return { x * s, y * s, z * s }; }
};

static inline float Dot(const Vector3 &a, const Vector3 &b)
{
	return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline float Length(const Vector3 &v)
{
	return std::sqrt(Dot(v, v));
}

static inline Vector3 Normalize(const Vector3 &v)
{
	const float len = Length(v);
	if (len > 1e-6f) return { v.x / len, v.y / len, v.z / len };
	return { 0.0f, 1.0f, 0.0f };
}

// Active guidance lifecycle state
struct GuidanceState
{
	bool active = false;
	int ticksRemaining = 0;
	int shooterTeam = 0;
	bool hasSurfaceHit = false;
	Vector3 hitPoint{};
	Vector3 hitNormal{ 0.0f, 1.0f, 0.0f };
};

static inline void Reset(GuidanceState &s)
{
	s.active = false;
	s.ticksRemaining = 0;
	s.shooterTeam = 0;
	s.hasSurfaceHit = false;
	s.hitPoint = Vector3{};
	s.hitNormal = Vector3{ 0.0f, 1.0f, 0.0f };
}

// Called when player fires a laser-guided rocket
static inline void OnFired(GuidanceState &s, int team, int maxTicks = kMAX_GUIDANCE_TICKS)
{
	s.active = true;
	s.ticksRemaining = maxTicks;
	s.shooterTeam = team;
}

// Called on each simulation step
static inline void OnTick(GuidanceState &s)
{
	if (!s.active) return;
	if (--s.ticksRemaining <= 0)
	{
		Reset(s);
	}
}

// Called on weapon unequip, craft ejection, death or timeout
static inline void OnTerminated(GuidanceState &s)
{
	Reset(s);
}

// Raycast against terrain: samples terrain floor height along the view ray
template <typename TerrainFloorFn>
static inline bool RaycastTerrain(
	const Vector3 &origin,
	const Vector3 &dir,
	float maxDist,
	TerrainFloorFn getTerrainFloor,
	Vector3 &outHit,
	Vector3 &outNormal)
{
	if (maxDist <= 1.0f) maxDist = kDEFAULT_MAX_RANGE;
	const Vector3 d = Normalize(dir);

	// Coarse stepping followed by binary refinement
	const float stepSize = 5.0f;
	float currentDist = 2.0f;
	bool foundCross = false;
	float prevDist = currentDist;

	while (currentDist <= maxDist)
	{
		const Vector3 p = origin + d * currentDist;
		const float groundY = getTerrainFloor(p.x, p.z);
		if (p.y <= groundY)
		{
			foundCross = true;
			break;
		}
		prevDist = currentDist;
		currentDist += stepSize;
	}

	if (!foundCross)
	{
		// Fallback to maximum range point at terrain height
		const Vector3 p = origin + d * maxDist;
		const float groundY = getTerrainFloor(p.x, p.z);
		outHit = { p.x, (std::max)(p.y, groundY), p.z };
		outNormal = { 0.0f, 1.0f, 0.0f };
		return false;
	}

	// Binary search refinement
	float lo = prevDist;
	float hi = currentDist;
	for (int i = 0; i < 8; ++i)
	{
		const float mid = (lo + hi) * 0.5f;
		const Vector3 p = origin + d * mid;
		const float groundY = getTerrainFloor(p.x, p.z);
		if (p.y <= groundY) hi = mid;
		else lo = mid;
	}

	const float hitDist = (lo + hi) * 0.5f;
	outHit = origin + d * hitDist;

	// Approximate surface normal from neighboring terrain samples
	const float delta = 0.5f;
	const float yL = getTerrainFloor(outHit.x - delta, outHit.z);
	const float yR = getTerrainFloor(outHit.x + delta, outHit.z);
	const float yD = getTerrainFloor(outHit.x, outHit.z - delta);
	const float yU = getTerrainFloor(outHit.x, outHit.z + delta);
	outNormal = Normalize(Vector3{ (yL - yR) / (2.0f * delta), 1.0f, (yD - yU) / (2.0f * delta) });
	return true;
}

// Builds laser dot marker quad on the hit surface
// Returns number of vertices (4) and indices (6)
template <typename MeshType>
static inline bool BuildLaserDotMesh(
	const GuidanceState &s,
	const Vector3 &cameraPos,
	MeshType &mesh,
	float dotRadius = 0.35f)
{
	mesh.vertexCount = 0;
	mesh.indexCount = 0;
	if (!s.active || !s.hasSurfaceHit) return false;
	if (!std::isfinite(cameraPos.x) || !std::isfinite(cameraPos.y) || !std::isfinite(cameraPos.z) ||
		!std::isfinite(s.hitPoint.x) || !std::isfinite(s.hitPoint.y) || !std::isfinite(s.hitPoint.z) ||
		!std::isfinite(s.hitNormal.x) || !std::isfinite(s.hitNormal.y) || !std::isfinite(s.hitNormal.z) ||
		!std::isfinite(dotRadius)) return false;

	// Calculate right and up vectors tangential to camera view / hit surface
	const Vector3 toCam = Normalize(cameraPos - s.hitPoint);
	const Vector3 rawRight{ toCam.z, 0.0f, -toCam.x };
	const Vector3 right = Length(rawRight)>1e-6f?Normalize(rawRight):Vector3{ 1.0f, 0.0f, 0.0f };
	const Vector3 up = Normalize(Vector3{
		right.y * toCam.z - right.z * toCam.y,
		right.z * toCam.x - right.x * toCam.z,
		right.x * toCam.y - right.y * toCam.x
	});

	// Lift slightly above surface to prevent Z-fighting
	const Vector3 center = s.hitPoint + s.hitNormal * 0.05f;

	const float r = (std::max)(0.1f, dotRadius);
	const float red = 1.0f, green = 0.15f, blue = 0.15f, alpha = 0.90f;

	const Vector3 corners[4] = {
		center - right * r - up * r,
		center + right * r - up * r,
		center + right * r + up * r,
		center - right * r + up * r
	};
	const float uvs[4][2] = { {0.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 1.0f} };

	for (int i = 0; i < 4; ++i)
	{
		mesh.vertices[i] = { corners[i].x, corners[i].y, corners[i].z, red, green, blue, alpha, uvs[i][0], uvs[i][1] };
	}
	mesh.vertexCount = 4;

	// Two triangles: 0-1-2 and 0-2-3
	mesh.indices[0] = 0; mesh.indices[1] = 1; mesh.indices[2] = 2;
	mesh.indices[3] = 0; mesh.indices[4] = 2; mesh.indices[5] = 3;
	mesh.indexCount = 6;
	return true;
}

}} // namespace vrv::laserrocket
