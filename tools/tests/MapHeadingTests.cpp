// The map radar's heading stick (src/shared/EngineMapHeading.h, T-837, T-845,
// T-847): its length as a share of the radar's width, and with Stick = radar
// the player's radar range at the map's scale (WorldToMap's pixels per metre).
#include "EngineMapHeading.h"
#include <cmath>
#include <cstdio>

static int failures = 0, checks = 0;
static void Check(bool ok, const char *what)
{
	++checks;
	if(!ok) { ++failures; std::printf("FAIL: %s\n", what); }
}
static bool Near(float a, float b) { return std::fabs(a - b) < 0.01f; }

int main()
{
	using namespace vrv::mapheading;
	// The share of the radar's width (T-837, default 15 % since T-845).
	Check(Near(Pixels(15, 320), 48.0f), "15 % of a 320 px radar is 48 px");
	Check(Near(Pixels(0, 320), kSTOCK_PIXELS), "0 % is the stock 10 px");
	Check(Near(Pixels(1, 320), kSTOCK_PIXELS), "a share under 10 px keeps the stock stick");
	Check(Near(Pixels(150, 320), 320.0f), "a share over 100 % stops at the radar's width");
	Check(Near(Pixels(50, 0), 128.0f), "a radar not laid out yet counts as 256 px");

	// The radar's reach (T-847): metres times the map's pixels per metre.
	Check(Near(ReachPixels(200.0f, 0.15625f, 0.15625f, 320), 31.25f), "200 m on a 2048 m map of 320 px is 31.25 px");
	Check(Near(ReachPixels(200.0f, -0.15625f, 0.15625f, 320), 31.25f), "a mirrored axis keeps the length");
	Check(Near(ReachPixels(300.0f, 0.2f, 0.3f, 320), 75.0f), "the mean of both axes' scales");
	Check(Near(ReachPixels(5000.0f, 0.3125f, 0.3125f, 320), 320.0f), "the reach stops at the radar's width");
	Check(Near(ReachPixels(20.0f, 0.15625f, 0.15625f, 320), kSTOCK_PIXELS), "a reach under 10 px keeps the stock stick");
	Check(ReachPixels(0.0f, 0.15625f, 0.15625f, 320) == 0.0f, "no range: no reach");
	Check(ReachPixels(200.0f, 0.0f, 0.0f, 320) == 0.0f, "a map not scaled yet: no reach");
	Check(ReachPixels(200.0f, NAN, 0.15f, 320) == 0.0f && ReachPixels(NAN, 0.15f, 0.15f, 320) == 0.0f, "garbage: no reach");
	Check(ReachPixels(200.0f, 5000.0f, 5000.0f, 320) == 0.0f, "an absurd scale: no reach");

	// The length the engine reads: reach when on and known, else the share.
	Check(Near(Length(15, false, 200.0f, 0.15625f, 0.15625f, 320), 48.0f), "switch off: the share, whatever the range");
	Check(Near(Length(15, true, 200.0f, 0.15625f, 0.15625f, 320), 31.25f), "switch on: the radar's reach");
	Check(Near(Length(15, true, 0.0f, 0.15625f, 0.15625f, 320), 48.0f), "switch on, range unknown: the share");
	Check(Near(Length(15, true, 200.0f, 0.0f, 0.0f, 320), 48.0f), "switch on, map scale unknown: the share");
	Check(Near(Length(0, true, 0.0f, 0.0f, 0.0f, 320), kSTOCK_PIXELS), "switch on with share 0 and nothing known: the stock stick");

	// rangeScan text (ODF.md: the class default is 200).
	Check(Near(ScanRange("300.0f"), 300.0f) && Near(ScanRange(" 450 "), 450.0f), "a rangeScan value is the range");
	Check(Near(ScanRange(nullptr), kDEFAULT_SCAN) && Near(ScanRange(""), kDEFAULT_SCAN), "no rangeScan: 200 m");
	Check(Near(ScanRange("junk"), kDEFAULT_SCAN) && Near(ScanRange("-5"), kDEFAULT_SCAN) && Near(ScanRange("0"), kDEFAULT_SCAN), "a bad rangeScan: 200 m");

	// Without the game's image the patch never installs; the reach switch
	// alone keeps the stick wanting it (Set with share 0 does not remove it).
	Stick probe;
	probe.Reach(true);
	Check(probe.Reaching() && !probe.Set(0, nullptr) && !probe.Installed(), "share 0 with the switch on still asks for the patch");
	probe.Reach(false);
	Check(!probe.Reaching() && probe.Set(0, nullptr) && !probe.Installed() && Near(probe.Length(), kSTOCK_PIXELS), "share 0 with the switch off is the stock stick");
	probe.Follow();
	Check(Near(probe.Length(), kSTOCK_PIXELS), "an uninstalled stick keeps the stock length");

	if(failures) { std::printf("FAIL: %d of %d map stick checks\n", failures, checks); return 1; }
	std::printf("PASS: %d map stick checks\n", checks);
	return 0;
}
