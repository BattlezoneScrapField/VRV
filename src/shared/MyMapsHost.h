#pragma once
// Map Creator's My maps (MyMaps.h) where the menu and the menu trip read it:
// the profile's addon\VRV Menu copy for the next start, the profile's table
// of rows, and the text for this process's mounted copies (the caller puts
// it into the trip's overlay or rewrites the mounted copies).
#include "MyMaps.h"
#include "PlayNowMenu.h"

namespace vrv { namespace mymaps {

inline std::filesystem::path TablePath()
{
	const std::wstring folder = vrv::profile::Folder();
	return folder.empty() ? std::filesystem::path() : std::filesystem::path(folder) / kTABLE;
}

// The list as the addon folder is now. Throws when the profile is unknown.
inline std::string Publish(int *count = nullptr)
{
	const std::wstring folder = vrv::profile::Folder();
	if(folder.empty()) throw std::runtime_error("profile path unavailable");
	const auto rows = Rows((std::filesystem::path(folder) / L"addon").wstring());
	const std::string list = ListFile(rows);
	vrv::playnow::ReplaceFile(TablePath(), Table(rows));
	vrv::playnow::ReplaceFile(vrv::playnow::MenuFolder() / kLIST, list);
	if(count) *count = static_cast<int>(rows.size());
	return list;
}

inline std::string ReadTable()
{
	std::ifstream in(TablePath(), std::ios::binary);
	return in ? std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()) : std::string();
}

} }
