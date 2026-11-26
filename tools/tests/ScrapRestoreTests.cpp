// T-916 / SRC-798, T-1013: the ground scrap bonus rules the mission DLL
// compiles (src/shared/ScrapRestore.h). The header is engine-free, so this
// fixture runs it directly: the empty pocket, the tenth of what is missing,
// the 30 s cooldown, the 30 s block after a hit, and the per-craft timers.
#include "ScrapRestore.h"
#include <cstdio>
#include <cstdlib>

static int checks = 0;
static void Check(bool Pass, const char *Text)
{
	++checks;
	if(!Pass)
	{
		std::fprintf(stderr, "FAIL: %s\n", Text);
		std::exit(1);
	}
}

int main()
{
	using namespace vrv::scrap;
	Check(kRESTORE == 0.10f, "a tenth of what is missing comes back");
	Check(kCOOLDOWN == 30.0, "one bonus every 30 s (T-1013)");
	Check(kHIT_BLOCK == 30.0, "a hit blocks the bonus for 30 s (T-1013)");
	Check(kPICKUP_RANGE > 0.0f, "a pickup without a named taker has a reach");
	Check(kABSORB_RANGE == 15.0f, "a Q absorb reaches exactly the owner's 15 m (T-933)");

	{
		Check(Restored(100, 100) == 100, "a whole pool stays whole");
		Check(Restored(90, 100) == 91, "10 missing gives 1 back");
		Check(Restored(50, 100) == 55, "50 missing gives 10 % of it back");
		Check(Restored(0, 100) == 10, "an empty pool gives a tenth of its maximum");
		Check(Restored(96, 100) == 96, "4 missing is under half a point and gives nothing");
		Check(Restored(95, 100) == 96, "5 missing rounds to one point");
		Check(Restored(40, 30) == 40, "a pool above its maximum is left alone");
		Check(Restored(10, 0) == 10, "no maximum to speak of: nothing comes back");
		Check(NeedsRestore(80, 100, 50, 100), "a hurt hull needs the bonus");
		Check(NeedsRestore(100, 100, 40, 100), "a dry ammo pool needs the bonus");
		Check(!NeedsRestore(100, 100, 100, 100), "a whole craft needs nothing");
		Check(!NeedsRestore(100, 100, 0, 0), "an ammo-less unit counts as full ammo");
	}

	{
		State s;
		Check(s.cooldown == 0.0, "a new craft starts ready");
		Check(!Ready(s, 100.0, 0.0, 2, true), "a carried pocket charge rules the bonus out");
		Check(!Ready(s, 100.0, 0.0, 1, true), "even one charge rules it out");
		Check(Ready(s, 100.0, 0.0, 0, true), "an empty pocket with something missing can take it");
		Check(!Ready(s, 100.0, 0.0, 0, false), "a whole craft has nothing to gain");
		Check(!Take(s, 100.0, 0.0, 2, true) && s.cooldown == 0.0, "a refused take starts no cooldown");
		Check(Take(s, 100.0, 0.0, 0, true) && s.cooldown == 30.0, "taking it starts the 30 s cooldown");
		Check(!Take(s, 100.0, 0.0, 0, true), "a second scrap inside the cooldown gives nothing");
		Tick(s, 29.9);
		Check(!Ready(s, 129.9, 0.0, 0, true), "29.9 s is not enough");
		Tick(s, 0.1);
		Check(Ready(s, 130.0, 0.0, 0, true), "30 s later the bonus is ready again");
	}

	{
		State s;
		Check(!HitBlocked(50.0, 0.0), "never hit: no block");
		Check(HitBlocked(50.0, 40.0) && HitBlocked(50.0, 20.001), "a hit 10 s or 29.999 s ago blocks the bonus");
		Check(!HitBlocked(50.0, 20.0), "exactly 30 s after a hit the block is over");
		Check(!HitBlocked(50.0, 55.0), "a hit timestamp in the future never blocks");
		Check(!Take(s, 50.0, 48.0, 0, true) && s.cooldown == 0.0, "a hit 2 s ago refuses the bonus without spending it");
		Check(Take(s, 50.0, 19.0, 0, true) && s.cooldown == 30.0, "a hit 31 s ago leaves the bonus usable");
	}

	{
		// T-926 (SRC-807): the ring shows the hit block as the pocket's does.
		State s;
		Check(RingArcs(s, 50.0, 0.0, 12) == 0, "nothing blocks: no arcs");
		Check(RingArcs(s, 50.0, 50.0, 12) == 0, "the hit instant starts the ring empty");
		Check(RingArcs(s, 50.0, 48.0, 12) == 0, "a hit 2 s ago has just started the 30 s fill (0 of 12)");
		Check(RingArcs(s, 50.0, 44.0, 12) == 2, "a hit 6 s ago has run a fifth of the 30 s fill (2 of 12)");
		Check(RingArcs(s, 50.0, 35.1, 12) == 5, "a hit 14.9 s ago has half filled the 30 s ring (5 of 12)");
		Check(RingArcs(s, 50.0, 20.0, 12) == 0, "30 s after the hit the block is over");
		s.cooldown = 15.0;
		Check(RingArcs(s, 100.0, 0.0, 12) == 6, "half the 30 s cooldown lights half the ring");
		s.cooldown = 10.0;
		Check(RingArcs(s, 100.0, 99.0, 12) == 0, "the longer hit block covers a short cooldown");
		s.cooldown = 20.0;
		Check(RingArcs(s, 100.0, 80.0, 12) == 4, "a longer cooldown shows its own arcs past the hit block");
		Check(RingArcs(s, 100.0, 0.0, 0) == 0, "no segments: no arcs");
	}

	{
		// T-931 (SRC-812/813): the ring is fed by this time left; the owner
		// wants no digits on screen, so the arcs are the whole timer.
		State s;
		Check(BlockLeft(s, 100.0, 0.0) == 0.0, "nothing blocks: no time left");
		s.cooldown = 30.0;
		Check(BlockLeft(s, 100.0, 0.0) == 30.0, "the full 30 s cooldown counts down");
		s.cooldown = 0.0;
		Check(BlockLeft(s, 50.0, 48.0) == 28.0, "a hit 2 s ago leaves 28 s");
		Check(BlockLeft(s, 50.0, 20.0) == 0.0, "30 s after the hit nothing is left");
		s.cooldown = 10.0;
		Check(BlockLeft(s, 50.0, 48.0) == 28.0, "the longer hit block wins");
		s.cooldown = 30.0;
		Check(BlockLeft(s, 50.0, 48.0) == 30.0, "the longer cooldown wins");
		Check(BlockLeft(s, 50.0, 60.0) == 30.0, "a future hit timestamp leaves the cooldown");
	}

	{
		State s;
		Tick(s, -1.0);
		Check(s.cooldown == 0.0, "a non-positive step changes nothing");
		s.cooldown = 5e-10;
		Tick(s, 0.0);
		Check(s.cooldown > 0.0, "a zero step does not run the cooldown");
		Tick(s, 1.0);
		Check(s.cooldown == 0.0, "a cooldown within a nanosecond of zero snaps to zero");
	}

	{
		Reset();
		Check(States().empty(), "a reset empties every timer");
		State &a = Of(7);
		a.cooldown = 42.0;
		Check(Of(7).cooldown == 42.0 && Of(8).cooldown == 0.0, "timers are kept by handle");
		Forget(7);
		Check(States().count(7) == 0 && States().count(8) == 1, "a removed craft is forgotten alone");
		Check(Of(7).cooldown == 0.0, "a reused handle starts ready again");
	}
	std::printf("PASS: %d ground scrap bonus checks (tenth of the missing, 30 s cooldown, 30 s hit block, cooldown ring, visible wait, per-craft timers)\n", checks);
}
