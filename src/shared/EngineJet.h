#pragma once
#include "AirRoll.h"
#include "EngineMessages.h"
#include "JetPhysics.h"
#include "JetTrace.h"
#include "NativeHover.h"

namespace vrv { namespace physics {
// Input owns BindDiscrete; IFace_Exec uses a different config callback.
// inputbind.load resets all controls, so parse only our leaf with Input's
// callback. The reader's false third argument makes missing files nonfatal.
using JetBindingReader=bool (__cdecl*)(const char*,void*,bool);
inline JetBindingReader JetBindingsReader(HMODULE module)
{
    using vrv::messages::Readable;
    auto* image=reinterpret_cast<unsigned char*>(module);
    if(!Readable(image,4096)) return nullptr;
    const auto* dos=reinterpret_cast<const IMAGE_DOS_HEADER*>(image);
    if(dos->e_magic!=IMAGE_DOS_SIGNATURE || dos->e_lfanew<64 || dos->e_lfanew>0x1000) return nullptr;
    const auto* nt=reinterpret_cast<const IMAGE_NT_HEADERS32*>(image+dos->e_lfanew);
    if(!Readable(nt,sizeof(*nt)) || nt->Signature!=IMAGE_NT_SIGNATURE ||
       nt->FileHeader.Machine!=IMAGE_FILE_MACHINE_I386 || nt->FileHeader.TimeDateStamp!=vrv::messages::EngineTimestamp ||
       nt->OptionalHeader.Magic!=IMAGE_NT_OPTIONAL_HDR32_MAGIC || nt->OptionalHeader.SizeOfImage!=vrv::messages::EngineImageSize) return nullptr;
    const unsigned char reader[]={0x68,0x7c,2,0,0};
    const unsigned char callback[]={0x55,0x8b,0xec,0x83,0xe4,0xf8,0x83,0xec,0x14};
    if(!Readable(image+0x70dd8,sizeof(reader)) || std::memcmp(image+0x70dd8,reader,sizeof(reader)) ||
       !Readable(image+0x195135,sizeof(callback)) || std::memcmp(image+0x195135,callback,sizeof(callback))) return nullptr;
    return reinterpret_cast<JetBindingReader>(image+0x70dd8);
}
inline bool LoadJetBindings(HMODULE module,const char* file)
{
    const auto reader=JetBindingsReader(module);
    return reader && file && file[0] && reader(file,reinterpret_cast<unsigned char*>(module)+0x195135,false);
}
// Native weapon-input dispatch runs in each engine world. Mission Execute
// alone is insufficient for an independently predicted Jet input.
class JetInputHook {
public:
    using Callback=void (*)(unsigned char*);
    using KeySampler=bool (*)();
    using RollSampler=unsigned char (*)();
    using PhysicsCallback=void (*)(unsigned char*,const unsigned char*);
    using CopyCallback=void (*)(unsigned char*,const unsigned char*);
private:
    struct Site {unsigned char* entry=nullptr;unsigned char* code=nullptr;unsigned char saved[16]={},patch[16]={};size_t size=0;};
    Site sites_[5];
    Callback callback_=nullptr;
    KeySampler keys_=nullptr;
    RollSampler roll_=nullptr;
    unsigned char* image_=nullptr;
    PhysicsCallback physics_=nullptr;
    CopyCallback copy_=nullptr;
    inline static thread_local unsigned char* physicsActor_=nullptr;
    using Original=std::uintptr_t (__thiscall*)(void*);
    static std::uintptr_t __fastcall Generic(void* object,void*) {
        return instance_->Call(0,object);
    }
    static void __fastcall Encode(unsigned char* input,unsigned char* wire) {
        using Function=void (__fastcall*)(unsigned char*,unsigned char*);
        reinterpret_cast<Function>(instance_->sites_[1].code)(input,wire);
        // Stock uses only bits 0..4 of byte 9. Keep all native axes/buttons.
        const bool held=instance_->keys_ && instance_->keys_();
        const unsigned char roll=instance_->roll_ ? instance_->roll_() : 0;
        wire[9]=vrv::airroll::PackTurnInput(wire[9],held,roll);
        vrv::jet::jetTrace.Encode(held);
    }
    static std::uintptr_t __fastcall Decode(unsigned char* wire,void*) {
        const auto result=reinterpret_cast<Original>(instance_->sites_[2].code)(wire);
        // Native decoder initializes 37 bytes; its 40-byte result has padding.
        // This byte is rebuilt from this player's turn-history record, never
        // a DLL-global key state, and is ignored by every native control.
        const bool held=(wire[9]&0x20)!=0;
        instance_->image_[0xa8fa3a4+37]=vrv::airroll::ReadTurnInput(wire[9]);
        vrv::jet::jetTrace.Decode(held);
        return result;
    }
    static std::uintptr_t __fastcall OuterPhysics(unsigned char* object,void*,const unsigned char* time) {
        struct Context {
            unsigned char* previous;
            ~Context() {physicsActor_=previous;}
        } context{physicsActor_};
        physicsActor_=object;
        using Function=std::uintptr_t (__thiscall*)(void*,const void*);
        return reinterpret_cast<Function>(instance_->sites_[0].code)(object,time);
    }
    static std::uintptr_t __fastcall Physics(unsigned char* list,void*,const unsigned char* time) {
        auto* object=physicsActor_;
        const bool owner=object && *reinterpret_cast<unsigned char**>(object+0x4b8)==list;
        // Generic has just dispatched native weapon triggers. Old saves can
        // still contain our former JetPack: mute it before its native tick.
        if(owner && instance_->callback_) instance_->callback_(object);
        using Function=std::uintptr_t (__thiscall*)(void*,const void*);
        const auto result=reinterpret_cast<Function>(instance_->sites_[3].code)(list,time);
        if(owner && instance_->physics_) instance_->physics_(object,time);
        return result;
    }
    inline static unsigned char* copyCode_=nullptr;
    static void __cdecl ObserveCopy(unsigned char* target,const unsigned char* source) {
        if(instance_->copy_ && target && source && target[0x382]>=source[0x382]) instance_->copy_(target,source);
        if(target && source && source[0x382]==0 && target[0x382]>=1 && target[0x382]<=2)
            vrv::hover::CopyPrediction(*reinterpret_cast<const int*>(source+0x2e0)&0xfffff,target[0x382]);
    }
    // RVA23e9f4 reuses ECX after SetPredictionCounterpart to create the
    // reciprocal link. A C++ thiscall wrapper may clobber it, breaking native
    // prediction identities on every snapshot (including craft without Jet).
    // Observe before tail-calling the original, preserving its full entry
    // register/flags/FP state and letting its exact return contract win.
    static void Copy();
    std::uintptr_t Call(int index,void* object) {
        const auto result=reinterpret_cast<Original>(sites_[index].code)(object);
        if(callback_) callback_(static_cast<unsigned char*>(object));
        return result;
    }
    inline static JetInputHook* instance_=nullptr;
    bool Add(Site& site,unsigned char* entry,const unsigned char* signature,size_t size,void* destination) {
        if(!vrv::messages::Readable(entry,size) || std::memcmp(entry,signature,size)) return false;
        auto* code=static_cast<unsigned char*>(VirtualAlloc(nullptr,size+5,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
        if(!code) return false;
        std::memcpy(code,signature,size);vrv::messages::Jump(code+size,entry+size);
        DWORD old=0;
        if(!VirtualProtect(code,size+5,PAGE_EXECUTE_READ,&old) || !FlushInstructionCache(GetCurrentProcess(),code,size+5)) {
            VirtualFree(code,0,MEM_RELEASE);return false;
        }
        unsigned char patch[16];std::memset(patch,0x90,sizeof(patch));
        patch[0]=0xe9;const auto delta=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(destination)-reinterpret_cast<std::uintptr_t>(entry+5));
        std::memcpy(patch+1,&delta,4);
        if(!VirtualProtect(entry,size,PAGE_EXECUTE_READWRITE,&old)) {VirtualFree(code,0,MEM_RELEASE);return false;}
        site.entry=entry;site.code=code;site.size=size;
        std::memcpy(site.saved,signature,size);std::memcpy(site.patch,patch,size);std::memcpy(entry,patch,size);
        DWORD ignored=0;const bool flushed=FlushInstructionCache(GetCurrentProcess(),entry,size)!=FALSE;
        const bool protectedAgain=VirtualProtect(entry,size,old,&ignored)!=FALSE;
        return flushed && protectedAgain;
    }
public:
    bool Install(HMODULE module,Callback callback,KeySampler keys=nullptr,PhysicsCallback physics=nullptr,CopyCallback copy=nullptr,RollSampler roll=nullptr) {
        if(sites_[0].entry) {
            if(callback_!=callback || keys_!=keys || physics_!=physics || copy_!=copy || roll_!=roll) return false;
            const int count=physics_?5:3;
            const bool liveExe=module && module==GetModuleHandleW(nullptr) &&
                image_==reinterpret_cast<unsigned char*>(module);
            for(int i=0;i<count;++i) {const auto& site=sites_[i];if(!site.entry ||
                (!liveExe && !vrv::messages::Readable(site.entry,site.size)) ||
                std::memcmp(site.entry,site.patch,site.size)) return false;
            }
            return true;
        }
        if(instance_ && instance_!=this) return false;
        auto* image=reinterpret_cast<unsigned char*>(module);
        if(!callback || !vrv::messages::Readable(image,4096)) return false;
        const auto* dos=reinterpret_cast<const IMAGE_DOS_HEADER*>(image);
        if(dos->e_magic!=IMAGE_DOS_SIGNATURE || dos->e_lfanew<64 || dos->e_lfanew>0x1000) return false;
        const auto* nt=reinterpret_cast<const IMAGE_NT_HEADERS32*>(image+dos->e_lfanew);
        if(!vrv::messages::Readable(nt,sizeof(*nt)) || nt->Signature!=IMAGE_NT_SIGNATURE ||
           nt->FileHeader.Machine!=IMAGE_FILE_MACHINE_I386 || nt->FileHeader.TimeDateStamp!=vrv::messages::EngineTimestamp ||
           nt->OptionalHeader.Magic!=IMAGE_NT_OPTIONAL_HDR32_MAGIC ||
           nt->OptionalHeader.SizeOfImage!=vrv::messages::EngineImageSize) return false;
        const unsigned char generic[]={0x56,0x8b,0xf1,0x80,0xbe,0x26,7,0,0,0};
        if(!physics && (!vrv::messages::Readable(image+0x141cce,sizeof(generic)) || std::memcmp(image+0x141cce,generic,sizeof(generic)))) return false;
        const unsigned char encode[]={0x66,0x8b,1,0x66,0x89,0x42,4};
        unsigned char decode[]={0x8b,0xd1,0xb9,0,0,0,0,0x53};
        const auto decoded=reinterpret_cast<std::uintptr_t>(image+0xa8fa3a4);
        std::memcpy(decode+3,&decoded,4);
        if(!vrv::messages::Readable(image+0x194c8d,sizeof(encode)) || std::memcmp(image+0x194c8d,encode,sizeof(encode)) ||
           !vrv::messages::Readable(image+0x194b9b,sizeof(decode)) || std::memcmp(image+0x194b9b,decode,sizeof(decode)) ||
           !vrv::messages::Readable(image+0xa8fa3a4,40)) return false;
        unsigned char physicsEntry[]={0x6a,0x68,0xb8,0,0,0,0};
        const auto handler=reinterpret_cast<std::uintptr_t>(image+0x340ffc);
        std::memcpy(physicsEntry+3,&handler,4);
        const unsigned char copyEntry[]={0x55,0x8b,0xec,0x8b,0x55,0x08,0x89,0x91,0x84,0x03,0x00,0x00};
        const unsigned char listEntry[]={0x55,0x8b,0xec,0x56,0x57};
        const unsigned char impulse[]={0x55,0x8b,0xec,0x8b,0x45,8,0xf3,0x0f,0x10,0x81,0x20,3,0,0};
        if((physics==nullptr)!=(copy==nullptr)) return false;
        if(physics && (!vrv::messages::Readable(image+0x13d211,sizeof(physicsEntry)) ||
           std::memcmp(image+0x13d211,physicsEntry,sizeof(physicsEntry)) ||
           !vrv::messages::Readable(image+0x133833,sizeof(listEntry)) || std::memcmp(image+0x133833,listEntry,sizeof(listEntry)) ||
           !vrv::messages::Readable(image+0x1ef5f2,sizeof(copyEntry)) || std::memcmp(image+0x1ef5f2,copyEntry,sizeof(copyEntry)) ||
           !vrv::messages::Readable(image+0x1d2d8,sizeof(impulse)) || std::memcmp(image+0x1d2d8,impulse,sizeof(impulse)))) return false;
        MEMORY_BASIC_INFORMATION region={};VirtualQuery(image+(physics?0x13d211:0x141cce),&region,sizeof(region));
        if(!(region.Protect&(PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return false;
        // A later third-party detour could retain our callback. Pin its module
        // so even a conflicting PostRun cannot leave a dangling DLL address.
        HMODULE owner=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&Generic),&owner)) return false;
        instance_=this;callback_=callback;keys_=keys;roll_=roll;image_=image;physics_=physics;copy_=copy;
        if(!(physics?Add(sites_[0],image+0x13d211,physicsEntry,sizeof(physicsEntry),reinterpret_cast<void*>(&OuterPhysics)):
                     Add(sites_[0],image+0x141cce,generic,sizeof(generic),reinterpret_cast<void*>(&Generic))) ||
           !Add(sites_[1],image+0x194c8d,encode,sizeof(encode),reinterpret_cast<void*>(&Encode)) ||
           !Add(sites_[2],image+0x194b9b,decode,sizeof(decode),reinterpret_cast<void*>(&Decode))) {Remove();return false;}
        if(physics && (!Add(sites_[3],image+0x133833,listEntry,sizeof(listEntry),reinterpret_cast<void*>(&Physics)) ||
            !Add(sites_[4],image+0x1ef5f2,copyEntry,sizeof(copyEntry),reinterpret_cast<void*>(&Copy)))) {Remove();return false;}
        copyCode_=sites_[4].code;
        return true;
    }
    bool Remove() {
        callback_=nullptr;keys_=nullptr;roll_=nullptr;physics_=nullptr;copy_=nullptr;bool ok=true;
        vrv::jet::physicsStates.Clear();
        for(auto& site:sites_) {
            if(!site.entry) continue;
            if(!vrv::messages::Readable(site.entry,site.size) || std::memcmp(site.entry,site.patch,site.size)) {ok=false;continue;}
            DWORD old=0;
            if(!VirtualProtect(site.entry,site.size,PAGE_EXECUTE_READWRITE,&old)) {ok=false;continue;}
            std::memcpy(site.entry,site.saved,site.size);
            const bool flushed=FlushInstructionCache(GetCurrentProcess(),site.entry,site.size)!=FALSE;DWORD ignored=0;
            const bool protectedAgain=VirtualProtect(site.entry,site.size,old,&ignored)!=FALSE;
            VirtualFree(site.code,0,MEM_RELEASE);site={};ok=flushed && protectedAgain && ok;
        }
        if(ok) {instance_=nullptr;copyCode_=nullptr;}
        return ok;
    }
};
inline __declspec(naked) void JetInputHook::Copy() {
    __asm {
        pushfd
        pushad
        mov ebp,esp
        sub esp,210h
        and esp,0fffffff0h
        fxsave [esp]
        push dword ptr [ebp+40]
        push dword ptr [ebp+24]
        call ObserveCopy
        add esp,8
        fxrstor [esp]
        mov esp,ebp
        popad
        popfd
        jmp dword ptr [copyCode_]
    }
}
inline JetInputHook nativeJetInput;
inline int NativeJetTurn(unsigned char* image)
{
    using vrv::messages::Readable;
    if(!image) return -1;
    static unsigned char* verifiedLiveExe=nullptr;
    static unsigned char* verifiedClock=nullptr;
    const auto* liveExe=reinterpret_cast<const unsigned char*>(GetModuleHandleW(nullptr));
    if(image==liveExe && image==verifiedLiveExe) {
        auto* clock=*reinterpret_cast<unsigned char**>(image+0x4c8e18);
        if(!clock) return -1;
        if(clock==verifiedClock) return *reinterpret_cast<int*>(clock+0x60);
        if(!Readable(clock,0x64)) return -1;
        verifiedClock=clock;
        return *reinterpret_cast<int*>(clock+0x60);
    }
    if(!Readable(image+0x4c8e18,4)) return -1;
    auto* clock=*reinterpret_cast<unsigned char**>(image+0x4c8e18);
    if(!clock || !Readable(clock,0x64)) return -1;
    if(image==liveExe) {verifiedLiveExe=image;verifiedClock=clock;}
    return *reinterpret_cast<int*>(clock+0x60);
}
// Same native controller id and current-world turn used by Player at RVAf5028.
// The native reader performs player lookup, prediction/history and fallback.
inline unsigned char NativePlayerDriveInput(unsigned char* object,unsigned char* image)
{
    using vrv::messages::Readable;
    const bool liveExe=image && image==reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
    if(liveExe ? (reinterpret_cast<std::uintptr_t>(object)<0x10000u) : !Readable(object,0x424)) return false;
    const int turn=NativeJetTurn(image);
    if(turn<0) return false;
    const int controller=*reinterpret_cast<int*>(object+0x420);
    if(controller<0) return false;
    using Inputs=unsigned char* (__fastcall*)(int,int);
    auto* input=reinterpret_cast<Inputs>(image+0x1d5cb0)(controller,turn);
    return input && (liveExe ? (reinterpret_cast<std::uintptr_t>(input)>=0x10000u) : Readable(input,38)) ? input[37] & 7 : 0;
}
inline bool NativeJetHeld(unsigned char* object,unsigned char* image)
{
    return (NativePlayerDriveInput(object,image)&1)!=0;
}
inline unsigned char* JetActor(int handle)
{
    if(!handle) return nullptr;
    auto* image=reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
    if(!JetBindingsReader(reinterpret_cast<HMODULE>(image))) return nullptr;
    const unsigned char resolve[]={0xe8,0x06,0xb9,0x14,0,0x85,0xc0,0x74,0x0c,0xf7,0x80,0xe8,2,0,0,0,4,0,0,0x74,2,0x33,0xc0,0xc3};
    if(!vrv::messages::Readable(image+0xb37d,sizeof(resolve)) || std::memcmp(image+0xb37d,resolve,sizeof(resolve))) return nullptr;
    using Resolve=unsigned char* (__fastcall*)(int);
    auto* object=reinterpret_cast<Resolve>(image+0xb37d)(handle);
    return object && vrv::messages::Readable(object,0x728)?object:nullptr;
}
inline bool ReadNativeJetState(int handle,JetBoost::State& state,bool create=false)
{
    auto* object=JetActor(handle);
    return object && vrv::jet::physicsStates.Read(reinterpret_cast<std::uintptr_t>(object),handle,state,create);
}
inline void RestoreNativeJetState(int handle,const JetBoost::State& state)
{
    auto* object=JetActor(handle);
    if(object) vrv::jet::physicsStates.Restore(reinterpret_cast<std::uintptr_t>(object),handle,state);
}
} }
