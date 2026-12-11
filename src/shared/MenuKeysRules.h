// The rules of the menu keys (T-680): where an arrow goes and what a list does
// with it. No engine and no Windows here, so a test can run every rule; the
// engine's side is MenuKeys.cpp.
#pragma once

namespace vrv { namespace menukeys {

const int kMAX_CHAIN = 12;   // windows above a control that count for "own panel"
const int kMAX_NODES = 1024; // a page never has this many things to press
const unsigned kIDLE_MS = 6000; // the frame goes this long after the last key
const int kFRAME_MARGIN = 2;    // frame outside the control, UI units
const float kCLIMB = 25.0f;     // Up/Down: cost of each window left

struct Box { int l, t, r, b; };

enum Kind { kBUTTON, kLIST, kSLIDER, kEDIT, kCHECKLIST };
enum Dir { kUP, kDOWN, kLEFT, kRIGHT };

struct Node {
	const void *control;
	Kind kind;
	Box box;
	const void *chain[kMAX_CHAIN]; // the windows above it, top level first
	int depth;
	int x, y;                      // a point of it the mouse can reach
	int chosenName;                // named as a page's first stop
};

// The nearest node that way, or -1. Left and Right stay on the row, Up and Down
// keep to the node's own window first.
inline int Neighbour(const Node *nodes, int count, int from, Dir d)
{
	if(from < 0 || from >= count) return -1;
	const Node &a = nodes[from];
	const float ax = (a.box.l + a.box.r) * 0.5f, ay = (a.box.t + a.box.b) * 0.5f;
	int best = -1;
	float cost = 0.0f;
	for(int i = 0; i < count; ++i)
	{
		if(i == from) continue;
		const Node &b = nodes[i];
		const float bx = (b.box.l + b.box.r) * 0.5f, by = (b.box.t + b.box.b) * 0.5f;
		float p, c;
		if(d == kUP || d == kDOWN)
		{
			p = d == kDOWN ? by - ay : ay - by;
			// Below means starting below the middle: a tall list beside a
			// button is not under it.
			if(d == kDOWN ? (float)b.box.t < ay : (float)b.box.b > ay) continue;
			const int low = a.box.l > b.box.l ? a.box.l : b.box.l;
			const int high = a.box.r < b.box.r ? a.box.r : b.box.r;
			const float gap = low > high ? (float)(low - high) : 0.0f;
			int common = 0;
			while(common < a.depth && common < b.depth && a.chain[common] == b.chain[common]) ++common;
			const float dx = bx > ax ? bx - ax : ax - bx;
			c = p + 0.5f * gap + 0.01f * dx + kCLIMB * (float)(a.depth - common);
		}
		else
		{
			p = d == kRIGHT ? bx - ax : ax - bx;
			const bool theirsHolds = (float)b.box.t <= ay && ay <= (float)b.box.b;
			const bool oursHolds = (float)a.box.t <= by && by <= (float)a.box.b;
			if(!theirsHolds && !oursHolds) continue;
			const int low = a.box.t > b.box.t ? a.box.t : b.box.t;
			const int high = a.box.b < b.box.b ? a.box.b : b.box.b;
			const float gap = low > high ? (float)(low - high) : 0.0f;
			const float dy = by > ay ? by - ay : ay - by;
			c = p + 3.0f * gap + 0.01f * dy;
		}
		if(p <= 2.0f) continue;
		if(best < 0 || c < cost) { best = i; cost = c; }
	}
	return best;
}

// A page's first stop, in its top window: one it names, else the first in
// reading order.
inline int FirstStop(const Node *nodes, int count)
{
	int best = -1;
	for(int i = 0; i < count; ++i)
	{
		if(nodes[i].depth < 1 || nodes[0].depth < 1 || nodes[i].chain[0] != nodes[0].chain[0]) continue;
		if(nodes[i].chosenName) return i;
		if(best < 0 || nodes[i].box.t < nodes[best].box.t ||
		   (nodes[i].box.t == nodes[best].box.t && nodes[i].box.l < nodes[best].box.l)) best = i;
	}
	return best < 0 && count > 0 ? 0 : best;
}

// What an arrow does on a list.
enum ListStep {
	kLEAVE,      // the arrow goes on to the next stop
	kROW_UP,     // the engine's own Up
	kROW_DOWN,   // the engine's own Down
	kSCROLL_UP,  // the wheel: a list with nothing to select only scrolls
	kSCROLL_DOWN
};

// count rows, visible of them on screen, selected row (-1 none), top row shown.
// A list that fits is one stop for the arrows, so it never holds anybody inside.
inline ListStep ListArrow(Dir d, int count, int visible, int selected, int top, bool selects)
{
	if(d != kUP && d != kDOWN) return kLEAVE;
	if(count <= visible) return kLEAVE;
	if(!selects)
	{
		if(d == kUP) return top > 0 ? kSCROLL_UP : kLEAVE;
		return top + visible < count ? kSCROLL_DOWN : kLEAVE;
	}
	if(d == kUP) return selected > 0 ? kROW_UP : kLEAVE;
	return selected < count - 1 ? kROW_DOWN : kLEAVE;
}

// Enter on a list that fits takes the next row and goes round: the race lists.
// Returns true for "go to the first row", false for "the engine's own Down".
inline bool EnterWraps(int count, int selected) { return selected < 0 || selected >= count - 1; }

// A check list's arrows move a row of its own, -1 to leave.
inline int CheckRow(Dir d, int count, int row)
{
	if(d == kUP) return row > 0 ? row - 1 : -1;
	if(d == kDOWN) return row < count - 1 ? row + 1 : -1;
	return -1;
}

// The top row that shows row, given the top now.
inline int TopShowing(int row, int top, int visible)
{
	if(row < top) return row;
	if(visible > 0 && row >= top + visible) return row - visible + 1;
	return top;
}

// Slider: which arrows change it. A tall one goes up and down, others sideways;
// the other pair goes on to the next stop.
inline bool SliderTakes(Dir d, int width, int height)
{
	return height > width ? (d == kUP || d == kDOWN) : (d == kLEFT || d == kRIGHT);
}

// The next value when the slider has no step of its own: a twentieth of the range.
inline float SliderNext(float value, float low, float range, bool down)
{
	const float step = range / 20.0f;
	const float next = down ? value + step : value - step;
	if(next < low) return low;
	if(next > low + range) return low + range;
	return next;
}

// Control names, compared without case as the engine does.
inline char Fold(char c) { return c >= 'A' && c <= 'Z' ? (char)(c + 32) : c; }

inline bool NameStarts(const char *name, const char *prefix)
{
	for(; *prefix; ++name, ++prefix) if(Fold(*name) != Fold(*prefix)) return false;
	return true;
}

inline bool NameIs(const char *name, const char *other)
{
	for(; *other; ++name, ++other) if(Fold(*name) != Fold(*other)) return false;
	return !*name;
}

// The flight HUD: it never takes the keys, the pause menus are drawn over it.
inline bool HudWindow(const char *window)
{
	static const char *const kHUD[] = {
		"BasePanel", "InfoPanel", "ActionPanel", "CommandPanel", "RequirePopup", "FactoryPanel",
		"GroupPanel", "ObjectiveDisplay", "InfoDisplay", "ScrapGauge", "StatsPanel",
		"WaitingForNewClient", "WaitingForResync", "TeamPanel", "WeaponPanel", "StatusPanel", "StatusIcon",
		// T-1081: a driven constructor's build list; its digits go through the rig hook.
		"VrvRigBuild"
	};
	for(const char *hud : kHUD) if(NameIs(window, hud)) return true;
	return false;
}

// While one of these is up the keys are the game's: in the editor and in
// Satellite the arrows steer the camera.
inline bool OwnKeysWindow(const char *window)
{
	return NameIs(window, "SatellitePanel") || NameStarts(window, "Edit") || NameStarts(window, "VrvEditor");
}

// A page's first stop, by the name of its control.
inline bool FirstStopName(const char *control)
{
	static const char *const kFIRST[] = { "PlayNow", "List", "TabStart", "Slot1" };
	for(const char *name : kFIRST) if(NameIs(control, name)) return true;
	return false;
}

} }
