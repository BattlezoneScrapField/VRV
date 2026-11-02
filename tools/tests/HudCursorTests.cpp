// Production callbacks; no desktop input, real windows, timing or FPS claim.
#define NOMINMAX
#include <Windows.h>
#include <atomic>
#include <mutex>
#include <vector>
#include <map>
#include <cstdio>
#include <cstdlib>
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

static HWND fixtureGame=reinterpret_cast<HWND>(1),fixtureArrow=reinterpret_cast<HWND>(2);
static bool focused=true,positionOk=true,rectOk=true,postOk=true,registerOk=true;
static POINT pointer{110,120};
struct Window { bool visible=false; LONG x=0,y=0; };
static std::map<HWND,Window> windows;
struct Posted { HWND window; UINT message; };
static std::vector<Posted> messages;
static unsigned warps=0,posts=0,placements=0,hides=0,forwarded=0,registrations=0,threadPosts=0;
static UINT placementFlags=0,threadMessage=0;
static bool rawRegistered=true;
static RAWINPUTDEVICE rawMouse={1,2,RIDEV_INPUTSINK,reinterpret_cast<HWND>(1)};
static HWND Foreground(){return focused?fixtureGame:reinterpret_cast<HWND>(99);}
static BOOL Client(HWND,RECT*r){*r={0,0,800,600};return rectOk;}
static BOOL Screen(HWND,POINT*p){p->x+=10;p->y+=20;return TRUE;}
static BOOL Position(POINT*p){*p=pointer;return positionOk;}
static BOOL Warp(int x,int y){++warps;pointer={x,y};return TRUE;}
static BOOL Post(HWND w,UINT message,WPARAM,LPARAM){++posts;if(!postOk)return FALSE;messages.push_back({w,message});return TRUE;}
static BOOL PostThread(DWORD,UINT message,WPARAM,LPARAM){++threadPosts;threadMessage=message;return TRUE;}
static LRESULT Next(HHOOK,int,WPARAM,LPARAM){++forwarded;return 77;}
static BOOL Visible(HWND w){return windows[w].visible;}
BOOL Bounds(HWND w,RECT*r){const auto p=windows[w];*r={p.x,p.y,p.x+20,p.y+31};return TRUE;}
static BOOL ShowWindowFake(HWND w,int command){if(command==SW_HIDE){++hides;windows[w].visible=false;}return TRUE;}
static BOOL Place(HWND w,HWND,int x,int y,int,int,UINT flags){
    ++placements;placementFlags=flags;windows[w]={true,x,y};return TRUE;
}
static LRESULT DefaultProc(HWND,UINT,WPARAM,LPARAM){return 9;}
static UINT RawDevices(PRAWINPUTDEVICE out,PUINT count,UINT){
    if(!rawRegistered){*count=0;return 0;}out[0]=rawMouse;*count=1;return 1;
}
static BOOL Register(const RAWINPUTDEVICE*in,UINT,UINT){
    ++registrations;if(!registerOk)return FALSE;
    rawRegistered=(in->dwFlags&RIDEV_REMOVE)==0;if(rawRegistered)rawMouse=*in;return TRUE;
}
static void VrvLog(const char*,...){}
#define GetForegroundWindow Foreground
#define GetClientRect Client
#define ClientToScreen Screen
#define GetCursorPos Position
#define SetCursorPos Warp
#define PostMessageW Post
#define PostThreadMessageW PostThread
#define CallNextHookEx Next
#define IsWindowVisible Visible
#define GetWindowRect Bounds
#define ShowWindow ShowWindowFake
#define SetWindowPos Place
#define DefWindowProcW DefaultProc
#define GetRegisteredRawInputDevices RawDevices
#define RegisterRawInputDevices Register
#include "hud_cursor_impl.inc"
#undef GetForegroundWindow
#undef GetClientRect
#undef ClientToScreen
#undef GetCursorPos
#undef SetCursorPos
#undef PostMessageW
#undef PostThreadMessageW
#undef CallNextHookEx
#undef IsWindowVisible
#undef GetWindowRect
#undef ShowWindow
#undef SetWindowPos
#undef DefWindowProcW
#undef GetRegisteredRawInputDevices
#undef RegisterRawInputDevices

