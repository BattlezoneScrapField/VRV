#pragma once
#include "CombatVisuals.h"
#include "EngineCommandMarker.h"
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
struct BatchPool {
    struct Slot {std::vector<marker::Vertex> verts;bool busy=false;};
    static constexpr int kSlots=16;
    Slot slots[kSlots];
    Slot* Acquire() {
        for(auto& s:slots)if(!s.busy){s.busy=true;s.verts.clear();return &s;}
        return nullptr;
    }
    void Release(Slot* s) {
        if(!s)return;
        s->verts.clear();
        if(s->verts.capacity()>65536)std::vector<marker::Vertex>().swap(s->verts);
        s->busy=false;
    }
};
inline BatchPool& Pool() {static thread_local BatchPool pool;return pool;}
struct Batch {
    BatchPool::Slot* slot=nullptr;
    std::vector<marker::Vertex> overflow;
    int texture;unsigned flags;float u,v;
    unsigned marks=0,numbers=0;
    Batch(int tex,unsigned mode,float x,float y):texture(tex),flags(mode),u(x),v(y) {}
    ~Batch() {if(slot){Pool().Release(slot);slot=nullptr;}}
    Batch(const Batch&)=delete;
    Batch& operator=(const Batch&)=delete;
    Batch(Batch&& o) noexcept : slot(o.slot),overflow(std::move(o.overflow)),texture(o.texture),flags(o.flags),u(o.u),v(o.v),marks(o.marks),numbers(o.numbers) {o.slot=nullptr;o.marks=0;o.numbers=0;}
    std::vector<marker::Vertex>& Buffer() {
        if(!slot)slot=Pool().Acquire();
        return slot?slot->verts:overflow;
    }
    static constexpr size_t kMaxPassVerts=4194304; // 1M quads per pass; never flushes early under stateMutex
    bool Flush(){
        auto& verts=slot?slot->verts:overflow;
        if(verts.empty()){
            if(slot){Pool().Release(slot);slot=nullptr;}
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
        verts.clear();
        if(slot){Pool().Release(slot);slot=nullptr;}
        marks=numbers=0;return ok;
    }
    void Quad(Point a,Point b,Point c,Point d,const float* color) {
        auto* verts=&Buffer();
        if(verts->size()+4>kMaxPassVerts)return;
        const size_t base=verts->size();
        verts->resize(base+4);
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
        verts->resize(base+4);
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
        const size_t addVerts=static_cast<size_t>(count)*4;
        auto* verts=&Buffer();
        if(verts->size()+addVerts>kMaxPassVerts)return;
        const size_t base=verts->size();
        verts->resize(base+addVerts);
        marker::Vertex* dst=verts->data()+base;
        const float r=color[0],g=color[1],bCol=color[2],al=color[3];
        const auto writeOne=[&](const QuadT& q,marker::Vertex* out){
            if(textured) {
                out[0]={q.corners[0].x,q.corners[0].y,q.corners[0].z,r,g,bCol,al,q.uv[0][0],q.uv[0][1]};
                out[1]={q.corners[1].x,q.corners[1].y,q.corners[1].z,r,g,bCol,al,q.uv[1][0],q.uv[1][1]};
                out[2]={q.corners[2].x,q.corners[2].y,q.corners[2].z,r,g,bCol,al,q.uv[2][0],q.uv[2][1]};
                out[3]={q.corners[3].x,q.corners[3].y,q.corners[3].z,r,g,bCol,al,q.uv[3][0],q.uv[3][1]};
            } else {
                out[0]={q.corners[0].x,q.corners[0].y,q.corners[0].z,r,g,bCol,al,u,v};
                out[1]={q.corners[1].x,q.corners[1].y,q.corners[1].z,r,g,bCol,al,u,v};
                out[2]={q.corners[2].x,q.corners[2].y,q.corners[2].z,r,g,bCol,al,u,v};
                out[3]={q.corners[3].x,q.corners[3].y,q.corners[3].z,r,g,bCol,al,u,v};
            }
        };
        writeOne(firstQuad,dst);
        dst+=4;
        if(count>1 && extraQuads) {
            for(unsigned i=1;i<count;++i,dst+=4)writeOne(extraQuads[i-1],dst);
        }
    }
};
} }
