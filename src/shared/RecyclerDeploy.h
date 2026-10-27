#pragma once
#include <ScriptUtils.h>
#include <AiCmds.h>
#include <algorithm>
#include <cstring>
#include <vector>

namespace vrv { namespace recycler {
inline bool Vehicle(Handle h)
{
    if(!h || !IsAround(h) || !IsAlive2(h) || IsPlayer(h) || IsDeployed(h)) return false;
    char kind[64]{};GetObjInfo(h,Get_GOClass,kind);
    return !_stricmp(kind,"CLASS_RECYCLERVEHICLE") || !_stricmp(kind,"CLASS_RECYCLERVEHICLEH");
}
// Slot 4 is one explicit native order, not a background retry controller.
// Native placement owns the pose/clearance checks. SetPosition on a tracked
// recycler can lift it on every retry and bake that height into its terrain.
inline int Request(int team,std::vector<Handle> units)
{
    if(GetCurWorld()!=0 || team<=0 || team>=MAX_TEAMS || units.empty()) return 0;
    for(Handle h:units) if(!Vehicle(h) || GetTeamNum(h)!=team) return 0;
    std::sort(units.begin(),units.end(),[](Handle a,Handle b) {
        return (static_cast<unsigned>(a)&0xfffff)<(static_cast<unsigned>(b)&0xfffff);
    });
    units.erase(std::unique(units.begin(),units.end()),units.end());
    for(Handle h:units) SetCommand(h,CMD_DEPLOY,0);
    return static_cast<int>(units.size());
}
} }
