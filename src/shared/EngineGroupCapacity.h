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
class NativeCapacityHook {
    using NativeChoice = int (__fastcall *)(int, const void*);
    inline static NativeCapacityHook* instance_ = nullptr;
    unsigned char* image_ = nullptr;
    unsigned char* entry_ = nullptr;
    unsigned char* bridge_ = nullptr;
    unsigned char patch_[6] = {};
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
public:
    bool Active() const { return entry_ != nullptr; }
    bool Install(HMODULE module) {
        using vrv::messages::Readable;
        static_assert(sizeof(void*) == 4,"Native group capacity requires x86");
        if(entry_) return Readable(entry_,sizeof(patch_)) && !std::memcmp(entry_,patch_,sizeof(patch_));
        if(!module || (instance_ && instance_ != this)) return false;
        auto* image = reinterpret_cast<unsigned char*>(module);
        if(!Readable(image,sizeof(IMAGE_DOS_HEADER))) return false;
        const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(image);
        if(dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew < 64 || dos->e_lfanew > 0x1000) return false;
        const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(image + dos->e_lfanew);
        if(!Readable(nt,sizeof(*nt)) || nt->Signature != IMAGE_NT_SIGNATURE ||
           nt->FileHeader.Machine != IMAGE_FILE_MACHINE_I386 ||
           nt->FileHeader.TimeDateStamp != vrv::messages::EngineTimestamp ||
           nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR32_MAGIC ||
           nt->OptionalHeader.SizeOfImage != vrv::messages::EngineImageSize) return false;
        auto* entry = image + 0xe6ce;
        if(!Readable(entry,sizeof(original_)) || std::memcmp(entry,original_,sizeof(original_)) ||
           !Readable(image + 0x4a9b20,MAX_TEAMS*10*sizeof(int)) ||
           !Readable(image + 0x4a9620,MAX_TEAMS*10*sizeof(int)) ||
           !Readable(image + 0x4a93a0,MAX_TEAMS*10*sizeof(void*)) ||
           !Readable(image + 0x4a3f1c,sizeof(int))) return false;
        MEMORY_BASIC_INFORMATION region = {};
        if(!VirtualQuery(entry,&region,sizeof(region)) ||
           !(region.Protect & (PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return false;
        HMODULE owner = nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&Choose),&owner)) return false;
        auto* bridge = static_cast<unsigned char*>(VirtualAlloc(nullptr,16,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
        if(!bridge) return false;
        std::memcpy(bridge,original_,sizeof(original_));
        vrv::messages::Jump(bridge+sizeof(original_),entry+sizeof(original_));
        DWORD old = 0;
        if(!VirtualProtect(bridge,16,PAGE_EXECUTE_READ,&old) ||
           !FlushInstructionCache(GetCurrentProcess(),bridge,16)) {
            VirtualFree(bridge,0,MEM_RELEASE); return false;
        }
        unsigned char patch[6] = {0xe9,0,0,0,0,0x90};
        const auto distance = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&Choose) -
            reinterpret_cast<std::uintptr_t>(entry+5));
        std::memcpy(patch+1,&distance,4);
        if(!VirtualProtect(entry,sizeof(patch),PAGE_EXECUTE_READWRITE,&old)) {
            VirtualFree(bridge,0,MEM_RELEASE); return false;
        }
        image_ = image; entry_ = entry; bridge_ = bridge; instance_ = this;
        std::memcpy(patch_,patch,sizeof(patch)); std::memcpy(entry_,patch_,sizeof(patch));
        const bool flushed = FlushInstructionCache(GetCurrentProcess(),entry_,sizeof(patch)) != FALSE;
        DWORD ignored = 0;
        const bool restored = VirtualProtect(entry_,sizeof(patch),old,&ignored) != FALSE;
        if(!flushed || !restored) { Remove(); return false; }
        return true;
    }
    bool Remove() {
        if(!entry_) return true;
        if(!vrv::messages::Readable(entry_,sizeof(patch_)) || std::memcmp(entry_,patch_,sizeof(patch_))) return false;
        DWORD old = 0;
        if(!VirtualProtect(entry_,sizeof(patch_),PAGE_EXECUTE_READWRITE,&old)) return false;
        std::memcpy(entry_,original_,sizeof(original_));
        const bool flushed = FlushInstructionCache(GetCurrentProcess(),entry_,sizeof(original_)) != FALSE;
        DWORD ignored = 0;
        const bool restored = VirtualProtect(entry_,sizeof(original_),old,&ignored) != FALSE;
        VirtualFree(bridge_,0,MEM_RELEASE);
        image_ = entry_ = bridge_ = nullptr; instance_ = nullptr;
        return flushed && restored;
    }
};
inline NativeCapacityHook nativeCapacity;

} }
