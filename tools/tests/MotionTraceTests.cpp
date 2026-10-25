#include "MotionTrace.h"
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <memory>
using namespace vrv::motion;
static int checks=0,clockCalls=0;
static std::uint64_t now=1000000;
static std::uint64_t Clock() {++clockCalls;return now;}
static void Advance(unsigned ms) {now+=static_cast<std::uint64_t>(ms)*1000;}
static void Check(bool ok,const char* what) {++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",what);std::exit(1);}}
static int Count(const Batch& b,Kind kind) {int n=0;for(int i=0;i<b.count;++i) if(b.events[i].kind==kind) ++n;return n;}
static Sample State(int world,int turn,float position=0,float goal=100) {
    Sample s;s.sequence=7;s.handle=((world+1)<<20)|7;s.world=world;s.turn=turn;s.command=2;
    s.position={position,0,0};s.velocity={10,0,0};s.goal={goal,0,0};s.display=1;s.resim=2;s.stage=3;return s;
}
int main() {
    auto observer=std::make_unique<Trace>(Clock);auto& t=*observer;Batch b;int ids[MaxUnits]={};
    t.Reset(false);const int before=clockCalls;
    t.Track(7,1,2,1,0);t.Issued(7,0,Order::Move,2,0,0,{},{100,0,0});t.Observe(State(1,0));
    t.Pulse(1,2,3,20,true);t.Timed(Phase::Hunt,0,0,now);
    Check(t.Begin()==0 && t.Tracked(ids)==0 && !t.Drain(b,true) && clockCalls==before,"disabled observation avoids clocks, samples and buffers");
    t.Reset(true);t.Track((144<<20)|7,1,5,1,10);t.Track((145<<20)|7,1,6,1,11);
    Check(t.Tracked(ids)==1 && ids[0]==7,"tracked identity ignores per-world slot bits without creating duplicate units");
    t.Issued((145<<20)|7,20,Order::Move,2,0,(24<<20)|8,{100,0,0},{130,0,0});t.Drain(b,true);
    Check(b.count==2 && Count(b,Kind::Track)==1 && Count(b,Kind::Order)==1,"record only accepted tracking and actually issued orders");
    Check(b.events[1].cohort==6 && b.events[1].mode==1 && b.events[1].otherWho==8 && b.events[1].goalError==30,"Group order records retain cohort, stable target identity and destination change");
    t.Reset(true);t.Track(7,1,1,1,0);t.Drain(b,true);
    t.Observe(State(1,20));t.Observe(State(0,20));t.Observe(State(2,20));t.Drain(b,true);
    Check(b.deltas==0 && Count(b,Kind::WorldDelta)==0,"matching native turns with different local handles produce no mismatch");
    t.Observe(State(1,21,0,130));t.Observe(State(0,21));t.Drain(b,true);
    Check(Count(b,Kind::WorldDelta)==1 && b.events[0].goalError==30 && b.events[0].positionError==0,"destination divergence is visible even before craft positions differ");
    Check(b.events[0].previous==2 && b.events[0].command==2,"same Go To command number does not conceal a changed formation destination");
    t.Observe(State(0,22));t.Observe(State(1,23,100));t.Drain(b,true);
    Check(b.deltas==0,"different simulation turns are never compared as a correction");
    Advance(1001);t.Observe(State(0,23));t.Drain(b,true);
    Check(Count(b,Kind::WorldDelta)==1 && b.events[0].positionError==100,"late authoritative sample compares the retained predicted turn");
    for(int i=0;i<100;++i) t.Observe(State(1,23,100));t.Drain(b,true);
    Check(b.deltas==100 && Count(b,Kind::WorldDelta)==0,"repeated same-world deviations are counted but rate limited per tracked unit");
    t.Reset(true);t.Track(7,1,1,1,0);t.Drain(b,true);
    t.Observe(State(1,2,100));t.Observe(State(1,2+History));t.Observe(State(0,2));t.Drain(b,true);
    Check(b.deltas==0,"history wrap cannot pair an overwritten slot with the wrong native turn");
    auto invalid=State(0,2);invalid.position.x=std::numeric_limits<float>::quiet_NaN();t.Observe(invalid);
    invalid=State(3,2);t.Observe(invalid);t.Drain(b,true);
    Check(b.samples[0]==0 && b.samples[1]==0 && b.samples[2]==0,"invalid positions and unsupported worlds are ignored");
    t.Reset(true);t.Track(7,1,1,1,0);t.Drain(b,true);
    t.Observe(State(1,10,10));t.Pulse(1,2,3,20,true);
    t.Observe(State(2,12,11));Advance(30);t.Pulse(2,1,4,20,true);t.Drain(b,true);
    Check(Count(b,Kind::DisplayDelta)==0,"ordinary movement across a display-world swap is extrapolated by native turn distance");
    t.Observe(State(1,12,14));Advance(30);t.Pulse(1,2,4,20,true);t.Drain(b,true);
    Check(Count(b,Kind::DisplayDelta)==1 && b.events[0].positionError==3,"unexplained display-swap displacement is recorded with both worlds and turns");
    Advance(200);t.Pulse(1,2,3,20,true);t.Drain(b,true);
    Check(b.uiGaps==1 && Count(b,Kind::UiGap)==1,"UI timer stalls are labelled as UI gaps, separate from world displacement");
    t.Pulse(1,2,3,20,false);Advance(10000);t.Pulse(1,2,3,20,true);t.Drain(b,true);
    Check(b.uiGaps==0,"a menu/inactive interval cannot be misreported as a gameplay UI stall");
    t.Reset(true);t.Request(RequestStage::UiKey,1,-1,1,6,0,-1);Advance(40);
    const auto id=t.Request(RequestStage::Captured,1,0,1,6,6,1,7);Advance(2400);
    {
        RequestContext context(id);
        t.Request(RequestStage::ApplyBegin,0,50,1,6,6,1,7);Advance(300);
        t.Request(RequestStage::HuntStart,0,50,1,6,6,1,7);t.Track(7,1,2,1,50);
        t.Issued(7,50,Order::Move,2,0,0,{},{100,0,0});
        t.Request(RequestStage::Applied,0,50,1,6,6,1,7);
    }
    t.Drain(b,true);
    Check(id!=0 && b.events[1].request==id && b.events[2].request==id && b.events[3].request==id && b.events[5].request==id,
        "capture, simulation application, Hunt start and first order share a local correlation identity");
    Check(b.events[2].ms-b.events[1].ms==2400 && b.events[5].ms-b.events[2].ms==300,
        "wall timestamps distinguish a 2.4-second input queue delay from 300ms before the first native order");
    Check(requestId==0,"request context cannot leak into subsequent automatic formation orders");
    t.Reset(true);const auto start=t.Begin();Advance(25);t.Timed(Phase::Hunt,0,123,start);t.Drain(b,true);
    const auto& timing=b.timing[static_cast<int>(Phase::Hunt)];
    Check(timing.calls==1 && timing.total==25000 && timing.maximum==25000,"phase timing uses local elapsed microseconds");
    Check(Count(b,Kind::Slow)==1 && b.events[0].turn==123 && b.events[0].world==0,"slow Hunt scope preserves diagnostic turn/world provenance");
    const auto logging=t.Begin();Advance(50);t.Timed(Phase::Log,0,1,logging);t.Drain(b,true);
    Check(Count(b,Kind::Slow)==0 && b.timing[static_cast<int>(Phase::Log)].maximum==50000,"diagnostic file-write time is measured separately without recursive slow events");
    t.Reset(true);for(int i=1;i<=MaxUnits+10;++i) t.Track(i,1,1,1,0);t.Drain(b,true);
    Check(b.tracked==MaxUnits && b.dropped==10,"unit tracking has an explicit fixed cap and reports skipped tracking attempts");
    for(int i=0;i<QueueSize+20;++i) t.Issued(1,i,Order::Move,2,0,0,{},{});t.Drain(b,true);
    Check(b.count==QueueSize && b.dropped==20,"queue overflow is counted and never grows or blocks simulation");
    t.Reset(true);t.Track(7,1,1,1,0);int emitted=0;std::uint64_t lost=0;
    for(int part=0;part<LogBudget/64+3;++part) {
        for(int i=0;i<64;++i) t.Issued(7,i,Order::Move,2,0,0,{},{});
        t.Drain(b,true);emitted+=b.count;lost+=b.dropped;
    }
    Check(emitted==LogBudget && lost>0 && b.remaining==0,"entire capture event budget is bounded independently of drains");
    t.Reset(true);bool batchesValid=true;
    for(int i=0;i<MaxBatches;++i) if(!t.Drain(b,true)) batchesValid=false;
    Check(batchesValid,"bounded summary interval remains available through its final batch");
    Check(b.finished && !t.Enabled() && !t.Drain(b,true),"summary budget stops the whole observer instead of writing forever");
    t.Reset(true);Check(t.Tracked(ids)==0,"new mission clears all local diagnostic identities and historical samples");
    std::printf("PASS: %d bounded motion correlation, timing and disabled-observer checks.\n",checks);
}
