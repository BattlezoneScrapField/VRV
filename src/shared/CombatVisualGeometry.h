#pragma once
#include "CombatVisuals.h"
namespace vrv { namespace combatvisuals {
// Material flags of 2.0.185 carry the blend factors (exe tables at file
// 0x3c10e0 and 0x3c1140, the ODF textureBlend names): source factor in bits
// 16-19, destination in 20-23 (1 zero, 2 one, 3 srccolor, 4 invsrccolor,
// 5 srcalpha, 6 invsrcalpha, 7 dstalpha, 8 invdstalpha, 9 dstcolor,
// 10 invdstcolor, 11 srcalphasat). Stock sprites: 0x40650000 alpha blend,
// flame/flare 0x40220000 one one.
inline constexpr unsigned kBLEND_FACTORS=0x00ff0000u;
// src dstcolor, dst invsrcalpha: surface x (rgb + 1 - a). With rgb = tone x a
// that is surface x lerp(1, tone, a): the mark darkens whatever lies under it,
// terrain, wall or hull, and keeps that surface's colour (T-827).
inline constexpr unsigned kMULTIPLY_BLEND=0x00690000u;
// Subpixel details cannot describe a battle scar. Fade their opacity over a
// screen-size band instead of popping in at the old one-pixel cutoff. Also
// approach the configured range smoothly. Close details keep their full look.
inline float VisibilityFade(float distanceSquared,float diameterPixelsTimesDistance,float focal,float range){
    if(!std::isfinite(distanceSquared) || distanceSquared<0 || !std::isfinite(range) || range<=0)return 0;
    if(distanceSquared>=range*range)return 0;
    const float fastCut=range*.75f;
    if(distanceSquared<=fastCut*fastCut && (focal<=0 || (diameterPixelsTimesDistance>=0 && diameterPixelsTimesDistance*diameterPixelsTimesDistance>=9.f*distanceSquared)))return 1.f;
    const float distance=std::sqrt(distanceSquared);if(distance>=range)return 0;
    const auto smooth=[](float x){x=(std::clamp)(x,0.f,1.f);return x*x*(3-2*x);};
    float fade=distance>fastCut?smooth((range-distance)/(range*.25f)):1.f;
    if(focal>0 && distance>0)fade*=smooth((diameterPixelsTimesDistance/distance-1.f)*.5f);
    return fade;
}
inline unsigned MultiplyFlags(unsigned spriteFlags){return (spriteFlags&~kBLEND_FACTORS)|kMULTIPLY_BLEND;}
// The two passes of one mark: `adapt` of its opacity multiplies the surface
// (premultiplied tone), the rest is the old flat dark grey alpha blend.
struct HoleShade {float multiply[4],plain[4];};
inline HoleShade Shade(float alpha,float adapt) {
    alpha=std::isfinite(alpha)?(std::clamp)(alpha,0.f,1.f):0;
    adapt=std::isfinite(adapt)?(std::clamp)(adapt,0.f,1.f):1;
    // A neutral tone: every channel of the surface darkens alike, so its hue stays.
    const float multiplied=alpha*adapt,plain=alpha-multiplied,tone=.15f*multiplied;
    HoleShade shade{{tone,tone,tone,multiplied},{.025f,.02f,.018f,plain}};
    return shade;
}
template<class Sink> inline void Hole(Sink& batch,Point point,Point normal,float radius,const float* color,unsigned seed) {
    Point right=Cross(normal,std::fabs(normal.y)<.9f?Point{0,1,0}:Point{1,0,0});if(!Unit(right))return;
    const Point up=Cross(normal,right);
    Point corners[8];
    for(int n=0;n<8;++n) {
        const float angle=6.2831853f*static_cast<float>(n)/8;
        const float r=radius*(.8f+static_cast<float>((seed>>(n%4)*3)&7)*.04f);
        corners[n]=Add(point,Add(Scale(right,std::cos(angle)*r),Scale(up,std::sin(angle)*r)));
    }
    // Two triangles per quad, all on the measured collision plane.
    for(int n=0;n<8;n+=2)batch.Quad(point,corners[n],corners[(n+1)%8],corners[(n+2)%8],color);
}
// T-826: the hole atlas, VRV's own (tools/New-HoleAtlas.py -> Data/vrv_holes.dds):
// 8 x 8 cells of one hole each. In linear light a texel's alpha is how much
// the hole darkens the surface and its rgb how much a lit lip brightens it;
// every cell's edge is neither, so the quad's square never shows.
inline constexpr int kATLAS_CELLS=8;
// A quad's half side per hole radius: a cell's black core reaches about
// 0.3..0.38 of the half side, its rim 0.6, its shadow 0.9.
inline constexpr float kATLAS_QUAD=1.6f;
// T-831: how far from its centre a hole's rim reaches across the surface it
// sits on: the surface must still be there that far out, or the hole hangs
// over an edge. And the probes' depth: how far above and below the plane the
// surface may lie and still hold it.
inline constexpr float kHOLD_DEPTH=.12f;
inline float HoldReach(float radius,float size){return radius*size*kATLAS_QUAD*.6f;}
// T-831: a hole closer to the eye than its own quad and a half metre would
// fill the view (a hole on a wing next to the cockpit): not drawn.
inline bool AtEye(float squaredDistance,float radius) {
    const float closest=radius*kATLAS_QUAD+.5f;return squaredDistance<closest*closest;
}
// Colours of the atlas passes: the multiply pass is white at its opacity
// (surface x (1 + a x (rgb - alpha))), the plain pass stays the dark grey.
inline HoleShade AtlasShade(float alpha,float adapt) {
    HoleShade shade=Shade(alpha,adapt);
    shade.multiply[0]=shade.multiply[1]=shade.multiply[2]=shade.multiply[3];
    return shade;
}
// Which hole of the atlas a mark shows, turned and mirrored: from its seed,
// so a mark keeps its look from frame to frame.
struct AtlasPick {int cell;float angle;bool mirror;};
inline AtlasPick Pick(unsigned seed,int cells=kATLAS_CELLS) {
    unsigned h=seed*2654435761u;h^=h>>15;h*=2246822519u;h^=h>>13;
    return {static_cast<int>(h%static_cast<unsigned>(cells*cells)),static_cast<float>((h>>8)&1023)*(6.2831853f/1024),((h>>20)&1)!=0};
}
// cells: the atlas's cells per side (8 plain holes, kMETAL_CELLS metal).
template<class Sink> inline void AtlasHole(Sink& batch,Point point,Point normal,float radius,const float* color,unsigned seed,int cells=kATLAS_CELLS) {
    Point right=Cross(normal,std::fabs(normal.y)<.9f?Point{0,1,0}:Point{1,0,0});if(!Unit(right))return;
    const Point up=Cross(normal,right);
    const AtlasPick pick=Pick(seed,cells);
    const float half=radius*kATLAS_QUAD,c=std::cos(pick.angle)*half,s=std::sin(pick.angle)*half;
    const Point a=Add(Scale(right,c),Scale(up,s)),b=Add(Scale(right,-s),Scale(up,c));
    const float side=1.f/static_cast<float>(cells),u0=static_cast<float>(pick.cell%cells)*side,v0=static_cast<float>(pick.cell/cells)*side;
    float left=u0,rightEdge=u0+side;if(pick.mirror)std::swap(left,rightEdge);
    const float uv[4][2]={{left,v0+side},{rightEdge,v0+side},{rightEdge,v0},{left,v0}};
    // One quad on the measured surface plane, its corners counter-clockwise as Hole's.
    batch.QuadUV(Add(point,Scale(Add(a,b),-1)),Add(point,Add(a,Scale(b,-1))),Add(point,Add(a,b)),Add(point,Add(Scale(a,-1),b)),color,uv);
}
// T-833: metal holes, from the owner's pictures (tools/New-MetalHoleAtlas.py):
// 2 x 2 cells, the core at the same share of the quad as the plain atlas.
// vrv_mhole1.dds is the multiply encoding (rgb = F - 1, alpha = 1 - F),
// vrv_mhole2.dds the plate as a picture around grey 0.5 with its outline
// in alpha. holes.metalblend picks the blend, to compare them in play.
inline constexpr int kMETAL_CELLS=2;
enum MetalBlend {kMETAL_MULTIPLY,kMETAL_ALPHA,kMETAL_ADD,kMETAL_SCREEN,kMETAL_OVERLAY,kMETAL_BLENDS};
// Multiply: surface x (1 + a x (rgb - alpha)), the surface keeps its colour.
// Alpha: the plate as a decal. Add: surface + rgb. Screen: rgb x (1 -
// surface) + surface. Overlay: 2 x texel x surface (src dstcolor, dst
// srccolor), the same as overlay on a surface darker than half; a texel of
// 0.5 leaves the surface as it is. A real overlay needs a pixel shader.
inline constexpr unsigned kMETAL_FACTORS[kMETAL_BLENDS]={0x00690000u,0x00650000u,0x00220000u,0x002a0000u,0x00390000u};
inline int MetalMode(int mode){return (std::clamp)(mode,0,kMETAL_BLENDS-1);}
inline unsigned MetalFlags(unsigned spriteFlags,int mode){return (spriteFlags&~kBLEND_FACTORS)|kMETAL_FACTORS[MetalMode(mode)];}
// Which atlas a mode draws: 1 the multiply encoding, 2 the plate picture.
inline int MetalAtlas(int mode){mode=MetalMode(mode);return mode==kMETAL_ALPHA || mode==kMETAL_OVERLAY?2:1;}
// The pass colour (times the texel) of the one-pass modes at the hole's
// opacity: alpha fades the decal; add and screen fade the lit lip to
// nothing (half of it: the lip is up to twice the surface). Overlay has
// no fade the blend allows: its hole stays whole until it expires.
inline void MetalColour(int mode,float alpha,float* out) {
    alpha=std::isfinite(alpha)?(std::clamp)(alpha,0.f,1.f):0;
    switch(MetalMode(mode)) {
    case kMETAL_ALPHA:out[0]=out[1]=out[2]=.6f;out[3]=alpha;break;
    case kMETAL_ADD:case kMETAL_SCREEN:out[0]=out[1]=out[2]=.5f*alpha;out[3]=1;break;
    case kMETAL_OVERLAY:out[0]=out[1]=out[2]=out[3]=alpha>0?1.f:0.f;break;
    default:out[0]=out[1]=out[2]=out[3]=alpha;break;
    }
}
// T-832, T-946: ground decals from the owner's pictures (tools/New-DecalAtlas.py ->
// Data/vrv_decals.dds): 4 x 4 cells, straight white (rgb = 1, alpha = A), drawn
// with alpha blend (srcalpha / invsrcalpha) and linear RGB + alpha so the DX11
// pixel shader fades decals into distance fog identically to the terrain.
// Cells: 0-2 scorch, 3 a mortar's crack, 4-5 death blood, 6-13 hit blood.
inline constexpr int kDECAL_COLUMNS=4,kDECAL_ROWS=4,kDECAL_GRID=5;
// Above this radius a terrain decal follows the ground (5 x 5 heights); below,
// one flat quad as a hole. Lifts are kept in 2 cm steps.
inline constexpr float kDECAL_FLAT=.75f,kLIFT_STEP=.02f,kDECAL_OFFSET=.015f;
inline int DecalCell(unsigned char kind,unsigned seed) {
    const unsigned pick=(seed*2654435761u)>>16;
    return kind==kSTOMP_MARK?3:kind==kBLOOD_MARK?4+static_cast<int>(pick%2):kind==kHIT_BLOOD_MARK?6+static_cast<int>(pick%8):static_cast<int>(pick%3);
}
// The decal's two half axes on the surface plane, turned (and mirrored) by its seed.
inline bool DecalFrame(Point normal,float half,unsigned seed,Point& a,Point& b,bool& mirror) {
    Point right=Cross(normal,std::fabs(normal.y)<.9f?Point{0,1,0}:Point{1,0,0});if(!Unit(right))return false;
    const Point up=Cross(normal,right);const AtlasPick pick=Pick(seed,kDECAL_COLUMNS);
    const float c=std::cos(pick.angle)*half,s=std::sin(pick.angle)*half;
    a=Add(Scale(right,c),Scale(up,s));b=Add(Scale(right,-s),Scale(up,c));mirror=pick.mirror;return true;
}
inline signed char Lift(float metres) {
    if(!std::isfinite(metres))return 0;
    return static_cast<signed char>((std::clamp)(std::lround(metres/kLIFT_STEP),-127L,127L));
}
// The ground's height under each point of the decal's grid, as a vertical
// lift from its plane; Floor(x, z, y) gives the ground. A lift is at most
// half the decal's radius plus half a metre: a mark does not climb a wall.
template<class Floor> inline bool DecalLifts(Point point,Point normal,float half,unsigned seed,Floor floor,signed char* lift) {
    Point a,b;bool mirror=false;if(!lift || !DecalFrame(normal,half,seed,a,b,mirror))return false;
    const int n=kDECAL_GRID-1;const float most=.5f*half+.5f;
    for(int j=0;j<=n;++j)for(int i=0;i<=n;++i) {
        const float s=-1+2.f*static_cast<float>(i)/n,t=-1+2.f*static_cast<float>(j)/n;
        const Point p=Add(point,Add(Scale(a,s),Scale(b,t)));
        float y=p.y;if(!floor(p.x,p.z,y) || !std::isfinite(y))y=p.y;
        lift[j*kDECAL_GRID+i]=Lift((std::clamp)(y-p.y,-most,most));
    }
    return true;
}
// T-946: default FFA team RGB palette (matches ServiceRefresh.h kTEAM_RGB).
inline constexpr unsigned char kBLOOD_TEAM_RGB[16][3]={
    {190,190,190},{31,150,31},{95,213,54},{0,55,219},{61,156,255},{112,24,183},{180,82,254},{201,0,0},
    {255,66,0},{229,153,0},{239,215,43},{15,82,28},{69,75,78},{22,22,22},{216,133,248},{114,247,225}
};
inline const unsigned char* BloodRaceRgb(unsigned char race) {
    // T-946: default per-race blood colours: ISDF red, Scion white, Hadean brown, Cerberi purple.
    static constexpr unsigned char kIsdf[3]={120,12,10},kScion[3]={232,236,240},kHadean[3]={136,72,26},kCerberi[3]={165,36,220};
    switch(race>='A'&&race<='Z'?race-'A'+'a':race) {
    case 'i':return kIsdf;
    case 'f':return kScion;
    case 'e':return kHadean;
    case 'c':return kCerberi;
    default:return nullptr;
    }
}
inline float LinearRgb(float srgb) {
    const float c=std::isfinite(srgb)?(std::clamp)(srgb,0.f,1.f):0.f;
    return std::pow(c,2.2f);
}
inline float LinearByteRgb(unsigned char srgb) {
    static const std::array<float,256> lut=[]{
        std::array<float,256> table{};
        for(int i=0;i<256;++i)table[i]=std::pow(i*(1.f/255.f),2.2f);
        return table;
    }();
    return lut[srgb];
}
// colorMode: 0 = custom RGB, 1 = team colour, 2 = race colour (default).
inline void BloodTone(int colorMode,int team,const unsigned char* customRgb,float brightness,float* tone,const float* customColor=nullptr,unsigned char race=0) {
    const float bright=std::isfinite(brightness)?(std::clamp)(brightness,0.f,4.f):1.f;
    float base[3];
    bool resolved=false;
    if(colorMode==1) {
        if(customRgb && (customRgb[0] || customRgb[1] || customRgb[2])) {
            base[0]=LinearByteRgb(customRgb[0])*.55f;
            base[1]=LinearByteRgb(customRgb[1])*.55f;
            base[2]=LinearByteRgb(customRgb[2])*.55f;
            resolved=true;
        } else if(team>0 && team<16) {
            base[0]=LinearByteRgb(kBLOOD_TEAM_RGB[team][0])*.55f;
            base[1]=LinearByteRgb(kBLOOD_TEAM_RGB[team][1])*.55f;
            base[2]=LinearByteRgb(kBLOOD_TEAM_RGB[team][2])*.55f;
            resolved=true;
        }
    } else if(colorMode==2) {
        if(const unsigned char* raceRgb=BloodRaceRgb(race)) {
            base[0]=LinearByteRgb(raceRgb[0]);
            base[1]=LinearByteRgb(raceRgb[1]);
            base[2]=LinearByteRgb(raceRgb[2]);
            resolved=true;
        }
    }
    if(!resolved) {
        if(customColor) {
            static thread_local bool cached=false;
            static thread_local float inRgb[3]={-1.f,-1.f,-1.f},outRgb[3]={0.f,0.f,0.f};
            if(!cached || inRgb[0]!=customColor[0] || inRgb[1]!=customColor[1] || inRgb[2]!=customColor[2]) {
                inRgb[0]=customColor[0];inRgb[1]=customColor[1];inRgb[2]=customColor[2];
                outRgb[0]=LinearRgb(customColor[0]);outRgb[1]=LinearRgb(customColor[1]);outRgb[2]=LinearRgb(customColor[2]);
                cached=true;
            }
            base[0]=outRgb[0];base[1]=outRgb[1];base[2]=outRgb[2];
        } else {
            base[0]=LinearByteRgb(80);
            base[1]=LinearByteRgb(10);
            base[2]=LinearByteRgb(8);
        }
    }
    for(int c=0;c<3;++c)tone[c]=(std::clamp)(base[c]*bright,0.f,1.f);
}
// The pass colour: un-premultiplied linear RGB + opacity (the texel is straight white (1, 1, 1, A)
// drawn with alpha blend srcalpha/invsrcalpha, so DX11 fog blends ground and decal cleanly).
inline void DecalColour(unsigned char kind,float alpha,float* out,int colorMode=0,int team=0,const unsigned char* teamRgb=nullptr,float brightness=1.f,const float* customColor=nullptr,unsigned char race=0) {
    alpha=std::isfinite(alpha)?(std::clamp)(alpha,0.f,1.f):0;
    float blood[3]={0,0,0};
    if(IsBloodDecal(kind))BloodTone(colorMode,team,teamRgb,brightness,blood,customColor,race);
    const float strength=kind==kSTOMP_MARK?1.f:.9f;alpha*=strength;
    out[0]=blood[0];out[1]=blood[1];out[2]=blood[2];out[3]=alpha;
}
// Entire decals outside the current camera used to reach the native renderer:
// a terrain mark has sixteen quads, even when all of them are behind the eye.
// Column-major world->view and projection matrices, as consumed by Public185.
// Keep intersecting bounds, and skip culling if a matrix cannot be read safely.
struct DecalClip {
    struct Plane {double x=0,y=0,z=0,w=0,length=0;};
    Plane planes[5]{};bool valid=false;
    DecalClip()=default;
    DecalClip(const float* view,const float* projection) {
        if(!view || !projection)return;
        for(int i=0;i<16;++i)if(!std::isfinite(view[i]) || !std::isfinite(projection[i]))return;
        double clip[4][4]{};
        for(int row=0;row<4;++row)for(int col=0;col<4;++col)
            for(int k=0;k<4;++k)clip[row][col]+=static_cast<double>(projection[k*4+row])*view[col*4+k];
        for(int i=0;i<5;++i) {
            const int row=i/2;const double sign=i%2?-1:1;
            double p[4];for(int col=0;col<4;++col)p[col]=clip[3][col]+(i<4?sign*clip[row][col]:0);
            auto& plane=planes[i];plane={p[0],p[1],p[2],p[3],std::sqrt(p[0]*p[0]+p[1]*p[1]+p[2]*p[2])};
            if(!std::isfinite(plane.length) || !std::isfinite(plane.w))return;
        }
        valid=true;
    }
    bool Outside(Point point,float radius)const {
        if(!valid || !Finite(point) || !std::isfinite(radius) || radius<0)return false;
        for(const auto& p:planes) {
            const double x=p.x*point.x,y=p.y*point.y,z=p.z*point.z;
            // Slack covers float arithmetic in geometry/native transforms,
            // including large map coordinates and a bound touching a plane.
            const double slack=1e-4+1e-5*(std::fabs(x)+std::fabs(y)+std::fabs(z)+std::fabs(p.w));
            if(x+y+z+p.w < -static_cast<double>(radius)*p.length-slack)return true;
        }
        return false;
    }
    // Conservative 3D AABB test against the same 5 frustum planes (T-1028):
    // tests the p-vertex (most-positive corner) per plane so a cell touching or
    // straddling any plane is never culled, while completely offscreen cells
    // skip all contained terrain marks in O(1).
    bool OutsideBox(float x0,float y0,float z0,float x1,float y1,float z1)const {
        if(!valid || !std::isfinite(x0) || !std::isfinite(y0) || !std::isfinite(z0) ||
           !std::isfinite(x1) || !std::isfinite(y1) || !std::isfinite(z1) ||
           x0>x1 || y0>y1 || z0>z1)return false;
        for(const auto& p:planes) {
            const double px=p.x*(p.x>=0?x1:x0);
            const double py=p.y*(p.y>=0?y1:y0);
            const double pz=p.z*(p.z>=0?z1:z0);
            const double slack=1e-4+1e-5*(std::fabs(px)+std::fabs(py)+std::fabs(pz)+std::fabs(p.w));
            if(px+py+pz+p.w < -slack)return true;
        }
        return false;
    }
};
inline float DecalBound(float half,bool grid) {
    // Plane corners are sqrt(2)*half from the centre. A warped grid adds
    // its quantized vertical lift and raise; include the whole signed-byte
    // range, regardless of the floor that was sampled when it was born.
    return 1.414214f*half+kDECAL_OFFSET+(grid?127*kLIFT_STEP+.006f*half:0);
}
// One decal: a flat quad on the surface (lift null), or 4 x 4 quads that
// follow the ground's heights. Point is on the surface; the decal sits a
// little above it, under the holes (2.5 cm).
template<class Sink> inline void Decal(Sink& batch,Point point,Point normal,float half,const float* color,unsigned seed,unsigned char kind,const signed char* lift) {
    Point a,b;bool mirror=false;if(!DecalFrame(normal,half,seed,a,b,mirror))return;
    const int cell=DecalCell(kind,seed),n=lift?kDECAL_GRID-1:1;
    const float su=1.f/kDECAL_COLUMNS,sv=1.f/kDECAL_ROWS;
    const float u0=static_cast<float>(cell%kDECAL_COLUMNS)*su,v0=static_cast<float>(cell/kDECAL_COLUMNS)*sv;
    const float raise=kDECAL_OFFSET+.006f*half;
    const auto at=[&](int i,int j) {
        const float s=-1+2.f*static_cast<float>(i)/n,t=-1+2.f*static_cast<float>(j)/n;
        const Point p=Add(point,Add(Scale(a,s),Scale(b,t)));
        if(!lift)return Add(p,Scale(normal,kDECAL_OFFSET));
        return Add(p,Point{0,static_cast<float>(lift[j*kDECAL_GRID+i])*kLIFT_STEP+raise,0});
    };
    const auto uv=[&](int i,int j,float* out) {
        const float x=static_cast<float>(i)/n;out[0]=u0+su*(mirror?1-x:x);out[1]=v0+sv*(1-static_cast<float>(j)/n);
    };
    Point points[kDECAL_GRID*kDECAL_GRID];float coords[kDECAL_GRID*kDECAL_GRID][2];
    const int side=n+1;
    for(int j=0;j<=n;++j)for(int i=0;i<=n;++i){const int k=j*side+i;points[k]=at(i,j);uv(i,j,coords[k]);}
    for(int j=0;j<n;++j)for(int i=0;i<n;++i) {
        const int a0=j*side+i,b0=a0+1,d0=a0+side,c0=d0+1;
        const float uvs[4][2]={{coords[a0][0],coords[a0][1]},{coords[b0][0],coords[b0][1]},
            {coords[c0][0],coords[c0][1]},{coords[d0][0],coords[d0][1]}};
        batch.QuadUV(points[a0],points[b0],points[c0],points[d0],color,uvs);
    }
}
template<class Sink> inline void Glyph(Sink& batch,char glyph,Point point,Point right,Point up,float cell,const float* color) {
    for(int row=0;row<7;++row)for(int column=0;column<5;++column) {
        const bool lit=glyph=='+'?(row==3 || column==2):glyph=='-'?row==3:
            glyph>='0' && glyph<='9' && (marker::digits[glyph-'0'][row]&(1u<<(4-column)));
        if(!lit)continue;
        const Point a=Add(point,Add(Scale(right,column*cell),Scale(up,-row*cell)));
        batch.Quad(a,Add(a,Scale(right,cell)),Add(a,Add(Scale(right,cell),Scale(up,-cell))),Add(a,Scale(up,-cell)),color);
    }
}

// P1-A06: Settings-revision-keyed precomputed per-profile and per-blood draw
// invariants. Rebuilt only when settingsRevision or active atlases change;
// eliminates millions of redundant range^2, clamp, blend-mode, and gamma-pow
// computations per session while preserving exact IEEE-754 fade/colour parity.
inline float FadeFast(double age,float life,float clampedFade,float holdEnd) {
    if(!std::isfinite(age) || age<0 || age>=life || life<=0)return 0.f;
    return (clampedFade<=0.f || age<=holdEnd)?1.f:static_cast<float>((life-age)/clampedFade);
}
inline float VisibilityFadeFast(float distanceSquared,float diameterPixelsTimesDistance,float focal,float range,float rangeSq,float fastCut,float fastCutSq,float quarterRange) {
    if(!std::isfinite(distanceSquared) || distanceSquared<0 || range<=0)return 0.f;
    if(distanceSquared>=rangeSq)return 0.f;
    if(distanceSquared<=fastCutSq && (focal<=0 || (diameterPixelsTimesDistance>=0 && diameterPixelsTimesDistance*diameterPixelsTimesDistance>=9.f*distanceSquared)))return 1.f;
    const float distance=std::sqrt(distanceSquared);if(distance>=range)return 0.f;
    const auto smooth=[](float x){x=(std::clamp)(x,0.f,1.f);return x*x*(3-2*x);};
    float fade=distance>fastCut?smooth((range-distance)/quarterRange):1.f;
    if(focal>0 && distance>0)fade*=smooth((diameterPixelsTimesDistance/distance-1.f)*.5f);
    return fade;
}
struct ResolvedDrawSettings {
    struct ProfileEntry {
        bool on=false;
        float life=600.f,clampedFade=600.f,holdEnd=0.f;
        float range=600.f,rangeSq=360000.f,fastCut=450.f,fastCutSq=202500.f,quarterRange=150.f;
        float size=1.f,alpha=.8f,tint=1.f;
        int metalMode=0;
    };
    struct BloodEntry {
        bool enabled=false;
        float life=600.f,clampedFade=600.f,holdEnd=0.f;
        float range=600.f,rangeSq=360000.f,fastCut=450.f,fastCutSq=202500.f,quarterRange=150.f;
        float alpha=.8f;
        int colorMode=2;
        float brightness=1.f;
        float customTone[3]={};
        float raceTone[4][3]={}; // 0:'i', 1:'f', 2:'e', 3:'c'
        float teamTone[16][3]={};
    };
    std::uint64_t revision=0;
    std::uint64_t contentSig=0;
    bool hasMetal=false,hasDecals=false;
    float maxLookScale=1.f;
    // Hit-blood HP scaling invariants
    float bloodRefHp=200.f,bloodMinAlpha=.08f;
    ProfileEntry profiles[decals::Profiles];
    // Lookup table mapping raw (profile, asMetal) -> resolved ProfileEntry index.
    unsigned char plainMap[decals::Profiles]{};
    BloodEntry pilotBlood;
    BloodEntry hitBlood;

