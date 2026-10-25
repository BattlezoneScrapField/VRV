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

void VrvLog(const char *format, ...)
{
	const std::lock_guard<std::mutex> lock(s_LogMutex);
	const std::wstring root = vrv::profile::Folder();
	if(root.empty() || (root.size() > 1024))
		return;

	wchar_t path[1100];
	swprintf_s(path, L"%sVRV.log", root.c_str());

	const bool starting=!s_Started;
	const bool archived=s_Started || vrv::logging::Archive(root);
	FILE *file = _wfsopen(path, !s_Started && archived ? L"w" : L"a", _SH_DENYWR);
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
