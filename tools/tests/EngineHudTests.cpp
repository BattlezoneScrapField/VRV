#include "EngineHud.h"
#include <cstdio>
#include <cstdlib>
static int checks=0;
static void Check(bool ok,const char* why) {++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
int main() {
    using namespace vrv::messages;
    auto* image=static_cast<unsigned char*>(VirtualAlloc(nullptr,EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(image!=nullptr,"reserve relocated public185 image");
    const auto commit=[&](DWORD offset) {Check(VirtualAlloc(image+(offset&~0xfffu),4096,MEM_COMMIT,PAGE_READWRITE)!=nullptr,"commit bounded native HUD region");};
    commit(0);commit(0x2b305f);commit(0xa8fb288);
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=EngineImageSize;
    image[0x2b305f]=0x89;image[0x2b3060]=0x0d;
    *reinterpret_cast<unsigned char**>(image+0x2b3061)=image+0xa8fb288;
    const unsigned char convert[]={0x66,0x0f,0x6e,0xc1,0x0f,0x5b,0xc0};
    std::memcpy(image+0x2b306f,convert,sizeof(convert));
    auto module=reinterpret_cast<HMODULE>(image);
    for(int step=0;step<=8;++step) {
        *reinterpret_cast<int*>(image+0xa8fb288)=step;
        Check(vrv::hud::EffectiveHudScale(module)==1.0f+0.5f*step,"HUD projection uses the effective native renderer step");
    }
    *reinterpret_cast<int*>(image+0xa8fb288)=2;
    Check(vrv::hud::EffectiveHudScale(module)==2.0f,"a saved request of 5.0 cannot move bars when the engine limits its renderer to 2.0");
    *reinterpret_cast<int*>(image+0xa8fb288)=99;
    Check(vrv::hud::EffectiveHudScale(module)==0,"invalid effective scale uses the caller's fallback");
    ++nt->FileHeader.TimeDateStamp;Check(vrv::hud::EffectiveHudScale(module)==0,"unknown engine cannot supply a guessed HUD scale");--nt->FileHeader.TimeDateStamp;
    image[0x2b306f]^=1;Check(vrv::hud::EffectiveHudScale(module)==0,"changed scale-consumer instructions reject the address");
    VirtualFree(image,0,MEM_RELEASE);std::printf("PASS: %d effective native HUD scale checks.\n",checks);
}
