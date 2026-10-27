#include "EngineChecksumTrace.h"
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
static int checks=0,logs=0;
bool DoesFileExist(const char*) {return false;}
void VrvLog(const char*,...) {++logs;}
static void Check(bool pass,const char* why) {++checks;if(!pass){std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
static void Word(unsigned char*& p,unsigned n) {std::memcpy(p,&n,4);p+=4;}
static void FillStack(unsigned char*& p,unsigned offset,unsigned n) {
    *p++=0xc7;*p++=0x84;*p++=0x24;Word(p,offset);Word(p,n);
}
int main() {
    using namespace vrv::checksum;using namespace vrv::messages;
    auto* base=static_cast<unsigned char*>(VirtualAlloc(nullptr,EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(base!=nullptr,"reserve relocated public185 image");
    for(DWORD page:{0U,0x1d1000U,0x45d000U,0x4c8000U})
        Check(VirtualAlloc(base+page,4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit bounded native fixture pages");
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(base);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(base+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=EngineImageSize;
    const auto module=reinterpret_cast<HMODULE>(base);
    const unsigned char prolog[]={0x55,0x8b,0xec,0x83,0xe4,0xf0,0x81,0xec,0x38,2,0,0};
    std::memcpy(base+0x1d17ad,prolog,sizeof(prolog));
    std::memcpy(base+0x1d18c5,HeaderSite,sizeof(HeaderSite));std::memcpy(base+0x1d1aac,ObjectSite,sizeof(ObjectSite));
    const unsigned char headerReturn[]={0x81,0xc4,0x80,2,0,0,0xc3};std::memcpy(base+0x1d18ca,headerReturn,sizeof(headerReturn));
    const unsigned char objectReturn[]={0x83,0xec,0xc,0x81,0xc4,0x80,1,0,0,0x5f,0xc3};
    std::memcpy(base+0x1d1ab1,objectReturn,sizeof(objectReturn));
    unsigned clock[32]{};clock[0x64/4]=1234;unsigned object[192]{};object[0x2e0/4]=(7U<<20)|42;
    *reinterpret_cast<unsigned**>(base+0x4c8e18)=clock;*reinterpret_cast<int*>(base+0x45d730)=0;
    auto* p=base+0x1d1100;*p++=0x81;*p++=0xec;Word(p,0x280);
    for(unsigned i=0;i<HeaderWords;++i) FillStack(p,0x11c+4*i,100+i);
    *p++=0xb8;Word(p,0x1234abcd);Jump(p,base+0x1d18c5);
    p=base+0x1d1450;*p++=0x57;*p++=0x81;*p++=0xec;Word(p,0x180);
    for(unsigned i=0;i<ObjectWords;++i) FillStack(p,0x2c+4*i,700+i);
    *p++=0xbf;Word(p,static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(object)));
    *p++=0xb8;Word(p,0xcafeabcd);Jump(p,base+0x1d1aac);
    FlushInstructionCache(GetCurrentProcess(),base+0x1d1000,4096);
    using Native=unsigned (__cdecl*)();const auto headerNative=reinterpret_cast<Native>(base+0x1d1100);
    const auto objectNative=reinterpret_cast<Native>(base+0x1d1450);
    Initialize();Check(!buffer && !logs && Install(module),"disabled observer allocates, patches and logs nothing");
    Check(headerNative()==0x1234abcd && objectNative()==0xcafeabcd,"unmodified native boundaries retain their results");
    buffer=new Buffer;
    ++nt->FileHeader.TimeDateStamp;Check(!Install(module),"reject other engine versions");--nt->FileHeader.TimeDateStamp;
    base[0x1d1aac]^=1;Check(!Install(module) && !std::memcmp(base+0x1d18c5,HeaderSite,sizeof(HeaderSite)),"partial installation restores the first boundary on conflict");base[0x1d1aac]^=1;
    Check(Install(module) && Install(module),"install and repeat exact native input observers");
    const float sentinel=3.25f;float popped=0,xmm=0;unsigned result=0;
    __asm {
        movss xmm0,sentinel
        fld1
        call headerNative
        mov result,eax
        fstp popped
        movss xmm,xmm0
    }
    Check(result==0x1234abcd && popped==1 && xmm==sentinel,"native return, stack, x87 and XMM state survive the header boundary");
    Check(buffer->serial==1 && !buffer->frames[0].end && buffer->frames[0].turn==1234,"capture checksum clock and leave the active row incomplete");
    Check(buffer->frames[0].crc==result && buffer->frames[0].header[0]==100 && buffer->frames[0].header[72]==172,"capture exact unchanged native header CRC and all input words");
    Check(objectNative()==0xcafeabcd && buffer->frames[0].count==1,"object boundary retains native CRC and original stack cleanup");
    const auto& captured=buffer->frames[0].objects[0];
    Check(captured.sequence==42 && captured.crc==0xcafeabcd && captured.words[0]==700 && captured.words[59]==759,"capture shared object identity and exact native object input bytes");
    Check(!logs,"native observers perform no file logging");
    headerNative();Check(buffer->frames[0].end==buffer->frames[0].begin,"the next checksum marks the preceding complete frame");
    *reinterpret_cast<int*>(base+0x45d730)=1;const unsigned before=buffer->serial;headerNative();objectNative();
    Check(buffer->serial==before && !buffer->frames[1].count,"prediction worlds cannot enter authoritative checksum evidence");
    *reinterpret_cast<int*>(base+0x45d730)=0;
    for(unsigned i=0;i<MaxObjects+1;++i) objectNative();
    Check(buffer->frames[1].count==MaxObjects && buffer->frames[1].truncated==1,"object overflow is bounded and disclosed");
    for(unsigned i=0;i<History+3;++i) {++clock[0x64/4];headerNative();}
    Check(buffer->serial==History+5 && buffer->frames[(buffer->serial-1)%History].turn==int(clock[0x64/4]),"history rolls within fixed storage");
    Initialize(true);const unsigned frozen=buffer->serial;headerNative();objectNative();
    Check(buffer->frozen && buffer->serial==frozen,"later load freezes complete forensic history without affecting native checksums");
    Shutdown();Check(!std::memcmp(base+0x1d18c5,HeaderSite,sizeof(HeaderSite)) && !std::memcmp(base+0x1d1aac,ObjectSite,sizeof(ObjectSite)),"shutdown restores both exact native boundaries");
    delete buffer;buffer=nullptr;VirtualFree(base,0,MEM_RELEASE);
    std::printf("PASS: %d native checksum input observer checks.\n",checks);
    return 0;
}
