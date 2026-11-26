#include <ScriptUtils.h>
#include "AvionicsHost.h"
#include "Avionics.h"
#include "EngineMessages.h"
#include "EngineThirdPerson.h"
#include "ExperimentalPrefs.h"
#include "GamePrefsHost.h"
#include "IFaceText.h"
#include "SatelliteRtsHost.h"
#include "VrvLog.h"
#include "WorkshopBootstrap.h"
#include <windows.h>
#include <array>
#include <string>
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
struct State {
    Settings settings,rendered;
    Tracker tracker;
    Contacts contacts;
    Missiles missiles;
    AudioGate gate,missileGate;
    bool started=false,ready=false,failed=false,announced=false,apdShown=false,warnShown=false,tadShown=false,boxShown=false;
    bool nextDown=false,clearDown=false,cmsDown=false,modeDown=false;
    int generation=0,ship=0,viewportWidth=0,viewportHeight=0,warn=NoWarning,arrow=0,boxKind=-1,radarMode=RadarDem;
    int confirmations=0,clears=0,tones=0,samples=0,arrows=0,designations=0;
    int missileEvents=0,cmsFires=0,cmsConfirmed=0,cmsFailed=0,cmsRefusals=0;
    int cmsCharges=0,restarted=0,injected=-1,lastTestFail=0;
    int designation=0;
    double lostAt=-1,cmsLast=-1,injectedAt=-1,modeBannerUntil=-1;
    float scale=0;
    double last=-1,lastRead=-1,lastSample=-1;
    std::string apdRoot,warnRoot,tadRoot,boxRoot,tone,missileTone,warnText;
    std::array<std::string,kTAD_ROWS> tadText;
    std::array<int,SubsystemCount> cell{{-1,-1,-1,-1,-1}},logged{{-1,-1,-1,-1,-1}};
};
State& S() {static State state;return state;}

