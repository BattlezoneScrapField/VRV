#pragma once
// Portable map export in the game: the Map Editor's Portable tab and Map
// Creator's My maps Export button (SAIHANDOFF XVII Wave I). All work runs in
// the mission DLL (PortableMap.h); the player never runs a tool or a terminal.
#include <string>
#include <vector>

namespace vrv { namespace portable {

// The Map Editor's Portable tab (tools/New-EditorEnvironment.ps1 reads these).
static const int kPORTABLE_PAGE = 19;
static const char *const kPORTABLE_WINDOW = "VrvEditorPortable";
static const char *const kPRESS = "vrv.editor.portable.press";
static const char *const kSTATUS = "vrv.editor.portable.status";
static const char *const kDETAIL = "vrv.editor.portable.detail";
static const char *const kOUTPUT = "vrv.editor.portable.output";
static const char *const kDEP_PREFIX = "vrv.editor.portable.dep";
static const int kDEP_LINES = 6;

// Map Creator's My maps status lines (MyMaps.h ListFile, New-MainMenu.ps1).
static const char *const kMENU_STATUS = "vrv.maps.portable.status";
static const char *const kMENU_DEP1 = "vrv.maps.portable.dep1";
static const char *const kMENU_DEP2 = "vrv.maps.portable.dep2";

struct MenuExportResult
{
	bool ok = false;
	std::string status;    // STOCK COMPATIBLE, PORTABLE WITH INCLUDED ASSETS, ... or FAILED
	std::string summary;   // files/included/conflicts or the failure
	std::string output;    // profile-relative folder shown to the player
	std::vector<std::string> missing; // "Missing: x", "Needs mod: y"
};

// Export a saved map folder into <profile>\Portable Exports\<stem> (a free
// -2, -3 suffix when it exists). Never changes the source map folder.
MenuExportResult ExportForMenu(const std::wstring &bznPath);

// Dry analysis (no files written) of one saved map.
MenuExportResult AnalyzeForMenu(const std::wstring &bznPath);

// A string for a shell Cmd("var 'value'") line: printable ASCII, no quote,
// double quote or backslash, at most limit characters.
inline std::string ShellSafeValue(const std::string &text, size_t limit = 112)
{
	std::string out;
	for(const unsigned char c : text)
	{
		if(c < 32 || c > 126) out.push_back('?');
		else if(c == '\'' || c == '"' || c == '\\') out.push_back('?');
		else out.push_back(static_cast<char>(c));
		if(out.size() >= limit) { out.resize(limit); break; }
	}
	return out;
}

// Shell cfg for the My maps page: Cmd("vrv.maps.portable.status '...'") ...
inline std::string ShellCfgForMenu(const MenuExportResult &result)
{
	std::string text = "// VRV: My maps portable export result (PortableMapHost.cpp)\r\n";
	std::string status;
	if(result.ok) status = "Exported " + result.status + " -> " + result.output;
	else status = "Export failed: " + result.summary;
	text += "Cmd(\"" + std::string(kMENU_STATUS) + " '" + ShellSafeValue(status) + "'\");\r\n";
	std::string line1, line2;
	if(result.ok && result.missing.empty())
	{
		line1 = "All dependencies found; " + result.summary + ".";
	}
	else
	{
		for(size_t n = 0; n < result.missing.size(); ++n)
		{
			const std::string &item = result.missing[n];
			const size_t sep1 = line1.empty() ? 0 : 2, sep2 = line2.empty() ? 0 : 2;
			if(line1.size() + sep1 + item.size() <= 110) { if(sep1) line1 += "; "; line1 += item; }
			else if(line2.size() + sep2 + item.size() <= 110) { if(sep2) line2 += "; "; line2 += item; }
			else
			{
				if(line2.size() + 12 <= 110) line2 += " ...";
				break;
			}
		}
	}
	if(!result.ok) line2 = result.summary;
	text += "Cmd(\"" + std::string(kMENU_DEP1) + " '" + ShellSafeValue(line1) + "'\");\r\n";
	text += "Cmd(\"" + std::string(kMENU_DEP2) + " '" + ShellSafeValue(line2) + "'\");\r\n";
	return text;
}

// The Map Editor's Portable tab: called every UI tick with editorOpen.
void Update(bool editorOpen);

} }
