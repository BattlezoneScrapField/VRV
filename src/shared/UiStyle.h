#pragma once
#include <algorithm>
#include <array>
#include <cctype>
#include <map>
#include <regex>
#include <stdexcept>
#include <string>
#include "Extras.h"

// Applied to current native resources, after the player's palette. No stock
// resource is shipped or edited on disk. States2/3 are enabled hover states;
// states4..7 remain disabled, and states0/1 retain the chosen theme.
namespace vrv { namespace uistyle {
// The mod's colour: the owner's #43321F, the fill of every flat page.
inline constexpr int kTHEME_RED=0x43,kTHEME_GREEN=0x32,kTHEME_BLUE=0x1F;
// Blackout Background keeps the menus dark without going black: the flat pages
// take this share of the theme colour (T-796).
inline constexpr int kSHADE_PERCENT=40;
// Native UI lists contain legitimate zero-byte placeholders. They contribute
// no controls; unlike required map resources, they are safe to skip.
template<class Load> inline std::string ReadOptional(const std::string& name,Load load) {
    size_t count=0;load(name.c_str(),nullptr,count);
    if(!count)return {};
    // A 1920x1080 image is 8 MB (vrv_ui_black.tga); texts stay far below it.
    if(count>16U*1024U*1024U)throw std::runtime_error("oversized UI resource: "+name);
    std::string text(count,'\0');
    if(!load(name.c_str(),text.data(),count) || count>text.size())throw std::runtime_error("cannot read UI resource: "+name);
    text.resize(count);
    if(!text.empty()&&text.back()=='\0')text.pop_back();
    return text;
}
inline std::string HoverGroups(const std::string& source) {
    const std::regex group(R"ui(DefineColorGroup\("(DEFAULT|LISTBOX|BLACKBLUE|VRVBUTTON)"\)\s*\{([^{}]*)\})ui");
    const std::regex colour(R"ui((Foreground|Background|Gradient)\(\s*([0-7])\s*,\s*(\d+)\s*,\s*(\d+)\s*,\s*(\d+)\s*,\s*(\d+)\s*\);)ui");
    std::string out;size_t cursor=0;
    for(auto it=std::sregex_iterator(source.begin(),source.end(),group);it!=std::sregex_iterator();++it) {
        const auto& m=*it;const auto body=m[2].str();
        std::map<std::pair<std::string,int>,std::array<int,4>> colours;
        for(auto c=std::sregex_iterator(body.begin(),body.end(),colour);c!=std::sregex_iterator();++c)
            colours[{(*c)[1].str(),std::stoi((*c)[2])}]={std::stoi((*c)[3]),std::stoi((*c)[4]),std::stoi((*c)[5]),std::stoi((*c)[6])};
        const auto accent=colours.find({"Background",1});
        const std::array<int,4> tint=accent!=colours.end()?accent->second:std::array<int,4>{kTHEME_RED,kTHEME_GREEN,kTHEME_BLUE,255};
        for(auto& c:colours)if((c.first.first=="Background" || c.first.first=="Gradient") && c.second[3]>0 &&
            c.second[0]==0 && c.second[1]==0 && c.second[2]==0)
            for(int i=0;i<3;++i)c.second[i]=(std::max)(8,tint[i]*12/100);
        for(int state:{0,1})for(const char* kind:{"Background","Gradient"}) {
            const auto base=colours.find({kind,state});if(base==colours.end())continue;
            auto value=base->second;
            const bool bright=(std::min)({value[0],value[1],value[2]})>230;
            for(int i=0;i<3;++i)value[i]=std::clamp(value[i]+(bright?-14:14),0,255);
            value[3]=(std::max)(value[3],32);
            colours[{kind,state+2}]=value;
            const auto ink=colours.find({"Foreground",state});
            if(ink!=colours.end())colours[{"Foreground",state+2}]=ink->second;
        }
        out+=source.substr(cursor,static_cast<size_t>(m.position())-cursor);
        out+="DefineColorGroup(\""+m[1].str()+"\") {\n";
        for(const auto& c:colours) {
            out+=c.first.first+"("+std::to_string(c.first.second);
            for(int v:c.second)out+=", "+std::to_string(v);
            out+=");\n";
        }
        out+="}";cursor=static_cast<size_t>(m.position()+m.length());
    }
    return out+source.substr(cursor);
}
inline std::string Project(std::string text) {
    if(text.size()>4U*1024U*1024U || text.find('\0')!=text.npos)throw std::runtime_error("invalid UI resource");
    text=std::regex_replace(text,std::regex(R"ui(BevelSize\(\s*[0-9]+\s*\))ui"),"BevelSize(0)");
    const std::regex button(R"ui(CreateControl\("[^"]+",\s*"BUTTON"\)\s*\{)ui");
    std::map<size_t,std::string> additions;
    for(auto it=std::sregex_iterator(text.begin(),text.end(),button);it!=std::sregex_iterator();++it) {
        const auto begin=static_cast<size_t>(it->position()+it->length());
        size_t end=begin;int depth=1;bool quote=false,comment=false;
        for(;end<text.size();++end) {
            const char c=text[end];
            if(comment){if(c=='\n')comment=false;continue;}
            if(!quote && c=='/' && end+1<text.size() && text[end+1]=='/'){comment=true;++end;continue;}
            if(c=='"' && (end==0 || text[end-1]!='\\'))quote=!quote;
            if(quote)continue;
            if(c=='{')++depth;
            if(c=='}' && --depth==0)break;
        }
        if(end==text.size())throw std::runtime_error("unclosed UI button");
        const auto body=text.substr(begin,end-begin);
        auto& add=additions[end];
        if(body.find("BevelSize(0)")==body.npos)add+=" BevelSize(0);";
        if(body.find("\"ROLLOVER\"")==body.npos)add+=" Style(\"ROLLOVER\");";
        if(!add.empty())add+='\n';
    }
    for(auto it=additions.rbegin();it!=additions.rend();++it)text.insert(it->first,it->second);
    const std::string out=std::move(text);size_t cursor=0;
    const std::regex background(R"ui(shell\.background[ \t]+([A-Za-z0-9_.-]+)(?:[ \t]+[A-Za-z0-9_.-]+)?)ui");
    text.clear();cursor=0;
    for(auto it=std::sregex_iterator(out.begin(),out.end(),background);it!=std::sregex_iterator();++it) {
        text+=out.substr(cursor,static_cast<size_t>(it->position())-cursor);
        const bool main=(*it)[1]=="vrv_ui_main.tga";
        text+=main?"shell.background vrv_ui_main.tga vrv_ui_main.tga":"shell.background vrv_ui_plain.tga vrv_ui_plain.tga";
        cursor=static_cast<size_t>(it->position()+it->length());
    }
    return HoverGroups(text+out.substr(cursor));
}
inline bool Blackout(const std::string& settings) {
    int choices[extras::kSWITCH_COUNT];
    return extras::Parse(settings,choices) && choices[extras::SwitchOf("blackout")]==1;
}
// One colour in every pixel of a 64x64 32-bit TGA (BGRA, top-left origin).
inline std::string FlatBackground(int red,int green,int blue) {
    std::string bytes(18+64*64*4,'\0');bytes[2]=2;bytes[12]=64;bytes[14]=64;bytes[16]=32;bytes[17]=40;
    for(size_t i=18;i<bytes.size();i+=4) {
        bytes[i]=static_cast<char>(blue);bytes[i+1]=static_cast<char>(green);
        bytes[i+2]=static_cast<char>(red);bytes[i+3]=static_cast<char>(255);
    }
    return bytes;
}
inline std::string ThemeShadeBackground() {
    return FlatBackground(kTHEME_RED*kSHADE_PERCENT/100,kTHEME_GREEN*kSHADE_PERCENT/100,kTHEME_BLUE*kSHADE_PERCENT/100);
}
// Public 2.0.185 requests these names in the native unit UI. Supply the
// installed base icon for variants that lack their own and use the mobile
// scavenger's icon when the deployed form has none.
template<class Exists,class Read>
size_t ProjectUnitIconAliases(std::map<std::string,std::string>& files,Exists exists,Read read) {
    constexpr const char* aliases[][2]={
        {"ivturr_vsr","ivturr"}, {"ivscav_vsr","ivscav"},
        {"fvturr_vsr","fvturr"}, {"fvscout_vsr","fvscout"}, {"fvtank_vsr","fvtank"},
        {"fvscav_vsr","fvscav"}, {"fvcons_vsr","fvcons"}, {"fvsent_vsr","fvsent"},
        {"ibscav","ivscav"}, {"fbscav","fvscav"}, {"ibscav_vsr","ibscav"}, {"fbscav_vsr","fbscav"}
    };
    size_t added=0;
    for(const auto& alias:aliases) {
        const auto target=std::string("icon_")+alias[0];
        const auto dds=target+".dds",tga=target+".tga";
        if(files.count(dds)||files.count(tga)||exists(dds)||exists(tga))continue;
        const auto source=std::string("icon_")+alias[1]+".dds";
        const auto staged=files.find(source);
        auto bytes=staged==files.end()?read(source):staged->second;
        if(bytes.size()<128||bytes.size()>1024U*1024U||bytes.compare(0,4,"DDS ")!=0)continue;
        files.emplace(dds,std::move(bytes));
        ++added;
    }
    return added;
}
template<class Read> inline void ProjectFiles(std::map<std::string,std::string>& files,const std::string& manifest,Read read,const std::string& extrasSettings={}) {
    size_t begin=0,count=0;
    while(begin<manifest.size()) {
        const auto end=manifest.find('\n',begin);auto name=manifest.substr(begin,end==manifest.npos?end:end-begin);
        if(!name.empty()&&name.back()=='\r')name.pop_back();begin=end==manifest.npos?manifest.size():end+1;
        if(name.empty())continue;
        if(++count>4096 || name.size()>128 || name.size()<5 || name.substr(name.size()-4)!=".cfg" || name.find("..")!=name.npos ||
           !std::all_of(name.begin(),name.end(),[](unsigned char c){return std::isalnum(c)||c=='_'||c=='-'||c=='.';}))
            throw std::runtime_error("invalid UI resource manifest");
        if(files.count(name))continue;
        auto original=read(name);if(original.empty())continue;
        auto styled=Project(original);if(styled!=original)files.emplace(name,std::move(styled));
    }
    for(auto& file:files)if(file.first.size()>4 && file.first.substr(file.first.size()-4)==".cfg")file.second=Project(std::move(file.second));
    if(Blackout(extrasSettings)) {
        // The main screen is the owner's black wallpaper (media/
        // SAIPELION_DUET2.png, New-UiAssets.ps1); every other screen takes a
        // dark shade of the theme colour, not black (T-796).
        auto wallpaper=read("vrv_ui_black.tga");
        files["vrv_ui_plain.tga"]=ThemeShadeBackground();
        files["vrv_ui_main.tga"]=wallpaper.empty()?files["vrv_ui_plain.tga"]:std::move(wallpaper);
    }
}
} }
