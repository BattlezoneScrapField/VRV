#pragma once
// The crosshair packs in the game (Crosshair.h, T-499).
#include <cstdint>
#include "Crosshair.h"
#include "CrosshairColour.h"

namespace vrv { namespace crosshair {

// A mission starts (UnitOrders::Init): the player's pack is read again at the
// next UI tick.
void Begin();
// The UI timer's part (UnitOrders::RefreshEscape): the page's pack into the
// profile, and its reticles into addon\VRV Crosshair for the next start.
void Update();
// Unmount preview resources before the mission's runtime stream is released.
void ReleasePreview();
// HUD theme colour (GamePrefsHost.cpp): updates the default cursor when its
// colour mode follows the player's selected HUD theme (T-996).
void SetThemeCursorRgb(uint8_t r, uint8_t g, uint8_t b);
// Active pixel size and matching size-scoped DDS asset of VRV's default arrow
// cursor (T-996/T-997), or false when Basic Cursor is enabled in VRV Extras.
int ActiveCursorPixels();
bool ActiveCursorAsset(int &outPixels, std::string &outDdsName, std::string &outDdsBytes);
// Killfeed uses the selected pack and settled reticle tint immediately.
// Its own icon size is independent of the cockpit crosshair size.
struct Picture;
struct Snapshot
{
	int pack = 0, size = 4, cursorSize = 4, cursorSource = 0;
	Tint reticleTint, cursorTint;
};
Snapshot CurrentSnapshot();
bool RenderRaceReticlePreview(int pack, int size, const Tint &tint, const uint8_t themeRgb[3], Picture &out64);
bool RenderRaceCursorPreview(int cursorSize, const Tint &tint, int cursorSource, const uint8_t themeRgb[3], Picture &out64);
std::string ReticleStyle();
bool ReticleSheet(const std::string& name,Picture& out);
bool ReticleSheetSourceSignature(const std::string& name,std::string& outSignature);
#ifdef VRV_TEST_HOOKS
// Test builds: the crosshair scenario's step (CrosshairHost.cpp).
void TestTick();
#endif

} }
