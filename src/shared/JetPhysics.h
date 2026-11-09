#ifndef VRV_JET_PHYSICS_H
#define VRV_JET_PHYSICS_H
#include "JetBoost.h"
#include <cmath>
#include <cstdint>
#include <mutex>
#include <unordered_map>
#include "AiJet.h"

namespace vrv { namespace jet {
// The native physics context can have fractional steps in prediction. Keep
// gameplay clocks in integer microseconds, including snapshots/save/join.
constexpr int Micros=1000000;
inline float Advance(JetBoost::State& state,bool held,int elapsed,const JetBoost::Rules& rules)
{
    if(elapsed<=0 || elapsed>Micros) return 0;
    if(!rules.on) held=false;
    if(state.burnLeft<0 || state.coolLeft<0 || state.coolTotal<state.coolLeft ||
       state.burnUsed<0 || state.burnTotal<state.burnLeft || state.burnUsed>state.burnTotal) {
        JetBoost::Reset(state);return 0;
    }
    if(!held) {state.armed=true;if(!rules.latch) state.burnLeft=0;}
    else if(state.armed && !state.burnLeft && !state.coolLeft) {
        state.armed=false;
        state.burnTotal=state.burnLeft=(rules.burn>0?rules.burn:1)*(Micros/10);
        state.burnUsed=state.coolLeft=state.coolTotal=0;
    }
    if(!state.burnLeft) {
        state.coolLeft=state.coolLeft>elapsed?state.coolLeft-elapsed:0;
        return 0;
    }
    const int used=state.burnLeft<elapsed?state.burnLeft:elapsed;
    state.burnLeft-=used;state.burnUsed+=used;
    const std::int64_t full=static_cast<std::int64_t>(rules.cool)*(Micros/10);
    state.coolTotal=state.coolLeft=static_cast<int>((full*state.burnUsed+state.burnTotal-1)/state.burnTotal);
    return static_cast<float>(rules.thrust)*static_cast<float>(used)/static_cast<float>(Micros);
}
inline int Microseconds(float elapsed)
{
    return std::isfinite(elapsed) && elapsed>0 && elapsed<=1 ?
        static_cast<int>(static_cast<double>(elapsed)*Micros+0.5):0;
}
inline JetBoost::State TurnUnits(const JetBoost::State& value,int tps)
{
    if(tps<=0) tps=20;
    auto result=value;
    const auto turns=[tps](int micros) {return static_cast<int>((static_cast<std::int64_t>(micros)*tps+Micros-1)/Micros);};
    result.burnLeft=turns(value.burnLeft);result.burnTotal=turns(value.burnTotal);result.burnUsed=turns(value.burnUsed);
    result.coolLeft=turns(value.coolLeft);result.coolTotal=turns(value.coolTotal);
    return result;
}
inline JetBoost::State MicroUnits(const JetBoost::State& value,int tps)
{
    if(tps<=0) tps=20;
    auto result=value;
    const auto micros=[tps](int turns) {return static_cast<int>(static_cast<std::int64_t>(turns)*Micros/tps);};
    result.burnLeft=micros(value.burnLeft);result.burnTotal=micros(value.burnTotal);result.burnUsed=micros(value.burnUsed);
    result.coolLeft=micros(value.coolLeft);result.coolTotal=micros(value.coolTotal);
    return result;
}
class PhysicsStates {
    struct Entry {int handle;JetBoost::State state;int copiedSequence=0;bool pending=false;aijet::Vec tilt;};
    std::unordered_map<std::uintptr_t,Entry> states_;
    mutable std::mutex mutex_;
    static bool Matches(Entry& entry,int handle) {
        // Base-copy runs before the outer engine clone may publish its final
        // world-local handle. Bind the copied component on first use, checking
        // the source's native 20-bit identity instead of retaining a stale id.
        if(entry.pending) {
            if((handle&0xfffff)!=entry.copiedSequence) return false;
            entry.handle=handle;entry.pending=false;
        }
        return entry.handle==handle;
    }
    Entry& Ensure(std::uintptr_t object,int handle) {
        auto found=states_.find(object);
        if(found==states_.end() || !Matches(found->second,handle)) {
            JetBoost::State state;JetBoost::Reset(state);
            found=states_.insert_or_assign(object,Entry{handle,state}).first;
        }
        return found->second;
    }
public:
    void Clear() {std::lock_guard<std::mutex> lock(mutex_);states_.clear();}
    bool Has(std::uintptr_t object,int handle) const {
        std::lock_guard<std::mutex> lock(mutex_);
        const auto found=states_.find(object);
        if(found==states_.end()) return false;
        const auto& entry=found->second;
        return entry.pending ? (handle&0xfffff)==entry.copiedSequence : entry.handle==handle;
    }
    bool Read(std::uintptr_t object,int handle,JetBoost::State& state,bool create=false) {
        std::lock_guard<std::mutex> lock(mutex_);
        if(create) {state=Ensure(object,handle).state;return true;}
        const auto found=states_.find(object);
        if(found==states_.end() || !Matches(found->second,handle)) return false;
        state=found->second.state;return true;
    }
    void Restore(std::uintptr_t object,int handle,const JetBoost::State& state) {
        std::lock_guard<std::mutex> lock(mutex_);states_.insert_or_assign(object,Entry{handle,state});
    }
    aijet::Vec Tilt(std::uintptr_t object,int handle) {
        std::lock_guard<std::mutex> lock(mutex_);return Ensure(object,handle).tilt;
    }
    void Tilt(std::uintptr_t object,int handle,aijet::Vec tilt) {
        std::lock_guard<std::mutex> lock(mutex_);Ensure(object,handle).tilt=tilt;
    }
    void Copy(std::uintptr_t target,int targetHandle,std::uintptr_t source,int sourceHandle) {
        std::lock_guard<std::mutex> lock(mutex_);
        if(target==source) return;
        const auto found=states_.find(source);
        if(found==states_.end() || !Matches(found->second,sourceHandle)) {states_.erase(target);return;}
        const auto sourceEntry=found->second;
        states_.insert_or_assign(target,Entry{targetHandle,sourceEntry.state,sourceHandle&0xfffff,true,sourceEntry.tilt});
    }
    float Step(std::uintptr_t object,int handle,bool held,int elapsed,const JetBoost::Rules& rules) {
        std::lock_guard<std::mutex> lock(mutex_);
        return Advance(Ensure(object,handle).state,held,elapsed,rules);
    }
};
inline PhysicsStates physicsStates;
} }
#endif
