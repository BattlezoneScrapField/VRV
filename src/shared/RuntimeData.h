#ifndef VRV_RUNTIME_DATA_H
#define VRV_RUNTIME_DATA_H
#include "HudTuner.h"

// Text-only projection of VRV edits onto installed originals. No engine or OS API.
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <functional>
#include <map>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace vrv { namespace runtime {
constexpr size_t MaxFileBytes = 4 * 1024 * 1024;
inline std::string Trim(const std::string& s) {
    const auto first = s.find_first_not_of(" \t\r\n");
    return first == s.npos ? "" : s.substr(first, s.find_last_not_of(" \t\r\n") - first + 1);
}
inline std::string Lower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}
inline bool SafeName(const std::string& name, const std::string& suffix) {
    if (name.size() <= suffix.size() || name.size() > 128 || name.substr(name.size()-suffix.size()) != suffix) return false;
    return std::all_of(name.begin(), name.end(), [](unsigned char c) {
        return std::isalnum(c) || c == '_' || c == '-' || c == '.';
    }) && name.find("..") == name.npos;
}
inline std::vector<std::string> Lines(const std::string& text) {
    if (text.size() > MaxFileBytes || text.find('\0') != text.npos) throw std::runtime_error("invalid text input");
    std::vector<std::string> lines;
    std::istringstream stream(text);
    for (std::string line; std::getline(stream, line);) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        lines.push_back(line);
    }
    return lines;
}
inline std::string Join(const std::vector<std::string>& lines) {
    std::string text;
    for (const auto& line : lines) { text += line; text += "\r\n"; }
    if (text.size() > MaxFileBytes) throw std::runtime_error("projected file too large");
    return text;
}
inline std::string Bounded(std::string text) {
    if(text.size()>MaxFileBytes || text.find('\0')!=text.npos) throw std::runtime_error("invalid projected text");
    return text;
}
inline std::string Section(const std::string& line) {
    const auto t = Trim(line);
    if(t.size()>2 && t[0]=='[') {
        const auto end=t.find(']');
        if(end!=t.npos) {
            const auto tail=Trim(t.substr(end+1));
            if(tail.empty() || tail[0]==';' || tail.compare(0,2,"//")==0) return Lower(Trim(t.substr(1,end-1)));
        }
    }
    return "";
}
inline std::string Key(const std::string& line) {
    const auto at = line.find('=');
    const auto key = at == line.npos ? "" : Lower(Trim(line.substr(0,at)));
    if (key.empty() || !std::all_of(key.begin(),key.end(),[](unsigned char c){return std::isalnum(c)||c=='_';})) return "";
    return key;
}
// Comments inside quoted values remain data.
inline std::string Value(const std::string& line) {
    auto value = Trim(line.substr(line.find('=')+1));
    bool quote = false;
    for (size_t i=0; i<value.size(); ++i) {
        if (value[i]=='"') quote=!quote;
        if (!quote && (value[i]==';' || (value[i]=='/' && i+1<value.size() && value[i+1]=='/'))) { value.resize(i); break; }
    }
    return Trim(value);
}
inline std::string Get(const std::vector<std::string>& lines, const std::string& section, const std::string& key) {
    std::string current, result;
    for (const auto& line : lines) {
        const auto s=Section(line); if (!s.empty()) { current=s; continue; }
        if (current==section && Key(line)==key) result=Value(line);
    }
    return result;
}
inline void Set(std::vector<std::string>& lines, const std::string& section, const std::string& key, const std::string& value) {
    const auto targetSection=Lower(section), targetKey=Lower(key);
    std::string current;
    size_t end=lines.size(); bool sectionSeen=false, replaced=false;
    for (size_t i=0;i<lines.size();++i) {
        const auto s=Section(lines[i]);
        if (!s.empty()) {
            if (current==targetSection) end=i;
            current=s; if (s==targetSection) sectionSeen=true;
        } else if (current==targetSection && Key(lines[i])==targetKey) {
            lines[i]=key+" = "+value+" // VRV"; replaced=true;
        }
    }
    if (replaced) return;
    if (!sectionSeen) { lines.push_back("["+section+"]"); end=lines.size(); }
    else if (current==targetSection) end=lines.size();
    lines.insert(lines.begin()+end,key+" = "+value+" // VRV");
}
inline std::vector<std::string> WithoutBuildGroups(const std::string& text) {
    const auto lines=Lines(text);
    std::vector<std::string> kept;
    std::string current;
    for(const auto& line:lines) {
        const auto section=Section(line);
        if(!section.empty()) {
            current=section;
            if(current.rfind("buildgroup",0)==0)continue;
        }
        if(current.rfind("buildgroup",0)!=0)kept.push_back(line);
    }
    return kept;
}
inline std::string ProjectOdf(const std::string& original, const std::string& recipe, bool stripBuildGroups=false) {
    auto lines=stripBuildGroups?WithoutBuildGroups(original):Lines(original);
    std::string section; std::map<std::string,std::string> edits;
    std::map<std::string,std::vector<std::string>> groups;
    // Remember before replacing the source radio reports.
    for (const auto& line : Lines(recipe)) {
        const auto s=Section(line); if (!s.empty()) {
            section=s;
            if (s!="vrvrecipe" && s.compare(0,4,"set.")!=0 && s!="remember.craftclass" &&
                s.compare(0,11,"buildgroup.")!=0) throw std::runtime_error("unknown recipe section");
            continue;
        }
        const auto k=Key(line); if (k.empty()) { if (!Trim(line).empty()) throw std::runtime_error("invalid recipe line"); continue; }
        if (section.compare(0,11,"buildgroup.")==0) {
            groups[section].push_back(k+" = "+Value(line));
            continue;
        }
        if (!edits.emplace(section+"/"+k,Value(line)).second) throw std::runtime_error("duplicate recipe key");
    }
    const auto source=edits.find("vrvrecipe/source");
    if (source==edits.end() || !SafeName(source->second,".odf")) throw std::runtime_error("invalid recipe source");
    for (const auto& edit : edits) {
        const auto slash=edit.first.find('/');
        if (edit.first.substr(0,slash)!="remember.craftclass") continue;
        const auto key=edit.first.substr(slash+1), value=Get(lines,"craftclass",key);
        if (!value.empty()) Set(lines,"vrvradio",key,value);
    }
    for (const auto& edit : edits) {
        const auto slash=edit.first.find('/'); const auto group=edit.first.substr(0,slash);
        if (group.compare(0,4,"set.")==0) Set(lines,group.substr(4),edit.first.substr(slash+1),edit.second);
    }
    lines.erase(std::remove_if(lines.begin(),lines.end(),[](const std::string& line) {
        const auto section=Section(line);
        return section.rfind("buildgroup",0)==0;
    }),lines.end());
    for (const auto& group : groups) {
        const auto& suffix=group.first.substr(11);
        // Section() lowercases recipe names; restore the engine's canonical
        // [BuildGroupN] spelling when the suffix itself names a build group.
        const std::string header="["+(suffix.compare(0,10,"buildgroup")==0 ?
            std::string("BuildGroup")+suffix.substr(10) : suffix)+"]";
        lines.push_back(header);
        for(const auto& line:group.second) lines.push_back(line+" // VRV");
    }
    return Join(lines);
}
// Hadean factory (T-985, SRC-862): produce top-level build groups 1..9 so
// slots 6 and 7 are Hedoux submenus (1 normal, 2 upgraded). The unit that was
// in slot 10 (the engine's key 0) becomes slot 9; the old slot 9 moves into
// the slot 7 group, leaving key 0 free for AutoBuild. Pure and deterministic:
// the same installed ODFs give every network peer the same menu.
inline std::string TrimQuotes(const std::string& v) { auto s=Trim(v); if(s.size()>1 && s.front()=='"' && s.back()=='"') s=s.substr(1,s.size()-2); return Lower(s); }
inline int ProjectHadeanFactories(const std::map<std::string,std::string>& originals,
    std::map<std::string,std::string>& projected) {
    std::map<std::string,const std::string*> byLower;
    for(const auto& source:originals) byLower.emplace(Lower(source.first),&source.second);
    const auto isFactory=[&](const std::vector<std::string>& own) {
        std::string label=TrimQuotes(Get(own,"gameobjectclass","classlabel"));
        for(int depth=0;depth<8 && !label.empty();++depth) {
            if(label=="factory") return true;
            const auto parent=byLower.find(label+".odf");
            if(parent==byLower.end()) break;
            label=TrimQuotes(Get(Lines(*parent->second),"gameobjectclass","classlabel"));
        }
        return false;
    };
    int files=0;
    for(const auto& source:originals) {
        const auto& name=source.first;
        const auto lower=Lower(name);
        if(lower.size()<9 || lower.compare(lower.size()-4,4,".odf")!=0) continue;
        const auto stem=lower.substr(0,lower.size()-4);
        if(stem.compare(0,6,"ebfact")!=0 || stem.find("cpu")!=std::string::npos) continue;
        const auto at=projected.find(name);
        const auto& text=at!=projected.end()?at->second:source.second;
        auto data=Lines(source.second);
        if(!isFactory(data)) continue;
        const bool mega=stem.compare(0,7,"ebfact2")==0 || stem.compare(0,7,"ebfact4")==0;
        std::string item[11];
        for(int n=1;n<=10;++n) {
            char key[32]="";sprintf_s(key,"builditem%d",n);
            item[n]=TrimQuotes(Get(data,"factoryclass",key));
        }
        if(item[6].empty() && item[7].empty()) continue;
        const auto upgraded=[&](const std::string& normal)->std::string {
            std::string base=normal,suffix;
            if(base.size()>4 && base.compare(base.size()-4,4,"_vsr")==0) {
                suffix="_vsr";base.resize(base.size()-4);
            }
            std::string mapped;
            if(mega) {
                if(base=="evatanku" || base=="evatanks") mapped="evatanks";
            } else {
                if(base=="evatankl" || base=="evatank") mapped="evatanku";
                else if(base=="evatanks") mapped="evatanks";
            }
            return mapped.empty()?std::string():mapped+suffix;
        };
        std::string recipe="[VRVRecipe]\nsource="+lower+"\n";
        auto group=[&](int n,const char* label,const std::string& a,const std::string& b,const std::string& c) {
            recipe+=std::string("[BuildGroup.BuildGroup")+std::to_string(n)+"]\nbuildLabel=\""+label+"\"\n";
            recipe+="buildItem1="+a+"\n";
            if(!b.empty()) recipe+="buildItem2="+b+"\n";
            if(!c.empty()) recipe+="buildItem3="+c+"\n";
        };
        for(int n=1;n<=5;++n) {
            if(item[n].empty()) continue;
            std::string label=std::to_string(n);
            recipe+="[BuildGroup.BuildGroup"+label+"]\nbuildLabel=\""+label+"\"\nbuildItem1="+item[n]+"\n";
        }
        const auto up6=upgraded(item[6]);
        const auto upgraded6=(up6.empty() || !byLower.count(up6+".odf") || up6==item[6])?"":up6;
        if(!item[6].empty()) group(6,"Hedoux",item[6],upgraded6,"");
        const auto up7=upgraded(item[7]);
        const auto upgraded7=(up7.empty() || !byLower.count(up7+".odf") || up7==item[7])?"":up7;
        if(!item[7].empty()) group(7,"Hedoux",item[7],upgraded7,!item[9].empty()?item[9]:"");
        if(!item[8].empty()) group(8,"8",item[8],"","");
        if(!item[10].empty()) group(9,"9",item[10],"","");
        else if(!item[9].empty()) group(9,"9",item[9],"","");
        recipe+="[Set.FactoryClass]\nbuildItem6=\"\"\nbuildItem7=\"\"\nbuildItem8=\"\"\nbuildItem9=\"\"\nbuildItem10=\"\"\n";
        projected[name]=ProjectOdf(text,recipe,true);
        ++files;
    }
    return files;
}
// T-986: let constructors deploy where the terrain preview is green. The
// engine's extra build-zone clearance check rejects such spots from the
// native command panel even when the ground is buildable; the ODF key
// DoExtraBuildzoneCheck=false disables that extra check. Only deployable
// craft with a build list are touched, and only the installed ODFs decide.
inline std::string AudioValue(const std::string& value) {
    const auto unquoted=TrimQuotes(value);
    if(unquoted.empty())return {};
    return SafeName(unquoted,".wav")?unquoted:std::string();
}
inline int ProjectWeaponAudio(const std::map<std::string,std::string>& originals,
    std::map<std::string,std::string>& projected,const std::function<std::string(const std::string&)>& read) {
    std::map<std::string,const std::string*> byLower;
    for(const auto& source:originals) byLower.emplace(Lower(source.first),&source.second);
    std::map<std::string,std::string> files, cached;
    const auto text=[&](const std::string& name)->const std::string& {
        const auto lower=Lower(name);
        const auto own=byLower.find(lower);
        if(own!=byLower.end())return *own->second;
        const auto made=projected.find(name);
        if(made!=projected.end())return made->second;
        const auto madeLower=projected.find(lower);
        if(madeLower!=projected.end())return madeLower->second;
        const auto hit=cached.find(lower);
        if(hit!=cached.end())return hit->second;
        return cached.emplace(lower,read?read(lower):std::string()).first->second;
    };
    const auto inherited=[&](std::string name,const char* section,const char* key) {
        for(int depth=0;depth<8 && !name.empty();++depth) {
            const auto& body=text(name);
            if(body.empty())break;
            const auto lines=Lines(body);
            const auto value=TrimQuotes(Get(lines,section,key));
            if(!value.empty())return value;
            auto parent=TrimQuotes(Get(lines,section,"classlabel"));
            if(parent.empty())break;
            if(parent.size()<4 || parent.compare(parent.size()-4,4,".odf"))parent+=".odf";
            if(!SafeName(parent,".odf") || Lower(parent)==Lower(name) || text(parent).empty())break;
            name=parent;
        }
        return std::string();
    };
    const auto wave=[&](const std::string& raw)->std::string {
        const auto name=AudioValue(raw);
        if(name.empty())return {};
        if(name.compare(0,10,"vrv_audio_")==0) {
            return (projected.count(name) || files.count(name))?name:std::string();
        }
        const auto alias="vrv_audio_"+name;
        if(!SafeName(alias,".wav"))return {};
        // An alias once projected is stable: a repeat reads no file again and
        // never overwrites a name this projection does not own.
        if(projected.count(alias) || files.count(alias))return alias;
        auto bytes=read?read(name):std::string();
        if(bytes.size()<12 || bytes.compare(0,4,"RIFF") || bytes.compare(8,4,"WAVE"))return {};
        if(bytes.size()>MaxFileBytes)throw std::runtime_error("weapon audio too large");
        files.emplace(alias,std::move(bytes));
        return alias;
    };
    for(const auto& source:originals) {
        const auto prepared=files.find(source.first);
        const auto existing=projected.find(source.first);
        const auto& baseText=prepared!=files.end()?prepared->second:(existing!=projected.end()?existing->second:source.second);
        auto dataLines=Lines(baseText);
        if(Get(dataLines,"weaponclass","classlabel").empty())continue;
        const auto fire=wave(inherited(source.first,"weaponclass","firesound"));
        if(fire.empty())continue;
        Set(dataLines,"weaponclass","firesound","\""+fire+"\"");
        files[source.first]=Join(dataLines);
    }
    for(auto& file:files)projected[file.first]=std::move(file.second);
    return static_cast<int>(files.size());
}
inline int ProjectDeployZone(const std::map<std::string,std::string>& originals,
    std::map<std::string,std::string>& projected) {
    std::map<std::string,const std::string*> byLower;
    for(const auto& source:originals) byLower.emplace(Lower(source.first),&source.second);
    const auto resolveKind=[&](const std::vector<std::string>& own) -> int {
        // 1 = DeployBuildingClass (tracked deployable/recycler/scavenger, engine RVA 0x149638),
        // 2 = DeployBuildingHClass (hover deployable/recyclerH/scavengerH, engine RVA 0xbf2d8),
        // 3 = ConstructionRig / ConstructionRigT.
        if(!Get(own,"deploybuildinghclass","deployname").empty()) return 2;
        if(!Get(own,"deploybuildingclass","deployname").empty()) return 1;
        if(!Get(own,"constructionrigclass","builditem1").empty()) return 3;
        std::string label=TrimQuotes(Get(own,"gameobjectclass","classlabel"));
        for(int depth=0;depth<8 && !label.empty();++depth) {
            if(label=="deploybuildingh" || label=="recyclervehicleh" || label=="scavengerh") return 2;
            if(label=="deploybuilding" || label=="recyclervehicle" || label=="scavenger") return 1;
            if(label=="constructionrig" || label=="constructionrigt") return 3;
            const auto parent=byLower.find(label+".odf");
            if(parent==byLower.end()) break;
            const auto plines=Lines(*parent->second);
            if(!Get(plines,"deploybuildinghclass","deployname").empty()) return 2;
            if(!Get(plines,"deploybuildingclass","deployname").empty()) return 1;
            if(!Get(plines,"constructionrigclass","builditem1").empty()) return 3;
            label=TrimQuotes(Get(plines,"gameobjectclass","classlabel"));
        }
        return 0;
    };
    int files=0;
    for(const auto& source:originals) {
        const auto& name=source.first;
        const auto lower=Lower(name);
        if(lower.size()<5 || lower.compare(lower.size()-4,4,".odf")!=0) continue;
        const auto at=projected.find(name);
        const auto text=at!=projected.end()?at->second:source.second;
        auto lines=Lines(text);
        const int kind=resolveKind(lines);
        if(!kind) continue;
        const char* section=(kind==2)?"DeployBuildingHClass":"DeployBuildingClass";
        Set(lines,section,"DoExtraBuildzoneCheck","false");
        projected[name]=Join(lines);
        ++files;
    }
    return files;
}
// GBD BZCC 2.0.200 deterministic ODF fixes projected cleanly onto stock/installed ODFs.
// Identical on every peer in SP and MPI; only repairs verified stock typos/omissions.
inline int ProjectGbd200Fixes(const std::map<std::string,std::string>& originals,
    std::map<std::string,std::string>& projected) {
    int files=0;
    auto editFile=[&](const char* targetLower,const std::function<bool(std::vector<std::string>&)>& fn) {
        for(const auto& source:originals) {
            if(Lower(source.first)!=targetLower) continue;
            const auto at=projected.find(source.first);
            auto lines=Lines(at!=projected.end()?at->second:source.second);
            if(fn(lines)) {
                projected[source.first]=Join(lines);
                ++files;
            }
            break;
        }
    };
    // 1. Assault Rocket Bomb (rktbomb_a.odf): typo damageValue(S) = 80 -> 800.
    editFile("rktbomb_a.odf",[](std::vector<std::string>& lines) {
        std::string cur;
        bool changed=false;
        for(auto& line:lines) {
            const auto sec=Section(line);
            if(!sec.empty()) { cur=sec; continue; }
            if(cur!="ordnanceclass") continue;
            const auto eq=line.find('=');
            if(eq==line.npos) continue;
            if(Lower(Trim(line.substr(0,eq)))=="damagevalue(s)" && Value(line)=="80") {
                line="damageValue(S) = 800 // VRV";
                changed=true;
            }
        }
        return changed;
    });
    // 2. Assault Lightning (gbolt_a.odf): typo wpnName = "Lighting" -> "Lightning".
    editFile("gbolt_a.odf",[](std::vector<std::string>& lines) {
        if(TrimQuotes(Get(lines,"weaponclass","wpnname"))!="lighting") return false;
        Set(lines,"WeaponClass","wpnName","\"Lightning\"");
        return true;
    });
    // 3. Day Wrecker powerup (apwrck.odf): missing requireText1 = "Build Armory".
    editFile("apwrck.odf",[](std::vector<std::string>& lines) {
        if(TrimQuotes(Get(lines,"gameobjectclass","requirename1"))!="ibarmo" ||
           !Get(lines,"gameobjectclass","requiretext1").empty()) return false;
        Set(lines,"GameObjectClass","requireText1","\"Build Armory\"");
        return true;
    });
    // 4. Scion Recycler building (fbrecy.odf): typo provideNeme4 -> provideName4.
    editFile("fbrecy.odf",[](std::vector<std::string>& lines) {
        const auto misspelled=Get(lines,"gameobjectclass","provideneme4");
        if(misspelled.empty()) return false;
        const bool alreadyCorrected=!Get(lines,"gameobjectclass","providename4").empty();
        std::string cur;
        lines.erase(std::remove_if(lines.begin(),lines.end(),[&](const std::string& line) {
            const auto sec=Section(line);
            if(!sec.empty()) cur=sec;
            return cur=="gameobjectclass" && Key(line)=="provideneme4";
        }),lines.end());
        if(!alreadyCorrected) Set(lines,"GameObjectClass","provideName4",misspelled);
        return true;
    });
    // 5. ISDF Turret (ivturr.odf): missing subAttackClass = "ADS" (matching fvturr.odf).
    editFile("ivturr.odf",[](std::vector<std::string>& lines) {
        if(!Get(lines,"craftclass","subattackclass").empty()) return false;
        Set(lines,"CraftClass","subAttackClass","\"ADS\"");
        return true;
    });
    // 6. Scion Constructor (fvcons.odf): missing stepSound = "conswalk.wav" (matching ivcons.odf).
    editFile("fvcons.odf",[](std::vector<std::string>& lines) {
        if(!Get(lines,"constructionrigclass","stepsound").empty()) return false;
        Set(lines,"ConstructionRigClass","stepSound","\"conswalk.wav\"");
        return true;
    });
    // 7. ISDF Recycler building (ibrecy.odf): missing deployedMsg VO (matching fbrecy.odf).
    editFile("ibrecy.odf",[](std::vector<std::string>& lines) {
        if(!Get(lines,"factoryclass","deployedmsg").empty()) return false;
        Set(lines,"FactoryClass","deployedMsg","\"ivrecydeploy.wav\"");
        return true;
    });
    // 8. ISDF Wall Gun Tower (ibgtoww1.odf): CanBailout = false (matching ibgtow.odf, fixes FlagFort).
    editFile("ibgtoww1.odf",[](std::vector<std::string>& lines) {
        if(!Get(lines,"craftclass","canbailout").empty()) return false;
        Set(lines,"CraftClass","CanBailout","false");
        return true;
    });
    // 9. Pummel flash FX (gpummel_c.odf): renderCount = 6 with only 2 renderName entries -> 2.
    editFile("gpummel_c.odf",[](std::vector<std::string>& lines) {
        if(Get(lines,"flash","rendercount")!="6" || !Get(lines,"flash","rendername3").empty()) return false;
        Set(lines,"Flash","renderCount","2");
        return true;
    });
    // 10. Flamethrower ordnance (flame.odf): missing closing quote on renderName = "flame.render.
    editFile("flame.odf",[](std::vector<std::string>& lines) {
        if(Get(lines,"ordnanceclass","rendername")!="\"flame.render") return false;
        Set(lines,"OrdnanceClass","renderName","\"flame.render\"");
        return true;
    });
    return files;
}
inline size_t ClosingBrace(const std::string& text, size_t open);

