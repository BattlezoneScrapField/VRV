// The hop-out aim state (T-492 / T-539, HopAim.h) without the game:
// Verifies view preservation, tick window lifecycle, vehicle-to-pilot
// camera origin parallax compensation, pitch & yaw continuity, and target ray intersection.
// Usage: hopaim.exe
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include "HopAim.h"

using namespace vrv::hopaim;

static int checks;
static void Check(bool ok, const char *label)
{
	++checks;
	if (!ok) { std::fprintf(stderr, "FAIL: %s\n", label); std::exit(1); }
}

int main()
{
	// -----------------------------------------------------------------------
	// Part 1: Baseline HopAim State Lifecycle (Original 22 checks preserved)
	// -----------------------------------------------------------------------
	// A usable direction: a real length, no NaN.
	Check(Usable(Direction{ 0.0f, 0.0f, 1.0f }), "a unit direction is usable");
	Check(Usable(Direction{ 0.3f, -0.2f, 0.1f }), "a short direction is usable");
	Check(!Usable(Direction{ 0.0f, 0.0f, 0.0f }), "a zero direction is not");
	Check(!Usable(Direction{ NAN, 0.0f, 1.0f }), "a NaN direction is not");
	Check(!Usable(Direction{ INFINITY, 0.0f, 0.0f }), "an infinite direction is not");

	// Arming: the latest view wins, for that team, from that tick.
	Saved s;
	Check(!s.armed && s.team == -1 && s.ticks == 0, "a fresh state is empty");
	Check(Arm(s, 1, Direction{ 0.0f, 0.0f, 1.0f }), "arming with a real view succeeds");
	Check(s.armed && s.team == 1 && s.ticks == 0, "the saved team and tick are the arming ones");
	Check(!Arm(s, 2, Direction{}), "a zero view never replaces a saved one");
	Check(s.armed && s.team == 1, "the saved view survives a refused arm");
	Check(Arm(s, 2, Direction{ 1.0f, 0.0f, 0.0f }) && s.team == 2 && s.ticks == 0, "the newest view replaces the old one");

	// The window: same team, a person, at most kMAX_TICKS after arming.
	Check(Due(s, 2, true), "due on the same team's person right after arming");
	Check(!Due(s, 1, true), "not due on another team");
	Check(!Due(s, 2, false), "not due while still in the craft");
	for (int i = 0; i < kMAX_TICKS; ++i) Advance(s);
	Check(s.armed && s.ticks == kMAX_TICKS && Due(s, 2, true), "still due on the last tick of the window");
	Advance(s);
	Check(!s.armed && s.ticks == 0, "one tick past the window forgets the view");
	Check(!Due(s, 2, true), "an expired view never applies");

	// Clearing is unconditional, and advancing an empty state is harmless.
	Arm(s, 3, Direction{ 0.0f, 1.0f, 0.0f });
	Clear(s);
	Check(!s.armed && s.team == -1 && s.ticks == 0, "clearing empties the state");
	const Saved empty;
	Advance(s);
	Check(!s.armed && s.ticks == 0, "advancing an empty state changes nothing");
	Check(!Due(empty, -1, true) && !Due(empty, 0, false), "an empty state is never due");

	// A hop chain in order: in craft, eject, first person tick, then the view
	// is dropped so a later walk is untouched.
	Saved chain;
	Arm(chain, 4, Direction{ 0.0f, 0.1f, -1.0f });
	Check(Due(chain, 4, true), "the hop applies on the first person tick");
	Clear(chain);
	Check(!Due(chain, 4, true) && !Due(chain, 4, false), "after the hop nothing is due again");

	// -----------------------------------------------------------------------
	// Part 2: Wave D / T-539 Parallax Compensation & Aim Restoration Matrix
	// -----------------------------------------------------------------------
	// ArmParallax stores camera origin and explicit target info
	Saved ps;
	Check(ArmParallax(ps, 5, Point{ 10.0f, 3.5f, 20.0f }, Direction{ 0.0f, 0.0f, 1.0f }, true, Point{ 10.0f, 3.5f, 50.0f }),
		"ArmParallax successfully records camera origin and target point");
	Check(ps.armed && ps.hasTarget && ps.targetPt.z == 50.0f, "Saved state holds target point");

	// Scenario 1: Target at 20m distance, vehicle camera at (0, 3.5, 0), pilot eye at (2.0, 1.8, 0)
	{
		const Point craftCam{ 0.0f, 3.5f, 0.0f };
		const Direction craftDir{ 0.0f, 0.0f, 1.0f }; // Looking along +Z
		const Point pilotEye{ 2.0f, 1.8f, 0.0f }; // Pilot ejected 2m to the right, eye at 1.8m
		const float dist = 20.0f;
		const Point intendedTarget{ 0.0f, 3.5f, 20.0f };

		// Without parallax compensation (raw direction), pilot looks along (0, 0, 1):
		// Target point from pilot would be (2.0, 1.8, 20.0) -> offset by (2.0, -1.7, 0)
		// With parallax compensation:
		Direction pDir = ComputeParallaxAim(craftCam, craftDir, pilotEye, dist);

		// Verify pilot ray passes directly through intendedTarget:
		// Ray: pilotEye + pDir * t
		// At target Z = 20: t = (20.0 - 0.0) / pDir.z
		float t = (intendedTarget.z - pilotEye.z) / pDir.z;
		float hitX = pilotEye.x + pDir.x * t;
		float hitY = pilotEye.y + pDir.y * t;
		Check(std::abs(hitX - intendedTarget.x) < 1e-4f, "Parallax ray hits intended target X exactly");
		Check(std::abs(hitY - intendedTarget.y) < 1e-4f, "Parallax ray hits intended target Y exactly");
	}

	// Scenario 2: Close-range target (5m) with large angular offset (e.g. snipe-hop point blank)
	{
		const Point craftCam{ 0.0f, 3.0f, 0.0f };
		const Direction craftDir{ 0.0f, 0.0f, 1.0f };
		const Point pilotEye{ 1.5f, 1.8f, 0.0f };
		const float dist = 5.0f;
		const Point target{ 0.0f, 3.0f, 5.0f };

		Direction pDir = ComputeParallaxAim(craftCam, craftDir, pilotEye, dist);
		float t = (target.z - pilotEye.z) / pDir.z;
		float hitX = pilotEye.x + pDir.x * t;
		float hitY = pilotEye.y + pDir.y * t;
		Check(std::abs(hitX - target.x) < 1e-4f, "Close-range target (5m) hits with millimeter accuracy");
		Check(std::abs(hitY - target.y) < 1e-4f, "Close-range height hits with millimeter accuracy");
	}

	// Scenario 3: Elevated terrain / hill target with pitch
	{
		const Point craftCam{ 100.0f, 10.0f, 100.0f };
		// Aiming up at a hill: pitch ~30 deg up, yaw 45 deg
		const float invSqrt2 = 0.70710678f;
		const Direction craftDir{ invSqrt2 * 0.866025f, 0.5f, invSqrt2 * 0.866025f };
		const Point pilotEye{ 102.0f, 8.5f, 99.0f };
		const Point hillTarget{ 100.0f + craftDir.x * 60.0f, 10.0f + craftDir.y * 60.0f, 100.0f + craftDir.z * 60.0f };

		Direction pDir = ComputeParallaxAim(craftCam, craftDir, pilotEye, 60.0f, true, hillTarget);
		// Check that the direction points to hillTarget from pilotEye
		float dx = hillTarget.x - pilotEye.x;
		float dy = hillTarget.y - pilotEye.y;
		float dz = hillTarget.z - pilotEye.z;
		float len = std::sqrt(dx * dx + dy * dy + dz * dz);
		Check(std::abs(pDir.x - dx / len) < 1e-4f, "Elevated target direction X matches ground truth vector");
		Check(std::abs(pDir.y - dy / len) < 1e-4f, "Elevated target direction Y (pitch) matches ground truth vector");
		Check(std::abs(pDir.z - dz / len) < 1e-4f, "Elevated target direction Z matches ground truth vector");
	}

	// Scenario 4: Long-range sniper target (300m) - smooth parallax convergence
	{
		const Point craftCam{ 0.0f, 3.5f, 0.0f };
		const Direction craftDir{ 0.0f, 0.0f, 1.0f };
		const Point pilotEye{ 2.0f, 1.8f, 0.0f };
		Direction pDirFar = ComputeParallaxAim(craftCam, craftDir, pilotEye, 300.0f);
		// Parallax offset should be small (<0.01) at 300m
		Check(std::abs(pDirFar.x) < 0.01f, "Long range parallax approaches zero smoothly");
		Check(pDirFar.z > 0.999f, "Long range forward alignment preserved");
	}

	// Scenario 5: Pitch and Yaw angle extraction
	{
		const Direction dForward{ 0.0f, 0.0f, 1.0f };
		Check(std::abs(GetYaw(dForward)) < 1e-5f, "Forward yaw is 0");
		Check(std::abs(GetPitch(dForward)) < 1e-5f, "Forward pitch is 0");

		const Direction dUp{ 0.0f, 1.0f, 0.0f };
		Check(std::abs(GetPitch(dUp) - 1.5707963f) < 1e-4f, "Straight up pitch is +pi/2");

		const Direction dDown{ 0.0f, -1.0f, 0.0f };
		Check(std::abs(GetPitch(dDown) - (-1.5707963f)) < 1e-4f, "Straight down pitch is -pi/2");

		const Direction dRight{ 1.0f, 0.0f, 0.0f };
		Check(std::abs(GetYaw(dRight) - 1.5707963f) < 1e-4f, "Right yaw is +pi/2");
	}

	// Scenario 6: Robustness on degenerate inputs
	{
		// Invalid direction falls back to safe forward
		Direction dBad = ComputeParallaxAim(Point{}, Direction{ 0.0f, 0.0f, 0.0f }, Point{});
		Check(Usable(dBad) && dBad.z == 1.0f, "Zero direction falls back safely");

		// Pilot at exact camera position returns craftCamDir directly
		Point samePos{ 5.0f, 5.0f, 5.0f };
		Direction dSame = ComputeParallaxAim(samePos, Direction{ 0.6f, 0.0f, 0.8f }, samePos);
		Check(std::abs(dSame.x - 0.6f) < 1e-5f && std::abs(dSame.z - 0.8f) < 1e-5f,
			"Zero displacement preserves craft camera direction directly");
	}

	std::printf("PASS: %d hop-out aim checks\n", checks);
	return 0;
}
