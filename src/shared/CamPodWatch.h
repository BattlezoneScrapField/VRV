#pragma once
// The camera pod's third ability (T-571, docs/CONTROLS.md), after flying it and
// deploying it into Satellite View. While you fly a camera pod, P puts your view in
// the next craft to watch, Shift+P in the one before; past the end of the list is
// your own view. It is only this machine's camera: your pod stays where it is, and
// nothing reaches the watched craft or the simulation.
//
// The game moves the view only after CameraReady: SetCameraPosition alone changes
// what GetCameraPosition reads and not what is drawn. CameraReady also hides the
// HUD, so a watched player's HUD is not shown. CameraFinish brings the view back
// (all three seen in the game, VRV_SCENARIO=campodlab).
//
// This file has no engine calls: CamPodWatchHost.h drives it.
#include <algorithm>
#include <vector>

namespace vrv { namespace campod {

// A watched player between a death and the respawn has no craft for a moment.
constexpr double kGONE_SECONDS = 6.0;
// In a network game a watched player is a team and only allies are on the list:
// a pod must not show where an enemy is looking.
inline bool Watchable(int team, int localTeam, bool hasCraft, bool isPod, bool allied) {
	return team != localTeam && hasCraft && !isPod && allied;
}
// The key to watch after `current` going `direction` (+1 or -1) through the sorted
// keys. 0 is your own view, which sits between the last key and the first. A
// current key no longer on the list steps from where it was.
inline int Step(const std::vector<int> &keys, int current, int direction) {
	if(keys.empty()) return 0;
	if(direction >= 0) {
		const auto next = std::upper_bound(keys.begin(), keys.end(), current);
		return next == keys.end() ? 0 : *next;
	}
	if(current == 0) return keys.back();
	const auto next = std::lower_bound(keys.begin(), keys.end(), current);
	return next == keys.begin() ? 0 : *(next - 1);
}
struct Point { float x, y, z; };
// Above the nose of the watched craft, looking where it looks. The game's own
// cockpit eye sits inside the hull and the hull of a craft you are not flying is
// drawn, so this eye is forward and over it. A pilot on foot has no hull to clear.
inline Point EyeOf(const Point &position, const Point &front, const Point &up, bool onFoot) {
	const float forward = onFoot ? 0.6f : 3.5f, above = onFoot ? 0.6f : 1.4f;
	return { position.x + front.x * forward + up.x * above,
		position.y + front.y * forward + up.y * above,
		position.z + front.z * forward + up.z * above };
}
// P on its own steps on, with Shift it steps back. Ctrl and Alt are other commands.
inline int KeyStep(bool wasDown, bool down, bool shift, bool ctrl, bool alt) {
	if(!down || wasDown || ctrl || alt) return 0;
	return shift ? -1 : 1;
}

} }
