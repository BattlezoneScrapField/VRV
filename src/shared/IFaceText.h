#pragma once
// Text for the game's IFace string variables (IFace_SetString). The game
// ends, without a word in its log, when a value of 128 characters or more
// reaches one (T-513, seen in play on Ctrl+.'s status line: Light -> Std's
// line of 128 ended the game every time, Gold -> Std's of 127 did not). So
// every text VRV makes for one goes through Fit.
#include <string>

namespace vrv { namespace iface {

static const size_t kTEXT_MAX = 127;

// The text as it fits: cut after its last whole word and "..." after that.
inline std::string Fit(const char *text)
{
	std::string out = text ? text : "";
	if(out.size() <= kTEXT_MAX) return out;
	size_t cut = out.rfind(' ', kTEXT_MAX - 3);
	if(cut == std::string::npos || cut < kTEXT_MAX / 2) cut = kTEXT_MAX - 3;
	out.resize(cut);
	return out + "...";
}
inline std::string Fit(const std::string &text) { return Fit(text.c_str()); }

} }
