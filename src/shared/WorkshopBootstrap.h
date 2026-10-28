#ifndef VRV_WORKSHOP_BOOTSTRAP_H
#define VRV_WORKSHOP_BOOTSTRAP_H
// In-process projection is opt-in through the native bundle's manifest.
// False means the clean base stream remains active. Never launches a process.
bool PrepareWorkshopRuntimeData();
// Runs once on the next gameplay update after successful preparation.
void EnsureWorkshopRuntimeUi();
// True once after a map opened from Map Creator started: its test cheats go on.
bool TakeMapCreatorCheats();
// A Map Creator map played as a sandbox: the same cheats in its first turn.
void NoteMapCreatorSandbox();
// Presentation/input binding only: native packets carry the resulting Jump.
bool BindNativeJetKeys(int first,int second);
// End of mission: unmount before releasing files indexed by the engine VFS.
void ReleaseWorkshopRuntimeData();
// The HUD's scale the game runs at: a HUD unit is this many pixels.
float RuntimeHudScale();
// The target bars' window now (TargetHud.h): VrvTargetHud, the mission's, or
// the one built after the HUD layout panel moved the target view, the
// Generation'th (0 for the mission's).
const char* TargetHudRoot(int* Generation=nullptr);
// Every UI tick while the HUD layout panel is in use: once the target view
// has kept still a moment where the bars are not, the bars follow it.
void FollowTargetView();
#endif
