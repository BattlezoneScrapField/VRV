// T-684: VRV's LOD maker (MeshLod.cpp) outside the game, for whoever bakes LOD
// models into a release of the game itself. It reads the game's files from
// folders, as the game reads them (the first file of a name wins), and writes
// what the mission DLL keeps in the profile's LodCache, plus every ODF that
// gets [Lod1]/[Lod2] lines:
//   MeshLodTool <out folder> <root>[;<root>...]
//   <out>\msh\<model>_vl1.msh, <model>_vl2.msh (and _<scale> copies)
//   <out>\odf\<class>.odf    the game's ODF with the LOD lines set
//   <out>\lods.list          which model got which levels ("-": none, and why in the log)
//   <out>\MeshLodTool.log    one line per model that got none, with the reason
// Run again with the same out folder: models already made or refused are kept
// (lods.list); delete the folder to judge every model again.
#include "MeshLod.h"
#include <cctype>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <sstream>
#include <string>
#include <system_error>
#include <vector>

namespace fs = std::filesystem;

static std::string Lower(std::string s) {
    for(char &c : s) c = (char)std::tolower((unsigned char)c);
    return s;
}

static std::string ReadAll(const fs::path &path) {
    std::ifstream in(path, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
}

static bool WriteAll(const fs::path &path, const std::string &bytes) {
    std::error_code error;
    fs::create_directories(path.parent_path(), error);
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    out.write(bytes.data(), (std::streamsize)bytes.size());
    return (bool)out;
}

int main(int argc, char **argv) {
    if(argc < 3) {
        std::fprintf(stderr, "usage: MeshLodTool <out folder> <root>[;<root>...]\n");
        return 2;
    }
    const fs::path out = fs::u8path(argv[1]);
    std::vector<fs::path> roots;
    {
        std::stringstream list(argv[2]);
        std::string root;
        while(std::getline(list, root, ';')) if(!root.empty()) roots.push_back(fs::u8path(root));
    }
    const auto started = std::chrono::steady_clock::now();
    // Every file by its lower-case name; the first root that has a name keeps it.
    std::map<std::string, fs::path> files;
    for(const auto &root : roots) {
        std::error_code error;
        if(!fs::is_directory(root, error)) { std::fprintf(stderr, "not a folder: %s\n", root.u8string().c_str()); return 2; }
        for(fs::recursive_directory_iterator it(root, fs::directory_options::skip_permission_denied, error), end; it != end; it.increment(error)) {
            if(error) break;
            if(!it->is_regular_file(error)) continue;
            const std::string name = Lower(it->path().filename().u8string());
            const std::string ext = Lower(it->path().extension().u8string());
            if((ext == ".odf") || (ext == ".msh")) files.emplace(name, it->path());
        }
    }
    std::map<std::string, std::string> odfs, projected;
    for(const auto &file : files) {
        const auto &name = file.first;
        if((name.size() > 4) && !name.compare(name.size() - 4, 4, ".odf")) odfs[name] = ReadAll(file.second);
    }
    const fs::path meshes = out / "msh";
    vrv::meshlod::Store store;
    vrv::meshlod::StoreLoad(ReadAll(out / "lods.list"), store);
    store.size = [&files](const std::string &name) {
        const auto it = files.find(Lower(name));
        std::error_code error;
        return it == files.end() ? size_t(0) : (size_t)fs::file_size(it->second, error);
    };
    store.write = [&meshes](const std::string &name, const std::string &bytes) { return WriteAll(meshes / fs::u8path(name), bytes); };
    store.has = [&meshes](const std::string &name) { std::error_code error; return fs::exists(meshes / fs::u8path(name), error); };
    // Appended: a model is judged once, so a later run has nothing new to say about it.
    std::error_code made;
    fs::create_directories(out, made);
    std::ofstream log(out / "MeshLodTool.log", std::ios::binary | std::ios::app);
    const auto stats = vrv::meshlod::ProjectLods(odfs, projected,
        [&files](const std::string &name) {
            const auto it = files.find(Lower(name));
            return it == files.end() ? std::string() : ReadAll(it->second);
        },
        store, [&log](const std::string &line) { log << line << "\r\n"; });
    if(store.changed && !WriteAll(out / "lods.list", vrv::meshlod::StoreText(store))) { std::fprintf(stderr, "lods.list could not be written\n"); return 1; }
    int written = 0;
    for(const auto &file : projected) {
        if(!WriteAll(out / "odf" / fs::u8path(file.first), file.second)) { std::fprintf(stderr, "%s could not be written\n", file.first.c_str()); return 1; }
        ++written;
    }
    const double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - started).count();
    std::printf("%zu ODFs and %zu meshes read; %d classes got LOD lines (%d written), %d models (%d made now, %d refused)\n",
        odfs.size(), files.size() - odfs.size(), stats.odfs, written, stats.models, stats.made, stats.refused);
    std::printf("triangles %zu -> LOD1 %zu, LOD2 %zu; %.1f MB written; %.1f s\n",
        stats.triangles, stats.lod1, stats.lod2, stats.bytes / (1024.0 * 1024.0), seconds);
    return 0;
}
