#pragma once
// T-1018 (SRC-891): Experimental (IA Only) Play settings toggles — Ragdoll and
// VRV Tactical Radar. Stored in VRV-experimental.txt in the player's profile
// folder (like VRV-boxes.txt and VRV-betty.txt) so save-file record shapes
// never change. Both default Off and are enforced IA-only (!IsNetworkOn()).
// Uses plain C stdio (and atomic Win32 MoveFileExW when <windows.h> is already
// included) so it stays free of <fstream>/<filesystem> and <windows.h> pollution.
#include <cstdio>
#include <cstring>
#include <string>

namespace vrv { namespace experimental {

inline constexpr const char kRAGDOLL_VAR[] = "vrv.exp.ragdoll";
inline constexpr const char kRADAR_VAR[] = "vrv.exp.radar";
inline constexpr const char kRADAR_PREF[] = "avionics.on";
inline constexpr const char kFILE_HEAD[] = "VRV-experimental 1";
inline constexpr const wchar_t kFILE_NAME[] = L"VRV-experimental.txt";

struct Settings {
	int ragdoll = 0; // 0 = Off, 1 = On (IA only)
	int radar = 0;   // 0 = Off, 1 = On (IA only)
};

inline bool operator==(const Settings& a, const Settings& b) {
	return a.ragdoll == b.ragdoll && a.radar == b.radar;
}
inline bool operator!=(const Settings& a, const Settings& b) { return !(a == b); }

inline std::string Text(const Settings& s) {
	return std::string(kFILE_HEAD) + "\n" +
		kRAGDOLL_VAR + " " + std::to_string(s.ragdoll ? 1 : 0) + "\n" +
		kRADAR_VAR + " " + std::to_string(s.radar ? 1 : 0) + "\n";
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
		if(std::strcmp(key, kRAGDOLL_VAR) == 0) out.ragdoll = value;
		else if(std::strcmp(key, kRADAR_VAR) == 0) out.radar = value;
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
	char buf[1024];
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

inline std::string MenuCommands(const Settings& s) {
	return std::string("Cmd(\"") + kRAGDOLL_VAR + " " + std::to_string(s.ragdoll ? 1 : 0) + "\");\n" +
		"Cmd(\"" + kRADAR_VAR + " " + std::to_string(s.radar ? 1 : 0) + "\");\n";
}

} }
