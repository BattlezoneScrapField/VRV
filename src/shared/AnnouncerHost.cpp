#include <ScriptUtils.h>
#include <Windows.h>
#include <filesystem>
#include <fstream>
#include <iterator>
#include "AnnouncerHost.h"
#include "GamePrefs.h"
#include "GamePrefsHost.h"
#include "IFaceText.h"
#include "ProfilePath.h"
#include "WorkshopBootstrap.h"
#include "VrvLog.h"

namespace vrv { namespace announcer {
namespace {
namespace fs=std::filesystem;
const char *const Window="|VrvAnnouncer",*const Press="vrv.ann.press";
struct Voice {std::string name;int rate=44100;std::string label;};
struct Player {unsigned long id=0;uint64_t epoch=0;};
struct State {
    Config config;Tracker tracker,preview;Arbiter arbiter,previewQueue;
    std::map<int,uint64_t> life;uint64_t sequence=0;
    Player players[16];uint64_t playerEpoch=0;
    std::vector<Voice> voices;
    std::vector<DLLAudioHandle> sounds;
    std::map<DLLAudioHandle,int> priorities;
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
void Stop(){for(auto h:S().sounds)if(h)StopAudio(h);S().sounds.clear();S().priorities.clear();}
void EvidenceReset(){Stop();S().tracker.Reset();S().arbiter.Reset();S().preview.Reset();S().previewQueue.Reset();S().lastTime=-1;S().lastVoice=-1e9;}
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
// Cache admission: PCM16 mono only, bounded chunks and readable complete data.
bool Inspect(const fs::path &path,Voice &voice) {
    std::ifstream in(path,std::ios::binary);if(!in)return false;
    char head[12];if(!in.read(head,12) || memcmp(head,"RIFF",4) || memcmp(head+8,"WAVE",4))return false;
    bool fmt=false,data=false;uint32_t rate=0;size_t walked=12;
    std::error_code ec;const auto size=fs::file_size(path,ec);if(ec || size>32*1024*1024)return false;
    while(in && walked+8<=size) {
        char tag[4];uint32_t bytes=0;if(!in.read(tag,4) || !in.read(reinterpret_cast<char*>(&bytes),4))return false;
        walked+=8;if(bytes>size-walked)return false;
        if(!memcmp(tag,"fmt ",4)) {
            if(bytes<16)return false;uint16_t kind=0,ch=0,bits=0,align=0;uint32_t avg=0;
            in.read(reinterpret_cast<char*>(&kind),2);in.read(reinterpret_cast<char*>(&ch),2);in.read(reinterpret_cast<char*>(&rate),4);
            in.read(reinterpret_cast<char*>(&avg),4);in.read(reinterpret_cast<char*>(&align),2);in.read(reinterpret_cast<char*>(&bits),2);
            if(kind!=1 || ch!=1 || bits!=16 || align!=2 || avg!=rate*2 || rate<8000 || rate>192000)return false;
            in.seekg(bytes-16,std::ios::cur);fmt=true;
        }else {if(!memcmp(tag,"data",4)){if(bytes==0 || bytes%2)return false;data=true;}in.seekg(bytes,std::ios::cur);}
        walked+=bytes;if(bytes&1){in.seekg(1,std::ios::cur);++walked;}
    }
    if(!fmt || !data)return false;voice={path.filename().string(),static_cast<int>(rate)};return true;
}
void Scan() {
    S().voices.clear();std::error_code ec;if(!fs::is_directory(S().folder,ec))return;
    std::map<std::string,std::string> labels;
    std::istringstream catalog(Read(S().folder/L"catalog.txt"));std::string line;
    while(std::getline(catalog,line)){const auto p=line.find('=');if(p!=std::string::npos)labels[line.substr(0,p)]=line.substr(p+1);}
    for(fs::directory_iterator it(S().folder,ec),end; !ec && it!=end; it.increment(ec)) {
        const auto &entry=*it;
        if(ec || S().voices.size()>=256)break;
        const std::string name=entry.path().filename().string();
        if(!SafeSound(name) || entry.is_symlink(ec) || !entry.is_regular_file(ec))continue;
        Voice voice;if(Inspect(entry.path(),voice)){voice.label=labels.count(name)?labels[name]:name;S().voices.push_back(voice);}
    }
    std::sort(S().voices.begin(),S().voices.end(),[](const Voice&a,const Voice&b){return a.name<b.name;});
    // Native file system indexes once per mount; rescan is an explicit user action.
    if(!S().voices.empty())ExecRuntimeCfg("ConfigureFileSystem(){ConfigureStream(\"base\"){AddDirRecurse(\"@mydocsdir\\Announcer\");}}");
}
void DefaultMapping(bool onlyMissing=false) {
    for(const wchar_t*file:{L"mapping.txt",L"suggested-mapping.txt"}) {
        std::istringstream in(Read(S().folder/file));std::string line;
        while(std::getline(in,line)){if(!line.empty()&&line.back()=='\r')line.pop_back();const auto p=line.find('=');if(p==std::string::npos)continue;
            const int e=EventOf(line.substr(0,p));const auto name=line.substr(p+1);
            if(e>=0 && SafeSound(name) && (!onlyMissing || S().config.rules[e].sound.empty()))S().config.rules[e].sound=name;
        }
        onlyMissing=true; // The user's mapping always takes precedence over suggestions.
    }
    if(S().config.rules[MonsterSpree].sound.empty())S().config.rules[MonsterSpree].sound=S().config.rules[Monster].sound;
}
void Trace(const Kill &k,const Decision &d) {
    if(!S().config.trace || S().traceBudget--<=0)return;
    VrvLog("Announcer decision: life=%llu at=%.3f actor=%llu victim=%llu humanDeath=%d target=%d %s multi=%d spree=%d queue=%u",
        k.lifetime,k.time,k.killer.id,k.victim.id,k.humanDeath,(int)k.target,d.reason,d.multi,d.spree,(unsigned)S().arbiter.queue.size());
}
const Voice *VoiceFor(const Rule&r) {
    const auto &voices=S().voices;
    const auto it=std::find_if(voices.begin(),voices.end(),[&](const Voice&v){return v.name==r.sound;});
    return it==voices.end()?nullptr:&*it;
}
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
    if(GetTime()-S().lastVoice<c.gap){if(c.policy==Drop)queue.queue.clear();return;}
    Pending p;bool stop=false;
    const auto oldLast=queue.last;const double oldStart=queue.lastStart;const int oldPriority=queue.activePriority;
    queue.activePriority=-1;
    for(const auto&playing:S().priorities)queue.activePriority=(std::max)(queue.activePriority,playing.second);
    if(!queue.Next(c,GetTime(),!sounds.empty(),p,stop))return;
    const Rule &r=c.rules[p.event];const Voice*found=VoiceFor(r);
    S().status=std::string(preview?"Preview ":"Event ")+EventLabels[p.event]+": "+(found?found->label:"text only");
    if(!c.mute && c.volume>0 && r.volume>0 && found) {
        if(stop)Stop();
        const DLLAudioHandle h=StartAudio2D2(found->name.c_str(),c.volume*r.volume/10000.f,0.f,static_cast<float>(found->rate),false,false,false,true);
        if(h){sounds.push_back(h);S().priorities[h]=p.priority;S().lastVoice=GetTime();}
        else {
            // Scheduling metadata commits only when the SDK starts audio.
            // Failed output must not impose cooldowns on later valid events.
            queue.last=oldLast;queue.lastStart=oldStart;queue.activePriority=oldPriority;
            S().status="Playback unavailable: "+found->name;
        }
    }
    if(c.hud && !r.text.empty())AddToMessagesBox((std::string(preview?"Preview: ":"")+r.text).c_str());
    if(c.trace && S().traceBudget-- >0)VrvLog("Announcer playback: %s priority=%d policy=%d queue=%u %s",Names[p.event],p.priority,c.policy,(unsigned)queue.queue.size(),S().status.c_str());
}
struct Row {std::string key,label,value;double low=0,high=1,step=1;};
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
        const Rule&r=s.config.rules[s.event];
        if(s.section==3) {
            const auto add=[&](const char*k,const char*l,double v,double lo,double hi,double step){std::ostringstream t;t<<v;rows.push_back({k,l,t.str(),lo,hi,step});};
            add("r.enabled","Event enabled",r.enabled,0,1,1);add("r.threshold","Kill threshold",r.threshold,1,1000,1);
            add("r.priority","Priority",r.priority,0,100,1);add("r.delay","Delay seconds",r.delay,0,15,0.25);
            add("r.cooldown","Cooldown seconds",r.cooldown,0,120,0.5);add("r.repeat","Repeat higher tiers",r.repeat,0,1,1);
        }
        if(s.section==4) {const auto voice=std::find_if(s.voices.begin(),s.voices.end(),[&](const Voice&v){return v.name==r.sound;});
            rows.push_back({"sound","Local sound file",r.sound.empty()?"(none)":voice==s.voices.end()?"missing: "+r.sound:voice->label});rows.push_back({"r.volume","Event volume %",std::to_string(r.volume),0,100,5});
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
    for(int i=0;i<12;++i){std::string label,value;
        if(i<(int)rows.size()){label=(S().row==i?"> ":"  ")+rows[i].label;value=rows[i].value;}
        IFace_SetString(("vrv.ann.label"+std::to_string(i)).c_str(),vrv::iface::Fit(label).c_str());
        IFace_SetString(("vrv.ann.value"+std::to_string(i)).c_str(),vrv::iface::Fit(value).c_str());}
    const Rule&r=S().config.rules[S().event];
    const std::string detail=std::string(EventLabels[S().event])+" count="+std::to_string(r.threshold)+" priority="+std::to_string(r.priority)+" "+PolicyNames[S().config.policy]+" queued="+std::to_string(S().arbiter.queue.size());
    IFace_SetString("vrv.ann.detail",vrv::iface::Fit(detail).c_str());IFace_SetString("vrv.ann.status",vrv::iface::Fit(S().status).c_str());
}
std::string Command(int code){return "Cmd(\"vrv.ann.press "+std::to_string(code)+"\");";}
std::string Panel() {
    using namespace gameprefs;
    std::string out="ConfigureVarSys(){CreateInteger(\"vrv.ann.press\",0);CreateString(\"vrv.ann.status\",\"\");CreateString(\"vrv.ann.detail\",\"\");";
    for(int i=0;i<12;++i)out+="CreateString(\"vrv.ann.label"+std::to_string(i)+"\",\"\");CreateString(\"vrv.ann.value"+std::to_string(i)+"\",\"\");";
    out+="}\nCreateControl(\"VrvAnnouncer\",\"WINDOW\"){Geometry(\"HCENTRE\",\"VCENTRE\");Position(0,0);Size(760,312);BorderSize(10);BevelSize(5);Style(\"OUTLINE\");Title(\"VRV Announcer\");TitleFont(\"MEDIUM\");\n";
    for(int i=0;i<12;++i){const int y=10+i*17;const auto n=std::to_string(i);
        out+=StaticCfg("Label"+n,0,y,350,13,"%s",("vrv.ann.label"+n).c_str(),"LEFT");
        out+=StaticCfg("Value"+n,355,y,335,13,"%s",("vrv.ann.value"+n).c_str(),"LEFT");
        out+=ButtonCfg("Minus"+n,694,y,28,"-",Command(100+i*2));out+=ButtonCfg("Plus"+n,726,y,28,"+",Command(101+i*2));}
    out+=StaticCfg("Detail",0,220,750,13,"%s","vrv.ann.detail","LEFT");
    out+=StaticCfg("Status",0,240,750,13,"%s","vrv.ann.status","LEFT");
    out+=StaticCfg("Keys",0,258,750,13,"Up/Down select; Left/Right edit; Enter action; Page Up/Down sections; Ctrl+. closes.",nullptr,"LEFT");
    const char*sections[]={"General","Targets","Timing","Events","Sounds","Testing","Advanced"};
    for(int i=0;i<7;++i)out+=ButtonCfg("Section"+std::to_string(i),i*94,290,92,sections[i],Command(10+i));
    out+=ButtonCfg("Close",665,290,89,"Back",Command(1));return out+"}\n";
}
void Changed(bool reset=false){S().config.preset=3;if(reset)EvidenceReset();else{Stop();S().arbiter.Reset();S().previewQueue.Reset();}S().status=S().config.enabled?"Announcer enabled; local settings saved.":"Announcer OFF; local settings saved.";SaveNow();}
void Action(int row,int direction) {
    State &s=S();const auto rows=Rows();if(row<0 || row>=(int)rows.size())return;
    s.row=row;const Row &f=rows[row];const std::string &k=f.key;
    if(k=="event"){s.event=(s.event+EventCount+direction)%EventCount;Refresh();return;}
    if(k=="preset"){s.config.preset=(s.config.preset+4+direction)%4;SaveNow();Refresh();return;}
    if(k=="loadpreset"){if(s.config.preset==3){Config c;if(!Load(Read(s.folder/L"custom.txt"),c)){s.status="Custom preset missing or invalid.";Refresh();return;}c.preset=3;s.config=c;}else {const auto old=s.config.rules;s.config=Preset(s.config.preset);for(int i=0;i<EventCount;++i)s.config.rules[i].sound=old[i].sound;}EvidenceReset();s.status=s.config.enabled?"Preset loaded; announcer enabled.":"Preset loaded; Master remains OFF.";SaveNow();}
    else if(k=="savecustom") {s.status=Write(s.folder/L"custom.txt",Save(s.config))?"Custom preset saved.":"Custom preset could not be saved.";}
    else if(k=="loadcustom" || k=="reload") {Config c;if(Load(Read(s.folder/(k=="reload"?L"settings.txt":L"custom.txt")),c)){if(k=="loadcustom")c.preset=3;s.config=c;EvidenceReset();s.status="Settings loaded.";SaveNow();}else s.status="Missing or invalid versioned configuration; current settings retained.";}
    else if(k=="defaults"){s.config=Config();DefaultMapping();EvidenceReset();s.status="Defaults restored; Master OFF.";SaveNow();}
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
    else if(k=="sound") {auto it=std::find_if(s.voices.begin(),s.voices.end(),[&](const Voice&v){return v.name==s.config.rules[s.event].sound;});
        const int count=(int)s.voices.size()+1,index=it==s.voices.end()?0:1+(int)(it-s.voices.begin());const int next=(index+count+direction)%count;
        s.config.rules[s.event].sound=next?s.voices[next-1].name:"";Changed();}
    else if(k=="text") {s.status="Edit event.text in Announcer/settings.txt, then Testing > Reload.";}
    else if(k.rfind("r.",0)==0) {
        Rule &r=s.config.rules[s.event];const double value=std::clamp(std::stod(f.value)+direction*f.step,f.low,f.high);
        if(k=="r.enabled")r.enabled=value!=0;else if(k=="r.threshold")r.threshold=(int)value;
        else if(k=="r.priority")r.priority=(int)value;else if(k=="r.delay")r.delay=value;else if(k=="r.cooldown")r.cooldown=value;
        else if(k=="r.repeat")r.repeat=value!=0;else if(k=="r.volume")r.volume=(int)value;Changed();
    }else {const double current=Number(s.config,k);Number(s.config,k,f.high==1?!current:std::clamp(current+direction*f.step,f.low,f.high),true);Changed(s.section==1 || k=="enabled" || k=="ownedAI" || k=="ownedTargets");}
    Refresh();
}
void Pressed(int code){if(code==1){Hide();gameprefs::Show(5);return;}if(code>=10&&code<17){S().section=code-10;S().row=0;Refresh();return;}if(code>=100&&code<124)Action((code-100)/2,code%2?1:-1);}
} // namespace

std::string PanelConfig(){return Panel();}
void Begin() {
    if(GetCurWorld()!=0)return;
    State &s=S();EvidenceReset();s.life.clear();s.started=true;s.traceBudget=200;s.made=s.open=false;
    const auto profile=vrv::profile::Folder();if(profile.empty()){s.started=false;return;}s.folder=fs::path(profile)/L"Announcer";
    s.config=Config();const std::string text=Read(s.folder/L"settings.txt");
    if(text.empty())DefaultMapping();else if(!Load(text,s.config))s.status="Invalid settings version; announcer remains OFF.";
    if(s.config.enabled)Scan();
    if(s.config.enabled)s.status="Announcer enabled; "+std::to_string(s.voices.size())+" valid local voices.";
}
void Release(){if(GetCurWorld()!=0 || !S().started)return;Stop();Hide();S()=State();}
void ResetSession(){if(GetCurWorld()==0){EvidenceReset();S().life.clear();}}
void ObjectAdded(int h){if(GetCurWorld()==0 && S().config.enabled){S().life.erase(h);Lifetime(h);}}
void ObjectRemoved(int h){if(GetCurWorld()==0)S().life.erase(h);}
void PlayerAdded(unsigned long id,int team){
    if(GetCurWorld()!=0 || team<1 || team>=16 || id==0xffffffffUL)return;
    uint64_t epoch=0;
    for(int t=1;t<16;++t)if(S().players[t].epoch && S().players[t].id==id){
        if(t==team || !S().config.resetOnTeam)epoch=S().players[t].epoch;S().players[t]=Player();
    }
    S().players[team]={id,epoch?epoch:++S().playerEpoch};
}
void PlayerRemoved(unsigned long id){if(GetCurWorld()!=0)return;for(auto&p:S().players)if(p.epoch&&p.id==id)p=Player();EvidenceReset();}
void ObserveKill(int victim,int killer,bool sniped) {
    State &s=S();if(!s.started || !s.config.enabled || GetCurWorld()!=0 || !victim)return;
    Kill k;k.lifetime=Lifetime(victim);k.time=GetTime();k.killer=Participant(killer);k.victim=Participant(victim);
    k.confirmed=true;k.humanDeath=sniped || IsPerson(victim);k.suicide=killer==victim;
    const auto rel=killer?GetTeamRelationship(victim,killer):TEAMRELATIONSHIP_INVALIDHANDLE;
    k.allied=rel==TEAMRELATIONSHIP_SAMETEAM || rel==TEAMRELATIONSHIP_ALLIEDTEAM;
    k.hostile=rel==TEAMRELATIONSHIP_ENEMYTEAM;
    char cls[64]={};GetObjInfo(victim,Get_GOClass,cls);
    k.target=hitmarker::TargetOf(IsPerson(victim),IsBuilding(victim),IsCraftButNotPerson(victim),cls);
    if(k.victim.human && !k.humanDeath){Trace(k,{false,"human survived craft loss",0,0});return;}
    if(k.victim.human && !k.victim.id){Trace(k,{false,"unknown human identity",0,0});return;}
    const Decision d=s.tracker.Observe(s.config,k);
    if(k.victim.local && k.humanDeath && s.config.clearOnDeath){Stop();s.arbiter.Reset();}
    for(const auto &p:s.tracker.generated)Enqueue(s.arbiter,s.config,p);Trace(k,d);
}
void Open() {
    if(!S().started)return;
    if(!S().made){if(!DoesFileExist("vrv_announcer.cfg"))return;IFace_Exec("vrv_announcer.cfg");S().made=true;IFace_Deactivate(Window);}
    if(S().voices.empty())Scan();
    IFace_Deactivate("|VrvGamePrefs");IFace_Deactivate("|VrvHudTuner");
    S().open=true;S().row=0;for(bool &held:S().keys)held=true;IFace_SetInteger(Press,0);Refresh();IFace_Activate(Window);
}
bool Shown(){return S().made && S().open && IFace_IsActive(Window+1);}
void Hide(){if(S().made)IFace_Deactivate(Window);S().open=false;}
void Update() {
    State &s=S();if(!s.started || GetCurWorld()!=0)return;
    s.sounds.erase(std::remove_if(s.sounds.begin(),s.sounds.end(),[](DLLAudioHandle h){return !IsAudioPlaying(h);}),s.sounds.end());
    for(auto it=s.priorities.begin();it!=s.priorities.end();)if(std::find(s.sounds.begin(),s.sounds.end(),it->first)==s.sounds.end())it=s.priorities.erase(it);else ++it;
    const double now=GetTime();if(s.lastTime>=0&&now<s.lastTime)EvidenceReset();s.lastTime=now;
    if(s.config.enabled)Pump(s.arbiter,s.config,false);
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
    float xx=0,yy=0;hudtune::ToPanel(x,y,width,height,scale,xx,yy);
    if(yy>=10&&yy<214&&xx>=694&&xx<754)Pressed(100+((int)yy-10)/17*2+(xx>=726?1:0));
    if(yy>=290&&yy<300){if(xx>=665)Pressed(1);else if(xx>=0&&xx<658)Pressed(10+(int)xx/94);}
}
} }
