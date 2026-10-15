#include "VrvLog.h"

#include <ScriptUtils.h>

#include <share.h>
#include <stdarg.h>
#include <stdio.h>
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
	if(file == NULL)
		return;
	s_Started = true;

	va_list args;
	va_start(args, format);
	vfprintf(file, format, args);
	va_end(args);
	fputc('\n', file);
	fclose(file);
}
