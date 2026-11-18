#pragma once
#include "CombatVisuals.h"
namespace vrv { namespace combatvisuals {
// Cosmetic capture only: the engine still processes every shot/explosion.
// Bound burst work before tracing or skinning. First hits in new places get
// through; repeated hits in one metre of the same surface need at most eight
// samples per second. Fixed storage, no world scan or heap allocation.
class CaptureBudget {
    struct Cell {int x=0,y=0,z=0,profile=0;double window=-1;unsigned count=0;};
    std::array<Cell,1024> cells_{};
    double window_=-1;unsigned total_=0;
public:
    unsigned long long accepted=0,repeated=0,limited=0;
    bool Accept(Point point,int profile,double now){
        if(!Finite(point) || !std::isfinite(now) || now<0 || std::fabs(point.x)>1e6f || std::fabs(point.y)>1e6f || std::fabs(point.z)>1e6f)return false;
        const double window=std::floor(now*4);
        if(window!=window_){window_=window;total_=0;}
        if(total_>=128){++limited;return false;}
        const int x=static_cast<int>(std::floor(point.x)),y=static_cast<int>(std::floor(point.y)),z=static_cast<int>(std::floor(point.z));
        const unsigned hash=static_cast<unsigned>(x)*73856093u^static_cast<unsigned>(y)*19349663u^static_cast<unsigned>(z)*83492791u^static_cast<unsigned>(profile)*2654435761u;
        auto& cell=cells_[hash%cells_.size()];
        if(cell.window!=window || cell.x!=x || cell.y!=y || cell.z!=z || cell.profile!=profile)cell={x,y,z,profile,window,0};
        if(cell.count>=2){++repeated;return false;}
        ++cell.count;++total_;++accepted;return true;
    }
    void Clear(){cells_={};window_=-1;total_=0;accepted=repeated=limited=0;}
};
} }
