#pragma once
#include "EngineMessages.h"
#include "MeshSkin.h"
#include <chrono>

namespace vrv { namespace meshpose {
// Public185 MeshEnt::SetRoot allocates nodeCount*48 bytes at +0x268
// (RVA2b8160). MeshObj::SetRoot records each instance at index*48+0x24
// using its model node's index +0x1cc (RVA2b9908..2b991b). FamilyNode's
// current world matrix is +0x90, consumed by MeshObj::SetWorld (RVA2b9a8c).
inline bool Compatible(HMODULE module) {
    const auto* image=messages::VerifiedImage(module);if(!image)return false;
    const unsigned char count[]={0x8b,0xb3,0x9c,0x02,0x00,0x00,0x8b,0x87,0x68,0x02,0x00,0x00};
    const unsigned char node[]={0x8b,0x80,0xcc,0x01,0x00,0x00};
    const unsigned char world[]={0x8d,0x86,0x90,0x00,0x00,0x00};
    return messages::Readable(image+0x2b816b,sizeof(count)) && !std::memcmp(image+0x2b816b,count,sizeof(count)) &&
        messages::Readable(image+0x2b9908,sizeof(node)) && !std::memcmp(image+0x2b9908,node,sizeof(node)) &&
        messages::Readable(image+0x2b9a8c,sizeof(world)) && !std::memcmp(image+0x2b9a8c,world,sizeof(world));
}
// Bone instances and model nodes usually share a few committed heap regions.
// Cache their protection only for this snapshot, never across frames: querying
// the OS twice per bone dominated the cost of following animated hulls.
// T-1100: one frame of combat visuals walks every holed craft, each in its own
// heap region; eight slots refilled in turn missed on every object of a cycle
// over more than eight regions (stack samples of a quarry battle).
class ReadableRegions {
    struct Region {std::uintptr_t begin=0;size_t size=0;};
    std::array<Region,32> regions_{};
    unsigned used_=0,next_=0;
public:
    unsigned queries=0;
    bool operator()(const void* address,size_t bytes) {
        const auto at=reinterpret_cast<std::uintptr_t>(address);
        const auto contains=[&](const Region& r){return at>=r.begin && at-r.begin<=r.size && bytes<=r.size-(at-r.begin);};
        for(unsigned i=0;i<used_;++i)if(contains(regions_[i]))return true;
        MEMORY_BASIC_INFORMATION region={};++queries;
        if(!VirtualQuery(address,&region,sizeof(region)) || region.State!=MEM_COMMIT ||
           (region.Protect&(PAGE_GUARD|PAGE_NOACCESS)) || !(region.Protect&
           (PAGE_READONLY|PAGE_READWRITE|PAGE_WRITECOPY|PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY)))return false;
        const Region readable{reinterpret_cast<std::uintptr_t>(region.BaseAddress),region.RegionSize};
        if(!contains(readable))return false;
        regions_[next_]=readable;next_=(next_+1)%static_cast<unsigned>(regions_.size());
        used_=(std::min)(used_+1,static_cast<unsigned>(regions_.size()));return true;
    }
};
// One cache for a burst of reads in one render frame (T-1100: corpses drawn
// one after another). It starts empty when the frame epoch moves, and also
// 1 ms after it was filled, so it does not outlive the burst that filled it
// even where nothing moves the epoch.
class BurstRegions {
    ReadableRegions regions_;
    unsigned long long epoch_=0;
    std::chrono::steady_clock::time_point made_{};
    bool live_=false;
public:
    static constexpr std::chrono::milliseconds kLife{1};
    ReadableRegions& For(unsigned long long epoch,std::chrono::steady_clock::time_point now) {
        if(!live_ || epoch!=epoch_ || now<made_ || now-made_>kLife) {
            regions_=ReadableRegions{};epoch_=epoch;made_=now;live_=true;
        }
        return regions_;
    }
};
template<class Readable> inline bool ReadWith(const unsigned char* object,unsigned bones,std::vector<meshskin::Matrix>& world,Readable& readable,
    std::vector<const unsigned char*>* instances=nullptr) {
    world.clear();if(!bones || bones>4096 || !readable(object,0x26c))return false;
    if(instances){instances->clear();instances->reserve(bones);}
    if(*reinterpret_cast<const unsigned*>(object+0x260)!=bones)return false;
    const auto* records=*reinterpret_cast<const unsigned char* const*>(object+0x268);
    const auto* root=*reinterpret_cast<const unsigned char* const*>(object+0x150);
    if(!readable(root,0x2a0) || *reinterpret_cast<const unsigned*>(root+0x29c)!=bones || !readable(records,bones*48))return false;
    std::vector<meshskin::Matrix> next(bones);
    for(unsigned i=0;i<bones;++i){
        const auto* instance=*reinterpret_cast<const unsigned char* const*>(records+i*48+0x24);
        if(!readable(instance,0x154))return false;
        const auto* model=*reinterpret_cast<const unsigned char* const*>(instance+0x150);
        if(!readable(model,0x1d0) || *reinterpret_cast<const unsigned*>(model+0x1cc)!=i)return false;
        std::memcpy(next[i].data(),instance+0x90,64);
        for(float f:next[i])if(!meshskin::FiniteFloat(f) || std::fabs(f)>1e6f)return false;
        if(std::fabs(next[i][3])>1e-4f || std::fabs(next[i][7])>1e-4f || std::fabs(next[i][11])>1e-4f || std::fabs(next[i][15]-1)>1e-4f)return false;
        if(instances)instances->push_back(instance);
    }
    world=std::move(next);return true;
}
inline bool Read(const unsigned char* object,unsigned bones,std::vector<meshskin::Matrix>& world) {
    ReadableRegions readable;return ReadWith(object,bones,world,readable);
}
} }
