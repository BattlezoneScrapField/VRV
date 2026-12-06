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
// Animated reticle sequences in sprite.stb store "<base>.0", "<base>.1", ...
// FindReticle only ever selects exact "<wpnReticle>" or "<wpnReticle>.0", so
// any "<base>.<n>" (n != "0") accompanied by "<base>.0" is unreachable.
inline bool IsAnimatedSubframe(const std::vector<Reticle>&sprites,size_t index){
    if(index>=sprites.size())return false;
    const auto&name=sprites[index].name;
    const size_t dot=name.rfind('.');
    if(dot==std::string::npos||dot==0||dot+1>=name.size())return false;
    if(name.compare(dot+1,name.size()-dot-1,"0")==0)return false;
    const std::string baseZero=name.substr(0,dot)+".0";
    for(size_t j=0;j<sprites.size();++j)
        if(j!=index&&sprites[j].name==baseZero)return true;
    return false;
}
// Canonical Ret* control index for sprite[index]: omits unreachable animated
// subframes and merges entries sharing identical (texture, u, v, w, h) rects.
inline int CanonicalReticleControl(const std::vector<Reticle>&sprites,size_t index){
    if(index>=sprites.size()||sprites[index].texture.empty())return -1;
    if(IsAnimatedSubframe(sprites,index))return -1;
    const auto&cur=sprites[index];
    for(size_t j=0;j<index;++j){
        if(sprites[j].texture.empty()||IsAnimatedSubframe(sprites,j))continue;
        const auto&prev=sprites[j];
        if(prev.texture==cur.texture&&prev.u==cur.u&&prev.v==cur.v&&prev.w==cur.w&&prev.h==cur.h)
            return static_cast<int>(j);
    }
    return static_cast<int>(index);
}
} }
