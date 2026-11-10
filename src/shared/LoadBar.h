// The load bar (T-800): a strip along the bottom edge of the screen in the
// player's HUD colour, its texts from the left. See LoadBarRules.h.
#pragma once
#include <windows.h>

namespace vrv { namespace loadbar {

// The done part's colour as 0xAARRGGBB, asked once a load; 0: the game's own.
typedef unsigned (*ColourFn)();
// Once per process. Redirects five calls in the exe's load bar; another build
// of the game keeps its own bar. Returns what happened, for the log.
const char *Install(HMODULE exe, ColourFn colour);

} }
