#pragma once
#include <ScriptUtils.h>
#include "VrvLog.h"
#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

// Opt-in observation at the authoritative world boundary. Local handles are
// normalized to their shared sequence; no UI state enters these records.
namespace vrv { namespace sync {
inline bool enabled=false;
inline constexpr int FrameLimit=1800;
inline int frames=0,lastTurn=-1;
inline void Initialize() {
    enabled=DoesFileExist("vrv_sync_trace.enable.txt");frames=0;lastTurn=-1;
    if(enabled) VrvLog("SyncTrace start v=1 frames=%d units=256 intervalTurns=30",FrameLimit);
}
inline void Observe(int world,int turn) {
    if(!enabled || world!=0 || turn<0 || turn%30 || turn==lastTurn || frames>=FrameLimit) return;
    lastTurn=turn;++frames;
    size_t count=0;GetAllGameObjectHandles(count,nullptr);
    if(count>65536) {VrvLog("SyncTrace unavailable nativeTurn=%d objects=%zu",turn,count);return;}
    std::vector<Handle> handles(count);
    if(count && !GetAllGameObjectHandles(count,handles.data())) return;
    std::sort(handles.begin(),handles.end(),[](Handle a,Handle b){return (a&0xfffff)<(b&0xfffff);});
    std::string text; text.reserve(65536);int units=0;bool truncated=false;
    char line[768];
    for(Handle h:handles) {
        if(!h || !IsAround(h) || !IsCraftOrPerson(h)) continue;
        if(units>=256) {truncated=true;break;}
        ++units;
        Matrix pose;GetPosition(h,pose);const Vector pos=pose.posit;
        const Vector vel=GetVelocity(h),goal=GetCurrentCommandWhere(h),omega=GetOmega(h);
        char cfg[64]="";GetObjInfo(h,Get_CFG,cfg);
        std::snprintf(line,sizeof(line),"SyncTrace unit nativeTurn=%d seq=%d team=%d cfg=%s pos=%.9g,%.9g,%.9g vel=%.9g,%.9g,%.9g health=%.9g ammo=%.9g cmd=%d who=%d goal=%.9g,%.9g,%.9g front=%.9g,%.9g,%.9g up=%.9g,%.9g,%.9g omega=%.9g,%.9g,%.9g target=%d weaponMask=%ld ammoMax=%ld ground=%.9g\n",
            turn,h&0xfffff,GetTeamNum(h),cfg,pos.x,pos.y,pos.z,vel.x,vel.y,vel.z,GetHealth(h),GetAmmo(h),
            GetCurrentCommand(h),GetCurrentWho(h)&0xfffff,goal.x,goal.y,goal.z,
            pose.front.x,pose.front.y,pose.front.z,pose.up.x,pose.up.y,pose.up.z,omega.x,omega.y,omega.z,GetTarget(h)&0xfffff,
            GetWeaponMask(h),GetMaxAmmo(h),TerrainFindFloor(pos.x,pos.z));
        text+=line;
    }
    std::snprintf(line,sizeof(line),"SyncTrace frame nativeTurn=%d objects=%zu units=%d truncated=%d\n",turn,count,units,truncated?1:0);
    text+=line;VrvLog("%s",text.c_str());
}
} }
