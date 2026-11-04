#pragma once
// The Font Tool's page in the game (T-629, FontTool.h): Ctrl+. -> HUD colours
// -> Fonts >>. The player picks a font family and face for each interface role
// (Large, Medium, Small, Tiny, System), edits it (size, spacing, offsets,
// outline, brightness, contrast, sharpness, shadow) and sees it drawn at the
// HUD scale before Apply. Apply writes the role's nine native fonts into
// Runtime\Colours\Fonts; the next mission (Restart too) makes them.
#include <string>
#include "HudTuner.h"

namespace vrv { namespace fonttool {
// A mission's start (world 0): the draft, what is applied and the Tiny
// metrics VRV's own text is fitted with (NativeUiText.h).
void Begin();
void Release();
// Each gameplay update: the panel's press variable.
void Update();
void Open();
bool Shown();
void Hide();
void Keyboard(const hudtune::Keys &keys);
void Click(int x, int y, int width, int height);
// The panel's file (projected with the mission's runtime files).
std::string PanelConfig();
// The font the Font Tool's own text uses: its readable copy of the stock
// Tiny face when the engine registered it this mission, else TINY.
const char *OwnFont();
} }
