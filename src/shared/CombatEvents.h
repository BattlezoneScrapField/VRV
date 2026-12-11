#pragma once
// Local cosmetic subscribers share the confirmed engine death boundary.
// No subscriber may affect callback return codes, scoring, damage or networking.
#include <array>
#include <cmath>
#include <cstdint>
#include <map>
#include <vector>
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
// Independent presentation observer: preserve killfeed/announcer subscriptions.
// Hull values are sampled at the pre-damage boundary and resolved afterwards.
struct HealthObservers {
    void (*damage)(int,int,long,long,float)=nullptr;
    void (*kill)(int)=nullptr;
    void (*forget)(int)=nullptr;
    void (*begin)()=nullptr;
    void (*turn)()=nullptr;
    void (*end)()=nullptr;
    void (*added)(int)=nullptr;
    void (*resync)()=nullptr;
};
inline HealthObservers healthObservers;
inline unsigned measureCalls=0;
inline void Measure(int owner,int victim,long before,long maximum,float requested){++measureCalls;if(healthObservers.damage)healthObservers.damage(owner,victim,before,maximum,requested);}
inline void MeasureKill(int victim){if(healthObservers.kill)healthObservers.kill(victim);}
inline void MeasureForget(int victim){if(healthObservers.forget)healthObservers.forget(victim);}
inline void MeasureAdd(int handle){if(healthObservers.added)healthObservers.added(handle);}
inline void MeasureResync(){if(healthObservers.resync)healthObservers.resync();}
using BailObserver=void (*)(int);
inline BailObserver& BailHook(){static BailObserver observer=nullptr;return observer;}
inline void Bail(int victim){if(BailHook())BailHook()(victim);}
using DamageOutcomeObserver=void (*)(int world,int owner,int victim,float finalDamage,bool friendlyFireDamage);
inline DamageOutcomeObserver& DamageOutcomeHook(){static DamageOutcomeObserver observer=nullptr;return observer;}
inline void ObserveDamageOutcome(int world,int owner,int victim,float finalDamage,bool friendlyFireDamage){
    if(DamageOutcomeHook())DamageOutcomeHook()(world,owner,victim,finalDamage,friendlyFireDamage);
}
// Local render-frame presentation hooks (e.g. smooth HUD overlays updated
// alongside the 3D render pass). Presentation only; never alters simulation.
using RenderObserver=void (*)();
inline constexpr size_t kMaxRenderObservers=4;
inline std::array<RenderObserver,kMaxRenderObservers>& RenderObservers(){
    static std::array<RenderObserver,kMaxRenderObservers> observers{};
    return observers;
}
inline void AddRenderObserver(RenderObserver fn){
    if(!fn)return;
    auto& observers=RenderObservers();
    for(auto* existing:observers)if(existing==fn)return;
    for(auto& slot:observers)if(!slot){slot=fn;return;}
}
inline void RemoveRenderObserver(RenderObserver fn){
    if(!fn)return;
    for(auto& slot:RenderObservers())if(slot==fn)slot=nullptr;
}
inline void NotifyRenderObservers(){
    for(auto* fn:RenderObservers())if(fn)fn();
}
// Optional local query for a cached 3D mesh local bounding box [lo..hi].
// Presentation only (used by Tactical Radar 3D target brackets).
using BoundsQuery=bool (*)(int handle,float lo[3],float hi[3]);
inline BoundsQuery& BoundsQueryHook(){static BoundsQuery fn=nullptr;return fn;}
inline bool QueryMeshBounds(int handle,float lo[3],float hi[3]){
    return BoundsQueryHook()?BoundsQueryHook()(handle,lo,hi):false;
}
inline bool Listening(){return Hooks().kill!=nullptr;}
inline void Publish(const Kill&k,int victim,int killer){if(Hooks().kill)Hooks().kill(k,victim,killer);}
inline void Ordnance(int owner,int victim,const char*odf){if(Hooks().ordnance)Hooks().ordnance(owner,victim,odf);}
inline void Damage(int owner,int victim,int source,float value){if(Hooks().damage)Hooks().damage(owner,victim,source,value);}
inline void Shot(int owner,const char*odf,float lifespan){if(Hooks().shot)Hooks().shot(owner,odf,lifespan);}
// Who last hit what, whoever is listening. A death callback names no killer once the
// killer is gone from the world, in the same turn as its victim (seen in game, T-612),
// and nothing at all tells of a building lost to a blast. The last damaging hit, at
// most 2 s old, is the witness. A later hit with no owner (lava, map damage) or healing
// takes it away: nothing older gets the credit.
struct LastHit {int owner=0;double at=0;};
inline std::map<int,LastHit> &LastHits(){static std::map<int,LastHit> hits;return hits;}
inline void NoteHit(int owner,int victim,float value,double now){if(!victim)return;if(!std::isfinite(value)||value<0){LastHits().erase(victim);return;}if(value>0)LastHits()[victim]={owner,now};}
inline int Attacker(int victim,double now){const auto it=LastHits().find(victim);return it!=LastHits().end()&&now>=it->second.at&&now-it->second.at<=2?it->second.owner:0;}
inline void Forget(int h,bool added=false){LastHits().erase(h);if(Hooks().object)Hooks().object(h,added);}
inline void Reset(){LastHits().clear();if(Hooks().reset)Hooks().reset();}
// Recent hit timestamps waiting between LoadTail and PostLoadTail for handle
// conversion (pocket 15s and scrap 30s hit-block lockstep parity in MPI).
static constexpr int kMAX_SAVED_HITS=4096;
static constexpr int kMAX_SAVED_HIT_AGE_MS=35000;
struct SavedHit {int victim=0,owner=0;double age=0.0;};
inline std::vector<SavedHit> &PendingHits(){static std::vector<SavedHit> pending;return pending;}
} }
