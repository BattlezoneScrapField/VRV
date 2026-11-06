#pragma once
// T-686: when the computer's recycler gets a new deploy order, and where. No SDK here:
// tools/tests/DeployWatchTests.cpp runs it through CpuDirector::DeployRecycler.
//
// A deployment takes 14-18 s of standing still (32 games), and before it the recycler
// drives to the nearest point of the 32 m grid. A watchdog on the clock alone (a new
// order every 20 s) replaced any order that needed more than a few seconds of driving,
// and from the third order on every order did: a random place, drive, replaced, on a
// real game 19 orders and 7 minutes. So the clock runs only while the recycler stands:
// driving is progress, standing past a full deployment is not. On Wireless.bzn a first
// order needs 20 to 25 s, so the old clock replaced it in every game there.
namespace vrv { namespace deploywatch {

// CpuDirector::Execute checks every 5 s.
static const int kCHECK_SECONDS = 5;
// Standing still on one order for this many checks: it is not going to deploy there.
// 40 s. The longest deployment seen in the 32 games took 25 s with its drive, and checks
// 5 s apart can miss a short drive altogether (Wireless.bzn: 11 m between two checks
// that both read 0 m/s), so the drive may count as standing.
static const int kSTILL_CHECKS = 8;
// On one order for this many checks, even if it never stands still (pushed about by
// other craft, or driving against a wall): 120 s.
static const int kORDER_CHECKS = 24;
// Slower than this is standing (m/s, along the ground): a hover craft settling drifts.
static const float kMOVING_SPEED = 1.0f;
// A place elsewhere: this far at least and, growing with the orders, this far at most,
// so the base stays where the map put it.
static const float kMIN_ELSEWHERE = 20.0f;
static const float kMAX_ELSEWHERE = 60.0f;

// The counter is one saved int (CpuDirector::m_CPUDeployWaits): checks standing in the
// low byte, checks on the order above. A save made before T-686 holds a small number of
// checks, which reads as checks standing.
inline int StandingChecks(int waits) { return waits & 0xff; }
inline int OrderChecks(int waits) { return waits >> 8; }

enum Next
{
	kWAIT,       // this order is still working
	kSAME_PLACE, // it is off the order (an AIP with IdleAllCraft cancels it): again, where it stands
	kNEW_PLACE,  // this order failed: somewhere else
};

// One check. `onOrder`: the recycler's command is still the deploy order.
inline Next Check(int &waits, bool onOrder, float speed)
{
	if(!onOrder)
	{
		waits = 0;
		return kSAME_PLACE;
	}
	const int total = OrderChecks(waits) + 1;
	const int standing = (speed < kMOVING_SPEED) ? StandingChecks(waits) + 1 : 0;
	if((standing >= kSTILL_CHECKS) || (total >= kORDER_CHECKS))
	{
		waits = 0;
		return kNEW_PLACE;
	}
	waits = standing | (total << 8);
	return kWAIT;
}

// How far away order number `tries` may go, when it goes elsewhere.
inline float ElsewhereRadius(int tries)
{
	const float radius = kMIN_ELSEWHERE + 10.0f * static_cast<float>(tries);
	return (radius < kMAX_ELSEWHERE) ? radius : kMAX_ELSEWHERE;
}

} }
