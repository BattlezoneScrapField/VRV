// Satellite-only fog and sight range (T-615). The map's sky (its fog and sight
// range) and the gameprefs limits on it are changed while the view is active
// and restored on exit; no simulation state, save field or ordinary view
// setting is touched.
#include <ScriptUtils.h>
#include "SatelliteFog.h"
#include "SatelliteFogHost.h"
#include "SatelliteRtsHost.h"
#include "VrvLog.h"
#include <chrono>
#include <cstdint>

namespace vrv { namespace satfog {
namespace {
State gState;
Sky gSky;
bool gStarted=false;
bool gLastAppliedValid=false,gLastSat=false,gLastFogOn=false;
int gLastFogDist=-1;
std::uint64_t gSkyCmdCount=0,gSkyCmdUs=0,gPrefWriteUs=0,gPrefWrites=0;

std::uint64_t NowUs() {
    return static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count());
}
// The live sky (SatelliteFog.h SkyCommands): the map's fog itself.
// P1-B03: Measure individual sky command durations to isolate native sky/terrain stalls.
void SendSky(bool satellite,bool missionEnd) {
    const auto cfg=satrts::CurrentSettings();
    const SkyOutput out=SkyCommands(satellite,cfg.fog!=0,cfg.fogDistance,gSky,missionEnd);
    for(int i=0;i<out.count;i++) {
        const auto t0=NowUs();
        IFace_ConsoleCmd(out.line[i]);
        const auto dtUs=NowUs()-t0;
        ++gSkyCmdCount;gSkyCmdUs+=dtUs;
        VrvLog("Satellite fog: %s (%.2f ms)",out.line[i],static_cast<double>(dtUs)/1000.0);
    }
}
Values Read() {return {IFace_GetFloat("gameprefs.MinFogRange"),IFace_GetFloat("gameprefs.MaxFogRange"),
    IFace_GetFloat("gameprefs.MaxVisibility")};}
void Write(const Values& value,const Values& before) {
    if(value.minFog!=before.minFog)IFace_SetFloat("gameprefs.MinFogRange",value.minFog);
    if(value.maxFog!=before.maxFog)IFace_SetFloat("gameprefs.MaxFogRange",value.maxFog);
    if(value.visibility!=before.visibility)IFace_SetFloat("gameprefs.MaxVisibility",value.visibility);
}
void ApplyOnce(bool satellite) {
    const auto cfg=satrts::CurrentSettings();
    const bool fogOn=cfg.fog!=0;
    if(gLastAppliedValid && gLastSat==satellite && gLastFogOn==fogOn && gLastFogDist==cfg.fogDistance)return;
    const auto t0=NowUs();
    const Values current=Read();
    const auto out=Apply(satellite,fogOn,cfg.fogDistance,current,gState);
    gLastAppliedValid=true;gLastSat=satellite;gLastFogOn=fogOn;gLastFogDist=cfg.fogDistance;
    if(!out.write)return;
    Write(out.values,current);
    const auto dtUs=NowUs()-t0;
    ++gPrefWrites;gPrefWriteUs+=dtUs;
    VrvLog("Satellite fog: %s, range %.0f m, fog %.0f..%.0f (%.2f ms)",satellite?"active":"restored",
        out.values.visibility,out.values.minFog,out.values.maxFog,static_cast<double>(dtUs)/1000.0);
}
}
void Begin(){
    gState=State();gSky=Sky();gStarted=true;
    gLastAppliedValid=false;gLastSat=false;gLastFogOn=false;gLastFogDist=-1;
    gSkyCmdCount=gSkyCmdUs=gPrefWriteUs=gPrefWrites=0;
}
void Update(){
    if(!gStarted||GetCurWorld()!=0)return;
    const bool satellite=satrts::IsSatelliteActive();
    if(!satellite&&!gState.savedValid&&!gSky.saved)return;
    ApplyOnce(satellite);
    SendSky(satellite,false);
}
void Release(){
    if(!gStarted)return;
    gLastAppliedValid=false;
    if(gState.savedValid)ApplyOnce(false);
    SendSky(false,true);
    if(gSkyCmdCount>0 || gPrefWrites>0) {
        VrvLog("Satellite fog profile: skyCmds=%llu (%.2f ms total), prefTransitions=%llu (%.2f ms total)",
            static_cast<unsigned long long>(gSkyCmdCount),static_cast<double>(gSkyCmdUs)/1000.0,
            static_cast<unsigned long long>(gPrefWrites),static_cast<double>(gPrefWriteUs)/1000.0);
    }
    gState=State();gSky=Sky();gStarted=false;
    gLastAppliedValid=false;
}
} }
