#pragma once
#include "MeshSurface.h"

// T-852: a skinned model (ISDF Constructor, Scion *_skel) has no still
// surface; its triangles follow the engine's live bone matrices instead.
namespace vrv { namespace meshsurface {
inline bool PrepareSkin(const std::string& bytes,float scale,Shape& shape) {
    shape.skin.reset();
    if(!shape.skinned || !std::isfinite(scale) || !(scale>0))return false;
    auto model=std::make_shared<meshskin::Model>();if(!meshskin::Read(bytes,*model))return false;
    std::memcpy(model->root.data(),shape.root,64);
    std::vector<std::array<meshskin::Point,3>> corners(shape.triangles.size());
    for(size_t i=0;i<shape.triangles.size();++i)for(int j=0;j<3;++j){
        const auto& t=shape.triangles[i];
        corners[i][0][j]=t.a[j]/scale;corners[i][1][j]=(t.a[j]+t.e1[j])/scale;corners[i][2][j]=(t.a[j]+t.e2[j])/scale;
    }
    if(!meshskin::Bind(*model,corners))return false;
    shape.skin=std::move(model);shape.skinScale=scale;return true;
}
// The model in this pose, in its own (scaled) space like the rest shape:
// bound triangles still, the rest keep their rest place and stay moving.
// worst: the farthest a bound corner moved from its rest place.
inline bool PoseSkin(const Shape& source,const std::vector<meshskin::Matrix>& bones,Shape& out,float* worst=nullptr) {
    if(!source.skin)return false;
    meshskin::Matrix toModel{};if(!meshskin::ToModel(*source.skin,bones,toModel))return false;
    Shape posed=source;size_t count=0;float farthest=0;
    // Adjacent faces share vertices. Skin and validate each bound vertex once
    // per snapshot, preserving the original arithmetic for its final point.
    std::vector<meshskin::Point> vertices(source.skin->vertices.size());
    std::vector<unsigned char> valid(vertices.size(),0);
    for(int j=0;j<3;++j){posed.lo[j]=1e30f;posed.hi[j]=-1e30f;}
    for(size_t i=0;i<posed.triangles.size();++i){
        auto& t=posed.triangles[i];std::array<meshskin::Point,3> points;
        if(i<source.skin->triangles.size() && source.skin->triangles[i][0]!=meshskin::kNONE){
            bool ok=true;
            for(int k=0;k<3;++k){
                const unsigned vertex=source.skin->triangles[i][k];
                if(vertex>=vertices.size()){ok=false;break;}
                if(!valid[vertex]){
                    auto& p=vertices[vertex];
                    bool good=meshskin::Position(*source.skin,vertex,bones,p);
                    if(good){p=meshskin::Transform(p,toModel);for(float& f:p)f*=source.skinScale;good=meshskin::Finite(p);}
                    valid[vertex]=good?1:2;
                }
                if(valid[vertex]!=1){ok=false;break;}
                points[k]=vertices[vertex];
            }
            if(ok){
                for(int k=0;k<3;++k){
                    float d2=0;for(int j=0;j<3;++j){const float rest=t.a[j]+(k==1?t.e1[j]:k==2?t.e2[j]:0),d=points[k][j]-rest;d2+=d*d;}
                    farthest=(std::max)(farthest,std::sqrt(d2));
                }
                for(int j=0;j<3;++j){t.a[j]=points[0][j];t.e1[j]=points[1][j]-points[0][j];t.e2[j]=points[2][j]-points[0][j];}
                t.moving=false;++count;
            }
        }
        for(int k=0;k<3;++k)for(int j=0;j<3;++j){
            const float p=t.a[j]+(k==1?t.e1[j]:k==2?t.e2[j]:0);
            posed.lo[j]=(std::min)(posed.lo[j],p);posed.hi[j]=(std::max)(posed.hi[j],p);
        }
    }
    if(!count)return false;
    detail::Finish(posed,1);out=std::move(posed);
    if(worst)*worst=farthest;
    return true;
}
} }
