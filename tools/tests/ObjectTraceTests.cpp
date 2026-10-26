#include "EngineObjectTrace.h"
#include <cstdio>
#include <cstdlib>
#include <initializer_list>

static int checks=0,logWrites=0;
int GetCurWorld() {return 1;}
bool DoesFileExist(const char*) {return false;}
bool IsAround(Handle h) {return h==71;}
void GetObjInfo(Handle,int what,char* out) {strcpy_s(out,64,what==Get_CFG?"ivscout":"CLASS_WINGMAN");}
void VrvLog(const char*,...) {++logWrites;}
static void Check(bool ok,const char* why) {++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
using Native=unsigned (__thiscall*)(void*,void*);
int main() {
    using namespace vrv::objects;
    using namespace vrv::messages;
    auto* base=static_cast<unsigned char*>(VirtualAlloc(nullptr,EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(base!=nullptr,"reserve relocated public185 image");
    for(DWORD page:{0U,0x219000U,0x1f0000U,0x45d000U,0x4c2000U})
        Check(VirtualAlloc(base+page,4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit bounded native fixture pages");
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(base);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(base+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=EngineImageSize;
    const auto module=reinterpret_cast<HMODULE>(base);
    const unsigned char resolver[]={0x85,0xc9,0x74,0x22};std::memcpy(base+0x1f0eb1,resolver,sizeof(resolver));
    const unsigned char resolveReturn[]={0xb8,0x40,0x30,0x20,0x10,0xc3};
    std::memcpy(base+0x1f0eb5,resolveReturn,sizeof(resolveReturn));
    std::memset(base+0x219987,0x90,0x110);
    // The real fixup frame and displaced instructions. Success and failure
    // both pass this site, and only the native store changes the destination.
    const unsigned char start[]={0x55,0x8b,0xec,0x51,0x51,0x53,0x56,0x57,0x8b,0xf9,0x33,0xf6,
        0x8b,0x47,0x0c,0x89,0x45,0xfc,0x8b,0x47,0x10,0x89,0x45,0xf8};
    std::memcpy(base+0x219987,start,sizeof(start));
    const unsigned char site[]={0x8b,0x45,0xfc,0x8b,0x4d,0xf8};std::memcpy(base+0x219a16,site,sizeof(site));
    const unsigned char finish[]={0x8b,0x04,0xf0,0x89,0x08,0xb8,0xef,0xbe,0xad,0xde,0x5f,0x5e,0x5b,0xc9,0xc2,4,0};
    std::memcpy(base+0x219a1c,finish,sizeof(finish));
    char kind[32]="GameObject",type[32]="RestoreWorld";
    *reinterpret_cast<const char**>(base+0x4c2e54)=type;
    *reinterpret_cast<int*>(base+0x45d730)=2;
    unsigned destination=0xaaaa;
    unsigned entry[]={static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(&destination)),0x3a3197a0};
    unsigned group[]={static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(kind)),1,0,
        static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(entry)),0};
    unsigned mapping[]={123,0,0};
    const auto native=reinterpret_cast<Native>(base+0x219987);
    Check(Install(module) && base[0x219a16]==site[0],"disabled probe does not patch the engine");
    enabled=true;
    ++nt->FileHeader.TimeDateStamp;Check(!Install(module),"reject other engine versions");--nt->FileHeader.TimeDateStamp;
    base[0x219a16]^=1;Check(!Install(module),"reject a conflicting instruction sequence");base[0x219a16]^=1;
    Check(Install(module) && Install(module),"install and repeat exact native observer");
    const float sentinel=3.25f;float popped=0,xmm=0;unsigned result=0;
    void* context=group;void* map=mapping;
    __asm {
        mov ecx,context
        push map
        movss xmm0,sentinel
        fld1
        call native
        mov result,eax
        fstp popped
        movss xmm,xmm0
    }
    Check(result==0xdeadbeef && popped==1 && xmm==sentinel,"native return, x87 and XMM state survive observer");
    Check(destination==0 && count==1 && lost==1 && !logWrites,"native null fixup is unchanged and callback performs no file logging");
    Check(pending[0].slot==entry[0] && pending[0].saved==entry[1] && pending[0].mapCount==123 && pending[0].world==2,
        "capture actual destination slot, historical key, mapping count and world");
    Check(!strcmp(pending[0].kind,"GameObject") && !strcmp(pending[0].saveType,"RestoreWorld"),"reference domain and save context are explicit");
    group[4]=0x12345678;native(group,mapping);
    Check(destination==group[4] && count==1 && lost==1,"successful reference resolution remains exact and emits no loss");
    enabled=false;group[4]=0;destination=7;native(group,mapping);
    Check(destination==0 && count==1,"disabled observer preserves native null resolution");enabled=true;
    Reference(nullptr);vrv::engine185::Registers bad{};bad.ebp=1;Reference(&bad);
    Check(count==1,"invalid callback frames are ignored");
    Lifecycle("add",71);Lifecycle("delete",71);Lifecycle("remove",71,"UnitOrders.cpp:4138");
    Check(added==1 && deleted==1 && removed==1 && count==4,"creation, deletion and requested removal use distinct counters");
    Check(pending[1].handle==71 && pending[1].object==0x10203040 && pending[1].world==1 &&
        !strcmp(pending[1].odf,"ivscout") && !strcmp(pending[1].kind,"CLASS_WINGMAN") &&
        !strcmp(pending[3].action,"UnitOrders.cpp:4138"),"lifecycle evidence retains raw object, handle, class and removal callsite");
    for(int i=0;i<300;++i) native(group,mapping);
    Check(count==pending.size() && dropped>0 && lost==301,"reference flood has fixed storage and accurate overflow counters");
    Flush(true);Check(count==0 && emitted==256 && logWrites==2,"flush batches details outside native loader");
    emitted=2048;const auto before=dropped;native(group,mapping);
    Check(!count && dropped==before+1,"session detail budget stays bounded");
    Check(fixups.Remove() && !std::memcmp(base+0x219a16,site,sizeof(site)),"remove restores exact original instructions");
    enabled=false;image=nullptr;
    VirtualFree(base,0,MEM_RELEASE);
    std::printf("PASS: %d native reference observer checks.\n",checks);
    return 0;
}
