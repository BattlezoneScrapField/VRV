#pragma once
// Local cosmetic subscribers share the confirmed engine death boundary.
// No subscriber may affect callback return codes, scoring, damage or networking.
#include <cstdint>
#include "Hitmarker.h"
#include "CombatSource.h"

namespace vrv { namespace combat {
struct Actor {uint64_t id=0;bool human=false,local=false,friendly=false;int team=0;bool owned=false;};
struct Kill {
    uint64_t lifetime=0;double time=0;Actor killer,victim;
    hitmarker::TargetKind target=hitmarker::kOTHER;
    bool confirmed=false,humanDeath=false,suicide=false,allied=false,hostile=false,sniped=false,armed=false;
    Actor credit;SourceKind method=DirectSource;bool bailed=false;
};
inline Kill WithCredit(Kill k,bool enabled=true){if(enabled&&k.credit.id){k.killer=k.credit;k.suicide=k.suicide||k.killer.id==k.victim.id;}return k;}
// humanDeath is deliberately independent of the Announcer's optional ship
// counter policy. A destroyed occupied hull normally ejects its living pilot.
inline bool HumanDeath(bool human,bool person,bool sniped) {return human && (person || sniped);}
inline bool OffensiveCategory(const std::string&category){return category=="GUN"||category=="CANN"||category=="ROCK"||category=="MORT"||category=="HAND";}
struct Observers {
    void (*kill)(const Kill&,int victim,int killer)=nullptr;
    void (*ordnance)(int owner,int victim,const char*)=nullptr;
    void (*damage)(int owner,int victim,int source,float value)=nullptr;
    void (*shot)(int owner,const char*,float lifespan)=nullptr;
    void (*object)(int handle,bool added)=nullptr;
    void (*reset)()=nullptr;
};
inline Observers &Hooks(){static Observers hooks;return hooks;}
using BailObserver=void (*)(int);
inline BailObserver& BailHook(){static BailObserver observer=nullptr;return observer;}
inline void Bail(int victim){if(BailHook())BailHook()(victim);}
inline bool Listening(){return Hooks().kill!=nullptr;}
inline void Publish(const Kill&k,int victim,int killer){if(Hooks().kill)Hooks().kill(k,victim,killer);}
inline void Ordnance(int owner,int victim,const char*odf){if(Hooks().ordnance)Hooks().ordnance(owner,victim,odf);}
inline void Damage(int owner,int victim,int source,float value){if(Hooks().damage)Hooks().damage(owner,victim,source,value);}
inline void Shot(int owner,const char*odf,float lifespan){if(Hooks().shot)Hooks().shot(owner,odf,lifespan);}
inline void Forget(int h,bool added=false){if(Hooks().object)Hooks().object(h,added);}
inline void Reset(){if(Hooks().reset)Hooks().reset();}
} }
