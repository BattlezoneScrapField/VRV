#pragma once
#include "CommandMarker.h"
#include "DecalProfiles.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <map>
#include <limits>
#include <mutex>
#include <tuple>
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
// Highest world-space corner of the scaled model box, including pitch/roll.
inline Point AboveBounds(Point origin,Point right,Point up,Point front,const float* lo,const float* hi) {
    Point out=origin;
    for(int x=0;x<2;++x)for(int y=0;y<2;++y)for(int z=0;z<2;++z){
        const Point corner=Add(origin,Add(Add(Scale(right,x?hi[0]:lo[0]),Scale(up,y?hi[1]:lo[1])),Scale(front,z?hi[2]:lo[2])));
        if(Finite(corner))out.y=(std::max)(out.y,corner.y);
    }
    out.y+=.25f;return out;
}
struct Settings {
    bool holes=true,numbers=false,stack=false,damage=true,healing=true,outline=true,chips=true,metal=true,scorch=true,blood=true;
    int holeLimit=262144,holeDraw=4096,numberLimit=64,scope=0,motion=0,palette=0,metalBlend=0;
    float holeLife=600,holeFade=600,holeRange=600,holeSize=1,holeAlpha=.8f,holeAdapt=1,scorchSize=1;
    float numberLife=1.5f,numberRange=600,numberSize=1,rise=2,spread=.6f,height=1.5f,alpha=1,fade=.45f;
    float damageColor[3]={1,1,1},healColor[3]={.2f,1,.35f};
    float chipLife=4,chipSize=1.5f,chipDensity=1;int chipLimit=8192;
    // T-842: each decal kind's settings for each weapon category
    // (DecalProfiles.h), and the longest life and range among them.
    decals::Profile decal[decals::Profiles];
    float decalLife=600,decalRange=600;
};
// Longest fragment life, in tenths of a second (T-839).
constexpr float kCHIP_LIFE_MAX=60;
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
    s.holeAdapt=value("holes.adapt",100,0,100)*.01f;
    // T-833: metal holes on craft and the races' buildings, and the blend
    // they are drawn with (CombatVisualGeometry.h MetalBlend).
    s.metal=value("holes.metal",1,0,1)!=0;s.metalBlend=static_cast<int>(value("holes.metalblend",0,0,4));
    // T-832: ground marks of blasts (scorch, a mortar's crack) and pilots' blood.
    s.scorch=value("holes.scorch",1,0,1)!=0;s.blood=value("holes.blood",1,0,1)!=0;
    s.scorchSize=value("holes.scorchsize",100,25,400)*.01f;
    s.chips=value("chips.on",1,0,1)!=0;
    // T-839: at most 6 s. Hunt probes (36 vs 16): fight FPS 180-199 without
    // VRV chips, 152-158 at 4 s, 128-141 (min 60) at the owner's 14 s.
    s.chipLife=value("chips.life",40,5,kCHIP_LIFE_MAX)*.1f;
    s.chipSize=value("chips.size",150,25,500)*.01f;s.chipDensity=value("chips.density",100,0,400)*.01f;
    s.chipLimit=static_cast<int>(value("chips.limit",8192,128,65536));
    s.numbers=value("numbers.on",0,0,1)!=0;s.damage=value("numbers.damage",1,0,1)!=0;
    s.stack=value("numbers.stack",0,0,1)!=0;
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
    s.decalLife=1;s.decalRange=25;
    for(int i=0;i<decals::Profiles;++i) {
        s.decal[i]=decals::Read(values,i/decals::Kinds,i%decals::Kinds);
        s.decalLife=(std::max)(s.decalLife,s.decal[i].life);s.decalRange=(std::max)(s.decalRange,s.decal[i].range);
    }
    return s;
}
inline void Palette(std::map<std::string,float>& values,int preset) {
    static const int colors[4][6]={{255,255,255,51,255,89},{255,155,55,120,255,70},{110,210,255,90,255,210},{255,205,95,255,245,190}};
    if(preset<0 || preset>=4)return;
    const char* keys[]={"numbers.r","numbers.g","numbers.b","numbers.hr","numbers.hg","numbers.hb"};
    for(int c=0;c<6;++c)values[keys[c]]=static_cast<float>(colors[preset][c]);
}
// A neutral object (team 0: rocks, crates, plants) is always drawn, but the
// engine keeps its per-team sight bits clear (T-828: morock01 read 0 even
// right after they were set), so only a team's object must be seen by the
// player to carry holes; a hole on an unseen craft would show where it is.
inline bool CarriesHoles(int team,bool seen){return team==0 || seen;}
// T-833: what wears metal holes: every craft and the races' buildings
// (ISDF, Scion, Hadean, Cerberi). A prop keeps the plain ones: rocks and
// crates are CLASS_I76BUILDING of team 0 (morock01) without a race prefix
// (i, f, e or c, then b: ibwall, fbspir). The terrain is never metal.
inline bool MetalObject(bool craft,bool building,int team,const char* goClass,const char* cfg) {
    if(craft)return true;
    if(!building)return false;
    if(team!=0)return true;
    if(goClass && *goClass) {
        const char* prop="CLASS_I76BUILDING";const char* c=goClass;
        while(*c && *prop && (*c==*prop || *c-'a'+'A'==*prop)){++c;++prop;}
        if(*c || *prop)return true;
    }
    if(cfg && cfg[0] && cfg[1]) {
        const char race=static_cast<char>(cfg[0]|0x20),kind=static_cast<char>(cfg[1]|0x20);
        if((race=='i' || race=='f' || race=='e' || race=='c') && kind=='b')return true;
    }
    return false;
}
// T-832: what VRV knows of a blast class from the ODFs (WeaponFx.h Roles):
// the most damage of the rounds that make it and of itself, its damage
// radius, and whether a mortar (grenade, bouncebomb) lands with it.
// T-842: and the weapon category its decals follow (WeaponFx.h ProjectDecalSources).
struct Blast {float damage=0,radius=0;bool mortar=false;int source=hitmarker::UnknownWeapon;};
enum DecalKind:unsigned char {kHOLE_MARK=0,kSCORCH_MARK,kSTOMP_MARK,kBLOOD_MARK};
// T-842: the profile of a mark (Settings::decal) a blast of this category leaves.
inline unsigned char HoleProfile(const Blast& blast,bool metal){return static_cast<unsigned char>(decals::Index(blast.source,metal?decals::Metal:decals::Hole));}
inline unsigned char GroundProfile(const Blast& blast){return static_cast<unsigned char>(decals::Index(blast.source,blast.mortar?decals::Crack:decals::Scorch));}
inline unsigned char BloodProfile(){return static_cast<unsigned char>(decals::Index(hitmarker::UnknownWeapon,decals::Blood));}
inline const decals::Profile& ProfileOf(const Settings& s,unsigned char profile){return s.decal[(std::min)(static_cast<int>(profile),decals::Profiles-1)];}
// A metal hole drawn as a plain one (metal holes off, or their atlases did
// not load) follows its category's plain holes.
inline unsigned char PlainOf(unsigned char profile){return profile%decals::Kinds==decals::Metal?static_cast<unsigned char>(profile-decals::Metal+decals::Hole):profile;}
// The blend of a metal hole: its own, or with Base the Metal blend line's.
inline int ProfileBlend(const decals::Profile& look,int shared){return look.blend<0?shared:look.blend;}
// A blast's ground mark grows with its strength: a minigun's 0.27 m, a
// cannon's (250) 1.3 m, a mortar's (400, 50 m reach) 3.1 m, at most 4 m.
inline float ScorchRadius(const Blast& blast) {
    const float damage=std::isfinite(blast.damage) && blast.damage>0?blast.damage:0;
    const float reach=std::isfinite(blast.radius) && blast.radius>0?blast.radius:0;
    return (std::clamp)(.08f*std::sqrt(damage)+.03f*reach,.25f,4.f);
}
inline unsigned char BlastDecal(const Blast& blast){return blast.mortar?kSTOMP_MARK:kSCORCH_MARK;}
// A pilot's blood: 0.8..1.2 m, from the mark's seed.
inline float BloodRadius(unsigned seed){return .8f+.05f*static_cast<float>(seed%9);}
inline bool IsPersonClass(const char* goClass){return goClass && !std::strcmp(goClass,"CLASS_PERSON");}
// Holes are hull damage (T-830): an object whose hull was below its maximum
// while it carried holes, and is whole again (pod, service truck, any other
// repair), loses them. A hole on an object that never lost hull (a scratch on
// an indestructible rock, a full hull before the blast's damage lands) stays
// until it expires.
// open: the holder was deployed when its holes were put on (T-843): they sit
// on the deployed pose, and go when it folds again (and the other way round).
// skin (T-852): its holes follow the live bones through deploy/morph, so a
// pose change keeps them.
struct HoleHolder {int handle=0;bool hurt=false;bool open=false;bool skin=false;};
inline bool Healed(HoleHolder& holder,long hull,long maximum) {
    if(maximum<=0)return false;
    if(hull<maximum){holder.hurt=true;return false;}
    return holder.hurt;
}
inline void Hold(HoleHolder& holder,int handle,long hull,long maximum,bool open=false,bool skin=false) {
    if(holder.handle!=handle || (!skin && holder.open!=open))holder={handle,false,open,skin};
    holder.open=open;holder.skin=skin;
    if(maximum>0 && hull<maximum)holder.hurt=true;
}
inline bool Refolded(const HoleHolder& holder,bool open){return !holder.skin && holder.open!=open;}
inline float Fade(double age,float life,float fade) {
    if(!std::isfinite(age) || age<0 || age>=life || life<=0)return 0;
    fade=(std::clamp)(fade,0.f,life);
    return fade<=0 || age<=life-fade?1.f:static_cast<float>((life-age)/fade);
}
struct Mark {
    Point point{},normal{0,1,0},localPoint{},localNormal{};double born=0;float radius=.2f;unsigned parent=0,seed=0;
    // Full engine handle captured at impact, including its upper bits. The
    // masked parent remains the intrusive-list key, never a handle to resolve
    // by enumerating every object in the world each rendered frame.
    int parentHandle=0;
    int ParentHandle()const{return parent && (static_cast<unsigned>(parentHandle)&0xfffff)==parent?parentHandle:0;}
    int cellPrev=-1,cellNext=-1,older=-1,newer=-1;bool active=false,metal=false,sparse=false;
    // T-832: 0 a bullet hole, else a ground decal (DecalKind); a wide one on
    // the terrain keeps the ground's heights under its 5 x 5 grid.
    unsigned char decal=0;bool grid=false;signed char lift[25]={};
    // T-842: its settings (Settings::decal), so a change shows on marks already made.
    unsigned char profile=static_cast<unsigned char>(decals::Index(hitmarker::UnknownWeapon,decals::Hole));
    // T-852: a point on a skin triangle follows its deformed vertices.
    int skinTriangle=-1;
    float skinU=0,skinV=0,skinSide=1;
};
// Intrusive spatial and age lists: one allocation per live slot, O(1) age
// eviction, and only occupied nearby cells visited for drawing. No entities.
class Marks {
    using Cell=std::pair<int,int>;
    std::vector<Mark> slots_;
    std::vector<int> free_;
    std::map<Cell,int> cells_;
    std::set<int> attached_;
    using DensityKey=std::tuple<int,int,int,int,int,int,int,int>;
    std::map<DensityKey,int> density_;
    mutable std::vector<std::pair<float,int>> order_; // Nearby's per-frame scratch
    int oldest_=-1,newest_=-1,count_=0;
    static Cell At(Point p){return {static_cast<int>(std::floor(p.x/32)),static_cast<int>(std::floor(p.z/32))};}
    static DensityKey DensityAt(const Mark& m){
        const Point p=m.parent?m.localPoint:m.point,n=m.parent?m.localNormal:m.normal;
        float cell=m.decal?1.f:.5f;int level=0;
        while(cell<m.radius && cell<16){cell*=2;++level;}
        int face=0;if(std::fabs(n.y)>std::fabs(n.x))face=1;
        if(std::fabs(n.z)>(face?std::fabs(n.y):std::fabs(n.x)))face=2;
        const float component=face==0?n.x:face==1?n.y:n.z;
        return {m.ParentHandle(),static_cast<int>(m.profile)*8+m.decal*2+(m.metal?1:0),level,
            static_cast<int>(std::floor(p.x/cell)),static_cast<int>(std::floor(p.y/cell)),static_cast<int>(std::floor(p.z/cell)),
            2*face+(component<0?1:0),m.skinTriangle};
    }
public:
    int Count()const{return count_;}
    int Attached()const{return static_cast<int>(attached_.size());}
    bool HasAttachments()const{return !attached_.empty();}
    size_t Allocated()const{return slots_.size();}
    void Clear(){slots_.clear();free_.clear();cells_.clear();attached_.clear();density_.clear();order_.clear();oldest_=newest_=-1;count_=0;}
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
        if(m.sparse){const auto at=density_.find(DensityAt(m));if(at!=density_.end() && at->second==id)density_.erase(at);}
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
        mark.older=newest_;mark.newer=-1;mark.active=true;mark.sparse=false;
        if(newest_>=0)slots_[newest_].newer=id;else oldest_=id;
        newest_=id;slots_[id]=mark;cells_[cell]=id;if(mark.parent)attached_.insert(id);++count_;return true;
    }
    // Keep a battle scar rather than thousands of indistinguishable overlays.
    // Repeated hits refresh the existing scar without changing its position,
    // seed or geometry. Separate faces, profiles, parents and skin triangles
    // retain separate marks. Raw Push remains available for exact fixtures.
    bool PushSparse(Mark mark,int capacity){
        const Point point=mark.parent?mark.localPoint:mark.point,normal=mark.parent?mark.localNormal:mark.normal;
        if(capacity<1 || capacity>1048576 || !Finite(point) || !Finite(normal) || !Finite(mark.point) || !std::isfinite(mark.radius) || mark.radius<=0 ||
           !std::isfinite(mark.born) || mark.born<0 || std::fabs(point.x)>1e6f || std::fabs(point.y)>1e6f || std::fabs(point.z)>1e6f || !Unit(mark.normal))return false;
        const auto key=DensityAt(mark);const auto at=density_.find(key);
        if(at!=density_.end()){
            const int id=at->second;auto& old=slots_[id];
            if(mark.born<=old.born)return true;
            old.born=mark.born;
            if(id!=newest_){
                if(old.older>=0)slots_[old.older].newer=old.newer;else oldest_=old.newer;
                if(old.newer>=0)slots_[old.newer].older=old.older;
                old.older=newest_;old.newer=-1;slots_[newest_].newer=id;newest_=id;
            }
            return true;
        }
        if(!Push(mark,(std::min)(capacity,16384)))return false;
        slots_[newest_].sparse=true;density_.emplace(key,newest_);return true;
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
struct Number {Point point{};double born=0;long amount=0;bool healing=false;unsigned seed=0;int victim=0;bool stacked=false;};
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
    void Emit(int victim,Point point,double now,long amount,bool healing,const Settings& s){
        if(amount<=0 || !Finite(point) || !std::isfinite(now) || now<0)return;
        if(s.stack)for(auto& n:visible_)if(n.stacked && n.victim==victim && n.healing==healing && now>=n.born && now-n.born<s.numberLife){
            const long room=(std::numeric_limits<long>::max)()-n.amount;
            n.amount+= (std::min)(amount,room);n.point=point;n.born=now;return;
        }
        while(visible_.size()>=static_cast<size_t>((std::max)(1,s.numberLimit)))visible_.erase(visible_.begin());
        visible_.push_back({point,now,amount,healing,++sequence_,victim,s.stack});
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
        Emit(victim,event.point,now,healing?change:-change,healing,s);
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
        if(m.gained>0 && now-m.since>=kMEND_SECONDS-1e-6){Emit(unit,m.point,now,m.gained,true,s);m.gained=0;}
    }
    void Observe(int victim,long before,long maximum,float requested,Point point,bool eligible,double now,const Settings& s){
        Resolve(victim,before,now,s);
        if(!victim || !eligible || !s.numbers || !std::isfinite(requested) || requested==0 || !Finite(point))return;
        if(pending_.size()<1024)pending_[victim]={victim,before,maximum,requested,point};
    }
    void Forget(int victim){pending_.erase(victim);mending_.erase(victim);for(auto& n:visible_)if(n.victim==victim)n.stacked=false;}
    template<class Health> void Turn(double now,const Settings& s,Health health){
        std::vector<int> victims;for(const auto& hit:pending_)victims.push_back(hit.first);
        for(int victim:victims){long after=0;const bool exists=health(victim,after);Resolve(victim,after,now,s,exists);}
        // Repairs no longer reported (medic gone, moved off, or the scan stopped).
        for(auto at=mending_.begin();at!=mending_.end();) {
            if(std::isfinite(now) && now-at->second.seen<=.2)++at;
            else {if(s.numbers && s.healing)Emit(at->first,at->second.point,now,at->second.gained,true,s);at=mending_.erase(at);}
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
struct State {Settings settings;Marks marks;Numbers numbers;std::vector<std::string> impactNames;std::map<std::string,Blast> blasts;};
inline bool HasDrawWork(const State& s){return (s.settings.holes && s.marks.Count()) || (s.settings.numbers && !s.numbers.Visible().empty());}
inline State state;
inline std::mutex stateMutex;
inline unsigned captured=0,drawn=0,drawnNumbers=0,failedBatches=0,measured=0;
// Drawing cost per frame (T-787): the summary at mission end, and a line for a
// frame that took 20 ms or more, at most one per 10 s of game time.
inline unsigned drawFrames=0;
inline double drawMs=0,drawMaxMs=0,slowDrawAt=-1;
#ifdef VRV_TEST_HOOKS
// Same-build native A/B probe only; Workshop DLLs contain no override.
inline bool testDrawAllDecals=false;
inline bool testDirectSkinTriangles=false,testCompareSkinTriangles=false;
inline unsigned testSkinChecks=0,testSkinMismatch=0,testSkinCalls=0;
#endif
// Objects whose holes a repair cleared, and those holes (T-830).
inline unsigned healedObjects=0,healedMarks=0;
// Where holes went (T-829..T-831); here, not in the host, so the test hooks
// that include only this header can read them.
inline unsigned shapesRead=0,shapesMissing=0,craftHoles=0,wallHoles=0,wallMisses=0,unreadHoles=0;
// T-831: holes put on a building's pad, refused over an edge or a moving part,
// refused for want of a still drawn surface, and not drawn at the eye.
inline unsigned padHoles=0,edgeMisses=0,surfaceMisses=0,eyeCuts=0;
// T-852: holes on animated skins; draws skipped for want of a bone pose. The
// host sets skinMarkPoint: a skin mark's live world point on its object (probes).
inline unsigned skinHoles=0,skinUnposed=0;
inline bool(*skinMarkPoint)(const Mark& mark,int handle,Point& point)=nullptr;
// T-832: ground decals made (scorch, mortar crack, blood), drawn, and frames
// with the decal atlas.
inline unsigned scorchMarks=0,stompMarks=0,bloodMarks=0,decalShown=0,decalFrames=0;
inline void SetValues(const std::map<std::string,float>& values){
    std::lock_guard<std::mutex> lock(stateMutex);state.settings=FromValues(values);
    if(!state.settings.numbers)state.numbers.Clear();
}
inline Settings Current(){std::lock_guard<std::mutex> lock(stateMutex);return state.settings;}
} }
