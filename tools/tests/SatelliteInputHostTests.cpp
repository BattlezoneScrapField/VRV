#define NOMINMAX
#include <Windows.h>
#include "DrapedRouteCache.h"
#include "EngineCommandInput.h"
#include "EngineRigApproach.h"
#include "FrameGuard.h"
#include "SatelliteRtsHost.h"
#include "VisualRouteScheduler.h"
#include "WorldObjectIndex.h"
#include "GamePrefs.h"
#include "CommandMarker.h"
#include "GotoMarker.h"
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <limits>
#include <mutex>
#include <new>
#include <set>
#include <vector>
#include "SatelliteUiNative.h"
using namespace vrv::satrts;
using Handle=int;
using Vector=Vec3;
enum ObjectInfoType {Get_GOClass,Get_CFG};
// Boundary doubles: OS key/window state, SDK objects, native selection and
// the two original engine calls. No game process, desktop input or hook patch.
struct InlineDetour6 {unsigned char *bridge=nullptr;};
struct MidFunctionObserver6 {};
namespace vrv {namespace engine185 {struct EventHook {};}}
namespace vrv {namespace profile {std::wstring Folder(){return {};}}}
namespace vrv {namespace marker {
    static unsigned char *markerImage=nullptr;
    static int whiteSprite=0;
    static struct {void *findSprite=reinterpret_cast<void*>(1);} backend;
    static std::vector<Mesh> submitted;
    static bool Submit(const Mesh &mesh,int,unsigned){submitted.push_back(mesh);return true;}
    static void SetPulseStyle(const PulseStyle&){}
#ifdef VRV_TEST_GROUND_ORDER
    static std::vector<Point> orders;
    static void NoteGroundOrder(Point point){orders.push_back(point);}
#endif
}}
struct Object {int team;Vector pos;const char *odf;bool person=false;const char *cls="CLASS_WINGMAN";};
static std::map<int,Object> objects;
static std::set<int> keys;
static std::set<std::string> controls;
static vrv::gameprefs::Values livePrefs;
static bool focused=true;
static int options=0,checks=0;
static double timeNow=10;
static bool GameWindowForeground(){return focused;}
static bool KeyDown(int vk){return keys.count(vk)!=0;}
static int IFace_GetInteger(const char*){return options;}
static bool IFace_IsActive(const char *name){return controls.count(name)!=0;}
[[maybe_unused]] static bool IFace_IsVisible(const char *name){return controls.count(name)!=0;}
static std::string panelRow4;
static void IFace_GetString(const char *name,char *out,int size){strcpy_s(out,(size_t)size,strcmp(name,"control.command.item4.text")==0?panelRow4.c_str():"");}
static Handle GetPlayerHandle(){return 1;}
static bool IsAround(int h){return objects.count(h)!=0;}
#ifdef VRV_TEST_GROUND_ORDER
enum {CMD_NONE=0,CMD_GO=3,CMD_ATTACK=4,CMD_FOLLOW=5,CMD_FORMATION=6,CMD_DROPOFF=8,CMD_UNDEPLOY=9,CMD_DEPLOY=10,CMD_DEFEND=16,CMD_BUILD=22,CMD_PATROL=23,CMD_UPGRADE=30};
struct NativeOrder {int command=CMD_NONE;Handle target=0;Vector point{};};
static std::map<Handle,NativeOrder> nativeOrders;
static bool acceptGroundOrder=false;
static bool IsAlive2(Handle h){return IsAround(h);}
[[maybe_unused]] static bool IsPlayer(Handle h){return h==GetPlayerHandle();}
[[maybe_unused]] static bool IsBuilding(Handle){return false;}
[[maybe_unused]] static bool IsVisibleTo(Handle h,int){return IsAround(h);}
static int GetCurrentCommand(Handle h){return nativeOrders[h].command;}
static Handle GetCurrentWho(Handle h){return nativeOrders[h].target;}
static Vector GetCurrentCommandWhere(Handle h){return nativeOrders[h].point;}
#endif
static int GetTeamNum(int h){return objects.at(h).team;}
static Vector GetPosition(int h){return objects.at(h).pos;}
static bool IsTeamAllied(int a,int b){return a==b;}
static bool IsCraftButNotPerson(int h){return IsAround(h)&&!objects.at(h).person;}
template<size_t N> static bool GetObjInfo(int h,ObjectInfoType type,char(&out)[N]){
    if(!IsAround(h))return false;
    const auto &o=objects.at(h);
    strcpy_s(out,N,type==Get_CFG?o.odf:o.person?"CLASS_PERSON":o.cls);return true;
}
static bool GetAllGameObjectHandles(size_t &count,Handle *out){
    if(!out){count=objects.size();return true;}
    size_t i=0;for(const auto &o:objects){if(i<count)out[i++]=o.first;}count=i;return true;
}
static double NowSeconds(){return timeNow;}
static int GetCurWorld(){return 0;}
static void VrvLog(const char*,...){}
// The production overlay renderer verifies unit icon files exist in VFS before
// calling the native texture loader; the fixture has no icon files, so every
// lookup misses and the loader is never invoked on the mock image.
static bool DoesFileExist(const char*){return false;}
static float TerrainFindFloor(float,float);
static void NativeApplySelection(unsigned char*,const int*,int);
static bool IsSelected(int);
// Unmodified production state and complete functions, extracted by the runner.
#include "satellite_settings_host_impl.inc"
template<class T> static T &At(DWORD rva){return *reinterpret_cast<T*>(Host().image+rva);}
static void Check(bool ok,const char *why){++checks;if(!ok){std::fprintf(stderr,"FAIL Satellite input host: %s\n",why);std::exit(1);}}
static bool Near(float a,float b){return std::fabs(a-b)<0.001f;}
static int nativeCameraCalls=0,nativeCommandCalls=0,nativeCx=0,nativeCy=0,nativeL=0,nativeR=0;
static Vector nativeFocus;
static bool snapNative=false;
static bool smallNativePan=false;
static void __fastcall NativeCamera(void*,void*){
    ++nativeCameraCalls;nativeCx=At<int>(kRvaCursorX);nativeCy=At<int>(kRvaCursorY);
    nativeFocus=At<Vec3>(kRvaFocusTarget);
    if(snapNative){At<Vec3>(kRvaFocusTarget)={500,0,400};At<Vec3>(kRvaFocusSmooth)={500,0,400};}
    if(smallNativePan){At<Vec3>(kRvaFocusTarget).x+=0.25f;At<Vec3>(kRvaFocusSmooth).x+=0.25f;}
}
// In game the engine deselects the ordered units right after a world click
// order (public185 0x19e970 -> 0x1a44ef); the double does that on request.
static bool deselectOnOrder=false,forceNativeOrder=false;
static void __cdecl NativeCommand(){
    ++nativeCommandCalls;nativeL=At<unsigned char>(kRvaCmdLClick);nativeR=At<unsigned char>(kRvaCmdRClick);
#ifdef VRV_TEST_GROUND_ORDER
    if(acceptGroundOrder && !nativeR && (nativeL || KeyDown(VK_SPACE) || forceNativeOrder) && At<int>(kRvaSelectedCount)>0)
        nativeOrders[At<int>(kRvaSelectedUnits)]={CMD_GO,0,At<Vec3>(kRvaTerrainHitPos)};
    forceNativeOrder=false;
#endif
    if(deselectOnOrder&&(nativeL||nativeR))At<int>(kRvaSelectedCount)=0;
}
// Reticle::Process press point (public185 0x1b1b92..0x1b1cc6), independent
// of the host's constants: X < 0 keeps the native selection box closed.
constexpr DWORD kBoxStartX=0x476ca8,kBoxStartY=0x476cac;
static void NativeApplySelection(unsigned char*,const int *handles,int count){
    At<int>(kRvaSelectedCount)=count;
    for(int i=0;i<count;++i)At<int>(kRvaSelectedUnits+i*4)=handles[i];
}
static bool IsSelected(int handle){
    for(int i=0;i<At<int>(kRvaSelectedCount);++i)if(At<int>(kRvaSelectedUnits+i*4)==handle)return true;
    return false;
}
static float ReadLive(const char *key){
    const auto it=livePrefs.find(key);const int row=vrv::gameprefs::LineOf(key);
    return it!=livePrefs.end()?it->second:row>=0?vrv::gameprefs::kLINES[row].game:0;
}
static unsigned char user[0x84];
static float ground[3]={70,0,90};
static float clockData[0xb0/4];
// Native UI weak references: generation, generation-slot pointer, IControl*.
// These offsets are observed independently in public185's hover producer and
// mouse dispatcher, rather than being inferred from the command target.
static unsigned uiGeneration=17;
static unsigned char uiRoot[0x120],uiControl[0x120];
static void UiRef(DWORD rva,void *control,bool valid=true){
    At<unsigned>(rva)=valid?uiGeneration:uiGeneration+1;
    At<unsigned*>(rva+4)=control?&uiGeneration:nullptr;
    At<void*>(rva+8)=control;
}
static float TerrainFindFloor(float x,float z){return x*0.01f+z*0.02f;}
static void Reset(unsigned char *image,int profile=PROFILE_WASD){
    auto &h=Host();h.~RuntimeHostState();new(&h)RuntimeHostState();h.image=image;h.prefReader=ReadLive;
    vrv::input::NativeSeenKeys()=vrv::input::QueuedKeys()=0;vrv::input::PublishRows(0,false);
    h.satUpdateHook.bridge=reinterpret_cast<unsigned char*>(&NativeCamera);
    h.cmdProcessHook.bridge=reinterpret_cast<unsigned char*>(&NativeCommand);
    livePrefs.clear();livePrefs["command.keepopen"]=profile==PROFILE_CLASSIC?0.f:1.f;livePrefs["sat.profile"]=static_cast<float>(profile);
    // Camera mechanics are measured from the native Game view with glide on;
    // the shipped defaults (45deg, no glide, T-643) have their own checks.
    livePrefs["sat.view"]=0;livePrefs["sat.smoothon"]=1;livePrefs["sat.yaw"]=0;
    livePrefs["sat.smooth"]=0;livePrefs["sat.accel"]=0;livePrefs["sat.edge"]=EDGE_OFF;
    keys.clear();controls.clear();focused=true;options=0;timeNow=10;snapNative=false;smallNativePan=false;
    nativeCameraCalls=nativeCommandCalls=nativeL=nativeR=0;deselectOnOrder=false;
#ifdef VRV_TEST_GROUND_ORDER
    nativeOrders.clear();vrv::marker::orders.clear();acceptGroundOrder=false;
#endif
    At<float>(kBoxStartX)=At<float>(kBoxStartY)=-1.0f;
    objects={{1,{1,{300,0,200},"player",true}},{10,{1,{20,0,30},"tank"}},
             {11,{1,{30,0,40},"tank"}},{12,{1,{40,0,50},"scout"}},{20,{2,{60,0,70},"enemy"}}};
    At<int>(kRvaCurWorld)=0;At<int>(kRvaLocalTeam)=1;
    for(int w=0;w<4;++w)At<unsigned>(kRvaViewModeTable+w*4)=w==0?4u:1u;
    At<int>(kRvaCommandMenuMode)=0;At<unsigned char>(kRvaNavEditFocused)=0;
    At<unsigned char>(kRvaDragBoxActive)=0;
    At<int>(kRvaViewportRect)=0;At<int>(kRvaViewportRect+4)=0;At<int>(kRvaViewportRect+8)=800;At<int>(kRvaViewportRect+12)=600;
    At<int>(kRvaCursorX)=400;At<int>(kRvaCursorY)=300;
    At<float>(kRvaTerrainMinX)=At<float>(kRvaTerrainMinZ)=-1000;
    At<float>(kRvaTerrainMaxX)=At<float>(kRvaTerrainMaxZ)=1000;
    At<float>(kRvaMinHeight)=40;At<float>(kRvaMaxHeight)=260;At<float>(kRvaDefHeight)=128;
    At<float>(kRvaMinZoom)=0.5f;At<float>(kRvaMaxZoom)=4;At<float>(kRvaDefZoom)=1;
    At<Vec3>(kRvaFocusTarget)=At<Vec3>(kRvaFocusSmooth)={};
    At<float>(kRvaHeightTarget)=At<float>(kRvaHeightSmooth)=128;
    At<float>(kRvaZoomTarget)=At<float>(kRvaZoomSmooth)=1;
    At<float>(kRvaYawSmooth)=0;At<float>(kRvaPitchSmooth)=1;
    At<int>(kRvaSelectedCount)=1;At<int>(kRvaSelectedUnits)=10;
    At<int>(kRvaPointedHandle)=0;At<unsigned char>(kRvaTerrainHitValid)=1;At<Vec3>(kRvaTerrainHitPos)={70,0,90};
    At<unsigned char>(kRvaCmdLClick)=At<unsigned char>(kRvaCmdRClick)=0;
    At<void*>(0xa8ee2dc)=uiRoot;
    for(DWORD rva:{0xa8987cU,0xa89214U,0xa88b4cU,0xa891bcU})UiRef(rva,nullptr);
    std::memset(user,0,sizeof(user));*reinterpret_cast<int*>(user+0x70)=0; // in game: 0 over open terrain (T-616)
    *reinterpret_cast<float**>(user+0x7c)=ground;At<unsigned char*>(kRvaCurUser)=user;
    clockData[0xa8/4]=1.0f/60;At<float*>(kRvaSimClockPtr)=clockData;
    OnBeforePlayerWasd();HookedSatelliteUpdate(nullptr,nullptr); // neutral transition sample
}
static void Frame(){timeNow+=1.0/60;OnBeforePlayerWasd();HookedSatelliteUpdate(nullptr,nullptr);}
static void Press(int vk){keys={vk};Frame();keys.clear();Frame();}
static void SetVehicleBytes(unsigned char value){
    for(DWORD rva:{kRvaInputThrottleUp,kRvaInputThrottleDown,kRvaInputStrafeRight,kRvaInputStrafeLeft})At<unsigned char>(rva)=value;
}
static bool VehicleBytesEqual(unsigned char value){
    for(DWORD rva:{kRvaInputThrottleUp,kRvaInputThrottleDown,kRvaInputStrafeRight,kRvaInputStrafeLeft})if(At<unsigned char>(rva)!=value)return false;
    return true;
}
int main(){
    auto *image=static_cast<unsigned char*>(VirtualAlloc(nullptr,0xa997000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    Check(image!=nullptr,"isolated native data allocated");
    Check(native_ui_fixture::Install(image),"exact native UI getter and generation validator installed in isolated memory");
#ifdef VRV_TEST_GROUND_ORDER
    Reset(image);Host().owner=OWNER_SATELLITE;
    HookedCommandProcess();
    Check(vrv::marker::orders.empty(),"moving the cursor over ground produces no order pulse");
    At<unsigned char>(kRvaCmdLClick)=1;HookedCommandProcess();
    Check(vrv::marker::orders.empty(),"a ground click the original dispatcher rejects produces no pulse");
    At<unsigned char>(kRvaCmdLClick)=0;
    nativeOrders[10]={CMD_GO,0,{70,0,90}};HookedCommandProcess();
    Check(vrv::marker::orders.size()==1 && Near(vrv::marker::orders[0].x,70) && Near(vrv::marker::orders[0].z,90),
        "a delayed native ground order pulses once at the captured destination");
    HookedCommandProcess();
    Check(vrv::marker::orders.size()==1,"subsequent frames do not restart the same pulse");
    Reset(image);At<unsigned>(kRvaViewModeTable)=1;Host().owner=OWNER_FPS_VEHICLE;
    acceptGroundOrder=true;keys={VK_SPACE};HookedCommandProcess();
    Check(vrv::marker::orders.empty(),"the Space formation is applied by the world-0 turn, not by the capture");
#ifdef VRV_TEST_FORMATION_INPUT
    HostOrderRequest formationReq{};
    Check(PopOrderRequest(formationReq)&&formationReq.kind==HREQ_WAYPOINT_REPLACE&&
        formationReq.wpKind==WP_ATTACK&&formationReq.unitCount==1&&formationReq.units[0]==10&&
        Near(formationReq.pos.x,70)&&Near(formationReq.pos.z,90),
        "Space queues the formation Attack-move at the picked ground with the unit snapshot");
    Check(!PopOrderRequest(formationReq),"a held Space queues one formation");
    keys.clear();HookedCommandProcess();
    keys={VK_SPACE,VK_CONTROL};HookedCommandProcess();
    Check(PopOrderRequest(formationReq)&&formationReq.kind==HREQ_WAYPOINT_REPLACE&&
        formationReq.wpKind==WP_MOVE&&formationReq.groundOrder==vrv::formation::ForcedMove&&
        formationReq.unitCount==1&&formationReq.units[0]==10,
        "Ctrl+Space queues the same formation as a forced move");
    livePrefs["command.gotomode"]=1.0f;nativeOrders.clear();keys.clear();HookedCommandProcess();
    keys={VK_SPACE};HookedCommandProcess();
    Check(PopOrderRequest(formationReq)&&formationReq.kind==HREQ_WAYPOINT_REPLACE&&
        formationReq.wpKind==WP_MOVE&&formationReq.groundOrder==vrv::formation::Move,
        "Go To mode React maps plain Space to reactive formation Move");
    livePrefs["command.gotomode"]=0.0f;nativeOrders.clear();keys.clear();HookedCommandProcess();
    keys={VK_SPACE};HookedCommandProcess();
    Check(PopOrderRequest(formationReq)&&formationReq.kind==HREQ_WAYPOINT_REPLACE&&
        formationReq.wpKind==WP_MOVE&&formationReq.groundOrder==vrv::formation::ForcedMove,
        "Go To mode Forced maps plain Space to ForcedMove");
    livePrefs.erase("command.gotomode");
    // Rapid Space tap released before CommandProcess runs: WM_KEYDOWN queue still triggers formation.
    nativeOrders.clear();keys.clear();Host().groundOrderSpaceDown=false;
    Host().groundOrderSpaceQueuedAt.store(GetTickCount64(),std::memory_order_relaxed);
    Host().groundOrderSpaceCtrl.store(false,std::memory_order_relaxed);
    forceNativeOrder=true;
    HookedCommandProcess();
    Check(PopOrderRequest(formationReq)&&formationReq.kind==HREQ_WAYPOINT_REPLACE&&
        formationReq.wpKind==WP_ATTACK&&formationReq.groundOrder==vrv::formation::AttackMove,
        "queued WM_KEYDOWN Space tap triggers formation even when Space is already released");
    // Space released while panel closed (CommandProcess not called): OnBeforePlayerWasd clears groundOrderSpaceDown.
    nativeOrders.clear();Host().groundOrderSpaceDown=true;keys.clear();
    OnBeforePlayerWasd();
    Check(!Host().groundOrderSpaceDown,"releasing Space while menu is closed clears groundOrderSpaceDown");
    keys={VK_SPACE};HookedCommandProcess();
    Check(PopOrderRequest(formationReq)&&formationReq.kind==HREQ_WAYPOINT_REPLACE&&
        formationReq.wpKind==WP_ATTACK,"Space after closed-menu release triggers formation instead of single-point Go To");
    // Unkeyed native CMD_GO dispatched directly by orig(): pre/post diff still captures formation.
    nativeOrders.clear();keys.clear();Host().groundOrderSpaceDown=false;Host().groundOrder={};
    forceNativeOrder=true;
    HookedCommandProcess();
    Check(PopOrderRequest(formationReq)&&formationReq.kind==HREQ_WAYPOINT_REPLACE&&
        formationReq.wpKind==WP_ATTACK&&formationReq.unitCount==1&&formationReq.units[0]==10,
        "pre/post orig() diff captures native ground CMD_GO even without keydown edge");
#endif
#endif
    Reset(image);UiRef(0xa8987c,uiControl);
    Check(native_ui_fixture::ReadMouseOver(image)==uiControl,"actual native getter confirms independent hovered UI control layout");
    UiRef(0xa8987c,uiControl,false);
    Check(native_ui_fixture::ReadMouseOver(image)==nullptr,"actual native getter rejects an expired UI generation");
    UiRef(0xa8987c,uiRoot);
    Check(native_ui_fixture::ReadMouseOver(image)==uiRoot,"actual native getter can report the desktop root");
    UiRef(0xa8987c,nullptr);
    Check(native_ui_fixture::ReadMouseOver(image)==nullptr,"actual native getter reports no hovered UI control");
    // T-937: the stock Satellite Nav Name box is a real ICEdit with the key
    // focus while menuMode stays 0. Its typing must stay a text key: D goes
    // into the field, not into the craft command bytes or the Satellite camera,
    // and the tactical hotkeys do not fire from inside the field.
    Reset(image);
    *reinterpret_cast<unsigned*>(uiControl)=reinterpret_cast<unsigned>(image)+0x41b788;
    UiRef(0xa891bc,uiControl);
    Check(CaptureContext(image).textInputActive,"a focused native ICEdit is text input with the command menu closed");
    Check(ResolveInputOwner(CaptureContext(image))==OWNER_TEXT_INPUT,"Nav Name typing outranks the Satellite camera owner");
    keys={'D'};SetVehicleBytes(1);Frame();
    Check(VehicleBytesEqual(0),"D typed in Nav Name cannot reach the craft command bytes");
    Check(Near(At<Vec3>(kRvaFocusTarget).x,0),"D typed in Nav Name does not pan the Satellite camera");
    keys={'G'};Frame();keys.clear();Frame();
    Check(Host().reqCount==0,"G typed in Nav Name makes no tactical order");
    *reinterpret_cast<unsigned*>(uiControl)=reinterpret_cast<unsigned>(image)+0x41b000;
    Check(!CaptureContext(image).textInputActive,"a focused control that is not the native edit leaves the keys to VRV");
    *reinterpret_cast<unsigned*>(uiControl)=reinterpret_cast<unsigned>(image)+0x41b788;
    UiRef(0xa891bc,uiControl,false);
    Check(!CaptureContext(image).textInputActive,"an expired key focus generation is not text input");
    UiRef(0xa891bc,nullptr);
    Check(!CaptureContext(image).textInputActive,"no focused control is not text input");
    // T-1100: the check runs under an access-violation guard instead of
    // VirtualQuery. A live generation whose control or slot pointer cannot be
    // read is no text input, and the read does not take the game down.
    UiRef(0xa891bc,reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x10)));
    Check(!CaptureContext(image).textInputActive,"an unreadable focused control is not text input");
    UiRef(0xa891bc,uiControl);
    At<unsigned*>(0xa891bc+4)=reinterpret_cast<unsigned*>(static_cast<std::uintptr_t>(0x20));
    Check(!CaptureContext(image).textInputActive,"an unreadable generation slot is not text input");
    UiRef(0xa891bc,nullptr);
    for(int profile:{PROFILE_CLASSIC,PROFILE_WASD,PROFILE_EDGE}){
        Reset(image,profile);keys={'W'};SetVehicleBytes(1);Frame();
        Check(profile==PROFILE_CLASSIC?VehicleBytesEqual(1):VehicleBytesEqual(0),"actual WASD gate follows profile and protects the craft in both modern profiles");
        Check(profile==PROFILE_CLASSIC?Near(At<Vec3>(kRvaFocusTarget).z,0):At<Vec3>(kRvaFocusTarget).z>0,"actual camera adapter pans WASD in both modern profiles");
        Check(nativeCameraCalls==2,"native camera still executes once per update");
    }
    // SatelliteView::Update stops after an FPS switch. The pre-PlayerControl
    // callback must block the held camera keys without needing another update.
    Reset(image);keys={'W','A','S','D'};Frame();At<unsigned>(kRvaViewModeTable)=1;SetVehicleBytes(1);OnBeforePlayerWasd();
    Check(VehicleBytesEqual(0),"actual FPS-only callback blocks all WASD held across Satellite exit");
    keys.clear();OnBeforePlayerWasd();keys={'W','A','S','D'};SetVehicleBytes(1);OnBeforePlayerWasd();
    Check(VehicleBytesEqual(1),"fresh FPS movement resumes after all held camera keys are released");
    float speed[2]={};
    for(int i=0;i<2;++i){Reset(image);livePrefs["sat.panspd"]=i?200.0f:100.0f;keys={'D'};Frame();speed[i]=At<Vec3>(kRvaFocusTarget).x;}
    Check(Near(speed[1],2*speed[0]),"live pan-speed control scales actual native target");
    float accelerated[2]={};
    for(int i=0;i<2;++i){Reset(image);livePrefs["sat.accel"]=i?200.0f:0.0f;keys={'W'};for(int f=0;f<30;++f)Frame();accelerated[i]=At<Vec3>(kRvaFocusTarget).z;}
    Check(accelerated[1]>accelerated[0]*1.5f,"acceleration control changes sustained production camera movement");
    Reset(image);livePrefs["sat.smooth"]=200;keys={'W'};Frame();
    Check(nativeFocus.z>0&&nativeFocus.z<Host().camera.target.z,"smoothing feeds a lagged focus into the actual native matrix call");
    keys.clear();for(int f=0;f<120;++f)Frame();Check(Near(At<Vec3>(kRvaFocusSmooth).z,At<Vec3>(kRvaFocusTarget).z),"idle smoothing converges to the native target");
    for(int edge:{EDGE_AUTO,EDGE_OFF,EDGE_ON}){
        Reset(image);livePrefs["sat.edge"]=static_cast<float>(edge);At<int>(kRvaCursorX)=0;Frame();
        Check(edge==EDGE_OFF?Near(At<Vec3>(kRvaFocusTarget).x,0):At<Vec3>(kRvaFocusTarget).x<0,"edge auto/off/on reaches native camera");
        Check(nativeCx==1&&At<int>(kRvaCursorX)==0,"native 1px scrolling is suppressed and original cursor restored");
    }
    for(int edge:{EDGE_AUTO,EDGE_OFF,EDGE_ON}){
        Reset(image,PROFILE_CLASSIC);livePrefs["sat.edge"]=static_cast<float>(edge);At<int>(kRvaCursorX)=0;Frame();
        Check(edge==EDGE_ON?At<Vec3>(kRvaFocusTarget).x<0:Near(At<Vec3>(kRvaFocusTarget).x,0),"Classic explicit Edge On pans instead of suppressing both edge paths");
        Check(nativeCx==(edge==EDGE_AUTO?0:1),"Classic Auto keeps the native border and explicit overrides suppress it");
    }
    for(int width:{2,96}){
        Reset(image);livePrefs["sat.edge"]=EDGE_ON;livePrefs["sat.edgepx"]=static_cast<float>(width);At<int>(kRvaCursorX)=20;Frame();
        Check(width==2?Near(At<Vec3>(kRvaFocusTarget).x,0):At<Vec3>(kRvaFocusTarget).x<0,"edge-width control changes the actual active band");
    }
    for(int drag:{DRAG_OFF,DRAG_RMB,DRAG_MMB,DRAG_BOTH})for(int vk:{VK_RBUTTON,VK_MBUTTON}){
        Reset(image);livePrefs["sat.drag"]=static_cast<float>(drag);keys={vk};Frame();
        At<int>(kRvaCursorX)+=20;Frame();
        const bool enabled=drag==DRAG_BOTH||(drag==DRAG_RMB&&vk==VK_RBUTTON)||(drag==DRAG_MMB&&vk==VK_MBUTTON);
        Check(enabled?At<Vec3>(kRvaFocusTarget).x<0:Near(At<Vec3>(kRvaFocusTarget).x,0),"each drag-button mode reaches actual native camera");
        keys.clear();Frame();Check(!Host().pendingRmbClickOrder,"camera drag never becomes a stationary order");
    }
    for(int profile:{PROFILE_WASD,PROFILE_EDGE})for(int context=0;context<4;++context)for(int vk:{VK_RBUTTON,VK_MBUTTON}){
        Reset(image,profile);
        if(context==0)*reinterpret_cast<int*>(user+0x70)=0;
        if(context==1)*reinterpret_cast<float**>(user+0x7c)=nullptr;
        if(context==2)At<unsigned char*>(kRvaCurUser)=nullptr;
        if(context==3){At<unsigned char>(kRvaTerrainHitValid)=0;At<int>(kRvaSelectedCount)=0;}
        keys={vk};Frame();At<int>(kRvaCursorX)+=24;Frame();
        Check(At<Vec3>(kRvaFocusTarget).x<0,"world camera drag works without command context, target position, current user or selection");
        At<unsigned char>(kRvaCmdRClick)=1;HookedCommandProcess();
        Check(nativeR==0,"world drag consumes native press-time RMB even without an order target");
        keys.clear();Frame();HookedCommandProcess();
        Check(nativeR==0&&!Host().pendingRmbClickOrder,"target-independent camera drag never emits a release order");
    }
    for(DWORD ref:{0xa8987cU,0xa89214U,0xa88b4cU})for(int vk:{VK_RBUTTON,VK_MBUTTON}){
        Reset(image);UiRef(ref,uiControl);keys={vk};Frame();At<int>(kRvaCursorX)+=24;Frame();
        Check(Near(At<Vec3>(kRvaFocusTarget).x,0),"native hover, mouse capture and modal control retain a press over UI");
        keys.clear();Frame();HookedCommandProcess();
        Check(nativeR==0&&!Host().pendingRmbClickOrder,"UI-owned press cannot become a world order");
        UiRef(ref,nullptr);keys={vk};Frame();At<int>(kRvaCursorX)+=24;Frame();
        Check(At<Vec3>(kRvaFocusTarget).x<0,"fresh world drag resumes after native UI ownership is released");
    }
    for(bool stale:{false,true}){
        Reset(image);UiRef(0xa8987c,stale?uiControl:uiRoot,!stale);
        keys={VK_RBUTTON};Frame();At<int>(kRvaCursorX)+=24;Frame();
        Check(At<Vec3>(kRvaFocusTarget).x<0,"UI desktop root and expired weak references do not own world camera presses");
    }
    Reset(image);keys={VK_RBUTTON};Frame();keys.clear();Frame();
    Check(Host().pendingRmbClickOrder,"stationary world RMB is deferred until release");HookedCommandProcess();
    Check(nativeR==1&&Host().reqCount==1&&Host().requests[0].targetHandle==-1,"stationary RMB hands context command to the original engine once");
    Reset(image);keys={VK_RBUTTON};Frame();At<int>(kRvaCursorX)+=20;Frame();
    At<unsigned char>(kRvaCmdRClick)=1;HookedCommandProcess();
    Check(nativeR==0&&Host().reqCount==0,"actual command adapter suppresses press-time order during drag");
    keys.clear();Frame();HookedCommandProcess();Check(nativeR==0&&Host().reqCount==0,"released drag never emits an order");
    for(int invert:{0,1}){
        Reset(image);livePrefs["sat.invdrag"]=static_cast<float>(invert);keys={VK_MBUTTON};Frame();At<int>(kRvaCursorX)+=20;Frame();
        Check(invert?At<Vec3>(kRvaFocusTarget).x>0:At<Vec3>(kRvaFocusTarget).x<0,"invert drag changes actual ground direction");
    }
    float dragged[2]={};
    for(int i=0;i<2;++i){Reset(image);livePrefs["sat.dragsens"]=i?300.0f:25.0f;keys={VK_RBUTTON};Frame();At<int>(kRvaCursorX)+=20;Frame();dragged[i]=At<Vec3>(kRvaFocusTarget).x;}
    Check(Near(dragged[1],12*dragged[0]),"drag sensitivity scales the production pan by its advertised ratio");
    for(int threshold:{2,32}){
        Reset(image);livePrefs["sat.dragpx"]=static_cast<float>(threshold);keys={VK_RBUTTON};Frame();At<int>(kRvaCursorX)+=10;Frame();
        Check(threshold==2?At<Vec3>(kRvaFocusTarget).x<0:Near(At<Vec3>(kRvaFocusTarget).x,0),"drag threshold separates a camera pan from a stationary click");
        keys.clear();Frame();Check(Host().pendingRmbClickOrder==(threshold==32),"below-threshold release remains a context order");
    }
    for(int wheel:{-120,120}){
        Reset(image);Host().wheelNotchQ120.store(wheel);Frame();
        Check(wheel>0?At<float>(kRvaHeightTarget)<128:At<float>(kRvaHeightTarget)>128,"wheel changes actual camera height with the right sign");
        Check(wheel>0?At<float>(kRvaZoomTarget)>1:At<float>(kRvaZoomTarget)<1,"wheel changes actual zoom with the right sign");
        Check(Host().wheelNotchQ120.load()==0,"wheel is consumed once");
    }
    Reset(image);keys={VK_ADD};Frame();Check(At<float>(kRvaZoomTarget)>1,"keyboard zoom reaches native target");
    float zoomed[2]={};
    for(int i=0;i<2;++i){Reset(image);livePrefs["sat.zoomspd"]=i?300.0f:25.0f;Host().wheelNotchQ120.store(120);Frame();zoomed[i]=128-At<float>(kRvaHeightTarget);}
    Check(Near(zoomed[1],12*zoomed[0]),"zoom-speed control scales the production wheel step");
    Reset(image,PROFILE_CLASSIC);livePrefs["sat.edge"]=EDGE_ON;Host().wheelNotchQ120.store(120);keys={VK_ADD,'W'};Frame();
    Check(Near(At<float>(kRvaZoomTarget),1)&&Near(At<float>(kRvaHeightTarget),128)&&Near(At<Vec3>(kRvaFocusTarget).z,0),"Classic custom edges do not take ownership of native zoom or WASD");
    Reset(image);snapNative=true;Frame();Check(Near(Host().camera.target.x,500)&&Near(Host().camera.target.z,400),"native recenter is adopted after original update");
    for(int mode:{RECENTER_DBLTAP,RECENTER_HOME_SPACE,RECENTER_OFF}){
        Reset(image);livePrefs["sat.recenter"]=static_cast<float>(mode);At<int>(kRvaSelectedCount)=0;Press(VK_SPACE);
        Check(mode==RECENTER_HOME_SPACE?Near(At<Vec3>(kRvaFocusTarget).x,300):Near(At<Vec3>(kRvaFocusTarget).x,0),"Space recenter follows the selected mode");
        Press(VK_HOME);Check(Near(At<Vec3>(kRvaFocusTarget).x,300),"explicit Home remains available in every modern recenter mode");
    }
    Reset(image);livePrefs["sat.recenter"]=RECENTER_HOME_SPACE;At<int>(kRvaCommandMenuMode)=1;Press(VK_SPACE);
    Check(Near(At<Vec3>(kRvaFocusTarget).x,0),"command menu retains Space priority");
    for(int grid:{GRID_AUTO,GRID_QEFXZG,GRID_STOCK})for(int profile:{PROFILE_CLASSIC,PROFILE_WASD,PROFILE_EDGE}){
        Reset(image,profile);livePrefs["sat.grid"]=static_cast<float>(grid);Press('G');
        const bool enabled=profile!=PROFILE_CLASSIC&&(grid==GRID_QEFXZG||(grid==GRID_AUTO&&profile==PROFILE_WASD));
        Check(Host().reqCount==(enabled?1:0),"actual hotkey dispatch follows grid/profile matrix");
        if(enabled)Check(Host().requests[0].kind==HREQ_WAYPOINT_REPLACE&&Near(Host().requests[0].pos.x,70),"grid move preserves native world hit and queue mode");
    }
    const int orderKeys[]={'G','Z','Q','E','F','X',VK_BACK};
    for(int vk:orderKeys){
        Reset(image);At<int>(kRvaPointedHandle)=vk=='Q'?20:11;Press(vk);
        Check(Host().reqCount==1&&Host().requests[0].units[0]==10,"every tactical order is dispatched for the actual selected unit");
        const auto &req=Host().requests[0];
        if(vk=='Z')Check(req.kind==HREQ_WAYPOINT_APPEND&&req.wpKind==WP_PATROL,"patrol always queues");
        if(vk=='Q')Check(req.wpKind==WP_ATTACK&&req.targetHandle==20,"attack preserves enemy target");
        if(vk=='E')Check(req.wpKind==WP_FOLLOW&&req.targetHandle==11,"follow preserves allied target");
        if(vk=='F')Check(req.wpKind==WP_DEFEND&&req.targetHandle==11,"defend preserves allied target");
        if(vk=='X')Check(req.kind==HREQ_QUEUE_CLEAR_STOP,"stop clears the queue");
        if(vk==VK_BACK)Check(req.kind==HREQ_QUEUE_POP_TAIL,"Backspace pops queue tail");
    }
    Reset(image);At<int>(kRvaPointedHandle)=10;Press('T');
    Check(At<int>(kRvaSelectedCount)==2,"T selects nearby same-type owned craft through the native boundary");
    Reset(image);keys={VK_CONTROL,'1'};Frame();keys.clear();Frame();At<int>(kRvaSelectedUnits)=12;Press('1');
    Check(At<int>(kRvaSelectedUnits)==10,"Ctrl+digit assigns and a fresh digit recalls the actual selected units");
    Press('1');Check(Near(At<Vec3>(kRvaFocusTarget).x,20)&&Near(At<Vec3>(kRvaFocusTarget).z,30),"double-tap group recenter reaches the native focus");
    for(int profile:{PROFILE_CLASSIC,PROFILE_WASD,PROFILE_EDGE})for(int modifier:{VK_SHIFT,VK_MENU}){
        Reset(image,profile);At<int>(kRvaPointedHandle)=20;keys={VK_RBUTTON,modifier};Frame();
        At<unsigned char>(kRvaCmdRClick)=1;
        if(profile!=PROFILE_CLASSIC){HookedCommandProcess();keys={modifier};Frame();}
        HookedCommandProcess();
        Check(Host().reqCount==1&&Host().requests[0].kind==HREQ_WAYPOINT_APPEND&&nativeR==0,"Shift/Alt RMB queues through the actual command adapter in every profile");
        Check(Host().requests[0].wpKind==(modifier==VK_MENU?WP_PATROL:WP_ATTACK),"Alt patrol and Shift enemy attack retain their distinct order types");
    }
    for(int profile:{PROFILE_CLASSIC,PROFILE_WASD,PROFILE_EDGE}){
        Reset(image,profile);keys={VK_SHIFT,VK_LBUTTON};Frame();
        At<unsigned char>(kRvaCmdLClick)=1;HookedCommandProcess();keys={VK_SHIFT};HookedCommandProcess();
        Check(Host().reqCount==1&&Host().requests[0].kind==HREQ_WAYPOINT_APPEND&&nativeL==0,"Shift LMB appends a world waypoint without native deselection in every profile");
        const auto &req=Host().requests[0];
        Check(req.wpKind==WP_MOVE&&Near(req.pos.x,70)&&Near(req.pos.z,90)&&req.unitCount==1&&req.units[0]==10,"Shift LMB snapshots the selected group and aimed ground");
        At<Vec3>(kRvaTerrainHitPos)={120,0,130};keys={VK_SHIFT,VK_LBUTTON};
        At<unsigned char>(kRvaCmdLClick)=1;HookedCommandProcess();keys={VK_SHIFT};HookedCommandProcess();
        Check(Host().reqCount==2&&Near(Host().requests[1].pos.x,120)&&At<int>(kRvaSelectedUnits)==10,"successive Shift LMB points preserve queue order and selection");
        Reset(image,profile);At<int>(kRvaPointedHandle)=20;keys={VK_SHIFT,VK_LBUTTON};Frame();
        At<unsigned char>(kRvaCmdLClick)=1;HookedCommandProcess();keys={VK_SHIFT};HookedCommandProcess();
        Check(Host().reqCount==1&&Host().requests[0].wpKind==WP_ATTACK&&Host().requests[0].targetHandle==20,"Shift LMB enemy preserves an attack waypoint");
        // T-643: an earlier click left the native box start behind. The
        // consumed Shift press must not let the hold span from there.
        for(int jitter:{0,3,6}){
            Reset(image,profile);At<float>(kBoxStartX)=120;At<float>(kBoxStartY)=80;keys={VK_SHIFT,VK_LBUTTON};Frame();
            At<unsigned char>(kRvaCmdLClick)=1;HookedCommandProcess();
            Check(At<float>(kBoxStartX)<0,"a consumed Shift press closes the native box over a stale start");
            At<int>(kRvaCursorX)+=jitter;At<int>(kRvaCursorY)-=jitter;HookedCommandProcess();
            Check(At<float>(kBoxStartX)<0&&Host().reqCount==0,"a Shift press held within the drag threshold keeps the box closed and waits");
            keys={VK_SHIFT};HookedCommandProcess();
            Check(Host().reqCount==1&&Near(Host().requests[0].pos.x,70)&&At<int>(kRvaSelectedUnits)==10,"a jittered Shift click queues its pressed ground on release");
        }
        Reset(image,profile);keys={VK_SHIFT,VK_LBUTTON};Frame();
        At<unsigned char>(kRvaCmdLClick)=1;HookedCommandProcess();
        At<int>(kRvaCursorX)+=7;HookedCommandProcess();
        Check(Near(At<float>(kBoxStartX),400)&&Near(At<float>(kBoxStartY),300),"a Shift drag past the threshold becomes the native box from the press point");
        keys={VK_SHIFT};HookedCommandProcess();
        Check(Host().reqCount==0,"a Shift box never also queues a waypoint");
        Reset(image,profile);At<int>(kRvaPointedHandle)=11;keys={VK_SHIFT,VK_LBUTTON};Frame();
        At<unsigned char>(kRvaCmdLClick)=1;HookedCommandProcess();
        Check(Host().reqCount==0&&(profile==PROFILE_CLASSIC?nativeL==1:At<int>(kRvaSelectedCount)==2),"Shift LMB own craft retains the selection gesture");
        for(int boundary=0;boundary<5;++boundary){
            Reset(image,profile);keys={VK_SHIFT,VK_LBUTTON};Frame();
            if(boundary==0)At<unsigned char>(kRvaDragBoxActive)=1;
            if(boundary==1)UiRef(0xa8987c,uiControl);
            if(boundary==2){controls={"VrvGamePrefs"};Frame();}
            if(boundary==3)At<int>(kRvaSelectedCount)=0;
            if(boundary==4){At<unsigned>(kRvaViewModeTable)=1;OnBeforePlayerWasd();}
            At<unsigned char>(kRvaCmdLClick)=1;HookedCommandProcess();
            Check(Host().reqCount==0&&nativeL==1,"drag box, UI, modal, empty selection and FPS never emit Shift LMB waypoints");
        }
    }
    // T-616 in-game facts: the terrain pick reads invalid on the turn the
    // button goes down; the hovered ground at the same pixel stands in.
    {
        Reset(image,PROFILE_WASD);*reinterpret_cast<float**>(user+0x7c)=nullptr;
        keys={VK_SHIFT};Frame();HookedCommandProcess();
        keys={VK_SHIFT,VK_LBUTTON};Frame();
        At<unsigned char>(kRvaTerrainHitValid)=0;At<unsigned char>(kRvaCmdLClick)=1;HookedCommandProcess();
        keys={VK_SHIFT};HookedCommandProcess();
        Check(Host().reqCount==1&&Host().requests[0].kind==HREQ_WAYPOINT_APPEND&&Near(Host().requests[0].pos.x,70)&&Near(Host().requests[0].pos.z,90)&&nativeL==0,
            "Shift LMB on the click turn uses the hovered ground when the engine pick reads invalid");
        Reset(image,PROFILE_WASD);*reinterpret_cast<float**>(user+0x7c)=nullptr;
        keys={VK_SHIFT};Frame();HookedCommandProcess();
        At<int>(kRvaCursorX)+=40;keys={VK_SHIFT,VK_LBUTTON};Frame();
        At<unsigned char>(kRvaTerrainHitValid)=0;At<unsigned char>(kRvaCmdLClick)=1;HookedCommandProcess();
        Check(Host().reqCount==0&&nativeL==1,"a moved cursor never reuses the old hovered ground");
        Reset(image,PROFILE_WASD);*reinterpret_cast<float**>(user+0x7c)=nullptr;
        keys={VK_SHIFT};Frame();HookedCommandProcess();
        timeNow+=1.0;keys={VK_SHIFT,VK_LBUTTON};Frame();
        At<unsigned char>(kRvaTerrainHitValid)=0;At<unsigned char>(kRvaCmdLClick)=1;HookedCommandProcess();
        Check(Host().reqCount==0&&nativeL==1,"a stale hovered ground is not reused");
    }
    // T-643: the engine deselects ordered units; modern Satellite keeps them.
    for(int profile:{PROFILE_CLASSIC,PROFILE_WASD,PROFILE_EDGE}){
        Reset(image,profile);deselectOnOrder=true;At<int>(kRvaSelectedCount)=2;At<int>(kRvaSelectedUnits+4)=11;
        if(profile==PROFILE_CLASSIC){At<unsigned char>(kRvaCmdRClick)=1;HookedCommandProcess();}
        else{keys={VK_RBUTTON};Frame();keys.clear();Frame();HookedCommandProcess();}
        Check(nativeR==1,"the stationary RMB reaches the engine");
        Check(At<int>(kRvaSelectedCount)==0,"the native Satellite RMB (command Cancel) still deselects in every profile");
        Reset(image,profile);deselectOnOrder=true;At<unsigned char>(kRvaCmdLClick)=1;HookedCommandProcess();
        Check(nativeL==1&&(profile==PROFILE_CLASSIC?At<int>(kRvaSelectedCount)==0:IsSelected(10)),"a world LMB order keeps its unit in modern profiles");
    }
    Reset(image);At<unsigned char>(kRvaCmdLClick)=1;HookedCommandProcess();At<unsigned char>(kRvaCmdLClick)=0;
    At<int>(kRvaSelectedCount)=0;timeNow+=0.1;HookedCommandProcess();
    Check(IsSelected(10),"a deselect the engine makes a turn later is put back within the window");
    Reset(image);At<unsigned char>(kRvaCmdLClick)=1;HookedCommandProcess();At<unsigned char>(kRvaCmdLClick)=0;
    At<int>(kRvaSelectedCount)=0;timeNow+=1.0;HookedCommandProcess();
    Check(At<int>(kRvaSelectedCount)==0,"a deselect after the window stays");
    Reset(image);At<unsigned char>(kRvaCmdLClick)=1;HookedCommandProcess();At<unsigned char>(kRvaCmdLClick)=0;
    keys={VK_TAB};At<int>(kRvaSelectedCount)=0;HookedCommandProcess();
    Check(At<int>(kRvaSelectedCount)==0,"Tab closes the selection on purpose");
    Reset(image);At<unsigned char>(kRvaCmdLClick)=1;HookedCommandProcess();At<unsigned char>(kRvaCmdLClick)=0;
    deselectOnOrder=true;keys={VK_RBUTTON};Frame();keys.clear();Frame();HookedCommandProcess();
    Check(nativeR==1&&At<int>(kRvaSelectedCount)==0,"RMB Cancel right after an armed order still deselects");
    Reset(image);deselectOnOrder=true;At<unsigned char>(kRvaDragBoxActive)=1;At<unsigned char>(kRvaCmdLClick)=1;HookedCommandProcess();
    Check(At<int>(kRvaSelectedCount)==0,"a native selection box replaces the selection on purpose");
    Reset(image);At<unsigned char>(kRvaCmdLClick)=1;HookedCommandProcess();At<unsigned char>(kRvaCmdLClick)=0;
    At<int>(kRvaSelectedUnits)=12;HookedCommandProcess();At<int>(kRvaSelectedCount)=0;HookedCommandProcess();
    Check(At<int>(kRvaSelectedCount)==0,"a different selection disarms the keeper");
    Reset(image);deselectOnOrder=true;UiRef(0xa8987c,uiControl);At<unsigned char>(kRvaCmdLClick)=1;HookedCommandProcess();
    Check(At<int>(kRvaSelectedCount)==0,"a click on the interface is not a world order");
    Reset(image);keys={VK_SPACE};HookedCommandProcess();keys.clear();At<int>(kRvaSelectedCount)=0;HookedCommandProcess();
    Check(IsSelected(10),"a Space order keeps its unit");
    Reset(image);At<int>(kRvaCommandMenuMode)=0x18;keys={'4'};HookedCommandProcess();keys.clear();At<int>(kRvaSelectedCount)=0;HookedCommandProcess();
    Check(IsSelected(10),"a command-menu digit order keeps its unit");
    // The explicit local setting applies in every camera profile and FPS.
    for(bool satellite:{false,true}) for(bool keep:{false,true}) {
        Reset(image);livePrefs["command.keepopen"]=keep?1.f:0.f;
        if(!satellite) {At<unsigned>(kRvaViewModeTable)=1;OnBeforePlayerWasd();}
        At<int>(kRvaCommandMenuMode)=1;deselectOnOrder=true;
        At<unsigned char>(kRvaCmdLClick)=1;HookedCommandProcess();
        Check(IsSelected(10)==keep,"Go To retains or closes the command selection according to the local setting in FPS and Satellite");
    }
    for(bool keepMenu:{false,true}) {
        Reset(image);livePrefs["command.keepopen"]=keepMenu?1.f:0.f;
        KeepProductionSelection();At<int>(kRvaSelectedCount)=0;HookedCommandProcess();
        Check(IsSelected(10),"background production restores its command selection independently of the after-order menu preference");
        Reset(image);KeepProductionSelection();keys={VK_TAB};At<int>(kRvaSelectedCount)=0;HookedCommandProcess();
        Check(At<int>(kRvaSelectedCount)==0,"Tab cancels background-production selection restoration");
        Reset(image);KeepProductionSelection();vrv::input::NativeContextChanged();At<int>(kRvaSelectedCount)=0;HookedCommandProcess();
        Check(At<int>(kRvaSelectedCount)==0,"a later manual command invalidates the production UI snapshot");
    }
    Reset(image);At<int>(kRvaSelectedCount)=40;
    for(int i=0;i<40;++i) {objects[100+i]={1,{0,0,0},"ivtank"};At<int>(kRvaSelectedUnits+i*4)=100+i;}
    KeepProductionSelection();At<int>(kRvaSelectedCount)=0;HookedCommandProcess();
    Check(At<int>(kRvaSelectedCount)==40&&IsSelected(139),"background production preserves a large multi-squad selection without truncating to ten units");
    // T-671: a visible row on 4 keeps the key in Satellite; Hold, no row and a hidden row with stale text leave.
    const auto press4=[&](const char *row,bool rowShown){
        Reset(image);Host().comBunkerKey4Enabled.store(true);Host().comBunkerTogglePending.store(false);panelRow4=row;At<int>(kRvaCommandMenuMode)=1;
        controls={"|CommandPanel"};if(rowShown)controls.insert("|CommandPanel.Command4");
        Press('4');controls.clear();At<int>(kRvaCommandMenuMode)=0;panelRow4.clear();
        const bool left=Host().comBunkerTogglePending.exchange(false);Host().comBunkerKey4Enabled.store(false);return left;};
    Check(!press4("Armory",true),"Armory on 4 of the Build page stays in the view");
    Check(!press4("Upgrade",true),"Upgrade on 4 stays in the view");
    Check(!press4("Hold",true),"Hold on 4 stays in Satellite and reaches the unit command");
    Check(press4("Armory",false),"a hidden row with stale text does not hold the view");
    Check(press4("",true),"an empty row does not hold the view");
    Reset(image);keys={'4'};HookedCommandProcess();keys.clear();At<int>(kRvaSelectedCount)=0;HookedCommandProcess();
    Check(At<int>(kRvaSelectedCount)==0,"a digit with the menu closed is not an order");
    Reset(image);At<unsigned char>(kRvaCmdLClick)=1;HookedCommandProcess();At<unsigned char>(kRvaCmdLClick)=0;objects.erase(10);
    At<int>(kRvaSelectedCount)=0;HookedCommandProcess();
    Check(At<int>(kRvaSelectedCount)==0,"a unit lost after its order is not selected again");
    for(bool person:{false,true}){
        Reset(image);At<unsigned>(kRvaViewModeTable)=1;objects.at(1).person=person;OnBeforePlayerWasd();keys={'4'};OnBeforePlayerWasd();
        Check(Host().fpsKey4Press.exchange(false),"bare FPS key 4 reaches the world-turn request for both pilot and vehicle");
        OnBeforePlayerWasd();Check(!Host().fpsKey4Press.load(),"held FPS key 4 does not repeat");
        keys.clear();OnBeforePlayerWasd();keys={VK_CONTROL,'4'};OnBeforePlayerWasd();Check(!Host().fpsKey4Press.load(),"modified FPS key 4 stays native");
        keys.clear();OnBeforePlayerWasd();At<int>(kRvaCommandMenuMode)=1;keys={'4'};OnBeforePlayerWasd();Check(!Host().fpsKey4Press.load(),"active command panel retains digit 4");
    }
    for(bool person:{false,true}){
        Reset(image);At<unsigned>(kRvaViewModeTable)=1;objects.at(1).person=person;OnBeforePlayerWasd();
        controls={"|CommandPanel"};keys={'4'};OnBeforePlayerWasd();
        Check(CommandPanelOpen(),"world-turn guard sees a visible native producer panel with mode zero");
        Check(!Host().fpsKey4Press.load(),"native visible build/command4 stays native without any dispatcher witness");
        Host().fpsKey4Press.store(true);OnBeforePlayerWasd();
        Check(!Host().fpsKey4Press.load(),"opening a visible native menu cancels a pending field4 request");
        controls.clear();OnBeforePlayerWasd();
        Check(!Host().fpsKey4Press.load(),"closing the native menu while holding4 cannot synthesize a field entry");
        keys.clear();OnBeforePlayerWasd();keys={'4'};OnBeforePlayerWasd();
        Check(Host().fpsKey4Press.exchange(false),"released then freshly pressed field4 still enters after native menu closure");
    }
    Reset(image);At<unsigned>(kRvaViewModeTable)=1;OnBeforePlayerWasd();
    Check(!vrv::input::QueueKey(4),"native producer row4 is observed without a custom row taking its command");
    keys={'4'};At<int>(kRvaCommandMenuMode)=0;OnBeforePlayerWasd();
    Check(!Host().fpsKey4Press.load(),"native producer4 that closed its menu cannot also become a field Satellite press");
    OnBeforePlayerWasd();Check(!Host().fpsKey4Press.load(),"holding native4 across menu closure stays native");
    Host().fpsKey4Press.store(true);OnBeforePlayerWasd();
    Check(!Host().fpsKey4Press.load(),"native4 ownership cancels an already pending field request");
    vrv::input::NativeSeenKeys()|=vrv::input::KEY6;
    keys.clear();OnBeforePlayerWasd();
    Check((vrv::input::NativeSeenKeys()&vrv::input::KEY4)==0&&(vrv::input::NativeSeenKeys()&vrv::input::KEY6)!=0,"release retires only native4 ownership");
    keys={'4'};OnBeforePlayerWasd();
    Check(Host().fpsKey4Press.exchange(false),"fresh field4 enters normally after releasing the native menu press");
    for(const char *root:{"VrvGamePrefs","VrvHitEditor","VrvAnnouncer","VrvKillfeedSettings"}){
        Reset(image);controls={root};keys={'W','G',VK_RBUTTON};Host().wheelNotchQ120.store(120);Frame();
        Check(Host().owner==OWNER_MODAL_MENU&&Host().reqCount==0&&Near(At<Vec3>(kRvaFocusTarget).z,0),"settings root stops actual camera and order adapters");
        Check(Host().wheelNotchQ120.load()==0,"modal entry discards pending camera wheel");
        controls.clear();Frame();Check(Host().reqCount==0&&Near(At<Vec3>(kRvaFocusTarget).z,0),"held keys cannot restart camera or orders when panel closes");
        keys.clear();Frame();Press('G');Check(Host().reqCount==1,"fresh order works after modal release");
    }
    Reset(image);keys={'W'};Frame();focused=false;Frame();const Vector stopped=At<Vec3>(kRvaFocusTarget);
    focused=true;Frame();Check(Near(At<Vec3>(kRvaFocusTarget).z,stopped.z),"focus return does not replay a held movement key");
    Reset(image);keys={VK_RBUTTON};Frame();At<int>(kRvaCursorX)+=20;Frame();
    controls={"VrvGamePrefs"};keys.clear();Frame();controls.clear();Frame();
    const float beforeNewDrag=At<Vec3>(kRvaFocusTarget).x;
    keys={VK_RBUTTON};Frame();At<int>(kRvaCursorX)+=20;Frame();
    Check(At<Vec3>(kRvaFocusTarget).x<beforeNewDrag,"fresh drag works after an active drag is released inside a modal panel");
    Reset(image);keys={VK_RBUTTON};Frame();keys.clear();Frame();Check(Host().pendingRmbClickOrder,"stationary release arms a command before modal entry");
    controls={"VrvGamePrefs"};Frame();controls.clear();Frame();HookedCommandProcess();
    Check(nativeR==0&&Host().reqCount==0,"modal entry discards a deferred world click instead of replaying it after close");
    Reset(image);keys={VK_RBUTTON};Frame();keys.clear();Frame();
    At<unsigned>(kRvaViewModeTable)=1;OnBeforePlayerWasd();At<unsigned>(kRvaViewModeTable)=4;Frame();HookedCommandProcess();
    Check(nativeR==0&&Host().reqCount==0,"FPS-only transition retires a deferred world click before the next Satellite visit");
    Reset(image,PROFILE_CLASSIC);livePrefs["sat.edge"]=EDGE_ON;smallNativePan=true;Frame();
    Check(Near(At<Vec3>(kRvaFocusTarget).x,0.25f)&&Near(Host().camera.target.x,0.25f),"Classic custom edges preserve even a small native keyboard pan");
    Reset(image);WaypointPlanner planner;const int unit=10;const Vec3 unitPosition=objects.at(unit).pos;
    Check(planner.EnqueueGroup(&unit,&unitPosition,1,1,WP_MOVE,{70,0,90},0,true)==1,"production waypoint planner accepts the renderer's source queue");
    PublishOverlayState(planner,1);Check(Host().overlayCount==1,"production overlay publisher copies the local queue");
    vrv::marker::markerImage=image;vrv::marker::whiteSprite=0;
    At<int>(0xa8b2ecc)=1;At<int>(0xa8b5ed0)=7;
    for(DWORD offset:{4u,12u,20u,28u})At<float>(0xa8b5ed0+offset)=0.5f;
    At<unsigned>(0xa8b5ed0+44)=0;
    for(int visible:{0,1}){
        livePrefs["sat.qpath"]=static_cast<float>(visible);vrv::marker::submitted.clear();RenderWaypointOverlays();
        Check(vrv::marker::submitted.empty()==(visible==0),"saved queue-path control gates the actual renderer");
    }
    int vertices=0,indices=0,ribbonVerts=0,markerVerts=0;
    for(const auto &mesh:vrv::marker::submitted){
        vertices+=mesh.vertexCount;indices+=mesh.indexCount;
        Check(mesh.vertexCount>0&&mesh.indexCount>0&&mesh.indexCount%3==0,"submitted path mesh contains complete triangles");
        for(int i=0;i<mesh.vertexCount;++i){
            const auto &v=mesh.vertices[i];
            const float floor=TerrainFindFloor(v.x,v.z);
            Check(std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z)&&v.y>=floor+0.25f,"actual path and marker vertices stay finite above terrain");
            if(Near(v.y,floor+0.30f)) ++ribbonVerts; else ++markerVerts;
        }
        for(int i=0;i<mesh.indexCount;++i)Check(mesh.indices[i]<mesh.vertexCount,"every submitted path index addresses a real vertex");
    }
    Check(ribbonVerts>=4&&markerVerts>=4&&vertices>4&&indices>6,"actual renderer emits connecting ribbons as well as the 3D Go To destination marker");
    At<unsigned>(kRvaViewModeTable)=1;At<int>(kRvaSelectedCount)=0;vrv::marker::submitted.clear();RenderWaypointOverlays();
    Check(vrv::marker::submitted.empty(),"FPS does not expose paths of unselected units");
    At<unsigned>(kRvaViewModeTable)=4;RenderWaypointOverlays();Check(!vrv::marker::submitted.empty(),"Satellite shows the local team's unselected queued unit path");
    PublishOverlayState(planner,2);vrv::marker::submitted.clear();RenderWaypointOverlays();Check(vrv::marker::submitted.empty(),"overlay publication filters the opposing team's queue");
    PublishOverlayState(planner,1);objects.erase(unit);RenderWaypointOverlays();Check(vrv::marker::submitted.empty(),"dead or removed units do not leave queue geometry");
