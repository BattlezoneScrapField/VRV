#pragma once
#include "EngineEvents.h"
#include <cmath>

namespace vrv { namespace pilotsteer {
// Public185 transports steer as a signed 16-bit rate. Preserve the race's
// native yaw parameters: compress before that limit, then expand the local
// Person::Sim steer temporary on every peer/world. AI and craft stay native.
// 64x headroom also covers the much lower deployed/Crawl yaw limit.
constexpr int Range=64;
constexpr DWORD BeforeRva=0x1957eb,AfterRva=0x195877,SimRva=0x16b35b;
constexpr DWORD PitchRva=0x19576e;
constexpr DWORD ScaleEnterRva=0x19563e,ScaleExitRva=0x1958ca;
constexpr DWORD AxisTableRva=0x468754;
constexpr DWORD AxisRva=AxisTableRva+2*0x54,PitchAxisRva=AxisTableRva+3*0x54;
constexpr DWORD SteerRva=0x8062e0,PitchOutRva=0x8062e4,ScaleExitByteRva=0x8062e9,PlayerRva=0x48d8c8;
constexpr unsigned char AfterBytes[]={0x8b,0x55,0xf4,0x3b,0xfe};
constexpr unsigned char SimBytes[]={0xf3,0x0f,0x10,0x87,0x18,0x07,0,0};

class Adapter {
    engine185::EventHook before_,after_,sim_,pitch_,scaleEnter_,scaleExit_;
    unsigned char* image_=nullptr;
    bool active_=false,pending_=false,encoded_=false,scalesSaved_=false;
    int previous_=0,slot_=0,savedSteerScale_=0,savedPitchScale_=0;
    std::uintptr_t actor_=0,bindings_[2]={};
    int remainder_[2]={};
    inline static Adapter* owner_=nullptr;

    void Units(bool encoded) {
        if(encoded_==encoded || !image_)return;
        auto* axis=image_+AxisRva;
        const auto convert=[encoded](int value) {
            if(encoded)return value/Range;
            const auto full=static_cast<std::int64_t>(value)*Range;
            return static_cast<int>(full<-32767?-32767:full>32767?32767:full);
        };
        auto* output=reinterpret_cast<int*>(image_+SteerRva);*output=convert(*output);
        const int count=*reinterpret_cast<const int*>(axis+0x2c);
        for(int i=0;i<count && i<2;++i) {
            auto* last=reinterpret_cast<int*>(axis+0x3c+i*0x10);*last=convert(*last);
        }
        encoded_=encoded;
    }

