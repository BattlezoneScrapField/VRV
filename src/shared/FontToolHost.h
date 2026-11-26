#pragma once
// The Font Tool's page in the game (T-629, FontTool.h): Ctrl+. -> HUD colours
// -> Fonts >>. The player picks a font family and face for each interface role
// (Large, Medium, Small, Tiny, System), edits it (size, spacing, offsets,
// outline, brightness, contrast, sharpness, shadow) and sees it drawn at the
// HUD scale. The family row sets every role unless the player asks for one.
// Each change goes in by itself a moment later (T-694): the nine native fonts
// of each role into Runtime\Colours\Fonts for later missions, and the engine's
// fonts read them again in the running one.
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
// Per-race font profile helpers (T-998, Races page): snapshot VRV-fonts.txt
// into VRV-race-<r>-fonts.txt, summarize, apply, and render a live 202x40 DDS
// font preview for the Races page.
std::string RaceFontSummary(int race, bool on);
bool CopyCurrentFontsToRace(int race);
void ApplyRaceFonts(int race, bool on);
bool RenderRaceFontPreview(int race, bool on, const char *raceName,
	uint8_t fgR, uint8_t fgG, uint8_t fgB, uint8_t bgR, uint8_t bgG, uint8_t bgB,
	std::string &outDdsBytes);
} }
