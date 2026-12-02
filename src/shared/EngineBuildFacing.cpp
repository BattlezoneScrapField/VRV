#include "EngineBuildFacing.h"
#include "ConstructorScout.h"
#include "EngineMessages.h"
#include "MenuKeysSites.h"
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
constexpr unsigned kSNAP = 0x270a63, kORIENT = 0x26a6c6;
enum class BuildClass { TrackedPreview, HoverPreview, TrackedOrder, HoverOrder, Eax, Edi };
struct SnapSite { unsigned rva; BuildClass target; const char* arguments; };
const SnapSite kSNAP_SITES[] = {
    {0xbab16, BuildClass::TrackedPreview, "ff b1 10 17 00 00 8b d0 8b ce"},
    {0x13aeaa, BuildClass::HoverPreview, "ff b1 10 17 00 00 8b d0 8b ce"},
    {0xbe800, BuildClass::Eax, "ff b0 10 17 00 00 89 4c 24 6c 8b ce"},
    {0x149295, BuildClass::Eax, "ff b0 10 17 00 00 89 4c 24 6c 8b ce"},
    {0xbea41, BuildClass::TrackedOrder, "ff b2 10 17 00 00 8b 92 9c 01 00 00 8b cf"},
    {0x148af1, BuildClass::HoverOrder, "ff b2 10 17 00 00 8b 92 9c 01 00 00 8b cf"},
    {0x1788df, BuildClass::Edi, "ff b7 10 17 00 00 8b 97 9c 01 00 00 8d 8e 10 0a 00 00"},
    {0x17a8b4, BuildClass::Edi, "ff b7 10 17 00 00 8b 97 9c 01 00 00 8d 8e 40 09 00 00"},
};
unsigned char* scoutImage = nullptr;
void* snapToGrid = nullptr;
using OrientFn = void (__fastcall*)(float*);
OrientFn orient = nullptr;

struct SnapCall {
    const unsigned char* edi;
    const unsigned char* esi;
    unsigned ebp, esp, ebx, edx;
    float* pose;
    const unsigned char* eax;
    unsigned flags;
    const unsigned char* returnAddress;
};
static_assert(offsetof(SnapCall,returnAddress) == 0x24);

const unsigned char* ProductAt(const unsigned char* rig, unsigned offset)
{
    if(!vrv::messages::Readable(rig,offset+sizeof(void*))) return nullptr;
    return *reinterpret_cast<const unsigned char* const*>(rig+offset);
}

const unsigned char* BuildProduct(const SnapCall& call, BuildClass target)
{
    switch(target) {
    case BuildClass::TrackedPreview: return ProductAt(call.edi,0xa04);
    case BuildClass::HoverPreview: return ProductAt(call.edi,0x934);
    case BuildClass::TrackedOrder: return ProductAt(call.esi,0x93c);
    case BuildClass::HoverOrder: return ProductAt(call.esi,0xa0c);
    case BuildClass::Eax: return call.eax;
    case BuildClass::Edi: return call.edi;
    }
    return nullptr;
}

bool OrdinaryScout(const unsigned char* product)
{
    if(!vrv::messages::Readable(product,0x78)) return false;
    const char* name = reinterpret_cast<const char*>(product+0x68);
    if(!memchr(name,'\0',16) || !name[0]) return false;
    const char* kind = name+1;
    return vrv::constructorscout::IsAlias(name) || !_stricmp(kind,"vscout") || !_stricmp(kind,"vscout_vsr") ||
        !_stricmp(kind,"vscout.odf") || !_stricmp(kind,"vscout_vsr.odf");
}

bool __cdecl OrientScout(const SnapCall* call)
{
    if(!scoutImage) return false;
    for(const auto& site : kSNAP_SITES) {
        if(call->returnAddress != scoutImage+site.rva+5) continue;
        // Keep native rotation. The grid helper also changes X/Z, which
        // ordinary scouts do not need for a building footprint.
        const auto* product=BuildProduct(*call,site.target);
        if(!OrdinaryScout(product)) return false;
        const float height=call->pose[13];
        orient(call->pose);
        if(vrv::constructorscout::IsAlias(reinterpret_cast<const char*>(product+0x68))) {
            const float ground=call->pose[13];
            vrv::constructorscout::LevelPose(call->pose);
            const float lifted=std::isfinite(ground) ? ground + vrv::constructorscout::kBuildClearance : ground;
            if(std::isfinite(lifted))
                call->pose[13]=(std::isfinite(height) && height>lifted) ? height : lifted;
        }
        return true;
    }
    return false;
}

__declspec(naked) void SnapScout()
{
    __asm {
        pushfd
        pushad
        mov ebx,esp
        sub esp,0x210
        and esp,-16
        fxsave [esp]
        push ebx
        call OrientScout
        add esp,4
        test al,al
        jz stock
        fxrstor [esp]
        mov esp,ebx
        popad
        popfd
        ret
    stock:
        fxrstor [esp]
        mov esp,ebx
        popad
        popfd
        jmp dword ptr [snapToGrid]
    }
}
}