// A hidden window hides its controls; nothing else to undo.
void HideWarn() {
    auto& s=S();if(!s.ready||!s.warnShown)return;
    IFace_Deactivate(s.warnRoot.c_str());s.warn=NoWarning;s.arrow=0;s.warnShown=false;
}
void HideApd() {
    auto& s=S();if(!s.ready||!s.apdShown)return;
    IFace_Deactivate(s.apdRoot.c_str());s.cell.fill(-1);s.apdShown=false;
}
void HideTad() {
    auto& s=S();if(!s.ready||!s.tadShown)return;
    IFace_Deactivate(s.tadRoot.c_str());s.tadShown=false;
}
void HideBox() {
    auto& s=S();if(!s.ready||!s.boxShown||s.boxRoot.empty())return;
    IFace_Deactivate(s.boxRoot.c_str());s.boxKind=-1;s.boxShown=false;
}
void Hide() {HideApd();HideWarn();HideTad();HideBox();}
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
    IFace_Activate(s.tadRoot.c_str());s.tadShown=true;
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
    // T-1018 (SRC-891): Experimental (IA Only) Play settings toggle activates the full
    // VRV Tactical Radar suite (APD, RWR, MWS, IFF, TAD, RLD modes, 3D reticle, CMS).
    if(!IsNetworkOn()&&DoesFileExist("vrv_heal_vars.cfg")&&IFace_GetInteger(experimental::kRADAR_VAR)==1) {
        s.on=1;
        s.cms=1;
    }
    return Clamped(s);
}
bool Rebuild(float scale,int width,int height) {
    auto& s=S();
    const auto id=std::to_string(s.generation+1);
    const std::string apd="VrvAvionicsApd"+id,warn="VrvAvionicsWarn"+id,tad="VrvAvionicsTad"+id,box="VrvAvionicsBox"+id,
        cfg="vrv_avionics"+id+".cfg",tone="vrv_avionics_track"+id+".wav";
    if(!MountAvionicsFiles(PresentationFiles(s.settings,apd,warn,tad,cfg,tone,scale,box),cfg,s.generation+1))return false;
    // Indexed CFG bytes do not prove the native controls exist: name the root
    // that is missing, so a name the adapter forgets is not a silent blackout.
    const bool apdOk=Vrv185IFaceSetPosition(("|"+apd).c_str(),0,0),warnOk=Vrv185IFaceSetPosition(("|"+warn).c_str(),0,0),
        tadOk=Vrv185IFaceSetPosition(("|"+tad).c_str(),0,0),boxOk=Vrv185IFaceSetPosition(("|"+box).c_str(),0,0);
    if(!apdOk||!warnOk||!tadOk){VrvLog("Avionics: overlay root not found (APD %d, warn %d, TAD %d, box %d)",apdOk,warnOk,tadOk,boxOk);return false;}
    Hide();
    s.apdRoot="|"+apd;s.warnRoot="|"+warn;s.tadRoot="|"+tad;s.boxRoot=boxOk?("|"+box):std::string();
    s.tone=tone;s.missileTone=MissileToneName(tone);s.ready=true;++s.generation;
    s.scale=scale;s.viewportWidth=width;s.viewportHeight=height;s.rendered=s.settings;
    // A freshly mounted CFG may declare its string vars again: forget the sent
    // texts so the next frame pushes them into the new vars.
    s.warnText.clear();s.tadText.fill(std::string());
    Hide();return true;
}
// The viewing camera's basis (the four-row transform the SDK's camera
// calls read); the same guarded read as the incoming-damage indicators.
bool Camera(Vec& right,Vec& up,Vec& front) {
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
// One bounded scan per sample, shared by the whole avionics suite. ATR admits
// every craft this team legitimately sees; the RWR additionally needs the
// engine's own target selection of the player's craft. Missiles are hostile
// guided projectiles inside kMWS_RANGE whether or not they target the player:
// a redirected missile must remain visible long enough to be reported as no
// longer a threat instead of silently disappearing.
struct Scan {std::vector<Contact> seen,threats;std::vector<MissileContact> missiles;};
Scan ReadContacts(Handle ship,int team) {
    Scan out;
    size_t count=0;GetAllGameObjectHandles(count,nullptr);
    if(!count||count>65536)return out;
    std::vector<Handle> all(count);
    if(!GetAllGameObjectHandles(count,all.data()))return out;
    for(size_t i=0;i<count&&i<all.size();++i) {
        const Handle h=all[i];
        if(!h||h==ship)continue;
        char cls[64]="";
        if(GetObjInfo(h,Get_GOClass,cls)&&GuidedMissile(cls)) {
            const Vec offset=Offset(ship,h);
            const float range=std::sqrt(Dot(offset,offset));
            if(!Finite(offset)||range<=0||range>kMWS_RANGE||!HostileProjectile(ship,h))continue;
            const Vector missile=GetVelocity(h),player=GetVelocity(ship);
            MissileContact m;
            m.handle=static_cast<int>(h);m.offset=offset;
            m.velocity={missile.x-player.x,missile.y-player.y,missile.z-player.z};
            m.team=GetTeamNum(h);m.kind=cls;m.targeting=GetTarget(h)==ship;
            out.missiles.push_back(m);
            continue;
        }
        if(!IsAround(h)||!IsCraftButNotPerson(h)||!IsVisibleTo(h,team))continue;
        const Contact contact{static_cast<int>(h),Offset(ship,h),IdentityOf(ship,h),GetTeamNum(h)};
        out.seen.push_back(contact);
        if(contact.identity!=Friendly&&GetTarget(h)==ship)out.threats.push_back(contact);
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
}

void Release() {Hide();gameprefs::SetAvionicsGridOverride(0);S()=State();}
void Begin() {
    if(GetCurWorld()!=0)return;
    Release();S().started=true;
}
void Update() {
    auto& s=S();if(!s.started||GetCurWorld()!=0||s.failed)return;
    const double now=GetTime();
    if(s.last>=0&&now<s.last){
        s.tracker.Reset();s.contacts.Reset();s.missiles.Reset();s.gate.Reset();s.missileGate.Reset();
        s.designation=0;s.lostAt=-1;s.cmsLast=-1;s.injected=-1;s.restarted=0;s.lastTestFail=0;s.modeBannerUntil=-1;
        s.nextDown=s.clearDown=s.cmsDown=s.modeDown=false;s.lastRead=s.lastSample=-1;
    }
    s.last=now;
    if(s.lastRead<0||now-s.lastRead>=kSAMPLE){s.settings=Read();s.lastRead=now;}
    if(!s.settings.on){
        Hide();gameprefs::SetAvionicsGridOverride(0);s.radarMode=RadarDem;s.modeBannerUntil=-1;
        s.tracker.Reset();s.contacts.Reset();s.missiles.Reset();s.designation=0;s.lostAt=-1;return;
    }
    if(!s.announced){s.announced=true;VrvLog("Avionics: on (APD %d, RWR %d, MWS %d, IFF %d, banner %d, tone %d, CMS %d)",
        s.settings.apd,s.settings.rwr,s.settings.mws,s.settings.iff,s.settings.banner,s.settings.audio,s.settings.cms);}
    // The diagnostic failure control: a changed value injects once, and the
    // host makes its single bounded restart attempt after kFAIL_RESTART.
    if(s.settings.testFail!=s.lastTestFail) {
        s.lastTestFail=s.settings.testFail;
        if(s.settings.testFail>0)InjectFailure(s.settings.testFail-1,now);
    }
    if(s.injected>=0&&s.injectedAt>=0&&now-s.injectedAt>=kFAIL_RESTART) {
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
    if(!facts.hud){Hide();return;}
    const float scale=RuntimeHudScale();
    int left=0,top=0,right=0,bottom=0;
    if(!std::isfinite(scale)||scale<.5f||scale>8||!Vrv185GetHudViewport(left,top,right,bottom)||right<=left||bottom<=top){Hide();return;}
    if(!s.ready||scale!=s.scale||right-left!=s.viewportWidth||bottom-top!=s.viewportHeight||!SameLook(s.settings,s.rendered)) {
        if(!Rebuild(scale,right-left,bottom-top)) {
            Hide();s.failed=true;
            VrvLog("Avionics: HUD files unavailable (runtime stream or controls); avionics stay off this mission");return;
        }
        VrvLog("Avionics: APD and track alert built (HUD scale %.2f, view %dx%d)",scale,right-left,bottom-top);
    }
    Vec camRight,camUp,camFront;
    facts.camera=Camera(camRight,camUp,camFront);
    // One bounded scan per sample feeds ATR and RWR; a key press never scans.
    if(s.lastSample<0||now-s.lastSample>=kSAMPLE) {
        s.lastSample=now;++s.samples;
        const Scan scan=ReadContacts(ship,team);
        s.contacts.Observe(now,scan.seen);
        for(const auto& e:std::vector<ContactEntry>(s.contacts.Entries()))
            if(!IsAround(e.handle))s.contacts.Forget(e.handle);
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
        if(!at.w||!Vrv185IFaceSetPosition(s.apdRoot.c_str(),at.x,at.y))HideApd();
        else {
            ShowApd();
            for(int i=0;i<SubsystemCount;++i) {
                if(s.cell[i]==panel.status[i])continue;
                if(s.cell[i]>=0)IFace_Deactivate(CellName(s.apdRoot,i,s.cell[i]).c_str());
                IFace_Activate(CellName(s.apdRoot,i,panel.status[i]).c_str());s.cell[i]=panel.status[i];
            }
        }
    } else HideApd();
    // The TAD contact list: text rows above the APD row, in mode order.
    // Always show the compact RLD status line when Tactical Radar is active
    // even with zero visible contacts so the player knows it is live.
    if(s.settings.apd) {
        std::vector<std::string> rows;
        if(s.contacts.Visible()>0||s.designation)
            rows=TargetRowsForMode(s.contacts,panel,s.designation,camRight,camUp,camFront,s.radarMode);
        if(rows.empty())
            rows.push_back(std::string("RLD ")+RadarModeName(s.radarMode)+"  NO CONTACTS  (Ctrl+Alt+R mode, T target, C ECM)");
        else if(s.radarMode!=RadarDem)
            rows[0]=std::string("[")+RadarModeName(s.radarMode)+"] "+rows[0];
        const Rect tat=rows.empty()?Rect():TadPlacement(s.settings,scale,left,top,right,bottom);
        if(!tat.w||!Vrv185IFaceSetPosition(s.tadRoot.c_str(),tat.x,tat.y))HideTad();
        else {
            for(int row=0;row<kTAD_ROWS;++row) {
                const std::string text=row<static_cast<int>(rows.size())?rows[row]:std::string();
                if(s.tadText[row]==text)continue;
                s.tadText[row]=text;IFace_SetString(kTAD_VAR[row],iface::Fit(text).c_str());
            }
            ShowTad();
        }
    } else HideTad();
    // 3D world-to-screen target bracket (T-1018): project confirmed missile,
    // live TAD designation, priority RWR threat, player's engine target, or
    // nearest hostile in TSM/THR mode using the verified view camera transform.
    {
        Handle boxTarget=0;
        int boxKind=BracketTad;
        const MissileTrack* missilePri=s.settings.mws?s.missiles.Priority():nullptr;
        const Track* trackPri=s.settings.rwr?s.tracker.Priority():nullptr;
        const ContactEntry* desigEntry=s.designation?s.contacts.Find(s.designation):nullptr;
        if(missilePri&&IsAround(static_cast<Handle>(missilePri->handle))) {
            boxTarget=static_cast<Handle>(missilePri->handle);boxKind=BracketThreat;
        } else if(desigEntry&&desigEntry->state!=LastKnown&&IsAround(static_cast<Handle>(desigEntry->handle))) {
            boxTarget=static_cast<Handle>(desigEntry->handle);
            boxKind=(panel.status[IFF]==Nominal&&desigEntry->identity==Friendly)?BracketFriendly:BracketTad;
        } else if(trackPri&&IsAround(static_cast<Handle>(trackPri->handle))) {
            boxTarget=static_cast<Handle>(trackPri->handle);boxKind=BracketThreat;
        } else {
            const Handle engineTarget=GetTarget(ship);
            if(engineTarget&&engineTarget!=ship&&IsAround(engineTarget)&&IsCraftButNotPerson(engineTarget)&&IsVisibleTo(engineTarget,team)) {
                boxTarget=engineTarget;
                const Identity id=panel.status[IFF]==Nominal?IdentityOf(ship,engineTarget):Unknown;
                boxKind=id==Hostile?BracketThreat:id==Friendly?BracketFriendly:BracketTad;
            } else if(s.radarMode!=RadarDem) {
                float bestDist=1e30f;
                for(const auto& e:s.contacts.Entries()) {
                    if(e.state==LastKnown||e.identity!=Hostile||!IsAround(static_cast<Handle>(e.handle)))continue;
                    const float d=Dot(e.offset,e.offset);
                    if(d<bestDist){bestDist=d;boxTarget=static_cast<Handle>(e.handle);boxKind=BracketThreat;}
                }
            }
        }
        bool projected=false;
        if(boxTarget&&!s.boxRoot.empty()) {
            if(unsigned char* cam=thirdperson::ViewCamera()) {
                const Vector pos=GetPosition(boxTarget);
                marker::Point px{};
                if(thirdperson::ProjectWith(cam,{pos.x,pos.y+1.5f,pos.z},px)) {
                    const int side=Pixels(kBOX_SIZE,scale);
                    const int bx=static_cast<int>(std::lround(px.x))-side/2;
                    const int by=static_cast<int>(std::lround(px.y))-side/2;
                    if(bx>=left&&by>=top&&bx+side<=right&&by+side<=bottom&&Vrv185IFaceSetPosition(s.boxRoot.c_str(),bx,by)) {
                        ShowBox(boxKind);
                        projected=true;
                    }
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
    if(!at.w||!Vrv185IFaceSetPosition(s.warnRoot.c_str(),at.x,at.y)){HideWarn();return;}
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
