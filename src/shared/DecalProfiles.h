#pragma once
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstring>
#include <map>
#include <string>
#include "HitmarkerStyle.h"

// T-842: every decal VRV draws (plain and metal holes, scorch, a mortar's
// crack, a pilot's blood) has its own settings for each weapon category
// (WeaponClass wpnCategory, the hitmarkers' categories). A profile's value
// that the player never set follows the shared Bulletholes line it used to
// come from, so the shared lines stay the base; only Guns lose scorch and
// cracks by default (owner, 12.11.2026: a gun's stream of scorch blackens the
// ground). Keys in VRV-prefs.txt: decal.<category>.<kind>.<field>.
namespace vrv { namespace decals {
using hitmarker::WeaponKind;
constexpr int Sources=hitmarker::WeaponCount;
enum Kind { Hole, Metal, Scorch, Crack, Blood, Kinds };
enum Field { On, Size, Alpha, Life, Fade, Range, Tint, Blend, Fields };
constexpr int Profiles=Sources*Kinds;
inline constexpr const char* SourceKeys[Sources]={"gun","cann","rock","mort","spec","shie","hand","pack","other"};
inline constexpr const char* SourceLabels[Sources]={"Guns","Cannons","Rockets","Mortars","Specials","Shields","Hand guns","Packs","Other"};
inline constexpr const char* KindKeys[Kinds]={"hole","metal","scorch","crack","blood"};
inline constexpr const char* KindLabels[Kinds]={"Plain holes","Metal holes","Scorch","Mortar crack","Pilot blood"};
inline constexpr const char* FieldKeys[Fields]={"on","size","alpha","life","fade","range","tint","blend"};
inline constexpr const char* BlendLabels[]={"Base","Mult","Alpha","Add","Screen","Overlay"};
inline constexpr float Low[Fields]={0,10,0,1,0,25,0,-1},High[Fields]={1,800,100,3600,3600,2000,100,4};
// A pilot's blood has no weapon: one profile, kept under Other.
inline int SourceOf(int source,int kind){return kind==Blood?static_cast<int>(hitmarker::UnknownWeapon):(std::clamp)(source,0,Sources-1);}
inline int Index(int source,int kind){
    kind=(std::clamp)(kind,0,static_cast<int>(Kinds)-1);return SourceOf(source,kind)*Kinds+kind;
}
inline std::string Key(int source,int kind,int field){
    kind=(std::clamp)(kind,0,static_cast<int>(Kinds)-1);field=(std::clamp)(field,0,static_cast<int>(Fields)-1);
    return std::string("decal.")+SourceKeys[SourceOf(source,kind)]+"."+KindKeys[kind]+"."+FieldKeys[field];
}
inline bool Decode(const std::string& key,int& source,int& kind,int& field){
    if(key.compare(0,6,"decal."))return false;
    for(int s=0;s<Sources;++s)for(int k=0;k<Kinds;++k){
        if(SourceOf(s,k)!=s)continue;
        for(int f=0;f<Fields;++f)if(key==Key(s,k,f)){source=s;kind=k;field=f;return true;}
    }
    return false;
}
inline bool InRange(int field,float value){return std::isfinite(value) && value>=Low[field] && value<=High[field];}
// The value a profile has when the player never set it: the shared line's, in
// that line's range (CombatVisuals.h FromValues).
inline float Default(int source,int kind,int field,const std::map<std::string,float>& values){
    const auto get=[&](const char* key,float fallback,float low,float high){
        const auto at=values.find(key);return at!=values.end()&&std::isfinite(at->second)?(std::clamp)(at->second,low,high):fallback;
    };
    switch(field){
    case On:return source==hitmarker::Gun && (kind==Scorch || kind==Crack)?0.f:1.f;
    case Size:return kind==Scorch || kind==Crack?get("holes.scorchsize",100,25,400):kind==Blood?100:get("holes.size",100,25,800);
    case Alpha:return get("holes.alpha",80,0,100);
    case Life:return get("holes.life",600,1,3600);
    case Fade:return get("holes.fade",600,0,3600);
    case Range:return get("holes.range",600,50,2000);
    case Tint:return get("holes.adapt",100,0,100);
    default:return -1;
    }
}
inline float Value(const std::map<std::string,float>& values,int source,int kind,int field){
    const float fallback=(std::clamp)(Default(source,kind,field,values),Low[field],High[field]);
    const auto at=values.find(Key(source,kind,field));
    return at!=values.end() && InRange(field,at->second)?at->second:fallback;
}
struct Profile {bool on=true;float size=1,alpha=.8f,life=600,fade=600,range=600,tint=1;int blend=-1;};
inline Profile Read(const std::map<std::string,float>& values,int source,int kind){
    Profile p;p.on=Value(values,source,kind,On)!=0;p.size=Value(values,source,kind,Size)*.01f;
    p.alpha=Value(values,source,kind,Alpha)*.01f;p.life=Value(values,source,kind,Life);p.fade=Value(values,source,kind,Fade);
    p.range=Value(values,source,kind,Range);p.tint=Value(values,source,kind,Tint)*.01f;
    p.blend=static_cast<int>(std::lround(Value(values,source,kind,Blend)));return p;
}
// WeaponClass wpnCategory to a category ("CANNON" is the long spelling two
// installed ODFs use); anything else is Other.
inline int Category(std::string text){
    for(char& c:text)c=static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    if(text=="CANNON")return hitmarker::Cannon;
    return hitmarker::WeaponCategory(text);
}

// ---- The Bulletholes page's editor (GamePrefs.h kLINES) ----
// One category and one kind at a time: the two pickers choose the profile,
// the field lines show and change it.
inline constexpr const char* kEDIT_SOURCE="decal.edit.weapon";
inline constexpr const char* kEDIT_KIND="decal.edit.kind";
inline constexpr const char* EditKeys[Fields]={"decal.edit.on","decal.edit.size","decal.edit.alpha","decal.edit.life",
    "decal.edit.fade","decal.edit.range","decal.edit.tint","decal.edit.blend"};
inline int EditField(const char* key){
    if(!key)return -1;
    for(int f=0;f<Fields;++f)if(!std::strcmp(key,EditKeys[f]))return f;
    return -1;
}
inline bool IsEditKey(const char* key){return key && !std::strncmp(key,"decal.edit.",11);}
inline int Picked(const std::map<std::string,float>& values,const char* key,int count){
    const auto at=values.find(key);
    const int v=at==values.end() || !std::isfinite(at->second)?0:static_cast<int>(std::lround(at->second));
    return (std::clamp)(v,0,count-1);
}
// After a press on an editor line (or with no key, after loading or a reset):
// a field goes into the picked profile (a value equal to its default is not
// kept), then the field lines show the picked profile.
inline void Edited(std::map<std::string,float>& values,const char* key){
    const int source=Picked(values,kEDIT_SOURCE,Sources),kind=Picked(values,kEDIT_KIND,Kinds);
    const int field=EditField(key);
    if(field>=0){
        const auto at=values.find(EditKeys[field]);
        if(at!=values.end() && InRange(field,at->second)){
            const float base=(std::clamp)(Default(source,kind,field,values),Low[field],High[field]);
            if(at->second==base)values.erase(Key(source,kind,field));else values[Key(source,kind,field)]=at->second;
        }
    }
    for(int f=0;f<Fields;++f)values[EditKeys[f]]=Value(values,source,kind,f);
}
// A field's reset: the picked profile's own value goes, so it follows its base
// again. With no field, every profile goes (the page's or all pages' reset).
inline void Reset(std::map<std::string,float>& values,int field){
    if(field>=0)values.erase(Key(Picked(values,kEDIT_SOURCE,Sources),Picked(values,kEDIT_KIND,Kinds),field));
    else for(auto at=values.begin();at!=values.end();){int s=0,k=0,f=0;if(Decode(at->first,s,k,f))at=values.erase(at);else ++at;}
    Edited(values,nullptr);
}
} }
