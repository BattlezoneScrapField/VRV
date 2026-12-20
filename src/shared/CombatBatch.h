#pragma once
#include "CombatVisuals.h"
#include "EngineCommandMarker.h"
#include <atomic>
#include <cstddef>
#include <cstdlib>
#include <cstdint>
#include <limits>
#include <memory>
#include <new>
#include <utility>
#include <vector>

namespace vrv { namespace combatvisuals {
// Combine only consecutive identical native materials. Full 2048-vertex quad
// slices stream directly from the pooled batch vertex buffer into native VB/IB
// via memcpy with precomputed quad indices (intermediate Mesh copy elimination
// and zero per-frame index generation); only < 2048-vertex remainders buffer
// here to coalesce consecutive identical-material passes in exact pass order.
struct CombinedBatch {
    static constexpr int kMaxVerts = 2048;
    std::array<marker::Vertex, kMaxVerts> vertices{};
    int vertexCount = 0;
    int texture = 0;
    unsigned flags = 0;
    unsigned marks = 0, numbers = 0;

    static bool SubmitQuadChunk(const marker::Vertex* src, int count, int tex, unsigned mode) {
        if (!src || count < 4) return true;
        if (marker::SubmitQuads(src, count, tex, mode)) return true;
        // Transient native VB/IB room exhaustion may allow only 70-quad (280-vertex)
        // chunks. Retry in exact order directly from src without caching this as a
        // permanent hardware limit (P1-A05).
        ++marker::submitStats.largeSubmitFailures;
        bool ok = true;
        for (int first = 0; first < count; first += 280) {
            const int slice = (std::min)(280, count - first);
            ++marker::submitStats.fallbackChunks;
            if (!marker::SubmitQuads(src + first, slice, tex, mode)) ok = false;
        }
        return ok;
    }

    bool Flush() {
        if (vertexCount < 4) { vertexCount = 0; marks = numbers = 0; return true; }
        const bool ok = SubmitQuadChunk(vertices.data(), vertexCount, texture, flags);
        if (ok) { drawn += marks; drawnNumbers += numbers; } else ++failedBatches;
        vertexCount = 0; marks = numbers = 0;
        return ok;
    }

    bool Push(const marker::Mesh& source, int tex, unsigned mode, unsigned markCount, unsigned numberCount) {
        return PushQuads(source.vertices.data(), source.vertexCount & ~3, tex, mode, markCount, numberCount);
    }

