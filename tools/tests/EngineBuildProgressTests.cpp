#include "EngineBuildProgress.h"
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <vector>

static int checks=0;
static unsigned char* selected=nullptr;
static void Check(bool ok,const char* why) {++checks;if(!ok){std::fprintf(stderr,"FAIL production progress: %s\n",why);std::exit(1);}}
static unsigned char* __fastcall Resolve(int handle) {return handle==17?selected:nullptr;}
static bool __fastcall NativeObject(void*) {return true;}
template<class T> static void Put(unsigned char* bytes,size_t offset,T value) {std::memcpy(bytes+offset,&value,sizeof(value));}
static bool Empty(const float (&rows)[10]) {return std::all_of(rows,rows+10,[](float f){return f==0;});}
int main() {
    using namespace vrv::buildprogress;using namespace vrv::messages;
    auto* image=static_cast<unsigned char*>(VirtualAlloc(nullptr,EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(image!=nullptr,"reserve isolated relocated engine image");
    std::vector<DWORD> pages;
    const auto page=[&](DWORD offset) {
        offset&=~0xfffu;if(std::find(pages.begin(),pages.end(),offset)!=pages.end()) return;
        Check(VirtualAlloc(image+offset,4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit only reviewed reader pages");pages.push_back(offset);
    };
    page(0);page(0x19bd98);page(0x39a250);page(0x827770);page(0x1f0eb1);
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=EngineImageSize;
    for(const auto& site:ReaderSites) {page(site.rva);std::memcpy(image+site.rva,site.bytes,site.size);}
    image[0x19bd98]=0xbe;Put(image,0x19bd99,image+0x827770);
    std::memcpy(image+0x39a250,"~1234567890",11);
    // Exact public185 GetObjectBySeqNo body; only the lower object-registry
    // lookup is isolated. The native object's type predicate still executes.
    const unsigned char lookup[]={0x56,0xe8,0x23,0xa2,9,0,0x8b,0xf0,0x85,0xf6,0x74,0x0f,
        0x8b,0x16,0x8b,0xce,0xff,0x52,0x60,0x84,0xc0,0x74,4,0x8b,0xc6,0x5e,0xc3,0x33,0xc0,0x5e,0xc3};
    std::memcpy(image+0x156c88,lookup,sizeof(lookup));
    image[0x1f0eb1]=0xb8;Put(image,0x1f0eb2,reinterpret_cast<void*>(&Resolve));image[0x1f0eb6]=0xff;image[0x1f0eb7]=0xe0;
    FlushInstructionCache(GetCurrentProcess(),image,EngineImageSize);
    const auto module=reinterpret_cast<HMODULE>(image);
    unsigned char object[0xb00]{},cls[0x700]{},recipe[0x700]{},other[0x700]{};
    void* vtable[25]{};vtable[24]=reinterpret_cast<void*>(&NativeObject);Put(object,0,vtable+0);Put(object,0x478,cls+0);
    selected=object;Put(recipe,0x670,20.0f);
    unsigned char owner[12]{},proxy[4]{};const unsigned char* blocks[4]{};const unsigned char* block[4]{};
    Put(proxy,0,owner+0);Put(owner,4,blocks+0);Put(owner,8,4u);
    for(auto& item:blocks)item=reinterpret_cast<unsigned char*>(block);
    float rows[10]{};
    Check(VerifiedReader(module)==image,"admit the relocated known-good public185 reader");
    ++nt->FileHeader.TimeDateStamp;rows[2]=1;Check(!ReadRows(module,17,rows)&&Empty(rows),"unknown engine clears all stale rows");--nt->FileHeader.TimeDateStamp;
    for(const auto& site:ReaderSites) {
        image[site.rva]^=1;rows[1]=1;Check(!ReadRows(module,17,rows)&&Empty(rows),"changed reviewed native instruction refuses before lookup");image[site.rva]^=1;
    }
    Put(image,0x19bd99,image+0x827774);Check(!ReadRows(module,17,rows),"different row table address refuses");Put(image,0x19bd99,image+0x827770);
    image[0x39a250]='0';Check(!ReadRows(module,17,rows),"different native key order refuses");image[0x39a250]='~';
    Check(!ReadRows(module,0,rows)&&Empty(rows),"no sole selected producer has no fill");
    Check(!ReadRows(module,99,rows)&&Empty(rows),"native missing handle has no fill");
    Put(cls,0x20,0x12345678u);Check(!ReadRows(module,17,rows)&&Empty(rows),"ordinary selected craft has no production fields");
    struct Kind {unsigned tag;size_t recipe,count,elapsed,active;};
    const Kind kinds[]={
        {0x46414354,0x86c,0x87c,0x880,0x888},{0x52435943,0x86c,0x87c,0x880,0x888},
        {0x41524d52,0x860,0x870,0x874,0x878},{0x434e5354,0x934,0,0x954,0x949},{0x434e5454,0xa04,0,0xa24,0xa19}
    };
    for(const auto& kind:kinds) {
        std::memset(object+0x480,0,sizeof(object)-0x480);Put(cls,0x20,kind.tag);
        if(kind.count) {Put(object,kind.recipe,proxy+0);Put(object,kind.recipe+12,27u);Put(object,kind.count,2);block[3]=recipe;}
        else Put(object,kind.recipe,recipe+0);
        Put(object,kind.active,static_cast<unsigned char>(1));Put(object,kind.elapsed,5.0f);
        std::memset(image+0x827770,0,11*0x84);
        for(int key=0;key<10;++key) {
            const size_t record=0x827770+(key?key:10)*0x84;
            Put(image,record+0x6c,recipe+0);
            const auto before=std::vector<unsigned char>(object,object+sizeof(object));
            Check(ReadRows(module,17,rows)&&rows[key]==0.25f,"all native producer tags fill the exact active recipe numeric row, including Service Pod and zero");
            for(int otherKey=0;otherKey<10;++otherKey)if(otherKey!=key)Check(rows[otherKey]==0,"unrelated recipe rows remain empty");
            Check(!std::memcmp(before.data(),object,sizeof(object)),"presentation reader never mutates native production state");
            Put(image,record+0x70,1u);Check(ReadRows(module,17,rows)&&Empty(rows),"command submenu row cannot inherit recipe fill");Put(image,record+0x70,0u);
            Put(image,record+0x6c,other+0);Check(ReadRows(module,17,rows)&&Empty(rows),"recipe pointer identity excludes localized-name collisions");
            Put(image,record+0x6c,static_cast<unsigned char*>(nullptr));
        }
        const size_t row=0x827770+7*0x84;Put(image,row+0x6c,recipe+0);
        Put(object,kind.elapsed,0.0f);Check(ReadRows(module,17,rows)&&Empty(rows),"new production starts at the left edge");
        Put(object,kind.elapsed,10.0f);Check(ReadRows(module,17,rows)&&rows[7]==0.5f,"half-complete production fills half the Service Pod row");
        Check(ReadRows(module,17,rows)&&rows[7]==0.5f,"paused simulation leaves actual progress unchanged");
        Put(object,kind.elapsed,25.0f);Check(ReadRows(module,17,rows)&&rows[7]==1,"completion boundary is clamped to the right edge");
        Put(object,kind.active,static_cast<unsigned char>(0));Check(!ReadRows(module,17,rows)&&Empty(rows),"queued but not started or cancelled producer clears fill");Put(object,kind.active,static_cast<unsigned char>(1));
        for(float invalid:{-1.0f,std::numeric_limits<float>::infinity(),std::numeric_limits<float>::quiet_NaN()}) {
            Put(object,kind.elapsed,invalid);Check(!ReadRows(module,17,rows)&&Empty(rows),"corrupt elapsed time cannot become a full row");
        }
        Put(object,kind.elapsed,10.0f);
        for(float invalid:{0.0f,-1.0f,std::numeric_limits<float>::infinity(),std::numeric_limits<float>::quiet_NaN()}) {
            Put(recipe,0x670,invalid);Check(!ReadRows(module,17,rows)&&Empty(rows),"invalid native duration has no guessed fill");
        }
        Put(recipe,0x670,20.0f);
        if(kind.count) {
            Put(object,kind.count,0);Check(!ReadRows(module,17,rows)&&Empty(rows),"empty production deque clears fill");Put(object,kind.count,2);
            Put(owner,8,3u);Check(!ReadRows(module,17,rows)&&Empty(rows),"invalid deque map size refuses");Put(owner,8,4u);
            block[3]=image+0x700000;Check(!ReadRows(module,17,rows)&&Empty(rows),"unreadable recipe pointer is safely ignored");block[3]=recipe;
        }
    }
    Put(object,0x2e8,0x400u);Check(!ReadRows(module,17,rows)&&Empty(rows),"deleted native object has no fill");
    Put(object,0x2e8,0u);
    Put(cls,0x20,0x434e5354u);Put(object,0x934,recipe+0);
    Put(object,0x949,static_cast<unsigned char>(1));Put(object,0x954,10.0f);
    Put(recipe,0x20,0x53525650u);Put(other,0x20,0x53525650u);
    std::memcpy(recipe+0x28,"apserv_vsr",11);std::memcpy(other+0x28,"apserv_vsr:1",13);
    std::memcpy(recipe+0x60,"apserv_vsr.odf",15);std::memcpy(other+0x60,"apserv_vsr.odf",15);
    std::memset(image+0x827770,0,11*0x84);Put(image,0x827770+7*0x84+0x6c,other+0);
    Check(ReadRows(module,17,rows)&&rows[7]==0.5f,"automatic build matches the menu's native :1 class copy by source ODF");
    Put(other,0x670,200.0f);
    Check(ReadRows(module,17,rows)&&rows[7]==0.5f,"progress uses the actual queued recipe duration even when the menu copy differs");
    std::memcpy(other+0x60,"different.odf",14);
    Check(ReadRows(module,17,rows)&&Empty(rows),"same label/type with a different source ODF never gets another item's fill");
    std::memcpy(other+0x60,"apserv_vsr.odf",15);Put(other,0x20,0x12345678u);
    Check(ReadRows(module,17,rows)&&Empty(rows),"source filename alone cannot match a different native class type");
    Put(other,0x20,0x53525650u);std::memset(other+0x60,'x',64);
    Check(ReadRows(module,17,rows)&&Empty(rows),"unterminated source filenames cannot match");
    std::memset(other+0x60,0,64);std::memset(recipe+0x60,0,64);
    Check(ReadRows(module,17,rows)&&Empty(rows),"empty source filenames cannot merge unrelated class pointers");
    std::memcpy(recipe+0x60,"apserv_vsr.odf",15);std::memcpy(other+0x60,"APSERV_VSR.ODF",15);
    for(const auto& kind:kinds) {
        std::memset(object+0x480,0,sizeof(object)-0x480);Put(cls,0x20,kind.tag);
        if(kind.count) {Put(object,kind.recipe,proxy+0);Put(object,kind.recipe+12,27u);Put(object,kind.count,1);block[3]=recipe;}
        else Put(object,kind.recipe,recipe+0);
        Put(object,kind.active,static_cast<unsigned char>(1));Put(object,kind.elapsed,10.0f);
        for(int key=0;key<10;++key) {
            std::memset(image+0x827770,0,11*0x84);Put(image,0x827770+(key?key:10)*0x84+0x6c,other+0);
            Check(ReadRows(module,17,rows)&&rows[key]==0.5f,"source ODF copies match all producer types and every numeric row, case-insensitively");
        }
    }
    VirtualFree(image,0,MEM_RELEASE);std::printf("PASS: %d native production progress checks\n",checks);
}
