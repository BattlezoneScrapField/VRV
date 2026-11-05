// The camera pod's watch list (CamPodWatch.h): what can be watched, stepping, keys.
#include "CamPodWatch.h"
#include <cstdio>
#include <cstdlib>

using namespace vrv::campod;
static int checks = 0;
static void Check(bool yes, const char *why) { ++checks; if(!yes) { std::fprintf(stderr, "FAIL camera pod: %s\n", why); std::exit(1); } }

int main()
{
	Check(Watchable(2, 1, true, false, true), "an allied player with a craft can be watched");
	Check(!Watchable(1, 1, true, false, true), "not yourself");
	Check(!Watchable(2, 1, false, false, true), "not a player with no craft");
	Check(!Watchable(2, 1, true, true, true), "not another camera pod");
	Check(!Watchable(2, 1, true, false, false), "not an enemy: a pod must not show where an enemy looks");

	const std::vector<int> keys = { 3, 7, 12 };
	Check(Step(keys, 0, 1) == 3 && Step(keys, 3, 1) == 7 && Step(keys, 7, 1) == 12, "P walks up the list from your own view");
	Check(Step(keys, 12, 1) == 0, "past the last is your own view");
	Check(Step(keys, 0, -1) == 12 && Step(keys, 12, -1) == 7 && Step(keys, 3, -1) == 0, "Shift+P walks down, past the first is your own view");
	Check(Step(keys, 5, 1) == 7 && Step(keys, 5, -1) == 3, "a key gone from the list steps from where it was");
	Check(Step(keys, 99, 1) == 0 && Step(keys, 1, -1) == 0, "gone past either end: your own view");
	Check(Step({}, 0, 1) == 0 && Step({}, 7, 1) == 0 && Step({}, 7, -1) == 0, "nobody to watch: your own view");
	// A whole round comes back to where it started, either way.
	for(int direction : { 1, -1 }) {
		int key = 0, visited = 0;
		do { key = Step(keys, key, direction); ++visited; } while(key != 0 && visited < 10);
		Check(visited == 4, "one round visits every key and your own view once");
	}

	Check(KeyStep(false, true, false, false, false) == 1, "a press of P steps on");
	Check(KeyStep(false, true, true, false, false) == -1, "with Shift it steps back");
	Check(KeyStep(true, true, false, false, false) == 0, "a held key steps once");
	Check(KeyStep(false, false, false, false, false) == 0, "no key, no step");
	Check(KeyStep(false, true, false, true, false) == 0 && KeyStep(false, true, false, false, true) == 0, "Ctrl and Alt are other commands");

	const Point eye = EyeOf({ 10, 100, 20 }, { 0, 0, 1 }, { 0, 1, 0 }, false);
	Check(eye.x == 10 && eye.y > 100 && eye.z > 20, "the eye is ahead of and above the craft");
	const Point banked = EyeOf({ 0, 0, 0 }, { 1, 0, 0 }, { 0, 0, 1 }, false);
	const Point craft = EyeOf({ 0, 0, 0 }, { 0, 0, 1 }, { 0, 1, 0 }, false);
	const Point pilot = EyeOf({ 0, 0, 0 }, { 0, 0, 1 }, { 0, 1, 0 }, true);
	Check(pilot.z < craft.z && pilot.y < craft.y && pilot.z > 0.0f, "a pilot on foot has no hull to clear");
	Check(banked.x > 0 && banked.y == 0 && banked.z > 0, "it turns with the craft");
	std::printf("PASS: %d camera pod checks\n", checks);
	return 0;
}
