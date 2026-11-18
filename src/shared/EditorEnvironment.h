#pragma once
// The map editor's Sun, Light & Fog and Weather windows (T-460, T-453). The
// 2.0.185 engine takes the sun, the fog, the rain, the splats, the sprites,
// the stars and the dome only as commands (sun.angle 12, sky.fogColor r g b,
// rain.cutDist 400, ...): no variable a slider could hold. VRV's windows
// (vrv_editor_env.cfg, tools/New-EditorEnvironment.ps1) move integer
// variables of VRV's own, and the UI timer (UnitOrders::RefreshEscape) sends
// each change as its command, as the stock panels' buttons do (sky.save
// writes them to a .sky: seen in play). The map's own values cannot be read
// back, so the first look after the editor opens only remembers the sliders:
// nothing is sent until the player moves one or picks a preset.
//
// 2.0.206.10's editor drives these same names but binds them with UseVar,
// which only works there because 206 registers them as variables. In 185 they
// are console commands (docs/iface/FUNCTIONS.md, handler 0x6c6a2), so 206's
// panes cannot be copied as cfg: the bridge above is what carries them.
// Only commands whose argument count is measured in FUNCTIONS.md are here;
// names 185 does not have at all (per-channel colours, fog.height*,
// fog.local*, rain.bead*, splat.*.max/minwidth, stars.azim/elevspeed) are
// engine-only and stay out (reference/BZCC-2.0.206.10/EDITOR_MERGE_NOTES.md).
// `splat.water.color` is out too: its row shares a `!=` guard list, so its
// argument count is not measured. The Sun and Light/Fog settings above the
// Weather block were T-460's: their four names (sun.angle, sun.period,
// sun.color, sky.fogColor) sit in guard lists too, but
// docs/engine/ENVIRONMENT-COMMANDS.md measures their contracts directly, and
// they have been in play since T-460.
#include <cstddef>
#include <cstdio>
#include <cstring>

