#pragma once
#include "CombatVisuals.h"
#include "EngineCommandMarker.h"

namespace vrv { namespace combatvisuals {
// Combine only consecutive identical native materials. Logical pass flushes
// retain their original 70-quad boundaries, so overlapping alpha/multiply
// passes reach the engine in exactly the same order as before.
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
};
inline CombinedBatch& Combined() {static thread_local CombinedBatch batch;return batch;}
inline bool FlushCombined() {return Combined().Flush();}
struct Batch {
    marker::Mesh mesh;int texture;unsigned flags;float u,v;
    unsigned marks=0,numbers=0;
    Batch(int tex,unsigned mode,float x,float y):texture(tex),flags(mode),u(x),v(y) {}
    bool Flush(){
        if(!mesh.indexCount)return true;
        const bool ok=Combined().Push(mesh,texture,flags,marks,numbers);
        mesh.vertexCount=mesh.indexCount=0;marks=numbers=0;return ok;
    }
    void Quad(Point a,Point b,Point c,Point d,const float* color) {
        const float uv[4][2]={{u,v},{u,v},{u,v},{u,v}};QuadUV(a,b,c,d,color,uv);
    }
    void QuadUV(Point a,Point b,Point c,Point d,const float* color,const float (*uv)[2]) {
        if(mesh.vertexCount+4>static_cast<int>(mesh.vertices.size()) || mesh.indexCount+6>static_cast<int>(mesh.indices.size()))Flush();
        const int base=mesh.vertexCount;const Point corners[]={a,b,c,d};
        for(int n=0;n<4;++n)mesh.vertices[mesh.vertexCount++]={corners[n].x,corners[n].y,corners[n].z,color[0],color[1],color[2],color[3],uv[n][0],uv[n][1]};
        for(int i:{0,1,2,0,2,3})mesh.indices[mesh.indexCount++]=static_cast<std::uint16_t>(base+i);
    }
};
} }
