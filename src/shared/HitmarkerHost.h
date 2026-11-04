#pragma once
// The hitmarker in the game (Hitmarker.h, T-551): the hits the local player
// deals, measured on the victim's hull the turn after the engine applied
// them, and the X around the reticle their classes show.
#include "Hitmarker.h"
#include "HudTuner.h"

namespace vrv { namespace hitmarker {

// A mission starts (UnitOrders::Init): the player's settings, read from
// VRV-prefs.txt, and the marks' window hidden until a hit.
void Begin();
// The UI timer (UnitOrders::RefreshEscape): a mark outlives its turn, the
// menu hides it, and a change of the settings makes the files again.
void Update();
// A turn (Strategy02::Execute): the hits noted since the last one measured
// on their victims' hulls now.
void Turn();
// The settings page (GamePrefsHost): the player's values now.
void SetSettings(const Settings &SettingsIn);
const Settings &Current();
// The settings as the profile has them, before any mission has applied
// them: the mission's first files are made with them (WorkshopBootstrap).
Settings SettingsFromProfile();
// The settings a table of the profile's values gives (GamePrefs.h Values).
Settings SettingsFromValues(const std::map<std::string, float> &Values);
// The crosshair size this mission draws (CrosshairSize.h: 25 to 300 %).
int ReticlePercent();
// PreDamage (the engine is about to apply Owner's damage to Victim) and
// ObjectKilled (the engine's killer), world 0 only.
void ObserveDamage(int Owner, int Victim, long HpBefore, long MaxHp, float Value,int Source=0);
// Called after ShieldDamage has synchronously removed these shield points.
void ObserveShieldDamage(int Owner,int Victim,float Absorbed,int Source=0);
void ObserveOrdnance(int Owner,int Victim,const char*Ordnance);
void ObserveKill(int Victim, int Killer);
// Add/delete invalidate a handle's previous lifetime; load drops cosmetics.
void ForgetObject(int Victim);
void ResetEvidence();
// The settings page's Preview buttons: a mark of that class, no damage.
void Preview(Kind Which);
// The mission's end: the marks' files and their stream go.
void Release();
std::string EditorPanelConfig();
void EditorOpen();
bool EditorShown();
void EditorHide();
void EditorUpdate();
void EditorKeyboard(const hudtune::Keys&keys);
void EditorClick(int x,int y,int width,int height);

} }
