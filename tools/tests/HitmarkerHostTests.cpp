// Run the production observation/resolution bodies against an observable
// health boundary, also executable against the T-553 source preimage.
#include "Hitmarker.h"
#include "HostPolicy.h"
#include "CombatEvents.h"
#include "Untouchable.h"
#include "LocalSoundPool.h"
#include "ShieldCore.h"
#include "PresentationDiskCache.h"
#include <cstdio>
#include <cstdlib>
#include <map>
#include <vector>
#include <set>
using namespace vrv::hitmarker;
namespace audio=vrv::audio;namespace fs=std::filesystem;
namespace combat=vrv::combat;
struct Hit { int victim=0; long hpBefore=0, maxHp=0; float value=0; bool killed=false; };
static const int kHITS=32;
struct State {
    Settings settings;
    bool renderedValid=false,stale=false;
    bool soundMissing[3]={};int soundNotes[3]={};
    double lastSound=-1000;Kind lastSoundKind=kNONE;
    std::vector<audio::Clip> localSounds;audio::Pools soundPools;
    struct SoundVariant {std::string name;float rate=0;};
    std::map<std::string,SoundVariant> soundVariants;size_t soundBytes=0;
    std::vector<int> soundHandles;
    std::string soundError;
    Style presented,rendered;
    struct Weapon {std::string odf,ordnance;WeaponKind category=UnknownWeapon;};
    std::map<std::string,Weapon> catalog;
    struct Impact {int owner=0;std::string ordnance;double at=0;};
    std::map<int,Impact> impacts;
    Hit hits[kHITS]; int hitCount=0;
    DamageTracker damage;
    Timeline timeline;
    bool started=true, offLogged=false;
    bool ready=true,previewing=false;
    bool previewPinned=false;float previewX=0,previewY=0;
    float scale=2;
    int reticleHalf=16;
    int renderedSide=0;
    struct CachedStyle {Style style;int side;std::string root;};
    std::vector<CachedStyle> styleCache;size_t styleBytes=0;
    int generation=0;
    std::string root="|VrvHitmark",shown;
};
static State state;
static TargetKind fixtureTarget=kCOMBAT;
[[maybe_unused]] static bool TargetEnabled(int) {return state.settings.targets[fixtureTarget];}
static std::map<int,long> health;
static std::vector<Kind> played;
static bool network=false;
static int world=0;
static int menuEntered=0;
[[maybe_unused]] static int IFace_GetInteger(const char*) {return menuEntered;}
static float anchorX=960,anchorY=540;
static bool anchorValid=true;
static int controlX=0,controlY=0;
static State &S() {return state;}
static int GetCurWorld() {return world;}
static bool Allowed() {return !network;}
static bool LocalOwner(int owner) {return owner==1;}
static bool Hostile(int owner,int victim) {return owner==1 && victim>=10;}
static bool IsAround(int victim) {return health.count(victim)!=0;}
static long GetCurHealth(int victim) {return health.at(victim);}
static double fixtureTime=10.0;
static double GetTime() {return fixtureTime;}
static void VrvLog(const char*,...) {}
static void Note(const char*,Kind,int) {}
static void NoteHit(Kind,int) {}
static void Hide() {state.shown.clear();}
static bool Vrv185GetReticleScreenPosition(float& x,float& y) {x=anchorX;y=anchorY;return anchorValid;}
static bool Vrv185IFaceSetPosition(const char*,int x,int y) {controlX=x;controlY=y;return true;}
static bool rootActive=false;
static std::set<std::string> activeFrames;
static bool IFace_IsActive(const char*) {return rootActive;}
static void IFace_Activate(const char*name) {
    if(state.root==name){rootActive=true;for(int k=0;k<3;++k)for(int f=0;f<FrameCount(state.rendered);++f)activeFrames.insert(state.root+"."+FrameControl(static_cast<Kind>(k),f));}
    else activeFrames.insert(name);
}
static void IFace_Deactivate(const char*name) {activeFrames.erase(name);}
static void HideFrames(){activeFrames.clear();state.shown.clear();}
bool PrepareStyle(const Style&);
static std::string mountedCfg;static bool mountFails=false;static int rebuilds=0;
static bool MountHitmarkerFiles(const std::map<std::string,std::string>&files,const std::string&cfg,int){++rebuilds;mountedCfg=files.at(cfg);return !mountFails;}
enum ObjectInfoType {Get_ODF,Get_Weapon0ODF,Get_Weapon1ODF,Get_Weapon2ODF,Get_Weapon3ODF,Get_Weapon4ODF};
static std::vector<std::string> equipped;
static std::map<int,std::string> sourceOdf;
static std::map<std::string,std::pair<std::string,std::string>> definitions;
static bool GetObjInfo(int h,ObjectInfoType info,char*out) {
    std::string name;if(h==1 && info>=Get_Weapon0ODF && static_cast<size_t>(info-Get_Weapon0ODF)<equipped.size())name=equipped[info-Get_Weapon0ODF];
    else if(info==Get_ODF && sourceOdf.count(h))name=sourceOdf[h];
    strcpy_s(out,64,name.c_str());return !name.empty();
}
static std::map<std::string,std::string> weaponParents;
static void CleanODFName(char*name) {const auto key=WeaponKey(name);strcpy_s(name,64,key.c_str());}
static bool DoesODFExist(const char*name) {return definitions.count(WeaponKey(name))!=0;}
static bool OpenODF(const char*name) {return DoesODFExist(name);}
static void CloseODF(const char*) {}
static void GetODFString(const char*file,const char*block,const char*key,size_t size,char*out,const char*) {
    const auto id=WeaponKey(file);std::string value;
    if(!strcmp(block,"WeaponClass")) {
        if(!strcmp(key,"classLabel")) {if(weaponParents.count(id))value=weaponParents[id];}
        else if(definitions.count(id))value=!strcmp(key,"ordName")?definitions[id].first:definitions[id].second;
    }
    strcpy_s(out,size,value.c_str());
}
static Settings fixtureProfile;
static std::set<std::string> audioFiles;
static std::string audioPlayed;static float audioRate=0;
static std::map<std::string,std::string> wavFiles;
static int stoppedSounds=0,mountedSounds=0;static bool soundMountFails=false;
static bool LoadFile(const char*name,void*out,size_t&bytes){const auto it=wavFiles.find(name);if(it==wavFiles.end()){bytes=0;return false;}const auto size=it->second.size();if(!out||bytes<size){bytes=size;return false;}bytes=size;memcpy(out,it->second.data(),size);return true;}
static bool MountHitmarkerSound(const std::string&bytes,std::string&name){if(soundMountFails)return false;name="fixture_variant_"+std::to_string(++mountedSounds)+".wav";wavFiles[name]=bytes;return true;}
static bool IsAudioPlaying(int&handle){handle=0;return false;}
static void StopAudio(int){++stoppedSounds;}
static bool DoesFileExist(const char*file){return audioFiles.count(file)!=0;}
static int StartAudio2D2(const char*file,float,float,float rate,bool,bool,bool,bool){audioPlayed=file;audioRate=rate;return 1;}
static float RuntimeHudScale(){return 2;}
static int MissionReticlePercent(){return 100;}
static Settings SettingsFromProfile(){return fixtureProfile;}
static void ResetEditor(){}
static void (*drawCallback)()=nullptr;
static void Vrv185SetReticleDrawCallback(void(*callback)()){drawCallback=callback;}
static int runtimeCfgCalls=0;
static bool ExecRuntimeCfg(const char*){++runtimeCfgCalls;return true;}
namespace vrv {namespace profile {[[maybe_unused]] static std::wstring Folder(){return L"";}}}
void ObserveDamage(int Owner,int Victim,long HpBefore,long MaxHp,float Value,int Source=0);
namespace vrv { namespace satrts {static bool IsSatelliteActive() {return false;} } }
static void Play(Kind kind) {played.push_back(kind);}
#include "hitmarker_host_impl.inc"
static int checks=0;
static void Check(bool ok,const char* text) {++checks; if(!ok) {fprintf(stderr,"FAIL: %s\n",text); exit(1);}}
static void Reset() {state=State();state.settings.enabled=true;health={{10,1000}};played.clear();network=false;world=0;anchorValid=true;menuEntered=0;rootActive=false;activeFrames.clear();equipped.clear();sourceOdf.clear();definitions.clear();weaponParents.clear();fixtureTime=10.0;}
int main() {
    Reset();
    Shield::State shield;const auto shieldRules=Shield::DefaultRules();Shield::Start(shield,1000,shieldRules);
    ObserveDamage(1,10,1000,1000,25);
    float absorbed=0;bool broke=false;const float hull=Shield::Hit(shield,25,shieldRules,10,absorbed,broke);
    ObserveShieldDamage(1,10,absorbed,0);Resolve();
    Check(hull==0&&shield.points==75&&health[10]==1000&&played==std::vector<Kind>{kNORMAL},"confirmed shield depletion produces Normal even when the hull stays intact");
    Reset();ObserveDamage(1,10,1000,1000,600);ObserveShieldDamage(1,10,100,0);health[10]=500;Resolve();
    Check(played==std::vector<Kind>{kHEAVY},"shield and hull damage coalesce once, preserving measured Heavy priority");
    Reset();ObserveDamage(1,10,1000,1000,2000);ObserveShieldDamage(1,10,100,0);ObserveKill(10,1);health.erase(10);Resolve();
    Check(played==std::vector<Kind>{kKILL},"confirmed local death outranks a shield hit in the same turn");
    Reset();ObserveShieldDamage(1,10,0,0);ObserveShieldDamage(1,10,-1,0);ObserveShieldDamage(1,10,NAN,0);ObserveShieldDamage(1,10,INFINITY,0);Resolve();
    Check(played.empty(),"zero, healing and nonfinite shield evidence cannot create a hit");
    Reset();ObserveShieldDamage(3,10,10,0);ObserveShieldDamage(1,1,10,0);Resolve();
    Check(played.empty(),"foreign and self shield damage cannot credit the local player");
    Reset();network=true;ObserveShieldDamage(1,10,10,0);network=false;world=1;ObserveShieldDamage(1,10,10,0);world=0;Resolve();
    Check(played.empty(),"network and prediction shield events remain suppressed");
    Reset();state.settings.enabled=false;ObserveShieldDamage(1,10,10,0);state.settings.enabled=true;state.settings.targets[fixtureTarget]=false;ObserveShieldDamage(1,10,10,0);Resolve();
    Check(played.empty(),"master and target switches apply to confirmed shield hits");
    Reset();equipped={"grocket"};definitions["grocket"]={"rocket","ROCK"};state.settings.profiles.categories[Rocket].custom=true;state.settings.profiles.categories[Rocket].style.colour[0]=4;
    ObserveOrdnance(1,10,"rocket");ObserveDamage(1,10,1000,1000,25);ObserveShieldDamage(1,10,25,0);Resolve();
    Check(state.presented.colour[0]==4,"shield-only confirmation retains the already consumed ordnance profile");
    Reset();
    ObserveDamage(1,10,1000,1000,500);
    ObserveDamage(1,10,500,1000,10);
    health[10]=490; Resolve();
    Check(played==std::vector<Kind>{kHEAVY},"production host must preserve a 50 percent hit followed by a 1 percent hit");
    Reset();
    ObserveDamage(1,10,1000,1000,250);
    ObserveDamage(1,10,750,1000,250);
    health[10]=500; Resolve();
    Check(played==std::vector<Kind>{kNORMAL},"production host must not combine two 25 percent shots into heavy");
    Reset();
    ObserveDamage(1,10,1000,1000,100);
    ObserveDamage(3,10,1000,1000,600);
    health[10]=400; Resolve();
    Check(played.empty(),"production host must not credit foreign damage after an absorbed local shot");
    Reset(); ObserveDamage(1,10,1000,1000,100); ObserveKill(10,1); health.erase(10); Resolve();
    Check(played==std::vector<Kind>{kKILL},"one local kill yields only one kill presentation");
    // T-612: a death callback names no killer once the killer is gone; the last hit is the witness.
    Reset(); ObserveDamage(1,10,1000,1000,100); ObserveKill(10,0); health.erase(10); Resolve();
    Check(played==std::vector<Kind>{kKILL},"a kill the engine names no killer of is the local player's when they hit it last");
    Reset(); ObserveDamage(1,10,1000,1000,100); ObserveDamage(3,10,1000,1000,100); ObserveKill(10,0); health.erase(10); Resolve();
    Check(played.empty(),"and not when someone else hit it after them");
    Reset(); ObserveDamage(1,10,1000,1000,100); ObserveKill(10,3); health.erase(10); Resolve();
    Check(played.empty(),"a foreign kill cannot resolve an outstanding local shot");
    Reset(); ObserveDamage(1,10,1000,1000,100); health[10]=1000; Resolve();
    Check(played.empty(),"zero effective damage is silent");
    Reset(); network=true; ObserveDamage(1,10,1000,1000,500); health[10]=500; Resolve();
    Check(played.empty(),"network callbacks cannot produce feedback");
    Reset(); world=1; ObserveDamage(1,10,1000,1000,500); world=0; health[10]=500; Resolve();
    Check(played.empty(),"prediction-world callbacks cannot produce feedback");
    Reset(); state.settings.enabled=false; ObserveDamage(1,10,1000,1000,500); state.settings.enabled=true; health[10]=500; Resolve();
    Check(played.empty(),"disabled observation cannot reappear after enabling");
    for(int category=0;category<kTARGET_COUNT;++category) {
        Reset();fixtureTarget=static_cast<TargetKind>(category);state.settings.targets[category]=false;
        ObserveDamage(1,10,1000,1000,500);health[10]=500;ObserveKill(10,1);Resolve();
        Check(played.empty(),"each disabled target category blocks both damage and kill feedback");
        Reset();state.settings.targets[category]=true;
        ObserveDamage(1,10,1000,1000,500);health[10]=500;Resolve();
        Check(played==std::vector<Kind>{kHEAVY},"each enabled category retains legitimate damage feedback");
    }
    Reset();ObserveDamage(1,10,1000,1000,100);health[10]=0;Resolve();played.clear();health.erase(10);
    ObserveKill(10,1);Resolve();
    Check(played==std::vector<Kind>{kKILL},"delayed ObjectKilled still draws Kill when IsAround is false after destruction");
    Reset();Trigger(state.timeline,kNORMAL,10.0);anchorX=976;anchorY=716;Show();
    const int half=BoxPixels(state.settings,state.reticleHalf,state.scale)/2;
    Check(controlX==976-half && controlY==716-half,"production Show centers the X on the rendered reticle");
    Check(activeFrames==std::set<std::string>{state.root+".N0"},"parent activation must leave exactly one normal frame, never the red kill frames");
    anchorX=320;anchorY=240;Show();
    Check(controlX==320-half && controlY==240-half,"the existing frame follows a moving reticle without another damage event");
    anchorValid=false;Show();
    Check(state.shown.empty(),"missing reticle hides the mark rather than pinning it to screen centre");
    Reset();Trigger(state.timeline,kNORMAL,10.0);Show();menuEntered=1;Show();
    Check(state.shown.empty(),"native render-follow cannot reactivate a mark over the Escape menu");
    Reset();equipped={"gmini"};definitions["gmini"]={"mini","GUN"};sourceOdf[77]="mini.odf";state.settings.profiles.categories[Gun].custom=true;
    state.settings.profiles.categories[Gun].style.colour[0]=4;
    ObserveDamage(1,10,1000,1000,100,77);health[10]=900;Resolve();
    Check(state.presented.colour[0]==4,"production resolution chooses the damaging weapon category's colour");
    Reset();equipped={"grocket","gmini"};definitions["grocket"]={"rocket","ROCK"};definitions["gmini"]={"mini","GUN"};CatalogWeapons(1);
    equipped={"gmini"};sourceOdf[77]="rocket.odf";
    const auto delayed=DamageWeapon(1,77);
    Check(delayed.odf=="grocket" && delayed.category==Rocket,"delayed projectile uses the catalogued original weapon after the equipped gun changes");
    equipped={"grocket2"};definitions["grocket2"]={"rocket","ROCK"};
    Check(DamageWeapon(1,77).odf.empty() && DamageWeapon(1,77).category==Rocket,"shared ordnance falls back to its common category rather than choosing an arbitrary weapon");
    equipped={"gcannon"};definitions["gcannon"]={"rocket","CANN"};
    Check(DamageWeapon(1,77).category==UnknownWeapon,"ambiguous cross-category ordnance uses the explicit unknown profile");
    Reset();equipped={"gfafmslvsr_c"};definitions["gfafmslvsr_c"]={"fafmsl_c",""};
    weaponParents["gfafmslvsr_c"]="gfafmsl_c";definitions["gfafmsl_c"]={"fafmsl_c","ROCK"};
    state.settings.profiles.categories[Rocket].custom=true;state.settings.profiles.categories[Rocket].style.size=150;
    state.settings.profiles.categories[Rocket].style.gap=0;
    sourceOdf[77]="fafmsl_c.odf";
    ObserveDamage(1,10,1000,1000,100,77);health[10]=900;Resolve();
    Check(state.presented.size==150 && state.presented.gap==0,"FAF missile inherits Rocket category through WeaponClass and applies its custom geometry");
    state.settings.profiles.weapons["gfafmslvsr_c"].custom=true;state.settings.profiles.weapons["gfafmslvsr_c"].style.size=175;
    ObserveDamage(1,10,900,1000,100,77);health[10]=800;Resolve();
    Check(state.presented.size==175,"individual FAF profile still overrides the inherited Rocket category");
    Reset();equipped={"grocket"};definitions["grocket"]={"rocket","ROCK"};
    state.settings.profiles.categories[Rocket].custom=true;state.settings.profiles.categories[Rocket].style.colour[0]=4;
    ObserveOrdnance(1,10,"rocket.odf");ObserveDamage(1,10,1000,1000,100);health[10]=900;Resolve();
    Check(state.presented.colour[0]==4,"ordnance callback selects Rocket custom when DAMAGE.source has no queryable ODF");
    Check(state.impacts.empty(),"impact identity is consumed once");
    ObserveDamage(1,10,900,1000,100);health[10]=800;Resolve();
    Check(state.presented.colour[0]==0,"a later unidentified shot cannot inherit an earlier rocket identity");
    ObserveOrdnance(1,10,"rocket");fixtureTime+=0.1;ObserveDamage(1,10,800,1000,100);health[10]=700;Resolve();
    Check(state.presented.colour[0]==0,"a prior simulation instant cannot supply a stale ordnance identity");
    ObserveOrdnance(1,10,"rocket");ObserveOrdnance(3,10,"rocket");ObserveDamage(1,10,700,1000,100);health[10]=600;Resolve();
    Check(state.presented.colour[0]==0,"foreign impact invalidates preceding local identity");
    world=1;ObserveOrdnance(1,10,"rocket");world=0;
    Check(state.impacts.empty(),"prediction ordnance cannot label authoritative damage");
    ObserveOrdnance(1,10,"rocket");ForgetObject(10);
    Check(state.impacts.empty(),"deleted and reused handles cannot retain ordnance identity");
    ObserveOrdnance(1,10,"rocket");ObserveDamage(1,10,600,1000,0);health[10]=600;Resolve();
    Check(state.impacts.empty(),"zero-damage callbacks consume identity without creating a hit");
    equipped={"gmini"};definitions["gmini"]={"mini","GUN"};sourceOdf[77]="mini";
    ObserveOrdnance(1,10,"rocket");ObserveDamage(1,10,600,1000,100,77);health[10]=500;Resolve();
    Check(state.presented.colour[0]==0,"direct damage source outranks a conflicting ordnance callback");
    state.settings.profiles.categories[Rocket].style.fadeOut=100;
    ObserveOrdnance(1,10,"rocket");ObserveDamage(1,10,500,1000,100);health[10]=400;Resolve();fixtureTime+=0.05;Show();
    Check(activeFrames.size()==1 && *activeFrames.begin()==state.shown && state.shown!="|VrvHitmark.N0","faded Rocket custom leaves exactly one selected layer after root activation");
    Reset();state.settings.sounds=true;state.localSounds={{"hit_mark.wav",11025,"Normal"},{"hit_crit.wav",11025,"Heavy"},{"hit_kill.wav",11025,"Kill"}};
    for(const auto&clip:state.localSounds){state.soundPools.groups[clip.name.substr(0,clip.name.size()-4)]={clip.name};audioFiles.insert(clip.name);}
    ProductionPlay(kNORMAL);Check(audioPlayed=="hit_mark.wav" && audioRate==11025,"local hit_mark uses its configured file and actual sample rate");
    fixtureTime+=0.01;ProductionPlay(kKILL);
    Check(audioPlayed=="hit_kill.wav" && audioRate==11025,"Kill sound is not throttled by a preceding normal hit and retains its real rate");
    fixtureTime+=0.1;state.localSounds.push_back({"vrv_hit_mark_userhash_pcm16m_v1.wav",11025,"User"});
    state.soundPools.groups["hit_mark"]={"vrv_hit_mark_userhash_pcm16m_v1.wav"};audioFiles.insert("vrv_hit_mark_userhash_pcm16m_v1.wav");
    ProductionPlay(kNORMAL);
    Check(audioPlayed=="vrv_hit_mark_userhash_pcm16m_v1.wav","local hit pool requests its unique cache name even when an old hit_mark.wav exists");
    sound::Pcm tone;tone.rate=11025;tone.samples.resize(11025);
    for(size_t i=0;i<tone.samples.size();++i)tone.samples[i]=static_cast<int16_t>(std::lround(10000*std::sin(i*0.25)));
    wavFiles["vrv_hit_mark_userhash_pcm16m_v1.wav"]=sound::Encode(tone);
    auto&var=state.settings.soundSettings.voice[kNORMAL];var.pitch=var.stretch=var.cutoff=true;var.pitchMin=var.pitchMax=125;var.stretchMin=var.stretchMax=150;var.cutoffMin=var.cutoffMax=100;
    fixtureTime+=0.1;ProductionPlay(kNORMAL);sound::Pcm heard;
    Check(audioPlayed.rfind("fixture_variant_",0)==0&&audioRate==13781.25f&&sound::Decode(wavFiles[audioPlayed],heard),"actual host plays a mounted transformed WAV at its independently selected pitch");
    Check(std::abs(heard.samples.size()/audioRate-0.1f)<0.001f,"actual host cutoff stays 100ms with non-neutral pitch and full-length stretch");
    const int beforeCache=mountedSounds;for(int i=0;i<100;++i){fixtureTime+=0.1;ProductionPlay(kNORMAL);}
    Check(mountedSounds<=beforeCache+7&&state.soundVariants.size()<=8,"rapid hits reuse at most eight variants per clip and configuration");
    state.soundVariants.clear();state.soundBytes=0;WarmSounds();
    const int warmedSounds=mountedSounds;
    Check(state.soundVariants.size()==8,"loading prewarms all eight configured audio variants");
    for(int i=0;i<100;++i){fixtureTime+=0.1;ProductionPlay(kNORMAL);}
    Check(mountedSounds==warmedSounds,"100 hits after warm-up mount no audio files");
    state.settings.soundSettings.voice[kNORMAL]=sound::Variation();fixtureTime+=0.1;ProductionPlay(kNORMAL);
    Check(audioPlayed=="vrv_hit_mark_userhash_pcm16m_v1.wav"&&audioRate==11025,"switching all effects off restores the original file and sample rate");
    const int handles=static_cast<int>(state.soundHandles.size()),beforeStop=stoppedSounds;StopSounds();
    Check(state.soundHandles.empty()&&stoppedSounds==beforeStop+handles,"lifecycle teardown stops owned sounds before their WAV stream is released");
    fixtureTime+=0.1;state.soundPools.groups["hit_mark"]={"missing_user.wav"};audioPlayed.clear();ProductionPlay(kNORMAL);
    Check(audioPlayed.empty(),"missing configured user sound cannot silently substitute the old procedural hitmark");
    fixtureProfile=state.settings;fixtureProfile.profiles.categories[Rocket].custom=true;fixtureProfile.profiles.categories[Rocket].style.fadeOut=75;
    audioFiles.insert("vrv_hitmark.cfg");state.ready=true;state.stale=false;Trigger(state.timeline,kKILL,fixtureTime);
    Begin();
    Check(state.started && !state.ready && state.stale && state.timeline.kind==kNONE,"load reinitialization invalidates missing native controls despite an indexed cfg");
    Check(drawCallback!=nullptr && state.settings.profiles.categories[Rocket].style.fadeOut==75,"load restores the native draw callback and persisted custom weapon settings");
    ObserveDamage(1,10,1000,1000,100);health[10]=900;Resolve();
    Check(state.ready && !state.shown.empty(),"first confirmed hit rebuilds and displays after presentation reinitialization");
    static int sharedDamage=0,sharedOrdnance=0;
    combat::Hooks().damage=[](int,int,int,float){++sharedDamage;};combat::Hooks().ordnance=[](int,int,const char*){++sharedOrdnance;};
    state.settings.enabled=false;world=0;ObserveDamage(1,10,1000,1000,10);ObserveOrdnance(1,10,"rocket");
    Check(sharedDamage==1&&sharedOrdnance==1,"shared Killfeed evidence remains independent of disabled hitmarkers");
    world=1;ObserveDamage(1,10,1000,1000,10);ObserveOrdnance(1,10,"rocket");world=0;
    Check(sharedDamage==1&&sharedOrdnance==1,"shared evidence rejects prediction-world replay before publishing");combat::Hooks()=combat::Observers();
    Reset();Style large;large.size=300;large.gap=128;large.length[0]=64;large.stroke=8;
    const auto savedStyle=state.settings;
    state.previewPinned=state.previewing=true;state.previewX=670;state.previewY=162;
    Check(PrepareStyle(large)&&state.renderedSide==180&&mountedCfg.find("Size(180, 180)")!=std::string::npos,"extreme editor preview fits its reserved sample area");
    Trigger(state.timeline,kNORMAL,fixtureTime);Show();
    Check(controlX==670-90*static_cast<int>(state.scale)&&controlY==162-90*static_cast<int>(state.scale),"preview positioning uses the resized control rather than the natural image size");
    Check(Same(state.settings,savedStyle),"fitting a preview does not change saved gameplay settings");
    const int previewBuilds=rebuilds;
    Check(PrepareStyle(large)&&rebuilds==previewBuilds,"unchanged editor samples reuse their fitted controls");
    state.previewPinned=false;
    Check(PrepareStyle(large)&&state.renderedSide>180&&rebuilds==previewBuilds+1,"returning to gameplay restores the natural display size even for the same style");
    state.previewPinned=true;mountFails=true;large.gap=127;
    Check(!PrepareStyle(large),"a failed fitted rebuild cannot display an oversized stale gameplay control in the editor");
    Show();Check(state.shown.empty(),"render-follow hides the oversized stale control after a failed preview rebuild");mountFails=false;
    Reset();state.previewPinned=state.previewing=true;state.renderedSide=180;
    ObserveDamage(1,10,1000,1000,100);health[10]=900;Resolve();
    Check(!state.previewPinned&&!state.previewing&&state.renderedSide==BoxSideUnits(state.settings,state.reticleHalf,state.scale),"real damage exits preview presentation and restores natural gameplay geometry");
    Reset();state.settings.profiles.categories[Rocket].custom=true;
    state.settings.profiles.categories[Rocket].style.size=150;
    state.settings.profiles.categories[Gun]=state.settings.profiles.categories[Rocket];
    const int beforeWarm=rebuilds;
    WarmStyles();const int warmedBuilds=rebuilds;
    Check(warmedBuilds==beforeWarm+1 && state.styleCache.size()==2,
        "default and distinct weapon styles share one native mount");
    Check(mountedCfg.find("CreateControl(\"VrvHitmark1\"")!=std::string::npos &&
        mountedCfg.find("CreateControl(\"VrvHitmark2\"")!=std::string::npos,
        "the single config creates both original controls");
    const std::string gunRoot=state.root;
    const Style rocketStyle=state.settings.profiles.categories[Rocket].style;
    Check(PrepareStyle(rocketStyle)&&state.root!=gunRoot,"configured rocket has its own preloaded controls");
    for(int i=0;i<100;++i) {
        Check(PrepareStyle(i%2?static_cast<Style>(state.settings):rocketStyle),"alternating gun/rocket style is available");
        Trigger(state.timeline,kNORMAL,fixtureTime);Show();fixtureTime+=0.1;
        Check(activeFrames.size()==1,"cached style switch displays exactly one current frame");
    }
    Check(rebuilds==warmedBuilds,"100 alternating gun/rocket hits generate and mount no files");
    // T-1025: HostPolicy Hitmarkers and HitSounds gate visual marks and hit audio independently.
    {
        Reset();
        vrv::hostpolicy::Mask m = vrv::hostpolicy::DefaultMask;
        vrv::hostpolicy::Set(m, vrv::hostpolicy::Hitmarkers, false);
        vrv::hostpolicy::SyncSession(true, vrv::hostpolicy::Encode(m).c_str());
        Trigger(state.timeline, kNORMAL, fixtureTime);
        Show();
        Check(state.shown.empty(), "HostPolicy Hitmarkers off hides visual hitmarkers in MPI");
        state.settings.sounds = true;
        audioFiles.insert("hit_mark.wav");
        audioPlayed.clear();
        ProductionPlay(kNORMAL);
        Check(!audioPlayed.empty(), "HostPolicy HitSounds stays active when only visual Hitmarkers are disabled");
        vrv::hostpolicy::Set(m, vrv::hostpolicy::HitSounds, false);
        vrv::hostpolicy::SyncSession(true, vrv::hostpolicy::Encode(m).c_str());
        fixtureTime += 1.0;
        audioPlayed.clear();
        ProductionPlay(kNORMAL);
        Check(audioPlayed.empty(), "HostPolicy HitSounds off silences hitmarker audio in MPI");
        vrv::hostpolicy::ResetSession();
    }
    printf("PASS: %d production hitmarker host checks.\n",checks);
}
