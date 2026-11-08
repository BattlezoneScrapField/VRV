#pragma once
// Ctrl+K: the map editor at one press in a local game (T-464). The editor is
// the game's own: mission.edit opens it only while the game's bzeditor cheat
// is on. VRV never switches a cheat on its own (T-721 correction): a player
// without cheats cannot get the editor, in an honest game or otherwise.
// Ctrl+K is bound to nothing in the game or the editor, so it sends
// mission.edit and opens or closes the editor exactly when Ctrl+E would.
// Plain K stays the game's weapon link (bzinput_common.cfg). Ctrl+E itself is
// left to the game: it needs the bzeditor cheat as it always did, and VRV
// sends nothing on that key, so the editor cannot open twice or by itself.
// Pure logic: the caller reads the key and sends the command.

namespace vrv { namespace editorkey {

static const int kVK_K = 0x4B;
static const char *const kEDIT = "mission.edit";

struct State
{
	bool down;
};
static inline void Reset(State &state) { state.down = false; }

// What a look did, for the log.
enum Outcome { kNOTHING, kSENT };

// One UI tick: pressed is Ctrl+K held now (the game in front); send(line) runs
// a console command. mission.edit is the game's own editor switch: with the
// bzeditor cheat off it does nothing, which is the point.
template<class Send> static Outcome Step(State &state, bool pressed, Send send)
{
	const bool press = pressed && !state.down;
	state.down = pressed;
	if(!press) return kNOTHING;
	send(kEDIT);
	return kSENT;
}

} }
