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
#include "LocalSoundPool.h"

namespace vrv { namespace announcer {
enum Event { FirstBlood, Double, Triple, Multi, Ultra, Monster, Spree, Rampage,
    Unstoppable, MonsterSpree, Godlike, Revenge, Domination, Shutdown, Death, Teamkill, Suicide, Combo3, Combo4, Combo5, Combo6, Combo7, Combo8, Combo9, Combo10, Sniped, Win, Lose, Ace, LastAlive, EventCount };
inline constexpr const char *Names[EventCount] = {"firstblood","double","triple","multi","ultra","monster",
    "spree","rampage","unstoppable","monster_spree","godlike","revenge","domination","shutdown","death","teamkill","suicide","combo3","combo4","combo5","combo6","combo7","combo8","combo9","combo10","sniped","win","lose","ace","last_alive"};
enum Policy { Queue, Interrupt, Replace, Drop };
inline constexpr const char *PolicyNames[]={"Queue","Interrupt","Replace","Drop"};
inline constexpr const char *PresetNames[]={"Competitive PvP","Solo testing","All events / Chaos","Custom"};
inline constexpr const char *EventLabels[EventCount]={"First Blood","Double Kill","Triple Kill","Multi Kill","Ultra Kill","Monster Kill",
    "Killing Spree","Rampage","Unstoppable","Monster Spree","Godlike","Revenge","Domination","Shutdown","Player Death","Team Kill","Suicide","Combo 3+","Combo 4+","Combo 5+","Combo 6+","Combo 7+","Combo 8+","Combo 9+","Combo 10+","Sniped","Victory","Defeat","Ace","Last player alive"};
struct Rule {
    bool enabled=true, repeat=false;
    int threshold=1, priority=50, volume=100;
    double delay=0, cooldown=0;
    std::string sound, text;
};
struct Config {
    bool enabled=false, local=true, otherHumans=false, ai=false, friendly=false, enemy=true;
    bool humanShips=false;
    bool humanTargets=true, aiTargets=false, mute=false, hud=false, trace=false;
    bool ownedAI=false, ownedTargets=false;
    bool targets[hitmarker::kTARGET_COUNT]={true,false,true,false,false};
    bool fromFirst=false, overlap=false, suppressLower=true, clearOnDeath=true;
    bool resetOnDeath=true, resetOnTeam=true;
    int volume=70, capacity=8, policy=Queue, preset=0;
    double window=3, gap=2, maxWait=5, idle=0, repeatGap=2;
    std::array<Rule,EventCount> rules;
    Config() {
        const int thresholds[EventCount]={1,2,3,4,5,6,3,5,7,9,10,1,3,3,1,1,1,3,4,5,6,7,8,9,10,1,1,1,1,1};
        for(int e=0;e<EventCount;++e) {
            rules[e].threshold=thresholds[e]; rules[e].text=Names[e];
            rules[e].priority=e>=Double && e<=Monster ? 70+(e-Double)*4 : e>=Spree && e<=Godlike ? 50+(e-Spree)*3 : 40;
        }
        rules[Shutdown].priority=95;
        for(int e=Combo3;e<=Combo10;++e)rules[e].priority=63+e-Combo3;
        rules[Sniped].priority=85;rules[Win].priority=rules[Lose].priority=100;
        rules[Ace].priority=96;rules[LastAlive].priority=95;rules[LastAlive].threshold=3;
        rules[Death].enabled=rules[Teamkill].enabled=rules[Suicide].enabled=false;
    }
};
inline Config Preset(int which) {
    Config c; c.preset=which;
    if(which==1) {c.humanTargets=false;c.aiTargets=true;c.trace=true;}
    if(which==2) {c.otherHumans=c.ai=c.aiTargets=c.ownedAI=c.ownedTargets=true; for(bool &b:c.targets)b=true;}
    return c; // All templates remain OFF until explicitly enabled.
}
inline bool SafeSound(const std::string &name) {
    if(name.empty() || name.size()>180 || name.size()<5 || name.substr(name.size()-4)!=".wav") return false;
    return name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-. ")==std::string::npos &&
        name.find("..") == std::string::npos;
}
inline int EventOf(const std::string &name) {for(int i=0;i<EventCount;++i)if(name==Names[i])return i;return -1;}

// Keys shared by persistence and the editable UI. Defaults are read from Config.
struct Field {const char *key,*label; int section; double low,high,step;};
inline constexpr Field Fields[]={
    {"enabled","Master enabled",0,0,1,1},{"volume","Master volume %",0,0,100,5},
    {"humanShips","Human kills count ships",0,0,1,1},{"mute","Track silently",0,0,1,1},{"hud","Event text",0,0,1,1},
    {"ownedAI","Human-team AI sources",0,0,1,1},{"ownedTargets","Human-team AI / empty targets",0,0,1,1},
    {"local","Local human source",1,0,1,1},{"otherHumans","Other human sources",1,0,1,1},
    {"ai","AI sources",1,0,1,1},{"friendly","Friendly sources",1,0,1,1},{"enemy","Enemy sources",1,0,1,1},
    {"humanTargets","Human pilot deaths",1,0,1,1},{"aiTargets","AI / unit targets",1,0,1,1},
    {"combat","Combat targets",1,0,1,1},{"service","Service targets",1,0,1,1},{"pilots","Pilot targets",1,0,1,1},
    {"buildings","Building targets",1,0,1,1},{"other","Other targets",1,0,1,1},
    {"window","Multi window sec",2,0.5,15,0.5},{"fromFirst","Window from first",2,0,1,1},
    {"gap","Voice gap sec",2,0,15,0.25},{"maxWait","Queue expiry sec",2,0,15,0.5},
    {"capacity","Queue capacity",2,1,32,1},{"policy","Queue / Interrupt / Replace / Drop",2,0,3,1},
    {"repeatGap","Identical gap sec",2,0,30,0.5},{"suppressLower","Coalesce lower tiers",2,0,1,1},
    {"overlap","Allow voice overlap",6,0,1,1},{"clearOnDeath","Clear queue on death",6,0,1,1},
    {"resetOnDeath","Reset spree on death",6,0,1,1},{"resetOnTeam","Reset on team change",6,0,1,1},
    {"idle","Spree idle reset sec (0 off)",6,0,600,5},
    {"trace","Bounded decision trace",5,0,1,1},
};
inline double Number(Config &c,const std::string &key,double value=0,bool put=false) {
#define VRV_ANN_FIELD(x) if(key==#x){if(put)c.x=static_cast<decltype(c.x)>(value);return static_cast<double>(c.x);}
    VRV_ANN_FIELD(enabled) VRV_ANN_FIELD(volume) VRV_ANN_FIELD(mute) VRV_ANN_FIELD(hud)
    VRV_ANN_FIELD(ownedAI) VRV_ANN_FIELD(ownedTargets)
    VRV_ANN_FIELD(local) VRV_ANN_FIELD(otherHumans) VRV_ANN_FIELD(ai) VRV_ANN_FIELD(friendly) VRV_ANN_FIELD(enemy)
    VRV_ANN_FIELD(humanShips) VRV_ANN_FIELD(humanTargets) VRV_ANN_FIELD(aiTargets) VRV_ANN_FIELD(window) VRV_ANN_FIELD(fromFirst)
    VRV_ANN_FIELD(gap) VRV_ANN_FIELD(maxWait) VRV_ANN_FIELD(capacity) VRV_ANN_FIELD(policy)
    VRV_ANN_FIELD(repeatGap) VRV_ANN_FIELD(suppressLower) VRV_ANN_FIELD(overlap) VRV_ANN_FIELD(clearOnDeath)
    VRV_ANN_FIELD(resetOnDeath) VRV_ANN_FIELD(resetOnTeam) VRV_ANN_FIELD(idle) VRV_ANN_FIELD(trace)
#undef VRV_ANN_FIELD
    const char *targets[]={"combat","service","pilots","buildings","other"};
    for(int i=0;i<5;++i) if(key==targets[i]) {if(put)c.targets[i]=value!=0;return c.targets[i]?1:0;}
    return 0;
}
inline std::string Save(Config c) {
    std::ostringstream out;out<<"VRV-ANNOUNCER 1\n";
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
    if(!std::getline(in,line) || (line!="VRV-ANNOUNCER 1" && line!="VRV-ANNOUNCER 1\r")) return false;
    Config c;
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
            else if(name=="cooldown")r.cooldown=std::clamp(n,0.,120.);
            else if(name=="repeat")r.repeat=n!=0;
        }catch(...){return false;}
    }
    result=c;return true;
}
struct Actor {uint64_t id=0;bool human=false,local=false,friendly=false;int team=0;bool owned=false;};
struct Kill {
    uint64_t lifetime=0; double time=0; Actor killer,victim;
    hitmarker::TargetKind target=hitmarker::kOTHER;
    bool confirmed=false, humanDeath=false, suicide=false, allied=false, hostile=false,sniped=false;
};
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
    void Reset(){*this=Tracker();}
    void Emit(const Config &c,Event e,uint64_t actor,double at) {
        const Rule &r=c.rules[e];if(r.enabled)generated.push_back({e,actor,at,at+r.delay,r.priority});
    }
    Decision Observe(const Config &c,const Kill &k) {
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
        const bool validTarget=k.victim.human ? k.humanDeath && c.humanTargets : c.aiTargets && (!k.victim.owned || c.ownedTargets) &&
            k.target>=0 && k.target<hitmarker::kTARGET_COUNT && c.targets[k.target];
        const bool first=validTarget && !k.suicide && k.hostile && (k.killer.human || k.killer.id) && !firstBlood;
        if(first)firstBlood=true; // Match fact, independent of which sources this listener hears.
        d.reason="source";
        if(!k.killer.id || (k.killer.human ? !(k.killer.local?c.local:c.otherHumans) : !(k.killer.owned?c.ownedAI:c.ai)))return d;
        if(!k.killer.local && (k.killer.friendly?!c.friendly:!c.enemy))return d;
        d.reason="suicide/teamkill";
        if(k.suicide || k.allied) {if(k.allied)Emit(c,Teamkill,k.killer.id,k.time);return d;}
        d.reason="unverified relationship";if(!k.hostile)return d;
        d.reason="target";
        if(k.victim.human) {if(!k.humanDeath || !c.humanTargets)return d;}
        else if(!c.aiTargets || (k.victim.owned && !c.ownedTargets) || k.target<0 || k.target>=hitmarker::kTARGET_COUNT || !c.targets[k.target])return d;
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
        for(int e=Combo3;e<=Combo10;++e)if(a.spree==c.rules[e].threshold || (c.rules[e].repeat && a.spree>c.rules[e].threshold))Emit(c,static_cast<Event>(e),k.killer.id,k.time);
        for(int e=Double;e<=Monster;++e) if(a.multi==c.rules[e].threshold || (c.rules[e].repeat && a.multi>c.rules[e].threshold))Emit(c,static_cast<Event>(e),k.killer.id,k.time);
        for(int e=Spree;e<=Godlike;++e) if(a.spree==c.rules[e].threshold || (c.rules[e].repeat && a.spree>c.rules[e].threshold && a.spree%c.rules[e].threshold==0))Emit(c,static_cast<Event>(e),k.killer.id,k.time);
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
struct Arbiter {
    std::vector<Pending> queue;
    std::array<double,EventCount> last;
    double lastStart=-1e9;int activePriority=-1;
    Arbiter(){last.fill(-1e9);}
    void Reset(){*this=Arbiter();}
    void Push(const Config &c,Pending p) {
        if(!Valid(p))return;
        if(!c.rules[p.event].enabled)return;
        if(c.suppressLower) {
            for(const Pending &q:queue)if(q.actor==p.actor && q.priority>p.priority && q.at>=p.at)return;
            queue.erase(std::remove_if(queue.begin(),queue.end(),[&](const Pending &q){return q.actor==p.actor && q.priority<=p.priority && q.at<=p.at;}),queue.end());
        }
        for(const Pending &q:queue)if(q.event==p.event && q.actor==p.actor)return;
        if(c.policy==Replace)queue.clear();
        if(queue.size()>=static_cast<size_t>(std::clamp(c.capacity,1,32))) {
            auto low=std::min_element(queue.begin(),queue.end(),[](const Pending&a,const Pending&b){return a.priority<b.priority;});
            if(low==queue.end() || low->priority>=p.priority)return;
            queue.erase(low);
        }queue.push_back(p);
    }
    // Select at playback time; source-event time never depends on voice delay.
    bool Next(const Config &c,double now,bool playing,Pending &out,bool &stop) {
        stop=false;
        if(!std::isfinite(now))return false;
        queue.erase(std::remove_if(queue.begin(),queue.end(),[&](const Pending &p){return !Valid(p) || now<p.at || now-p.at>c.maxWait || !c.rules[p.event].enabled;}),queue.end());
        if(c.policy==Drop && (playing || now-lastStart<c.gap)) {queue.clear();return false;}
        if(now-lastStart<c.gap)return false;
        auto best=queue.end();
        for(auto it=queue.begin();it!=queue.end();++it) {
            if(it->due>now || now-last[it->event]<(std::max)(c.repeatGap,c.rules[it->event].cooldown))continue;
            if(best==queue.end() || it->priority>best->priority || (it->priority==best->priority && it->at<best->at))best=it;
        }
        if(best==queue.end())return false;
        if(playing && !c.overlap) {
            if(c.policy==Drop){queue.erase(best);return false;}
            if(c.policy!=Interrupt || best->priority<=activePriority)return false;
            stop=true;
        }
        out=*best;queue.erase(best);last[out.event]=lastStart=now;activePriority=out.priority;return true;
    }
};
} }
