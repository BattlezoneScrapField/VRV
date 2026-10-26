#include "MpiDifficulty.h"
#include <array>
#include <cstdio>
#include <cstdlib>

static int checks;
static void Check(bool ok,const char* reason) {
    ++checks;
    if(!ok) {std::fprintf(stderr,"FAIL: %s\n",reason);std::exit(1);}
}

// Identities intentionally differ between peers and prediction worlds.
// Teams 1 and 3 are allied humans; 2 is hostile AI; 4 is neutral.
struct World {
    int offset;
    int Handle(int team,bool human=false) const {return offset+team*2+(human?1:0);}
    int Team(int handle) const {return handle?(handle-offset)/2:0;}
    bool Player(int handle) const {return handle==Handle(1,true)||handle==Handle(3,true);}
    int Relation(int a,int b) const {
        const int ta=Team(a),tb=Team(b);
        if(!a||!b||ta==4||tb==4) return 0;
        if(ta==tb) return 1;
        if((ta==1||ta==3)&&(tb==1||tb==3)) return 2;
        return 3;
    }
    float Damage(int level,int victim,int shooter,float amount) const {
        return vrv::difficulty::Apply(level,victim,shooter,amount,
            [&](int team){return team==1||team==3?Handle(team,true):0;},
            [&](int unit){return Player(unit);},
            [&](int a,int b){return Relation(a,b);});
    }
};

int main() {
    // Independent observed SP outcomes, per 100 points of post-FF damage.
    // Rows: human->enemy, human->ally, human->self, enemy AI->human,
    // enemy AI->allied AI, friendly AI->enemy, world->human, human->neutral.
    const int expected[3][8]={
        {250,50,50,50,50,100,100,50},
        {100,100,100,100,100,100,100,100},
        {75,100,100,100,100,100,100,100}
    };
    for(int offset:{100,1000,2000}) {
        const World w{offset};
        const int human=w.Handle(1,true),ally=w.Handle(3),enemy=w.Handle(2);
        const std::array<std::array<int,2>,8> hits={{{enemy,human},{ally,human},
            {human,human},{human,enemy},{ally,enemy},{enemy,w.Handle(1)},
            {human,0},{w.Handle(4),human}}};
        for(int level=0;level<3;++level) for(size_t i=0;i<hits.size();++i) {
            Check(w.Damage(level,hits[i][0],hits[i][1],100)==expected[level][i],
                "MPI damage matches the observed single-player policy on every peer/world");
            Check(w.Damage(level,hits[i][0],hits[i][1],0)==0,
                "friendly-fire suppression remains zero after difficulty");
        }
        Check(w.Damage(0,enemy,w.Handle(3,true),100)==250,
            "a second human's outgoing bonus uses that shooter, not the local player");
        Check(w.Damage(0,w.Handle(1),enemy,100)==50,
            "enemy damage to friendly AI uses the same incoming rule");
        Check(w.Damage(0,0,enemy,100)==100,
            "a missing victim cannot acquire an allied damage reduction");
        Check(w.Damage(0,enemy,enemy,100)==100,
            "hostile AI self-damage is independent of human difficulty");
        Check(w.Damage(0,human,w.Handle(1),100)==100,
            "friendly AI fire is distinct from a player's own fire");
        Check(static_cast<int>(w.Damage(2,enemy,human,3))==2,
            "integer hull damage preserves the native fractional truncation");
        Check(static_cast<int>(w.Damage(0,enemy,human,3))==7,
            "Easy outgoing damage retains the native 2.5 coefficient");
    }
    for(int bad:{-1,3,100}) Check(vrv::difficulty::Normalize(bad)==0,
        "invalid lobby difficulty normalizes to Easy");
    std::printf("PASS: %d MPI difficulty and independent peer/world checks.\n",checks);
}
