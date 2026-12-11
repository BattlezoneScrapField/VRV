#pragma once
#include "EngineVideoEditing.h"
#include <dxgi.h>
namespace vrv { namespace video { namespace frames {
// Public185, REA image base 0xde0000: 0x10a3888 / 0x10a3893.
// The displaced instructions contain no relative branches/calls. The post-call
// absolute store is generated from the relocated module's real data address.
inline constexpr DWORD PresentBeforeRva=0x2c3888,PresentAfterRva=0x2c3893,PresentResultRva=0x5fc448;
inline constexpr unsigned char PresentBeforeBytes[]={0xff,0x74,0x24,0x64,0x51};
inline constexpr size_t PresentAfterSize=5;
inline constexpr DWORD ItemEnqueueRva=0x2c9500,ItemBeforeRva=0x2c7d78,ItemAfterRva=0x2c7d7f,ItemCounterRva=0x5fc25c;
inline constexpr unsigned char ItemEnqueueBytes[]={0x55,0x8b,0xec,0x83,0xec,0x08};
inline constexpr unsigned char ItemBeforeBytes[]={0x8b,0x06,0x8b,0xce,0xff,0x50,0x04};
inline constexpr size_t ItemAfterSize=6;
class PresentationHooks {
public:
    using Before=void (*)(IDXGISwapChain*,UINT,UINT) noexcept;
    using After=void (*)(HRESULT) noexcept;
private:
    Gate before_,after_;
    Before onBefore_=nullptr;
    After onAfter_=nullptr;
    bool enabled_=false,pending_=false;
    inline static PresentationHooks* owner_=nullptr;
    static bool IsReadableStackArg(std::uintptr_t addr,size_t bytes) noexcept {
        if(addr<0x10000u)return false;
        // Fast path: check live per-thread committed stack bounds from TEB/NT_TIB.
        // Automatically tracks render-thread identity, thread replacement, fibers,
        // stack growth, and guard-page boundaries with zero stale cached regions.
        const auto* tib=reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
        if(tib) {
            const auto limit=reinterpret_cast<std::uintptr_t>(tib->StackLimit);
            const auto base=reinterpret_cast<std::uintptr_t>(tib->StackBase);
            if(limit<base && addr>=limit && addr<base && (base-addr)>=bytes)
                return true;
        }
        return messages::Readable(reinterpret_cast<const void*>(addr),bytes);
    }
    static bool __cdecl BeforeCall(const engine185::Registers* registers) {
        auto* self=owner_;if(!self)return false;
        // pushfd precedes pushad: snapshot ESP is original ESP minus four.
        const auto addr=static_cast<std::uintptr_t>(registers->esp+0x68);
        const auto* flags=reinterpret_cast<const UINT*>(addr);
        self->pending_=IsReadableStackArg(addr,sizeof(*flags));
        if(self->pending_)self->onBefore_(reinterpret_cast<IDXGISwapChain*>(registers->edx),registers->ecx,*flags);
        return false;
    }
    static bool __cdecl AfterCall(const engine185::Registers* registers) {
        auto* self=owner_;if(self&&self->pending_){self->pending_=false;self->onAfter_(static_cast<HRESULT>(registers->eax));}return false;
    }
public:
    PresentationHooks()=default;
    PresentationHooks(const PresentationHooks&)=delete;
    PresentationHooks& operator=(const PresentationHooks&)=delete;
    bool Install(HMODULE module,Before before,After after) {
        auto* image=messages::VerifiedImage(module);if(!image||!before||!after||(owner_&&owner_!=this))return false;
        unsigned char post[PresentAfterSize]={0xa3};const auto result=reinterpret_cast<std::uintptr_t>(image+PresentResultRva);memcpy(post+1,&result,4);
        owner_=this;onBefore_=before;onAfter_=after;
        if(!before_.Install(module,PresentBeforeRva,PresentBeforeBytes,sizeof(PresentBeforeBytes),BeforeCall,0,&enabled_)||
            !after_.Install(module,PresentAfterRva,post,sizeof(post),AfterCall,0,&enabled_)){Remove();return false;}
        return true;
    }
    void Enable(bool enabled){enabled_=enabled;if(!enabled)pending_=false;}
    bool Remove() {
        enabled_=pending_=false;const bool after=after_.Remove(),before=before_.Remove();if(after&&before&&owner_==this)owner_=nullptr;return after&&before;
    }
};
enum class ItemEvent { Enqueue,BeforeDraw,AfterDraw };
// Transparent items are sorted and flushed later, outside the source render
// scope. Track each item when enqueued and recover its tag at actual dispatch.
class RenderItemHooks {
public:
    using Observer=void (*)(ItemEvent,std::uintptr_t) noexcept;
private:
    Gate enqueue_,before_,after_;
    Observer observer_=nullptr;
    bool enabled_=false;
    inline static RenderItemHooks* owner_=nullptr;
    static bool __cdecl Enqueue(const engine185::Registers* r){if(owner_&&r->ecx)owner_->observer_(ItemEvent::Enqueue,r->ecx);return false;}
    static bool __cdecl Before(const engine185::Registers* r){if(owner_)owner_->observer_(ItemEvent::BeforeDraw,r->esi);return false;}
    static bool __cdecl After(const engine185::Registers* r){if(owner_)owner_->observer_(ItemEvent::AfterDraw,r->esi);return false;}
public:
    RenderItemHooks()=default;
    RenderItemHooks(const RenderItemHooks&)=delete;
    RenderItemHooks& operator=(const RenderItemHooks&)=delete;
    bool Install(HMODULE module,Observer observer) {
        auto* image=messages::VerifiedImage(module);if(!image||!observer||(owner_&&owner_!=this))return false;
        unsigned char post[ItemAfterSize]={0xff,0x05};const auto counter=reinterpret_cast<std::uintptr_t>(image+ItemCounterRva);memcpy(post+2,&counter,4);
        owner_=this;observer_=observer;
        if(!enqueue_.Install(module,ItemEnqueueRva,ItemEnqueueBytes,sizeof(ItemEnqueueBytes),Enqueue,0,&enabled_)||
            !before_.Install(module,ItemBeforeRva,ItemBeforeBytes,sizeof(ItemBeforeBytes),Before,0,&enabled_)||
            !after_.Install(module,ItemAfterRva,post,sizeof(post),After,0,&enabled_)){Remove();return false;}
        return true;
    }
    void Enable(bool enabled){enabled_=enabled;}
    bool Remove(){enabled_=false;const bool after=after_.Remove(),before=before_.Remove(),enqueue=enqueue_.Remove();if(after&&before&&enqueue&&owner_==this)owner_=nullptr;return after&&before&&enqueue;}
};
} } }
