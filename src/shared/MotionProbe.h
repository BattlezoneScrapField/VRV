#pragma once
#include <ScriptUtils.h>
#include "MotionTrace.h"
#include "EngineJet.h"
#include "VrvLog.h"
#include <cstdarg>
#include <cstdio>

namespace vrv { namespace motion {
struct Meta {int display=-1,resim=-1,stage=-1,tps=0;};
inline unsigned char* engine=nullptr;
inline bool metadata=false;
inline Meta ReadMeta() {
    Meta m;if(!metadata) return m;
    // T-401: RVA 0x45d738 is a native float quantity (maxss/movss/comiss in public185,
    // recorded raw int values 1142702080 / 1145774080). Native field semantics review
    // (metadata-native-refs.json and AUDIT.md) rejects float-as-world metadata.
    // Unsupported context is explicit unknown (-1).
    m.display=-1;
    m.resim=-1;
    m.stage=*reinterpret_cast<const int*>(engine+0xa87bce0);
    auto* clock=*reinterpret_cast<unsigned char**>(engine+0x4c8e18);
    if(clock && vrv::messages::Readable(clock,0xcc)) {
        const float tps=*reinterpret_cast<const float*>(clock+0xc8);
        if(std::isfinite(tps) && tps>=1 && tps<=1000) m.tps=static_cast<int>(tps);
    }
    return m;
}
inline void InitializeProbe() {
    trace.Reset(DoesFileExist("vrv_motion_trace.enable.txt"));
    engine=reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
    metadata=trace.Enabled() && vrv::physics::JetBindingsReader(reinterpret_cast<HMODULE>(engine)) &&
        vrv::messages::Readable(engine+0x45d730,0x18) && vrv::messages::Readable(engine+0xa87bce0,4) &&
        vrv::messages::Readable(engine+0x4c8e18,4);
    if(trace.Enabled()) {
        SYSTEMTIME utc;GetSystemTime(&utc);
        VrvLog("MotionTrace start v=1 utc=%04u-%02u-%02uT%02u:%02u:%02uZ metadata=%d units=%d eventCap=%d batches=%d; controllerTurn and nativeTurn are separate clocks",
            utc.wYear,utc.wMonth,utc.wDay,utc.wHour,utc.wMinute,utc.wSecond,metadata?1:0,MaxUnits,LogBudget,MaxBatches);
    }
}
inline Vec ReadVector(const Vector& v) {return {v.x,v.y,v.z};}
// Reuse the established native world boundary. Never switch worlds to inspect
// one, and validate the SDK sequence round trip in the world being sampled.
inline void SampleWorld(int world,int turn) {
    if(!trace.Enabled() || world<0 || world>2 || turn<0) return;
    const auto meta=ReadMeta();int sequences[MaxUnits]={};const int count=trace.Tracked(sequences);
    for(int i=0;i<count;++i) {
        const Handle h=GetHandle(sequences[i]);
        if(!h || (h&0xfffff)!=sequences[i] || !IsAround(h) || !IsAlive2(h)) continue;
        Sample s;s.sequence=sequences[i];s.handle=h;s.world=world;s.turn=turn;
        Vector position(0,0,0);GetPosition(h,position);s.position=ReadVector(position);
        s.velocity=ReadVector(GetVelocity(h));s.goal=ReadVector(GetCurrentCommandWhere(h));
        s.command=GetCurrentCommand(h);s.who=GetCurrentWho(h)&0xfffff;
        s.display=meta.display;s.resim=meta.resim;s.stage=meta.stage;trace.Observe(s);
    }
}
inline void PulseProbe() {
    if(!trace.Enabled()) return;
    const auto meta=ReadMeta();
    trace.Pulse(meta.display,meta.resim,meta.stage,meta.tps,
        IFace_IsActive("StatusPanel") && IFace_GetInteger("options.entered")==0);
}
inline void Append(char* output,size_t capacity,size_t& length,const char* format,...) {
    if(length>=capacity-1) return;
    va_list args;va_start(args,format);const int n=std::vsnprintf(output+length,capacity-length,format,args);va_end(args);
    if(n>0) length+=(static_cast<size_t>(n)<capacity-length)?static_cast<size_t>(n):capacity-length-1;
}
inline const char* PhaseName(Phase phase) {
    switch(phase) {case Phase::Mission:return "mission";case Phase::Orders:return "orders";case Phase::Hunt:return "hunt";
        case Phase::World:return "world_features";case Phase::Log:return "diagnostic_write";
        case Phase::HuntStart:return "hunt_start";case Phase::InputApply:return "input_apply";
        case Phase::OrdersInput:return "orders_input";case Phase::Heal:return "heal";
        case Phase::Targeting:return "targeting";case Phase::NewUnits:return "new_units";
        case Phase::GroupRefresh:return "group_refresh";case Phase::Fighters:return "fighters";
        case Phase::Scavengers:return "scavengers";case Phase::Defense:return "defense";
        case Phase::Automation:return "automation";case Phase::Director:return "director";
        case Phase::BaseLayout:return "base_layout";case Phase::AiDispatch:return "ai_dispatch";
        case Phase::CpuTactics:return "cpu_tactics";case Phase::Portals:return "portals";
        case Phase::Attachments:return "attachments";case Phase::WorldRules:return "world_rules";
        case Phase::Carriers:return "carriers";case Phase::Radio:return "radio";case Phase::Aces:return "aces";
        case Phase::RecyInvulnerability:return "recy_invulnerability";case Phase::Gameover:return "gameover";
        case Phase::PlayerRestore:return "player_restore";case Phase::ScavengerManagement:return "scavenger_management";
        case Phase::FreePods:return "free_pods";case Phase::HunterUpdate:return "hunter_update";
        case Phase::OverlayPublish:return "overlay_publish";
        default:return "unknown";}
}
inline const char* RequestName(int stage) {
    switch(static_cast<RequestStage>(stage)) {
    case RequestStage::UiKey:return "ui_key";case RequestStage::Captured:return "captured";
    case RequestStage::ApplyBegin:return "apply_begin";case RequestStage::Applied:return "applied";
    case RequestStage::NativeAdopt:return "native_adopt";case RequestStage::HuntStart:return "hunt_start";default:return "unknown";}
}
inline void FlushProbe(bool force=false) {
    if(!trace.Enabled()) return;
    Batch batch;if(!trace.Drain(batch,force)) return;
    char output[65536]={};size_t length=0;
    Append(output,sizeof(output),length,"MotionTrace summary tMs=%llu tracked=%d orders=%llu sameTurnDeltas=%llu uiGaps=%llu samples=%llu,%llu,%llu dropped=%llu remaining=%d finished=%d\n",
        batch.ms,batch.tracked,batch.orders,batch.deltas,batch.uiGaps,batch.samples[0],batch.samples[1],batch.samples[2],batch.dropped,batch.remaining,batch.finished?1:0);
    for(int i=0;i<static_cast<int>(Phase::Count);++i) {
        const auto& t=batch.timing[i];if(!t.calls) continue;
        Append(output,sizeof(output),length,"MotionTrace timing tMs=%llu phase=%s calls=%llu totalUs=%llu maxUs=%llu\n",batch.ms,PhaseName(static_cast<Phase>(i)),t.calls,t.total,t.maximum);
    }
    for(int i=0;i<batch.count;++i) {
        const auto& e=batch.events[i];
        switch(e.kind) {
        case Kind::Track:
            Append(output,sizeof(output),length,"MotionTrace track tMs=%llu controllerTurn=%d seq=%d handle=%d team=%d cohort=%d mode=%d\n",e.ms,e.turn,e.sequence,e.handle,e.team,e.cohort,e.mode);break;
        case Kind::Order:
            Append(output,sizeof(output),length,"MotionTrace order tMs=%llu request=%llu controllerTurn=%d seq=%d cohort=%d mode=%d kind=%d previousCmd=%d previousWho=%d nextWho=%d goalStep=%.3f oldGoal=%.2f,%.2f,%.2f nextGoal=%.2f,%.2f,%.2f\n",
                e.ms,e.request,e.turn,e.sequence,e.cohort,e.mode,e.command,e.previous,e.who,e.otherWho,e.goalError,e.previousGoal.x,e.previousGoal.y,e.previousGoal.z,e.goal.x,e.goal.y,e.goal.z);break;
        case Kind::WorldDelta:
            Append(output,sizeof(output),length,"MotionTrace world_delta tMs=%llu nativeTurn=%d seq=%d world=%d display=%d resim=%d stage=%d posError=%.3f velError=%.3f goalError=%.3f authCmd=%d predictedCmd=%d authWho=%d predictedWho=%d authGoal=%.2f,%.2f,%.2f predictedGoal=%.2f,%.2f,%.2f\n",
                e.ms,e.turn,e.sequence,e.world,e.display,e.resim,e.stage,e.positionError,e.velocityError,e.goalError,e.previous,e.command,e.who,e.otherWho,e.previousGoal.x,e.previousGoal.y,e.previousGoal.z,e.goal.x,e.goal.y,e.goal.z);break;
        case Kind::DisplayDelta:
            Append(output,sizeof(output),length,"MotionTrace display_delta tMs=%llu seq=%d fromWorld=%d fromTurn=%d world=%d nativeTurn=%d extrapolatedError=%.3f display=%d resim=%d stage=%d\n",
                e.ms,e.sequence,e.previous,e.command,e.world,e.turn,e.positionError,e.display,e.resim,e.stage);break;
        case Kind::Slow:
            Append(output,sizeof(output),length,"MotionTrace slow tMs=%llu phase=%s world=%d turn=%d durationUs=%llu\n",e.ms,PhaseName(e.phase),e.world,e.turn,e.micros);break;
        case Kind::UiGap:
            Append(output,sizeof(output),length,"MotionTrace ui_gap tMs=%llu durationUs=%llu expectedPollMs=30\n",e.ms,e.micros);break;
        case Kind::Request:
            Append(output,sizeof(output),length,"MotionTrace request tMs=%llu request=%llu stage=%s world=%d controllerTurn=%d team=%d key=%d count=%d mode=%d firstSeq=%d\n",
                e.ms,e.request,RequestName(e.previous),e.world,e.turn,e.team,e.command,e.count,e.mode,e.sequence);break;
        }
    }
    const auto start=trace.Begin();VrvLog("%s",output);trace.Timed(Phase::Log,GetCurWorld(),-1,start);
}
} }
