#pragma once
#include "CombatVisuals.h"
#include "EngineCommandMarker.h"
#include <vector>

namespace vrv { namespace combatvisuals {
// Combine only consecutive identical native materials. Each logical pass
// accumulates into a persistent pooled vertex buffer (eliminating 120 KB/frame
// of stack zero-init and 70-quad mid-loop interleaving) and flushes in exact
// pass order in maximal 2048-vertex D3D11 draw calls.
struct CombinedBatch {
    using Mesh=marker::MeshStorage<2048,3072>;
    Mesh mesh;int texture=0;unsigned flags=0;
    unsigned marks=0,numbers=0;
    bool Flush(){
        if(!mesh.indexCount)return true;
        bool ok=marker::Submit(mesh,texture,flags);
        if(!ok) {
            // A native VB/IB may have room only for the old 70-quad size.
            // Submit fails before drawing, so retry complete quads in order.
            marker::Mesh fallbackMesh;ok=true;
            for(int first=0;first<mesh.vertexCount;first+=280) {
                const int count=(std::min)(280,mesh.vertexCount-first);
                fallbackMesh.vertexCount=count;fallbackMesh.indexCount=count/4*6;
                std::memcpy(fallbackMesh.vertices.data(),mesh.vertices.data()+first,count*sizeof(marker::Vertex));
                for(int i=0;i<fallbackMesh.indexCount;++i)fallbackMesh.indices[i]=static_cast<std::uint16_t>(mesh.indices[first/4*6+i]-first);
                if(!marker::Submit(fallbackMesh,texture,flags))ok=false;
            }
        }
        if(ok){drawn+=marks;drawnNumbers+=numbers;}else ++failedBatches;
        mesh.vertexCount=mesh.indexCount=0;marks=numbers=0;return ok;
    }
    bool Push(const marker::Mesh& source,int tex,unsigned mode,unsigned markCount,unsigned numberCount) {
        bool ok=true;
        if(mesh.indexCount && (texture!=tex || flags!=mode))ok=Flush();
        texture=tex;flags=mode;
        for(int first=0;first<source.vertexCount;) {
            if(mesh.vertexCount==static_cast<int>(mesh.vertices.size()))if(!Flush())ok=false;
            const int count=(std::min)(source.vertexCount-first,static_cast<int>(mesh.vertices.size())-mesh.vertexCount);
            std::memcpy(mesh.vertices.data()+mesh.vertexCount,source.vertices.data()+first,count*sizeof(marker::Vertex));
            for(int i=0;i<count/4*6;++i)mesh.indices[mesh.indexCount+i]=static_cast<std::uint16_t>(source.indices[first/4*6+i]-first+mesh.vertexCount);
            mesh.vertexCount+=count;mesh.indexCount+=count/4*6;first+=count;
        }
        marks+=markCount;numbers+=numberCount;return ok;
    }
    bool PushQuads(const marker::Vertex* source,int totalVertices,int tex,unsigned mode,unsigned markCount,unsigned numberCount) {
        if(!source || totalVertices<4)return true;
        bool ok=true;
        if(mesh.indexCount && (texture!=tex || flags!=mode))ok=Flush();
        texture=tex;flags=mode;
        for(int first=0;first<totalVertices;) {
            if(mesh.vertexCount==static_cast<int>(mesh.vertices.size()))if(!Flush())ok=false;
            const int room=(static_cast<int>(mesh.vertices.size())-mesh.vertexCount)&~3;
            const int count=(std::min)(totalVertices-first,room);
            std::memcpy(mesh.vertices.data()+mesh.vertexCount,source+first,count*sizeof(marker::Vertex));
            int base=mesh.vertexCount;
            const int quads=count/4;
            std::uint16_t* dst=mesh.indices.data()+mesh.indexCount;
            for(int q=0;q<quads;++q,base+=4,dst+=6) {
                dst[0]=static_cast<std::uint16_t>(base);
                dst[1]=static_cast<std::uint16_t>(base+1);
                dst[2]=static_cast<std::uint16_t>(base+2);
                dst[3]=static_cast<std::uint16_t>(base);
                dst[4]=static_cast<std::uint16_t>(base+2);
                dst[5]=static_cast<std::uint16_t>(base+3);
            }
            mesh.vertexCount+=count;mesh.indexCount+=quads*6;first+=count;
        }
        marks+=markCount;numbers+=numberCount;return ok;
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
    bool Flush(){
        auto& verts=slot?slot->verts:overflow;
        if(verts.empty()){
            if(slot){Pool().Release(slot);slot=nullptr;}
            marks=numbers=0;return true;
        }
        const bool ok=Combined().PushQuads(verts.data(),static_cast<int>(verts.size()),texture,flags,marks,numbers);
        verts.clear();
        if(slot){Pool().Release(slot);slot=nullptr;}
        marks=numbers=0;return ok;
    }
    void Quad(Point a,Point b,Point c,Point d,const float* color) {
        const float uv[4][2]={{u,v},{u,v},{u,v},{u,v}};QuadUV(a,b,c,d,color,uv);
    }
    void QuadUV(Point a,Point b,Point c,Point d,const float* color,const float (*uv)[2]) {
        auto& verts=Buffer();
        if(verts.size()+4>65532)Flush();
        auto& dst=Buffer();
        const float r=color[0],g=color[1],bCol=color[2],al=color[3];
        dst.push_back({a.x,a.y,a.z,r,g,bCol,al,uv[0][0],uv[0][1]});
        dst.push_back({b.x,b.y,b.z,r,g,bCol,al,uv[1][0],uv[1][1]});
        dst.push_back({c.x,c.y,c.z,r,g,bCol,al,uv[2][0],uv[2][1]});
        dst.push_back({d.x,d.y,d.z,r,g,bCol,al,uv[3][0],uv[3][1]});
    }
};
} }
