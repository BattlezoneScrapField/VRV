#pragma once
#pragma push_macro("RGB")
#undef RGB
#include <Windows.h>
#pragma pop_macro("RGB")
#include "ProfilePath.h"
#include <cstdio>

namespace vrv { namespace betty {
struct Preferences {
    int ia=0,mpi=0;
    bool TriggersEnabled(bool network) const {return network ? mpi==1 : ia==1;}
    bool Load(const std::wstring& root) {
        ia=mpi=0;
        FILE* file=nullptr;
        if(root.empty() || _wfopen_s(&file,(root+L"VRV-betty.txt").c_str(),L"r") || !file) return false;
        int a=0,m=0;const bool valid=fwscanf_s(file,L"VRV-betty 1 %d %d",&a,&m)==2 && (a==0||a==1) && (m==0||m==1);
        fclose(file);if(valid) {ia=a;mpi=m;}return valid;
    }
    bool Store(const std::wstring& root) const {
        if(root.empty()) return false;
        const std::wstring path=root+L"VRV-betty.txt",temporary=path+L".tmp";
        FILE* file=nullptr;if(_wfopen_s(&file,temporary.c_str(),L"w") || !file) return false;
        const bool written=fwprintf(file,L"VRV-betty 1\n%d %d\n",ia==1?1:0,mpi==1?1:0)>0;
        const bool closed=fclose(file)==0;
        if(!written || !closed || !MoveFileExW(temporary.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)) {
            DeleteFileW(temporary.c_str());return false;
        }
        return true;
    }
};
inline Preferences &Current() {static Preferences preferences;return preferences;}
} }
