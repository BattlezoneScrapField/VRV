#include <ScriptUtils.h>
#include <Windows.h>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <set>
#include "AnnouncerHost.h"
#include "HostPolicy.h"
#include "HitmarkerHost.h"
#include "PocketService.h"
#include "ScrapRestore.h"
#include "Untouchable.h"
#include "GamePrefs.h"
#include "GamePrefsHost.h"
#include "IFaceText.h"
#include "MapUtils.h"
#include "ProfilePath.h"
#include "WorkshopBootstrap.h"
#include "VrvLog.h"

namespace vrv { namespace announcer {
namespace {
namespace fs=std::filesystem;
const char *const Window="|VrvAnnouncer",*const Press="vrv.ann.press";
using Voice=audio::Clip;
struct Player {unsigned long id=0;uint64_t epoch=0;};
struct State {
    Config config;Tracker tracker,preview;ShipRoster roster;Arbiter arbiter,previewQueue;
    std::map<int,uint64_t> life;uint64_t sequence=0;
    std::map<int,Actor> sourceCredits;std::map<int,combat::SourceKind> pendingSources;
    // The objects whose death the game has told of.
    std::set<int> reported;
    Player players[16];uint64_t playerEpoch=0;
    std::vector<Voice> voices;audio::Pools pools;
    std::vector<DLLAudioHandle> sounds;
    std::map<DLLAudioHandle,int> priorities;std::map<DLLAudioHandle,Event> playingEvents;
    bool resultAnnounced=false;
    bool started=false,made=false,open=false,keys[9]={};
    int section=0,event=0,row=0,traceBudget=200,synthetic=0;
    double lastTime=-1,lastVoice=-1e9;std::string status="Announcer OFF. Load a preset, then enable Master.";
    fs::path folder;
};
State &S(){static State s;return s;}
std::string Read(const fs::path &p){std::ifstream f(p,std::ios::binary);return f?std::string(std::istreambuf_iterator<char>(f),{}):std::string();}
bool Write(const fs::path &p,const std::string &text) {
    if(p.empty())return false;
    std::error_code ec;fs::create_directories(p.parent_path(),ec);if(ec)return false;
    const fs::path temp=p.wstring()+L".tmp";
    {std::ofstream out(temp,std::ios::binary|std::ios::trunc);out.write(text.data(),text.size());if(!out)return false;}
    return MoveFileExW(temp.c_str(),p.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0;
}
void Stop(){for(auto h:S().sounds)if(h)StopAudio(h);S().sounds.clear();S().priorities.clear();S().playingEvents.clear();}
void EvidenceReset(){Stop();S().tracker.Reset();S().roster=ShipRoster();S().arbiter.Reset();S().preview.Reset();S().previewQueue.Reset();S().sourceCredits.clear();S().pendingSources.clear();S().lastTime=-1;S().lastVoice=-1e9;S().resultAnnounced=false;}
void SaveNow(){if(!Write(S().folder/L"settings.txt",Save(S().config)))S().status="Could not save settings; current changes are temporary.";}
uint64_t Lifetime(int h) {
    if(!h)return 0;
    auto it=S().life.find(h);if(it!=S().life.end())return it->second;
    if(S().life.size()>=8192)return 0;
    return S().life[h]=++S().sequence;
}
Actor Participant(int h) {
    Actor a;if(!h)return a;
    a.team=GetTeamNum(h);if(a.team<1 || a.team>=16)return a;
    a.human=IsPlayer(h);const int local=GetLocalPlayerTeamNumber();
    a.local=a.human && h==GetPlayerHandle(local);
    const Handle me=GetPlayerHandle(local);
    const auto rel=me?GetTeamRelationship(me,h):TEAMRELATIONSHIP_INVALIDHANDLE;
    a.friendly=rel==TEAMRELATIONSHIP_SAMETEAM || rel==TEAMRELATIONSHIP_ALLIEDTEAM;
    if(a.human) {
        if(a.team<1 || a.team>=16)return a;
        const Player &p=S().players[a.team];
        // Remote late-join identity is unknown until a real AddPlayer callback.
        // Never promote a team-owned empty craft or an AI subordinate to a human.
        if(a.local)a.id=0xC000000000000000ULL | (static_cast<uint64_t>(GetLocalPlayerDPID())<<16) | 1;
        else if(p.epoch)a.id=0x8000000000000000ULL | p.epoch;
    } else {a.id=Lifetime(h);const Handle controller=GetPlayerHandle(a.team);a.owned=controller && IsPlayer(controller);}
    return a;
}
void RememberSource(int h){
    if(!h)return;char cls[64]={};GetObjInfo(h,Get_GOClass,cls);const auto kind=combat::SourceOf(cls);
    if(kind==combat::DirectSource)return;
    auto&cache=S();const auto old=cache.sourceCredits.find(h);
    if(old!=cache.sourceCredits.end()){
        const auto&a=old->second;
        const bool registered=a.local?a.team==GetLocalPlayerTeamNumber():a.team>0&&a.team<16&&cache.players[a.team].epoch&&a.id==(0x8000000000000000ULL|cache.players[a.team].epoch);
        if(a.team==GetTeamNum(h)&&registered)return;
        cache.sourceCredits.erase(old);
    }
    const int credit=combat::CreditHandle(h,kind,[](int obj){return GetOwner(obj);},[](int obj){return GetTeamNum(obj);},[](int t){return GetPlayerHandle(t);},[](int obj){return IsPlayer(obj)!=0;});
    const Actor actor=Participant(credit);
    if(actor.id&&cache.sourceCredits.size()<512){cache.sourceCredits[h]=actor;cache.pendingSources.erase(h);}
    else if(cache.pendingSources.size()<512)cache.pendingSources[h]=kind;
}
void RefreshCredits(){
    // AddObject may precede initialization of the object's native owner.
    // Retry only bounded pending special sources, never the whole world.
    std::vector<int> pending;for(const auto&p:S().pendingSources)pending.push_back(p.first);
    for(int h:pending)RememberSource(h);
}
// Cache admission: PCM16 mono only, bounded chunks and readable complete data.
bool Inspect(const fs::path &path,Voice &voice) {return audio::InspectPcm(path,voice);}
void Scan() {
    audio::Scan(S().folder,S().voices,S().pools);
    static std::wstring mountedAnnouncerDir;
    if(!S().voices.empty() && mountedAnnouncerDir != S().folder.wstring()) {
        if(ExecRuntimeCfg("ConfigureFileSystem(){ConfigureStream(\"base\"){AddDirRecurse(\"@mydocsdir\\Announcer\");}}"))
            mountedAnnouncerDir = S().folder.wstring();
    }
}
void DefaultMapping(bool onlyMissing=false) {
    for(const wchar_t*file:{fs::exists(S().folder/L"folder-mode-v1.txt")?L"folder-mapping.txt":L"mapping.txt",L"suggested-mapping.txt"}) {
        std::istringstream in(Read(S().folder/file));std::string line;
        while(std::getline(in,line)){if(!line.empty()&&line.back()=='\r')line.pop_back();const auto p=line.find('=');if(p==std::string::npos)continue;
            const int e=EventOf(line.substr(0,p));const auto name=line.substr(p+1);
            if(e>=0 && audio::SafeSelection(name) && (!onlyMissing || S().config.rules[e].sound.empty()))S().config.rules[e].sound=name;
        }
        onlyMissing=true; // The user's mapping always takes precedence over suggestions.
    }
    // Humiliation speaks the defeat voice (LOSE/humiliation.wav) unless chosen.
    if(S().config.rules[Humiliation].sound.empty())S().config.rules[Humiliation].sound=S().config.rules[Lose].sound;
}
void Trace(const Kill &k,const Decision &d) {
    if(!S().config.trace || S().traceBudget--<=0)return;
    VrvLog("Announcer decision: life=%llu at=%.3f actor=%llu victim=%llu humanDeath=%d target=%d %s multi=%d spree=%d queue=%u",
        k.lifetime,k.time,k.killer.id,k.victim.id,k.humanDeath,(int)k.target,d.reason,d.multi,d.spree,(unsigned)S().arbiter.queue.size());
}
const Voice *VoiceFor(const Rule&r,bool choose=false) {return S().pools.Find(r.sound,S().voices,choose);}
bool Presentable(const Config&c,Event event) {
    if(event<FirstBlood || event>=EventCount)return false;
    const auto&r=c.rules[event];
    if(!c.mute && c.volume>0 && r.volume>0)return VoiceFor(r)!=nullptr;
    return c.hud && !r.text.empty();
}
void Enqueue(Arbiter&queue,const Config&c,const Pending&p) {
    // Reject unavailable voices before coalescing: a missing Ultra clip
    // must not erase the playable Double/Triple already waiting.
    if(!Valid(p))return;
    if(!Presentable(c,p.event)) {
        if(c.hud && !c.rules[p.event].text.empty())AddToMessagesBox(c.rules[p.event].text.c_str());
        S().status=std::string(EventLabels[p.event])+": no playable voice; counters retained.";
        return;
    }
    queue.Push(c,p);
}
void Pump(Arbiter &queue,const Config &c,bool preview) {
    auto &sounds=S().sounds;
    if(sounds.size()>=8)return;
    const auto queued=queue.queue.size();
    queue.queue.erase(std::remove_if(queue.queue.begin(),queue.queue.end(),[&](const Pending&p){return !Valid(p) || !Presentable(c,p.event);}),queue.queue.end());
    if(queue.queue.size()!=queued)S().status="Skipped missing/invalid sound; other voices remain eligible.";
    if(GetTime()-S().lastVoice<c.gap){if(c.policy==Drop)queue.DropUnprotected(c);return;}
    Pending p;bool stop=false;
    const auto oldLast=queue.last;const double oldStart=queue.lastStart;const int oldPriority=queue.activePriority;const bool oldMilestone=queue.activeMilestone;
    queue.activePriority=-1;queue.activeMilestone=false;
    for(const auto&playing:S().playingEvents)if(KillMilestone(playing.second))queue.activeMilestone=true;
    for(const auto&playing:S().priorities)queue.activePriority=(std::max)(queue.activePriority,playing.second);
    if(!queue.Next(c,GetTime(),!sounds.empty(),p,stop))return;
    const Rule &r=c.rules[p.event];const Voice*found=VoiceFor(r,true);
    S().status=std::string(preview?"Preview ":"Event ")+EventLabels[p.event]+": "+(found?found->label:"text only");
    if(!c.mute && c.volume>0 && r.volume>0 && found) {
        if(stop)Stop();
        const DLLAudioHandle h=StartAudio2D2(found->name.c_str(),c.volume*r.volume/10000.f,0.f,static_cast<float>(found->rate),false,false,false,true);
        if(h){sounds.push_back(h);S().priorities[h]=p.priority;S().playingEvents[h]=p.event;S().lastVoice=GetTime();}
        else {
            // Scheduling metadata commits only when the SDK starts audio.
            // Failed output must not impose cooldowns on later valid events.
            queue.last=oldLast;queue.lastStart=oldStart;queue.activePriority=oldPriority;queue.activeMilestone=oldMilestone;
            S().status="Playback unavailable: "+found->name;
        }
    }
    if(c.hud && !r.text.empty())AddToMessagesBox((std::string(preview?"Preview: ":"")+r.text).c_str());
    if(c.trace && S().traceBudget-- >0)VrvLog("Announcer playback: %s priority=%d policy=%d queue=%u %s",Names[p.event],p.priority,c.policy,(unsigned)queue.queue.size(),S().status.c_str());
}
struct Row {std::string key,label,value;double low=0,high=1,step=1;};
// The selected row's explanation: a Field's help, or the action's own.
const char *HelpOf(const std::string &key) {
    for(const Field &f:Fields) if(key==f.key) return f.help;
    if(key=="preset") return "The template to load; Custom is what you saved with Save Custom preset.";
    if(key=="loadpreset") return "Apply the chosen template now. Master stays Off until you enable it.";
    if(key=="savecustom") return "Save the current values as your Custom preset.";
    if(key=="loadcustom") return "Load the saved Custom preset (Custom preset is the picker's last choice).";
    if(key=="defaults") return "Every value back to its default; Master Off.";
    if(key=="group") return "Multi-kill: 2-5 kills inside the multi window. Spree: 10 to 90+ kills without dying. Special: everything else.";
    if(key=="event") return "The event of the chosen group that the Events, Sounds and Testing pages edit.";
    if(key=="r.enabled") return "Whether this event may ever speak.";
    if(key=="r.threshold") return "Kills needed for this event: quick kills (multi-kill), kills without dying (spree), a pair or the team size for Last Alive.";
    if(key=="r.priority") return "Which voice wins when several compete; higher speaks first.";
    if(key=="r.delay") return "Seconds this event waits before it may speak.";
    if(key=="r.cooldown") return "Minimum seconds before this event speaks again.";
    if(key=="r.repeat") return "Speak again on every later tier above the threshold.";
    if(key=="r.volume") return "This event's loudness as a share of the master volume.";
    if(key=="sound") return "The clip this event plays: a local PCM WAV or a random folder of them.";
    if(key=="preview") return "Play this event's voice once, without touching the real counters.";
    if(key=="scan") return "Rebuild the list of usable local WAV files (Announcer folder).";
    if(key=="fillmapping") return "Give empty events a sound from suggested-mapping.txt; your own choices stay.";
    if(key=="text") return "The line the HUD shows for this event; edit event.text in Announcer/settings.txt.";
    if(key=="simulate") return "Run one qualifying kill through isolated counters to check the thresholds.";
    if(key=="arbitrate") return "Queue every competing tier together to hear the priority order.";
    if(key=="reset") return "Clear counters and queues and stop all voices.";
    if(key=="reload") return "Read Announcer/settings.txt again (after editing a text or a sound).";
    return "";
}
std::vector<Row> Rows() {
    State &s=S();std::vector<Row> rows;
    for(const Field &f:Fields)if(f.section==s.section){std::ostringstream v;v<<Number(s.config,f.key);std::string value=v.str();
        if(f.high==1)value=Number(s.config,f.key)?"On":"Off";
        if(!strcmp(f.key,"policy"))value=PolicyNames[s.config.policy];
        rows.push_back({f.key,f.label,value,f.low,f.high,f.step});}
    if(s.section==0){rows.push_back({"preset","Selected preset",PresetNames[s.config.preset],0,3,1});
        rows.push_back({"loadpreset","Load chosen preset (explicit)","Apply"});rows.push_back({"savecustom","Save Custom preset","Save"});rows.push_back({"loadcustom","Load Custom preset","Load"});rows.push_back({"defaults","Restore Defaults (OFF)","Reset"});}
    if(s.section==3 || s.section==4 || s.section==5) {
        rows.insert(rows.begin(),{"event","Selected event",EventLabels[s.event],0,EventCount-1,1});
        rows.insert(rows.begin(),{"group","Event group",GroupNames[GroupOf(s.event)],0,GroupCount-1,1});
        const Rule&r=s.config.rules[s.event];
        if(s.section==3) {
            const auto add=[&](const char*k,const char*l,double v,double lo,double hi,double step){std::ostringstream t;t<<v;rows.push_back({k,l,t.str(),lo,hi,step});};
            const char *count=s.event==LastAlive?"Minimum humans in team":GroupOf(s.event)==MultiKill?"Kills inside the multi window":
                GroupOf(s.event)==KillSpree?"Kills without dying":s.event==Shutdown?"Victim's spree at least":s.event==Domination?"Kills of the same player":"Kill threshold";
            const auto flag=[&](const char*k,const char*l,bool v){rows.push_back({k,l,v?"On":"Off",0,1,1});};
            flag("r.enabled","Event enabled",r.enabled);add("r.threshold",count,r.threshold,s.event==LastAlive?2:1,s.event==LastAlive?15:1000,1);
            add("r.priority","Priority",r.priority,0,100,1);add("r.delay","Delay seconds",r.delay,0,15,0.25);
            add("r.cooldown",s.event==Combo10?"Minimum repeat gap sec":"Cooldown seconds",r.cooldown,s.event==Combo10?kCOMBO10_MIN_GAP:0,kMAX_COOLDOWN,0.5);
            if(s.event!=Combo10)flag("r.repeat","Repeat higher tiers",r.repeat);
        }
        if(s.section==4) {const auto voice=std::find_if(s.voices.begin(),s.voices.end(),[&](const Voice&v){return v.name==r.sound;});
            rows.push_back({"sound","Local sound file",r.sound.empty()?"(none)":!r.sound.empty()&&r.sound[0]=='@'?"Random folder: "+r.sound.substr(1):voice==s.voices.end()?"missing: "+r.sound:voice->label});rows.push_back({"r.volume","Event volume %",std::to_string(r.volume),0,100,5});
            rows.push_back({"preview","Preview selected voice",Names[s.event]});rows.push_back({"scan","Rescan local PCM cache",std::to_string(s.voices.size())+" valid files"});
            rows.push_back({"fillmapping","Fill empty event mappings","Keep existing choices"});
            rows.push_back({"text","Event text (editable in settings.txt)",r.text});}
        if(s.section==5){rows.push_back({"simulate","Simulate qualifying kill","Isolated counters"});rows.push_back({"preview","Preview selected event",Names[s.event]});
            rows.push_back({"arbitrate","Preview all competing tiers","Isolated queue"});rows.push_back({"reset","Reset counters / stop voices","Reset"});rows.push_back({"reload","Reload edited settings.txt","Reload"});}
    }
    return rows;
}
void Refresh() {
    if(!S().made)return;
    const auto rows=Rows();
    for(int i=0;i<kPANEL_ROWS;++i){std::string label,value;
        if(i<(int)rows.size()){label=(S().row==i?"> ":"  ")+rows[i].label;value=rows[i].value;}
        const bool number=i<(int)rows.size() && NumberRow(rows[i].key,rows[i].high);
        for(int b=0;b<2+gameprefs::kEDITOR_STEPS;++b){
            const std::string control="VrvAnnouncer."+(b<2?std::string(b?"Plus":"Minus")+std::to_string(i):"Step"+std::to_string(gameprefs::EditorStepCode(i,b-2)));
            const bool visible=i<(int)rows.size() && (b<2 || number);
            if(IFace_IsActive(control.c_str())!=visible){if(visible)IFace_Activate(control.c_str());else IFace_Deactivate(control.c_str());}
        }
        IFace_SetString(("vrv.ann.label"+std::to_string(i)).c_str(),uitext::Fit(label,300).c_str());
        IFace_SetString(("vrv.ann.value"+std::to_string(i)).c_str(),uitext::Fit(value,gameprefs::kEDITOR_TEXT_RIGHT-305).c_str());}
    const std::string help=S().row>=0 && S().row<(int)rows.size()?HelpOf(rows[S().row].key):"";
    const auto helpLines=gameprefs::HelpLines(help);
    for(int n=0;n<2;++n)IFace_SetString(("vrv.ann.help"+std::to_string(n)).c_str(),n<(int)helpLines.size()?vrv::iface::Fit(helpLines[n]).c_str():"");
    std::string defaults="Defaults: this page resets Announcer only; Reset all resets every Announcer page.";
    if(S().row>=0 && S().row<(int)rows.size()) {
        const auto &key=rows[S().row].key;Config stock;
        for(const auto &f:Fields)if(key==f.key){std::ostringstream value;
            if(key=="policy")value<<PolicyNames[stock.policy];else if(f.high==1)value<<(Number(stock,key)?"On":"Off");else value<<Number(stock,key);
            defaults="Default: "+value.str()+". Page Reset: this Announcer page. All Reset: Announcer only.";}
        if(key=="preset")defaults=std::string("Default template: ")+PresetNames[0]+". Selecting alone does not load it. Templates start with Master OFF; Defaults: Master ON.";
        if(key=="event" || key=="group")defaults="Event selection is an editor choice. Events/Sounds Page Reset affects this event only.";
        if(key=="sound")defaults="Default: this event's local mapped voice, or none if unavailable. Page Reset: selected event's sound/text/volume.";
        if(key=="text")defaults="Default text: "+std::string(Names[S().event])+". Page Reset: selected event's sound/text/volume.";
        const Rule &r=stock.rules[S().event];
        double number=0;bool rule=true;
        if(key=="r.enabled")number=r.enabled;else if(key=="r.threshold")number=r.threshold;else if(key=="r.priority")number=r.priority;
        else if(key=="r.delay")number=r.delay;else if(key=="r.cooldown")number=r.cooldown;else if(key=="r.repeat")number=r.repeat;else if(key=="r.volume")number=r.volume;else rule=false;
        if(rule){std::ostringstream value;if(key=="r.enabled" || key=="r.repeat")value<<(number?"On":"Off");else value<<number;defaults="Event default: "+value.str()+". Page Reset: selected event on this page. All Reset: Announcer only.";}
    }
    IFace_SetString("vrv.ann.defaults",vrv::iface::Fit(defaults).c_str());
    const Rule&r=S().config.rules[S().event];
    const std::string detail=S().section==1?std::string("Master: ")+(S().config.enabled?"ON":"OFF (General)")+" | AI targets: "+(S().config.aiTargets?"ON":"OFF")+" | Human-team AI targets: "+(S().config.ownedTargets?"ON":"OFF (General)"):
        std::string(EventLabels[S().event])+" count="+std::to_string(r.threshold)+" priority="+std::to_string(r.priority)+" "+PolicyNames[S().config.policy]+" queued="+std::to_string(S().arbiter.queue.size());
    IFace_SetString("vrv.ann.detail",vrv::iface::Fit(detail).c_str());IFace_SetString("vrv.ann.status",vrv::iface::Fit(S().status).c_str());
}
std::string Command(int code){return "Cmd(\"vrv.ann.press "+std::to_string(code)+"\");";}
std::string Panel() {
    using namespace gameprefs;
    std::string out="ConfigureVarSys(){CreateInteger(\"vrv.ann.press\",0);CreateString(\"vrv.ann.status\",\"\");CreateString(\"vrv.ann.detail\",\"\");CreateString(\"vrv.ann.help\",\"\");";
    for(int i=0;i<kPANEL_ROWS;++i)out+="CreateString(\"vrv.ann.label"+std::to_string(i)+"\",\"\");CreateString(\"vrv.ann.value"+std::to_string(i)+"\",\"\");";
    out+=gameprefs::HelpVars("vrv.ann");out+="}\n"+gameprefs::PanelWindow("VrvAnnouncer","VRV Announcer");
    for(int i=0;i<kPANEL_ROWS;++i){const int y=kEDITOR_TOP+i*kEDITOR_PITCH;const auto n=std::to_string(i);
        out+=StaticCfg("Label"+n,0,y,300,13,"%s",("vrv.ann.label"+n).c_str(),"LEFT");
        out+=StaticCfg("Value"+n,305,y,gameprefs::kEDITOR_TEXT_RIGHT-305,13,"%s",("vrv.ann.value"+n).c_str(),"LEFT");
        out+=EditorRowCfg(i,"vrv.ann.press");}
    out+=HelpCfg("vrv.ann");
    out+=StaticCfg("Detail",0,280,hudtune::kPANEL_W,13,"%s","vrv.ann.detail","LEFT");
    out+=StaticCfg("Status",0,hudtune::kSTATUS_Y,hudtune::kPANEL_W,13,"%s","vrv.ann.status","LEFT");
    out+=StaticCfg("Keys",0,hudtune::kNOTE_Y,hudtune::kPANEL_W,13,"Click a label for help. Arrows select/edit; Enter acts; PgUp/PgDn sections; Ctrl+. closes.",nullptr,"LEFT");
    const char*sections[]={"General","Targets","Timing","Events","Sounds","Testing","Advanced"};
    for(int i=0;i<7;++i)out+=ButtonCfg("Section"+std::to_string(i),i*94,hudtune::kTAB_Y,92,sections[i],Command(10+i));
    out+=ButtonCfg("ResetPage",0,hudtune::kSLOT_Y,190,"Reset page to defaults",Command(2));
    out+=ButtonCfg("ResetAll",194,hudtune::kSLOT_Y,230,"Reset all to defaults",Command(3));
    out+=ButtonCfg("Close",hudtune::kCLOSE_X,hudtune::kCLOSE_Y,hudtune::kCLOSE_W,"Back",Command(1));return out+"}\n";
}
void Changed(bool reset=false){S().config.preset=3;if(reset)EvidenceReset();else{Stop();S().arbiter.Reset();S().previewQueue.Reset();}S().status=S().config.enabled?"Announcer enabled; local settings saved.":"Announcer OFF; local settings saved.";SaveNow();}
// amount: a big step button's -100..+100 in the number's own units; 0 is the
// row's own step in the direction.
void Action(int row,int direction,int amount=0) {
    State &s=S();const auto rows=Rows();if(row<0 || row>=(int)rows.size())return;
    s.row=row;const Row &f=rows[row];const std::string &k=f.key;
    if(amount && !NumberRow(k,f.high)){Refresh();return;}
    const double delta=amount?amount:direction*f.step;
    if(k=="group"){s.event=FirstOfGroup((GroupOf(s.event)+GroupCount+direction)%GroupCount);Refresh();return;}
    if(k=="event"){s.event=NextInGroup(s.event,direction);Refresh();return;}
    if(k=="preset"){s.config.preset=(s.config.preset+4+direction)%4;SaveNow();Refresh();return;}
    if(k=="loadpreset"){if(s.config.preset==3){Config c;if(!Load(Read(s.folder/L"custom.txt"),c)){s.status="Custom preset missing or invalid.";Refresh();return;}c.preset=3;s.config=c;}else {const auto old=s.config.rules;s.config=Preset(s.config.preset);for(int i=0;i<EventCount;++i)s.config.rules[i].sound=old[i].sound;}EvidenceReset();s.status=s.config.enabled?"Preset loaded; announcer enabled.":"Preset loaded; Master remains OFF.";SaveNow();}
    else if(k=="savecustom") {s.status=Write(s.folder/L"custom.txt",Save(s.config))?"Custom preset saved.":"Custom preset could not be saved.";}
    else if(k=="loadcustom" || k=="reload") {Config c;if(Load(Read(s.folder/(k=="reload"?L"settings.txt":L"custom.txt")),c)){if(k=="loadcustom")c.preset=3;s.config=c;EvidenceReset();s.status="Settings loaded.";SaveNow();}else s.status="Missing or invalid versioned configuration; current settings retained.";}
    else if(k=="defaults"){s.config=Config();DefaultMapping();EvidenceReset();s.status="Defaults restored; Master ON.";SaveNow();}
    else if(k=="reset"){EvidenceReset();s.traceBudget=200;s.synthetic=0;s.status="Counters and queues reset; voices stopped.";}
    else if(k=="scan"){Stop();Scan();s.status=std::to_string(s.voices.size())+" valid local voices; original sources untouched.";}
    else if(k=="fillmapping"){DefaultMapping(true);Changed();s.status="Empty event mappings filled; existing choices retained.";}
    else if(k=="preview" || k=="arbitrate") {Config c=s.config;c.enabled=true;for(auto&r:c.rules)r.enabled=true;
        if(k=="preview")Enqueue(s.previewQueue,c,{static_cast<Event>(s.event),0,GetTime(),GetTime()+c.rules[s.event].delay,c.rules[s.event].priority});
        else for(int e=0;e<EventCount;++e)Enqueue(s.previewQueue,c,{static_cast<Event>(e),0,GetTime(),GetTime()+c.rules[e].delay,c.rules[e].priority});
        s.status="Preview queued; real gameplay counters untouched.";}
    else if(k=="simulate") {Config c=Preset(1);c.enabled=true;c.rules=s.config.rules;c.window=s.config.window;c.fromFirst=s.config.fromFirst;
        Kill kill;kill.lifetime=++s.synthetic;kill.time=GetTime();kill.confirmed=kill.hostile=true;kill.killer={1,true,true,true,1};kill.victim={static_cast<uint64_t>(1000+s.synthetic),false,false,false,6};kill.target=hitmarker::kCOMBAT;
        const Decision d=s.preview.Observe(c,kill);for(const auto&p:s.preview.generated)Enqueue(s.previewQueue,c,p);
        s.status="Simulation multi="+std::to_string(d.multi)+" spree="+std::to_string(d.spree)+" (isolated)";}
    else if(k=="sound") {
        std::vector<std::string> choices={""};for(const auto&pool:s.pools.groups)choices.push_back("@"+pool.first);for(const auto&voice:s.voices)choices.push_back(voice.name);
        const auto it=std::find(choices.begin(),choices.end(),s.config.rules[s.event].sound);
        const int count=static_cast<int>(choices.size()),index=it==choices.end()?0:static_cast<int>(it-choices.begin());
        s.config.rules[s.event].sound=choices[(index+count+direction)%count];Changed();}
    else if(k=="text") {s.status="Edit event.text in Announcer/settings.txt, then Testing > Reload.";}
    else if(k.rfind("r.",0)==0) {
        // Event enabled and Repeat show On/Off and switch, as General's switches do.
        const bool flag=k=="r.enabled" || k=="r.repeat";
        Rule &r=s.config.rules[s.event];const double value=flag?(f.value=="On"?0:1):std::clamp(std::stod(f.value)+delta,f.low,f.high);
        if(k=="r.enabled")r.enabled=value!=0;else if(k=="r.threshold")r.threshold=(int)value;
        else if(k=="r.priority")r.priority=(int)value;else if(k=="r.delay")r.delay=value;else if(k=="r.cooldown")r.cooldown=value;
        else if(k=="r.repeat")r.repeat=value!=0;else if(k=="r.volume")r.volume=(int)value;Changed();
    }else {const double current=Number(s.config,k);Number(s.config,k,f.high==1?!current:std::clamp(current+delta,f.low,f.high),true);Changed(s.section==1 || k=="enabled" || k=="ownedAI" || k=="ownedTargets" || k=="humanShips");}
    Refresh();
}
void ResetDefaults(bool all){State&s=S();Config defaults;
    if(all || s.section==4){const Config prior=s.config;s.config=defaults;DefaultMapping();defaults=s.config;s.config=prior;}
    if(all)s.config=defaults;
    else {
        for(const Field&f:Fields)if(f.section==s.section)Number(s.config,f.key,Number(defaults,f.key),true);
        if(s.section==3){auto&rule=s.config.rules[s.event];const auto sound=rule.sound,text=rule.text;const int volume=rule.volume;rule=defaults.rules[s.event];rule.sound=sound;rule.text=text;rule.volume=volume;}
        if(s.section==4){auto&rule=s.config.rules[s.event];rule.sound=defaults.rules[s.event].sound;rule.volume=defaults.rules[s.event].volume;rule.text=defaults.rules[s.event].text;}
        s.config.preset=3;
    }
    EvidenceReset();s.traceBudget=200;
    s.status=all?"All announcer defaults restored; Master ON.":(s.section==3||s.section==4)?"Selected event on this page reset; other event/pages kept.":"This page reset to defaults; other pages kept.";SaveNow();Refresh();
}
void Pressed(int code){if(code==1){Hide();gameprefs::Show(5);return;}if(code==2||code==3){ResetDefaults(code==3);return;}if(code>=10&&code<17){S().section=code-10;S().row=0;Refresh();return;}if(code>=100&&code<100+kPANEL_ROWS*2)Action((code-100)/2,code%2?1:-1);
    int row=0,delta=0;if(gameprefs::EditorStep(code,kPANEL_ROWS,row,delta))Action(row,delta<0?-1:1,delta);}
} // namespace

std::string PanelConfig(){return Panel();}
void Begin() {
    if(GetCurWorld()!=0)return;
    combat::BailHook()=&ObserveBail;
#if defined(VRV_PUBLIC_185)
    Vrv185SetUnpilotedDeathCallback([](Handle victim,Handle killer){
        ObserveKill(victim,killer);
        hitmarker::ObserveKill(victim,killer);
    });
#endif
    combat::Reset();
    vrv::pocket::Reset();
    vrv::scrap::Reset();
    vrv::untouchable::Reset();
    State &s=S();EvidenceReset();s.life.clear();s.started=true;s.traceBudget=200;s.made=s.open=false;
    const auto profile=vrv::profile::Folder();if(profile.empty()){s.started=false;return;}s.folder=fs::path(profile)/L"Announcer";
    s.status="Announcer OFF. General > Master enables counting and sound.";
    s.config=Config();const std::string text=Read(s.folder/L"settings.txt");
    if(text.empty())DefaultMapping();else if(!Load(text,s.config)){s.config.enabled=false;s.status="Invalid settings version; announcer remains OFF.";}
    DefaultMapping(true);
    if(s.config.enabled)Scan();
    if(s.config.enabled)s.status="Announcer enabled; "+std::to_string(s.voices.size())+" valid local voices.";
    VrvLog("Announcer settings: master=%d mute=%d aiTargets=%d service=%d local=%d trace=%d",s.config.enabled,s.config.mute,s.config.aiTargets,s.config.targets[hitmarker::kSERVICE],s.config.local,s.config.trace);
}
void Release(){if(GetCurWorld()!=0)return;if(combat::BailHook()==&ObserveBail)combat::BailHook()=nullptr;
    if(!S().started)return;Stop();Hide();S()=State();}
void ResetSession(){if(GetCurWorld()==0){combat::Reset();vrv::pocket::Reset();vrv::scrap::Reset();vrv::untouchable::Reset();EvidenceReset();S().life.clear();S().reported.clear();}}
void ObjectAdded(int h){if(GetCurWorld()==0){combat::Forget(h,true);vrv::pocket::Forget(h);vrv::scrap::Forget(h);vrv::untouchable::Forget(h);S().reported.erase(h);S().sourceCredits.erase(h);S().pendingSources.erase(h);if(S().config.enabled || combat::Listening()){S().life.erase(h);Lifetime(h);RememberSource(h);}}}
void PublishUnreported(int);
void ObjectRemoved(int h){if(GetCurWorld()==0){PublishUnreported(h);combat::Forget(h);vrv::pocket::Forget(h);vrv::scrap::Forget(h);vrv::untouchable::Forget(h);S().life.erase(h);S().sourceCredits.erase(h);S().pendingSources.erase(h);}}
void PlayerAdded(unsigned long id,int team){
    if(GetCurWorld()!=0 || team<1 || team>=16 || id==0xffffffffUL)return;
    uint64_t epoch=0;
    for(int t=1;t<16;++t)if(S().players[t].epoch && S().players[t].id==id){
        if(t==team || !S().config.resetOnTeam)epoch=S().players[t].epoch;S().players[t]=Player();
    }
    S().players[team]={id,epoch?epoch:++S().playerEpoch};S().roster=ShipRoster();
}
void PlayerRemoved(unsigned long id){if(GetCurWorld()!=0)return;for(auto&p:S().players)if(p.epoch&&p.id==id)p=Player();EvidenceReset();}
void SyncRoster() {
    S().roster.complete=true;
    for(int team=1;team<16;++team) {
        const int h=GetPlayerHandle(team);if(!h)continue;
        const auto actor=Participant(h);
        if(actor.human && !actor.id)S().roster.complete=false;
        S().roster.Register(actor,h,actor.human && !IsPerson(h) && IsCraftButNotPerson(h) && GetCurHealth(h)>0);
    }
}
bool ArmedTarget(int victim) {
    for(int slot=0;slot<5;++slot){char weapon[64]={},category[64]={};
        if(!GetObjInfo(victim,static_cast<ObjectInfoType>(Get_Weapon0ODF+slot),weapon))continue;
        GetODFStringInherited(weapon,"WeaponClass","wpnCategory",category,sizeof(category),"WeaponClass");
        if(combat::OffensiveCategory(category))return true;
    }
    return false;
}
void ObserveBail(int victim) {
    if(!S().started||!combat::Listening()||GetCurWorld()!=0||!victim||!IsPlayer(victim)||
       IsPerson(victim)||!IsCraftButNotPerson(victim))return;
    Kill k;k.lifetime=Lifetime(victim);k.time=GetTime();k.killer=k.victim=Participant(victim);
    if(!k.victim.id)return;
    k.confirmed=k.suicide=k.bailed=true;k.target=hitmarker::kCOMBAT;
    // A surviving pilot is not a death, a kill or an Announcer milestone.
    combat::Publish(k,victim,victim);
}
// Builds the event of a death; false: no one is listening.
static bool KillEvent(Kill&k,int victim,int killer,bool sniped) {
    State &s=S();if(!s.started || (!s.config.enabled && !combat::Listening()) || GetCurWorld()!=0 || !victim)return false;
    k.lifetime=Lifetime(victim);k.time=GetTime();k.killer=Participant(killer);k.victim=Participant(victim);
    k.confirmed=true;k.sniped=sniped;k.humanDeath=combat::HumanDeath(k.victim.human,IsPerson(victim),sniped);k.suicide=killer==victim;
    const auto rel=killer?GetTeamRelationship(victim,killer):TEAMRELATIONSHIP_INVALIDHANDLE;
    k.allied=rel==TEAMRELATIONSHIP_SAMETEAM || rel==TEAMRELATIONSHIP_ALLIEDTEAM;
    k.hostile=rel==TEAMRELATIONSHIP_ENEMYTEAM;
    char cls[64]={};GetObjInfo(victim,Get_GOClass,cls);
    // A dead object's flags are gone by now, its class string is not: without this every
    // dead craft and building was "other", and the Building and Service switches did nothing.
    k.target=hitmarker::KillTarget(hitmarker::TargetOf(IsPerson(victim),IsBuilding(victim),IsCraftButNotPerson(victim),cls),cls);
    char sourceClass[64]={};if(killer)GetObjInfo(killer,Get_GOClass,sourceClass);
    k.method=combat::SourceOf(sourceClass);
    RememberSource(killer);
    if(const auto credit=s.sourceCredits.find(killer);credit!=s.sourceCredits.end())k.credit=credit->second;
    if(s.config.armedCombat && !k.victim.human && k.target!=hitmarker::kPILOT && k.target!=hitmarker::kCOMBAT)k.armed=ArmedTarget(victim);
    return true;
}
// T-647: the game does not tell of every death: a building lost to a mortar's blast
// goes with no callback (seen in T-647's scenario; ClassicWrecks has met the same).
// It still goes through DeleteObject with no health left: heard of there, it is a
// kill like any other, for the feed and for the Announcer's counters (T-610).
void PublishUnreported(int h) {
    State &s=S();if(s.reported.erase(h)||(!s.config.enabled&&!combat::Listening())||GetCurHealth(h)>0||IsPerson(h)||IsPlayer(h))return;
    char odf[64]={},cls[64]={};GetObjInfo(h,Get_CFG,odf);GetObjInfo(h,Get_GOClass,cls);
    if(!_strnicmp(odf,"vrv_wreck_",10)||hitmarker::NeverKilled(cls))return;
    if(hitmarker::KillTarget(hitmarker::TargetOf(false,IsBuilding(h),IsCraftButNotPerson(h),cls),cls)==hitmarker::kOTHER)return;
    // A blast leaves no shooter on what it kills; the record of the hits has one.
    const int shot=GetWhoShotMe(h),killer=shot?shot:combat::Attacker(h,GetTime());
    if(s.config.trace && s.traceBudget-- >0)VrvLog("Announcer: %s died untold, shot by %d",odf,killer);
    ObserveKill(h,killer,false);
    s.reported.erase(h);
}
void ObserveKill(int victim,int killer,bool sniped) {
    if(!killer)killer=combat::Attacker(victim,GetTime());
    State &s=S();Kill k;if(!KillEvent(k,victim,killer,sniped))return;
    s.reported.insert(victim);
    combat::Publish(k,victim,killer);
    if(!s.config.enabled || !vrv::hostpolicy::SessionEffective(vrv::hostpolicy::Announcer))return;
    // Decided before the counting policy below can drop this loss; queued
    // last, after a death has cleared the voices still waiting.
    const bool humiliated=k.victim.local && s.tracker.Humiliated(s.config,k);
    const auto humiliate=[&]{if(!humiliated)return;const Rule&r=s.config.rules[Humiliation];
        Enqueue(s.arbiter,s.config,{Humiliation,k.victim.id,k.time,k.time+r.delay,r.priority});
        if(s.config.trace && s.traceBudget-- >0)VrvLog("Announcer humiliation: life=%llu at=%.3f killer=%llu human=%d",k.lifetime,k.time,combat::WithCredit(k,s.config.indirect).killer.id,(int)combat::WithCredit(k,s.config.indirect).killer.human);};
    // Announcer's optional ship milestones are a counting policy, separate
    // from the shared contract's confirmed human death semantics.
    // At the death callback the engine no longer reports a dying hull as a
    // craft (T-641/T-644 in game: CLASS_WINGMAN, craft 0, health -1234): an
    // object a human plays that is neither a person nor a building is its hull.
    const bool hull=!IsPerson(victim) && !IsBuilding(victim) && (IsCraftButNotPerson(victim) || k.victim.human);
    k.humanDeath=sniped || (s.config.humanShips?hull:IsPerson(victim));
    if(k.victim.human && !IsPerson(victim) && !sniped) {
        SyncRoster();
        for(const Event event:s.roster.Destroy(s.config,combat::WithCredit(k,s.config.indirect).killer,k.victim,victim,k.hostile)) {
            const Rule&r=s.config.rules[event];Enqueue(s.arbiter,s.config,{event,combat::WithCredit(k,s.config.indirect).killer.id,k.time,k.time+r.delay,r.priority});
        }
    }
    if(k.victim.human && !k.humanDeath){Trace(k,{false,s.config.humanShips?"pilot excluded in ship mode":"human survived craft loss",0,0});humiliate();return;}
    if(k.victim.human && !k.victim.id){Trace(k,{false,"unknown human identity",0,0});return;}
    const Decision d=s.tracker.Observe(s.config,k);
    if(k.victim.local && k.humanDeath && s.config.clearOnDeath){
        // The waiting or speaking Humiliation of this very incident (a hull
        // burnt in lava, then its pilot) is not cut off by the pilot's death.
        for(auto it=s.sounds.begin();it!=s.sounds.end();){
            const auto playing=s.playingEvents.find(*it);
            if(playing!=s.playingEvents.end() && playing->second==Humiliation){++it;continue;}
            if(*it)StopAudio(*it);s.priorities.erase(*it);s.playingEvents.erase(*it);it=s.sounds.erase(it);
        }
        s.arbiter.queue.erase(std::remove_if(s.arbiter.queue.begin(),s.arbiter.queue.end(),[](const Pending&p){return p.event!=Humiliation;}),s.arbiter.queue.end());
        s.arbiter.activePriority=-1;s.arbiter.activeMilestone=false;}
    if(combat::WithCredit(k,s.config.indirect).killer.local || k.victim.local) {
        if(d.accepted)s.status="Counted: multi="+std::to_string(d.multi)+" spree="+std::to_string(d.spree)+(s.tracker.generated.empty()?"; no announcement threshold on this kill.":"; announcement queued.");
        else if(!strcmp(d.reason,"target"))s.status=std::string("Ignored target: ")+TargetBlock(s.config,k)+'.';
        else s.status=std::string("Ignored: ")+d.reason+"; check source / target switches.";
    }
    for(const auto &p:s.tracker.generated)Enqueue(s.arbiter,s.config,p);humiliate();Trace(k,d);
}
void ObserveResult(bool won) {
    State&s=S();if(GetCurWorld()!=0 || !s.started || !s.config.enabled || !vrv::hostpolicy::SessionEffective(vrv::hostpolicy::Announcer) || s.resultAnnounced)return;
    s.resultAnnounced=true;Stop();s.arbiter.Reset();s.lastVoice=-1e9;
    const Event e=won?Win:Lose;const Rule&r=s.config.rules[e];
    Enqueue(s.arbiter,s.config,{e,0,GetTime(),GetTime()+r.delay,r.priority});Pump(s.arbiter,s.config,false);
}
void Open() {
    if(!S().started)return;
    if(!S().made){if(!DoesFileExist("vrv_announcer.cfg"))return;IFace_Exec("vrv_announcer.cfg");S().made=true;IFace_Deactivate(Window);}
    if(S().voices.empty())Scan();
    IFace_Deactivate("|VrvGamePrefs");IFace_Deactivate("|VrvHudTuner");
    S().open=true;S().row=0;for(bool &held:S().keys)held=true;IFace_SetInteger(Press,0);IFace_Activate(Window);Refresh();
}
bool Shown(){return S().made && S().open && IFace_IsActive(Window+1);}
void Hide(){if(S().made)IFace_Deactivate(Window);S().open=false;}
void Update() {
    State &s=S();if(!s.started || GetCurWorld()!=0)return;
    s.sounds.erase(std::remove_if(s.sounds.begin(),s.sounds.end(),[](DLLAudioHandle h){return !IsAudioPlaying(h);}),s.sounds.end());
    for(auto it=s.priorities.begin();it!=s.priorities.end();)if(std::find(s.sounds.begin(),s.sounds.end(),it->first)==s.sounds.end())it=s.priorities.erase(it);else ++it;
    const double now=GetTime();if(s.lastTime>=0&&now<s.lastTime)EvidenceReset();s.lastTime=now;
    if(s.config.enabled||combat::Listening())RefreshCredits();
    for(auto it=s.playingEvents.begin();it!=s.playingEvents.end();)if(std::find(s.sounds.begin(),s.sounds.end(),it->first)==s.sounds.end())it=s.playingEvents.erase(it);else ++it;
    if(s.config.enabled && vrv::hostpolicy::SessionEffective(vrv::hostpolicy::Announcer)){SyncRoster();Pump(s.arbiter,s.config,false);}
    if(!s.previewQueue.queue.empty()){Config c=s.config;c.enabled=true;for(auto&r:c.rules)r.enabled=true;Pump(s.previewQueue,c,true);}
    if(Shown()){const int code=IFace_GetInteger(Press);if(code){IFace_SetInteger(Press,0);Pressed(code);}Refresh();}
}
void Keyboard(const hudtune::Keys &k) {
    const bool down[]={k.up,k.down,k.left,k.right,k.enter,k.pageUp,k.pageDown,k.back,k.toggle};
    for(int i=0;i<9;++i){if(down[i]&&!S().keys[i]) {
        if(i<2){const int count=(int)Rows().size();S().row=(S().row+count+(i?1:-1))%count;}
        else if(i<5)Action(S().row,i==2?-1:1);
        else if(i<7){S().section=(S().section+7+(i==5?-1:1))%7;S().row=0;}
        else Hide();Refresh();
    }S().keys[i]=down[i];}
}
void Click(int x,int y,int width,int height) {
    if(width<=0||height<=0)return;
    // Same centered HUD coordinate transform as GamePrefsHost::Click.
    const float scale=RuntimeHudScale();if(!(scale>0))return;
    // HudTunerHost hides this studio in the Esc menu: its clicks are the
    // in-play mount, where a unit is the HUD scale.
    float xx=0,yy=0;hudtune::ToPanel(x,y,width,height,scale,false,xx,yy);
    const int code=gameprefs::EditorHit(gameprefs::EditorStepButtons(kPANEL_ROWS,7),xx,yy);
    if(code){Pressed(code);return;}
    const int row=gameprefs::EditorRowAt(yy,static_cast<int>(Rows().size()));
    if(xx>=0 && xx<gameprefs::kEDITOR_STEP_X && row>=0){S().row=row;Refresh();}
}
} }
