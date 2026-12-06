#pragma once
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <mutex>

// Local observation only: fixed storage, no game writes, no snapshot state.
// Simulation callbacks never wait for the UI and never perform file I/O here.
namespace vrv { namespace motion {
constexpr int MaxUnits=16, History=64, QueueSize=128, LogBudget=4096, MaxBatches=900;
enum class Phase {Mission, Orders, Hunt, World, Log, HuntStart, InputApply,
    OrdersInput, Heal, Targeting, NewUnits, GroupRefresh, Fighters, Scavengers, Defense, Automation,
    Director, BaseLayout, AiDispatch, CpuTactics, Portals, Attachments, WorldRules, Carriers, Radio, Aces,
    RecyInvulnerability, Gameover, PlayerRestore, ScavengerManagement, FreePods, HunterUpdate,
    OverlayPublish, Count};
enum class Kind {Track, Order, WorldDelta, DisplayDelta, Slow, UiGap, Request};
enum class Order {Move, Attack, Restore, Repair};
enum class RequestStage {UiKey, Captured, ApplyBegin, Applied, NativeAdopt, HuntStart};
inline thread_local std::uint64_t requestId=0;
class RequestContext {
    std::uint64_t previous_;
public:
    explicit RequestContext(std::uint64_t id):previous_(requestId) {requestId=id;}
    ~RequestContext() {requestId=previous_;}
};
struct Vec {float x=0,y=0,z=0;};
inline float Distance(Vec a,Vec b) {
    const float x=a.x-b.x,y=a.y-b.y,z=a.z-b.z;return std::sqrt(x*x+y*y+z*z);
}
inline bool Finite(Vec v) {return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);}
struct Sample {
    int sequence=0,handle=0,world=-1,turn=-1,command=-1,who=0,display=-1,resim=-1,stage=-1;
    Vec position,velocity,goal;
};
struct Event {
    Kind kind=Kind::Track;Phase phase=Phase::Mission;
    std::uint64_t ms=0,micros=0,request=0;
    int sequence=0,handle=0,team=0,cohort=0,mode=0,world=-1,turn=-1;
    int previous=-1,command=-1,who=0,otherWho=0,display=-1,resim=-1,stage=-1,count=0;
    float positionError=0,velocityError=0,goalError=0;
    Vec goal,previousGoal;
};
struct Timing {std::uint64_t calls=0,total=0,maximum=0;};
// T-1066: a slow frame carried ten simulation turns and no existing VRV timer
// covered the DLL's own per-turn work (Update() sits outside every Phase
// scope), so the 800 ms frame could not be split between the UI tick, that
// work and the engine. Updated by Update() on the simulation thread and reset
// by the UI tick that logs the frame; relaxed atomics keep the counter safe
// when prediction worlds call the same DLL.
struct TurnCost {
    std::atomic<std::uint64_t> total{0},maximum{0};
    std::atomic<std::uint32_t> calls{0};
    void Add(std::uint64_t Micros) {
        total.fetch_add(Micros,std::memory_order_relaxed);
        calls.fetch_add(1,std::memory_order_relaxed);
        auto peak=maximum.load(std::memory_order_relaxed);
        while(Micros>peak && !maximum.compare_exchange_weak(peak,Micros,std::memory_order_relaxed)) {}
    }
    void Take(std::uint64_t& Total,std::uint64_t& Maximum,std::uint32_t& Calls) {
        Total=total.exchange(0,std::memory_order_relaxed);
        Maximum=maximum.exchange(0,std::memory_order_relaxed);
        Calls=calls.exchange(0,std::memory_order_relaxed);
    }
};
inline TurnCost turnCost;
struct Batch {
    Event events[QueueSize];int count=0,tracked=0,remaining=0;
    bool finished=false;
    std::uint64_t ms=0,dropped=0,orders=0,deltas=0,uiGaps=0,samples[3]={};
    Timing timing[static_cast<int>(Phase::Count)];
};
class Trace {
public:
    using Clock=std::uint64_t (*)();
    static std::uint64_t Now() {
        return static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count());
    }
private:
    struct Unit {
        int sequence=0,handle=0,team=0,cohort=0,mode=0;
        Sample history[3][History],latest[3],displayed;
        bool compared[3]={};std::uint64_t reported[3]={};
    };
    std::atomic<bool> enabled_{false};
    std::atomic<std::uint64_t> dropped_{0},start_{0};
    Clock clock_;
    std::mutex mutex_;
    Unit units_[MaxUnits];int count_=0,queued_=0,remaining_=LogBudget,batches_=0;
    Event events_[QueueSize];Batch totals_;
    std::uint64_t flushed_=0,ui_=0,lastGap_=0,slow_[static_cast<int>(Phase::Count)]={};
    std::uint64_t nextRequest_=0;
    bool uiActive_=false,gapSeen_=false,slowSeen_[static_cast<int>(Phase::Count)]={};
    std::uint64_t Millis() const {return (clock_()-start_.load(std::memory_order_relaxed))/1000;}
    Unit* Find(int sequence) {for(int i=0;i<count_;++i) if(units_[i].sequence==sequence) return &units_[i];return nullptr;}
    Event Base(const Unit& u,Kind kind,int turn,int world) const {
        Event e;e.kind=kind;e.ms=Millis();e.sequence=u.sequence;e.handle=u.handle;
        e.team=u.team;e.cohort=u.cohort;e.mode=u.mode;e.turn=turn;e.world=world;e.request=requestId;return e;
    }
    void Push(Event e) {
        if(queued_>=QueueSize || remaining_<=0) {++dropped_;return;}
        events_[queued_++]=e;--remaining_;
    }
    void Compare(Unit& u,const Sample& reference,const Sample& prediction) {
        if(reference.turn!=prediction.turn || reference.turn<0) return;
        const float p=Distance(reference.position,prediction.position),v=Distance(reference.velocity,prediction.velocity);
        const float g=Distance(reference.goal,prediction.goal);
        if(p<0.5f && v<1.0f && g<1.0f && reference.command==prediction.command && reference.who==prediction.who) return;
        ++totals_.deltas;
        const int world=prediction.world;const auto now=Millis();
        if(u.compared[world] && now-u.reported[world]<1000) return;
        u.compared[world]=true;u.reported[world]=now;
        auto e=Base(u,Kind::WorldDelta,prediction.turn,world);
        e.positionError=p;e.velocityError=v;e.goalError=g;e.previous=reference.command;e.command=prediction.command;
        e.who=reference.who;e.otherWho=prediction.who;e.goal=prediction.goal;e.previousGoal=reference.goal;
        e.display=prediction.display;e.resim=prediction.resim;e.stage=prediction.stage;Push(e);
    }
public:
    explicit Trace(Clock clock=Now):clock_(clock) {}
    bool Enabled() const {return enabled_.load(std::memory_order_relaxed);}
    void Reset(bool enabled) {
        enabled_.store(false,std::memory_order_relaxed);
        std::lock_guard<std::mutex> lock(mutex_);
        for(auto& u:units_) u=Unit{};
        count_=queued_=batches_=0;nextRequest_=0;remaining_=LogBudget;totals_=Batch{};dropped_=0;
        flushed_=ui_=lastGap_=0;uiActive_=gapSeen_=false;for(auto& t:slow_) t=0;for(auto& seen:slowSeen_) seen=false;
        start_.store(clock_(),std::memory_order_relaxed);enabled_.store(enabled,std::memory_order_relaxed);
    }
    void Track(int handle,int team,int cohort,int mode,int controllerTurn) {
        if(!Enabled() || !(handle&0xfffff)) return;
        std::unique_lock<std::mutex> lock(mutex_,std::try_to_lock);if(!lock.owns_lock()) {++dropped_;return;}
        const int sequence=handle&0xfffff;auto* u=Find(sequence);
        if(u) {u->handle=handle;u->team=team;u->cohort=cohort;u->mode=mode;return;}
        if(count_>=MaxUnits) {++dropped_;return;}
        u=&units_[count_++];u->sequence=sequence;u->handle=handle;u->team=team;u->cohort=cohort;u->mode=mode;
        Push(Base(*u,Kind::Track,controllerTurn,0));
    }
    std::uint64_t Request(RequestStage stage,int world,int turn,int team,int key,int count,int mode,int sequence=0,std::uint64_t id=0) {
        if(!Enabled()) return 0;
        std::unique_lock<std::mutex> lock(mutex_,std::try_to_lock);if(!lock.owns_lock()) {++dropped_;return 0;}
        if(stage==RequestStage::Captured) id=++nextRequest_;
        Event e;e.kind=Kind::Request;e.ms=Millis();e.previous=static_cast<int>(stage);e.world=world;e.turn=turn;e.team=team;
        e.command=key;e.count=count;e.mode=mode;e.sequence=sequence&0xfffff;e.request=id?id:requestId;Push(e);return e.request;
    }
    void Issued(int handle,int controllerTurn,Order order,int previous,int previousWho,int who,Vec oldGoal,Vec goal) {
        if(!Enabled()) return;
        std::unique_lock<std::mutex> lock(mutex_,std::try_to_lock);if(!lock.owns_lock()) {++dropped_;return;}
        auto* u=Find(handle&0xfffff);if(!u) return;
        ++totals_.orders;auto e=Base(*u,Kind::Order,controllerTurn,0);
        e.previous=previous;e.command=static_cast<int>(order);e.who=previousWho&0xfffff;e.otherWho=who&0xfffff;
        e.previousGoal=oldGoal;e.goal=goal;e.goalError=Distance(oldGoal,goal);Push(e);
    }
    int Tracked(int (&sequences)[MaxUnits]) {
        if(!Enabled()) return 0;
        std::unique_lock<std::mutex> lock(mutex_,std::try_to_lock);if(!lock.owns_lock()) {++dropped_;return 0;}
        for(int i=0;i<count_;++i) sequences[i]=units_[i].sequence;return count_;
    }
    void Observe(const Sample& s) {
        if(!Enabled() || s.world<0 || s.world>2 || s.turn<0 || !Finite(s.position) || !Finite(s.velocity) || !Finite(s.goal)) return;
        std::unique_lock<std::mutex> lock(mutex_,std::try_to_lock);if(!lock.owns_lock()) {++dropped_;return;}
        auto* u=Find(s.sequence);if(!u) return;
        u->history[s.world][s.turn%History]=s;u->latest[s.world]=s;++totals_.samples[s.world];
        if(s.world==0) {
            for(int w=1;w<3;++w) Compare(*u,s,u->history[w][s.turn%History]);
        } else Compare(*u,u->history[0][s.turn%History],s);
    }
    void Pulse(int display,int resim,int stage,int tps,bool active) {
        if(!Enabled()) return;
        std::unique_lock<std::mutex> lock(mutex_,std::try_to_lock);if(!lock.owns_lock()) {++dropped_;return;}
        const auto now=Millis();
        if(active && uiActive_ && now-ui_>150) {
            ++totals_.uiGaps;
            if(!gapSeen_ || now-lastGap_>=1000) {Event e;e.kind=Kind::UiGap;e.ms=now;e.micros=(now-ui_)*1000;Push(e);lastGap_=now;gapSeen_=true;}
        }
        ui_=now;uiActive_=active;
        if(!active || display<0 || display>2 || tps<=0) return;
        for(int i=0;i<count_;++i) {
            auto& u=units_[i];const auto& next=u.latest[display];const auto& old=u.displayed;
            if(next.turn>=0 && old.turn>=0 && next.world!=old.world) {
                const int dt=next.turn-old.turn;
                if(dt>=-2 && dt<=2) {
                    const float seconds=static_cast<float>(dt)/tps;
                    const Vec expected{old.position.x+old.velocity.x*seconds,old.position.y+old.velocity.y*seconds,old.position.z+old.velocity.z*seconds};
                    const float error=Distance(expected,next.position);
                    if(error>=0.25f) {auto e=Base(u,Kind::DisplayDelta,next.turn,display);e.previous=old.world;e.command=old.turn;
                        e.positionError=error;e.display=display;e.resim=resim;e.stage=stage;Push(e);}
                }
            }
            u.displayed=next;
        }
    }
    std::uint64_t Begin() const {return Enabled()?clock_():0;}
    void Timed(Phase phase,int world,int turn,std::uint64_t begin) {
        if(!Enabled() || !begin) return;
        const auto elapsed=clock_()-begin;
        std::unique_lock<std::mutex> lock(mutex_,std::try_to_lock);if(!lock.owns_lock()) {++dropped_;return;}
        const int index=static_cast<int>(phase);if(index<0 || index>=static_cast<int>(Phase::Count)) return;
        auto& t=totals_.timing[index];++t.calls;t.total+=elapsed;if(elapsed>t.maximum) t.maximum=elapsed;
        const auto now=Millis();
        if(phase!=Phase::Log && elapsed>=20000 && (!slowSeen_[index] || now-slow_[index]>=1000)) {
            Event e;e.kind=Kind::Slow;e.phase=phase;e.ms=now;e.micros=elapsed;e.world=world;e.turn=turn;Push(e);slow_[index]=now;
            slowSeen_[index]=true;
        }
    }
    bool Drain(Batch& out,bool force=false) {
        if(!Enabled()) return false;
        std::lock_guard<std::mutex> lock(mutex_);const auto now=Millis();
        if(!force && now-flushed_<2000) return false;
        out=totals_;out.count=queued_;out.tracked=count_;out.remaining=remaining_;out.ms=now;out.dropped=dropped_.exchange(0);
        for(int i=0;i<queued_;++i) out.events[i]=events_[i];
        out.finished=++batches_>=MaxBatches;
        if(out.finished) enabled_.store(false,std::memory_order_relaxed);
        totals_=Batch{};queued_=0;flushed_=now;return true;
    }
};
inline Trace trace;
class Scope {
    Phase phase_;int world_,turn_;std::uint64_t begin_;
public:
    Scope(Phase phase,int world,int turn):phase_(phase),world_(world),turn_(turn),begin_(trace.Begin()) {}
    ~Scope() {trace.Timed(phase_,world_,turn_,begin_);}
};
} }
