#pragma once
// T-838: sound points (SoundPoints.h): the editor's Sounds tab and the player
// that sounds them in play and, while the tab's Hear is on, in the editor.
// Local sound only: nothing here is game state.

namespace vrv { namespace soundpoints {

// Mission start: the last mission's points and sounds are gone.
void Begin();
// Every UI tick (UnitOrders::RefreshEscape), in play and in the editor.
void Update(bool editing, bool menuOpen);
// Mission end: every sound this started stops.
void Release();

#ifdef VRV_TEST_HOOKS
// Test builds only (VrvTestHooks.h sndpoints): the points and their sounds
// now; with step, the Sounds list's search also runs outside the editor.
struct Counts { int points = 0, sounding = 0, unreadable = 0, names = 0; bool searched = false, paused = false; };
Counts Report(bool step);
#endif

} }
