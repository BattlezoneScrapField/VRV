// AutoBuild at Cap: scavengers before capped units (T-660). No game.
#include "AutoBuildOpening.h"
#include <cstdio>
#include <cstdlib>

using namespace vrv::autobuild;

static int checks = 0;
static void Check(bool ok, const char *what) {
	++checks;
	if(!ok) { std::printf("FAIL: %s\n", what); std::exit(1); }
}

int main() {
	Check(OpeningStep(30, 0, true, true, true, true) == Opening::Build, "no scavenger at the start: build one");
	Check(OpeningStep(30, 1, true, true, true, true) == Opening::Build, "one scavenger: build the second");
	Check(OpeningStep(30, 2, true, true, true, true) == Opening::None, "two: the opening is over");
	Check(OpeningStep(30, 3, true, true, true, true) == Opening::None, "more than two: nothing to do");

	Check(OpeningStep(30, 0, true, true, false, true) == Opening::Hold, "recycler busy: wait, build nothing else");
	Check(OpeningStep(30, 1, true, true, true, false) == Opening::Hold, "no scrap yet: wait, build nothing else");

	Check(OpeningStep(30, 0, false, true, true, true) == Opening::None, "no recycler: nothing to hold for");
	Check(OpeningStep(30, 0, true, false, true, true) == Opening::None, "no scavenger to build: nothing to hold for");

	Check(OpeningStep(kOPENING_SECONDS, 0, true, true, true, true) == Opening::Build, "the last second of the opening");
	Check(OpeningStep(kOPENING_SECONDS + 1, 1, true, true, true, true) == Opening::None, "later a lost scavenger stops nothing");
	Check(OpeningStep(kOPENING_SECONDS + 1, 0, true, true, false, false) == Opening::None, "later nothing is held");

	std::printf("PASS: %d AutoBuild opening checks\n", checks);
	return 0;
}
