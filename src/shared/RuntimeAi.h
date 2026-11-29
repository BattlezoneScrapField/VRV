#ifndef VRV_RUNTIME_AI_H
#define VRV_RUNTIME_AI_H
#include "RuntimeData.h"
#include <set>
#include <functional>

namespace vrv { namespace runtime {
using Ini=std::map<std::string,std::map<std::string,std::string>>;
inline bool SafeOdfName(const std::string& name) {
    if(name.size()<=4 || name.size()>255 || Lower(name.substr(name.size()-4))!=".odf") return false;
    // Installed packs also contain names with spaces and parentheses. They
    // remain leaf resource names; no shell or path interpolation is involved.
    return std::all_of(name.begin(),name.end(),[](unsigned char c){return c>=32 && c!=127 && std::string("<>:\"/\\|?*").find(c)==std::string::npos;});
}
inline Ini ParseIni(const std::vector<std::string>& lines,bool strict=false) {
    Ini result; std::string section;
    for(const auto& line:lines) {
        const auto s=Section(line); if(!s.empty()) {section=s;continue;}
        const auto key=Key(line); if(key.empty()) continue;
        if(strict && result[section].count(key)) throw std::runtime_error("duplicate policy key");
        result[section][key]=Value(line);
    }
    return result;
}
inline Ini ParseIni(const std::string& text,bool strict=false) { return ParseIni(Lines(text),strict); }
inline std::string IniValue(const Ini& ini,const std::string& section,const std::string& key) {
    const auto s=ini.find(section); if(s==ini.end()) return "";
    const auto k=s->second.find(key); return k==s->second.end()?"":k->second;
}
inline std::string Unquote(std::string value) {
    if(value.size()>=2 && value.front()=='"' && value.back()=='"') value=value.substr(1,value.size()-2);
    return value;
}
inline std::string RootClass(const std::map<std::string,Ini>& source,std::string name) {
    std::set<std::string> seen;
    for(int depth=0;depth<8;++depth) {
        if(!seen.insert(name).second) return "";
        const auto it=source.find(name); if(it==source.end()) return "";
        auto label=Lower(Unquote(IniValue(it->second,"gameobjectclass","classlabel")));
        if(label.empty()) return "";
        if(!source.count(label)) return label;
        name=std::move(label);
    }
    return "";
}
inline std::string InheritedIniValue(const std::map<std::string,Ini>& source,std::string name,
    const std::string& section,const std::string& key) {
    std::set<std::string> seen;
    for(int depth=0;depth<8;++depth) {
        if(!seen.insert(name).second) return "";
        const auto file=source.find(name); if(file==source.end()) return "";
        const auto value=IniValue(file->second,section,key);
        if(!value.empty()) return value;
        name=Lower(Unquote(IniValue(file->second,"gameobjectclass","classlabel")));
    }
    return "";
}
// Loose Workshop files frequently inherit stock ODFs that exist only in game
// archives. Complete that ancestry through the engine VFS before classifying
// units; filesystem enumeration alone cannot discover those base classes.
inline void CompleteAiOriginals(std::map<std::string,std::string>& originals,
    const std::function<std::string(const std::string&)>& read) {
    std::vector<std::string> pending;
    size_t bytes=0;
    for(const auto& file:originals) {pending.push_back(file.first);bytes+=file.second.size();}
    for(size_t i=0;i<pending.size();++i) {
        const auto ini=ParseIni(originals.at(pending[i]));
        auto parent=Lower(Unquote(IniValue(ini,"gameobjectclass","classlabel")));
        if(parent.empty()) continue;
        if(parent.size()<4 || parent.substr(parent.size()-4)!=".odf") parent+=".odf";
        if(!SafeOdfName(parent) || originals.count(parent)) continue;
        auto text=read(parent);
        if(text.empty()) continue; // Native engine class, not an inherited ODF.
        bytes+=text.size();
        if(originals.size()>=32768 || bytes>64*1024*1024) throw std::runtime_error("AI ancestry budget exceeded");
        originals.emplace(parent,std::move(text));
        pending.push_back(parent);
    }
}
inline bool IsMortarBikeTask(const std::string& value) {
    const auto task=Lower(Unquote(value));
    return task=="mortarbikeattack" || task=="mortarbikesubattack";
}

inline std::map<std::string,std::string> ProjectAi(const std::map<std::string,std::string>& originals,const std::string& policyText) {
    const auto policy=ParseIni(policyText,true);
    if(IniValue(policy,"vrvaipolicy","version")!="1") throw std::runtime_error("unsupported AI policy version");
    // The APC trail groups are optional: a policy written before them is
    // still complete, it just carries no APC profile.
    for(const auto* group:{"class.combat","class.scavenger","class.service","class.turret","class.quiet","plainprocesses",
                          "craft.combat","craft.scavenger","craft.service","craft.turret","quiet","commander"})
        if(!policy.count(group) || policy.at(group).empty()) throw std::runtime_error("incomplete AI policy");
    if(originals.size()>32768) throw std::runtime_error("too many AI source files");
    size_t bytes=0;
    std::map<std::string,Ini> source;
    for(const auto& file:originals) {
        if(!SafeOdfName(file.first)) throw std::runtime_error("invalid AI source name");
        bytes+=file.second.size(); if(bytes>64*1024*1024) throw std::runtime_error("AI source data too large");
        if(!source.emplace(Lower(file.first.substr(0,file.first.size()-4)),ParseIni(file.second)).second) throw std::runtime_error("duplicate AI source name");
    }
    const auto member=[&](const std::string& group,const std::string& value){
        const auto it=policy.find(group); return it!=policy.end() && it->second.count(value)!=0;};
    std::map<std::string,std::string> output;
    size_t outputBytes=0;
    const auto store=[&](const std::string& name,std::string text) {
        outputBytes+=text.size();
        if(output.size()>=4096 || outputBytes>64*1024*1024) throw std::runtime_error("AI output budget exceeded");
        if(!output.emplace(name,std::move(text)).second) throw std::runtime_error("duplicate AI output");
    };
    for(const auto& file:originals) {
        const auto name=Lower(file.first.substr(0,file.first.size()-4));
        const auto& ini=source.at(name);
        const auto label=Lower(Unquote(IniValue(ini,"gameobjectclass","classlabel"))), root=RootClass(source,name);
        const bool combat=member("class.combat",root), scav=member("class.scavenger",root), service=member("class.service",root), turret=member("class.turret",root);
        const bool apc=member("class.apc",root);
        // APC Air Raid (Hunt) is optional too: an older policy has no group.
        const bool apcOrders=apc && policy.count("craft.apcorders");
        const bool quiet=member("class.quiet",root), hunt=combat||scav||service||turret||apcOrders;
        if(!hunt && !quiet && !apc) continue;
        auto lines=Lines(file.second);
        std::map<std::string,std::string> craft,object;
        if(!source.count(label)) {
            const auto profile=combat?"craft.combat":scav?"craft.scavenger":service?"craft.service":turret?"craft.turret":"";
            if(*profile) craft=policy.at(profile);
            if(apcOrders) for(const auto& entry:policy.at("craft.apcorders")) craft[entry.first]=entry.second;
            if(quiet) for(const auto& entry:policy.at("quiet")) craft[entry.first]=entry.second;
        } else {
            const auto canHunt=Lower(Unquote(IniValue(ini,"craftclass","canhunt")));
            if(hunt && !canHunt.empty() && (canHunt[0]=='0'||canHunt[0]=='f'||canHunt[0]=='n')) craft["canhunt"]="1";
            // MPI may already have cached the base prototype. Every derived
            // unit needs explicit quiet fields, even if it inherited all voices.
            if(quiet) for(const auto& entry:policy.at("quiet")) craft[entry.first]=entry.second;
            // The same goes for the weapon mask the mission DLL picks (T-648):
            // a variant may also set the key itself.
            if(combat||turret) {
                const auto& own=policy.at(combat?"craft.combat":"craft.turret");
                const auto select=own.find("useselectweapon");
                if(select!=own.end()) craft[select->first]=select->second;
            }
        }
        // MortarBikeAttack and its subtask need the native selected weapon to aim.
        if(combat && (IsMortarBikeTask(InheritedIniValue(source,name,"craftclass","attacktask")) ||
                      IsMortarBikeTask(InheritedIniValue(source,name,"craftclass","subattacktask"))))
            craft["useselectweapon"]="true";
        if(combat) for(const auto* key:{"ainame","ainame2"}) {
            if(member("plainprocesses",Lower(Unquote(IniValue(ini,"gameobjectclass",key))))) object[key]="\"AttachWingman\"";
        }
        // The flying APC's own trail: effect fields live in [GameObjectClass].
        // A policy from before the APC profile simply has no trail.
        if(apc && policy.count("craft.apc"))
            for(const auto& entry:policy.at("craft.apc")) object[entry.first]=entry.second;
        if(craft.empty() && object.empty()) continue;
        // Preserve current dependency voice names before replacing order reports.
        if(quiet) for(const auto& entry:policy.at("quiet")) {
            const auto value=InheritedIniValue(source,name,"craftclass",entry.first);
            if(!Unquote(value).empty()) Set(lines,"vrvradio",entry.first,value);
        }
        for(const auto& entry:object) Set(lines,"gameobjectclass",entry.first,entry.second);
        for(const auto& entry:craft) Set(lines,"craftclass",entry.first,entry.second);
        store(Lower(file.first),Join(lines));
    }
    const std::regex scout("^([a-z])vscout(_[a-z0-9]+)?$");
    for(const auto& file:source) {
        std::smatch match;
        if(!std::regex_match(file.first,match,scout) || !member("class.combat",RootClass(source,file.first))) continue;
        const std::string commander=match[1].str()+"vcmdr"+match[2].str();
        if(source.count(commander)) continue;
        std::vector<std::string> lines={"[GameObjectClass]","classLabel = \""+file.first+"\"","unitName = \"Commander\"","aiName = \"AttachWingman\"","aiName2 = \"AttachWingman\"","[CraftClass]"};
        for(const auto& entry:policy.at("commander")) lines.push_back(entry.first+" = "+entry.second);
        store(commander+".odf",Join(lines));
    }
    return output;
}
// Cached MPI prototypes can retain their original command sound names. Shadow
// those resources with silence; retain the original bytes under private aliases
// for UnitRadio's explicit player acknowledgements. Outputs stay local at runtime.
inline std::map<std::string,std::string> ProjectRadio(const std::map<std::string,std::string>& odfs,
    const std::string& quiet,const std::function<std::string(const std::string&)>& read) {
    if(quiet.size()<44 || quiet.substr(0,4)!="RIFF") throw std::runtime_error("invalid quiet radio wave");
    std::set<std::string> names;
    for(const auto& file:odfs) {
        if(!SafeOdfName(file.first)) continue;
        const auto ini=ParseIni(file.second);
        const auto section=ini.find("vrvradio");
        if(section==ini.end()) continue;
        for(const auto& entry:section->second) {
            const auto name=Lower(Unquote(entry.second));
            if(name.size()<5 || name.size()>64 || name.substr(name.size()-4)!=".wav" || name=="vrv_quiet.wav") continue;
            if(!std::all_of(name.begin(),name.end(),[](unsigned char c){return std::isalnum(c)||c=='_'||c=='-'||c=='.';})) continue;
            if(name.find("..")!=name.npos || name.compare(0,10,"vrv_voice_")==0) continue;
            names.insert(name);
        }
    }
    std::map<std::string,std::string> output;
    size_t total=0;
    for(const auto& name:names) {
        auto bytes=read(name);
        if(bytes.empty()) continue;
        total+=bytes.size()+quiet.size();
        if(total>32*1024*1024 || output.size()>=2048) throw std::runtime_error("radio resource budget exceeded");
        output.emplace("vrv_voice_"+name,std::move(bytes));
        output.emplace(name,quiet);
    }
    return output;
}
} }
#endif
