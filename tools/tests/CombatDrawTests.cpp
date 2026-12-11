// Executes the exact production Draw body on a recording native backend.
// The old body is a geometry oracle; its engine-wide enumeration is counted.
#include "CombatVisualGeometry.h"
#include "CombatDecalCache.h"
#include "CombatBatch.h"
#include <array>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstdarg>

using Handle=int;
using vrv::combatvisuals::Point;
struct Axis {float x=0,y=0,z=0,w=0;};
struct Matrix {Axis right{1,0,0,0},up{0,1,0,0},front{0,0,1,0},posit{0,0,0,1};};
struct Object {Matrix body;bool visible=true,alive=true,posed=true;int checks=0,poses=0;};
static std::map<int,Object> objects;
static bool mockBounds=false;
static float mockFocal=0;
static unsigned enumerations=0,cameras=0,textures=0,skinReads=0,skinPoints=0;
static int checks=0;
static void Check(bool ok,const char* why){++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
static bool GetAllGameObjectHandles(size_t& count,Handle* out){++enumerations;count=objects.size();if(out){size_t i=0;for(const auto& o:objects)out[i++]=o.first;}return true;}
static bool IsAlive(Handle& h){if(objects.at(h).alive)return true;h=0;return false;}
static void GetPosition(Handle h,Matrix& m){++objects.at(h).poses;m=objects.at(h).body;}
static int GetPlayerHandle(){return 0;}
static double GetTime(){return 2;}
static void VrvLog(const char*,...){}

namespace vrv { namespace meshpose {
struct ReadableRegions {
    bool operator()(const void* address,size_t bytes) const {return vrv::messages::Readable(address,bytes);}
};
} }
namespace vrv { namespace thirdperson {
inline void* viewTransform=reinterpret_cast<void*>(1);
inline unsigned char view[0x200]{};
inline unsigned char* ViewCamera(){return view;}
inline int Current(){return -1;}
inline bool RenderedBody(const unsigned char*,float,float*){return false;}
inline bool ProjectWith(unsigned char*,Point p,Point& pixel){pixel=p;return true;}
} }
namespace vrv { namespace combatvisuals {
inline unsigned char* image=nullptr;
inline bool started=true;
inline int atlasState=1,metalState=1,decalState=1;
inline unsigned atlasFrames=0,metalFrames=0,metalShown=0,clippedDecals=0,lastVisited=0;
inline bool HoleSurface(Handle h){const auto at=objects.find(h);if(at==objects.end())return false;++at->second.checks;return at->second.visible;}
inline const unsigned char* Entity(Handle){return nullptr;}
inline Point World(Point p,const Matrix& m,bool direction=false){
    return {p.x*m.right.x+p.y*m.up.x+p.z*m.front.x+(direction?0:m.posit.x),
            p.x*m.right.y+p.y*m.up.y+p.z*m.front.y+(direction?0:m.posit.y),
            p.x*m.right.z+p.y*m.up.z+p.z*m.front.z+(direction?0:m.posit.z)};
}
struct SkinFrame {Handle handle=0;std::shared_ptr<int> shape;};
inline SkinFrame ReadSkinFrame(Handle h){++skinReads;return {h,nullptr};}
inline SkinFrame ReadSkinFrame(Handle h,meshpose::ReadableRegions&){return ReadSkinFrame(h);}
inline bool SkinPoint(const Mark& mark,const SkinFrame& frame,Point& point,Point& normal){
    ++skinPoints;if(!objects.at(frame.handle).posed)return false;
    point=World(mark.localPoint,objects.at(frame.handle).body);normal=mark.localNormal;return true;
}
inline int AtlasTexture(const char* name="vrv_holes.tga"){
    ++textures;return !strcmp(name,"vrv_holes.tga")?2:!strcmp(name,"vrv_mhole1.tga")?3:!strcmp(name,"vrv_mhole2.tga")?4:5;
}
inline int AtlasTextureFrame(meshpose::ReadableRegions&,const char* name="vrv_holes.tga"){return AtlasTexture(name);}
inline std::mutex drawSubmitMutex;
inline std::atomic<bool> telemetryEnabled{true};
inline bool TelemetryEnabled() noexcept {return telemetryEnabled.load(std::memory_order_relaxed);}
inline void SetTelemetryEnabled(bool enabled) noexcept {telemetryEnabled.store(enabled,std::memory_order_relaxed);}
inline std::uint64_t NowUs() {
    return static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count());
}
struct DrawTelemetry {
    std::uint64_t mutexAcquires=0,mutexContended=0;
    std::uint64_t mutexWaitUs=0,mutexHoldUs=0;
    std::uint64_t textureBindUs=0,attachedTraverseUs=0,groundTraverseUs=0;
    std::uint64_t skinPoseUs=0,geomEmitUs=0,nativeSubmitUs=0;
    std::uint64_t attachedMarksVisited=0,groundMarksVisited=0;
    std::uint64_t parentLookups=0,parentVisible=0,parentRejected=0,parentMarksSkipped=0;
    std::uint64_t profileRejected=0,fadeRejected=0,rangeRejected=0,frustumRejected=0;
    std::uint64_t skinPosesRead=0,skinPointsEval=0;
    std::uint64_t medicScans=0,medicSpatialReuses=0;
    std::uint64_t coherenceHits=0;
    unsigned long drawThreadId=0,producerThreadId=0;
    std::uint64_t producerWaitUs=0,producerContended=0;
    void Reset(){*this={};}
};
inline DrawTelemetry drawTelemetry{};
struct DrawFrameCounts {
    std::uint64_t attachedMarksVisited=0,groundMarksVisited=0;
    std::uint64_t parentLookups=0,parentVisible=0,parentRejected=0,parentMarksSkipped=0;
    std::uint64_t profileRejected=0,fadeRejected=0,rangeRejected=0,frustumRejected=0;
    std::uint64_t skinPosesRead=0,skinPointsEval=0;
    std::uint64_t skinPoseUs=0,geomEmitUs=0;
};
struct ParentFrame {
    std::uint64_t epoch=0;
    int handle=0;
    bool visible=false,rigidRead=false,skinRead=false,bodyRead=false;
    float bound=0,distance=0;
    Matrix body{};
    SkinFrame skin;
};
struct ParentFrameTable {
    static constexpr size_t kSize=256;
    std::array<ParentFrame,kSize> slots{};
    std::vector<ParentFrame> overflow;
    std::uint64_t epoch=1;
    void BeginFrame() {
        ++epoch;
        if(epoch==0){epoch=1;for(auto& s:slots)s.epoch=0;}
        overflow.clear();
    }
    ParentFrame& FindOrCreate(int handle,bool& isNew) {
        std::uint32_t h=static_cast<std::uint32_t>(handle);
        h^=h>>16;h*=0x85ebca6bu;h^=h>>13;
        const size_t mask=kSize-1;
        size_t pos=h&mask;
        for(size_t probe=0;probe<16;++probe) {
            auto& slot=slots[pos];
            if(slot.epoch!=epoch) {
                slot.epoch=epoch;slot.handle=handle;
                slot.visible=slot.rigidRead=slot.skinRead=slot.bodyRead=false;
                slot.bound=slot.distance=0.f;slot.skin.shape.reset();
                isNew=true;return slot;
            }
            if(slot.handle==handle){isNew=false;return slot;}
            pos=(pos+1)&mask;
        }
        for(auto& s:overflow)if(s.handle==handle){isNew=false;return s;}
        overflow.emplace_back();
        auto& slot=overflow.back();
        slot.epoch=epoch;slot.handle=handle;isNew=true;
        return slot;
    }
};
inline std::uint64_t ComputeDrawCoherenceKey(Point camera,float range,bool clipDecals,float maxLookScale,const DecalClip& clip) {
    std::uint64_t h=14695981039346656037ULL;
    const auto mix=[&](const void* data,size_t len){
        const auto* p=static_cast<const unsigned char*>(data);
        for(size_t i=0;i<len;++i){h^=p[i];h*=1099511628211ULL;}
    };
    mix(&camera,sizeof(camera));mix(&range,sizeof(range));
    const unsigned char flags=static_cast<unsigned char>((clipDecals?1:0)|(clip.valid?2:0));
    mix(&flags,1);mix(&maxLookScale,sizeof(maxLookScale));
    if(clipDecals && clip.valid)mix(clip.planes,sizeof(clip.planes));
    return h?h:1ULL;
}
inline float Focal(unsigned char*,Point){return mockFocal;}
inline Point From(Axis p){return {p.x,p.y,p.z};}
inline bool HolderBounds(Handle h,Matrix& body,float& radius){if(!mockBounds)return false;GetPosition(h,body);radius=20;return true;}
inline bool Billboard(unsigned char*,Point,Point& right,Point& up,float& cell,const Settings&){right={1,0,0};up={0,1,0};cell=.1f;return true;}
#include <CombatDrawImpl.inc>
#include <CombatDrawLegacy.inc>
} }

