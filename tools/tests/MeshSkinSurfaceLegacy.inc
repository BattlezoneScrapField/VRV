// Frozen pre-optimization PoseSkin: differential geometry oracle.
namespace vrv { namespace meshsurface {
inline bool LegacyPoseSkin(const Shape& source,const std::vector<meshskin::Matrix>& bones,Shape& out,float* worst=nullptr) {
    if(!source.skin)return false;
    meshskin::Matrix toModel{};if(!meshskin::ToModel(*source.skin,bones,toModel))return false;
    Shape posed=source;size_t count=0;float farthest=0;
    for(int j=0;j<3;++j){posed.lo[j]=1e30f;posed.hi[j]=-1e30f;}
    for(size_t i=0;i<posed.triangles.size();++i){
        auto& t=posed.triangles[i];std::array<meshskin::Point,3> points;
        if(meshskin::Triangle(*source.skin,static_cast<unsigned>(i),bones,points)){
            bool ok=true;
            for(auto& p:points){p=meshskin::Transform(p,toModel);for(float& f:p)f*=source.skinScale;ok=ok && meshskin::Finite(p);}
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
