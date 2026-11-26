#pragma once
// AutoBuild at Cap, the opening (T-660). With the scrap full at the start of a game the
// capped unit took all of it: a scout for 40 of 40, nothing left for a scavenger, and
// no way to get scrap again. So while AutoBuild at Cap is on, the first builds are the
// scavengers. It is decided by the game clock and what stands on the map, nothing of
// its own to save, and every machine of a network game reads the same.
//
// This file has no engine calls: UnitOrders::AutoBuildStep drives it.

namespace vrv { namespace autobuild {

constexpr int kOPENING_DEFAULT_SCAVENGERS = 1;
// After this the game is under way: a lost scavenger no longer stops the capped builds.
constexpr int kOPENING_SECONDS = 600;

enum class Opening {
	None,   // not the opening's business: go on as usual
	Hold,   // a scavenger comes first but cannot start yet: build nothing else
	Build,  // start a scavenger now
};

inline int ClampedMinimum(int minimum) {
    if(minimum < 0) return 0;
    if(minimum > 10) return 10;
    return minimum;
}
// `scavengers` counts only mobile, non-deployed scavengers on the field (excludes deployed extractors).
inline Opening OpeningStep(int gameSeconds, int scavengers, int minimum, bool hasRecycler, bool hasScavengerItem, bool recyclerFree, bool affordable) {
    if(gameSeconds > kOPENING_SECONDS || scavengers >= ClampedMinimum(minimum) || !hasRecycler || !hasScavengerItem)
        return Opening::None;
    return (recyclerFree && affordable) ? Opening::Build : Opening::Hold;
}

} }
