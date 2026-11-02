#pragma once
#include <algorithm>
#include <cctype>
#include <map>
#include <sstream>
#include <string>

namespace vrv { namespace hitmarker {

// All eight hardpoint categories from WeaponClass.wpnCategory, plus a
// deliberate fallback for damage whose weapon cannot be identified.
enum WeaponKind { Gun, Cannon, Rocket, Mortar, Special, Shield, Hand, Pack, UnknownWeapon, WeaponCount };
static const char *const WeaponKeys[] = { "GUN", "CANN", "ROCK", "MORT", "SPEC", "SHIE", "HAND", "PACK", "OTHER" };
static const char *const WeaponNames[] = { "Gun", "Cannon", "Rocket", "Mortar", "Special", "Shield", "Hand", "Pack", "Other / unknown" };
inline std::string WeaponKey(std::string name) {
    for(char &c:name)c=static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if(name.size()>4 && name.substr(name.size()-4)==".odf")name.resize(name.size()-4);
    if(name.empty() || name.size()>63 || name.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_-")!=std::string::npos)return {};
    return name;
}
inline WeaponKind WeaponCategory(const std::string &name) {
    for(int i=0;i<WeaponCount;++i)if(name==WeaponKeys[i])return static_cast<WeaponKind>(i);
    return UnknownWeapon;
}
enum Animation { Step, Pulse, Contract, Twist, Flutter, AnimationCount };
static const char *const AnimationNames[] = { "Expand", "Pulse", "Contract", "Twist", "Tip flutter" };
static const char *const EasingNames[]={"Linear","Ease out","Smooth step","Spring"};
struct Style {
    int size=100,gap=4,stroke=1;
    int colour[3]={0,1,2};
    bool animate=true;
    int length[3]={9,12,15};
    int animation=Flutter,amplitude=2,speed=100,duration=100;
    int angle=45,opacity=100;
    bool retrigger=true;
    int fadeIn=0,fadeOut=0,easing=0,cycles=1,tipStart=0;
};
inline Style ClampStyle(Style s) {
    s.size=std::clamp(s.size,25,300);s.gap=std::clamp(s.gap,0,128);s.stroke=std::clamp(s.stroke,1,8);
    for(int i=0;i<3;++i){s.colour[i]=std::clamp(s.colour[i],0,7);s.length[i]=std::clamp(s.length[i],1,64);}
    s.animation=std::clamp(s.animation,0,AnimationCount-1);s.amplitude=std::clamp(s.amplitude,0,12);
    s.speed=std::clamp(s.speed,25,400);s.duration=std::clamp(s.duration,25,500);
    s.angle=std::clamp(s.angle,0,90);s.opacity=std::clamp(s.opacity,5,100);
    s.fadeIn=std::clamp(s.fadeIn,0,100);s.fadeOut=std::clamp(s.fadeOut,0,100);s.easing=std::clamp(s.easing,0,3);
    s.cycles=std::clamp(s.cycles,1,3);s.tipStart=std::clamp(s.tipStart,0,95);return s;
}
inline bool SameStyle(const Style&a,const Style&b) {
    for(int i=0;i<3;++i)if(a.colour[i]!=b.colour[i] || a.length[i]!=b.length[i])return false;
    return a.size==b.size && a.gap==b.gap && a.stroke==b.stroke && a.animate==b.animate &&
        a.animation==b.animation && a.amplitude==b.amplitude && a.speed==b.speed && a.duration==b.duration &&
        a.angle==b.angle && a.opacity==b.opacity && a.retrigger==b.retrigger && a.fadeIn==b.fadeIn && a.fadeOut==b.fadeOut &&
        a.easing==b.easing && a.cycles==b.cycles && a.tipStart==b.tipStart;
}
struct WeaponStyle {bool custom=false;Style style;};
struct Styles {
    WeaponStyle categories[WeaponCount];
    std::map<std::string,WeaponStyle> weapons;
};
// Shared by persistence and the editor; names are stable across versions.
struct StyleField {const char *key,*label;int low,high,step,section;};
static const StyleField StyleFields[]={
    {"size","Overall size %",25,300,5,0},{"gap","Gap px",0,128,1,0},{"stroke","Stroke thickness",1,8,1,0},
    {"length.normal","Normal arm length",1,64,1,0},{"length.heavy","Heavy arm length",1,64,1,0},{"length.kill","Kill arm length",1,64,1,0},
    {"angle","Arm angle degrees",0,90,1,0},{"opacity","Opacity %",5,100,5,0},
    {"colour.normal","Normal colour",0,7,1,1},{"colour.heavy","Heavy colour",0,7,1,1},{"colour.kill","Kill colour",0,7,1,1},
    {"animate","Animation enabled",0,1,1,2},{"animation","Animation style",0,4,1,2},{"amplitude","Motion amplitude",0,12,1,2},
    {"speed","Motion speed %",25,400,25,2},{"duration","Flash duration %",25,500,25,2},{"retrigger","Move tips on repeat hits",0,1,1,2},
    {"fade.in","Fade in % of flash",0,100,5,3},{"fade.out","Fade out % of flash",0,100,5,3},
    {"easing","Motion easing",0,3,1,3},{"cycles","Oscillations per cycle",1,3,1,3},{"tip.start","Bend starts at arm %",0,95,5,3}
};
inline int StyleValue(const Style&s,const std::string&key) {
    if(key=="size")return s.size;if(key=="gap")return s.gap;if(key=="stroke")return s.stroke;
    if(key=="angle")return s.angle;if(key=="opacity")return s.opacity;
    if(key=="animate")return s.animate;if(key=="animation")return s.animation;if(key=="amplitude")return s.amplitude;
    if(key=="speed")return s.speed;if(key=="duration")return s.duration;if(key=="retrigger")return s.retrigger;
    if(key=="fade.in")return s.fadeIn;if(key=="fade.out")return s.fadeOut;if(key=="easing")return s.easing;
    if(key=="cycles")return s.cycles;if(key=="tip.start")return s.tipStart;
    const char*names[]={"normal","heavy","kill"};
    for(int i=0;i<3;++i){if(key==std::string("length.")+names[i])return s.length[i];if(key==std::string("colour.")+names[i])return s.colour[i];}
    return 0;
}
inline void SetStyleValue(Style&s,const std::string&key,int v) {
    if(key=="size")s.size=v;else if(key=="gap")s.gap=v;else if(key=="stroke")s.stroke=v;
    else if(key=="angle")s.angle=v;else if(key=="opacity")s.opacity=v;
    else if(key=="animate")s.animate=v!=0;else if(key=="animation")s.animation=v;else if(key=="amplitude")s.amplitude=v;
    else if(key=="speed")s.speed=v;else if(key=="duration")s.duration=v;else if(key=="retrigger")s.retrigger=v!=0;
    else if(key=="fade.in")s.fadeIn=v;else if(key=="fade.out")s.fadeOut=v;else if(key=="easing")s.easing=v;
    else if(key=="cycles")s.cycles=v;else if(key=="tip.start")s.tipStart=v;
    const char*names[]={"normal","heavy","kill"};
    for(int i=0;i<3;++i){if(key==std::string("length.")+names[i])s.length[i]=v;if(key==std::string("colour.")+names[i])s.colour[i]=v;}
    s=ClampStyle(s);
}
inline void ResetStyleSection(Style&style,int section) {
    const Style defaults;
    for(const auto&field:StyleFields)if(field.section==section)SetStyleValue(style,field.key,StyleValue(defaults,field.key));
}
inline std::string SaveStyles(const Style&base,const Styles&styles) {
    std::ostringstream out;out<<"VRV-HITMARKERS 1\n";
    const auto write=[&](const std::string &prefix,const Style&s,bool extendedOnly){
        for(const auto&f:StyleFields) {
            const std::string key=f.key;
            if(extendedOnly && (key=="size" || key=="gap" || key=="stroke" || key=="animate" || key.rfind("colour.",0)==0))continue;
            out<<prefix<<f.key<<'='<<StyleValue(s,f.key)<<'\n';
        }
    };
    // Legacy fields remain owned by VRV-prefs.txt and its main-menu copy.
    write("base.",base,true);
    for(int i=0;i<WeaponCount;++i){const std::string p=std::string("category.")+WeaponKeys[i]+'.';out<<p<<"custom="<<styles.categories[i].custom<<'\n';write(p,styles.categories[i].style,false);}
    for(const auto&entry:styles.weapons){const std::string p="weapon."+entry.first+'.';out<<p<<"custom="<<entry.second.custom<<'\n';write(p,entry.second.style,false);}
    return out.str();
}
inline bool LoadStyles(const std::string&text,Style&base,Styles&styles) {
    std::istringstream in(text);std::string line;
    if(!std::getline(in,line))return false;if(!line.empty()&&line.back()=='\r')line.pop_back();
    if(line!="VRV-HITMARKERS 1")return false;
    Style next=base;Styles result;
    while(std::getline(in,line)) {
        if(!line.empty()&&line.back()=='\r')line.pop_back();if(line.empty()||line[0]=='#')continue;
        const auto eq=line.find('=');if(eq==std::string::npos)return false;
        int value=0;std::istringstream number(line.substr(eq+1));if(!(number>>value))return false;number>>std::ws;if(!number.eof())return false;
        std::string key=line.substr(0,eq);Style*dest=nullptr;WeaponStyle*profile=nullptr;
        if(key.rfind("base.",0)==0){key.erase(0,5);dest=&next;}
        else {
            const bool cat=key.rfind("category.",0)==0,weapon=key.rfind("weapon.",0)==0;
            if(!cat&&!weapon)return false;key.erase(0,cat?9:7);const auto dot=key.find('.');if(dot==std::string::npos)return false;
            const std::string id=key.substr(0,dot);key.erase(0,dot+1);
            if(cat){const auto c=WeaponCategory(id);if(c==UnknownWeapon && id!="OTHER")return false;profile=&result.categories[c];}
            else {if(WeaponKey(id)!=id || result.weapons.size()>=128 && !result.weapons.count(id))return false;profile=&result.weapons[id];}
            dest=&profile->style;
        }
        if(key=="custom" && profile){profile->custom=value!=0;continue;}
        bool found=false;for(const auto&f:StyleFields)if(key==f.key){SetStyleValue(*dest,key,value);found=true;break;}if(!found)return false;
    }
    base=next;styles=result;return true;
}
} }
