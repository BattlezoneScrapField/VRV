#include "EngineBuildFacing.h"
#include "EngineMessages.h"
#include <cmath>

namespace vrv { namespace buildfacing {
namespace {
constexpr unsigned kCALLS[]={0xba7a5,0x13ab39}; // tracked and hover rig preview only
constexpr unsigned kMATRIX=0x21e843,kPLAYER=0x48d8c8;
unsigned char* image=nullptr;void* matrix=nullptr;
thread_local float front[3];

bool Front(const float* place,const float* player,float* result)
{
    if(!place || !player || !result)return false;
    const float dx=player[0]-place[0],dz=player[2]-place[2];
    const float length=std::hypot(dx,dz);
    if(!std::isfinite(length) || length<1.f)return false;
    result[0]=dx/length;result[1]=0;result[2]=dz/length;return true;
}
const float* __cdecl Direction(const float* place,const float* original)
{
    using vrv::messages::Readable;
    if(!image || !Readable(place,12))return original;
    const auto* player=*reinterpret_cast<unsigned char**>(image+kPLAYER);
    if(!Readable(player,0x90) || !Front(place,reinterpret_cast<const float*>(player+0x80),front))return original;
    return front;
}
// ECX output matrix, EDX position, one caller-owned stack direction pointer.
// Only the preview's base direction changes. The engine then applies its
// normal 90-degree rotations and sends the resulting matrix in the order.
__declspec(naked) void BuildMatrix()
{
    __asm {
        pushad
        mov ebx,esp
        sub esp,0x210
        and esp,-16
        fxsave [esp]
        push dword ptr [ebx+0x24]
        push edx
        call Direction
        add esp,8
        mov [ebx+0x24],eax
        fxrstor [esp]
        mov esp,ebx
        popad
        jmp dword ptr [matrix]
    }
}
bool Patch(unsigned char* call,const void* target)
{
    DWORD old=0;if(!VirtualProtect(call,5,PAGE_EXECUTE_READWRITE,&old))return false;
    const auto delta=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(target)-reinterpret_cast<std::uintptr_t>(call+5));
    memcpy(call+1,&delta,4);
    const bool flushed=FlushInstructionCache(GetCurrentProcess(),call,5)!=FALSE;
    DWORD ignored=0;return VirtualProtect(call,5,old,&ignored)!=FALSE && flushed;
}
}
const char* Install(HMODULE module)
{
    if(image)return "active";
    auto* candidate=vrv::messages::VerifiedImage(module);if(!candidate)return "unavailable (engine identity)";
    for(const auto site:kCALLS) {
        if(!vrv::messages::Readable(candidate+site-7,17) || candidate[site]!=0xe8 ||
           candidate+site+5+*reinterpret_cast<const int*>(candidate+site+1)!=candidate+kMATRIX)
            return "unavailable (preview matrix signature)";
        const unsigned char before[]={0x52,0x8b,0xd1,0x8d,0x4c,0x24,0x64};
        if(memcmp(candidate+site-7,before,sizeof(before)))return "unavailable (preview argument signature)";
    }
    const unsigned char entry[]={0x53,0x8b,0xdc,0x51,0x51};
    if(!vrv::messages::Readable(candidate+kMATRIX,sizeof(entry)) || memcmp(candidate+kMATRIX,entry,sizeof(entry)))return "unavailable (matrix signature)";
    HMODULE pinned=nullptr;
    if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
        reinterpret_cast<LPCWSTR>(&BuildMatrix),&pinned))return "unavailable (module lifetime)";
    image=candidate;matrix=candidate+kMATRIX;
    for(const auto site:kCALLS)if(!Patch(candidate+site,&BuildMatrix)) {
        for(const auto restore:kCALLS)Patch(candidate+restore,candidate+kMATRIX);
        image=nullptr;return "unavailable (patch protection)";
    }
    return "active";
}
}}
