#pragma once
#include "Avionics.h"
#include <functional>
// VRV Tactical Avionics host: world 0, local presentation only, plus the
// explicit CMS press (the one engine-target write) and the local failure test.
// Begin at mission start, Update every UI tick, Release at mission end.
namespace vrv { namespace avionics {
void Begin();
using ShieldReader = std::function<float(int)>;
void Update(const ShieldReader& shieldOf);
void Release();
// In-game test controls (VrvTestHooks scenarios only): an explicit CMS press
// and a local failure injection. Both take the same paths the player's
// controls take; neither touches the world beyond the CMS target write.
void TestCountermeasure();
void TestInjectFailure(int subsystem);
} }