// GBD 2.0.200 UI CFG fixes: MP Escape RecentChat readability (NOSELECTION) & Load Delete OUTLINE.
inline std::string ProjectNoPauseGame(const std::string& original) {
    auto text=Join(Lines(original));
    const auto chat=text.find("CreateControl(\"RecentChat\", \"LISTBOX\")");
    if(chat==text.npos) return Bounded(std::move(text));
    const auto open=text.find('{',chat);
    if(open==text.npos) return Bounded(std::move(text));
    const auto close=ClosingBrace(text,open);
    const std::string block=text.substr(open,close-open);
    if(block.find("NOSELECTION")!=std::string::npos) return Bounded(std::move(text));
    const std::string style="Style(\"AUTOSCROLL\", \"VSLIDER\");";
    const auto pos=text.find(style,open);
    if(pos!=text.npos && pos<close)
        text.replace(pos,style.size(),"Style(\"AUTOSCROLL\", \"VSLIDER\", \"NOSELECTION\"); // VRV");
    return Bounded(std::move(text));
}
inline std::string ProjectEscapeLoad(const std::string& original) {
    auto text=Join(Lines(original));
    const auto del=text.find("CreateControl(\"Delete\", \"BUTTON\")");
    if(del==text.npos) return Bounded(std::move(text));
    const auto open=text.find('{',del);
    if(open==text.npos) return Bounded(std::move(text));
    const auto close=ClosingBrace(text,open);
    const std::string block=text.substr(open,close-open);
    if(block.find("OUTLINE")!=std::string::npos) return Bounded(std::move(text));
    const std::string style="Style(\"ROLLOVER\");";
    const auto pos=text.find(style,open);
    if(pos!=text.npos && pos<close)
        text.replace(pos,style.size(),"Style(\"ROLLOVER\", \"OUTLINE\"); // VRV");
    return Bounded(std::move(text));
}
inline std::string RecipeSource(const std::string& recipe) {
    const auto source=Get(Lines(recipe),"vrvrecipe","source");
    if (!SafeName(source,".odf")) throw std::runtime_error("invalid recipe source");
    return source;
}
inline std::string ProjectKeys(const std::string& original, const std::string& additions) {
    auto lines=Lines(original);
    const auto at=std::find_if(lines.begin(),lines.end(),[](const std::string& line){return line.find("// VRV key bindings")==0;});
    lines.erase(at,lines.end());
    lines.erase(std::remove_if(lines.begin(),lines.end(),[](const std::string& line){
        return line.find("+shift F5")!=std::string::npos && line.find("view.interface")!=std::string::npos;
    }),lines.end());
    return Bounded(Join(lines)+additions);
}
// Match a block without counting quoted/commented braces.
inline size_t ClosingBrace(const std::string& text, size_t open) {
    int depth=0; bool quote=false, comment=false;
    for (size_t i=open;i<text.size();++i) {
        const char c=text[i];
        if (comment) { if(c=='\n') comment=false; continue; }
        if(c=='"') { quote=!quote; continue; }
        if(quote) continue;
        if(c=='/' && i+1<text.size() && text[i+1]=='/') { comment=true; ++i; continue; }
        if(c=='{') ++depth;
        if(c=='}' && --depth==0) return i;
    }
    throw std::runtime_error("unclosed UI event");
}
// A block's own two numbers of Pos or Size: those before its first child.
inline bool OwnPair(const std::string& text, size_t open, const char* call, int& a, int& b) {
    const size_t close=ClosingBrace(text,open), child=text.find("CreateControl(",open);
    const std::string own=text.substr(open,(child<close?child:close)-open);
    std::smatch match;
    if(!std::regex_search(own,match,std::regex(std::string(call)+R"vrv(\(\s*(-?\d+)\s*,\s*(-?\d+)\s*\))vrv"))) return false;
    a=std::stoi(match[1].str()); b=std::stoi(match[2].str());
    return true;
}
// The brace that opens the one block the pattern starts, or npos.
inline size_t OnlyBlock(const std::string& text, const std::string& pattern, size_t from=0, size_t to=std::string::npos) {
    const std::regex start(pattern);
    const auto first=text.begin()+static_cast<std::ptrdiff_t>(from), last=to==std::string::npos?text.end():text.begin()+static_cast<std::ptrdiff_t>(to);
    if(std::distance(std::sregex_iterator(first,last,start),std::sregex_iterator())!=1) return std::string::npos;
    std::smatch match; std::regex_search(first,last,match,start);
    return from+static_cast<size_t>(match.position()+match.length()-1);
}

