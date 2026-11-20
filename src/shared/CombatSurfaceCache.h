#pragma once
#include "MeshSkinSurface.h"
#include <map>
#include <mutex>

namespace vrv { namespace combatvisuals {
// Explosions in one rendered pose must not skin the entire same hull again.
// Fresh, validated native matrices are still read on every lookup. The key
// includes their exact bytes and the shared immutable source shape: a changed
// animation, morph or reused handle cannot return a stale surface.
class SkinSurfaceCache {
    struct Entry {
        std::shared_ptr<const meshsurface::Shape> source,surface;
        std::vector<meshskin::Matrix> bones;
        float worst=0;
        size_t bytes=0;
        unsigned long long used=0;
    };
    std::map<int,Entry> entries_;
    std::mutex mutex_;
    size_t bytes_=0;
    unsigned long long clock_=0;
public:
    static constexpr size_t kBytes=16*1024*1024,kEntries=128;
    unsigned long long builds=0,hits=0;
    std::shared_ptr<const meshsurface::Shape> Get(int handle,
        const std::shared_ptr<const meshsurface::Shape>& source,
        std::vector<meshskin::Matrix> bones,float* worst=nullptr) {
        std::lock_guard<std::mutex> lock(mutex_);
        auto at=entries_.find(handle);
        if(at!=entries_.end() && at->second.source==source && at->second.bones.size()==bones.size() &&
           !std::memcmp(at->second.bones.data(),bones.data(),bones.size()*sizeof(meshskin::Matrix))) {
            ++hits;at->second.used=++clock_;if(worst)*worst=at->second.worst;
            return at->second.surface;
        }
        auto posed=std::make_shared<meshsurface::Shape>();float farthest=0;
        if(!source || !meshsurface::PoseSkin(*source,bones,*posed,&farthest))return nullptr;
        ++builds;if(worst)*worst=farthest;
        const size_t bytes=sizeof(Entry)+sizeof(meshsurface::Shape)+
            posed->triangles.capacity()*sizeof(meshsurface::Triangle)+bones.capacity()*sizeof(meshskin::Matrix);
        if(at!=entries_.end()){bytes_-=at->second.bytes;entries_.erase(at);}
        if(bytes>kBytes)return posed;
        while(!entries_.empty() && (entries_.size()>=kEntries || bytes_+bytes>kBytes)) {
            auto oldest=entries_.begin();
            for(auto i=entries_.begin();i!=entries_.end();++i)if(i->second.used<oldest->second.used)oldest=i;
            bytes_-=oldest->second.bytes;entries_.erase(oldest);
        }
        entries_.emplace(handle,Entry{source,posed,std::move(bones),farthest,bytes,++clock_});bytes_+=bytes;
        return posed;
    }
    size_t Size()const{return entries_.size();}
    size_t Bytes()const{return bytes_;}
    void Clear(){std::lock_guard<std::mutex> lock(mutex_);entries_.clear();bytes_=0;clock_=0;builds=hits=0;}
};
} }
