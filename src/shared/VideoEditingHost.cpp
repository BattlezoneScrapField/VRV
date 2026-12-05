#include <ScriptUtils.h>
#include <windows.h>
#include <cstdlib>
#include <cwchar>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <unordered_map>
#include "VideoEditingHost.h"
#include "VideoEditingUi.h"
#include "CaptureHost.h"
#include "VideoCaptureSettings.h"
#include "AiScriptPause.h"
#include "EngineVideoEditing.h"
#include "EnginePhysics.h"
#include "EngineCheats.h"
#include "EditorCameraPods.h"
#include "EngineHud.h"
#include "ProfilePath.h"
#include "IFaceText.h"
#include "VrvLog.h"

namespace vrv { namespace video {
namespace {
struct State {
    float uiScale=1;Config config;bool installed=false,open=false,mask=false,maskActive=false,hotkeys[ActionCount]={},uiKeys[9]={};
    bool mouse=false,clockReady=false,cameraReady=false;int section=0,row=0,binding=-1;bool releaseKeys=true;
    double scale=1,resume=1;TimeScaleClock timeClock;Rig rig;bool rigPod=false;Handle rigPlayer=0;
    bool lensOwned=false;float originalFov=75;unsigned char* lensCamera=nullptr;
    unsigned char* image=nullptr;engine185::EventHook clock,pose;Gate paint,reticle,map,mapFrame,cockpit,target,targetBlit,labels;
    HWND window=nullptr;WNDPROC previous=nullptr;volatile LONG mouseX=0,mouseY=0;
    ULONGLONG lastUpdate=0,lastHud=0;LARGE_INTEGER lastPose{},frequency{};
    std::unordered_map<void*,int> hud;std::string status="Settings are saved for this player. HUD profile: keep reticle + map radar.";
    Handle physicsPlayer=0;float* physicsFields=nullptr;podphysics::Overrides physics;
    bool quickHeld=false;std::wstring editPath;bool editing=false;frames::CaptureState captureState=frames::CaptureState::Idle;Handle podReturn=0;
};
State& S(){static State state;return state;}
float HudScale(){const float scale=hud::EffectiveHudScale(GetModuleHandleW(nullptr));return scale>0?scale:S().uiScale;}
std::filesystem::path File(){const auto folder=profile::Folder();return folder.empty()?std::filesystem::path():std::filesystem::path(folder)/L"VRV-video.txt";}
void SaveNow() {
    const auto path=File();if(path.empty())return;const auto temp=path.wstring()+L".tmp";
    {std::ofstream out(temp,std::ios::binary|std::ios::trunc);const auto text=Save(S().config);out.write(text.data(),static_cast<std::streamsize>(text.size()));if(!out){S().status="Could not save video settings.";return;}}
    if(!MoveFileExW(temp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))S().status="Could not replace video settings.";
}
bool Down(int key){return (GetAsyncKeyState(key)&0x8000)!=0;}
bool Front(){DWORD id=0;GetWindowThreadProcessId(GetForegroundWindow(),&id);return id==GetCurrentProcessId();}
bool Pod() {
    const Handle me=GetPlayerHandle();if(!me||!IsAround(me))return false;
    char cls[64]={};return GetObjInfo(me,Get_GOClass,cls)&&(!_stricmp(cls,"CLASS_COMMVEHICLE")||!_stricmp(cls,"CLASS_COMMVEHICLEH"));
}
float* PodFields(Handle h){return h&&IsAround(h)&&S().image?physics::HoverParameters(reinterpret_cast<HMODULE>(S().image),h):nullptr;}
void RestorePodPhysics() {
    auto& s=S();if(s.physicsFields&&PodFields(s.physicsPlayer)==s.physicsFields)s.physics.Restore(s.physicsFields);
    s.physics={};s.physicsFields=nullptr;s.physicsPlayer=0;podphysics::gravity=-1;
}
void ApplyPodPhysics() {
    auto& s=S();const Handle player=!IsNetworkOn()&&Pod()?GetPlayerHandle():0;
    if(player!=s.physicsPlayer)RestorePodPhysics();if(!player)return;
    auto* fields=PodFields(player);if(!fields)return;
    if(fields!=s.physicsFields){RestorePodPhysics();s.physicsPlayer=player;s.physicsFields=fields;}
    std::array<float,podphysics::FieldCount> desired;
    for(int i=0;i<podphysics::FieldCount;++i)desired[i]=s.config.Get(podphysics::Key(i));
    s.physics.Apply(fields,desired);podphysics::gravity=s.config.Get("physics.gravity");
}
float NativePhysicsValue(const std::string& key) {
    if(key=="physics.gravity")return S().image&&messages::Readable(S().image+0x465ce8,sizeof(float))?*reinterpret_cast<const float*>(S().image+0x465ce8):-1;
    auto* fields=!IsNetworkOn()&&Pod()?PodFields(GetPlayerHandle()):nullptr;
    for(int i=0;fields&&i<podphysics::FieldCount;++i)if(key==podphysics::Key(i))return fields[i];
    return -1;
}
bool TimeAllowed(){return S().clockReady&&S().cameraReady&&!IsNetworkOn()&&S().config.Get("time.enabled")!=0&&Pod();}
bool KeysFree() {
    return Front()&&!IFace_GetInteger("options.entered")&&!IFace_IsActive("EditMenu")&&
        !IFace_IsActive("StatsPanel.GameChatEdit")&&!IFace_IsActive("GameChatEdit")&&!IFace_IsActive("ChatEdit");
}
int Mode(){if(!S().image)return -1;const int world=*reinterpret_cast<const int*>(S().image+0x45d730);return world>=0&&world<3?reinterpret_cast<const int*>(S().image+0xa87b730)[world]:-1;}
bool CleanFreeview(){return Mode()==10&&S().config.Get("free.cleanHud")!=0;}
bool Masking(){return (S().mask||CleanFreeview())&&!S().open&&!IFace_GetInteger("options.entered")&&!IFace_IsActive("EditMenu");}
std::vector<int> SectionRows(){std::vector<int> out;for(int i=0;i<static_cast<int>(Rows().size());++i)if(Rows()[i].section==S().section)out.push_back(i);return out;}
std::string Utf8(const std::wstring& text) {
    if(text.empty())return std::string();
    const int size=WideCharToMultiByte(CP_UTF8,0,text.data(),static_cast<int>(text.size()),nullptr,0,nullptr,nullptr);
    if(size<=0)return std::string();
    std::string out(static_cast<size_t>(size),'\0');
    WideCharToMultiByte(CP_UTF8,0,text.data(),static_cast<int>(text.size()),&out[0],size,nullptr,nullptr);
    return out;
}
std::wstring Wide(const std::string& text) {
    if(text.empty())return std::wstring();
    const int size=MultiByteToWideChar(CP_UTF8,0,text.data(),static_cast<int>(text.size()),nullptr,0);
    if(size<=0)return std::wstring();
    std::wstring out(static_cast<size_t>(size),L'\0');
    MultiByteToWideChar(CP_UTF8,0,text.data(),static_cast<int>(text.size()),&out[0],size);
    return out;
}
void Refresh();
void BeginPathEdit() {
    auto& s=S();s.editing=true;s.editPath=Wide(s.config.path);
    s.status="Type the take folder; Enter accepts, Esc cancels, Ctrl+V pastes. The last name is the take folder.";Refresh();
}
void CommitPathEdit() {
    auto& s=S();if(!s.editing)return;s.editing=false;std::string reason;
    // An invalid entry leaves the previous valid folder untouched.
    if(s.config.ChangePath(Utf8(s.editPath),reason)){s.status="Output folder: "+s.config.path;SaveNow();}else s.status=reason;
    s.editPath.clear();Refresh();
}
void CancelPathEdit() {
    auto& s=S();if(!s.editing)return;s.editing=false;s.editPath.clear();
    s.status="Output folder unchanged.";Refresh();
}
void PathCharacter(wchar_t character) {
    auto& s=S();if(!s.editing||character<32||character==127||s.editPath.size()>=512)return;
    s.editPath.push_back(character);Refresh();
}
void PathBackspace() {
    auto& s=S();if(!s.editing||s.editPath.empty())return;s.editPath.pop_back();
    // A surrogate pair is two units; drop both so the stored folder stays valid.
    if(!s.editPath.empty()&&s.editPath.back()>=0xd800&&s.editPath.back()<=0xdbff)s.editPath.pop_back();
    Refresh();
}
void PastePath() {
    auto& s=S();if(!s.editing)return;
    std::wstring text;
    if(OpenClipboard(s.window)) {
        if(HANDLE handle=GetClipboardData(CF_UNICODETEXT))if(const auto* data=static_cast<const wchar_t*>(GlobalLock(handle))){text=data;GlobalUnlock(handle);}
        CloseClipboard();
    }
    if(text.empty()){s.status="The clipboard holds no text to paste.";Refresh();return;}
    for(const wchar_t character:text)if(character>=32&&character!=127&&s.editPath.size()<512)s.editPath.push_back(character);
    Refresh();
}
void PathKey(WPARAM key) {
    auto& s=S();if(!s.editing)return;
    BYTE state[256]={};if(!GetKeyboardState(state))return;
    wchar_t buffer[8]={};const int count=ToUnicodeEx(static_cast<UINT>(key),MapVirtualKeyW(static_cast<UINT>(key),MAPVK_VK_TO_VSC),state,buffer,8,0,GetKeyboardLayout(0));
    if(count<=0)return;
    for(int i=0;i<count;++i)PathCharacter(buffer[i]);
}
std::string PathLine() {
    const auto& s=S();auto& host=frames::CaptureHost::Host();
    const std::string path=s.editing?Utf8(s.editPath)+"|":s.config.path;
    std::string out="Output folder: "+(path.empty()?"not set - press Folder...":path);
    if(host.State()!=frames::CaptureState::Idle)out+="   ["+std::string(frames::CaptureStateName(host.State()))+" "+host.Detail()+"]";
    return out;
}
void CaptureAction(int action) {
    auto& s=S();auto& host=frames::CaptureHost::Host();
    if(action==CaptureToggle)action=host.Active()?CaptureStop:CaptureStart;
    if(action==CaptureStop) {
        if(!host.Active()){s.status="Nothing is being recorded.";Refresh();return;}
        host.Stop();s.status="Stopping the take; the last captured frame is being finished.";Refresh();return;
    }
    if(host.Active()){s.status="A take is already running: "+host.Detail();Refresh();return;}
    frames::Settings settings;
    try {
        settings=frames::CaptureSettings(s.config);
        if(settings.folder.empty())throw std::runtime_error("Set the output folder on Video > Capture before recording.");
        // An existing take is never overwritten; a new one gets a free suffix.
        settings.folder=frames::UniqueTakeFolder(settings.folder);
        frames::RequireTakeSpace(settings.folder);
    }
    catch(const std::exception& error){s.status=error.what();Refresh();return;}
    const std::string folder=settings.folder.u8string();
    if(!host.Start(std::move(settings),s.status)){Refresh();return;}
    s.status="Recording requested: "+folder;
    VrvLog("Video capture: %s",s.status.c_str());Refresh();
}
std::string KeyName(int key) {
    if(!key)return "Unbound";std::string out;
    if(key&Control)out+="Ctrl+";if(key&Shift)out+="Shift+";if(key&Alt)out+="Alt+";
    char name[80]={};const int vk=key&255;UINT scan=MapVirtualKeyW(static_cast<UINT>(vk),MAPVK_VK_TO_VSC);
    if(vk>=0x21&&vk<=0x2e)scan|=0x100;
    if(GetKeyNameTextA(static_cast<LONG>(scan<<16),name,sizeof(name)))out+=name;else out+="VK "+std::to_string(vk);
    return out;
}
void Refresh() {
    auto& s=S();if(!s.open)return;const auto rows=SectionRows();if(s.row>=static_cast<int>(rows.size()))s.row=0;
    const auto title=std::string("Video editing update / ")+Sections[s.section]+"    World "+std::to_string(s.scale)+"x"+(TimeAllowed()?"  (solo Camera Pod)":"  (world controls locked)")+(aiscript::Paused(IsNetworkOn())?"  AI PAUSED":"");
    IFace_SetString("vrv.video.title",iface::Fit(title.c_str()).c_str());
    for(int i=0;i<UiRows;++i) {
        std::string text;
        if(i<static_cast<int>(rows.size())) {
            const auto& r=Rows()[rows[i]];const float value=s.config.Get(r.key);char number[48]={};
            // Whole-number rows (a frame rate, a numerator, a preset index) read
            // as integers rather than 6e+04, which looked like an error.
            if(r.step>=1.f&&std::fabs(value-std::floor(value))<1e-6f)snprintf(number,sizeof(number),"%.0f",value);
            else snprintf(number,sizeof(number),"%.3g",value);
            text=std::string(i==s.row?"> ":"  ")+r.label+"    "+(r.key.compare(0,4,"key.")==0?KeyName(static_cast<int>(value)):r.high==1&&r.low==0?(value?"On":"Off"):number);
            if(r.key.compare(0,8,"physics.")==0&&value<0) {
                const float native=NativePhysicsValue(r.key);
                if(native>=0){snprintf(number,sizeof(number),"%.3g (native)",native);text=std::string(i==s.row?"> ":"  ")+r.label+"    "+number;}
                else text=std::string(i==s.row?"> ":"  ")+r.label+"    Native (enter a solo Pod)";
            }
        }
        IFace_SetString(("vrv.video.row"+std::to_string(i)).c_str(),iface::Fit(text.c_str()).c_str());
        for(const char* name:{"Minus","Plus","Reset"}) {
            const std::string control="VrvVideoEditor."+std::string(name)+std::to_string(i);
            if(i<static_cast<int>(rows.size())){if(!IFace_IsActive(control.c_str()))IFace_Activate(control.c_str());}
            else IFace_Deactivate(control.c_str());
        }
    }
    const std::string help=s.section==11?PathLine():"Shift+F12: Free / Lens, even inside a Pod. Ctrl+/ settings. Time: solo Pod.";
    IFace_SetString("vrv.video.help2",iface::Fit(help.c_str()).c_str());
    for(const char* control:{"VrvVideoEditor.EditPath","VrvVideoEditor.Record"}){if(s.section==11)IFace_Activate(control);else IFace_Deactivate(control);}
    IFace_SetString("vrv.video.status",iface::Fit(s.status.c_str()).c_str());
}
void SetScale(double scale) {
    auto& s=S();if(!TimeAllowed()){s.scale=s.resume=1;s.status="World time requires a Camera Pod in a solo game; multiplayer is excluded.";return;}
    s.scale=scale==0?0:(std::max)(static_cast<double>(s.config.Get("time.minimum")),(std::min)(static_cast<double>(s.config.Get("time.maximum")),scale));
    if(scale>0)s.resume=s.scale;
    if(Mode()!=10)IFace_ConsoleCmd("view.set.freeeye");
    VrvLog("Video director: world %.3fx (solo Camera Pod)",s.scale);
}
void ActionAt(int action) {
    if(action==CaptureStart||action==CaptureStop||action==CaptureToggle){CaptureAction(action);return;}
    auto& s=S();
    if(action==HudToggle){s.mask=!s.mask;return;}
    if(action==AiPause){
        if(!aiscript::Toggle(IsNetworkOn()))s.status="AI script pause is available in solo games only.";
        else s.status=aiscript::paused?"VRV AI script paused; world and existing native orders continue.":"VRV AI script resumed.";
        AddToMessagesBox(s.status.c_str());VrvLog("Video director: %s",s.status.c_str());return;
    }
    if(action>=SpeedOne && action<=SpeedThree){
        const bool pod=false; // Shift+F12 owns Free settings, including inside a Pod.
        if(!s.cameraReady || Mode()!=10 || s.config.Get(pod?"pod.enabled":"free.enabled")==0)return;
        s.config.SelectSpeed(pod,action-SpeedOne);
        s.status="Camera speed "+std::to_string(s.config.Get(pod?"pod.speed":"free.speed"))+" m/s (preset "+std::to_string(action-SpeedOne+1)+")";
        SaveNow();AddToMessagesBox(s.status.c_str());return;
    }
    if(action==Freeze)SetScale(s.scale==0?s.resume:0);
    else if(action==Slower)SetScale((s.scale?s.scale:s.resume)*.5);
    else if(action==Faster)SetScale((s.scale?s.scale:s.resume)*2);
    else if(action==NormalTime)SetScale(1);
    else if(action==CameraHome)s.rig.Home();else if(action==Level)s.rig.roll=0;
}
// A binding row's own action, from its "key.<action>" key. The section row
// index is not the action: the Capture tab has the capture rows before its
// three shortcut rows, so an index written as the action landed on
// "key.11", the AI script pause (T-702).
int ActionOfKey(const std::string& key) {
    if(key.compare(0,4,"key.")!=0)return -1;
    const int action=std::atoi(key.c_str()+4);
    return (action>=0&&action<ActionCount)?action:-1;
}
void Change(int row,int direction,bool reset=false,float amount=0) {
    auto& s=S();const auto rows=SectionRows();if(row<0||row>=static_cast<int>(rows.size()))return;s.row=row;
    const auto& r=Rows()[rows[row]];
    const bool bindingRow=r.key.compare(0,4,"key.")==0;
    if(bindingRow&&amount>0){s.status="Select a numeric setting; a shortcut uses Bind.";Refresh();return;}
    if(bindingRow&&!reset) {
        if(direction<0){s.config.values[r.key]=0;SaveNow();}
        else {const int action=ActionOfKey(r.key);if(action<0){s.status="This row is not a shortcut.";Refresh();return;}s.binding=action;s.releaseKeys=true;s.status="Release all keys, then press the new shortcut. Esc cancels; Delete clears.";}
        Refresh();return;
    }
    float previous=s.config.Get(r.key);
    if(!reset&&r.key.compare(0,8,"physics.")==0&&previous<0) {
        previous=NativePhysicsValue(r.key);if(previous<0){s.status="Enter a Camera Pod in a solo game to edit its live physics.";Refresh();return;}
    }
    const float value=reset?r.initial:(std::max)(r.key.compare(0,8,"physics.")==0?0.f:r.low,(std::min)(r.high,previous+direction*(amount>0?amount:r.step)));
    // Every capture row is checked against the whole capture Settings, so the
    // panel cannot store a contradictory take configuration.
    if(r.key.compare(0,8,"capture.")==0){std::string reason;if(!frames::ChangeCapture(s.config,r.key,value,reason)){s.status=reason;Refresh();return;}}
    else s.config.values[r.key]=value;
    if(r.key=="free.fov")s.rig.SetFov(value);
    if(!TimeAllowed())s.scale=s.resume=1;ApplyPodPhysics();SaveNow();Refresh();
}
void BoardPod() {
    auto& s=S();
    if(IsNetworkOn()||cheats::State("game.cheat bzeditor")!=1){s.status="Entering a Camera Pod requires cheats in a solo game.";Refresh();return;}
    if(Pod()){s.status="Already inside a Camera Pod.";Refresh();return;}
    const Handle old=GetPlayerHandle();if(!old||!IsAround(old)){s.status="No current player craft to enter from.";Refresh();return;}
    char race=GetRace(old);if(race!='i'&&race!='f'&&race!='e')race='i';
    const auto alias=editorpods::Alias(race);
    if(!DoesODFExist(alias.c_str())){s.status="Camera Pod definition unavailable in this mission.";Refresh();return;}
    const int team=GetTeamNum(old);
    const Handle pod=BuildEmptyCraftNear(old,alias.c_str(),team,3.f,8.f);
    if(!pod){s.status="Could not place a Camera Pod near the player.";Refresh();return;}
    SetAsUser(pod,team);
    s.podReturn=GetPlayerHandle()==pod?old:0;
    s.status=GetPlayerHandle()==pod?"Entered Camera Pod; world time controls are available.":"Camera Pod placed; boarding did not complete.";
    s.rig.ready=false;ApplyPodPhysics();Refresh();
}
void Pressed(int code) {
    auto& s=S();if(s.binding>=0){s.binding=-1;s.status="Shortcut capture cancelled.";}
    if(code==1){Hide();return;}if(code>=10&&code<10+SectionCount){s.section=code-10;s.row=0;Refresh();return;}
    if(code==2||code==3) {
        for(const auto& r:Rows())if(code==3||r.section==s.section)s.config.values.erase(r.key);
        s.scale=s.resume=1;s.rig.ready=false;ApplyPodPhysics();SaveNow();Refresh();return;
    }
    if(code==4){ActionAt(HudToggle);return;}
    if(code==6){if(s.section==11)BeginPathEdit();return;}
    if(code==7){ActionAt(CaptureToggle);return;}
    if(code==5){BoardPod();return;}
    if(code>=30&&code<38){const int amount=QuickAmounts[code-30];Change(s.row,amount>0?1:-1,false,static_cast<float>(std::abs(amount)));return;}
    if(code>=100&&code<100+UiRows*3){const int row=(code-100)/3,which=(code-100)%3;Change(row,which==0?-1:1,which==2);}
}
void CaptureBinding() {
    auto& s=S();if(s.binding<0||s.binding>=ActionCount)return;
    bool any=false;for(int key=8;key<256;++key)if(Down(key)){any=true;break;}
    if(s.releaseKeys){if(!any)s.releaseKeys=false;return;}
    if(Down(VK_ESCAPE)){s.binding=-1;s.status="Shortcut capture cancelled.";Refresh();return;}
    const int modifiers=(Down(VK_SHIFT)?Shift:0)|(Down(VK_CONTROL)?Control:0)|(Down(VK_MENU)?Alt:0);
    for(int key=8;key<256;++key) {
        if(key==VK_SHIFT||key==VK_CONTROL||key==VK_MENU||(key>=VK_LSHIFT&&key<=VK_RMENU)||!Down(key))continue;
        const int binding=key==VK_DELETE?0:key+modifiers;
        if(key==VK_TAB||key==VK_SPACE||key==VK_RETURN||((key==VK_OEM_PERIOD||key==VK_OEM_2)&&(modifiers&Control))||(key==VK_F12&&(modifiers&Shift))) {s.status="This key belongs to game navigation. Choose another shortcut.";s.releaseKeys=true;Refresh();return;}
        for(int a=0;a<ActionCount;++a)if(binding&&a!=s.binding&&s.config.Key(a)==binding){s.status="That shortcut is already assigned in Video hotkeys.";s.releaseKeys=true;Refresh();return;}
        s.config.values["key."+std::to_string(s.binding)]=static_cast<float>(binding);s.binding=-1;s.status="Shortcut saved: "+KeyName(binding);SaveNow();Refresh();return;
    }
}
LRESULT CALLBACK InputProc(HWND window,UINT message,WPARAM w,LPARAM l) {
    auto& s=S();
    // The folder text box takes normal typing, paste, Enter and Escape only
    // while it is open; other messages reach the native window procedure.
    if(s.editing) {
        // Enter, Backspace and Ctrl+. arrive through the panel's own key poll
        // (Keyboard above); here only typed characters, paste and Escape do.
        if(message==WM_KEYDOWN) {
            if(w==VK_ESCAPE){CancelPathEdit();return 0;}
            if(w=='V'&&(GetKeyState(VK_CONTROL)&0x8000)){PastePath();return 0;}
            if(!(GetKeyState(VK_CONTROL)&0x8000)&&!(GetKeyState(VK_MENU)&0x8000)){PathKey(w);return 0;}
        }
        if(message==WM_PASTE){PastePath();return 0;}
    }
    if(message==WM_INPUT&&s.mouse) {
        RAWINPUT raw{};UINT size=sizeof(raw);
        if(GetRawInputData(reinterpret_cast<HRAWINPUT>(l),RID_INPUT,&raw,&size,sizeof(RAWINPUTHEADER))!=static_cast<UINT>(-1)&&raw.header.dwType==RIM_TYPEMOUSE&&!(raw.data.mouse.usFlags&MOUSE_MOVE_ABSOLUTE)) {
            InterlockedExchangeAdd(&s.mouseX,raw.data.mouse.lLastX);InterlockedExchangeAdd(&s.mouseY,raw.data.mouse.lLastY);
        }
    }
    return CallWindowProcW(s.previous,window,message,w,l);
}
BOOL CALLBACK FindWindow(HWND window,LPARAM) {
    DWORD id=0;GetWindowThreadProcessId(window,&id);
    if(id==GetCurrentProcessId()&&IsWindowVisible(window)&&GetWindow(window,GW_OWNER)==nullptr){S().window=window;return FALSE;}return TRUE;
}
void CacheHud() {
    auto& s=S();s.hud.clear();if(!s.image||!s.maskActive)return;
    struct Control {const char* name;int group;};
    static const Control controls[]={
        {"|StatusPanel",Gauges},{"|StatusIcon",Gauges},{"|ScrapGauge",Gauges},{"|VrvJetHud",Gauges},{"|VrvShieldHud",Gauges},{"|VrvUntouchableHud",Gauges},
        {"|WeaponPanel",Weapons},{"|VrvPocketHud",Weapons},{"|GroupPanel",Groups},{"|BasePanel",Groups},{"|VrvSatellite",Groups},{"|TeamPanel",Groups},
        {"|CommandPanel",Commands},{"|InfoPanel",Selection},{"|ActionPanel",Selection},{"|RequirePopup",Selection},
        {"|ObjectiveDisplay",Objectives},{"|InfoDisplay",Objectives},{"|StatsPanel.Messages",Chat},{"|StatsPanel.ChatLineIdentifier",Chat},{"|StatsPanel.GameChatEdit",Chat},
        {"|StatsPanel.TimeMessage",Score},{"|StatsPanel.BackDrop",Score},{"|VrvKillfeed",Killfeed},
        {"|VrvTargetHud",TargetView},{"|VrvTargetHudFrame",TargetView},{"|TargetCam",TargetView},
    };
    using Find=void* (__stdcall*)(const char*,void*);const auto find=reinterpret_cast<Find>(s.image+0x326e78);
    const auto add=[&](const std::string& name,int group){if(void* control=find(name.c_str(),nullptr))s.hud[control]=group;};
    for(const auto& c:controls)add(c.name,c.group);
    for(int i=0;i<8;++i){add("|StatsPanel.ColumnTitle"+std::to_string(i),Score);add("|StatsPanel.ScoreColumn"+std::to_string(i),Score);}
    for(int i=0;i<10;++i)for(const char* suffix:{"","On","Off","Turret","Medic","Scavenger","Apc"})add("|VrvCommand"+std::to_string(i)+suffix,Commands);
    // Own overlay roots are separately addressed; no parent window is hidden.
    for(int i=1;i<=32;++i){
        add("|VrvHitmark"+std::to_string(i),Overlays);
        for(const char* edge:{"T","R","B","L"})for(const char* prefix:{"|VrvDamageDirection","|VrvDamageShade","|VrvDamageAim"})add(std::string(prefix)+std::to_string(i)+edge,Overlays);
    }
    for(int i=0;i<32;++i){add("|VrvAvionicsApd"+std::to_string(i),Overlays);add("|VrvAvionicsWarn"+std::to_string(i),Overlays);add("|VrvAvionicsTad"+std::to_string(i),Overlays);}
    for(int i=1;i<=32;++i)add("|VrvTargetHud"+std::to_string(i),TargetView);
}
bool __cdecl PaintGate(const engine185::Registers* registers) {
    if(!Masking()||!registers)return false;
    const auto i=S().hud.find(reinterpret_cast<void*>(registers->ecx));return i!=S().hud.end()&&!S().config.HudVisible(i->second,S().mask,Mode()==10);
}
bool __cdecl ReticleGate(const engine185::Registers*){return !HudAllows(Reticle);}
bool __cdecl MapGate(const engine185::Registers*){return !HudAllows(MapRadar);}
bool __cdecl CockpitGate(const engine185::Registers*){return !HudAllows(CockpitRadar);}
bool __cdecl TargetGate(const engine185::Registers*){return !HudAllows(TargetView);}
bool __cdecl LabelGate(const engine185::Registers*){return !HudAllows(WorldLabels);}
void __cdecl Clock(const engine185::Registers* registers) {
    auto& s=S();if(!registers||!s.image||registers->ecx!=*reinterpret_cast<const std::uint32_t*>(s.image+0x4c8e18))return;
    Update(); // Frame clock continues during a director freeze, unlike Execute.
    if(!TimeAllowed())s.scale=s.resume=1;
    if(IsNetworkOn()){s.timeClock={};return;}
    if(s.scale==1&&!s.timeClock.owned)return;
    const bool liveExe=s.image==reinterpret_cast<const unsigned char*>(GetModuleHandleW(nullptr));
    auto* clock=reinterpret_cast<unsigned char*>(registers->ecx);if(liveExe ? (reinterpret_cast<std::uintptr_t>(clock)<0x10000u) : !messages::Readable(clock,0xd2))return;
    const bool paused=clock[0xd0]!=0||s.image[0x48c337]!=0||s.image[0x483dd6]!=0;
    s.timeClock.Apply(*reinterpret_cast<const double*>(clock+0x80),*reinterpret_cast<double*>(clock+0x90),*reinterpret_cast<double*>(clock+0x98),*reinterpret_cast<double*>(clock+0xa0),s.scale,paused);
}
void SetFov(unsigned char* camera,float degrees) {
    const float angle=static_cast<float>(degrees*Radians);
    if(std::fabs(*reinterpret_cast<const float*>(camera+0x3c8)-angle)<.00001f)return;
    const float farPlane=*reinterpret_cast<const float*>(camera+0x3c0),nearPlane=*reinterpret_cast<const float*>(camera+0x3c4);
    void* function=S().image+0x2be180;
    __asm {
        mov ecx,camera
        movss xmm1,farPlane
        movss xmm2,nearPlane
        movss xmm3,angle
        call function
    }
}
void RestoreLens() {
    auto& s=S();
    const bool liveExe=s.image && s.image==reinterpret_cast<const unsigned char*>(GetModuleHandleW(nullptr));
    if(s.lensOwned&&s.image&&s.lensCamera&&s.lensCamera==*reinterpret_cast<unsigned char**>(s.image+0x5fc298)&&(liveExe ? (reinterpret_cast<std::uintptr_t>(s.lensCamera)>=0x10000u) : messages::Readable(s.lensCamera,0x5c0)))SetFov(s.lensCamera,s.originalFov);
    s.lensOwned=false;s.lensCamera=nullptr;
}
void __cdecl Pose(const engine185::Registers* registers) {
    auto& s=S();if(!s.image||!registers||registers->edi!=*reinterpret_cast<const std::uint32_t*>(s.image+0x5fc298))return;
    const bool pod=false;const int mode=Mode(); // Free camera is independent of the occupied craft.
    if(mode!=10||s.config.Get(pod?"pod.enabled":"free.enabled")==0||IFace_IsActive("EditMenu")) {
        RestoreLens();s.mouse=false;s.rig.ready=false;s.lastPose.QuadPart=0;return;
    }
    const bool liveExe=s.image==reinterpret_cast<const unsigned char*>(GetModuleHandleW(nullptr));
    auto* camera=reinterpret_cast<unsigned char*>(registers->edi);if(liveExe ? (reinterpret_cast<std::uintptr_t>(camera)<0x10000u) : !messages::Readable(camera,0x5c0))return;
    auto* pose=reinterpret_cast<float*>(camera+0x50);const Handle player=GetPlayerHandle();
    for(int i=0;i<16;++i)if(!std::isfinite(pose[i]))return;
    if(!s.lensOwned){s.originalFov=static_cast<float>(*reinterpret_cast<const float*>(camera+0x3c8)/Radians);s.lensCamera=camera;s.lensOwned=std::isfinite(s.originalFov)&&s.originalFov>0&&s.originalFov<180;}
    if(s.rigPod!=pod||s.rigPlayer!=player){s.rig.ready=false;s.rigPod=pod;s.rigPlayer=player;}
    LARGE_INTEGER now{};QueryPerformanceCounter(&now);const double dt=s.lastPose.QuadPart?static_cast<double>(now.QuadPart-s.lastPose.QuadPart)/s.frequency.QuadPart:.001;s.lastPose=now;
    if(!s.rig.ready){s.rig.Start(pose);s.rig.SetFov(s.config.Get(pod?"pod.fov":"free.fov"));}
    Input input;const bool keys=KeysFree()&&!s.open;
    const LONG mx=InterlockedExchange(&s.mouseX,0),my=InterlockedExchange(&s.mouseY,0);s.mouse=keys;
    if(keys) {
        input.forward=static_cast<int>(Down('W'))-Down('S');input.side=static_cast<int>(Down('D'))-Down('A');input.up=static_cast<int>(Down('R'))-Down('F');
        input.yaw=static_cast<int>(Down(VK_RIGHT))-Down(VK_LEFT);input.pitch=static_cast<int>(Down(VK_UP))-Down(VK_DOWN);
        input.mouseX=mx;input.mouseY=my;input.boost=Down(VK_SHIFT);input.precision=Down(VK_CONTROL);
        const int modifiers=(Down(VK_SHIFT)?Shift:0)|(Down(VK_CONTROL)?Control:0)|(Down(VK_MENU)?Alt:0);
        const auto held=[&](int a){const int key=s.config.Key(a);return key&&Matches(key,key&255,modifiers)&&Down(key&255);};
        input.roll=static_cast<int>(held(RollRight))-held(RollLeft);input.zoom=static_cast<int>(held(ZoomOut))-held(ZoomIn);
    }
    s.rig.Step(s.config,pod,input,dt,pose);
    if(s.config.Get(pod?"pod.ground":"free.ground")) {
        const float floor=TerrainFindFloor(pose[12],pose[14])+1.f;
        if(std::isfinite(floor)&&pose[13]<floor){pose[13]=floor;s.rig.position.y=s.rig.target.y=floor;s.rig.velocity.y=(std::max)(0.,s.rig.velocity.y);}
    }
    // Native freeeye resumes at the same position when enhancement is disabled.
    memcpy(s.image+0x6d84c0,pose+12,12);
    // The rig keeps yaw continuous; the native fields keep their wrapped range.
    for(const auto& field:{std::pair<DWORD,double>{0xa87b450,Wrap(s.rig.yaw)}, {0xa87b44c,Wrap(s.rig.shownYaw)},{0xa87b458,s.rig.pitch},{0xa87b454,s.rig.shownPitch}})*reinterpret_cast<float*>(s.image+field.first)=static_cast<float>(field.second*Radians);
    SetFov(camera,static_cast<float>(s.rig.shownFov));
}
} // namespace

bool HudAllows(int group){return !Masking()||S().config.HudVisible(group,S().mask,Mode()==10);}
void Install() {
    auto& s=S();if(s.installed)return;const auto path=File();std::ifstream in(path,std::ios::binary);
    if(in){const std::string text(std::istreambuf_iterator<char>(in),{});if(!Parse(text,s.config))VrvLog("Video editing: invalid settings file; defaults kept");}
    // A stored profile may predate the ordered-passes dependency, so the HDR row
    // shows what the take will really record.
    if(s.config.Get("capture.ordered")!=0)s.config.values["capture.hdr"]=1;
    s.image=engine185::VerifiedApiImage(GetModuleHandleW(nullptr));if(!s.image)return;
    QueryPerformanceFrequency(&s.frequency);EnumWindows(FindWindow,0);
    if(s.window){SetLastError(0);const auto previous=SetWindowLongPtrW(s.window,GWLP_WNDPROC,reinterpret_cast<LONG_PTR>(&InputProc));if(previous)s.previous=reinterpret_cast<WNDPROC>(previous);else s.window=nullptr;}
    const HMODULE module=GetModuleHandleW(nullptr);
    const bool clock=s.clock.Install(module,ClockRva,ClockBytes,sizeof(ClockBytes),Clock);
    const unsigned char fovBytes[]={0x53,0x8b,0xdc,0x83,0xec,8,0x83,0xe4,0xf8,0x83,0xc4,4};
    const bool camera=messages::Readable(s.image+0x2be180,sizeof(fovBytes))&&!memcmp(s.image+0x2be180,fovBytes,sizeof(fovBytes))&&s.pose.Install(module,PoseRva,PoseBytes,sizeof(PoseBytes),Pose);
    const bool paint=s.paint.Install(module,PaintRva,PaintBytes,sizeof(PaintBytes),PaintGate,4,&s.maskActive);
    const bool reticle=s.reticle.Install(module,0x1b0eb8,DrawBytes,sizeof(DrawBytes),ReticleGate,0,&s.maskActive);
    const bool map=s.map.Install(module,0x1a96fc,MapBytes,sizeof(MapBytes),MapGate,0,&s.maskActive)&&s.mapFrame.Install(module,0x1a8e08,DrawBytes,sizeof(DrawBytes),MapGate,0,&s.maskActive);
    const bool cockpit=s.cockpit.Install(module,0x199729,DrawBytes,sizeof(DrawBytes),CockpitGate,0,&s.maskActive);
    const bool target=s.target.Install(module,0x1b9e70,DrawBytes,sizeof(DrawBytes),TargetGate,0,&s.maskActive)&&s.targetBlit.Install(module,0x1ba92e,MapBytes,sizeof(MapBytes),TargetGate,0,&s.maskActive);
    const unsigned char labelBytes[]={0x55,0x8b,0xec,0x83,0xec,0x1c};
    const bool labels=s.labels.Install(module,0x1b58e4,labelBytes,sizeof(labelBytes),LabelGate,0,&s.maskActive);
    auto& captureHost = frames::CaptureHost::Host();
    const bool capture=captureHost.Install(module,[](const char* text){VrvLog("%s",text);});
    wchar_t traceSeconds[5] = {};
    const DWORD traceLength = GetEnvironmentVariableW(L"VRV_PERF_CAPTURE", traceSeconds, _countof(traceSeconds));
    if(capture && traceLength && traceLength < _countof(traceSeconds)) {
        wchar_t* end = nullptr;
        const unsigned long seconds = std::wcstoul(traceSeconds, &end, 10);
        if(end && !*end && seconds && seconds <= 1800) {
            try {
                const auto folder = vrv::profile::Folder();
                if(!folder.empty()) {
                    const auto name = L"VRV-performance-" + std::to_wstring(GetCurrentProcessId()) + L"-" +
                        std::to_wstring(GetTickCount64()) + L".csv";
                    captureHost.ConfigurePerformance(std::filesystem::path(folder) / name, seconds);
                }
            } catch(const std::exception& error) {
                VrvLog("Performance capture: unavailable (%s)", error.what());
            }
        }
    }
    s.clockReady=clock;s.cameraReady=camera;s.installed=true;VrvLog("Video capture: %d",capture);VrvLog("Video editing: camera=%d raw mouse=%d solo clock=%d HUD controls=%d reticle=%d map=%d cockpit=%d target=%d labels=%d",camera,s.window!=nullptr,clock,paint,reticle,map,cockpit,target,labels);
}
void ArmPerformance() { frames::CaptureHost::Host().ArmPerformance(); }
void End() {
    auto& s=S();frames::CaptureHost::Host().Shutdown();s.podReturn=0;s.scale=s.resume=1;s.timeClock={};s.mask=s.maskActive=s.mouse=false;RestoreLens();Hide();
    RestorePodPhysics();
    aiscript::Reset();
    if(s.window&&IsWindow(s.window)&&reinterpret_cast<WNDPROC>(GetWindowLongPtrW(s.window,GWLP_WNDPROC))==InputProc){SetWindowLongPtrW(s.window,GWLP_WNDPROC,reinterpret_cast<LONG_PTR>(s.previous));s.window=nullptr;s.previous=nullptr;}
    // A later subclass may still delegate here. Our module is pinned by the
    // native observers; retain its predecessor until that chain is detached.
    bool ok=true;ok=s.clock.Remove()&&ok;ok=s.pose.Remove()&&ok;ok=s.paint.Remove()&&ok;
    ok=s.reticle.Remove()&&ok;ok=s.map.Remove()&&ok;ok=s.mapFrame.Remove()&&ok;ok=s.cockpit.Remove()&&ok;
    ok=s.target.Remove()&&ok;ok=s.targetBlit.Remove()&&ok;
    ok=s.labels.Remove()&&ok;
    if(!ok)VrvLog("Video editing: a native adapter could not be restored");s.installed=s.clockReady=s.cameraReady=false;s.image=nullptr;s.hud.clear();s.rig.ready=false;
}
void Open(float hudScale) {
    S().uiScale=hudScale>0?hudScale:1;
    if(!S().installed)return;IFace_Deactivate("|VrvGamePrefs");IFace_Deactivate("|VrvHudTuner");
    S().open=true;S().binding=-1;for(bool& key:S().uiKeys)key=true;IFace_SetInteger(Press,0);IFace_Activate(Window);Refresh();
}
frames::DepthSettings CaptureDepthSettings(){return S().config.DepthOptions();}
int CameraPodReturnCraft(){return S().podReturn;}
bool Shown(){return S().open&&IFace_IsActive(Window+1);}
bool FreeCameraActive(){return Mode()==10&&!IFace_IsActive("EditMenu");}
void Hide(){if(S().open)IFace_Deactivate(Window);S().open=false;S().binding=-1;}
void Update() {
    auto& s=S();if(!s.installed||GetCurWorld()!=0)return;
    const auto now=GetTickCount64();if(now-s.lastUpdate<15)return;s.lastUpdate=now;
    frames::CaptureHost::Host().FlushPerformance();
    ApplyPodPhysics();
    if(s.scale!=1&&!TimeAllowed())s.scale=s.resume=1;
    if(IsNetworkOn())aiscript::Reset();
    // A take that fails or completes while the panel is closed must not pass
    // unnoticed; the host only reports states it actually reached.
    const auto capture=frames::CaptureHost::Host().State();
    if(capture!=s.captureState) {
        s.captureState=capture;
        if(capture==frames::CaptureState::Failed){const std::string text="Frame recording failed: "+frames::CaptureHost::Host().Detail();s.status=text;AddToMessagesBox(text.c_str());VrvLog("%s",text.c_str());}
        else if(capture==frames::CaptureState::Complete){const std::string text="Take complete: "+frames::CaptureHost::Host().Detail();s.status=text;AddToMessagesBox(text.c_str());VrvLog("%s",text.c_str());}
        else if(capture==frames::CaptureState::Recording)VrvLog("Video capture: recording native frames");
    }
    s.maskActive=s.mask||CleanFreeview();
    if(!Front()){s.mouse=false;InterlockedExchange(&s.mouseX,0);InterlockedExchange(&s.mouseY,0);return;}
    const bool quick=Down(VK_CONTROL)&&Down(VK_OEM_2)&&!Down(VK_SHIFT)&&!Down(VK_MENU);
    if(quick&&!s.quickHeld&&KeysFree()&&!IsNetworkOn()&&cheats::State("game.cheat bzeditor")==1){if(s.open)Hide();else Open(HudScale());}
    s.quickHeld=quick;
    const bool free=KeysFree()&&!s.open;const int modifiers=(Down(VK_SHIFT)?Shift:0)|(Down(VK_CONTROL)?Control:0)|(Down(VK_MENU)?Alt:0);
    for(int a=0;a<ActionCount;++a) {
        const int key=s.config.Key(a);const bool down=key&&Down(key&255)&&Matches(key,key&255,modifiers);
        if(free&&down&&!s.hotkeys[a])ActionAt(a);s.hotkeys[a]=down;
    }
    s.maskActive=s.mask||CleanFreeview();
    if(s.maskActive&&(!s.lastHud||now-s.lastHud>=250)){CacheHud();s.lastHud=now;}
    if(!s.maskActive)s.lastHud=0;
    if(s.open){CaptureBinding();const int code=IFace_GetInteger(Press);if(code){IFace_SetInteger(Press,0);Pressed(code);}Refresh();}
}
void Keyboard(const hudtune::Keys& k) {
    auto& s=S();const bool keys[]={k.up,k.down,k.left,k.right,k.enter,k.back,k.pageUp,k.pageDown,k.toggle};
    if(s.binding>=0){for(int i=0;i<9;++i)s.uiKeys[i]=keys[i];return;}
    if(s.editing) {
        // While the folder text box is open it owns Enter, Backspace and
        // Ctrl+.; Backspace must not close the panel mid-typing.
        if(keys[4]&&!s.uiKeys[4])CommitPathEdit();
        else if(keys[5]&&!s.uiKeys[5])PathBackspace();
        else if(keys[8]&&!s.uiKeys[8])CancelPathEdit();
        for(int i=0;i<9;++i)s.uiKeys[i]=keys[i];return;
    }
    for(int i=0;i<9;++i){if(keys[i]&&!s.uiKeys[i]) {
        if(i<2){const int count=static_cast<int>(SectionRows().size());s.row=(s.row+count+(i?1:-1))%count;}
        else if(i<5)Change(s.row,i==2?-1:1);
        else if(i==6||i==7){s.section=(s.section+SectionCount+(i==6?-1:1))%SectionCount;s.row=0;}
        else Hide();Refresh();
    }s.uiKeys[i]=keys[i];}
}
void Click(int x,int y,int width,int height) {
    S().uiScale=HudScale();float xx=0,yy=0;if(!ToPanel(x,y,width,height,S().uiScale,xx,yy))return;
    if(const int code=HitCode(xx,yy)){Pressed(code);return;}
    if(yy>=UiTop&&yy<UiTop+UiRows*UiPitch) {
        const int row=static_cast<int>((yy-UiTop)/UiPitch);if(yy>=UiTop+row*UiPitch+12)return;
        if(xx>=0&&xx<604){S().row=row;Refresh();}return;
    }
}
} }