    static int RaceSlot(unsigned char race) {
        switch(race>='A'&&race<='Z'?race-'A'+'a':race) {
        case 'i':return 0;
        case 'f':return 1;
        case 'e':return 2;
        case 'c':return 3;
        default:return -1;
        }
    }
    static void FillRange(float range,float& outRange,float& outRangeSq,float& outFastCut,float& outFastCutSq,float& outQuarter) {
        outRange=(std::isfinite(range) && range>0.f)?range:0.f;
        outRangeSq=outRange*outRange;
        outFastCut=outRange*.75f;
        outFastCutSq=outFastCut*outFastCut;
        outQuarter=outRange*.25f;
    }
    static void FillBlood(BloodEntry& b,bool enabled,float life,float fade,float range,float alpha,int colorMode,float brightness,const float customColor[3]) {
        b.enabled=enabled;
        b.life=life;
        b.clampedFade=(std::clamp)(fade,0.f,life);
        b.holdEnd=life-b.clampedFade;
        FillRange(range,b.range,b.rangeSq,b.fastCut,b.fastCutSq,b.quarterRange);
        b.alpha=alpha;
        b.colorMode=colorMode;
        b.brightness=std::isfinite(brightness)?(std::clamp)(brightness,0.f,4.f):1.f;
        const float customLin[3]={LinearRgb(customColor[0]),LinearRgb(customColor[1]),LinearRgb(customColor[2])};
        for(int c=0;c<3;++c)b.customTone[c]=(std::clamp)(customLin[c]*b.brightness,0.f,1.f);
        const unsigned char races[4]={'i','f','e','c'};
        for(int r=0;r<4;++r) {
            const unsigned char* rgb=BloodRaceRgb(races[r]);
            for(int c=0;c<3;++c)b.raceTone[r][c]=(std::clamp)(LinearByteRgb(rgb[c])*b.brightness,0.f,1.f);
        }
        for(int t=0;t<16;++t) {
            for(int c=0;c<3;++c)b.teamTone[t][c]=(std::clamp)(LinearByteRgb(kBLOOD_TEAM_RGB[t][c])*.55f*b.brightness,0.f,1.f);
        }
    }
    static std::uint64_t SettingsSignature(const Settings& s) noexcept {
        std::uint64_t h=14695981039346656037ULL;
        const auto mix=[&](const void* ptr,size_t len){
            const auto* p=static_cast<const unsigned char*>(ptr);
            for(size_t i=0;i<len;++i){h^=p[i];h*=1099511628211ULL;}
        };
        const auto mixBool=[&](bool v){const unsigned char b=v?1u:0u;mix(&b,1);};
        mixBool(s.holes);mixBool(s.metal);mixBool(s.scorch);mixBool(s.blood);mixBool(s.bloodDrops);
        mix(&s.metalBlend,sizeof(s.metalBlend));
        mix(&s.bloodColorMode,sizeof(s.bloodColorMode));mix(&s.pilotColorMode,sizeof(s.pilotColorMode));
        mix(&s.bloodAlpha,sizeof(s.bloodAlpha));mix(&s.bloodBrightness,sizeof(s.bloodBrightness));
        mix(&s.bloodLife,sizeof(s.bloodLife));mix(&s.bloodFade,sizeof(s.bloodFade));mix(&s.bloodRange,sizeof(s.bloodRange));
        mix(&s.bloodRefHp,sizeof(s.bloodRefHp));mix(&s.bloodMinAlpha,sizeof(s.bloodMinAlpha));
        mix(s.bloodColor,sizeof(s.bloodColor));
        mix(&s.pilotAlpha,sizeof(s.pilotAlpha));mix(&s.pilotBrightness,sizeof(s.pilotBrightness));
        mix(&s.pilotLife,sizeof(s.pilotLife));mix(&s.pilotFade,sizeof(s.pilotFade));mix(&s.pilotRange,sizeof(s.pilotRange));
        mix(s.pilotColor,sizeof(s.pilotColor));
        for(int i=0;i<decals::Profiles;++i) {
            const auto& p=s.decal[i];
            mixBool(p.on);mix(&p.life,sizeof(p.life));mix(&p.fade,sizeof(p.fade));
            mix(&p.range,sizeof(p.range));mix(&p.size,sizeof(p.size));mix(&p.alpha,sizeof(p.alpha));
            mix(&p.tint,sizeof(p.tint));mix(&p.blend,sizeof(p.blend));
        }
        return h?h:1ULL;
    }
    void Sync(const Settings& s,std::uint64_t rev,bool metalActive,bool decalsActive) {
        const std::uint64_t sig=SettingsSignature(s);
        if(revision==rev && contentSig==sig && hasMetal==metalActive && hasDecals==decalsActive)return;
        revision=rev;contentSig=sig;hasMetal=metalActive;hasDecals=decalsActive;
        maxLookScale=1.f;
        for(int i=0;i<decals::Profiles;++i) {
            const auto& p=s.decal[i];
            if(std::isfinite(p.size) && p.size>maxLookScale)maxLookScale=p.size;
            auto& e=profiles[i];
            e.on=p.on;
            e.life=p.life;
            e.clampedFade=(std::clamp)(p.fade,0.f,p.life);
            e.holdEnd=p.life-e.clampedFade;
            FillRange(p.range,e.range,e.rangeSq,e.fastCut,e.fastCutSq,e.quarterRange);
            e.size=p.size;e.alpha=p.alpha;e.tint=p.tint;
            e.metalMode=MetalMode(ProfileBlend(p,s.metalBlend));
            plainMap[i]=PlainOf(static_cast<unsigned char>(i));
        }
        bloodRefHp=(std::isfinite(s.bloodRefHp) && s.bloodRefHp>0.f)?(std::clamp)(s.bloodRefHp,10.f,2000.f):200.f;
        bloodMinAlpha=std::isfinite(s.bloodMinAlpha)?(std::clamp)(s.bloodMinAlpha,0.f,1.f):.08f;
        FillBlood(pilotBlood,decalsActive && s.blood,s.pilotLife,s.pilotFade,s.pilotRange,s.pilotAlpha,s.pilotColorMode,s.pilotBrightness,s.pilotColor);
        FillBlood(hitBlood,decalsActive && s.bloodDrops,s.bloodLife,s.bloodFade,s.bloodRange,s.bloodAlpha,s.bloodColorMode,s.bloodBrightness,s.bloodColor);
    }
    float HitBloodOpacity(float hitDamage)const {
        if(!std::isfinite(hitDamage) || hitDamage<0.f)return 1.f;
        const float ratio=(std::clamp)(hitDamage/bloodRefHp,0.f,1.f);
        return bloodMinAlpha+(1.f-bloodMinAlpha)*ratio;
    }
    static void ResolveBloodColour(const BloodEntry& b,float alpha,unsigned char team,const unsigned char teamRgb[3],unsigned char race,float out[4]) {
        alpha=std::isfinite(alpha)?(std::clamp)(alpha,0.f,1.f):0.f;
        if(b.colorMode==2) {
            const int rs=RaceSlot(race);
            const float* src=(rs>=0)?b.raceTone[rs]:b.customTone;
            out[0]=src[0];out[1]=src[1];out[2]=src[2];
        } else if(b.colorMode==1) {
            if(teamRgb && (teamRgb[0] || teamRgb[1] || teamRgb[2])) {
                out[0]=(std::clamp)(LinearByteRgb(teamRgb[0])*.55f*b.brightness,0.f,1.f);
                out[1]=(std::clamp)(LinearByteRgb(teamRgb[1])*.55f*b.brightness,0.f,1.f);
                out[2]=(std::clamp)(LinearByteRgb(teamRgb[2])*.55f*b.brightness,0.f,1.f);
            } else if(team>0 && team<16) {
                out[0]=b.teamTone[team][0];out[1]=b.teamTone[team][1];out[2]=b.teamTone[team][2];
            } else {
                out[0]=b.customTone[0];out[1]=b.customTone[1];out[2]=b.customTone[2];
            }
        } else {
            out[0]=b.customTone[0];out[1]=b.customTone[1];out[2]=b.customTone[2];
        }
        out[3]=alpha*.9f;
    }
};
} }
