#pragma once
// Local presentation only. Confirmed deaths arrive before mission respawn code.
// No damage, scores, simulation RNG or network writes belong in this module.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include "Hitmarker.h"
#include "CombatEvents.h"
#include "LocalSoundPool.h"

namespace vrv { namespace announcer {
// Three systems (T-649): the multi-kill (Double..Penta: 2-5 kills inside the
// short window), the spree (Combo3..Combo10: 10 to 90+ kills without dying)
// and the special events. Version 1 also had Monster Kill and Killing Spree,
// Rampage, Unstoppable, Monster Spree and Godlike, which repeated the combo
// tiers; their saved keys are ignored now.
enum Event { FirstBlood, Double, Triple, Multi, Ultra, Revenge, Domination, Shutdown, Death, Teamkill, Suicide,
    Combo3, Combo4, Combo5, Combo6, Combo7, Combo8, Combo9, Combo10, Sniped, Win, Lose, Ace, LastAlive, Humiliation, EventCount };
inline constexpr const char *Names[EventCount] = {"firstblood","double","triple","multi","ultra",
    "revenge","domination","shutdown","death","teamkill","suicide","combo3","combo4","combo5","combo6","combo7","combo8","combo9","combo10","sniped","win","lose","ace","last_alive","humiliation"};
enum Policy { Queue, Interrupt, Replace, Drop };
inline constexpr const char *PolicyNames[]={"Queue","Interrupt","Replace","Drop"};
inline constexpr const char *PresetNames[]={"Competitive PvP","Solo testing","All events / Chaos","Custom"};
inline constexpr const char *EventLabels[EventCount]={"First Blood","Double Kill","Triple Kill","Quadra Kill","Penta Kill",
    "Revenge","Domination","Shutdown","Player Death","Teamkiller","Suicide","Spree 1 (combo 3+ voice)","Spree 2 (combo 4+ voice)","Spree 3 (combo 5+ voice)","Spree 4 (combo 6+ voice)",
    "Spree 5 (combo 7+ voice)","Spree 6 (combo 8+ voice)","Spree 7 (combo 9+ voice)","Spree 8 (combo 10+, repeats)","Sniped","Victory","Defeat","Ace","Last player alive (only)","Humiliation"};
enum Group { MultiKill, KillSpree, Special, GroupCount };
inline constexpr const char *GroupNames[GroupCount]={"1 Multi-kill: 2-5 quick kills","2 Spree: 10 to 90+ kills","3 Special events"};
inline int GroupOf(int e) {return e>=Double && e<=Ultra ? MultiKill : e>=Combo3 && e<=Combo10 ? KillSpree : Special;}
// The editor's order: each group's events together, in the order they rise.
inline constexpr Event Order[EventCount]={Double,Triple,Multi,Ultra,Combo3,Combo4,Combo5,Combo6,Combo7,Combo8,Combo9,Combo10,
    FirstBlood,Sniped,Humiliation,LastAlive,Ace,Shutdown,Revenge,Domination,Teamkill,Suicide,Death,Win,Lose};
// The next (direction 1) or previous event of e's own group, wrapping.
inline int NextInGroup(int e,int direction) {
    std::vector<int> group;for(Event x:Order)if(GroupOf(x)==GroupOf(e))group.push_back(x);
    const auto it=std::find(group.begin(),group.end(),e);const int n=static_cast<int>(group.size());
    const int at=it==group.end()?0:static_cast<int>(it-group.begin());
    return group[(at+n+(direction<0?-1:1))%n];
}
inline int FirstOfGroup(int g) {for(Event x:Order)if(GroupOf(x)==g)return x;return Order[0];}
struct Rule {
    bool enabled=true, repeat=false;
    int threshold=1, priority=50, volume=100;
    double delay=0, cooldown=0;
    std::string sound, text;
};
// Combo 10+ repeats: at most this often, seconds. 5 minutes unless the player
// changes it (T-670); every event's cooldown stops at the maximum.
inline constexpr double kCOMBO10_GAP=300, kCOMBO10_MIN_GAP=30, kMAX_COOLDOWN=600;
// The defaults are the owner's saved Custom preset (T-670,
// tools/tests/AnnouncerOwnerPreset.inc), Master on. The templates keep their own
// filters: Preset(). The voices are not here: they are local (DefaultMapping).
struct Config {
    bool enabled=true, local=true, otherHumans=false, ai=false, friendly=false, enemy=true;
    bool humanShips=true;
    bool humanTargets=true, aiTargets=true, mute=false, hud=false, trace=false;
    bool ownedAI=false, ownedTargets=true;
    bool firstEligible=false,armedCombat=true;
    bool indirect=true;
    // combat, service, pilots, buildings, extractor, other: each its own switch.
    bool targets[hitmarker::kTARGET_COUNT]={true,true,false,false,false,false};
    bool fromFirst=false, overlap=false, suppressLower=true, clearOnDeath=true,ordered=true;
    bool resetOnDeath=true, resetOnTeam=true;
    int volume=75, capacity=16, policy=Queue, preset=3;
    double window=3, gap=2, maxWait=5, idle=0, repeatGap=2;
    std::array<Rule,EventCount> rules;
    Config() {
        // The spree starts at 10 kills (combo 3+ voice) and tops at 90+
        // (combo 10+, repeating); Shutdown ends a spree, so it needs 10 too.
        const int thresholds[EventCount]={1,2,3,4,5, 1,3,10,1,1,1, 10,20,30,40,50,60,75,90, 1,1,1,1,3,1};
        for(int e=0;e<EventCount;++e) {
            rules[e].threshold=thresholds[e]; rules[e].text=Names[e];
            rules[e].priority=e>=Double && e<=Ultra ? 70+(e-Double)*4 : 40;
        }
        rules[Shutdown].priority=95;
        for(int e=Combo3;e<=Combo10;++e)rules[e].priority=63+e-Combo3;
        rules[Sniped].priority=85;rules[Win].priority=rules[Lose].priority=100;
        rules[Ace].priority=96;rules[LastAlive].priority=95;
        // Above Death (40): the same instant's plain Death line is coalesced away.
        rules[Humiliation].priority=90;
        rules[Combo10].repeat=true;rules[Combo10].cooldown=kCOMBO10_GAP;
        // Teamkiller and Suicide speak by default (T-649); a plain death does not.
        rules[Death].enabled=false;
    }
};
inline Config Preset(int which) {
    Config c; c.preset=which;
    // What Competitive PvP always was: whatever the defaults are, a template
    // keeps its filters and starts OFF.
    c.enabled=false;c.volume=70;c.humanShips=false;c.aiTargets=false;c.ownedTargets=false;
    c.targets[hitmarker::kSERVICE]=false;c.targets[hitmarker::kPILOT]=true;
    if(which==1) {c.humanTargets=false;c.aiTargets=true;c.trace=true;c.firstEligible=true;}
    if(which==2) {c.otherHumans=c.ai=c.aiTargets=c.ownedAI=c.ownedTargets=true; for(bool &b:c.targets)b=true;}
    return c;
}
inline bool SafeSound(const std::string &name) {
    if(name.empty() || name.size()>180 || name.size()<5 || name.substr(name.size()-4)!=".wav") return false;
    return name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-. ")==std::string::npos &&
        name.find("..") == std::string::npos;
}
inline int EventOf(const std::string &name) {for(int i=0;i<EventCount;++i)if(name==Names[i])return i;return -1;}

// The settings panel's rows: the Targets page has the most (13 switches),
// and every row gets a help line under them.
inline constexpr int kPANEL_ROWS = 14, kPANEL_ROW_PITCH = 14;

// Keys shared by persistence and the editable UI. Defaults are read from Config.
// help: the panel's one-line description of the picked row (what it does and
// whose kills or deaths it counts), so every switch is explained in the game.
struct Field {const char *key,*label; int section; double low,high,step; const char *help;};
inline constexpr Field Fields[]={
    {"enabled","Master enabled",0,0,1,1,"Master switch: Off silences every voice and stops all counting; On counts the sources and targets below."},
    {"volume","Master volume %",0,0,100,5,"Loudness of every announced voice as a share of the game's own interface loudness."},
    {"humanShips","Human kills count ships",0,0,1,1,"On: a human losing a craft counts as a death (multi/spree/death); Off: only a pilot on foot does."},
    {"mute","Track silently",0,0,1,1,"Keeps counting and queueing but plays no sound: for checking HUD text or a voice mapping."},
    {"hud","Event text",0,0,1,1,"Also prints each event's text in the game's message box."},
    {"ownedAI","Human-team AI sources",0,0,1,1,"Kills by AI units of a human player's team count as that human's source."},
    {"ownedTargets","Human-team AI / empty targets",0,0,1,1,"AI units and empty craft of a human team count as valid targets for a human source."},
    {"firstEligible","First Blood uses enabled sources",0,0,1,1,"On: the first eligible kill speaks; excluded AI battles cannot consume it. Off: first death of the match (competitive)."},
    {"local","Local human source",1,0,1,1,"Your own kills are announced."},
    {"otherHumans","Other human sources",1,0,1,1,"Kills by other human players on your screen are announced."},
    {"ai","AI sources",1,0,1,1,"Kills by AI units that have no human player are announced."},
    {"friendly","Other friendly sources",1,0,1,1,"Other friendly attackers' kills; your own kills use Local human source. This does not select friendly victims."},
    {"enemy","Enemy sources",1,0,1,1,"An enemy source's kills are announced (the usual competitive setting)."},
    {"humanTargets","Human pilot deaths",1,0,1,1,"A human player's death is a valid target; Off means no human death is ever announced."},
    {"aiTargets","AI / unit targets",1,0,1,1,"AI units, buildings and extractors are valid targets; Off leaves only human deaths."},
    {"combat","Combat targets",1,0,1,1,"Combat craft; with Armed targets On, also offensively armed support and gun towers. Pilots keep their own switch."},
    {"service","Service targets",1,0,1,1,"Scavengers, constructors, recycler vehicles, comm vehicles and tugs."},
    {"pilots","Pilot targets",1,0,1,1,"Pilots on foot: a snipe or a kill after they bail out."},
    {"buildings","Building targets",1,0,1,1,"Deployed structures: factories, recyclers, bunkers, towers, plants, armories."},
    {"extractors","Extractor units",1,0,1,1,"The Scion Extractor (CLASS_EXTRACTOR) scrap maker, its own switch apart from buildings and other units."},
    {"other","Other targets",1,0,1,1,"Everything else damageable: scrap, nav beacons and unknown classes. Off by default."},
    {"armedCombat","Armed targets also count as combat",1,0,1,1,"With Combat On: offensive gun, cannon, rocket or mortar weapons qualify armed support and gun towers; pilots keep their own filter."},
    {"window","Multi window sec",2,0.5,15,0.5,"Kills closer together than this chain into the multi-kill group: Double, Triple, Quadra and Penta."},
    {"fromFirst","Window from first",2,0,1,1,"On: the multi window starts at the first kill of a chain; Off: each kill restarts it."},
    {"gap","Voice gap sec",2,0,15,0.25,"Minimum seconds between two voices; anything queued waits for the gap."},
    {"maxWait","Queue expiry sec",2,0,15,0.5,"A queued voice older than this is dropped; ordered kill tiers and snipes are kept."},
    {"capacity","Queue capacity",2,1,32,1,"How many voices may wait at once before the lowest is dropped."},
    {"policy","Queue / Interrupt / Replace / Drop",2,0,3,1,"Queue waits; Interrupt lets a higher priority cut in; Replace drops the queue; Drop skips while a voice plays."},
    {"ordered","Speak kill tiers in order",2,0,1,1,"Speak First Blood, Double, Triple and the rest in order, never letting a later tier overtake."},
    {"repeatGap","Identical gap sec",2,0,30,0.5,"Minimum seconds before the same event may speak again."},
    {"suppressLower","Coalesce lower tiers",2,0,1,1,"A higher tier in the same instant cancels the lower tiers from the same player."},
    {"overlap","Allow voice overlap",6,0,1,1,"Let a new voice start while another one still plays."},
    {"indirect","Mines / bomber / tower owner series",6,0,1,1,"Kills by your mines, bomber and gun towers advance your own series. Mines require a known native owner; bomber and towers use their team's human commander. Off keeps each source's series separate."},
    {"clearOnDeath","Clear queue on death",6,0,1,1,"Your death clears the voices still waiting."},
    {"resetOnDeath","Reset spree on death",6,0,1,1,"A player's multi and spree counters go back to zero when they die."},
    {"resetOnTeam","Reset on team change",6,0,1,1,"Counters reset when the player changes team."},
    {"idle","Spree idle reset sec (0 off)",6,0,600,5,"Seconds without a kill after which the spree counter resets; 0 never."},
    {"trace","Bounded decision trace",5,0,1,1,"Write each decision and playback to VRV.log (bounded, for diagnosis)."},
};
inline double Number(Config &c,const std::string &key,double value=0,bool put=false) {
#define VRV_ANN_FIELD(x) if(key==#x){if(put)c.x=static_cast<decltype(c.x)>(value);return static_cast<double>(c.x);}
    VRV_ANN_FIELD(enabled) VRV_ANN_FIELD(volume) VRV_ANN_FIELD(mute) VRV_ANN_FIELD(hud)
    VRV_ANN_FIELD(ownedAI) VRV_ANN_FIELD(ownedTargets)
    VRV_ANN_FIELD(firstEligible) VRV_ANN_FIELD(armedCombat)
    VRV_ANN_FIELD(indirect)
    VRV_ANN_FIELD(local) VRV_ANN_FIELD(otherHumans) VRV_ANN_FIELD(ai) VRV_ANN_FIELD(friendly) VRV_ANN_FIELD(enemy)
    VRV_ANN_FIELD(humanShips) VRV_ANN_FIELD(humanTargets) VRV_ANN_FIELD(aiTargets) VRV_ANN_FIELD(window) VRV_ANN_FIELD(fromFirst)
    VRV_ANN_FIELD(gap) VRV_ANN_FIELD(maxWait) VRV_ANN_FIELD(capacity) VRV_ANN_FIELD(policy)
    VRV_ANN_FIELD(ordered) VRV_ANN_FIELD(repeatGap) VRV_ANN_FIELD(suppressLower) VRV_ANN_FIELD(overlap) VRV_ANN_FIELD(clearOnDeath)
    VRV_ANN_FIELD(resetOnDeath) VRV_ANN_FIELD(resetOnTeam) VRV_ANN_FIELD(idle) VRV_ANN_FIELD(trace)
#undef VRV_ANN_FIELD
    const char *targets[]={"combat","service","pilots","buildings","extractors","other"};
    for(int i=0;i<hitmarker::kTARGET_COUNT;++i) if(key==targets[i]) {if(put)c.targets[i]=value!=0;return c.targets[i]?1:0;}
    return 0;
}
// An editor row that holds a number: it also gets the -100..+100 buttons.
// Switches, choices (policy, preset, event, group, sound) and actions do not.
inline bool NumberRow(const std::string &key,double high) {
    if(high<=1 || key=="policy")return false;
    if(key.rfind("r.",0)==0)return key!="r.enabled" && key!="r.repeat";
    for(const Field &f:Fields)if(key==f.key)return true;
    return false;
}
inline constexpr const char *kSETTINGS_HEADER="VRV-ANNOUNCER 3";
inline std::string Save(Config c) {
    std::ostringstream out;out<<kSETTINGS_HEADER<<'\n';
    for(const Field &f:Fields)out<<f.key<<'='<<Number(c,f.key)<<'\n';
    out<<"preset="<<c.preset<<'\n';
    for(int i=0;i<EventCount;++i) {
        const Rule &r=c.rules[i];const std::string prefix=std::string(Names[i])+".";
        out<<prefix<<"enabled="<<r.enabled<<'\n'<<prefix<<"threshold="<<r.threshold<<'\n'
           <<prefix<<"priority="<<r.priority<<'\n'<<prefix<<"volume="<<r.volume<<'\n'
           <<prefix<<"delay="<<r.delay<<'\n'<<prefix<<"cooldown="<<r.cooldown<<'\n'
           <<prefix<<"repeat="<<r.repeat<<'\n'<<prefix<<"sound="<<r.sound<<'\n'<<prefix<<"text="<<r.text<<'\n';
    }return out.str();
}
inline bool Load(const std::string &text,Config &result) {
    if(text.size()>65536)return false;
    std::istringstream in(text);std::string line;
    if(!std::getline(in,line))return false;
    if(!line.empty() && line.back()=='\r')line.pop_back();
    const int version=line=="VRV-ANNOUNCER 1"?1:line=="VRV-ANNOUNCER 2"?2:line==kSETTINGS_HEADER?3:0;
    if(!version)return false;
    // What an older file does not hold reads as the defaults of its day.
    Config c=version<3?Preset(0):Config();
    while(std::getline(in,line)) {
        if(!line.empty() && line.back()=='\r')line.pop_back();
        const auto p=line.find('=');if(p==std::string::npos)continue;
        const std::string key=line.substr(0,p),v=line.substr(p+1);
        if(key=="preset") {try{c.preset=std::clamp(std::stoi(v),0,3);}catch(...){return false;}continue;}
        bool field=false;
        for(const Field &f:Fields)if(key==f.key) {
            try{size_t end=0;const double n=std::stod(v,&end);if(end!=v.size() || !std::isfinite(n))return false;
                Number(c,key,std::clamp(n,f.low,f.high),true);}catch(...){return false;}field=true;break;
        }
        if(field)continue;
        const auto dot=key.find('.');if(dot==std::string::npos)continue;
        const int e=EventOf(key.substr(0,dot));if(e<0)continue;
        Rule &r=c.rules[e];const std::string name=key.substr(dot+1);
        if(name=="sound"){if(!v.empty() && !audio::SafeSelection(v))return false;r.sound=v;continue;}
        if(name=="text"){if(v.size()>80 || v.find_first_of("\"\\\t")!=std::string::npos)return false;r.text=v;continue;}
        try{size_t end=0;double n=std::stod(v,&end);if(end!=v.size() || !std::isfinite(n))return false;
            if(name=="enabled")r.enabled=n!=0;
            else if(name=="threshold")r.threshold=static_cast<int>(std::clamp(n,1.,1000.));
            else if(name=="priority")r.priority=static_cast<int>(std::clamp(n,0.,100.));
            else if(name=="volume")r.volume=static_cast<int>(std::clamp(n,0.,100.));
            else if(name=="delay")r.delay=std::clamp(n,0.,15.);
            else if(name=="cooldown")r.cooldown=std::clamp(n,e==Combo10?kCOMBO10_MIN_GAP:0.,kMAX_COOLDOWN);
            else if(name=="repeat")r.repeat=n!=0;
        }catch(...){return false;}
    }
    // Version-1 solo/custom profiles predate source-scoped First Blood.
    // Preserve global competitive semantics; solo target-only setups use the
    // configured listener's first eligible kill unless explicitly overridden.
    if(text.find("\nfirstEligible=")==std::string::npos)c.firstEligible=c.aiTargets&&!c.humanTargets;
    // Version 1 counted its combo tiers from 3 to 10 kills and Shutdown from
    // a 3-kill spree, with Teamkill and Suicide Off. A value still at that
    // old default moves to the new one; Teamkiller and Suicide turn On.
    if(version==1) {
        const Config fresh;
        for(int e=Combo3;e<=Combo10;++e)if(c.rules[e].threshold==3+(e-Combo3))c.rules[e].threshold=fresh.rules[e].threshold;
        if(c.rules[Shutdown].threshold==3)c.rules[Shutdown].threshold=fresh.rules[Shutdown].threshold;
        c.rules[Teamkill].enabled=c.rules[Suicide].enabled=true;
    }
    // Before version 3 Combo 10+ repeated every 30 s by default and every 120 s at
    // the slowest: a value at either moves to the new gap, one between them stays.
    if(version<3 && (c.rules[Combo10].cooldown==30 || c.rules[Combo10].cooldown==120))c.rules[Combo10].cooldown=kCOMBO10_GAP;
    result=c;return true;
}
using Actor=combat::Actor;
using Kill=combat::Kill;
// Humiliation: the local player's craft or pilot lost to an opposing human
// player (PvP; credited mines and towers included), or to no attacker at all
// (lava, map damage: the Killfeed's "Environment" rule, no killer identity).
// Own weapons, the local player's own craft and allies do not humiliate.
// A lost match is the separate Lose event.
inline bool Humiliating(const Kill&k) {
    return k.victim.local && !k.bailed && !k.suicide && !k.allied && !k.killer.local && (k.killer.human || !k.killer.id);
}
// One incident speaks once: a craft burnt in lava and its ejected pilot dying
// in the same lava moments later are one Humiliation.
inline constexpr double kHUMILIATION_WINDOW = 8;
inline bool SourceAllowed(const Config&c,const Actor&a){return a.id && (a.human?(a.local?c.local:c.otherHumans):(a.owned?c.ownedAI:c.ai)) &&
    (a.local || (a.friendly?c.friendly:c.enemy));}
inline bool TargetAllowed(const Config&c,const Kill&k){if(k.victim.human)return k.humanDeath&&c.humanTargets;
    if(!c.aiTargets || (k.victim.owned&&!c.ownedTargets) || k.target<0 || k.target>=hitmarker::kTARGET_COUNT)return false;
    return c.targets[k.target] || (c.armedCombat&&c.targets[hitmarker::kCOMBAT]&&k.armed&&k.target!=hitmarker::kPILOT);}
inline const char* TargetBlock(const Config&c,const Kill&k){
    if(k.victim.human)return c.humanTargets?"human pilot death is not confirmed":"Human pilot deaths are Off";
    if(!c.aiTargets)return "AI / unit targets are Off";
    if(k.victim.owned&&!c.ownedTargets)return "Human-team AI / empty targets are Off (General)";
    static const char*const labels[]={"Combat targets are Off","Service targets are Off","Pilot targets are Off","Building targets are Off","Extractor targets are Off","Other targets are Off"};
    return k.target>=0&&k.target<hitmarker::kTARGET_COUNT?labels[k.target]:"unknown target type";
}
struct Counts {int multi=0,spree=0,team=0;double first=-1,last=-1;uint64_t lastKiller=0;};
struct Pending {Event event=FirstBlood;uint64_t actor=0;double at=0,due=0;int priority=0;};
inline bool Valid(const Pending&p) {return p.event>=FirstBlood && p.event<EventCount && std::isfinite(p.at) && std::isfinite(p.due) && p.at>=0 && p.due>=p.at && p.priority>=0 && p.priority<=100;}
struct Decision {bool accepted=false;const char *reason="off";int multi=0,spree=0;};
struct Tracker {
    std::map<uint64_t,Counts> actors;
    std::map<std::pair<uint64_t,uint64_t>,int> pairs;
    std::array<uint64_t,512> seen{};size_t seenCursor=0;
    bool firstBlood=false;
    std::vector<Pending> generated;
    uint64_t humiliatedLife=0;double humiliatedAt=-1;
    void Reset(){*this=Tracker();}
    // Every confirmed loss of the local craft or pilot, independent of the
    // "Human kills count ships" counting policy: at the death callback the
    // engine no longer reports a dying hull as a craft (T-635/T-641), and a
    // pilot burning on foot is the very case Humiliation is for.
    bool Humiliated(const Config &c,const Kill &event) {
        if(!c.enabled || !c.rules[Humiliation].enabled)return false;
        const Kill k=combat::WithCredit(event,c.indirect);
        if(!k.confirmed || !k.lifetime || !std::isfinite(k.time) || k.time<0 || !Humiliating(k))return false;
        if(k.lifetime==humiliatedLife)return false;
        if(humiliatedAt>=0 && k.time>=humiliatedAt && k.time-humiliatedAt<kHUMILIATION_WINDOW)return false;
        humiliatedLife=k.lifetime;humiliatedAt=k.time;return true;
    }
    void Emit(const Config &c,Event e,uint64_t actor,double at) {
        const Rule &r=c.rules[e];if(r.enabled)generated.push_back({e,actor,at,at+r.delay,r.priority});
    }
    Decision Observe(const Config &c,const Kill &event) {
        const Kill k=combat::WithCredit(event,c.indirect);
        generated.clear();Decision d;
        if(!c.enabled)return d;
        d.reason="unconfirmed";
        if(!k.confirmed || !k.lifetime || !std::isfinite(k.time) || k.time<0)return d;
        d.reason="duplicate";
        if(std::find(seen.begin(),seen.end(),k.lifetime)!=seen.end())return d;
        seen[seenCursor++ % seen.size()]=k.lifetime;
        // Death/reset state applies even when its killer is filtered out.
        const auto oldVictim=actors.find(k.victim.id);
        const int victimSpree=oldVictim==actors.end()?0:oldVictim->second.spree;
        if((!k.victim.human || k.humanDeath) && k.victim.id) {
            auto it=actors.find(k.victim.id);
            if(it!=actors.end()) {if(c.resetOnDeath){it->second.spree=0;it->second.multi=0;}it->second.lastKiller=k.killer.id;}
            else if(k.victim.human && actors.size()<256)actors[k.victim.id].lastKiller=k.killer.id;
            if(k.victim.local)Emit(c,k.suicide?Suicide:Death,k.victim.id,k.time);
        }
        const bool validTarget=TargetAllowed(c,k),sourceAllowed=SourceAllowed(c,k.killer);
        const bool first=validTarget && !k.suicide && k.hostile && (k.killer.human || k.killer.id) && !firstBlood && (!c.firstEligible||sourceAllowed);
        if(first)firstBlood=true;
        d.reason="source";
        if(!sourceAllowed)return d;
        d.reason="suicide/teamkill";
        if(k.suicide || k.allied) {if(k.allied)Emit(c,Teamkill,k.killer.id,k.time);return d;}
        d.reason="unverified relationship";if(!k.hostile)return d;
        d.reason="target";
        if(!validTarget)return d;
        if(actors.size()>=256 && !actors.count(k.killer.id)){d.reason="actor capacity";return d;}
        Counts &a=actors[k.killer.id];
        if((a.team && a.team!=k.killer.team && c.resetOnTeam) || (a.last>=0 && k.time<a.last))a=Counts();
        if(c.idle>0 && a.last>=0 && k.time-a.last>c.idle)a.spree=0;
        const double base=c.fromFirst?a.first:a.last;
        if(base<0 || k.time-base>c.window){a.multi=0;a.first=k.time;}
        a.multi=(std::min)(a.multi+1,1000000);a.spree=(std::min)(a.spree+1,1000000);a.last=k.time;a.team=k.killer.team;
        d={true,"accepted",a.multi,a.spree};
        if(first)Emit(c,FirstBlood,k.killer.id,k.time);
        if(k.sniped)Emit(c,Sniped,k.killer.id,k.time);
        // Combo 10+ repeats on every later kill; the voice cooldown bounds it.
        // Old settings files may still say repeat=0, so that flag must not mute it.
        for(int e=Combo3;e<=Combo10;++e)if(a.spree==c.rules[e].threshold || ((e==Combo10 || c.rules[e].repeat) && a.spree>c.rules[e].threshold))Emit(c,static_cast<Event>(e),k.killer.id,k.time);
        for(int e=Double;e<=Ultra;++e) if(a.multi==c.rules[e].threshold || (c.rules[e].repeat && a.multi>c.rules[e].threshold))Emit(c,static_cast<Event>(e),k.killer.id,k.time);
        if(k.victim.id) {
            auto v=actors.find(k.victim.id);
            (void)v;
            if(victimSpree>=c.rules[Shutdown].threshold)Emit(c,Shutdown,k.killer.id,k.time);
            if(a.lastKiller==k.victim.id){Emit(c,Revenge,k.killer.id,k.time);a.lastKiller=0;}
            const auto pair=std::make_pair(k.killer.id,k.victim.id);
            if(pairs.size()<1024 || pairs.count(pair)) {
                int &n=pairs[pair];n=(std::min)(n+1,1000000);
                const int threshold=c.rules[Domination].threshold;
                if(n==threshold || (c.rules[Domination].repeat && n>threshold && n%threshold==0))Emit(c,Domination,k.killer.id,k.time);
                pairs.erase(std::make_pair(k.victim.id,k.killer.id));
            }
        }
        return d;
    }
};
// Human ship participation is separate from pilot-death multi/spree counters.
// Only observed ship destruction removes a participant; a respawned pilot does not.
struct ShipRoster {
    struct Ship {Actor actor;int handle=0,deadHandle=0;bool known=false,alive=false;};
    std::map<uint64_t,Ship> ships;
    std::map<uint64_t,std::vector<uint64_t>> defeated;
    std::map<uint64_t,bool> ace;
    bool solo=false,complete=true;
    void Register(const Actor&a,int handle,bool alive) {
        if(!a.human || !a.id || !handle || ships.size()>=32&&!ships.count(a.id))return;
        auto&ship=ships[a.id];ship.actor=a;
        if(alive && (handle!=ship.handle || !ship.alive)) {
            ship.handle=handle;ship.known=ship.alive=true;ship.deadHandle=0;
            defeated[a.id].clear();ace[a.id]=false;
            for(auto&entry:defeated)entry.second.erase(std::remove(entry.second.begin(),entry.second.end(),a.id),entry.second.end());
        }
        int friends=0;for(const auto&entry:ships)if(entry.second.actor.friendly && entry.second.alive)++friends;
        if(friends>1)solo=false;
    }
    std::vector<Event> Destroy(const Config&c,const Actor&killer,const Actor&victim,int handle,bool hostile) {
        std::vector<Event> result;
        if(!victim.human || !victim.id || !handle || (ships.size()>=32 && !ships.count(victim.id)))return result;
        Register(victim,handle,false);auto&dead=ships[victim.id];
        if(dead.deadHandle==handle)return result;
        dead.handle=dead.deadHandle=handle;dead.known=true;dead.alive=false;defeated[victim.id].clear();ace[victim.id]=false;
        if(!complete)return result;
        if(c.local && killer.human && killer.local && killer.id && hostile) {
            auto&kills=defeated[killer.id];if(std::find(kills.begin(),kills.end(),victim.id)==kills.end())kills.push_back(victim.id);
            int enemies=0;bool all=true;
            for(const auto&entry:ships)if(!entry.second.actor.friendly) {
                ++enemies;all=all && entry.second.known && !entry.second.alive && std::find(kills.begin(),kills.end(),entry.first)!=kills.end();
            }
            if(all && enemies>=c.rules[Ace].threshold && !ace[killer.id]){result.push_back(Ace);ace[killer.id]=true;}
        }
        int friends=0;bool localAlive=false,othersDead=true;
        for(const auto&entry:ships)if(entry.second.actor.friendly) {
            ++friends;if(entry.second.actor.local)localAlive=entry.second.known&&entry.second.alive;
            else othersDead=othersDead && entry.second.known && !entry.second.alive;
        }
        if(victim.friendly && friends>=(std::max)(2,c.rules[LastAlive].threshold) && localAlive && othersDead && !solo){result.push_back(LastAlive);solo=true;}
        return result;
    }
};
inline bool KillMilestone(Event e) {
    return e==FirstBlood || (e>=Double && e<=Ultra) || (e>=Combo3 && e<=Combo10);
}
// Speech kept for the next voice even when it arrives with other events: the
// ordered kill tiers, and every snipe. Each snipe is a separate kill word of
// its own, so it is never coalesced into another snipe, silenced by the
// identical-line gap or expired while the queue waits for a voice.
inline bool KeptSpeech(const Config&c,Event e) {return (c.ordered && KillMilestone(e)) || e==Sniped;}
inline double VoiceCooldown(const Config&c,Event e) {if(e==Sniped)return 0;return (std::max)(c.repeatGap,e==Combo10?(std::max)(kCOMBO10_MIN_GAP,c.rules[e].cooldown):c.rules[e].cooldown);}
inline int SpeechGroup(Event e) {
    if(e==FirstBlood)return 0;
    if(e>=Double && e<=Ultra)return 1;
    if(e>=Combo3 && e<=Combo10)return 3;
    return 2;
}
inline bool EarlierSpeech(const Pending&a,const Pending&b) {
    const int ag=SpeechGroup(a.event),bg=SpeechGroup(b.event);if(ag!=bg)return ag<bg;
    if(ag==2 && a.priority!=b.priority)return a.priority>b.priority;
    if(a.at!=b.at)return a.at<b.at;
    return a.event<b.event;
}
struct Arbiter {
    std::vector<Pending> queue;
    std::array<double,EventCount> last;
    double lastStart=-1e9;int activePriority=-1;bool activeMilestone=false;
    Arbiter(){last.fill(-1e9);}
    void Reset(){*this=Arbiter();}
    void DropUnprotected(const Config&c) {
        queue.erase(std::remove_if(queue.begin(),queue.end(),[&](const Pending&p){return !KeptSpeech(c,p.event);}),queue.end());
    }
    void Push(const Config &c,Pending p) {
        if(!Valid(p) || !c.rules[p.event].enabled)return;
        if(p.event==Combo10) {
            if(p.at-last[Combo10]<VoiceCooldown(c,Combo10))return;
            for(const auto&q:queue)if(q.event==Combo10 && q.actor==p.actor)return;
        }
        if(c.suppressLower && !KeptSpeech(c,p.event)) {
            for(const Pending&q:queue)if(!KeptSpeech(c,q.event) && q.actor==p.actor && q.priority>p.priority && q.at>=p.at)return;
            queue.erase(std::remove_if(queue.begin(),queue.end(),[&](const Pending&q){return !KeptSpeech(c,q.event) && q.actor==p.actor && q.priority<=p.priority && q.at<=p.at;}),queue.end());
        }
        // A snipe is a new kill even while an earlier one waits: only the
        // same instant is a duplicate.
        for(const Pending&q:queue)if(q.event==p.event && q.actor==p.actor && (!KeptSpeech(c,p.event) || q.at==p.at))return;
        if(c.policy==Replace)DropUnprotected(c);
        if(queue.size()>=static_cast<size_t>(std::clamp(c.capacity,1,32))) {
            if(c.ordered) {
                auto worst=std::max_element(queue.begin(),queue.end(),EarlierSpeech);
                if(worst==queue.end() || !EarlierSpeech(p,*worst))return;
                if(KeptSpeech(c,worst->event) && !KeptSpeech(c,p.event))return;
                queue.erase(worst);
            }else {
                auto low=std::min_element(queue.begin(),queue.end(),[](const Pending&a,const Pending&b){return a.priority<b.priority;});
                if(low==queue.end() || low->priority>=p.priority)return;
                queue.erase(low);
            }
        }
        queue.push_back(p);
    }
    // Kill tiers retain source order and survive waiting for real audio completion.
    bool Next(const Config &c,double now,bool playing,Pending &out,bool &stop) {
        stop=false;if(!std::isfinite(now))return false;
        queue.erase(std::remove_if(queue.begin(),queue.end(),[&](const Pending&p){return !Valid(p) || now<p.at || !KeptSpeech(c,p.event) && now-p.at>c.maxWait || !c.rules[p.event].enabled;}),queue.end());
        if(c.policy==Drop && (playing || now-lastStart<c.gap)){DropUnprotected(c);return false;}
        if(now-lastStart<c.gap)return false;
        auto best=queue.end();
        for(auto it=queue.begin();it!=queue.end();++it) {
            if(!c.ordered && (it->due>now || now-last[it->event]<VoiceCooldown(c,it->event)))continue;
            if(best==queue.end() || (c.ordered?EarlierSpeech(*it,*best):it->priority>best->priority || it->priority==best->priority && it->at<best->at))best=it;
        }
        if(best==queue.end())return false;
        if(best->due>now || now-last[best->event]<VoiceCooldown(c,best->event))return false;
        if(playing && c.ordered && (activeMilestone || KillMilestone(best->event)))return false;
        if(playing && !c.overlap) {
            if(c.policy==Drop){queue.erase(best);return false;}
            if(c.policy!=Interrupt || best->priority<=activePriority)return false;
            stop=true;
        }
        out=*best;queue.erase(best);last[out.event]=lastStart=now;activePriority=out.priority;activeMilestone=KillMilestone(out.event);return true;
    }
};
} }
