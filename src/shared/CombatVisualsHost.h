#pragma once
#include <ScriptUtils.h>
#include "CombatVisualsProfile.h"
#include "CombatVisualGeometry.h"
#include "CombatEvents.h"
#include "EngineThirdPerson.h"
#include "VrvLog.h"
#include <chrono>
#include <cstring>

namespace vrv { namespace combatvisuals {
inline unsigned char* image=nullptr;
inline engine185::EventHook explosionHook;
inline std::set<const void*> impactClasses;
inline bool started=false;
inline unsigned impactSequence=0;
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
    const Point position=IsAround(victim)?From(GetPosition(victim)):Point{};
    std::lock_guard<std::mutex> lock(stateMutex);
    state.numbers.Observe(victim,before,maximum,requested,position,eligible,GetTime(),state.settings);
}
inline void Kill(int victim) {
    if(!started || GetCurWorld()!=0)return;
    std::lock_guard<std::mutex> lock(stateMutex);state.numbers.Resolve(victim,0,GetTime(),state.settings);
}
inline void Forget(int victim) {
    if(GetCurWorld()!=0)return;
    std::lock_guard<std::mutex> lock(stateMutex);state.numbers.Forget(victim);
    state.marks.DropParent(static_cast<unsigned>(victim)&0xfffff);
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
        state.numbers.Mending(unit,GetCurHealth(unit),GetMaxHealth(unit),From(GetPosition(unit)),now,s);
    };
    for(Handle medic:medics) {
        if(!IsAround(medic))continue;
        // A building's centre can stand farther off than a craft's.
        const Handle who=GetCurrentCommand(medic)==CMD_SERVICE?GetCurrentWho(medic):0;
        if(who && IsAround(who) && Apart(medic,who)<=kMEND_LIST_RANGE)report(medic,who);
        for(Handle unit:mendable)if(Apart(medic,unit)<=kMEND_RANGE)report(medic,unit);
    }
}
inline void Turn() {
    if(!started || GetCurWorld()!=0)return;
    std::lock_guard<std::mutex> lock(stateMutex);const double now=GetTime();
    state.numbers.Turn(now,state.settings,[](int h,long& hp){if(!IsAround(h))return false;hp=GetCurHealth(h);return true;});
    ScanMedics(now);
    state.marks.Expire(now,state.settings.holeLife);
}
inline void End() {
    std::lock_guard<std::mutex> lock(stateMutex);
    if(started)VrvLog("Combat visuals: %u surface impacts captured, %u mark and %u number submissions, %u rejected batches; "
        "%u frames drawn, %.2f ms per frame, slowest %.1f ms",captured,drawn,drawnNumbers,failedBatches,drawFrames,drawFrames?drawMs/drawFrames:0.0,drawMaxMs);
    drawFrames=0;drawMs=drawMaxMs=0;slowDrawAt=-1;
    started=false;state.marks.Clear();state.numbers.Clear();impactClasses.clear();medics.clear();mendable.clear();medicsAt=-1;
}
inline void Begin() {
    if(GetCurWorld()!=0)return;
    End();ReadProfile();
    std::lock_guard<std::mutex> lock(stateMutex);
    if(image)for(const auto& name:state.impactNames) {
        const auto* kind=reinterpret_cast<void*(__fastcall*)(const char*)>(image+0x238a36)(name.c_str());
        if(kind)impactClasses.insert(kind);
    }
    captured=drawn=drawnNumbers=failedBatches=impactSequence=measured=0;started=true;
    VrvLog("Combat visuals: holes %s, %.0fs life / %.0fs fade, %d stored / %d drawn; %zu impact classes; numbers %s",
        state.settings.holes?"on":"off",state.settings.holeLife,state.settings.holeFade,state.settings.holeLimit,state.settings.holeDraw,
        impactClasses.size(),state.settings.numbers?"on":"off");
}
// The original ExplosionClass::Build still owns construction and particles.
// Observe its public185 entry only; no replayed worlds or simulation changes.
inline void __cdecl Impact(const engine185::Registers* registers) {
    if(!started || !registers || GetCurWorld()!=0 || !thirdperson::sceneTrace)return;
    if(!impactClasses.count(reinterpret_cast<const void*>(registers->ecx)))return;
    const Settings settings=Current();if(!settings.holes)return;
    // After the prologue: [ebp+4] return, [ebp+8] pose, [ebp+0xc] owner.
    const auto* args=reinterpret_cast<const unsigned*>(registers->ebp+4);
    if(!messages::Readable(args,16))return;
    const auto* pose=reinterpret_cast<const float*>(args[1]);
    if(!messages::Readable(pose,64) || !thirdperson::FinitePose(pose))return;
    const Point center{pose[12],pose[13],pose[14]};if(!Finite(center))return;
    const auto* owner=reinterpret_cast<const unsigned char*>(args[2]);
    Point axes[7]={{0,1,0},{1,0,0},{-1,0,0},{0,0,1},{0,0,-1},{0,-1,0},{0,1,0}};
    if(messages::Readable(owner,0x90)) {
        const auto* origin=reinterpret_cast<const float*>(owner+0x80);
        Point incoming{origin[0]-center.x,origin[1]-center.y,origin[2]-center.z};
        if(Unit(incoming))axes[0]=incoming;
    }
    Mark mark;bool found=false;void* parent=nullptr;
    for(Point outward:axes) {
        const Point start=Add(center,Scale(outward,3));const Point ray=Scale(outward,-1);
        float distance=6;Point normal{};void* hit=nullptr;
        if(!thirdperson::Trace(start,ray,distance,normal,const_cast<unsigned char*>(owner),&hit) ||
            !std::isfinite(distance) || distance<0 || distance>6 || !Unit(normal))continue;
        const Point point=Add(start,Scale(ray,distance));
        const Point delta=Add(point,Scale(center,-1));if(Dot(delta,delta)>4)continue;
        mark.point=Add(point,Scale(normal,.025f));mark.normal=normal;parent=hit;found=true;break;
    }
    if(!found)return; // An air burst cannot leave a hole hanging in empty space.
    if(parent) {
        if(!messages::Readable(parent,0x2e4))return;
        const auto handle=*reinterpret_cast<const Handle*>(static_cast<const unsigned char*>(parent)+0x2e0);
        if(!Visible(handle))return;
        Matrix body;GetPosition(handle,body);
        mark.parent=static_cast<unsigned>(handle)&0xfffff;mark.localPoint=Local(mark.point,body);mark.localNormal=Local(mark.normal,body,true);
    }
    mark.born=GetTime();mark.seed=++impactSequence;mark.radius=.18f+static_cast<float>(mark.seed%11)*.007f;
    std::lock_guard<std::mutex> lock(stateMutex);if(state.marks.Push(mark,state.settings.holeLimit))++captured;
}

