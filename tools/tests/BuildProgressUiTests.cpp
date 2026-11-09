#define NOMINMAX
#include "EngineBuildProgressUi.h"
#include "KillfeedImageNative.h"
#include <algorithm>
#include <cstdlib>
#include <limits>
#include <string>
#include <vector>

namespace {
int checks=0,draws=0,seenRect[4]={};
unsigned seenBackground=0,seenGradient=0;
void* controls[10][2]={};
void** stockTable=nullptr;
std::vector<std::string> order;
void Check(bool ok,const char* why) {++checks;if(!ok){std::fprintf(stderr,"FAIL build progress UI: %s\n",why);std::exit(1);}}
void* __cdecl FindControl(const char* path,void*) {
    for(int key=0;key<10;++key) for(int text=0;text<2;++text) {
        char expected[80];snprintf(expected,sizeof(expected),"|CommandPanel.Command%d.Item%s",key,text?".Text":"");
        if(!std::strcmp(path,expected)) return controls[key][text];
    }
    return nullptr;
}
__declspec(naked) void LookupTail() {
    __asm {
        push [ebp+12]
        push [ebp+8]
        call FindControl
        add esp,8
        mov esp,ebp
        pop ebp
        ret 8
    }
}
void __cdecl RecordFill(const int* rect,unsigned background,unsigned gradient) {
    ++draws;std::copy(rect,rect+4,seenRect);
    seenBackground=background;seenGradient=gradient;order.push_back("fill");
}
// Native solid-fill emitter receives Rect in ECX and cleans five stack
// words in its caller. The actual DrawBackground body runs above it.
__declspec(naked) void CaptureFill() {
    __asm {
        push [esp+8]
        push [esp+8]
        push ecx
        call RecordFill
        add esp,12
        ret
    }
}
void __fastcall Background(void*,void*,void*,void*,void*) {order.push_back("native background");}
void __fastcall Text(void*,void*,void*,void*) {order.push_back("native text");}
using Draw=void(__thiscall*)(void*,void*);
void __fastcall NoChildren(void*,void*,void*) {}
void __fastcall ItemChildren(void* self,void*,void* paint) {
    for(int key=0;key<10;++key) if(self==controls[key][0]) {
        order.push_back("BG1");order.push_back("BG2");
        auto** textTable=*reinterpret_cast<void***>(controls[key][1]);
        reinterpret_cast<Draw>(textTable[1])(controls[key][1],paint);
        order.push_back("cost");return;
    }
}
void Jump(unsigned char* at,void* to) {
    at[0]=0xb8;const auto word=static_cast<unsigned>(reinterpret_cast<uintptr_t>(to));
    std::memcpy(at+1,&word,4);at[5]=0xff;at[6]=0xe0;
}
// Captured public185 STATIC::Render and IControl::Paint from the same
// b3f07e6c... image as KillfeedImageNative.h. Native Paint executes Render
// before DrawChildren; STATIC::Render retains its own background/text calls.
const unsigned char NativeRender[]={
    0x55,0x8b,0xec,0x56,0x8b,0xf1,0xf7,0x86,0x1c,0x01,0x00,0x00,0x00,0x04,0x00,0x00,
    0x74,0x0c,0xf7,0x05,0x4c,0x19,0x86,0x01,0x00,0x08,0x00,0x00,0x75,0x4d,0x8b,0x16,
    0x8d,0x86,0x94,0x01,0x00,0x00,0x53,0x8b,0x5d,0x08,0x57,0x50,0xff,0xb6,0x90,0x01,
    0x00,0x00,0x53,0xff,0x52,0x10,0x33,0xff,0x39,0xbb,0xe4,0x00,0x00,0x00,0x74,0x29,
    0x8b,0x8e,0xb8,0x02,0x00,0x00,0x85,0xc9,0x74,0x16,0xff,0xb6,0x58,0x02,0x00,0x00,
    0xbf,0x90,0xef,0x6d,0x0b,0x68,0x80,0x00,0x00,0x00,0x57,0xe8,0x08,0x6a,0x00,0x00,
    0x8b,0x06,0x8b,0xce,0x57,0x53,0xff,0x50,0x0c,0x5f,0x5b,0x5e,0x5d,0xc2,0x04,0x00
};
const unsigned char NativePaint[]={
    0x55,0x8b,0xec,0x56,0x8b,0xf1,0xf6,0x86,0x18,0x01,0x00,0x00,0x30,0x74,0x12,0x8b,
    0x06,0xff,0x75,0x08,0xff,0x50,0x04,0x8b,0x06,0x8b,0xce,0xff,0x75,0x08,0xff,0x50,
    0x08,0x5e,0x5d,0xc2,0x04,0x00
};
struct Fixture {
    unsigned char* image;
    void* table[17]={};
    std::array<std::uint32_t,0xec/4> paint{};
    Fixture() {
        using namespace vrv::messages;
        image=static_cast<unsigned char*>(VirtualAlloc(nullptr,EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
        Check(image!=nullptr,"reserve isolated relocated public185 image");
        for(unsigned page:{0U,0x59000U,0x72000U,0x31d000U,0x31e000U,0x320000U,0x325000U,0x326000U,0x45c000U})
            Check(VirtualAlloc(image+page,4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit native fixture regions");
        auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
        auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
        nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=EngineTimestamp;
        nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=EngineImageSize;
        for(const auto& site:vrv::engine185::ApiSites) {
            const auto page=site.rva&~4095U;
            Check(VirtualAlloc(image+page,4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit caption guard signature page");
            std::memcpy(image+site.rva,site.bytes,site.size);
        }
        for(const auto& site:vrv::buildprogress::UiSites) std::memcpy(image+site.rva,site.bytes,site.size);
        std::memcpy(image+0x31de03,KillfeedImageDraw,sizeof(KillfeedImageDraw));
        for(unsigned offset:KillfeedImageRelocs) *reinterpret_cast<unsigned*>(image+0x31de03+offset)+=
            static_cast<unsigned>(reinterpret_cast<uintptr_t>(image))-0xde0000U;
        std::memcpy(image+0x32099c,NativeRender,sizeof(NativeRender));
        for(unsigned offset:{0x14U,0x51U}) *reinterpret_cast<unsigned*>(image+0x32099c+offset)+=
            static_cast<unsigned>(reinterpret_cast<uintptr_t>(image))-0xde0000U;
        std::memcpy(image+0x31e604,NativePaint,sizeof(NativePaint));
        Jump(image+0x326e78+9,reinterpret_cast<void*>(&LookupTail));
        Jump(image+0x325e60,reinterpret_cast<void*>(&CaptureFill));
        image[0x72e4c]=0xc3;
        table[2]=image+0x32099c;table[3]=reinterpret_cast<void*>(&ItemChildren);
        table[4]=reinterpret_cast<void*>(&Text);table[5]=reinterpret_cast<void*>(&Background);
        table[9]=image+0x59fae;stockTable=table+1;
        for(int key=0;key<10;++key) for(int text=0;text<2;++text) controls[key][text]=MakeControl(text!=0);
        paint[0xe4/4]=1;Rect(10,20,173,36);
        FlushInstructionCache(GetCurrentProcess(),image,EngineImageSize);
    }
    void* MakeControl(bool text) {
        auto* control=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
        Check(control!=nullptr,"allocate native control");
        *reinterpret_cast<void***>(control)=stockTable;
        *reinterpret_cast<unsigned*>(control+0x118)=0x30;
        if(text) {
            // Each text gets a separate table so its children remain empty.
            auto** own=reinterpret_cast<void**>(control+0x400);
            std::memcpy(own,table,sizeof(table));own[3]=reinterpret_cast<void*>(&NoChildren);
            *reinterpret_cast<void***>(control)=own+1;
        }
        return control;
    }
    ~Fixture() {for(auto& row:controls) for(void*& control:row) if(control) VirtualFree(control,0,MEM_RELEASE);VirtualFree(image,0,MEM_RELEASE);}
    void Rect(int left,int top,int right,int bottom) {
        paint[0xc4/4]=static_cast<unsigned>(left);paint[0xc8/4]=static_cast<unsigned>(top);
        paint[0xcc/4]=static_cast<unsigned>(right);paint[0xd0/4]=static_cast<unsigned>(bottom);
    }
    void Paint(int key) {
        draws=0;order.clear();
        reinterpret_cast<Draw>(image+0x31e604)(controls[key][0],paint.data());
    }
};
}
int main(int argc,char** argv) {
    Fixture fixture;vrv::buildprogress::Ui ui;
    const auto module=reinterpret_cast<HMODULE>(fixture.image);
    const bool stock=argc>1 && !std::strcmp(argv[1],"--stock-control");
    Check(stock || ui.Refresh(module),"attach to already-existing first-mission controls");
    Check(vrv::caption::nativeSix.SetHidden(false,module),"caption guard attaches after the progress renderer");
    Check(ui.Refresh(module),"progress refresh accepts its inner table beneath the caption guard");
    ui.Set(6,0.5f);fixture.Paint(6);
    Check(draws==1,"sixth production item retains its fill while the caption guard is present");
    ui.Remove();fixture.Paint(6);
    Check(draws==0,"progress removal restores the inner native render while leaving caption guard usable");
    Check(ui.Refresh(module),"progress renderer can attach beneath an existing caption guard");
    ui.Set(6,0.5f);fixture.Paint(6);Check(draws==1,"caption-first installation also retains progress");
    Check(vrv::caption::nativeSix.SetHidden(true,module),"tactical caption can be suppressed while progress is attached");
    fixture.Paint(6);Check(draws==0,"tactical caption suppression still prevents its native text renderer");
    vrv::caption::nativeSix.Remove();fixture.Paint(6);
    Check(draws==1,"caption removal restores the attached progress renderer");
    Check(vrv::caption::nativeSeven.SetHidden(true,module) && vrv::caption::nativeEight.SetHidden(true,module),
        "both morph captions receive independent render guards beneath tactical rows");
    for(int key:{7,8}) {
        ui.Set(key,0.5f);fixture.Paint(key);
        Check(draws==0 && std::count(order.begin(),order.end(),"native text")==1,
            "a reactivated native morph caption cannot render beneath Defend or Secure Pools");
    }
    ui.Remove();
    Check(ui.Refresh(module),"production fills can reattach underneath both morph-caption guards");
    vrv::caption::nativeSeven.SetHidden(false,module);vrv::caption::nativeEight.SetHidden(false,module);
    for(int key:{7,8}) {ui.Set(key,0.5f);fixture.Paint(key);Check(draws==1,"production rows restore native text and fill after tactical ownership ends");}
    vrv::caption::nativeSeven.Remove();vrv::caption::nativeEight.Remove();
    for(int key=0;key<10;++key) {
        ui.Set(key,0.5f);fixture.Paint(key);
        Check(draws==1,"each numeric command row can display its own active recipe");
        Check(seenRect[0]==10 && seenRect[1]==20 && seenRect[2]==92 && seenRect[3]==36,"half progress uses the full Item width, not its shorter label");
        Check(seenBackground==0x704a7a20 && seenGradient==seenBackground,"both native fill endpoints use the same readable translucent colour");
        const auto fill=std::find(order.begin(),order.end(),"fill"),bg=std::find(order.begin(),order.end(),"BG2");
        Check(fill!=order.end() && bg<fill && fill+2<order.end() && fill[2]=="native text" && order.back()=="cost","fill follows row backgrounds and precedes native label and cost");
        ui.Set(key,0);fixture.Paint(key);Check(draws==0,"inactive/completed rows retain normal native rendering");
    }
    for(float fraction:{0.01f,0.25f,0.5f,0.75f,1.0f,2.0f}) for(int step=0;step<=8;++step) {
        const int width=static_cast<int>(163*(1+step*0.5));fixture.Rect(510,37,510+width,37+16+step*8);
        ui.Set(7,fraction);fixture.Paint(7);
        const int expected=static_cast<int>(width*static_cast<double>((std::min)(fraction,1.0f))+0.5);
        Check(draws==1 && seenRect[0]==510 && seenRect[2]==510+expected,"fill grows left-to-right in the native scaled/mirrored row rectangle");
    }
    for(float fraction:{-1.0f,0.0f,(std::numeric_limits<float>::quiet_NaN)(),(std::numeric_limits<float>::infinity)()}) {
        ui.Set(7,fraction);fixture.Paint(7);Check(draws==0,"invalid/empty progress cannot paint a stale full row");
    }
    ui.Set(7,0.5f);fixture.Rect(40,20,40,40);fixture.Paint(7);Check(draws==0,"zero-width native row draws no fill");
    fixture.Rect(40,20,80,10);fixture.Paint(7);Check(draws==0,"inverted native rectangle draws no fill");
    fixture.Rect(10,20,173,36);ui.Set(-1,1);ui.Set(10,1);
    for(unsigned site:{0x326e78U,0x32099cU,0x31de03U,0x31e613U,0x31d98bU}) {
        fixture.image[site]^=1;Check(!ui.Refresh(module),"refuse changed native rendering instructions");fixture.image[site]^=1;
        Check(ui.Refresh(module),"reattach idempotently after a signature is restored");
        fixture.Paint(7);Check(draws==0,"a refused refresh clears pending presentation state");
    }
    void* oldItem=controls[7][0];void* oldText=controls[7][1];
    controls[7][0]=fixture.MakeControl(false);controls[7][1]=fixture.MakeControl(true);
    VirtualFree(oldItem,0,MEM_RELEASE);VirtualFree(oldText,0,MEM_RELEASE);
    Check(ui.Refresh(module),"recreated controls replace freed prior-mission pointers without dereferencing them");
    ui.Set(7,0.75f);fixture.Paint(7);Check(draws==1 && seenRect[2]==132,"new mission receives the active row fill");
    auto** itemTable=*reinterpret_cast<void***>(controls[7][0]);
    Check(itemTable[3]==stockTable[3] && itemTable[4]==stockTable[4] && itemTable[8]==stockTable[8],"render wrapper preserves all non-render native virtual methods");
    ui.Remove();fixture.Paint(7);Check(draws==0,"remove restores original rendering");
    Check(*reinterpret_cast<void***>(controls[7][0])==stockTable,"remove restores the exact original Item vtable");
    Check(ui.Refresh(module),"repeat installation remains usable");
    auto* textOriginal=*reinterpret_cast<void***>(controls[7][1]);
    ui.Remove();
    textOriginal=*reinterpret_cast<void***>(controls[7][1]);
    void* savedMarker=textOriginal[8];textOriginal[8]=nullptr;
    Check(!ui.Refresh(module),"reject a foreign STATIC vtable without replacing it");
    Check(*reinterpret_cast<void***>(controls[7][1])==textOriginal,"a refused foreign control retains its complete vtable");
    textOriginal[8]=savedMarker;
    Check(ui.Refresh(module),"a restored compatible control can be attached");
    oldItem=controls[7][0];oldText=controls[7][1];controls[7][0]=nullptr;controls[7][1]=nullptr;
    VirtualFree(oldItem,0,MEM_RELEASE);VirtualFree(oldText,0,MEM_RELEASE);
    ui.Remove();Check(true,"remove tolerates an already-destroyed native menu");
    std::printf("PASS: %d native command-row progress rendering checks\n",checks);
}
