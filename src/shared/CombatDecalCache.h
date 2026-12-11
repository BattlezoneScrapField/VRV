#pragma once
#include "CombatVisualGeometry.h"
#include <memory>

namespace vrv { namespace combatvisuals {
// VRV: static geometry of marks whose world pose never changes (T-912).
// Terrain decals and parent-less holes keep their captured point, normal,
// effective radius and lift; only XYZ/UV are reused. Opacity and the native
// material remain live every frame, and a mark on a moving parent always
// draws from its live pose.
class StaticDecalCache {
    static constexpr size_t kDefaultCapacity=12288;
    struct Quad {Point corners[4];float uv[4][2];};
    struct Geometry {
        static constexpr unsigned kMaxGrid=(kDECAL_GRID-1)*(kDECAL_GRID-1);
        using Extra=std::array<Quad,kMaxGrid-1>;
        Quad single_{};
        std::unique_ptr<Extra> extra_;
        unsigned count=0;
        // Hole() emits through Quad (the batch supplies the sprite UV), the
        // atlas and decal paths through QuadUV: remember which one built it
        // so a replay takes the same path.
        bool textured=true;
        Quad& NextSlot() {
            const unsigned index=count++;
            if(index==0)return single_;
            if(!extra_)extra_.reset(new Extra{});
            return (*extra_)[index-1];
        }
        void Quad(Point a,Point b,Point c,Point d,const float*) {
            auto& q=NextSlot();q.corners[0]=a;q.corners[1]=b;q.corners[2]=c;q.corners[3]=d;
            textured=false;
        }
        void QuadUV(Point a,Point b,Point c,Point d,const float*,const float (*uv)[2]) {
            auto& q=NextSlot();q.corners[0]=a;q.corners[1]=b;q.corners[2]=c;q.corners[3]=d;
            std::memcpy(q.uv,uv,sizeof(q.uv));textured=true;
        }
        template<class Sink>
        auto EmitImpl(Sink& sink,const float* color,int)const -> decltype(sink.AppendCachedQuads(single_,static_cast<const StaticDecalCache::Quad*>(nullptr),count,textured,color),void()) {
            if(count==0)return;
            sink.AppendCachedQuads(single_,extra_?extra_->data():nullptr,count,textured,color);
        }
        template<class Sink>
        void EmitImpl(Sink& sink,const float* color,long)const {
            if(count==0)return;
            if(textured)sink.QuadUV(single_.corners[0],single_.corners[1],single_.corners[2],single_.corners[3],color,single_.uv);
            else sink.Quad(single_.corners[0],single_.corners[1],single_.corners[2],single_.corners[3],color);
            if(count>1 && extra_) {
                for(unsigned i=1;i<count;++i) {
                    const auto& q=(*extra_)[i-1];
                    if(textured)sink.QuadUV(q.corners[0],q.corners[1],q.corners[2],q.corners[3],color,q.uv);
                    else sink.Quad(q.corners[0],q.corners[1],q.corners[2],q.corners[3],color);
                }
            }
        }
        template<class Sink> void Emit(Sink& sink,const float* color)const {
            EmitImpl(sink,color,0);
        }
    };
    // Compact geometry-identity key (64 bytes vs full ~192-byte Mark) for better
    // L2 cache residency and faster identity checks on cache hits (P1-A05/A06).
    struct GeomKey {
        Point point{},normal{};
        float radius=0;
        unsigned seed=0;
        unsigned char decal=0;
        bool grid=false;
        signed char lift[25]={};
        void Assign(const Mark& m) {
            point=m.point;normal=m.normal;radius=m.radius;seed=m.seed;decal=m.decal;grid=m.grid;
            if(grid)std::memcpy(lift,m.lift,sizeof(lift));
        }
        bool Matches(const Mark& b)const {
            return seed==b.seed && decal==b.decal && grid==b.grid &&
                !std::memcmp(&point,&b.point,sizeof(Point)) && !std::memcmp(&normal,&b.normal,sizeof(Point)) &&
                !std::memcmp(&radius,&b.radius,sizeof(float)) && (!grid || !std::memcmp(lift,b.lift,sizeof(lift)));
        }
    };
    struct Entry {GeomKey key;Geometry geometry;int id=-1,older=-1,newer=-1,variant=0;float radius=0;std::uint64_t frame=0;};
    struct Bucket {int id=-1,index=-1;};
    std::vector<Entry> entries_;
    std::vector<Bucket> buckets_;
    size_t capacity_;
    size_t extraCount_=0;
    int oldest_=-1,newest_=-1;
    std::uint64_t frame_=0;
    static size_t HashId(int id) {
        std::uint32_t x=static_cast<std::uint32_t>(id);
        x^=x>>16;x*=0x85ebca6bu;x^=x>>13;return x;
    }
    void InitBuckets() {
        size_t n=8;const size_t target=capacity_*2;
        while(n<target)n*=2;
        buckets_.assign(n,Bucket{-1,-1});
    }
    int Lookup(int id)const {
        if(buckets_.empty())return -1;
        const size_t mask=buckets_.size()-1;
        size_t pos=HashId(id)&mask;
        while(buckets_[pos].id>=0) {
            if(buckets_[pos].id==id)return buckets_[pos].index;
            pos=(pos+1)&mask;
        }
        return -1;
    }
    void InsertBucket(int id,int index) {
        const size_t mask=buckets_.size()-1;
        size_t pos=HashId(id)&mask;
        while(buckets_[pos].id>=0)pos=(pos+1)&mask;
        buckets_[pos]=Bucket{id,index};
    }
    void EraseBucket(int id) {
        if(buckets_.empty())return;
        const size_t mask=buckets_.size()-1;
        size_t pos=HashId(id)&mask;
        while(buckets_[pos].id>=0 && buckets_[pos].id!=id)pos=(pos+1)&mask;
        if(buckets_[pos].id!=id)return;
        size_t next=(pos+1)&mask;
        while(buckets_[next].id>=0) {
            const size_t home=HashId(buckets_[next].id)&mask;
            const bool displaced=(next>=home)?(pos>=home && pos<next):(pos>=home || pos<next);
            if(displaced){buckets_[pos]=buckets_[next];pos=next;}
            next=(next+1)&mask;
        }
        buckets_[pos]=Bucket{-1,-1};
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
    explicit StaticDecalCache(size_t capacity=kDefaultCapacity):capacity_((std::clamp)(capacity,size_t{1},kDefaultCapacity)){}
    size_t Size()const{return entries_.size();}
    size_t Bytes()const{return entries_.capacity()*sizeof(Entry)+buckets_.capacity()*sizeof(Bucket)+extraCount_*sizeof(Geometry::Extra);}
    void BeginFrame(){++frame_;}
    void Clear(){std::vector<Entry>().swap(entries_);std::vector<Bucket>().swap(buckets_);extraCount_=0;oldest_=newest_=-1;frame_=0;hits=builds=bypassed=0;}
    template<class Sink> void Emit(int id,const Mark& mark,const float* color,Sink& sink,int variant=0,float radius=0) {
        // Moving/animated parents must always use their live world pose.
        if(mark.parent || id<0){Build(mark,color,sink,variant,radius);return;}
        int index=Lookup(id);bool rebuild=true;
        if(index>=0) {
            rebuild=!entries_[index].key.Matches(mark) ||
                entries_[index].variant!=variant || entries_[index].radius!=radius;
            if(!rebuild)++hits;
        } else {
            if(entries_.size()==capacity_) {
                // A draw budget larger than the cache must not evict all
                // entries in the same frame and miss forever on every frame.
                if(entries_[oldest_].frame==frame_) {
                    ++bypassed;Build(mark,color,sink,variant,radius);return;
                }
                index=oldest_;EraseBucket(entries_[index].id);Detach(index);
                entries_[index].older=entries_[index].newer=-1;
            } else {
                if(entries_.empty()){entries_.reserve(capacity_);InitBuckets();}
                index=static_cast<int>(entries_.size());entries_.emplace_back();
            }
            InsertBucket(id,index);entries_[index].id=id;
        }
        auto& e=entries_[index];
        if(rebuild) {
            ++builds;e.key.Assign(mark);e.variant=variant;e.radius=radius;e.geometry.count=0;
            const bool hadExtra=e.geometry.extra_!=nullptr;
            const float white[4]={1,1,1,1};
            Build(mark,white,e.geometry,variant,radius);
            if(e.geometry.count<=1 && hadExtra){e.geometry.extra_.reset();--extraCount_;}
            else if(!hadExtra && e.geometry.extra_)++extraCount_;
        }
        Touch(index);e.geometry.Emit(sink,color);
    }
};
inline StaticDecalCache groundGeometry;
} }
