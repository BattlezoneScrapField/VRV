#pragma once
// Take-folder and recording-state rules that do not touch the engine, Direct3D
// or a device: they are shared by the native host, the editor panel and tests.
#include <windows.h>
#include <cstdio>
#include <filesystem>
#include <stdexcept>
#include <string>
namespace vrv { namespace video { namespace frames {
enum class CaptureState { Idle,Armed,Starting,Recording,Stopping,Finalizing,Complete,Failed };
inline const char* CaptureStateName(CaptureState state) {
    switch(state) {
    case CaptureState::Armed:return "ARMED";
    case CaptureState::Starting:return "STARTING";
    case CaptureState::Recording:return "RECORDING";
    case CaptureState::Stopping:return "STOPPING";
    case CaptureState::Finalizing:return "FINALIZING";
    case CaptureState::Complete:return "COMPLETE";
    case CaptureState::Failed:return "FAILED";
    default:return "IDLE";
    }
}
inline bool CaptureStateActive(CaptureState state) {
    return state==CaptureState::Armed||state==CaptureState::Starting||state==CaptureState::Recording||
        state==CaptureState::Stopping||state==CaptureState::Finalizing;
}
// An earlier take is never overwritten: an existing non-empty folder gets the
// first free numeric suffix. The parent must already exist, so a mistyped path
// cannot build a whole tree somewhere unintended.
inline std::filesystem::path UniqueTakeFolder(const std::filesystem::path& requested) {
    if(requested.empty())throw std::runtime_error("Set the output folder before recording.");
    std::error_code error;
    const auto parent=requested.parent_path();
    if(!parent.empty()&&!std::filesystem::is_directory(parent,error))throw std::runtime_error("The output folder's parent directory does not exist.");
    const auto usable=[&](const std::filesystem::path& path){return !std::filesystem::exists(path,error)||(std::filesystem::is_directory(path,error)&&std::filesystem::is_empty(path,error));};
    if(usable(requested))return requested;
    for(int index=1;index<=999;++index) {
        char suffix[8]={};snprintf(suffix,sizeof(suffix),"_%03d",index);
        auto candidate=requested;candidate+=suffix;
        if(usable(candidate))return candidate;
    }
    throw std::runtime_error("The output folder already holds 999 takes; choose another folder.");
}
// A take that cannot be written at all is refused before the first frame.
inline void RequireTakeSpace(const std::filesystem::path& folder,std::uint64_t minimum=64ULL*1024*1024) {
    std::error_code error;const auto root=folder.root_path();
    if(root.empty())return;
    ULARGE_INTEGER available{};
    if(!GetDiskFreeSpaceExW(root.c_str(),&available,nullptr,nullptr))throw std::runtime_error("The output drive cannot be queried.");
    if(available.QuadPart<minimum)throw std::runtime_error("The output drive has too little free space for a take.");
}
} } }
