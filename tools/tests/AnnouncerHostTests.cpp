#include "Announcer.h"
#include "HostPolicy.h"
#include "GamePrefs.h"
#include "IFaceText.h"
#include "SettingsLayoutChecks.h"
#include "PocketService.h"
#include "ScrapRestore.h"
#include "Untouchable.h"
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
enum ObjectInfoType {Get_GOClass,Get_CFG,Get_Weapon0ODF=10};
struct Unit {bool human=false,person=false,building=false,craft=true;int team=2;const char*cls="CLASS_WINGMAN";const char*weapon="";long health=100;const char*odf="";};
Unit units[16];int world=0;double now=0;int checks=0;Decision traced;int stops=0;
int nativeOwners[16]={};int GetOwner(int h){return h>0&&h<16?nativeOwners[h]:0;}
int GetCurWorld(){return world;}double GetTime(){return now;}int GetTeamNum(int h){return units[h].team;}
long GetCurHealth(int h){return units[h].health;}int whoShot=0;int GetWhoShotMe(int){return whoShot;}
bool IsPlayer(int h){return units[h].human;}bool IsPerson(int h){return units[h].person;}
bool IsBuilding(int h){return units[h].building;}bool IsCraftButNotPerson(int h){return units[h].craft&&!units[h].person;}
int GetLocalPlayerTeamNumber(){return 1;}int GetPlayerHandle(int team){return team==1?1:0;}
unsigned long GetLocalPlayerDPID(){return 123;}
Relation GetTeamRelationship(int a,int b){return units[a].team==units[b].team?TEAMRELATIONSHIP_SAMETEAM:TEAMRELATIONSHIP_ENEMYTEAM;}
bool GetObjInfo(int h,int type,char *out){const char*value=type==Get_GOClass?units[h].cls:type==Get_CFG?units[h].odf:type==Get_Weapon0ODF?units[h].weapon:"";strcpy_s(out,64,value);return value[0]!=0;}
std::map<std::string,std::string> weaponCategories;
bool GetODFStringInherited(const char*odf,const char*,const char*,char*out,size_t size,const char*){const auto value=weaponCategories[odf];strcpy_s(out,size,value.c_str());return !value.empty();}
struct Player {unsigned long id=0;uint64_t epoch=0;};
struct State {
    Config config;Tracker tracker,preview;ShipRoster roster;Arbiter arbiter,previewQueue;std::map<int,uint64_t> life;
    std::map<int,Actor> sourceCredits;std::map<int,combat::SourceKind> pendingSources;std::set<int> reported;
    double lastTime=-1,lastVoice=-1e9;
    uint64_t sequence=0,playerEpoch=0;Player players[16];bool started=true,resultAnnounced=false,made=true;
    int section=0,event=0,row=0,traceBudget=200,synthetic=0;std::vector<Voice> voices;vrv::audio::Pools pools;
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
void PublishUnreported(int);void ObserveKill(int,int,bool);
int writes=0;bool Write(const fs::path&,const std::string&){++writes;return true;}
void Scan(){}
#include "announcer_host_impl.inc"
// The controls of one editor row: - and +, then the six big steps.
std::vector<std::string> RowControls(int i){std::vector<std::string> out={"VrvAnnouncer.Minus"+std::to_string(i),"VrvAnnouncer.Plus"+std::to_string(i)};
    for(int k=0;k<gameprefs::kEDITOR_STEPS;++k)out.push_back("VrvAnnouncer.Step"+std::to_string(gameprefs::EditorStepCode(i,k)));return out;}
void Check(bool v,const char*why){++checks;if(!v){std::fprintf(stderr,"FAIL host %s\n",why);std::exit(1);}}
template<class Fn>void FillEmpty(Fn fill){if constexpr(std::is_invocable_v<Fn,bool>)fill(true);else fill();}
int main(){
    units[1].human=true;units[1].team=1;
    state.config=Preset(1);state.config.enabled=true;
    ObserveKill(2,1,false);Check(state.tracker.actors.size()==1 && state.tracker.actors.begin()->second.spree==1,"actual AI death reaches solo counter");
    ObserveKill(2,1,false);Check(traced.reason==std::string("duplicate"),"production callback dedup");
    ObjectAdded(2);ObserveKill(2,1,false);Check(traced.spree==2,"new handle lifetime receives independent credit");
    world=1;ObjectAdded(3);ObserveKill(3,1,false);Check(state.life.count(3)==0,"prediction world does no cosmetic work");world=0;
    state.config=Preset(0);state.config.enabled=true;EvidenceReset();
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
    CheckSettingsLayout(panel,gameprefs::EditorStepButtons(kPANEL_ROWS,7),Check);
    for(const char *text:{"\"-100\"","\"-50\"","\"-10\"","\"-5\"","\"+5\"","\"+10\"","\"+50\"","\"+100\""}){size_t n=0;for(auto at=panel.find(std::string("Text(")+text);at!=std::string::npos;at=panel.find(std::string("Text(")+text,at+1))++n;
        Check(n==kPANEL_ROWS,"every Announcer row has the -100 -50 -10 -5 +5 +10 +50 +100 buttons");}
    for(int section=0;section<7;++section){state.section=section;const auto rows=Rows();Check(!rows.empty()&&rows.size()<=kPANEL_ROWS,"every section fits actual visible rows");
        for(int i=0;i<kPANEL_ROWS;++i)for(const auto &control:RowControls(i))activeControls.insert(control);
        for(size_t row=0;row<rows.size();++row){const auto before=Save(state.config);const int voicesBefore=plays;pressed=0;
            Click(40,30+static_cast<int>(row)*18,820,420);
            Check(state.row==static_cast<int>(row)&&pressed==0,"clicking a label selects help without invoking its action");
            Check(!uiStrings["vrv.ann.help0"].empty()&&!uiStrings["vrv.ann.defaults"].empty(),"every available Announcer row has semantic help and reset scope");
            Check(Save(state.config)==before&&plays==voicesBefore,"reading help neither changes settings nor plays a voice");}
        for(int i=0;i<kPANEL_ROWS;++i){const auto controls=RowControls(i);
            for(size_t b=0;b<controls.size();++b)
                Check((activeControls.count(controls[b])!=0)==(i<(int)rows.size() && (b<2 || NumberRow(rows[i].key,rows[i].high))),"empty rows have no visible edit buttons; only number rows show the big steps");}}
    // The Targets section has every switch, including the Extractor.
    state.section=1;Check(Rows().size()==14,"six target switches, seven source switches and armed-combat option are visible");
    for(int row=0;row<kPANEL_ROWS;++row){const int y=30+row*18;Click(gameprefs::kEDITOR_MINUS+13,y,820,420);Check(pressed==100+row*2,"mouse minus coordinates match real control");
        Click(gameprefs::kEDITOR_PLUS+13,y,820,420);Check(pressed==101+row*2,"mouse plus coordinates match real control");
        for(int k=0;k<gameprefs::kEDITOR_STEPS;++k){Click(gameprefs::EditorStepX(k)+13,y,820,420);int r=-1,d=0;
            Check(pressed==gameprefs::EditorStepCode(row,k)&&gameprefs::EditorStep(pressed,kPANEL_ROWS,r,d)&&r==row&&d==gameprefs::kEDITOR_STEP[k],"each big step button reaches its row and amount");}}
    // T-649: Events page: a group, an event of it, then the event's numbers.
    // T-670: the owner's row. It starts at 5 minutes and goes past the old maximum of 120.
    {state.config=Config();state.section=3;state.event=Combo10;state.row=0;auto rows=Rows();int gapRow=-1;
     for(int i=0;i<(int)rows.size();++i)if(rows[i].key=="r.cooldown")gapRow=i;
     Check(gapRow>=0&&rows[gapRow].label=="Minimum repeat gap sec"&&std::stod(rows[gapRow].value)==300,"the Combo 10+ repeat gap row shows 300 by default");
     Action(gapRow,1,50);Check(state.config.rules[Combo10].cooldown==350,"the row steps up past 300");
     Action(gapRow,1,1000);Check(state.config.rules[Combo10].cooldown==600,"and stops at 10 minutes");
     Action(gapRow,-1,-1000);Check(state.config.rules[Combo10].cooldown==30,"and down at 30 s");
     state.config.rules[Combo10].cooldown=120;state.event=Double;rows=Rows();
     for(int i=0;i<(int)rows.size();++i)if(rows[i].key=="r.cooldown")gapRow=i;
     Check(rows[gapRow].label=="Cooldown seconds"&&rows[gapRow].low==0&&rows[gapRow].high==600,"another event's cooldown row: 0 to 10 minutes");}
    {state.config=Preset(0);state.section=3;state.event=FirstBlood;state.row=0;auto rows=Rows();
     Check(rows.size()>=3&&rows[0].key=="group"&&rows[1].key=="event"&&rows[0].value==std::string(GroupNames[Special]),"Events page starts with the event group, then its event");
     Action(0,-1);Check(state.event==Combo3,"the group picker moves to the first spree tier");
     Action(0,-1);Check(state.event==Double,"then to the multi-kill's Double Kill");
     Action(1,-1);Check(state.event==Ultra,"the event picker wraps inside its group");
     Action(0,1);Action(1,-1);Check(state.event==Combo10,"the top spree tier is one step back from the first");
     rows=Rows();int threshold=-1,enabled=-1;for(int i=0;i<(int)rows.size();++i){if(rows[i].key=="r.threshold")threshold=i;if(rows[i].key=="r.enabled")enabled=i;}
     Check(threshold>0&&rows[threshold].label=="Kills without dying"&&rows[threshold].value=="90","the spree tier row says what it counts: 90 kills");
     Action(threshold,-1,-50);Check(state.config.rules[Combo10].threshold==40,"-50 takes fifty kills off");
     Action(threshold,1,100);Check(state.config.rules[Combo10].threshold==140,"+100 adds a hundred kills (T-609)");
     Action(threshold,-1,-100);Check(state.config.rules[Combo10].threshold==40,"-100 takes a hundred kills off");
     Action(threshold,1);Check(state.config.rules[Combo10].threshold==41,"the plain + is one kill");Action(threshold,-1);
     {const auto buttons=gameprefs::EditorStepButtons(kPANEL_ROWS,7);int right=0;for(const auto&b:buttons)if(b.y<hudtune::kSLOT_Y)right=std::max(right,b.x+b.w);Check(right==hudtune::kPANEL_W,"the row's buttons end at the panel's edge");
      for(size_t i=0;i<buttons.size();++i)for(size_t j=i+1;j<buttons.size();++j)if(buttons[i].y==buttons[j].y)Check(buttons[i].x+buttons[i].w<=buttons[j].x||buttons[j].x+buttons[j].w<=buttons[i].x,"no two buttons of a row overlap");}
     Action(threshold,1,10);Action(threshold,1,5);Check(state.config.rules[Combo10].threshold==55,"+10 and +5 add their amounts");
     Action(threshold,1);Check(state.config.rules[Combo10].threshold==56,"the plain + still adds the row's own step");
     for(int n=0;n<3;++n)Action(threshold,-1,-50);Check(state.config.rules[Combo10].threshold==1,"big steps stop at the lower limit");
     for(int n=0;n<30;++n)Action(threshold,1,50);Check(state.config.rules[Combo10].threshold==1000,"and at the upper limit");
     Action(enabled,1,50);Check(state.config.rules[Combo10].enabled,"a big step does nothing to an On/Off row");
     Check(Rows()[enabled].value=="On","Event enabled reads On, not 1");Action(enabled,1);Check(!state.config.rules[Combo10].enabled&&Rows()[enabled].value=="Off","Event enabled switches Off");
     Action(enabled,-1);Check(state.config.rules[Combo10].enabled,"and back On either way, as a switch");
     Action(1,1,50);Check(state.event==Combo10,"nor to the event picker");
     Refresh();for(int i=0;i<(int)rows.size();++i){const bool number=rows[i].key=="r.threshold"||rows[i].key=="r.priority"||rows[i].key=="r.delay"||rows[i].key=="r.cooldown";
         Check(activeControls.count(RowControls(i)[2])==(number?1u:0u),"the Events page shows big steps on threshold, priority, delay and cooldown only");}
     state.event=Double;rows=Rows();for(const auto &row:rows)if(row.key=="r.threshold")Check(row.label=="Kills inside the multi window"&&row.value=="2","a multi-kill row counts quick kills");
     state.event=Shutdown;rows=Rows();for(const auto &row:rows)if(row.key=="r.threshold")Check(row.value=="10","Shutdown ends a 10-kill spree");
     state.section=2;rows=Rows();for(int i=0;i<(int)rows.size();++i)if(rows[i].key=="capacity"){Action(i,1,50);Check(state.config.capacity==32,"a Timing number takes big steps too");}}
    for(int section=0;section<7;++section){Click(40+section*94,hudtune::kTAB_Y+5,820,420);Check(pressed==10+section,"section tab dispatch matches UI");}
    Click(770,hudtune::kCLOSE_Y+5,820,420);Check(pressed==1,"back button is reachable");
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
    state.config=Preset(0);state.config.rules[FirstBlood].sound="existing_choice.wav";FillEmpty(&DefaultMapping);
    Check(state.config.rules[FirstBlood].sound=="existing_choice.wav","fill-empty action never overwrites an existing selected voice");
    Check(state.config.rules[Double].sound=="user_double.wav" && state.config.rules[Triple].sound=="suggested_triple.wav","user mapping takes precedence while suggestions fill remaining empty events");
    fs::remove(state.folder/"mapping.txt");fs::remove(state.folder/"suggested-mapping.txt");fs::remove(state.folder);
    EvidenceReset();state.config=Preset(0);state.config.enabled=state.config.humanShips=true;
    units[2].human=true;units[2].person=false;units[2].craft=true;units[2].team=2;PlayerAdded(456,2);ObjectAdded(2);now+=10;ObserveKill(2,1,false);
    Check(traced.accepted && traced.multi==1,"ship mode credits confirmed human vehicle destruction");
    units[2].person=true;ObjectAdded(2);ObserveKill(2,1,false);
    Check(traced.reason==std::string("pilot excluded in ship mode"),"ship mode excludes the ejected pilot from counters");
    // T-644: the real death callback reports a dying hull with craft 0.
    units[2].person=false;units[2].craft=false;ObjectAdded(2);now+=1;ObserveKill(2,1,false);
    Check(traced.accepted && traced.multi==2,"ship mode counts a human hull the engine no longer reports as a craft at its death");
    units[2].building=true;ObjectAdded(2);now+=1;ObserveKill(2,1,false);
    Check(!traced.accepted && traced.reason==std::string("pilot excluded in ship mode"),"a human-owned building is not a hull");
    units[2].building=false;units[2].craft=true;
    state.voices={{"a.wav",11025,"A"},{"b.wav",22050,"B"},{"c.wav",44100,"C"}};
    state.pools.groups["2_doublekill"]={"missing.wav","a.wav","b.wav","b.wav","c.wav"};
    state.config.rules[Double].sound="@2_doublekill";state.config.repeatGap=state.config.gap=0;state.config.rules[Double].cooldown=0;
    std::string previous;std::set<std::string> selected;
    for(int n=0;n<20;++n){EvidenceReset();state.arbiter.Push(state.config,{Double,1,now,now,70});Pump(state.arbiter,state.config,false);Check(playedName!=previous,"folder playback avoids immediate repeat when alternatives exist");previous=playedName;selected.insert(playedName);}
    Check(selected.size()>=2 && !selected.count("missing.wav"),"random folder uses multiple admitted voices and skips unavailable entries");
    state.config.enabled=true;state.config.rules[Win].sound="a.wav";state.config.rules[Lose].sound="b.wav";EvidenceReset();
    ObserveResult(true);const int resultPlays=plays;ObserveResult(false);
    Check(playedName=="a.wav" && plays==resultPlays,"confirmed match result is played once without contradictory loss");
    EvidenceReset();state.config=Preset(0);state.config.enabled=true;state.config.gap=0;state.config.maxWait=0.1;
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
    units[4].person=true;ObjectAdded(4);ObserveKill(4,1,false);Check(published==2&&observed.humanDeath,"shared true pilot death independent of announcer ship policy");
    units[1].human=true;units[1].person=false;units[1].craft=true;units[1].team=1;ObjectAdded(1);
    const auto bailLife=Lifetime(1);const auto actorsBeforeBail=state.tracker.actors.size();
    ObserveBail(1);Check(published==3&&observed.bailed&&observed.confirmed&&observed.suicide&&!observed.humanDeath&&
        observed.lifetime==bailLife&&observed.killer.id==observed.victim.id&&observed.victim.local,
        "native bailout uses the real participant/lifetime while Announcer is off, without inventing pilot death");
    Check(state.tracker.actors.size()==actorsBeforeBail,"bailout cannot advance announcer kill counters");
    ObserveBail(1);Check(published==4&&observed.lifetime==bailLife,"repeated bailout callbacks keep one queue-dedup lifetime");
    world=1;ObserveBail(1);world=0;Check(published==4,"prediction replay cannot publish a bailout");
    units[1].person=true;ObserveBail(1);units[1].person=false;Check(published==4,"pilot suicide waits for a real death rather than claiming a successful bailout");
    units[1].human=false;ObserveBail(1);units[1].human=true;Check(published==4,"AI craft cannot publish human bailout");
    combat::Hooks()=combat::Observers();ObserveBail(1);Check(published==4,"disabled feed receives no bailout events");
    state.config=Preset(1);state.config.enabled=true;state.config.volume=17;state.config.gap=13;state.section=2;
    ResetDefaults(false);Check(state.config.gap==2&&state.config.volume==17&&state.config.enabled,"page reset restores timing and keeps other pages");
    state.section=3;state.event=Double;state.config.rules[Double].threshold=99;state.config.rules[Double].sound="user_voice.wav";state.config.rules[Double].volume=25;
    state.config.rules[Triple].threshold=77;ResetDefaults(false);
    Check(state.config.rules[Double].threshold==2&&state.config.rules[Double].sound=="user_voice.wav"&&state.config.rules[Double].volume==25&&state.config.rules[Triple].threshold==77,"Events page resets selected event without overwriting sound choices or other events");
    ResetDefaults(true);Config savedBack;Check(state.config.enabled&&state.config.volume==75&&state.config.rules[Combo10].cooldown==300&&Load(savedSettings,savedBack)&&savedBack.enabled,"global reset restores and persists the defaults, Master ON");
    const auto resetPanel=Panel();Check(resetPanel.find("Reset page to defaults")!=std::string::npos&&resetPanel.find("Reset all to defaults")!=std::string::npos,"reset buttons are permanent controls on every section");
    Click(60,hudtune::kSLOT_Y+5,820,420);Check(pressed==2,"page reset click reaches its visible control");Click(240,hudtune::kSLOT_Y+5,820,420);Check(pressed==3,"global reset click reaches its visible control");
    EvidenceReset();state.config=Preset(1);state.config.enabled=true;now=300;
    units[2]=Unit();units[2].team=2;units[1].human=true;units[1].team=1;
    const auto ownerIdentity=Participant(1).id;
    const char*methods[]={"CLASS_MINE_PROXIMITY","CLASS_BOMBER","CLASS_TURRET"};
    for(int i=0;i<3;++i){const int h=5+i;units[h]=Unit();units[h].team=1;units[h].cls=methods[i];nativeOwners[h]=i==0?1:0;
        ObjectAdded(h);ObjectAdded(2);now+=.5;ObserveKill(2,h,false);
        Check(traced.accepted&&traced.spree==i+1&&state.tracker.actors[ownerIdentity].spree==i+1,"native mine, bomber and tower callbacks advance one human owner's shared series");
        Check(!state.tracker.actors.count(Participant(h).id),"indirect source does not accumulate a second independent positive series");}
    ObjectAdded(2);ObserveKill(2,7,false);const int sharedSpree=traced.spree;
    ObserveKill(2,7,false);Check(!traced.accepted&&state.tracker.actors[ownerIdentity].spree==sharedSpree,"duplicate tower death cannot advance the common series twice");
    units[8]=Unit();units[8].team=1;units[8].cls="CLASS_MINE_TRIP";nativeOwners[8]=0;ObjectAdded(8);
    nativeOwners[8]=1;RefreshCredits();units[1].human=false;
    ObjectAdded(2);ObserveKill(2,8,false);Check(traced.accepted&&state.tracker.actors[ownerIdentity].spree==sharedSpree+1,"mine retains its observed human owner after that owner leaves the launching craft");units[1].human=true;
    ObjectRemoved(8);nativeOwners[8]=0;ObjectAdded(8);ObjectAdded(2);ObserveKill(2,8,false);
    Check(!traced.accepted&&state.sourceCredits.count(8)==0,"reused ownerless mine handle cannot inherit a previous owner's series");
    units[9]=Unit();units[9].team=1;units[9].cls="CLASS_MINE_WEAPON";nativeOwners[9]=10;units[10].team=1;nativeOwners[10]=9;
    ObjectAdded(9);ObjectAdded(2);ObserveKill(2,9,false);Check(!traced.accepted,"cyclic native mine ownership never becomes team-based player credit");
    units[11]=Unit();units[11].team=1;ObjectAdded(11);ObjectAdded(2);ObserveKill(2,11,false);
    Check(!traced.accepted,"ordinary same-team AI is not promoted by special-source counting");
    units[12]=Unit();units[12].team=2;units[12].cls="CLASS_TURRET";ObjectAdded(12);ObjectAdded(2);ObserveKill(2,12,false);
    Check(!traced.accepted,"enemy tower cannot receive the local human's credit");
    ObjectAdded(1);ObserveKill(1,5,false);Check(!traced.accepted,"own mine killing its owner is not a positive kill");
    state.config.indirect=false;ObjectAdded(2);ObserveKill(2,7,false);Check(!traced.accepted,"owner-series option Off restores source filtering");
    state.config.indirect=true;state.config.enabled=false;combat::Hooks().kill=[](const Kill&k,int,int){observed=k;++published;};
    ObjectAdded(2);ObserveKill(2,7,false);Check(observed.credit.id==ownerIdentity&&observed.killer.id!=ownerIdentity&&observed.method==combat::TowerSource,"shared feed receives owner credit and original tower identity even while announcer is Off");combat::Hooks()=combat::Observers();
    // T-647: a death no callback told of reaches the feed as the object goes, once, with who shot it.
    {   combat::Hooks().kill=[](const Kill&k,int,int){observed=k;++published;};const auto counted=state.tracker.actors;Unit building;building.building=true;building.craft=false;building.cls="CLASS_PLANT";building.health=0;units[11]=building;whoShot=1;
        ObjectAdded(11);int before=published;ObjectRemoved(11);
        Check(published==before+1,"a building gone with no health and no callback is told");Check(observed.target==vrv::hitmarker::kBUILDING,"as a building");Check(observed.victim.id!=0,"with its identity");Check(observed.killer.id!=0,"and who shot it");
        Check(state.tracker.actors.size()==counted.size(),"the master off counts nothing");
        ObjectAdded(11);ObserveKill(11,1,false);before=published;ObjectRemoved(11);Check(published==before,"a death a callback told of is not told twice");
        ObjectAdded(11);before=published;ObjectRemoved(11);Check(published==before+1,"the next object on that handle starts afresh");
        units[11].health=100;ObjectAdded(11);before=published;ObjectRemoved(11);Check(published==before,"an object removed alive is no death");
        units[11]=Unit{};units[11].health=0;units[11].craft=false;units[11].cls="CLASS_SIGN";ObjectAdded(11);before=published;ObjectRemoved(11);Check(published==before,"nor is what is neither craft nor building");
        units[11]=Unit{};units[11].health=0;units[11].building=true;units[11].craft=false;units[11].cls="CLASS_SCRAP";ObjectAdded(11);before=published;ObjectRemoved(11);Check(published==before,"nor is scrap, whatever its flags say");
        units[11]=Unit{};units[11].health=0;units[11].odf="vrv_wreck_ivtank";ObjectAdded(11);before=published;ObjectRemoved(11);Check(published==before,"nor one of VRV's wrecks");
        units[11]=Unit{};units[11].health=0;units[11].person=true;units[11].cls="CLASS_PERSON";ObjectAdded(11);before=published;ObjectRemoved(11);Check(published==before,"a pilot's callbacks are reliable");
        whoShot=0;units[11]=building;ObjectAdded(11);combat::NoteHit(1,11,5.f,GetTime());before=published;ObjectRemoved(11);Check(published==before+1&&observed.killer.id!=0,"a blast leaves no shooter: the record of the hits names one");
        // T-612: a death callback names no killer once the killer is gone from the world.
        units[11]=Unit{};
        ObjectAdded(11);combat::NoteHit(1,11,5.f,GetTime());ObserveKill(11,0,false);Check(observed.killer.id!=0&&observed.killer.human,"no killer named: who last hit it is the killer");
        ObjectAdded(11);combat::NoteHit(1,11,5.f,GetTime()-3);ObserveKill(11,0,false);Check(observed.killer.id==0,"but not a hit older than two seconds");
        ObjectAdded(11);combat::NoteHit(1,11,5.f,GetTime());combat::NoteHit(0,11,5.f,GetTime());ObserveKill(11,0,false);Check(observed.killer.id==0,"nor one before map damage: the Environment killed it");
        ObjectAdded(11);combat::NoteHit(1,11,5.f,GetTime());combat::NoteHit(1,11,-5.f,GetTime());ObserveKill(11,0,false);Check(observed.killer.id==0,"nor one before healing");
        ObjectAdded(11);combat::NoteHit(1,11,5.f,GetTime());combat::NoteHit(1,11,0.f,GetTime());ObserveKill(11,0,false);Check(observed.killer.id!=0,"a zero-damage effect leaves the hit as it was");
        ObjectAdded(11);combat::NoteHit(7,11,5.f,GetTime());ObserveKill(11,1,false);Check(observed.killer.human,"a killer the engine does name wins");
        ObjectAdded(11);combat::NoteHit(1,11,5.f,GetTime());ObjectRemoved(11);ObjectAdded(11);ObserveKill(11,0,false);Check(observed.killer.id==0,"the next object on that handle has no hits");
        units[11]=Unit{};
        // T-610: with AI sources on, a bomber's or a mortar's kill counts, however the game told of it.
        {   const Config off=state.config;state.config=Preset(2);state.config.enabled=true;state.config.trace=false;state.config.targets[hitmarker::kBUILDING]=true;
            Unit dead=building;dead.building=false;dead.health=0;dead.team=6;units[11]=dead;units[7].team=2;
            const auto spree=[&]{const auto id=combat::WithCredit(observed,true).killer.id;for(const auto&a:state.tracker.actors)if(a.first==id)return a.second.spree;return 0;};
            whoShot=7;ObjectAdded(11);ObserveKill(11,7,false);Check(observed.target==hitmarker::kBUILDING,"a dead building is a building by its class");const int told=spree();Check(told>0,"and counts for the AI source, with Building targets on");
            ObjectAdded(11);before=published;ObjectRemoved(11);Check(published==before+1&&spree()==told+1,"so does a building gone with no callback");
            ObjectAdded(11);ObserveKill(11,7,false);const int once=spree();ObjectRemoved(11);Check(spree()==once,"counted once however it was told");
            state.config.targets[hitmarker::kBUILDING]=false;ObjectAdded(11);before=published;ObjectRemoved(11);Check(spree()==once&&published==before+1,"Building targets off: the feed has it, the counters do not");
            units[11]=Unit{};units[11].team=6;units[11].health=0;units[11].craft=false;units[11].cls="CLASS_SCAVENGER";state.config.targets[hitmarker::kSERVICE]=true;ObjectAdded(11);ObserveKill(11,7,false);Check(observed.target==hitmarker::kSERVICE&&spree()==once+1,"a dead service craft counts under Service targets");
            state.config=off;whoShot=0;}
        units[11]=Unit{};combat::Hooks()=combat::Observers();}
    EvidenceReset();Check(state.sourceCredits.empty()&&state.pendingSources.empty(),"reset/load boundary clears native ownership witnesses");
    state.config=Preset(1);state.config.enabled=true;state.config.targets[hitmarker::kSERVICE]=true;now=400;
    units[2]=Unit();units[2].team=2;units[2].weapon="repair";weaponCategories["repair"]="PACK";
    int medicKills=0;
    for(const char*kind:{"CLASS_SERVICE","CLASS_SERVICEH"}){units[2].cls=kind;ObjectAdded(2);now+=.2;ObserveKill(2,1,false);
        Check(traced.accepted&&traced.spree==++medicKills,"enemy healing medic counts through the actual native kill adapter with Service targets enabled");}
    state.config.targets[hitmarker::kSERVICE]=false;ObjectAdded(2);ObserveKill(2,1,false);
    Check(!traced.accepted&&state.status=="Ignored target: Service targets are Off.","service filter gives the medic-specific reason rather than an armed-target guess");
    state.config.targets[hitmarker::kSERVICE]=true;state.config.aiTargets=false;ObjectAdded(2);ObserveKill(2,1,false);
    Check(!traced.accepted&&state.status=="Ignored target: AI / unit targets are Off.","master AI target filter explains why enabled Service alone cannot count a medic");
    state.config=Preset(0);state.section=1;Refresh();
    Check(uiStrings["vrv.ann.detail"].find("Master: OFF (General)")!=std::string::npos&&uiStrings["vrv.ann.detail"].find("AI targets: OFF")!=std::string::npos,"Targets page exposes the disabled master and AI gate alongside individual class switches");
    EvidenceReset();state.config=Preset(1);state.config.enabled=true;state.config.humanShips=true;state.config.targets[hitmarker::kSERVICE]=true;now=500;
    state.voices={{"tk.wav",22050,"Team Kill"}};state.config.rules[Teamkill].enabled=true;state.config.rules[Teamkill].sound="tk.wav";
    for(int h=2;h<=9;++h){units[h]=Unit();units[h].team=2;units[h].cls=h%2?"CLASS_SERVICEH":"CLASS_SERVICE";units[h].weapon="repair";
        ObjectAdded(h);ObserveKill(h,1,false);Check(traced.accepted&&traced.multi==h-1&&traced.spree==h-1,"every enemy medic in one same-instant blast advances its own confirmed kill in the common combo");}
    const auto common=state.tracker.actors[Participant(1).id];Check(common.multi==8&&common.spree==8,"one Bomber-Mortar-sized casualty batch credits all eight healing vehicles");
    units[2].team=1;ObjectAdded(2);ObserveKill(2,1,false);
    Check(!traced.accepted&&state.tracker.generated.size()==1&&state.tracker.generated[0].event==Teamkill,"confirmed allied casualty emits enabled Team Kill without adding a positive combo kill");
    const int beforeTk=plays;playbackFails=false;state.config.gap=0;Pump(state.arbiter,state.config,false);
    Check(plays==beforeTk+1&&playedName=="tk.wav","actual Team Kill queue reaches the audio adapter with Master enabled");
    state.config.enabled=false;ObjectAdded(2);ObserveKill(2,1,false);
    Check(plays==beforeTk+1&&state.config.rules[Teamkill].enabled,"Event enabled alone cannot start a Team Kill voice while Master is Off");
    // SRC-567 through the production callback: the local pilot (handle 1)
    // dies to lava (no killer) or to a registered enemy human.
    EvidenceReset();state.config=Preset(0);state.config.enabled=true;state.config.gap=0;state.config.repeatGap=0;now=600;
    state.voices={{"humiliation.wav",22050,"LOSE/humiliation.wav"}};state.pools.groups.clear();
    state.folder=fs::temp_directory_path()/("vrv-announcer-humiliation-"+std::to_string(_getpid()));
    state.config.rules[Lose].sound="humiliation.wav";FillEmpty(&DefaultMapping);
    Check(state.config.rules[Humiliation].sound=="humiliation.wav","Humiliation defaults to the defeat (LOSE) voice");
    state.config.rules[Humiliation].sound="mine.wav";FillEmpty(&DefaultMapping);
    Check(state.config.rules[Humiliation].sound=="mine.wav","a chosen Humiliation voice is kept");state.config.rules[Humiliation].sound="humiliation.wav";
    // At the real death callback a dying hull is no longer a craft (T-641
    // in-game: CLASS_WINGMAN, craft 0, health -1234), whatever the ship policy.
    for(const bool ships:{false,true}){
        EvidenceReset();state.config.humanShips=ships;now+=20;
        units[1]=Unit();units[1].human=true;units[1].team=1;units[1].craft=false;
        ObjectAdded(1);ObserveKill(1,0,false);
        Check(state.arbiter.queue.size()==1&&state.arbiter.queue[0].event==Humiliation,"local craft lost to the environment queues Humiliation in either ship policy");
        units[1].person=true;ObjectAdded(1);now+=2;ObserveKill(1,0,false);
        Check(state.arbiter.queue.size()==1,"its ejected pilot dying in the same lava is the same incident");
        units[1].person=false;}
    int beforeHumiliation=plays;Pump(state.arbiter,state.config,false);
    Check(plays==beforeHumiliation+1&&playedName=="humiliation.wav","Humiliation plays the LOSE voice");
    EvidenceReset();state.config.humanShips=false;now+=20;units[1].person=false;ObjectAdded(1);ObserveKill(1,0,false);Pump(state.arbiter,state.config,false);
    const int stopsBeforePilot=stops;units[1].person=true;ObjectAdded(1);now+=2;ObserveKill(1,0,false);
    Check(stops==stopsBeforePilot && state.sounds.size()==1,"the pilot's death does not cut off the Humiliation already speaking for its burnt hull");
    EvidenceReset();state.config.humanShips=false;now+=20;units[1].person=true;ObjectAdded(1);ObserveKill(1,0,false);
    Check(state.arbiter.queue.size()==1&&state.arbiter.queue[0].event==Humiliation,"environmental pilot death on foot queues Humiliation");
    Stop();state.arbiter.queue.clear();units[2]=Unit();units[2].human=true;units[2].team=2;PlayerAdded(789,2);
    ObjectAdded(1);now+=10;ObserveKill(1,2,false);
    Check(state.arbiter.queue.size()==1&&state.arbiter.queue[0].event==Humiliation,"local pilot shot down by another player queues Humiliation");
    beforeHumiliation=plays;Pump(state.arbiter,state.config,false);Check(plays==beforeHumiliation+1,"PvP Humiliation reaches the audio adapter");
    Stop();units[3]=Unit();units[3].team=2;ObjectAdded(3);ObjectAdded(1);now+=5;ObserveKill(1,3,false);
    Check(state.arbiter.queue.empty(),"local pilot killed by an AI unit is not Humiliation");
    units[4]=Unit();units[4].human=true;units[4].team=1;ObjectAdded(1);now+=5;ObserveKill(1,4,false);
    Check(state.arbiter.queue.empty(),"same-team kill is not Humiliation");
    ObjectAdded(1);now+=5;ObserveKill(1,1,false);Check(state.arbiter.queue.empty(),"own-weapon death is not Humiliation");
    // T-1025: HostPolicy Announcer off suppresses announcer queuing while keeping shared Killfeed publication alive.
    {
        vrv::hostpolicy::Mask mask = vrv::hostpolicy::DefaultMask;
        vrv::hostpolicy::Set(mask, vrv::hostpolicy::Announcer, false);
        vrv::hostpolicy::SyncSession(true, vrv::hostpolicy::Encode(mask).c_str());
        state.config=Preset(1);state.config.enabled=true;EvidenceReset();
        units[2]=Unit();units[2].team=2;ObjectAdded(2);now+=1;
        ObserveKill(2,1,false);
        Check(state.tracker.actors.empty() && state.arbiter.queue.empty(),"HostPolicy Announcer off suppresses announcer counters in MPI");
        vrv::hostpolicy::ResetSession();
    }
    std::printf("PASS Announcer production host %d checks\n",checks);
}
