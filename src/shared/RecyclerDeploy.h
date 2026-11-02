#pragma once
#include <ScriptUtils.h>
#include <AiCmds.h>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>

namespace vrv { namespace recycler {
inline bool Vehicle(Handle h)
{
    if(!h || !IsAround(h) || !IsAlive2(h) || IsPlayer(h) || IsDeployed(h)) return false;
    char kind[64]{};GetObjInfo(h,Get_GOClass,kind);
    return !_stricmp(kind,"CLASS_RECYCLERVEHICLE") || !_stricmp(kind,"CLASS_RECYCLERVEHICLEH");
}
#if defined(VRV_PUBLIC_185)
// The middle of the map is the centre of its terrain bounds (as CpuDirector's
// BaseFront), not the origin: a map need not be built around (0, 0).
inline Vector MapMiddle()
{
    return Vector(0.5f*(GetTerrainMinX()+GetTerrainMaxX()),0.0f,0.5f*(GetTerrainMinZ()+GetTerrainMaxZ()));
}
// The quarter turn (0 = +z, 1 = +x, 2 = -z, 3 = -x) nearest the direction
// from h to the map middle; -1 at the middle itself or without bounds.
inline int MiddleQuarter(Handle h)
{
    Vector p(0.0f,0.0f,0.0f);GetPosition(h,p);
    const Vector middle=MapMiddle();
    const float dx=middle.x-p.x,dz=middle.z-p.z;
    if(!(dx*dx+dz*dz>=1.0f)) return -1;
    const int quarter=static_cast<int>(std::floor(std::atan2(dx,dz)/1.5707964f+0.5f));
    return (quarter%4+4)%4;
}
// The recycler deploys facing the map middle (T-484). Its building only
// takes quarter turns, kept by the engine from the vehicle's heading at
// creation: turning the vehicle (SetPosition) does not change it.
inline bool FaceMapMiddle(Handle h)
{
    const int quarter=MiddleQuarter(h);
    return quarter>=0 && Vrv185SetDeployQuarter(h,quarter);
}
#else
inline bool FaceMapMiddle(Handle) {return false;}
#endif
// Slot 4 is one explicit native order, not a background retry controller.
// Native placement owns the clearance checks. SetPosition on a tracked
// recycler can lift it on every retry and bake that height into its terrain.
// Every unit is one of team's undeployed recyclers.
inline bool Eligible(int team,const std::vector<Handle>& units)
{
    if(team<=0 || team>=MAX_TEAMS || units.empty()) return false;
    for(Handle h:units) if(!Vehicle(h) || GetTeamNum(h)!=team) return false;
    return true;
}
inline int Request(int team,std::vector<Handle> units)
{
    if(GetCurWorld()!=0 || !Eligible(team,units)) return 0;
    std::sort(units.begin(),units.end(),[](Handle a,Handle b) {
        return (static_cast<unsigned>(a)&0xfffff)<(static_cast<unsigned>(b)&0xfffff);
    });
    units.erase(std::unique(units.begin(),units.end()),units.end());
    for(Handle h:units) {FaceMapMiddle(h);SetCommand(h,CMD_DEPLOY,0);}
    return static_cast<int>(units.size());
}
} }
