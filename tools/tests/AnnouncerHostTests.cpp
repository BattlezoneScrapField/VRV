#include "Announcer.h"
#include "GamePrefs.h"
#include "IFaceText.h"
#include "SettingsLayoutChecks.h"
#include <filesystem>
#include <fstream>
#include <cstdio>
#include <cstdlib>
#include <process.h>
#include <type_traits>
#include <set>
using namespace vrv::announcer;
namespace audio=vrv::audio;
namespace combat=vrv::combat;
namespace hitmarker=vrv::hitmarker;
namespace gameprefs=vrv::gameprefs;
namespace uitext=vrv::uitext;
namespace hudtune=vrv::hudtune;
namespace fs=std::filesystem;
using Voice=vrv::audio::Clip;
struct Row {std::string key,label,value;double low=0,high=1,step=1;};
using Handle=int;
using DLLAudioHandle=int;
enum Relation {TEAMRELATIONSHIP_INVALIDHANDLE,TEAMRELATIONSHIP_SAMETEAM,TEAMRELATIONSHIP_ALLIEDTEAM,TEAMRELATIONSHIP_ENEMYTEAM};
enum ObjectInfoType {Get_GOClass,Get_Weapon0ODF=10};
struct Unit {bool human=false,person=false,building=false,craft=true;int team=2;const char*cls="CLASS_WINGMAN";const char*weapon="";};
Unit units[16];int world=0;double now=0;int checks=0;Decision traced;int stops=0;
int GetCurWorld(){return world;}double GetTime(){return now;}int GetTeamNum(int h){return units[h].team;}
long GetCurHealth(int){return 100;}
bool IsPlayer(int h){return units[h].human;}bool IsPerson(int h){return units[h].person;}
bool IsBuilding(int h){return units[h].building;}bool IsCraftButNotPerson(int h){return units[h].craft&&!units[h].person;}
int GetLocalPlayerTeamNumber(){return 1;}int GetPlayerHandle(int team){return team==1?1:0;}
unsigned long GetLocalPlayerDPID(){return 123;}
Relation GetTeamRelationship(int a,int b){return units[a].team==units[b].team?TEAMRELATIONSHIP_SAMETEAM:TEAMRELATIONSHIP_ENEMYTEAM;}
bool GetObjInfo(int h,int type,char *out){const char*value=type==Get_GOClass?units[h].cls:type==Get_Weapon0ODF?units[h].weapon:"";strcpy_s(out,64,value);return value[0]!=0;}
std::map<std::string,std::string> weaponCategories;
bool GetODFStringInherited(const char*odf,const char*,const char*,char*out,size_t size,const char*){const auto value=weaponCategories[odf];strcpy_s(out,size,value.c_str());return !value.empty();}
struct Player {unsigned long id=0;uint64_t epoch=0;};
struct State {
    Config config;Tracker tracker,preview;ShipRoster roster;Arbiter arbiter,previewQueue;std::map<int,uint64_t> life;
    double lastTime=-1,lastVoice=-1e9;
    uint64_t sequence=0,playerEpoch=0;Player players[16];bool started=true,resultAnnounced=false,made=true;
    int section=0,event=0,row=0,traceBudget=200;std::vector<Voice> voices;vrv::audio::Pools pools;
    std::vector<DLLAudioHandle> sounds;std::string status;
    std::map<DLLAudioHandle,int> priorities;std::map<DLLAudioHandle,Event> playingEvents;
    fs::path folder;
};
State state;State&S(){return state;}
std::string savedSettings;
void SaveNow(){savedSettings=Save(state.config);}
std::map<std::string,std::string> uiStrings;
std::set<std::string> activeControls;
bool IFace_IsActive(const char *name){return activeControls.count(name)!=0;}
void IFace_Activate(const char *name){activeControls.insert(name);}
void IFace_Deactivate(const char *name){activeControls.erase(name);}
void IFace_SetString(const char *key,const char *value){uiStrings[key]=value;}
void Refresh();
std::string Read(const fs::path&path){std::ifstream f(path,std::ios::binary);return std::string(std::istreambuf_iterator<char>(f),{});}
float playedVolume=0,playedPan=999,playedRate=0;int plays=0;std::string playedName;
bool playbackFails=false;
void StopAudio(int){++stops;}
int StartAudio2D2(const char*name,float volume,float pan,float rate,bool,bool,bool,bool){playedName=name;playedVolume=volume;playedPan=pan;playedRate=rate;++plays;return playbackFails?0:456;}
void AddToMessagesBox(const char*){}void VrvLog(const char*,...){}
void Trace(const Kill&,const Decision&d){traced=d;}
int pressed=0;void Pressed(int code){pressed=code;}float RuntimeHudScale(){return 1;}
void Pump(Arbiter&,const Config&,bool);
#include "announcer_host_impl.inc"
void Check(bool v,const char*why){++checks;if(!v){std::fprintf(stderr,"FAIL host %s\n",why);std::exit(1);}}
template<class Fn>void FillEmpty(Fn fill){if constexpr(std::is_invocable_v<Fn,bool>)fill(true);else fill();}
int main(){
    units[1].human=true;units[1].team=1;
    state.config=Preset(1);state.config.enabled=true;
    ObserveKill(2,1,false);Check(state.tracker.actors.size()==1 && state.tracker.actors.begin()->second.spree==1,"actual AI death reaches solo counter");
    ObserveKill(2,1,false);Check(traced.reason==std::string("duplicate"),"production callback dedup");
    ObjectAdded(2);ObserveKill(2,1,false);Check(traced.spree==2,"new handle lifetime receives independent credit");
    world=1;ObjectAdded(3);ObserveKill(3,1,false);Check(state.life.count(3)==0,"prediction world does no cosmetic work");world=0;
    state.config=Config();state.config.enabled=true;EvidenceReset();
    units[2].human=true;units[2].team=2;ObjectAdded(2);
    ObserveKill(2,1,false);Check(state.tracker.actors.empty() && traced.reason==std::string("human survived craft loss"),"occupied craft ejection is not player death");
    units[2].person=true;ObserveKill(2,1,false);Check(state.tracker.actors.empty() && traced.reason==std::string("unknown human identity"),"unregistered remote identity fails closed");
    PlayerAdded(0xffffffffUL,2);Check(Participant(2).id==0,"unknown network ID cannot become a registered participant");
    PlayerAdded(456,2);const auto remote=Participant(2).id;
    ObserveKill(2,1,false);Check(traced.accepted,"registered human pilot confirmed death");
    Check(remote!=Participant(1).id,"local and remote identity domains distinct");
    units[3].human=true;units[3].team=2;Check(Participant(3).id==remote,"human identity survives vehicle changes");
    ObjectAdded(3);ObserveKill(3,1,true);Check(traced.accepted,"snipe confirms occupied human death before respawn");
    ObserveKill(3,1,false);Check(traced.reason==std::string("human survived craft loss"),"later hull loss cannot double count human");
    PlayerRemoved(456);Check(Participant(2).id==0 && state.tracker.actors.empty(),"disconnect clears identity and session counters");
    PlayerAdded(456,2);Check(Participant(2).id!=remote,"rejoin has fresh identity epoch");
    state.config.enabled=false;const auto count=state.life.size();ObserveKill(4,1,false);Check(state.life.size()==count,"master off allocates no kill evidence");
    const fs::path fixture=fs::temp_directory_path()/("vrv-announcer-admission-"+std::to_string(_getpid())+".wav");
    std::string wav="RIFF";const auto u32=[&](uint32_t v){wav.append(reinterpret_cast<const char*>(&v),4);};const auto u16=[&](uint16_t v){wav.append(reinterpret_cast<const char*>(&v),2);};
    u32(38);wav+="WAVEfmt ";u32(16);u16(1);u16(1);u32(22050);u32(44100);u16(2);u16(16);wav+="data";u32(2);u16(1000);
    const auto write=[&](){std::ofstream f(fixture,std::ios::binary);f.write(wav.data(),wav.size());};
    write();Voice voice;Check(Inspect(fixture,voice)&&voice.rate==22050,"production cache admission reads true sample rate");
    wav[22]=2;write();Check(!Inspect(fixture,voice),"stereo bypass rejected at playback admission");
    wav[22]=1;wav.pop_back();write();Check(!Inspect(fixture,voice),"truncated cache rejected");
    fs::remove(fixture);
    const std::string panel=Panel();int braces=0;bool nested=true;for(char ch:panel){if(ch=='{')++braces;if(ch=='}')--braces;nested=nested&&braces>=0;}
    Check(nested && braces==0 && panel.size()>4096,"complete UI uses its own indexed resource, beyond small runtime command buffer");
    CheckSettingsLayout(panel,gameprefs::EditorButtons(kPANEL_ROWS,7),Check);
    for(int section=0;section<7;++section){state.section=section;const auto rows=Rows();Check(!rows.empty()&&rows.size()<=kPANEL_ROWS,"every section fits actual visible rows");
        for(int i=0;i<kPANEL_ROWS;++i)for(const char *side:{"Minus","Plus"})activeControls.insert("VrvAnnouncer."+std::string(side)+std::to_string(i));
        for(size_t row=0;row<rows.size();++row){const auto before=Save(state.config);const int voicesBefore=plays;pressed=0;
            Click(40,30+static_cast<int>(row)*18,820,420);
            Check(state.row==static_cast<int>(row)&&pressed==0,"clicking a label selects help without invoking its action");
            Check(!uiStrings["vrv.ann.help0"].empty()&&!uiStrings["vrv.ann.defaults"].empty(),"every available Announcer row has semantic help and reset scope");
            Check(Save(state.config)==before&&plays==voicesBefore,"reading help neither changes settings nor plays a voice");}
        for(int i=0;i<kPANEL_ROWS;++i)for(const char *side:{"Minus","Plus"})
            Check((activeControls.count("VrvAnnouncer."+std::string(side)+std::to_string(i))!=0)==(i<(int)rows.size()),"empty rows have no visible edit buttons; populated rows retain theirs");}
    // The Targets section has every switch, including the Extractor.
    state.section=1;Check(Rows().size()==14,"six target switches, seven source switches and armed-combat option are visible");
    for(int row=0;row<kPANEL_ROWS;++row){const int y=30+row*18;Click(760,y,820,420);Check(pressed==100+row*2,"mouse minus coordinates match real control");
        Click(800,y,820,420);Check(pressed==101+row*2,"mouse plus coordinates match real control");}
    for(int section=0;section<7;++section){Click(40+section*94,409,820,420);Check(pressed==10+section,"section tab dispatch matches UI");}
    Click(770,409,820,420);Check(pressed==1,"back button is reachable");
    state.lastVoice=1000;state.lastTime=1001;EvidenceReset();Check(state.lastVoice<0 && state.lastTime<0,"new match/save-load rewinds shared voice clock safely");
    state.config.enabled=true;state.config.rules[Double].sound="voice.wav";state.config.rules[Double].volume=50;
    state.voices.push_back({"voice.wav",22050,"Source voice"});now=10;
    state.arbiter.Push(state.config,{Double,1,now,now,70});Pump(state.arbiter,state.config,false);
    Check(plays==1 && playedName=="voice.wav" && playedPan==0 && playedRate==22050 && std::abs(playedVolume-0.35f)<0.001,"real playback dispatcher uses centered 2D, true rate and multiplied gain");
    Check(state.sounds.size()==1,"playback retains its own audio handle");Stop();Check(stops>0 && state.sounds.empty(),"stop owns only its feature handles");
    EvidenceReset();state.config.rules[Double].sound="missing.wav";state.arbiter.Push(state.config,{Double,1,now,now,70});Pump(state.arbiter,state.config,false);
    Check(plays==1 && state.status.find("missing/invalid")!=std::string::npos,"missing mapping remains a silent event without SDK playback");
    Check(state.lastVoice<0 && state.arbiter.lastStart<0,"missing voice cannot consume the shared voice gap or event cooldown");
    EvidenceReset();state.config=Preset(1);state.config.enabled=true;
    state.config.rules[FirstBlood].sound="voice.wav";units[2].human=units[2].person=false;
    ObjectAdded(2);now=20;ObserveKill(2,1,false);ObjectAdded(3);units[3].human=false;units[3].person=false;
    now=21;ObserveKill(3,1,false);
    Check(state.arbiter.queue.size()==1 && state.arbiter.queue.front().event==FirstBlood,"unmapped higher kill tier cannot coalesce a playable lower announcement");
    Check(traced.multi==2 && traced.spree==2,"missing voices leave genuine multi/spree counters intact");
    Pump(state.arbiter,state.config,false);Check(playedName=="voice.wav" && state.lastVoice==21,"queued lower voice still starts after the missing higher tier");
    EvidenceReset();state.config.rules[Double].sound="voice.wav";state.config.rules[Double].cooldown=10;now=30;
    state.arbiter.Push(state.config,{Double,1,now,now,70});playbackFails=true;const int attempts=plays;
    Pump(state.arbiter,state.config,false);playbackFails=false;
    Check(plays==attempts+1 && state.sounds.empty() && state.status.find("Playback unavailable")!=std::string::npos,"native playback failure is reported without retaining a fake handle");
    Check(state.lastVoice<0 && state.arbiter.lastStart<0 && state.arbiter.last[Double]<0,"failed native playback rolls back gap and cooldown metadata");
    state.arbiter.Push(state.config,{Double,1,now,now,70});Pump(state.arbiter,state.config,false);
    Check(plays==attempts+2 && state.lastVoice==30,"valid event can play immediately after failed output");
    EvidenceReset();state.config.ordered=false;state.config.policy=Interrupt;state.config.gap=0;state.config.rules[Ultra].sound="voice.wav";now=40;
    state.previewQueue.Push(state.config,{Ultra,1,now,now,90});Pump(state.previewQueue,state.config,true);
    const int beforeLow=plays;
    state.arbiter.Push(state.config,{Double,1,now,now,70});Pump(state.arbiter,state.config,false);
    Check(plays==beforeLow && state.arbiter.queue.size()==1,"real queue cannot interrupt a higher-priority preview through its own stale active priority");
    state.config.rules[Shutdown].sound="voice.wav";state.config.suppressLower=false;
    state.arbiter.Push(state.config,{Shutdown,1,now,now,95});Pump(state.arbiter,state.config,false);
    Check(plays==beforeLow+1 && state.priorities.size()==1 && state.priorities.begin()->second==95,"higher-priority real event can replace preview and records actual voice priority");
    EvidenceReset();state.section=0;bool readablePreset=false;
    for(const auto&row:Rows())if(row.key=="preset")readablePreset=row.value=="Solo testing";
    Check(readablePreset,"preset row names the actual preset without a numeric legend");
    state.section=2;bool readablePolicy=false;
    for(const auto&row:Rows())if(row.key=="policy")readablePolicy=row.value=="Interrupt";
    Check(readablePolicy,"queue policy is readable in the settings row");
    state.folder=fs::temp_directory_path()/("vrv-announcer-mapping-"+std::to_string(_getpid()));fs::create_directories(state.folder);
    {std::ofstream file(state.folder/"mapping.txt");file<<"firstblood=user_first.wav\ndouble=user_double.wav\n";}
    {std::ofstream file(state.folder/"suggested-mapping.txt");file<<"firstblood=suggested_first.wav\ndouble=suggested_double.wav\ntriple=suggested_triple.wav\n";}
    state.config=Config();state.config.rules[FirstBlood].sound="existing_choice.wav";FillEmpty(&DefaultMapping);
    Check(state.config.rules[FirstBlood].sound=="existing_choice.wav","fill-empty action never overwrites an existing selected voice");
    Check(state.config.rules[Double].sound=="user_double.wav" && state.config.rules[Triple].sound=="suggested_triple.wav","user mapping takes precedence while suggestions fill remaining empty events");
    fs::remove(state.folder/"mapping.txt");fs::remove(state.folder/"suggested-mapping.txt");fs::remove(state.folder);
    EvidenceReset();state.config=Config();state.config.enabled=state.config.humanShips=true;
    units[2].human=true;units[2].person=false;units[2].craft=true;units[2].team=2;PlayerAdded(456,2);ObjectAdded(2);now+=10;ObserveKill(2,1,false);
    Check(traced.accepted && traced.multi==1,"ship mode credits confirmed human vehicle destruction");
    units[2].person=true;ObjectAdded(2);ObserveKill(2,1,false);
    Check(traced.reason==std::string("pilot excluded in ship mode"),"ship mode excludes the ejected pilot from counters");
    state.voices={{"a.wav",11025,"A"},{"b.wav",22050,"B"},{"c.wav",44100,"C"}};
    state.pools.groups["2_doublekill"]={"missing.wav","a.wav","b.wav","b.wav","c.wav"};
    state.config.rules[Double].sound="@2_doublekill";state.config.repeatGap=state.config.gap=0;state.config.rules[Double].cooldown=0;
    std::string previous;std::set<std::string> selected;
    for(int n=0;n<20;++n){EvidenceReset();state.arbiter.Push(state.config,{Double,1,now,now,70});Pump(state.arbiter,state.config,false);Check(playedName!=previous,"folder playback avoids immediate repeat when alternatives exist");previous=playedName;selected.insert(playedName);}
    Check(selected.size()>=2 && !selected.count("missing.wav"),"random folder uses multiple admitted voices and skips unavailable entries");
    state.config.enabled=true;state.config.rules[Win].sound="a.wav";state.config.rules[Lose].sound="b.wav";EvidenceReset();
    ObserveResult(true);const int resultPlays=plays;ObserveResult(false);
    Check(playedName=="a.wav" && plays==resultPlays,"confirmed match result is played once without contradictory loss");
    EvidenceReset();state.config=Config();state.config.enabled=true;state.config.gap=0;state.config.maxWait=0.1;
    state.voices={{"first.wav",22050,"First"},{"double.wav",22050,"Double"},{"triple.wav",22050,"Triple"},{"spree.wav",22050,"Spree"}};
    state.config.rules[FirstBlood].sound="first.wav";state.config.rules[Double].sound="double.wav";state.config.rules[Triple].sound="triple.wav";state.config.rules[Combo3].sound="spree.wav";
    now=100;Enqueue(state.arbiter,state.config,{FirstBlood,1,now,now,40});Enqueue(state.arbiter,state.config,{Combo3,1,now,now,99});Enqueue(state.arbiter,state.config,{Double,1,now,now,70});Enqueue(state.arbiter,state.config,{Triple,1,now,now,74});
    const char*spoken[]={"first.wav","double.wav","triple.wav","spree.wav"};
    for(int n=0;n<4;++n){Stop();now=110+n*4;Pump(state.arbiter,state.config,false);Check(playedName==spoken[n],"production dispatcher retains all tiers, waits out old expiry and speaks spree last");}
    EvidenceReset();state.config.policy=Drop;state.config.gap=2;now=200;
    Enqueue(state.arbiter,state.config,{FirstBlood,1,now,now,40});Pump(state.arbiter,state.config,false);
    now=201;Enqueue(state.arbiter,state.config,{Double,1,now,now,70});Pump(state.arbiter,state.config,false);
    Check(state.arbiter.queue.size()==1 && state.arbiter.queue.front().event==Double,"production shared-gap Drop cannot erase a waiting Double");
    EvidenceReset();state.config=Preset(1);state.config.enabled=true;state.config.targets[hitmarker::kPILOT]=false;
    units[4].human=units[4].person=false;units[4].building=true;units[4].craft=false;units[4].weapon="tower_gun";weaponCategories["tower_gun"]="GUN";
    ObjectAdded(4);ObserveKill(4,1,false);Check(traced.accepted,"production armed tower admitted under combat-only filter");
    weaponCategories["tower_gun"]="PACK";ObjectAdded(4);ObserveKill(4,1,false);Check(!traced.accepted&&traced.reason==std::string("target"),"repair/utility weapon does not make a combat target");
    weaponCategories["tower_gun"]="SHIE";Check(!ArmedTarget(4),"shield device is not an offensive weapon");
    state.config.enabled=false;static Kill observed;static int published=0;
    combat::Hooks().kill=[](const Kill&k,int,int){observed=k;++published;};
    units[4].human=true;units[4].building=false;units[4].craft=true;units[4].person=false;units[4].team=2;
    ObjectAdded(4);ObserveKill(4,1,false);Check(published==1&&!observed.humanDeath,"shared hull-loss contract publishes while announcer disabled");
    units[4].person=true;ObjectAdded(4);ObserveKill(4,1,false);Check(published==2&&observed.humanDeath,"shared true pilot death independent of announcer ship policy");combat::Hooks()=combat::Observers();
    state.config=Preset(1);state.config.enabled=true;state.config.volume=17;state.config.gap=13;state.section=2;
    ResetDefaults(false);Check(state.config.gap==2&&state.config.volume==17&&state.config.enabled,"page reset restores timing and keeps other pages");
    state.section=3;state.event=Double;state.config.rules[Double].threshold=99;state.config.rules[Double].sound="user_voice.wav";state.config.rules[Double].volume=25;
    state.config.rules[Triple].threshold=77;ResetDefaults(false);
    Check(state.config.rules[Double].threshold==2&&state.config.rules[Double].sound=="user_voice.wav"&&state.config.rules[Double].volume==25&&state.config.rules[Triple].threshold==77,"Events page resets selected event without overwriting sound choices or other events");
    ResetDefaults(true);Config savedBack;Check(!state.config.enabled&&state.config.volume==70&&Load(savedSettings,savedBack)&&!savedBack.enabled,"global reset restores and persists safe OFF defaults");
    const auto resetPanel=Panel();Check(resetPanel.find("Reset page to defaults")!=std::string::npos&&resetPanel.find("Reset all to defaults")!=std::string::npos,"reset buttons are permanent controls on every section");
    Click(60,385,820,420);Check(pressed==2,"page reset click reaches its visible control");Click(240,385,820,420);Check(pressed==3,"global reset click reaches its visible control");
    std::printf("PASS Announcer production host %d checks\n",checks);
}
