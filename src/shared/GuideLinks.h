#pragma once
// Map Creator's guide buttons. The shell has no command that opens a web page
// (battlezone2.exe 2.0.185 strings: only shell.configmod.show*mod, for the
// selected installed mod), so a button sends the menu trip with
// vrv.play.trip = kTRIP_BASE + index and the trip (MapPreparation.cpp) opens
// the page and returns to Map Creator. tools/New-MainMenu.ps1 reads this
// table for the buttons: one list, one order.
#include <windows.h>
#include <shellapi.h>
#include <cstdint>
#include <string>

#pragma comment(lib, "shell32.lib")

namespace vrv { namespace guides {

struct Guide { const char *id; const char *title; };
// Steam Workshop pages: General BlackDragon's BZCC guides and his VSR mod.
static const Guide kGUIDES[] = {
	{ "1423355866", "ODF Documentation" },
	{ "1449689106", "ODF Render" },
	{ "1450167369", "Map Settings (TRN)" },
	{ "1451714014", "AI Plans (AIP)" },
	{ "1488402495", "Lua Scripting" },
	{ "1493766557", "Command Line" },
	{ "1497464096", "UI Config" },
	{ "2293451200", "Sprite Tables" },
	{ "2848536757", "Blender Modeling" },
	{ "3340833163", "Advanced Map Making" },
	{ "1325933293", "VSR mod page" },
};
static const int kCOUNT = static_cast<int>(sizeof(kGUIDES) / sizeof(kGUIDES[0]));
static const int kTRIP_BASE = 100;

inline const Guide *ForTrip(int trip)
{
	return trip >= kTRIP_BASE && trip < kTRIP_BASE + kCOUNT ? &kGUIDES[trip - kTRIP_BASE] : nullptr;
}
inline std::string Url(const Guide &guide)
{
	return std::string("https://steamcommunity.com/sharedfiles/filedetails/?id=") + guide.id;
}

// The game's own steam_api.dll, through its flat exports and the interface
// versions battlezone2.exe asks for (SteamClient017, SteamFriends015,
// SteamUtils009): the Steam overlay, like the stock "View Mod Page" button.
// ISteamClient's GetISteamFriends takes the user, the pipe and the version;
// GetISteamUtils only the pipe and the version (passing the user there made
// the version a bad pointer and ended the game, T-438). Plain pointers only,
// so a fault inside Steam ends at the __except, not in the game.
inline bool OverlayCall(HMODULE steam, const char *url)
{
	typedef void *(__cdecl *CreateInterface)(const char *);
	typedef int32_t (__cdecl *Handle)();
	typedef void *(__cdecl *FriendsOf)(void *, int32_t, int32_t, const char *);
	typedef void *(__cdecl *UtilsOf)(void *, int32_t, const char *);
	typedef bool (__cdecl *IsOverlayEnabled)(void *);
	typedef void (__cdecl *ToWebPage)(void *, const char *);
	const auto create = reinterpret_cast<CreateInterface>(GetProcAddress(steam, "SteamInternal_CreateInterface"));
	const auto user = reinterpret_cast<Handle>(GetProcAddress(steam, "SteamAPI_GetHSteamUser"));
	const auto pipe = reinterpret_cast<Handle>(GetProcAddress(steam, "SteamAPI_GetHSteamPipe"));
	const auto friendsOf = reinterpret_cast<FriendsOf>(GetProcAddress(steam, "SteamAPI_ISteamClient_GetISteamFriends"));
	const auto utilsOf = reinterpret_cast<UtilsOf>(GetProcAddress(steam, "SteamAPI_ISteamClient_GetISteamUtils"));
	const auto enabled = reinterpret_cast<IsOverlayEnabled>(GetProcAddress(steam, "SteamAPI_ISteamUtils_IsOverlayEnabled"));
	const auto open = reinterpret_cast<ToWebPage>(GetProcAddress(steam, "SteamAPI_ISteamFriends_ActivateGameOverlayToWebPage"));
	if(!create || !user || !pipe || !friendsOf || !utilsOf || !enabled || !open) return false;
	__try
	{
		void *client = create("SteamClient017");
		const int32_t u = user(), p = pipe();
		if(!client || !u || !p) return false;
		void *utils = utilsOf(client, p, "SteamUtils009");
		void *friends = friendsOf(client, u, p, "SteamFriends015");
		if(!utils || !friends || !enabled(utils)) return false;
		open(friends, url);
		return true;
	}
	__except(EXCEPTION_EXECUTE_HANDLER) { return false; }
}
inline bool OpenInOverlay(const std::string &url)
{
	const HMODULE steam = GetModuleHandleW(L"steam_api.dll");
	return steam && OverlayCall(steam, url.c_str());
}

// How the page was opened, for VRV.log; nullptr when nothing could open it.
inline const char *Open(const Guide &guide)
{
	const std::string url = Url(guide);
	if(OpenInOverlay(url)) return "in the Steam overlay";
	const std::string steam = "steam://openurl/" + url;
	if(reinterpret_cast<INT_PTR>(ShellExecuteA(nullptr, "open", steam.c_str(), nullptr, nullptr, SW_SHOWNORMAL)) > 32) return "in Steam's browser";
	if(reinterpret_cast<INT_PTR>(ShellExecuteA(nullptr, "open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL)) > 32) return "in the web browser";
	return nullptr;
}

} }
