#ifndef VRV_JET_TRACE_H
#define VRV_JET_TRACE_H

#include <atomic>
#include <cstdlib>
#include <mutex>

// Read-only, opt-in counters. Native physics callbacks never write a log or
// allocate memory. The lockstep DLL drains them once per game second.
namespace vrv { namespace jet {
struct TraceWorld {
    unsigned physical=0, skipped=0, held=0, pushed=0, invalidTime=0, copies=0, jetCopies=0;
};
struct TraceEvent { int world=0,turn=0,held=0,pushed=0,burnLeft=0; };
struct TraceSample {
    unsigned encoded=0, encodedHeld=0, decoded=0, decodedHeld=0;
    TraceWorld world[3];
    TraceEvent events[32];
    unsigned eventCount=0,eventDropped=0;
};
class Trace {
    struct Counters {
        std::atomic<unsigned> physical{0}, skipped{0}, held{0}, pushed{0}, invalidTime{0}, copies{0}, jetCopies{0};
    };
    std::atomic<bool> enabled_;
    std::atomic<unsigned> encoded_{0}, encodedHeld_{0}, decoded_{0}, decodedHeld_{0};
    Counters world_[3];
    std::mutex eventMutex_;
    TraceEvent events_[32];
    unsigned eventCount_=0;
    std::atomic<unsigned> eventDropped_{0};
    bool eventSeen_[3]={};
    TraceEvent lastEvent_[3];
    static bool FromEnvironment() {
        char value[8]={};size_t length=0;
        return getenv_s(&length,value,sizeof(value),"VRV_JET_TRACE")==0 && length==2 && value[0]=='1';
    }
    static Counters* At(Counters (&world)[3],int index) {
        return index>=0 && index<3 ? &world[index] : nullptr;
    }
public:
    explicit Trace(bool enabled=FromEnvironment()) : enabled_(enabled) {}
    bool Enabled() const { return enabled_.load(std::memory_order_relaxed); }
    void Enable() { enabled_.store(true,std::memory_order_relaxed); }
    void Encode(bool held) {
        if(!Enabled()) return;
        encoded_.fetch_add(1,std::memory_order_relaxed);
        if(held) encodedHeld_.fetch_add(1,std::memory_order_relaxed);
    }
    void Decode(bool held) {
        if(!Enabled()) return;
        decoded_.fetch_add(1,std::memory_order_relaxed);
        if(held) decodedHeld_.fetch_add(1,std::memory_order_relaxed);
    }
    void Physics(int world,bool physical,bool held,bool pushed,bool validTime) {
        if(!Enabled()) return;
        auto* c=At(world_,world);if(!c) return;
        (physical?c->physical:c->skipped).fetch_add(1,std::memory_order_relaxed);
        if(held) c->held.fetch_add(1,std::memory_order_relaxed);
        if(pushed) c->pushed.fetch_add(1,std::memory_order_relaxed);
        if(!validTime) c->invalidTime.fetch_add(1,std::memory_order_relaxed);
    }
    void Copy(int world,bool jetState) {
        if(!Enabled()) return;
        if(auto* c=At(world_,world)) {
            c->copies.fetch_add(1,std::memory_order_relaxed);
            if(jetState) c->jetCopies.fetch_add(1,std::memory_order_relaxed);
        }
    }
    void Event(int world,int turn,bool held,bool pushed,int burnLeft) {
        if(!Enabled() || world<0 || world>=3 || turn<0) return;
        if(!eventMutex_.try_lock()) {eventDropped_.fetch_add(1,std::memory_order_relaxed);return;}
        const TraceEvent next{world,turn,held?1:0,pushed?1:0,burnLeft};
        const auto& last=lastEvent_[world];
        if(!eventSeen_[world] || last.held!=next.held || last.pushed!=next.pushed ||
            (turn-last.turn)>=10 || turn<last.turn) {
            if(eventCount_<32) events_[eventCount_++]=next;
            else eventDropped_.fetch_add(1,std::memory_order_relaxed);
            lastEvent_[world]=next;eventSeen_[world]=true;
        }
        eventMutex_.unlock();
    }
    TraceSample Take() {
        TraceSample out;
        {
            std::lock_guard<std::mutex> lock(eventMutex_);
            out.eventCount=eventCount_;
            for(unsigned i=0;i<eventCount_;++i) out.events[i]=events_[i];
            eventCount_=0;
        }
        out.eventDropped=eventDropped_.exchange(0,std::memory_order_relaxed);
        out.encoded=encoded_.exchange(0,std::memory_order_relaxed);
        out.encodedHeld=encodedHeld_.exchange(0,std::memory_order_relaxed);
        out.decoded=decoded_.exchange(0,std::memory_order_relaxed);
        out.decodedHeld=decodedHeld_.exchange(0,std::memory_order_relaxed);
        for(int w=0;w<3;++w) {
            auto& src=world_[w];auto& dst=out.world[w];
            dst.physical=src.physical.exchange(0,std::memory_order_relaxed);
            dst.skipped=src.skipped.exchange(0,std::memory_order_relaxed);
            dst.held=src.held.exchange(0,std::memory_order_relaxed);
            dst.pushed=src.pushed.exchange(0,std::memory_order_relaxed);
            dst.invalidTime=src.invalidTime.exchange(0,std::memory_order_relaxed);
            dst.copies=src.copies.exchange(0,std::memory_order_relaxed);
            dst.jetCopies=src.jetCopies.exchange(0,std::memory_order_relaxed);
        }
        return out;
    }
};
inline Trace jetTrace;
} }
#endif
