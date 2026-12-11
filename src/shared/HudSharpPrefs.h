#pragma once
// Client-side graphics toggle (Esc > Graphic and Main Menu > Options > Graphic):
// switches the VRV 0.4.9b pixel-sharp (POINT + integer snap) rendering for
// MapRadar, HUD/radar sprites and UI/menu font atlases between pixel-perfect
// (1, default) and native bilinear (0), while leaving cockpit reticles and
// cursor sharp.
// Stored in VRV-hudsharp.txt in the player's profile folder so save-file
// record shapes (VrvPreferences::COUNT / OptionCount) never change.
// Uses plain C stdio (+ atomic Win32 MoveFileExW when <windows.h> is already
// included) so it stays free of <d3d11.h>/<filesystem> pollution.
#include <cstdio>
#include <cstring>
#include <string>

namespace vrv { namespace hudsharp {

inline constexpr const char kVAR[] = "vrv.graphics.hudsharp";
inline constexpr const char kFILE_HEAD[] = "VRV-hudsharp 1";
inline constexpr const wchar_t kFILE_NAME[] = L"VRV-hudsharp.txt";

struct Settings {
	int enabled = 1; // 1 = On (Pixel-sharp, default), 0 = Off (Bilinear)
};

inline bool operator==(const Settings& a, const Settings& b) {
	return (a.enabled != 0) == (b.enabled != 0);
}
inline bool operator!=(const Settings& a, const Settings& b) { return !(a == b); }

inline std::string Text(const Settings& s) {
	return std::string(kFILE_HEAD) + "\n" +
		kVAR + " " + std::to_string(s.enabled ? 1 : 0) + "\n";
}

inline std::string MenuCommand(const Settings& s) {
	return std::string("Cmd(\"") + kVAR + " " + std::to_string(s.enabled ? 1 : 0) + "\");\n";
}

inline bool Parse(const std::string& text, Settings& out) {
	out = Settings{};
	size_t pos = 0;
	auto nextLine = [&](std::string& line) -> bool {
		if(pos >= text.size()) return false;
		const size_t end = text.find('\n', pos);
		line = end == std::string::npos ? text.substr(pos) : text.substr(pos, end - pos);
		pos = end == std::string::npos ? text.size() : end + 1;
		if(!line.empty() && line.back() == '\r') line.pop_back();
		return true;
	};
	std::string line;
	if(!nextLine(line) || line != kFILE_HEAD) return false;
	while(nextLine(line)) {
		char key[64] = "", extra = 0;
		int value = 0;
		if(sscanf_s(line.c_str(), "%63s %d %c", key, static_cast<unsigned>(sizeof(key)), &value, &extra, 1u) != 2)
			continue;
		if(value != 0 && value != 1) continue;
		if(std::strcmp(key, kVAR) == 0) out.enabled = value;
	}
	return true;
}

inline std::wstring FilePath(const std::wstring& profileFolder) {
	if(profileFolder.empty()) return {};
	std::wstring path = profileFolder;
	if(path.back() != L'\\' && path.back() != L'/') path.push_back(L'\\');
	path += kFILE_NAME;
	return path;
}

inline Settings LoadFromFolder(const std::wstring& profileFolder) {
	Settings s;
	const std::wstring path = FilePath(profileFolder);
	if(path.empty()) return s;
	FILE* file = nullptr;
	if(_wfopen_s(&file, path.c_str(), L"rb") != 0 || !file) return s;
	char buf[512];
	const size_t n = std::fread(buf, 1, sizeof(buf), file);
	std::fclose(file);
	Settings parsed;
	if(n > 0 && Parse(std::string(buf, n), parsed)) s = parsed;
	return s;
}

inline bool StoreToFolder(const std::wstring& profileFolder, const Settings& s) {
	const std::wstring path = FilePath(profileFolder);
	if(path.empty()) return false;
	const std::wstring tmp = path + L".tmp";
	FILE* file = nullptr;
	if(_wfopen_s(&file, tmp.c_str(), L"wb") != 0 || !file) return false;
	const std::string bytes = Text(s);
	bool ok = std::fwrite(bytes.data(), 1, bytes.size(), file) == bytes.size();
	if(std::fclose(file) != 0) ok = false;
#ifdef MOVEFILE_REPLACE_EXISTING
	if(ok) ok = MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#else
	if(ok) { _wremove(path.c_str()); ok = _wrename(tmp.c_str(), path.c_str()) == 0; }
#endif
	if(!ok) _wremove(tmp.c_str());
	return ok;
}

// Process-local callback registered by DllBase.cpp to push live toggles into
// EngineCrosshairSharp without pulling <d3d11.h> into UnitOrders.cpp or tests.
inline void (*&LiveSink())(bool) {
	static void (*sink)(bool) = nullptr;
	return sink;
}

inline void NotifyLive(bool enabled) {
	if(auto fn = LiveSink()) fn(enabled);
}

} }