struct Batch {
    marker::Mesh mesh;int texture;unsigned flags;float u,v;
    unsigned marks=0,numbers=0;
    bool Flush(){
        if(!mesh.indexCount)return true;
        const bool ok=marker::Submit(mesh,texture,flags);if(ok){drawn+=marks;drawnNumbers+=numbers;}else ++failedBatches;
        mesh.vertexCount=mesh.indexCount=0;marks=numbers=0;return ok;
    }
    void Quad(Point a,Point b,Point c,Point d,const float* color) {
        if(mesh.vertexCount+4>280 || mesh.indexCount+6>420)Flush();
        const int base=mesh.vertexCount;
        for(Point p:{a,b,c,d})mesh.vertices[mesh.vertexCount++]={p.x,p.y,p.z,color[0],color[1],color[2],color[3],u,v};
        for(int i:{0,1,2,0,2,3})mesh.indices[mesh.indexCount++]=static_cast<std::uint16_t>(base+i);
    }
};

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
    const auto began=std::chrono::steady_clock::now();
    const int sprites=*reinterpret_cast<const int*>(image+0xa8b2ecc);
    if(marker::whiteSprite<0)marker::whiteSprite=reinterpret_cast<int(__fastcall*)(const char*)>(marker::backend.findSprite)("square.1");
    if(marker::whiteSprite<0 || marker::whiteSprite>=sprites)return;
    const auto* sprite=image+0xa8b5ed0+marker::whiteSprite*48;if(!messages::Readable(sprite,48))return;
    Batch batch{{},*reinterpret_cast<const int*>(sprite),*reinterpret_cast<const unsigned*>(sprite+44),
        (*reinterpret_cast<const float*>(sprite+4)+*reinterpret_cast<const float*>(sprite+20))*.5f,
        (*reinterpret_cast<const float*>(sprite+12)+*reinterpret_cast<const float*>(sprite+28))*.5f};
    Point camera{};marker::cameraPosition(camera);const double now=GetTime();
    std::lock_guard<std::mutex> lock(stateMutex);const auto& s=state.settings;
    std::map<unsigned,Handle> parents;unsigned visited=0,shown=0;
    // One readable check of the view camera per frame, not one per mark.
    auto* view=thirdperson::ViewCamera();
    if(s.holes && state.marks.Count() && view) {
        // A hole under a pixel across cannot be seen; it would still cost a
        // projection and four quads (T-787). 0 = unknown: no such cut.
        const float focal=Focal(view,camera);
        if(state.marks.HasAttachments()) {
            size_t count=0;GetAllGameObjectHandles(count,nullptr);
            if(count && count<=4096){std::vector<Handle> handles(count);if(GetAllGameObjectHandles(count,handles.data()))for(Handle h:handles)parents[static_cast<unsigned>(h)&0xfffff]=h;}
        }
        std::map<unsigned,Matrix> poses;int total=0;
        state.marks.Nearby(camera,s.holeRange,[&](int,const Mark& mark){
            ++visited;
            Point point=mark.point,normal=mark.normal;
            if(mark.parent) {
                auto pose=poses.find(mark.parent);
                if(pose==poses.end()) {
                    const auto at=parents.find(mark.parent);if(at==parents.end() || !Visible(at->second) || !IsAlive(at->second))return true;
                    Matrix body;GetPosition(at->second,body);
                    const auto* object=Entity(at->second);float rendered[16];
                    if(messages::Readable(object,0x148) && thirdperson::RenderedBody(object,*reinterpret_cast<const float*>(image+0x48c8dc),rendered))std::memcpy(&body,rendered,64);
                    pose=poses.emplace(mark.parent,body).first;
                }
                point=World(mark.localPoint,pose->second);normal=World(mark.localNormal,pose->second,true);
            }
            const Point delta=Add(point,Scale(camera,-1));Point pixel{};const float distance=Dot(delta,delta);
            const float across=2*mark.radius*s.holeSize*focal;
            if(distance>s.holeRange*s.holeRange || (focal>0 && across*across<distance))return true;
            const float alpha=Fade(now-mark.born,s.holeLife,s.holeFade)*s.holeAlpha;
            if(alpha<=.005f || Dot(normal,delta)>=0 || !thirdperson::ProjectWith(view,point,pixel))return true;
            Hole(batch,point,normal,mark.radius*s.holeSize,alpha,mark.seed);++batch.marks;++shown;return ++total<s.holeDraw;
        });
    }
    if(s.numbers)for(const auto& number:state.numbers.Visible()) {
        const Point point=Animated(number,now,s),delta=Add(point,Scale(camera,-1));
        if(Dot(delta,delta)>s.numberRange*s.numberRange)continue;
        const float alpha=Fade(now-number.born,s.numberLife,s.numberLife*s.fade)*s.alpha;if(alpha<=0)continue;
        Point right{},up{};float cell=0;if(!Billboard(view,point,right,up,cell,s))continue;
        char text[32];sprintf_s(text,"%c%ld",number.healing?'+':'-',number.amount);
        const float* rgb=number.healing?s.healColor:s.damageColor;const float color[]={rgb[0],rgb[1],rgb[2],alpha},black[]={0,0,0,alpha};
        Point pen=Add(point,Scale(right,-static_cast<float>(strlen(text)*6-1)*cell*.5f));
        for(const char* ch=text;*ch;++ch) {
            if(s.outline)for(Point offset:{Scale(right,-cell*.25f),Scale(right,cell*.25f),Scale(up,-cell*.25f),Scale(up,cell*.25f)})Glyph(batch,*ch,Add(pen,offset),right,up,cell,black);
            Glyph(batch,*ch,pen,right,up,cell,color);pen=Add(pen,Scale(right,6*cell));
        }
        ++batch.numbers;
    }
    batch.Flush();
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
    reinterpret_cast<void(__fastcall*)(void(__cdecl*)())>(image+0x14f032)(&Draw);return true;
}
inline bool Remove() {
    if(!image)return true;
    End();combat::healthObservers={};
    reinterpret_cast<void(__fastcall*)(void(__cdecl*)())>(image+0x14f047)(&Draw);
    const bool ok=explosionHook.Remove();if(ok)image=nullptr;return ok;
}
} }
