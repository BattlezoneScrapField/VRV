#pragma once
#include "EngineEvents.h"
#include "PilotLandingInput.h"
#include <cmath>
#include <map>
#include <utility>

namespace vrv { namespace pilotinput {
constexpr int kAI_CROUCH_MAX_TURNS=40;
struct CrouchState {
    int lastTurn[4]={-1,-1,-1,-1};
    std::map<std::pair<int,int>,int> since;
    void Reset() {
        for(int i=0;i<4;++i)lastTurn[i]=-1;
        since.clear();
    }
};
inline CrouchState aiCrouch;
inline bool liveAdapterActive=false;
inline bool NonAssaultWeaponMask(const unsigned char* object,unsigned long& outMask) {
    outMask=0;
    if(!object || (!liveAdapterActive && !messages::Readable(object,0x4bc)))return false;
    const auto* list=*reinterpret_cast<const unsigned char* const*>(object+0x4b8);
    if(!list || (!liveAdapterActive ? !messages::Readable(list,0xa0) : reinterpret_cast<std::uintptr_t>(list)<0x10000u))return false;
    const unsigned assault=*reinterpret_cast<const unsigned*>(list+0x68);
    const unsigned selected=*reinterpret_cast<const unsigned*>(list+0x9c);
    const unsigned owned=*reinterpret_cast<const unsigned*>(list+0x98);
    if(!(selected&assault))return false;
    const unsigned plain=owned&~assault;
    if(!plain)return false;
    outMask=static_cast<unsigned long>(plain&(~plain+1u));
    return true;
}
inline bool NeedsAiStand(const unsigned char* object,int world,int turn,bool walkingMotion) {
    if(!object || (!liveAdapterActive && !messages::Readable(object,0x728)) || (object[0x2e8]&0xc0))return false;
    const int stance=*reinterpret_cast<const int*>(object+0x590);
    const int handle=*reinterpret_cast<const int*>(object+0x2e0);
    const int bucket=world&3;
    if(turn>=0 && aiCrouch.lastTurn[bucket]>=0 && turn<aiCrouch.lastTurn[bucket]) {
        for(auto it=aiCrouch.since.begin();it!=aiCrouch.since.end();) {
            if(it->first.first==bucket)it=aiCrouch.since.erase(it);
            else ++it;
        }
    }
    if(turn>=0)aiCrouch.lastTurn[bucket]=turn;
    const auto key=std::make_pair(bucket,handle);
    if(stance!=1 && stance!=2) {aiCrouch.since.erase(key);return false;}
    const unsigned flags=*reinterpret_cast<const unsigned*>(object+0x2e8);
    const float strafe=*reinterpret_cast<const float*>(object+0x718);
    const float throttle=*reinterpret_cast<const float*>(object+0x71c);
    const bool moving=walkingMotion || (flags&0x20000u)!=0 ||
        (std::isfinite(strafe) && std::fabs(strafe)>.05f) ||
        (std::isfinite(throttle) && std::fabs(throttle)>.05f);
    if(moving) {aiCrouch.since.erase(key);return true;}
    if(turn<0)return false;
    auto known=aiCrouch.since.find(key);
    if(known==aiCrouch.since.end()) {
        if(aiCrouch.since.size()>=2048)return true;
        aiCrouch.since.emplace(key,turn);
        return false;
    }
    if(turn<known->second){known->second=turn;return false;}
    return turn-known->second>=kAI_CROUCH_MAX_TURNS;
}
inline void ApplyStand(unsigned char* object) {
    if(!object || (!liveAdapterActive && !messages::Readable(object,0x728)))return;
    object[0x721]=1;
}
// One turning write: 0.25 rad, about 10 rad/s at the two writes per turn.
// Literals, not std::cos/sin: the CRT may round those differently per CPU,
// and every lockstep machine must turn the pilot to the same bits.
constexpr float kTURN_COS=.96891242f,kTURN_SIN=.24740396f;
// A Person's weapon pitch per radian of native look +0x7a0: 1 + 0.5 (Apply).
constexpr float kWEAPON_PER_LOOK=1.5f;
// Turn a Person in place toward (dx, dz). SetPosition is a teleport in
// 2.0.185: GameObject::SetPosition (0x154fd3) commits the draw snapshot twice
// (0x2b75e0: previous = current, so that turn is drawn without interpolation)
// and, in world 0 within 125 m of the player, rewinds the prediction worlds
// (0x11de4d). Per pilot every turn that was the T-822 stutter. Only the
// rotation changes here: the simulation rows (+0x50 right, +0x60 up, +0x70
// front; the position +0x80 stays) and the physics quaternion w, x, y, z at
// +0x310 that SetPosition seeds through 0xf8906 and Person physics integrates.
// Flags |5 mark the pose changed, as Person Sim's own matrix writes do.
inline bool Face(unsigned char* object,float dx,float dz,bool limit=true) {
    const float range=std::sqrt(dx*dx+dz*dz);
    if(!object || !std::isfinite(range) || range<.001f)return false;
    float* rows=reinterpret_cast<float*>(object+0x50);
    float fx=dx/range,fz=dz/range;
    const float cx=rows[8],cz=rows[10],now=std::sqrt(cx*cx+cz*cz);
    if(limit && std::isfinite(now) && now>.001f) {
        const float ux=cx/now,uz=cz/now;
        if(ux*fx+uz*fz<kTURN_COS) {
            // Counterclockwise in (x, z) when the target lies that way; a
            // target straight behind turns the same way on every machine.
            const float s=ux*fz-uz*fx>=0?kTURN_SIN:-kTURN_SIN;
            fx=ux*kTURN_COS-uz*s;fz=ux*s+uz*kTURN_COS;
            const float n=std::sqrt(fx*fx+fz*fz);fx/=n;fz/=n;
        }
    }
    if(!std::isfinite(fx) || !std::isfinite(fz))return false;
    // Inverse of the engine's quaternion rows (0x336d50, thirdperson::QuatRows)
    // for a pure yaw: front (-2wy, 0, 1-2y^2), right (1-2y^2, 0, 2wy).
    float w,y;
    if(fz>=0){w=std::sqrt((1+fz)*.5f);y=-fx/(2*w);}
    else{y=std::sqrt((1-fz)*.5f);w=-fx/(2*y);}
    rows[0]=fz;rows[1]=0;rows[2]=-fx;
    rows[4]=0;rows[5]=1;rows[6]=0;
    rows[8]=fx;rows[9]=0;rows[10]=fz;
    float* quat=reinterpret_cast<float*>(object+0x310);
    quat[0]=w;quat[1]=0;quat[2]=y;quat[3]=0;
    *reinterpret_cast<unsigned*>(object+0xfc)|=5;
    return true;
}
constexpr DWORD SimRva=0x16b338;
constexpr unsigned char SimBytes[]={0xf3,0x0f,0x10,0x87,0x10,0x07,0,0};
constexpr DWORD AfterRva=0x16c1c4;
constexpr unsigned char AfterBytes[]={0x5f,0x5e,0x8b,0xe5,0x5d};
template<class Motion>
inline void Apply(unsigned char* object,const Motion& motion) {
    // A lost target/blocked shot previously returned here with the last fire
    // byte still set: the pilot kept shooting straight ahead, also in flight.
    if(motion.controlFire)object[0x726]=0;
    if(!motion.active)return;
    *reinterpret_cast<float*>(object+0x710)=motion.steer;
    if(motion.walk) {
        *reinterpret_cast<float*>(object+0x718)=motion.strafe;
        *reinterpret_cast<float*>(object+0x71c)=motion.throttle;
    }
    // Person::Sim RVA16bfcb..16c008 maps input +714 through its class's
    // pitch limits to the native look angle +7a0. The weapon does not fire
    // along that look: the aim (0x1418cb) is body x Rx(-look), and Person
    // vt+0x220 (0x16d6bb) turns the weapon children (+0x864) by a further
    // 0.5 x look (float 0.5 at RVA 0x41d1d4). Rounds leave at 1.5 x look
    // (T-825 live: look -1.000 -> round -85.9 deg). Aim the weapon, not the
    // look; a target beyond the weapon's reach is not a licensed blind shot.
    const auto* cls=*reinterpret_cast<const unsigned char* const*>(object+0x478);
    if(liveAdapterActive ? (reinterpret_cast<std::uintptr_t>(cls)<0x10000u) : !messages::Readable(cls,0x26e8))return;
    const float low=*reinterpret_cast<const float*>(cls+0x26e0),high=*reinterpret_cast<const float*>(cls+0x26e4);
    const float span=low+high;
    if(!std::isfinite(low) || !std::isfinite(high) || !(span>.001f) || !std::isfinite(motion.pitch))return;
    const float look=motion.pitch/kWEAPON_PER_LOOK;
    const float pitch=(std::clamp)((2*look-(high-low))/span,-1.f,1.f);
    *reinterpret_cast<float*>(object+0x714)=pitch;
    const float weapon=(span*pitch+(high-low))*.5f*kWEAPON_PER_LOOK;
    object[0x726]=motion.fire && std::fabs(weapon-motion.pitch)<.12f?1:0;
}
// Before Person::Sim loads steer/throttle/strafe. EventHook preserves the full
// native register/FP state. The player's 64x steer adapter remains at 16b35b.
class Adapter {
    engine185::EventHook hook_,after_;
    unsigned char* image_=nullptr;
    using Callback=void (*)(unsigned char*);
    Callback callback_=nullptr;
    Callback afterCallback_=nullptr;
    inline static Adapter* owner_=nullptr;
    static void Dispatch(const engine185::Registers* r,bool after) {
        auto* self=owner_;auto* object=reinterpret_cast<unsigned char*>(r->edi);
        if(!self || (liveAdapterActive ? (reinterpret_cast<std::uintptr_t>(object)<0x10000u) : !messages::Readable(object,0x728)) ||
           *reinterpret_cast<unsigned char**>(object)!=self->image_+0x3c260c)return;
        if(object[0x2e8]&0xc0) {
            // A local human pilot uses this same Sim boundary. Restore a held
            // WASD walk control that the landing transition cleared (T-968).
            if(!after) pilotlanding::RepairHeldMovement(self->image_,object);
            return;
        }
        const auto callback=after?self->afterCallback_:self->callback_;
        if(callback)callback(object);
    }
    static void __cdecl Sim(const engine185::Registers* r) {Dispatch(r,false);}
    static void __cdecl After(const engine185::Registers* r) {Dispatch(r,true);}
public:
    bool Install(HMODULE module,Callback callback,Callback afterCallback=nullptr) {
        if(callback_ && owner_==this && module && module==GetModuleHandleW(nullptr) &&
           image_==reinterpret_cast<unsigned char*>(module) && callback_==callback && afterCallback_==afterCallback)
            return true;
        auto* image=messages::VerifiedImage(module);
        if(!image || !callback || (owner_ && owner_!=this) || (callback_ && callback_!=callback) ||
           (image_ && image_!=image) || (callback_ && afterCallback_!=afterCallback))return false;
        if(!callback_ && (!messages::Readable(image+SimRva,sizeof(SimBytes)) || std::memcmp(image+SimRva,SimBytes,sizeof(SimBytes)) ||
           (afterCallback && (!messages::Readable(image+AfterRva,sizeof(AfterBytes)) || std::memcmp(image+AfterRva,AfterBytes,sizeof(AfterBytes))))))return false;
        if(!hook_.Install(module,SimRva,SimBytes,sizeof(SimBytes),Sim))return false;
        if(afterCallback && !after_.Install(module,AfterRva,AfterBytes,sizeof(AfterBytes),After)){hook_.Remove();return false;}
        image_=image;callback_=callback;afterCallback_=afterCallback;owner_=this;
        liveAdapterActive=(module==GetModuleHandleW(nullptr));
        return true;
    }
    bool Remove() {
        const bool before=hook_.Remove(),after=after_.Remove();
        aiCrouch.Reset();
        liveAdapterActive=false;
        if(!before || !after)return false;
        callback_=afterCallback_=nullptr;image_=nullptr;if(owner_==this)owner_=nullptr;return true;
    }
};
inline Adapter adapter;
} }
