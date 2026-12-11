#include <ScriptUtils.h>
#include "AvionicsHost.h"
#include "Avionics.h"
#include "CombatEvents.h"
#include "EngineMessages.h"
#include "EngineThirdPerson.h"
#include "FrameGuard.h"
#include "WorldObjectIndex.h"
#include "GamePrefsHost.h"
#include "HudCursor.h"
#include "IFaceText.h"
#include "MapUtils.h"
#include "SatelliteRtsHost.h"
#include "VrvLog.h"
#include "WorkshopBootstrap.h"
#include <windows.h>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

namespace vrv { namespace avionics {
namespace {
// Contacts and missiles are sampled twice a second: one bounded handle scan,
// never per frame.
constexpr double kSAMPLE=0.5;
// Bounded log: the first track confirmations per mission, then a count.
constexpr int kLOGGED_TRACKS=24;
// MWS range: the scan is bounded to the same doubles as the ATR; a missile
// farther than this is not warned about (documented false negative).
constexpr float kMWS_RANGE=900.0f;
// The missile tone is more urgent than the track tone and has its own gate.
constexpr double kMISSILE_TONE_COOLDOWN=1.2;
// One restart attempt for an injected diagnostic failure, then recovery.
constexpr double kFAIL_RESTART=6.0;
struct BracketTarget {
    Handle handle=0;
    int kind=BracketTad;
    bool designated=false;
    bool missile=false;
    bool hostile=false;
    float shield=-1.0f;
    float lo[3]={-2.4f,-0.9f,-3.2f};
    float hi[3]={2.4f,1.6f,3.2f};
};
struct State {
    Settings settings,rendered;
    Tracker tracker;
    Contacts contacts;
    Missiles missiles;
    AudioGate gate,missileGate;
    bool started=false,ready=false,failed=false,announced=false,apdShown=false,warnShown=false,tadShown=false,boxShown=false;
    bool hudVisible=false,overlayActive=false;
    bool radarActive=false;
    bool nextDown=false,clearDown=false,cmsDown=false,modeDown=false;
    int generation=0,ship=0,viewportWidth=0,viewportHeight=0,warn=NoWarning,arrow=0,boxKind=-1,radarMode=RadarDem;
    int lastDefaultRlMode=-1;
    int left=0,top=0,right=0,bottom=0;
    int apdPosX=-99999,apdPosY=-99999,tadPosX=-99999,tadPosY=-99999,warnPosX=-99999,warnPosY=-99999;
    int confirmations=0,clears=0,tones=0,samples=0,arrows=0,designations=0;
    int missileEvents=0,cmsFires=0,cmsConfirmed=0,cmsFailed=0,cmsRefusals=0;
    int cmsCharges=0,restarted=0,injected=-1,lastTestFail=0;
    int designation=0;
    double lostAt=-1,cmsLast=-1,injectedAt=-1,modeBannerUntil=-1;
    float scale=0,mountedScale=0;
    double last=-1,lastRead=-1,lastSample=-1,lastTad=-1;
    std::string apdRoot,warnRoot,tadRoot,boxRoot,tone,missileTone,warnText;
    std::unordered_map<std::string,std::string> unitNames;
    int unitNameBudget=1;
    int tadWidth=0;
    std::array<std::string,kTAD_MAX_ROWS> tadText;
    std::array<int,kTAD_MAX_ROWS> tadRowColor{{-1,-1,-1,-1,-1,-1}};
    std::array<bool,kTAD_MAX_ROWS> tadRowBg{};
    std::array<int,kTAD_MAX_ROWS> tadRowArrow{};
    std::array<int,SubsystemCount> cell{{-1,-1,-1,-1,-1}},logged{{-1,-1,-1,-1,-1}};
    // Render-frame 3D overlay state (populated in Update, painted every frame at 144+ FPS).
    std::array<BracketTarget,kMAX_BRACKETS> brackets{};
    int bracketCount=0;
    Handle offScreenTarget=0;
    int offScreenKind=BracketThreat;
};
State& S() {static State state;return state;}

// A hidden window hides its controls; nothing else to undo.
void HideWarn() {
    auto& s=S();if(!s.ready||!s.warnShown)return;
    IFace_Deactivate(s.warnRoot.c_str());s.warn=NoWarning;s.arrow=0;s.warnShown=false;
    s.warnPosX=s.warnPosY=-99999;
}
void HideApd() {
    auto& s=S();if(!s.ready||!s.apdShown)return;
    IFace_Deactivate(s.apdRoot.c_str());s.cell.fill(-1);s.apdShown=false;
    s.apdPosX=s.apdPosY=-99999;
}
void HideTad() {
    auto& s=S();if(!s.ready||!s.tadShown)return;
    IFace_Deactivate(s.tadRoot.c_str());
    s.tadRowColor.fill(-1);s.tadRowBg.fill(false);s.tadRowArrow.fill(0);s.tadShown=false;s.lastTad=-1;
    s.tadPosX=s.tadPosY=-99999;
}
void HideBox() {
    auto& s=S();if(!s.ready||!s.boxShown||s.boxRoot.empty())return;
    IFace_Deactivate(s.boxRoot.c_str());s.boxKind=-1;s.boxShown=false;
}
void Hide() {
    auto& s=S();
    s.hudVisible=false;s.bracketCount=0;s.offScreenTarget=0;
    HideApd();HideWarn();HideTad();HideBox();
}
// Activating a window activates every control in it (probe 13.11.2026: all
// five colours of a cell and both banner lines drew on top of each other).
// Hide them all after it, as the incoming-damage indicators do, then show
// only the current state's.
void ShowApd() {
    auto& s=S();if(s.apdShown&&IFace_IsActive(s.apdRoot.c_str()))return;
    IFace_Activate(s.apdRoot.c_str());
    for(int i=0;i<SubsystemCount;++i)for(int c=0;c<StatusCount;++c)IFace_Deactivate(CellName(s.apdRoot,i,c).c_str());
    s.cell.fill(-1);s.apdShown=true;
}
void ShowWarn() {
    auto& s=S();if(s.warnShown&&IFace_IsActive(s.warnRoot.c_str()))return;
    IFace_Activate(s.warnRoot.c_str());
    for(int w=Tracking;w<=MissileCleared;++w)IFace_Deactivate(WarnName(s.warnRoot,w).c_str());
    for(int hour=1;hour<=12;++hour)IFace_Deactivate(ArrowName(s.warnRoot,hour).c_str());
    if(s.rendered.opacity>0)IFace_Deactivate(ArrowBoxName(s.warnRoot).c_str());
    s.warn=NoWarning;s.arrow=0;s.warnShown=true;
}
void ShowTad() {
    auto& s=S();if(s.tadShown&&IFace_IsActive(s.tadRoot.c_str()))return;
    IFace_Activate(s.tadRoot.c_str());
    for(int row=0;row<kTAD_MAX_ROWS;++row) {
        if(s.rendered.opacity>0)IFace_Deactivate(TadBgName(s.tadRoot,row).c_str());
        for(int c=0;c<kTAD_COLOR_COUNT;++c)IFace_Deactivate(TadRowColorName(s.tadRoot,row,c).c_str());
        if(s.rendered.tadArrow)for(int hour=1;hour<=12;++hour)IFace_Deactivate(TadArrowName(s.tadRoot,row,hour).c_str());
    }
    s.tadRowColor.fill(-1);s.tadRowBg.fill(false);s.tadRowArrow.fill(0);s.tadShown=true;
}
void ShowBox(int kind) {
    auto& s=S();if(s.boxRoot.empty()||kind<0||kind>=BracketKindCount)return;
    if(!s.boxShown||!IFace_IsActive(s.boxRoot.c_str())) {
        IFace_Activate(s.boxRoot.c_str());
        for(int k=0;k<BracketKindCount;++k)IFace_Deactivate(BracketName(s.boxRoot,k).c_str());
        s.boxKind=-1;s.boxShown=true;
    }
    if(s.boxKind!=kind) {
        if(s.boxKind>=0)IFace_Deactivate(BracketName(s.boxRoot,s.boxKind).c_str());
        IFace_Activate(BracketName(s.boxRoot,kind).c_str());
        s.boxKind=kind;
    }
}
// The arrow box and the hour's arrow, only while an Arrow-style track has a bearing.
void ShowArrow(int hour) {
    auto& s=S();if(s.arrow==hour)return;
    if(s.arrow)IFace_Deactivate(ArrowName(s.warnRoot,s.arrow).c_str());
    if(s.rendered.opacity>0&&(s.arrow>0)!=(hour>0)) {
        if(hour)IFace_Activate(ArrowBoxName(s.warnRoot).c_str());
        else IFace_Deactivate(ArrowBoxName(s.warnRoot).c_str());
    }
    if(hour)IFace_Activate(ArrowName(s.warnRoot,hour).c_str());
    if(hour&&s.arrows++<kLOGGED_TRACKS)VrvLog("Avionics: banner arrow %d o'clock",hour);
    s.arrow=hour;
}
Settings Read() {
    Settings s;
    for(const auto& f:Fields)s.*(f.member)=static_cast<int>(std::lround(gameprefs::LiveValue(f.key)));
    if(IsNetworkOn()){s.on=0;s.boxOn=0;}
    return Clamped(s);
}
bool Rebuild(float scale,int width,int height) {
    auto& s=S();
    const auto id=std::to_string(s.generation+1);
    const std::string apd="VrvAvionicsApd"+id,warn="VrvAvionicsWarn"+id,tad="VrvAvionicsTad"+id,box="VrvAvionicsBox"+id,
        cfg="vrv_avionics"+id+".cfg",tone="vrv_avionics_track"+id+".wav";
    const int tadWidth=std::clamp(static_cast<int>(width/scale),kTAD_MIN_W,TadWidth(s.settings));
    if(!MountAvionicsFiles(PresentationFiles(s.settings,apd,warn,tad,cfg,tone,scale,box,tadWidth),cfg,s.generation+1))return false;
    // Indexed CFG bytes do not prove the native controls exist: name the root
    // that is missing, so a name the adapter forgets is not a silent blackout.
    const bool apdOk=Vrv185IFaceSetPosition(("|"+apd).c_str(),0,0),warnOk=Vrv185IFaceSetPosition(("|"+warn).c_str(),0,0),
        tadOk=Vrv185IFaceSetPosition(("|"+tad).c_str(),0,0),boxOk=Vrv185IFaceSetPosition(("|"+box).c_str(),0,0);
    if(!apdOk||!warnOk||!tadOk){VrvLog("Avionics: overlay root not found (APD %d, warn %d, TAD %d, box %d)",apdOk,warnOk,tadOk,boxOk);return false;}
    Hide();
    s.apdRoot="|"+apd;s.warnRoot="|"+warn;s.tadRoot="|"+tad;s.boxRoot=boxOk?("|"+box):std::string();
    s.tone=tone;s.missileTone=MissileToneName(tone);s.ready=true;++s.generation;
    s.mountedScale=scale;s.viewportWidth=width;s.viewportHeight=height;s.rendered=s.settings;
    s.tadWidth=tadWidth;
    // A freshly mounted CFG may declare its string vars again: forget the sent
    // texts so the next frame pushes them into the new vars.
    s.warnText.clear();s.tadText.fill(std::string());s.lastTad=-1;
    Hide();return true;
}
// The viewing camera's basis (the four-row transform the SDK's camera
// calls read); the same guarded read as the incoming-damage indicators.
bool Camera(Vec& right,Vec& up,Vec& front) {
    auto* cam=thirdperson::ViewCamera();
    if(cam) {
        std::memcpy(&right,cam+0x50,sizeof(right));std::memcpy(&up,cam+0x60,sizeof(up));
        std::memcpy(&front,cam+0x70,sizeof(front));
        Vec r,u,f;
        return Unit(right,r)&&Unit(up,u)&&Unit(front,f)&&std::fabs(Dot(r,u))<=.05f&&
            std::fabs(Dot(r,f))<=.05f&&std::fabs(Dot(u,f))<=.05f;
    }
    auto* image=messages::VerifiedImage(GetModuleHandleW(nullptr));
    if(!image||!messages::Readable(image+0xda71c,6)||!messages::Readable(image+0x5fc298,4))return false;
    const unsigned char load[]={0x8b,0x15};
    if(std::memcmp(image+0xda71c,load,2)||
       *reinterpret_cast<unsigned char* const*>(image+0xda71e)!=image+0x5fc298)return false;
    const auto* camera=*reinterpret_cast<const unsigned char* const*>(image+0x5fc298);
    if(!messages::Readable(camera,0x90))return false;
    std::memcpy(&right,camera+0x50,sizeof(right));std::memcpy(&up,camera+0x60,sizeof(up));
    std::memcpy(&front,camera+0x70,sizeof(front));
    Vec r,u,f;
    return Unit(right,r)&&Unit(up,u)&&Unit(front,f)&&std::fabs(Dot(r,u))<=.05f&&
        std::fabs(Dot(r,f))<=.05f&&std::fabs(Dot(u,f))<=.05f;
}
Vec Offset(Handle from,Handle to) {
    const Vector a=GetPosition(from),b=GetPosition(to);
    return {b.x-a.x,b.y-a.y,b.z-a.z};
}
std::string Odf(Handle h) {char odf[64]="";return GetObjInfo(h,Get_CFG,odf)&&odf[0]?odf:"?";}
// Affiliation from the engine's team relations, never from a team number, so
// an alliance change or a free-for-all is read as the engine plays it. An
// unreadable relation stays UNKNOWN and is not guessed into a side.
Identity IdentityOf(Handle ship,Handle h) {
    switch(GetTeamRelationship(ship,h)) {
    case TEAMRELATIONSHIP_SAMETEAM:
    case TEAMRELATIONSHIP_ALLIEDTEAM:return Friendly;
    case TEAMRELATIONSHIP_ENEMYTEAM:return Hostile;
    default:return Unknown;
    }
}
// The engine's own guided-projectile classes. CLASS_ORDNANCE is deliberately
// absent: generic ordnance is not proven to guide, so it never drives MWS.
bool GuidedMissile(const char* cls) {
    return !std::strcmp(cls,"CLASS_MISSILE")||!std::strcmp(cls,"CLASS_MISSILE_IMAGE")||
        !std::strcmp(cls,"CLASS_MISSILE_LASER")||!std::strcmp(cls,"CLASS_MISSILE_RADAR")||
        !std::strcmp(cls,"CLASS_MISSILE_THERMAL");
}
// A projectile's side: the engine's team relation when it has one, else the
// firing owner's relation. INVALIDHANDLE both ways stays Unknown and is not
// warned about: no guess is promoted into a hostile missile.
bool HostileProjectile(Handle ship,Handle h) {
    const Identity direct=IdentityOf(ship,h);
    if(direct!=Unknown)return direct==Hostile;
    const Handle owner=GetOwner(h);
    return owner&&owner!=ship&&IdentityOf(ship,owner)==Hostile;
}
// A class-sized fallback while the combat mesh cache is warming up. Resolve
// this on the UI tick, leaving model and deploy state to the paint pass.
void FallbackTargetBounds(Handle h,bool isMissile,float lo[3],float hi[3]) {
    if(isMissile) {
        lo[0]=lo[1]=lo[2]=-0.85f;hi[0]=hi[1]=hi[2]=0.85f;return;
    }
    if(IsPerson(h)) {
        lo[0]=-0.45f;lo[1]=0.0f;lo[2]=-0.45f;hi[0]=0.45f;hi[1]=1.85f;hi[2]=0.45f;return;
    }
    char cls[64]="";
    if(GetObjInfo(h,Get_GOClass,cls)&&!std::strcmp(cls,"CLASS_WALKER")) {
        lo[0]=-3.1f;lo[1]=0.0f;lo[2]=-2.9f;hi[0]=3.1f;hi[1]=7.2f;hi[2]=2.9f;return;
    }
    lo[0]=-2.4f;lo[1]=-0.8f;lo[2]=-3.1f;hi[0]=2.4f;hi[1]=1.5f;hi[2]=3.1f;
}
// Draw brackets, target aim direction and off-screen hints once per IFace paint.
void RenderOverlay(hudcursor::FillRectFn fill) {
    auto& s=S();
    if(!fill||!s.started||!s.hudVisible)return;
    if(!s.settings.boxOn&&!s.settings.offScreen)return;
    auto* cam=thirdperson::ViewCamera();
    auto* img=thirdperson::image;
    if(!cam||!img)return;
    const int vl=s.left,vt=s.top,vr=s.right,vb=s.bottom;
    if(vr-vl<64||vb-vt<64)return;
    const float rawFrac=*reinterpret_cast<const float*>(img+0x48c8dc);
    const float frac=std::isfinite(rawFrac)?std::clamp(rawFrac,0.0f,1.0f):1.0f;
    using ResolveEntity=const unsigned char*(__fastcall*)(Handle);
    const auto resolveEntity=reinterpret_cast<ResolveEntity>(img+0x1f0eb1);
    Vec camRight{},camUp{},camFront{},camPos{};
    std::memcpy(&camRight,cam+0x50,12);std::memcpy(&camUp,cam+0x60,12);
    std::memcpy(&camFront,cam+0x70,12);std::memcpy(&camPos,cam+0x80,12);
    const int alpha=std::clamp(s.settings.boxAlpha,10,100)*255/100;
    const int shadowAlpha=alpha*75/100;
    const unsigned shadow=Argb(0,0,0,shadowAlpha);
    const int minPx=(std::max)(12,Pixels(10,s.scale));
    const int maxPx=(std::max)(minPx,(std::min)(vr-vl,vb-vt)*45/100);
    // Subtle pulse (~3.5 Hz) for inbound missile warnings & off-screen threats.
    const bool pulse=((GetTickCount()/140u)&1u)!=0;

    auto readRenderedBody=[&](Handle h,float body[16],Vec& centerOut)->bool {
        const auto* entity=resolveEntity(h);
        if(!entity)return false;
        if(!thirdperson::RenderedBody(entity,frac,body)) {
            Matrix m;GetPosition(h,m);
            std::memcpy(body,&m,64);
            if(!thirdperson::FinitePose(body))return false;
        }
        centerOut={body[12],body[13],body[14]};
        return true;
    };

    if(s.settings.boxOn) {
        for(int idx=0;idx<s.bracketCount;++idx) {
            const auto& bt=s.brackets[idx];
            if(!bt.handle||!IsAround(bt.handle))continue;
            float body[16];Vec bodyOrigin{};
            if(!readRenderedBody(bt.handle,body,bodyOrigin))continue;
            const float* lo=bt.lo;
            const float* hi=bt.hi;
            const Vec rx{body[0],body[1],body[2]},ry{body[4],body[5],body[6]},rz{body[8],body[9],body[10]};
            Point projected[8];int pCount=0;
            for(int c=0;c<8;++c) {
                const float lx=(c&1)?hi[0]:lo[0];
                const float ly=(c&2)?hi[1]:lo[1];
                const float lz=(c&4)?hi[2]:lo[2];
                const marker::Point corner{
                    bodyOrigin.x+rx.x*lx+ry.x*ly+rz.x*lz,
                    bodyOrigin.y+rx.y*lx+ry.y*ly+rz.y*lz,
                    bodyOrigin.z+rx.z*lx+ry.z*ly+rz.z*lz
                };
                marker::Point px{};
                if(!thirdperson::ProjectUnclippedWith(cam,corner,px))break;
                projected[pCount++]={px.x,px.y};
            }
            if(pCount!=8)continue; // Near-plane crossings have no finite full silhouette.
            const ScreenBox box=ComputeBracketRect(projected,pCount,s.settings.boxScale,minPx,maxPx,vl,vt,vr,vb);
            if(!box.valid)continue;
            const int kind=std::clamp(bt.kind,0,BracketKindCount-1);
            int r=kBRACKET_RGB[kind][0],g=kBRACKET_RGB[kind][1],b=kBRACKET_RGB[kind][2];
            if(bt.missile&&pulse) {r=255;g=200;b=70;}
            const unsigned col=Argb(r,g,b,alpha);
            float hpRatio=-1.0f;
            const bool showHp=s.settings.boxHp&&!bt.missile;
            if(showHp) {
                const long maxHp=GetMaxHealth(bt.handle);
                if(maxHp>0)hpRatio=std::clamp(static_cast<float>(GetCurHealth(bt.handle))/static_cast<float>(maxHp),0.0f,1.0f);
            }
            const int style=bt.missile?StyleDiamond:s.settings.boxStyle;
            DrawBracket2D(fill,box.l,box.t,box.r,box.b,style,s.settings.boxThick,col,shadow,
                bt.designated,hpRatio,bt.shield,showHp,vl,vt,vr,vb);
            if(s.settings.aimLine&&bt.hostile) {
                const float cx=(lo[0]+hi[0])*0.5f,cy=(lo[1]+hi[1])*0.5f,cz=(lo[2]+hi[2])*0.5f;
                const Vec center{
                    bodyOrigin.x+rx.x*cx+ry.x*cy+rz.x*cz,
                    bodyOrigin.y+rx.y*cx+ry.y*cy+rz.y*cz,
                    bodyOrigin.z+rx.z*cx+ry.z*cy+rz.z*cz
                };
                const Vector look=GetLookFront(bt.handle);
                Vec ray{};
                if(!Unit({look.x,look.y,look.z},ray))continue;
                float distance=static_cast<float>(s.settings.aimLength);
                const float depth=Dot({center.x-camPos.x,center.y-camPos.y,center.z-camPos.z},camFront);
                const float slope=Dot(ray,camFront);
                if(slope<0.0f)distance=(std::min)(distance,depth*0.75f/-slope);
                const marker::Point end{center.x+ray.x*distance,center.y+ray.y*distance,center.z+ray.z*distance};
                marker::Point startPx{},endPx{};
                if(distance>0.0f&&thirdperson::ProjectUnclippedWith(cam,{center.x,center.y,center.z},startPx)&&
                    thirdperson::ProjectUnclippedWith(cam,end,endPx)) {
                    DrawAimHeading2D(fill,{startPx.x,startPx.y},{endPx.x,endPx.y},
                        s.settings.boxThick,Argb(255,220,90,alpha),shadow,vl,vt,vr,vb);
                }
            }
        }
    }
    // Off-screen directional chevron for the highest-priority missile, RWR tracker, or TAD target.
    if(s.radarActive&&s.settings.offScreen&&s.offScreenTarget&&IsAround(s.offScreenTarget)) {
        float body[16];Vec targetPos{};
        if(readRenderedBody(s.offScreenTarget,body,targetPos)) {
            marker::Point px{};
            const bool onScreen=thirdperson::ProjectWith(cam,{targetPos.x,targetPos.y,targetPos.z},px)&&
                px.x>=vl+12&&px.x<=vr-12&&px.y>=vt+12&&px.y<=vb-12;
            if(!onScreen) {
                const Vec toTarget{targetPos.x-camPos.x,targetPos.y-camPos.y,targetPos.z-camPos.z};
                float ex=0,ey=0,dx=0,dy=0;
                if(OffScreenEdge(toTarget,camRight,camUp,camFront,vl,vt,vr,vb,ex,ey,dx,dy)) {
                    const int kind=std::clamp(s.offScreenKind,0,BracketKindCount-1);
                    int r=kBRACKET_RGB[kind][0],g=kBRACKET_RGB[kind][1],b=kBRACKET_RGB[kind][2];
                    if(kind==BracketThreat&&pulse) {r=255;g=200;b=70;}
                    const int arrowSz=(std::max)(10,Pixels(8,s.scale));
                    DrawOffScreenArrow2D(fill,ex,ey,dx,dy,arrowSz,s.settings.boxThick,Argb(r,g,b,alpha),shadow,vl,vt,vr,vb);
                }
            }
        }
    }
}
// One bounded scan per sample, shared by the whole avionics suite. ATR admits
// every craft this team legitimately sees; the RWR additionally needs the
// engine's own target selection of the player's craft. Missiles are hostile
// guided projectiles inside kMWS_RANGE whether or not they target the player:
// a redirected missile must remain visible long enough to be reported as no
// longer a threat instead of silently disappearing.
struct Scan {std::vector<Contact> seen,threats;std::vector<MissileContact> missiles;};
std::string ContactUnitName(Handle h) {
    char odf[64]="";
    if(!GetObjInfo(h,Get_CFG,odf))return {};
    CleanODFName(odf);
    if(!odf[0])return {};
    for(char& c:odf)if(c>='A'&&c<='Z')c=static_cast<char>(c-'A'+'a');
    auto& state=S();
    auto& names=state.unitNames;
    const auto found=names.find(odf);
    if(found!=names.end())return found->second;
    if(state.unitNameBudget<=0)return odf;
    --state.unitNameBudget;
    char name[96]="";
    if(GetODFStringInherited(odf,"GameObjectClass","unitName",name,sizeof(name)))
        for(char& c:name)if(c&&static_cast<unsigned char>(c)<32)c=' ';
    return names.emplace(odf,name[0]?name:odf).first->second;
}
std::string CachedUnitName(Handle h) {
    char odf[64]="";
    if(!GetObjInfo(h,Get_CFG,odf))return {};
    CleanODFName(odf);
    if(!odf[0])return {};
    for(char& c:odf)if(c>='A'&&c<='Z')c=static_cast<char>(c-'A'+'a');
    const auto& names=S().unitNames;
    const auto found=names.find(odf);
    return found!=names.end()?found->second:std::string();
}
Scan ReadContacts(Handle ship,int team,bool readMissiles,bool readTrackers) {
    Scan out;
    static std::vector<Handle> all;
    if(!vrv::worldindex::CopyHandles(all,[](size_t &c,Handle *p){return GetAllGameObjectHandles(c,p);})||all.size()>65536)return out;
    const size_t count=all.size();
    const Vector origin=GetPosition(ship);
    const Vector playerVelocity=readMissiles?GetVelocity(ship):Vector(0,0,0);
    const auto offsetFromShip=[&](Handle h) {
        const Vector pos=GetPosition(h);
        return Vec{pos.x-origin.x,pos.y-origin.y,pos.z-origin.z};
    };
    for(size_t i=0;i<count&&i<all.size();++i) {
        const Handle h=all[i];
        if(!h||h==ship||!IsAround(h))continue;
        const bool craft=IsCraftButNotPerson(h)!=0;
        if(!craft) {
            if(readMissiles&&!IsBuilding(h)&&!IsPerson(h)) {
                char cls[64]="";
                if(GetObjInfo(h,Get_GOClass,cls)&&GuidedMissile(cls)) {
                    const Vec offset=offsetFromShip(h);
                    const float range=std::sqrt(Dot(offset,offset));
                    if(!Finite(offset)||range<=0||range>kMWS_RANGE||!HostileProjectile(ship,h))continue;
                    const Vector missile=GetVelocity(h);
                    MissileContact m;
                    m.handle=static_cast<int>(h);m.offset=offset;
                    m.velocity={missile.x-playerVelocity.x,missile.y-playerVelocity.y,missile.z-playerVelocity.z};
                    m.team=GetTeamNum(h);m.kind=cls;m.targeting=GetTarget(h)==ship;
                    out.missiles.push_back(m);
                }
            }
            continue;
        }
        if(!IsVisibleTo(h,team))continue;
        const Contact contact{static_cast<int>(h),offsetFromShip(h),IdentityOf(ship,h),GetTeamNum(h),CachedUnitName(h)};
        out.seen.push_back(contact);
        if(readTrackers&&contact.identity!=Friendly&&GetTarget(h)==ship)out.threats.push_back(contact);
    }
    return out;
}
// Does this machine's keyboard belong to the avionics now? The same gate the
// campaign watcher uses: this window in front, no menu, no chat or edit box.
bool KeysFree() {
    DWORD owner=0;
    GetWindowThreadProcessId(GetForegroundWindow(),&owner);
    return owner==GetCurrentProcessId()&&IFace_GetInteger("options.entered")==0&&
        !IFace_IsActive("EditMenu")&&!IFace_IsActive("StatsPanel.GameChatEdit")&&
        !IFace_IsActive("GameChatEdit")&&!IFace_IsActive("ChatEdit");
}
// TAD keys are read, never consumed: stock controls still get them. The
// modifiers keep them clear of the stock target selection.
bool KeyDown(int key) {return (GetAsyncKeyState(key)&0x8000)!=0;}
bool TadKeys() {return KeysFree()&&KeyDown(VK_CONTROL)&&KeyDown(VK_MENU);}
// Cycling reads the cached picture; a key never causes another handle scan.
void Cycle(int direction) {
    auto& s=S();int pick=0;
    const bool found=direction>0?s.contacts.Next(s.designation,pick):s.contacts.Previous(s.designation,pick);
    if(!found) {
        if(s.designation&&s.lostAt<0)s.lostAt=GetTime();
        s.designation=0;return;
    }
    if(pick==s.designation)return;
    s.designation=pick;s.lostAt=-1;
    if(s.designations++<kLOGGED_TRACKS) {
        const auto* e=s.contacts.Find(pick);
        const char* identity="UNKNOWN";
        if(s.settings.iff&&e)identity=e->identity==Hostile?"HOSTILE":e->identity==Friendly?"FRIENDLY":"UNKNOWN";
        VrvLog("Avionics: TAD designation %s handle %d %s (%s; local selection only, no emission)",
            Odf(pick).c_str(),pick,e?ContactStateName(e->state):"",identity);
    }
}
void Clear() {
    auto& s=S();if(!s.designation&&s.lostAt<0)return;
    s.designation=0;s.lostAt=-1;
    if(s.designations++<kLOGGED_TRACKS)VrvLog("Avionics: TAD designation cleared");
}
void LogPanel(const Panel& panel) {
    auto& s=S();
    for(int i=0;i<SubsystemCount;++i) {
        if(s.logged[i]==panel.status[i])continue;
        s.logged[i]=panel.status[i];
        VrvLog("Avionics: APD %s %s (%s)",SubsystemName(i),StatusName(panel.status[i]),panel.reason[i]);
    }
}
// The tone sits in this mission's avionics stream, which a later presentation
// mount may have replaced as the active one: bring it back, then play.
void Play(const std::string& file,bool missile) {
    auto& s=S();
    if(file.empty())return;
    const bool found=UseAvionicsFiles(file);
    const auto handle=found?StartAudio2D2(file.c_str(),s.settings.volume*.01f,0.0f,static_cast<float>(kTONE_RATE),false,false,false,true):0;
    if(s.tones++<4)VrvLog("Avionics: %s tone %s (%s)",missile?"missile":"track",file.c_str(),
        !found?"file not in the avionics stream":handle?"started":"failed");
}
// CMS: an explicit activation. The policy is pure (TryCountermeasure); the
// host spends the charge, then asks the engine to clear the target of every
// missile whose engine target is the player, and verifies the answer instead
// of assuming success. A missile that reacquires or refuses is reported as a
// failure; nothing here claims immunity.
void DeployCms(Handle ship) {
    auto& s=S();
    if(!s.started)return;
    const double now=GetTime();
    const CmsOrder order=TryCountermeasure(s.settings,now,s.cmsCharges,s.cmsLast,IsNetworkOn()!=0,s.missiles.Targeters());
    if(!order.allowed) {
        if(s.cmsRefusals++<kLOGGED_TRACKS)VrvLog("Avionics: CMS_REFUSED (%s; %d charge(s) left)",order.reason,order.charges);
        return;
    }
    s.cmsCharges=order.charges;s.cmsLast=now;
    if(s.cmsFires++<kLOGGED_TRACKS)VrvLog("Avionics: CMS_TRIGGERED (%s; experimental ECM pulse clears engine targets, not flares or chaff; %d charge(s) left)",
        order.reason,s.cmsCharges);
    int attempted=0;
    for(const auto& t:std::vector<MissileTrack>(s.missiles.Tracks())) {
        if(!t.targeting)continue;
        if(GetTarget(static_cast<Handle>(t.handle))!=ship)continue; // changed since the sample
        ++attempted;
        SetTarget(static_cast<Handle>(t.handle),0);
        if(GetTarget(static_cast<Handle>(t.handle))!=ship) {
            ++s.cmsConfirmed;
            if(s.cmsConfirmed<=kLOGGED_TRACKS)VrvLog("Avionics: CMS_EFFECT_CONFIRMED %s handle %d at %.0f m (engine target cleared)",
                t.kind.c_str(),t.handle,std::sqrt(Dot(t.offset,t.offset)));
        } else {
            ++s.cmsFailed;
            if(s.cmsFailed<=kLOGGED_TRACKS)VrvLog("Avionics: CMS_EFFECT_FAILED %s handle %d at %.0f m (engine target still the player)",
                t.kind.c_str(),t.handle,std::sqrt(Dot(t.offset,t.offset)));
        }
    }
    if(!attempted&&s.cmsFailed++<kLOGGED_TRACKS)
        VrvLog("Avionics: CMS_EFFECT_FAILED no confirmed guided missile targets the player");
}
void InjectFailure(int subsystem,double now) {
    auto& s=S();
    if(subsystem<0||subsystem>=SubsystemCount)return;
    s.injected=subsystem;s.injectedAt=now;
    VrvLog("Avionics: SUBSYSTEM_FAILED %s (injected by the local test control; presentation diagnostics only, no world damage)",
        SubsystemName(subsystem));
}
void UpdateTad(double now,int team,const Panel& panel,Vec right,Vec up,Vec front) {
    auto& s=S();
    if(s.settings.tadStyle==TadOff) {HideTad();return;}
    if(s.lastTad>=0&&now-s.lastTad<0.12)return;
    s.lastTad=now;
    const auto apd=ApdPlacement(s.settings,s.scale,s.left,s.top,s.right,s.bottom);
    const int available=s.settings.tadY==0?apd.y-s.top-Pixels(kTAD_GAP,s.scale):s.bottom-s.top;
    int slots=kTAD_MAX_ROWS;
    while(slots>0&&Pixels(slots*kTAD_ROW_H,s.scale)>available)--slots;
    const bool compact=s.settings.tadStyle==TadCompact;
    auto rows=TargetRowsRich(s.contacts,panel,s.designation,right,up,front,s.radarMode,
        (std::min)(slots,s.settings.tadRows),compact,false);
    if(rows.empty()&&s.settings.tadIdle)rows.push_back({std::string("RLD ")+RadarModeName(s.radarMode)+" CLEAR"});
    if(rows.empty()) {
        // Keep tadRoot active once mounted and only deactivate active child rows,
        // avoiding a 102-control ShowTad() burst on every 0->1 contact transition.
        if(!s.tadShown)return;
        for(int row=0;row<kTAD_MAX_ROWS;++row) {
            if(s.tadRowBg[row]){IFace_Deactivate(TadBgName(s.tadRoot,row).c_str());s.tadRowBg[row]=false;}
            if(s.tadRowColor[row]>=0){IFace_Deactivate(TadRowColorName(s.tadRoot,row,s.tadRowColor[row]).c_str());s.tadRowColor[row]=-1;}
            if(s.tadRowArrow[row]){IFace_Deactivate(TadArrowName(s.tadRoot,row,s.tadRowArrow[row]).c_str());s.tadRowArrow[row]=0;}
        }
        return;
    }
    const int activeRows=static_cast<int>(rows.size());
    const Rect at=TadPlacement(s.settings,s.scale,s.left,s.top,s.right,s.bottom,activeRows,s.tadWidth);
    if(!at.w){HideTad();return;}
    if(at.x!=s.tadPosX||at.y!=s.tadPosY) {
        if(!Vrv185IFaceSetPosition(s.tadRoot.c_str(),at.x,at.y)){HideTad();return;}
        s.tadPosX=at.x;s.tadPosY=at.y;
    }
    ShowTad();
    // Keep row indices 0..activeRows-1 stable while TadPlacement moves tadRoot Y:
    // adding or removing one contact only toggles that row instead of shifting all rows.
    const int width=s.tadWidth-2*kTAD_INSET-(s.rendered.tadArrow?kTAD_ARROW_SPACE:0);
    const bool iff=panel.status[IFF]==Nominal;
    s.unitNameBudget=1;
    for(int row=0;row<kTAD_MAX_ROWS;++row) {
        const bool active=row<activeRows;
        const TargetRow* entry=active?&rows[row]:nullptr;
        const auto* contact=entry&&entry->handle?s.contacts.Find(entry->handle):nullptr;
        const bool wantBg=active&&s.rendered.opacity>0;
        if(s.tadRowBg[row]!=wantBg) {
            const auto name=TadBgName(s.tadRoot,row);
            if(wantBg)IFace_Activate(name.c_str());else IFace_Deactivate(name.c_str());
            s.tadRowBg[row]=wantBg;
        }
        const int wantColor=contact?TargetRowColor(*contact,iff,false):active?0:-1;
        if(s.tadRowColor[row]!=wantColor) {
            if(s.tadRowColor[row]>=0)IFace_Deactivate(TadRowColorName(s.tadRoot,row,s.tadRowColor[row]).c_str());
            if(wantColor>=0)IFace_Activate(TadRowColorName(s.tadRoot,row,wantColor).c_str());
            s.tadRowColor[row]=wantColor;
        }
        const int wantArrow=entry&&s.rendered.tadArrow?entry->bearing:0;
        if(s.tadRowArrow[row]!=wantArrow) {
            if(s.tadRowArrow[row])IFace_Deactivate(TadArrowName(s.tadRoot,row,s.tadRowArrow[row]).c_str());
            if(wantArrow)IFace_Activate(TadArrowName(s.tadRoot,row,wantArrow).c_str());
            s.tadRowArrow[row]=wantArrow;
        }
        if(!entry)continue;
        std::string name;
        if(contact&&contact->state!=LastKnown&&IsAround(contact->handle)&&IsVisibleTo(contact->handle,team)) {
            name=ContactUnitName(contact->handle);
            if(!name.empty())s.contacts.SetUnitName(contact->handle,name);
        }
        const std::string text=contact?FitContactLabel(*contact,name,contact->handle==s.designation,
            compact,row==0?s.radarMode:RadarDem,width):uitext::Fit(entry->text,width);
        if(s.tadText[row]!=text) {
            s.tadText[row]=text;
            IFace_SetString(kTAD_VAR[row],iface::Fit(text).c_str());
        }
    }
}
void BuildBracketList(Handle ship,int team,const Panel& panel,const ShieldReader& shieldOf) {
    auto& s=S();
    s.bracketCount=0;

    s.offScreenTarget=0;
    s.offScreenKind=BracketThreat;
    if(!s.settings.boxOn && !(s.radarActive&&s.settings.offScreen)) return;
    const int limit=std::clamp(s.settings.boxMax,1,kMAX_BRACKETS);
    const int filter=s.settings.boxFilter;
    const bool iffOn=panel.status[IFF]==Nominal;
    auto push=[&](Handle h,int kind,bool desig,bool isMissile) {
        if(!h||h==ship||s.bracketCount>=limit||!IsAround(h))return;
        for(int i=0;i<s.bracketCount;++i) {
            if(s.brackets[i].handle==h) {
                if(desig)s.brackets[i].designated=true;
                return;
            }
        }
        auto& dst=s.brackets[s.bracketCount++];
        dst.handle=h;dst.kind=kind;dst.designated=desig;dst.missile=isMissile;
        dst.hostile=!isMissile&&IsCraftButNotPerson(h)&&IdentityOf(ship,h)==Hostile;
        dst.shield=s.settings.boxShield&&!isMissile&&shieldOf?shieldOf(h):-1.0f;
        if(s.settings.boxOn && (isMissile || !combat::QueryMeshBounds(h,dst.lo,dst.hi)))
            FallbackTargetBounds(h,isMissile,dst.lo,dst.hi);
    };
    // The user's T selection reserves a bracket independently of radar contacts,
    // including empty/unpiloted craft that have positive health.
    if(s.settings.boxOn) {
        const Handle engineTarget=GetUserTarget();
        if(engineTarget && engineTarget!=ship && IsAround(engineTarget) &&
            (GetMaxHealth(engineTarget)<=0 || GetCurHealth(engineTarget)>0) &&
            IsVisibleTo(engineTarget,team)) {
            const Identity id=IdentityOf(ship,engineTarget);
            const int kind=id==Hostile?BracketThreat:id==Friendly?BracketFriendly:BracketTad;
            push(engineTarget,kind,static_cast<int>(engineTarget)==s.designation,false);
        }
    }
    if(!s.radarActive) return;

    const MissileTrack* missilePri=s.settings.mws?s.missiles.Priority():nullptr;
    const Track* trackPri=s.settings.rwr?s.tracker.Priority():nullptr;
    const ContactEntry* desigEntry=s.designation?s.contacts.Find(s.designation):nullptr;

    // Off-screen directional priority: inbound missile > RWR threat > TAD designation.
    if(missilePri&&IsAround(static_cast<Handle>(missilePri->handle))) {
        s.offScreenTarget=static_cast<Handle>(missilePri->handle);s.offScreenKind=BracketThreat;
    } else if(trackPri&&IsAround(static_cast<Handle>(trackPri->handle))) {
        s.offScreenTarget=static_cast<Handle>(trackPri->handle);s.offScreenKind=BracketThreat;
    } else if(desigEntry&&desigEntry->state!=LastKnown&&IsAround(static_cast<Handle>(desigEntry->handle))) {
        s.offScreenTarget=static_cast<Handle>(desigEntry->handle);
        s.offScreenKind=(iffOn&&desigEntry->identity==Friendly)?BracketFriendly:BracketTad;
    }
    if(!s.settings.boxOn)return;

    // 1. Confirmed targeting missiles get first choice of the remaining slots.
    if(s.settings.mws) {
        if(missilePri)push(static_cast<Handle>(missilePri->handle),BracketThreat,false,true);
        if(filter!=FilterPriority) {
            for(const auto& m:s.missiles.Tracks())
                if(m.targeting)push(static_cast<Handle>(m.handle),BracketThreat,false,true);
        }
    }
    // 2. TAD designated contact.
    if(desigEntry&&desigEntry->state!=LastKnown) {
        const int kind=(iffOn&&desigEntry->identity==Friendly)?BracketFriendly:BracketTad;
        push(static_cast<Handle>(desigEntry->handle),kind,true,false);
    }
    // 3. RWR confirmed trackers.
    if(s.settings.rwr) {
        if(trackPri)push(static_cast<Handle>(trackPri->handle),BracketThreat,
            trackPri->handle==s.designation,false);
        if(filter!=FilterPriority) {
            for(const auto& t:s.tracker.Tracks())
                push(static_cast<Handle>(t.handle),BracketThreat,t.handle==s.designation,false);
        }
    }
    if(filter==FilterPriority) {
        if(s.bracketCount>1)s.bracketCount=1;
        return;
    }
    // 5. Additional contacts in distance order for Hostiles / All filters (or TSM/THR fallback).
    if(s.bracketCount<limit&&(filter>=FilterHostiles||(s.radarMode!=RadarDem&&s.bracketCount==0))) {
        std::vector<const ContactEntry*> sorted;
        for(const auto& e:s.contacts.Entries()) {
            if(e.state==LastKnown)continue;
            if(filter!=FilterAll&&e.identity!=Hostile)continue;
            sorted.push_back(&e);
        }
        std::sort(sorted.begin(),sorted.end(),[](const ContactEntry* a,const ContactEntry* b) {
            const float da=Dot(a->offset,a->offset),db=Dot(b->offset,b->offset);
            return da<db||(da==db&&a->handle<b->handle);
        });
        for(const auto* e:sorted) {
            if(s.bracketCount>=limit)break;
            const Identity shown=iffOn?e->identity:Unknown;
            const int kind=shown==Hostile?BracketThreat:shown==Friendly?BracketFriendly:BracketTad;
            push(static_cast<Handle>(e->handle),kind,e->handle==s.designation,false);
        }
    }
}
}

void Release() {
    auto& s=S();
    if(s.overlayActive) {hudcursor::SetHudOverlay(nullptr);s.overlayActive=false;}
    Hide();gameprefs::SetAvionicsGridOverride(0);S()=State();
}
void Begin() {
    if(GetCurWorld()!=0)return;
    Release();S().started=true;
}
void Update(const ShieldReader& shieldOf) {
    auto& s=S();if(!s.started||GetCurWorld()!=0)return;
    const double now=GetTime();
    if(s.last>=0&&now<s.last){
        s.tracker.Reset();s.contacts.Reset();s.missiles.Reset();s.gate.Reset();s.missileGate.Reset();
        s.designation=0;s.lostAt=-1;s.cmsLast=-1;s.injected=-1;s.restarted=0;s.lastTestFail=0;s.modeBannerUntil=-1;
        s.nextDown=s.clearDown=s.cmsDown=s.modeDown=false;s.lastRead=s.lastSample=s.lastTad=-1;
    }
    s.last=now;
    {
        s.settings=Read();s.lastRead=now;
        if(s.settings.on&&!s.failed&&s.settings.rlMode!=s.lastDefaultRlMode) {
            s.lastDefaultRlMode=s.settings.rlMode;
            s.radarMode=s.settings.rlMode;
            gameprefs::SetAvionicsGridOverride(RadarModeGridDensity(s.radarMode));
        }
    }
    const bool radar=s.settings.on&&!s.failed;
    if(s.radarActive&&!radar) {
        HideApd();HideWarn();HideTad();HideBox();gameprefs::SetAvionicsGridOverride(0);
        s.radarMode=RadarDem;s.lastDefaultRlMode=-1;s.modeBannerUntil=-1;
        s.tracker.Reset();s.contacts.Reset();s.missiles.Reset();s.designation=0;s.lostAt=-1;
        s.lastSample=s.lastTad=-1;
    }
    s.radarActive=radar;
    if(radar&&!s.announced){s.announced=true;VrvLog("Avionics: on (APD %d, RWR %d, MWS %d, IFF %d, banner %d, tone %d, CMS %d, 3D %d)",
        s.settings.apd,s.settings.rwr,s.settings.mws,s.settings.iff,s.settings.banner,s.settings.audio,s.settings.cms,s.settings.boxOn);}
    // The diagnostic failure control: a changed value injects once, and the
    // host makes its single bounded restart attempt after kFAIL_RESTART.
    if(radar&&s.settings.testFail!=s.lastTestFail) {
        s.lastTestFail=s.settings.testFail;
        if(s.settings.testFail>0)InjectFailure(s.settings.testFail-1,now);
    }
    if(radar&&s.injected>=0&&s.injectedAt>=0&&now-s.injectedAt>=kFAIL_RESTART) {
        const int at=s.injected;
        if(at>=0&&at<SubsystemCount)s.restarted|=1<<at;
        VrvLog("Avionics: SUBSYSTEM_RESTARTED %s after the one bounded restart attempt (diagnostics only)",
            SubsystemName(at));
        s.injected=-1;
    }
    const int team=GetLocalPlayerTeamNumber();
    const Handle ship=GetPlayerHandle(team);
    if(static_cast<int>(ship)!=s.ship){
        s.tracker.Reset();s.contacts.Reset();s.missiles.Reset();s.designation=0;s.lostAt=-1;
        s.ship=static_cast<int>(ship);
        // A new craft (respawn, vehicle change, new mission): the CMS loadout
        // starts full again; the pref is the loadout's size.
        s.cmsCharges=s.settings.cmsCharges;s.cmsLast=-1;s.cmsDown=false;
    }
    Facts facts;
    facts.hud=ship&&IsAround(ship)&&team>0&&IFace_GetInteger("options.entered")==0&&
        IFace_IsActive("StatusPanel")&&!satrts::IsSatelliteActive();
    s.hudVisible=facts.hud;
    if(!facts.hud){Hide();return;}
    const float scale=RuntimeHudScale();
    int left=0,top=0,right=0,bottom=0;
    if(!std::isfinite(scale)||scale<.5f||scale>8||!Vrv185GetHudViewport(left,top,right,bottom)||right<=left||bottom<=top){Hide();return;}
    s.left=left;s.top=top;s.right=right;s.bottom=bottom;s.scale=scale;
    const bool wantOverlay=s.settings.boxOn||(radar&&s.settings.offScreen);
    if(wantOverlay&&!s.overlayActive) {
        s.overlayActive=hudcursor::SetHudOverlay(&RenderOverlay);
    } else if(!wantOverlay&&s.overlayActive) {
        hudcursor::SetHudOverlay(nullptr);s.overlayActive=false;
    }
    if(!radar) {
        BuildBracketList(ship,team,Panel{},shieldOf);
        return;
    }
    const bool rebuild=!s.ready||scale!=s.mountedScale||right-left!=s.viewportWidth||bottom-top!=s.viewportHeight||!SameLook(s.settings,s.rendered);
    // T-1066: a rebuild deferred by the slow-frame guard must not read as a
    // failure (s.failed turns the radar suite off for the whole mission); keep
    // the mounted set and rebuild after the frames recover. The first set runs.
    if(rebuild&&(!vrv::perf::Slow()||!s.ready)) {
        if(!Rebuild(scale,right-left,bottom-top)) {
            HideApd();HideWarn();HideTad();HideBox();s.failed=true;s.radarActive=false;
            gameprefs::SetAvionicsGridOverride(0);
            BuildBracketList(ship,team,Panel{},shieldOf);
            VrvLog("Avionics: radar HUD files unavailable; native target brackets remain active");return;
        }
        s.hudVisible=facts.hud;
        VrvLog("Avionics: APD and track alert built (HUD scale %.2f, view %dx%d)",scale,right-left,bottom-top);
    }
    Vec camRight,camUp,camFront;
    facts.camera=Camera(camRight,camUp,camFront);
    // One bounded scan per sample feeds ATR and RWR; a key press never scans.
    if(s.lastSample<0||now-s.lastSample>=kSAMPLE) {
        s.lastSample=now;++s.samples;
        const Scan scan=ReadContacts(ship,team,s.settings.mws!=0,s.settings.rwr!=0);
        s.contacts.Observe(now,scan.seen);
        for(const auto& e:std::vector<ContactEntry>(s.contacts.Entries()))
            if(!IsAround(e.handle)) s.contacts.Forget(e.handle);
        // MWS: a hostile guided projectile whose own engine target is the
        // player. A missile that stops targeting or disappears gets one clear
        // line; the banner follows the pure state machine.
        bool missileNew=false;
        if(s.settings.mws) {
            struct Was {int handle;bool approaching;};
            std::vector<Was> before;
            for(const auto& t:s.missiles.Tracks())if(t.targeting)before.push_back({t.handle,t.approaching});
            s.missiles.Observe(now,scan.missiles);
            const auto wasTargeting=[&](int handle){return std::find_if(before.begin(),before.end(),
                [&](const Was& w){return w.handle==handle;})!=before.end();};
            const auto wasClosing=[&](int handle){const auto at=std::find_if(before.begin(),before.end(),
                [&](const Was& w){return w.handle==handle;});return at!=before.end()&&at->approaching;};
            for(const auto& t:s.missiles.Tracks()) {
                if(!t.targeting)continue;
                if(!wasTargeting(t.handle)) {
                    missileNew=true;
                    if(s.missileEvents++<kLOGGED_TRACKS)VrvLog("Avionics: MISSILE_TARGETS_PLAYER %s handle %d team %d at %.0f m (engine target = player; hostile guided projectile)",
                        t.kind.c_str(),t.handle,t.team,std::sqrt(Dot(t.offset,t.offset)));
                }
                if(t.approaching&&!wasClosing(t.handle)) {
                    missileNew=true;
                    if(s.missileEvents++<kLOGGED_TRACKS)VrvLog("Avionics: MISSILE_APPROACHING_PLAYER %s handle %d at %.0f m closing %.0f m/s (linear range test, no intercept or hit claim)",
                        t.kind.c_str(),t.handle,std::sqrt(Dot(t.offset,t.offset)),t.closing);
                }
            }
            bool lost=false;
            for(const auto& w:before) {
                const auto at=std::find_if(s.missiles.Tracks().begin(),s.missiles.Tracks().end(),
                    [&](const MissileTrack& t){return t.handle==w.handle;});
                if(at!=s.missiles.Tracks().end()&&at->targeting)continue;
                lost=true;
                if(s.missileEvents++<kLOGGED_TRACKS) {
                    if(at!=s.missiles.Tracks().end())VrvLog("Avionics: MISSILE_NO_LONGER_THREAT %s handle %d (engine target is no longer the player)",at->kind.c_str(),w.handle);
                    else VrvLog("Avionics: SIGNAL_LOST missile handle %d (destroyed, expired or left the %.0f m scan)",w.handle,kMWS_RANGE);
                }
            }
            if(lost&&s.missiles.Targeters()==0&&s.missileEvents++<kLOGGED_TRACKS)
                VrvLog("Avionics: MISSILE_WARNING_CLEARED (no confirmed guided missile targets the player)");
            if(missileNew&&s.settings.audio&&s.missileGate.Allow(now,kMISSILE_TONE_COOLDOWN))Play(s.missileTone,true);
        } else s.missiles.Reset();
        // RWR: the engine's own target selection of a visible hostile craft.
        if(s.settings.rwr) {
            const bool had=!s.tracker.Tracks().empty();
            std::vector<int> before;for(const auto& t:s.tracker.Tracks())before.push_back(t.handle);
            s.tracker.Observe(now,scan.threats,s.settings.hold*.1);
            for(const auto& t:std::vector<Track>(s.tracker.Tracks()))if(!IsAround(t.handle))s.tracker.Forget(t.handle);
            for(const auto& t:s.tracker.Tracks()) {
                if(std::find(before.begin(),before.end(),t.handle)!=before.end())continue;
                if(s.confirmations++<kLOGGED_TRACKS)VrvLog("Avionics: TRACK_CONFIRMED %s handle %d team %d at %.0f m (engine target = player, team sees it)",
                    Odf(t.handle).c_str(),t.handle,GetTeamNum(t.handle),std::sqrt(Dot(t.offset,t.offset)));
            }
            // Sound priority: a confirmed missile suppresses the craft tone.
            if(s.tracker.Fresh()>0&&s.settings.audio&&s.missiles.Targeters()==0&&s.gate.Allow(now,kTONE_COOLDOWN))Play(s.tone,false);
            if(had&&s.tracker.Tracks().empty()&&s.clears++<kLOGGED_TRACKS)VrvLog("Avionics: THREAT CLEARED (no confirmed track left; hold %.1f s)",s.settings.hold*.1);
        } else s.tracker.Reset();
        // A designation follows its contact through LAST KNOWN and ends only
        // when the contact expires or dies; the end is announced once.
        if(s.designation&&!s.contacts.Find(s.designation)) {
            s.designation=0;
            if(s.lostAt<0){s.lostAt=now;
                if(s.designations++<kLOGGED_TRACKS)VrvLog("Avionics: TAD designation lost (contact gone or expired)");}
        }
    }
    for(const auto& t:std::vector<Track>(s.tracker.Tracks()))if(IsAround(t.handle))s.tracker.Move(t.handle,Offset(ship,t.handle));
    if(s.designation&&IsAround(s.designation))s.contacts.Move(s.designation,Offset(ship,s.designation));
    for(const auto& t:std::vector<MissileTrack>(s.missiles.Tracks()))
        if(IsAround(t.handle)) {
            const Vector missile=GetVelocity(static_cast<Handle>(t.handle)),player=GetVelocity(ship);
            s.missiles.Move(t.handle,Offset(ship,static_cast<Handle>(t.handle)),
                {missile.x-player.x,missile.y-player.y,missile.z-player.z});
        }
    // TAD keys, RLD mode cycle (Ctrl+Alt+R), and CMS key (Ctrl+Alt+C):
    // edge-triggered, read-only, from the cached picture. Stock controls still get them.
    if(TadKeys()) {
        const bool next=KeyDown('T'),clear=KeyDown('X'),shift=KeyDown(VK_SHIFT),cms=KeyDown('C'),mode=KeyDown('R');
        if(next&&!s.nextDown)Cycle(shift?-1:1);
        if(clear&&!s.clearDown)Clear();
        if(cms&&!s.cmsDown)DeployCms(ship);
        if(mode&&!s.modeDown) {
            s.radarMode=(s.radarMode+1)%RadarModeCount;
            s.modeBannerUntil=now+2.0;
            gameprefs::SetAvionicsGridOverride(RadarModeGridDensity(s.radarMode));
            VrvLog("Avionics: RLD mode -> %s (grid density override %d)",RadarModeName(s.radarMode),RadarModeGridDensity(s.radarMode));
        }
        s.nextDown=next;s.clearDown=clear;s.cmsDown=cms;s.modeDown=mode;
    } else s.nextDown=s.clearDown=s.cmsDown=s.modeDown=false;
    facts.contacts=s.contacts.Visible();
    facts.designation=s.designation;
    facts.designationLost=s.lostAt>=0&&now-s.lostAt<kCLEARED_SHOW;
    facts.missiles=s.missiles.Targeters();
    facts.missilesClosing=s.missiles.Closing();
    facts.cmsAvailable=!IsNetworkOn();
    facts.cmsCharges=s.cmsCharges;
    facts.injected=s.injected;
    for(int i=0;i<SubsystemCount;++i)facts.restarted[i]=(s.restarted&(1<<i))!=0;
    const Panel panel=Evaluate(s.settings,facts);
    LogPanel(panel);
    // The annunciator row.
    if(s.settings.apd) {
        const Rect at=ApdPlacement(s.settings,scale,left,top,right,bottom);
        if(!at.w)HideApd();
        else {
            bool posOk=true;
            if(at.x!=s.apdPosX||at.y!=s.apdPosY) {
                posOk=Vrv185IFaceSetPosition(s.apdRoot.c_str(),at.x,at.y);
                if(posOk){s.apdPosX=at.x;s.apdPosY=at.y;}
            }
            if(!posOk)HideApd();
            else {
                ShowApd();
                for(int i=0;i<SubsystemCount;++i) {
                    if(s.cell[i]==panel.status[i])continue;
                    if(s.cell[i]>=0)IFace_Deactivate(CellName(s.apdRoot,i,s.cell[i]).c_str());
                    IFace_Activate(CellName(s.apdRoot,i,panel.status[i]).c_str());s.cell[i]=panel.status[i];
                }
            }
        }
    } else HideApd();
    UpdateTad(now,team,panel,camRight,camUp,camFront);
    // Populate cached bracket target list for the 144+ FPS RenderOverlay pass.
    BuildBracketList(ship,team,panel,shieldOf);
    // Keep the legacy IFace bracket hidden when the 144+ FPS vector overlay is active;
    // only fall back to it if the paint hook could not bind on an exotic build.
    if(s.overlayActive||!s.settings.boxOn||s.bracketCount==0) {
        HideBox();
    } else if(!s.boxRoot.empty()) {
        bool projected=false;
        const auto& bt=s.brackets[0];
        if(unsigned char* cam=thirdperson::ViewCamera()) {
            const Vector pos=GetPosition(bt.handle);
            marker::Point px{};
            if(thirdperson::ProjectWith(cam,{pos.x,pos.y,pos.z},px)) {
                const int side=Pixels(kBOX_SIZE,scale);
                const int bx=static_cast<int>(std::lround(px.x))-side/2;
                const int by=static_cast<int>(std::lround(px.y))-side/2;
                if(bx>=left&&by>=top&&bx+side<=right&&by+side<=bottom&&Vrv185IFaceSetPosition(s.boxRoot.c_str(),bx,by)) {
                    ShowBox(bt.kind);
                    projected=true;
                }
            }
        }
        if(!projected)HideBox();
    }
    // The banner: the most imminent confirmed missile, else the priority
    // track, else a transient clear or the TAD selection. Bearings follow the
    // current view; the arrow is the same directional indicator.
    const Track* priority=s.tracker.Priority();
    const int clock=priority&&facts.camera?Clock(priority->offset,camRight,camUp,camFront):0;
    const MissileTrack* missile=s.settings.mws?s.missiles.Priority():nullptr;
    const int missileClock=missile&&facts.camera?Clock(missile->offset,camRight,camUp,camFront):0;
    Selection designation;
    designation.lostAt=s.lostAt;
    if(const auto* e=s.contacts.Find(s.designation))
        designation={e->handle,e->state,e->identity,e->offset,s.lostAt};
    const int designationClock=designation.handle&&facts.camera?Clock(designation.offset,camRight,camUp,camFront):0;
    Banner banner=Compose(s.tracker,s.settings,panel,now,clock,designation,designationClock,&s.missiles,missileClock);
    if(banner.warning==NoWarning&&s.modeBannerUntil>=0&&now<=s.modeBannerUntil) {
        banner.warning=Designation;
        banner.text=std::string("RLD MODE  ")+RadarModeName(s.radarMode)+
            (s.radarMode==RadarDem?"  TERRAIN DEM":s.radarMode==RadarTsm?"  TACTICAL SITUATION":"  THREAT PRIORITY");
    }
    if(banner.warning==NoWarning){HideWarn();return;}
    const Rect at=WarnPlacement(s.settings,scale,left,top,right,bottom);
    if(!at.w){HideWarn();return;}
    if(at.x!=s.warnPosX||at.y!=s.warnPosY) {
        if(!Vrv185IFaceSetPosition(s.warnRoot.c_str(),at.x,at.y)){HideWarn();return;}
        s.warnPosX=at.x;s.warnPosY=at.y;
    }
    if(banner.text!=s.warnText){s.warnText=banner.text;IFace_SetString(kWARN_VAR,iface::Fit(banner.text).c_str());}
    ShowWarn();
    if(s.warn!=banner.warning) {
        if(s.warn!=NoWarning)IFace_Deactivate(WarnName(s.warnRoot,s.warn).c_str());
        IFace_Activate(WarnName(s.warnRoot,banner.warning).c_str());s.warn=banner.warning;
    }
    const bool arrowed=banner.warning==Tracking||banner.warning==MissileInbound||banner.warning==MissileTargeted;
    ShowArrow(arrowed?banner.arrow:0);
}
// Test controls, called only by the in-game scenario hooks (VrvTestHooks.h).
void TestCountermeasure() {auto& s=S();if(s.started)DeployCms(static_cast<Handle>(s.ship));}
void TestInjectFailure(int subsystem) {auto& s=S();if(s.started)InjectFailure(subsystem,GetTime());}
} }
