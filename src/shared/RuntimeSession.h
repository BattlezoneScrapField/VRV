#pragma once
#include "RuntimeAi.h"
#include <Windows.h>
#include <filesystem>
#include <cstring>
#include <future>
#include <iterator>
#include <set>
#include <string>
#include <vector>

namespace vrv { namespace runtime {
// The open manifest is also the session lease. A second game or cleanup pass
// cannot acquire it until the owner exits or explicitly releases the stream.
class RuntimeSession {
    std::filesystem::path directory;
    HANDLE lease=INVALID_HANDLE_VALUE;
    bool removeOnClose=true;
    std::set<std::string> ownedLower;
    static constexpr const char* Magic="VRV runtime session 1\n";
    // Bounded AI ODFs, radio aliases, base AIPs/Lua callbacks and native UI.
    static constexpr size_t MaxFiles=16384,MaxManifestBytes=MaxFiles*256+64;
    static bool Plain(const std::filesystem::path& path,bool folder) {
        const auto attrs=GetFileAttributesW(path.c_str());
        return attrs!=INVALID_FILE_ATTRIBUTES && !(attrs&FILE_ATTRIBUTE_REPARSE_POINT) &&
            static_cast<bool>(attrs&FILE_ATTRIBUTE_DIRECTORY)==folder;
    }
    static bool SessionName(const std::wstring& name) {
        if(name.compare(0,8,L"Session-")!=0) return false;
        unsigned parts=1,digits=0;
        for(size_t i=8;i<name.size();++i) {
            if(name[i]>=L'0' && name[i]<=L'9') {++digits;continue;}
            if(name[i]!=L'-' || !digits || ++parts>3) return false;
            digits=0;
        }
        return parts==3 && digits!=0;
    }
    // A mission DLL can unload and release its lease while the engine's VFS
    // still indexes its retained files. Collect only after that process exits.
    static bool OwnerMayBeRunning(const std::wstring& name) {
        unsigned long long owner=0;
        for(size_t i=8;i<name.size() && name[i]!=L'-';++i) {
            owner=owner*10+static_cast<unsigned>(name[i]-L'0');
            if(owner>MAXDWORD) return true;
        }
        HANDLE process=OpenProcess(SYNCHRONIZE,FALSE,static_cast<DWORD>(owner));
        if(!process) return GetLastError()!=ERROR_INVALID_PARAMETER;
        const DWORD status=WaitForSingleObject(process,0);
        CloseHandle(process);
        return status!=WAIT_OBJECT_0;
    }
    static bool OutputName(const std::string& name) {
        // .msh and .material: the dark wrecks' meshes and materials (RuntimeFx.h);
        // .dds: the target HUD's textures for this window (TargetHud.h).
        // This generated data list is owned and cleaned with its projection.
        // Other .list files and the lease manifest remain inadmissible.
        return name=="vrv_runtime_preload.list" || SafeOdfName(name) || SafeName(name,".cfg") || SafeName(name,".wav") ||
            SafeName(name,".aip") || SafeName(name,".lua") || SafeName(name,".msh") || SafeName(name,".material") || SafeName(name,".dds") ||
            SafeName(name,".bzn") || SafeName(name,".inf") || SafeName(name,".trn") || SafeName(name,".ter") ||
            SafeName(name,".sky") || SafeName(name,".wat") || SafeName(name,".des") ||
            // .bmf/.bm2: the Font Tool's fonts in a menu session (FontTool.h).
            SafeName(name,".bmf") || SafeName(name,".bm2") ||
            // .tga: Blackout Background's two menu backgrounds (UiStyle.h).
            SafeName(name,".tga");
    }
    static bool RemoveOwned(const std::filesystem::path& root,const std::filesystem::path& session) noexcept {
        HANDLE lock=INVALID_HANDLE_VALUE;
        try {
            // No recursive deletion. Every target must be one direct child of
            // the plain cache root and one file listed by its ownership record.
            if(session.parent_path()!=root || !SessionName(session.filename().wstring()) ||
                !Plain(root,true) || !Plain(session,true)) return false;
            const auto manifest=session/L"vrv_session.manifest";
            if(!Plain(manifest,false)) return false;
            lock=CreateFileW(manifest.c_str(),GENERIC_READ,0,nullptr,OPEN_EXISTING,
                FILE_ATTRIBUTE_NORMAL|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
            if(lock==INVALID_HANDLE_VALUE) return false;
            BY_HANDLE_FILE_INFORMATION info{};
            LARGE_INTEGER size{};
            if(!GetFileInformationByHandle(lock,&info) || (info.dwFileAttributes&FILE_ATTRIBUTE_REPARSE_POINT) ||
                !GetFileSizeEx(lock,&size) || size.QuadPart<=0 || size.QuadPart>MaxManifestBytes) {
                CloseHandle(lock);return false;
            }
            std::string text(static_cast<size_t>(size.QuadPart),'\0');DWORD read=0;
            if(!::ReadFile(lock,&text[0],static_cast<DWORD>(text.size()),&read,nullptr) || read!=text.size() ||
                text.compare(0,strlen(Magic),Magic)!=0) {CloseHandle(lock);return false;}
            std::set<std::string> names,folded;
            for(const auto& line:Lines(text.substr(strlen(Magic)))) {
                if(!OutputName(line) || !folded.insert(Lower(line)).second || names.size()>=MaxFiles) {CloseHandle(lock);return false;}
                names.insert(line);
            }
            if(names.empty()) {CloseHandle(lock);return false;}
            // Refuse the entire cleanup before removing anything if an unknown
            // entry, nested directory or link appeared in this session.
            for(const auto& entry:std::filesystem::directory_iterator(session)) {
                if(!Plain(entry.path(),false) || (entry.path()!=manifest && !names.count(entry.path().filename().string()))) {
                    CloseHandle(lock);return false;
                }
            }
            const auto config=root/(session.filename().wstring()+L".cfg");
            if(std::filesystem::exists(config) && !Plain(config,false)) {CloseHandle(lock);return false;}
            for(const auto& name:names) {
                const auto file=session/name;
                if(std::filesystem::exists(file) && !DeleteFileW(file.c_str())) {CloseHandle(lock);return false;}
            }
            if(std::filesystem::exists(config) && !DeleteFileW(config.c_str())) {CloseHandle(lock);return false;}
            CloseHandle(lock);lock=INVALID_HANDLE_VALUE;
            if(!DeleteFileW(manifest.c_str())) return false;
            return RemoveDirectoryW(session.c_str())!=0;
        } catch(...) {
            if(lock!=INVALID_HANDLE_VALUE) CloseHandle(lock);
            return false;
        }
    }
public:
    RuntimeSession(const std::filesystem::path& root,const std::vector<std::string>& names) {
        if(!root.is_absolute() || root.lexically_normal()!=root || !Plain(root,true) || names.empty() || names.size()>MaxFiles)
            throw std::runtime_error("invalid runtime session inputs");
        std::set<std::string> unique;
        std::string record=Magic;
        for(const auto& name:names) {
            if(!OutputName(name) || !unique.insert(Lower(name)).second) throw std::runtime_error("invalid runtime session output: "+name);
            record+=name+'\n';
        }
        static volatile LONG serial=0;
        directory=root/(L"Session-"+std::to_wstring(GetCurrentProcessId())+L"-"+
            std::to_wstring(GetTickCount64())+L"-"+std::to_wstring(InterlockedIncrement(&serial)));
        const auto manifest=directory/L"vrv_session.manifest";
        if(!CreateDirectoryW(directory.c_str(),nullptr)) throw std::runtime_error("cannot create unique runtime session");
        lease=CreateFileW(manifest.c_str(),GENERIC_READ|GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
        DWORD written=0;
        if(lease==INVALID_HANDLE_VALUE || !::WriteFile(lease,record.data(),static_cast<DWORD>(record.size()),&written,nullptr) ||
            written!=record.size() || !FlushFileBuffers(lease)) {
            if(lease!=INVALID_HANDLE_VALUE) {CloseHandle(lease);lease=INVALID_HANDLE_VALUE;DeleteFileW(manifest.c_str());}
            RemoveDirectoryW(directory.c_str());
            throw std::runtime_error("cannot record runtime session ownership");
        }
        ownedLower=std::move(unique);
    }
    RuntimeSession(const RuntimeSession&)=delete;
    RuntimeSession& operator=(const RuntimeSession&)=delete;
    ~RuntimeSession() {
        if(lease!=INVALID_HANDLE_VALUE) CloseHandle(lease);
        if(removeOnClose) RemoveOwned(directory.parent_path(),directory);
    }
    bool OwnsFile(const std::string& name) const {return ownedLower.count(Lower(name))!=0;}
    // Append additional owned filenames to an active session's manifest (T-1028),
    // avoiding chained VFS streams and proliferated Session-* directories.
    void AdoptFiles(const std::vector<std::string>& extra) {
        if(lease==INVALID_HANDLE_VALUE || extra.empty()) throw std::runtime_error("cannot adopt files into closed runtime session");
        std::set<std::string> batchLower;
        std::vector<std::string> toAdd;
        std::string appended;
        for(const auto& name:extra) {
            const auto lowered=Lower(name);
            if(!OutputName(name) || !batchLower.insert(lowered).second)
                throw std::runtime_error("invalid runtime session output: "+name);
            if(!ownedLower.count(lowered)) {
                toAdd.push_back(lowered);
                appended+=name+'\n';
            }
        }
        if(ownedLower.size()+toAdd.size()>MaxFiles) throw std::runtime_error("runtime session file limit exceeded");
        if(appended.empty()) return;
        LARGE_INTEGER zero{};
        DWORD written=0;
        if(!SetFilePointerEx(lease,zero,nullptr,FILE_END) ||
           !::WriteFile(lease,appended.data(),static_cast<DWORD>(appended.size()),&written,nullptr) ||
           written!=appended.size() || !FlushFileBuffers(lease))
            throw std::runtime_error("cannot append runtime session ownership");
        for(auto& lowered:toAdd) ownedLower.insert(std::move(lowered));
    }
    // Mounted files outlive the DLL if an unload bypasses the mission hook.
    // Only the caller that unmounted the engine stream can authorize deletion.
    void RetainFiles() noexcept {removeOnClose=false;}
    void RemoveFilesOnRelease() noexcept {removeOnClose=true;}
    const std::filesystem::path& Path() const {return directory;}
    static size_t Collect(const std::filesystem::path& root) noexcept {
        size_t removed=0;
        try {
            if(!Plain(root,true)) return 0;
            std::vector<std::filesystem::path> candidates;
            for(const auto& entry:std::filesystem::directory_iterator(root)) {
                const auto name=entry.path().filename().wstring();
                if(SessionName(name) && !OwnerMayBeRunning(name)) candidates.push_back(entry.path());
            }
            for(const auto& entry:candidates) if(RemoveOwned(root,entry)) ++removed;
        } catch(...) {}
        return removed;
    }
};

// File creation is independent once the session owns every output name.
// Both lanes finish or unwind before the caller can mount the directory.
template<class Write>
void StageRuntimeFiles(const RuntimeSession& session,const std::map<std::string,std::string>& files,Write write) {
    const auto stage=[&](auto first,auto last) {
        for(;first!=last;++first) write(session.Path()/first->first,first->second);
    };
    if(files.size()<128) {
        stage(files.begin(),files.end());
        return;
    }
    const auto middle=std::next(files.begin(),static_cast<std::ptrdiff_t>(files.size()/2));
    std::future<void> worker;
    try {worker=std::async(std::launch::async,stage,files.begin(),middle);}
    catch(const std::system_error&) {
        stage(files.begin(),files.end());
        return;
    }
    stage(middle,files.end());
    worker.get();
}
}}
