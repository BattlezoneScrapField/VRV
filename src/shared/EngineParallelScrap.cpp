#include "EngineParallelScrap.h"
#include "EngineMessages.h"
#include <cmath>
#include <cstdint>

namespace vrv { namespace parallelscrap {
namespace {
constexpr unsigned kSITE=0x1b2f55,kSKIP=0x1b2fd6;
constexpr unsigned char kENTRY[]={0x8b,0x0e,0x39,0x4c,0x24,0x24};
// The six displaced bytes end just before JE (not its relative operand).
static_assert(sizeof(kENTRY)==6,"complete native instructions");
unsigned char* image=nullptr;
bool liveExe=false;
void* resume=nullptr;void* skip=nullptr;

bool BelowGreen(const Segment* segments,int count,int scrap)
{
    if(!segments || count<0 || count>32 || scrap<0)return true;
    std::int64_t capacity=0;
    for(int i=0;i<count;++i) {
        // Native bar RVA1b2a34..1b2a67: rate < .95 is green (state 1),
        // .95..1.05 yellow, >=1.05 red. Include native storage/zero rates.
        if(!std::isfinite(segments[i].rate) || segments[i].capacity<0)return true;
        if(segments[i].rate<0.95f)capacity+=segments[i].capacity;
    }
    return scrap<capacity;
}

bool __cdecl Allow(int team)
{
    using vrv::messages::Readable;
    if(!image || team<0 || team>=16)return true;
    const int world=*reinterpret_cast<const int*>(image+kWORLD);
    if(world<0 || world>=3)return true;
    const auto* state=reinterpret_cast<const int* const*>(image+kTEAMS)[team];
    if(liveExe ? (reinterpret_cast<std::uintptr_t>(state)<0x10000u) : !Readable(state,8))return true;
    const int index=world*16+team;
    const int count=reinterpret_cast<const int*>(image+kCOUNTS)[index];
    const auto* entries=reinterpret_cast<const Segment*>(image+kSEGMENTS+index*0x300);
    if(count<0 || count>32 || (!liveExe && !Readable(entries,static_cast<size_t>(count)*sizeof(Segment))))return true;
    return BelowGreen(entries,count,state[0]);
}

// The gate runs once per parallel generator, so a tick with many generators
// cannot overshoot the last green slot. Retain all native timers, RNG, world
// selection and all registers/FP state across the C++ callback.
__declspec(naked) void Gate()
{
    __asm {
        pushad
        mov ebx,esp
        sub esp,0x210
        and esp,-16
        fxsave [esp]
        push dword ptr [ebx+0x34] // original ESP+14: current team
        call Allow
        add esp,4
        test al,al
        fxrstor [esp]
        mov esp,ebx
        popad
        jz blocked
        mov ecx,[esi]
        cmp [esp+0x24],ecx
        jmp dword ptr [resume]
    blocked:
        jmp dword ptr [skip]
    }
}
}

const char* InstallLimit(HMODULE module)
{
    if(image)return "active";
    auto* candidate=vrv::messages::VerifiedImage(module);
    if(!candidate)return "unavailable (engine identity)";
    if(!vrv::messages::Readable(candidate+kSITE,16) ||
       std::memcmp(candidate+kSITE,kENTRY,sizeof(kENTRY)) ||
       candidate[kSITE+6]!=0x74 || candidate[kSITE+7]!=0x79)
        return "unavailable (parallel production signature)";
    // Also verify the visual green threshold and its native comparison.
    const unsigned char colour[]={0xf3,0x0f,0x10,0x80};
    if(std::memcmp(candidate+0x1b2a34,colour,sizeof(colour)))return "unavailable (scrap colour signature)";
    HMODULE pinned=nullptr;
    if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
        reinterpret_cast<LPCWSTR>(&Gate),&pinned))return "unavailable (module lifetime)";
    DWORD old=0;
    if(!VirtualProtect(candidate+kSITE,sizeof(kENTRY),PAGE_EXECUTE_READWRITE,&old))return "unavailable (patch protection)";
    image=candidate;resume=candidate+kSITE+sizeof(kENTRY);skip=candidate+kSKIP;
    liveExe=(module==GetModuleHandleW(nullptr) &&
        vrv::messages::Readable(candidate+kWORLD,4) &&
        vrv::messages::Readable(candidate+kTEAMS,16*sizeof(void*)) &&
        vrv::messages::Readable(candidate+kCOUNTS,48*sizeof(int)) &&
        vrv::messages::Readable(candidate+kSEGMENTS,48*0x300));
    unsigned char patch[sizeof(kENTRY)]={0xe9,0,0,0,0,0x90};
    const auto delta=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&Gate)-reinterpret_cast<std::uintptr_t>(candidate+kSITE+5));
    std::memcpy(patch+1,&delta,4);std::memcpy(candidate+kSITE,patch,sizeof(patch));
    const bool flushed=FlushInstructionCache(GetCurrentProcess(),candidate+kSITE,sizeof(patch))!=FALSE;
    DWORD ignored=0;const bool restored=VirtualProtect(candidate+kSITE,sizeof(patch),old,&ignored)!=FALSE;
    return flushed && restored?"active":"active (patch protection/cache warning)";
}
}}
