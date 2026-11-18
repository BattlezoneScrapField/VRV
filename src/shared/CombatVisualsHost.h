#pragma once
#include <ScriptUtils.h>
#include "CombatVisualsProfile.h"
#include "CombatVisualGeometry.h"
#include "CombatDecalCache.h"
#include "CombatSurfaceCache.h"
#include "CombatCaptureBudget.h"
#include "CombatBatch.h"
#include "CombatEvents.h"
#include "EngineThirdPerson.h"
#include "VrvLog.h"
#include "MeshSurface.h"
#include "MeshSkinSurface.h"
#include "EngineMeshPose.h"
#include "MapUtils.h"
#include <algorithm>
#include <chrono>
#include <cstring>
#include <memory>
#include <utility>
#include <vector>

namespace vrv { namespace combatvisuals {
inline unsigned char* image=nullptr;
inline engine185::EventHook explosionHook;
inline std::map<const void*,Blast> impactClasses;
inline bool started=false;
inline bool liveSkin=false;
inline unsigned impactSequence=0;
inline CaptureBudget captureBudget;
// Objects carrying holes (by mark parent id) and the turn count of the repair
// check; read in world 0 only, the simulation is never touched.
inline std::map<unsigned,HoleHolder> holders;
inline int holderTurn=0;
// The surfaces models show, by ODF (T-829, T-830); read in Turn, never in
// Impact. A null shape: none a hole can follow (no mesh, or one not read).
inline std::mutex shapeMutex;
inline std::map<std::string,std::shared_ptr<const meshsurface::Shape>> shapes;
inline std::set<std::string> wantedShapes;
// Craft (not pilots) and their ODFs, listed twice a second; buildings too, for
// their drawn ground pads (T-831).
inline std::vector<std::pair<Handle,std::string>> bodies,grounds;
inline int bodiesTurn=0;
// T-839: per ODF, where the blasts on its collision went; logged at the end of
// the mission, so a building the owner sees without holes names the reason
// (owner, gram 12.11.2026: "bullet holes do not stay on Power").
struct KindTally {unsigned walls=0,pads=0,edges=0,noWall=0,noSurface=0,unread=0,hidden=0;};
inline std::map<std::string,KindTally> kindTally;
inline unsigned missingLogged=0,unfoldLogged=0;
inline void Tally(const std::string& kind,unsigned KindTally::*field) {
    if(kind.empty())return;
    std::lock_guard<std::mutex> lock(shapeMutex);
    if(kindTally.size()<256 || kindTally.count(kind))++(kindTally[kind].*field);
}
// T-826: the hole atlas, a texture of VRV's package (Data/vrv_holes.dds).
// 0 not looked for this mission, 1 loaded, -1 none (flat holes as before).
inline int atlasState=0;
inline unsigned atlasFrames=0;
// T-833: the metal hole atlases (Data/vrv_mhole1.dds, vrv_mhole2.dds).
inline int metalState=0;
inline unsigned metalFrames=0,metalCaptured=0,metalShown=0;
// T-832: the ground decal atlas, and when each pilot last left blood.
inline int decalState=0;
inline unsigned clippedDecals=0;
inline std::map<int,double> bloodSeen;
inline double shapeMs=0;
inline Point From(Vector p){return {p.x,p.y,p.z};}
inline Point Local(Point p,const Matrix& m,bool direction=false) {
    if(!direction)p=Add(p,Scale(From(m.posit),-1));
    return {Dot(p,From(m.right)),Dot(p,From(m.up)),Dot(p,From(m.front))};
}
inline Point World(Point p,const Matrix& m,bool direction=false) {
    Point out=Add(Add(Scale(From(m.right),p.x),Scale(From(m.up),p.y)),Scale(From(m.front),p.z));
    return direction?out:Add(out,From(m.posit));
}
inline const unsigned char* Entity(Handle handle) {
    if(!image || !handle)return nullptr;
    return reinterpret_cast<const unsigned char*(__fastcall*)(Handle)>(image+0x1f0eb1)(handle);
}
inline bool Visible(Handle h) {
    const int team=GetLocalPlayerTeamNumber();return h && team>0 && IsAround(h) && IsVisibleTo(h,team);
}
inline bool HoleSurface(Handle h){return h && IsAround(h) && CarriesHoles(GetTeamNum(h),Visible(h));}
inline Point NumberBirth(Handle h);
inline void Damage(int owner,int victim,long before,long maximum,float requested) {
    ++measured;
    if(!started || GetCurWorld()!=0 || !victim)return;
    const int team=GetLocalPlayerTeamNumber();
    const Settings settings=Current();
    bool eligible=settings.numbers && Visible(victim) && owner && IsAround(owner) && team>0;
    if(eligible) {
        const int sourceTeam=GetTeamNum(owner),targetTeam=GetTeamNum(victim);
        const bool friendly=sourceTeam==targetTeam || IsTeamAllied(sourceTeam,targetTeam);
        if(requested>0)eligible=!friendly;
        else if(requested<0)eligible=friendly;
        if(settings.scope==0) {
            // Also show an allied medic's actual restoration of another ally.
            char kind[64]="";const bool medic=requested<0 && sourceTeam>0 &&
                (sourceTeam==team || IsTeamAllied(team,sourceTeam)) && GetObjInfo(owner,Get_GOClass,kind) &&
                (!strcmp(kind,"CLASS_SERVICE") || !strcmp(kind,"CLASS_SERVICEH"));
            eligible=eligible && (owner==GetPlayerHandle(team) || medic);
        } else if(settings.scope==1)eligible=eligible && (sourceTeam==team || IsTeamAllied(team,sourceTeam));
    }
    const Point position=eligible?NumberBirth(victim):Point{};
    std::lock_guard<std::mutex> lock(stateMutex);
    state.numbers.Observe(victim,before,maximum,requested,position,eligible,GetTime(),state.settings);
}
// The ground's height for a decal's grid (a building's collision counts: the
// lift limit keeps a mark off its walls).
inline bool GroundHeight(float x,float z,float& y){const float h=TerrainFindFloor(x,z);if(!std::isfinite(h))return false;y=h;return true;}
// T-832: where a pilot died, blood on the ground under him (one of the
// owner's two pictures). ObjectKilled and a delete at no health both come
// here: once per pilot. Positions: GetPosition2 (GetPosition is 0 there).
inline void Blood(int victim) {
    if(!started || GetCurWorld()!=0 || !victim || decalState<=0)return;
    const Settings settings=Current();if(!settings.holes || !settings.blood)return;
    const auto& look=ProfileOf(settings,BloodProfile());if(!look.on)return;
    char goClass[64]="";if(!GetObjInfo(victim,Get_GOClass,goClass) || !IsPersonClass(goClass))return;
    const double now=GetTime();
    {std::lock_guard<std::mutex> lock(stateMutex);const auto seen=bloodSeen.find(victim);if(seen!=bloodSeen.end() && now-seen->second<5)return;bloodSeen[victim]=now;}
    Vector where(0,0,0);GetPosition2(victim,where);const Point at=From(where);
    if(!Finite(at) || (at.x==0 && at.y==0 && at.z==0))return;
    float floor=0;Vector up(0,1,0);
    if(!TerrainGetHeightAndNormal(where,floor,up,false) || !std::isfinite(floor) || std::fabs(at.y-floor)>4)return;
    Mark mark;mark.decal=kBLOOD_MARK;mark.profile=BloodProfile();mark.seed=++impactSequence;mark.radius=BloodRadius(mark.seed)*look.size;
    mark.point={at.x,floor,at.z};mark.normal=From(up);if(!Unit(mark.normal))mark.normal={0,1,0};mark.born=now;
    mark.grid=mark.radius>kDECAL_FLAT && DecalLifts(mark.point,mark.normal,mark.radius,mark.seed,GroundHeight,mark.lift);
    std::lock_guard<std::mutex> lock(stateMutex);if(state.marks.PushSparse(mark,state.settings.holeLimit))++bloodMarks;
}
inline void Kill(int victim) {
    Blood(victim);
    if(!started || GetCurWorld()!=0)return;
    std::lock_guard<std::mutex> lock(stateMutex);state.numbers.Resolve(victim,0,GetTime(),state.settings);
}
inline void Forget(int victim) {
    if(GetCurWorld()!=0)return;
    if(victim && GetCurHealth(victim)<=0)Blood(victim);
    std::lock_guard<std::mutex> lock(stateMutex);state.numbers.Forget(victim);
    state.marks.DropParent(static_cast<unsigned>(victim)&0xfffff);holders.erase(static_cast<unsigned>(victim)&0xfffff);
}
// Four times a second: a holder whose hull is whole again loses its holes.
inline void DropHealed() {
    if(++holderTurn%5)return;
    for(auto at=holders.begin();at!=holders.end();) {
        const Handle h=at->second.handle;
        if(!IsAround(h)){at=holders.erase(at);continue;}
        // A model that deployed or folded since is no longer the pose its holes sit on.
        if(Refolded(at->second,IsDeployed(h))){state.marks.DropParent(at->first);at=holders.erase(at);continue;}
        if(Healed(at->second,GetCurHealth(h),GetMaxHealth(h))) {
            const int gone=state.marks.DropParent(at->first);
            if(gone>0){++healedObjects;healedMarks+=static_cast<unsigned>(gone);}
            at=holders.erase(at);continue;
        }
        ++at;
    }
}
// Medics and the units near them, listed once a second; hulls read every turn.
inline std::vector<Handle> medics,mendable;
inline double medicsAt=-1;
inline constexpr float kMEND_RANGE=25,kMEND_LIST_RANGE=80;
inline bool IsMedic(Handle h) {
    char kind[64]="";
    return GetObjInfo(h,Get_GOClass,kind) && (!strcmp(kind,"CLASS_SERVICE") || !strcmp(kind,"CLASS_SERVICEH"));
}
inline float Apart(Handle a,Handle b){const auto p=GetPosition(a),q=GetPosition(b);return std::hypot(p.x-q.x,p.z-q.z);}
inline void ListMedics() {
    medics.clear();mendable.clear();
    size_t count=0;GetAllGameObjectHandles(count,nullptr);if(!count)return;
    std::vector<Handle> all(count);if(!GetAllGameObjectHandles(count,all.data()))return;all.resize(count);
    for(Handle h:all)if(h && IsAround(h) && GetTeamNum(h)>0 && IsMedic(h))medics.push_back(h);
    if(medics.empty())return;
    for(Handle h:all) {
        if(!h || !IsAround(h) || GetMaxHealth(h)<=0 || IsPerson(h))continue;
        for(Handle m:medics)if(m!=h && Apart(m,h)<=kMEND_LIST_RANGE){mendable.push_back(h);break;}
    }
}
// Visual only: reads hull in world 0, changes nothing in the simulation.
inline void ScanMedics(double now) {
    const Settings& s=state.settings;
    if(!s.numbers || !s.healing){medics.clear();mendable.clear();medicsAt=-1;return;}
    if(medicsAt<0 || now<medicsAt || now-medicsAt>=1){ListMedics();medicsAt=now;}
    const int team=GetLocalPlayerTeamNumber();if(team<=0)return;
    const auto friendly=[](int a,int b){return a>0 && b>0 && (a==b || IsTeamAllied(a,b));};
    const auto report=[&](Handle medic,Handle unit) {
        if(!unit || unit==medic || !IsAround(unit) || !Visible(unit))return;
        const int medicTeam=GetTeamNum(medic),unitTeam=GetTeamNum(unit);
        if(s.scope<2 && !(friendly(team,medicTeam) && friendly(medicTeam,unitTeam)))return;
        state.numbers.Mending(unit,GetCurHealth(unit),GetMaxHealth(unit),NumberBirth(unit),now,s);
    };
    for(Handle medic:medics) {
        if(!IsAround(medic))continue;
        // A building's centre can stand farther off than a craft's.
        const Handle who=GetCurrentCommand(medic)==CMD_SERVICE?GetCurrentWho(medic):0;
        if(who && IsAround(who) && Apart(medic,who)<=kMEND_LIST_RANGE)report(medic,who);
        for(Handle unit:mendable)if(Apart(medic,unit)<=kMEND_RANGE)report(medic,unit);
    }
}
inline std::string Kind(Handle h) {
    char cfg[64]="";if(!h || !GetObjInfo(h,Get_CFG,cfg))return {};
    CleanODFName(cfg);std::string out(cfg);
    for(char& c:out)c=static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return out;
}
inline std::string GameBytes(const std::string& name) {
    size_t n=0;if(!DoesFileExist(name.c_str()))return {};LoadFile(name.c_str(),nullptr,n);if(!n || n>64*1024*1024)return {};
    std::string out(n,'\0');if(!LoadFile(name.c_str(),&out[0],n))return {};out.resize(n);return out;
}
inline std::shared_ptr<const meshsurface::Shape> LoadShape(const std::string& kind,std::string& why) {
    char geometry[128]="",scale[32]="";
    if(!GetODFStringInherited(kind.c_str(),"GameObjectClass","geometryName",geometry,sizeof(geometry))){why="no geometryName";return nullptr;}
    float size=1;
    if(GetODFStringInherited(kind.c_str(),"GameObjectClass","geometryScale",scale,sizeof(scale))) {
        size=static_cast<float>(atof(scale));if(!(size>0) || !std::isfinite(size))size=1;
    }
    const std::string mesh=meshicon::Stem(geometry)+".msh";
    const std::string bytes=GameBytes(mesh);
    auto shape=std::make_shared<meshsurface::Shape>();
    if(bytes.empty()){why=mesh+" not found";return nullptr;}
    if(!meshsurface::Read(bytes,size,*shape)){why=mesh+" has no still drawn surface";return nullptr;}
    if(shape->skinned && !meshsurface::PrepareSkin(bytes,size,*shape))why=mesh+" skin weights do not bind to its drawn surface";
    if(!shape->skin && shape->unfolds && !shape->deployed)why=mesh+" unfolds (deploy animation) and its deployed pose is not known (a bone or no key on the last frame): holes only while folded";
    return shape;
}
// T-843: the surface the object shows now. A model that unfolds is drawn at
// its deploy animation's last frame once deployed, and a building always is
// (a built extractor stands unfolded); null when that pose is not known, or
// a deployed craft whose model has no deploy animation (as before T-843).
inline const meshsurface::Shape* Showing(const meshsurface::Shape& shape,Handle h) {
    if(IsBuilding(h))return shape.unfolds?shape.deployed.get():&shape;
    if(IsDeployed(h))return shape.unfolds?shape.deployed.get():nullptr;
    return &shape;
}
// T-852: animated skins use the engine's bone matrices of the last drawn
// frame, including morph/deploy, brought into model space through bone 0, so
// the drawn-versus-simulation body does not shift them. A failed snapshot
// keeps the original refusal (no still surface).
inline std::mutex skinLogMutex;
inline std::set<std::string> skinLogged;
inline SkinSurfaceCache skinSurfaces;
inline std::shared_ptr<const meshsurface::Shape> DrawnSurface(const std::shared_ptr<const meshsurface::Shape>& shape,Handle h) {
    if(!shape)return nullptr;
    if(!shape->skin){const auto* shown=Showing(*shape,h);return shown?std::shared_ptr<const meshsurface::Shape>(shape,shown):nullptr;}
    std::vector<meshskin::Matrix> bones;float worst=0;
    if(!liveSkin || !meshpose::Read(Entity(h),shape->skin->bones,bones))return nullptr;
    auto posed=skinSurfaces.Get(h,shape,std::move(bones),&worst);if(!posed)return nullptr;
    // Once a model: how far its live pose stands from the file's rest pose
    // (centimetres in an idle stance; metres would mean a wrong bone frame).
    const std::string kind=Kind(h);bool first=false;
    {std::lock_guard<std::mutex> lock(skinLogMutex);first=skinLogged.insert(kind).second;}
    if(first){size_t bound=0;for(const auto& t:shape->skin->triangles)bound+=t[0]!=meshskin::kNONE;
        VrvLog("Combat visuals: %s skin follows %u engine bones: %zu of %zu triangles, live pose within %.2f m of rest",
            kind.c_str(),shape->skin->bones,bound,shape->triangles.size(),worst);}
    return posed;
}
inline Point NumberBirth(Handle h) {
    if(!h || !IsAround(h))return {};
    Matrix pose;GetPosition(h,pose);const Point origin=From(pose.posit);
    const std::string kind=Kind(h);std::shared_ptr<const meshsurface::Shape> shape;bool known=false;
    {std::lock_guard<std::mutex> lock(shapeMutex);const auto at=shapes.find(kind);if(at!=shapes.end()){shape=at->second;known=true;}}
    if(!known && !kind.empty()) {
        std::string why;shape=LoadShape(kind,why);
        std::lock_guard<std::mutex> lock(shapeMutex);shapes[kind]=shape;
    }
    if(!shape)return Add(origin,{0,2,0}); // unavailable model: retain a safe finite fallback
    auto drawn=DrawnSurface(shape,h);
    if(!drawn)drawn=shape;
    return AboveBounds(origin,From(pose.right),From(pose.up),From(pose.front),drawn->lo,drawn->hi);
}
inline void SkinBinding(Mark& mark,const meshsurface::Shape& shape,const meshsurface::Hit& hit) {
    mark.skinTriangle=-1;
    if(!shape.skin || hit.triangle<0 || static_cast<size_t>(hit.triangle)>=shape.skin->triangles.size() ||
       shape.skin->triangles[hit.triangle][0]==meshskin::kNONE)return;
    mark.skinTriangle=hit.triangle;mark.skinU=hit.u;mark.skinV=hit.v;mark.skinSide=hit.side;
}
struct SkinFrame {std::shared_ptr<const meshsurface::Shape> shape;meshskin::TrianglePose pose;};
// A generous whole-object bound rejects offscreen/distant hulls before bone
// snapshots. Include both known deploy poses, skin motion and interpolation
// slack. Unknown surfaces retain the ordinary per-mark path.
inline bool HolderBounds(Handle h,Matrix& body,float& radius){
    std::shared_ptr<const meshsurface::Shape> shape;
    {std::lock_guard<std::mutex> lock(shapeMutex);const auto at=shapes.find(Kind(h));if(at!=shapes.end())shape=at->second;}
    if(!shape)return false;
    radius=16+2*(std::max)(shape->radius,shape->deployed?shape->deployed->radius:0.f);
    if(!std::isfinite(radius) || radius<16)return false;
    GetPosition(h,body);return Finite(From(body.posit));
}
inline SkinFrame ReadSkinFrame(Handle h) {
    SkinFrame frame;if(!liveSkin)return frame;
    {std::lock_guard<std::mutex> lock(shapeMutex);const auto at=shapes.find(Kind(h));if(at!=shapes.end())frame.shape=at->second;}
    std::vector<meshskin::Matrix> bones;
    if(!frame.shape || !frame.shape->skin || !meshpose::Read(Entity(h),frame.shape->skin->bones,bones))frame.shape.reset();
    else frame.pose.Reset(*frame.shape->skin,std::move(bones));
    return frame;
}
inline bool SkinPoint(const Mark& mark,const SkinFrame& frame,Point& point,Point& normal) {
    if(!frame.shape || !frame.shape->skin || mark.skinTriangle<0)return false;
    std::array<meshskin::Point,3> triangle;meshskin::Point p{},n{};
    const auto index=static_cast<unsigned>(mark.skinTriangle);
#ifdef VRV_TEST_HOOKS
    const bool valid=testDirectSkinTriangles?frame.pose.Direct(index,triangle):frame.pose.Get(index,triangle);
    if(testCompareSkinTriangles && (++testSkinCalls%64)==0) {
        std::array<meshskin::Point,3> direct{},cached{};
        const bool a=frame.pose.Direct(index,direct),b=frame.pose.Get(index,cached);++testSkinChecks;
        if(a!=b || (a && std::memcmp(direct.data(),cached.data(),sizeof(direct))))++testSkinMismatch;
    }
#else
    const bool valid=frame.pose.Get(index,triangle);
#endif
    if(!valid || !meshskin::Anchor(triangle,mark.skinU,mark.skinV,mark.skinSide,p,n))return false;
    point={p[0],p[1],p[2]};normal={n[0],n[1],n[2]};
    if(mark.decal)point=Add(point,Scale(normal,-.025f));
    return true;
}
inline bool SkinMarkPoint(const Mark& mark,int handle,Point& point) {
    Point normal{};return SkinPoint(mark,ReadSkinFrame(static_cast<Handle>(handle)),point,normal);
}
// Two a turn at most, and one after a slow one: a building's mesh can take
// milliseconds to read.
inline void ReadShapes() {
    std::vector<std::string> wanted;
    {std::lock_guard<std::mutex> lock(shapeMutex);for(const auto& kind:wantedShapes){if(wanted.size()>=2)break;wanted.push_back(kind);}}
    for(const auto& kind:wanted) {
        const auto began=std::chrono::steady_clock::now();
        std::string why;auto shape=LoadShape(kind,why);
        const double ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-began).count();
        if(!why.empty() && missingLogged<24){++missingLogged;VrvLog("Combat visuals: %s carries no holes on its walls: %s",kind.c_str(),why.c_str());}
        else if(shape && shape->deployed && unfoldLogged<24){++unfoldLogged;VrvLog("Combat visuals: %s unfolds; its holes follow the deployed pose (%d nodes moved, %zu triangles)",
            kind.c_str(),shape->deployed->posed,shape->deployed->triangles.size());}
        std::lock_guard<std::mutex> lock(shapeMutex);
        wantedShapes.erase(kind);shapeMs+=ms;
        if(shape)++shapesRead;else ++shapesMissing;
        shapes[kind]=std::move(shape);
        if(ms>3)break;
    }
}
// Every craft's ODF, so its surface is read before the first round meets it.
inline void ListBodies() {
    if(bodiesTurn++%10)return;
    size_t count=0;GetAllGameObjectHandles(count,nullptr);
    std::vector<Handle> all(count);
    if(!count || count>4096 || !GetAllGameObjectHandles(count,all.data()))count=0;
    std::vector<std::pair<Handle,std::string>> found,standing;
    for(size_t i=0;i<count && i<all.size();++i) {
        const Handle h=all[i];if(!h || !IsAround(h))continue;
        const bool craft=IsCraftButNotPerson(h);if(!craft && !IsBuilding(h))continue;
        std::string kind=Kind(h);if(kind.empty())continue;
        (craft?found:standing).emplace_back(h,std::move(kind));
    }
    std::lock_guard<std::mutex> lock(shapeMutex);
    for(const auto& body:found)if(!shapes.count(body.second))wantedShapes.insert(body.second);
    for(const auto& body:standing)if(!shapes.count(body.second))wantedShapes.insert(body.second);
    bodies=std::move(found);grounds=std::move(standing);
}
// The sprite table's own loader (0x2c2310, cdecl: 0, 0, name, 0x5b, 1, 0;
// sprite.stb's sheets go through it) finds a texture in the engine's cache
// by name or reads <name>.dds; the object is usable while +0x90 is set.
inline int AtlasTexture(const char* name="vrv_holes.tga") {
    const auto load=reinterpret_cast<void*(__cdecl*)(int,int,const char*,int,int,int)>(image+0x2c2310);
    const auto* texture=static_cast<const unsigned char*>(load(0,0,name,0x5b,1,0));
    if(!texture || !messages::Readable(texture+0x90,4) || !*reinterpret_cast<const int*>(texture+0x90))return 0;
    return static_cast<int>(reinterpret_cast<std::uintptr_t>(texture));
}
// Read once a mission here, outside the frame; Draw then finds it in the
// cache by name every frame, so it always holds the engine's current object.
inline void LoadAtlas() {
    if(atlasState || !image)return;
    atlasState=-1;
    if(!DoesFileExist("vrv_holes.dds")){VrvLog("Combat visuals: no hole atlas vrv_holes.dds, holes stay flat");return;}
    const int texture=AtlasTexture();if(texture)atlasState=1;
    VrvLog(texture?"Combat visuals: hole atlas vrv_holes.dds loaded":"Combat visuals: hole atlas vrv_holes.dds did not load, holes stay flat");
}
inline void LoadMetal() {
    if(metalState || !image)return;
    metalState=-1;
    if(!DoesFileExist("vrv_mhole1.dds") || !DoesFileExist("vrv_mhole2.dds")){VrvLog("Combat visuals: no metal hole atlases vrv_mhole1/2.dds, hulls and buildings keep the plain holes");return;}
    const int one=AtlasTexture("vrv_mhole1.tga"),two=AtlasTexture("vrv_mhole2.tga");if(one && two)metalState=1;
    VrvLog(metalState>0?"Combat visuals: metal hole atlases vrv_mhole1/2.dds loaded":"Combat visuals: metal hole atlases vrv_mhole1/2.dds did not load, hulls and buildings keep the plain holes");
}
inline void LoadDecals() {
    if(decalState || !image)return;
    decalState=-1;
    if(!DoesFileExist("vrv_decals.dds")){VrvLog("Combat visuals: no decal atlas vrv_decals.dds, no scorch marks or blood");return;}
    if(AtlasTexture("vrv_decals.tga"))decalState=1;
    VrvLog(decalState>0?"Combat visuals: decal atlas vrv_decals.dds loaded":"Combat visuals: decal atlas vrv_decals.dds did not load, no scorch marks or blood");
}
// T-833: craft and the races' buildings wear metal holes, props and the
// terrain the plain ones (CombatVisuals.h MetalObject).
inline bool MetalHolder(Handle h) {
    if(!h || !IsAround(h))return false;
    char goClass[64]="",cfg[64]="";GetObjInfo(h,Get_GOClass,goClass);GetObjInfo(h,Get_CFG,cfg);
    return MetalObject(IsCraftButNotPerson(h),IsBuilding(h),GetTeamNum(h),goClass,cfg);
}
inline void Turn() {
    if(!started || GetCurWorld()!=0)return;
    if(state.settings.holes){LoadAtlas();if(state.settings.metal)LoadMetal();if(state.settings.scorch || state.settings.blood)LoadDecals();}
    ListBodies();ReadShapes();
    std::lock_guard<std::mutex> lock(stateMutex);const double now=GetTime();
    state.numbers.Turn(now,state.settings,[](int h,long& hp){if(!IsAround(h))return false;hp=GetCurHealth(h);return true;});
    ScanMedics(now);
    state.marks.Expire(now,state.settings.decalLife);
    DropHealed();
}
inline void End() {
    std::lock_guard<std::mutex> lock(stateMutex);
    if(started)VrvLog("Combat visuals: capture budget: %llu accepted, %llu dense repeats and %llu excess burst events skipped before tracing",captureBudget.accepted,captureBudget.repeated,captureBudget.limited);
    captureBudget.Clear();
    if(started)VrvLog("Combat visuals: impact skin cache: %llu surfaces built, %llu reused; %zu entries, %zu bytes",skinSurfaces.builds,skinSurfaces.hits,skinSurfaces.Size(),skinSurfaces.Bytes());
    skinSurfaces.Clear();
    if(started)VrvLog("Combat visuals: %u surface impacts captured, %u mark and %u number submissions, %u rejected batches; "
        "%u frames drawn (%u with the hole atlas), %.2f ms per frame, slowest %.1f ms; %u holes of %u repaired objects cleared",captured,drawn,drawnNumbers,failedBatches,
        drawFrames,atlasFrames,drawFrames?drawMs/drawFrames:0.0,drawMaxMs,healedMarks,healedObjects);
    if(started)VrvLog("Combat visuals: metal holes: %u on craft and buildings, %u mark draws, %u frames with the metal atlases, blend %d",
        metalCaptured,metalShown,metalFrames,state.settings.metalBlend);
    if(started)VrvLog("Combat visuals: animated skins (T-852): %u holes following bones, %u draws without a bone pose; skin poses %s",
        skinHoles,skinUnposed,liveSkin?"read":"unavailable");
    if(started)VrvLog("Combat visuals: ground decals: %u scorch marks, %u mortar cracks, %u pilots' blood; %u decal draws, %u frames with the decal atlas",
        scorchMarks,stompMarks,bloodMarks,decalShown,decalFrames);
    if(started)VrvLog("Combat visuals: %u offscreen ground decals skipped before geometry submission",clippedDecals);
    if(started)VrvLog("Combat visuals: terrain geometry cache: %llu built, %llu reused, %llu uncached; %zu slots, %zu geometry bytes",
        groundGeometry.builds,groundGeometry.hits,groundGeometry.bypassed,groundGeometry.Size(),groundGeometry.Bytes());
    {
        std::lock_guard<std::mutex> shapeLock(shapeMutex);
        if(started)VrvLog("Combat visuals: drawn surfaces of %u models read, %u without one, %.1f ms; %u holes on craft hulls, %u on drawn walls, "
            "%u blasts with no drawn wall behind the collision, %u before the model was read",shapesRead,shapesMissing,shapeMs,craftHoles,wallHoles,wallMisses,unreadHoles);
        if(started)VrvLog("Combat visuals: %u holes on building pads; refused %u over an edge or a moving part, %u on objects without a still drawn surface; "
            "%u holes not drawn at the eye or on the cockpit's own hull",padHoles,edgeMisses,surfaceMisses,eyeCuts);
        std::vector<std::pair<unsigned,std::string>> order;
        for(const auto& kind:kindTally) {
            const auto& t=kind.second;order.emplace_back(t.walls+t.pads+t.edges+t.noWall+t.noSurface+t.unread+t.hidden,kind.first);
        }
        std::sort(order.begin(),order.end(),[](const auto& a,const auto& b){return a.first>b.first;});
        for(size_t i=0;started && i<order.size() && i<16;++i) {
            const auto& t=kindTally[order[i].second];
            VrvLog("Combat visuals: %s: %u blasts on its collision, %u holes on walls, %u on its pad; refused %u over an edge, %u with no drawn wall behind, "
                "%u with no still drawn surface, %u before the model was read, %u while the player did not see it",
                order[i].second.c_str(),order[i].first,t.walls,t.pads,t.edges,t.noWall,t.noSurface,t.unread,t.hidden);
        }
        kindTally.clear();missingLogged=unfoldLogged=0;
        shapes.clear();wantedShapes.clear();bodies.clear();grounds.clear();bodiesTurn=0;
        shapesRead=shapesMissing=craftHoles=wallHoles=wallMisses=unreadHoles=0;shapeMs=0;
        padHoles=edgeMisses=surfaceMisses=eyeCuts=0;
    }
    healedMarks=healedObjects=0;holders.clear();holderTurn=0;
    drawFrames=0;drawMs=drawMaxMs=0;slowDrawAt=-1;atlasState=0;atlasFrames=0;
    metalState=0;metalFrames=metalCaptured=metalShown=0;skinHoles=skinUnposed=0;
    {std::lock_guard<std::mutex> skinLock(skinLogMutex);skinLogged.clear();}
    decalState=0;scorchMarks=stompMarks=bloodMarks=decalShown=decalFrames=clippedDecals=0;bloodSeen.clear();
    started=false;state.marks.Clear();state.numbers.Clear();impactClasses.clear();medics.clear();mendable.clear();medicsAt=-1;
    groundGeometry.Clear();
}
inline void Begin() {
    if(GetCurWorld()!=0)return;
    End();ReadProfile();
    std::lock_guard<std::mutex> lock(stateMutex);
    if(image)for(const auto& name:state.impactNames) {
        const auto* kind=reinterpret_cast<void*(__fastcall*)(const char*)>(image+0x238a36)(name.c_str());
        if(kind){const auto at=state.blasts.find(name);impactClasses[kind]=at==state.blasts.end()?Blast{}:at->second;}
    }
    {unsigned strong=0,mortars=0;for(const auto& kind:impactClasses){strong+=kind.second.damage>0;mortars+=kind.second.mortar;}
    VrvLog("Combat visuals: %u impact classes with a strength from the ODFs, %u of mortars; scorch %s, blood %s",strong,mortars,
        state.settings.scorch?"on":"off",state.settings.blood?"on":"off");}
    captured=drawn=drawnNumbers=failedBatches=impactSequence=measured=0;started=true;
    VrvLog("Combat visuals: holes %s, %.0fs life / %.0fs fade, %d stored / %d drawn; %zu impact classes; numbers %s",
        state.settings.holes?"on":"off",state.settings.holeLife,state.settings.holeFade,state.settings.holeLimit,state.settings.holeDraw,
        impactClasses.size(),state.settings.numbers?"on":"off");
}
// A round explodes on a craft's collision sphere (a sphere for ordnance: GBD
// ODF.md, boxCollide is false for craft), in the air before the drawn hull,
// and the scene trace never meets craft (T-830, measured: blasts 5.2 m from
// an ivtank's centre). The hole goes where the round's flight meets the drawn
// hull of the craft around the blast; a round that only clipped the sphere,
// on the line from the blast to the model's middle. The nearest such point to
// the blast wins. Caller: a blast in the air, not on the ground or a roof.
inline bool CraftSurface(Point blast,Point travel,bool flight,float rim,Mark& mark,Handle& holder) {
    std::lock_guard<std::mutex> lock(shapeMutex);
    float best=1e30f,scale=1;bool found=false;
    for(const auto& body:bodies) {
        const Handle h=body.first;
        const Point gap=Add(blast,Scale(From(GetPosition(h)),-1));const float apart=Dot(gap,gap);
        if(apart>40*40)continue;
        const auto known=shapes.find(body.second);
        if(known==shapes.end()){wantedShapes.insert(body.second);continue;}
        if(!known->second || !IsAround(h))continue;
        // A skin is posed only near enough to be hit (a bent limb may reach
        // past its rest box).
        if(known->second->skin){const float bent=known->second->radius*2+4;if(apart>bent*bent || !HoleSurface(h))continue;}
        Matrix pose;GetPosition(h,pose);
        const auto shape=DrawnSurface(known->second,h);if(!shape)continue;
        const float reach=shape->radius+2;
        if(apart>reach*reach || !HoleSurface(h))continue;
        const Point local=Local(blast,pose),heading=flight?Local(travel,pose,true):Scale(local,-1);
        const float from[3]={local.x,local.y,local.z},along[3]={heading.x,heading.y,heading.z};
        float point[3];meshsurface::Hit hit;
        if(!meshsurface::Meet(*shape,from,along,2,2*shape->radius+2,true,hit,point))continue;
        // T-831: the hole's width must lie on the still hull, not over its edge;
        // a curved small hull holds a smaller one.
        const float fit=meshsurface::Fit(*shape,point,hit.normal,rim,kHOLD_DEPTH);if(!fit){++edgeMisses;continue;}
        const Point surface{point[0],point[1],point[2]},normal{hit.normal[0],hit.normal[1],hit.normal[2]};
        const Point off=Add(surface,Scale(local,-1));const float away=Dot(off,off);
        if(away>=best)continue;
        best=away;found=true;holder=h;scale=fit;
        mark.localNormal=normal;mark.localPoint=Add(surface,Scale(normal,.025f));
        mark.point=World(mark.localPoint,pose);mark.normal=World(normal,pose,true);
        mark.parent=static_cast<unsigned>(h)&0xfffff;
        SkinBinding(mark,*shape,hit);
    }
    if(found){++craftHoles;mark.radius*=scale;}
    return found;
}
// A round on the ground under a building's drawn pad (T-831): the scene trace
// meets the terrain below the pad, and a hole there is drawn under it. The
// hole goes on the pad straight above, on the building.
inline bool PadSurface(Point ground,float rim,Mark& mark,Handle& holder) {
    std::lock_guard<std::mutex> lock(shapeMutex);
    for(const auto& body:grounds) {
        const Handle h=body.first;
        const auto known=shapes.find(body.second);if(known==shapes.end() || !known->second || !IsAround(h))continue;
        const meshsurface::Shape* shape=Showing(*known->second,h);if(!shape || !shape->pads)continue;
        const Point gap=Add(ground,Scale(From(GetPosition(h)),-1));
        if(gap.x*gap.x+gap.z*gap.z>(shape->radius+2)*(shape->radius+2) || !HoleSurface(h))continue;
        Matrix pose;GetPosition(h,pose);
        const Point local=Local(ground,pose);
        const float at[3]={local.x,local.y,local.z};float point[3];meshsurface::Hit hit;
        // A pad below the ground there is hidden by it: the hole stays on the ground.
        if(!meshsurface::Pad(*shape,at,1.5f,hit,point) || point[1]<local.y-.05f)continue;
        const float fit=meshsurface::Fit(*shape,point,hit.normal,rim,kHOLD_DEPTH,true);if(!fit){++edgeMisses;continue;}
        mark.radius*=fit;
        const Point normal{hit.normal[0],hit.normal[1],hit.normal[2]};
        mark.localNormal=normal;mark.localPoint=Add(Point{point[0],point[1],point[2]},Scale(normal,.025f));
        mark.point=World(mark.localPoint,pose);mark.normal=World(normal,pose,true);
        mark.parent=static_cast<unsigned>(h)&0xfffff;holder=h;++padHoles;return true;
    }
    return false;
}
// The original ExplosionClass::Build still owns construction and particles.
// Observe its public185 entry only; no replayed worlds or simulation changes.
inline void __cdecl Impact(const engine185::Registers* registers) {
    if(!started || !registers || GetCurWorld()!=0 || !thirdperson::sceneTrace)return;
    const auto kindAt=impactClasses.find(reinterpret_cast<const void*>(registers->ecx));if(kindAt==impactClasses.end())return;
    const Blast blast=kindAt->second;
    const Settings settings=Current();if(!settings.holes)return;
    // After the prologue: [ebp+4] return, [ebp+8] pose, [ebp+0xc] owner.
    const auto* args=reinterpret_cast<const unsigned*>(registers->ebp+4);
    if(!messages::Readable(args,16))return;
    const auto* pose=reinterpret_cast<const float*>(args[1]);
    if(!messages::Readable(pose,64) || !thirdperson::FinitePose(pose))return;
    const Point center{pose[12],pose[13],pose[14]};if(!Finite(center))return;
    if(!captureBudget.Accept(center,blast.source,GetTime()))return;
    const auto* owner=reinterpret_cast<const unsigned char*>(args[2]);
    Point axes[7]={{0,1,0},{1,0,0},{-1,0,0},{0,0,1},{0,0,-1},{0,-1,0},{0,1,0}};
    bool flight=false;
    if(messages::Readable(owner,0x90)) {
        const auto* origin=reinterpret_cast<const float*>(owner+0x80);
        Point incoming{origin[0]-center.x,origin[1]-center.y,origin[2]-center.z};
        if(Unit(incoming)){axes[0]=incoming;flight=true;}
    }
    Mark mark;bool found=false;void* parent=nullptr;Handle holder=0;const char* how="nothing within 6 m";
    bool onCraft=false,onPad=false;
    // The hole's size, known before its place: how wide a surface must hold it.
    mark.seed=++impactSequence;mark.radius=.18f+static_cast<float>(mark.seed%11)*.007f;
    // T-842: plain or metal is known only with the holder: the wider of the two.
    const float rim=HoldReach(mark.radius,(std::max)(ProfileOf(settings,HoleProfile(blast,false)).size,ProfileOf(settings,HoleProfile(blast,true)).size));
    // On the ground or a building's roof (TerrainFindFloor reads a building's
    // collision there) the round met that, not a craft.
    const float floor=TerrainFindFloor(center.x,center.z);
    if(center.y-floor>.25f && CraftSurface(center,Scale(axes[0],-1),flight,rim,mark,holder)){found=true;onCraft=true;how="craft hull";}
    Point along{0,-1,0};
    if(!found)for(Point outward:axes) {
        const Point start=Add(center,Scale(outward,3));const Point ray=Scale(outward,-1);
        float distance=6;Point normal{};void* hit=nullptr;
        if(!thirdperson::Trace(start,ray,distance,normal,const_cast<unsigned char*>(owner),&hit) ||
            !std::isfinite(distance) || distance<0 || distance>6 || !Unit(normal))continue;
        const Point point=Add(start,Scale(ray,distance));
        const Point delta=Add(point,Scale(center,-1));if(Dot(delta,delta)>4)continue;
        mark.point=Add(point,Scale(normal,.025f));mark.normal=normal;parent=hit;found=true;along=ray;how="terrain";break;
    }
    bool keep=found;Handle who=holder;
    if(found && !parent && !holder && PadSurface(Add(mark.point,Scale(mark.normal,-.025f)),rim,mark,holder)){who=holder;onPad=true;how="building pad";}
    if(found && parent && !holder) {
        keep=false;how="collision of an object without holes";
        if(messages::Readable(parent,0x2e4)) {
            const auto handle=*reinterpret_cast<const Handle*>(static_cast<const unsigned char*>(parent)+0x2e0);who=handle;
            const std::string kind=IsAround(handle)?Kind(handle):std::string();
            if(!HoleSurface(handle))Tally(kind,&KindTally::hidden);
            else {
                std::shared_ptr<const meshsurface::Shape> shape;bool known=false;
                {
                    std::lock_guard<std::mutex> lock(shapeMutex);
                    const auto at=shapes.find(kind);
                    if(at!=shapes.end()){known=true;shape=at->second;}else if(!kind.empty())wantedShapes.insert(kind);
                }
                Matrix body;GetPosition(handle,body);
                // T-843: a built extractor stands at its deploy's last frame.
                const auto shown=DrawnSurface(shape,handle);
                if(!known){++unreadHoles;how="model not read yet";Tally(kind,&KindTally::unread);}
                else if(shown) {
                    const meshsurface::Shape& surface=*shown;
                    // The collision mesh stands off the drawn walls (T-829): on
                    // along the flight to the wall the model shows, or none.
                    const Point at=Local(Add(mark.point,Scale(mark.normal,-.025f)),body),d=Local(along,body,true);
                    const float from[3]={at.x,at.y,at.z},dir[3]={d.x,d.y,d.z};float point[3];meshsurface::Hit hit;
                    const bool met=meshsurface::Meet(surface,from,dir,4,6,false,hit,point);
                    float fit=met?meshsurface::Fit(surface,point,hit.normal,rim,kHOLD_DEPTH):0;bool pad=false;
                    // T-831: a round falling on a building's pad meets its
                    // collision just above it, and a flat flight along the pad
                    // finds no wall: the hole goes on the pad under the blast
                    // (the same for a blast at a wall's foot whose hole would
                    // hang below the wall).
                    if(!fit && surface.pads && meshsurface::Pad(surface,from,1.5f,hit,point)) {
                        fit=meshsurface::Fit(surface,point,hit.normal,rim,kHOLD_DEPTH,true);pad=fit>0;
                    }
                    if(!fit) {
                        if(met){++edgeMisses;how="the hole would hang over the drawn wall's edge";Tally(kind,&KindTally::edges);}
                        else {++wallMisses;how="no drawn wall behind the collision";Tally(kind,&KindTally::noWall);}
                    } else {
                        mark.radius*=fit;
                        const Point normal{hit.normal[0],hit.normal[1],hit.normal[2]};
                        mark.localNormal=normal;mark.localPoint=Add(Point{point[0],point[1],point[2]},Scale(normal,.025f));
                        mark.point=World(mark.localPoint,body);mark.normal=World(normal,body,true);
                        SkinBinding(mark,surface,hit);
                        keep=true;
                        if(pad){++padHoles;onPad=true;how="building pad";Tally(kind,&KindTally::pads);}else{++wallHoles;how="drawn wall";Tally(kind,&KindTally::walls);}
                    }
                } else {
                    // No drawn surface known to stay put (no mesh read, or a
                    // model that unfolds into an unknown pose): the collision stands off the walls,
                    // a hole on it would hang in the air (T-831).
                    ++surfaceMisses;how="no still drawn surface";Tally(kind,&KindTally::noSurface);
                }
                if(keep){mark.parent=static_cast<unsigned>(handle)&0xfffff;holder=handle;}
            }
        }
    }
#ifdef VRV_TEST_HOOKS
    // T-828/T-830 probe: VRV_HOLE_TRACE=1 logs each blast and where its hole
    // went (test DLL only).
    {static int traced=0;char flag[8]="";size_t size=0;
    if(traced<400 && getenv_s(&size,flag,sizeof(flag),"VRV_HOLE_TRACE")==0 && flag[0]=='1') {
        ++traced;char kind[64]="-";if(who && (!IsAround(who) || !GetObjInfo(who,Get_CFG,kind)))strcpy_s(kind,"?");
        Handle by=0;char byKind[64]="-";float byAway=-1;
        if(messages::Readable(owner,0x2e4)){by=*reinterpret_cast<const Handle*>(owner+0x2e0);
            if(IsAround(by)){GetObjInfo(by,Get_CFG,byKind);const Vector p=GetPosition(by);byAway=std::hypot(p.x-center.x,p.z-center.z);}}
        float fromCentre=-1;if(who && IsAround(who)){const Point gap=Add(center,Scale(From(GetPosition(who)),-1));fromCentre=std::sqrt(Dot(gap,gap));}
        const Point gap=Add(mark.point,Scale(center,-1));
        VrvLog("TEST hole trace: blast %.1f %.1f %.1f, %.1f above the floor: %s%s, object %d %s %.1f m from its centre, hole %.2f m from the blast, local %.2f %.2f %.2f; "
            "owner %d %s %.1f m away",center.x,center.y,center.z,center.y-floor,how,keep?"":" (none)",who,kind,fromCentre,found?std::sqrt(Dot(gap,gap)):-1.f,
            mark.localPoint.x,mark.localPoint.y,mark.localPoint.z,by,byKind,byAway);
    }}
#endif
    if(!keep)return; // An air burst cannot leave a hole hanging in empty space.
    mark.parentHandle=holder;
    mark.born=GetTime();
    mark.metal=holder && MetalHolder(holder);
    // T-842: the category's own settings; a kind it turned off is not kept.
    mark.profile=HoleProfile(blast,mark.metal);
    const bool holed=ProfileOf(settings,mark.metal && settings.metal?mark.profile:PlainOf(mark.profile)).on;
    // T-832: a blast on the ground or a building's pad scorches it, as wide as
    // the round is strong; a mortar's leaves its crack (GARGSTOMP).
    const auto& ground=ProfileOf(settings,GroundProfile(blast));
    Mark scorch;const bool scorched=settings.scorch && ground.on && decalState>0 && !onCraft && (onPad || !parent);
    if(scorched) {
        scorch=mark;scorch.metal=false;scorch.decal=BlastDecal(blast);scorch.profile=GroundProfile(blast);scorch.seed=mark.seed*2654435761u+7;
        scorch.radius=ScorchRadius(blast)*ground.size;
        scorch.point=Add(mark.point,Scale(mark.normal,-.025f));
        if(scorch.parent)scorch.localPoint=Add(mark.localPoint,Scale(mark.localNormal,-.025f));
        else scorch.grid=scorch.radius>kDECAL_FLAT && DecalLifts(scorch.point,scorch.normal,scorch.radius,scorch.seed,GroundHeight,scorch.lift);
    }
    const bool open=holder && IsDeployed(holder);
    std::lock_guard<std::mutex> lock(stateMutex);
    // T-843: holes of the other pose (put on before it deployed or folded) go first.
    // T-852: a skin's holes follow its bones through any pose.
    const bool skin=mark.skinTriangle>=0;
    if(holder && !skin){const auto held=holders.find(mark.parent);
        if(held!=holders.end() && held->second.handle==holder && Refolded(held->second,open)){state.marks.DropParent(mark.parent);holders.erase(held);}}
    if(scorched && state.marks.PushSparse(scorch,state.settings.holeLimit)){if(scorch.decal==kSTOMP_MARK)++stompMarks;else ++scorchMarks;}
    if(holed && state.marks.PushSparse(mark,state.settings.holeLimit)) {
        ++captured;if(mark.metal)++metalCaptured;if(skin)++skinHoles;
        if(holder)Hold(holders[mark.parent],holder,GetCurHealth(holder),GetMaxHealth(holder),open,skin);
    }
}

inline bool Billboard(unsigned char* camera,Point point,Point& right,Point& up,float& cell,const Settings& s) {
    if(!camera)return false;
    using Transform=void(__thiscall*)(void*,Point*,const Point*);
    const auto transform=reinterpret_cast<Transform>(thirdperson::viewTransform);
    Point zero{},origin{},axes[3];transform(camera+0x1a0,&origin,&zero);
    const Point worldAxes[]={{1,0,0},{0,1,0},{0,0,1}};
    for(int n=0;n<3;++n){transform(camera+0x1a0,&axes[n],&worldAxes[n]);axes[n]=Add(axes[n],Scale(origin,-1));}
    right={axes[0].x,axes[1].x,axes[2].x};up={axes[0].y,axes[1].y,axes[2].y};
    if(!Unit(right) || !Unit(up))return false;
    Point pixel{},above{};if(!thirdperson::ProjectWith(camera,point,pixel) || !thirdperson::ProjectWith(camera,Add(point,up),above))return false;
    const float pixels=std::hypot(above.x-pixel.x,above.y-pixel.y);
    if(!std::isfinite(pixels) || pixels<.01f)return false;
    cell=(std::clamp)(3*s.numberSize/pixels,.002f,20.f);return true;
}

// The view's focal length in pixels (what one metre spans one metre ahead),
// from two points 100 m ahead of the eye; 0 when it cannot be measured.
inline float Focal(unsigned char* view,Point eye) {
    using Transform=void(__thiscall*)(void*,Point*,const Point*);
    const auto transform=reinterpret_cast<Transform>(thirdperson::viewTransform);
    Point zero{},origin{},axes[3];transform(view+0x1a0,&origin,&zero);
    const Point worldAxes[]={{1,0,0},{0,1,0},{0,0,1}};
    for(int n=0;n<3;++n){transform(view+0x1a0,&axes[n],&worldAxes[n]);axes[n]=Add(axes[n],Scale(origin,-1));}
    Point up{axes[0].y,axes[1].y,axes[2].y},ahead{axes[0].z,axes[1].z,axes[2].z};
    if(!Unit(up) || !Unit(ahead))return 0;
    const Point p=Add(eye,Scale(ahead,100));Point a{},b{};
    if(!thirdperson::ProjectWith(view,p,a) || !thirdperson::ProjectWith(view,Add(p,up),b))return 0;
    const float pixels=std::hypot(b.x-a.x,b.y-a.y)*100;
    return std::isfinite(pixels) && pixels>0?pixels:0;
}

inline void __cdecl Draw() {
    if(!image || !started || !marker::markerImage || !marker::cameraPosition || !thirdperson::viewTransform)return;
    // Empty/disabled visuals cost only the lock and these counters. In
    // particular do not load textures, read cameras or clear eleven meshes.
    std::lock_guard<std::mutex> lock(stateMutex);
    if(!HasDrawWork(state))return;
    groundGeometry.BeginFrame();
    const auto began=std::chrono::steady_clock::now();
    const int sprites=*reinterpret_cast<const int*>(image+0xa8b2ecc);
    if(marker::whiteSprite<0)marker::whiteSprite=reinterpret_cast<int(__fastcall*)(const char*)>(marker::backend.findSprite)("square.1");
    if(marker::whiteSprite<0 || marker::whiteSprite>=sprites)return;
    const auto* sprite=image+0xa8b5ed0+marker::whiteSprite*48;if(!messages::Readable(sprite,48))return;
    Batch batch{*reinterpret_cast<const int*>(sprite),*reinterpret_cast<const unsigned*>(sprite+44),
        (*reinterpret_cast<const float*>(sprite+4)+*reinterpret_cast<const float*>(sprite+20))*.5f,
        (*reinterpret_cast<const float*>(sprite+12)+*reinterpret_cast<const float*>(sprite+28))*.5f};
    // The surface-coloured part of every hole (T-827), drawn before the plain one.
    Batch multiply{batch.texture,MultiplyFlags(batch.flags),batch.u,batch.v};
    // T-826: textured holes from VRV's atlas, the same two passes; without
    // it the flat holes above.
    const int atlas=atlasState>0?AtlasTexture():0;
    Batch atlasMultiply{atlas,MultiplyFlags(batch.flags),0,0},atlasPlain{atlas,batch.flags,0,0};
    if(atlas)++atlasFrames;
    // T-833: metal holes, in the blend the player is trying; T-842: each
    // category's metal holes may have a blend of their own, one pass each.
    const auto& looks=state.settings;
    const int metalOne=metalState>0 && looks.metal?AtlasTexture("vrv_mhole1.tga"):0,metalTwo=metalOne?AtlasTexture("vrv_mhole2.tga"):0;
    const bool metal=metalOne && metalTwo;
    Batch metalMultiply{metalOne,MultiplyFlags(batch.flags),0,0},metalPlain{metalOne,batch.flags,0,0};
    Batch metalPasses[]={{metalOne,0,0,0},{metalOne,0,0,0},{metalOne,0,0,0},{metalOne,0,0,0}};
    static_assert(kMETAL_BLENDS-1==4,"one pass for each metal blend");
    for(int mode=1;mode<kMETAL_BLENDS;++mode){metalPasses[mode-1].texture=MetalAtlas(mode)==2?metalTwo:metalOne;metalPasses[mode-1].flags=MetalFlags(batch.flags,mode);}
    if(metal)++metalFrames;
    // T-832: ground decals, before the holes so a hole lies on its scorch.
    const int decals=decalState>0 && (looks.scorch || looks.blood)?AtlasTexture("vrv_decals.tga"):0;
    Batch decalPass{decals,MultiplyFlags(batch.flags),0,0};
    if(decals)++decalFrames;
    Point camera{};marker::cameraPosition(camera);const double now=GetTime();
    const auto& s=state.settings;
    unsigned visited=0,shown=0;
    // One readable check of the view camera per frame, not one per mark.
    auto* view=thirdperson::ViewCamera();
    const DecalClip decalClip=view?DecalClip(reinterpret_cast<const float*>(view+0x1a0),reinterpret_cast<const float*>(view+0x160)):DecalClip{};
    if(s.holes && state.marks.Count() && view) {
#ifdef VRV_TEST_HOOKS
        const bool clipDecals=!testDrawAllDecals;
#else
        constexpr bool clipDecals=true;
#endif
        // A hole under a pixel across cannot be seen; it would still cost a
        // projection and four quads (T-787). 0 = unknown: no such cut.
        const float focal=Focal(view,camera);
        struct ParentFrame {bool read=false,visible=false,rigidRead=false,skinRead=false,bodyRead=false;float bound=0,distance=0;Matrix body;SkinFrame skin;};
        // T-912: one entry per parent, reused across frames (the per-frame
        // std::map allocated a node for every visible hull). A hull's pose,
        // bounds and bones are re-read every frame; linear search is a few
        // dozen integer compares in a fight.
        static thread_local std::vector<std::pair<int,ParentFrame>> frames;
        frames.clear();
        if(frames.capacity()==0)frames.reserve(64);
        const auto frameFor=[&](int h)->ParentFrame& {
            for(auto& frame:frames)if(frame.first==h)return frame.second;
            frames.emplace_back(h,ParentFrame{});return frames.back().second;
        };
        int total=0;
        // T-831: from the cockpit the player's own hull is not drawn, so its
        // holes would hang before the eye.
        const unsigned own=thirdperson::Current()<0?static_cast<unsigned>(GetPlayerHandle())&0xfffff:0;
        state.marks.Nearby(camera,s.decalRange,[&](int id,const Mark& mark){
            ++visited;
            if(own && mark.parent==own){++eyeCuts;return true;}
            // Profile/age do not depend on the parent pose. Expired or disabled
            // marks must not snapshot bones just to be discarded afterwards.
            const bool asMetal=metal && mark.metal;
            const auto& look=ProfileOf(s,mark.decal || asMetal?mark.profile:PlainOf(mark.profile));
            if(!look.on || (mark.decal && (!decals || (mark.decal==kBLOOD_MARK?!s.blood:!s.scorch))))return true;
            float alpha=Fade(now-mark.born,look.life,look.fade)*look.alpha;
            if(alpha<=.005f)return true;
            Point point=mark.point,normal=mark.normal;
            if(mark.parent) {
                Handle h=mark.ParentHandle();if(!h)return true;
                auto& frame=frameFor(static_cast<int>(h));
                if(!frame.read){
                    frame.read=true;
                    frame.visible=HoleSurface(h) && IsAlive(h);
                    if(frame.visible && (frame.bodyRead=HolderBounds(h,frame.body,frame.bound))){
                        const Point center=From(frame.body.posit),delta=Add(center,Scale(camera,-1));frame.distance=std::sqrt(Dot(delta,delta));
                        if(decalClip.Outside(center,frame.bound))frame.visible=false;
                    }
                }
                // Cache refusal as well as success: a hidden/deleted hull with
                // thousands of marks gets one visibility/liveness check.
                if(!frame.visible)return true;
                if(frame.bodyRead){
                    const float nearest=(std::max)(0.f,frame.distance-frame.bound);
                    const float diameter=2*mark.radius*(mark.decal?1.f:look.size)*focal;
                    if(nearest>look.range || (focal>0 && nearest>diameter))return true;
                }
                if(mark.skinTriangle>=0) {
                    if(!frame.skinRead){frame.skin=ReadSkinFrame(h);frame.skinRead=true;}
                    if(!SkinPoint(mark,frame.skin,point,normal)){++skinUnposed;return true;}
                } else {
                    if(!frame.rigidRead) {
                        if(!frame.bodyRead)GetPosition(h,frame.body);
                        const auto* object=Entity(h);float rendered[16];
                        if(messages::Readable(object,0x148) && thirdperson::RenderedBody(object,*reinterpret_cast<const float*>(image+0x48c8dc),rendered))std::memcpy(&frame.body,rendered,64);
                        frame.rigidRead=true;
                    }
                    point=World(mark.localPoint,frame.body);normal=World(mark.localNormal,frame.body,true);
                }
            }
            const Point delta=Add(point,Scale(camera,-1));Point pixel{};const float distance=Dot(delta,delta);
            if(mark.decal) {
                // A ground decal: not cut at the eye (a pilot stands in his
                // blood) nor by its centre's projection: a wide one shows in part.
                // T-842: its category's settings; its size was applied when made.
                const float wide=2*mark.radius*focal;
                if(distance>look.range*look.range || (focal>0 && wide*wide<distance))return true;
                alpha*=VisibilityFade(distance,wide,focal,look.range);if(alpha<=.005f)return true;
                if(Dot(normal,delta)>=0)return true;
                if(clipDecals && decalClip.Outside(point,DecalBound(mark.radius,mark.grid))) {
                    ++clippedDecals;
                    // Retain the old draw-budget walk and ordering: invisible
                    // work must not change which later visible marks get drawn.
                    return ++total<s.holeDraw;
                }
                float colour[4];DecalColour(mark.decal,alpha,colour);
                // T-912: every parent-less mark's pose is fixed, grid or flat.
                if(!mark.parent)groundGeometry.Emit(id,mark,colour,decalPass);
                else Decal(decalPass,point,normal,mark.radius,colour,mark.seed,mark.decal,mark.grid?mark.lift:nullptr);
                ++decalPass.marks;++decalShown;++shown;return ++total<s.holeDraw;
            }
            // T-842: its category's plain or metal holes' settings, live.
            const float radius=mark.radius*look.size,across=2*radius*focal;
            if(distance>look.range*look.range || (focal>0 && across*across<distance))return true;
            alpha*=VisibilityFade(distance,across,focal,look.range);if(alpha<=.005f)return true;
            if(AtEye(distance,radius)){++eyeCuts;return true;}
            if(Dot(normal,delta)>=0 || !thirdperson::ProjectWith(view,point,pixel))return true;
            if(asMetal) {
                ++metalShown;
                const int metalMode=MetalMode(ProfileBlend(look,looks.metalBlend));
                if(metalMode==kMETAL_MULTIPLY) {
                    const HoleShade shade=AtlasShade(alpha,look.tint);
                    if(shade.multiply[3]>.001f){
                        if(mark.parent)AtlasHole(metalMultiply,point,normal,radius,shade.multiply,mark.seed,kMETAL_CELLS);
                        else groundGeometry.Emit(id,mark,shade.multiply,metalMultiply,3,radius);
                        ++metalMultiply.marks;
                    }
                    if(shade.plain[3]>.001f){
                        if(mark.parent)AtlasHole(metalPlain,point,normal,radius,shade.plain,mark.seed,kMETAL_CELLS);
                        else groundGeometry.Emit(id,mark,shade.plain,metalPlain,3,radius);
                        if(shade.multiply[3]<=.001f)++metalPlain.marks;
                    }
                } else {
                    float colour[4];MetalColour(metalMode,alpha,colour);
                    if(mark.parent)AtlasHole(metalPasses[metalMode-1],point,normal,radius,colour,mark.seed,kMETAL_CELLS);
                    else groundGeometry.Emit(id,mark,colour,metalPasses[metalMode-1],3,radius);
                    ++metalPasses[metalMode-1].marks;
                }
            } else if(atlas) {
                const HoleShade shade=AtlasShade(alpha,look.tint);
                if(shade.multiply[3]>.001f){
                    if(mark.parent)AtlasHole(atlasMultiply,point,normal,radius,shade.multiply,mark.seed);
                    else groundGeometry.Emit(id,mark,shade.multiply,atlasMultiply,2,radius);
                    ++atlasMultiply.marks;
                }
                if(shade.plain[3]>.001f){
                    if(mark.parent)AtlasHole(atlasPlain,point,normal,radius,shade.plain,mark.seed);
                    else groundGeometry.Emit(id,mark,shade.plain,atlasPlain,2,radius);
                    if(shade.multiply[3]<=.001f)++atlasPlain.marks;
                }
            } else {
                const HoleShade shade=Shade(alpha,look.tint);
                if(shade.multiply[3]>.001f){
                    if(mark.parent)Hole(multiply,point,normal,radius,shade.multiply,mark.seed);
                    else groundGeometry.Emit(id,mark,shade.multiply,multiply,1,radius);
                    ++multiply.marks;
                }
                if(shade.plain[3]>.001f){
                    if(mark.parent)Hole(batch,point,normal,radius,shade.plain,mark.seed);
                    else groundGeometry.Emit(id,mark,shade.plain,batch,1,radius);
                    if(shade.multiply[3]<=.001f)++batch.marks;
                }
            }
            ++shown;return ++total<s.holeDraw;
        });
    }
    if(s.numbers)for(const auto& number:state.numbers.Visible()) {
        const Point point=Animated(number,now,s),delta=Add(point,Scale(camera,-1));
        if(Dot(delta,delta)>s.numberRange*s.numberRange)continue;
        const float alpha=Fade(now-number.born,s.numberLife,s.numberLife*s.fade)*s.alpha;if(alpha<=0)continue;
        Point right{},up{};float cell=0;if(!Billboard(view,point,right,up,cell,s))continue;
        char text[32];sprintf_s(text,"%c%ld",number.healing?'+':'-',number.amount);
        const float* rgb=number.healing?s.healColor:s.damageColor;const float color[]={rgb[0],rgb[1],rgb[2],alpha},black[]={0,0,0,alpha};
        // Glyph() draws down from the pen: keep its bottom above the model roof.
        Point pen=Add(Add(point,Scale(up,7*cell)),Scale(right,-static_cast<float>(strlen(text)*6-1)*cell*.5f));
        for(const char* ch=text;*ch;++ch) {
            if(s.outline)for(Point offset:{Scale(right,-cell*.25f),Scale(right,cell*.25f),Scale(up,-cell*.25f),Scale(up,cell*.25f)})Glyph(batch,*ch,Add(pen,offset),right,up,cell,black);
            Glyph(batch,*ch,pen,right,up,cell,color);pen=Add(pen,Scale(right,6*cell));
        }
        ++batch.numbers;
    }
    decalPass.Flush();atlasMultiply.Flush();atlasPlain.Flush();metalMultiply.Flush();metalPlain.Flush();
    for(auto& pass:metalPasses)pass.Flush();
    multiply.Flush();batch.Flush();FlushCombined();
    const double ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-began).count();
    ++drawFrames;drawMs+=ms;if(ms>drawMaxMs)drawMaxMs=ms;
    if(ms>=20 && (slowDrawAt<0 || now<slowDrawAt || now-slowDrawAt>=10)) {
        slowDrawAt=now;
        VrvLog("Combat visuals: slow frame, drawing took %.1f ms (%d holes stored, %d on hulls, %u visited, %u drawn, %zu numbers)",
            ms,state.marks.Count(),state.marks.Attached(),visited,shown,state.numbers.Visible().size());
    }
}
inline bool Install(HMODULE module) {
    if(image)return true;
    auto* base=messages::VerifiedImage(module);if(!base || !marker::markerImage || !thirdperson::image)return false;
    // The entry 0x238dd1..0x238dd9 is an EngineApiProfile site that every
    // engine185::Install re-verifies (a .bzn with mission data runs Load
    // after InitialSetup). A patch there failed that check and removed every
    // event adapter, PreDamage included. Observe after the prologue instead:
    // xor eax,esp; mov [esp+0x54],eax -- position independent, ECX and EBP set.
    constexpr unsigned char entry[]={0x55,0x8b,0xec,0x83,0xe4,0xf0,0x83,0xec,0x58,0xa1};
    constexpr unsigned char observed[kImpactObservedSize]={0x33,0xc4,0x89,0x44,0x24,0x54};
    if(!messages::Readable(base+kImpactEntry,sizeof(entry)) || memcmp(base+kImpactEntry,entry,sizeof(entry)))return false;
    if(!explosionHook.Install(module,kImpactObserved,observed,sizeof(observed),&Impact))return false;
    image=base;combat::healthObservers={&Damage,&Kill,&Forget,&Begin,&Turn,&End};
    liveSkin=meshpose::Compatible(module);skinMarkPoint=&SkinMarkPoint;
    VrvLog("Combat visuals: animated skin surfaces %s",liveSkin?"active":"unavailable (native pose signature)");
    reinterpret_cast<void(__fastcall*)(void(__cdecl*)())>(image+0x14f032)(&Draw);return true;
}
inline bool Remove() {
    if(!image)return true;
    End();combat::healthObservers={};
    reinterpret_cast<void(__fastcall*)(void(__cdecl*)())>(image+0x14f047)(&Draw);
    const bool ok=explosionHook.Remove();liveSkin=false;skinMarkPoint=nullptr;if(ok)image=nullptr;return ok;
}
} }
