#pragma once
// The panel's arrow as flat rectangles one pixel high, for the game's own
// interface to draw (HudCursor.h, T-689). No windows.h here: the test reads it
// as it is.

namespace vrv { namespace hudcursor {

struct ArrowCorner { int x, y; };
// The classic pointer's outline, half as large again; its tip is the hot spot.
const ArrowCorner kARROW[] = { { 0, 0 }, { 0, 25 }, { 6, 19 }, { 10, 29 }, { 15, 27 }, { 11, 18 }, { 18, 18 } };
const int kARROW_CORNERS = static_cast<int>(sizeof(kARROW) / sizeof(kARROW[0]));
const int kARROW_W = 20, kARROW_H = 31;
const int kARROW_RUNS = 160; // room for every row's runs

// Pixels x0 up to x1 of row y, from the hot spot.
struct ArrowRun { int x0, x1, y; bool white; };

inline bool ArrowInside(int x, int y)
{
	if(x < 0 || y < 0 || x >= kARROW_W || y >= kARROW_H) return false;
	// A quarter into the pixel, not its middle: the middle of the tip's pixel lies on the outline.
	const float px = x + 0.25f, py = y + 0.5f;
	bool inside = false;
	for(int i = 0, j = kARROW_CORNERS - 1; i < kARROW_CORNERS; j = i++)
	{
		const float ax = static_cast<float>(kARROW[i].x), ay = static_cast<float>(kARROW[i].y);
		const float bx = static_cast<float>(kARROW[j].x), by = static_cast<float>(kARROW[j].y);
		if(((ay > py) != (by > py)) && (px < (bx - ax) * (py - ay) / (by - ay) + ax)) inside = !inside;
	}
	return inside;
}

// White inside, black where a neighbour is outside: a line one pixel wide.
inline bool ArrowWhite(int x, int y)
{
	for(int dy = -1; dy <= 1; ++dy)
		for(int dx = -1; dx <= 1; ++dx)
			if(!ArrowInside(x + dx, y + dy)) return false;
	return true;
}

// The whole arrow, top row first. Returns how many runs it wrote.
inline int ArrowRuns(ArrowRun *out, int room)
{
	int count = 0;
	for(int y = 0; y < kARROW_H; ++y)
		for(int x = 0; x < kARROW_W;)
		{
			if(!ArrowInside(x, y)) { ++x; continue; }
			const bool white = ArrowWhite(x, y);
			int end = x + 1;
			while(end < kARROW_W && ArrowInside(end, y) && ArrowWhite(end, y) == white) ++end;
			if(count < room) out[count++] = { x, end, y, white };
			x = end;
		}
	return count;
}

} }
