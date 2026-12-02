// Production callbacks; no desktop input, real windows, timing or FPS claim.
#define NOMINMAX
#include <Windows.h>
#include <atomic>
#include <mutex>
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include "../../src/shared/HudArrow.h"
#include "../../src/shared/MenuKeysSites.h"
#pragma comment(lib, "user32.lib")
using namespace vrv;
using namespace vrv::hudcursor;
using FillRectFn = void (*)(int l, int t, int r, int b, unsigned argb);
using HudOverlayFn = void (*)(FillRectFn fill);

static HWND fixtureGame=reinterpret_cast<HWND>(1);
static bool focused=true,positionOk=true,rectOk=true,registerOk=true,faultInFill=false;
static POINT pointer{110,120};
static unsigned warps=0,forwarded=0,registrations=0,threadPosts=0,paintOffs=0;
static UINT threadMessage=0;
static bool rawRegistered=true;
static RAWINPUTDEVICE rawMouse={1,2,RIDEV_INPUTSINK,reinterpret_cast<HWND>(1)};
struct Fill { int l,t,r,b; unsigned colour,flags; };
static std::vector<Fill> fills;
static std::vector<unsigned char> fakeImage(menukeys::kRVA_ROOT+4096);
static unsigned &fakeFlags=*reinterpret_cast<unsigned *>(fakeImage.data()+menukeys::kRVA_UI_FLAGS);
static HWND Foreground(){return focused?fixtureGame:reinterpret_cast<HWND>(99);}
static BOOL Client(HWND,RECT*r){*r={0,0,800,600};return rectOk;}
static BOOL Screen(HWND,POINT*p){p->x+=10;p->y+=20;return TRUE;}
static BOOL Position(POINT*p){*p=pointer;return positionOk;}
static BOOL Warp(int x,int y){++warps;pointer={x,y};return TRUE;}
static BOOL PostThread(DWORD,UINT message,WPARAM,LPARAM){++threadPosts;threadMessage=message;return TRUE;}
static LRESULT Next(HHOOK,int,WPARAM,LPARAM){++forwarded;return 77;}
static UINT RawDevices(PRAWINPUTDEVICE out,PUINT count,UINT){
    if(!rawRegistered){*count=0;return 0;}out[0]=rawMouse;*count=1;return 1;
}
static BOOL Register(const RAWINPUTDEVICE*in,UINT,UINT){
    ++registrations;if(!registerOk)return FALSE;
    rawRegistered=(in->dwFlags&RIDEV_REMOVE)==0;if(rawRegistered)rawMouse=*in;return TRUE;
}
static void VrvLog(const char*,...){}
static void PaintOff(){++paintOffs;}
static void FillPixels(int l,int t,int r,int b,unsigned colour){
    fills.push_back({l,t,r,b,colour,fakeFlags});
    if(faultInFill)RaiseException(0xE0000001,0,0,nullptr);
}
#define GetForegroundWindow Foreground
#define GetClientRect Client
#define ClientToScreen Screen
#define GetCursorPos Position
#define SetCursorPos Warp
#define PostThreadMessageW PostThread
#define CallNextHookEx Next
#define GetRegisteredRawInputDevices RawDevices
#define RegisterRawInputDevices Register
#include "hud_cursor_impl.inc"
#undef GetForegroundWindow
#undef GetClientRect
#undef ClientToScreen
#undef GetCursorPos
#undef SetCursorPos
#undef PostThreadMessageW
#undef CallNextHookEx
#undef GetRegisteredRawInputDevices
#undef RegisterRawInputDevices

static unsigned checks=0;
static void Check(bool yes,const char*why){++checks;if(!yes){std::fprintf(stderr,"FAIL HUD cursor: %s\n",why);std::exit(1);}}
static LRESULT Event(WPARAM kind,LONG x=110,LONG y=120,int code=HC_ACTION){
    MSLLHOOKSTRUCT event{};event.pt={x,y};return MouseHook(code,kind,reinterpret_cast<LPARAM>(&event));
}

// The paint call's target: a thiscall with one argument, ret 4, as fastcall.
static void *paintSelf=nullptr;static int paintArgument=0;static size_t paintFills=99;
static void __fastcall Paint(void *self,void *,int argument){paintSelf=self;paintArgument=argument;paintFills=fills.size();}

