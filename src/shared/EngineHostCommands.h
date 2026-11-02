#pragma once
#include "EngineMessages.h"
#include <array>

namespace vrv { namespace hostcommands {
// Public185 VarSys commands normally forward to the current mission. The shell
// has no mission, so host-menu actions need their own scope callback instead.
// Only this new top-level scope is owned; no native dispatcher is detoured.
inline constexpr const char* ScopeName="vrvhostpolicy";
inline constexpr const char* Names[]={
    "vrvhostpolicy.apply", "vrvhostpolicy.save", "vrvhostpolicy.reset",
    "vrvhostpolicy.load1", "vrvhostpolicy.load2", "vrvhostpolicy.load3",
    "vrvhostpolicy.store1", "vrvhostpolicy.store2", "vrvhostpolicy.store3",
    "vrvhostpolicy.launch", "vrvhostpolicy.refresh"
};
constexpr size_t CommandCount=sizeof(Names)/sizeof(Names[0]);
constexpr DWORD CreateRva=0x9f9fc, FindRva=0x3335b6, LookupRva=0x33344a;
constexpr DWORD MakeRva=0x333594, DefaultHandlerRva=0x9fbd8;
using Handler=void (__cdecl*)(unsigned long);

inline bool Executable(const void* address,size_t size) {
    MEMORY_BASIC_INFORMATION region={};
    return messages::Readable(address,size) && VirtualQuery(address,&region,sizeof(region)) &&
        (region.Protect&(PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY));
}
inline bool Writable(const void* address,size_t size) {
    MEMORY_BASIC_INFORMATION region={};
    return messages::Readable(address,size) && VirtualQuery(address,&region,sizeof(region)) &&
        (region.Protect&(PAGE_READWRITE|PAGE_WRITECOPY|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY));
}
inline unsigned char* VerifiedRegistry(HMODULE module) {
    static_assert(sizeof(void*)==4,"Host command registry requires public185 x86");
    auto* image=messages::VerifiedImage(module);if(!image) return nullptr;
    // Captured independently from the public185 live image. Absolute operands
    // are relocated; relative calls retain their captured RVA displacements.
    unsigned char create[]={0x55,0x8b,0xec,0x51,0x6a,0,0xff,0x75,8,0xe8,0x8a,0x3b,0x29,0,0x59,0x59,
        0x8b,0x4d,8,0xe8,0xa2,0x3b,0x29,0,0x8b,0x40,0x40,0xc7,0x40,0x28,0,0,0,0,0x59,0x5d,0xc3};
    unsigned char lookup[]={0x55,0x8b,0xec,0x51,0x51,0xa1,0,0,0,0,0x33,0xc5,0x89,0x45,0xfc,0x83,
        0x65,0xf8,0,0x8d,0x45,8,0x50,0x8d,0x45,0xf8,0xb9,0,0,0,0,0x50,0xe8,0xec,0xa6,0xcd,0xff,
        0x8b,0x45,0xf8,0x3b,5,0,0,0,0,0x75,4,0x33,0xc0,0xeb,3,0x8b,0x40,0x0c,0x8b,0x4d,0xfc,
        0x33,0xcd,0xe8,0xc1,0xf9,0xd3,0xff,0xc9,0xc3};
    constexpr unsigned char make[]={0x55,0x8b,0xec,0x8b,0x4d,8,0xe8,0x27,0xfc,0xff,0xff,0x8b,0x48,
        0x40,0xc7,0x40,0x1c,5,0,0,0,0x8b,9,0x0b,0x4d,0x0c,0x83,0xc9,1,0x89,0x48,0x18,0x5d,0xc3};
    constexpr unsigned char find[]={0x6a,0,0x51,0xe8,0xc3,0xa7,0xff,0xff,0x50,0xe8,0x86,0xfe,0xff,0xff,0x83,0xc4,0x0c,0xc3};
    const auto base=reinterpret_cast<std::uintptr_t>(image);
    const std::uint32_t handler=static_cast<std::uint32_t>(base+DefaultHandlerRva);
    const std::uint32_t cookie=static_cast<std::uint32_t>(base+0x45c034);
    const std::uint32_t registry=static_cast<std::uint32_t>(base+0xa8632b0);
    const std::uint32_t sentinel=registry+4;
    std::memcpy(create+30,&handler,4);std::memcpy(lookup+6,&cookie,4);
    std::memcpy(lookup+27,&registry,4);std::memcpy(lookup+42,&sentinel,4);
    if(!Executable(image+CreateRva,sizeof(create)) || std::memcmp(image+CreateRva,create,sizeof(create)) ||
       !Executable(image+FindRva,sizeof(find)) || std::memcmp(image+FindRva,find,sizeof(find)) ||
       !Executable(image+LookupRva,sizeof(lookup)) || std::memcmp(image+LookupRva,lookup,sizeof(lookup)) ||
       !Executable(image+MakeRva,sizeof(make)) || std::memcmp(image+MakeRva,make,sizeof(make))) return nullptr;
    return image;
}

// Calls belong to the engine's serialized shell/startup thread. A failed first
// registration is terminal for this object: retained native names cannot be
// recreated safely (VarSys treats duplicates as fatal). No deletion API is used.
class CommandScope {
    unsigned char* image_=nullptr;
    unsigned char* root_=nullptr;
    unsigned char* context_=nullptr;
    std::array<void*,CommandCount> items_{};
    Handler callback_=nullptr;
    bool attempted_=false;
    void* Find(const char* name) const {
        return reinterpret_cast<void* (__fastcall*)(const char*)>(image_+FindRva)(name);
    }
    Handler* Slot() const {return reinterpret_cast<Handler*>(context_+0x28);}
    bool OwnsRecords() const {
        if(!image_ || VerifiedRegistry(reinterpret_cast<HMODULE>(image_))!=image_ ||
           Find(ScopeName)!=root_ || !messages::Readable(root_,0x44) ||
           *reinterpret_cast<const DWORD*>(root_+0x1c)!=6 ||
           *reinterpret_cast<unsigned char* const*>(root_+0x0c)!=context_ ||
           !Writable(context_,0x2c) || *reinterpret_cast<unsigned char* const*>(context_+4)!=root_) return false;
        for(size_t i=0;i<CommandCount;++i) {
            auto* item=static_cast<unsigned char*>(items_[i]);
            if(!item || Find(Names[i])!=item || !messages::Readable(item,0x44) ||
               *reinterpret_cast<const DWORD*>(item+0x1c)!=5 ||
               *reinterpret_cast<unsigned char* const*>(item+0x40)!=context_) return false;
        }
        return true;
    }
public:
    CommandScope()=default;
    CommandScope(const CommandScope&)=delete;
    CommandScope& operator=(const CommandScope&)=delete;
    // Deliberately no destructor write: the registry may already be destroyed
    // at process exit. Explicit Remove is available while the engine is alive.
    bool Active() const {return callback_ && OwnsRecords() && *Slot()==callback_;}
    bool Install(HMODULE module,Handler callback) {
        if(attempted_) return image_==reinterpret_cast<unsigned char*>(module) && callback_==callback && Active();
        auto* image=VerifiedRegistry(module);
        if(!image || !callback || !Executable(reinterpret_cast<const void*>(callback),1)) return false;
        image_=image;
        // A root or leaf CRC collision refuses before CreateCommand can touch
        // any native record or an existing scope's handler.
        if(Find(ScopeName)) {image_=nullptr;return false;}
        for(const auto* name:Names) if(Find(name)) {image_=nullptr;return false;}
        HMODULE owner=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(callback),&owner)) {image_=nullptr;return false;}
        attempted_=true;
        for(size_t i=0;i<CommandCount;++i) {
            reinterpret_cast<void (__cdecl*)(const char*)>(image_+CreateRva)(Names[i]);
            items_[i]=Find(Names[i]);
            auto* root=static_cast<unsigned char*>(Find(ScopeName));
            if(!root || !messages::Readable(root,0x44) || *reinterpret_cast<DWORD*>(root+0x1c)!=6) return false;
            auto* context=*reinterpret_cast<unsigned char**>(root+0x0c);
            if(i==0) {root_=root;context_=context;}
            if(root!=root_ || context!=context_ || !Writable(context_,0x2c) ||
               *reinterpret_cast<unsigned char**>(context_+4)!=root_ ||
               *Slot()!=reinterpret_cast<Handler>(image_+DefaultHandlerRva)) return false;
            auto* item=static_cast<unsigned char*>(items_[i]);
            if(!item || !messages::Readable(item,0x44) || *reinterpret_cast<DWORD*>(item+0x1c)!=5 ||
               *reinterpret_cast<unsigned char**>(item+0x40)!=context_) return false;
        }
        if(!OwnsRecords()) return false;
        callback_=callback;
        *Slot()=callback_;
        return Active();
    }
    bool Remove() {
        if(!callback_) return true;
        if(!OwnsRecords() || *Slot()!=callback_) return false;
        *Slot()=reinterpret_cast<Handler>(image_+DefaultHandlerRva);
        callback_=nullptr;
        return true;
    }
};
} }
