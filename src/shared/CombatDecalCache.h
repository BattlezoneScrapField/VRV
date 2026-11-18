#pragma once
#include "CombatVisualGeometry.h"
#include <unordered_map>

namespace vrv { namespace combatvisuals {
// VRV: static geometry of marks whose world pose never changes (T-912).
// Terrain decals and parent-less holes keep their captured point, normal,
// effective radius and lift; only XYZ/UV are reused. Opacity and the native
// material remain live every frame, and a mark on a moving parent always
// draws from its live pose.
class StaticDecalCache {
    struct Quad {Point corners[4];float uv[4][2];};
    struct Geometry {
        std::array<Quad,(kDECAL_GRID-1)*(kDECAL_GRID-1)> quads{};
        unsigned count=0;
        // Hole() emits through Quad (the batch supplies the sprite UV), the
        // atlas and decal paths through QuadUV: remember which one built it
        // so a replay takes the same path.
        bool textured=true;
        void Quad(Point a,Point b,Point c,Point d,const float*) {
            auto& q=quads[count++];q.corners[0]=a;q.corners[1]=b;q.corners[2]=c;q.corners[3]=d;
            textured=false;
        }
        void QuadUV(Point a,Point b,Point c,Point d,const float*,const float (*uv)[2]) {
            auto& q=quads[count++];q.corners[0]=a;q.corners[1]=b;q.corners[2]=c;q.corners[3]=d;
            std::memcpy(q.uv,uv,sizeof(q.uv));textured=true;
        }
        template<class Sink> void Emit(Sink& sink,const float* color)const {
            for(unsigned i=0;i<count;++i) {
                const auto& q=quads[i];
                if(textured)sink.QuadUV(q.corners[0],q.corners[1],q.corners[2],q.corners[3],color,q.uv);
                else sink.Quad(q.corners[0],q.corners[1],q.corners[2],q.corners[3],color);
            }
        }
    };
    struct Entry {Mark key;Geometry geometry;int id=-1,older=-1,newer=-1,variant=0;float radius=0;std::uint64_t frame=0;};
    std::vector<Entry> entries_;
    std::unordered_map<int,int> lookup_;
    size_t capacity_;
    int oldest_=-1,newest_=-1;
    std::uint64_t frame_=0;
    static bool Same(const Mark& a,const Mark& b) {
        return a.seed==b.seed && a.decal==b.decal && a.grid==b.grid &&
            !std::memcmp(&a.point,&b.point,sizeof(Point)) && !std::memcmp(&a.normal,&b.normal,sizeof(Point)) &&
            !std::memcmp(&a.radius,&b.radius,sizeof(float)) && (!a.grid || !std::memcmp(a.lift,b.lift,sizeof(a.lift)));
    }
    void Detach(int i) {
        auto& e=entries_[i];
        if(e.older>=0)entries_[e.older].newer=e.newer;else oldest_=e.newer;
        if(e.newer>=0)entries_[e.newer].older=e.older;else newest_=e.older;
    }
    void Touch(int i) {
        auto& e=entries_[i];e.frame=frame_;
        if(newest_==i)return;
        if(e.older>=0 || e.newer>=0 || oldest_==i)Detach(i);
        e.older=newest_;e.newer=-1;
        if(newest_>=0)entries_[newest_].newer=i;else oldest_=i;
        newest_=i;
    }
    // The direct path (moving parent or no id) and the rebuild both go
    // through one builder, so cached and uncached geometry cannot diverge.
    // variant: 0 a decal, 1 a plain hole, 2 an atlas hole, 3 a metal hole
    // (2 x 2 atlas). radius: the effective drawn radius (a hole's category
    // size); 0 means the mark's own.
    template<class Sink>
    static void Build(const Mark& mark,const float* color,Sink& sink,int variant,float radius) {
        const float r=(radius>0)?radius:mark.radius;
        switch(variant) {
        case 1:Hole(sink,mark.point,mark.normal,r,color,mark.seed);break;
        case 2:AtlasHole(sink,mark.point,mark.normal,r,color,mark.seed);break;
        case 3:AtlasHole(sink,mark.point,mark.normal,r,color,mark.seed,kMETAL_CELLS);break;
        default:Decal(sink,mark.point,mark.normal,mark.radius,color,mark.seed,mark.decal,mark.grid?mark.lift:nullptr);break;
        }
    }
public:
    unsigned long long hits=0,builds=0,bypassed=0;
    explicit StaticDecalCache(size_t capacity=4096):capacity_((std::clamp)(capacity,size_t{1},size_t{4096})){}
    size_t Size()const{return entries_.size();}
    size_t Bytes()const{return entries_.capacity()*sizeof(Entry);}
    void BeginFrame(){++frame_;}
    void Clear(){std::vector<Entry>().swap(entries_);std::unordered_map<int,int>().swap(lookup_);oldest_=newest_=-1;frame_=0;hits=builds=bypassed=0;}
    template<class Sink> void Emit(int id,const Mark& mark,const float* color,Sink& sink,int variant=0,float radius=0) {
        // Moving/animated parents must always use their live world pose.
        if(mark.parent || id<0){Build(mark,color,sink,variant,radius);return;}
        auto found=lookup_.find(id);int index=-1;bool rebuild=true;
        if(found!=lookup_.end()) {
            index=found->second;rebuild=!Same(entries_[index].key,mark) ||
                entries_[index].variant!=variant || entries_[index].radius!=radius;
            if(!rebuild)++hits;
        } else {
            if(entries_.size()==capacity_) {
                // A draw budget larger than the cache must not evict all
                // entries in the same frame and miss forever on every frame.
                if(entries_[oldest_].frame==frame_) {
                    ++bypassed;Build(mark,color,sink,variant,radius);return;
                }
                index=oldest_;lookup_.erase(entries_[index].id);Detach(index);
                entries_[index].older=entries_[index].newer=-1;
            } else {
                if(entries_.empty()){entries_.reserve(capacity_);lookup_.reserve(capacity_);}
                index=static_cast<int>(entries_.size());entries_.emplace_back();
            }
            lookup_.emplace(id,index);entries_[index].id=id;
        }
        auto& e=entries_[index];
        if(rebuild) {
            ++builds;e.key=mark;e.variant=variant;e.radius=radius;e.geometry.count=0;
            const float white[4]={1,1,1,1};
            Build(mark,white,e.geometry,variant,radius);
        }
        Touch(index);e.geometry.Emit(sink,color);
    }
};
inline StaticDecalCache groundGeometry;
} }
