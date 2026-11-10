#pragma once
#include <Windows.h>
namespace vrv { namespace parallelscrap {
// Limits the native parallel production pass to the same green capacity
// shown by the stock scrap bar. Salvage/drop-off and stored scrap stay native.
const char* InstallLimit(HMODULE module);
}}
