#pragma once
// The crosshair packs in the game (Crosshair.h, T-499).
#include "Crosshair.h"

namespace vrv { namespace crosshair {

// A mission starts (UnitOrders::Init): the player's pack is read again at the
// next UI tick.
void Begin();
// The UI timer's part (UnitOrders::RefreshEscape): the page's pack into the
// profile, and its reticles into addon\VRV Crosshair for the next start.
void Update();
// Unmount preview resources before the mission's runtime stream is released.
void ReleasePreview();
#ifdef VRV_TEST_HOOKS
// Test builds: the crosshair scenario's step (CrosshairHost.cpp).
void TestTick();
#endif

} }
