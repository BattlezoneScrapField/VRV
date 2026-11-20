#include "EngineBuildFacing.h"
#include "EngineMessages.h"
#include <cmath>

namespace vrv { namespace buildfacing {
namespace {
constexpr unsigned kCALLS[]={0xba7a5,0x13ab39}; // tracked and hover rig preview only
constexpr unsigned kROTATE_CALLS[]={0xba7f9,0x13ab8d};
constexpr unsigned kMATRIX=0x21e843,kPLAYER=0x48d8c8;
constexpr unsigned kROTATION=0x21e7a7;
unsigned char* image=nullptr;void* matrix=nullptr;void* rotation=nullptr;
thread_local float front[3];
thread_local bool facePlayer=false;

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
    facePlayer=false;
    if(!image || !Readable(place,12))return original;
    const auto* player=*reinterpret_cast<unsigned char**>(image+kPLAYER);
    if(!Readable(player,0x90) || !Front(place,reinterpret_cast<const float*>(player+0x80),front))return original;
    facePlayer=true;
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
void __cdecl ApplyPreviewYaw(float* result,const float* base,const unsigned char* rig)
{
    if(!facePlayer)return;
    facePlayer=false;
    using vrv::messages::Readable;
    const unsigned target=reinterpret_cast<const unsigned char*>(base)==rig+0xa30?0xa04:0x934;
    const auto* building=Readable(rig,target+4)?*reinterpret_cast<const unsigned char* const*>(rig+target):nullptr;
    const auto* name=Readable(building,0x6f)?reinterpret_cast<const char*>(building+0x68):nullptr;
    // The ISDF Factory's hp_vehicle is on its -Z face and points outward.
    // The Service Bay has an entrance on +Z.
    const float side=name && (!_strnicmp(name,"ibfact",6) || !_strnicmp(name,"fbforg",6))?-1.0f:1.0f;
    const float x=side*base[8],z=side*base[10];
    const float sinTurn=result[8],cosTurn=result[10];
    result[8]=x*cosTurn+z*sinTurn;
    result[10]=z*cosTurn-x*sinTurn;
    result[0]=result[10];
    result[2]=-result[8];
}

// The stock preview overwrites the earlier matrix with the team's absolute
// Rotate Buildings yaw. Compose it with the view-relative base before the
// result is copied into the pose used by the actual build order.
__declspec(naked) void PreviewRotation()
{
    __asm {
        call dword ptr [rotation]
        pushfd
        pushad
        mov ebx,esp
        sub esp,0x210
        and esp,-16
        fxsave [esp]
        push edi
        push esi
        push eax
        call ApplyPreviewYaw
        add esp,12
        fxrstor [esp]
        mov esp,ebx
        popad
        popfd
        ret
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
    for(const auto site:kROTATE_CALLS) {
        const unsigned char before[]={0x8d,0x4c,0x24,0x60};
        const unsigned char after[]={0x0f,0x28,0x44,0x24,0x60};
        if(!vrv::messages::Readable(candidate+site-4,14) || memcmp(candidate+site-4,before,sizeof(before)) ||
           candidate[site]!=0xe8 || candidate+site+5+*reinterpret_cast<const int*>(candidate+site+1)!=candidate+kROTATION ||
           memcmp(candidate+site+5,after,sizeof(after)))return "unavailable (preview rotation signature)";
    }
    const unsigned char entry[]={0x53,0x8b,0xdc,0x51,0x51};
    if(!vrv::messages::Readable(candidate+kMATRIX,sizeof(entry)) || memcmp(candidate+kMATRIX,entry,sizeof(entry)))return "unavailable (matrix signature)";
    HMODULE pinned=nullptr;
    if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
        reinterpret_cast<LPCWSTR>(&BuildMatrix),&pinned))return "unavailable (module lifetime)";
    image=candidate;matrix=candidate+kMATRIX;rotation=candidate+kROTATION;
    const bool patched=Patch(candidate+kCALLS[0],&BuildMatrix) && Patch(candidate+kCALLS[1],&BuildMatrix) &&
        Patch(candidate+kROTATE_CALLS[0],&PreviewRotation) && Patch(candidate+kROTATE_CALLS[1],&PreviewRotation);
    if(!patched) {
        for(const auto restore:kCALLS)Patch(candidate+restore,candidate+kMATRIX);
        for(const auto restore:kROTATE_CALLS)Patch(candidate+restore,candidate+kROTATION);
        image=nullptr;return "unavailable (patch protection)";
    }
    return "active";
}
}}
