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
struct PulseStyle {
    bool enabled    = true;
    int  color      = 2;    // 0=Kind(Grn), 1=Wht, 2=Grn, 3=Cyn, 4=Yel, 5=Red, 6=Org, 7=Pur
    int  sizePct    = 100;  // 25..300 %
    int  alphaPct   = 93;   // 10..100 %
    int  durationMs = 640;  // 150..2000 ms
};

inline void ResolvePulseRgb(int color, float out[3]) {
    static constexpr float kRgb[8][3] = {
        { 0.46f, 0.96f, 0.34f }, // 0: Kind (stock green)
        { 0.98f, 0.99f, 1.00f }, // 1: Wht
        { 0.46f, 0.96f, 0.34f }, // 2: Grn
        { 0.20f, 0.94f, 1.00f }, // 3: Cyn
        { 1.00f, 0.90f, 0.20f }, // 4: Yel
        { 1.00f, 0.24f, 0.20f }, // 5: Red
        { 1.00f, 0.56f, 0.14f }, // 6: Org
        { 0.78f, 0.36f, 1.00f }, // 7: Pur
    };
    const int idx = (color >= 0 && color < 8) ? color : 2;
    out[0] = kRgb[idx][0]; out[1] = kRgb[idx][1]; out[2] = kRgb[idx][2];
}

struct GroundPulse {
    Point center{};
    std::uint64_t started = 0;
    bool active = false;

    bool Visible(std::uint64_t now, std::uint64_t durationMs = kPulseMs) const {
        return active && now >= started && now - started < durationMs;
    }
};

inline bool NearGround(Point a, Point b, float radius) {
    const float dx = a.x - b.x, dz = a.z - b.z;
    return dx * dx + dz * dz <= radius * radius;
}

