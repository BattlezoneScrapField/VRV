#include <ScriptUtils.h>
#include "DamageDirectionHost.h"
#include "DamageDirection.h"
#include "EngineDamageFlash.h"
#include "WorkshopBootstrap.h"
#include "SatelliteRtsHost.h"
#include "VrvLog.h"
#include "GamePrefs.h"
#include "ProfilePath.h"
#include <filesystem>
#include <fstream>
#include <iterator>

namespace vrv { namespace damagedirection {
namespace {
struct State {
    Timeline timeline,maskTimeline,aimTimeline;
    Settings settings,renderedSettings;
    int viewportWidth=0,viewportHeight=0;
    Style rendered;
    bool started=false,ready=false,failed=false;
    int generation=0,ship=0;
    float scale=0;
    double last=-1;
    std::string root,maskRoot,aimRoot;
    std::array<int,EdgeCount> shown{{-1,-1,-1,-1}},maskShown{{-1,-1,-1,-1}},aimShown{{-1,-1,-1,-1}};
};
State& S() {static State state;return state;}
NativeDamageFlash native;
void Hide() {
    auto& s=S();
    if(!s.ready) return;
    for(int edge=0;edge<EdgeCount;++edge) {
        const auto id=EdgeId(static_cast<Edge>(edge));
        IFace_Deactivate((s.root+id).c_str());IFace_Deactivate((s.maskRoot+id).c_str());
        IFace_Deactivate((s.aimRoot+id).c_str());
        s.shown[edge]=s.maskShown[edge]=s.aimShown[edge]=-1;
    }
}
void HideAim() {
    auto& s=S();
    if(!s.ready) return;
    for(int edge=0;edge<EdgeCount;++edge) {
        IFace_Deactivate((s.aimRoot+EdgeId(static_cast<Edge>(edge))).c_str());
        s.aimShown[edge]=-1;
    }
}
int Value(const char* key,int low,int high) {return std::clamp(IFace_GetInteger(key),low,high);}
Style CurrentStyle() {
    return {Value("vrv.view.hitflash",0,100),Value("vrv.view.hitred",0,255),
        Value("vrv.view.hitgreen",0,255),Value("vrv.view.hitblue",0,255)};
}
double Duration() {return Value("vrv.view.hittime",1,20)*.1;}
bool Same(Style a,Style b) {return a.opacity==b.opacity&&a.red==b.red&&a.green==b.green&&a.blue==b.blue;}
void HideFrames(const std::string& name) {
    for(int frame=0;frame<FadeLevels;++frame) IFace_Deactivate((name+".F"+std::to_string(frame)).c_str());
}
bool Rebuild(Style style,float scale,int width,int height) {
    auto& s=S();
    const auto id=std::to_string(s.generation+1),root="VrvDamageDirection"+id,maskRoot="VrvDamageShade"+id,
        aimRoot="VrvDamageAim"+id,cfg="vrv_damage_direction"+id+".cfg";
    if(!MountDamageDirectionFiles(PresentationFiles(style,s.settings,scale,root,maskRoot,aimRoot,cfg,width,height),cfg,s.generation+1)) return false;
    // Indexed CFG bytes do not prove that every native control was created.
    // Refuse replacement before suppressing the stock flash if any is absent.
    for(int edge=0;edge<EdgeCount;++edge)
        for(const auto& layer:{root,maskRoot,aimRoot})
            if(!Vrv185IFaceSetPosition(("|"+layer+EdgeId(static_cast<Edge>(edge))).c_str(),0,0))return false;
    Hide();s.root="|"+root;s.maskRoot="|"+maskRoot;s.aimRoot="|"+aimRoot;++s.generation;s.scale=scale;s.rendered=style;s.ready=true;
    s.renderedSettings=s.settings;s.viewportWidth=width;s.viewportHeight=height;
    for(int edge=0;edge<EdgeCount;++edge)for(const auto& layer:{s.root,s.maskRoot,s.aimRoot})HideFrames(layer+EdgeId(static_cast<Edge>(edge)));
    Hide();return true;
}
// Read the same four-row transform whose front/position the SDK exports.
// Preserve camera roll: deriving right from a world-up cross product flips
// the side indication in rolled or vertical views.
bool Camera(Vec& right,Vec& up,Vec& front) {
    auto* image=messages::VerifiedImage(GetModuleHandleW(nullptr));
    if(!image||!messages::Readable(image+0xda71c,6)||!messages::Readable(image+0x5fc298,4)) return false;
    const unsigned char load[]={0x8b,0x15};
    if(std::memcmp(image+0xda71c,load,2)||
       *reinterpret_cast<unsigned char* const*>(image+0xda71e)!=image+0x5fc298) return false;
    const auto* camera=*reinterpret_cast<const unsigned char* const*>(image+0x5fc298);
    if(!messages::Readable(camera,0x90)) return false;
    std::memcpy(&right,camera+0x50,sizeof(right));std::memcpy(&up,camera+0x60,sizeof(up));
    std::memcpy(&front,camera+0x70,sizeof(front));
    Vec r,u,f;
    return Unit(right,r)&&Unit(up,u)&&Unit(front,f)&&std::fabs(Dot(r,u))<=.05f&&
        std::fabs(Dot(r,f))<=.05f&&std::fabs(Dot(u,f))<=.05f;
}
Vec Position(int h) {const auto p=GetPosition(h);return {p.x,p.y,p.z};}
Vec Difference(Vec a,Vec b) {return {a.x-b.x,a.y-b.y,a.z-b.z};}
}
bool ReplacesNativeFlash() {return S().ready&&native.Active();}
void Release() {
    Hide();S()=State();
    if(!native.Remove()) VrvLog("Incoming damage: native fade restore refused (foreign patch or inaccessible bytes)");
}
void SetSettings(const Settings& settings){S().settings=Clamped(settings);}
const Settings& CurrentSettings(){return S().settings;}
void Begin() {
    if(GetCurWorld()!=0)return;
    Release();auto& s=S();s.started=true;
    const auto folder=vrv::profile::Folder();if(folder.empty())return;
    std::ifstream input(std::filesystem::path(folder)/L"VRV-prefs.txt",std::ios::binary);
    gameprefs::Values profileValues;
    if(input&&gameprefs::Parse(std::string(std::istreambuf_iterator<char>(input),{}),profileValues))
        s.settings=SettingsFromValues(profileValues);
}
void Update() {
    auto& s=S();if(!s.started||GetCurWorld()!=0||s.failed)return;
    const double now=GetTime();
    int ship=GetPlayerHandle(GetLocalPlayerTeamNumber());
    if(ship!=s.ship||(s.last>=0&&now<s.last)) {s.timeline.Reset();s.maskTimeline.Reset();s.aimTimeline.Reset();Hide();s.ship=ship;}
    s.last=now;
    const auto style=CurrentStyle();float scale=RuntimeHudScale();
    if(!std::isfinite(scale)||scale<.5f||scale>8) {Hide();return;}
    int left=0,top=0,right=0,bottom=0;
    if(!Vrv185GetHudViewport(left,top,right,bottom)||right<=left||bottom<=top){Hide();return;}
    if(!s.ready||!Same(style,s.rendered)||scale!=s.scale||!SameSettings(s.settings,s.renderedSettings)||
       right-left!=s.viewportWidth||bottom-top!=s.viewportHeight) {
        if(!Rebuild(style,scale,right-left,bottom-top)||!native.Install(GetModuleHandleW(nullptr))) {
            Hide();native.Remove();s.failed=true;
            VrvLog("Incoming damage: replacement unavailable (runtime stream or native signature); stock flash retained");return;
        }
        VrvLog("Incoming damage: edge indicators, edge masks and reticle arrows, native damage flash replaced");
    }
    if(!ship||!IsAlive(ship)||IFace_GetInteger("options.entered")!=0||
       !IFace_IsActive("StatusPanel")||vrv::satrts::IsSatelliteActive()) {Hide();return;}
    for(bool mask:{true,false})for(int i=0;i<EdgeCount;++i) {
        const auto edge=static_cast<Edge>(i);const auto name=(mask?s.maskRoot:s.root)+EdgeId(edge);
        const auto& timeline=mask?s.maskTimeline:s.timeline;
        const bool enabled=mask?s.settings.mask&&s.settings.maskStrength>0:s.settings.icons&&style.opacity>0;
        const int frame=enabled?timeline.Frame(edge,now,mask?s.settings.maskTime*.1:Duration()):-1;
        auto& shown=mask?s.maskShown[i]:s.shown[i];
        if(frame<0) {IFace_Deactivate(name.c_str());shown=-1;continue;}
        const auto rect=Placement(s.settings,edge,mask,scale,left,top,right,bottom);
        if(!Vrv185IFaceSetPosition(name.c_str(),rect.x,rect.y)) {
            Hide();native.Remove();s.failed=true;
            VrvLog("Incoming damage: owned HUD control unavailable; stock damage flash restored");return;
        }
        if(!IFace_IsActive(name.c_str())) {IFace_Activate(name.c_str());HideFrames(name);shown=-1;}
        if(shown!=frame) {
            if(shown>=0)IFace_Deactivate((name+".F"+std::to_string(shown)).c_str());
            IFace_Activate((name+".F"+std::to_string(frame)).c_str());shown=frame;
        }
    }
    // The arrows follow the real reticle, offsets and all; without a recent
    // anchor only this layer stays hidden, the screen-edge layers remain.
    float reticleX=0,reticleY=0;
    const bool aimEnabled=s.settings.aim&&s.settings.aimAlpha>0&&
        Vrv185GetReticleScreenPosition(reticleX,reticleY);
    if(!aimEnabled) {HideAim();return;}
    const double aimDuration=s.settings.aimTime*.1;
    for(int i=0;i<EdgeCount;++i) {
        const auto edge=static_cast<Edge>(i);const std::string name=s.aimRoot+EdgeId(edge);
        const int frame=s.aimTimeline.Frame(edge,now,aimDuration);
        if(frame<0) {IFace_Deactivate(name.c_str());s.aimShown[i]=-1;continue;}
        const auto rect=AimPlacement(s.settings,edge,scale,reticleX,reticleY,left,top,right,bottom);
        if(!rect.w) {HideAim();return;}
        if(!Vrv185IFaceSetPosition(name.c_str(),rect.x,rect.y)) {
            Hide();native.Remove();s.failed=true;
            VrvLog("Incoming damage: reticle arrow control unavailable; stock damage flash restored");return;
        }
        if(!IFace_IsActive(name.c_str())) {IFace_Activate(name.c_str());HideFrames(name);s.aimShown[i]=-1;}
        if(s.aimShown[i]!=frame) {
            if(s.aimShown[i]>=0)IFace_Deactivate((name+".F"+std::to_string(s.aimShown[i])).c_str());
            IFace_Activate((name+".F"+std::to_string(frame)).c_str());s.aimShown[i]=frame;
        }
    }
}
void ObserveDamage(int world,int victim,int owner,int source,float amount) {
    auto& s=S();
    if(!s.started||world!=0||GetCurWorld()!=0||!std::isfinite(amount)||amount<=0||
       !victim||victim!=GetPlayerHandle(GetLocalPlayerTeamNumber())||!IsAlive(victim))return;
    if(s.ship!=victim) {s.timeline.Reset();s.maskTimeline.Reset();s.aimTimeline.Reset();s.ship=victim;}
    Vec right,up,front;
    if(!Camera(right,up,front))return;
    const auto center=Position(victim);
    Weights weights{};
    // A live projectile/explosion location is stronger directional evidence
    // than its owner's current position. Coincident/absent sources fall back
    // to the attacker, then a non-directional four-edge environmental hit.
    for(const int candidate:{source,owner}) {
        if(!candidate||candidate==victim||!IsAround(candidate))continue;
        weights=Bearing(Difference(Position(candidate),center),right,up,front);
        if(std::any_of(weights.begin(),weights.end(),[](float w){return w>0;}))break;
    }
    if(std::none_of(weights.begin(),weights.end(),[](float w){return w>0;}))weights={1,1,1,1};
    const float strength=HitStrength(amount,static_cast<float>(GetMaxHealth(victim)));
    for(float &weight:weights)weight*=strength;
    s.timeline.Hit(weights,GetTime(),Duration());
    s.maskTimeline.Hit(weights,GetTime(),s.settings.maskTime*.1);
    s.aimTimeline.Hit(weights,GetTime(),s.settings.aimTime*.1);
}
} }
