#pragma once
// The settings pages of Ctrl+. in the game (GamePrefs.h): the panel's file,
// the game's variables and commands, the profile's VRV-prefs.txt, the HUD's
// colours for the next mission (Runtime\Colours) and the start-up settings
// (addon\LocalPrefs.ini). The HUD layout panel (HudTunerHost.cpp) runs them:
// Ctrl+. shows the page last shown, a tab another page.
#include "HudTuner.h"
#include "Hitmarker.h"

namespace vrv { namespace gameprefs {

// A mission's start: the player's settings again at the first UI tick.
void Begin();
// The first UI tick: what the player changed in the main menu's copy of the
// pages taken into the profile (GamePrefs.h MenuCfg), team colours and the
// view as the player has them, the HUD's colours' file made again from the
// game's colours now, and the main menu's copy written again.
void Restore();
// A settings page shown: false without the panel's file (the mission's
// runtime files), the page then not shown.
bool Show(int page);
bool ShowScaled(int page, bool menuScaled);
bool ShowHotkeys();
void Hide();
bool Shown();
// While the panel shows, each UI tick: a click of the panel's cursor, its
// keys and its press variable. Each gives what the HUD layout panel does
// next: a page to show (0 the layout's), kHIDE to close, else kSTAY.
static const int kSTAY = -1, kHIDE = -2;
int Click(int px, int py, int width, int height);
void Drag(bool held, int px, int py, int width, int height);
int Keyboard(const hudtune::Keys &keys);
int Tick();
// A line on the settings' status line (once the panel is made).
void Status(const char *text);
// The game's colour files changed on disk (VRV Extras for the next start):
// the HUD's colours' file made again from them.
void Refresh();
// Every UI tick: the map radar's heading stick follows the radar's width (T-837).
void FollowMapStick();
// Every UI tick: fog of war on the map radar (T-1096, EngineMapFog.h).
void FollowMapFog();
// Current live value of a VRV setting key (falls back to kLINES default).
float LiveValue(const char *key);
bool RadarColoursOwned();
void UseRadarStyle(int style);
void ForgetRadarColours();
void SaveHitmarkers(const hitmarker::Settings&settings);
// Temporary cockpit radar grid density override for VRV Tactical Radar RLD modes
// (0 = restore player's own radar.grid.density; 25/50/100 = override density).
void SetAvionicsGridOverride(int density);

} }
