#pragma once
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <random>
#include <sstream>
#include <string>
#include <vector>
namespace vrv { namespace audio {
struct Clip {std::string name;int rate=44100;std::string label;};
inline bool SafeFile(const std::string&name) {
    return name.size()>=5 && name.size()<=180 && name.substr(name.size()-4)==".wav" &&
        name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-. ")==std::string::npos && name.find("..")==std::string::npos;
}
inline bool SafeGroup(const std::string&name) {
    return !name.empty() && name.size()<=64 && name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_+-")==std::string::npos;
}
inline bool SafeSelection(const std::string&name){return SafeFile(name) || (!name.empty() && name[0]=='@' && SafeGroup(name.substr(1)));}
inline bool InspectPcm(const std::filesystem::path &path,Clip &voice) {
    std::ifstream in(path,std::ios::binary);if(!in)return false;
    char head[12];if(!in.read(head,12) || memcmp(head,"RIFF",4) || memcmp(head+8,"WAVE",4))return false;
    bool fmt=false,data=false;uint32_t rate=0;size_t walked=12;
    std::error_code ec;const auto size=std::filesystem::file_size(path,ec);if(ec || size>32*1024*1024)return false;
    while(in && walked+8<=size) {
        char tag[4];uint32_t bytes=0;if(!in.read(tag,4) || !in.read(reinterpret_cast<char*>(&bytes),4))return false;
        walked+=8;if(bytes>size-walked)return false;
        if(!memcmp(tag,"fmt ",4)) {
            if(bytes<16)return false;uint16_t kind=0,ch=0,bits=0,align=0;uint32_t avg=0;
            in.read(reinterpret_cast<char*>(&kind),2);in.read(reinterpret_cast<char*>(&ch),2);in.read(reinterpret_cast<char*>(&rate),4);
            in.read(reinterpret_cast<char*>(&avg),4);in.read(reinterpret_cast<char*>(&align),2);in.read(reinterpret_cast<char*>(&bits),2);
            if(kind!=1 || ch!=1 || bits!=16 || align!=2 || avg!=rate*2 || rate<8000 || rate>192000)return false;
            in.seekg(bytes-16,std::ios::cur);fmt=true;
        }else {if(!memcmp(tag,"data",4)){if(bytes==0 || bytes%2)return false;data=true;}in.seekg(bytes,std::ios::cur);}
        walked+=bytes;if(bytes&1){in.seekg(1,std::ios::cur);++walked;}
    }
    if(!fmt || !data)return false;voice={path.filename().string(),static_cast<int>(rate),{}};return true;
}
struct Pools {
    std::map<std::string,std::vector<std::string>> groups;
    std::map<std::string,std::string> previous;
    // Cosmetic RNG only: never consume the engine's simulation random stream.
    std::mt19937 random{std::random_device{}()};
    void Load(const std::filesystem::path&folder) {
        groups.clear();previous.clear();std::ifstream file(folder/"pools.txt");std::string line;size_t entries=0;
        while(entries<4096 && std::getline(file,line)) {
            if(!line.empty()&&line.back()=='\r')line.pop_back();const auto eq=line.find('=');if(eq==std::string::npos)continue;
            const auto group=line.substr(0,eq),name=line.substr(eq+1);if(!SafeGroup(group)||!SafeFile(name)||groups.size()>=128&&!groups.count(group))continue;
            auto&pool=groups[group];if(std::find(pool.begin(),pool.end(),name)==pool.end()){pool.push_back(name);++entries;}
        }
    }
    const Clip* Find(const std::string&selection,const std::vector<Clip>&clips,bool choose=false) {
        if(selection.empty())return nullptr;
        if(selection[0]!='@'){for(const auto&clip:clips)if(clip.name==selection)return &clip;return nullptr;}
        const auto group=selection.substr(1);const auto it=groups.find(group);if(it==groups.end())return nullptr;
        std::vector<const Clip*> valid;
        for(const auto&name:it->second)for(const auto&clip:clips)if(clip.name==name){valid.push_back(&clip);break;}
        if(valid.empty())return nullptr;if(!choose)return valid.front();
        if(valid.size()>1)valid.erase(std::remove_if(valid.begin(),valid.end(),[&](const Clip*c){return c->name==previous[group];}),valid.end());
        const auto*clip=valid[std::uniform_int_distribution<size_t>(0,valid.size()-1)(random)];previous[group]=clip->name;return clip;
    }
};
inline void Scan(const std::filesystem::path&folder,std::vector<Clip>&clips,Pools&pools) {
    clips.clear();pools.Load(folder);std::error_code ec;if(!std::filesystem::is_directory(folder,ec))return;
    std::map<std::string,std::string> labels;std::ifstream catalog(folder/"catalog.txt");std::string line;
    while(std::getline(catalog,line)){if(!line.empty()&&line.back()=='\r')line.pop_back();const auto eq=line.find('=');if(eq!=std::string::npos)labels[line.substr(0,eq)]=line.substr(eq+1);}
    for(std::filesystem::directory_iterator it(folder,ec),end;!ec&&it!=end&&clips.size()<512;it.increment(ec)) {
        if(it->is_symlink(ec)||!it->is_regular_file(ec)||!SafeFile(it->path().filename().string()))continue;
        Clip clip;if(InspectPcm(it->path(),clip)){clip.label=labels.count(clip.name)?labels[clip.name]:clip.name;clips.push_back(clip);}
    }
    std::sort(clips.begin(),clips.end(),[](const Clip&a,const Clip&b){return a.name<b.name;});
}
} }
