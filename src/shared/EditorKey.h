#pragma once
// Ctrl+K: the map editor at one press in a local game (T-464). The game's
// Ctrl+E (mission.edit) opens the editor only while the bzeditor cheat is
// on, and game.cheat bzeditor is a switch whose state cannot be read (Ctrl+,
// or a map from Map Creator may have switched it already). So Ctrl+K sends
// mission.edit; if the editor is still shut kWAIT_TICKS UI ticks later the
// cheat was off: it switches the cheat and sends mission.edit again, and if
// the editor stays shut after that too, switches the cheat back. Pressed in
// the editor, it closes it as Ctrl+E does. Plain K stays the game's weapon
// link (bzinput_common.cfg), Ctrl+K is bound to nothing in the game or the
// editor. Pure logic: the caller reads the keys and the editor's window.

namespace vrv { namespace editorkey {

static const int kVK_K = 0x4B;
static const int kWAIT_TICKS = 15; // UI ticks, about half a second
static const char *const kEDIT = "mission.edit";
static const char *const kCHEAT = "game.cheat bzeditor";

enum Stage { kIDLE, kOPENING, kCHEATED, kCLOSING };
struct State
{
	bool down;
	Stage stage;
	int ticks;
};
static inline void Reset(State &state) { state.down = false; state.stage = kIDLE; state.ticks = 0; }

// What a look did, for the log and the player's message.
enum Outcome { kNOTHING, kSENT, kOPENED, kOPENED_CHEAT, kCLOSED, kFAILED };

// One UI tick: pressed is Ctrl+K held now (the game in front), editorOpen the
// editor's top bar shown; send(line) runs a console command. A press while
// the last one is still settling is taken as nothing.
template<class Send> static Outcome Step(State &state, bool pressed, bool editorOpen, Send send)
{
	const bool press = pressed && !state.down;
	state.down = pressed;
	switch(state.stage)
	{
	case kIDLE:
		if(!press) return kNOTHING;
		send(kEDIT);
		state.stage = editorOpen ? kCLOSING : kOPENING;
		state.ticks = 0;
		return kSENT;
	case kOPENING:
		++state.ticks;
		if(editorOpen) { state.stage = kIDLE; return kOPENED; }
		if(state.ticks < kWAIT_TICKS) return kNOTHING;
		send(kCHEAT);
		send(kEDIT);
		state.stage = kCHEATED;
		state.ticks = 0;
		return kSENT;
	case kCHEATED:
		++state.ticks;
		if(editorOpen) { state.stage = kIDLE; return kOPENED_CHEAT; }
		if(state.ticks < kWAIT_TICKS) return kNOTHING;
		send(kCHEAT);
		state.stage = kIDLE;
		return kFAILED;
	case kCLOSING:
		++state.ticks;
		if(!editorOpen) { state.stage = kIDLE; return kCLOSED; }
		if(state.ticks < kWAIT_TICKS) return kNOTHING;
		state.stage = kIDLE;
		return kFAILED;
	}
	return kNOTHING;
}

} }
