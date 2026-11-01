#include "Announcer.h"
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
    Config c;Tracker t;
    Check(!t.Observe(c,K(1,0)).accepted && t.actors.empty(),"default off, no counters");
    c.enabled=true;
    Check(t.Observe(c,K(1,0)).accepted && Has(t,FirstBlood),"confirmed first blood");
    Check(!t.Observe(c,K(1,0)).accepted && t.actors[1].spree==1,"callback dedup");
    Check(t.Observe(c,K(2,3)).multi==2 && Has(t,Double),"inclusive multi boundary");
    Check(t.Observe(c,K(3,6)).multi==3 && Has(t,Triple) && Has(t,Spree),"rolling multi and separate spree");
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
    for(int category=0;category<5;++category){auto kill=K(20+category,category,1,2,false);kill.target=static_cast<vrv::hitmarker::TargetKind>(category);
        Check(t.Observe(c,kill).accepted==c.targets[category],"separate unit class filters");}
    c=Config();c.enabled=true;t.Reset();t.Observe(c,K(1,0));t.Observe(c,K(2,1));t.Observe(c,K(3,2));
    auto death=K(4,3,2,1);death.killer.local=false;death.killer.friendly=false;c.otherHumans=true;
    Check(t.Observe(c,death).accepted && Has(t,Shutdown),"shutdown uses victim pre-death spree");
    Check(t.actors[1].spree==0,"human death resets actor across respawn");
    Check(t.Observe(c,K(5,4)).accepted && Has(t,Revenge),"verified revenge pair");
    c=Config();c.enabled=true;t.Reset();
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
    c=Config();c.enabled=true;c.suppressLower=false;Arbiter a;Pending p;bool stop=false;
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
    c=Config();c.enabled=true;t.Reset();auto remote=K(1,0);remote.killer.local=false;remote.killer.friendly=false;
    Check(!t.Observe(c,remote).accepted,"unheard remote source filtered");
    t.Observe(c,K(2,1));Check(!Has(t,FirstBlood),"unheard earlier match kill consumes first blood");
    c.policy=Drop;a.Reset();a.Push(c,{Double,1,0,0,20});Check(!a.Next(c,0,true,p,stop)&&a.queue.empty(),"drop policy never stores a busy voice for later");
    c=Config();c.enabled=true;t.Reset();for(int i=1;i<=10;++i){t.Observe(c,K(i,i));
        if(i==9)Check(Has(t,MonsterSpree),"independent monster spree tier");}
    Check(Has(t,Godlike),"godlike spree tier");
    c.idle=5;t.Observe(c,K(11,20));Check(t.actors[1].spree==1,"optional idle reset");
    auto moved=K(12,21);moved.killer.team=3;t.Observe(c,moved);Check(t.actors[1].spree==1,"optional team change reset");
    c.resetOnTeam=false;moved=K(13,22);moved.killer.team=4;t.Observe(c,moved);Check(t.actors[1].spree==2,"team reset can be disabled");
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
    Config rosterConfig;ShipRoster roster;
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
    c=Config();c.enabled=true;t.Reset();auto snipe=K(900,1);snipe.sniped=true;t.Observe(c,snipe);Check(Has(t,Sniped),"actual snipe emits its own folder event");
    t.Reset();for(int n=1;n<=10;++n){t.Observe(c,K(1000+n,n*4));if(n>=3)Check(Has(t,static_cast<Event>(Combo3+n-3)),"folder combo tiers count ship-independent spree, outside the multi window");}
    Check(Load("VRV-ANNOUNCER 1\ndouble.sound=@2_doublekill\n",copy) && copy.rules[Double].sound=="@2_doublekill","folder selection persists without accepting a path");
    std::printf("PASS Announcer %d checks\n",checks);return 0;
}