namespace vrv { namespace editorenv {

// A command and the variables that give its numbers, in order, with their
// range (the windows' sliders take theirs from here) and how a value goes to
// the engine:
//   kPLAIN   as it is (whole numbers);
//   kPERIOD  the sun's speed in degrees an hour as the period of its whole
//            turn in real hours (360 / speed; 0 stands): a slider of the
//            period itself moved the sun ten times faster at its low end
//            than at its high end (seen in play, T-465);
//   kDAYTIME the sun's place on its turn in degrees (90 rises, 180 noon,
//            270 sets) as sun.angle, which is the time of day in the
//            period's hours: with a 24 h period 0..5.5 was night and 6.2 the
//            sun on the horizon (seen in play, T-460). Sent again whenever
//            the speed (kSPEED_VAR) moves, so one turn of the slider is one
//            turn of the sun at any speed (T-466: a fast sun made the slider
//            many turns).
// The sun's size is in degrees ("sun size = %f degrees").
enum Kind { kPLAIN, kPERIOD, kDAYTIME };
struct Setting { const char *command; const char *vars[4]; int low, high; Kind kind; };
static const float kSTILL_PERIOD = 100000.0f; // hours: a sun that stands
static const char *const kSPEED_VAR = "vrv.editor.sun.speed";
static const Setting kSETTINGS[] = {
	{ "sun.size", { "vrv.editor.sun.size", nullptr, nullptr }, 1, 45, kPLAIN },
	{ "sun.period", { "vrv.editor.sun.speed", nullptr, nullptr }, 0, 360, kPERIOD },
	{ "sun.angle", { "vrv.editor.sun.angle", nullptr, nullptr }, 0, 359, kDAYTIME },
	{ "sun.color", { "vrv.editor.sun.red", "vrv.editor.sun.green", "vrv.editor.sun.blue" }, 0, 255, kPLAIN },
	{ "sky.ambientColor", { "vrv.editor.ambient.red", "vrv.editor.ambient.green", "vrv.editor.ambient.blue" }, 0, 255, kPLAIN },
	{ "sky.fogColor", { "vrv.editor.fog.red", "vrv.editor.fog.green", "vrv.editor.fog.blue" }, 0, 255, kPLAIN },
	{ "sky.fogRange", { "vrv.editor.fog.start", "vrv.editor.fog.end", nullptr }, 0, 2000, kPLAIN },
	{ "sky.visibilityRange", { "vrv.editor.visibility", nullptr, nullptr }, 50, 2000, kPLAIN },
	// The Weather window (T-453), every one an argument count measured in
	// docs/iface/FUNCTIONS.md. Rain's own numbers are in the engine's metres
	// and metres a second; the splat colours take the stock panels' 0..255 and
	// the engine divides by 255 itself (sky.fogColor is read the same way).
	{ "rain.cutDist", { "vrv.editor.rain.cut", nullptr, nullptr }, 0, 2000, kPLAIN },
	{ "rain.minDist", { "vrv.editor.rain.min", nullptr, nullptr }, 0, 2000, kPLAIN },
	{ "rain.domeColor", { "vrv.editor.rain.red", "vrv.editor.rain.green", "vrv.editor.rain.blue" }, 0, 255, kPLAIN },
	{ "splat.ground.color", { "vrv.editor.splat.ground.red", "vrv.editor.splat.ground.green", "vrv.editor.splat.ground.blue" }, 0, 255, kPLAIN },
	{ "dome.ambient", { "vrv.editor.dome.red", "vrv.editor.dome.green", "vrv.editor.dome.blue" }, 0, 255, kPLAIN },
	{ "chrome.color", { "vrv.editor.chrome.red", "vrv.editor.chrome.green", "vrv.editor.chrome.blue", "vrv.editor.chrome.alpha" }, 0, 255, kPLAIN },
	{ "sprites.azim", { "vrv.editor.sprites.azim", nullptr, nullptr }, 0, 359, kPLAIN },
	{ "sprites.elev", { "vrv.editor.sprites.elev", nullptr, nullptr }, 0, 90, kPLAIN },
	{ "sprites.distance", { "vrv.editor.sprites.distance", nullptr, nullptr }, 0, 2000, kPLAIN },
	{ "sprites.height", { "vrv.editor.sprites.height", nullptr, nullptr }, 0, 2000, kPLAIN },
	{ "stars.distance", { "vrv.editor.stars.distance", nullptr, nullptr }, 0, 2000, kPLAIN },
	{ "sky.tileSize", { "vrv.editor.sky.tilesize", nullptr, nullptr }, 1, 512, kPLAIN },
};
static const int kSETTING_COUNT = (int)(sizeof(kSETTINGS) / sizeof(kSETTINGS[0]));
static inline int VarCount(const Setting &s) { int n = 0; while(n < 4 && s.vars[n]) ++n; return n; }
// The period of a sun of this speed, clamped to the speed's range as its own
// command is (the sun's place must be read on the period the engine has).
static inline float PeriodHours(int speed)
{
	for(const Setting &s : kSETTINGS) if(s.kind == kPERIOD) speed = speed < s.low ? s.low : (speed > s.high ? s.high : speed);
	return speed > 0 ? 360.0f / (float)speed : kSTILL_PERIOD;
}

// T-837: the commands whose change the ground's light has to take (the
// sun's place, its period, which moves the place, its colour and the shadow
// colour). The engine builds the ground's light only when the ground
// changes; terrain.recomputevalues builds it again for the whole map. The
// UI timer sends it kRELIGHT_TICKS ticks after the last such change.
static const int kRELIGHT_TICKS = 8;
static inline bool LightsGround(const char *line)
{
	for(const char *c : { "sun.angle ", "sun.period ", "sun.color ", "sky.ambientColor " })
		if(!strncmp(line, c, strlen(c))) return true;
	return false;
}

// VRV's tabs beside the editor's top bar give editor.page these values (the
// stock tabs use 0..10); a window shows only while the page is its own. A
// stock tab hides only the stock windows, so the timer hides VRV's. The
// paths take the leading | of (de)activation; IsActive takes the name (+1).
static const int kSUN_PAGE = 11, kAIR_PAGE = 12, kWEATHER_PAGE = 15;
static const char *const kTABS = "|VrvEditorTabs";
static const char *const kSUN_WINDOW = "|VrvEditorSun";
static const char *const kAIR_WINDOW = "|VrvEditorAir";
static const char *const kWEATHER_WINDOW = "|VrvEditorWeather";

struct State
{
	bool seen;
	int values[kSETTING_COUNT][4];
};
static inline void Reset(State &state) { state.seen = false; }

// One setting's command line, numbers clamped to the range; fog that ends
// before it starts ends 1 m after. A kDAYTIME setting's second value is the
// sun's speed.
static inline void Line(const Setting &s, const int *values, char *out, size_t size)
{
	int v[4] = { 0, 0, 0, 0 };
	const int n = VarCount(s);
	for(int k = 0; k < n; ++k) v[k] = values[k] < s.low ? s.low : (values[k] > s.high ? s.high : values[k]);
	if(n == 2 && v[1] <= v[0]) v[1] = v[0] + 1;
	if(s.kind == kPERIOD) snprintf(out, size, "%s %.4f", s.command, PeriodHours(v[0]));
	else if(s.kind == kDAYTIME) snprintf(out, size, "%s %.4f", s.command, (float)v[0] / 360.0f * PeriodHours(values[1]));
	else if(n == 1) snprintf(out, size, "%s %d", s.command, v[0]);
	else if(n == 2) snprintf(out, size, "%s %d %d", s.command, v[0], v[1]);
	else if(n == 3) snprintf(out, size, "%s %d %d %d", s.command, v[0], v[1], v[2]);
	else snprintf(out, size, "%s %d %d %d %d", s.command, v[0], v[1], v[2], v[3]);
}

// One look (the UI timer, VRV's windows made): get(name) reads a variable,
// send(line) runs a console command. The first look remembers; every later
// one sends what changed since (the period before the sun's place, so the
// place is read on the new period). Returns the number of commands sent.
template<class Get, class Send> static int Step(State &state, Get get, Send send)
{
	int sent = 0;
	for(int i = 0; i < kSETTING_COUNT; ++i)
	{
		const Setting &s = kSETTINGS[i];
		const int n = VarCount(s);
		int now[4] = { 0, 0, 0, 0 };
		bool changed = false;
		for(int k = 0; k < n; ++k)
		{
			now[k] = get(s.vars[k]);
			changed = changed || (now[k] != state.values[i][k]);
			state.values[i][k] = now[k];
		}
		if(s.kind == kDAYTIME)
		{
			now[1] = get(kSPEED_VAR);
			changed = changed || (now[1] != state.values[i][1]);
			state.values[i][1] = now[1];
		}
		if(!state.seen || !changed) continue;
		char line[96];
		Line(s, now, line, sizeof(line));
		send(line);
		++sent;
	}
	state.seen = true;
	return sent;
}

} }
