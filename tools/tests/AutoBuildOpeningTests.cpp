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
	static const int d=kOPENING_DEFAULT_SCAVENGERS;
	Check(OpeningStep(30, 0, d, true, true, true, true) == Opening::Build, "no scavenger at the start: build one");
	Check(OpeningStep(30, 1, d, true, true, true, true) == Opening::None, "the default minimum is one, not two");
	Check(OpeningStep(30, 0, 0, true, true, true, true) == Opening::None, "minimum 0 builds no opening scavenger");
	Check(OpeningStep(30, 1, 2, true, true, true, true) == Opening::Build, "minimum 2 still builds the second");
	Check(OpeningStep(30, 2, 2, true, true, true, true) == Opening::None, "minimum 2 is satisfied");
	Check(OpeningStep(30, 0, 10, true, true, true, true) == Opening::Build, "minimum 10 is accepted");
	Check(OpeningStep(30, 0, 11, true, true, true, true) == Opening::Build, "values above 10 clamp");
	Check(OpeningStep(30, 0, -1, true, true, true, true) == Opening::None, "values below 0 clamp");
	Check(ClampedMinimum(-5)==0 && ClampedMinimum(3)==3 && ClampedMinimum(20)==10, "minimum clamps to 0..10");

	Check(OpeningStep(30, 0, d, true, true, false, true) == Opening::Hold, "recycler busy: wait, build nothing else");
	Check(OpeningStep(30, 1, 2, true, true, true, false) == Opening::Hold, "no scrap yet: wait, build nothing else");

	Check(OpeningStep(30, 0, d, false, true, true, true) == Opening::None, "no recycler: nothing to hold for");
	Check(OpeningStep(30, 0, d, true, false, true, true) == Opening::None, "no scavenger to build: nothing to hold for");

	Check(OpeningStep(kOPENING_SECONDS, 0, d, true, true, true, true) == Opening::Build, "the last second of the opening");
	Check(OpeningStep(kOPENING_SECONDS + 1, 1, d, true, true, true, true) == Opening::None, "later a lost scavenger stops nothing");
	Check(OpeningStep(kOPENING_SECONDS + 1, 0, d, true, true, false, false) == Opening::None, "later nothing is held");

	std::printf("PASS: %d AutoBuild opening checks\n", checks);
	return 0;
}
