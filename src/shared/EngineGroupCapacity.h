#pragma once
#include "EngineMessages.h"
#include "SkirmishLayout.h"
#include <ScriptUtils.h>

namespace vrv { namespace groups {

// GameObjectClass::classId (+0x20), as returned by native GetObjInfo/Get_GOClass.
// Preserve unknown/native-only kinds, including Bomber and constructors.
inline int NativeClassCategory(unsigned long id) {
    switch(id) {
    case 0x53434156:case 0x53435648:case 0x53455256:case 0x53525648:case 0x54554700:return 1;
    case 0x41504300:case 0x4152544c:case 0x41534c48:case 0x41534c54:case 0x484f5652:
    case 0x4d525048:case 0x54544b54:case 0x54544e4b:case 0x57414c4b:case 0x57494e47:return 2;
    default:return 0;
    }
}

inline int ChooseHumanGroup(int native, int team, bool human, bool teamplay, int maximum,
                            const int* active, const int* pending, const bool* compatible=nullptr) {
    if(!human || team <= 0 || team >= MAX_TEAMS || !active || !pending) return native;
    const int last = SkirmishLayout::LastSquadGroup(teamplay);
    if(maximum < 2 || maximum > 10 || last >= maximum) return native;
    int occupied[10] = {};
    for(int g = 1; g <= last; ++g) {
        const int index = team * 10 + g;
        if(active[index] < 0 || pending[index] < 0 || active[index] > 10 || pending[index] > 10)
            return native;
        occupied[g] = active[index] + pending[index];
        if(occupied[g] == 0) return native; // Preserve normal native empty-group choice.
    }
    // Bomber has a native-only class. Keep a usable native choice, then use
    // any visible free seat so a full set of occupied groups cannot hide it.
    if(!compatible) {
        if(native>=1 && native<=last && occupied[native]<10) return native;
        return SkirmishLayout::FirstGroupWithRoom(last,occupied);
    }
    if(native>=1 && native<=last && compatible[native] && occupied[native]<10) return native;
    for(int g=1;g<=last;++g) if(compatible[g] && occupied[g]<10) return g;
    // Preserve same-category grouping when possible, then admit a mixed
    // squad. Teammate slots and seats reserved by pending builds stay closed.
    return SkirmishLayout::FirstGroupWithRoom(last,occupied);
}

// Public BZCC 2.0.185 native group choice at RVA E6CE is used by the producer
// command panel and by the build itself. Stock chooses an empty group, then
// a partly filled group of the same type, then returns -1. That last result
// disables construction even when another visible group has spare seats.
//
// T-1108 (docs/NATIVE_PATCH_AUDIT.md): the 6 entry bytes are one
// nativepatch::PageTransaction. A refused flush or protection call stays owed
// and the next Remove or Install settles it with the protection the first
// unlock found (the T-1107 header took RWX for it after a refused restore and
// forgot the site). A removal without write access keeps the verified jump;
// the next Install takes it back without writing. A site another writer
// changed is a Conflict: it is never written again. D4: the bridge is built
// once per object and never freed (the DLL is pinned), so no thread can be
// left inside freed code.
class NativeCapacityHook {
    using NativeChoice = int (__fastcall *)(int, const void*);
    using Site = vrv::nativepatch::PageTransaction<1,8>;
    inline static NativeCapacityHook* instance_ = nullptr;
    unsigned char* image_ = nullptr;     // the engine image the bridge returns to
    unsigned char* bridge_ = nullptr;    // the bridge: built once, never freed
    Site site_{};
    static constexpr DWORD Rva = 0xe6ce, PageRva = Rva & ~DWORD(0xfff);
    static constexpr unsigned char original_[6] = {0x56,0x57,0x8b,0xfa,0x8b,0xf1};

    static unsigned long ClassId(const void* type) {
        if(!type || !vrv::messages::Readable(type,0x24)) return 0;
        unsigned long id=0;std::memcpy(&id,static_cast<const unsigned char*>(type)+0x20,4);
        return id;
    }

