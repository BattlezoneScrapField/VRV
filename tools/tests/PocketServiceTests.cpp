// T-911 / SRC-794, T-1013: the pocket service charge rules the mission DLL
// compiles (src/shared/PocketService.h). The header is engine-free, so this
// fixture runs it directly: two charges, a 60 s cooldown between uses and the
// stock service pod's 1500/1500 (T-1013), a 15 s block after a hit, a refill
// only at a bay with hull and ammo already whole, one service pod stocking one
// charge (T-928), and the AI's own repair-trip decision.
#include "PocketService.h"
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
	using namespace vrv::pocket;
	Check(kMAX_CHARGES == 2, "a craft carries two charges");
	Check(kUSE_COOLDOWN == 60.0 && kHIT_BLOCK == 15.0, "60 s between uses and a 15 s block after a hit");
	Check(kSERVICE_HEAL == 1500, "one charge gives the stock service pod's 1500 (T-1013)");
	Check(NeedsAutoService(1000, 2000, 1500, 1500, 50, 25), "HP alone triggers at its threshold");
	Check(NeedsAutoService(2000, 2000, 500, 2000, 50, 25), "ammo alone triggers at its threshold");
	Check(!NeedsAutoService(1001, 2000, 501, 2000, 50, 25), "values above the thresholds leave the charge ready");
	Check(!NeedsAutoService(500, 2000, 500, 2000, 0, 0), "zero disables a threshold");
	Check(!NeedsAutoService(2000, 2000, 2000, 2000, 100, 100), "full craft never wastes a charge even at 100 percent");
	Check(!NeedsAutoService(2000, 2000, 0, 0, 50, 25), "craft without an ammo pool cannot trigger the ammo threshold");

	{
		State s;
		Check(s.charges == 2 && s.cooldown == 0.0, "a new craft starts with two charges and no cooldown");
		Check(Ready(s, 100.0, 0.0), "both charges are ready when never hit");
		Check(Use(s, 100.0, 0.0), "Q spends one charge");
		Check(s.charges == 1 && s.cooldown == 60.0, "one charge left and the full 60 s cooldown set");
		Check(!Use(s, 100.0, 0.0), "a second press inside the cooldown spends nothing");
		Tick(s, 59.9);
		Check(!Ready(s, 159.9, 0.0) && s.charges == 1, "59.9 s of cooldown is not enough");
		Tick(s, 0.1);
		Check(Ready(s, 160.0, 0.0) && Use(s, 160.0, 0.0) && s.charges == 0, "60 s later the next charge is spent");
		Check(!Ready(s, 220.0, 0.0), "an empty craft has nothing to spend even after the cooldown");
	}

	{
		State s;
		Check(!HitBlocked(50.0, 0.0), "never hit: no block");
		Check(HitBlocked(50.0, 40.0) && HitBlocked(50.0, 35.001), "a hit 10 s or 14.999 s ago blocks a use");
		Check(!HitBlocked(50.0, 35.0), "exactly 15 s after a hit the block is over");
		Check(!HitBlocked(50.0, 55.0), "a hit timestamp in the future never blocks");
		Check(!Use(s, 50.0, 48.0) && s.charges == 2 && s.cooldown == 0.0, "a hit 2 s ago refuses the use without spending it");
		Check(Use(s, 50.0, 34.0) && s.charges == 1, "a hit 16 s ago leaves the charge usable");
	}

	{
		State s;
		Check(RingArcs(s, 100.0, 0.0, 12) == 0, "nothing blocks: no ring arcs");
		Check(RingArcs(s, 40.0, 40.0, 12) == 0, "a hit this instant starts the ring empty");
		Check(RingArcs(s, 50.0, 40.0, 12) == 8, "10 s into the 15 s hit block two thirds of the ring is lit");
		Check(RingArcs(s, 50.0, 42.5, 12) == 6, "half the 15 s hit block lights half the ring");
		Check(RingArcs(s, 50.0, 35.001, 12) == 11, "the last moment of the hit block lights every arc but one");
		Check(RingArcs(s, 50.0, 35.0, 12) == 0, "the hit block over: the ring is gone");
		Check(RingArcs(s, 50.0, 34.0, 12) == 0, "an old hit draws nothing");
		Check(RingArcs(s, 50.0, 55.0, 12) == 0, "a future hit timestamp draws nothing");
		s.cooldown = 60.0;
		Check(RingArcs(s, 100.0, 0.0, 12) == 0, "a fresh use cooldown starts the ring empty");
		s.cooldown = 30.0;
		Check(RingArcs(s, 100.0, 0.0, 12) == 6, "half the 60 s use cooldown lights half the ring");
		s.cooldown = 1.0;
		Check(RingArcs(s, 100.0, 0.0, 12) == 11, "the last second of the use cooldown lights 11 arcs");
		s.cooldown = 20.0;
		Check(RingArcs(s, 50.0, 47.0, 12) == 8, "the longer use cooldown sets the ring, not a short hit block");
		s.cooldown = 2.0;
		Check(RingArcs(s, 50.0, 38.0, 12) == 9, "a longer hit block sets the ring over a short use cooldown");
		Check(RingArcs(s, 50.0, 38.0, 0) == 0, "no arcs asked for: no ring");
	}

	{
		State s;
		Check(!Refill(s, true, true, false), "a dry ammo pool refuses the bay refill");
		Check(!Refill(s, true, false, true), "a damaged hull refuses the bay refill");
		Check(!Refill(s, false, true, true), "away from a bay nothing is stocked");
		s.charges = 1;
		Check(Refill(s, true, true, true) && s.charges == 2, "at a bay with hull and ammo whole both charges return at once");
		Check(!Refill(s, true, true, true), "a whole stock is not refilled again");
		s.charges = 0;
		Check(Refill(s, true, true, true) && s.charges == 2, "an empty stock refills to two, never three");
		// An ammo-less unit (a person, a building) counts as full ammo.
		Check(NeedsService(1.0f, 0.0f, 0.0f) == false, "no ammo pool: health alone decides the service need");
	}

	{
		State s;
		s.charges = 0;
		Check(StockOne(s) && s.charges == 1, "one picked-up service pod stocks one charge (T-928)");
		Check(StockOne(s) && s.charges == 2, "a second picked-up pod fills the other charge");
		Check(!StockOne(s) && s.charges == 2, "a full pocket takes nothing from a pod");
		Check(Use(s, 100.0, 0.0) && s.charges == 1 && s.cooldown == 60.0, "a charge spent leaves one and the cooldown");
		Check(StockOne(s) && s.charges == 2 && s.cooldown == 60.0, "a picked-up pod refills one charge during the cooldown");
		s.charges = 1;
		Check(StockOne(s) && s.charges == 2, "one pod refills a half-spent pocket by one, never three");
	}

	{
		Check(NextDisc(0) == 0 && NextDisc(1) == 1 && NextDisc(2) == 2, "the next use spends the highest carried charge");
		Check(NextDisc(3) == 2 && NextDisc(-1) == 0, "the disc index never leaves one to two");
	}
	{
		Check(RingDisc(1) == 1 && RingDisc(2) == 2, "the ring sits on the charge the next use spends");
		Check(RingDisc(0) == 0 && RingDisc(-1) == 0, "an empty pocket carries no ring: the scrap one is the single cooldown (T-935)");
		Check(RingDisc(3) == 2, "the ring disc never leaves one to two");
	}

	{
		Check(NeedsService(0.29f, 1.0f, 1.0f), "hurt below 30% needs service");
		Check(!NeedsService(0.30f, 1.0f, 1.0f), "30% is not hurt by the service rule");
		Check(NeedsService(1.0f, 0.10f, 1.0f), "ammo at 10% needs service");
		Check(!NeedsService(1.0f, 0.11f, 1.0f), "ammo above 10% does not");
	}

	{
		Reset();
		Check(Charges().empty(), "a reset empties every pool");
		State &a = Of(7);
		Check(a.charges == 2, "a newly seen craft starts whole");
		Check(Use(a, 10.0, 0.0) && Of(7).charges == 1, "the pool is kept by handle");
		State &b = Of(8);
		Check(b.charges == 2 && Of(7).charges == 1, "handles keep separate pools");
		Forget(7);
		Check(Charges().count(7) == 0 && Charges().count(8) == 1, "a removed craft is forgotten alone");
		State &again = Of(7);
		Check(again.charges == 2, "a reused handle starts whole again");
	}

	{
		// The computer's own repair trip: spend the charge when hurt and not
		// attacked, otherwise keep driving to its pod.
		State s;
		const bool needs = NeedsService(0.20f, 1.0f, 1.0f);
		Check(needs && Use(s, 200.0, 0.0), "an AI craft hurt and unmolested spends a charge");
		Check(s.charges == 1, "the AI spend takes one charge");
		State t;
		Check(needs && !Use(t, 200.0, 190.0), "an AI craft hit 10 s ago keeps driving instead");
		State u;
		Tick(u, 30.0);
		Check(!NeedsService(1.0f, 1.0f, 1.0f) && Ready(u, 230.0, 0.0), "a whole craft has no repair trip to spend on");
	}
	{
		// T-1030 (SRC-903): HasCharges skips zero-charge craft immediately
		// without allocating, and NeedsTripService stays true across the whole
		// return trip until restored (>= 90% hull and >= 85% ammo).
		Reset();
		Check(!HasCharges(0), "zero handle has no charges");
		Check(HasCharges(42) && Charges().count(42) == 0, "fresh craft has charges without inserting a map entry");
		Of(42).charges = 1;
		Check(HasCharges(42), "craft with 1 charge remains eligible");
		Of(42).charges = 0;
		Check(!HasCharges(42), "craft with 0 charges is skipped immediately");
		Check(NeedsTripService(0.55f, 1.0f, 1.0f), "partially healed craft at 55% hull still needs trip service");
		Check(NeedsTripService(0.95f, 0.60f, 1.0f), "partially reloaded craft at 60% ammo still needs trip service");
		Check(!NeedsTripService(0.90f, 0.85f, 1.0f), "craft at 90% hull and 85% ammo has finished trip service");
		Check(!NeedsTripService(0.92f, 0.0f, 0.0f), "ammo-less craft at 92% hull has finished trip service");
	}
	std::printf("PASS: %d pocket service charge checks (count, cooldown, hit block, bay refill, pod restock, next disc, AI trips)\n", checks);
}
