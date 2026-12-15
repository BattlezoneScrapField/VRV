#include "EngineBuildQueue.h"
#include <cstdio>
#include <cstdlib>
#include <initializer_list>

using namespace vrv::production;
static int checks=0,started=0,cancelled=0,refunds=0,powerSeen=0;
static void* startSite=nullptr;
static void* refundSite=nullptr;
static void* cancelSite=nullptr;
static unsigned ownerSeen=0,expectedOwner=0;
static float xmmSeen=0;
static void Check(bool ok,const char* why) {++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
__declspec(naked) static void EndFrame() {
    __asm {
        movss xmmSeen,xmm1
        pop edi
        pop esi
        pop ebx
        mov esp,ebp
        pop ebp
        ret
    }
}
__declspec(naked) static void ValidStart() {
    __asm {
        mov edi,eax
        mov eax,[edx+0x66c]
        mov powerSeen,eax
        inc started
        mov al,1
        jmp EndFrame
    }
}
__declspec(naked) static void NativeCancelContinuation() {
    __asm {
        // Native 12bb65 expects EDI=producer class and EBX=zero. Its clear
        // function releases the deque; reproduce its observable queue state.
        mov ownerSeen,edi
        mov [esi+0x870],ebx
        and [esi+0x874],ebx
        mov word ptr [esi+0x878],bx
        inc cancelled
        mov al,1
        jmp EndFrame
    }
}
__declspec(naked) static void ValidRefund() {
    __asm {
        add refunds,edx
        jmp dword ptr [cancelSite]
    }
}
__declspec(naked) static void __fastcall InvokeStart(void*) {
    __asm {
        push ebp
        mov ebp,esp
        sub esp,0x9c
        push ebx
        push esi
        mov esi,ecx
        push edi
        mov ebx,[esi+0x478]
        cmp dword ptr [esi+0x870],0
        je empty
        lea eax,[esi+0x860]
        mov edx,[eax]
        xor eax,eax
        jmp dword ptr [startSite]
    empty:
        xor al,al
        jmp EndFrame
    }
}
__declspec(naked) static void __fastcall InvokeRefund(void*) {
    __asm {
        push ebp
        mov ebp,esp
        sub esp,0x9c
        push ebx
        push esi
        mov esi,ecx
        xor ebx,ebx
        push edi
        mov edi,[esi+0x478]
        lea eax,[esi+0x860]
        jmp dword ptr [refundSite]
    }
}
using Invoke=void (__fastcall*)(void*);
// Execute the exact null-dereference preimage without crashing the harness.
static bool Caught(Invoke function,void* object) {
    __try {function(object);return true;}
    __except(EXCEPTION_EXECUTE_HANDLER) {return false;}
}
int main(int argc,char** argv) {
    using namespace vrv::messages;
    const bool stock=argc>1 && !std::strcmp(argv[1],"--stock-control");
    auto* image=static_cast<unsigned char*>(VirtualAlloc(nullptr,EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(image!=nullptr,"reserve relocated reviewed image");
    for(DWORD page:{0u,0x12b000u}) Check(VirtualAlloc(image+page,4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit fixture pages");
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=EngineImageSize;
    const unsigned char frame[]={0x55,0x8b,0xec,0x81,0xec,0x9c,0,0,0};
    const unsigned char savedStart[]={0x53,0x56,0x8b,0xf1,0x57};
    const unsigned char savedRefund[]={0x53,0x56,0x8b,0xf1,0x33,0xdb,0x57};
    const unsigned char start[]={0x8b,0x8e,0x9c,4,0,0};
    const unsigned char refund[]={0x8b,0,0x8b,0x90,0x64,6,0,0};
    const unsigned char clear[]={0x8d,0x8e,0x60,8,0,0,0xe8,0x74,0xd5,0xee,0xff};
    const unsigned char reset[]={0x21,0x9e,0x74,8,0,0};
    const unsigned char flags[]={0x66,0x89,0x9e,0x78,8,0,0};
    std::memcpy(image+0x12b995,frame,sizeof(frame));std::memcpy(image+0x12bae7,frame,sizeof(frame));
    std::memcpy(image+0x12b9a8,savedStart,sizeof(savedStart));std::memcpy(image+0x12bafa,savedRefund,sizeof(savedRefund));
    std::memcpy(image+0x12b9db,start,sizeof(start));std::memcpy(image+0x12bb29,refund,sizeof(refund));
    std::memcpy(image+0x12bb65,clear,sizeof(clear));std::memcpy(image+0x12bb70,reset,sizeof(reset));std::memcpy(image+0x12bb80,flags,sizeof(flags));
    auto module=reinterpret_cast<HMODULE>(image);BuildQueueGuard hook;
    ++nt->FileHeader.TimeDateStamp;Check(!hook.Install(module),"reject other engine version");--nt->FileHeader.TimeDateStamp;
    for(DWORD site:{0x12b995u,0x12bae7u,0x12b9a8u,0x12bafau,0x12bb65u,0x12bb70u,0x12bb80u,0x12b9dbu,0x12bb29u}) {
        image[site]^=1;Check(!hook.Install(module),"every frame and instruction signature is required");image[site]^=1;
    }
    Check(hook.Install(module) && hook.Install(module),"guard installs idempotently at relocated image");
    Jump(image+0x12b9e1,ValidStart);Jump(image+0x12bb31,ValidRefund);
    Jump(image+0x12bb65,NativeCancelContinuation);
    startSite=image+0x12b9db;refundSite=image+0x12bb29;cancelSite=image+0x12bb65;
    unsigned char object[0x8ac]={},recipe[0x670]={};
    *reinterpret_cast<void**>(object+0x860)=recipe;
    *reinterpret_cast<int*>(object+0x478)=0x12345678;expectedOwner=0x12345678;
    *reinterpret_cast<int*>(object+0x870)=2;*reinterpret_cast<int*>(recipe+0x664)=17;*reinterpret_cast<int*>(recipe+0x66c)=3;
    const float sentinel=3.25f;__asm {movss xmm1,sentinel}
    Check(Caught(InvokeStart,object) && started==1 && cancelled==0 && powerSeen==3,"valid queue executes original class and cost path");
    Check(xmmSeen==sentinel && rejectedQueues==0,"valid path leaves FP state and rejection counter intact");
    *reinterpret_cast<int*>(object+0x874)=9;*reinterpret_cast<short*>(object+0x878)=1;
    Check(Caught(InvokeRefund,object) && refunds==17 && cancelled==1 && ownerSeen==expectedOwner,
        "valid cancel retains the original refund and producer-class register contract");
    Check(*reinterpret_cast<int*>(object+0x870)==0 && *reinterpret_cast<int*>(object+0x874)==0 &&
        *reinterpret_cast<short*>(object+0x878)==0,"native cancel clears queue progress and active flags");
    // The same final oracle with the original native bytes is the known-bad control.
    if(stock) Check(hook.Remove(),"restore stock implementation for negative control");
    *reinterpret_cast<void**>(object+0x860)=nullptr;*reinterpret_cast<int*>(object+0x870)=1;
    Check(Caught(InvokeStart,object),"null saved recipe never dereferences address66c");
    Check(started==1 && cancelled==2 && rejectedQueues==1 && ownerSeen==expectedOwner,
        "invalid start takes the native no-refund cancellation and keeps frame registers correct");
    *reinterpret_cast<int*>(object+0x870)=1;
    Check(Caught(InvokeRefund,object) && cancelled==3 && refunds==17 && rejectedQueues==2,
        "a null recipe during cancellation is cleared without refunding an unknown amount");
    Check(Caught(InvokeStart,object) && cancelled==3,"empty queue does not fabricate another cancellation");
    *reinterpret_cast<void**>(object+0x860)=recipe;*reinterpret_cast<int*>(object+0x870)=1;
    Check(Caught(InvokeStart,object) && started==2,"next valid production works after invalid queue cancellation");
    Check(hook.Remove() && hook.Remove() && !std::memcmp(image+0x12b9db,start,sizeof(start)) &&
        !std::memcmp(image+0x12bb29,refund,sizeof(refund)),"remove restores both exact original boundaries");
    std::memcpy(image+0x12bb65,clear,sizeof(clear));
    Check(hook.Install(module) && hook.Remove(),"next mission can reinstall the guard");
    // T-1108: a site another writer changed is a Conflict and is never written
    // again, even when its bytes later look like the guard once more.
    Check(hook.Install(module),"install for the conflict check");
    image[0x12bb29]^=1;Check(!hook.Remove() && image[0x12bb29]==0xe8,"foreign patch is never overwritten");
    image[0x12bb29]^=1;
    Check(!hook.Remove() && hook.Current()==vrv::nativepatch::State::Conflict &&
        image[0x12b9db]==0xe9 && image[0x12bb29]==0xe9,
        "a site another writer changed stays a conflict and every site is left alone");
    VirtualFree(image,0,MEM_RELEASE);std::printf("PASS: %d native production queue checks.\n",checks);
    // Explicit: falling off the end left printf's character count in EAX and
    // the runner rejected a passing fixture with exit code 41 (T-404).
    std::fflush(stdout);return EXIT_SUCCESS;
}
