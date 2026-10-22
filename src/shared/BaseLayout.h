#ifndef VRV_BASE_LAYOUT_H__
#define VRV_BASE_LAYOUT_H__
#include "RuntimeAi.h"
#include <cstdint>

namespace vrv { namespace layout {
using namespace vrv::runtime;
inline std::string AipName(const std::string &original,int team) {
    const std::string prefix="vrv_base_"+std::to_string(team)+"_";
    return original.compare(0,prefix.size(),prefix)==0 ? original : prefix+original;
}
inline std::string SiteName(const std::string &odf,int team) {
    uint32_t hash=2166136261u;
    for(unsigned char c:Lower(odf)) {hash^=c;hash*=16777619u;}
    return "vrv_site_"+std::to_string(team)+"_"+std::to_string(hash);
}
inline bool BuildTypeKey(const std::string &key) {
    return key.size()>9 && key.compare(0,9,"buildtype")==0 &&
        std::all_of(key.begin()+9,key.end(),[](unsigned char c){return c>='0'&&c<='9';});
}
inline std::string AipData(const std::string &source) {
    std::string result;bool quoted=false,lineComment=false,block=false;
    for(size_t i=0;i<source.size();++i) {
        const char c=source[i],next=i+1<source.size()?source[i+1]:'\0';
        if(c=='\n') {lineComment=false;result+='\n';continue;}
        if(lineComment) continue;
        if(block) {if(c=='*'&&next=='/') {block=false;++i;result+=' ';}continue;}
        if(!quoted && c=='/' && next=='*') {block=true;++i;result+=' ';continue;}
        if(!quoted && (c==';' || (c=='/'&&next=='/'))) {lineComment=true;continue;}
        if(c=='"') quoted=!quoted;
        result+=c;
    }
    return result;
}
// An AIP read once for all the teams it is projected for (ProjectAips): the
// projected text in pieces, each followed by the site its ODF gives a team
// (none after the last). Read and laid out again for each of 15 teams, the
// 2163 variants took 3.2 s of every mission start.
struct AipEdits {
    struct Piece {std::string text,odf;};
    std::vector<Piece> pieces;
    size_t bytes=0;
};
inline AipEdits PrepareAip(const std::string &original) {
    AipEdits a;const auto lines=Lines(AipData(original));const auto ini=ParseIni(lines);
    // By plan, the build locations it gets: the ODF whose site goes there,
    // none for pathpointscanbemissing.
    std::map<std::string,std::map<std::string,std::string>> edits;
    for(const auto &section:ini) {
        if(section.first.compare(0,4,"plan") || Lower(Unquote(IniValue(ini,section.first,"plantype")))!="basebuildminimums") continue;
        for(const auto &field:section.second) {
            if(!BuildTypeKey(field.first)) continue;
            const auto number=field.first.substr(9),odf=Unquote(field.second);
            if(odf.empty() || !IniValue(ini,section.first,"buildloc"+number).empty()) continue;
            edits[section.first]["buildloc"+number]=odf;
            edits[section.first]["pathpointscanbemissing"]=std::string();
        }
    }
    if(edits.empty()) return a;
    std::string text,current;std::set<std::string> written;
    const auto put=[&](const std::string &key,const std::string &odf) {
        text+=key+" = ";
        if(odf.empty()) text+="true";
        else {a.bytes+=text.size()+32;a.pieces.push_back({std::move(text),odf});text.clear();}
        text+=" // VRV\r\n";
    };
    auto flush=[&]() {const auto section=edits.find(current);if(section!=edits.end())
        for(const auto &field:section->second) if(!written.count(field.first)) put(field.first,field.second);};
    for(const auto &line:lines) {
        const auto section=Section(line);
        if(!section.empty()) {flush();written.clear();current=section;}
        const auto group=edits.find(current);const auto key=Key(line);
        if(group!=edits.end() && group->second.count(key)) {put(key,group->second.at(key));written.insert(key);}
        else if(!Trim(line).empty()) text+=line+"\r\n";
    }
    flush();a.bytes+=text.size();a.pieces.push_back({std::move(text),std::string()});
    return a;
}
inline std::string ProjectAip(const AipEdits &a,int team) {
    std::string result;result.reserve(a.bytes);
    for(const auto &piece:a.pieces) {
        result+=piece.text;
        if(!piece.odf.empty()) {result+='"';result+=SiteName(piece.odf,team);result+='"';}
    }
    return result;
}
inline std::string ProjectAip(const std::string &original,int team) {
    return ProjectAip(PrepareAip(original),team);
}
inline std::vector<int> Teams(const std::string &name) {
    std::smatch match;std::vector<int> teams;
    static const std::regex teamFile(".*[a-z]([0-9]{1,2})_[0123als]\\.aip",std::regex::icase);
    if(std::regex_match(name,match,teamFile)) {
        const int source=std::stoi(match[1].str());
        if(source==6) for(int t=2;t<=5;++t) teams.push_back(t); // FindAIPFile's existing FFA fallback.
        if(source>0 && source<16) teams.push_back(source);
    } else for(int t=1;t<16;++t) teams.push_back(t);
    return teams;
}
inline std::map<std::string,std::string> ProjectAips(const std::map<std::string,std::string> &originals) {
    std::map<std::string,std::string> outputs;size_t bytes=0;
    for(const auto &source:originals) {
        const auto prepared=PrepareAip(source.second);
        if(prepared.pieces.empty()) continue;
        for(int team:Teams(source.first)) {
            const auto name=AipName(source.first,team);if(name.size()>63 || !SafeName(name,".aip")) continue;
            auto text=ProjectAip(prepared,team);
            if(!text.empty()) {
                bytes+=text.size();if(outputs.size()>=4096 || bytes>64*1024*1024) throw std::runtime_error("base AIP output budget exceeded");
                outputs.emplace(name,std::move(text));
            }
        }
    }
    return outputs;
}
struct Site {std::string name,odf;};
inline std::vector<Site> Sites(const std::string &aip,int team) {
    const auto ini=ParseIni(aip);std::map<std::string,std::string> unique;
    const auto prefix="vrv_site_"+std::to_string(team)+"_";

    for(const auto &section:ini) {
        if(Lower(Unquote(IniValue(ini,section.first,"plantype")))!="basebuildminimums") continue;
        for(const auto &field:section.second) {
            if(!BuildTypeKey(field.first)) continue;
            const auto location=Unquote(IniValue(ini,section.first,"buildloc"+field.first.substr(9)));
            if(location.compare(0,prefix.size(),prefix)==0) unique.emplace(location,Unquote(field.second));
        }
    }
    std::vector<Site> result;for(const auto &site:unique) result.push_back({site.first,site.second});return result;
}
enum Role { DEFENSE, FACTORY, ARMORY, TECH, POWER, SERVICE, OTHER };
inline Role BuildingRole(const std::string &root) {
    const auto c=Lower(root);
    if(c=="turret" || c=="turrettank" || c=="shieldtower") return DEFENSE;
    if(c=="factory") return FACTORY;
    if(c=="armory") return ARMORY;
    if(c=="techcenter" || c=="bomberbay") return TECH;
    if(c=="powerplant" || c=="powerlung") return POWER;
    if(c=="servicebay" || c=="supplydepot") return SERVICE;
    return OTHER;
}
struct Offset {float forward,lateral;};
inline Offset Candidate(Role role,int slot,int attempt) {
    static const float lanes[]={0,1,-1,2,-2,3,-3};
    const float lane=lanes[(slot+attempt)%7];
    if(role==DEFENSE) return {140.0f+35.0f*(attempt/7+slot/7),70.0f*lane};
    // The base is laid out again every few seconds and a site keeps clear of
    // the buildings already up, so each copy of a building (five power
    // plants) takes the next candidate: the nearest free spot behind the
    // base, in 60 m steps, sideways before deeper (seen in play: plants
    // spread 180 m out to the flanks and onto the recycler's line, one out
    // in front). A base backed onto a cliff falls back to the flanks beside
    // the recycler, never ahead of its line.
    static const signed char ring[28][2]={{0,0},{0,1},{0,-1},{1,0},{1,1},{1,-1},{0,2},{0,-2},
        {2,0},{1,2},{1,-2},{2,1},{2,-1},{3,0},{2,2},{2,-2},{3,1},{3,-1},{0,3},{0,-3},
        {1,3},{1,-3},{3,2},{3,-2},{2,3},{2,-3},{3,3},{3,-3}};
    const float depth=role==TECH?160.0f:role==POWER?70.0f:role==SERVICE?60.0f:90.0f;
    const float side=role==FACTORY?70.0f:role==ARMORY?-70.0f:role==SERVICE?140.0f:0.0f;
    if(attempt>=28) return {attempt>=32?0.0f:-30.0f,side+90.0f*lanes[1+(attempt-28)%4]};
    return {-depth-60.0f*ring[attempt][0],side+60.0f*ring[attempt][1]};
}
} }
#endif
