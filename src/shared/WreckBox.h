#ifndef VRV_WRECK_BOX_H
#define VRV_WRECK_BOX_H
#include <ScriptUtils.h>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace vrv { namespace wreck {
inline Vector Add(Vector a, Vector b) { return Vector(a.x+b.x,a.y+b.y,a.z+b.z); }
inline Vector Sub(Vector a, Vector b) { return Vector(a.x-b.x,a.y-b.y,a.z-b.z); }
inline Vector Scale(Vector a, float s) { return Vector(a.x*s,a.y*s,a.z*s); }
inline float Dot(Vector a, Vector b) { return a.x*b.x+a.y*b.y+a.z*b.z; }
inline Vector Cross(Vector a, Vector b) { return Vector(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x); }
inline Vector Rotate(const Matrix& m, Vector p) { return Add(Add(Scale(m.right,p.x),Scale(m.up,p.y)),Scale(m.front,p.z)); }
inline Vector Unrotate(const Matrix& m, Vector p) { return Vector(Dot(m.right,p),Dot(m.up,p),Dot(m.front,p)); }
inline Matrix Identity() {
    return Matrix(Vector(1,0,0),Vector(0,1,0),Vector(0,0,1),Vector(0,0,0));
}
struct Box {
    Matrix frame=Identity();
    Vector half=Vector(2,1,3); // unsupported/missing mesh: conservative fallback, logged by caller
    Vector Corner(int i) const {
        return Add(frame.posit,Rotate(frame,Vector((i&1)?half.x:-half.x,(i&2)?half.y:-half.y,(i&4)?half.z:-half.z)));
    }
};

// BZCC's baked DOCB version-1 root box: length-prefixed root name, sphere
// radius, 4x4 box frame, three half-extents. Read metadata only, never copy
// vertices/materials. Unknown layouts fail closed to the caller's fallback.
// This layout was checked against 83 locally installed vehicle meshes.
inline bool ReadBox(const char* bytes, size_t size, float scale, Box& result) {
    if(!bytes || size<54 || std::memcmp(bytes,"DOCB",4) || !(scale>0 && scale<1000)) return false;
    uint32_t version=0,layout=0;std::memcpy(&version,bytes+4,4);std::memcpy(&layout,bytes+8,4);
    if(version!=1 || layout!=1) return false;
    uint16_t nameLength=0;std::memcpy(&nameLength,bytes+52,2);
    if(!nameLength || nameLength>256 || size<54u+nameLength+80u || bytes[53+nameLength]!=0) return false;
    const size_t at=54u+nameLength;
    float radius=0,values[16],half[3];
    std::memcpy(&radius,bytes+at,4);std::memcpy(values,bytes+at+4,64);std::memcpy(half,bytes+at+68,12);
    for(float v:values) if(!std::isfinite(v)) return false;
    for(int i=12;i<15;++i) if(std::fabs(values[i])*scale>10000) return false;
    for(float v:half) if(!(v>0.001f && v*scale<10000)) return false;
    if(!(radius>0 && radius<20000) || std::fabs(radius-std::sqrt(half[0]*half[0]+half[1]*half[1]+half[2]*half[2]))>0.01f*radius) return false;
    if(std::fabs(values[3])+std::fabs(values[7])+std::fabs(values[11])+std::fabs(values[15]-1)>0.01f) return false;
    Box box;box.frame.right=Vector(values[0],values[1],values[2]);box.frame.up=Vector(values[4],values[5],values[6]);
    box.frame.front=Vector(values[8],values[9],values[10]);box.frame.posit=Scale(Vector(values[12],values[13],values[14]),scale);
    if(std::fabs(Dot(box.frame.right,box.frame.right)-1)>0.01f || std::fabs(Dot(box.frame.up,box.frame.up)-1)>0.01f ||
       std::fabs(Dot(box.frame.front,box.frame.front)-1)>0.01f || std::fabs(Dot(box.frame.right,box.frame.up))>0.01f ||
       std::fabs(Dot(box.frame.right,box.frame.front))>0.01f || std::fabs(Dot(box.frame.up,box.frame.front))>0.01f) return false;
    box.half=Scale(Vector(half[0],half[1],half[2]),scale);result=box;return true;
}

// Unit-mass box inertia, rotated with both the object's pose and the box's
// local frame. Mass cancels in a contact against immovable terrain.
inline Vector InverseInertia(const Box& box, const Matrix& pose, Vector world) {
    Vector local=Unrotate(box.frame,Unrotate(pose,world));
    local.x*=3.0f/(box.half.y*box.half.y+box.half.z*box.half.z);
    local.y*=3.0f/(box.half.x*box.half.x+box.half.z*box.half.z);
    local.z*=3.0f/(box.half.x*box.half.x+box.half.y*box.half.y);
    return Rotate(pose,Rotate(box.frame,local));
}
inline Vector Turn(Vector p, Vector omega, float dt) {
    const float speed=std::sqrt(Dot(omega,omega));if(speed<0.00001f) return p;
    const Vector axis=Scale(omega,1.0f/speed);const float c=std::cos(speed*dt),s=std::sin(speed*dt);
    return Add(Add(Scale(p,c),Scale(Cross(axis,p),s)),Scale(axis,Dot(axis,p)*(1-c)));
}
inline Matrix Predict(Matrix pose, Vector velocity, Vector omega, float dt) {
    pose.posit=Add(pose.posit,Scale(velocity,dt));
    pose.right=Turn(pose.right,omega,dt);pose.up=Turn(pose.up,omega,dt);pose.front=Turn(pose.front,omega,dt);return pose;
}
} }
#endif
