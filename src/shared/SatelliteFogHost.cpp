// Satellite-only fog and sight range (T-615). The map's sky (its fog and sight
// range) and the gameprefs limits on it are changed while the view is active
// and restored on exit; no simulation state, save field or ordinary view
// setting is touched.
#include <ScriptUtils.h>
#include "SatelliteFog.h"
#include "SatelliteFogHost.h"
#include "SatelliteRtsHost.h"
#include "VrvLog.h"

namespace vrv { namespace satfog {
namespace {
State gState;
Sky gSky;
bool gStarted=false;
// The live sky (SatelliteFog.h SkyCommands): the map's fog itself.
void SendSky(bool satellite,bool missionEnd) {
    const auto cfg=satrts::CurrentSettings();
    const SkyOutput out=SkyCommands(satellite,cfg.fog!=0,cfg.fogDistance,gSky,missionEnd);
    for(int i=0;i<out.count;i++) {
        IFace_ConsoleCmd(out.line[i]);
        VrvLog("Satellite fog: %s",out.line[i]);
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
    const Values current=Read();
    const auto cfg=satrts::CurrentSettings();
    const auto out=Apply(satellite,cfg.fog!=0,cfg.fogDistance,current,gState);
    if(!out.write)return;
    Write(out.values,current);
    VrvLog("Satellite fog: %s, range %.0f m, fog %.0f..%.0f",satellite?"active":"restored",
        out.values.visibility,out.values.minFog,out.values.maxFog);
}
}
void Begin(){gState=State();gSky=Sky();gStarted=true;}
void Update(){
    if(!gStarted||GetCurWorld()!=0)return;
    const bool satellite=satrts::IsSatelliteActive();
    if(!satellite&&!gState.savedValid&&!gSky.saved)return;
    ApplyOnce(satellite);
    SendSky(satellite,false);
}
void Release(){
    if(!gStarted)return;
    if(gState.savedValid)ApplyOnce(false);
    SendSky(false,true);
    gState=State();gSky=Sky();gStarted=false;
}
} }
