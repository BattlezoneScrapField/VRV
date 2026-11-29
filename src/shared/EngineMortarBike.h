#pragma once
#include "EngineEvents.h"
#include <cmath>
#include <map>
#include <utility>

namespace vrv { namespace mortarbike {
// Public 2.0.185 MortarBikeAttack::SimulateState / MortarBikeSubAttack::SimulateState
// (vtable slots +0x6c at RVAs 0x3aac74 / 0x3aace8 -> fn 0xC964B).
// Once a mortar bike enters firing states (5, 7, 10, 12, 15, 17), BZCC loops
// between states 15 <-> 7 <-> 17 when cannot fire (dl == 0) and never returns
// to State 2 (Chase). Returning nextState = 2 at function exit when out of
// range or stalled unable to fire restores chase & repathing on the next step.
constexpr DWORD SimRva=0xc9b48;
constexpr unsigned char SimBytes[]={0x5f,0x5e,0x5b,0x8b,0xe5,0x5d};
constexpr DWORD VtableSubAttackRva=0x3aac74;
constexpr DWORD VtableAttackRva=0x3aace8;
constexpr DWORD ClockPtrRva=0x4c8e18;
constexpr int kSTALL_CHASE_TURNS=40;

struct StallTracker {
    int lastTurn[4]={-1,-1,-1,-1};
    std::map<std::pair<int,int>,int> since;
    void Reset() {
        for(int i=0;i<4;++i)lastTurn[i]=-1;
        since.clear();
    }
};
inline StallTracker stalls;

inline bool IsCombatWaitState(int state) {
    return state==5 || state==7 || state==10 || state==12 || state==15 || state==17;
}

inline bool ShouldReturnToChase(const unsigned char* task,int world,int turn,bool trustedLive=false) {
    if(!task || (trustedLive ? (reinterpret_cast<std::uintptr_t>(task)<0x10000u) : !messages::Readable(task,0x154)))return false;
    const void* target=*reinterpret_cast<const void* const*>(task+0xb4);
    const int state=*reinterpret_cast<const int*>(task+0x11c);
    const int nextState=*reinterpret_cast<const int*>(task+0x12c);
    const bool canFire=task[0x14c]!=0;
    const unsigned char* owner=*reinterpret_cast<const unsigned char* const*>(task+0x14);
    const int handle=(owner && (trustedLive ? (reinterpret_cast<std::uintptr_t>(owner)>=0x10000u) : messages::Readable(owner,0x2e4)))
        ?*reinterpret_cast<const int*>(owner+0x2e0)
        :static_cast<int>(reinterpret_cast<std::uintptr_t>(task));
    const int bucket=world&3;
    if(turn>=0 && stalls.lastTurn[bucket]>=0 && turn<stalls.lastTurn[bucket]) {
        for(auto it=stalls.since.begin();it!=stalls.since.end();) {
            if(it->first.first==bucket)it=stalls.since.erase(it);
            else ++it;
        }
    }
    if(turn>=0)stalls.lastTurn[bucket]=turn;
    const auto key=std::make_pair(bucket,handle);
    if(!target || state==1 || state==2 || state==19 || nextState==2 || nextState==19 || canFire) {
        stalls.since.erase(key);
        return false;
    }
    if(!IsCombatWaitState(state)) {
        stalls.since.erase(key);
        return false;
    }
    const float rangeSq=*reinterpret_cast<const float*>(task+0x104);
    const float distSq=*reinterpret_cast<const float*>(task+0x114);
    if(std::isfinite(rangeSq) && rangeSq>0.f && std::isfinite(distSq) && distSq>rangeSq) {
        stalls.since.erase(key);
        return true;
    }
    if(turn<0)return false;
    auto known=stalls.since.find(key);
    if(known==stalls.since.end()) {
        if(stalls.since.size()>=1024)return true;
        stalls.since.emplace(key,turn);
        return false;
    }
    if(turn<known->second){known->second=turn;return false;}
    if(turn-known->second>=kSTALL_CHASE_TURNS) {
        stalls.since.erase(known);
        return true;
    }
    return false;
}

class Adapter {
    engine185::EventHook hook_;
    unsigned char* image_=nullptr;
    int (*worldFn_)()=nullptr;
    bool liveExe_=false;
    mutable const unsigned char* verifiedClock_=nullptr;
    inline static Adapter* owner_=nullptr;

    int Turn() const {
        if(!image_)return -1;
        if(liveExe_) {
            const auto* clock=*reinterpret_cast<const unsigned char* const*>(image_+ClockPtrRva);
            if(!clock)return -1;
            if(clock==verifiedClock_)return *reinterpret_cast<const int*>(clock+0x60);
            if(!messages::Readable(clock,0x64))return -1;
            verifiedClock_=clock;
            return *reinterpret_cast<const int*>(clock+0x60);
        }
        if(!messages::Readable(image_+ClockPtrRva,4))return -1;
        const auto* clock=*reinterpret_cast<const unsigned char* const*>(image_+ClockPtrRva);
        return clock && messages::Readable(clock,0x64)?*reinterpret_cast<const int*>(clock+0x60):-1;
    }
    static void __cdecl Sim(const engine185::Registers* r) {
        auto* self=owner_;
        if(!self || !self->image_)return;
        auto* task=reinterpret_cast<unsigned char*>(r->edi);
        if(self->liveExe_ ? (reinterpret_cast<std::uintptr_t>(task)<0x10000u) : !messages::Readable(task,0x154))return;
        const auto* vtable=*reinterpret_cast<const unsigned char* const*>(task);
        if(vtable!=self->image_+VtableAttackRva && vtable!=self->image_+VtableSubAttackRva)return;
        const int world=self->worldFn_?self->worldFn_():0;
        if(ShouldReturnToChase(task,world,self->Turn(),self->liveExe_))
            *reinterpret_cast<int*>(task+0x12c)=2;
    }
public:
    bool Install(HMODULE module,int (*worldFn)()=nullptr) {
        if(owner_==this && module && liveExe_ && image_==reinterpret_cast<unsigned char*>(module))return true;
        auto* image=messages::VerifiedImage(module);
        if(!image || (owner_ && owner_!=this) || (image_ && image_!=image))return false;
        if(owner_==this && image_==image)return true;
        if(!messages::Readable(image+SimRva,sizeof(SimBytes)) ||
           std::memcmp(image+SimRva,SimBytes,sizeof(SimBytes)))return false;
        if(!hook_.Install(module,SimRva,SimBytes,sizeof(SimBytes),Sim))return false;
        image_=image;worldFn_=worldFn;owner_=this;verifiedClock_=nullptr;
        liveExe_=(module==GetModuleHandleW(nullptr) && messages::Readable(image+ClockPtrRva,4));
        stalls.Reset();
        return true;
    }
    bool Remove() {
        const bool ok=hook_.Remove();
        stalls.Reset();
        liveExe_=false;verifiedClock_=nullptr;
        if(!ok)return false;
        image_=nullptr;worldFn_=nullptr;
        if(owner_==this)owner_=nullptr;
        return true;
    }
};
inline Adapter adapter;
} }
