#pragma once
// The objective box and the scoreboard switched off in the game (HudBoxes.h,
// T-501).
#include "HudBoxes.h"

namespace vrv { namespace hudboxes {

// A mission starts (UnitOrders::Init): the player's switches are read again
// at the next UI tick.
void Begin();
// The UI timer's part (UnitOrders::RefreshEscape): the switches' variables
// into the profile, and VRV's copies of the game's files for the next start.
void Update();
#ifdef VRV_TEST_HOOKS
// Test builds: the boxes scenario's step (HudBoxesHost.cpp).
void TestTick();
#endif

} }