#ifdef VRV_TEST_FORMATION_INPUT
    Reset(image);
    At<unsigned>(kRvaViewModeTable)=1;
    At<int>(0xa8b2ecc)=1;At<int>(0xa8b5ed0)=7;
    for(DWORD offset:{4u,12u,20u,28u})At<float>(0xa8b5ed0+offset)=0.5f;
    const auto hasColor=[](float r,float g,float b){
        for(const auto& mesh:vrv::marker::submitted) for(int i=0;i<mesh.vertexCount;++i) {
            const auto& v=mesh.vertices[i];
            if(Near(v.r,r)&&Near(v.g,g)&&Near(v.b,b)) return true;
        }
        return false;
    };
    WaypointPlanner direct;
    Check(direct.EnqueueGroup(&unit,nullptr,1,1,WP_FORMATION_MOVE,{70,0,90},0,false)==1,"formation visual uses a committed seat");
    nativeOrders[11]={CMD_ATTACK,20,{}};
    nativeOrders[12]={CMD_FOLLOW,10,{}};
    nativeOrders[20]={CMD_ATTACK,10,{}};
    objects[30]={0,{60,0,55},"pool"};
    nativeOrders[10]={CMD_DEPLOY,30,{}};
    const PoolOrderCue claims[]={{10,30},{20,10}};
    PublishPoolOrders(claims,2);
    PublishOverlayState(direct,1);
    Check(Host().orderCues.size()==6,"opposing attacks never enter the attack-cue list and claimed pools highlight their scavenger");
    const auto overlayPath=[&](UnitRole role,float x,float z) {
        for(int i=0;i<Host().overlayCount;++i) {
            const auto &u=Host().overlayPaths[i];
            if(u.role==role&&u.count==1&&Near(u.nodes[0].pos.x,x)&&Near(u.nodes[0].pos.z,z)) return true;
        }
        return false;
    };
    Check(overlayPath(UNIT_SCAVENGER,60,55),"a claimed pool publishes the scavenger's own route to it");
    objects[31]={1,{20,0,20},"ivcons",false,"CLASS_CONSTRUCTIONRIG"};
    nativeOrders[31]={CMD_BUILD,0,{50,0,50}};
    PublishOverlayState(direct,1);
    Check(overlayPath(UNIT_UTILITY,50,50),"a builder's build site publishes its route");
    objects[32]={1,{80,0,85},"ibgtow",false,"CLASS_BUILDING"};
    nativeOrders[31]={CMD_UPGRADE,32,{}};
    PublishOverlayState(direct,1);
    Check(overlayPath(UNIT_UTILITY,80,85),"a builder's upgrade target publishes its route");
    livePrefs["path.buildpaths"]=0;
    PublishOverlayState(direct,1);
    Check(!overlayPath(UNIT_UTILITY,80,85),"the Build targets switch hides the builder's upgrade site");
    livePrefs.erase("path.buildpaths");
    // Explicit Form > Formation marks (with 3DMark Off) draws committed formation seats in their own green.
    livePrefs["rroute.goto3d"] = 0;
    livePrefs["formation.places"] = 1;
    vrv::marker::submitted.clear();
    RenderWaypointOverlays();
    Check(hasColor(0.20f,1.0f,0.30f)&&hasColor(1.0f,0.08f,0.06f)&&hasColor(1.0f,0.83f,0.22f)&&hasColor(1.0f,0.86f,0.28f),
          "committed places, allied attack targets, reserved pools and their scavengers have distinct colors");
    // With 3DMark On, no duplicate flat formation square is emitted underneath the 3D Go To marker.
    livePrefs["rroute.goto3d"] = 1;
    vrv::marker::submitted.clear();
    RenderWaypointOverlays();
    Check(!hasColor(0.20f,1.0f,0.30f),"3D Go To marker suppresses duplicate flat formation.places pad underneath");
    // Default (formation.places Off) + 3DMark Off + Line end Off: ALL formation units obey Line end Off.
    livePrefs.erase("formation.places");
    livePrefs["rroute.goto3d"] = 0;
    livePrefs["path.end"] = 0;
    livePrefs["path.rings"] = 0;
    vrv::marker::submitted.clear();
    RenderWaypointOverlays();
    Check(!hasColor(0.20f,1.0f,0.30f),"formation units obey Paths > Line end = Off with no leftover formation squares");
    livePrefs.erase("rroute.goto3d");
    livePrefs.erase("path.end");
    livePrefs.erase("path.rings");
    vrv::marker::submitted.clear();
    RenderWaypointOverlays();
    Check(!hasColor(0.24f,0.92f,1.0f),"an unselected follower does not mark its target");
    At<int>(kRvaSelectedUnits)=12;
    vrv::marker::submitted.clear();
    RenderWaypointOverlays();
    Check(hasColor(0.24f,0.92f,1.0f),"selecting a follower highlights its target without a Follow path");
    nativeOrders[31]={CMD_DEPLOY,32,{}};
    PublishOverlayState(direct,1);
    Check(overlayPath(UNIT_UTILITY,80,85),"a targeted builder deployment publishes the actual target");
    objects.erase(32);
    PublishOverlayState(direct,1);
    Check(!std::any_of(Host().overlayPaths,Host().overlayPaths+Host().overlayCount,
        [](const OverlayUnitPath& path){return path.unit==31;}) &&
        !std::any_of(Host().orderCues.begin(),Host().orderCues.end(),
        [](const OrderCue& cue){return cue.unit==31;}),
        "a deleted builder target leaves no route or ring at a stale position");
    objects[10].cls="CLASS_SCAVENGER";
    nativeOrders[10]={CMD_GO,0,{110,0,120}};
    objects.erase(30);
    PublishOverlayState(WaypointPlanner{},1);
    Check(overlayPath(UNIT_SCAVENGER,110,120) &&
        !std::any_of(Host().orderCues.begin(),Host().orderCues.end(),
        [](const OrderCue& cue){return cue.kind==OrderCue::Pool && cue.unit==10;}),
        "a removed pool cannot hide the scavenger's new ground route or retain its pool ring");
    // Negative BZCC handles (signed int32 with high tag bit set) must work identically
    // to positive handles for group routes, native CMD_FORMATION wingmen, and dual builders.
    Reset(image);
    At<unsigned>(kRvaViewModeTable)=4;
    At<int>(0xa8b2ecc)=1;At<int>(0xa8b5ed0)=7;
    for(DWORD offset:{4u,12u,20u,28u})At<float>(0xa8b5ed0+offset)=0.5f;
    const int grpUnits[4]={-588245465,-1413471552,946875097,-1811926902};
    const Vec3 grpPos[4]={{10,0,10},{20,0,10},{30,0,10},{40,0,10}};
    for(int i=0;i<4;++i) objects[grpUnits[i]]={1,grpPos[i],"fvscav_vsr",false,"CLASS_SCAVENGER"};
    WaypointPlanner negPlanner;
    Check(negPlanner.EnqueueGroup(grpUnits,grpPos,4,1,WP_FORMATION_MOVE,{120,0,160},0,false)==4,
          "WaypointPlanner accepts negative and positive unit handles across an entire group");
    PublishOverlayState(negPlanner,1);
    Check(Host().overlayCount==4,"PublishOverlayState emits overlay routes for all 4 group units including negative handles");
    vrv::marker::submitted.clear();
    vrv::radarroutes::Clear();
    RenderWaypointOverlays();
    vrv::radarroutes::Snapshot snap{};
    vrv::radarroutes::Copy(snap);
    Check(snap.count==4,"RenderWaypointOverlays publishes radar routes for all 4 group units including negative handles");
    // Native CMD_FORMATION wingman (negative handle) following a CMD_GO leader:
    Reset(image);
    At<unsigned>(kRvaViewModeTable)=4;
    At<int>(0xa8b2ecc)=1;At<int>(0xa8b5ed0)=7;
    for(DWORD offset:{4u,12u,20u,28u})At<float>(0xa8b5ed0+offset)=0.5f;
    objects[-7001]={1,{10,0,10},"fvtank",false,"CLASS_WINGMAN"};
    objects[-7002]={1,{25,0,10},"fvtank",false,"CLASS_WINGMAN"};
    nativeOrders[-7001]={CMD_GO,0,{150,0,180}};
    nativeOrders[-7002]={CMD_FORMATION,-7001,{-15,0,0}};
    WaypointPlanner emptyPlanner;
    PublishOverlayState(emptyPlanner,1);
    Check(Host().overlayCount==2,"native CMD_FORMATION wingman shares its CMD_GO leader's route line");
    vrv::radarroutes::Clear();
    RenderWaypointOverlays();
    vrv::radarroutes::Copy(snap);
    Check(snap.count==2,"both leader and CMD_FORMATION wingman publish radar route lines");
    // Dual builders: one positive handle and one negative handle, both ordered to build.
    Reset(image);
    At<unsigned>(kRvaViewModeTable)=4;
    At<int>(0xa8b2ecc)=1;At<int>(0xa8b5ed0)=7;
    for(DWORD offset:{4u,12u,20u,28u})At<float>(0xa8b5ed0+offset)=0.5f;
    objects[4001]={1,{10,0,10},"fvcons_vsr",false,"CLASS_CONSTRUCTIONRIG"};
    objects[-4002]={1,{20,0,10},"fvcons_vsr",false,"CLASS_CONSTRUCTIONRIG"};
    nativeOrders[4001]={CMD_BUILD,0,{80,0,60}};
    nativeOrders[-4002]={CMD_BUILD,0,{110,0,90}};
    PublishOverlayState(emptyPlanner,1);
    Check(Host().overlayCount==2,"both positive-handle and negative-handle builders publish build-site routes");
    vrv::radarroutes::Clear();
    RenderWaypointOverlays();
    vrv::radarroutes::Copy(snap);
    Check(snap.count==2,"both builders render and publish build-site routes regardless of handle sign");
