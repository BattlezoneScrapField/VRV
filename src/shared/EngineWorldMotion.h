#pragma once
#include "EngineMessages.h"
#include "NativePatch.h"

namespace vrv { namespace physics {
// Public BZCC 2.0.185 StepWorld: after mission Update (world zero only), before
// the native per-world physics step. Keep the original CALL and every piece
// of its return state; LTCG callers have contracts beyond ordinary cdecl.
//
// T-1108 (docs/NATIVE_PATCH_AUDIT.md): the 5 site bytes are one
// nativepatch::PageTransaction on page 0x11b000. A refused flush or protection
// call stays owed and the next Remove or Install settles it with the
// protection the first unlock found (the T-1107 header took RWX for it after a
// refused restore, forgot the site after a failed removal and freed the
// trampoline under any thread still inside it). A site another writer changed
// is a Conflict and is never written again.
// D4: the trampoline is built once per object and never freed (the DLL is
// pinned through Dispatch), so no thread can be left inside freed code.
class WorldMotionHook {
public:
    using Callback=void (*)();
    using Site=vrv::nativepatch::PageTransaction<1,8>;
private:
    static constexpr DWORD EntryRva=0x11b528,PageRva=EntryRva&~DWORD(0xfff),TargetRva=0x177a1c;
    inline static WorldMotionHook* instance_=nullptr;
    inline static constexpr unsigned char original_[5]={0xe8,0xef,0xc4,0x05,0x00};
    Site site_{};
    unsigned char* image_=nullptr;   // the engine image the trampoline returns to
    unsigned char* code_=nullptr;    // the trampoline: built once, never freed
    Callback callback_=nullptr;
    static void __cdecl Dispatch() {
        WorldMotionHook* self=instance_;
        if(self && self->callback_) self->callback_();
    }
    // Builds the trampoline for this engine image once. Freeing it here is
    // safe only because no site jumps to it yet.
    bool Trampoline(unsigned char* image) {
        if(code_) return image_==image;
        HMODULE owner=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&Dispatch),&owner)) return false;
        auto* code=static_cast<unsigned char*>(VirtualAlloc(nullptr,80,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
        if(!code) return false;
        code[0]=0xe8;
        const auto original=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image+TargetRva)-
            reinterpret_cast<std::uintptr_t>(code+5));
        std::memcpy(code+1,&original,4);
        const unsigned char observe[]={0x9c,0x60,0x8b,0xec,0x81,0xec,0x10,2,0,0,0x83,0xe4,0xf0,
            0x0f,0xae,4,0x24,0xb8,0,0,0,0,0xff,0xd0,0x0f,0xae,0x0c,0x24,0x8b,0xe5,0x61,0x9d};
        std::memcpy(code+5,observe,sizeof(observe));
        const auto address=reinterpret_cast<std::uintptr_t>(&Dispatch);std::memcpy(code+5+18,&address,4);
        messages::Jump(code+5+sizeof(observe),image+EntryRva+5);
        DWORD old=0;
        if(!VirtualProtect(code,80,PAGE_EXECUTE_READ,&old) || !FlushInstructionCache(GetCurrentProcess(),code,80)) {
            VirtualFree(code,0,MEM_RELEASE);return false;
        }
        code_=code;image_=image;
        return true;
    }
public:
    WorldMotionHook()=default;
    WorldMotionHook(const WorldMotionHook&)=delete;
    WorldMotionHook& operator=(const WorldMotionHook&)=delete;
    // The hook holds its site with a callback armed. A patch left in place by
    // a removal without write access is not active: its callback is off.
    bool Active() const {return callback_ && site_.Applied();}
    bool Install(HMODULE module,Callback callback) {
        using vrv::messages::Readable;
        static_assert(sizeof(void*)==4,"World motion requires x86");
        if(!callback || (instance_ && instance_!=this)) return false;
        auto* image=messages::VerifiedImage(module);if(!image) return false;
        vrv::nativepatch::LivePage io;
        if(site_.Applied()) {
            // A verified hook left in place (a removal without write access) is
            // armed again by the next mission without writing.
            site_.Recover(io);
            if(site_.Applied() && !site_.Owes()) {
                if(image!=image_ || (callback_ && callback_!=callback)) return false;
                callback_=callback;
                return true;
            }
        }
        // Settles what an earlier failure still owes; a Conflict stays.
        if(!Remove()) return false;
        const unsigned char site[8]={0xe8,0xef,0xc4,0x05,0x00,0x8d,0x4d,0xd0};
        if(!Readable(image+EntryRva,sizeof(site)) || std::memcmp(image+EntryRva,site,sizeof(site))) return false;
        MEMORY_BASIC_INFORMATION region={};
        if(!VirtualQuery(image+EntryRva,&region,sizeof(region)) ||
           !(region.Protect&(PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return false;
        if(!Trampoline(image)) return false;
        unsigned char patch[5];patch[0]=0xe9;
        const auto relative=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(code_)-
            reinterpret_cast<std::uintptr_t>(image+EntryRva+5));
        std::memcpy(patch+1,&relative,4);
        site_.Clear();
        if(!site_.AddKnown(image+PageRva,EntryRva-PageRva,original_,patch,sizeof(patch))) return false;
        image_=image;instance_=this;callback_=callback;
        if(site_.Apply(io)) return true;
        callback_=nullptr;
        return false;
    }
    // True once the site holds its stock bytes and nothing is owed. A failure
    // keeps the site (and its debts) for the next Remove or Install; the
    // callback is off either way.
    bool Remove() {
        callback_=nullptr;
        if(site_.Idle()) {
            if(instance_==this) instance_=nullptr;
            return true;
        }
        vrv::nativepatch::LivePage io;
        if(!site_.Revert(io) || !site_.Idle()) return false;
        if(instance_==this) instance_=nullptr;
        return true;
    }
    vrv::nativepatch::State Current() const {return site_.Current();}
    const Site& Transaction() const {return site_;}
};
inline WorldMotionHook nativeWorldMotion;
} }