    bool LiveExe() const {return image_ && image_==reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));}
    bool HumanPerson(const unsigned char* object) const {
        return (LiveExe() ? (reinterpret_cast<std::uintptr_t>(object)>=0x10000u) : messages::Readable(object,0x2e9)) &&
            *reinterpret_cast<const unsigned char* const*>(object)==image_+0x3c260c &&
            (object[0x2e8]&0xc0)!=0;
    }
    static void __cdecl Before(const engine185::Registers* r) {
        auto* self=owner_;
        if(!self || !self->active_ || r->ebx!=reinterpret_cast<std::uintptr_t>(self->image_+AxisRva))return;
        auto* player=*reinterpret_cast<unsigned char**>(self->image_+PlayerRva);
        if(!self->HumanPerson(player)) {
            self->Units(false);self->actor_=0;self->remainder_[0]=self->remainder_[1]=0;return;
        }
        if(self->LiveExe() ? (r->ebp<0x10004u) : !messages::Readable(reinterpret_cast<const void*>(r->ebp-4),4))return;
        const auto entry=*reinterpret_cast<const std::uintptr_t*>(r->ebp-4);
        const auto first=r->ebx+0x3c;
        if(entry!=first && entry!=first+0x10)return;
        self->Units(true);
        self->slot_=entry==first?0:1;
        const auto binding=*reinterpret_cast<const std::uintptr_t*>(entry-8);
        if(self->actor_!=reinterpret_cast<std::uintptr_t>(player)) {
            self->actor_=reinterpret_cast<std::uintptr_t>(player);
            self->remainder_[0]=self->remainder_[1]=0;
        }
        if(self->bindings_[self->slot_]!=binding) {
            self->bindings_[self->slot_]=binding;self->remainder_[self->slot_]=0;
        }
        auto* output=reinterpret_cast<int*>(self->image_+SteerRva);
        self->previous_=*output;
        // Native smoothing reads the preceding output. Restore its units
        // around that calculation, including its 10-unit bypass threshold.
        *output=self->previous_*Range;
        self->pending_=true;
    }
    static void __cdecl After(const engine185::Registers* r) {
        auto* self=owner_;
        if(!self || !self->active_ || !self->pending_)return;
        self->pending_=false;
        *reinterpret_cast<int*>(self->image_+SteerRva)=self->previous_;
        const auto sum=static_cast<std::int64_t>(static_cast<std::int32_t>(r->edi))+self->remainder_[self->slot_];
        const auto compressed=(sum+(sum<0?-Range/2:Range/2))/Range;
        self->remainder_[self->slot_]=static_cast<int>(sum-compressed*Range);
        // This is the bridge's writable PUSHAD snapshot, restored by POPAD.
        const_cast<engine185::Registers*>(r)->edi=static_cast<std::uint32_t>(compressed);
    }
    static void __cdecl Sim(const engine185::Registers* r) {
        auto* self=owner_;
        if(!self || !self->active_ || !self->HumanPerson(reinterpret_cast<const unsigned char*>(r->edi)))return;
        // EventHook saved ESP after PUSHFD. The preceding native MOVSS
        // stored steer at original ESP+30; pitch/strafe/throttle are separate.
        auto* steer=reinterpret_cast<float*>(r->esp+4+0x30);
        if((self->LiveExe() ? (reinterpret_cast<std::uintptr_t>(steer)>=0x10000u) : messages::Readable(steer,sizeof(*steer))) &&
           std::isfinite(*steer) && std::fabs(*steer)<=1)
            *steer*=Range;
    }
    static void __cdecl Pitch(const engine185::Registers* r) {
        auto* self=owner_;
        if(!self || !self->active_ || !self->encoded_)return;
        // Native relative pitch attenuates against the previous yaw value.
        // Keep that original [-32767,32767] domain, rather than feeding the
        // compressed transport value into its nonlinear attenuation curve.
        const auto full=static_cast<std::int64_t>(static_cast<std::int32_t>(r->eax))*Range;
        const_cast<engine185::Registers*>(r)->eax=static_cast<std::uint32_t>(full<-32767?-32767:full>32767?32767:full);
    }
    void RestoreScales() {
        if(!scalesSaved_ || !image_)return;
        *reinterpret_cast<int*>(image_+AxisRva+4)=savedSteerScale_;
        *reinterpret_cast<int*>(image_+PitchAxisRva+4)=savedPitchScale_;
        scalesSaved_=false;
    }
    static void __cdecl ScaleEnter(const engine185::Registers*) {
        auto* self=owner_;
        if(!self || !self->active_ || !self->image_)return;
        self->RestoreScales();
        auto* player=*reinterpret_cast<unsigned char**>(self->image_+PlayerRva);
        if(!self->HumanPerson(player))return;
        // Pilot FPS look uses min(Steer, Pitch) equally for yaw and pitch
        // during the analog input pass, preserving the player's slider values.
        auto* steerScale=reinterpret_cast<int*>(self->image_+AxisRva+4);
        auto* pitchScale=reinterpret_cast<int*>(self->image_+PitchAxisRva+4);
        const int steer=*steerScale,pitch=*pitchScale;
        if(steer==pitch)return;
        const int uniform=steer<pitch?steer:pitch;
        self->savedSteerScale_=steer;
        self->savedPitchScale_=pitch;
        self->scalesSaved_=true;
        *steerScale=uniform;
        *pitchScale=uniform;
    }
    static void __cdecl ScaleExit(const engine185::Registers*) {
        auto* self=owner_;
        if(!self)return;
        self->RestoreScales();
    }
public:
    bool Install(HMODULE module) {
        auto* candidate=messages::VerifiedImage(module);
        if(!candidate || (owner_ && owner_!=this))return false;
        unsigned char before[]={0xa1,0,0,0,0};
        const auto options=reinterpret_cast<std::uintptr_t>(candidate+0x4c2ec0);
        std::memcpy(before+1,&options,4);
        unsigned char pitch[]={0xf3,0x0f,0x10,0x05,0,0,0,0};
        const auto one=reinterpret_cast<std::uintptr_t>(candidate+0x41d27c);std::memcpy(pitch+4,&one,4);
        unsigned char scaleEnter[]={0xbb,0,0,0,0};
        const auto table=reinterpret_cast<std::uintptr_t>(candidate+AxisTableRva);std::memcpy(scaleEnter+1,&table,4);
        unsigned char scaleExit[]={0xa0,0,0,0,0};
        const auto exitByte=reinterpret_cast<std::uintptr_t>(candidate+ScaleExitByteRva);std::memcpy(scaleExit+1,&exitByte,4);
        if(active_)return before_.Install(module,BeforeRva,before,sizeof(before),Before) &&
            after_.Install(module,AfterRva,AfterBytes,sizeof(AfterBytes),After) &&
            sim_.Install(module,SimRva,SimBytes,sizeof(SimBytes),Sim) &&
            pitch_.Install(module,PitchRva,pitch,sizeof(pitch),Pitch) &&
            scaleEnter_.Install(module,ScaleEnterRva,scaleEnter,sizeof(scaleEnter),ScaleEnter) &&
            scaleExit_.Install(module,ScaleExitRva,scaleExit,sizeof(scaleExit),ScaleExit);
        // Check all halves and their data contract before writing any site.
        const unsigned char store[]={0xf3,0x0f,0x11,0x44,0x24,0x30};
        if(!messages::Readable(candidate+BeforeRva,5) || std::memcmp(candidate+BeforeRva,before,5) ||
           !messages::Readable(candidate+AfterRva,5) || std::memcmp(candidate+AfterRva,AfterBytes,5) ||
           !messages::Readable(candidate+SimRva-6,14) || std::memcmp(candidate+SimRva-6,store,6) ||
           std::memcmp(candidate+SimRva,SimBytes,8) || !messages::Readable(candidate+SteerRva,4) ||
           !messages::Readable(candidate+PlayerRva,4) || !messages::Readable(candidate+AxisRva,0x54) ||
           *reinterpret_cast<unsigned char**>(candidate+AxisRva)!=candidate+SteerRva ||
           !messages::Readable(candidate+PitchAxisRva,0x54) ||
           *reinterpret_cast<unsigned char**>(candidate+PitchAxisRva)!=candidate+PitchOutRva ||
           !messages::Readable(candidate+PitchRva,8) || std::memcmp(candidate+PitchRva,pitch,8) ||
           !messages::Readable(candidate+ScaleEnterRva,5) || std::memcmp(candidate+ScaleEnterRva,scaleEnter,5) ||
           !messages::Readable(candidate+ScaleExitRva,5) || std::memcmp(candidate+ScaleExitRva,scaleExit,5))return false;
        image_=candidate;owner_=this;
        if(!before_.Install(module,BeforeRva,before,sizeof(before),Before) ||
           !after_.Install(module,AfterRva,AfterBytes,sizeof(AfterBytes),After) ||
           !sim_.Install(module,SimRva,SimBytes,sizeof(SimBytes),Sim) ||
           !pitch_.Install(module,PitchRva,pitch,sizeof(pitch),Pitch) ||
           !scaleEnter_.Install(module,ScaleEnterRva,scaleEnter,sizeof(scaleEnter),ScaleEnter) ||
           !scaleExit_.Install(module,ScaleExitRva,scaleExit,sizeof(scaleExit),ScaleExit)) {Remove();return false;}
        active_=true;return true;
    }
    bool Remove() {
        active_=false;
        RestoreScales();
        if(pending_ && image_)*reinterpret_cast<int*>(image_+SteerRva)=previous_;
        Units(false);
        pending_=false;actor_=0;remainder_[0]=remainder_[1]=0;
        const bool a=before_.Remove(),b=after_.Remove(),c=sim_.Remove(),d=pitch_.Remove(),
            e=scaleEnter_.Remove(),f=scaleExit_.Remove();
        if(a && b && c && d && e && f) {image_=nullptr;if(owner_==this)owner_=nullptr;}
        return a && b && c && d && e && f;
    }
};
inline Adapter adapter;
}}
