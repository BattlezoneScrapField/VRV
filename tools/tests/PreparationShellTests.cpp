#include "PreparationShell.h"
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
static int checks;
static void Check(bool ok,const char* label) {++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",label);std::exit(1);}}
int main()
{
    using namespace vrv::messages;
    auto* image=static_cast<unsigned char*>(VirtualAlloc(nullptr,EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(image!=nullptr,"reserve relocated native image");
    for(DWORD offset:{0u,0x11c425u,0x48ca2cu})
        Check(VirtualAlloc(image+(offset&~0xfffu),4096,MEM_COMMIT,PAGE_READWRITE)!=nullptr,"commit shell route fixture");
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=EngineImageSize;
    const unsigned char entry[]={0x51,0x51,0x68},tail[]={0xe8,0x63,0xcf,0x0c,0};
    std::memcpy(image+0x11c425,entry,sizeof(entry));std::memcpy(image+0x11c479,tail,sizeof(tail));
    auto module=reinterpret_cast<HMODULE>(image);auto& page=*reinterpret_cast<int*>(image+0x48ca2c);
    page=1;
    Check(vrv::maps::ResetPreparationCampaignRoute(module)&&page==0,"preparation clears campaign before any simulation update");
    Check(vrv::maps::ResetPreparationCampaignRoute(module)&&page==0,"normal Update can repeat the reset safely");
    for(int other:{2,3,4,0}) {
        page=other;
        Check(vrv::maps::ResetPreparationCampaignRoute(module)&&page==other,"other native return routes remain intact");
    }
    page=1;++nt->FileHeader.TimeDateStamp;
    Check(!vrv::maps::ResetPreparationCampaignRoute(module)&&page==1,"unknown engine cannot change shell state");
    --nt->FileHeader.TimeDateStamp;image[0x11c479]^=1;
    Check(!vrv::maps::ResetPreparationCampaignRoute(module)&&page==1,"changed native boundary cannot change shell state");
    VirtualFree(image,0,MEM_RELEASE);
    std::printf("PASS: %d preparation shell route checks.\n",checks);
}
