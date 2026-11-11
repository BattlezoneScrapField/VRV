#pragma once
#include "CommandMarker.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <vector>

namespace vrv { namespace combatvisuals {
// ExplosionClass::Build (thiscall kind; pose, owner, 0) and the instruction
// pair the impact observer replaces: xor eax,esp; mov [esp+0x54],eax. It must
// stay outside every EngineApiProfile site, or each re-verifying Install fails.
inline constexpr std::uint32_t kImpactEntry=0x238dd1,kImpactObserved=0x238ddf,kImpactObservedSize=6;
using Point=marker::Point;
inline Point Add(Point a,Point b){return {a.x+b.x,a.y+b.y,a.z+b.z};}
inline Point Scale(Point a,float s){return {a.x*s,a.y*s,a.z*s};}
inline float Dot(Point a,Point b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline Point Cross(Point a,Point b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline bool Finite(Point a){return std::isfinite(a.x)&&std::isfinite(a.y)&&std::isfinite(a.z);}
inline bool Unit(Point& a){const float n=std::sqrt(Dot(a,a));if(!std::isfinite(n)||n<.0001f)return false;a=Scale(a,1/n);return true;}
struct Settings {
    bool holes=true,numbers=false,damage=true,healing=true,outline=true,chips=true;
    int holeLimit=262144,holeDraw=4096,numberLimit=64,scope=0,motion=0,palette=0;
    float holeLife=600,holeFade=600,holeRange=600,holeSize=1,holeAlpha=.8f;
    float numberLife=1.5f,numberRange=600,numberSize=1,rise=2,spread=.6f,height=1.5f,alpha=1,fade=.45f;
    float damageColor[3]={1,1,1},healColor[3]={.2f,1,.35f};
    float chipLife=4,chipSize=1.5f,chipDensity=1;int chipLimit=8192;
};
inline Settings FromValues(const std::map<std::string,float>& values) {
    Settings s;
    const auto value=[&](const char* key,float fallback,float low,float high){
        const auto at=values.find(key);const float v=at==values.end()?fallback:at->second;
        return std::isfinite(v)?(std::clamp)(v,low,high):fallback;
    };
    s.holes=value("holes.on",1,0,1)!=0;s.holeLife=value("holes.life",600,1,3600);
    s.holeFade=value("holes.fade",600,0,3600);s.holeRange=value("holes.range",600,50,2000);
    s.holeLimit=static_cast<int>(value("holes.limit",262144,1024,1048576));
    s.holeDraw=static_cast<int>(value("holes.draw",4096,64,65536));
    s.holeSize=value("holes.size",100,25,800)*.01f;s.holeAlpha=value("holes.alpha",80,0,100)*.01f;
    s.chips=value("chips.on",1,0,1)!=0;s.chipLife=value("chips.life",40,5,200)*.1f;
    s.chipSize=value("chips.size",150,25,500)*.01f;s.chipDensity=value("chips.density",100,0,400)*.01f;
    s.chipLimit=static_cast<int>(value("chips.limit",8192,128,65536));
    s.numbers=value("numbers.on",0,0,1)!=0;s.damage=value("numbers.damage",1,0,1)!=0;
    s.healing=value("numbers.heal",1,0,1)!=0;s.scope=static_cast<int>(value("numbers.scope",0,0,2));
    s.motion=static_cast<int>(value("numbers.motion",0,0,3));s.palette=static_cast<int>(value("numbers.palette",0,0,4));
    s.numberLife=value("numbers.life",15,3,100)*.1f;s.numberRange=value("numbers.range",600,25,2000);
    s.numberSize=value("numbers.size",100,25,400)*.01f;s.numberLimit=static_cast<int>(value("numbers.limit",64,8,256));
    s.rise=value("numbers.rise",200,0,1500)*.01f;s.spread=value("numbers.spread",60,0,1000)*.01f;
    s.height=value("numbers.height",150,0,1000)*.01f;s.alpha=value("numbers.alpha",100,0,100)*.01f;
    s.fade=value("numbers.fade",45,5,100)*.01f;s.outline=value("numbers.outline",1,0,1)!=0;
    const char* damage[]={"numbers.r","numbers.g","numbers.b"};
    const char* heal[]={"numbers.hr","numbers.hg","numbers.hb"};
    for(int c=0;c<3;++c){s.damageColor[c]=value(damage[c],s.damageColor[c]*255,0,255)/255;s.healColor[c]=value(heal[c],s.healColor[c]*255,0,255)/255;}
    return s;
}
inline void Palette(std::map<std::string,float>& values,int preset) {
    static const int colors[4][6]={{255,255,255,51,255,89},{255,155,55,120,255,70},{110,210,255,90,255,210},{255,205,95,255,245,190}};
    if(preset<0 || preset>=4)return;
    const char* keys[]={"numbers.r","numbers.g","numbers.b","numbers.hr","numbers.hg","numbers.hb"};
    for(int c=0;c<6;++c)values[keys[c]]=static_cast<float>(colors[preset][c]);
}
inline float Fade(double age,float life,float fade) {
    if(!std::isfinite(age) || age<0 || age>=life || life<=0)return 0;
    fade=(std::clamp)(fade,0.f,life);
    return fade<=0 || age<=life-fade?1.f:static_cast<float>((life-age)/fade);
}
struct Mark {
    Point point{},normal{0,1,0},localPoint{},localNormal{};double born=0;float radius=.2f;unsigned parent=0,seed=0;
    int cellPrev=-1,cellNext=-1,older=-1,newer=-1;bool active=false;
};
// Intrusive spatial and age lists: one allocation per live slot, O(1) age
// eviction, and only occupied nearby cells visited for drawing. No entities.
class Marks {
    using Cell=std::pair<int,int>;
    std::vector<Mark> slots_;
    std::vector<int> free_;
    std::map<Cell,int> cells_;
    std::set<int> attached_;
    mutable std::vector<std::pair<float,int>> order_; // Nearby's per-frame scratch
    int oldest_=-1,newest_=-1,count_=0;
    static Cell At(Point p){return {static_cast<int>(std::floor(p.x/32)),static_cast<int>(std::floor(p.z/32))};}
public:
    int Count()const{return count_;}
    int Attached()const{return static_cast<int>(attached_.size());}
    bool HasAttachments()const{return !attached_.empty();}
    size_t Allocated()const{return slots_.size();}
    void Clear(){slots_.clear();free_.clear();cells_.clear();attached_.clear();order_.clear();oldest_=newest_=-1;count_=0;}
    // A hull's holes go with the hull: once the engine deletes (or re-adds) the
    // object, its marks would only be walked every frame for nothing (T-787).
    int DropParent(unsigned parent){
        if(!parent)return 0;
        std::vector<int> gone;for(int id:attached_)if(slots_[id].parent==parent)gone.push_back(id);
        for(int id:gone)Remove(id);
        return static_cast<int>(gone.size());
    }
    void Remove(int id){
        if(id<0 || static_cast<size_t>(id)>=slots_.size() || !slots_[id].active)return;
        auto& m=slots_[id];const auto cell=At(m.point);
        if(m.cellPrev>=0)slots_[m.cellPrev].cellNext=m.cellNext;
        else {const auto at=cells_.find(cell);if(at!=cells_.end()){if(m.cellNext<0)cells_.erase(at);else at->second=m.cellNext;}}
        if(m.cellNext>=0)slots_[m.cellNext].cellPrev=m.cellPrev;
        if(m.older>=0)slots_[m.older].newer=m.newer;else oldest_=m.newer;
        if(m.newer>=0)slots_[m.newer].older=m.older;else newest_=m.older;
        if(m.parent)attached_.erase(id);
        m.active=false;free_.push_back(id);--count_;
    }
    void Expire(double now,float life){while(oldest_>=0 && now-slots_[oldest_].born>=life)Remove(oldest_);}
    bool Push(Mark mark,int capacity){
        if(capacity<1 || capacity>1048576 || !Finite(mark.point) || !Unit(mark.normal) ||
            !std::isfinite(mark.born) || mark.born<0 || !std::isfinite(mark.radius) || mark.radius<=0)return false;
        // Avoid float-to-int overflow in the spatial index on malformed input.
        if(std::fabs(mark.point.x)>1000000 || std::fabs(mark.point.z)>1000000)return false;
        while(count_>=capacity)Remove(oldest_);
        int id;
        if(free_.empty()){id=static_cast<int>(slots_.size());slots_.push_back({});}else{id=free_.back();free_.pop_back();}
        mark.cellPrev=-1;const auto cell=At(mark.point);const auto old=cells_.find(cell);
        mark.cellNext=old==cells_.end()?-1:old->second;if(mark.cellNext>=0)slots_[mark.cellNext].cellPrev=id;
        mark.older=newest_;mark.newer=-1;mark.active=true;
        if(newest_>=0)slots_[newest_].newer=id;else oldest_=id;
        newest_=id;slots_[id]=mark;cells_[cell]=id;if(mark.parent)attached_.insert(id);++count_;return true;
    }
    // Hull marks first: moving hulls may have left their birth cell, and the
    // host resolves their current pose/visibility/range once per parent and
    // frame. Then the occupied cells within range, nearest first, so a drawing
    // budget that stops the walk leaves the farthest marks undrawn, never the
    // ones in front of the player (the map order cut them anywhere, T-787).
    template<class Visit> void Nearby(Point camera,float range,Visit visit)const {
        for(int id:attached_)if(!visit(id,slots_[id]))return;
        if(!Finite(camera) || !std::isfinite(range) || range<=0)return;
        const float square=range*range;
        order_.clear();
        const auto consider=[&](const std::pair<const Cell,int>& cell){
            const float x=static_cast<float>(cell.first.first*32),z=static_cast<float>(cell.first.second*32);
            const float dx=(std::max)({x-camera.x,0.f,camera.x-(x+32)}),dz=(std::max)({z-camera.z,0.f,camera.z-(z+32)});
            const float d=dx*dx+dz*dz;if(d<=square)order_.emplace_back(d,cell.second);
        };
        // Only the columns within range are looked up when that is fewer
        // than all occupied cells (stored marks are within +-1e6 m).
        const double columns=2*std::ceil(static_cast<double>(range)/32)+2;
        if(std::fabs(camera.x)<=2e6f && std::fabs(camera.z)<=2e6f && range<=2e6f && columns<static_cast<double>(cells_.size())) {
            const int x0=static_cast<int>(std::floor((camera.x-range)/32)),x1=static_cast<int>(std::floor((camera.x+range)/32));
            const int z0=static_cast<int>(std::floor((camera.z-range)/32)),z1=static_cast<int>(std::floor((camera.z+range)/32));
            for(int x=x0;x<=x1;++x)
                for(auto at=cells_.lower_bound({x,z0});at!=cells_.end() && at->first.first==x && at->first.second<=z1;++at)consider(*at);
        } else for(const auto& cell:cells_)consider(cell);
        std::sort(order_.begin(),order_.end());
        for(const auto& cell:order_)
            for(int id=cell.second;id>=0;id=slots_[id].cellNext){
                const auto& m=slots_[id];
                const float px=m.point.x-camera.x,pz=m.point.z-camera.z;
                if(!m.parent && px*px+pz*pz<=square)if(!visit(id,m))return;
            }
    }
};
struct Number {Point point{};double born=0;long amount=0;bool healing=false;unsigned seed=0;};
struct Pending {int victim=0;long before=0,maximum=0;float requested=0;Point point{};};
// A service truck restores hull directly, +healthRate per second in small
// per-turn steps, without a PreDamage event (T-818 probe: ivserv +2 per turn,
// its PreDamage calls carry 0). Hull gains of a unit beside a working medic
// are summed and shown once per kMEND_SECONDS, and when the repair stops.
inline constexpr double kMEND_SECONDS=1.0;
struct Mend {long hull=0,gained=0;double since=0,seen=0;Point point{};};
class Numbers {
    std::map<int,Pending> pending_;
    std::map<int,Mend> mending_;
    std::vector<Number> visible_;
    unsigned sequence_=0;
    void Emit(Point point,double now,long amount,bool healing,const Settings& s){
        if(amount<=0 || !Finite(point) || !std::isfinite(now) || now<0)return;
        while(visible_.size()>=static_cast<size_t>((std::max)(1,s.numberLimit)))visible_.erase(visible_.begin());
        visible_.push_back({point,now,amount,healing,++sequence_});
    }
public:
    void Clear(){pending_.clear();mending_.clear();visible_.clear();sequence_=0;}
    const std::vector<Number>& Visible()const{return visible_;}
    size_t PendingCount()const{return pending_.size();}
    size_t MendingCount()const{return mending_.size();}
    void Resolve(int victim,long after,double now,const Settings& s,bool exists=true){
        const auto at=pending_.find(victim);if(at==pending_.end())return;
        const auto event=at->second;pending_.erase(at);if(!exists || !s.numbers)return;
        const long before=(std::max)(0L,event.before);
        after=(std::max)(0L,after);if(event.maximum>0)after=(std::min)(after,event.maximum);
        const long change=after-before;
        if((event.requested>0 && change>=0) || (event.requested<0 && change<=0) || !change)return;
        const bool healing=change>0;
        // A gain this event already explains is not a medic's repair too.
        if(healing){const auto mend=mending_.find(victim);if(mend!=mending_.end())mend->second.hull=after;}
        if((healing&&!s.healing) || (!healing&&!s.damage))return;
        Emit(event.point,now,healing?change:-change,healing,s);
    }
    // Once per turn for each unit beside a working medic; Turn() closes the
    // repairs of units no longer reported.
    void Mending(int unit,long hull,long maximum,Point point,double now,const Settings& s){
        if(!unit || !s.numbers || !s.healing || !Finite(point) || !std::isfinite(now) || now<0)return;
        hull=(std::max)(0L,hull);if(maximum>0)hull=(std::min)(hull,maximum);
        const auto at=mending_.find(unit);
        if(at==mending_.end()){if(mending_.size()<1024)mending_[unit]={hull,0,now,now,point};return;}
        auto& m=at->second;
        if(hull>m.hull){if(!m.gained)m.since=now;m.gained+=hull-m.hull;}
        m.hull=hull;m.seen=now;m.point=point;
        if(m.gained>0 && now-m.since>=kMEND_SECONDS-1e-6){Emit(m.point,now,m.gained,true,s);m.gained=0;}
    }
    void Observe(int victim,long before,long maximum,float requested,Point point,bool eligible,double now,const Settings& s){
        Resolve(victim,before,now,s);
        if(!victim || !eligible || !s.numbers || !std::isfinite(requested) || requested==0 || !Finite(point))return;
        if(pending_.size()<1024)pending_[victim]={victim,before,maximum,requested,point};
    }
    void Forget(int victim){pending_.erase(victim);mending_.erase(victim);}
    template<class Health> void Turn(double now,const Settings& s,Health health){
        std::vector<int> victims;for(const auto& hit:pending_)victims.push_back(hit.first);
        for(int victim:victims){long after=0;const bool exists=health(victim,after);Resolve(victim,after,now,s,exists);}
        // Repairs no longer reported (medic gone, moved off, or the scan stopped).
        for(auto at=mending_.begin();at!=mending_.end();) {
            if(std::isfinite(now) && now-at->second.seen<=.2)++at;
            else {if(s.numbers && s.healing)Emit(at->second.point,now,at->second.gained,true,s);at=mending_.erase(at);}
        }
        if(!s.numbers || !s.healing)mending_.clear();
        visible_.erase(std::remove_if(visible_.begin(),visible_.end(),[&](const Number& n){return now<n.born || now-n.born>=s.numberLife;}),visible_.end());
    }
};
inline Point Animated(const Number& n,double now,const Settings& s){
    const float t=(std::clamp)(static_cast<float>((now-n.born)/s.numberLife),0.f,1.f);
    const float side=(n.seed&1)?1.f:-1.f;
    Point out=n.point;out.y+=s.height+s.rise*t;
    if(s.motion==1){out.x+=side*s.spread*t;out.y+=s.rise*2*t*(1-t);}
    else if(s.motion==2){const float angle=static_cast<float>(n.seed%97)*.647f;out.x+=std::cos(angle)*s.spread*t;out.z+=std::sin(angle)*s.spread*t;}
    else if(s.motion==3){out.x+=side*s.spread*std::sin(t*3.14159265f)*.3f;out.y+=s.rise*std::sin(t*3.14159265f)*.25f;}
    return out;
}
struct State {Settings settings;Marks marks;Numbers numbers;std::vector<std::string> impactNames;};
inline State state;
inline std::mutex stateMutex;
inline unsigned captured=0,drawn=0,drawnNumbers=0,failedBatches=0,measured=0;
// Drawing cost per frame (T-787): the summary at mission end, and a line for a
// frame that took 20 ms or more, at most one per 10 s of game time.
inline unsigned drawFrames=0;
inline double drawMs=0,drawMaxMs=0,slowDrawAt=-1;
inline void SetValues(const std::map<std::string,float>& values){
    std::lock_guard<std::mutex> lock(stateMutex);state.settings=FromValues(values);
    if(!state.settings.numbers)state.numbers.Clear();
}
inline Settings Current(){std::lock_guard<std::mutex> lock(stateMutex);return state.settings;}
} }
