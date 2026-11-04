#include "EngineFontLookup.h"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
using namespace vrv::fontlookup;
static int checks=0;
static void Check(bool yes,const char* reason){++checks;if(!yes){std::fprintf(stderr,"FAIL font lookup: %s\n",reason);std::exit(1);}}
static void Executable(void* code,size_t bytes){DWORD old=0;Check(VirtualProtect(code,bytes,PAGE_EXECUTE_READ,&old)!=FALSE&&FlushInstructionCache(GetCurrentProcess(),code,bytes)!=FALSE,"publish executable fixture code");}
static void MissingAbi(){
    auto* code=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    Check(code!=nullptr,"allocate isolated ABI fixture");std::memset(code,0xcc,4096);
    // Synthetic entry saves the same callee registers as the measured native join.
    const unsigned char entry[]={0x56,0x57,0xe9};std::memcpy(code,entry,sizeof(entry));Word(code+3,static_cast<unsigned>(MissingOffset-7));
    Check(MissingReturn(code,4096)&&!MissingReturn(code,MissingOffset+4),"missing-return rewrite is bounded");Executable(code,4096);
    unsigned result=1,savedSi=0,savedDi=0;
    __asm {
        push esi
        push edi
        mov esi,12345678h
        mov edi,23456789h
        mov eax,code
        call eax
        mov result,eax
        mov savedSi,esi
        mov savedDi,edi
        pop edi
        pop esi
    }
    Check(result==0&&savedSi==0x12345678&&savedDi==0x23456789,"actual missing branch returns null and preserves both native callee registers");
    VirtualFree(code,0,MEM_RELEASE);
}
struct Image {
    unsigned char* bytes=nullptr;
    Image(){
        bytes=static_cast<unsigned char*>(VirtualAlloc(nullptr,vrv::messages::EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));Check(bytes!=nullptr,"reserve relocated native image");
        const DWORD pages[]={0,0x2000,FindRva,0x32dd81,0x5996d,0x478a26,0xa861868};
        for(DWORD rva:pages)
            Check(VirtualAlloc(bytes+(rva&~0xfffU),4096,MEM_COMMIT,PAGE_READWRITE)!=nullptr,"commit measured code/registry fixture page");
        auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(bytes);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
        auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(bytes+0x100);nt->Signature=IMAGE_NT_SIGNATURE;nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;
        nt->FileHeader.TimeDateStamp=vrv::messages::EngineTimestamp;nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=vrv::messages::EngineImageSize;
    }
    ~Image(){VirtualFree(bytes,0,MEM_RELEASE);}
    HMODULE Module(){return reinterpret_cast<HMODULE>(bytes);}
};
static void Native(const char* path){
    std::ifstream input(path,std::ios::binary);Check(static_cast<bool>(input),"open explicitly supplied native capture");
    const std::vector<unsigned char> file{std::istreambuf_iterator<char>(input),{}};
    Check(file.size()>sizeof(IMAGE_DOS_HEADER),"captured PE header exists");const auto* dos=reinterpret_cast<const IMAGE_DOS_HEADER*>(file.data());
    Check(dos->e_magic==IMAGE_DOS_SIGNATURE&&dos->e_lfanew>0&&static_cast<size_t>(dos->e_lfanew)+sizeof(IMAGE_NT_HEADERS32)<file.size(),"captured PE NT range is bounded");
    const auto* nt=reinterpret_cast<const IMAGE_NT_HEADERS32*>(file.data()+dos->e_lfanew);
    Check(nt->Signature==IMAGE_NT_SIGNATURE&&nt->OptionalHeader.Magic==IMAGE_NT_OPTIONAL_HDR32_MAGIC&&nt->FileHeader.NumberOfSections<128,"captured native PE32 layout matches");
    const auto* sections=IMAGE_FIRST_SECTION(nt);
    Check(reinterpret_cast<const unsigned char*>(sections+nt->FileHeader.NumberOfSections)<=file.data()+file.size(),"captured section table is complete");
    Image image;bool copied=false;
    for(unsigned i=0;i<nt->FileHeader.NumberOfSections;++i){const auto& s=sections[i];
        if(FindRva>=s.VirtualAddress&&FindRva-s.VirtualAddress+FindBytes<=s.SizeOfRawData){
            const size_t at=s.PointerToRawData+FindRva-s.VirtualAddress;Check(at+FindBytes<=file.size(),"native font lookup body is backed by captured bytes");
            std::memcpy(image.bytes+FindRva,file.data()+at,FindBytes);copied=true;break;}}
    Check(copied,"captured font lookup exists");
    for(unsigned offset:Relocations)Word(image.bytes+FindRva+offset,Word(image.bytes+FindRva+offset)-nt->OptionalHeader.ImageBase+Address(image.bytes));
    Check(Digest(image.bytes+FindRva,Address(image.bytes))==OriginalDigest,"complete actual native font lookup normalizes across ASLR");
    // Only external dependencies are controlled stubs. The complete measured
    // native lookup body and production private-copy factory execute unchanged.
    const unsigned char hash[]={0xb8,0x78,0x56,0x34,0x12,0xc3};std::memcpy(image.bytes+0x32dd81,hash,sizeof(hash));
    const unsigned char tree[]={0x8b,0x54,0x24,0x04,0x8b,0x01,0xc2,0x04,0x00};std::memcpy(image.bytes+0x5996d,tree,sizeof(tree));
    Executable(image.bytes+(0x32dd81&~0xfffU),4096);Executable(image.bytes+(0x5996d&~0xfffU),4096);Executable(image.bytes+(FindRva&~0xfffU),4096);
    const std::string original(reinterpret_cast<const char*>(image.bytes+FindRva),FindBytes);
    Reader reader;
    Check(reader.Get("MISSING",image.Module())==nullptr&&reader.Ready(),"actual native empty registry returns null without assertion");
    Word(image.bytes+0x2000,0x12345678);Word(image.bytes+0x2004,Address(image.bytes+0x2200));
    Word(image.bytes+0xa861868,Address(image.bytes+0x2000));
    Check(reader.Get("KNOWN",image.Module())==image.bytes+0x2318,"native registered font preserves the measured returned-object offset");
    image.bytes[0x478a26]=1;
    Check(reader.Get("ACTIVE_MISSING",image.Module())==nullptr,"active-scale registry missing branch is independently safe");
    Word(image.bytes+0xa861870,Address(image.bytes+0x2000));
    Check(reader.Get("ACTIVE_KNOWN",image.Module())==image.bytes+0x2318,"active-scale registry uses the original native lookup path");
    Word(image.bytes+0x2000,0x12345679);
    Check(reader.Get("WRONG_KEY",image.Module())==nullptr,"native predecessor key mismatch cannot count as a registered font");
    Check(std::memcmp(image.bytes+FindRva,original.data(),FindBytes)==0,"original game lookup bytes are never patched");
    reader.Release();Check(!reader.Ready()&&reader.Prepare(image.Module()),"private lookup is released and recreated without an engine hook");reader.Release();
    DWORD old=0;Check(VirtualProtect(image.bytes+FindRva,FindBytes,PAGE_EXECUTE_READWRITE,&old)!=FALSE,"prepare changed-image negative control");image.bytes[FindRva]^=1;
    Check(!reader.Prepare(image.Module())&&!reader.Ready(),"changed real native lookup body is refused before publication");
    std::puts("PASS: actual captured native lookup body executes under controlled hash/registry dependencies (no gameplay claim)");
}
int main(int argc,char** argv){
    MissingAbi();Reader reader;
    Check(reader.Get(nullptr)==nullptr&&reader.Get("")==nullptr&&reader.Get(std::string(64,'X').c_str())==nullptr,"invalid and oversized font names never enter native lookup");
    unsigned char unknown[FindBytes]={},copy[FindBytes]={};Check(!BuildCopy(copy,sizeof(copy),unknown,0)&&!BuildCopy(copy,FindBytes-1,unknown,0),"unknown native bytes and short allocations fail closed");
    Image image;Check(!reader.Prepare(image.Module()),"a PE version label without the measured font body is insufficient");
    if(argc==2)Native(argv[1]);else Check(argc==1,"at most one native image is supplied");
    std::printf("PASS: %d native font lookup/ABI/missing-name checks\n",checks);
}
