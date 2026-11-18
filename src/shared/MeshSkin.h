#pragma once
#include "MeshIcon.h"
#include <array>
#include <limits>
#include <unordered_map>

// Baked skin positions/weights use the combined-mesh layout already read by
// MeshLod.cpp. Bind only to triangles MeshSurface accepted as drawn geometry;
// collision meshes, effects and hidden nodes never become decal surfaces.
namespace vrv { namespace meshskin {
using Point=std::array<float,3>;
using Matrix=std::array<float,16>;
struct Weight { float share=0; unsigned bone=0; Point local{}; };
struct Vertex { Point rest{}; std::vector<Weight> weights; };
struct Model {
    unsigned bones=0;
    std::vector<Vertex> vertices;
    std::vector<std::array<unsigned,3>> triangles;
    // Each bone in model space at the bind pose (the inverse bind matrices).
    std::vector<Matrix> rest;
    // The node tree root's own matrix: the engine's bone 0 world matrix is
    // root * drawn body (row vectors), so the drawn body is recovered from it.
    Matrix root{1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
};
constexpr unsigned kNONE=(std::numeric_limits<unsigned>::max)();
// IEEE single precision: avoid an out-of-line CRT classifier for every
// coordinate/weight in the x86 impact path. Keep all range checks unchanged.
inline bool FiniteFloat(float value){uint32_t bits=0;static_assert(sizeof(bits)==sizeof(value),"32-bit float");std::memcpy(&bits,&value,sizeof(bits));return (bits&0x7f800000u)!=0x7f800000u;}
inline bool Finite(const Point& p){for(float v:p)if(!FiniteFloat(v) || std::fabs(v)>1e6f)return false;return true;}
inline Point Transform(const Point& p,const Matrix& m) {
    Point q{};for(int j=0;j<3;++j)q[j]=p[0]*m[j]+p[1]*m[4+j]+p[2]*m[8+j]+m[12+j];return q;
}
// Row vectors: p * Multiply(a,b) == (p * a) * b.
inline Matrix Multiply(const Matrix& a,const Matrix& b) {
    Matrix m{};for(int r=0;r<4;++r)for(int c=0;c<4;++c){float s=0;for(int k=0;k<4;++k)s+=a[r*4+k]*b[k*4+c];m[r*4+c]=s;}return m;
}
inline bool Inverse(const Matrix& m,Matrix& out) {
    for(float v:m)if(!std::isfinite(v))return false;
    const float a=m[0],b=m[1],c=m[2],d=m[4],e=m[5],f=m[6],g=m[8],h=m[9],i=m[10];
    const float A=e*i-f*h,B=f*g-d*i,C=d*h-e*g,det=a*A+b*B+c*C;
    if(!(std::fabs(det)>1e-12f))return false;
    const float x[9]={A,(c*h-b*i),(b*f-c*e),B,(a*i-c*g),(c*d-a*f),C,(b*g-a*h),(a*e-b*d)};
    out={};for(int r=0;r<3;++r)for(int j=0;j<3;++j)out[r*4+j]=x[r*3+j]/det;
    for(int j=0;j<3;++j)out[12+j]=-(m[12]*out[j]+m[13]*out[4+j]+m[14]*out[8+j]);
    out[15]=1;for(float v:out)if(!std::isfinite(v))return false;return true;
}
namespace detail {
struct Reader {
    meshicon::Reader r;
    Reader(const std::string& b):r(b,52){}
    float F(){float v=0;const auto* p=r.Take(4);if(p)memcpy(&v,p,4);return v;}
    unsigned U16(){unsigned short v=0;const auto* p=r.Take(2);if(p)memcpy(&v,p,2);return v;}
    unsigned Count(size_t stride){const auto n=r.U32();if(n>65536 || !r.Has(n*stride)){r.ok=false;return 0;}return n;}
    void Skip(size_t stride){const auto n=Count(stride);r.Take(n*stride);}
    void Material(){
        if(r.U32()!=meshicon::kMATERIAL){r.ok=false;return;}
        r.Text();r.Take(68);
        if(r.Peek()==meshicon::kTEXTURE){r.U32();r.Text();r.Take(8);}
        if(r.Peek()==meshicon::kMATERIAL_END)r.U32();
    }
};
inline float Off(const std::vector<Point>& p,const std::vector<std::array<unsigned,3>>& faces,const Point& center,const Point& half) {
    Point low{1e30f,1e30f,1e30f},high{-1e30f,-1e30f,-1e30f};
    for(const auto& face:faces)for(unsigned id:face)for(int j=0;j<3;++j){low[j]=(std::min)(low[j],p[id][j]);high[j]=(std::max)(high[j],p[id][j]);}
    float worst=0,size=.01f;
    for(int j=0;j<3;++j){worst=(std::max)(worst,std::fabs((low[j]+high[j])*.5f-center[j]));worst=(std::max)(worst,std::fabs((high[j]-low[j])*.5f-half[j]));size=(std::max)(size,half[j]);}
    return worst/size;
}
}
inline bool Read(const std::string& bytes,Model& out) {
    out=Model{};
    if(bytes.size()<54 || bytes.compare(0,4,"DOCB"))return false;
    unsigned version=0,layout=0;memcpy(&version,bytes.data()+4,4);memcpy(&layout,bytes.data()+8,4);
    if(version!=1 || layout!=1)return false;
    detail::Reader c(bytes);c.r.Text();c.F();Matrix box{};for(float& f:box)f=c.F();
    Point half{};for(float& f:half)f=c.F();c.r.Take(28);
    const auto count=c.Count(12);if(!count)return false;
    std::vector<Point> positions(count);for(auto& p:positions){for(float& f:p)f=c.F();if(!Finite(p))return false;}
    c.Skip(12);c.Skip(8);c.Skip(4);
    const auto facesCount=c.Count(20);if(!facesCount)return false;
    std::vector<std::array<unsigned,3>> faces(facesCount);
    for(auto& f:faces){c.U16();for(unsigned& id:f){id=c.U16();if(id>=count)return false;}c.r.Take(12);}
    const auto materials=c.Count(16);for(unsigned j=0;j<materials;++j){c.r.Take(12);c.Material();}
    if(c.Count(4)!=count)return false;
    Model model;model.vertices.resize(count);
    for(auto& vertex:model.vertices){
        const auto n=c.Count(6);if(!n || n>64)return false;
        float total=0;
        for(unsigned j=0;j<n;++j){const float w=c.F();const unsigned bone=c.U16();if(!std::isfinite(w) || w<0 || w>1)return false;total+=w;if(w>0)vertex.weights.push_back({w,bone,{}});}
        if(!std::isfinite(total) || std::fabs(total-1)>1e-3f || vertex.weights.empty())return false;
    }
    const auto surfaces=c.Count(20);for(unsigned j=0;j<surfaces;++j){c.r.Take(16);c.Material();}
    c.Skip(2);c.Skip(16);model.bones=c.Count(64);
    if(!model.bones || model.bones>4096)return false;
    std::vector<Matrix> bind(model.bones),rest(model.bones);
    for(unsigned j=0;j<model.bones;++j){for(float& f:bind[j])f=c.F();if(!Inverse(bind[j],rest[j]))return false;}
    if(!c.r.ok)return false;
    std::vector<Point> boned(count);
    for(unsigned j=0;j<count;++j)for(const auto& w:model.vertices[j].weights){
        if(w.bone>=model.bones)return false;
        const auto q=Transform(positions[j],rest[w.bone]);for(int k=0;k<3;++k)boned[j][k]+=q[k]*w.share;
    }
    for(const auto& p:boned)if(!Finite(p))return false;
    const Point center{box[12],box[13],box[14]};
    if(!Finite(center) || !Finite(half))return false;
    const float rawOff=detail::Off(positions,faces,center,half),bonedOff=detail::Off(boned,faces,center,half);
    if(!std::isfinite(rawOff) || !std::isfinite(bonedOff) || (std::min)(rawOff,bonedOff)>.05f)return false;
    const bool local=bonedOff<=rawOff;
    for(unsigned j=0;j<count;++j){
        model.vertices[j].rest=local?boned[j]:positions[j];
        for(auto& w:model.vertices[j].weights){w.local=local?positions[j]:Transform(positions[j],bind[w.bone]);if(!Finite(w.local))return false;}
    }
    model.rest=std::move(rest);
    out=std::move(model);return true;
}
inline bool Same(const Vertex& a,const Vertex& b) {
    if(a.weights.size()!=b.weights.size())return false;
    for(size_t i=0;i<a.weights.size();++i){const auto& x=a.weights[i];const auto& y=b.weights[i];
        if(x.bone!=y.bone || std::fabs(x.share-y.share)>1e-6f)return false;
        for(int j=0;j<3;++j)if(std::fabs(x.local[j]-y.local[j])>1e-4f)return false;
    }return true;
}
// Corners are the existing reader's visible triangles, before geometryScale.
inline size_t Bind(Model& model,const std::vector<std::array<Point,3>>& corners) {
    using Key=std::array<long long,3>;
    const auto key=[](const Point& p){Key k{};for(int j=0;j<3;++j)k[j]=std::llround(p[j]*10000.0);return k;};
    std::map<Key,std::vector<unsigned>> positions;
    for(unsigned i=0;i<model.vertices.size();++i)positions[key(model.vertices[i].rest)].push_back(i);
    model.triangles.assign(corners.size(),{kNONE,kNONE,kNONE});size_t bound=0;
    for(size_t t=0;t<corners.size();++t){
        auto& triangle=model.triangles[t];bool ok=true;
        for(int j=0;j<3 && ok;++j){
            if(!Finite(corners[t][j])){ok=false;break;}
            const auto k=key(corners[t][j]);unsigned chosen=kNONE;
            for(int x=-1;x<=1;++x)for(int y=-1;y<=1;++y)for(int z=-1;z<=1;++z){
                const auto at=positions.find({k[0]+x,k[1]+y,k[2]+z});if(at==positions.end())continue;
                for(unsigned v:at->second){bool close=true;for(int a=0;a<3;++a)close=close && std::fabs(model.vertices[v].rest[a]-corners[t][j][a])<=1e-4f;
                    if(!close)continue;
                    if(chosen!=kNONE && !Same(model.vertices[chosen],model.vertices[v]))ok=false;
                    else chosen=v;
                }
            }
            triangle[j]=chosen;ok=ok && chosen!=kNONE;
        }
        if(ok)++bound;else triangle={kNONE,kNONE,kNONE};
    }return bound;
}
// A vertex where the engine draws it: the weighted sum of its bone-space
// position through each bone's world matrix. The matrices carry the body,
// its geometryScale and the animation; nothing is scaled again here.
inline bool Position(const Model& model,unsigned vertex,const std::vector<Matrix>& world,Point& point) {
    if(vertex>=model.vertices.size() || world.size()!=model.bones)return false;
    point={};
    for(const auto& w:model.vertices[vertex].weights){
        if(w.bone>=world.size())return false;
        const auto q=Transform(w.local,world[w.bone]);if(!Finite(q))return false;
        for(int j=0;j<3;++j)point[j]+=q[j]*w.share;
    }return Finite(point);
}
inline bool Triangle(const Model& model,unsigned index,const std::vector<Matrix>& world,std::array<Point,3>& points) {
    if(index>=model.triangles.size() || model.triangles[index][0]==kNONE)return false;
    for(int i=0;i<3;++i)if(!Position(model,model.triangles[index][i],world,points[i]))return false;
    return true;
}
// A fresh native bone snapshot owns this cache. Multiple holes on one face
// reuse its three skinned corners; no pose is carried into the next frame.
class TrianglePose {
    const Model* model_=nullptr;
    std::vector<Matrix> bones_;
    struct Entry {std::array<Point,3> points{};bool valid=false;};
    mutable std::unordered_map<unsigned,Entry> triangles_;
public:
    void Reset(const Model& model,std::vector<Matrix> bones) {
        model_=&model;bones_=std::move(bones);triangles_.clear();
    }
    bool Direct(unsigned index,std::array<Point,3>& points)const {
        return model_ && Triangle(*model_,index,bones_,points);
    }
    bool Get(unsigned index,std::array<Point,3>& points)const {
        if(!model_ || index>=model_->triangles.size())return false;
        auto at=triangles_.find(index);
        if(at==triangles_.end()) {
            Entry entry;entry.valid=Direct(index,entry.points);
            at=triangles_.emplace(index,std::move(entry)).first;
        }
        if(!at->second.valid)return false;
        points=at->second.points;return true;
    }
};
// World -> unscaled model space of this pose: inverse(bone 0 world) * root.
// Independent of the body matrix the caller holds (simulation or drawn).
inline bool ToModel(const Model& model,const std::vector<Matrix>& world,Matrix& out) {
    if(world.empty() || world.size()!=model.bones)return false;
    Matrix inverse{};if(!Inverse(world[0],inverse))return false;
    out=Multiply(inverse,model.root);for(float v:out)if(!std::isfinite(v))return false;
    return true;
}
// A mark keeps a triangle and barycentric coordinates, then follows its live
// deformed point and normal. No world-space projection or skin mutation.
inline bool Anchor(const std::array<Point,3>& triangle,float u,float v,float side,Point& point,Point& normal) {
    if(!std::isfinite(u) || !std::isfinite(v) || u<-.001f || v<-.001f || u+v>1.001f || (side!=1 && side!=-1))return false;
    Point a{},b{};for(int j=0;j<3;++j){a[j]=triangle[1][j]-triangle[0][j];b[j]=triangle[2][j]-triangle[0][j];point[j]=triangle[0][j]+u*a[j]+v*b[j];}
    normal={a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]};
    const float length=std::sqrt(normal[0]*normal[0]+normal[1]*normal[1]+normal[2]*normal[2]);if(!(length>1e-8f))return false;
    for(int j=0;j<3;++j){normal[j]*=side/length;point[j]+=.025f*normal[j];}
    return Finite(point) && Finite(normal);
}
} }
