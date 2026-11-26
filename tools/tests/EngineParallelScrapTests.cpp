#include "../../src/shared/EngineParallelScrap.cpp"
#include <cstdio>
#include <fstream>
#include <iterator>
#include <vector>
#include <limits>
using namespace vrv::parallelscrap;
static int checks=0,failures=0,allowed=0,blocked=0;
#define CHECK(x) do{++checks;if(!(x)){++failures;printf("FAIL %d: %s\n",__LINE__,#x);}}while(0)
__declspec(naked) static void Continued(){__asm inc allowed __asm ret}
__declspec(naked) static void Skipped(){__asm inc blocked __asm ret}
static bool Call(void* entry,unsigned char* segment,int team)
{
    unsigned before=0,after=0,b=0,d=0;float sample=5.5f,result=0;
    __asm {
        push ebx
        push esi
        push edi
        mov before,esp
        sub esp,0x28
        mov eax,team
        mov [esp+0x10],eax
        mov [esp+0x20],0
        mov esi,segment
        mov edi,0x71717171
        mov ebx,0x12345678
        movss xmm5,sample
        call entry
        add esp,0x28
        mov after,esp
        mov b,ebx
        mov d,edi
        movss result,xmm5
        pop edi
        pop esi
        pop ebx
    }
    return before==after && b==0x12345678 && d==0x71717171 && sample==result;
}
int main(int argc,char** argv)
{
    Segment entries[4]={{0.1f,20},{0.5f,40},{1.f,30},{2.f,100}};
    CHECK(BelowGreen(entries,4,59));CHECK(!BelowGreen(entries,4,60));CHECK(!BelowGreen(entries,4,150));
    entries[0].capacity=0;CHECK(!BelowGreen(entries,4,40));
    CHECK(BelowGreen(entries,33,150));CHECK(BelowGreen(entries,-1,150));
    entries[0].rate=std::numeric_limits<float>::quiet_NaN();CHECK(BelowGreen(entries,4,150));
    entries[0]={0.1f,20};entries[1].rate=0.949f;CHECK(!BelowGreen(entries,4,60));
    entries[1].rate=0.95f;CHECK(!BelowGreen(entries,4,20));
    auto* fake=static_cast<unsigned char*>(VirtualAlloc(nullptr,vrv::messages::EngineImageSize,MEM_RESERVE|MEM_COMMIT,PAGE_EXECUTE_READWRITE));
    CHECK(fake!=nullptr);if(!fake)return 1;
    if(argc==2) {
        std::ifstream file(argv[1],std::ios::binary);std::vector<char> bytes((std::istreambuf_iterator<char>(file)),{});
        CHECK(bytes.size()>4096);if(bytes.size()<4096)return 1;
        const auto* dos=reinterpret_cast<const IMAGE_DOS_HEADER*>(bytes.data());
        const auto* nt=reinterpret_cast<const IMAGE_NT_HEADERS32*>(bytes.data()+dos->e_lfanew);
        memcpy(fake,bytes.data(),nt->OptionalHeader.SizeOfHeaders);
        const auto* sections=IMAGE_FIRST_SECTION(nt);
        for(int i=0;i<nt->FileHeader.NumberOfSections;++i)
            memcpy(fake+sections[i].VirtualAddress,bytes.data()+sections[i].PointerToRawData,sections[i].SizeOfRawData);
    } else {
        auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(fake);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
        auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(fake+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
        nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=vrv::messages::EngineTimestamp;
        nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=vrv::messages::EngineImageSize;
        memcpy(fake+kSITE,kENTRY,sizeof(kENTRY));fake[kSITE+6]=0x74;fake[kSITE+7]=0x79;
        const unsigned char colour[]={0xf3,0x0f,0x10,0x80};memcpy(fake+0x1b2a34,colour,4);
    }
    CHECK(!memcmp(fake+kSITE,kENTRY,sizeof(kENTRY)));
    fake[kSITE]^=1;CHECK(strstr(InstallLimit(reinterpret_cast<HMODULE>(fake)),"unavailable")!=nullptr);
    CHECK(image==nullptr);fake[kSITE]^=1;
    CHECK(!strcmp(InstallLimit(reinterpret_cast<HMODULE>(fake)),"active"));CHECK(fake[kSITE]==0xe9);
    CHECK(!strcmp(InstallLimit(reinterpret_cast<HMODULE>(fake)),"active"));
    resume=&Continued;skip=&Skipped;
    int state[2]={59,190};reinterpret_cast<int**>(fake+kTEAMS)[1]=state;
    for(int world=0;world<3;++world) {
        *reinterpret_cast<int*>(fake+kWORLD)=world;const int index=world*16+1;
        reinterpret_cast<int*>(fake+kCOUNTS)[index]=4;
        auto* segments=reinterpret_cast<Segment*>(fake+kSEGMENTS+index*0x300);
        entries[1].rate=.5f;memcpy(segments,entries,sizeof(entries));
        state[0]=59;int a=allowed,b0=blocked;
        CHECK(Call(fake+kSITE,reinterpret_cast<unsigned char*>(segments)+12,1));CHECK(allowed==a+1&&blocked==b0);
        state[0]=60;CHECK(Call(fake+kSITE,reinterpret_cast<unsigned char*>(segments)+12,1));CHECK(allowed==a+1&&blocked==b0+1);
        state[0]=150;CHECK(!Allow(1)); // collected salvage stays above green
        for(int generator=0;generator<32;++generator)if(Allow(1))++state[0];
        CHECK(state[0]==150);
        state[0]=59;for(int generator=0;generator<32;++generator)if(Allow(1))++state[0];
        CHECK(state[0]==60); // many generators in one tick never overshoot
        state[0]=58;CHECK(Allow(1)); // spending resumes production
        segments[1].capacity=0;CHECK(!Allow(1)); // destroyed extractor shrinks green
        // ApplyLive toggles Segment::parallel on generator kinds (0,3,4,5,6) and skips storage silos (1,2).
        segments[0].kind=0;segments[0].parallel=0;
        segments[1].kind=1;segments[1].parallel=0;
        segments[2].kind=2;segments[2].parallel=0;
        segments[3].kind=5;segments[3].parallel=0;
        CHECK(ApplyLive(reinterpret_cast<HMODULE>(fake),true)>=2);
        CHECK(segments[0].parallel==1&&segments[1].parallel==0&&segments[2].parallel==0&&segments[3].parallel==1);
        CHECK(ApplyLive(reinterpret_cast<HMODULE>(fake),false)>=2);
        CHECK(segments[0].parallel==0&&segments[1].parallel==0&&segments[2].parallel==0&&segments[3].parallel==0);
    }
    image=nullptr;VirtualFree(fake,0,MEM_RELEASE);
    printf("%s: %d native parallel scrap checks.\n",failures?"FAIL":"PASS",checks);return failures?1:0;
}
