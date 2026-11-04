#include "SatelliteFog.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <limits>

using namespace vrv::satfog;

static int checks = 0;
static void Check(bool ok, const char* why) {
    ++checks;
    if (!ok) { std::fprintf(stderr, "FAIL Satellite fog: %s\n", why); std::exit(1); }
}

int main() {
    State state;
    const float nan = std::numeric_limits<float>::quiet_NaN();
    Values map{50.f, 1200.f, 99999.f};

    Check(!Apply(false, true, 2000, map, state).write, "ordinary view starts with no saved state and writes nothing");

    Output on = Apply(true, true, 2000, map, state);
    Check(on.write && on.values.visibility == 2000.f && on.values.minFog == 50.f && on.values.maxFog == 1200.f,
        "entering Satellite sets clear range and keeps the map's fog");
    Check(state.savedValid && Same(state.saved, map), "the game's own values are remembered once");
    Check(!Apply(true, true, 2000, on.values, state).write, "a steady frame does not write the same values again");

    Output off = Apply(true, false, 1200, on.values, state);
    Check(off.write && off.values.minFog == 99999.f && off.values.maxFog == 99999.f && off.values.visibility == 1200.f,
        "fog off removes both fog limits and uses the selected range");

    Output clamped = Apply(true, false, 9999, off.values, state);
    Check(clamped.values.visibility == 2000.f && clamped.values.minFog == 99999.f, "range is clamped to 2000 m");
    Output low = Apply(true, false, 10, clamped.values, state);
    Check(low.values.visibility == 700.f, "range is clamped to 700 m");
    Check(!Apply(true, false, std::numeric_limits<int>::min(), low.values, state).write, "an out-of-range distance keeps the clamped range");

    Output backOn = Apply(true, true, 900, low.values, state);
    Check(backOn.values.minFog == map.minFog && backOn.values.maxFog == map.maxFog && backOn.values.visibility == 900.f,
        "fog on restores the map's original wash while keeping the range");

    Output restore = Apply(false, true, 900, backOn.values, state);
    Check(restore.write && Same(restore.values, map) && !state.savedValid,
        "leaving restores exactly the remembered fog and visibility");
    Check(!Apply(false, true, 900, restore.values, state).write, "leaving twice writes nothing");

    State invalid;
    Values broken{nan, 100.f, 100.f};
    Check(!Apply(true, true, 1000, broken, invalid).write && !invalid.savedValid,
        "unreadable game values are not remembered or overwritten");

    // A later visit may see the fog changed by the player in the meantime.
    State second;
    Values live{80.f, 900.f, 500.f};
    Check(Apply(true, true, 700, live, second).values.visibility == 700.f, "later visits keep their own saved values");
    Values restored = Apply(false, true, 700, live, second).values;
    Check(Same(restored, live), "each visit restores what it found");

    // The map's fog is the sky's (T-615 probe: the gameprefs alone changed
    // nothing on screen): the console's sky commands clear it and bring it back.
    auto is = [](const SkyOutput& out, std::initializer_list<const char*> want) {
        if (out.count != static_cast<int>(want.size())) return false;
        int i = 0;
        for (const char* w : want) if (std::strcmp(out.line[i++], w) != 0) return false;
        return true;
    };
    Sky sky;
    Check(SkyCommands(false, false, 1000, sky).count == 0, "the ordinary view sends no sky command");
    Check(is(SkyCommands(true, false, 1000, sky), {"sky.save vrvsatellite", "sky.fogRange 1000 1001", "sky.visibilityRange 1000"}),
        "entering Satellite with fog off saves the map's sky, pushes the fog out and sets the range");
    Check(SkyCommands(true, false, 1000, sky).count == 0, "a steady Satellite frame sends nothing");
    Check(is(SkyCommands(true, false, 1600, sky), {"sky.fogRange 1600 1601", "sky.visibilityRange 1600"}),
        "a new range moves the fog and the sight range together");
    Check(is(SkyCommands(true, false, 99999, sky), {"sky.fogRange 2000 2001", "sky.visibilityRange 2000"}),
        "the sky range is clamped to 2000 m");
    Check(is(SkyCommands(true, true, 2000, sky), {"sky.load vrvsatellite", "sky.visibilityRange 2000"}),
        "fog back on restores the map's own fog and keeps the range");
    Check(is(SkyCommands(true, false, 10, sky), {"sky.fogRange 700 701", "sky.visibilityRange 700"}),
        "fog off again clears it at the 700 m minimum");
    Check(is(SkyCommands(false, false, 700, sky), {"sky.load vrvsatellite"}) && !sky.saved,
        "leaving Satellite loads the map's sky back");
    Check(SkyCommands(false, false, 700, sky).count == 0, "leaving twice sends nothing");
    Sky kept;
    Check(is(SkyCommands(true, true, 1000, kept), {"sky.save vrvsatellite", "sky.visibilityRange 1000"}),
        "fog on keeps the map's fog and sets only the sight range");
    Check(SkyCommands(false, true, 1000, kept, true).count == 0 && !kept.saved,
        "at mission end the next map's own sky is left alone");
    Check(is(SkyCommands(true, true, 1000, kept), {"sky.save vrvsatellite", "sky.visibilityRange 1000"}),
        "a later visit saves the sky it finds again");

    std::printf("PASS: %d Satellite fog/visibility policy checks\n", checks);
    return 0;
}
