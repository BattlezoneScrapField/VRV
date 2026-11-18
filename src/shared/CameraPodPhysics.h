#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <string>
namespace vrv { namespace podphysics {
struct Field {const char* name;const char* label;float maximum,step;};
inline constexpr Field Fields[]={
    {"setAltitude","Hover height (metres)",1000,.25f},
    {"accelDragStop","Stopped drag",500,.5f}, {"accelDragFull","Moving drag",500,.5f},
    {"alphaTrack","Terrain tracking torque",100,1}, {"alphaDamp","Pitch / roll damping",100,.25f},
    {"pitchPitch","Pitch from aim",3,.05f}, {"pitchThrust","Pitch from thrust",3,.05f},
    {"rollStrafe","Roll from strafe",3,.05f}, {"rollSteer","Roll from steering",10,.1f},
    {"velocForward","Maximum forward speed",2000,5}, {"velocReverse","Maximum reverse speed",2000,5},
    {"velocStrafe","Maximum strafe speed",2000,5}, {"accelThrust","Thrust acceleration",1000,5},
    {"accelBrake","Brake acceleration",1000,5}, {"omegaSpin","Turn rate while stopped",50,.25f},
    {"omegaTurn","Turn rate while moving",50,.25f}, {"alphaSteer","Steering acceleration",100,1},
    {"accelJump","Jump acceleration",500,1}
};
inline constexpr int FieldCount=sizeof(Fields)/sizeof(Fields[0]);
inline std::string Key(int i){return "physics."+std::string(Fields[i].name);}
inline bool PodClass(const char* name){return name&&(!std::strcmp(name,"CLASS_COMMVEHICLE")||!std::strcmp(name,"CLASS_COMMVEHICLEH"));}
// -1 retains this instance's native value. Only edited fields become owned.
struct Overrides {
    std::array<float,FieldCount> original{},last{};std::array<bool,FieldCount> owned{};
    void Apply(float* fields,const std::array<float,FieldCount>& desired) {
        if(!fields)return;
        for(int i=0;i<FieldCount;++i) {
            const float value=desired[i];
            if(!std::isfinite(value)||value<0) {
                if(owned[i]&&fields[i]==last[i])fields[i]=original[i];owned[i]=false;continue;
            }
            if(!std::isfinite(fields[i]))continue;
            if(!owned[i])original[i]=fields[i];
            fields[i]=last[i]=(std::min)(value,Fields[i].maximum);owned[i]=true;
        }
    }
    void Restore(float* fields){std::array<float,FieldCount> native;native.fill(-1);Apply(fields,native);}
};
inline float gravity=-1;
inline float GravityImpulse(float world,float desired,float dt) {
    if(!std::isfinite(world)||world<0||world>1000||!std::isfinite(desired)||desired<0||desired>1000||
       !std::isfinite(dt)||dt<=0||dt>.1f)return 0;
    return (world-desired)*dt;
}
} }
