#ifndef VRV_RUNTIME_SOURCES_H
#define VRV_RUNTIME_SOURCES_H
#include "RuntimeData.h"
#include "RuntimeAi.h"
#include <filesystem>
#include <set>

namespace vrv { namespace runtime {
inline std::filesystem::path WorkshopRoot(std::filesystem::path path) {
    for(int depth=0;depth<32 && !path.empty();++depth) {
        if(Lower(path.filename().u8string())=="624970" && Lower(path.parent_path().filename().u8string())=="content" &&
           Lower(path.parent_path().parent_path().filename().u8string())=="workshop") return path;
        if(Lower(path.filename().u8string())=="steamapps") return path/"workshop"/"content"/"624970";
        const auto parent=path.parent_path(); if(parent==path) break; path=parent;
    }
    return {};
}
inline std::vector<std::filesystem::path> AiSourceRoots(const std::string& manifest,
    const std::vector<std::filesystem::path>& workshopRoots,const std::filesystem::path& stock,const std::filesystem::path& addon) {
    std::vector<std::filesystem::path> result;
    if(std::filesystem::is_directory(addon)) result.push_back(addon);
    std::set<std::string> seen;
    const std::regex allowed("^[0-9]{6,12}(/VSR)?$");
    for(const auto& line:Lines(manifest)) {
        const auto relative=Trim(line); if(relative.empty()) continue;
        if(!std::regex_match(relative,allowed) || !seen.insert(relative).second) throw std::runtime_error("invalid AI roots manifest");
        bool found=false;
        for(const auto& base:workshopRoots) {
            if(!base.empty() && std::filesystem::is_directory(base/relative)) {result.push_back(base/relative);found=true;break;}
        }
        if(!found) throw std::runtime_error("required Workshop dependency missing: "+relative);
    }
    if(seen.empty() || !std::filesystem::is_directory(stock)) throw std::runtime_error("AI source roots unavailable");
    result.push_back(stock);
    return result;
}
inline std::set<std::string> DiscoverOdfs(const std::vector<std::filesystem::path>& roots) {
    std::set<std::string> result;
    for(const auto& root:roots) {
        // Do not follow nested directory links or hide traversal failures.
        for(const auto& entry:std::filesystem::recursive_directory_iterator(root)) {
            if(!entry.is_regular_file() || Lower(entry.path().extension().u8string())!=".odf") continue;
            const auto name=Lower(entry.path().filename().u8string());
            if(!SafeOdfName(name)) throw std::runtime_error("unsupported ODF source filename: "+name);
            result.insert(name);
            if(result.size()>32768) throw std::runtime_error("too many discovered ODFs");
        }
    }
    return result;
}
inline std::set<std::string> DiscoverAips(const std::vector<std::filesystem::path>& roots) {
    std::set<std::string> result;
    for(const auto& root:roots) for(const auto& entry:std::filesystem::recursive_directory_iterator(root)) {
        if(!entry.is_regular_file() || Lower(entry.path().extension().u8string())!=".aip") continue;
        const auto name=Lower(entry.path().filename().u8string());
        if(SafeName(name,".aip")) result.insert(name);
        if(result.size()>4096) throw std::runtime_error("too many discovered AIPs");
    }
    return result;
}
} }
#endif