static unsigned checks=0;
static void Check(bool yes,const char*why){++checks;if(!yes){std::fprintf(stderr,"FAIL HUD cursor: %s\n",why);std::exit(1);}}
static LRESULT Event(WPARAM kind,LONG x=110,LONG y=120,int code=HC_ACTION){
    MSLLHOOKSTRUCT event{};event.pt={x,y};return MouseHook(code,kind,reinterpret_cast<LPARAM>(&event));
}
static void Drain(){while(!messages.empty()){const Posted p=messages.front();messages.erase(messages.begin());ArrowProc(p.window,p.message,0,0);}}
int main(){
    auto&s=Shared();s.game=fixtureGame;s.arrow=fixtureArrow;s.thread=123;windows[fixtureArrow]={true,110,120};
    for(int i=0;i<1000;++i)Check(Event(WM_MOUSEMOVE)==1,"foreground stationary move is consumed");
    Check(warps==0,"stationary mouse events do not warp the cursor");
    Check(posts==0,"stationary mouse events do not enqueue arrow work");
    for(int i=0;i<1000;++i){
        const LONG x=111+(i%600),y=121+(i%400);
        Event(WM_MOUSEMOVE,x,y);
        const auto before=warps;Event(WM_MOUSEMOVE,pointer.x,pointer.y);
        Check(warps==before,"controlled same-position follow-up settles without another warp");
    }
    Check(warps==1000,"changed physical coordinates still move the cursor");
    Check(posts==1&&messages.size()==1,"high-rate movement keeps at most one pending follow");
    Drain();
    Check(placements==1&&windows[fixtureArrow].x==pointer.x&&windows[fixtureArrow].y==pointer.y,"one consumer displays the latest cursor point");
    Check((placementFlags&SWP_NOACTIVATE)!=0,"following never takes focus");
    Event(WM_MOUSEMOVE,200,250);
    Check(posts==2&&messages.size()==1,"consuming follow allows a subsequent update");
    ArrowProc(reinterpret_cast<HWND>(3),kFOLLOW,0,0);
    Event(WM_MOUSEMOVE,210,260);
    Check(posts==2&&messages.size()==1,"stale-window callback cannot release another window's pending follow");
    Drain();
    const auto placed=placements;
    for(int i=0;i<100;++i)ArrowProc(fixtureArrow,WM_TIMER,kWATCH,0);
    Check(placements==placed,"stationary timer checks do not reposition the visible arrow");
    focused=false;ArrowProc(fixtureArrow,WM_TIMER,kWATCH,0);ArrowProc(fixtureArrow,WM_TIMER,kWATCH,0);
    Check(!windows[fixtureArrow].visible&&hides==1,"focus loss hides the arrow only once");
    focused=true;ArrowProc(fixtureArrow,WM_TIMER,kWATCH,0);
    Check(windows[fixtureArrow].visible&&placements==placed+1,"focus return restores the arrow at the current point");
    positionOk=false;ArrowProc(fixtureArrow,WM_TIMER,kWATCH,0);
    Check(!windows[fixtureArrow].visible,"unavailable cursor position hides the arrow");
    const auto unavailableWarps=warps;Event(WM_MOUSEMOVE,310,320);
    Check(warps==unavailableWarps,"unavailable cursor position never triggers a warp");positionOk=true;
    s.arrow=nullptr;const auto absentPosts=posts;Event(WM_MOUSEMOVE,215,265);
    Check(posts==absentPosts&&pointer.x==215&&pointer.y==265,"missing arrow window preserves cursor movement without posting");s.arrow=fixtureArrow;
    Check(ArrowProc(fixtureArrow,WM_MOUSEACTIVATE,0,0)==MA_NOACTIVATE&&ArrowProc(fixtureArrow,WM_NCHITTEST,0,0)==HTTRANSPARENT,"arrow remains inert to focus and mouse hit testing");
    postOk=false;Event(WM_MOUSEMOVE,220,270);const auto failedPosts=posts;
    postOk=true;Event(WM_MOUSEMOVE,230,280);
    Check(posts==failedPosts+1&&messages.size()==1,"failed post releases the pending latch for retry");Drain();
    Event(WM_MOUSEMOVE,1000,-100);Drain();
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
    Event(WM_LBUTTONDOWN);s.thread=123;Stop();
    Check(!HeldPointer(x,y,w,h)&&s.thread==0&&threadPosts==1&&threadMessage==WM_QUIT,"Stop retires held pointer and worker once");
    Stop();Check(threadPosts==1,"repeated Stop does not post another quit");
    std::printf("PASS: %u production HUD cursor motion, queue, focus and native-input checks\n",checks);
}
