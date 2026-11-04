#pragma once
// Satellite minimap turned with the camera (T-645), public 2.0.185 hooks.
#include "SatelliteMinimap.h"

namespace vrv { namespace satmap {
void Install();
void Remove();
// The turn of the last drawn map (off when north-up), for diagnostics.
Turn LastTurn();
} }