    bool PushQuads(const marker::Vertex* source, int totalVertices, int tex, unsigned mode, unsigned markCount, unsigned numberCount) {
        totalVertices &= ~3;
        if (!source || totalVertices < 4) return true;
        bool prevOk = true;
        if (vertexCount > 0 && (texture != tex || flags != mode)) prevOk = Flush();
        texture = tex; flags = mode;
        bool curOk = true;
        int first = 0;
        // If we already hold a buffered remainder of the same material, top it up to
        // kMaxVerts and flush once before streaming full direct chunks.
        if (vertexCount > 0) {
            const int room = (kMaxVerts - vertexCount) & ~3;
            const int take = (std::min)(totalVertices, room);
            if (take > 0) {
                std::memcpy(vertices.data() + vertexCount, source, static_cast<size_t>(take) * sizeof(marker::Vertex));
                vertexCount += take;
                first += take;
            }
            if (vertexCount >= kMaxVerts) {
                if (!Flush()) curOk = false;
            }
        }
        // Stream full 2048-vertex slices directly from caller buffer (eliminating intermediate Mesh copies).
        while (totalVertices - first >= kMaxVerts) {
            if (!SubmitQuadChunk(source + first, kMaxVerts, texture, flags)) {
                curOk = false;
                ++failedBatches;
            }
            first += kMaxVerts;
        }
        // Buffer any < 2048-vertex tail to merge with a consecutive identical-material pass.
        const int tail = totalVertices - first;
        if (tail > 0) {
            std::memcpy(vertices.data() + vertexCount, source + first, static_cast<size_t>(tail) * sizeof(marker::Vertex));
            vertexCount += tail;
        }
        if (curOk) {
            if (vertexCount > 0) { marks += markCount; numbers += numberCount; }
            else { drawn += markCount; drawnNumbers += numberCount; }
        }
        return prevOk && curOk;
    }
};
inline CombinedBatch& Combined() {static thread_local CombinedBatch batch;return batch;}
inline bool FlushCombined() {return Combined().Flush();}
// T-1100: a pass buffer grows by whole quads that are written at once, so
// growing it need not zero the new vertices first (std::vector::resize does;
// the memset was ~1.4% of the main thread in a quarry battle).
template<class T> struct UninitializedGrowth : std::allocator<T> {
    template<class U> struct rebind {using other=UninitializedGrowth<U>;};
    UninitializedGrowth() noexcept=default;
    template<class U> UninitializedGrowth(const UninitializedGrowth<U>&) noexcept {}
    template<class U> void construct(U* p) noexcept {::new(static_cast<void*>(p)) U;}
    template<class U,class... A> void construct(U* p,A&&... a) {::new(static_cast<void*>(p)) U(std::forward<A>(a)...);}
};
using PassVertices=std::vector<marker::Vertex,UninitializedGrowth<marker::Vertex>>;
#ifndef VRV_BATCHPOOL_BUDGET_BYTES
#define VRV_BATCHPOOL_BUDGET_BYTES (64u << 20)
#endif
#ifdef VRV_TEST_HOOKS
// Test builds: VRV_BATCHPOOL_BUDGET_MIB=64|96|128 chooses the per-thread
// retention budget at startup for the live budget comparison (Wave V).
inline std::size_t TestPoolBudgetFromEnv(std::size_t fallback) {
    char text[32] = ""; size_t size = 0;
    if (getenv_s(&size, text, sizeof(text), "VRV_BATCHPOOL_BUDGET_MIB") == 0 && text[0]) {
        const int mib = std::atoi(text);
        if (mib >= 1 && mib <= 1024) return static_cast<std::size_t>(mib) << 20;
    }
    return fallback;
}
struct TestPoolGlobals {
    std::atomic<std::uint64_t> budget{0}, retained{0}, total{0}, peakRetained{0}, peakTotal{0};
    std::atomic<std::uint64_t> evictions{0}, budgetEvictions{0}, idleAgeEvictions{0}, workloadShrinks{0}, oversizeReleases{0};
    std::atomic<std::uint64_t> acquireCalls{0}, acquireFailures{0}, releaseCalls{0}, allocations{0}, reallocations{0}, copiedBytes{0};
    std::atomic<std::uint64_t> peakSlotCapacityBytes{0}, peakBusySlots{0}, peakRetainedSlots{0};
};
inline TestPoolGlobals& TestPoolSnapshot() { static TestPoolGlobals snapshot; return snapshot; }
#endif
struct BatchPoolStats {
    std::uint64_t acquireCalls=0, acquireFailures=0, releaseCalls=0;
    std::uint64_t allocations=0, reallocations=0, copiedBytes=0;
    std::uint64_t evictions=0, budgetEvictions=0, idleAgeEvictions=0;
    std::uint64_t workloadShrinks=0, oversizeReleases=0;
    std::uint64_t peakRetainedBytes=0, peakTotalCapacityBytes=0;
    std::uint64_t peakSlotCapacityBytes=0;
    std::uint32_t peakBusySlots=0, peakRetainedSlots=0;
    void Reset() { *this = {}; }
};
struct BatchPool {
    struct Slot {
        PassVertices verts;
        bool busy=false;
        std::uint64_t lastUse=0;
        std::uint64_t useCount=0;
        std::uint32_t smallUseStreak=0;
        std::size_t lastPassVerts=0;
        std::size_t highWaterVerts=0;
        std::size_t highWaterCapacityBytes=0;
    };
    static constexpr int kSlots=16;
    // VRV-819 (T-1114): keep pass-buffer capacity for reuse instead of
    // reallocating from zero on every frame. SAIHANDOFF XIII Wave II bounds
    // the AGGREGATE retained capacity per thread: 16 slots x 36 bytes/vertex
    // x 1,048,576 vertices was 576 MiB per thread. The budget keeps frequently
    // reused buffers and evicts idle ones; an active buffer is never touched.
    static constexpr std::size_t kDefaultRetentionBudgetBytes=VRV_BATCHPOOL_BUDGET_BYTES;
    static constexpr std::uint64_t kIdleAgeReleases=256;
    static constexpr std::uint32_t kShrinkAfterSmallUses=8;
    static constexpr std::size_t kMinLargeBytes=64u<<10;
    Slot slots[kSlots];
    std::size_t budgetBytes=kDefaultRetentionBudgetBytes;
    std::uint64_t clock=0;
    BatchPoolStats stats{};
    BatchPool() {
#ifdef VRV_TEST_HOOKS
        budgetBytes = TestPoolBudgetFromEnv(budgetBytes);
#endif
        livePools().fetch_add(1,std::memory_order_relaxed);
    }
    ~BatchPool() { livePools().fetch_sub(1,std::memory_order_relaxed); }
    BatchPool(const BatchPool&)=delete;
    BatchPool& operator=(const BatchPool&)=delete;
    static std::atomic<int>& livePools() { static std::atomic<int> count{0}; return count; }
    static int LivePools() { return livePools().load(std::memory_order_relaxed); }
    std::size_t RetentionBudgetBytes() const { return budgetBytes; }
    static std::size_t BytesFor(std::size_t verts) { return verts*sizeof(marker::Vertex); }
    std::size_t RetainedBytes() const {
        std::size_t total=0;
        for(const auto& s:slots) if(!s.busy) total+=BytesFor(s.verts.capacity());
        return total;
    }
    std::size_t TotalCapacityBytes() const {
        std::size_t total=0;
        for(const auto& s:slots) total+=BytesFor(s.verts.capacity());
        return total;
    }
    int BusySlots() const {
        int busy=0; for(const auto& s:slots) if(s.busy) ++busy; return busy;
    }
    void updatePeaks() {
        const std::size_t retained=RetainedBytes();
        if(retained>stats.peakRetainedBytes) stats.peakRetainedBytes=retained;
        const std::size_t total=TotalCapacityBytes();
        if(total>stats.peakTotalCapacityBytes) stats.peakTotalCapacityBytes=total;
        std::uint32_t busy=0,retainedSlots=0;
        for(const auto& s:slots) {
            if(s.busy) ++busy;
            else if(s.verts.capacity()>0) ++retainedSlots;
            const std::size_t cap=BytesFor(s.verts.capacity());
            if(cap>stats.peakSlotCapacityBytes) stats.peakSlotCapacityBytes=cap;
        }
        if(busy>stats.peakBusySlots) stats.peakBusySlots=busy;
        if(retainedSlots>stats.peakRetainedSlots) stats.peakRetainedSlots=retainedSlots;
#ifdef VRV_TEST_HOOKS
        {
            TestPoolGlobals& g = TestPoolSnapshot();
            g.budget.store(budgetBytes, std::memory_order_relaxed);
            g.retained.store(retained, std::memory_order_relaxed);
            g.total.store(total, std::memory_order_relaxed);
            g.peakRetained.store(stats.peakRetainedBytes, std::memory_order_relaxed);
            g.peakTotal.store(stats.peakTotalCapacityBytes, std::memory_order_relaxed);
            g.evictions.store(stats.evictions, std::memory_order_relaxed);
            g.budgetEvictions.store(stats.budgetEvictions, std::memory_order_relaxed);
            g.idleAgeEvictions.store(stats.idleAgeEvictions, std::memory_order_relaxed);
            g.workloadShrinks.store(stats.workloadShrinks, std::memory_order_relaxed);
            g.oversizeReleases.store(stats.oversizeReleases, std::memory_order_relaxed);
            g.acquireCalls.store(stats.acquireCalls, std::memory_order_relaxed);
            g.acquireFailures.store(stats.acquireFailures, std::memory_order_relaxed);
            g.releaseCalls.store(stats.releaseCalls, std::memory_order_relaxed);
            g.allocations.store(stats.allocations, std::memory_order_relaxed);
            g.reallocations.store(stats.reallocations, std::memory_order_relaxed);
            g.copiedBytes.store(stats.copiedBytes, std::memory_order_relaxed);
            g.peakSlotCapacityBytes.store(stats.peakSlotCapacityBytes, std::memory_order_relaxed);
            g.peakBusySlots.store(stats.peakBusySlots, std::memory_order_relaxed);
            g.peakRetainedSlots.store(stats.peakRetainedSlots, std::memory_order_relaxed);
        }
#endif
    }
    void evictSlot(Slot& s,bool budget=false,bool idleAge=false) {
        if(s.busy || s.verts.capacity()==0) return;
        PassVertices().swap(s.verts);
        s.smallUseStreak=0;
        ++stats.evictions;
        if(budget) ++stats.budgetEvictions;
        if(idleAge) ++stats.idleAgeEvictions;
    }
    void trimToBudget(Slot* keep=nullptr) {
        for(;;) {
            std::size_t retained=RetainedBytes();
            if(retained<=budgetBytes) return;
            Slot* best=nullptr;
            for(auto& s:slots) {
                if(s.busy || s.verts.capacity()==0) continue;
                if(&s==keep) continue;
                if(!best || s.lastUse<best->lastUse ||
                   (s.lastUse==best->lastUse && s.verts.capacity()>best->verts.capacity())) best=&s;
            }
            if(!best) {
                // No older idle candidate: the just-released slot itself may
                // not fit the aggregate budget and has to go.
                for(auto& s:slots) {
                    if(s.busy || s.verts.capacity()==0) continue;
                    if(!best || s.lastUse<best->lastUse) best=&s;
                }
            }
            if(!best) return;
            evictSlot(*best,true,false);
        }
    }
    Slot* Acquire() {
        ++stats.acquireCalls; ++clock;
        for(auto& s:slots) if(!s.busy) {
            s.busy=true; s.verts.clear(); s.lastUse=clock; ++s.useCount;
            updatePeaks();
            return &s;
        }
        ++stats.acquireFailures;
        return nullptr;
    }
    void Release(Slot* s) {
        if(!s) return;
        ++stats.releaseCalls; ++clock;
        const std::size_t used=s->verts.size();
        s->lastPassVerts=used;
        if(used>s->highWaterVerts) s->highWaterVerts=used;
        s->verts.clear();
        s->lastUse=clock;
        s->busy=false;
        const std::size_t capacityVerts=s->verts.capacity();
        const std::size_t capacityBytes=BytesFor(capacityVerts);
        if(capacityBytes>s->highWaterCapacityBytes) s->highWaterCapacityBytes=capacityBytes;
        // A single idle buffer above the aggregate budget is never retained.
        if(capacityBytes>budgetBytes) {
            PassVertices().swap(s->verts);
            ++stats.evictions; ++stats.oversizeReleases;
            updatePeaks(); return;
        }
        // Hysteresis after workload reduction: a frequently reused large
        // buffer is kept; after several consecutive small passes its idle
        // capacity is released instead of staying large forever.
        if(capacityBytes>=kMinLargeBytes && used>0 && used*4<=capacityVerts) {
            ++s->smallUseStreak;
            if(s->smallUseStreak>=kShrinkAfterSmallUses) {
                PassVertices().swap(s->verts);
                s->smallUseStreak=0;
                ++stats.evictions; ++stats.workloadShrinks;
                updatePeaks(); return;
            }
        } else if(used>0) {
            s->smallUseStreak=0;
        }
        // Idle-age eviction: unused large buffers do not live forever.
        for(auto& other:slots) {
            if(&other==s || other.busy || other.verts.capacity()==0) continue;
            if(clock-other.lastUse>=kIdleAgeReleases &&
               BytesFor(other.verts.capacity())>=kMinLargeBytes) {
                evictSlot(other,false,true);
            }
        }
        trimToBudget(s);
        updatePeaks();
    }
    void SetRetentionBudgetBytes(std::size_t bytes) {
        budgetBytes=bytes;
        trimToBudget(nullptr);
        updatePeaks();
    }
    void TrimToBudget() { trimToBudget(nullptr); updatePeaks(); }
    void TrimAllIdle() {
        for(auto& s:slots) if(!s.busy && s.verts.capacity()>0) evictSlot(s,false,false);
        updatePeaks();
    }
    void ResetStatistics() { stats.Reset(); updatePeaks(); }
    void NoteGrowth(const PassVertices& verts,std::size_t oldCapacity,std::size_t oldSize,Slot* slot) {
        const std::size_t newCapacity=verts.capacity();
        if(newCapacity==oldCapacity) return;
        ++stats.allocations;
        if(oldCapacity!=0) {
            ++stats.reallocations;
            stats.copiedBytes+=static_cast<std::uint64_t>(oldSize)*sizeof(marker::Vertex);
        }
        if(slot) {
            const std::size_t capBytes=BytesFor(newCapacity);
            if(capBytes>slot->highWaterCapacityBytes) slot->highWaterCapacityBytes=capBytes;
            if(slot->verts.size()>slot->highWaterVerts) slot->highWaterVerts=slot->verts.size();
        }
        updatePeaks();
    }
};
inline BatchPool& Pool() {static thread_local BatchPool pool;return pool;}
struct Batch {
    BatchPool::Slot* slot=nullptr;
    PassVertices overflow;
    bool overflowUsed=false;
    int texture;unsigned flags;float u,v;
    unsigned marks=0,numbers=0;
    Batch(int tex,unsigned mode,float x,float y):texture(tex),flags(mode),u(x),v(y) {}
    ~Batch() {if(slot){Pool().Release(slot);slot=nullptr;}}
    Batch(const Batch&)=delete;
    Batch& operator=(const Batch&)=delete;
    Batch(Batch&& o) noexcept : slot(o.slot),overflow(std::move(o.overflow)),overflowUsed(o.overflowUsed),texture(o.texture),flags(o.flags),u(o.u),v(o.v),marks(o.marks),numbers(o.numbers) {o.slot=nullptr;o.overflowUsed=false;o.marks=0;o.numbers=0;}
    PassVertices& Buffer() {
        if(!slot && !overflowUsed) {
            slot=Pool().Acquire();
            if(!slot)overflowUsed=true;
        }
        return slot?slot->verts:overflow;
    }
    static constexpr size_t kMaxPassVerts=4194304; // 1M quads per pass; never flushes early under stateMutex
    bool Flush(){
        auto& verts=slot?slot->verts:overflow;
        if(verts.empty()){
            if(slot){Pool().Release(slot);slot=nullptr;}
            // A failed Acquire on an empty pass must not leave the overflow
            // choice sticky into the next pass of this Batch.
            overflowUsed=false;
            marks=numbers=0;return true;
        }
        bool ok=true;
        const size_t total=verts.size()&~static_cast<size_t>(3);
        const size_t kChunk=65532;
        for(size_t offset=0;offset<total;offset+=kChunk) {
            const size_t slice=(std::min)(kChunk,total-offset);
            const bool last=(offset+slice>=total);
            if(!Combined().PushQuads(verts.data()+offset,static_cast<int>(slice),texture,flags,last?marks:0u,last?numbers:0u))
                ok=false;
        }
        if(slot){Pool().Release(slot);slot=nullptr;}else{overflow.clear();overflowUsed=false;}
        marks=numbers=0;return ok;
    }
    void Quad(Point a,Point b,Point c,Point d,const float* color) {
        auto* verts=&Buffer();
        if(verts->size()+4>kMaxPassVerts)return;
        const size_t base=verts->size();
        const size_t oldCap=verts->capacity();
        verts->resize(base+4);
        Pool().NoteGrowth(*verts,oldCap,base,slot);
        marker::Vertex* dst=verts->data()+base;
        const float r=color[0],g=color[1],bCol=color[2],al=color[3];
        dst[0]={a.x,a.y,a.z,r,g,bCol,al,u,v};
        dst[1]={b.x,b.y,b.z,r,g,bCol,al,u,v};
        dst[2]={c.x,c.y,c.z,r,g,bCol,al,u,v};
        dst[3]={d.x,d.y,d.z,r,g,bCol,al,u,v};
    }
    void QuadUV(Point a,Point b,Point c,Point d,const float* color,const float (*uv)[2]) {
        auto* verts=&Buffer();
        if(verts->size()+4>kMaxPassVerts)return;
        const size_t base=verts->size();
        const size_t oldCap=verts->capacity();
        verts->resize(base+4);
        Pool().NoteGrowth(*verts,oldCap,base,slot);
        marker::Vertex* dst=verts->data()+base;
        const float r=color[0],g=color[1],bCol=color[2],al=color[3];
        dst[0]={a.x,a.y,a.z,r,g,bCol,al,uv[0][0],uv[0][1]};
        dst[1]={b.x,b.y,b.z,r,g,bCol,al,uv[1][0],uv[1][1]};
        dst[2]={c.x,c.y,c.z,r,g,bCol,al,uv[2][0],uv[2][1]};
        dst[3]={d.x,d.y,d.z,r,g,bCol,al,uv[3][0],uv[3][1]};
    }
    // P1-A05: Bulk cached-geometry emission: one bounds check + one resize for all quads of a decal.
    template<class QuadT>
    void AppendCachedQuads(const QuadT& firstQuad,const QuadT* extraQuads,unsigned count,bool textured,const float* color) {
        if(count==0)return;
        // Only the quads written below may enter the uninitialized buffer.
        if(!extraQuads)count=1;
        const size_t addVerts=static_cast<size_t>(count)*4;
        auto* verts=&Buffer();
        if(verts->size()+addVerts>kMaxPassVerts)return;
        const size_t base=verts->size();
        const size_t oldCap=verts->capacity();
        verts->resize(base+addVerts);
        Pool().NoteGrowth(*verts,oldCap,base,slot);
        marker::Vertex* dst=verts->data()+base;
        // T-1112 + SV15-Wave V: two plain loops over locals. The colour is
        // written once as one 16-byte block per vertex (r,g,b,a) instead of
        // four scalar stores; XYZ/UV and the output bytes stay identical.
        if(textured) {
            for(unsigned i=0;i<count;++i,dst+=4) {
                const QuadT& q=i?extraQuads[i-1]:firstQuad;
                for(int k=0;k<4;++k) {
                    marker::Vertex& o=dst[k];
                    o.x=q.corners[k].x;o.y=q.corners[k].y;o.z=q.corners[k].z;
                    std::memcpy(&o.r,color,4*sizeof(float));
                    o.u=q.uv[k][0];o.v=q.uv[k][1];
                }
            }
        } else {
            const float su=u,sv=v;
            for(unsigned i=0;i<count;++i,dst+=4) {
                const QuadT& q=i?extraQuads[i-1]:firstQuad;
                for(int k=0;k<4;++k) {
                    marker::Vertex& o=dst[k];
                    o.x=q.corners[k].x;o.y=q.corners[k].y;o.z=q.corners[k].z;
                    std::memcpy(&o.r,color,4*sizeof(float));
                    o.u=su;o.v=sv;
                }
            }
        }
    }
};
} }
