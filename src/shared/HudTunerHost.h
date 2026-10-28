#pragma once
// The HUD layout panel in the game (HudTuner.h, T-468): Ctrl+. shows and
// hides it, its buttons change the game's gameprefs variables at once, and
// the player's values come back at each mission's start.
#include "HudTuner.h"

namespace vrv { namespace hudtune {

// A mission starts (UnitOrders' constructor and Init): at the next UI tick
// the player's stored values are set, and the panel's file runs again at the
// next Ctrl+.
void Begin();
// The UI timer's part (UnitOrders::RefreshEscape): the keys held with the
// game's window in front (Ctrl+. shows and hides the panel, the others work
// while it shows).
void Update(const Keys &keys);
// The player's values in the profile (VRV-hud.txt), for what is built before
// the mission's first UI tick sets them (the target view's bars, TargetHud.h).
Values Stored();

} }
