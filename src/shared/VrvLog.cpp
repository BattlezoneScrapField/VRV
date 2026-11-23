#include "VrvLog.h"

#include <ScriptUtils.h>
#include "ProfilePath.h"
#include "LogHistory.h"
#include <mutex>

#include <share.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

static bool s_Started = false;
static std::mutex s_LogMutex;
// SRC-842: VRV.log is bounded. A verbose session (opt-in trace markers) used
// to grow it to 10 MB; past four megabytes the file is archived and started
// fresh, and LogHistory keeps only the latest nine archives. The size is read
// once every 128 writes, so the check costs nothing in the hot path.
static constexpr unsigned long long s_MaxBytes = 4ull << 20;
static unsigned s_Writes = 0;

static bool Full(const wchar_t* path)
{
	WIN32_FILE_ATTRIBUTE_DATA info;
	if(!GetFileAttributesExW(path, GetFileExInfoStandard, &info))
		return false;
	const unsigned long long size = (static_cast<unsigned long long>(info.nFileSizeHigh) << 32) | info.nFileSizeLow;
	return size >= s_MaxBytes;
}

void VrvLog(const char *format, ...)
{
	const std::lock_guard<std::mutex> lock(s_LogMutex);
	const std::wstring root = vrv::profile::Folder();
	if(root.empty() || (root.size() > 1024))
		return;

	wchar_t path[1100];
	swprintf_s(path, L"%sVRV.log", root.c_str());

	const bool first = !s_Started;
	bool roll = false;
	if(!first && ++s_Writes >= 128)
	{
		s_Writes = 0;
		roll = Full(path);
	}
	const bool starting = first || roll;
	const bool archived = starting ? vrv::logging::Archive(root) : true;
	FILE *file = _wfsopen(path, starting && archived ? L"w" : L"a", _SH_DENYWR);
	FILE *mirror = NULL;
#ifdef _DEBUG
	const wchar_t *mirrorPath = _wgetenv(L"VRV_LOG_MIRROR");
	if((mirrorPath != NULL) && (*mirrorPath != L'\0'))
		mirror = _wfsopen(mirrorPath, s_Started ? L"a" : L"w", _SH_DENYNO);
#endif
	if((file == NULL) && (mirror == NULL))
		return;
	s_Started = true;

	va_list args;
	if(file != NULL)
	{
		va_start(args, format);
		vfprintf(file, format, args);
		va_end(args);
		fputc('\n', file);
		fclose(file);
		if(starting && archived) vrv::logging::Prune(root);
	}
	if(mirror != NULL)
	{
		va_start(args, format);
		vfprintf(mirror, format, args);
		va_end(args);
		fputc('\n', mirror);
		fclose(mirror);
	}
}
