#pragma once
#include <cmath>
#include <set>

namespace vrv { namespace hover {
// Authoritative ace membership, rebuilt each simulation turn. Jets defer to
// the existing ace controller, including during its ground/rest phase.
inline std::set<int> jetProtected;
using Predictor=void (*)(void*,int,int);
using Snapshot=void (*)(void*,int,int);
// Aces and APCs share the existing native world/snapshot boundary. Registering
// either controller must retain the other's trajectory and lifecycle callback.
struct PredictionSlot {void* owner=nullptr;Predictor predict=nullptr;Snapshot copy=nullptr;};
inline PredictionSlot predictionSlots[2];
inline bool RegisterPrediction(void* owner,Predictor callback,Snapshot copy) {
    if(!owner) return false;
    for(auto& slot:predictionSlots) if(slot.owner==owner) {slot={owner,callback,copy};return true;}
    for(auto& slot:predictionSlots) if(!slot.owner) {slot={owner,callback,copy};return true;}
    return false;
}
inline void ForgetPrediction(void* owner) {for(auto& slot:predictionSlots) if(slot.owner==owner) slot={};}
inline void PredictWorld(int world,int turn) {for(const auto& slot:predictionSlots) if(slot.predict) slot.predict(slot.owner,world,turn);}
inline void CopyPrediction(int sequence,int world) {for(const auto& slot:predictionSlots) if(slot.copy) slot.copy(slot.owner,sequence,world);}
inline void ClearPrediction() {for(auto& slot:predictionSlots) slot={};}
// The native per-object suspension altitude is part of the engine's saved
// and predicted state. Keep the original separately so a rest, pilot takeover
// or settings change can return ownership to the unmodified suspension.
inline bool Step(float* altitude,float& base,bool& owned,bool enabled,bool lifting,
    float wanted,float rise,float sink,int tps)
{
    if(!altitude || !std::isfinite(*altitude) || *altitude<0 || *altitude>1000) return false;
    if(!enabled) {
        if(owned) *altitude=base;
        owned=false;
        return true;
    }
    if(!owned) {
        if(!lifting) return true;
        base=*altitude;
        owned=true;
    }
    if(tps<=0) tps=10;
    const float target=lifting && wanted>base?wanted:base;
    const float speed=target>*altitude?rise:sink;
    const float step=speed/static_cast<float>(tps);
    if(target>*altitude) *altitude=target-*altitude>step?*altitude+step:target;
    else *altitude=*altitude-target>step?*altitude-step:target;
    if(!lifting && *altitude==base) owned=false;
    return true;
}
} }