using namespace vrv::marker;
static Vertex outputVertices[2048];static std::uint16_t outputIndices[3072];
static int vertexCount=0,indexCount=0,texture=0;static unsigned flags=0;
struct Recorded {int texture;unsigned flags;Vertex vertex;};
static std::vector<Recorded> geometry;
static bool recordGeometry=true;
static bool verifyUnlockedOnSubmit=false;
static unsigned submitCallsWhileUnlocked=0;
static unsigned char renderItem[0x140];
static bool __fastcall Room(int v,int i){
    if(verifyUnlockedOnSubmit) {
        Check(vrv::combatvisuals::stateMutex.try_lock(),"P1-04: stateMutex MUST be unlocked before every native Room/VB/IB submission");
        vrv::combatvisuals::stateMutex.unlock();
        ++submitCallsWhileUnlocked;
    }
    return v<=2048 && i<=3072;
}
__declspec(naked) static Vertex* FakeVertices(){__asm {
    mov vertexCount,ecx
    mov eax,[esp+8]
    mov dword ptr [eax],0
    mov eax,[esp+12]
    mov dword ptr [eax],1
    lea eax,outputVertices
    ret
}}
__declspec(naked) static std::uint16_t* FakeIndices(){__asm {
    mov indexCount,ecx
    mov dword ptr [edx],0
    mov eax,[esp+4]
    mov dword ptr [eax],2
    lea eax,outputIndices
    ret
}}
static void __fastcall Unlock(int){}
static void* __stdcall Allocate(unsigned){return renderItem;}
static void* __fastcall Construct(void* p,void*){return p;}
static void __fastcall Material(void*,void*,int tex,int,unsigned mode,int){texture=tex;flags=mode;}
static void __fastcall SubmitItem(void*,void*,int,int,int,int count,int,int,int triangles){
    if(!recordGeometry)return;
    Check(count==vertexCount && triangles*3==indexCount,"native geometry ranges");
    for(int i=0;i<indexCount;++i){Check(outputIndices[i]<vertexCount,"native index bounds");geometry.push_back({texture,flags,outputVertices[outputIndices[i]]});}
}
static void __fastcall Finish(void*,void*){}
static void Camera(Point& p){++cameras;p={0,10,-20};}
static void ResetCounters(){
    enumerations=cameras=textures=skinReads=skinPoints=0;geometry.clear();
    for(auto& o:objects){o.second.checks=0;o.second.poses=0;}
}
int main(){
    using namespace vrv::combatvisuals;
    auto* memory=static_cast<unsigned char*>(VirtualAlloc(nullptr,0xa8b5ed0+48,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    Check(memory!=nullptr,"allocate engine image fixture");image=memory;markerImage=memory;
    *reinterpret_cast<int*>(memory+0xa8b2ecc)=1;whiteSprite=0;
    *reinterpret_cast<int*>(memory+0xa8b5ed0)=1;*reinterpret_cast<unsigned*>(memory+0xa8b5ed0+44)=0x40650000u;
    cameraPosition=Camera;
    backend={reinterpret_cast<void*>(Room),reinterpret_cast<void*>(FakeVertices),reinterpret_cast<void*>(Unlock),
        reinterpret_cast<void*>(FakeIndices),reinterpret_cast<void*>(Unlock),reinterpret_cast<void*>(Allocate),
        reinterpret_cast<void*>(Construct),reinterpret_cast<void*>(Material),reinterpret_cast<void*>(SubmitItem),reinterpret_cast<void*>(Finish),nullptr};
    state.settings=FromValues({});
    // The production 6 ms late-frame budget is a wall-clock safeguard, not a
    // geometry contract: these fixtures compare full walks byte for byte and
    // must not truncate one when the host is busy.
    testDrawNoBudget=true;
    Draw();Check(!cameras && !textures && geometry.empty(),"empty Draw does no camera, texture or geometry work");
    // Many unrelated objects must add no work to drawing a handful of holders.
    for(int h=1;h<=1000;++h)objects.emplace(h,Object{});
    objects[2].visible=false;objects[4].alive=false;objects[5].posed=false;
    for(unsigned n=0;n<800;++n){
        Mark m;m.seed=n;m.born=n%17==0?0:1;m.point={float(n%10),0,10};m.normal={0,1,0};m.localPoint=m.point;m.localNormal=m.normal;
        m.parent=n%7;m.parentHandle=static_cast<int>(m.parent);m.metal=n%2==0;m.skinTriangle=n%3==0?0:-1;
        if(n%11==0){m.decal=kSCORCH_MARK;m.grid=true;}
        m.profile=m.decal?GroundProfile(Blast{}):HoleProfile(Blast{},m.metal);
        Check(state.marks.Push(m,4096),"populate mixed hull and terrain marks");
    }
    state.settings.numbers=true;
    state.numbers.Observe(1,100,100,10,{},true,1,state.settings);state.numbers.Resolve(1,90,1,state.settings);
    for(int style=0;style<7;++style){
        state.settings.metalBlend=style%5;state.settings.metal=style!=5;
        atlasState=metalState=decalState=style==6?-1:1;
        for(auto& look:state.settings.decal){look.tint=(style%3)*.5f;look.life=style==1?1.5f:600;}
        ResetCounters();LegacyDraw();const auto expected=geometry;const auto oldChecks=objects[2].checks;
        Check(!expected.empty(),"legacy mixed pass produces oracle geometry");
        ResetCounters();Draw();
        Check(expected.size()==geometry.size() && !memcmp(expected.data(),geometry.data(),geometry.size()*sizeof(Recorded)),
              "production Draw preserves material, triangle order, XYZ, RGBA and UV bytes across mixed passes");
        Check(!enumerations,"production Draw never enumerates unrelated world objects");
        Check(objects[2].checks==1 && oldChecks>1 && objects[4].checks==1,"hidden and dead hulls checked only once per frame");
        Check(skinReads<=4,"one skin snapshot at most per eligible parent");
    }
    // A retained expired/disabled profile needs no object or bone work.
    state.marks.Clear();state.numbers.Clear();atlasState=metalState=decalState=1;
    Mark retired;retired.parent=6;retired.parentHandle=6;retired.skinTriangle=0;
    retired.point=retired.localPoint={0,0,10};retired.localNormal=retired.normal;
    for(int i=0;i<64;++i)Check(state.marks.Push(retired,128),"populate retained expired skin marks");
    state.settings.decal[retired.profile].life=1;
    ResetCounters();Draw();
    Check(!skinReads && !skinPoints && !objects[6].checks && geometry.empty(),"expired profile skips parent lookup and bone work");
    state.settings.decal[retired.profile].life=600;state.settings.decal[retired.profile].on=false;
    ResetCounters();Draw();
    Check(!skinReads && !skinPoints && !objects[6].checks && geometry.empty(),"disabled profile skips parent lookup and bone work");
    state.settings.decal[retired.profile].on=true;
    // Full handles are used directly, even above the masked parent-id range.
    state.marks.Clear();state.numbers.Clear();objects.clear();objects.emplace(0x20007b,Object{});
    Mark m;m.parent=123;m.parentHandle=0x20007b;m.point=m.localPoint={0,0,10};m.normal=m.localNormal={0,1,0};m.born=1;
    Check(state.marks.Push(m,16),"capture full handle");ResetCounters();Draw();
    Check(objects.at(0x20007b).checks==1 && !geometry.empty() && !enumerations,"captured full handle draws without a masked-id search");
    // Smooth subpixel fading acts on real generated vertex colours. The
    // detailed/near oracle above continues to match exactly with focal unknown.
    state.marks.Clear();state.numbers.Clear();state.settings=FromValues({});objects.clear();objects.emplace(1,Object{});
    mockFocal=200;mockBounds=true;
    Mark distantMark;distantMark.parent=distantMark.parentHandle=1;distantMark.skinTriangle=0;distantMark.radius=.2f;distantMark.born=1;
    distantMark.point=distantMark.localPoint={0,10,20};distantMark.normal=distantMark.localNormal={0,0,-1};
    objects[1].body.posit={0,0,200,1};state.marks.Push(distantMark,16);ResetCounters();Draw();
    Check(!skinReads && geometry.empty(),"subpixel hull details are rejected by the whole-holder bound before bones");
    objects[1].body.posit={0,0,0,1};ResetCounters();Draw();const auto faded=geometry;
    Check(!faded.empty() && skinReads==1,"a detail in the one-to-three pixel band still draws with a bone pose");
    mockFocal=1000;ResetCounters();Draw();
    Check(geometry.size()==faded.size() && geometry[0].vertex.a>faded[0].vertex.a,"approaching the same scar raises its opacity smoothly without changing geometry");
    mockFocal=0;
    auto* viewMatrix=reinterpret_cast<float*>(vrv::thirdperson::view+0x1a0);
    auto* projection=reinterpret_cast<float*>(vrv::thirdperson::view+0x160);
    for(int i=0;i<16;++i){viewMatrix[i]=i%5==0?1.f:0.f;projection[i]=i%5==0?1.f:0.f;}
    projection[11]=1;projection[15]=0;
    objects[1].body.posit={1000,0,10,1};ResetCounters();Draw();
    Check(!skinReads && geometry.empty(),"a whole hull outside the current view is culled before its bones");
    objects[1].body.posit={15,0,10,1};ResetCounters();Draw();
    Check(skinReads==1 && !geometry.empty(),"a hull bound intersecting the view edge remains visible");
    // T-1028: whole-cell frustum culling skips offscreen terrain marks in O(1)
    // while keeping every terrain mark inside or straddling the view edge.
    state.marks.Clear();groundGeometry.Clear();clippedDecals=0;
    for(int i=0;i<2048;++i){
        Mark behind;behind.born=1;behind.point={float((i%32)*4-64),0.f,-80.f-float((i/32)*4)};
        behind.normal={0,1,0};behind.radius=1.f;behind.seed=static_cast<unsigned>(i+1);behind.decal=kSCORCH_MARK;behind.grid=true;
        Check(state.marks.Push(behind,4096),"populate offscreen terrain marks behind camera");
    }
    ResetCounters();Draw();
    Check(geometry.empty() && lastVisited==0 && clippedDecals==2048 && groundGeometry.builds==0,
          "offscreen terrain cells are frustum-culled before visiting or building any mark");
    Mark edgeMark;edgeMark.born=1;edgeMark.point={10.5f,0.f,10.f};edgeMark.normal={0,1,0};
    edgeMark.radius=1.5f;edgeMark.seed=777;edgeMark.decal=kSCORCH_MARK;edgeMark.grid=false;
    Check(state.marks.Push(edgeMark,4096),"add terrain mark straddling frustum edge");
    clippedDecals=0;ResetCounters();Draw();
    Check(!geometry.empty() && lastVisited==1 && clippedDecals==2048 && groundGeometry.builds==1,
          "terrain mark straddling frustum edge still draws while behind-camera cells stay culled");
    std::memset(vrv::thirdperson::view,0,sizeof(vrv::thirdperson::view));
    mockFocal=0;mockBounds=false;
    state.numbers.Observe(1,100,100,10,{},true,1,state.settings);state.numbers.Resolve(1,90,1,state.settings);
    state.settings.holes=false;state.settings.numbers=false;ResetCounters();Draw();
    Check(!cameras && !textures && geometry.empty(),"disabled visuals skip native setup with retained marks and numbers");
    // Audit IX P1-04: Verify ZERO native submissions ever occur while stateMutex is held,
    // even when a single pass exceeds 65,532 vertices (1,200 grid decals * 16 quads * 4 verts = 76,800 verts)!
    state.marks.Clear();state.numbers.Clear();groundGeometry.Clear();
    state.settings=FromValues({});state.settings.holeDraw=4096;
    atlasState=metalState=decalState=1;
    for(int i=0;i<1200;++i){
        Mark g;g.born=1;g.point={float((i%40)*2-40),0.f,10.f+float((i/40)*2)};
        g.normal={0,1,0};g.radius=1.5f;g.seed=static_cast<unsigned>(i+1);g.decal=kSCORCH_MARK;g.grid=true;
        Check(state.marks.Push(g,4096),"populate >65532-vertex grid decal pass");
    }
    verifyUnlockedOnSubmit=true;submitCallsWhileUnlocked=0;recordGeometry=false;
    ResetCounters();Draw();
    verifyUnlockedOnSubmit=false;recordGeometry=true;
    Check(submitCallsWhileUnlocked>=37,"P1-04: >65532-vertex Draw submitted all 37+ native batches with stateMutex unlocked");
#ifdef NDEBUG
    // Audit IX P1-04: Measure Draw telemetry overhead with telemetry enabled vs disabled.
    {
        const auto measureTele=[](bool enabled){
            SetTelemetryEnabled(enabled);
            constexpr int frames=300;
            const auto start=std::chrono::steady_clock::now();
            for(int i=0;i<frames;++i)Draw();
            return std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-start).count()/frames;
        };
        recordGeometry=false;
        double onTimes[3],offTimes[3];
        for(int i=0;i<3;++i){
            if(i%2){onTimes[i]=measureTele(true);offTimes[i]=measureTele(false);}
            else{offTimes[i]=measureTele(false);onTimes[i]=measureTele(true);}
        }
        SetTelemetryEnabled(true);
        std::sort(onTimes,onTimes+3);std::sort(offTimes,offTimes+3);
        std::printf("CPU fixture Draw telemetry overhead (1200 warm terrain grids): disabled %.2f us/frame | enabled %.2f us/frame (delta %+.2f us)\n",
            offTimes[1],onTimes[1],onTimes[1]-offTimes[1]);
    }
    // Diagnostic CPU comparison, deliberately without a timing assertion.
    // Native API/renderer stand-ins are shared by both exact Draw bodies;
    // this is not an in-game renderer or FPS benchmark.
    state.marks.Clear();state.numbers.Clear();state.settings=FromValues({});objects.clear();
    for(int h=1;h<=1000;++h)objects.emplace(h,Object{});
    for(int i=0;i<512;++i){
        Mark mark;mark.parent=mark.parentHandle=1+i%4;mark.born=1;
        mark.point=mark.localPoint={float(i%10),0,10};mark.localNormal=mark.normal;
        state.marks.Push(mark,4096);
    }
    if(state.marks.Count()!=512)std::abort();
    recordGeometry=false;
    const auto measure=[](void(__cdecl* draw)()){
        constexpr int frames=1000;
        const auto start=std::chrono::steady_clock::now();
        for(int i=0;i<frames;++i)draw();
        return std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-start).count()/frames;
    };
    double legacyTime[3],currentTime[3];
    for(int i=0;i<3;++i){
        if(i%2){currentTime[i]=measure(Draw);legacyTime[i]=measure(LegacyDraw);}
        else{legacyTime[i]=measure(LegacyDraw);currentTime[i]=measure(Draw);}
    }
    std::sort(legacyTime,legacyTime+3);std::sort(currentTime,currentTime+3);
    std::printf("CPU fixture Draw (512 hull marks, 1000 objects, simulated SDK, no GPU): legacy %.3f us -> current %.3f us (median of 3 x 1000 frames)\n",legacyTime[1],currentTime[1]);
    state.marks.Clear();groundGeometry.Clear();
    for(int i=0;i<1024;++i){
        Mark mark;mark.born=1;mark.point={float(i%10),0,10};mark.radius=1;mark.seed=i;mark.decal=kSCORCH_MARK;mark.grid=true;
        state.marks.Push(mark,4096);
    }
    Draw();const auto coldBuilds=groundGeometry.builds;
    for(int i=0;i<3;++i){
        if(i%2){currentTime[i]=measure(Draw);legacyTime[i]=measure(LegacyDraw);}
        else{legacyTime[i]=measure(LegacyDraw);currentTime[i]=measure(Draw);}
    }
    std::sort(legacyTime,legacyTime+3);std::sort(currentTime,currentTime+3);
    std::printf("CPU fixture Draw (1024 terrain grids, simulated SDK, no GPU): legacy %.3f us -> cached %.3f us; %llu cold builds, %llu after warm draws, %zu geometry bytes\n",
        legacyTime[1],currentTime[1],coldBuilds,groundGeometry.builds,groundGeometry.Bytes());
    Check(coldBuilds==1024 && groundGeometry.builds==coldBuilds,"warm terrain drawing never rebuilds its unchanged grids");
#endif
    VirtualFree(memory,0,MEM_RELEASE);
    std::printf("PASS: %d production combat Draw checks; mixed-pass bytes identical, no world enumeration\n",checks);
}
