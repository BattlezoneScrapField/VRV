#pragma once
#include "Crosshair.h"
#include "Killfeed.h"

namespace vrv { namespace killfeed {
// sprite.stb is the table the engine actually loads, including local mods.
// Each 56-byte record has name[32], sheet[8], six LE uint16s and flags.
struct Reticle {
    std::string name,sheet,texture;
    int u=0,v=0,w=0,h=0,tw=0,th=0;
};
inline std::vector<Reticle> ReadReticles(const std::string&bytes){
    std::vector<Reticle> out;
    if(bytes.empty()||bytes.size()>65536||bytes.size()%56)return out;
    const auto word=[&](size_t at){return static_cast<unsigned char>(bytes[at])+(static_cast<unsigned char>(bytes[at+1])<<8);};
    const auto name=[&](size_t at,size_t length){const auto s=bytes.substr(at,length);return s.substr(0,s.find('\0'));};
    for(size_t at=0;at<bytes.size()&&out.size()<128;at+=56){
        Reticle r;r.name=name(at,32);r.sheet=name(at+32,8);
        if(r.name.empty()||Id(r.name)!=r.name)continue;
        bool sheet=false;for(const char*known:crosshair::kRETICLES)sheet=sheet||r.sheet==known;
        if(!sheet)continue;
        r.u=word(at+40);r.v=word(at+42);r.w=word(at+44);r.h=word(at+46);r.tw=word(at+48);r.th=word(at+50);
        if(!r.w||!r.h||!r.tw||!r.th||r.tw>8192||r.th>8192||r.u+r.w>r.tw||r.v+r.h>r.th)continue;
        if(std::none_of(out.begin(),out.end(),[&](const Reticle&old){return old.name==r.name;}))out.push_back(r);
    }
    return out;
}
inline int FindReticle(const std::vector<Reticle>&sprites,const std::string&name){
    if(name.empty())return -1;
    for(const auto&key:{name,name+".0"})for(size_t i=0;i<sprites.size();++i)
        if(sprites[i].name==key&&!sprites[i].texture.empty())return static_cast<int>(i);
    return -1;
}
} }
