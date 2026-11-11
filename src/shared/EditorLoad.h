#pragma once
// A map loaded from inside the editor: the engine starts the new mission with
// every test cheat off, so the editor would shut until the player pressed
// Ctrl+, again (T-721). While the editor is open VRV leaves a marker with this
// process's id; the next mission in the same process reads it once and puts
// the cheats back. A marker from a closed editor is removed, and one from an
// earlier game process (its id differs) is ignored, so a player who never had
// cheats on, or who has restarted the game, cannot get the editor this way.
// The marker is not a cheat switch: it only carries a session the player
// already had open. Plain Win32 file calls: the preferences fixture compiles
// a slice of UnitOrders.cpp and does not link the iostream locale.

#include <windows.h>
#include <cstdint>
#include <string>
#include "ProfilePath.h"

namespace vrv { namespace editorload {

// In the profile folder itself: a VRV folder inside a profile of another name
// moved all of VRV's files away from what the game mounts (T-815).
inline std::wstring MarkerPath()
{
	const std::wstring profile = vrv::profile::Folder();
	if(profile.empty()) return std::wstring();
	return profile + L"editor-load.marker";
}

// Called every UI tick with the editor's top bar state. Writes the marker on
// opening and removes it on closing, so only a load that happened while the
// editor was open leaves one behind.
inline void Note(bool editorOpen)
{
	static int last = -1;
	const int now = editorOpen ? 1 : 0;
	if(now == last) return;
	last = now;
	const std::wstring path = MarkerPath();
	if(path.empty()) return;
	if(editorOpen)
	{
		const DWORD pid = GetCurrentProcessId();
		const HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
		if(file == INVALID_HANDLE_VALUE) return;
		DWORD written = 0;
		WriteFile(file, &pid, sizeof(pid), &written, nullptr);
		CloseHandle(file);
	}
	else DeleteFileW(path.c_str());
}

// True once for a load that started with the editor open in this process; the
// marker is consumed either way.
inline bool Seen()
{
	const std::wstring path = MarkerPath();
	if(path.empty()) return false;
	DWORD pid = 0, read = 0;
	const HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
	const bool current = file != INVALID_HANDLE_VALUE &&
		ReadFile(file, &pid, sizeof(pid), &read, nullptr) && read == sizeof(pid) &&
		pid == GetCurrentProcessId();
	if(file != INVALID_HANDLE_VALUE) CloseHandle(file);
	DeleteFileW(path.c_str());
	return current;
}

} }
