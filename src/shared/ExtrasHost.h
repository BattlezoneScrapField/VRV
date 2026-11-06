#pragma once
// The extras in the game (Extras.h, T-497).
#include "Extras.h"

namespace vrv { namespace extras {

// A mission starts (UnitOrders::Init): the player's choices are read again at
// the next UI tick.
void Begin();
// The UI timer's part (UnitOrders::RefreshEscape): the page's choices into the
// profile, and their copies into addon\VRV Extras for the next start.
void Update();
// A switch's choice as the profile has it (VRV-extras.txt), for what a
// mission start projects (Bz2ClassicHost.cpp); 0 the game's own.
int Chosen(const char *name);
#ifdef VRV_TEST_HOOKS
// Test builds: the extras scenario's step (ExtrasHost.cpp).
void TestTick();
#endif

} }
