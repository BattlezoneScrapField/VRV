#pragma once
#include "EngineMessages.h"

namespace vrv { namespace fontlookup {
// Public185 FontSys lookup asserts on an unknown name. A verified PRIVATE
// copy returns nullptr on that one branch; original engine code is untouched.
constexpr DWORD FindRva=0x3194ba;
constexpr size_t FindBytes=123,MissingOffset=87;
constexpr unsigned OriginalDigest=0x09aa46d1;
inline constexpr unsigned char Relocations[]={2,15,33,51,90,100,114};
struct Call {unsigned char offset;DWORD target;};
inline constexpr Call Calls[]={{25,0x32dd81},{43,0x32dd81},{58,0x5996d},{104,0x32f78a},{118,0x32f7af}};
inline unsigned Word(const unsigned char* at){unsigned value=0;std::memcpy(&value,at,4);return value;}
inline void Word(unsigned char* at,unsigned value){std::memcpy(at,&value,4);}
inline unsigned Address(const void* at){return static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(at));}
inline unsigned Digest(const unsigned char* body,unsigned base) {
    unsigned hash=2166136261U;size_t relocation=0;
    for(size_t i=0;i<FindBytes;) {
        if(relocation<sizeof(Relocations)&&i==Relocations[relocation]) {
            unsigned value=Word(body+i)-base;
            for(unsigned byte=0;byte<4;++byte)hash=(hash^((value>>(8*byte))&255U))*16777619U;
            i+=4;++relocation;
        }else hash=(hash^body[i++])*16777619U;
    }
    return hash;
}
inline unsigned char* Verified(HMODULE module) {
    auto* image=messages::VerifiedImage(module);
    if(!image||!messages::Readable(image+FindRva,FindBytes)||Digest(image+FindRva,Address(image))!=OriginalDigest)return nullptr;
    MEMORY_BASIC_INFORMATION region={};
    if(!VirtualQuery(image+FindRva,&region,sizeof(region))||!(region.Protect&(PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY)))return nullptr;
    for(const auto& call:Calls){const auto* at=image+FindRva+call.offset;
        if(at[0]!=0xe8||Address(at+5)+Word(at+1)!=Address(image+call.target))return nullptr;}
    return image;
}
inline bool MissingReturn(unsigned char* copy,size_t bytes) {
    if(!copy||bytes<MissingOffset+5)return false;
    const unsigned char missing[]={0x5f,0x33,0xc0,0x5e,0xc3}; // pop edi; xor eax,eax; pop esi; ret
    std::memcpy(copy+MissingOffset,missing,sizeof(missing));return true;
}
inline bool BuildCopy(unsigned char* copy,size_t bytes,const unsigned char* body,unsigned base) {
    static_assert(sizeof(void*)==4,"Native font lookup requires x86");
    if(!copy||!body||bytes<FindBytes||Digest(body,base)!=OriginalDigest)return false;
    std::memcpy(copy,body,FindBytes);
    for(const auto& call:Calls){const auto* at=body+call.offset;
        if(at[0]!=0xe8||Address(at+5)+Word(at+1)!=base+call.target)return false;
        Word(copy+call.offset+1,base+call.target-Address(copy+call.offset+5));}
    // The two failure edges join with exactly EDI/ESI still saved.
    return MissingReturn(copy,bytes);
}
class Reader {
    HMODULE image_=nullptr;
    unsigned char* code_=nullptr;
    using Find=void* (__fastcall*)(const char*);
public:
    Reader()=default;
    Reader(const Reader&)=delete;Reader& operator=(const Reader&)=delete;
    ~Reader(){Release();}
    bool Ready()const{return code_!=nullptr;}
    void Release(){if(code_)VirtualFree(code_,0,MEM_RELEASE);code_=nullptr;image_=nullptr;}
    bool Prepare(HMODULE module=GetModuleHandleW(nullptr)) {
        if(code_&&image_==module)return true;
        Release();auto* image=Verified(module);if(!image)return false;
        if(!messages::Readable(image+0x478a26,1)||!messages::Readable(image+0xa861868,16))return false;
        auto* copy=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
        if(!copy)return false;
        if(!BuildCopy(copy,4096,image+FindRva,Address(image))){VirtualFree(copy,0,MEM_RELEASE);return false;}
        DWORD old=0;
        if(!VirtualProtect(copy,4096,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),copy,FindBytes)){
            VirtualFree(copy,0,MEM_RELEASE);return false;
        }
        code_=copy;image_=module;return true;
    }
    void* Get(const char* name,HMODULE module=GetModuleHandleW(nullptr)) {
        if(!name||!name[0])return nullptr;
        size_t length=0;while(length<64&&name[length])++length;
        if(length>=64||!Prepare(module))return nullptr;
        return reinterpret_cast<Find>(code_)(name);
    }
};
inline Reader registry;
} }
