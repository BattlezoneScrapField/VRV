// Until T-680 the menu keys were cfg files, and VRV wrote the game's own pages
// with them into the profile's addon\VRV Menu. Such a page runs key files that
// are gone now, and a missing file ends the game, so the next start takes the
// keys out of what it finds there. The game listed the files before any DLL ran:
// a page stays where it is, with the same size.
#pragma once
#include <string>

namespace vrv { namespace oldmenukeys {

inline bool Holds(const std::string &text)
{
	return text.find("// vrv-keys") != text.npos || text.find("Exec(\"vrv_kb_") != text.npos;
}

// Without the lines that end in the tag and the runs of a key file; the size
// stays, with spaces after the end.
inline std::string Clean(const std::string &text)
{
	static const std::string tag = "// vrv-keys", exec = "Exec(\"vrv_kb_";
	std::string out;
	out.reserve(text.size());
	size_t i = 0;
	while(i < text.size())
	{
		size_t next = text.find('\n', i);
		next = next == text.npos ? text.size() : next + 1;
		size_t end = next;
		while(end > i && (text[end - 1] == '\r' || text[end - 1] == '\n' || text[end - 1] == ' ' || text[end - 1] == '\t')) --end;
		if(end - i < tag.size() || text.compare(end - tag.size(), tag.size(), tag) != 0) out.append(text, i, next - i);
		i = next;
	}
	for(size_t at = out.find(exec); at != out.npos; at = out.find(exec, at))
	{
		const size_t close = out.find("\");", at + exec.size());
		if(close == out.npos) break;
		size_t after = close + 3;
		if(after < out.size() && out[after] == ' ') ++after;
		out.erase(at, after - at);
	}
	out.resize(text.size(), ' ');
	return out;
}

} }
