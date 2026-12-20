#pragma once
#include "CommandMarker.h"
#include "DecalProfiles.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <map>
#include <limits>
#include <mutex>
#include <tuple>
#include <type_traits>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

namespace vrv { namespace combatvisuals {
// ExplosionClass::Build (thiscall kind; pose, owner, 0) and the instruction
// pair the impact observer replaces: xor eax,esp; mov [esp+0x54],eax. It must
// stay outside every EngineApiProfile site, or each re-verifying Install fails.
inline constexpr std::uint32_t kImpactEntry=0x238dd1,kImpactObserved=0x238ddf,kImpactObservedSize=6;
using Point=marker::Point;
inline Point Add(Point a,Point b){return {a.x+b.x,a.y+b.y,a.z+b.z};}
inline Point Scale(Point a,float s){return {a.x*s,a.y*s,a.z*s};}
inline float Dot(Point a,Point b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline Point Cross(Point a,Point b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
// T-1100: MSVC compiles std::isfinite(float) to a call into the CRT (_fdtest,
// _fdclass), and the mark loop asks it several times per mark every frame
// (stack samples of a quarry battle). The exponent test is the same answer.
inline bool FiniteValue(float v){std::uint32_t b=0;std::memcpy(&b,&v,sizeof(b));return (b&0x7f800000u)!=0x7f800000u;}
inline bool FiniteValue(double v){std::uint64_t b=0;std::memcpy(&b,&v,sizeof(b));return (b&0x7ff0000000000000ull)!=0x7ff0000000000000ull;}
inline bool Finite(Point a){return FiniteValue(a.x)&&FiniteValue(a.y)&&FiniteValue(a.z);}
inline bool Unit(Point& a){const float n=std::sqrt(Dot(a,a));if(!std::isfinite(n)||n<.0001f)return false;a=Scale(a,1/n);return true;}
// Highest world-space corner of the scaled model box, including pitch/roll.
inline Point AboveBounds(Point origin,Point right,Point up,Point front,const float* lo,const float* hi) {
    Point out=origin;
    for(int x=0;x<2;++x)for(int y=0;y<2;++y)for(int z=0;z<2;++z){
        const Point corner=Add(origin,Add(Add(Scale(right,x?hi[0]:lo[0]),Scale(up,y?hi[1]:lo[1])),Scale(front,z?hi[2]:lo[2])));
        if(Finite(corner))out.y=(std::max)(out.y,corner.y);
    }
    out.y+=.25f;return out;
}
struct Settings {
    bool holes=true,numbers=false,stack=false,damage=true,healing=true,outline=true,chips=true,metal=true,scorch=true,blood=true,bloodDrops=true,bloodStack=false;
    bool pilotRagdoll=false,walkerRagdoll=false;
    float pilotKick=1,walkerKick=1;
    int holeLimit=262144,holeDraw=4096,numberLimit=64,scope=0,motion=0,palette=0,metalBlend=0;
    int bloodColorMode=2,pilotColorMode=2,bloodOn=0,bloodTarget=0,bloodWhen=0,bloodDir=0;
    float holeLife=600,holeFade=600,holeRange=600,holeSize=1,holeAlpha=.8f,holeAdapt=1,scorchSize=1;
    float bloodAlpha=.8f,bloodBrightness=1,bloodSize=1,bloodLife=600,bloodFade=600,bloodRange=600,bloodAngle=45,bloodHeight=6,bloodReach=10,bloodSpread=1,bloodExit=1;
    float bloodCooldown=5.f,bloodRefHp=200.f,bloodMinAlpha=.08f,bloodMinSize=.35f;
    float pilotAlpha=.8f,pilotBrightness=1,pilotSize=1,pilotLife=600,pilotFade=600,pilotRange=600;
    float numberLife=1.5f,numberRange=600,numberSize=1,rise=2,spread=.6f,height=1.5f,alpha=1,fade=.45f;
    float damageColor[3]={1,1,1},healColor[3]={.2f,1,.35f};
    float bloodColor[3]={80.f/255.f,10.f/255.f,8.f/255.f};
    float pilotColor[3]={80.f/255.f,10.f/255.f,8.f/255.f};
    float chipLife=4,chipSize=1.5f,chipDensity=1;int chipLimit=8192;
    // T-842: each decal kind's settings for each weapon category
    // (DecalProfiles.h), and the longest life and range among them.
    decals::Profile decal[decals::Profiles];
    float decalLife=600,decalRange=600;
};
// Longest fragment life, in tenths of a second (T-839).
constexpr float kCHIP_LIFE_MAX=60;
inline Settings FromValues(const std::map<std::string,float>& values) {
    Settings s;
    const auto value=[&](const char* key,float fallback,float low,float high){
        const auto at=values.find(key);const float v=at==values.end()?fallback:at->second;
        return std::isfinite(v)?(std::clamp)(v,low,high):fallback;
    };
    s.holes=value("holes.on",1,0,1)!=0;s.holeLife=value("holes.life",600,1,3600);
    s.pilotRagdoll=value("ragdoll.pilot",0,0,1)!=0;s.walkerRagdoll=value("ragdoll.walker",0,0,1)!=0;
    s.pilotKick=value("ragdoll.pilotkick",100,0,250)*.01f;s.walkerKick=value("ragdoll.walkerkick",100,0,250)*.01f;
    s.holeFade=value("holes.fade",600,0,3600);s.holeRange=value("holes.range",600,50,2000);
    s.holeLimit=static_cast<int>(value("holes.limit",262144,1024,1048576));
    s.holeDraw=static_cast<int>(value("holes.draw",4096,64,65536));
    s.holeSize=value("holes.size",100,25,800)*.01f;s.holeAlpha=value("holes.alpha",80,0,100)*.01f;
    s.holeAdapt=value("holes.adapt",100,0,100)*.01f;
    // T-833: metal holes on craft and the races' buildings, and the blend
    // they are drawn with (CombatVisualGeometry.h MetalBlend).
    s.metal=value("holes.metal",1,0,1)!=0;s.metalBlend=static_cast<int>(value("holes.metalblend",0,0,4));
    // T-832: ground marks of blasts (scorch, a mortar's crack) and pilots' blood.
    s.scorch=value("holes.scorch",1,0,1)!=0;s.blood=value("holes.blood",1,0,1)!=0;
    s.scorchSize=value("holes.scorchsize",100,25,400)*.01f;
    s.bloodDrops=value("holes.blooddrops",1,0,1)!=0;
    s.bloodStack=value("holes.bloodstack",0,0,1)!=0;
    s.bloodColorMode=static_cast<int>(value("holes.bloodteam",2,0,2));
    s.bloodAlpha=value("holes.bloodalpha",80,0,100)*.01f;
    s.bloodBrightness=value("holes.bloodbright",100,10,200)*.01f;
    s.bloodSize=value("holes.bloodsize",100,25,400)*.01f;
    s.bloodLife=value("holes.bloodlife",600,1,3600);
    s.bloodFade=value("holes.bloodfade",600,0,3600);
    s.bloodRange=value("holes.bloodrange",600,25,2000);
    s.pilotColorMode=static_cast<int>(value("holes.pilotteam",2,0,2));
    s.pilotAlpha=value("holes.pilotalpha",80,0,100)*.01f;
    s.pilotBrightness=value("holes.pilotbright",100,10,200)*.01f;
    s.pilotSize=value("holes.pilotsize",100,25,400)*.01f;
    s.pilotLife=value("holes.pilotlife",600,1,3600);
    s.pilotFade=value("holes.pilotfade",600,0,3600);
    s.pilotRange=value("holes.pilotrange",600,25,2000);
    s.bloodOn=static_cast<int>(value("holes.bloodon",0,0,2));
    s.bloodTarget=static_cast<int>(value("holes.bloodtarget",0,0,3));
    s.bloodWhen=static_cast<int>(value("holes.bloodwhen",0,0,3));
    s.bloodDir=static_cast<int>(value("holes.blooddir",0,0,3));
    s.bloodAngle=value("holes.bloodangle",45,15,90);
    s.bloodHeight=value("holes.bloodheight",6,1,30);
    s.bloodReach=value("holes.bloodreach",10,1,40);
    s.bloodSpread=value("holes.bloodspread",100,0,300)*.01f;
    s.bloodExit=value("holes.bloodexit",100,0,200)*.01f;
    s.bloodCooldown=value("holes.bloodcd",5,0,120);
    s.bloodRefHp=value("holes.bloodref",200,10,2000);
    s.bloodMinAlpha=value("holes.bloodminalpha",8,0,100)*.01f;
    s.bloodMinSize=value("holes.bloodminsize",35,10,100)*.01f;
    s.chips=value("chips.on",1,0,1)!=0;
    // T-839: at most 6 s. Hunt probes (36 vs 16): fight FPS 180-199 without
    // VRV chips, 152-158 at 4 s, 128-141 (min 60) at the owner's 14 s.
    s.chipLife=value("chips.life",40,5,kCHIP_LIFE_MAX)*.1f;
    s.chipSize=value("chips.size",150,25,500)*.01f;s.chipDensity=value("chips.density",100,0,400)*.01f;
    s.chipLimit=static_cast<int>(value("chips.limit",8192,128,65536));
    s.numbers=value("numbers.on",0,0,1)!=0;s.damage=value("numbers.damage",1,0,1)!=0;
    s.stack=value("numbers.stack",0,0,1)!=0;
    s.healing=value("numbers.heal",1,0,1)!=0;s.scope=static_cast<int>(value("numbers.scope",0,0,2));
    s.motion=static_cast<int>(value("numbers.motion",0,0,3));s.palette=static_cast<int>(value("numbers.palette",0,0,4));
    s.numberLife=value("numbers.life",15,3,100)*.1f;s.numberRange=value("numbers.range",600,25,2000);
    s.numberSize=value("numbers.size",100,25,400)*.01f;s.numberLimit=static_cast<int>(value("numbers.limit",64,8,256));
    s.rise=value("numbers.rise",200,0,1500)*.01f;s.spread=value("numbers.spread",60,0,1000)*.01f;
    s.height=value("numbers.height",150,0,1000)*.01f;s.alpha=value("numbers.alpha",100,0,100)*.01f;
    s.fade=value("numbers.fade",45,5,100)*.01f;s.outline=value("numbers.outline",1,0,1)!=0;
    const char* damage[]={"numbers.r","numbers.g","numbers.b"};
    const char* heal[]={"numbers.hr","numbers.hg","numbers.hb"};
    const char* blood[]={"holes.bloodr","holes.bloodg","holes.bloodb"};
    const char* pilot[]={"holes.pilotr","holes.pilotg","holes.pilotb"};
    for(int c=0;c<3;++c){
        s.damageColor[c]=value(damage[c],s.damageColor[c]*255,0,255)/255;
        s.healColor[c]=value(heal[c],s.healColor[c]*255,0,255)/255;
        s.bloodColor[c]=value(blood[c],s.bloodColor[c]*255,0,255)/255;
        s.pilotColor[c]=value(pilot[c],s.pilotColor[c]*255,0,255)/255;
    }
    s.decalLife=(std::max)(s.pilotLife,s.bloodLife);s.decalRange=(std::max)(s.pilotRange,s.bloodRange);
    for(int i=0;i<decals::Profiles;++i) {
        s.decal[i]=decals::Read(values,i/decals::Kinds,i%decals::Kinds);
        s.decalLife=(std::max)(s.decalLife,s.decal[i].life);s.decalRange=(std::max)(s.decalRange,s.decal[i].range);
    }
    return s;
}
inline void Palette(std::map<std::string,float>& values,int preset) {
    static const int colors[4][6]={{255,255,255,51,255,89},{255,155,55,120,255,70},{110,210,255,90,255,210},{255,205,95,255,245,190}};
    if(preset<0 || preset>=4)return;
    const char* keys[]={"numbers.r","numbers.g","numbers.b","numbers.hr","numbers.hg","numbers.hb"};
    for(int c=0;c<6;++c)values[keys[c]]=static_cast<float>(colors[preset][c]);
}
// A neutral object (team 0: rocks, crates, plants) is always drawn, but the
// engine keeps its per-team sight bits clear (T-828: morock01 read 0 even
// right after they were set), so only a team's object must be seen by the
// player to carry holes; a hole on an unseen craft would show where it is.
inline bool CarriesHoles(int team,bool seen){return team==0 || seen;}
// T-833: what wears metal holes: every craft and the races' buildings
// (ISDF, Scion, Hadean, Cerberi). A prop keeps the plain ones: rocks and
// crates are CLASS_I76BUILDING of team 0 (morock01) without a race prefix
// (i, f, e or c, then b: ibwall, fbspir). The terrain is never metal.
inline bool MetalObject(bool craft,bool building,int team,const char* goClass,const char* cfg) {
    if(craft)return true;
    if(!building)return false;
    if(team!=0)return true;
    if(goClass && *goClass) {
        const char* prop="CLASS_I76BUILDING";const char* c=goClass;
        while(*c && *prop && (*c==*prop || *c-'a'+'A'==*prop)){++c;++prop;}
        if(*c || *prop)return true;
    }
    if(cfg && cfg[0] && cfg[1]) {
        const char race=static_cast<char>(cfg[0]|0x20),kind=static_cast<char>(cfg[1]|0x20);
        if((race=='i' || race=='f' || race=='e' || race=='c') && kind=='b')return true;
    }
    return false;
}
// T-832: what VRV knows of a blast class from the ODFs (WeaponFx.h Roles):
// the most damage of the rounds that make it and of itself, its damage
// radius, and whether a mortar (grenade, bouncebomb) lands with it.
// T-842: and the weapon category its decals follow (WeaponFx.h ProjectDecalSources).
struct Blast {float damage=0,radius=0;bool mortar=false;int source=hitmarker::UnknownWeapon;};
enum DecalKind:unsigned char {kHOLE_MARK=0,kSCORCH_MARK,kSTOMP_MARK,kBLOOD_MARK,kHIT_BLOOD_MARK};
inline bool IsBloodDecal(unsigned char kind){return kind==kBLOOD_MARK || kind==kHIT_BLOOD_MARK;}
// T-842: the profile of a mark (Settings::decal) a blast of this category leaves.
inline unsigned char HoleProfile(const Blast& blast,bool metal){return static_cast<unsigned char>(decals::Index(blast.source,metal?decals::Metal:decals::Hole));}
inline unsigned char GroundProfile(const Blast& blast){return static_cast<unsigned char>(decals::Index(blast.source,blast.mortar?decals::Crack:decals::Scorch));}
inline unsigned char BloodProfile(){return static_cast<unsigned char>(decals::Index(hitmarker::UnknownWeapon,decals::Blood));}
inline const decals::Profile& ProfileOf(const Settings& s,unsigned char profile){return s.decal[(std::min)(static_cast<int>(profile),decals::Profiles-1)];}
// A metal hole drawn as a plain one (metal holes off, or their atlases did
// not load) follows its category's plain holes.
inline unsigned char PlainOf(unsigned char profile){return profile%decals::Kinds==decals::Metal?static_cast<unsigned char>(profile-decals::Metal+decals::Hole):profile;}
// The blend of a metal hole: its own, or with Base the Metal blend line's.
inline int ProfileBlend(const decals::Profile& look,int shared){return look.blend<0?shared:look.blend;}
// A blast's ground mark grows with its strength: a minigun's 0.27 m, a
// cannon's (250) 1.3 m, a mortar's (400, 50 m reach) 3.1 m, at most 4 m.
inline float ScorchRadius(const Blast& blast) {
    const float damage=std::isfinite(blast.damage) && blast.damage>0?blast.damage:0;
    const float reach=std::isfinite(blast.radius) && blast.radius>0?blast.radius:0;
    return (std::clamp)(.08f*std::sqrt(damage)+.03f*reach,.25f,4.f);
}
inline unsigned char BlastDecal(const Blast& blast){return blast.mortar?kSTOMP_MARK:kSCORCH_MARK;}
// A pilot's blood: 0.8..1.2 m, from the mark's seed.
inline float BloodRadius(unsigned seed){return .8f+.05f*static_cast<float>(seed%9);}
// Hit-blood droplet sizing and opacity scale monotonically with HP removed in one hit:
// small hits stay faint and compact while full-reference or lethal hits reach 100%.
inline float HitBloodDamageRatio(float hitDamage,const Settings& s) {
    if(!std::isfinite(hitDamage) || hitDamage<0.f)return 1.f;
    const float ref=(std::isfinite(s.bloodRefHp) && s.bloodRefHp>0.f)?(std::clamp)(s.bloodRefHp,10.f,2000.f):200.f;
    return (std::clamp)(hitDamage/ref,0.f,1.f);
}
inline float HitBloodOpacityFactor(float hitDamage,const Settings& s) {
    if(!std::isfinite(hitDamage) || hitDamage<0.f)return 1.f;
    const float floorAlpha=std::isfinite(s.bloodMinAlpha)?(std::clamp)(s.bloodMinAlpha,0.f,1.f):.08f;
    return floorAlpha+(1.f-floorAlpha)*HitBloodDamageRatio(hitDamage,s);
}
inline float HitBloodSizeScale(float hitDamage,const Settings& s) {
    const float sizeScale=std::isfinite(s.bloodSize)?(std::clamp)(s.bloodSize,.25f,4.f):1.f;
    const float minSize=std::isfinite(s.bloodMinSize)?(std::clamp)(s.bloodMinSize,.1f,1.f):.35f;
    return sizeScale*(minSize+(1.f-minSize)*HitBloodDamageRatio(hitDamage,s));
}
inline float HitBloodBaseRadius(unsigned seed,bool person=false) {
    return (person?.70f:1.15f)+.08f*static_cast<float>(seed%7);
}
inline float HitBloodRadius(unsigned seed,float hitDamage,const Settings& s,bool person=false) {
    return HitBloodBaseRadius(seed,person)*HitBloodSizeScale(hitDamage,s);
}
inline float HitBloodRadius(unsigned seed,const Blast& blast,bool person=false) {
    const float damage=std::isfinite(blast.damage) && blast.damage>0?blast.damage:0;
    return HitBloodRadius(seed,damage,Settings{},person);
}
inline bool EligibleForHitBlood(bool craftOrPerson,bool building){return craftOrPerson && !building;}
inline bool BloodTargetMatch(bool craft,bool person,bool building,int targetMode) {
    switch(targetMode) {
    case 1:return person;
    case 2:return craft && !person && !building;
    case 3:return craft || person || building;
    default:return (craft || person) && !building;
    }
}
inline bool HitBloodAllowed(int whenMode,bool directHit,bool lethal) {
    switch(whenMode) {
    case 1:return directHit;
    case 3:return lethal;
    default:return true;
    }
}
inline unsigned char NormalizeRaceLetter(char r) {
    if(r>='A' && r<='Z')r=static_cast<char>(r-'A'+'a');
    return (r=='i' || r=='f' || r=='e' || r=='c')?static_cast<unsigned char>(r):0;
}
inline unsigned char RaceFromOdfFields(const char* odf,const char* raceKey,const char* classLabel) {
    if(raceKey)if(const unsigned char r=NormalizeRaceLetter(raceKey[0]))return r;
    if(classLabel)if(const unsigned char r=NormalizeRaceLetter(classLabel[0]))return r;
    if(odf && odf[0]) {
        if(const unsigned char r=NormalizeRaceLetter(odf[0]))return r;
        // Stock BZCC pilot/player ODFs (`pspilo`, `psuser`, `player`) are human ISDF.
        if(!_strnicmp(odf,"ps",2) || !_strnicmp(odf,"player",6))return 'i';
    }
    return 0;
}
inline bool FriendlyFireOffForSession(bool networkOn,int ivar32){return networkOn && ivar32==0;}
inline bool SameOrAlliedTeams(int attackerTeam,int victimTeam,bool allied) {
    return attackerTeam>0 && victimTeam>0 && (attackerTeam==victimTeam || allied);
}
inline constexpr float kMAX_BLOOD_HEIGHT=6.f;
struct BloodRay {
    Point origin{};
    float fx=0,fz=1,tanAngle=1.f,lateral=0.f,angleDeg=45.f,maxHeight=6.f,maxReach=10.f;
};
inline bool NormalizeHoriz(float& x,float& z,float minLen=.05f) {
    const float len=std::hypot(x,z);
    if(!std::isfinite(len) || len<=minLen)return false;
    x/=len;z/=len;return true;
}
inline bool BuildBloodRay(Point hitPos,Point victimPos,Point shotDir,bool hasShotDir,unsigned seed,
                          float exitRadius,const Settings& s,BloodRay& ray,Point hullNormal={},bool hasHullNormal=false) {
    if(!Finite(hitPos) || !Finite(victimPos))return false;
    float inX=hasShotDir?shotDir.x:(victimPos.x-hitPos.x),inZ=hasShotDir?shotDir.z:(victimPos.z-hitPos.z);
    if(!NormalizeHoriz(inX,inZ)) {
        inX=victimPos.x-hitPos.x;inZ=victimPos.z-hitPos.z;
        if(!NormalizeHoriz(inX,inZ)) {
            if(hasHullNormal && std::isfinite(hullNormal.x) && std::isfinite(hullNormal.z)) {
                inX=-hullNormal.x;inZ=-hullNormal.z;
                if(!NormalizeHoriz(inX,inZ,.15f))return false;
            } else return false;
        }
    }
    const float backX=-inX,backZ=-inZ;
    float nx=hullNormal.x,nz=hullNormal.z;
    bool usableNormal=hasHullNormal && NormalizeHoriz(nx,nz,.15f);
    const float inDotN=inX*nx+inZ*nz;
    if(usableNormal && inDotN>=.05f)usableNormal=false;
    const int dirMode=(std::clamp)(s.bloodDir,0,3);
    float fx=backX,fz=backZ;
    if(dirMode==3) {
        fx=inX;fz=inZ;
    } else if(dirMode==2) {
        if(usableNormal && inDotN<-.05f) {
            float rx=inX-2.f*inDotN*nx,rz=inZ-2.f*inDotN*nz;
            if(NormalizeHoriz(rx,rz)){fx=rx;fz=rz;}
        }
    } else if(dirMode==0) {
        if(usableNormal) {
            float ix=nx*.65f+backX*.35f,iz=nz*.65f+backZ*.35f;
            if(NormalizeHoriz(ix,iz)){fx=ix;fz=iz;}
        } else {
            float ox=hitPos.x-victimPos.x,oz=hitPos.z-victimPos.z;
            if(NormalizeHoriz(ox,oz) && ox*backX+oz*backZ>0.f) {
                float ix=ox*.55f+backX*.45f,iz=oz*.55f+backZ*.45f;
                if(NormalizeHoriz(ix,iz)){fx=ix;fz=iz;}
            }
        }
    }
    const float exitScale=std::isfinite(s.bloodExit)?(std::clamp)(s.bloodExit,0.f,2.f):1.f;
    float sideOffset=0.f;
    if(dirMode==3) {
        const float centerAlong=(std::max)(0.f,(victimPos.x-hitPos.x)*fx+(victimPos.z-hitPos.z)*fz);
        sideOffset=(std::clamp)(centerAlong+exitRadius*exitScale,.05f,5.f);
    } else {
        const float outFactor=usableNormal?.25f:.65f;
        sideOffset=(std::clamp)(exitRadius*outFactor*exitScale,0.f,3.5f);
    }
    const float exitY=std::isfinite(hitPos.y)?hitPos.y:victimPos.y;
    if(!std::isfinite(exitY))return false;
    const float spread=std::isfinite(s.bloodSpread)?(std::clamp)(s.bloodSpread,0.f,3.f):1.f;
    const float baseDeg=std::isfinite(s.bloodAngle)?(std::clamp)(s.bloodAngle,15.f,90.f):45.f;
    const float slopeJitter=(static_cast<float>((seed>>3)&15)/15.f-.5f)*8.f*spread;
    const float deg=(std::clamp)(baseDeg+slopeJitter,5.f,89.5f);
    ray.origin={hitPos.x+fx*sideOffset,exitY,hitPos.z+fz*sideOffset};
    ray.fx=fx;ray.fz=fz;
    ray.angleDeg=deg;
    ray.tanAngle=std::tan(deg*(3.14159265f/180.f));
    ray.lateral=(static_cast<float>((seed>>7)&15)/15.f-.5f)*.35f*spread;
    ray.maxHeight=std::isfinite(s.bloodHeight)?(std::clamp)(s.bloodHeight,1.f,30.f):6.f;
    ray.maxReach=std::isfinite(s.bloodReach)?(std::clamp)(s.bloodReach,1.f,40.f):10.f;
    return true;
}
inline bool ProjectHitBloodPoint(Point hitPos,Point victimPos,Point shotDir,bool hasShotDir,float groundY,unsigned seed,Point& outDrop,
                                 float exitRadius=.6f,const Settings& settings=Settings{},Point hullNormal={},bool hasHullNormal=false) {
    BloodRay ray{};
    if(!BuildBloodRay(hitPos,victimPos,shotDir,hasShotDir,seed,exitRadius,settings,ray,hullNormal,hasHullNormal) || !std::isfinite(groundY))return false;
    const float dropHeight=ray.origin.y-groundY;
    if(dropHeight<-1.5f || dropHeight>ray.maxHeight)return false;
    const float d=ray.angleDeg>=85.f?0.f:(std::max)(.25f,dropHeight)/ray.tanAngle;
    if(d>ray.maxReach)return false;
    const float lat=ray.lateral*(std::min)(d,6.f);
    const float dropX=ray.origin.x+ray.fx*d-ray.fz*lat,dropZ=ray.origin.z+ray.fz*d+ray.fx*lat;
    if(settings.bloodDir==3) {
        if(settings.bloodExit>=.5f && ray.angleDeg<85.f && (dropX-victimPos.x)*ray.fx+(dropZ-victimPos.z)*ray.fz<.2f)return false;
    } else if(ray.angleDeg<85.f && (dropX-hitPos.x)*ray.fx+(dropZ-hitPos.z)*ray.fz<-.05f)return false;
    outDrop={dropX,groundY,dropZ};
    return true;
}
inline bool IsPersonClass(const char* goClass){return goClass && !std::strcmp(goClass,"CLASS_PERSON");}
// Holes are hull damage (T-830): an object whose hull was below its maximum
// while it carried holes, and is whole again (pod, service truck, any other
// repair), loses them. A hole on an object that never lost hull (a scratch on
// an indestructible rock, a full hull before the blast's damage lands) stays
// until it expires.
// open: the holder was deployed when its holes were put on (T-843): they sit
// on the deployed pose, and go when it folds again (and the other way round).
// skin (T-852): its holes follow the live bones through deploy/morph, so a
// pose change keeps them.
struct HoleHolder {int handle=0;bool hurt=false;bool open=false;bool skin=false;};
inline bool Healed(HoleHolder& holder,long hull,long maximum) {
    if(maximum<=0)return false;
    if(hull<maximum){holder.hurt=true;return false;}
    return holder.hurt;
}
inline void Hold(HoleHolder& holder,int handle,long hull,long maximum,bool open=false,bool skin=false) {
    if(holder.handle!=handle || (!skin && holder.open!=open))holder={handle,false,open,skin};
    holder.open=open;holder.skin=skin;
    if(maximum>0 && hull<maximum)holder.hurt=true;
}
inline bool Refolded(const HoleHolder& holder,bool open){return !holder.skin && holder.open!=open;}
inline float Fade(double age,float life,float fade) {
    if(!std::isfinite(age) || age<0 || age>=life || life<=0)return 0;
    fade=(std::clamp)(fade,0.f,life);
    return fade<=0 || age<=life-fade?1.f:static_cast<float>((life-age)/fade);
}
struct Mark {
    Point point{},normal{0,1,0},localPoint{},localNormal{};double born=0;float radius=.2f;unsigned parent=0,seed=0;
    // Full engine handle captured at impact, including its upper bits. The
    // masked parent remains the intrusive-list key, never a handle to resolve
    // by enumerating every object in the world each rendered frame.
    int parentHandle=0;
    int ParentHandle()const{return parent && (static_cast<unsigned>(parentHandle)&0xfffff)==parent?parentHandle:0;}
    int cellPrev=-1,cellNext=-1,older=-1,newer=-1,parentPrev=-1,parentNext=-1,parentGroup=-1,attachedPos=-1;bool active=false,metal=false,sparse=false;
    // T-832: 0 a bullet hole, else a ground decal (DecalKind); a wide one on
    // the terrain keeps the ground's heights under its 5 x 5 grid.
    unsigned char decal=0;bool grid=false;signed char lift[25]={};
    // T-946: victim team colour and race letter for race/team-tinted blood decals.
    unsigned char team=0,race=0,teamRgb[3]={0,0,0};
    // T-842: its settings (Settings::decal), so a change shows on marks already made.
    unsigned char profile=static_cast<unsigned char>(decals::Index(hitmarker::UnknownWeapon,decals::Hole));
    // T-852: a point on a skin triangle follows its deformed vertices.
    int skinTriangle=-1;
    float skinU=0,skinV=0,skinSide=1;
    // Actual single-hit HP loss backing hit-blood opacity/size scaling (< 0 when unscaled/other decals).
    float hitDamage=-1.f;
};
// Intrusive spatial, parent-grouped, hierarchical region and age lists:
// - O(1) age eviction with deferred dirty-cell bounds recomputation (P1-A02)
// - Generation-safe parent-grouped attached mark index with O(1) parent rejection
//   and O(k) parent deletion (P1-A03)
// - Conservative two-level 128 m region -> 32 m cell spatial index with exact
//   nearest-cell ordering & tie-breaks and optional camera coherence (P1-A04)
class Marks {
    using Cell=std::pair<int,int>;
    static constexpr int kCellSize=32;
    static constexpr int kRegionCells=4; // 4x4 cells = 128 m x 128 m regions
    static constexpr int kRegionSize=kCellSize*kRegionCells;
    struct CellBucket {
        int cx=0,cz=0;
        int regionIdx=-1;
        int head=-1;
        int terrainCount=0;
        float minY=1e30f,maxY=-1e30f,maxRadius=0.f;
        bool hasGrid=false;
        bool dirty=false;
        bool active=false;
    };
    struct RegionBucket {
        int rx=0,rz=0;
        int terrainCount=0;
        float minY=1e30f,maxY=-1e30f,maxRadius=0.f;
        bool hasGrid=false;
        bool dirty=false;
        std::uint16_t occupiedMask=0;
        std::uint8_t cellCount=0;
        int cellIdx[16]={-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1};
    };
    struct ParentGroup {
        unsigned parent=0;
        int parentHandle=0;
        int head=-1,tail=-1,count=0;
        int activePos=-1;
        int sameMaskNext=-1;
        float maxRadius=0.f;
        bool active=false;
        bool dirtyRadius=false;
    };
    struct AttachedRef {
        int id=-1;
        int group=-1;
    };
    struct GroupEval {
        std::uint32_t epoch=0;
        std::uint8_t accepted=0;
    };
    struct AcceptAllParents {};
    std::vector<Mark> slots_;
    std::vector<int> free_;
    std::vector<CellBucket> cellPool_;
    std::vector<int> freeCells_;
    std::vector<RegionBucket> regions_;
    std::unordered_map<std::uint64_t,int> regionMap_;
    std::vector<int> dirtyCells_;
    std::vector<int> dirtyRegions_;
    std::vector<ParentGroup> groups_;
    std::vector<int> freeGroups_;
    std::vector<int> activeGroups_;
    std::unordered_map<unsigned,int> maskedHead_;
    std::vector<int> dirtyGroups_;
    std::vector<AttachedRef> attached_;
    std::vector<int> dropScratch_;
    mutable std::vector<GroupEval> groupEval_;
    mutable std::uint32_t attachEpoch_=0;
    using DensityKey=std::tuple<int,int,int,int,int,int,int,int>;
    struct DensityHash {
        size_t operator()(const DensityKey& k)const noexcept {
            size_t h=static_cast<size_t>(std::get<0>(k));
            const auto mix=[&](int v){h^=static_cast<size_t>(v)+0x9e3779b9u+(h<<6)+(h>>2);};
            mix(std::get<1>(k));mix(std::get<2>(k));mix(std::get<3>(k));mix(std::get<4>(k));
            mix(std::get<5>(k));mix(std::get<6>(k));mix(std::get<7>(k));
            return h;
        }
    };
    std::unordered_map<DensityKey,int,DensityHash> density_;
    mutable std::vector<std::pair<float,int>> order_; // Nearby's per-frame scratch
    mutable std::uint64_t cachedCoherenceKey_=0;
    mutable std::uint64_t cachedSpatialEpoch_=0;
    mutable unsigned cachedClippedTerrain_=0;
    std::uint64_t spatialEpoch_=1;
    mutable std::uint64_t boundsRecomputes_=0;
    mutable std::uint64_t boundsVisitedMarks_=0;
    mutable std::uint64_t regionRejects_=0;
    mutable std::uint64_t cellRejects_=0;
    mutable std::uint64_t parentRejects_=0;
    mutable std::uint64_t coherenceHits_=0;
    int oldest_=-1,newest_=-1,count_=0,attachedCount_=0;
    // Experimental batched dirty-bounds recompute (off by default): mutators
    // only mark cells/regions/groups dirty and FlushDirty() runs once at the
    // next Nearby() query (or when batching is turned off). Visit order and
    // the bounds values handed to acceptCell are identical to the eager path.
    bool deferBounds_=false;

    static Cell At(Point p){return {static_cast<int>(std::floor(p.x/32)),static_cast<int>(std::floor(p.z/32))};}
    static int FloorDiv4(int v){return v>=0?(v>>2):-(((-v)+3)>>2);}
    static std::uint64_t PackRegion(int rx,int rz){
        return (static_cast<std::uint64_t>(static_cast<std::uint32_t>(rx))<<32)|static_cast<std::uint32_t>(rz);
    }
    static int LocalCellSlot(int cx,int cz,int rx,int rz){
        return (cz-rz*kRegionCells)*kRegionCells+(cx-rx*kRegionCells);
    }
    int FindCellIdx(int cx,int cz)const {
        const int rx=FloorDiv4(cx),rz=FloorDiv4(cz);
        const auto it=regionMap_.find(PackRegion(rx,rz));
        if(it==regionMap_.end())return -1;
        return regions_[it->second].cellIdx[LocalCellSlot(cx,cz,rx,rz)];
    }
    int GetOrCreateCellIdx(int cx,int cz) {
        const int rx=FloorDiv4(cx),rz=FloorDiv4(cz);
        const std::uint64_t rkey=PackRegion(rx,rz);
        int rIdx=-1;
        const auto it=regionMap_.find(rkey);
        if(it!=regionMap_.end()) {
            rIdx=it->second;
        } else {
            rIdx=static_cast<int>(regions_.size());
            RegionBucket rb{};
            rb.rx=rx;rb.rz=rz;
            regions_.push_back(rb);
            regionMap_.emplace(rkey,rIdx);
        }
        auto& rb=regions_[rIdx];
        const int slot=LocalCellSlot(cx,cz,rx,rz);
        int cIdx=rb.cellIdx[slot];
        if(cIdx>=0)return cIdx;
        if(freeCells_.empty()){cIdx=static_cast<int>(cellPool_.size());cellPool_.emplace_back();}
        else{cIdx=freeCells_.back();freeCells_.pop_back();}
        auto& c=cellPool_[cIdx];
        c=CellBucket{};
        c.cx=cx;c.cz=cz;c.regionIdx=rIdx;c.active=true;
        rb.cellIdx[slot]=cIdx;
        rb.occupiedMask=static_cast<std::uint16_t>(rb.occupiedMask|(1u<<slot));
        ++rb.cellCount;
        return cIdx;
    }
    void MarkRegionDirty(int rIdx) {
        if(rIdx<0 || static_cast<size_t>(rIdx)>=regions_.size())return;
        auto& rb=regions_[rIdx];
        if(!rb.dirty){rb.dirty=true;dirtyRegions_.push_back(rIdx);}
    }
    void RecomputeCellBounds(CellBucket& b)const {
        ++boundsRecomputes_;
        b.terrainCount=0;b.minY=1e30f;b.maxY=-1e30f;b.maxRadius=0.f;b.hasGrid=false;
        for(int cur=b.head;cur>=0;cur=slots_[cur].cellNext){
            ++boundsVisitedMarks_;
            const auto& m=slots_[cur];
            if(m.parent)continue;
            ++b.terrainCount;
            if(m.point.y<b.minY)b.minY=m.point.y;
            if(m.point.y>b.maxY)b.maxY=m.point.y;
            if(m.radius>b.maxRadius)b.maxRadius=m.radius;
            if(m.grid)b.hasGrid=true;
        }
    }
    void RecomputeRegionBounds(RegionBucket& rb)const {
        rb.terrainCount=0;rb.minY=1e30f;rb.maxY=-1e30f;rb.maxRadius=0.f;rb.hasGrid=false;
        std::uint16_t mask=rb.occupiedMask;
        while(mask){
            const std::uint16_t bit=static_cast<std::uint16_t>(mask&static_cast<std::uint16_t>(-static_cast<int>(mask)));
            int slot=0;for(std::uint16_t t=bit;t>1;t>>=1)++slot;
            mask=static_cast<std::uint16_t>(mask^bit);
            const int cIdx=rb.cellIdx[slot];
            if(cIdx<0)continue;
            const auto& c=cellPool_[cIdx];
            if(c.terrainCount<=0)continue;
            rb.terrainCount+=c.terrainCount;
            if(c.minY<rb.minY)rb.minY=c.minY;
            if(c.maxY>rb.maxY)rb.maxY=c.maxY;
            if(c.maxRadius>rb.maxRadius)rb.maxRadius=c.maxRadius;
            if(c.hasGrid)rb.hasGrid=true;
        }
    }
    void EraseRegionAt(int rIdx) {
        const auto rkey=PackRegion(regions_[rIdx].rx,regions_[rIdx].rz);
        regionMap_.erase(rkey);
        const int last=static_cast<int>(regions_.size())-1;
        if(rIdx!=last) {
            regions_[rIdx]=regions_[last];
            auto& moved=regions_[rIdx];
            regionMap_[PackRegion(moved.rx,moved.rz)]=rIdx;
            std::uint16_t mask=moved.occupiedMask;
            while(mask){
                const std::uint16_t bit=static_cast<std::uint16_t>(mask&static_cast<std::uint16_t>(-static_cast<int>(mask)));
                int slot=0;for(std::uint16_t t=bit;t>1;t>>=1)++slot;
                mask=static_cast<std::uint16_t>(mask^bit);
                if(moved.cellIdx[slot]>=0)cellPool_[moved.cellIdx[slot]].regionIdx=rIdx;
            }
        }
        regions_.pop_back();
    }
    void FlushDirty() {
        for(int cIdx:dirtyCells_) {
            if(cIdx<0 || static_cast<size_t>(cIdx)>=cellPool_.size())continue;
            auto& c=cellPool_[cIdx];
            if(!c.active || !c.dirty)continue;
            c.dirty=false;
            RecomputeCellBounds(c);
            MarkRegionDirty(c.regionIdx);
        }
        dirtyCells_.clear();
        if(!dirtyRegions_.empty()) {
            // Recompute non-empty regions first, then erase empty ones from highest index down.
            std::vector<int> emptyRegions;
            for(int rIdx:dirtyRegions_) {
                if(rIdx<0 || static_cast<size_t>(rIdx)>=regions_.size())continue;
                auto& rb=regions_[rIdx];
                if(!rb.dirty)continue;
                rb.dirty=false;
                if(rb.occupiedMask==0)emptyRegions.push_back(rIdx);
                else RecomputeRegionBounds(rb);
            }
            dirtyRegions_.clear();
            if(!emptyRegions.empty()) {
                std::sort(emptyRegions.begin(),emptyRegions.end(),std::greater<int>());
                for(int rIdx:emptyRegions) {
                    if(rIdx>=0 && static_cast<size_t>(rIdx)<regions_.size() && regions_[rIdx].occupiedMask==0)
                        EraseRegionAt(rIdx);
                }
            }
        }
        for(int gIdx:dirtyGroups_) {
            if(gIdx<0 || static_cast<size_t>(gIdx)>=groups_.size())continue;
            auto& g=groups_[gIdx];
            if(!g.active || !g.dirtyRadius)continue;
            g.dirtyRadius=false;
            float maxR=0.f;
            for(int cur=g.head;cur>=0;cur=slots_[cur].parentNext)
                if(slots_[cur].radius>maxR)maxR=slots_[cur].radius;
            g.maxRadius=maxR;
        }
        dirtyGroups_.clear();
    }
    int FindOrCreateParentGroup(unsigned parent,int parentHandle) {
        const auto it=maskedHead_.find(parent);
        if(it!=maskedHead_.end()) {
            for(int cur=it->second;cur>=0;cur=groups_[cur].sameMaskNext)
                if(groups_[cur].parentHandle==parentHandle)return cur;
        }
        int gIdx=-1;
        if(freeGroups_.empty()){gIdx=static_cast<int>(groups_.size());groups_.emplace_back();}
        else{gIdx=freeGroups_.back();freeGroups_.pop_back();}
        auto& g=groups_[gIdx];
        g=ParentGroup{};
        g.parent=parent;
        g.parentHandle=parentHandle;
        g.active=true;
        g.activePos=static_cast<int>(activeGroups_.size());
        activeGroups_.push_back(gIdx);
        g.sameMaskNext=(it!=maskedHead_.end())?it->second:-1;
        maskedHead_[parent]=gIdx;
        return gIdx;
    }
    void ReleaseParentGroup(int gIdx) {
        auto& g=groups_[gIdx];
        // Unlink from maskedHead_[g.parent]
        const auto it=maskedHead_.find(g.parent);
        if(it!=maskedHead_.end()) {
            if(it->second==gIdx) {
                if(g.sameMaskNext>=0)it->second=g.sameMaskNext;
                else maskedHead_.erase(it);
            } else {
                for(int prev=it->second;prev>=0;prev=groups_[prev].sameMaskNext) {
                    if(groups_[prev].sameMaskNext==gIdx){groups_[prev].sameMaskNext=g.sameMaskNext;break;}
                }
            }
        }
        // Swap-and-pop from activeGroups_
        const int pos=g.activePos;
        if(pos>=0 && static_cast<size_t>(pos)<activeGroups_.size()) {
            const int lastIdx=activeGroups_.back();
            activeGroups_[pos]=lastIdx;
            groups_[lastIdx].activePos=pos;
            activeGroups_.pop_back();
        }
        g.active=false;g.activePos=-1;g.sameMaskNext=-1;g.dirtyRadius=false;
        freeGroups_.push_back(gIdx);
    }
    void RemoveUnlink(int id,bool deferBounds) {
        if(id<0 || static_cast<size_t>(id)>=slots_.size() || !slots_[id].active)return;
        auto& m=slots_[id];const auto cell=At(m.point);
        if(m.sparse){const auto at=density_.find(DensityAt(m));if(at!=density_.end() && at->second==id)density_.erase(at);}
        const int cIdx=FindCellIdx(cell.first,cell.second);
        if(m.cellPrev>=0)slots_[m.cellPrev].cellNext=m.cellNext;
        else if(cIdx>=0)cellPool_[cIdx].head=m.cellNext;
        if(m.cellNext>=0)slots_[m.cellNext].cellPrev=m.cellPrev;
        if(cIdx>=0) {
            auto& b=cellPool_[cIdx];
            const int rIdx=b.regionIdx;
            if(b.head<0) {
                auto& rb=regions_[rIdx];
                const int slot=LocalCellSlot(b.cx,b.cz,rb.rx,rb.rz);
                rb.cellIdx[slot]=-1;
                rb.occupiedMask=static_cast<std::uint16_t>(rb.occupiedMask&~static_cast<std::uint16_t>(1u<<slot));
                if(rb.cellCount>0)--rb.cellCount;
                b.active=false;b.dirty=false;b.terrainCount=0;
                freeCells_.push_back(cIdx);
                MarkRegionDirty(rIdx);
            } else if(!m.parent) {
                --b.terrainCount;
                const bool need=b.terrainCount<=0 || m.point.y<=b.minY || m.point.y>=b.maxY || m.radius>=b.maxRadius || m.grid;
                if(need) {
                    if(deferBounds) {
                        if(!b.dirty){b.dirty=true;dirtyCells_.push_back(cIdx);}
                    } else {
                        RecomputeCellBounds(b);
                        MarkRegionDirty(rIdx);
                    }
                } else {
                    --regions_[rIdx].terrainCount;
                }
            }
            ++spatialEpoch_;
        }
        if(m.older>=0)slots_[m.older].newer=m.newer;else oldest_=m.newer;
        if(m.newer>=0)slots_[m.newer].older=m.older;else newest_=m.older;
        if(m.parentGroup>=0) {
            const int gIdx=m.parentGroup;
            auto& g=groups_[gIdx];
            if(m.parentPrev>=0)slots_[m.parentPrev].parentNext=m.parentNext;else g.head=m.parentNext;
            if(m.parentNext>=0)slots_[m.parentNext].parentPrev=m.parentPrev;else g.tail=m.parentPrev;
            m.parentPrev=m.parentNext=m.parentGroup=-1;
            const int aPos=m.attachedPos;
            if(aPos>=0 && static_cast<size_t>(aPos)<attached_.size()) {
                const AttachedRef last=attached_.back();
                attached_[aPos]=last;
                slots_[last.id].attachedPos=aPos;
                attached_.pop_back();
            }
            m.attachedPos=-1;
            --g.count;--attachedCount_;
            if(g.count<=0) {
                ReleaseParentGroup(gIdx);
            } else if(m.radius>=g.maxRadius) {
                if(deferBounds) {
                    if(!g.dirtyRadius){g.dirtyRadius=true;dirtyGroups_.push_back(gIdx);}
                } else {
                    float maxR=0.f;
                    for(int cur=g.head;cur>=0;cur=slots_[cur].parentNext)
                        if(slots_[cur].radius>maxR)maxR=slots_[cur].radius;
                    g.maxRadius=maxR;
                }
            }
        }
        m.active=false;free_.push_back(id);--count_;
    }
    static DensityKey DensityAt(const Mark& m){
        const Point p=m.parent?m.localPoint:m.point,n=m.parent?m.localNormal:m.normal;
        float cell=m.decal?1.f:.5f;int level=0;
        while(cell<m.radius && cell<16){cell*=2;++level;}
        int face=0;if(std::fabs(n.y)>std::fabs(n.x))face=1;
        if(std::fabs(n.z)>(face?std::fabs(n.y):std::fabs(n.x)))face=2;
        const float component=face==0?n.x:face==1?n.y:n.z;
        return {m.ParentHandle(),static_cast<int>(m.profile)*8+m.decal*2+(m.metal?1:0),level,
            static_cast<int>(std::floor(p.x/cell)),static_cast<int>(std::floor(p.y/cell)),static_cast<int>(std::floor(p.z/cell)),
            2*face+(component<0?1:0),m.skinTriangle};
    }
    void TouchAge(int id,double born){
        auto& old=slots_[id];
        if(born<=old.born)return;
        old.born=born;
        if(id!=newest_){
            if(old.older>=0)slots_[old.older].newer=old.newer;else oldest_=old.newer;
            if(old.newer>=0)slots_[old.newer].older=old.older;
            old.older=newest_;old.newer=-1;slots_[newest_].newer=id;newest_=id;
        }
    }
public:
    int Count()const{return count_;}
    int Attached()const{return attachedCount_;}
    // Batched dirty-bounds switch: turning it off flushes any pending bounds.
    void SetDeferredBounds(bool on) {
        if(deferBounds_==on)return;
        deferBounds_=on;
        if(!on && HasPendingBounds())FlushDirty();
    }
    bool DeferredBounds()const{return deferBounds_;}
    bool HasPendingBounds()const{return !dirtyCells_.empty() || !dirtyRegions_.empty() || !dirtyGroups_.empty();}
    bool HasAttachments()const{return attachedCount_>0;}
    size_t Allocated()const{return slots_.size();}
    size_t RegionCount()const{return regions_.size();}
    size_t ParentGroupCount()const{return activeGroups_.size();}
    std::uint64_t SpatialEpoch()const{return spatialEpoch_;}
    std::uint64_t BoundsRecomputes()const{return boundsRecomputes_;}
    std::uint64_t BoundsVisitedMarks()const{return boundsVisitedMarks_;}
    std::uint64_t RegionRejects()const{return regionRejects_;}
    std::uint64_t CellRejects()const{return cellRejects_;}
    std::uint64_t ParentRejects()const{return parentRejects_;}
    std::uint64_t CoherenceHits()const{return coherenceHits_;}
    unsigned LastCachedClippedTerrain()const{return cachedClippedTerrain_;}
    void ResetStats()const{boundsRecomputes_=boundsVisitedMarks_=regionRejects_=cellRejects_=parentRejects_=coherenceHits_=0;}
    void Clear(){
        slots_.clear();free_.clear();
        cellPool_.clear();freeCells_.clear();
        regions_.clear();regionMap_.clear();
        dirtyCells_.clear();dirtyRegions_.clear();
        groups_.clear();freeGroups_.clear();activeGroups_.clear();maskedHead_.clear();dirtyGroups_.clear();
        attached_.clear();dropScratch_.clear();groupEval_.clear();attachEpoch_=0;
        density_.clear();order_.clear();
        cachedCoherenceKey_=0;cachedSpatialEpoch_=0;cachedClippedTerrain_=0;
        ++spatialEpoch_;
        oldest_=newest_=-1;count_=0;attachedCount_=0;
    }
    // A hull's holes go with the hull: once the engine deletes (or re-adds) the
    // object, its marks are dropped directly from its parent group in O(k log k)
    // while preserving exact legacy attached_ swap-and-pop order (P0-01/P1-A03).
    int DropParent(unsigned parent){
        if(!parent)return 0;
        const auto it=maskedHead_.find(parent);
        if(it==maskedHead_.end())return 0;
        dropScratch_.clear();
        for(int gIdx=it->second;gIdx>=0;gIdx=groups_[gIdx].sameMaskNext) {
            for(int id=groups_[gIdx].head;id>=0;id=slots_[id].parentNext)
                dropScratch_.push_back(id);
        }
        if(dropScratch_.empty())return 0;
        if(dropScratch_.size()>1) {
            std::sort(dropScratch_.begin(),dropScratch_.end(),
                [this](int a,int b){return slots_[a].attachedPos<slots_[b].attachedPos;});
        }
        const int dropped=static_cast<int>(dropScratch_.size());
        for(int id:dropScratch_) RemoveUnlink(id,true);
        dropScratch_.clear();
        if(!deferBounds_)FlushDirty();
        return dropped;
    }
    // Generation-safe parent drop: removes only marks matching the exact 32-bit handle,
    // preserving exact legacy attached_ swap-and-pop order for surviving marks.
    int DropParentHandle(int fullHandle){
        if(!fullHandle)return 0;
        const unsigned masked=static_cast<unsigned>(fullHandle)&0xfffffu;
        const auto it=maskedHead_.find(masked);
        if(it==maskedHead_.end())return 0;
        int gIdx=-1;
        for(int cur=it->second;cur>=0;cur=groups_[cur].sameMaskNext)
            if(groups_[cur].parentHandle==fullHandle){gIdx=cur;break;}
        if(gIdx<0)return 0;
        dropScratch_.clear();
        for(int id=groups_[gIdx].head;id>=0;id=slots_[id].parentNext)
            dropScratch_.push_back(id);
        if(dropScratch_.empty())return 0;
        if(dropScratch_.size()>1) {
            std::sort(dropScratch_.begin(),dropScratch_.end(),
                [this](int a,int b){return slots_[a].attachedPos<slots_[b].attachedPos;});
        }
        const int dropped=static_cast<int>(dropScratch_.size());
        for(int id:dropScratch_) RemoveUnlink(id,true);
        dropScratch_.clear();
        if(!deferBounds_)FlushDirty();
        return dropped;
    }
    void Remove(int id){
        RemoveUnlink(id,deferBounds_);
        if(!deferBounds_ && !dirtyRegions_.empty())FlushDirty();
    }
    void Expire(double now,float life){
        bool any=false;
        while(oldest_>=0 && now-slots_[oldest_].born>=life){RemoveUnlink(oldest_,true);any=true;}
        if(any && !deferBounds_)FlushDirty();
    }
    bool Push(Mark mark,int capacity){
        if(capacity<1 || capacity>1048576 || !Finite(mark.point) || !Unit(mark.normal) ||
            !std::isfinite(mark.born) || mark.born<0 || !std::isfinite(mark.radius) || mark.radius<=0)return false;
        // Avoid float-to-int overflow in the spatial index on malformed input.
        if(std::fabs(mark.point.x)>1000000 || std::fabs(mark.point.z)>1000000)return false;
        if(count_>=capacity) {
            while(count_>=capacity)RemoveUnlink(oldest_,true);
            if(!deferBounds_)FlushDirty();
        }
        int id;
        if(free_.empty()){id=static_cast<int>(slots_.size());slots_.push_back({});}else{id=free_.back();free_.pop_back();}
        const auto cell=At(mark.point);
        const int cIdx=GetOrCreateCellIdx(cell.first,cell.second);
        auto& bucket=cellPool_[cIdx];
        mark.cellPrev=-1;mark.cellNext=bucket.head;if(mark.cellNext>=0)slots_[mark.cellNext].cellPrev=id;
        mark.older=newest_;mark.newer=-1;mark.active=true;mark.sparse=false;
        if(mark.parent) {
            const int gIdx=FindOrCreateParentGroup(mark.parent,mark.ParentHandle());
            auto& g=groups_[gIdx];
            mark.parentPrev=g.tail;mark.parentNext=-1;mark.parentGroup=gIdx;
            if(g.tail>=0)slots_[g.tail].parentNext=id;else g.head=id;
            g.tail=id;++g.count;++attachedCount_;
            if(mark.radius>g.maxRadius)g.maxRadius=mark.radius;
            mark.attachedPos=static_cast<int>(attached_.size());
            attached_.push_back({id,gIdx});
        } else {
            mark.parentPrev=mark.parentNext=mark.parentGroup=mark.attachedPos=-1;
        }
        if(newest_>=0)slots_[newest_].newer=id;else oldest_=id;
        newest_=id;slots_[id]=mark;bucket.head=id;
        if(!mark.parent){
            ++bucket.terrainCount;
            if(mark.point.y<bucket.minY)bucket.minY=mark.point.y;
            if(mark.point.y>bucket.maxY)bucket.maxY=mark.point.y;
            if(mark.radius>bucket.maxRadius)bucket.maxRadius=mark.radius;
            if(mark.grid)bucket.hasGrid=true;
            auto& rb=regions_[bucket.regionIdx];
            ++rb.terrainCount;
            if(mark.point.y<rb.minY)rb.minY=mark.point.y;
            if(mark.point.y>rb.maxY)rb.maxY=mark.point.y;
            if(mark.radius>rb.maxRadius)rb.maxRadius=mark.radius;
            if(mark.grid)rb.hasGrid=true;
        }
        ++spatialEpoch_;
        ++count_;return true;
    }
    // Keep a battle scar rather than thousands of indistinguishable overlays.
    // Repeated hits refresh the existing scar without changing its position,
    // seed or geometry. Separate faces, profiles, parents and skin triangles
    // retain separate marks. Raw Push remains available for exact fixtures.
    bool PushSparse(Mark mark,int capacity){
        const Point point=mark.parent?mark.localPoint:mark.point,normal=mark.parent?mark.localNormal:mark.normal;
        if(capacity<1 || capacity>1048576 || !Finite(point) || !Finite(normal) || !Finite(mark.point) || !std::isfinite(mark.radius) || mark.radius<=0 ||
           !std::isfinite(mark.born) || mark.born<0 || std::fabs(point.x)>1e6f || std::fabs(point.y)>1e6f || std::fabs(point.z)>1e6f || !Unit(mark.normal))return false;
        const auto key=DensityAt(mark);const auto at=density_.find(key);
        if(at!=density_.end()){
            TouchAge(at->second,mark.born);
            return true;
        }
        if(!Push(mark,(std::min)(capacity,16384)))return false;
        slots_[newest_].sparse=true;density_.emplace(key,newest_);return true;
    }
    // T-946: when stack is true, hit-blood decals overlay on top of each other.
    // When stack is false (CS 1.6 mode), overlapping hit-blood decals coalesce
    // without disturbing pilot death blood pools, which always stack separately.
    bool PushBlood(Mark mark,int capacity,bool stack){
        if(mark.decal!=kHIT_BLOOD_MARK || stack)return Push(mark,capacity);
        if(capacity<1 || capacity>1048576 || !Finite(mark.point) || !Unit(mark.normal) ||
           !std::isfinite(mark.born) || mark.born<0 || !std::isfinite(mark.radius) || mark.radius<=0 ||
           std::fabs(mark.point.x)>1e6f || std::fabs(mark.point.z)>1e6f)return false;
        const auto baseCell=At(mark.point);
        for(int dx=-1;dx<=1;++dx)for(int dz=-1;dz<=1;++dz){
            const int cIdx=FindCellIdx(baseCell.first+dx,baseCell.second+dz);
            if(cIdx<0)continue;
            auto& bucket=cellPool_[cIdx];
            for(int id=bucket.head;id>=0;id=slots_[id].cellNext){
                const auto& old=slots_[id];
                if(old.decal!=kHIT_BLOOD_MARK || old.parent!=mark.parent)continue;
                const Point d=Add(mark.point,Scale(old.point,-1));
                const float minSep=.75f*(old.radius+mark.radius);
                if(Dot(d,d)<minSep*minSep){
                    TouchAge(id,mark.born);
                    auto& merged=slots_[id];
                    if(mark.hitDamage>merged.hitDamage) {
                        merged.hitDamage=mark.hitDamage;
                        merged.team=mark.team;merged.race=mark.race;
                        for(int c=0;c<3;++c)merged.teamRgb[c]=mark.teamRgb[c];
                    }
                    if(mark.radius>merged.radius){
                        merged.radius=mark.radius;
                        if(!merged.parent) {
                            if(merged.radius>bucket.maxRadius)bucket.maxRadius=merged.radius;
                            auto& rb=regions_[bucket.regionIdx];
                            if(merged.radius>rb.maxRadius)rb.maxRadius=merged.radius;
                            ++spatialEpoch_;
                        } else if(merged.parentGroup>=0) {
                            auto& g=groups_[merged.parentGroup];
                            if(merged.radius>g.maxRadius)g.maxRadius=merged.radius;
                        }
                    }
                    return true;
                }
            }
        }
        return PushSparse(mark,capacity);
    }
    // Hull marks first in exact legacy attached_ visitation order (preserving
    // swap-and-pop removal order and early-exit budget semantics) with lazy
    // per-parent conservative rejection cached once per parent group; then
    // occupied ground regions (128 m) -> cells (32 m) within range, nearest
    // first with exact (distance, cell.head) tie-breaks.
    template<class Visit,class CellAccept,class ParentAccept>
    void Nearby(Point camera,float range,Visit visit,CellAccept acceptCell,ParentAccept acceptParent,std::uint64_t coherenceKey=0,bool* rejectParentFlag=nullptr)const {
        // Batched dirty bounds catch up once at the query, before any bounds or
        // group radius is read; the resulting values equal the eager path's.
        if(HasPendingBounds())const_cast<Marks*>(this)->FlushDirty();
        if(!attached_.empty()) {
            if constexpr (std::is_same<typename std::decay<ParentAccept>::type,AcceptAllParents>::value) {
                for(const auto& ref:attached_)
                    if(!visit(ref.id,slots_[ref.id]))return;
            } else {
                if(groupEval_.size()<groups_.size())groupEval_.resize(groups_.size());
                if(++attachEpoch_==0) {
                    attachEpoch_=1;
                    for(auto& e:groupEval_)e.epoch=0;
                }
                const std::uint32_t epoch=attachEpoch_;
                auto* eval=groupEval_.data();
                for(const auto& ref:attached_) {
                    auto& ge=eval[ref.group];
                    if(ge.epoch!=epoch) {
                        ge.epoch=epoch;
                        const auto& g=groups_[ref.group];
                        ge.accepted=acceptParent(g.parent,g.parentHandle,g.count,g.maxRadius)?1u:0u;
                    }
                    if(!ge.accepted) {
                        ++parentRejects_;
                        continue;
                    }
                    if(!visit(ref.id,slots_[ref.id]))return;
                    if(rejectParentFlag && *rejectParentFlag) {
                        ge.accepted=0u;
                        *rejectParentFlag=false;
                    }
                }
            }
        }
        if(!Finite(camera) || !std::isfinite(range) || range<=0 || regions_.empty())return;
        const float square=range*range;
        const bool coherent=(coherenceKey!=0 && coherenceKey==cachedCoherenceKey_ && spatialEpoch_==cachedSpatialEpoch_);
        if(coherent) {
            ++coherenceHits_;
        } else {
            order_.clear();
            unsigned rejectedTerrain=0;
            const auto considerRegion=[&](const RegionBucket& rb){
                if(rb.terrainCount<=0)return;
                const float rx0=static_cast<float>(rb.rx*kRegionSize),rz0=static_cast<float>(rb.rz*kRegionSize);
                const float rdx=(std::max)({rx0-camera.x,0.f,camera.x-(rx0+kRegionSize)});
                const float rdz=(std::max)({rz0-camera.z,0.f,camera.z-(rz0+kRegionSize)});
                if(rdx*rdx+rdz*rdz>square)return;
                if(rb.cellCount>1 && !acceptCell(rx0,rb.minY,rz0,rx0+kRegionSize,rb.maxY,rz0+kRegionSize,rb.maxRadius,rb.hasGrid,rb.terrainCount)) {
                    regionRejects_+=static_cast<std::uint64_t>(rb.terrainCount);
                    rejectedTerrain+=static_cast<unsigned>(rb.terrainCount);
                    return;
                }
                std::uint16_t mask=rb.occupiedMask;
                while(mask) {
                    const std::uint16_t bit=static_cast<std::uint16_t>(mask&static_cast<std::uint16_t>(-static_cast<int>(mask)));
                    int slot=0;for(std::uint16_t t=bit;t>1;t>>=1)++slot;
                    mask=static_cast<std::uint16_t>(mask^bit);
                    const int cIdx=rb.cellIdx[slot];
                    if(cIdx<0)continue;
                    const auto& b=cellPool_[cIdx];
                    if(b.terrainCount<=0)continue;
                    const float x=static_cast<float>(b.cx*kCellSize),z=static_cast<float>(b.cz*kCellSize);
                    const float dx=(std::max)({x-camera.x,0.f,camera.x-(x+kCellSize)}),dz=(std::max)({z-camera.z,0.f,camera.z-(z+kCellSize)});
                    const float d=dx*dx+dz*dz;
                    if(d<=square) {
                        if(acceptCell(x,b.minY,z,x+kCellSize,b.maxY,z+kCellSize,b.maxRadius,b.hasGrid,b.terrainCount))
                            order_.emplace_back(d,b.head);
                        else {
                            cellRejects_+=static_cast<std::uint64_t>(b.terrainCount);
                            rejectedTerrain+=static_cast<unsigned>(b.terrainCount);
                        }
                    }
                }
            };
            if(std::fabs(camera.x)<=2e6f && std::fabs(camera.z)<=2e6f && range<=2e6f) {
                const int rx0=FloorDiv4(static_cast<int>(std::floor((camera.x-range)/kCellSize)));
                const int rx1=FloorDiv4(static_cast<int>(std::floor((camera.x+range)/kCellSize)));
                const int rz0=FloorDiv4(static_cast<int>(std::floor((camera.z-range)/kCellSize)));
                const int rz1=FloorDiv4(static_cast<int>(std::floor((camera.z+range)/kCellSize)));
                const double boxRegions=static_cast<double>(rx1-rx0+1)*static_cast<double>(rz1-rz0+1);
                if(boxRegions>0 && boxRegions*2.0<static_cast<double>(regions_.size())) {
                    for(int rx=rx0;rx<=rx1;++rx)for(int rz=rz0;rz<=rz1;++rz) {
                        const auto it=regionMap_.find(PackRegion(rx,rz));
                        if(it!=regionMap_.end())considerRegion(regions_[it->second]);
                    }
                } else {
                    for(const auto& rb:regions_)considerRegion(rb);
                }
            } else {
                for(const auto& rb:regions_)considerRegion(rb);
            }
            if(order_.size()>1)std::sort(order_.begin(),order_.end());
            if(coherenceKey!=0) {
                cachedCoherenceKey_=coherenceKey;
                cachedSpatialEpoch_=spatialEpoch_;
                cachedClippedTerrain_=rejectedTerrain;
            } else {
                cachedCoherenceKey_=0;
            }
        }
        for(const auto& cell:order_)
            for(int id=cell.second;id>=0;id=slots_[id].cellNext){
                const auto& m=slots_[id];
                const float px=m.point.x-camera.x,pz=m.point.z-camera.z;
                if(!m.parent && px*px+pz*pz<=square)if(!visit(id,m))return;
            }
    }
    template<class Visit,class CellAccept> void Nearby(Point camera,float range,Visit visit,CellAccept acceptCell)const {
        Nearby(camera,range,visit,acceptCell,AcceptAllParents{},0);
    }
    template<class Visit> void Nearby(Point camera,float range,Visit visit)const {
        Nearby(camera,range,visit,[](float,float,float,float,float,float,float,bool,int){return true;},AcceptAllParents{},0);
    }
};
struct Number {Point point{};double born=0;long amount=0;bool healing=false;unsigned seed=0;int victim=0;bool stacked=false;};
struct Pending {int victim=0;long before=0,maximum=0;float requested=0;Point point{};};
// A service truck restores hull directly, +healthRate per second in small
// per-turn steps, without a PreDamage event (T-818 probe: ivserv +2 per turn,
// its PreDamage calls carry 0). Hull gains of a unit beside a working medic
// are summed and shown once per kMEND_SECONDS, and when the repair stops.
inline constexpr double kMEND_SECONDS=1.0;
struct Mend {long hull=0,gained=0;double since=0,seen=0;Point point{};};
class Numbers {
    std::map<int,Pending> pending_;
    std::map<int,Mend> mending_;
    std::vector<Number> visible_;
    unsigned sequence_=0;
    void Emit(int victim,Point point,double now,long amount,bool healing,const Settings& s){
        if(amount<=0 || !Finite(point) || !std::isfinite(now) || now<0)return;
        if(s.stack)for(auto& n:visible_)if(n.stacked && n.victim==victim && n.healing==healing && now>=n.born && now-n.born<s.numberLife){
            const long room=(std::numeric_limits<long>::max)()-n.amount;
            n.amount+= (std::min)(amount,room);n.point=point;n.born=now;return;
        }
        while(visible_.size()>=static_cast<size_t>((std::max)(1,s.numberLimit)))visible_.erase(visible_.begin());
        visible_.push_back({point,now,amount,healing,++sequence_,victim,s.stack});
    }
public:
    void Clear(){pending_.clear();mending_.clear();visible_.clear();sequence_=0;}
    const std::vector<Number>& Visible()const{return visible_;}
    size_t PendingCount()const{return pending_.size();}
    size_t MendingCount()const{return mending_.size();}
    void Resolve(int victim,long after,double now,const Settings& s,bool exists=true){
        const auto at=pending_.find(victim);if(at==pending_.end())return;
        const auto event=at->second;pending_.erase(at);if(!exists || !s.numbers)return;
        const long before=(std::max)(0L,event.before);
        after=(std::max)(0L,after);if(event.maximum>0)after=(std::min)(after,event.maximum);
        const long change=after-before;
        if((event.requested>0 && change>=0) || (event.requested<0 && change<=0) || !change)return;
        const bool healing=change>0;
        // A gain this event already explains is not a medic's repair too.
        if(healing){const auto mend=mending_.find(victim);if(mend!=mending_.end())mend->second.hull=after;}
        if((healing&&!s.healing) || (!healing&&!s.damage))return;
        Emit(victim,event.point,now,healing?change:-change,healing,s);
    }
    // Once per turn for each unit beside a working medic; Turn() closes the
    // repairs of units no longer reported.
    void Mending(int unit,long hull,long maximum,Point point,double now,const Settings& s){
        if(!unit || !s.numbers || !s.healing || !Finite(point) || !std::isfinite(now) || now<0)return;
        hull=(std::max)(0L,hull);if(maximum>0)hull=(std::min)(hull,maximum);
        const auto at=mending_.find(unit);
        if(at==mending_.end()){if(mending_.size()<1024)mending_[unit]={hull,0,now,now,point};return;}
        auto& m=at->second;
        if(hull>m.hull){if(!m.gained)m.since=now;m.gained+=hull-m.hull;}
        m.hull=hull;m.seen=now;m.point=point;
        if(m.gained>0 && now-m.since>=kMEND_SECONDS-1e-6){Emit(unit,m.point,now,m.gained,true,s);m.gained=0;}
    }
    void Observe(int victim,long before,long maximum,float requested,Point point,bool eligible,double now,const Settings& s){
        Resolve(victim,before,now,s);
        if(!victim || !eligible || !s.numbers || !std::isfinite(requested) || requested==0 || !Finite(point))return;
        if(pending_.size()<1024)pending_[victim]={victim,before,maximum,requested,point};
    }
    void Forget(int victim){pending_.erase(victim);mending_.erase(victim);for(auto& n:visible_)if(n.victim==victim)n.stacked=false;}
    template<class Health> void Turn(double now,const Settings& s,Health health){
        std::vector<int> victims;for(const auto& hit:pending_)victims.push_back(hit.first);
        for(int victim:victims){long after=0;const bool exists=health(victim,after);Resolve(victim,after,now,s,exists);}
        // Repairs no longer reported (medic gone, moved off, or the scan stopped).
        for(auto at=mending_.begin();at!=mending_.end();) {
            if(std::isfinite(now) && now-at->second.seen<=.2)++at;
            else {if(s.numbers && s.healing)Emit(at->first,at->second.point,now,at->second.gained,true,s);at=mending_.erase(at);}
        }
        if(!s.numbers || !s.healing)mending_.clear();
        visible_.erase(std::remove_if(visible_.begin(),visible_.end(),[&](const Number& n){return now<n.born || now-n.born>=s.numberLife;}),visible_.end());
    }
};
inline Point Animated(const Number& n,double now,const Settings& s){
    const float t=(std::clamp)(static_cast<float>((now-n.born)/s.numberLife),0.f,1.f);
    const float side=(n.seed&1)?1.f:-1.f;
    Point out=n.point;out.y+=s.height+s.rise*t;
    if(s.motion==1){out.x+=side*s.spread*t;out.y+=s.rise*2*t*(1-t);}
    else if(s.motion==2){const float angle=static_cast<float>(n.seed%97)*.647f;out.x+=std::cos(angle)*s.spread*t;out.z+=std::sin(angle)*s.spread*t;}
    else if(s.motion==3){out.x+=side*s.spread*std::sin(t*3.14159265f)*.3f;out.y+=s.rise*std::sin(t*3.14159265f)*.25f;}
    return out;
}
// Measures actual single-hit HP loss and enforces per-victim cooldown & friendly-fire suppression
// for hit-blood splatters (both allied and enemy targets).
class AlliedBloodTracker {
    struct Note {float lastFinal=0;long hpBefore=0;double at=0;bool sawPositive=false,sawZero=false;};
    struct Pending {Mark mark;int victim=0,attacker=0;long hpBefore=0;double born=0;bool allied=false,sawPositive=false,sawZero=false;float finalDamage=0.f,fallbackDamage=0.f;};
    std::map<std::pair<int,int>,Note> notes_;
    std::map<int,Note> alliedNotes_,victimNotes_;
    std::map<int,double> hitCooldown_;
    std::vector<Pending> pending_;
    static bool NearTime(double a,double b,double span){return std::isfinite(a) && std::isfinite(b) && std::fabs(a-b)<=span;}
    void RefreshPendingFromNotes(Pending& p,double now)const {
        const auto exactIt=notes_.find({p.victim,p.attacker});
        if(exactIt!=notes_.end() && exactIt->second.at>=p.born-.05 && NearTime(now,exactIt->second.at,.25)) {
            const Note& n=exactIt->second;
            if(n.sawPositive){
                p.sawPositive=true;p.sawZero=false;p.hpBefore=(std::max)(p.hpBefore,n.hpBefore);
                if(n.lastFinal>p.finalDamage)p.finalDamage=n.lastFinal;
                return;
            }
            if(n.sawZero && !p.sawPositive){p.sawZero=true;p.finalDamage=0.f;return;}
        }
        if(p.sawZero)return;
        const auto& fallbackMap=p.allied?alliedNotes_:victimNotes_;
        const auto fbIt=fallbackMap.find(p.victim);
        if(fbIt!=fallbackMap.end() && fbIt->second.at>=p.born-.05 && NearTime(now,fbIt->second.at,.25) && fbIt->second.sawPositive) {
            p.sawPositive=true;p.hpBefore=(std::max)(p.hpBefore,fbIt->second.hpBefore);
            if(fbIt->second.lastFinal>p.finalDamage)p.finalDamage=fbIt->second.lastFinal;
        }
    }
    void ApplyNoteToPending(int victim,int attacker,double now,const Note& note,bool victimFallback,bool fallbackIsAllied) {
        for(auto& p:pending_) {
            if(p.victim!=victim || !NearTime(now,p.born,.15))continue;
            if(victimFallback && p.allied!=fallbackIsAllied)continue;
            if(!victimFallback && p.attacker!=attacker)continue;
            if(victimFallback && p.sawZero)continue;
            if(note.sawPositive) {
                p.sawPositive=true;p.sawZero=false;
                if(note.hpBefore>p.hpBefore)p.hpBefore=note.hpBefore;
                if(note.lastFinal>p.finalDamage)p.finalDamage=note.lastFinal;
            } else if(!victimFallback && note.sawZero && !p.sawPositive) {
                p.sawZero=true;p.finalDamage=0.f;
            }
        }
    }
    static void RecordGroupNote(std::map<int,Note>& table,int victim,float finalDamage,long hpBefore,double now) {
        if(table.size()>512)table.clear();
        auto& note=table[victim];
        note.hpBefore=(note.sawPositive && NearTime(now,note.at,.05))?(std::max)(note.hpBefore,hpBefore):hpBefore;
        note.lastFinal=finalDamage;note.sawPositive=true;note.sawZero=false;note.at=now;
    }
    static float ConfirmedDamage(const Pending& p,long after,bool exists,bool alive,bool flushStale,bool& shouldEmit) {
        shouldEmit=false;
        const bool hurtOrDead=!exists || !alive || after<=0 || after<p.hpBefore;
        if(p.allied) {
            if(!p.sawPositive || p.sawZero || !hurtOrDead)return 0.f;
        } else {
            if(p.sawZero && !p.sawPositive)return 0.f;
            if(!(p.sawPositive && hurtOrDead) && !(flushStale && hurtOrDead))return 0.f;
        }
        shouldEmit=true;
        if(p.finalDamage>0.f)return p.finalDamage;
        if(exists && p.hpBefore>after)return static_cast<float>(p.hpBefore-after);
        return (std::max)(0.f,p.fallbackDamage);
    }
    void PruneCooldown(double now,float cooldownSec) {
        if(hitCooldown_.size()<=2048)return;
        for(auto it=hitCooldown_.begin();it!=hitCooldown_.end();)
            if(!std::isfinite(now) || now<it->second || now-it->second>=static_cast<double>(cooldownSec))it=hitCooldown_.erase(it);
            else ++it;
        if(hitCooldown_.size()>2048)hitCooldown_.clear();
    }
public:
    enum Outcome {EmitNow=0,Defer,Suppress};
    void Clear(){notes_.clear();alliedNotes_.clear();victimNotes_.clear();hitCooldown_.clear();pending_.clear();}
    size_t PendingCount()const{return pending_.size();}
    bool OnCooldown(int victim,double now,float cooldownSec)const {
        if(victim<=0 || !std::isfinite(now) || !std::isfinite(cooldownSec) || cooldownSec<=0.f)return false;
        const auto it=hitCooldown_.find(victim);
        return it!=hitCooldown_.end() && now>=it->second && (now-it->second)<static_cast<double>(cooldownSec);
    }
    bool ConsumeCooldown(int victim,double now,float cooldownSec) {
        if(OnCooldown(victim,now,cooldownSec))return false;
        if(victim>0 && std::isfinite(now) && std::isfinite(cooldownSec) && cooldownSec>0.f) {
            PruneCooldown(now,cooldownSec);
            hitCooldown_[victim]=now;
        }
        return true;
    }
    void NoteDamage(int victim,int attacker,float finalDamage,long hpBefore,bool alliedWithAttacker,double now) {
        if(victim<=0 || !std::isfinite(now) || now<0)return;
        if(notes_.size()>512)notes_.clear();
        const bool positive=std::isfinite(finalDamage) && finalDamage>0.f;
        auto& exact=notes_[{victim,attacker}];
        if(positive) {
            exact.hpBefore=(exact.sawPositive && NearTime(now,exact.at,.05))?(std::max)(exact.hpBefore,hpBefore):hpBefore;
            exact.lastFinal=finalDamage;exact.sawPositive=true;exact.sawZero=false;exact.at=now;
            ApplyNoteToPending(victim,attacker,now,exact,false,alliedWithAttacker);
            if(alliedWithAttacker) {
                RecordGroupNote(alliedNotes_,victim,finalDamage,hpBefore,now);
                ApplyNoteToPending(victim,attacker,now,alliedNotes_[victim],true,true);
            } else {
                RecordGroupNote(victimNotes_,victim,finalDamage,hpBefore,now);
                ApplyNoteToPending(victim,attacker,now,victimNotes_[victim],true,false);
            }
        } else {
            exact.hpBefore=hpBefore;exact.lastFinal=0.f;exact.sawPositive=false;exact.sawZero=true;exact.at=now;
            ApplyNoteToPending(victim,attacker,now,exact,false,alliedWithAttacker);
        }
    }
    bool BlockedNow(int victim,int attacker,double now)const {
        const auto it=notes_.find({victim,attacker});
        return it!=notes_.end() && NearTime(now,it->second.at,.12) && it->second.sawZero && !it->second.sawPositive;
    }
    Outcome TryAcceptOrQueue(Mark& mark,int victim,int attacker,long currentHp,bool alive,double now,bool allied,bool sessionFfOff,
                             float fallbackDamage=0.f,float cooldownSec=0.f) {
        if(!victim || (allied && sessionFfOff) || OnCooldown(victim,now,cooldownSec))return Suppress;
        const auto finishImmediate=[&](const Note& n)->Outcome {
            const float dmg=n.lastFinal>0.f?n.lastFinal:(n.hpBefore>currentHp?static_cast<float>(n.hpBefore-currentHp):(std::max)(0.f,fallbackDamage));
            if(!ConsumeCooldown(victim,now,cooldownSec))return Suppress;
            mark.hitDamage=dmg;
            return EmitNow;
        };
        const auto exactIt=notes_.find({victim,attacker});
        bool exactZero=false;
        if(exactIt!=notes_.end() && NearTime(now,exactIt->second.at,.12)) {
            const Note& n=exactIt->second;
            if(n.sawZero && !n.sawPositive)exactZero=true;
            if(n.sawPositive) {
                if(!alive || currentHp<=0 || currentHp<n.hpBefore)return finishImmediate(n);
                if(pending_.size()<256)pending_.push_back({mark,victim,attacker,n.hpBefore,now,allied,true,false,n.lastFinal,fallbackDamage});
                return Defer;
            }
        }
        if(exactZero)return Suppress;
        const auto& fallbackMap=allied?alliedNotes_:victimNotes_;
        const auto fbIt=fallbackMap.find(victim);
        if(fbIt!=fallbackMap.end() && NearTime(now,fbIt->second.at,.12) && fbIt->second.sawPositive) {
            const Note& n=fbIt->second;
            if(!alive || currentHp<=0 || currentHp<n.hpBefore)return finishImmediate(n);
            if(pending_.size()<256)pending_.push_back({mark,victim,attacker,n.hpBefore,now,allied,true,false,n.lastFinal,fallbackDamage});
            return Defer;
        }
        if(pending_.size()<256)pending_.push_back({mark,victim,attacker,currentHp,now,allied,false,false,0.f,fallbackDamage});
        return Defer;
    }
    template<class Health,class Emit> void Resolve(double now,bool flushStale,Health health,Emit emit,float cooldownSec=0.f) {
        if(!std::isfinite(now)){Clear();return;}
        for(auto it=pending_.begin();it!=pending_.end();) {
            auto& p=*it;
            if(now<p.born){it=pending_.erase(it);continue;}
            RefreshPendingFromNotes(p,now);
            if(p.sawZero && !p.sawPositive){it=pending_.erase(it);continue;}
            long after=0;bool alive=false;const bool exists=health(p.victim,after,alive);
            bool shouldEmit=false;
            const float dmg=ConfirmedDamage(p,after,exists,alive,flushStale,shouldEmit);
            if(shouldEmit) {
                if(ConsumeCooldown(p.victim,now,cooldownSec)){p.mark.hitDamage=dmg;emit(p.mark);}
                it=pending_.erase(it);
                continue;
            }
            if(flushStale || now-p.born>.2){it=pending_.erase(it);continue;}
            ++it;
        }
        if(flushStale){notes_.clear();alliedNotes_.clear();victimNotes_.clear();}
    }
    template<class Emit> void ResolveVictim(int victim,long after,bool exists,bool alive,double now,Emit emit,float cooldownSec=0.f) {
        if(!victim)return;
        for(auto it=pending_.begin();it!=pending_.end();) {
            auto& p=*it;
            if(p.victim!=victim){++it;continue;}
            RefreshPendingFromNotes(p,now);
            bool shouldEmit=false;
            const float dmg=ConfirmedDamage(p,after,exists,alive,true,shouldEmit);
            if(shouldEmit && ConsumeCooldown(p.victim,now,cooldownSec)){p.mark.hitDamage=dmg;emit(p.mark);}
            it=pending_.erase(it);
        }
        for(auto it=notes_.begin();it!=notes_.end();)if(it->first.first==victim)it=notes_.erase(it);else ++it;
        alliedNotes_.erase(victim);
        victimNotes_.erase(victim);
    }
};
struct State {Settings settings;std::uint64_t settingsRevision=1;Marks marks;Numbers numbers;AlliedBloodTracker alliedBlood;std::vector<std::string> impactNames;std::map<std::string,Blast> blasts;};
inline bool HasDrawWork(const State& s){return (s.settings.holes && s.marks.Count()) || (s.settings.numbers && !s.numbers.Visible().empty());}
inline State state;
inline std::mutex stateMutex;
inline unsigned captured=0,drawn=0,drawnNumbers=0,failedBatches=0,measured=0;
// Drawing cost per frame (T-787): the summary at mission end, and a line for a
// frame that took 20 ms or more, at most one per 10 s of game time.
inline unsigned drawFrames=0;
inline double drawMs=0,drawMaxMs=0,slowDrawAt=-1;
#ifdef VRV_TEST_HOOKS
// Same-build native A/B probe only; Workshop DLLs contain no override.
inline bool testDrawAllDecals=false;
// The late-frame draw budget is a real-time safeguard, not a geometry
// contract: exact-geometry fixtures must see the whole walk on a loaded host.
inline bool testDrawNoBudget=false;
inline bool testDirectSkinTriangles=false,testCompareSkinTriangles=false;
inline unsigned testSkinChecks=0,testSkinMismatch=0,testSkinCalls=0;
#endif
// Objects whose holes a repair cleared, and those holes (T-830).
inline unsigned healedObjects=0,healedMarks=0;
// Where holes went (T-829..T-831); here, not in the host, so the test hooks
// that include only this header can read them.
inline unsigned shapesRead=0,shapesMissing=0,craftHoles=0,wallHoles=0,wallMisses=0,unreadHoles=0;
// T-831: holes put on a building's pad, refused over an edge or a moving part,
// refused for want of a still drawn surface, and not drawn at the eye.
inline unsigned padHoles=0,edgeMisses=0,surfaceMisses=0,eyeCuts=0;
// T-852: holes on animated skins; draws skipped for want of a bone pose. The
// host sets skinMarkPoint: a skin mark's live world point on its object (probes).
inline unsigned skinHoles=0,skinUnposed=0;
inline bool(*skinMarkPoint)(const Mark& mark,int handle,Point& point)=nullptr;
// T-832: ground decals made (scorch, mortar crack, blood), drawn, and frames
// with the decal atlas.
inline unsigned scorchMarks=0,stompMarks=0,bloodMarks=0,decalShown=0,decalFrames=0;
inline void SetValues(const std::map<std::string,float>& values){
    std::lock_guard<std::mutex> lock(stateMutex);state.settings=FromValues(values);++state.settingsRevision;
    if(!state.settings.numbers)state.numbers.Clear();
    if(!state.settings.holes || !state.settings.bloodDrops)state.alliedBlood.Clear();
}
inline Settings Current(){std::lock_guard<std::mutex> lock(stateMutex);return state.settings;}
} }