// The engine has already created the base bar when the mission recipe loads.
inline std::string SatelliteBaseButton(const std::string& text) {
    const auto panel=OnlyBlock(text,R"vrv(CreateControl\("BasePanel",\s*"STATIC"\)\s*\{)vrv");
    if(panel==text.npos)return {};
    const auto end=ClosingBrace(text,panel);
    const auto slot=[&](const char* name) {
        return OnlyBlock(text,std::string("CreateControl\\(\"")+name+"\",\\s*\"[^\"]+\"\\)\\s*\\{",panel,end);
    };
    const auto second=slot("Base2"),third=slot("Base3");
    if(second==text.npos || third==text.npos)return {};
    int x2=0,y2=0,x3=0,y3=0;
    const bool compact=OwnPair(text,second,"Pos",x2,y2) &&
        OwnPair(text,third,"Pos",x3,y3) && x2==x3 && y2!=y3;
    const std::string size=compact?"38, 16":"38, 54";
    const std::string icon=text.find("\"icon_base_sat.tga\"",panel)<end
        ? "Image(\"icon_base_sat.tga\");" : "Image(\"vrv_bzcsat64.dds\", 28, 18, 7, 10);";
    return Bounded("CreateControl(\"VrvSatellite\", \"STATIC\")\r\n{\r\n"
        "    Size("+size+"); Style(\"TRANSPARENT\", \"NORENDERMENU\");\r\n"
        "    CreateControl(\"Click\", \"BUTTON\")\r\n    {\r\n"
        "        Size("+size+"); Style(\"TRANSPARENT\", \"ROLLOVER\");\r\n"
        "        NotifyParent(\"Button::Press\", \"VrvSatellite\");\r\n"+
        (compact?"        CreateControl(\"Label\", \"STATIC\") { Pos(0, 0); Size(16, 16); Style(\"INERT\", \"TRANSPARENT\"); Font(\"TINY\"); Text(\"4\"); }\r\n":
                  "        CreateControl(\"Label\", \"STATIC\") { Pos(0, 0); Size(38, 13); Style(\"INERT\"); Image(\"colorize.tga\", 89, 17); Font(\"MEDIUM\"); Text(\"4\"); }\r\n"
                  "        CreateControl(\"Back\", \"STATIC\") { Pos(0, 13); Size(38, 41); Style(\"INERT\"); ColorGroup(\"GROUPBACK\"); Image(\"colorize.tga\", 89, 30); }\r\n")+
        "        CreateControl(\"Icon\", \"STATIC\") { "+(compact?"Pos(18, 2); Size(12, 12);":"Pos(3, 13); Size(32, 32);")+
        " Style(\"INERT\"); ColorGroup(\"GROUPICON\"); "+icon+" }\r\n"+
        "    }\r\n    OnEvent(\"VrvSatellite\") { Cmd(\"script.vrv.tactical.satellite\"); }\r\n}\r\n");
}
// VRV's rows (vrv_runtime_command.cfg) are written for the game's panel: the
// row of key N at Pos(10, 126 + 17 (N - 1)), key 0 after 9, 230 x 16. A panel
// whose rows sit at fixed places (BZ1 User Interface, T-496) gets them on its
// own rows: the panel's Pos plus each CommandN's, its CommandPanelButton's
// size, its CommandPanelKeyN keys, and its right cap where it has no
// CommandPanelItemBG2.
const char* const kFIXED_PANEL=R"vrv(CreateControl\("CommandPanel",\s*"STATIC"\)\s*\{)vrv";
inline std::string FixedRows(const std::string& text, const std::string& additions) {
    const size_t panel=OnlyBlock(text,kFIXED_PANEL);
    const size_t button=OnlyBlock(text,R"vrv(DefineControlType\("CommandPanelButton",\s*"BUTTON"\)\s*\{)vrv");
    int px=0,py=0,width=0,height=0,x[10],y[10];
    if(panel==text.npos || button==text.npos || !OwnPair(text,panel,"Pos",px,py) || !OwnPair(text,button,"Size",width,height))
        throw std::runtime_error("unsupported command panel");
    const size_t end=ClosingBrace(text,panel);
    for(int key=0;key<10;++key) {
        const size_t row=OnlyBlock(text,"CreateControl\\(\"Command"+std::to_string(key)+"\",\\s*\"CommandPanelButton\"\\)\\s*\\{",panel,end);
        if(row==text.npos || !OwnPair(text,row,"Pos",x[key],y[key])) throw std::runtime_error("unsupported command panel");
    }
    std::string rows;
    size_t from=0;
    const std::regex place(R"vrv(Pos\(10, (\d+)\); Size\(230, 16\);)vrv");
    for(auto it=std::sregex_iterator(additions.begin(),additions.end(),place);it!=std::sregex_iterator();++it) {
        const int at=std::stoi((*it)[1].str())-126, slot=at/17;
        if(at<0 || at%17 || slot>10) throw std::runtime_error("unsupported VRV command row");
        const int key=(slot+1)%10;
        const int rowX=slot==10?x[0]:x[key], rowY=slot==10?(y[0]+(y[0]-y[9])):y[key];
        rows+=additions.substr(from,static_cast<size_t>(it->position())-from)+"Pos("+std::to_string(px+rowX)+", "+std::to_string(py+rowY)+"); Size("+
            std::to_string(width)+", "+std::to_string(height)+");";
        from=static_cast<size_t>(it->position()+it->length());
    }
    rows+=additions.substr(from);
    // Its own key of each digit where it has one (BZ1's boxed digits).
    const std::regex key(R"vrv("CommandPanelKey"\)\s*\{\s*Text\("(\d)"\);\s*\})vrv");
    std::string keyed;
    from=0;
    for(auto it=std::sregex_iterator(rows.begin(),rows.end(),key);it!=std::sregex_iterator();++it) {
        const auto digit=(*it)[1].str();
        if(text.find("DefineControlType(\"CommandPanelKey"+digit+"\"")==text.npos) continue;
        keyed+=rows.substr(from,static_cast<size_t>(it->position())-from)+"\"CommandPanelKey"+digit+"\") {}";
        from=static_cast<size_t>(it->position()+it->length());
    }
    rows=keyed+rows.substr(from);
    if(text.find("DefineControlType(\"CommandPanelItemBG2\"")==text.npos) {
        if(text.find("DefineControlType(\"CommandPanelItemBG_RightCap\"")==text.npos) throw std::runtime_error("unsupported command panel");
        rows=std::regex_replace(rows,std::regex("\"CommandPanelItemBG2\""),"\"CommandPanelItemBG_RightCap\"");
    }
    return rows;
}
// The game's panel: its last row's event closes the panel.
const char* const kSTOCK_PANEL_END=R"vrv(OnEvent\("PressCommand0"\)\s*\{\s*Cmd\("control.command.item0.trigger"\);\s*\}\s*\})vrv";
inline std::ptrdiff_t StockPanels(const std::string& text) {
    const std::regex anchor(kSTOCK_PANEL_END);
    return std::distance(std::sregex_iterator(text.begin(),text.end(),anchor),std::sregex_iterator());
}
// The game's panel at the right edge (Mirrored UI, T-504: Geom("RIGHT") on
// the CommandPanel, its rows right in it): VRV's rows at the right edge too,
// by the panel's own Pos (the game's at 10, 86).
inline std::string RightRows(const std::string& text, const std::string& additions) {
    const size_t panel=OnlyBlock(text,kFIXED_PANEL);
    if(panel==text.npos) return additions;
    const size_t close=ClosingBrace(text,panel), child=text.find("CreateControl(",panel);
    if(!std::regex_search(text.substr(panel,(child<close?child:close)-panel),std::regex(R"vrv(Geom(etry)?\(\s*"RIGHT"\s*\))vrv"))) return additions;
    int px=0,py=0;
    if(!OwnPair(text,panel,"Pos",px,py)) throw std::runtime_error("unsupported command panel");
    std::string rows;
    size_t from=0;
    const std::regex place(R"vrv(Pos\(10, (\d+)\); Size\(230, 16\);)vrv");
    for(auto it=std::sregex_iterator(additions.begin(),additions.end(),place);it!=std::sregex_iterator();++it) {
        rows+=additions.substr(from,static_cast<size_t>(it->position())-from)+"Geom(\"RIGHT\"); Pos("+std::to_string(px)+", "+
            std::to_string(std::stoi((*it)[1].str())+py-86)+"); Size(230, 16);";
        from=static_cast<size_t>(it->position()+it->length());
    }
    return rows+additions.substr(from);
}
// VRV's rows for the game's command panel at hand: the mission runs them on
// the panel the HUD made (WorkshopBootstrap EnsureWorkshopRuntimeUi).
inline std::string CommandRows(const std::string& original, const std::string& additions) {
    const auto text=Join(Lines(original));
    const auto count=StockPanels(text);
    if (count==1) return Bounded(RightRows(text,additions));
    if (count==0) return Bounded(FixedRows(text,additions));
    throw std::runtime_error("unsupported command panel");
}
inline std::string ProjectCommand(const std::string& original, const std::string& additions) {
    auto text=Join(Lines(original));
    // A source already projected by VRV is not a clean dependency.
    if (text.find("VRV COMMAND ROOTS BEGIN")!=text.npos) throw std::runtime_error("command source already projected");
    for(int key=5;key<=9;++key) {
        const auto digit=std::to_string(key);
        const std::regex event("(OnEvent\\(\"PressCommand"+digit+"\"\\)\\s*\\{\\s*)Cmd\\(\"control\\.command\\.item"+digit+"\\.trigger\"\\);");
        text=std::regex_replace(text,event,"$1Cmd(\"script.vrv.tactical.key"+digit+"\");");
    }
    const auto count=StockPanels(text);
    if (count==0) {
        const auto rows=FixedRows(text,additions);
        text.insert(ClosingBrace(text,OnlyBlock(text,kFIXED_PANEL))+1,"\r\n"+rows);
        return Bounded(std::move(text));
    }
    if (count!=1) throw std::runtime_error("unsupported command panel");
    const std::regex anchor(kSTOCK_PANEL_END);
    std::smatch match; std::regex_search(text,match,anchor);
    text.insert(static_cast<size_t>(match.position()+match.length()),"\r\n"+RightRows(text,additions));
    return Bounded(std::move(text));
}
// The game's taunt switch on the Esc Play page, named for what it does in
// VRV: whether the computers' taunts pop up in the message box. A page
// without that label is left as it is.
inline std::string ProjectPlayPage(const std::string& original) {
    auto text=Join(Lines(original));
    const std::string label="Text(\"DM/IA/MPI Taunts:\");";
    const auto at=text.find(label);
    if(at!=text.npos) text.replace(at,label.size(),"Text(\"Talkative AI (computer taunts):\");");
    return Bounded(std::move(text));
}
inline std::string ProjectMpiDifficultyPage(const std::string& original,bool client) {
    const auto control=original.find("CreateControl(\"ExtraOptions\"");
    const auto brace=control==original.npos?original.npos:original.find('{',control);
    if(brace==original.npos) throw std::runtime_error("MPI extra-options root unavailable");
    if(original.find("VrvDamageDifficulty")!=original.npos) return original;
    // The free band is the one between the last skill row (y 300, nine high)
    // and the page's bottom-anchored VSR buttons (top 400 - 65 - 9 = 326). At
    // y 330 the row sat under the VSR Map Selector button and its caption was
    // unreadable (owner screenshot).
    std::string row="\n\tCreateControl(\"VrvDamageDifficulty\",\"WINDOW\") { Position(0,311); Size(380,14); Style(\"TRANSPARENT\");\n"
        "\tCreateControl(\"Title\",\"STATIC\") { Position(0,2); Size(50,10); Font(\"TINY\"); Text(\"Difficulty:\"); Style(\"TRANSPARENT\"); }\n";
    const char* names[]={"Easy","Medium","Hard"};
    for(int i=0;i<3;++i) {
        row+="\tCreateControl(\""+std::string(names[i])+"\",\"BUTTON\") { Position("+std::to_string(52+39*i)+",2); Size(38,10); "
            "ColorGroup(\"BLACKBLUE\"); Font(\"TINY\"); BorderSize(3); BevelSize(2); Style(\"RADIO\",\"OUTLINE\",\""+
            std::string(client?"INERT":"ROLLOVER")+"\"); Text(\""+names[i]+"\"); UseVar(\"network.session.ivar115\"); Value("+std::to_string(i)+"); }\n";
    }
    row+="\tSetIntegerRange(\"network.session.ivar115\",0,2);\n";
    for(int stat=0;stat<2;++stat) {
        // Health and ammo multipliers, 100..200% (DoubleStats.h): VRV's own
        // pages carry the sliders, this row keeps the two ends of the range
        // (a value in between shows neither button pressed).
        const std::string name=stat?"DoubleAmmo":"DoubleHp", var=stat?"network.session.ivar123":"network.session.ivar122";
        const int label=stat?268:174, first=stat?313:208;
        row+="\tCreateControl(\""+name+"Title\",\"STATIC\") { Position("+std::to_string(label)+",2); Size("+
            std::to_string(stat?44:32)+",10); Font(\"TINY\"); Text(\""+(stat?"Ammo:":"HP:")+"\"); Style(\"TRANSPARENT\"); }\n";
        static const char* const text[2]={"100%%","200%%"};	// the engine formats Text
        static const int value[2]={10,20};
        for(int choice=0;choice<2;++choice) row+="\tCreateControl(\""+name+(choice?"On":"Off")+"\",\"BUTTON\") { Position("+
            std::to_string(first+choice*(stat?37:31))+",2); Size(30,10); ColorGroup(\"BLACKBLUE\"); Font(\"TINY\"); BorderSize(3); BevelSize(2); "
            "Style(\"RADIO\",\"OUTLINE\",\""+std::string(client?"INERT":"ROLLOVER")+"\"); Text(\""+std::string(text[choice])+
            "\"); UseVar(\""+var+"\"); Value("+std::to_string(value[choice])+"); }\n";
        row+="\tSetIntegerRange(\""+var+"\",10,20);\n";
    }
    row+="}\n";
    auto result=original;result.insert(brace+1,row);return Bounded(std::move(result));
}
// The concurrent extractors switch in multiplayer (ParallelScrap.h, T-791), a
// session integer so every machine projects the same files. Not ivar124: that
// is AI Commander (T-821). 0..127 are the host's settings (128+ are per-player
// blocks); stock leaves 50-62 undefined, VSR reads 50, 53-55 and 60, and no
// installed VSR pack, FE: Remastered or Stock Expansion file names ivar56.
inline constexpr char kMpiConcurrentScrapVar[]="network.session.ivar56";
// "Enhance AI weapons" in multiplayer (AiDispatch.h, T-739): the computers' old
// random starting weapon upgrades, Off by default. The next free host setting
// by the same scan; Strategy02 reads it (VRVStrat.cpp, CPU settings).
inline constexpr char kMpiEnhanceWeaponsVar[]="network.session.ivar57";
// hp/ammo: tens of percent (10..20), the unit DoubleStats.h reads.
inline std::string ProjectMpiStatsRoll(const std::string& original,int hp,int ammo,
    bool concurrentextractor=false,bool enhanceaiweapons=false) {
    // ivar124 lines are the switch as 0.4.2 wrote it before T-821; AI
    // Commander itself stays whatever the map or lobby set.
    auto text=std::regex_replace(original,std::regex(R"vrv(Cmd\("network\.session\.ivar(12[234]|5[67]) [0-9]+"\);\s*)vrv"),"");
    const auto at=text.find("Cmd(\"shell.multi.launch\");");
    if(at==text.npos) throw std::runtime_error("MPI NOW launch unavailable");
    text.insert(at,"Cmd(\"network.session.ivar122 "+std::to_string(hp)+"\");\nCmd(\"network.session.ivar123 "+std::to_string(ammo)+"\");\n"+
        "Cmd(\""+kMpiConcurrentScrapVar+" "+std::to_string(concurrentextractor?1:0)+"\");\n"+
        "Cmd(\""+kMpiEnhanceWeaponsVar+" "+std::to_string(enhanceaiweapons?1:0)+"\");\n");
    return Bounded(std::move(text));
}
inline std::string ProjectEscape(const std::string& original, bool network) {
    auto text=Join(Lines(original));
    if(text.find("VrvEscape")!=text.npos || text.find("vrv_escape_")!=text.npos) throw std::runtime_error("escape source already projected");
    const std::regex page(R"vrv(Exec\("bzescape_[^"]+\.cfg"\);)vrv");
    size_t last=std::string::npos;
    for(auto it=std::sregex_iterator(text.begin(),text.end(),page);it!=std::sregex_iterator();++it) last=it->position()+it->length();
    if(last==std::string::npos) throw std::runtime_error("unsupported escape pages");
    text.insert(last,"\r\nExec(\"vrv_escape_aces.cfg\"); // VRV\r\nExec(\"vrv_escape_orders.cfg\"); // VRV\r\nExec(\"vrv_escape_heal.cfg\"); // VRV\r\nExec(\"vrv_escape_screen.cfg\"); // VRV\r\nExec(\"vrv_escape_jet.cfg\"); // VRV\r\nExec(\"vrv_escape_keys.cfg\"); // VRV\r\nExec(\"vrv_escape_crosshair.cfg\"); // VRV\r\nExec(\"vrv_escape_extras.cfg\"); // VRV\r\nExec(\"vrv_escape_graphic.cfg\"); // VRV\r\n");
    const std::vector<std::string> events=network ? std::vector<std::string>{"Control::ActivateSelf","Control::DeactivateSelf","Play","Graphic","Sound","Input","Game"}
        : std::vector<std::string>{"Control::ActivateSelf","Control::DeactivateSelf","Play","Graphic","Sound","Load","Input"};
    for(const auto& event:events) {
        const std::regex pattern("OnEvent\\(\""+event+"\"\\)\\s*\\{");
        if(std::distance(std::sregex_iterator(text.begin(),text.end(),pattern),std::sregex_iterator())!=1) throw std::runtime_error("unsupported escape event");
        std::smatch match; std::regex_search(text,match,pattern);
        const size_t open=static_cast<size_t>(match.position()+match.length()-1), close=ClosingBrace(text,open);
        const bool activate=event=="Control::ActivateSelf", deactivate=event=="Control::DeactivateSelf";
        const std::string action=activate ? (network?"Deactivate":"Activate") : deactivate?"Deactivate":event=="Play"?"FadeIn":"FadeOut";
        std::string insert="\r\n"+action+"(\"|VrvEscapeAces\"); // VRV\r\n";
        // T-705: the LOD models switch on the game's Graphic Options page is
        // shown by the UI timer (UnitOrders::RefreshEscape), which knows the
        // tab the menu opened on; these events do not touch it.
        if(!activate || network) {
            const std::string pageAction=(activate||deactivate)?"Deactivate":"FadeOut";
            insert+=pageAction+"(\"|VrvEscapeOrders\"); // VRV\r\n"+pageAction+"(\"|VrvEscapeHeal\"); // VRV\r\n"+pageAction+"(\"|VrvEscapeScreen\"); // VRV\r\n"+pageAction+"(\"|VrvEscapeJet\"); // VRV\r\n"+pageAction+"(\"|VrvEscapeKeys\"); // VRV\r\n"+pageAction+"(\"|VrvEscapeCrosshair\"); // VRV\r\n"+pageAction+"(\"|VrvEscapeExtras\"); // VRV\r\n"+pageAction+"(\"|VrvEscapeHover\"); // VRV\r\n";
        }
        if(activate||deactivate) insert+="Cmd(\"script.vrv.escape."+std::string(activate?"enter":"leave")+"\"); // VRV\r\n";
        const std::string navigation=activate?(network?"Activate":"Deactivate"):deactivate?"Deactivate":(network && event=="Game")?"FadeIn":"FadeOut";
        insert+=navigation+"(\"|VrvEscapeNetwork\"); // VRV\r\n";
        text.insert(close,insert);
    }
    return Bounded(std::move(text));
}
// The main menu's options screen (bzshell_option.cfg, the game's), which
// runs no mission DLL, with VRV's settings: vrv_shell_options.cfg (VRV's
// block on the Play page and its pages, switched by the cfg itself) and the
// profile's values (vrv_menu_values.cfg, VrvPreferences::StoreMenu). The
// block comes and goes with the Play tab, the pages go with every tab, and
// opening the screen marks the values as shown (VrvPreferences::AdoptMenu).
// Text VRV wrote before (the file read back from the profile's addon) is
// dropped first: every VRV line ends in "// VRV".
inline std::string ProjectShellOptions(const std::string& original,bool menuValues=true) {
    std::vector<std::string> kept;
    for(const auto& line:Lines(original)) {
        const auto trimmed=Trim(line);
        if(trimmed.size()>=6 && trimmed.compare(trimmed.size()-6,6,"// VRV")==0) continue;
        kept.push_back(line);
    }
    auto text=Join(kept);
    if(text.find("VrvShell")!=text.npos || text.find("vrv_")!=text.npos) throw std::runtime_error("options source holds unmarked VRV text");
    const std::regex page(R"vrv(Exec\("bzescape_[^"]+\.cfg"\);)vrv");
    size_t last=std::string::npos;
    for(auto it=std::sregex_iterator(text.begin(),text.end(),page);it!=std::sregex_iterator();++it) last=it->position()+it->length();
    if(last==std::string::npos) throw std::runtime_error("unsupported options pages");
    // Whole lines of their own, so that dropping them gives the source back.
    // The settings pages of Ctrl+. last (GamePrefs.h MenuCfg): the player's
    // copy when present, otherwise the defaults shipped with the package.
    std::string own="\r\nExec(\"vrv_shell_options.cfg\"); // VRV";
    if(menuValues) own+="\r\nExec(\"vrv_menu_values.cfg\"); // VRV";
    own+="\r\nExec(\"vrv_shell_prefs.cfg\"); // VRV";
    text.insert(last,own);
    std::vector<std::string> pages={"VrvShellGraphic","VrvShellOrders","VrvShellHeal","VrvShellScreen","VrvShellJet","VrvShellKeys"};
    for(int pageIndex=1;pageIndex<vrv::hudtune::kPAGES;++pageIndex) pages.push_back("VrvShellPrefs"+std::to_string(pageIndex));
    for(const std::string event:{"Control::ActivateSelf","Control::DeactivateSelf","Play","Graphic","Sound","Load","Input","Back"}) {
        const std::regex pattern("OnEvent\\(\""+event+"\"\\)\\s*\\{");
        if(std::distance(std::sregex_iterator(text.begin(),text.end(),pattern),std::sregex_iterator())!=1) throw std::runtime_error("unsupported options event");
        std::smatch match; std::regex_search(text,match,pattern);
        const size_t open=static_cast<size_t>(match.position()+match.length()-1), close=ClosingBrace(text,open);
        // The event's closing brace on a line of its own (the game's file).
        const size_t line=text.rfind('\n',close)+1;
        if(line<=open || text.find_first_not_of(" \t",line)!=close) throw std::runtime_error("unsupported options event layout");
        const bool activate=event=="Control::ActivateSelf", deactivate=event=="Control::DeactivateSelf";
        const std::string block=activate?"Activate":deactivate?"Deactivate":event=="Play"?"FadeIn":"FadeOut";
        const std::string other=(activate||deactivate)?"Deactivate":"FadeOut";
        std::string insert="\t\t"+block+"(\"|VrvShellPlay\"); // VRV\r\n";
        for(const auto& name:pages) insert+="\t\t"+other+"(\"|"+name+"\"); // VRV\r\n";
        if(activate) insert+="\t\tCmd(\"vrv.menu.shown 1\"); // VRV\r\n\t\tCmd(\"vrv.prefs.menu.shown 1\"); // VRV\r\n";
        text.insert(line,insert);
    }
    return Bounded(std::move(text));
}
// The map editor's Object tool (bzeditor_object1.cfg, the game's) with the
// Hadean, Cerberi and VSR objects in its own lists: units after the stock
// Vehicle list (ObjectList1), buildings after Building (ObjectList2),
// powerups after PowerUp (ObjectList4), the player's generated pools after
// Resources (ObjectList5, T-837). The items are vrv_editor_objects.txt
// (tools/New-EditorObjects.ps1), one "<list>|<odf>|<label>" per line. Every
// VRV line ends in "// VRV", so text VRV wrote before is dropped first.
inline std::string ProjectEditorObjects(const std::string& original, const std::string& items) {
    std::vector<std::string> kept;
    for(const auto& line:Lines(original)) {
        const auto trimmed=Trim(line);
        if(trimmed.size()>=6 && trimmed.compare(trimmed.size()-6,6,"// VRV")==0) continue;
        kept.push_back(line);
    }
    std::map<int,std::string> inserts;
    for(const auto& line:Lines(items)) {
        const auto trimmed=Trim(line);
        if(trimmed.empty() || trimmed.compare(0,2,"//")==0) continue;
        const auto first=trimmed.find('|'), second=first==trimmed.npos?trimmed.npos:trimmed.find('|',first+1);
        if(second==trimmed.npos) throw std::runtime_error("invalid editor object line");
        const auto list=trimmed.substr(0,first), odf=trimmed.substr(first+1,second-first-1), label=trimmed.substr(second+1);
        if(list!="1" && list!="2" && list!="4" && list!="5") throw std::runtime_error("invalid editor object list");
        if(!SafeName(odf+".odf",".odf") || odf.size()>31 || label.empty() || label.size()>48 ||
           std::any_of(label.begin(),label.end(),[](char c){return c<0x20 || c>0x7E || c=='"' || c=='\\';}))
            throw std::runtime_error("invalid editor object");
        inserts[std::stoi(list)]+="\t\tAddTextItem(\""+odf+"\", \""+label+"\"); // VRV\r\n";
    }
    if(inserts.empty()) throw std::runtime_error("no editor objects");
    auto text=Join(kept);
    // GBD 2.0.200: Scion Lancer was listed as "Fury_Archer" -> "Fury_MissileTank".
    {
        const std::string oldItem="AddTextItem(\"fvarch\", \"Fury_Archer\");";
        const auto at=text.find(oldItem);
        if(at!=text.npos) text.replace(at,oldItem.size(),"AddTextItem(\"fvarch\", \"Fury_MissileTank\");");
    }
    // Last list first: an insert leaves the earlier positions where they are.
    for(auto it=inserts.rbegin();it!=inserts.rend();++it) {
        const std::regex control("CreateControl\\(\\s*\"ObjectList"+std::to_string(it->first)+"\"\\s*,\\s*\"LISTBOX\"\\s*\\)\\s*\\{");
        if(std::distance(std::sregex_iterator(text.begin(),text.end(),control),std::sregex_iterator())!=1) throw std::runtime_error("unsupported editor object list");
        std::smatch match; std::regex_search(text,match,control);
        const size_t open=static_cast<size_t>(match.position()+match.length()-1), close=ClosingBrace(text,open);
        // Whole lines of their own before the list's closing line.
        const size_t line=text.rfind('\n',close)+1;
        if(line<=open || text.find_first_not_of(" \t",line)!=close) throw std::runtime_error("unsupported editor object list layout");
        text.insert(line,it->second);
    }
    // T-712/SRC-613: the pool tool's button under the Object tool's list.
    // The list fills its window to 288, so the window grows one row (the
    // stock 200x290 is the only geometry touched). Re-projection finds the
    // button and leaves the file alone.
    if(text.find("VrvPoolButton")==text.npos) {
        const size_t control=text.find("CreateControl(\"ObjectListBox\", \"WINDOW\")");
        const size_t open=control==text.npos?text.npos:text.find('{',control);
        if(open!=text.npos) {
            const size_t close=ClosingBrace(text,open);
            const size_t line=text.rfind('\n',close)+1;
            if(line>open && text.find_first_not_of(" \t",line)==close) {
                const std::string size="Size(200, 290)";
                const size_t at=text.find(size,control);
                if(at!=text.npos && at<close) text.replace(at,size.size(),"Size(200, 311)");
                text.insert(line,
                    "\tCreateControl(\"VrvPoolButton\", \"BUTTON\") { Pos(7, 291); Size(163, 12); Font(\"TINY\"); Text(\"Generate textured pool\"); Style(\"ROLLOVER\", \"OUTLINE\"); Cursor(\"Highlight\"); NotifyParent(\"Button::Press\", \"VrvPoolButton\"); } // VRV\n"
                    "\tOnEvent(\"VrvPoolButton\") { Cmd(\"vrv.editor.pool.press 1\"); } // VRV\n");
            }
        }
    }
    return Bounded(std::move(text));
}
} }
#endif
