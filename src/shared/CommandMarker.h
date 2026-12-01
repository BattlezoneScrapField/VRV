#pragma once
#include <algorithm>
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

inline constexpr std::uint64_t kPulseMs = 640;
struct GroundPulse {
    Point center{};
    std::uint64_t started = 0;
    bool active = false;

    bool Visible(std::uint64_t now) const {
        return active && now >= started && now - started < kPulseMs;
    }
};

inline bool NearGround(Point a, Point b, float radius) {
    const float dx = a.x - b.x, dz = a.z - b.z;
    return dx * dx + dz * dz <= radius * radius;
}

template<class Height>
bool BuildOrderRing(Point center, float radius, const float rgba[4], float u, float v,
                    Height height, Mesh& mesh) {
    mesh.vertexCount = mesh.indexCount = 0;
    if(!std::isfinite(radius) || radius <= 0 || !std::isfinite(center.x) || !std::isfinite(center.z))
        return false;
    constexpr int segments = 22;
    static_assert(segments * 4 <= std::tuple_size<decltype(mesh.vertices)>::value &&
        segments * 18 <= std::tuple_size<decltype(mesh.indices)>::value, "order ring fits its mesh");
    constexpr float fullTurn = 6.283185307f;
    constexpr float widths[] = {0.72f, 0.91f, 1.04f, 1.27f};
    constexpr float opacity[] = {0.0f, 1.0f, 0.88f, 0.0f};
    for(int i = 0; i < segments; ++i) {
        const float angle = fullTurn * i / segments;
        for(int band = 0; band < 4; ++band) {
            const float x = center.x + std::cos(angle) * radius * widths[band];
            const float z = center.z + std::sin(angle) * radius * widths[band];
            const float y = height(x, z);
            if(!std::isfinite(y)) { mesh.vertexCount = mesh.indexCount = 0; return false; }
            mesh.vertices[mesh.vertexCount++] = {x, y + 0.33f, z, rgba[0], rgba[1], rgba[2], rgba[3] * opacity[band], u, v};
        }
        const int next = (i + 1) % segments;
        for(int band = 0; band < 3; ++band) {
            const int a = i * 4 + band, b = next * 4 + band;
            for(int index : {a, b, b + 1, a, b + 1, a + 1})
                mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(index);
        }
    }
    return true;
}

template<class Height>
bool BuildGroundPulse(const GroundPulse& pulse, std::uint64_t now, Point camera, float u, float v,
    Height height, Mesh& mesh) {
    mesh.vertexCount = mesh.indexCount = 0;
    if(!pulse.Visible(now) || !std::isfinite(pulse.center.x) || !std::isfinite(pulse.center.z) ||
        !std::isfinite(u) || !std::isfinite(v)) return false;

    const float distance = std::hypot(std::hypot(camera.x - pulse.center.x, camera.z - pulse.center.z),
        camera.y - pulse.center.y);
    if(!std::isfinite(distance)) return false;
    const float size = (std::clamp)(distance * 0.034f, 1.2f, 4.6f);
    const float t = static_cast<float>(now - pulse.started) / kPulseMs;
    const float remaining = 1.0f - t;
    const float tipRadius = 0.25f + 1.15f * remaining * remaining;
    const float alpha = 0.93f * (std::min)(1.0f, remaining * 3.1f);
    constexpr float quarterTurn = 1.570796327f;
    constexpr int segments = 5;

    bool valid = true;
    const auto vertex = [&](float angle, float radius, float side, float lift, float shade) {
        const float sine = std::sin(angle), cosine = std::cos(angle);
        const float x = pulse.center.x + size * (cosine * radius - sine * side);
        const float z = pulse.center.z + size * (sine * radius + cosine * side);
        const float y = height(x, z) + size * lift;
        valid = valid && std::isfinite(y);
        mesh.vertices[mesh.vertexCount++] = {x,y,z,0.46f*shade,0.96f*shade,0.34f*shade,alpha,u,v};
    };
    const auto triangle = [&](int a, int b, int c) {
        for(int index : {a,b,c}) mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(index);
    };
    for(int arrow = 0; arrow < 4; ++arrow) {
        const int first = mesh.vertexCount;
        const float direction = 0.38f + arrow * quarterTurn - 0.30f * remaining;
        for(int row = 0; row <= segments; ++row) {
            const float tail = 1.0f - static_cast<float>(row) / segments;
            const float angle = direction + 0.58f * tail * tail;
            const float radius = tipRadius + 0.39f + 0.78f * tail;
            const float width = 0.048f + 0.065f * (1.0f - tail);
            const float lift = 0.14f + 0.20f * tail;
            vertex(angle, radius, -width, lift, 0.69f);
            vertex(angle, radius, 0.0f, lift + 0.085f, 1.0f);
            vertex(angle, radius, width, lift, 0.84f);
            if(row == segments) continue;
            const int edge = first + row * 3;
            triangle(edge, edge + 3, edge + 1);
            triangle(edge + 1, edge + 3, edge + 4);
            triangle(edge + 1, edge + 4, edge + 2);
            triangle(edge + 2, edge + 4, edge + 5);
        }
        const int shoulder = mesh.vertexCount;
        vertex(direction, tipRadius + 0.39f, -0.24f, 0.14f, 0.72f);
        vertex(direction, tipRadius, 0.0f, 0.12f, 0.97f);
        vertex(direction, tipRadius + 0.39f, 0.24f, 0.14f, 0.87f);
        const int ridge = shoulder - 2;
        triangle(shoulder, shoulder + 1, ridge);
        triangle(ridge, shoulder + 1, shoulder + 2);
    }
    if(!valid) mesh.vertexCount = mesh.indexCount = 0;
    return valid;
}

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