// Styled terrain target ring supporting 8 shapes:
//   0=Sft (soft glow ring), 1=Sld (sharp solid), 2=Sg8 (8 arcs), 3=Sg4 (4 corners),
//   4=Dbl (double concentric), 5=Hex, 6=Sqr, 7=Dia
// Plus thickness scale (0.4..2.5) and animMode (0=Off, 1=Pulse, 2=Spin, 3=Both, 4=Wave).
template<class Height>
bool BuildStyledOrderRing(Point center, float radius, const float rgba[4],
                          int ringStyle, float thickScale, int animMode, float animSeconds,
                          float u, float v, Height height, Mesh& mesh) {
    mesh.vertexCount = mesh.indexCount = 0;
    if(!std::isfinite(radius) || radius <= 0 || !std::isfinite(center.x) || !std::isfinite(center.z))
        return false;
    const float t = std::isfinite(animSeconds) ? animSeconds : 0.0f;
    const bool doPulse = (animMode == 1 || animMode == 3 || animMode == 4);
    const bool doSpin  = (animMode == 2 || animMode == 3);
    const bool doWave  = (animMode == 4);
    const float pulseWave = doPulse ? (0.5f + 0.5f * std::sin(t * 3.4f)) : 0.5f;
    const float wavePhase = doWave ? std::fmod(std::fabs(t * 0.70f), 1.0f) : 0.0f;
    const float spinAng   = doSpin ? (t * 0.95f) : 0.0f;
    const float effRadius = radius * (doWave ? (0.85f + 0.30f * wavePhase) : (doPulse ? (0.94f + 0.12f * pulseWave) : 1.0f));
    const float effAlpha  = (std::clamp)(rgba[3] * (doWave ? (1.0f - 0.35f * wavePhase) : (doPulse ? (0.78f + 0.35f * pulseWave) : 1.0f)), 0.0f, 1.0f);
    const float thick = (std::clamp)(thickScale, 0.4f, 2.5f);

    if(ringStyle <= 0) {
        // Style 0: Soft 4-band gradient ring (stock VRV look, scaled by thickness).
        constexpr int segments = 22;
        static_assert(segments * 4 <= std::tuple_size<decltype(mesh.vertices)>::value &&
            segments * 18 <= std::tuple_size<decltype(mesh.indices)>::value, "order ring fits its mesh");
        constexpr float fullTurn = 6.283185307f;
        const float w0 = (std::max)(0.20f, 1.0f - 0.28f * thick);
        const float w1 = (std::max)(0.25f, 1.0f - 0.09f * thick);
        const float w2 = 1.0f + 0.04f * thick;
        const float w3 = 1.0f + 0.27f * thick;
        const float widths[4] = { w0, w1, w2, w3 };
        constexpr float opacity[] = {0.0f, 1.0f, 0.88f, 0.0f};
        for(int i = 0; i < segments; ++i) {
            const float angle = spinAng + fullTurn * i / segments;
            for(int band = 0; band < 4; ++band) {
                const float x = center.x + std::cos(angle) * effRadius * widths[band];
                const float z = center.z + std::sin(angle) * effRadius * widths[band];
                const float y = height(x, z);
                if(!std::isfinite(y)) { mesh.vertexCount = mesh.indexCount = 0; return false; }
                mesh.vertices[mesh.vertexCount++] = {x, y + 0.33f, z, rgba[0], rgba[1], rgba[2], effAlpha * opacity[band], u, v};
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

    auto appendBand = [&](float rIn, float rOut, int arcs, float arcFill, int stepsPerArc, float aOff, float alpha) -> bool {
        constexpr float kTwoPi = 6.283185307f;
        const float stepAng = kTwoPi / static_cast<float>(arcs);
        const float arcSpan = stepAng * arcFill;
        for(int seg = 0; seg < arcs; ++seg) {
            if(mesh.vertexCount + (stepsPerArc + 1) * 2 > static_cast<int>(mesh.vertices.size()) ||
               mesh.indexCount + stepsPerArc * 6 > static_cast<int>(mesh.indices.size()))
                return false;
            const std::uint16_t base = static_cast<std::uint16_t>(mesh.vertexCount);
            const float a0 = aOff + static_cast<float>(seg) * stepAng + (stepAng - arcSpan) * 0.5f;
            for(int s = 0; s <= stepsPerArc; ++s) {
                const float ang = a0 + arcSpan * static_cast<float>(s) / static_cast<float>(stepsPerArc);
                const float c = std::cos(ang), sn = std::sin(ang);
                const float ix = center.x + c * rIn,  iz = center.z + sn * rIn;
                const float ox = center.x + c * rOut, oz = center.z + sn * rOut;
                const float iy = height(ix, iz), oy = height(ox, oz);
                if(!std::isfinite(iy) || !std::isfinite(oy)) { mesh.vertexCount = base; return false; }
                mesh.vertices[mesh.vertexCount++] = { ix, iy + 0.33f, iz, rgba[0], rgba[1], rgba[2], alpha, u, v };
                mesh.vertices[mesh.vertexCount++] = { ox, oy + 0.33f, oz, rgba[0], rgba[1], rgba[2], alpha, u, v };
            }
            for(int s = 0; s < stepsPerArc; ++s) {
                const std::uint16_t b0 = static_cast<std::uint16_t>(base + s * 2);
                const std::uint16_t b1 = static_cast<std::uint16_t>(b0 + 1);
                const std::uint16_t b2 = static_cast<std::uint16_t>(b0 + 2);
                const std::uint16_t b3 = static_cast<std::uint16_t>(b0 + 3);
                mesh.indices[mesh.indexCount++] = b0; mesh.indices[mesh.indexCount++] = b2; mesh.indices[mesh.indexCount++] = b3;
                mesh.indices[mesh.indexCount++] = b0; mesh.indices[mesh.indexCount++] = b3; mesh.indices[mesh.indexCount++] = b1;
            }
        }
        return true;
    };

    const float halfBand = effRadius * 0.09f * thick;
    const float rIn  = (std::max)(effRadius * 0.22f, effRadius - halfBand);
    const float rOut = effRadius + halfBand;
    if(ringStyle == 1) return appendBand(rIn, rOut, 1, 1.0f, 24, spinAng, effAlpha);
    if(ringStyle == 2) return appendBand(rIn, rOut, 8, 0.68f, 2, spinAng, effAlpha);
    if(ringStyle == 3) return appendBand(rIn, rOut, 4, 0.58f, 3, spinAng, effAlpha);
    if(ringStyle == 4) {
        const bool ok1 = appendBand(rIn, rOut, 8, 0.68f, 2, spinAng, effAlpha);
        const float iMid = effRadius * 0.66f, iHalf = halfBand * 0.60f;
        const bool ok2 = appendBand((std::max)(effRadius * 0.18f, iMid - iHalf), iMid + iHalf, 1, 1.0f, 16, -spinAng * 0.7f, effAlpha * 0.80f);
        return ok1 && ok2;
    }
    if(ringStyle == 5) return appendBand(rIn, rOut, 1, 1.0f, 6, spinAng, effAlpha);
    if(ringStyle == 6) return appendBand(rIn * 1.08f, rOut * 1.08f, 1, 1.0f, 4, spinAng + 0.78539816f, effAlpha);
    return appendBand(rIn * 1.08f, rOut * 1.08f, 1, 1.0f, 4, spinAng, effAlpha); // 7 = Diamond
}

template<class Height>
bool BuildOrderRing(Point center, float radius, const float rgba[4], float u, float v,
                    Height height, Mesh& mesh) {
    return BuildStyledOrderRing(center, radius, rgba, 0, 1.0f, 0, 0.0f, u, v, height, mesh);
}

template<class Height>
bool BuildGroundPulse(const GroundPulse& pulse, std::uint64_t now, Point camera, float u, float v,
    Height height, Mesh& mesh, const PulseStyle& style = PulseStyle{}) {
    mesh.vertexCount = mesh.indexCount = 0;
    if(!style.enabled) return false;
    const std::uint64_t durMs = static_cast<std::uint64_t>((std::clamp)(style.durationMs, 150, 2000));
    if(!pulse.Visible(now, durMs) || !std::isfinite(pulse.center.x) || !std::isfinite(pulse.center.z) ||
        !std::isfinite(u) || !std::isfinite(v)) return false;

    const float distance = std::hypot(std::hypot(camera.x - pulse.center.x, camera.z - pulse.center.z),
        camera.y - pulse.center.y);
    if(!std::isfinite(distance)) return false;
    const float sizeMult = static_cast<float>((std::clamp)(style.sizePct, 25, 300)) * 0.01f;
    const float size = (std::clamp)(distance * 0.034f, 1.2f, 4.6f) * sizeMult;
    const float t = static_cast<float>(now - pulse.started) / static_cast<float>(durMs);
    const float remaining = 1.0f - t;
    const float tipRadius = 0.25f + 1.15f * remaining * remaining;
    const float baseAlpha = static_cast<float>((std::clamp)(style.alphaPct, 10, 100)) * 0.01f;
    const float alpha = baseAlpha * (std::min)(1.0f, remaining * 3.1f);
    float rgb[3]{};
    ResolvePulseRgb(style.color, rgb);
    constexpr float quarterTurn = 1.570796327f;
    constexpr int segments = 5;

    bool valid = true;
    const auto vertex = [&](float angle, float radius, float side, float lift, float shade) {
        const float sine = std::sin(angle), cosine = std::cos(angle);
        const float x = pulse.center.x + size * (cosine * radius - sine * side);
        const float z = pulse.center.z + size * (sine * radius + cosine * side);
        const float y = height(x, z) + size * lift;
        valid = valid && std::isfinite(y);
        mesh.vertices[mesh.vertexCount++] = {x,y,z,rgb[0]*shade,rgb[1]*shade,rgb[2]*shade,alpha,u,v};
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