static void Arrow(){
    g_RunCount=ArrowRuns(g_Runs,kARROW_RUNS);
    Check(g_RunCount>0&&g_RunCount<kARROW_RUNS,"the arrow's runs fit their room");
    Check(g_Runs[0].y==0&&g_Runs[0].x0==0&&!g_Runs[0].white,"the arrow begins with a black pixel on the hot spot");
    static int picture[kARROW_H+2][kARROW_W+2];
    int pixels=0;
    for(int i=0;i<g_RunCount;++i){
        const ArrowRun &run=g_Runs[i];
        Check(run.x0>=0&&run.x0<run.x1&&run.x1<=kARROW_W&&run.y>=0&&run.y<kARROW_H,"each run lies inside the arrow's box");
        for(int x=run.x0;x<run.x1;++x){
            Check(picture[run.y+1][x+1]==0,"runs do not overlap");
            picture[run.y+1][x+1]=run.white?2:1;++pixels;
        }
    }
    int whites=0;
    for(int y=1;y<=kARROW_H;++y)for(int x=1;x<=kARROW_W;++x)if(picture[y][x]==2){
        ++whites;
        for(int dy=-1;dy<=1;++dy)for(int dx=-1;dx<=1;++dx)Check(picture[y+dy][x+dx]!=0,"the black line closes the white all round");
    }
    Check(whites>100,"the arrow has a white inside");
    double area=0;
    for(int i=0,j=kARROW_CORNERS-1;i<kARROW_CORNERS;j=i++)area+=kARROW[j].x*kARROW[i].y-kARROW[i].x*kARROW[j].y;
    area=std::fabs(area)/2;
    Check(std::fabs(pixels-area)<area*0.1,"the pixels cover the outline's area");

    // At the cursor, in client pixels, with the UI's scale off.
    fakeFlags=0x801;g_Image=fakeImage.data();
    auto &s=Shared();s.game=fixtureGame;pointer={110,120};fills.clear();
    GuardedArrow();
    Check(fills.size()==static_cast<size_t>(g_RunCount),"every run is drawn, each frame");
    Check(fills[0].l==100&&fills[0].t==100&&fills[0].b==101&&fills[0].colour==0xff000000u,"the tip is on the cursor's client pixel");
    bool white=false;for(const Fill &f:fills){Check(f.flags==0x001,"the UI's scale is off while the arrow draws, the rest of the flags kept");white|=f.colour==0xffffffffu;}
    Check(white,"the inside is drawn white");
    Check(fakeFlags==0x801,"the UI's scale comes back");
    focused=false;fills.clear();GuardedArrow();Check(fills.empty()&&fakeFlags==0x801,"no arrow while another window is in front");focused=true;
    positionOk=false;GuardedArrow();Check(fills.empty(),"no arrow without a cursor position");positionOk=true;
    rectOk=false;GuardedArrow();Check(fills.empty(),"no arrow without the game's client area");rectOk=true;

    // The thunk: the previous target gets the same object and argument, then the arrow is drawn over.
    fills.clear();paintFills=99;g_Previous=reinterpret_cast<unsigned char*>(&Paint);
    int object=0;
    using Thiscall=void(__thiscall*)(void*,int);
    reinterpret_cast<Thiscall>(&ArrowPaintThunk)(&object,7);
    Check(paintSelf==&object&&paintArgument==7,"the paint call's target still gets its object and argument");
    Check(paintFills==0&&fills.size()==static_cast<size_t>(g_RunCount),"the arrow is drawn after the interface");

    faultInFill=true;fills.clear();GuardedArrow();faultInFill=false;
    Check(fills.size()==1&&g_ArrowOff&&fakeFlags==0x801,"a fault turns the arrow off and gives the scale back");
    fills.clear();GuardedArrow();Check(fills.empty(),"after a fault no more arrow");g_ArrowOff=false;

    // 2D pixel HUD overlay (Tactical Radar 3D brackets): draws unscaled without the cursor arrow when
    // the cursor thread is off, suppresses itself under NativeUI modals, and isolates faults.
    static int overlayCalls=0;
    overlayCalls=0;
    auto sampleOverlay=[](FillRectFn fill){++overlayCalls;fill(10,20,30,40,0xeeff5032u);};
    s.thread=0;g_HudOverlay=sampleOverlay;g_OverlayOff=false;fills.clear();fakeFlags=0x801;
    GuardedArrow();
    Check(overlayCalls==1&&fills.size()==1&&fills[0].l==10&&fills[0].t==20&&fills[0].r==30&&fills[0].b==40&&fills[0].flags==0x001&&fakeFlags==0x801,
        "overlay draws unscaled pixel rects without drawing the cursor arrow when cursor is off");
    *reinterpret_cast<int *>(g_Image+menukeys::kRVA_CURSOR_COUNT)=1;
    fills.clear();GuardedArrow();
    Check(overlayCalls==1&&fills.empty(),"overlay suppresses itself while native modal/Escape UI is active");
    *reinterpret_cast<int *>(g_Image+menukeys::kRVA_CURSOR_COUNT)=0;
    faultInFill=true;fills.clear();GuardedArrow();faultInFill=false;
    Check(g_OverlayOff&&fakeFlags==0x801,"an overlay fault turns off only the overlay and restores UI scale");
    g_HudOverlay=nullptr;g_OverlayOff=false;fills.clear();

    g_Image=nullptr;fakeFlags=0x801;GuardedArrow();Check(fills.empty()&&fakeFlags==0x801,"out of the paint nothing is touched");
}