const char* InstallScoutPlacement(HMODULE module)
{
    if(scoutImage) return "active";
    auto* candidate = vrv::messages::VerifiedImage(module);
    if(!candidate) return "unavailable (engine identity)";
    using vrv::menukeys::BytesMatch;
    if(!BytesMatch(candidate+kSNAP,"55 8b ec 83 e4 f8 83 ec 44 53 56 57") ||
        !BytesMatch(candidate+kORIENT,"55 8b ec 83 ec 0c 56 8b f1 51 51"))
        return "unavailable (grid helper signature)";
    for(const auto& site : kSNAP_SITES) {
        const auto length = (strlen(site.arguments)+1)/3;
        if(!BytesMatch(candidate+site.rva-length,site.arguments) ||
            !vrv::menukeys::CallsTo(candidate,site.rva,kSNAP))
            return "unavailable (construction grid site)";
    }
    HMODULE pinned = nullptr;
    if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
        reinterpret_cast<LPCWSTR>(&SnapScout),&pinned)) return "unavailable (module lifetime)";
    snapToGrid = candidate+kSNAP;
    orient = reinterpret_cast<OrientFn>(candidate+kORIENT);
    for(const auto& site : kSNAP_SITES) {
        if(!Patch(candidate+site.rva,&SnapScout)) {
            // Any installed thunk still falls through to the stock helper.
            return "unavailable (construction grid patch)";
        }
    }
    scoutImage = candidate;
    return "active";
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
// T-1015: On public BZCC 2.0.185, CheckBuildCells (RVA 0x271ac0) already validates
// every cell of a building footprint (empty occupancy, passable buildable ground,
// allied base zone, buildSupport). Preview commands then also call CheckFlat
// (RVA 0x27191c), which rejects any green build-zone cell bordering two existing
// flattened buildings whose pads differ by more than 0.02 m (2 cm) even though
// actual build execution (0xb7895 / 0xbd065) never calls CheckFlat. Returning true
// here preserves all red-zone/cliff/water/occupied/enemy rejections from
// CheckBuildCells while allowing placement on every green build-zone tile.
const char* InstallGreenBuildZones(HMODULE module)
{
    static bool active = false;
    if(active) return "active";
    auto* candidate = vrv::messages::VerifiedImage(module);
    if(!candidate) return "unavailable (engine identity)";
    constexpr unsigned kCHECK_FLAT = 0x27191c;
    constexpr unsigned kCOOKIE_RVA = 0x45c034;
    constexpr unsigned kFLAT_CALLS[] = { 0xb9d5d, 0xbe4c9, 0x1398d9, 0x148842 };
    const unsigned char patchedBytes[] = { 0xb0, 0x01, 0xc3 }; // mov al, 1; ret
    if(!vrv::messages::Readable(candidate + kCHECK_FLAT, 16))
        return "unavailable (checkflat unreadable)";
    if(memcmp(candidate + kCHECK_FLAT, patchedBytes, sizeof(patchedBytes)) == 0) {
        active = true;
        return "active";
    }
    const unsigned char head[] = { 0x55, 0x8b, 0xec, 0x83, 0xec, 0x0c, 0xa1 };
    const unsigned char tail[] = { 0x33, 0xc5, 0x89, 0x45, 0xfc };
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(candidate);
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(candidate + dos->e_lfanew);
    const auto liveCookieVa = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(candidate + kCOOKIE_RVA));
    const auto preferredCookieVa = static_cast<std::uint32_t>(nt->OptionalHeader.ImageBase + kCOOKIE_RVA);
    std::uint32_t seenCookie = 0;
    memcpy(&seenCookie, candidate + kCHECK_FLAT + 7, sizeof(seenCookie));
    if(memcmp(candidate + kCHECK_FLAT, head, sizeof(head)) ||
       (seenCookie != liveCookieVa && seenCookie != preferredCookieVa) ||
       memcmp(candidate + kCHECK_FLAT + 11, tail, sizeof(tail)))
        return "unavailable (checkflat prologue signature)";
    const unsigned char afterCall[] = { 0x33, 0xc9, 0x83, 0xc4, 0x0c, 0x84, 0xc0 };
    for(const auto site : kFLAT_CALLS) {
        if(!vrv::messages::Readable(candidate + site, 12) || candidate[site] != 0xe8 ||
           candidate + site + 5 + *reinterpret_cast<const int*>(candidate + site + 1) != candidate + kCHECK_FLAT ||
           memcmp(candidate + site + 5, afterCall, sizeof(afterCall)))
            return "unavailable (checkflat caller signature)";
    }
    DWORD old = 0;
    if(!VirtualProtect(candidate + kCHECK_FLAT, sizeof(patchedBytes), PAGE_EXECUTE_READWRITE, &old))
        return "unavailable (checkflat patch protection)";
    memcpy(candidate + kCHECK_FLAT, patchedBytes, sizeof(patchedBytes));
    const bool flushed = FlushInstructionCache(GetCurrentProcess(), candidate + kCHECK_FLAT, sizeof(patchedBytes)) != FALSE;
    DWORD ignored = 0;
    if(!VirtualProtect(candidate + kCHECK_FLAT, sizeof(patchedBytes), old, &ignored) || !flushed)
        return "unavailable (checkflat patch finalize)";
    active = true;
    return "active";
}
}}
