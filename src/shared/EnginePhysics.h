#pragma once
#include "EngineMessages.h"
#include <cmath>
#include <utility>
#include <initializer_list>

namespace vrv { namespace physics {
// Public BZCC 2.0.185 x86. This is an instance field, not an ODF prototype.
// The native HoverCraft solver consumes it at RVA177099, and the native
// named save/load routines serialize it as setAltitude at RVA1779b7/177bcc.
// No engine instruction, class prototype, position or velocity is changed.
inline float* HoverAltitude(HMODULE module,int handle)
{
    using vrv::messages::Readable;
    auto* image=reinterpret_cast<unsigned char*>(module);
    if(!handle || !Readable(image,sizeof(IMAGE_DOS_HEADER))) return nullptr;
    const auto* dos=reinterpret_cast<const IMAGE_DOS_HEADER*>(image);
    if(dos->e_magic!=IMAGE_DOS_SIGNATURE || dos->e_lfanew<sizeof(IMAGE_DOS_HEADER) || dos->e_lfanew>0x1000) return nullptr;
    const auto* nt=reinterpret_cast<const IMAGE_NT_HEADERS32*>(image+dos->e_lfanew);
    if(!Readable(nt,sizeof(*nt)) || nt->Signature!=IMAGE_NT_SIGNATURE ||
       nt->FileHeader.Machine!=IMAGE_FILE_MACHINE_I386 || nt->FileHeader.TimeDateStamp!=vrv::messages::EngineTimestamp ||
       nt->OptionalHeader.Magic!=IMAGE_NT_OPTIONAL_HDR32_MAGIC || nt->OptionalHeader.SizeOfImage!=vrv::messages::EngineImageSize) return nullptr;
    const unsigned char resolve[]={0xe8,0x06,0xb9,0x14,0,0x85,0xc0,0x74,0x0c,0xf7,0x80,0xe8,2,0,0,0,4,0,0,0x74,2,0x33,0xc0,0xc3};
    const unsigned char solver[]={0xf3,0x0f,0x10,0x8e,0x50,8,0,0};
    const unsigned char save[]={0x8d,0x9f,0x50,8,0,0};
    const unsigned char load[]={0x8d,0x9f,0x50,8,0,0};
    for(const auto check:{std::pair<DWORD,size_t>{0xb37d,sizeof(resolve)},
        {0x15f435,sizeof(solver)},{0x160384,sizeof(save)},{0x160566,sizeof(load)}})
        if(!Readable(image+check.first,check.second)) return nullptr;
    if(std::memcmp(image+0xb37d,resolve,sizeof(resolve)) || std::memcmp(image+0x15f435,solver,sizeof(solver)) ||
       std::memcmp(image+0x160384,save,sizeof(save)) || std::memcmp(image+0x160566,load,sizeof(load))) return nullptr;
    using Resolve=unsigned char* (__fastcall*)(int);
    auto* object=reinterpret_cast<Resolve>(image+0xb37d)(handle);
    if(!object || !Readable(object,0x854)) return nullptr;
    auto* altitude=reinterpret_cast<float*>(object+0x850);
    MEMORY_BASIC_INFORMATION region={};
    if(!VirtualQuery(altitude,&region,sizeof(region)) || !(region.Protect&(PAGE_READWRITE|PAGE_WRITECOPY))) return nullptr;
    return std::isfinite(*altitude) && *altitude>=0 && *altitude<=1000?altitude:nullptr;
}
inline float* HoverAltitude(int handle) {return HoverAltitude(GetModuleHandleW(nullptr),handle);}
// The reviewed native HoverCraft Save/Load serializes these instance floats
// in order at RVA160384..1604d4 /160566..1606ec. Runtime state starts at898.
inline float* HoverParameters(HMODULE module,int handle) {
    auto* fields=HoverAltitude(module,handle);constexpr size_t bytes=18*sizeof(float);
    if(!fields||!vrv::messages::Readable(fields,bytes))return nullptr;
    MEMORY_BASIC_INFORMATION region={};
    if(!VirtualQuery(fields,&region,sizeof(region))||!(region.Protect&(PAGE_READWRITE|PAGE_WRITECOPY)))return nullptr;
    const auto offset=reinterpret_cast<std::uintptr_t>(fields)-reinterpret_cast<std::uintptr_t>(region.BaseAddress);
    if(offset>region.RegionSize||bytes>region.RegionSize-offset)return nullptr;
    for(int i=0;i<18;++i)if(!std::isfinite(fields[i])||std::fabs(fields[i])>10000)return nullptr;
    return fields;
}

// Public BZCC 2.0.185 x86. TrackedVehicle instances store six writable
// movement floats at object+0x854..0x868 (omegaSpin, omegaTurn, alphaSteer,
// velocForward, velocReverse, accelThrust), initialized from TrackedVehicleClass
// at RVA 0x1870eb and consumed by the tracked solver at RVA 0x184f6e..0x1851e3.
// Callers must classify the object's GOClass as TrackedVehicle first.
inline float* TrackedParameters(HMODULE module,int handle) {
    using vrv::messages::Readable;
    auto* image=reinterpret_cast<unsigned char*>(module);
    if(!handle || !Readable(image,sizeof(IMAGE_DOS_HEADER))) return nullptr;
    const auto* dos=reinterpret_cast<const IMAGE_DOS_HEADER*>(image);
    if(dos->e_magic!=IMAGE_DOS_SIGNATURE || dos->e_lfanew<sizeof(IMAGE_DOS_HEADER) || dos->e_lfanew>0x1000) return nullptr;
    const auto* nt=reinterpret_cast<const IMAGE_NT_HEADERS32*>(image+dos->e_lfanew);
    if(!Readable(nt,sizeof(*nt)) || nt->Signature!=IMAGE_NT_SIGNATURE ||
       nt->FileHeader.Machine!=IMAGE_FILE_MACHINE_I386 || nt->FileHeader.TimeDateStamp!=vrv::messages::EngineTimestamp ||
       nt->OptionalHeader.Magic!=IMAGE_NT_OPTIONAL_HDR32_MAGIC || nt->OptionalHeader.SizeOfImage!=vrv::messages::EngineImageSize) return nullptr;
    const unsigned char resolve[]={0xe8,0x06,0xb9,0x14,0,0x85,0xc0,0x74,0x0c,0xf7,0x80,0xe8,2,0,0,0,4,0,0,0x74,2,0x33,0xc0,0xc3};
    const unsigned char trackedCopy[]={0x55,0x8b,0xec,0x8b,0x91,0x78,0x04,0x00,0x00,0x8b,0x82,0x78,0x37,0x00,0x00,0x89,0x81,0x54,0x08,0x00,0x00};
    if(!Readable(image+0xb37d,sizeof(resolve)) || !Readable(image+0x1870eb,sizeof(trackedCopy)) ||
       std::memcmp(image+0xb37d,resolve,sizeof(resolve)) || std::memcmp(image+0x1870eb,trackedCopy,sizeof(trackedCopy))) return nullptr;
    using Resolve=unsigned char* (__fastcall*)(int);
    auto* object=reinterpret_cast<Resolve>(image+0xb37d)(handle);
    constexpr size_t bytes=6*sizeof(float);
    if(!object || !Readable(object+0x854,bytes)) return nullptr;
    auto* fields=reinterpret_cast<float*>(object+0x854);
    MEMORY_BASIC_INFORMATION region={};
    if(!VirtualQuery(fields,&region,sizeof(region))||!(region.Protect&(PAGE_READWRITE|PAGE_WRITECOPY)))return nullptr;
    const auto offset=reinterpret_cast<std::uintptr_t>(fields)-reinterpret_cast<std::uintptr_t>(region.BaseAddress);
    if(offset>region.RegionSize||bytes>region.RegionSize-offset)return nullptr;
    for(int i=0;i<6;++i)if(!std::isfinite(fields[i])||fields[i]<0.0f||fields[i]>10000.0f)return nullptr;
    return fields;
}

// Public BZCC 2.0.185 x86. Every craft instance keeps a five-entry slot record at
// [object+0x4b8]; entry 0x18+4*slot holds the per-slot attachment record the
// engine's forced weapon creation hands to RVA2e2690 as ECX. A slot whose craft
// ODF has no weaponHard%d leaves that entry null, and RVA2e269c then reads
// [0+0xf4] and faults. This reads the live instance the engine actually built
// (not VRV's later ODF projection) and writes nothing.
inline bool CraftSlotNodes(HMODULE module,int handle,void* (&nodes)[5])
{
    using vrv::messages::Readable;
    for(auto& node:nodes) node=nullptr;
    auto* image=reinterpret_cast<unsigned char*>(module);
    if(!handle || !Readable(image,sizeof(IMAGE_DOS_HEADER))) return false;
    const auto* dos=reinterpret_cast<const IMAGE_DOS_HEADER*>(image);
    if(dos->e_magic!=IMAGE_DOS_SIGNATURE || dos->e_lfanew<sizeof(IMAGE_DOS_HEADER) || dos->e_lfanew>0x1000) return false;
    const auto* nt=reinterpret_cast<const IMAGE_NT_HEADERS32*>(image+dos->e_lfanew);
    if(!Readable(nt,sizeof(*nt)) || nt->Signature!=IMAGE_NT_SIGNATURE ||
       nt->FileHeader.Machine!=IMAGE_FILE_MACHINE_I386 || nt->FileHeader.TimeDateStamp!=vrv::messages::EngineTimestamp ||
       nt->OptionalHeader.Magic!=IMAGE_NT_OPTIONAL_HDR32_MAGIC || nt->OptionalHeader.SizeOfImage!=vrv::messages::EngineImageSize) return false;
    const unsigned char resolve[]={0xe8,0x06,0xb9,0x14,0,0x85,0xc0,0x74,0x0c,0xf7,0x80,0xe8,2,0,0,0,4,0,0,0x74,2,0x33,0xc0,0xc3};
    if(!Readable(image+0xb37d,sizeof(resolve)) || std::memcmp(image+0xb37d,resolve,sizeof(resolve))) return false;
    using Resolve=unsigned char* (__fastcall*)(int);
    auto* object=reinterpret_cast<Resolve>(image+0xb37d)(handle);
    if(!object || !Readable(object,0x500)) return false;
    auto* list=*reinterpret_cast<unsigned char**>(object+0x4b8);
    if(!list || !Readable(list,0x84)) return false;
    for(int slot=0;slot<5;++slot) nodes[slot]=*reinterpret_cast<void**>(list+0x18+4*slot);
    return true;
}
inline bool CraftSlotNodes(int handle,void* (&nodes)[5]) {return CraftSlotNodes(GetModuleHandleW(nullptr),handle,nodes);}
// Presentation reads the actual native burning flag, not a fuel-drop guess:
// a short release refunds fuel while stopping the trail immediately.
inline bool CraftJetBurn(int handle,int slot)
{
    if(slot<0 || slot>=5) return false;
    void* nodes[5]={};
    const auto module=GetModuleHandleW(nullptr);
    if(!CraftSlotNodes(module,handle,nodes)) return false;
    auto* image=reinterpret_cast<unsigned char*>(module);
    using Resolve=unsigned char* (__fastcall*)(int);
    auto* object=reinterpret_cast<Resolve>(image+0xb37d)(handle);
    if(!object || !vrv::messages::Readable(object,0x500)) return false;
    auto* list=*reinterpret_cast<unsigned char**>(object+0x4b8);
    if(!list || !vrv::messages::Readable(list,0x84)) return false;
    auto* weapon=*reinterpret_cast<unsigned char**>(list+0x70+4*slot);
    return weapon && vrv::messages::Readable(weapon,0x4d0) &&
        *reinterpret_cast<void***>(weapon)==reinterpret_cast<void**>(image+0x3d82e4) && weapon[0x4c8]!=0;
}
} }
