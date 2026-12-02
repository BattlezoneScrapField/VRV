#pragma once
#include <cmath>
#include <cstring>
#include <string>

namespace vrv::constructorscout {

inline std::string Alias(char race,bool vsr) {
    return std::string(1,race)+(vsr?"vrvscoutv":"vrvscouts");
}

inline bool IsAlias(const char* name) {
    if(!name||!name[0])return false;
    const char* stem=name+1;
    if(!_stricmp(stem,"vrvscoutv")||!_stricmp(stem,"vrvscouts")||
        !_stricmp(stem,"vrvscoutv.odf")||!_stricmp(stem,"vrvscouts.odf"))return true;
    // The runtime's own empty scout (<race>vscoutm, <race>vscoutm_vsr): VSR
    // ships it in the rig's build list, so a constructor that builds it hands
    // out the same empty craft.
    if(!_stricmp(stem,"vscoutm")||!_stricmp(stem,"vscoutm.odf"))return true;
    return !_stricmp(stem,"vscoutm_vsr")||!_stricmp(stem,"vscoutm_vsr.odf");
}

inline constexpr float kBuildClearance = 1.6f;

inline void LevelPose(float* pose) {
    const float length=std::hypot(pose[8],pose[10]);
    if(!std::isfinite(length)||length<0.01f)return;
    const float x=pose[8]/length,z=pose[10]/length;
    pose[0]=z; pose[1]=0; pose[2]=-x;
    pose[4]=0; pose[5]=1; pose[6]=0;
    pose[8]=x; pose[9]=0; pose[10]=z;
}

}
