#pragma once
// The game's side of CamPodWatch.h, in every mission DLL through DllBase.cpp. Local
// only: it reads positions and moves this machine's camera, in world 0, never the
// simulation, so network peers stay in step whatever each of them watches.
#include "CamPodWatch.h"
#include "VrvLog.h"
#include "IFaceText.h"
#include <ScriptUtils.h>
#include <windows.h>
#include <string>

namespace vrv { namespace campod {

struct Watcher {
	int key = 0;            // what is watched: a team in a network game, else a handle; 0 = own view
	bool camera = false;    // between CameraReady and CameraFinish
	double goneSince = -1.0;
	bool wasDown = false;
	bool window = false;    // vrv_campod.cfg is loaded in this mission
};
inline Watcher &Current() { static Watcher watcher; return watcher; }

inline bool IsPod(Handle h) {
	char cls[64] = {};
	// VSR's pods are CommVehicleH craft: their class is CLASS_COMMVEHICLEH.
	return h && GetObjInfo(h, Get_GOClass, cls) && (!_stricmp(cls, "CLASS_COMMVEHICLE") || !_stricmp(cls, "CLASS_COMMVEHICLEH"));
}
inline std::string NameOf(Handle h) {
	const char *player = IsNetworkOn() ? GetPlayerName(h) : nullptr;
	if(player && player[0]) return std::string(player, strnlen(player, 64));
	char odf[64] = {};
	GetObjInfo(h, Get_CFG, odf);
	return odf;
}
inline std::vector<int> Keys(Handle me) {
	std::vector<int> keys;
	const int local = GetLocalPlayerTeamNumber();
	if(IsNetworkOn()) {
		for(int team = 1; team < MAX_TEAMS; ++team) {
			const Handle h = GetPlayerHandle(team);
			if(Watchable(team, local, h != 0, IsPod(h), IsTeamAllied(static_cast<TeamNum>(local), static_cast<TeamNum>(team)))) keys.push_back(team);
		}
	} else {
		// No other players in a local game: the craft on the map.
		size_t count = 0;
		GetAllGameObjectHandles(count, nullptr);
		std::vector<Handle> all(count);
		if(count && GetAllGameObjectHandles(count, all.data()))
			for(const Handle h : all)
				if(h != me && IsAround(h) && IsCraftButNotPerson(h) && !IsPod(h)) keys.push_back(static_cast<int>(h));
	}
	std::sort(keys.begin(), keys.end());
	return keys;
}
inline Handle Resolve(int key) {
	if(!key) return 0;
	if(IsNetworkOn()) return GetPlayerHandle(key);
	const Handle h = static_cast<Handle>(key);
	return IsAround(h) ? h : 0;
}
static const char *const kNAME_CFG = "vrv_campod.cfg", *const kNAME_WINDOW = "VrvCamPodName";
// The game hides the HUD while the camera is up: this line says whose view it is. An
// objective would do, but those pile up: the SDK cannot take one line back out.
inline void ShowName(Watcher &w, const std::string &name) {
	if(!w.window && DoesFileExist(kNAME_CFG)) { IFace_ExecScaled(kNAME_CFG, false); w.window = true; }
	if(!w.window) return;
	IFace_SetString("vrv.campod.name", iface::Fit(("Watching " + name + "  (P next, Shift+P back)").c_str()).c_str());
	IFace_Activate(kNAME_WINDOW);
}
inline void Own(Watcher &w) {
	if(w.camera) { CameraFinish(); VrvLog("CamPod: own view"); }
	if(w.window) IFace_Deactivate(kNAME_WINDOW);
	w.camera = false;
	w.key = 0;
	w.goneSince = -1.0;
}
inline void Watch(Watcher &w, int key) {
	if(!key) { Own(w); return; }
	if(!w.camera) { CameraReady(); w.camera = true; }
	w.key = key;
	w.goneSince = -1.0;
	const Handle h = Resolve(key);
	const std::string name = h ? NameOf(h) : std::string("?");
	VrvLog("CamPod: watching %s", name.c_str());
	ShowName(w, name);
}
// Space is the game's "skip this cutscene". With a camera up, SetCameraPosition and
// CameraCancelled both read it, and any answer but 0 raises a flag that runs the game
// flat out with nothing drawn until CameraFinish (2.0.185 RVA 0xd627c, 0xda78c; seen in
// the game, 21 s of game time in 0.5 s). In 2.0.185 CameraCancelled only ever answers
// false, so it is not called, and SetCameraPosition is not called with Space down. The
// test is != 0 because the low bit means "pressed since the last look": a quick tap
// between two turns has only that bit, and looking here uses it up.
inline bool SpaceSeen() { return GetAsyncKeyState(VK_SPACE) != 0; }
// Does the keyboard belong to this ability now?
inline bool KeysFree() {
	DWORD owner = 0;
	GetWindowThreadProcessId(GetForegroundWindow(), &owner);
	return owner == GetCurrentProcessId() && IFace_GetInteger("options.entered") == 0 &&
		!IFace_IsActive("EditMenu") && !IFace_IsActive("StatsPanel.GameChatEdit") &&
		!IFace_IsActive("GameChatEdit") && !IFace_IsActive("ChatEdit");
}
inline void Reset() {
	Watcher &w = Current();
	if(w.camera) CameraFinish();
	if(w.window) IFace_Deactivate(kNAME_WINDOW);
	w = Watcher();
}
// Every turn, from DllBase's Execute.
inline void Tick() {
	if(GetCurWorld() != 0) return;
	Watcher &w = Current();
	const bool key = (GetAsyncKeyState('P') & 0x8000) != 0;
	if(!w.camera && !key && !w.wasDown) return;
	const Handle me = GetPlayerHandle();
	const bool pod = IsPod(me) && !IsDeployed(me);
	const int step = (pod && KeysFree()) ? KeyStep(w.wasDown, key, (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0,
		(GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0, (GetAsyncKeyState(VK_MENU) & 0x8000) != 0) : 0;
	w.wasDown = key;
	if(!pod) { Own(w); return; }
	if(step) Watch(w, Step(Keys(me), w.key, step));
	if(!w.camera) return;
	const Handle target = Resolve(w.key);
	if(target) {
		w.goneSince = -1.0;
		if(SpaceSeen()) return;  // the view waits for a turn
		Matrix pose;
		GetPosition(target, pose);
		const Point eye = EyeOf({ pose.posit.x, pose.posit.y, pose.posit.z }, { pose.front.x, pose.front.y, pose.front.z }, { pose.up.x, pose.up.y, pose.up.z }, IsPerson(target));
		SetCameraPosition(Vector(eye.x, eye.y, eye.z), pose.front);
		// Pressed in that instant: the flag is up. Take it down before this turn ends.
		if(SpaceSeen()) { CameraFinish(); CameraReady(); }
		return;
	}
	// A player comes back with a new craft. A craft in a local game does not.
	const double now = GetTime();
	if(IsNetworkOn() && w.goneSince < 0.0) w.goneSince = now;
	if(!IsNetworkOn() || now - w.goneSince >= kGONE_SECONDS) Watch(w, Step(Keys(me), w.key, 1));
}

} }
