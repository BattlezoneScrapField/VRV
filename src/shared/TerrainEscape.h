#pragma once
#include "AiJet.h"

namespace vrv { namespace terrainescape {
// A recovery leg after falling off a bridge must lead down onto driveable
// ground. A flat endpoint alone says nothing about the intervening cliff.
template<class Floor> bool Find(aijet::Vec p,aijet::Vec& out,Floor floor) {
    const float base=floor(p.x,p.z);
    if(!aijet::Finite(p) || !std::isfinite(base) || p.y-base>8 || p.y<base-3) return false;
    const float gx=floor(p.x-8,p.z)-floor(p.x+8,p.z);
    const float gz=floor(p.x,p.z-8)-floor(p.x,p.z+8);
    const float fall=std::hypot(gx,gz);
    if(!std::isfinite(fall) || fall<14) return false;
    float best=-1;
    // Very steep walls can still have a safe shallow diagonal down. Search
    // along the contour too; every intermediate drop and landing stays checked.
    for(float angle:{0.0f,0.45f,-0.45f,0.9f,-0.9f,1.2f,-1.2f,1.4f,-1.4f})
        for(float distance:{24.0f,40.0f,64.0f,96.0f,128.0f,192.0f}) {
        const float dx=(gx*std::cos(angle)-gz*std::sin(angle))/fall;
        const float dz=(gz*std::cos(angle)+gx*std::sin(angle))/fall;
        float previous=base;bool safe=true;
        for(float d=4;d<=distance;d+=4) {
            const float y=floor(p.x+dx*d,p.z+dz*d);
            if(!std::isfinite(y) || y>previous+1 || previous-y>10) {safe=false;break;}
            previous=y;
        }
        if(!safe || previous>base-4) continue;
        const float x=p.x+dx*distance,z=p.z+dz*distance;
        for(aijet::Vec edge:{aijet::Vec{4,0,0},aijet::Vec{-4,0,0},aijet::Vec{0,0,4},aijet::Vec{0,0,-4}}) {
            const float y=floor(x+edge.x,z+edge.z);
            if(!std::isfinite(y) || std::fabs(y-previous)>3) {safe=false;break;}
        }
        const float score=base-previous-distance*0.1f;
        if(safe && score>best) {best=score;out={x,previous,z};}
    }
    return best>=0;
}
} }
