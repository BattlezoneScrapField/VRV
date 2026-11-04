// T-640: the public185 ICControl destructor's DeleteItem call, guarded so a
// control deletes only its own iface.dyndata item. A relocated fake image
// carries the exact signature bytes; Find/DeleteItem are replaced by stubs
// after Install, as the other native hook fixtures do.
#include "EngineDyndataGuard.h"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <initializer_list>
#include <iterator>
#include <string>

using namespace vrv::dyndata;
static int checks=0,deletes=0;
static std::string deletedName;
static unsigned char* found=nullptr;
static void Check(bool ok,const char* why) {++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
static unsigned char* __fastcall FindStub(const char*) {return found;}
static bool __cdecl DeleteStub(const char* name) {++deletes;deletedName=name;return true;}

// A VarItem as the engine lays it out: flags +0x18, name std::string +0x20
// (16-byte buffer, size +0x30, capacity +0x34), key +0x3c.
struct Item {
    alignas(4) unsigned char bytes[0x80]={};
    std::string heap;
    Item(const char* name,DWORD flags,DWORD key) {
        std::memcpy(bytes+0x18,&flags,4);std::memcpy(bytes+0x3c,&key,4);
        const std::uint32_t size=static_cast<std::uint32_t>(std::strlen(name));
        std::uint32_t capacity=15;
        if(size<16) std::memcpy(bytes+0x20,name,size+1);
        else {heap=name;const char* text=heap.c_str();std::memcpy(bytes+0x20,&text,sizeof(text));capacity=size;}
        std::memcpy(bytes+0x30,&size,4);std::memcpy(bytes+0x34,&capacity,4);
    }
};

int main(int argc,char** argv) {
    using namespace vrv::messages;
    const bool stock=argc>1 && !std::strcmp(argv[1],"--stock-control");
    auto* image=static_cast<unsigned char*>(VirtualAlloc(nullptr,EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(image!=nullptr,"reserve relocated reviewed image");
    for(DWORD page:{0u,0x31d000u,0x333000u}) Check(VirtualAlloc(image+page,4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit fixture pages");
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=EngineImageSize;
    // Captured from the decrypted public185 image (vrv/build/T-640/disasm185.py).
    const unsigned char site[]={0x53,0x8b,0xce,0xe8,0x3c,0,0,0,0x50,0xe8,0xfa,0x57,0x01,0,0x59};
    const unsigned char del[]={0x55,0x8b,0xec,0x8b,0x4d,0x08,0xe8,0x37,0,0,0,0x85,0xc0,0x74,0x0d,0x8b,0x48,0x40,0x50,0xe8,0xbe,0x54,0,0,0xb0,0x01,0x5d,0xc3};
    const unsigned char find[]={0x6a,0,0x51,0xe8,0xc3,0xa7,0xff,0xff,0x50,0xe8,0x86,0xfe,0xff,0xff,0x83,0xc4,0x0c,0xc3};
    const unsigned char nodelete[]={0xf7,0x46,0x18,0,0x80,0,0};
    const unsigned char nameRead[]={0x8d,0x46,0x20};
    const unsigned char nameData[]={0x83,0x78,0x14,0x10,0x72,0x02,0x8b,0x00};
    std::memcpy(image+CallSiteRva,site,sizeof(site));std::memcpy(image+DeleteRva,del,sizeof(del));
    std::memcpy(image+FindRva,find,sizeof(find));std::memcpy(image+NoDeleteTestRva,nodelete,sizeof(nodelete));
    std::memcpy(image+NameReadRva,nameRead,sizeof(nameRead));std::memcpy(image+NameDataRva,nameData,sizeof(nameData));
    Check(image+CallRva+5+0x157fa==image+DeleteRva,"captured call reaches DeleteItem");
    auto module=reinterpret_cast<HMODULE>(image);
    ++nt->FileHeader.TimeDateStamp;Check(!guard.Install(module),"reject other engine version");--nt->FileHeader.TimeDateStamp;
    for(DWORD at:{CallSiteRva,CallRva,CallRva+5,DeleteRva,DeleteRva+27,FindRva,FindRva+17,NoDeleteTestRva+4,NameReadRva+2,NameDataRva+3}) {
        image[at]^=1;Check(!guard.Install(module),"every call-site, DeleteItem, Find and VarItem layout signature is required");image[at]^=1;
    }
    wchar_t temp[MAX_PATH]={};GetTempPathW(MAX_PATH,temp);
    const std::wstring log=std::wstring(temp)+L"vrv-dyndata-guard-"+std::to_wstring(GetCurrentProcessId())+L".log";
    DeleteFileW(log.c_str());
    Check(guard.Install(module,log.c_str()) && guard.Owner(),"guard patches the destructor's DeleteItem call");
    Check(image[CallRva]==0xe8 && std::memcmp(image+CallRva,site+9,5)!=0,"call now leads to the guard");
    Guard other;
    Check(other.Install(module) && !other.Owner(),"a second VRV module finds the guard already installed");
    Check(guard.Install(module) && Guard::Counters()!=nullptr,"install is idempotent and keeps shared counters");
    Jump(image+FindRva,reinterpret_cast<const void*>(&FindStub));Jump(image+DeleteRva,reinterpret_cast<const void*>(&DeleteStub));
    if(stock) Check(guard.Remove(),"restore stock call for the negative control");
    std::int32_t relative=0;std::memcpy(&relative,image+CallRva+1,4);
    const auto call=reinterpret_cast<bool (__cdecl*)(const char*)>(image+CallRva+5+relative);

    Item own("iface.dyndata.2304A1A0",0,0x0A0D16D8),leaf("2304a1a0",0,0x0A0D16D8);
    Item protectedVar("network.session.svar157",NoDeleteFlag,0x0A0D16D8),unrelated("vrv.kf.status",0,0x0A0D16D8);
    // First the crash itself (T-528/T-640): the stock call fails here.
    found=protectedVar.bytes;call("iface.dyndata.2304A1A0");
    Check(deletes==0,"a NODELETE variable with the same key never reaches DeleteItem (no abort)");
    found=nullptr;Check(!call("iface.dyndata.2304A1A0") && deletes==0,"no item: nothing is deleted");
    found=own.bytes;Check(call("iface.dyndata.2304A1A0") && deletes==1,"the control's own item is deleted");
    found=leaf.bytes;Check(call("iface.dyndata.2304A1A0") && deletes==2,"an item named by its leaf is the control's own too");
    found=unrelated.bytes;call("iface.dyndata.37BB9428");
    Check(deletes==2,"an unrelated variable with the same key is not deleted");
    const Stats* stats=Guard::Counters();
    Check(stats && stats->deleted==2 && stats->kept==2 && stats->keptNoDelete==1,"counters record deletions and kept items");
    Check(!std::strcmp(stats->lastItem,"vrv.kf.status") && !std::strcmp(stats->lastControl,"37BB9428"),"last kept item and control are named");
    std::ifstream in(log,std::ios::binary);const std::string text((std::istreambuf_iterator<char>(in)),{});in.close();
    Check(text.find("kept NODELETE variable 'network.session.svar157' (key 0x0A0D16D8)")!=std::string::npos &&
        text.find("kept unrelated variable 'vrv.kf.status'")!=std::string::npos,"each kept item is written to the log");
    DeleteFileW(log.c_str());
    Item garbage("x",0,1);std::uint32_t big=4096;std::memcpy(garbage.bytes+0x30,&big,4);
    Check(Judge(garbage.bytes,"iface.dyndata.1")==Verdict::Own,"an unreadable name keeps stock behaviour");
    Item longOwn("iface.dyndata.ABCDEF01.value",0,7);
    Check(Judge(longOwn.bytes,"iface.dyndata.abcdef01.VALUE")==Verdict::Own && Judge(longOwn.bytes,"iface.dyndata.abcdef02")==Verdict::Foreign,
        "heap-stored names compare without case");

    std::memcpy(image+DeleteRva,del,sizeof(del));std::memcpy(image+FindRva,find,sizeof(find));
    Check(other.Remove() && image[CallRva]==0xe8 && std::memcmp(image+CallRva,site+9,5)!=0,"a non-owner never removes the patch");
    image[CallRva+2]^=1;Check(!guard.Remove(),"a foreign patch is never overwritten");image[CallRva+2]^=1;
    Check(guard.Remove() && !std::memcmp(image+CallRva,site+9,5),"remove restores the exact original call");
    Check(guard.Install(module) && guard.Remove(),"the guard installs again after removal");
    unsigned char foreign[5]={0xe8,0x10,0,0,0};std::memcpy(image+CallRva,foreign,5);
    Check(!guard.Install(module),"a call already redirected elsewhere is left alone");
    VirtualFree(image,0,MEM_RELEASE);std::printf("PASS: %d native dyndata guard checks.\n",checks);
    std::fflush(stdout);return EXIT_SUCCESS;
}
