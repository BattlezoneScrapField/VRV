#include "Announcer.h"
#include "AnnouncerOwnerPreset.inc"
#include <cstdio>
#include <cstdlib>
#include <limits>
using namespace vrv::announcer;
int checks=0;
void Check(bool value,const char *why){++checks;if(!value){std::fprintf(stderr,"FAIL %s\n",why);std::exit(1);}}
Kill K(uint64_t life,double at,uint64_t actor=1,uint64_t victim=2,bool human=true) {
    Kill k;k.lifetime=life;k.time=at;k.killer={actor,true,true,true,1};k.victim={victim,human,false,false,2};
    k.confirmed=k.hostile=true;k.humanDeath=human;k.target=vrv::hitmarker::kCOMBAT;return k;
}
bool Has(const Tracker&t,Event e){for(const auto&p:t.generated)if(p.event==e)return true;return false;}
int main(){
    // Owner screenshot: AI sources and other-side sources OFF, only combat
    // AI targets ON. An unheard AI skirmish must not silently spend the first
    // eligible solo announcement before the player makes their first kill.
    {Config screenshot;Check(Load("VRV-ANNOUNCER 1\nenabled=1\nlocal=1\notherHumans=1\nai=0\nfriendly=0\nenemy=0\nhumanTargets=0\naiTargets=1\nownedTargets=1\ncombat=1\nservice=0\npilots=0\nbuildings=0\nextractors=0\nother=0\n",screenshot),"owner combat-only configuration loads");
     Tracker exact;auto ai=K(9000,1,50,51,false);ai.killer.human=ai.killer.local=ai.killer.friendly=false;
     Check(!exact.Observe(screenshot,ai).accepted,"owner configuration ignores AI source kills");
     auto mine=K(9001,20,1,52,false);Check(exact.Observe(screenshot,mine).accepted&&Has(exact,FirstBlood),"combat-only solo first eligible kill speaks after excluded AI battle");}
    {Config armed=Preset(1);armed.enabled=true;Tracker filter;auto tower=K(9100,1,1,2,false);tower.target=vrv::hitmarker::kBUILDING;tower.armed=true;
     Check(filter.Observe(armed,tower).accepted,"offensively armed building qualifies as combat target");
     tower=K(9101,2,1,3,false);tower.target=vrv::hitmarker::kSERVICE;tower.armed=true;Check(filter.Observe(armed,tower).accepted,"offensively armed support qualifies as combat target");
     tower=K(9102,3,1,4,false);tower.target=vrv::hitmarker::kBUILDING;Check(!filter.Observe(armed,tower).accepted,"unarmed building remains excluded");
     tower=K(9103,4,1,5,false);tower.target=vrv::hitmarker::kPILOT;tower.armed=true;armed.targets[vrv::hitmarker::kPILOT]=false;Check(!filter.Observe(armed,tower).accepted,"armed AI pilot still follows explicit pilot switch");
     Number(armed,"armedCombat",0,true);tower=K(9104,5,1,6,false);tower.target=vrv::hitmarker::kSERVICE;tower.armed=true;Check(!filter.Observe(armed,tower).accepted,"structural class-only policy remains configurable");}
    Config c=Preset(0);Tracker t;
    Check(!t.Observe(c,K(1,0)).accepted && t.actors.empty(),"default off, no counters");
    c.enabled=true;
    Check(t.Observe(c,K(1,0)).accepted && Has(t,FirstBlood),"confirmed first blood");
    Check(!t.Observe(c,K(1,0)).accepted && t.actors[1].spree==1,"callback dedup");
    Check(t.Observe(c,K(2,3)).multi==2 && Has(t,Double),"inclusive multi boundary");
    Check(t.Observe(c,K(3,6)).multi==3 && Has(t,Triple) && !Has(t,Combo3),"rolling multi; three kills are no spree yet");
    Check(t.Observe(c,K(4,9.001)).multi==1 && t.actors[1].spree==4,"window expires without spree expiry");
    auto no=K(5,10);no.humanDeath=false;Check(!t.Observe(c,no).accepted,"human craft survival excluded");
    no=K(6,10);no.victim.human=false;Check(!t.Observe(c,no).accepted,"competitive excludes AI");
    no=K(7,10);no.allied=true;Check(!t.Observe(c,no).accepted,"friendly target excluded");
    no=K(8,10);no.suicide=true;Check(!t.Observe(c,no).accepted,"suicide excluded");
    no=K(9,10);no.killer.local=false;Check(!t.Observe(c,no).accepted,"other humans excluded");
    no=K(10,10);no.killer.human=false;Check(!t.Observe(c,no).accepted,"AI source excluded");
    no=K(11,10);no.confirmed=false;Check(!t.Observe(c,no).accepted,"prediction/unconfirmed excluded");
    no=K(12,10);no.killer.id=0;Check(!t.Observe(c,no).accepted,"unknown identity excluded");
    c.fromFirst=true;t.Reset();t.Observe(c,K(1,0));t.Observe(c,K(2,2));Check(t.Observe(c,K(3,4)).multi==1,"first anchored window");
    c=Preset(1);c.enabled=true;t.Reset();
    for(int category=0;category<vrv::hitmarker::kTARGET_COUNT;++category){auto kill=K(20+category,category,1,2,false);kill.target=static_cast<vrv::hitmarker::TargetKind>(category);
        Check(t.Observe(c,kill).accepted==c.targets[category],"separate unit class filters");}
    // The Extractor is its own switch in the saved file, not a building alias.
    {Config x=Preset(1);x.enabled=true;x.aiTargets=true;x.targets[vrv::hitmarker::kEXTRACTOR]=false;
     Tracker tx;auto k=K(90,1,1,2,false);k.target=vrv::hitmarker::kEXTRACTOR;Check(!tx.Observe(x,k).accepted,"Extractor kills follow their own switch");
     Config back;Check(Load(Save(x),back)&&back.targets[vrv::hitmarker::kEXTRACTOR]==x.targets[vrv::hitmarker::kEXTRACTOR],"Extractor target survives a round trip");}
    c=Preset(0);c.enabled=true;t.Reset();for(int i=1;i<=9;++i)t.Observe(c,K(i,i*4,1,100+i));
    auto death=K(50,40,2,1);death.killer.local=false;death.killer.friendly=false;c.otherHumans=true;
    Check(t.Observe(c,death).accepted && !Has(t,Shutdown),"a nine-kill run is no spree, so its end is no Shutdown");
    t.Reset();for(int i=1;i<=10;++i)t.Observe(c,K(i,i*4,1,100+i));death.lifetime=51;
    Check(t.Observe(c,death).accepted && Has(t,Shutdown),"shutdown uses victim pre-death spree");
    Check(t.actors[1].spree==0,"human death resets actor across respawn");
    Check(t.Observe(c,K(52,44)).accepted && Has(t,Revenge),"verified revenge pair");
    c=Preset(0);c.enabled=true;t.Reset();
    for(int i=1;i<=3;++i)t.Observe(c,K(i,i));
    Check(Has(t,Domination),"pair domination threshold");
    c.rules[Double].threshold=4;t.Reset();for(int i=1;i<=4;++i)t.Observe(c,K(i,i));Check(Has(t,Double),"editable thresholds used");
    Config copy;Check(Load(Save(c),copy) && Save(copy)==Save(c),"versioned round trip");
    const auto saved=Save(copy);Check(!Load("VRV-ANNOUNCER 99\nenabled=1",copy) && Save(copy)==saved,"unsupported schema preserves current");
    Check(!Load("VRV-ANNOUNCER 1\nwindow=nan",copy),"NaN rejected");
    Check(!Load("VRV-ANNOUNCER 1\ndouble.sound=../outside.wav",copy),"path traversal rejected");
    Check(!Load("VRV-ANNOUNCER 1\ndouble.text=bad\"injection",copy),"config text injection rejected");
    Check(SafeSound("voice_1.wav")&&!SafeSound("C:\\voice.wav")&&!SafeSound("voice.ogg"),"cache filename admission");
    for(int i=0;i<3;++i)Check(!Preset(i).enabled,"all templates default off");
    c=Preset(0);c.enabled=true;c.ordered=false;c.suppressLower=false;Arbiter a;Pending p;bool stop=false;
    a.Push(c,{Double,1,0,0,20});a.Push(c,{Ultra,1,0,0,80});
    Check(a.Next(c,0,false,p,stop)&&p.event==Ultra,"highest priority wins same tick");
    Check(!a.Next(c,1,false,p,stop),"global minimum gap");
    Check(a.Next(c,2,false,p,stop)&&p.event==Double,"bounded queue waits until gap");
    a.Reset();a.Push(c,{Double,1,0,0,20});Check(!a.Next(c,6,false,p,stop)&&a.queue.empty(),"stale queue expiry");
    a.Reset();a.Push(c,{Double,1,0,3,20});Check(!a.Next(c,2,false,p,stop)&&a.Next(c,3,false,p,stop),"per event delay");
    a.Reset();a.Push(c,{Double,1,0,0,20});Check(a.Next(c,0,false,p,stop),"first voice starts");
    a.Push(c,{Ultra,1,2,2,80});Check(!a.Next(c,2,true,p,stop),"default no overlap");
    c.policy=Interrupt;Check(a.Next(c,2,true,p,stop)&&stop,"higher priority interrupt is explicit");
    c.policy=Queue;c.overlap=true;a.Push(c,{Double,1,4,4,20});Check(a.Next(c,4,true,p,stop)&&!stop,"optional bounded overlap");
    c.overlap=false;c.suppressLower=true;a.Reset();a.Push(c,{Double,1,0,0,20});a.Push(c,{Ultra,1,0,0,80});Check(a.queue.size()==1&&a.queue[0].event==Ultra,"coalesce obsolete lower tiers");
    c.suppressLower=false;c.capacity=2;a.Reset();a.Push(c,{Double,1,0,0,20});a.Push(c,{Triple,1,0,0,30});a.Push(c,{Ultra,1,0,0,80});Check(a.queue.size()==2,"queue capacity under burst");
    a.Reset();c.rules[Double].cooldown=10;a.Push(c,{Double,1,0,0,20});a.Next(c,0,false,p,stop);a.Push(c,{Double,1,2,2,20});Check(!a.Next(c,2,false,p,stop),"per event cooldown");
    Tracker preview;preview.Observe(c,K(100,0));Check(t.actors[1].spree==4,"preview state isolated");
    c=Preset(0);c.enabled=true;c.ordered=false;t.Reset();auto remote=K(1,0);remote.killer.local=false;remote.killer.friendly=false;
    Check(!t.Observe(c,remote).accepted,"unheard remote source filtered");
    t.Observe(c,K(2,1));Check(!Has(t,FirstBlood),"unheard earlier match kill consumes first blood");
    c.policy=Drop;a.Reset();a.Push(c,{Double,1,0,0,20});Check(!a.Next(c,0,true,p,stop)&&a.queue.empty(),"drop policy never stores a busy voice for later");
    // T-649: the spree runs from 10 kills (combo 3+ voice) to 90+ (combo 10+).
    {const int tiers[]={10,20,30,40,50,60,75,90};Config fresh;
     for(int e=Combo3;e<=Combo10;++e)Check(fresh.rules[e].threshold==tiers[e-Combo3],"default spree tiers are 10, 20 .. 60, 75 and 90 kills");
     c=Preset(0);c.enabled=true;t.Reset();int heard=0;
     for(int i=1;i<=92;++i){t.Observe(c,K(i,i*4,1,100+i));
         for(int e=Combo3;e<=Combo10;++e)if(Has(t,static_cast<Event>(e))){++heard;Check(i==tiers[e-Combo3] || (e==Combo10 && i>90),"each spree tier speaks at its kill count");}}
     Check(heard==10,"eight spree tiers plus the repeating 90+ on kills 91 and 92");
     t.Reset();for(int i=1;i<=9;++i)t.Observe(c,K(i,i*4,1,100+i));Check(t.actors[1].spree==9,"spree counter counts kills without dying");}
    c=Preset(0);c.enabled=true;t.Reset();for(int i=1;i<=10;++i)t.Observe(c,K(i,i));
    c.idle=5;t.Observe(c,K(11,20));Check(t.actors[1].spree==1,"optional idle reset");
    auto moved=K(12,21);moved.killer.team=3;t.Observe(c,moved);Check(t.actors[1].spree==1,"optional team change reset");
    c.resetOnTeam=false;moved=K(13,22);moved.killer.team=4;t.Observe(c,moved);Check(t.actors[1].spree==2,"team reset can be disabled");
    // Three systems: no Monster Kill or separate Killing Spree..Godlike events.
    for(const char *gone:{"monster","spree","rampage","unstoppable","monster_spree","godlike"})Check(EventOf(gone)<0,"the duplicate multi and spree events are gone");
    {int seen[EventCount]={};int groups[GroupCount]={};for(Event e:Order){++seen[e];++groups[GroupOf(e)];}
     bool once=true;for(int e=0;e<EventCount;++e)once=once&&seen[e]==1;Check(once,"the editor order lists every event exactly once");
     Check(groups[MultiKill]==4 && groups[KillSpree]==8 && groups[Special]==EventCount-12,"multi-kill 2-5 (four), spree (eight tiers) and the special events");
     for(Event e:{Double,Triple,Multi,Ultra})Check(GroupOf(e)==MultiKill,"Double..Penta are the multi-kill");
     for(Event e:{FirstBlood,Sniped,Humiliation,LastAlive,Teamkill,Suicide,Ace})Check(GroupOf(e)==Special,"humiliation, sniped, only, teamkiller and suicide are special");
     Check(NextInGroup(Ultra,1)==Double && NextInGroup(Double,-1)==Ultra && NextInGroup(Combo10,1)==Combo3,"the event picker stays inside its group");
     Check(FirstOfGroup(KillSpree)==Combo3 && FirstOfGroup(Special)==FirstBlood,"a group starts at its lowest event");
     Config fresh;Check(fresh.rules[Double].threshold==2 && fresh.rules[Ultra].threshold==5,"multi-kill is 2 to 5 kills");
     Check(fresh.rules[Teamkill].enabled && fresh.rules[Suicide].enabled && !fresh.rules[Death].enabled,"Teamkiller and Suicide are On by default");
     Check(std::string(EventLabels[Teamkill])=="Teamkiller","the team kill event is called Teamkiller");}
    {Config d=Preset(0);d.enabled=true;Tracker tk;auto tkill=K(7000,1);tkill.allied=true;tkill.hostile=false;tk.Observe(d,tkill);
     Check(Has(tk,Teamkill),"a team kill speaks with default settings");
     auto self=K(7001,2,1,1);self.victim.local=true;self.suicide=true;tk.Observe(d,self);Check(Has(tk,Suicide),"a suicide speaks with default settings");}
    // Version 1 settings: old default tiers and Shutdown move, custom ones stay.
    {std::string v1="VRV-ANNOUNCER 1\nenabled=1\nteamkill.enabled=0\nsuicide.enabled=0\nshutdown.threshold=3\ngodlike.enabled=1\nmonster.threshold=6\n";
     for(int i=3;i<=10;++i)v1+="combo"+std::to_string(i)+".threshold="+std::to_string(i==7?33:i)+"\n";
     Config old;Check(Load(v1,old),"version 1 settings still load");
     Check(old.rules[Combo3].threshold==10 && old.rules[Combo10].threshold==90 && old.rules[Combo7].threshold==33,"old default tiers move to 10..90; a changed tier is kept");
     Check(old.rules[Shutdown].threshold==10,"old default Shutdown moves to a 10-kill spree");
     Check(old.rules[Teamkill].enabled && old.rules[Suicide].enabled,"version 1 Teamkill and Suicide Off (the old default) turn On");
     const std::string saved2=Save(old);Check(saved2.rfind("VRV-ANNOUNCER 3\n",0)==0 && saved2.find("godlike")==std::string::npos && saved2.find("monster")==std::string::npos,"settings save as version 3 without the removed events");
     Config off=old;off.rules[Teamkill].enabled=false;Config back;Check(Load(Save(off),back) && !back.rules[Teamkill].enabled,"a version 2 Teamkiller Off stays Off");
     Check(Load(Save(old),back) && back.rules[Combo7].threshold==33 && back.rules[Combo3].threshold==10,"version 2 tiers load as saved");
     Config v2;Check(Load("VRV-ANNOUNCER 2\ncombo3.threshold=3\n",v2) && v2.rules[Combo3].threshold==3,"a version 2 tier of 3 is the player's choice, not migrated");}
    // Rows with numbers get the -50..+50 buttons; switches and choices do not.
    Check(NumberRow("r.threshold",1000) && NumberRow("r.priority",100) && NumberRow("r.delay",15) && NumberRow("volume",100) && NumberRow("window",15),"numbers have big steps");
    Check(!NumberRow("r.enabled",1) && !NumberRow("r.repeat",1) && !NumberRow("policy",3) && !NumberRow("event",EventCount-1) && !NumberRow("group",2) && !NumberRow("preset",3) && !NumberRow("enabled",1) && !NumberRow("sound",1),"switches, choices and actions have none");
    c=Preset(1);c.enabled=true;t.Reset();auto owned=K(1,0,1,2,false);owned.victim.owned=true;
    Check(!t.Observe(c,owned).accepted,"human-owned empty craft excluded from Solo by default");
    c.ownedTargets=true;owned.lifetime=2;Check(t.Observe(c,owned).accepted,"owned targets can be explicitly included");
    owned=K(3,1,3,4,false);owned.killer.human=false;owned.killer.local=false;owned.killer.friendly=false;owned.killer.owned=true;
    c.ai=true;Check(!t.Observe(c,owned).accepted,"AI source and human-team AI source are independent");
    c.ownedAI=true;owned.lifetime=4;Check(t.Observe(c,owned).accepted,"explicit human-team AI source enabled");
    a.Reset();a.Push(c,{static_cast<Event>(EventCount),1,0,0,50});
    Check(a.queue.empty(),"out-of-range event cannot index a rule or enter the queue");
    a.Push(c,{Double,1,std::numeric_limits<double>::quiet_NaN(),0,50});
    a.Push(c,{Double,1,1,0,50});a.Push(c,{Double,1,0,0,101});
    Check(a.queue.empty(),"invalid source times, reversed delays and priorities cannot enter the scheduler");
    a.Push(c,{Double,1,0,0,50});const auto depth=a.queue.size();
    Check(!a.Next(c,std::numeric_limits<double>::quiet_NaN(),false,p,stop)&&a.queue.size()==depth,"invalid playback clock cannot mutate queued events");
    Config rosterConfig=Preset(0);ShipRoster roster;
    Actor local={1,true,true,true,1};roster.Register(local,101,true);
    for(int id=2;id<=6;++id)roster.Register({static_cast<uint64_t>(id),true,false,false,2},100+id,true);
    for(int id=2;id<=6;++id) {
        const auto events=roster.Destroy(rosterConfig,local,{static_cast<uint64_t>(id),true,false,false,2},100+id,true);
        Check((std::find(events.begin(),events.end(),Ace)!=events.end())==(id==6),"ACE needs every known enemy human ship killed by this player");
        roster.Register({static_cast<uint64_t>(id),true,false,false,2},200+id,false);
        Check(!roster.ships[id].alive,"immediate pilot respawn does not revive an eliminated ship");
    }
    Check(roster.Destroy(rosterConfig,local,{6,true,false,false,2},106,true).empty(),"duplicate ship callback cannot repeat ACE");
    roster.Register({2,true,false,false,2},302,true);
    Check(roster.ships[2].alive && roster.defeated[1].size()==4,"new enemy ship returns its player to the alive roster");
    roster.Register(local,401,true);Check(roster.defeated[1].empty(),"new own ship starts a fresh ACE life");
    ShipRoster alone;alone.Register(local,101,true);Actor friendA={7,true,false,true,1},friendB={8,true,false,true,1},enemy={2,true,false,false,2};
    alone.Register(friendA,107,true);alone.Register(friendB,108,true);
    Check(alone.Destroy(rosterConfig,enemy,friendA,107,true).empty(),"one remaining ally prevents last-player announcement");
    auto last=alone.Destroy(rosterConfig,enemy,friendB,108,true);
    Check(last==std::vector<Event>{LastAlive},"three-human team qualifies when all other human ships die");
    alone=ShipRoster();alone.Register(local,101,true);alone.Register(friendA,107,true);
    Check(alone.Destroy(rosterConfig,enemy,friendA,107,true).empty(),"default minimum three humans suppresses two-player team spam");
    rosterConfig.rules[LastAlive].threshold=4;alone=ShipRoster();alone.Register(local,101,true);alone.Register(friendA,107,true);alone.Register(friendB,108,true);
    alone.Destroy(rosterConfig,enemy,friendA,107,true);
    Check(alone.Destroy(rosterConfig,enemy,friendB,108,true).empty(),"configurable minimum four suppresses a three-human team");
    Actor friendC={9,true,false,true,1};alone.Register(friendC,109,true);
    Check(alone.Destroy(rosterConfig,enemy,friendC,109,true)==std::vector<Event>{LastAlive},"configured four-human roster qualifies at last ship");
    c=Preset(0);c.enabled=true;t.Reset();auto snipe=K(900,1);snipe.sniped=true;t.Observe(c,snipe);Check(Has(t,Sniped),"actual snipe emits its own folder event");
    c=Preset(0);c.enabled=true;c.gap=0;a.Reset();
    for(int n=1;n<=3;++n){auto s=K(960+n,n*0.5,1,20+n);s.sniped=true;t.Reset();t.Observe(c,s);
        for(const auto&event:t.generated)if(event.event==Sniped)a.Push(c,event);}
    Check(a.queue.size()==3,"every snipe keeps its own line inside the identical gap");
    Pending sn;bool snStop=false;
    for(int n=0;n<3;++n)Check(a.Next(c,30+n*3,false,sn,snStop) && sn.event==Sniped,"queued snipes outlive maxWait and all play in order");
    t.Reset();for(int n=1;n<=90;++n){t.Observe(c,K(1000+n,n*4));for(int e=Combo3;e<=Combo10;++e)if(n==c.rules[e].threshold)Check(Has(t,static_cast<Event>(e)),"folder combo tiers count ship-independent spree, outside the multi window");}
    Check(Load("VRV-ANNOUNCER 1\ndouble.sound=@2_doublekill\n",copy) && copy.rules[Double].sound=="@2_doublekill","folder selection persists without accepting a path");
    c=Preset(0);c.enabled=true;c.gap=0;c.maxWait=0.1;c.capacity=8;a.Reset();t.Reset();
    for(int e=Combo3;e<=Combo5;++e)c.rules[e].threshold=3+(e-Combo3); // spree tiers moved down to meet the multi-kill
    for(int n=1;n<=5;++n){t.Observe(c,K(2000+n,1+n*0.1));for(const auto&event:t.generated)if(event.event==FirstBlood || event.event>=Double&&event.event<=Ultra || event.event>=Combo3&&event.event<=Combo5)a.Push(c,event);}
    Check(a.queue.size()==8,"five quick kills retain First Blood, every multi tier and all three spree milestones");
    const Event expected[]={FirstBlood,Double,Triple,Multi,Ultra,Combo3,Combo4,Combo5};
    for(int n=0;n<8;++n){Check(a.Next(c,10+n*4,false,p,stop) && p.event==expected[n],"spoken order is First Blood, Double, Triple, Quadra, Penta, then spree");}
    c.policy=Interrupt;c.overlap=true;a.Reset();a.Push(c,{FirstBlood,1,0,0,1});Check(a.Next(c,0,false,p,stop),"First Blood starts before rising kill tiers");
    a.Push(c,{Double,1,0,0,100});Check(!a.Next(c,1,true,p,stop) && !stop,"Double cannot interrupt First Blood even with overlap or Interrupt enabled");
    Check(a.Next(c,2,false,p,stop) && p.event==Double,"Double remains queued until the current voice finishes");
    c=Preset(0);c.gap=0;c.rules[Double].delay=4;a.Reset();a.Push(c,{Double,1,0,4,70});a.Push(c,{Triple,1,1,1,74});a.Push(c,{Combo3,1,1,1,99});
    Check(!a.Next(c,2,false,p,stop),"delayed earlier multi tier cannot be overtaken by Triple or spree");
    Check(a.Next(c,4,false,p,stop) && p.event==Double,"earlier delayed multi tier eventually plays first");
    for(int policy:{Replace,Drop}){c=Preset(0);c.policy=policy;c.gap=2;a.Reset();a.Push(c,{FirstBlood,1,0,0,40});a.Push(c,{Double,1,1,1,70});a.Push(c,{Triple,1,2,2,74});
        Check(a.queue.size()==3,"ordered milestones survive Replace and Drop policies");
        if(policy==Drop){Check(!a.Next(c,2,true,p,stop) && a.queue.size()==3,"busy Drop keeps protected milestone sequence");}}
    c=Preset(0);c.gap=0;a.Reset();a.Push(c,{Double,1,0,0,70});a.Push(c,{Double,1,4,4,70});a.Push(c,{Double,1,4,4,70});
    Check(a.queue.size()==2,"separate Double achievements remain separate while duplicate evidence is ignored");
    c=Preset(0);c.gap=0;c.repeatGap=0;c.rules[Combo10].cooldown=0;a.Reset();
    a.Push(c,{Combo10,1,0,0,70});a.Push(c,{Combo10,1,1,1,70});Check(a.queue.size()==1,"repeated top-spree kills cannot stockpile identical pending lines");
    Check(a.Next(c,2,false,p,stop) && p.event==Combo10,"top-spree initial voice starts");
    a.Push(c,{Combo10,1,31.999,31.999,70});Check(a.queue.empty(),"top-spree repeat is suppressed until thirty seconds after actual playback");
    a.Push(c,{Combo10,1,32,32,70});Check(a.Next(c,32,false,p,stop),"a fresh kill at the thirty-second boundary can repeat top spree");
    c=Preset(0);c.enabled=true;t.Reset();for(int n=1;n<=92;++n)t.Observe(c,K(3000+n,n*4));Check(Has(t,Combo10),"combo10 repeats on every subsequent qualifying kill independently of voice cooldown");
    c.rules[Combo10].repeat=false;t.Reset();for(int n=1;n<=92;++n)t.Observe(c,K(4000+n,n*4));Check(Has(t,Combo10),"legacy repeat=0 cannot mute top-spree repetition");
    Config orderedLoaded;Check(Load("VRV-ANNOUNCER 1\nenabled=1\n",orderedLoaded) && orderedLoaded.ordered,"old settings receive protected spoken order by default");
    // SRC-567: Humiliation when the local pilot is shot down by another
    // player, or dies to the environment (lava: no attacker identity).
    {const auto mine=[](uint64_t life,double at){Kill k=K(life,at,7,1);k.victim.local=true;k.victim.friendly=true;k.victim.team=1;
         k.killer.local=false;k.killer.friendly=false;k.killer.team=2;return k;};
     Check(orderedLoaded.rules[Humiliation].enabled && std::string(Names[Humiliation])=="humiliation" && std::string(EventLabels[Humiliation])=="Humiliation","old settings receive an enabled Humiliation event");
     Config h=Preset(0);h.enabled=true;Tracker th;double at=0;
     Check(th.Humiliated(h,mine(5000,at+=10)),"local pilot killed by an enemy human player is Humiliation");
     Check(!th.Humiliated(h,mine(5000,at+1)),"a repeated callback for the same loss speaks once");
     auto lava=mine(5001,at+=10);lava.killer=Actor();lava.hostile=false;
     Check(th.Humiliated(h,lava),"local loss with no attacker (lava / map damage) is Humiliation");
     auto pilotInLava=mine(5002,at+3);pilotInLava.killer=Actor();pilotInLava.hostile=false;
     Check(!th.Humiliated(h,pilotInLava),"the ejected pilot dying in the same lava moments later is the same incident");
     auto ai=mine(5003,at+=10);ai.killer.human=false;ai.killer.id=60;Check(!th.Humiliated(h,ai),"loss to an AI unit is not Humiliation");
     auto self=mine(5004,at+=10);self.killer=self.victim;self.suicide=true;Check(!th.Humiliated(h,self),"own weapon death is not Humiliation");
     auto ally=mine(5005,at+=10);ally.allied=true;ally.hostile=false;ally.killer.friendly=true;Check(!th.Humiliated(h,ally),"team kill by an allied human is not Humiliation");
     auto other=mine(5006,at+=10);other.victim.local=false;other.victim.id=3;Check(!th.Humiliated(h,other),"another player's death does not humiliate the local player");
     auto bail=mine(5007,at+=10);bail.killer=bail.victim;bail.suicide=bail.bailed=true;Check(!th.Humiliated(h,bail),"bailing out is not Humiliation");
     auto mineCredit=mine(5008,at+=10);mineCredit.killer.human=false;mineCredit.killer.id=61;mineCredit.credit=Actor{9,true,false,false,2};
     h.indirect=false;Check(!th.Humiliated(h,mineCredit),"with owner series Off the mine stays an AI source");
     h.indirect=true;Check(th.Humiliated(h,mineCredit),"enemy player's mine or tower credited kill is PvP Humiliation");
     auto unknown=mine(5009,at+=10);unknown.killer.id=0;Check(th.Humiliated(h,unknown),"remote human without a registered identity still counts as PvP");
     auto unconfirmed=mine(5010,at+=10);unconfirmed.confirmed=false;Check(!th.Humiliated(h,unconfirmed),"prediction/unconfirmed loss stays silent");
     h.rules[Humiliation].enabled=false;Check(!th.Humiliated(h,mine(5011,at+=10)),"Humiliation can be disabled");
     h.rules[Humiliation].enabled=true;h.enabled=false;Check(!th.Humiliated(h,mine(5012,at+=10)),"Master Off stays silent");
     h.enabled=true;th.Reset();Check(th.Humiliated(h,mine(5013,1)),"a new match (reset) starts a fresh incident window");
     h.rules[Death].enabled=true;Tracker td;td.Observe(h,mine(5014,50));Arbiter ah;for(const auto&e:td.generated)ah.Push(h,e);
     Check(Has(td,Death) && !Has(td,Humiliation),"counters emit only Death; Humiliation has its own path");
     ah.Push(h,{Humiliation,mine(5014,50).victim.id,50,50,h.rules[Humiliation].priority});
     Check(ah.queue.size()==1 && ah.queue[0].event==Humiliation,"same-instant Death coalesces into the higher Humiliation line");
     Config back;h.rules[Humiliation].priority=77;h.rules[Humiliation].sound="@lose";
     Check(Load(Save(h),back) && back.rules[Humiliation].priority==77 && back.rules[Humiliation].sound=="@lose","Humiliation rule survives a settings round trip");}
    // T-670: the defaults are the owner's saved Custom preset, with the gap they asked for.
    {
     Config fresh;
     Check(fresh.enabled,"the announcer is on by default");
     Check(fresh.rules[Combo10].cooldown==300 && VoiceCooldown(fresh,Combo10)==300,"Combo 10+ repeats at most every 5 minutes by default");
     Config owner;Check(Load(kOWNER_PRESET,owner),"the owner's preset loads");
     Check(owner.rules[Combo10].cooldown==300,"the owner's saved 120 moves to the new gap");
     // Their voices are their local folders, not a default: without them the two match.
     Config voiceless=owner;for(auto &rule:voiceless.rules)rule.sound.clear();
     Check(Save(voiceless)==Save(fresh),"the defaults are the owner's preset, key by key");
     // Saved gaps.
     const auto gapOf=[](const std::string &text,double &out){Config l;const bool ok=Load(text,l);out=l.rules[Combo10].cooldown;return ok;};
     double gap=0;
     Check(gapOf("VRV-ANNOUNCER 2\ncombo10.cooldown=30\n",gap) && gap==300,"a version 2 gap of 30, the old default, moves");
     Check(gapOf("VRV-ANNOUNCER 2\ncombo10.cooldown=120\n",gap) && gap==300,"a version 2 gap of 120, the old maximum, moves");
     Check(gapOf("VRV-ANNOUNCER 2\ncombo10.cooldown=75\n",gap) && gap==75,"a version 2 gap between them is the player's choice");
     Check(gapOf("VRV-ANNOUNCER 1\ncombo10.cooldown=90\n",gap) && gap==90,"a version 1 gap between them too");
     Check(gapOf("VRV-ANNOUNCER 3\ncombo10.cooldown=120\n",gap) && gap==120,"a version 3 gap of 120 is the player's choice");
     Check(gapOf("VRV-ANNOUNCER 3\ncombo10.cooldown=30\n",gap) && gap==30,"a version 3 gap of 30 too");
     Check(gapOf("VRV-ANNOUNCER 3\ncombo10.cooldown=600\n",gap) && gap==600,"the row goes to 10 minutes");
     Check(gapOf("VRV-ANNOUNCER 3\ncombo10.cooldown=9000\n",gap) && gap==kMAX_COOLDOWN,"and stops there");
     Check(gapOf("VRV-ANNOUNCER 3\ncombo10.cooldown=1\n",gap) && gap==kCOMBO10_MIN_GAP,"Combo 10+ never repeats faster than 30 s");
     Config tripled=fresh;tripled.rules[Combo10].cooldown=210;Config tripledBack;
     Check(Load(Save(tripled),tripledBack) && tripledBack.rules[Combo10].cooldown==210 && VoiceCooldown(tripledBack,Combo10)==210,"a gap over the old maximum survives saving");
     // An older file holds what it holds: a key it does not hold is the default of its day.
     Config oldFile;Check(Load("VRV-ANNOUNCER 2\nvolume=40\n",oldFile),"a sparse version 2 file loads");
     Check(!oldFile.enabled && !oldFile.aiTargets && !oldFile.humanShips && !oldFile.ownedTargets && oldFile.targets[vrv::hitmarker::kPILOT] && !oldFile.targets[vrv::hitmarker::kSERVICE],"a key it does not hold reads as it did: a saved file does not turn on");
     Check(oldFile.volume==40,"and what it holds stays");
     Config enabledOff;Check(Load("VRV-ANNOUNCER 3\nenabled=0\n",enabledOff) && !enabledOff.enabled && enabledOff.aiTargets,"a player's Master Off stays off");
     // The templates are what they were.
     for(int i=0;i<3;++i){const Config tmpl=Preset(i);
         Check(!tmpl.enabled && tmpl.volume==70 && tmpl.preset==i && !tmpl.humanShips && tmpl.ownedTargets==(i==2),"a template keeps its filters and starts off");
         Check(tmpl.targets[vrv::hitmarker::kCOMBAT],"every template counts combat craft");}
     Check(!Preset(0).aiTargets && !Preset(0).targets[vrv::hitmarker::kSERVICE] && Preset(0).targets[vrv::hitmarker::kPILOT],"Competitive PvP: human targets, combat and pilots");
     Check(Preset(1).aiTargets && Preset(1).targets[vrv::hitmarker::kPILOT] && Preset(1).trace,"Solo testing: AI targets, trace");
     Check(Preset(2).otherHumans && Preset(2).ai && Preset(2).ownedAI && Preset(2).targets[vrv::hitmarker::kOTHER],"All events: everything counts");
    }
    std::printf("PASS Announcer %d checks\n",checks);return 0;
}
