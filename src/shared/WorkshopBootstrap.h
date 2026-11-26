#ifndef VRV_WORKSHOP_BOOTSTRAP_H
#define VRV_WORKSHOP_BOOTSTRAP_H
#include <map>
#include <string>
// In-process projection is opt-in through the native bundle's manifest.
// False means the clean base stream remains active. Never launches a process.
bool PrepareWorkshopRuntimeData();
// Every gameplay update: keeps the 3D mixer's gain (T-854, once a second);
// the rest runs once on the next update after successful preparation.
void EnsureWorkshopRuntimeUi();
// True once after a map opened from Map Creator for editing started: its test
// cheats go on. A sandbox map played from the menu does not take them (T-787).
bool TakeMapCreatorCheats();
// True for the whole mission when it is an editing session's: opened from Map
// Creator for editing, or loaded while the editor was open (T-837). Instant
// plays it as a sandbox: no strategy, no recycler built into the map.
bool MapEditing();
// True while this mission is an editing session, from the start: MapEditing()
// or the menu's request still in vrv.maps.edit, for a mission callback that
// runs before the bootstrap consumed it (T-1009).
bool EditingSession();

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
// VRV Tactical Avionics (AvionicsHost.cpp): its cfg and tone, a stream of their own.
bool MountAvionicsFiles(const std::map<std::string,std::string>& Files,const std::string& Cfg,int Generation);
bool UseAvionicsFiles(const std::string& File);
// The Font Tool's preview (FontToolHost.cpp): a stream of its own over the mission's.
bool MountFontToolFiles(const std::map<std::string,std::string>& Files,const std::string& Cfg,int Generation);
#endif
