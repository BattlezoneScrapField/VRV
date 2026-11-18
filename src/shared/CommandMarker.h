#pragma once
#include <array>
#include <cmath>
#include <cstdint>

namespace vrv { namespace marker {
inline int selectedSlot=0; // Local presentation; never a simulation input.
inline int Slot(unsigned mask) {
    if(!mask || (mask&(mask-1)) || (mask&~1023u)) return 0;
    int slot=1;while((mask>>=1)!=0) ++slot;return slot;
}
struct Point {float x,y,z;};
struct Vertex {float x,y,z,r,g,b,a,u,v;};
static_assert(sizeof(Vertex)==36,"native XYZ/RGBA/UV vertex layout");
template<size_t VertexCapacity=280,size_t IndexCapacity=420> struct MeshStorage {
    std::array<Vertex,VertexCapacity> vertices{};
    std::array<std::uint16_t,IndexCapacity> indices{};
    int vertexCount=0,indexCount=0;
};
using Mesh=MeshStorage<>;
// Fixed 5x7 cells. Each lit cell is geometry with one constant opaque texel,
// so the texture sampler cannot interpolate or blur the shape of the digit.
inline constexpr unsigned char digits[10][7]={
    {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},
    {14,17,1,2,4,8,31},{30,1,1,14,1,1,30},
    {2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
    {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},
    {14,17,17,14,17,17,14},{14,17,17,15,1,1,14}
};
template<class Height>
bool Build(int slot,Point center,Point camera,float radius,const float* color,float u,float v,Height height,Mesh& mesh) {
    mesh.vertexCount=mesh.indexCount=0;
    if(slot<1 || slot>10 || !color || !std::isfinite(radius) || radius<=0 || radius>100 ||
        !std::isfinite(center.x) || !std::isfinite(center.z) || !std::isfinite(camera.x) || !std::isfinite(camera.z) ||
        !std::isfinite(u) || !std::isfinite(v)) return false;
    for(int c=0;c<4;++c) if(!std::isfinite(color[c])) return false;
    float fx=center.x-camera.x,fz=center.z-camera.z;
    const float length=std::sqrt(fx*fx+fz*fz);
    if(!std::isfinite(length)) return false;
    if(length>0.001f) {fx/=length;fz/=length;} else {fx=0;fz=1;}
    const float rx=fz,rz=-fx,cell=radius*2/7;
    const int count=slot==10?2:1,width=count*6-1;
    for(int n=0;n<count;++n) {
        const int digit=slot==10?(n==0?1:0):slot;
        for(int row=0;row<7;++row) for(int column=0;column<5;++column) {
            if(!(digits[digit][row]&(1u<<(4-column)))) continue;
            const int base=mesh.vertexCount;
            for(int corner=0;corner<4;++corner) {
                const float right=(n*6+column+(corner==1 || corner==2?1:0)-width*0.5f)*cell;
                const float front=(3.5f-row-(corner>=2?1:0))*cell;
                const float x=center.x+right*rx+front*fx,z=center.z+right*rz+front*fz;
                const float y=height(x,z)+0.12f;
                if(!std::isfinite(y)) {mesh.vertexCount=mesh.indexCount=0;return false;}
                mesh.vertices[mesh.vertexCount++]={x,y,z,color[0],color[1],color[2],color[3],u,v};
            }
            // Upward-facing triangles; retain the native ground marker's depth policy.
            for(int index:{0,1,2,0,2,3}) mesh.indices[mesh.indexCount++]=static_cast<std::uint16_t>(base+index);
        }
    }
    return mesh.vertexCount!=0;
}
}}