    static int __fastcall Choose(int team, const void* type) {
        NativeCapacityHook* self = instance_;
        if(!self || !self->bridge_) return -1;
        const int native = reinterpret_cast<NativeChoice>(self->bridge_)(team,type);
        if(team <= 0 || team >= MAX_TEAMS) return native;
        if(GetPlayerHandle(team)==0) return native;
        const int maximum = *reinterpret_cast<const int*>(self->image_ + 0x4a3f1c);
        const int* active = reinterpret_cast<const int*>(self->image_ + 0x4a9b20);
        const int* pending = reinterpret_cast<const int*>(self->image_ + 0x4a9620);
        const unsigned long classId=ClassId(type);
        const bool bomber=classId==0x424d4200;
        const int category=NativeClassCategory(classId);
        if(!category && !bomber) return native;
        if(bomber) return ChooseHumanGroup(native,team,true,IsTeamplayOn(),maximum,active,pending);
        const auto classes=reinterpret_cast<const void* const*>(self->image_+0x4a93a0);
        bool compatible[10]={};
        for(int g=1;g<=SkirmishLayout::LastSquadGroup(IsTeamplayOn());++g)
            compatible[g]=NativeClassCategory(ClassId(classes[team*10+g]))==category;
        return ChooseHumanGroup(native,team,true,IsTeamplayOn(),maximum,active,pending,compatible);
    }
    // Builds the bridge for this engine image once. Freeing it here is safe
    // only because no site jumps to it yet; after Install it is never freed
    // (D4: the DLL that owns it is pinned, and an engine thread may be inside).
    bool BuildBridge(unsigned char* image) {
        if(bridge_) return image_ == image;
        HMODULE owner = nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&Choose),&owner)) return false;
        auto* bridge = static_cast<unsigned char*>(VirtualAlloc(nullptr,16,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
        if(!bridge) return false;
        std::memcpy(bridge,original_,sizeof(original_));
        vrv::messages::Jump(bridge+sizeof(original_),image+Rva+sizeof(original_));
        DWORD old = 0;
        if(!VirtualProtect(bridge,16,PAGE_EXECUTE_READ,&old) ||
           !FlushInstructionCache(GetCurrentProcess(),bridge,16)) {
            VirtualFree(bridge,0,MEM_RELEASE); return false;
        }
        bridge_ = bridge; image_ = image;
        return true;
    }
public:
    // The entry holds this hook's jump.
    bool Active() const { return site_.Applied(); }
    // The permanent bridge: built once, never freed (evidence for D4).
    const void* BridgeCode() const { return bridge_; }
    bool Install(HMODULE module) {
        using vrv::messages::Readable;
        static_assert(sizeof(void*) == 4,"Native group capacity requires x86");
        if(!module || (instance_ && instance_ != this)) return false;
        auto* image = reinterpret_cast<unsigned char*>(module);
        vrv::nativepatch::LivePage io;
        if(site_.Applied()) {
            // A jump left in place (a removal without write access) still
            // chooses: nothing to write.
            site_.Recover(io);
            if(site_.Applied() && !site_.Owes()) return image == image_;
        }
        // Settles what an earlier failure still owes; a Conflict stays.
        if(!Remove()) return false;
        if(!Readable(image,sizeof(IMAGE_DOS_HEADER))) return false;
        const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(image);
        if(dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew < 64 || dos->e_lfanew > 0x1000) return false;
        const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(image + dos->e_lfanew);
        if(!Readable(nt,sizeof(*nt)) || nt->Signature != IMAGE_NT_SIGNATURE ||
           nt->FileHeader.Machine != IMAGE_FILE_MACHINE_I386 ||
           nt->FileHeader.TimeDateStamp != vrv::messages::EngineTimestamp ||
           nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR32_MAGIC ||
           nt->OptionalHeader.SizeOfImage != vrv::messages::EngineImageSize) return false;
        auto* entry = image + Rva;
        if(!Readable(entry,sizeof(original_)) || std::memcmp(entry,original_,sizeof(original_)) ||
           !Readable(image + 0x4a9b20,MAX_TEAMS*10*sizeof(int)) ||
           !Readable(image + 0x4a9620,MAX_TEAMS*10*sizeof(int)) ||
           !Readable(image + 0x4a93a0,MAX_TEAMS*10*sizeof(void*)) ||
           !Readable(image + 0x4a3f1c,sizeof(int))) return false;
        MEMORY_BASIC_INFORMATION region = {};
        if(!VirtualQuery(entry,&region,sizeof(region)) ||
           !(region.Protect & (PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return false;
        if(!BuildBridge(image)) return false;
        unsigned char patch[6] = {0xe9,0,0,0,0,0x90};
        const auto distance = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&Choose) -
            reinterpret_cast<std::uintptr_t>(entry+5));
        std::memcpy(patch+1,&distance,4);
        site_.Clear();
        if(!site_.AddKnown(image+PageRva,Rva-PageRva,original_,patch,sizeof(patch))) return false;
        instance_ = this;
        if(site_.Apply(io)) return true;
        // Nothing installed and nothing owed: another object may try.
        if(site_.Idle() && instance_ == this) instance_ = nullptr;
        return false;
    }
    // True once the entry holds its stock bytes and nothing is owed. A
    // failure keeps the site (and its debts) for the next Remove or Install.
    bool Remove() {
        if(site_.Idle()) {
            if(instance_ == this) instance_ = nullptr;
            return true;
        }
        vrv::nativepatch::LivePage io;
        if(!site_.Revert(io) || !site_.Idle()) return false;
        if(instance_ == this) instance_ = nullptr;
        return true;
    }
    vrv::nativepatch::State Current() const { return site_.Current(); }
    const Site& Transaction() const { return site_; }
};
inline NativeCapacityHook nativeCapacity;

} }
