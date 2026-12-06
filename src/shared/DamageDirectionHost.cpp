#include <ScriptUtils.h>
#include "DamageDirectionHost.h"
#include "DamageDirection.h"
#include "HostPolicy.h"
#include "CombatEvents.h"
#include "EngineDamageFlash.h"
#include "FrameGuard.h"
#include "PresentationDiskCache.h"
#include "WorkshopBootstrap.h"
#include "SatelliteRtsHost.h"
#include "VrvLog.h"
#include "GamePrefs.h"
#include "ProfilePath.h"
#include <windows.h>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <utility>

namespace vrv { namespace damagedirection {
namespace {
struct State {
    Timeline timeline,maskTimeline,aimTimeline;
    SmoothClock clock;
    Settings settings,renderedSettings;
    int viewportWidth=0,viewportHeight=0;
    int left=0,top=0,right=0,bottom=0;
    Style rendered,cachedStyle;
    double cachedDuration=0.6;
    bool started=false,ready=false,failed=false,hudVisible=false,callbacksRegistered=false;
    int generation=0,ship=0;
    float scale=0;
    double last=-1;
    std::string root,maskRoot,aimRoot;
    std::array<int,EdgeCount> shown{{-1,-1,-1,-1}},maskShown{{-1,-1,-1,-1}},aimShown{{-1,-1,-1,-1}};
    std::array<bool,EdgeCount> edgeActive{},maskActive{},aimActive{};
    std::array<bool,EdgeCount> edgePosSet{},maskPosSet{},aimPosSet{};
    std::array<std::pair<int,int>,EdgeCount> edgePos{},maskPos{},aimPos{};
};
State& S() {static State state;return state;}
NativeDamageFlash native;
double WallSeconds() {
    static const double invFreq=[]{
        LARGE_INTEGER freq{};
        return QueryPerformanceFrequency(&freq)&&freq.QuadPart>0?1.0/static_cast<double>(freq.QuadPart):0.0;
    }();
    if(invFreq<=0.0) return 0.0;
    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    return static_cast<double>(now.QuadPart)*invFreq;
}
void FormatEdge(char* out,size_t cap,const std::string& root,Edge edge) {
    std::snprintf(out,cap,"%s%s",root.c_str(),EdgeId(edge));
}
void FormatFrame(char* out,size_t cap,const char* edgeName,int frame) {
    std::snprintf(out,cap,"%s.F%d",edgeName,frame);
}
void HideAim() {
    auto& s=S();
    if(!s.ready) return;
    char name[96];
    for(int edge=0;edge<EdgeCount;++edge) {
        if(!s.aimActive[edge]&&s.aimShown[edge]<0) continue;
        FormatEdge(name,sizeof(name),s.aimRoot,static_cast<Edge>(edge));
        IFace_Deactivate(name);
        s.aimShown[edge]=-1;s.aimActive[edge]=false;s.aimPosSet[edge]=false;
    }
}
void Hide() {
    auto& s=S();
    if(!s.ready) return;
    char name[96];
    for(int edge=0;edge<EdgeCount;++edge) {
        const auto e=static_cast<Edge>(edge);
        FormatEdge(name,sizeof(name),s.root,e);IFace_Deactivate(name);
        FormatEdge(name,sizeof(name),s.maskRoot,e);IFace_Deactivate(name);
        FormatEdge(name,sizeof(name),s.aimRoot,e);IFace_Deactivate(name);
        s.shown[edge]=s.maskShown[edge]=s.aimShown[edge]=-1;
        s.edgeActive[edge]=s.maskActive[edge]=s.aimActive[edge]=false;
        s.edgePosSet[edge]=s.maskPosSet[edge]=s.aimPosSet[edge]=false;
    }
}
int Value(const char* key,int low,int high) {return std::clamp(IFace_GetInteger(key),low,high);}
Style CurrentStyle() {
    return {Value("vrv.view.hitflash",0,100),Value("vrv.view.hitred",0,255),
        Value("vrv.view.hitgreen",0,255),Value("vrv.view.hitblue",0,255)};
}
double Duration() {return Value("vrv.view.hittime",1,20)*.1;}
bool Same(Style a,Style b) {return a.opacity==b.opacity&&a.red==b.red&&a.green==b.green&&a.blue==b.blue;}
void HideFrames(const char* name) {
    char frameName[112];
    for(int frame=0;frame<FadeLevels;++frame) {
        FormatFrame(frameName,sizeof(frameName),name,frame);
        IFace_Deactivate(frameName);
    }
}
bool Rebuild(Style style,float scale,int width,int height) {
    auto& s=S();
    const auto id=std::to_string(s.generation+1),root="VrvDamageDirection"+id,maskRoot="VrvDamageShade"+id,
        aimRoot="VrvDamageAim"+id,cfg="vrv_damage_direction"+id+".cfg";
    // P1-06: Persistent dependency-aware disk cache for the 12 rendered DDS atlases + CFG.
    std::map<std::string,std::string> files;
    bool cacheHit = false;
    const std::wstring profile = vrv::profile::Folder();
    std::string depKey;
    vrv::prescache::DiskBundleCache diskCache;
    if(!profile.empty()) {
        diskCache.rootDir = std::filesystem::path(profile) / L"PresentationCache";
        diskCache.maxSlots = 16;
        char kbuf[160];
        std::snprintf(kbuf, sizeof(kbuf),
            "dd-v1|%s|%d,%d,%d,%d|%.4f|%dx%d",
            id.c_str(), style.opacity, style.red, style.green, style.blue,
            static_cast<double>(scale), width, height);
        depKey = kbuf;
        for(const auto& f : Fields) {
            depKey.push_back(',');
            depKey += std::to_string(s.settings.*(f.member));
        }
        cacheHit = diskCache.Load("damagedir-v1", depKey, files);
    }
    if(!cacheHit) {
        files=PresentationFiles(style,s.settings,scale,root,maskRoot,aimRoot,cfg,width,height);
        if(!files.empty() && !depKey.empty()) diskCache.Store("damagedir-v1", depKey, files);
    }
    if(files.empty()||!MountDamageDirectionFiles(files,cfg,s.generation+1)) return false;
    // Indexed CFG bytes do not prove that every native control was created.
    // Refuse replacement before suppressing the stock flash if any is absent.
    for(int edge=0;edge<EdgeCount;++edge)
        for(const auto& layer:{root,maskRoot,aimRoot})
            if(!Vrv185IFaceSetPosition(("|"+layer+EdgeId(static_cast<Edge>(edge))).c_str(),0,0))return false;
    Hide();s.root="|"+root;s.maskRoot="|"+maskRoot;s.aimRoot="|"+aimRoot;++s.generation;s.scale=scale;s.rendered=style;s.ready=true;
    s.renderedSettings=s.settings;s.viewportWidth=width;s.viewportHeight=height;
    char name[96];
    for(int edge=0;edge<EdgeCount;++edge)
        for(const auto* layer:{&s.root,&s.maskRoot,&s.aimRoot}) {
            FormatEdge(name,sizeof(name),*layer,static_cast<Edge>(edge));
            HideFrames(name);
        }
    Hide();return true;
}
bool AnyShown(const State& s) {
    for(int i=0;i<EdgeCount;++i)
        if(s.edgeActive[i]||s.maskActive[i]||s.aimActive[i]) return true;
    return false;
}
bool RefreshViewport(State& s) {
    int left=0,top=0,right=0,bottom=0;
    if(!Vrv185GetHudViewport(left,top,right,bottom)||right<=left||bottom<=top) return false;
    if(left!=s.left||top!=s.top||right!=s.right||bottom!=s.bottom) {
        s.left=left;s.top=top;s.right=right;s.bottom=bottom;
        s.edgePosSet.fill(false);s.maskPosSet.fill(false);s.aimPosSet.fill(false);
    }
    return true;
}
void Present(bool aimOnly) {
    auto& s=S();
    if(!s.started||!s.ready||s.failed||!s.hudVisible||GetCurWorld()!=0) return;
    const double iconDuration=s.cachedDuration;
    const double maskDuration=s.settings.maskTime*.1;
    const double aimDuration=s.settings.aimTime*.1;
    const double now=s.clock.Sample(GetTime(),WallSeconds(),false);
    const bool anyLive=s.timeline.AnyActive(now,iconDuration)||
        s.maskTimeline.AnyActive(now,maskDuration)||
        s.aimTimeline.AnyActive(now,aimDuration);
    if(!anyLive&&!AnyShown(s)) return;
    if(!RefreshViewport(s)) {Hide();return;}
    char name[96],frameName[112];
    if(!aimOnly) {
        for(bool mask:{true,false}) {
            const auto& timeline=mask?s.maskTimeline:s.timeline;
            const double dur=mask?maskDuration:iconDuration;
            const bool enabled=mask?(s.settings.mask&&s.settings.maskStrength>0):
                (s.settings.icons&&s.cachedStyle.opacity>0);
            auto& shownArr=mask?s.maskShown:s.shown;
            auto& activeArr=mask?s.maskActive:s.edgeActive;
            auto& posSetArr=mask?s.maskPosSet:s.edgePosSet;
            auto& posArr=mask?s.maskPos:s.edgePos;
            const auto& layerRoot=mask?s.maskRoot:s.root;
            for(int i=0;i<EdgeCount;++i) {
                const auto edge=static_cast<Edge>(i);
                const int frame=enabled?timeline.Frame(edge,now,dur):-1;
                if(frame<0) {
                    if(activeArr[i]||shownArr[i]>=0) {
                        FormatEdge(name,sizeof(name),layerRoot,edge);
                        IFace_Deactivate(name);
                        shownArr[i]=-1;activeArr[i]=false;posSetArr[i]=false;
                    }
                    continue;
                }
                FormatEdge(name,sizeof(name),layerRoot,edge);
                const auto rect=Placement(s.settings,edge,mask,s.scale,s.left,s.top,s.right,s.bottom);
                if(!posSetArr[i]||posArr[i].first!=rect.x||posArr[i].second!=rect.y) {
                    if(!Vrv185IFaceSetPosition(name,rect.x,rect.y)) {
                        Hide();native.Remove();s.failed=true;
                        VrvLog("Incoming damage: owned HUD control unavailable; stock damage flash restored");return;
                    }
                    posArr[i]={rect.x,rect.y};posSetArr[i]=true;
                }
                if(!activeArr[i]||!IFace_IsActive(name)) {
                    IFace_Activate(name);HideFrames(name);shownArr[i]=-1;activeArr[i]=true;
                }
                if(shownArr[i]!=frame) {
                    if(shownArr[i]>=0) {
                        FormatFrame(frameName,sizeof(frameName),name,shownArr[i]);
                        IFace_Deactivate(frameName);
                    }
                    FormatFrame(frameName,sizeof(frameName),name,frame);
                    IFace_Activate(frameName);
                    shownArr[i]=frame;
                }
            }
        }
    }
    // The arrows follow the real reticle at render FPS, offsets and all; without a
    // recent anchor only this layer stays hidden, the screen-edge layers remain.
    const bool aimActiveNow=s.settings.aim&&s.settings.aimAlpha>0&&s.aimTimeline.AnyActive(now,aimDuration);
    if(!aimActiveNow) {HideAim();return;}
    float reticleX=0,reticleY=0;
    if(!Vrv185GetReticleScreenPosition(reticleX,reticleY)) {HideAim();return;}
    for(int i=0;i<EdgeCount;++i) {
        const auto edge=static_cast<Edge>(i);
        const int frame=s.aimTimeline.Frame(edge,now,aimDuration);
        if(frame<0) {
            if(s.aimActive[i]||s.aimShown[i]>=0) {
                FormatEdge(name,sizeof(name),s.aimRoot,edge);
                IFace_Deactivate(name);
                s.aimShown[i]=-1;s.aimActive[i]=false;s.aimPosSet[i]=false;
            }
            continue;
        }
        const auto rect=AimPlacement(s.settings,edge,s.scale,reticleX,reticleY,s.left,s.top,s.right,s.bottom);
        if(!rect.w) {HideAim();return;}
        FormatEdge(name,sizeof(name),s.aimRoot,edge);
        if(!s.aimPosSet[i]||s.aimPos[i].first!=rect.x||s.aimPos[i].second!=rect.y) {
            if(!Vrv185IFaceSetPosition(name,rect.x,rect.y)) {
                Hide();native.Remove();s.failed=true;
                VrvLog("Incoming damage: reticle arrow control unavailable; stock damage flash restored");return;
            }
            s.aimPos[i]={rect.x,rect.y};s.aimPosSet[i]=true;
        }
        if(!s.aimActive[i]||!IFace_IsActive(name)) {
            IFace_Activate(name);HideFrames(name);s.aimShown[i]=-1;s.aimActive[i]=true;
        }
        if(s.aimShown[i]!=frame) {
            if(s.aimShown[i]>=0) {
                FormatFrame(frameName,sizeof(frameName),name,s.aimShown[i]);
                IFace_Deactivate(frameName);
            }
            FormatFrame(frameName,sizeof(frameName),name,frame);
            IFace_Activate(frameName);
            s.aimShown[i]=frame;
        }
    }
}
void RenderFrame() {Present(false);}
void __cdecl FollowReticle() {Present(true);}
// Read the same four-row transform whose front/position the SDK exports.
// Preserve camera roll: deriving right from a world-up cross product flips
// the side indication in rolled or vertical views.
bool Camera(Vec& right,Vec& up,Vec& front) {
    static unsigned char* verifiedImg=nullptr;
    static const unsigned char* verifiedCam=nullptr;
    const auto liveMod=GetModuleHandleW(nullptr);
    unsigned char* image=nullptr;
    if(verifiedImg && verifiedImg==reinterpret_cast<unsigned char*>(liveMod)) {
        image=verifiedImg;
    } else {
        image=messages::VerifiedImage(liveMod);
        if(!image||!messages::Readable(image+0xda71c,6)||!messages::Readable(image+0x5fc298,4)) return false;
        const unsigned char load[]={0x8b,0x15};
        if(std::memcmp(image+0xda71c,load,2)||
           *reinterpret_cast<unsigned char* const*>(image+0xda71e)!=image+0x5fc298) return false;
        verifiedImg=image;
    }
    const auto* camera=*reinterpret_cast<const unsigned char* const*>(image+0x5fc298);
    if(!camera) return false;
    if(camera!=verifiedCam) {
        if(!messages::Readable(camera,0x90)) return false;
        verifiedCam=camera;
    }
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
    auto& s=S();
    if(s.callbacksRegistered) {
        Vrv185RemoveReticleDrawCallback(&FollowReticle);
        vrv::combat::RemoveRenderObserver(&RenderFrame);
        s.callbacksRegistered=false;
    }
    Hide();S()=State();
    if(!native.Remove()) VrvLog("Incoming damage: native fade restore refused (foreign patch or inaccessible bytes)");
}
void SetSettings(const Settings& settings){S().settings=Clamped(settings);}
const Settings& CurrentSettings(){return S().settings;}
void Begin() {
    if(GetCurWorld()!=0)return;
    Release();auto& s=S();s.started=true;
    Vrv185AddReticleDrawCallback(&FollowReticle);
    vrv::combat::AddRenderObserver(&RenderFrame);
    s.callbacksRegistered=true;
    const auto folder=vrv::profile::Folder();if(folder.empty())return;
    std::ifstream input(std::filesystem::path(folder)/L"VRV-prefs.txt",std::ios::binary);
    gameprefs::Values profileValues;
    if(input&&gameprefs::Parse(std::string(std::istreambuf_iterator<char>(input),{}),profileValues))
        s.settings=SettingsFromValues(profileValues);
}
void Update() {
    auto& s=S();if(!s.started||GetCurWorld()!=0||s.failed)return;
    if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::ScreenEffects)) {
        s.hudVisible=false;
        Hide();
        if(native.Active()) native.Remove();
        return;
    }
    const double simNow=GetTime();
    int ship=GetPlayerHandle(GetLocalPlayerTeamNumber());
    if(ship!=s.ship||(s.last>=0&&simNow<s.last)) {
        s.timeline.Reset();s.maskTimeline.Reset();s.aimTimeline.Reset();s.clock.Reset();
        Hide();s.ship=ship;
    }
    s.last=simNow;
    const auto style=CurrentStyle();float scale=RuntimeHudScale();
    if(!std::isfinite(scale)||scale<.5f||scale>8) {s.hudVisible=false;Hide();return;}
    if(!RefreshViewport(s)){s.hudVisible=false;Hide();return;}
    const int width=s.right-s.left,height=s.bottom-s.top;
    s.cachedStyle=style;s.cachedDuration=Duration();
    const bool rebuild=!s.ready||!Same(style,s.rendered)||scale!=s.scale||!SameSettings(s.settings,s.renderedSettings)||
       width!=s.viewportWidth||height!=s.viewportHeight;
    // T-1066: a rebuild deferred by the slow-frame guard must not read as a
    // failure (s.failed removes the indicators for the whole mission); keep the
    // mounted set and rebuild after the frames recover. The first set still runs.
    if(rebuild&&(!vrv::perf::Slow()||!s.ready)) {
        if(!Rebuild(style,scale,width,height)||!native.Install(GetModuleHandleW(nullptr))) {
            s.hudVisible=false;Hide();native.Remove();s.failed=true;
            VrvLog("Incoming damage: replacement unavailable (runtime stream or native signature); stock flash retained");return;
        }
        VrvLog("Incoming damage: edge indicators, edge masks and reticle arrows, native damage flash replaced");
    }
    s.hudVisible=ship&&IsAlive(ship)&&IFace_GetInteger("options.entered")==0&&
        IFace_IsActive("StatusPanel")&&!vrv::satrts::IsSatelliteActive();
    if(!s.hudVisible) {
        // Hold sub-tick smooth clock paused while HUD is hidden (e.g. Esc pause).
        s.clock.Sample(simNow,WallSeconds(),true);
        Hide();return;
    }
    Present(false);
}
void ObserveDamage(int world,int victim,int owner,int source,float amount) {
    auto& s=S();
    if(!s.started||!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::ScreenEffects)||world!=0||GetCurWorld()!=0||!std::isfinite(amount)||amount<=0||
       !victim||victim!=GetPlayerHandle(GetLocalPlayerTeamNumber())||!IsAlive(victim))return;
    if(s.ship!=victim) {s.timeline.Reset();s.maskTimeline.Reset();s.aimTimeline.Reset();s.clock.Reset();s.ship=victim;}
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
    const double simNow=GetTime();
    s.clock.Anchor(simNow,WallSeconds());
    s.timeline.Hit(weights,simNow,Duration());
    s.maskTimeline.Hit(weights,simNow,s.settings.maskTime*.1);
    s.aimTimeline.Hit(weights,simNow,s.settings.aimTime*.1);
    if(s.hudVisible&&s.ready&&!s.failed) Present(false);
}
} }
