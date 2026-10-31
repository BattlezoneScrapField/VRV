// The hop-out aim state (T-492, HopAim.h) without the game: a direction is
// remembered only while it is usable, applies only to the local team's person
// inside the tick window, and expires instead of lingering.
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

	std::printf("PASS: %d hop-out aim checks\n", checks);
	return 0;
}
