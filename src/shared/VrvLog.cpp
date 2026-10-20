#include "VrvLog.h"

#include <ScriptUtils.h>

#include <share.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

static bool s_Started = false;

void VrvLog(const char *format, ...)
{
	size_t bufSize = 0;
	GetOutputPath(bufSize, NULL);
	if(bufSize == 0)
		return;

	wchar_t root[1024];
	if((bufSize > sizeof(root) / sizeof(root[0])) || !GetOutputPath(bufSize, root))
		return;

	wchar_t path[1100];
	swprintf_s(path, L"%sVRV.log", root);

	FILE *file = _wfsopen(path, s_Started ? L"a" : L"w", _SH_DENYWR);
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
