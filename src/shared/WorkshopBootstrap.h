#ifndef VRV_WORKSHOP_BOOTSTRAP_H
#define VRV_WORKSHOP_BOOTSTRAP_H
#include <map>
#include <string>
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
// The game window's client area in pixels (the screen's without one).
void RuntimeClientSize(int& Width,int& Height);
// Native target camera and bars, reserved even while no target is selected.
bool RuntimeTargetViewRect(int& Left,int& Top,int& Right,int& Bottom);
// The target bars' window now (TargetHud.h): VrvTargetHud, the mission's, or
// the one built after the HUD layout panel moved the target view, the
// Generation'th (0 for the mission's).
const char* TargetHudRoot(int* Generation=nullptr);
// Every UI tick while the HUD layout panel is in use: once the target view
// has kept still a moment where the bars are not, the bars follow it.
void FollowTargetView();
// A cfg of up to 1 KB run now through the mission's mount file (the engine
// sees only files its streams indexed); false without a runtime session.
bool ExecRuntimeCfg(const std::string& Text);
// The hitmarker's files again (Hitmarker.h, HitmarkerHost.cpp): a stream of
// their own over the mission's, executed now; false without a session.
bool MountHitmarkerFiles(const std::map<std::string,std::string>& Files,const std::string& Cfg,int Generation);
// Derived PCM variants retain their indexed files until mission release.
bool MountHitmarkerSound(const std::string& Bytes,std::string& Name);
// Restore the Killfeed index before loading one of its cached layouts.
bool UseKillfeedFiles(const std::string& cfg);
bool MountKillfeedFiles(const std::map<std::string,std::string>& Files,const std::string& Cfg,int Generation);
bool MountDamageDirectionFiles(const std::map<std::string,std::string>& Files,const std::string& Cfg,int Generation);
// The Font Tool's preview (FontToolHost.cpp): a stream of its own over the mission's.
bool MountFontToolFiles(const std::map<std::string,std::string>& Files,const std::string& Cfg,int Generation);
#endif