#endif
    // T-1068 P0-01: Differential per-route consumer-demand verification across
    // all ground/Satellite/radar/cockpit modes, ForceAlways role exceptions,
    // unselected direct-order paths, builders and scavengers.
    Reset(image);
    {
        int diffCases = 0;
        for (int show : {0, 1, 2}) {
            for (int rShow : {0, 1, 2, 3}) {
                for (bool mapOn : {false, true}) {
                    for (bool cockOn : {false, true}) {
                        for (int unpicked : {0, 100}) {
                            for (bool sat : {false, true}) {
                                for (bool directPaths : {false, true}) {
                                    for (bool queuePaths : {false, true}) {
                                        PathLook lk{};
                                        lk.show = show;
                                        vrv::radarroutes::Settings rs{};
                                        rs.showMode = rShow;
                                        rs.mapOn = mapOn;
                                        rs.cockpitOn = cockOn;
                                        rs.unpickedPct = unpicked;
                                        RouteDemand d{ lk, rs, directPaths, queuePaths, sat };
                                        bool anyUns = false, anySel = false;
                                        for (int kindIdx = 0; kindIdx < 3; ++kindIdx) {
                                            const auto kind = static_cast<OverlayUnitPath::PathKind>(kindIdx);
                                            for (bool isDirect : {false, true}) {
                                                if (kind != OverlayUnitPath::PathNormal && !isDirect) continue;
                                                for (bool isAtk : {false, true}) {
                                                    if (kind != OverlayUnitPath::PathNormal && isAtk) continue;
                                                    for (bool sel : {false, true}) {
                                                        const UnitRole role = kind == OverlayUnitPath::PathPool ? UNIT_SCAVENGER :
                                                            kind == OverlayUnitPath::PathBuild ? UNIT_UTILITY : UNIT_COMBAT;
                                                        const bool g = d.GroundDraws(kind, role, false, isDirect, isAtk, sel);
                                                        const bool r = d.RadarDraws(kind, isAtk, sel, g);
                                                        const bool expG = (show != 0) &&
                                                            (isDirect ? directPaths : queuePaths) &&
                                                            !(show == 1 && !sel) &&
                                                            !(!isDirect && !sel && !sat);
                                                        const bool expR = (rShow != 0) && (mapOn || cockOn) &&
                                                            !(rShow == 1 && show == 0) &&
                                                            !(!sel && unpicked <= 0) &&
                                                            (rShow == 1 ? expG : rShow == 2 ? sel : true);
                                                        if (g != expG || r != expR || d.Draws(kind, role, false, isDirect, isAtk, sel) != (expG || expR)) {
                                                            Check(false, "RouteDemand matches reference ground/radar visibility matrix");
                                                        }
                                                        if (expG || expR) {
                                                            anySel = true;
                                                            if (!sel) anyUns = true;
                                                        }
                                                        ++diffCases;
                                                    }
                                                }
                                            }
                                        }
                                        if (anyUns && !d.AnyConsumer(false))
                                            Check(false, "AnyConsumer(false) is true whenever any unselected route draws");
                                        if (anySel && !d.AnyConsumer(true))
                                            Check(false, "AnyConsumer(true) is true whenever any selected route draws");
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        Check(diffCases == 9216, "exhaustive differential visibility matrix (9216 tuples) executed");

        // Role ForceAlways (2) exceptions: unselected builders, scavengers, turrets, combat.
        PathLook forceLk{};
        forceLk.show = 1; // Selected-only globally
        forceLk.builders = 2; // ForceAlways for builders
        forceLk.poolPaths = 2; // ForceAlways for scavenger pools
        forceLk.turrets = 2; // ForceAlways for turrets
        vrv::radarroutes::Settings noRadar{};
        noRadar.showMode = 0;
        RouteDemand fd{ forceLk, noRadar, true, true, false };
        Check(fd.Draws(OverlayUnitPath::PathBuild, UNIT_UTILITY, false, true, false, false),
              "unselected builder ForceAlways draws in FPS with show=Selected and radar off");
        Check(fd.Draws(OverlayUnitPath::PathPool, UNIT_SCAVENGER, false, true, false, false),
              "unselected scavenger pool ForceAlways draws in FPS with show=Selected");
        Check(fd.Draws(OverlayUnitPath::PathNormal, UNIT_COMBAT, true, true, false, false),
              "unselected turret ForceAlways draws even when combat is selected-only");
        Check(!fd.Draws(OverlayUnitPath::PathNormal, UNIT_COMBAT, false, true, false, false),
              "unselected non-turret combat craft has NO consumer when show=Selected and radar off");
        Check(fd.Draws(OverlayUnitPath::PathNormal, UNIT_COMBAT, false, true, false, true),
              "selected combat craft draws without pulling unselected peers");

        // Independent radar-only & cockpit-only modes when ground paths are off (path.show=0).
        PathLook offLk{};
        offLk.show = 0;
        vrv::radarroutes::Settings cockOnly{};
        cockOnly.showMode = 3; cockOnly.mapOn = false; cockOnly.cockpitOn = true; cockOnly.buildOn = true; cockOnly.moveOn = true;
        RouteDemand cd{ offLk, cockOnly, true, true, false };
        Check(!cd.GroundDraws(OverlayUnitPath::PathNormal, UNIT_COMBAT, false, true, false, false),
              "ground paths stay off when path.show=0");
        Check(cd.Draws(OverlayUnitPath::PathNormal, UNIT_COMBAT, false, true, false, false),
              "cockpit-only radar routes remain demanded when ground paths are off");
        Check(cd.AnyConsumer(false), "AnyConsumer recognizes cockpit-only radar consumer");
        cockOnly.showMode = 1; // Same as ground -> follows path.show=0 -> off
        RouteDemand sameAsOff{ offLk, cockOnly, true, true, false };
        Check(!sameAsOff.Draws(OverlayUnitPath::PathNormal, UNIT_COMBAT, false, true, false, true),
              "radar showMode=1 (same as ground) yields no consumer when path.show=0");
    }

    // P1-07: Publication clock contract (exact 8 Hz average at 20 TPS and 10 TPS,
    // zero catch-up bursts, turn-rewind reset, clock-failure fallback).
    Host().routeClock.Reset();
    Check(PathRefreshDue(20,0,1000000),"the first overlay publication is immediate");
    Check(!PathRefreshDue(20,1,1100000),"a turn inside the 125 ms interval is coalesced");
    Check(PathRefreshDue(20,2,1125000),"publication resumes at the exact 125 ms boundary");
    Host().routeClock.Reset();
    Check(PathRefreshDue(10,0,2000000),"a fresh scheduler publishes immediately");
    Check(!PathRefreshDue(10,1,2062500),"integer 10/8 turn division cannot buy an early publish");
    Check(PathRefreshDue(10,2,2125000),"8 paths per second stays exact at 10 turns per second");
    Host().routeClock.Reset();
    Check(PathRefreshDue(20,0,1000000)&&!PathRefreshDue(20,2,1100000),"the scheduler is armed");
    Check(PathRefreshDue(20,1,1100000),"a rewound simulation turn resets the scheduler");

    // P0-02 / P1-05: RouteScheduler cache & invalidation checks through host.
    VisualRoutes &routeWork=VisualRouteWork();
    const unsigned baseGen = Host().routeGeneration;
    routeWork.SyncGeneration();
    const RouteScheduler::RouteKey routeKey = RouteScheduler::MakeRouteKey({8,0,16},{24,0,32},baseGen);
    const Vec3 routeStart{8,0,16},routeGoal{24,0,32};
    RouteSamples routeSamples;
    routeSamples.count=2;routeSamples.points[0]=routeStart;routeSamples.points[1]=routeGoal;
    routeWork.scheduler.StoreRoute(routeKey,routeStart,routeGoal,true,routeSamples,1000000ull);
    const RouteScheduler::RouteEntry *entry=nullptr;
    Check(routeWork.scheduler.FindRoute(routeKey,8,16,1500000ull,entry)==RouteScheduler::kFreshGood&&entry,
        "a fresh good route is a cache hit");
    Check(routeWork.scheduler.FindRoute(routeKey,8,16,4000000ull,entry)==RouteScheduler::kStaleGood,
        "an expired good route stays drawable while its refresh waits");
    Check(routeWork.scheduler.FindRoute(routeKey,8,16,20000000ull,entry)==RouteScheduler::kMiss,
        "a route older than the stale window falls back to the direct line");
    Check(routeWork.scheduler.FindRoute(routeKey,19,16,1500000ull,entry)==RouteScheduler::kMiss,
        "a route from more than 10 m behind the craft is not reused");
    RouteScheduler::RouteKey negativeKey=routeKey;
    negativeKey.gx+=1;
    routeWork.scheduler.StoreRoute(negativeKey,routeStart,routeGoal,false,RouteSamples{},1000000ull);
    Check(routeWork.scheduler.FindRoute(negativeKey,8,16,2000000ull,entry)==RouteScheduler::kFreshNegative,
        "a recent unreachable pair is a negative cache hit");
    Check(routeWork.scheduler.FindRoute(negativeKey,8,16,6000000ull,entry)==RouteScheduler::kMiss,
        "an expired negative result is retried");
    // Local spatial invalidation clears nearby route without touching distant route.
    const RouteScheduler::RouteKey farKey = RouteScheduler::MakeRouteKey({500,0,500},{600,0,600},baseGen);
    RouteSamples farSamples; farSamples.count=2; farSamples.points[0]={500,0,500}; farSamples.points[1]={600,0,600};
    routeWork.scheduler.StoreRoute(farKey,{500,0,500},{600,0,600},true,farSamples,1000000ull);
    InvalidateRouteRegion(16.0f, 24.0f, 32.0f, true);
    Check(routeWork.scheduler.FindRoute(routeKey,8,16,1500000ull,entry)==RouteScheduler::kMiss,
        "local spatial invalidation expires routes intersecting the building region");
    Check(routeWork.scheduler.FindRoute(farKey,500,500,1500000ull,entry)==RouteScheduler::kFreshGood,
        "local spatial invalidation preserves warm routes outside the affected region");
    InvalidateRouteCache();
    Check(Host().routeGeneration!=baseGen,
        "global InvalidateRouteCache bumps the navigation generation");
    Check(routeWork.scheduler.FindRoute(farKey,500,500,1500000ull,entry)==RouteScheduler::kMiss,
        "global InvalidateRouteCache expires every cached route");

    vrv::marker::markerImage=nullptr;
    Check(VirtualFree(image,0,MEM_RELEASE)!=FALSE,"native data released");
    std::printf("PASS: %d production Satellite camera/input/order checks\n",checks);
    return 0;
}
