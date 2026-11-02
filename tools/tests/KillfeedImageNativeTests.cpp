#define NOMINMAX
#include <Windows.h>
#include "KillfeedUi.h"
#include "KillfeedImageNative.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

static int checks=0,draws=0;
static unsigned seenBackground=0,seenGradient=0;
static void* seenTexture=nullptr;
static void Check(bool ok,const char* why){++checks;if(!ok){std::fprintf(stderr,"FAIL native Killfeed image: %s\n",why);std::exit(1);}}
// The native emitter is the boundary under observation. No renderer, game
// process or graphics device is invoked. Its caller cleans five stack words.
static __declspec(naked) void CaptureFill(){
    __asm {
        inc draws
        mov seenTexture,edx
        mov eax,[esp+4]
        mov seenBackground,eax
        mov eax,[esp+8]
        mov seenGradient,eax
        ret
    }
}
static unsigned Packed(vrv::gameprefs::Rgba c){return (static_cast<unsigned>(c.a)<<24)|(c.r<<16)|(c.g<<8)|c.b;}
struct NativeDraw {
    unsigned char* image;
    NativeDraw(){
        image=static_cast<unsigned char*>(VirtualAlloc(nullptr,0xa997000,MEM_RESERVE,PAGE_NOACCESS));
        Check(image!=nullptr,"reserve isolated native image fixture");
        for(unsigned page:{0x31d000U,0x31e000U,0x325000U,0x72000U,0x45c000U})
            Check(VirtualAlloc(image+page,4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit fixture body and boundary pages");
        std::memcpy(image+0x31de03,KillfeedImageDraw,sizeof(KillfeedImageDraw));
        for(unsigned offset:KillfeedImageRelocs){auto* word=reinterpret_cast<unsigned*>(image+0x31de03+offset);*word+=static_cast<unsigned>(reinterpret_cast<uintptr_t>(image))-0xde0000U;}
        // Unmodified native relative calls land on isolated boundary stubs.
        auto* fill=image+0x325e60;fill[0]=0xb8;
        const auto sink=reinterpret_cast<uintptr_t>(&CaptureFill);std::memcpy(fill+1,&sink,4);fill[5]=0xff;fill[6]=0xe0;
        image[0x72e4c]=0xc3; // /GS checker boundary; body and cookie XOR run normally.
        FlushInstructionCache(GetCurrentProcess(),image+0x31de03,sizeof(KillfeedImageDraw));
    }
    ~NativeDraw(){VirtualFree(image,0,MEM_RELEASE);}
    void Run(const std::vector<vrv::gameprefs::Colour>& colours,unsigned style=0,void* texture=reinterpret_cast<void*>(0x1234)){
        // Native DefineColorGroup allocates/zeroes 0xc0, then writes B,G,R,A
        // at kind*0x40 + state*4. Reuse the production CFG parser for input.
        unsigned data[0x100/4]={},control[0x2b8/4]={};
        for(const auto& c:colours)if(c.state>=0&&c.state<16)data[c.kind*16+c.state]=Packed(c.c);
        data[0xc4/4]=10;data[0xc8/4]=20;data[0xcc/4]=42;data[0xd0/4]=52;
        control[0x11c/4]=style;draws=0;seenTexture=nullptr;seenBackground=seenGradient=0;
        using Draw=void(__fastcall*)(void*,void*,void*,void*,void*);
        reinterpret_cast<Draw>(image+0x31de03)(control,nullptr,data,texture,nullptr);
    }
};
int main(){
    using namespace vrv::killfeed;using namespace vrv::gameprefs;
    NativeDraw draw;
    std::vector<Colour> white={{1,0,{255,255,255,255}},{2,0,{255,255,255,255}}};
    draw.Run(white);Check(draws==1&&seenTexture==reinterpret_cast<void*>(0x1234),"known-good stock two-ended image reaches native emitter");
    auto missing=white;missing.pop_back();draw.Run(missing);Check(draws==0,"native negative control rejects missing Gradient");
    missing=white;missing.erase(missing.begin());draw.Run(missing);Check(draws==0,"native negative control rejects missing Background");
    draw.Run(white,1);Check(draws==0,"native TRANSPARENT suppresses the image");
    Settings settings;settings.Set(Background,1);settings.Set(Opacity,63);
    Icons icons;icons.Add("craft.ivscout","icon_ivscout");icons.Add("category.gun","hp_gun");
    Groups groups;ParseGroups(HudConfig(settings,Place(settings,{0,0,1920,1080},1),icons),groups);
    for(int phase=0;phase<4;++phase){
        const unsigned alpha=static_cast<unsigned>((phase+1)*255/4);
        draw.Run(groups.at("KfC8P"+std::to_string(phase)));
        Check(draws==1,"generated craft/weapon/reticle palette reaches native image emitter in every fade phase");
        Check(seenBackground==(alpha<<24|0xffffff)&&seenGradient==seenBackground,"both native image endpoints preserve white tint and exact fade alpha");
        draw.Run(groups.at("KfB"+std::to_string(phase)),0,nullptr);
        Check(draws==1&&seenTexture==nullptr,"enabled row background reaches the native fill emitter");
        Check(seenBackground==((alpha*63/100)<<24|0x1a1810)&&seenGradient==seenBackground,"row background applies configured opacity equally to both endpoints");
        draw.Run(groups.at("KfC2P"+std::to_string(phase)),1);
        Check(draws==0,"unknown text and containers remain transparent");
    }
    settings.Set(Opacity,0);groups.clear();ParseGroups(HudConfig(settings,Place(settings,{0,0,1920,1080},1),icons),groups);
    draw.Run(groups.at("KfB3"),0,nullptr);Check(draws==0,"zero-opacity background remains invisible");
    std::printf("PASS: %d native Killfeed palette/image emission checks\n",checks);
}
