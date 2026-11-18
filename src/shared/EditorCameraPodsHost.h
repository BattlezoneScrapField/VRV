#pragma once
#include "EditorCameraPods.h"
#include <ScriptUtils.h>
namespace vrv { namespace editorpods {
inline Pending pending;
inline bool Valid(Handle h){char cfg[64]={};return IsAround(h) && IsCraftButNotPerson(h) && GetObjInfo(h,Get_CFG,cfg) && IsAlias(cfg);}
inline void Add(Handle h){
    if(GetCurWorld()!=0 || IsNetworkOn() || !IFace_IsActive("EditMenu") || !Valid(h))return;
    pending.Add(h);
}
inline void Tick(){
    if(GetCurWorld()!=0)return;
    if(IsNetworkOn()){pending.Clear();return;}
    pending.Step(Valid,[](Handle h){return IsPlayer(h)!=0;},[](Handle h){return HasPilot(h);},[](Handle h){RemovePilotAI(h);});
}
} }