int main(){
    Arrow();
    auto&s=Shared();s.game=fixtureGame;s.thread=123;pointer={110,120};
    g_Image=fakeImage.data();s.leftHeld=true;s.clicks.push_back({1,2,800,600});
    MouseOff(s);
    int &nativeCursor=*reinterpret_cast<int *>(g_Image+menukeys::kRVA_CURSOR_COUNT);
    nativeCursor=1;fills.clear();GuardedArrow();
    Check(rawRegistered && !s.leftHeld && s.clicks.empty() && fills.empty(),"native Exit dialog releases raw input, held drag, queued clicks and extra arrow while paused");
    Check(Event(WM_MOUSEMOVE)==77 && Event(WM_LBUTTONDOWN)==77 && Event(WM_LBUTTONUP)==77,"native dialog receives motion, Cancel press and release");
    int nx=0,ny=0,nw=0,nh=0;
    Check(!TakeClick(nx,ny,nw,nh) && !HeldPointer(nx,ny,nw,nh),"native clicks cannot edit the settings below the modal");
    nativeCursor=0;GuardedArrow();
    Check(!rawRegistered && !s.leftHeld,"Cancel resumes panel input without reviving a held drag");
    unsigned generation=7;unsigned char modal[menukeys::kOFF_FLAGS+4]={};
    auto *ref=g_Image+menukeys::kRVA_MODAL;
    *reinterpret_cast<unsigned *>(ref)=generation;
    *reinterpret_cast<const unsigned **>(ref+4)=&generation;
    *reinterpret_cast<void **>(ref+8)=modal;
    *reinterpret_cast<int *>(modal+menukeys::kOFF_FLAGS)=menukeys::kFLAG_ON;
    GuardedArrow();Check(rawRegistered,"an active native modal releases the pointer even before its cursor count rises");
    ++generation;GuardedArrow();Check(!rawRegistered,"a stale modal weak reference cannot retain input ownership");
    *reinterpret_cast<const unsigned **>(ref+4)=nullptr;
    // Satellite view (RTS view == 4) keeps one native cursor active during normal play;
    // Ctrl+. must remain interactive there, while still yielding to an extra cursor or modal.
    int &curWorld=*reinterpret_cast<int *>(g_Image+menukeys::kRVA_CURRENT_WORLD);
    unsigned &viewMode=*reinterpret_cast<unsigned *>(g_Image+menukeys::kRVA_VIEW_MODES);
    curWorld=0;viewMode=4u;nativeCursor=1;
    fills.clear();GuardedArrow();
    Check(!rawRegistered && !s.nativeUI.load() && fills.size()==static_cast<size_t>(g_RunCount),
        "Satellite RTS view's single cursor does not suspend Ctrl+. panel input or arrow");
    Check(Event(WM_LBUTTONDOWN,40,50)==1,"Ctrl+. receives left clicks in Satellite RTS view");
    Check(TakeClick(nx,ny,nw,nh) && nx==30 && ny==30,"Satellite RTS view click reaches the settings panel");
    nativeCursor=2;fills.clear();GuardedArrow();
    Check(rawRegistered && s.nativeUI.load() && fills.empty(),
        "an extra native cursor in Satellite RTS view (Escape/dialog) yields pointer ownership");
    nativeCursor=1;*reinterpret_cast<const unsigned **>(ref+4)=&generation;
    *reinterpret_cast<unsigned *>(ref)=generation;
    *reinterpret_cast<void **>(ref+8)=modal;
    *reinterpret_cast<int *>(modal+menukeys::kOFF_FLAGS)=menukeys::kFLAG_ON;
    fills.clear();GuardedArrow();
    Check(rawRegistered && s.nativeUI.load() && fills.empty(),
        "an active native modal (Alt+X Exit) still yields pointer ownership in Satellite RTS view");
    *reinterpret_cast<const unsigned **>(ref+4)=nullptr;
    viewMode=0u;nativeCursor=0;GuardedArrow();
    Check(!s.nativeUI.load(),"clearing Satellite modal restores panel input");
    MouseBack(s);s.thread=123;g_Image=nullptr;registrations=0;fills.clear();
    for(int i=0;i<1000;++i)Check(Event(WM_MOUSEMOVE)==1,"foreground stationary move is consumed");
    Check(warps==0,"stationary mouse events do not warp the cursor");
    for(int i=0;i<1000;++i){
        const LONG x=111+(i%600),y=121+(i%400);
        Event(WM_MOUSEMOVE,x,y);
        const auto before=warps;Event(WM_MOUSEMOVE,pointer.x,pointer.y);
        Check(warps==before,"controlled same-position follow-up settles without another warp");
    }
    Check(warps==1000,"changed physical coordinates still move the cursor");
    positionOk=false;
    const auto unavailableWarps=warps;Event(WM_MOUSEMOVE,310,320);
    Check(warps==unavailableWarps,"unavailable cursor position never triggers a warp");positionOk=true;
    Event(WM_MOUSEMOVE,1000,-100);
    Check(pointer.x==809&&pointer.y==20,"actual client-to-screen rectangle confines both axes");
    const auto confinedWarps=warps;Event(WM_MOUSEMOVE,1000,-100);
    Check(warps==confinedWarps,"repeated out-of-bounds proposal does not rewarp an already-clamped cursor");
    rectOk=false;const auto beforeRect=warps;Event(WM_MOUSEMOVE,300,300);
    Check(warps==beforeRect,"invalid client rectangle does not move the cursor");rectOk=true;
    Check(Event(WM_MOUSEWHEEL)==77&&Event(WM_MOUSEHWHEEL)==77,"both wheel axes retain native forwarding");
    Check(Event(WM_MOUSEMOVE,300,300,-1)==77,"non-action hook notifications stay native");
    focused=false;const auto beforeFocus=warps;
    Check(Event(WM_MOUSEMOVE,300,300)==77&&warps==beforeFocus,"background movement stays native");focused=true;
    s.held=kLEFT;Check(Event(WM_LBUTTONUP)==77&&s.held==0,"preexisting held-button release stays native");
    Event(WM_LBUTTONDOWN,40,50);int x=0,y=0,w=0,h=0;
    Check(TakeClick(x,y,w,h)&&x==30&&y==30&&w==800&&h==600,"press retains its original client-coordinate click");
    pointer={400,450};Check(HeldPointer(x,y,w,h)&&x==390&&y==430,"held pointer follows actual current coordinates");
    Event(WM_LBUTTONUP);Check(!HeldPointer(x,y,w,h),"release cancels slider ownership");
    Event(WM_LBUTTONDOWN);focused=false;Event(WM_MOUSEMOVE);focused=true;
    Check(!HeldPointer(x,y,w,h),"focus recovery requires a fresh press");
    s.clicks.clear();for(int i=0;i<100;++i)Event(WM_LBUTTONDOWN);
    Check(s.clicks.size()==kQUEUE,"click queue remains bounded under bursts");
    focused=false;Check(!TakeClick(x,y,w,h)&&s.clicks.empty(),"background polling discards deferred panel clicks");focused=true;
    State rawState;
    MouseOff(rawState);Check(rawState.mouseOff&&!rawRegistered,"actual raw input registration is removed while panel owns it");
    MouseOff(rawState);Check(registrations==1,"already-removed registration is not removed again");
    MouseBack(rawState);Check(rawRegistered&&rawMouse.dwFlags==RIDEV_INPUTSINK&&rawMouse.hwndTarget==fixtureGame,"original raw registration and target are restored exactly");
    MouseBack(rawState);Check(registrations==2,"repeated restoration does not register again");
    registerOk=false;MouseOff(rawState);Check(!rawState.mouseOff&&rawRegistered&&rawState.mouseFailed,"failed removal retains native input and records failure");registerOk=true;
    const auto offs=paintOffs;
    Event(WM_LBUTTONDOWN);s.thread=123;Stop();
    Check(!HeldPointer(x,y,w,h)&&s.thread==0&&threadPosts==1&&threadMessage==WM_QUIT,"Stop retires held pointer and worker once");
    Check(paintOffs==offs+1,"Stop takes the arrow out of the game's paint");
    Stop();Check(threadPosts==1,"repeated Stop does not post another quit");
    std::printf("PASS: %u production HUD cursor motion, arrow, queue, focus and native-input checks\n",checks);
}
