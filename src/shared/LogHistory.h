#pragma once
#pragma push_macro("RGB")
#undef RGB
#include <Windows.h>
#pragma pop_macro("RGB")
#include <filesystem>
#include <algorithm>
#include <vector>
#include <string>

namespace vrv { namespace logging {
inline bool ArchiveName(const std::wstring& name) {
    if(name.size()!=44 || name.compare(0,4,L"VRV-") || name.compare(40,4,L".log")) return false;
    for(size_t i=4;i<40;++i) {
        if(i==12 || i==19 || i==23) {if(name[i]!=L'-') return false;}
        else if(!((name[i]>=L'0'&&name[i]<=L'9') || (i>=24&&name[i]>=L'a'&&name[i]<=L'f'))) return false;
    }
    return true;
}
// Copy the previous log before opening a new one with truncation. A failed
// backup leaves the old file intact and asks the writer to append instead.
inline bool Archive(const std::wstring& folder) {
    const auto path=std::filesystem::path(folder)/L"VRV.log";
    const DWORD attrs=GetFileAttributesW(path.c_str());
    if(attrs==INVALID_FILE_ATTRIBUTES) return GetLastError()==ERROR_FILE_NOT_FOUND;
    if(attrs&(FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_REPARSE_POINT)) return false;
    SYSTEMTIME now={};GetLocalTime(&now);LARGE_INTEGER counter={};QueryPerformanceCounter(&counter);
    wchar_t name[100];swprintf_s(name,L"VRV-%04u%02u%02u-%02u%02u%02u-%03u-%016llx.log",
        now.wYear,now.wMonth,now.wDay,now.wHour,now.wMinute,now.wSecond,now.wMilliseconds,
        static_cast<unsigned long long>(counter.QuadPart));
    return CopyFileW(path.c_str(),(std::filesystem::path(folder)/name).c_str(),TRUE)!=FALSE;
}
inline void Prune(const std::wstring& folder) {
    std::error_code error;
    std::vector<std::filesystem::directory_entry> archives;
    for(std::filesystem::directory_iterator it(folder,error),end;!error && it!=end;it.increment(error)) {
        const auto name=it->path().filename().wstring();
        if(ArchiveName(name) && !it->is_symlink(error) && it->is_regular_file(error)) archives.push_back(*it);
    }
    if(error) return;
    std::sort(archives.begin(),archives.end(),[](const auto& a,const auto& b) {return a.path().filename()>b.path().filename();});
    // Nine archived files plus the current VRV.log: ten in total.
    for(size_t i=9;i<archives.size();++i) DeleteFileW(archives[i].path().c_str());
}
} }
