#pragma once
#include "CommandMarker.h"
#include <algorithm>
#include <map>
#include <string>

namespace vrv { namespace thirdperson {
// bobble stays first: the native blend stubs read it at offset 0.
struct Settings {int bobble=0,bz1=1,distance=150,hue=120,yUnlock=0,rigid=0,laser=0,single=1,size=100,pitch=30,roll=0,smooth=0,lift=0;};
inline Settings views[2];
// Cockpit (F1) keeps its own switch: Off holds the eye on the hull through
// StabilizeCockpit, On leaves the native sway. It is not a Settings field
// because the native blend stubs read that struct from offset 0.
inline int cockpitBobble=0;
inline void SetValues(const std::map<std::string,float>& values) {
    for(int view=0;view<2;++view) {
        Settings next;const std::string prefix=view?"third.f3.":"third.f2.";
        const auto get=[&](const char* key,int fallback,int low,int high) {
            const auto it=values.find(prefix+key);
            return it==values.end() || !std::isfinite(it->second)?fallback:
                static_cast<int>((std::clamp)(it->second,static_cast<float>(low),static_cast<float>(high)));
        };
        next.bobble=get("bobble",0,0,1);next.bz1=get("aim",1,0,2);
        next.distance=get("distance",150,10,1000);next.hue=get("hue",120,0,359);
        next.yUnlock=get("yunlock",0,0,1);next.rigid=get("rigid",0,0,1);
        next.laser=get("laser",0,0,1);next.single=get("single",1,0,1);next.size=get("size",100,25,400);
        next.pitch=get("pitch",30,0,100);next.roll=get("roll",0,0,100);next.smooth=get("smooth",0,0,95);
        next.lift=get("lift",0,0,20);views[view]=next;
    }
    const auto cockpit=values.find("third.f1.bobble");
    cockpitBobble=cockpit==values.end() || !std::isfinite(cockpit->second)?0:
        static_cast<int>((std::clamp)(cockpit->second,0.f,1.f));
}
inline int Index(int mode){return mode==1?0:mode==2?1:-1;}
inline float Blend(int view,float native){return view>=0 && view<2 && !views[view].bobble?1.f:native;}
// The ring stands a little toward the eye: a target's drawn mesh can bulge
// past the collision surface the ray hits and swallowed the ring (T-811).
// Moving along the eye ray keeps its screen place; the radius follows.
inline float Pull(float distance){return (std::min)(1.5f+distance*.04f,distance*.5f);}
inline float RingRadius(float eyeDistance,int size) {
    return (std::clamp)(eyeDistance*.012f*static_cast<float>((std::clamp)(size,25,400))/100.f,.05f,40.f);
}
inline bool BuildSurface(marker::Point hit,marker::Point normal,marker::Point camera,const Settings& settings,float u,float v,marker::Mesh& mesh,marker::Point* visibleCenter=nullptr) {
    mesh.vertexCount=mesh.indexCount=0;
    const auto finite=[](marker::Point p){return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z);};
    if(!settings.bz1 || !finite(hit) || !finite(normal) || !finite(camera) || !std::isfinite(u) || !std::isfinite(v))return false;
    const float normalLength=std::sqrt(normal.x*normal.x+normal.y*normal.y+normal.z*normal.z);
    const marker::Point toCamera{camera.x-hit.x,camera.y-hit.y,camera.z-hit.z};
    const float distance=std::sqrt(toCamera.x*toCamera.x+toCamera.y*toCamera.y+toCamera.z*toCamera.z);
    if(!std::isfinite(normalLength) || normalLength<.001f || !std::isfinite(distance) || distance<.01f)return false;
    const float face=normal.x*toCamera.x+normal.y*toCamera.y+normal.z*toCamera.z;
    const float scale=(face<0?-1.f:1.f)/normalLength;
    normal={normal.x*scale,normal.y*scale,normal.z*scale};
    // A stable tangent basis supports walls, slopes and ground viewed from above.
    marker::Point right=std::fabs(normal.y)<.9f?marker::Point{normal.z,0,-normal.x}:marker::Point{0,-normal.z,normal.y};
    const float rightLength=std::sqrt(right.x*right.x+right.y*right.y+right.z*right.z);
    right={right.x/rightLength,right.y/rightLength,right.z/rightLength};
    const marker::Point up{normal.y*right.z-normal.z*right.y,normal.z*right.x-normal.x*right.z,normal.x*right.y-normal.y*right.x};
    const float pull=Pull(distance);
    const marker::Point base{hit.x+toCamera.x/distance*pull,hit.y+toCamera.y/distance*pull,hit.z+toCamera.z/distance*pull};
    const float radius=RingRadius(distance-pull,settings.size),thickness=radius*.12f;
    const float hue=static_cast<float>((std::clamp)(settings.hue,0,359))/60.f,f=hue-std::floor(hue);
    float color[3]={};
    switch(static_cast<int>(hue)%6) {
        case 0:color[0]=1;color[1]=f;break;case 1:color[0]=1-f;color[1]=1;break;
        case 2:color[1]=1;color[2]=f;break;case 3:color[1]=1-f;color[2]=1;break;
        case 4:color[0]=f;color[2]=1;break;default:color[0]=1;color[2]=1-f;break;
    }
    // Outline and ink share the actual hit center; the range setting only
    // supplies the native renderer's miss distance, never a hit-point clamp.
    for(int layer=0;layer<3;++layer) {
        const float lift=.04f+layer*.01f,width=thickness*(3-layer);
        const float red=layer==2?color[0]:static_cast<float>(layer),green=layer==2?color[1]:static_cast<float>(layer),blue=layer==2?color[2]:static_cast<float>(layer);
        const marker::Point center{base.x+normal.x*lift,base.y+normal.y*lift,base.z+normal.z*lift};
        const auto point=[&](float x,float y){return marker::Point{center.x+right.x*x+up.x*y,center.y+right.y*x+up.y*y,center.z+right.z*x+up.z*y};};
        const auto quad=[&](marker::Point a,marker::Point b,marker::Point c,marker::Point d) {
            const int base=mesh.vertexCount;
            for(const auto p:{a,b,c,d})mesh.vertices[mesh.vertexCount++]={p.x,p.y,p.z,red,green,blue,1,u,v};
            for(int index:{0,1,2,0,2,3})mesh.indices[mesh.indexCount++]=static_cast<std::uint16_t>(base+index);
        };
        for(int i=0;i<16;++i) {
            const float a=(i+.12f)*6.2831853f/16,b=(i+.88f)*6.2831853f/16;
            const float outer=radius+width*.5f,inner=radius-width*.5f;
            quad(point(std::cos(a)*outer,std::sin(a)*outer),point(std::cos(b)*outer,std::sin(b)*outer),
                 point(std::cos(b)*inner,std::sin(b)*inner),point(std::cos(a)*inner,std::sin(a)*inner));
        }
        for(int i=0;i<4;++i) {
            const float a=i*1.5707963f,c=std::cos(a),s=std::sin(a),pad=(2-layer)*thickness*.5f;
            quad(point(c*(radius*1.2f-pad)+s*width*.5f,s*(radius*1.2f-pad)-c*width*.5f),
                 point(c*(radius*1.55f+pad)+s*width*.5f,s*(radius*1.55f+pad)-c*width*.5f),
                 point(c*(radius*1.55f+pad)-s*width*.5f,s*(radius*1.55f+pad)+c*width*.5f),
                 point(c*(radius*1.2f-pad)-s*width*.5f,s*(radius*1.2f-pad)+c*width*.5f));
        }
    }
    if(visibleCenter)*visibleCenter={hit.x+normal.x*.06f,hit.y+normal.y*.06f,hit.z+normal.z*.06f};
    return true;
}
inline bool Build(const float* transform,marker::Point camera,const Settings& settings,float u,float v,marker::Mesh& mesh) {
    mesh.vertexCount=mesh.indexCount=0;if(!transform || !settings.bz1 || !std::isfinite(u) || !std::isfinite(v))return false;
    for(int i=0;i<16;++i)if(!std::isfinite(transform[i]))return false;
    const marker::Point origin{transform[12],transform[13],transform[14]};
    const float length=std::sqrt(transform[8]*transform[8]+transform[9]*transform[9]+transform[10]*transform[10]);
    if(!std::isfinite(length) || length<.01f)return false;
    const float scale=(std::min)(length,static_cast<float>((std::clamp)(settings.distance,10,1000)))/length;
    const marker::Point center{origin.x+transform[8]*scale,origin.y+transform[9]*scale,origin.z+transform[10]*scale};
    const float dx=center.x-camera.x,dy=center.y-camera.y,dz=center.z-camera.z;
    const float distance=std::sqrt(dx*dx+dy*dy+dz*dz),flat=std::hypot(dx,dz);
    if(!std::isfinite(distance) || distance<.01f || flat<.001f)return false;
    const marker::Point right{dz/flat,0,-dx/flat};
    const marker::Point up{-dy*dx/(distance*flat),flat/distance,-dy*dz/(distance*flat)};
    const float radius=(std::clamp)(distance*.006f,.12f,20.f),thickness=radius*.12f;
    const float h=settings.hue/60.f,f=h-std::floor(h);float rgb[3]={};
    switch(static_cast<int>(h)%6) {
        case 0:rgb[0]=1;rgb[1]=f;break;case 1:rgb[0]=1-f;rgb[1]=1;break;
        case 2:rgb[1]=1;rgb[2]=f;break;case 3:rgb[1]=1-f;rgb[2]=1;break;
        case 4:rgb[0]=f;rgb[2]=1;break;default:rgb[0]=1;rgb[2]=1-f;break;
    }
    const auto point=[&](float x,float y){return marker::Point{center.x+right.x*x+up.x*y,center.y+up.y*y,center.z+right.z*x+up.z*y};};
    const auto quad=[&](marker::Point a,marker::Point b,marker::Point c,marker::Point d) {
        const int base=mesh.vertexCount;
        for(const auto p:{a,b,c,d})mesh.vertices[mesh.vertexCount++]={p.x,p.y,p.z,rgb[0],rgb[1],rgb[2],1,u,v};
        for(int index:{0,1,2,0,2,3})mesh.indices[mesh.indexCount++]=static_cast<std::uint16_t>(base+index);
    };
    // A thin aiming ray and a broken ring with four outward ticks, like BZ1.
    const float beam=thickness*.22f;
    quad({origin.x-right.x*beam,origin.y,origin.z-right.z*beam},
         {origin.x+right.x*beam,origin.y,origin.z+right.z*beam},point(beam,0),point(-beam,0));
    for(int i=0;i<16;++i) {
        const float a=(i+.12f)*6.2831853f/16,b=(i+.88f)*6.2831853f/16;
        quad(point(std::cos(a)*radius,std::sin(a)*radius),point(std::cos(b)*radius,std::sin(b)*radius),
             point(std::cos(b)*(radius-thickness),std::sin(b)*(radius-thickness)),point(std::cos(a)*(radius-thickness),std::sin(a)*(radius-thickness)));
    }
    for(int i=0;i<4;++i) {
        const float a=i*1.5707963f,c=std::cos(a),s=std::sin(a);
        quad(point(c*radius*1.2f-s*thickness*.5f,s*radius*1.2f+c*thickness*.5f),
             point(c*radius*1.55f-s*thickness*.5f,s*radius*1.55f+c*thickness*.5f),
             point(c*radius*1.55f+s*thickness*.5f,s*radius*1.55f-c*thickness*.5f),
             point(c*radius*1.2f+s*thickness*.5f,s*radius*1.2f-c*thickness*.5f));
    }
    return true;
}
}}
