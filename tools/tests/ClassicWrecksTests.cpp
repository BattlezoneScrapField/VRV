#include "ClassicWrecks.h"
#include "DeathRagdoll.h"
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct Body {Vector p,v,w;std::string cfg;bool around=true;Matrix pose;};
static std::map<Handle,Body> bodies;
static int world=0,tps=20,checks=0,writes=0,fullScans=0;
static bool predictionFixture=false;
Handle GetHandle(int sequence) {return (world<<20)|sequence;}
static float now=0,slope=0,mapGravity=12.5f;
static Vector meshHalf(2,1,3),meshCentre;
static float modelScale=1,collisionScale=1;
static bool explicitCollision=false,badMesh=false;
// A variant ODF ("variant...") names no mesh or scale of its own: its
// classLabel's ODF (fixturebase) does, as VSR's ivscout_vsr -> ivscout.
static bool inheritedMesh=false;
static bool Variant(const char* file) {return inheritedMesh&&!_strnicmp(file,"variant",7);}
static bool integrateSpin=false;
static void Check(bool ok,const char* text) {++checks;if(!ok){fprintf(stderr,"FAIL: %s\n",text);exit(1);}}
int GetCurWorld() {return world;}
float GetTime() {return now;}
void EnableHighTPS(int& rate) {rate=tps;}
void WantBotKillMessages() {}
static void PrepareNativeJetAttachment() {}
static void PrepareClassicWreckCrash() {}
static void PrepareChunkBounce() {}
static void PrepareNativeWorldMotion() {}
static void PrepareNativeGroupCapacity() {}
static void PrepareNativeBuildQueue() {}
static void PrepareDyndataGuard() {}
static void PreparePilotFallingPhysics() {}
static bool PreparePilotSteering() {return true;}
static void PrepareLaserRocket() {}
static void PrepareNativeCommands() {}
static void PrepareNativeCommandMarker() {}
static void PrepareNativeOrderStream() {}
// Reference tracing is independently executed in ObjectTraceTests.
namespace vrv { namespace objects { inline void Initialize() {} } }
// The opt-in checksum hooks have their own executed ChecksumTraceTests.
namespace vrv { namespace checksum { inline void Initialize(bool=false) {} } }
// Satellite RTS hooks are tested in SatelliteRtsTests.
namespace vrv { namespace satrts { inline bool InstallHooks() { return true; } } }
namespace vrv { namespace satmap { inline void Install() {} inline void Remove() {} } }
namespace vrv { namespace defaults { inline bool Apply() { return false; } } }
// DoubleStatsTests executes the multiplier and load lifecycle separately.
namespace vrv { namespace doublestats { inline void Reset() {} } }
const char* GetMapTRNFilename() {return "fixture.trn";}
bool OpenODF(const char*) {return true;}
void CloseODF(const char*) {}
int GetODFFloat(const char* file,const char*,const char* key,float* value,float fallback) {
    if(Variant(file)&&_stricmp(key,"Gravity")) {*value=fallback;return 0;}
    *value=!_stricmp(key,"Gravity")?mapGravity:(!_stricmp(key,"collisionScale")?collisionScale:modelScale);return 1;
}
static int wreckTier=1;
int GetODFInt(const char*,const char* block,const char* key,int* value,int fallback) {
    *value=(!_stricmp(block,"VrvWreck")&&!_stricmp(key,"tier"))?wreckTier:fallback;return 1;
}
static bool wreckLine=true,wreckFile=true;
int GetODFString(const char* file,const char* block,const char* key,size_t size,char* value,const char*) {
    if(!_stricmp(block,"VrvWreck")&&!_stricmp(key,"odf")) {
        // The craft's own line names its wreck: "ivscout.odf" -> vrv_wreck_ivscout.
        const std::string name(file);
        strcpy_s(value,size,wreckLine?("vrv_wreck_"+name.substr(0,name.size()-4)).c_str():"");return wreckLine?1:0;
    }
    if(Variant(file)) {strcpy_s(value,size,!_stricmp(key,"classLabel")?"fixturebase":"");return !_stricmp(key,"classLabel")?1:0;}
    strcpy_s(value,size,!_stricmp(key,"collisionName")?(explicitCollision?"collider.fbx":""):"fixture.fbx");return 1;
}
bool LoadFile(const char*,void* out,size_t& size) {
    const unsigned short nameSize=8;const size_t at=54+nameSize;
    std::vector<char> mesh(at+80,0);memcpy(mesh.data(),"DOCB",4);
    const unsigned version=badMesh?99:1,layout=1;memcpy(mesh.data()+4,&version,4);memcpy(mesh.data()+8,&layout,4);memcpy(mesh.data()+52,&nameSize,2);memcpy(mesh.data()+54,"fixture",8);
    const float radius=sqrtf(meshHalf.x*meshHalf.x+meshHalf.y*meshHalf.y+meshHalf.z*meshHalf.z);
    const float matrix[16]={1,0,0,0,0,1,0,0,0,0,1,0,meshCentre.x,meshCentre.y,meshCentre.z,1};
    const float half[3]={meshHalf.x,meshHalf.y,meshHalf.z};
    memcpy(mesh.data()+at,&radius,4);memcpy(mesh.data()+at+4,matrix,64);memcpy(mesh.data()+at+68,half,12);
    if(!out){size=mesh.size();return false;}if(size<mesh.size())return false;
    memcpy(out,mesh.data(),mesh.size());size=mesh.size();return true;
}
void SetGravity(float value) {mapGravity=value;}
static bool Named(Handle h,const char* prefix);
bool GetObjInfo(Handle h,int what,char out[64]) {
    const auto it=bodies.find(h);if(it==bodies.end()||!it->second.around){out[0]=0;return false;}
    if(what==Get_EntityType) {strcpy_s(out,64,Named(h,"ib")?"CLASS_ID_BUILDING":Named(h,"pilot")?"CLASS_ID_PERSON":Named(h,"np")?"CLASS_ID_SCRAP":"CLASS_ID_CRAFT");return true;}
    strcpy_s(out,64,it->second.cfg.c_str());return true;
}
bool DoesFileExist(const char*) {return wreckFile;}
// Kinds by name in the fixture: "ib..." a building, "pilot" a person,
// "np..." scrap, the rest craft. The game's IsBuilding lets scrap through
// (seen in play, T-517: scrap waves with no "has no wreck" note).
static bool Named(Handle h,const char* prefix) {const auto it=bodies.find(h);return it!=bodies.end()&&!_strnicmp(it->second.cfg.c_str(),prefix,strlen(prefix));}
bool IsBuilding(Handle h) {return Named(h,"ib")||Named(h,"np");}
bool IsPerson(Handle h) {return Named(h,"pilot");}
bool IsCraftButNotPerson(Handle h) {return !IsBuilding(h)&&!IsPerson(h);}
// A wreck is a powerup to the game, not a craft (T-835).
bool IsCraftOrPerson(Handle h) {return bodies.count(h)&&!IsBuilding(h)&&_strnicmp(bodies.at(h).cfg.c_str(),"vrv_wreck_",10)!=0;}
static bool network=false;
static bool deadHealth=false;
bool IsNetworkOn() {return network;}
long GetCurHealth(Handle) {return deadHealth?0:1;}
bool IsAround(Handle h) {return bodies.count(h)&&bodies.at(h).around;}
// In ObjectKilled and DeleteObject the game's GetPosition gives (0, 0, 0)
// for the object going (seen in play, T-491); GetPosition2 finds it.
static Handle leaving=0;
void GetPosition(Handle h,Vector& p) {p=(h==leaving)?Vector():bodies.at(h).p;}
void GetPosition(Handle h,Matrix& m) {m=bodies.at(h).pose;m.posit=bodies.at(h).p;}
void GetPosition2(Handle h,Vector& p) {p=bodies.at(h).p;}
void GetPosition2(Handle h,Matrix& m) {GetPosition(h,m);}
// So does GetVelocity (VRV.log, every wreck of a real game: "craft 0.0 m/s"), T-669.
Vector GetVelocity(Handle h) {return (h==leaving)?Vector():bodies.at(h).v;}
Vector GetOmega(Handle h) {return (h==leaving)?Vector():bodies.at(h).w;}
// The object's own fields, whatever its state.
static bool motionUnread=false;
bool Vrv185GetDyingMotion(Handle h,Vector& v,Vector& w) {if(motionUnread||!bodies.count(h))return false;v=bodies.at(h).v;w=bodies.at(h).w;return true;}
void SetVelocity(Handle h,const Vector& v) {bodies.at(h).v=v;++writes;}
void SetOmega(Handle h,const Vector& w) {bodies.at(h).w=w;++writes;}
void SetPosition(Handle h,Matrix& m) {bodies.at(h).p=m.posit;bodies.at(h).pose=m;++writes;}
void SetVectorPosition(Handle h,Vector p) {bodies.at(h).p=p;++writes;}
int GetTeamNum(Handle) {return 1;}
int GetPerceivedTeam(Handle) {return 1;}
static int rngCalls=0;
float GetRandomFloat(float extent) {++rngCalls;return extent*0.5f;}
Handle BuildObject(const char* odf,int,Vector p) {const int h=100+static_cast<int>(bodies.size());bodies[h]={p,Vector(),Vector(),odf};return h;}
float TerrainFindFloor(float x,float) {return slope*x;}
bool TerrainGetHeightAndNormal(const Vector& p,float& height,Vector& normal,bool) {
    height=TerrainFindFloor(p.x,p.z);const float len=sqrtf(1+slope*slope);normal=Vector(-slope/len,1/len,0);return true;
}
bool GetAllGameObjectHandles(size_t& count,Handle* out) {
    if(!out) ++fullScans;
    std::vector<Handle> handles;for(const auto& b:bodies) if(b.second.around && (!predictionFixture || (b.first>>20)==world)) handles.push_back(b.first);
    if(!out){count=handles.size();return false;}
    if(count<handles.size()) return false;
    count=handles.size();for(size_t i=0;i<count;++i)out[i]=handles[i];return true;
}
static std::vector<std::string> logs;
void VrvLog(const char* format,...) {
    char line[512];va_list args;va_start(args,format);vsnprintf(line,sizeof(line),format,args);va_end(args);logs.push_back(line);
}
static bool Logged(const char* text) {for(const auto& line:logs) if(line.find(text)!=std::string::npos) return true;return false;}
static Vector cameraPos,cameraDir(0,0,1);
// Each sound keeps its start and its latest pan and rate; it plays for its
// length as the game does (blast waves 1.6 s, rumbles 4 s).
struct Played {std::string name;float volume,pan,rate,time;int sound;};
static std::vector<Played> played;
// Keep the existing pressure/rumble assertions independent of the newly
// requested classic cue, and verify that cue explicitly below.
static std::vector<Played> cues;
void GetCameraPosition(Vector& p,Vector& d) {p=cameraPos;d=cameraDir;}
int StartAudio2D2(const char* name,float volume,float pan,float rate,bool,bool,bool,bool) {
    if(!_strnicmp(name,"vrv_classic_pass",16)) {
        const int sound=100000+static_cast<int>(cues.size());cues.push_back({name,volume,pan,rate,now,sound});return sound;
    }
    const int sound=static_cast<int>(played.size())+1;played.push_back({name,volume,pan,rate,now,sound});return sound;
}
static Played* Sound(int h) {
    if(h>=100000) {const auto i=static_cast<size_t>(h-100000);return i<cues.size()?&cues[i]:nullptr;}
    return (h>0&&h<=static_cast<int>(played.size()))?&played[h-1]:nullptr;
}
// Set to make the engine answer "not playing" once, as it does in the frame
// right after a sound starts; the handle it was asked about is cleared then.
static int earlyAudioFalse=0;
bool IsAudioPlaying(int& h) {
    const Played* p=Sound(h);
    if(p&&now<p->time+(p->name.find("vrv_classic_pass")!=std::string::npos?2.4f:p->name.find("blast")!=std::string::npos?1.6f:4.0f)) {
        if(earlyAudioFalse>0&&h>=100000) {--earlyAudioFalse;h=0;return false;}
        return true;
    }
    h=0;return false;
}
void SetPan(int h,float pan) {if(Played* p=Sound(h)) p->pan=pan;}
void SetRate(int h,float rate) {if(Played* p=Sound(h)) p->rate=rate;}
void SetVolume(int h,float volume,bool) {if(Played* p=Sound(h)) p->volume=volume;}
void StopAudio(int h) {if(Played* p=Sound(h)) p->time=-10000.0f;}
// Seconds of audio a handle has left, as the engine reports it: 0 once the
// file has run out, and it does not clear the handle like IsAudioPlaying does.
float GetAudioFileDuration(int h) {
    const Played* p=Sound(h);
    if(!p) return 0.0f;
    const float length=p->name.find("vrv_classic_pass")!=std::string::npos?2.4f:p->name.find("blast")!=std::string::npos?1.6f:4.0f;
    const float left=p->time+length-now;
    return left>0.0f?left:0.0f;
}
struct FixtureMission {bool Load(bool){return true;}};
static FixtureMission fixtureMission;
static FixtureMission* Mission=&fixtureMission;
FixtureMission* BuildMission() {return &fixtureMission;}
// The extracted Load callback also initializes the independent text filter.
// Its executable implementation is covered by EngineMessagesTests.
void FilterAmmoText() {}
// NativeMissionRouterTests executes callback subscription and saved delegates.
// The wreck-only mission has no optional damage/chat callbacks.
void SubscribeMissionCallbacks() {}
// The mission start timing only writes VRV.log (NativeMissionRouterTests
// checks that Load closes it).
typedef unsigned long long ULONGLONG;
static struct {
    void Begin() {}
    ULONGLONG Enter(const char*) {return 1;}
    void Leave(const char*,ULONGLONG) {}
} missionStart;
#include "wreck_impl.inc"
#include "wreck_load.inc"
#include "wreck_prediction.inc"

static void Reset(int rate=20) {
    predictionFixture=false;
    bodies.clear();world=0;now=0;slope=0;mapGravity=12.5f;tps=rate;writes=0;fullScans=0;
    meshHalf=Vector(2,1,3);meshCentre=Vector();modelScale=collisionScale=1;explicitCollision=badMesh=inheritedMesh=false;
    integrateSpin=false;wreckTier=1;deadHealth=false;
    Check(Load(true),"new mission setup succeeds");
    cues.clear();
}
static void Advance() {
    UpdateClassicWrecks();
    for(auto& pair:bodies) {
        auto& b=pair.second;if(!b.around)continue;
        b.p.x+=b.v.x/tps;b.p.y+=b.v.y/tps;b.p.z+=b.v.z/tps;
        if(integrateSpin) {
            // The engine's own convention, as measured in the game
            // (VRV_SCENARIO=wreck): omega in model axes, and a positive x
            // spin lifts the front, i.e. the model turns by the right-hand
            // rotation of minus the world-axis omega.
            const Vector w=Vector(-(b.pose.right.x*b.w.x+b.pose.up.x*b.w.y+b.pose.front.x*b.w.z),
                -(b.pose.right.y*b.w.x+b.pose.up.y*b.w.y+b.pose.front.y*b.w.z),
                -(b.pose.right.z*b.w.x+b.pose.up.z*b.w.y+b.pose.front.z*b.w.z));
            const float speed=sqrtf(w.x*w.x+w.y*w.y+w.z*w.z);
            if(speed>0.00001f) {
                const float x=w.x/speed,y=w.y/speed,z=w.z/speed,c=cosf(speed/tps),s=sinf(speed/tps),d=1-c;
                for(Vector* axis:{&b.pose.right,&b.pose.up,&b.pose.front}) {
                    const Vector a=*axis;
                    *axis=Vector((c+x*x*d)*a.x+(x*y*d-z*s)*a.y+(x*z*d+y*s)*a.z,
                        (y*x*d+z*s)*a.x+(c+y*y*d)*a.y+(y*z*d-x*s)*a.z,
                        (z*x*d-y*s)*a.x+(z*y*d+x*s)*a.y+(c+z*z*d)*a.z);
                }
            }
        }
    }
    now+=1.0f/tps;
}
int main() {
    {
        using namespace vrv::ragdoll;
        std::vector<Matrix> pose(5, vrv::wreck::Identity());
        pose[0].posit = Vector(0, 2, 0);
        pose[1].posit = Vector(0, 1.5f, 0);
        pose[2].posit = Vector(0, 0.7f, 0.24f);
        pose[3].posit = Vector(0, 0.1f, 0);
        pose[4].posit = Vector(0.6f, 1.6f, 0);
        const std::vector<int> parents{-1,0,1,2,0};
        const auto floor = [](float, float) { return 0.0f; };
        vrv::ragdoll::Body body, kicked;
        Check(body.Start(pose,parents,Vector(4,0,0),Vector(0,0,1),false,0) &&
            kicked.Start(pose,parents,Vector(4,0,0),Vector(0,0,1),false,0),"articulated rig accepts its live joint hierarchy");
        kicked.Impulse(Vector(-1,2,0),Vector(1,0,0),7,6);
        body.Advance(0.25f,12.5f,floor);
        kicked.Advance(0.25f,12.5f,floor);
        Check(body.Pose(0).posit.x>0.5f && kicked.Pose(0).posit.x>body.Pose(0).posit.x+0.5f,
            "ragdoll inherits motion and gains additional blast impulse");
        for(int frame=31;frame<=480;++frame) body.Advance(static_cast<float>(frame)/120.0f,12.5f,floor);
        for(size_t i=0;i<pose.size();++i) {
            const Matrix current=body.Pose(i);
            Check(Finite(current.posit) && current.posit.y>=0.07f,"every ragdoll joint stays above terrain");
            if(parents[i]<0) continue;
            const auto parent=static_cast<size_t>(parents[i]);
            const float span=vrv::ragdoll::Length(Sub(current.posit,body.Pose(parent).posit));
            Check(std::fabs(span-vrv::ragdoll::Length(Sub(pose[i].posit,pose[parent].posit)))<0.035f,"ragdoll link preserves limb length");
        }
        Check(body.Pose(0).posit.y<1.4f,"ragdoll collapses after ground contact");
        Check(!body.Start(pose,{-1,0,1,4,0},Vector(0,0,0),Vector(0,0,0),true,0),
            "unsafe parent ordering preserves stock rendering");
    }
    for(int rate:{10,20,30,60}) {
        Reset(rate);predictionFixture=true;
        const Handle first=(1<<20)|1,second=(2<<20)|1;
        bodies[1]={Vector(0,12,0),Vector(5,-1,2),Vector(0,0.3f,0),"vrv_wreck_ivtank"};
        bodies[first]=bodies[second]=bodies[1];
        NoteClassicWreckAdded(1);
        for(int step=0;step<3*rate;++step) {
            world=0;UpdateClassicWrecks();
            const auto registry=g_Wrecks;const int scans=fullScans;
            for(int visual:{1,2}) {
                world=visual;
#if VRV_HAS_PREDICTED_WRECKS
                UpdatePredictedClassicWrecks();
#else
                UpdateClassicWrecks(); // actual pre-fix callback skips visual worlds
#endif
                const auto& source=bodies[1];const auto& predicted=bodies[(visual<<20)|1];
                Check(fabsf(source.v.y-predicted.v.y)<0.0001f && fabsf(source.v.x-predicted.v.x)<0.0001f &&
                    fabsf(source.p.y-predicted.p.y)<0.0001f && fabsf(source.w.y-predicted.w.y)<0.0001f,
                    "predicted wreck uses remapped handles and the same gravity/contact impulses as authority");
                Check(g_Wrecks==registry && fullScans==scans && bodies.size()==3,
                    "predicted wreck physics neither changes authoritative registry nor scans/spawns objects");
            }
            for(auto& pair:bodies) {
                auto& body=pair.second;
                body.p.x+=body.v.x/rate;body.p.y+=body.v.y/rate;body.p.z+=body.v.z/rate;
            }
            now+=1.0f/rate;
            if(step==rate) bodies[second]=bodies[1]; // fresh snapshot during the fall
        }
        world=0;
    }
    Reset();
    bodies[1]={Vector(0,1,0),Vector(),Vector(),"vrv_wreck_ivtank"};
    bodies[1].pose.right=Vector(0,1,0);bodies[1].pose.up=Vector(-1,0,0); // lying on its side
    UpdateClassicWrecks();
    Check(bodies[1].p.y>=1.99f,"sideways hull supports its width, not a one-metre point");
    Check(bodies[1].pose.right.y==1&&bodies[1].pose.up.x== -1,"ground correction preserves sideways orientation");
    Reset();
    bodies[1]={Vector(0,1,0),Vector(),Vector(),"vrv_wreck_ivtank"};
    bodies[1].pose.up=Vector(0,0,-1);bodies[1].pose.front=Vector(0,1,0); // nose down/up
    UpdateClassicWrecks();Check(bodies[1].p.y>=2.99f,"long nose cannot clip into terrain");
    Reset();modelScale=3;
    bodies[1]={Vector(0,1,0),Vector(),Vector(),"vrv_wreck_ivtank"};
    UpdateClassicWrecks();Check(bodies[1].p.y>=2.99f,"geometryScale changes the collision box");
    Reset();explicitCollision=true;collisionScale=2;
    bodies[1]={Vector(0,1,0),Vector(),Vector(),"vrv_wreck_ivtank"};
    UpdateClassicWrecks();Check(bodies[1].p.y>=1.99f,"explicit collision model uses its collisionScale");
    Reset();meshCentre=Vector(0,-2,0);
    bodies[1]={Vector(0,1,0),Vector(),Vector(),"vrv_wreck_ivtank"};
    UpdateClassicWrecks();Check(bodies[1].p.y>=2.99f,"off-centre model bounds preserve the model origin");
    // A variant's mesh and scale come from the ODF it inherits from (every
    // VSR craft had the fallback box while only its own ODF was read).
    Reset();inheritedMesh=true;modelScale=2;meshHalf=Vector(1,1.5f,2);
    {const auto& box=ClassicWreckBox("variant_vsr");
     Check(fabsf(box.half.x-2)<0.01f&&fabsf(box.half.y-3)<0.01f&&fabsf(box.half.z-4)<0.01f,"a variant takes the mesh and scale of the ODF it inherits from");}
    Reset();badMesh=true;
    bodies[1]={Vector(0,1,0),Vector(3,0,0),Vector(),"vrv_wreck_ivtank"};
    UpdateClassicWrecks();Check(std::isfinite(bodies[1].p.y)&&bodies[1].p.y>=0.99f,"unsupported mesh version uses safe fallback");
    Reset();
    bodies[1]={Vector(0,1,0),Vector(20,-4,0),Vector(),"vrv_wreck_ivtank"};
    UpdateClassicWrecks();
    const auto& impact=bodies[1];
    const float before=20*20+powf(4+mapGravity/tps,2);
    const float after=impact.v.x*impact.v.x+impact.v.y*impact.v.y+impact.v.z*impact.v.z+
        (10.0f/3)*impact.w.x*impact.w.x+(13.0f/3)*impact.w.y*impact.w.y+(5.0f/3)*impact.w.z*impact.w.z;
    Check(after<=before+0.01f,"contact impulses dissipate rather than create kinetic energy");
    Check(impact.v.x<20,"ground friction slows a sliding wreck");
    // A flat landing only slides (the ground's push balances the friction's
    // turn); landing on an edge tips the box over.
    Reset();
    bodies[1]={Vector(0,1.84f,0),Vector(0,-4,0),Vector(),"vrv_wreck_ivtank"};
    bodies[1].pose.right=Vector(cosf(0.5f),sinf(0.5f),0);bodies[1].pose.up=Vector(-sinf(0.5f),cosf(0.5f),0);
    UpdateClassicWrecks();
    Check(fabsf(bodies[1].w.z)>0.1f,"landing on an edge turns the box by its real shape");
    for(int rate:{10,20,30,60}) {
        Reset(rate);integrateSpin=true;slope=0.15f;
        bodies[1]={Vector(0,6,0),Vector(12,-2,3),Vector(2,1,3),"vrv_wreck_ivtank"};
        for(int turn=0;turn<4*rate;++turn) {
            Advance();const auto& b=bodies[1];
            for(int corner=0;corner<8;++corner) {
                const float x=(corner&1)?2.0f:-2.0f,y=(corner&2)?1.0f:-1.0f,z=(corner&4)?3.0f:-3.0f;
                const float wx=b.p.x+b.pose.right.x*x+b.pose.up.x*y+b.pose.front.x*z;
                const float wy=b.p.y+b.pose.right.y*x+b.pose.up.y*y+b.pose.front.y*z;
                Check(wy>=TerrainFindFloor(wx,0)-0.02f,"every rotated hull corner stays above sloped terrain");
            }
        }
    }
    // A tumbling wreck dropped on flat ground comes to rest on its box: no
    // endless hopping, nothing sunk into the ground.
    for(int rate:{10,20,30,60}) {
        Reset(rate);integrateSpin=true;
        bodies[1]={Vector(0,8,0),Vector(6,0,-2),Vector(3,-2,4),"vrv_wreck_ivtank"};
        float lowest=0;
        for(int turn=0;turn<5*rate;++turn) {
            Advance();const auto& b=bodies[1];lowest=1e6f;
            for(int corner=0;corner<8;++corner) {
                const float x=(corner&1)?2.0f:-2.0f,y=(corner&2)?1.0f:-1.0f,z=(corner&4)?3.0f:-3.0f;
                const float wy=b.p.y+b.pose.right.y*x+b.pose.up.y*y+b.pose.front.y*z;
                if(wy<lowest)lowest=wy;
            }
            Check(lowest>=-0.02f,"tumbling box never sinks into flat ground");
        }
        const auto& b=bodies[1];
        Check(Length(b.v)<0.5f&&Length(b.w)<0.5f,"wreck settles on the ground instead of hopping like a particle");
        Check(lowest<0.1f,"settled wreck rests on its lowest face, not above the ground");
    }
    // A wreck already present after save/load must move even without spawn
    // history. Engine-owned pose/velocity are the entire simulation state.
    for(int rate:{10,20,30,60}) {
        // Thrown level: a hard flat landing bounces the whole hull (a
        // tumbling one spends the hit on its spin, covered above).
        Reset(rate);integrateSpin=true;
        bodies[1]={Vector(0,5,0),Vector(20,3,0),Vector(),"vrv_wreck_ivtank"};
        bool fell=false,bounced=false;float contactX=-1;
        for(int turn=0;turn<6*rate;++turn) {
            const float oldY=bodies[1].v.y;
            Advance();const auto& b=bodies[1];
            if(b.v.y< -1)fell=true;
            // A rigid-body corner can rebound into rotation while its centre
            // still moves down. Detect the contact impulse beyond gravity.
            if(fell&&oldY<0&&fabsf((b.v.y-oldY)+mapGravity/tps)>0.05f&&!bounced){bounced=true;contactX=b.p.x;}
            Check(b.around,"first terrain contact never removes the model");
            Check(b.p.y>=0,"wreck stays above terrain");
            Check(std::isfinite(b.p.x)&&std::isfinite(b.v.y),"finite trajectory");
        }
        Check(fell,"upward wreck falls under gravity instead of hovering");
        Check(bounced,"descending rigid body receives a terrain contact impulse");
        Check(bodies[1].p.x>contactX+3,"wreck continues moving after its first contact");
        Check(bodies[1].p.y<4,"wreck returns to the ground instead of exploding at its apex");
    }
    Reset();
    for(int i=1;i<=8;++i)bodies[i]={Vector(0,12,10.0f*i),Vector(12,0,0),Vector(2,0,2),"VRV_WRECK_ivscout:1"};
    bodies[9]={Vector(0,10,0),Vector(7,2,1),Vector(1,2,3),"ivscout"};
    UpdateClassicWrecks();
    for(int i=1;i<=8;++i)Check(bodies[i].v.y<0,"all wrecks receive gravity, beyond telemetry slots");
    Check(bodies[9].v.x==7&&bodies[9].v.y==2,"live craft physics untouched");
    writes=0;world=1;UpdateClassicWrecks();Check(writes==0,"visual worlds never change wreck simulation");
    world=0;slope=0.8f;integrateSpin=true;
    bodies.clear();bodies[1]={Vector(0,1,0),Vector(),Vector(),"vrv_wreck_ivtank"};
    for(int i=0;i<tps;++i)Advance();
    Check(bodies[1].p.x< -0.1f,"wreck slides down a slope steeper than its friction");
    const auto checkpoint=bodies;
    for(int i=0;i<tps;++i)Advance();const auto expected=bodies[1];
    bodies=checkpoint;Check(Load(false),"saved mission reload succeeds");
    for(int i=0;i<tps;++i)Advance();
    Check(fabsf(bodies[1].p.x-expected.p.x)<0.0001f&&fabsf(bodies[1].v.y-expected.v.y)<0.0001f,
        "reconstructed save/join state continues the identical trajectory");
    bodies=checkpoint;bodies[42]=bodies.at(1);bodies.erase(1);Check(Load(false),"converted-handle reload succeeds");
    for(int i=0;i<tps;++i)Advance();
    Check(fabsf(bodies[42].p.x-expected.p.x)<0.0001f&&fabsf(bodies[42].v.y-expected.v.y)<0.0001f,
        "converted handles retain identical motion after load or network join");
    Reset();mapGravity=5.0f;Check(Load(false),"custom-gravity map loads");
    bodies[1]={Vector(0,20,0),Vector(10,0,0),Vector(1,2,3),"vrv_wreck_ivtank"};
    UpdateClassicWrecks();
    Check(fabsf(bodies[1].v.y+5.0f/tps)<0.0001f,"map gravity controls the fall");
    Check(bodies[1].v.x==10&&bodies[1].w.z==3,"airborne momentum and tumble do not brake");
    const auto Die=[](Handle h) {leaving=h;SpawnClassicWreck(h);leaving=0;};
    Reset();bodies[1]={Vector(10,3,10),Vector(25,0,0),Vector(),"ivscout"};
    Die(1);Check(bodies.size()==2,"death creates replacement model");
    Die(1);Check(bodies.size()==2,"repeated ObjectKilled notification creates no second custom hull");
    const auto& thrown=bodies.rbegin()->second;
    Check(thrown.v.x>=24&&thrown.v.y<=4,"throw preserves forward inertia with a small upward kick");
    Check(thrown.cfg=="vrv_wreck_ivscout","the wreck is the one the craft's ODF names");
    // A craft without the line (not projected) keeps the game's own death; a
    // line naming a wreck that is not there builds none.
    Reset();wreckLine=false;bodies[1]={Vector(10,3,10),Vector(25,0,0),Vector(),"ivscout"};
    SpawnClassicWreck(1);Check(bodies.size()==1,"a craft without a wreck line leaves no wreck");
    Reset();wreckLine=true;wreckFile=false;bodies[1]={Vector(10,3,10),Vector(25,0,0),Vector(),"ivscout"};
    SpawnClassicWreck(1);Check(bodies.size()==1,"a line naming a missing wreck leaves none");
    wreckFile=true;
    // A kind in the world before VRV's files were mounted (a saved game's
    // scout) has the game's crash model: no wreck beside it in a local game,
    // the same wreck as always in a network game; other kinds get theirs.
    Reset();bodies[7]={Vector(50,3,50),Vector(),Vector(),"ivscout:1"};
    logs.clear();NoteKindsBeforeMount();
    Check(Logged("kinds made before VRV's files were mounted: ivscout"),"the kinds before the mount are logged");
    bodies.erase(7);bodies[1]={Vector(10,3,10),Vector(25,0,0),Vector(),"ivscout"};
    SpawnClassicWreck(1);Check(bodies.size()==1&&Logged("ivscout was made before VRV's files were mounted"),
        "a kind made before the mount keeps only the game's own crash");
    Reset();bodies[1]={Vector(10,3,10),Vector(25,0,0),Vector(),"ivtank"};
    SpawnClassicWreck(1);Check(bodies.size()==2,"a kind made after the mount gets its wreck");
    Reset();network=true;bodies[1]={Vector(10,3,10),Vector(25,0,0),Vector(),"ivscout"};
    Check(ClassicWreckReplacesCrash(1),"MPI custom wreck metadata owns its native crash decision even for cached classes");
    wreckFile=false;Check(!ClassicWreckReplacesCrash(1),"missing custom resource retains the native crash decision");wreckFile=true;
    wreckLine=false;Check(!ClassicWreckReplacesCrash(1),"unprojected MPI craft retains the native crash decision");wreckLine=true;
    SpawnClassicWreck(1);Check(bodies.size()==2,"a network game builds the wreck on every machine");
    network=false;
    Check(!ClassicWreckReplacesCrash(1),"unhooked IA fallback retains its cached-class crash ownership policy");
    // T-531 / T-533: when nativeWreckCrash is active in local IA / loaded savegames,
    // pre-mounted savegame craft suppress the cached stock crash and spawn their Classic Wreck.
    Reset();bodies[7]={Vector(50,3,50),Vector(),Vector(),"ivscout:1"};
    NoteKindsBeforeMount();
    bodies.erase(7);bodies[1]={Vector(10,3,10),Vector(25,0,0),Vector(),"ivscout"};
    SetClassicWreckCrashOwned(true);
    Check(ClassicWreckReplacesCrash(1),"active native crash ownership suppresses cached stock crash in local savegames");
    SpawnClassicWreck(1);
    Check(bodies.size()==2&&bodies.rbegin()->second.cfg=="vrv_wreck_ivscout",
        "pre-mounted savegame craft gets its Classic Wreck when native crash ownership is active");
    SetClassicWreckCrashOwned(false);
    Reset();deadHealth=true;bodies[1]={Vector(10,3,10),Vector(),Vector(),"ivfresh"};
    NoteClassicWreckGone(1);Check(bodies.size()==2,"removal-only death still creates its custom hull once");
    NoteClassicWreckGone(1);Check(bodies.size()==2,"repeated removal notification cannot duplicate the hull");
    Reset();
    for(int h=1;h<=80;++h) bodies[h]={Vector(static_cast<float>(10*h),3,10),Vector(),Vector(),"ivfresh"};
    for(int h=1;h<=80;++h) SpawnClassicWreck(h);
    Check(bodies.size()==160,"large death burst creates one hull per craft");
    deadHealth=true;
    for(int h=1;h<=80;++h) {SpawnClassicWreck(h);NoteClassicWreckGone(h);}
    Check(bodies.size()==160,"more than64 deaths retain duplicate protection through removal callbacks");
    Reset();logs.clear();NoteKindsBeforeMount();Check(Logged("mounted: none"),"an empty world before the mount leaves no kind");
    // Heavy hulls go over: a tracked one moving +x flips end over end that
    // way (its top turns toward +x), thrown up harder.
    {
        Reset();wreckTier=2;integrateSpin=true;
        bodies[1]={Vector(10,3,10),Vector(8,0,0),Vector(),"ivatank"};
        bodies[1].pose=Matrix(Vector(1,0,0),Vector(0,1,0),Vector(0,0,1),Vector(10,3,10));
        Die(1);
        const Handle h=bodies.rbegin()->first;
        const Body heavy=bodies[h];
        Check(heavy.v.y>=6.0f&&heavy.v.x>=10.5f,"a heavy wreck is thrown up and on, toward where it drove");
        Check(fabsf(heavy.w.x)<0.01f&&heavy.w.z>3.0f&&heavy.w.z<4.6f,"it turns over toward where it drove");
        bodies.erase(1);
        for(int i=0;i<tps*3/10;++i)Advance();
        Check(bodies[h].pose.up.x>0.5f,"its top goes over toward where it drove");
    }
    Reset();wreckTier=2;bodies[1]={Vector(10,3,10),Vector(),Vector(),"ivatank"};
    bodies[1].pose=Matrix(Vector(0,0,-1),Vector(0,1,0),Vector(1,0,0),Vector(10,3,10));
    SpawnClassicWreck(1);
    Check(bodies.rbegin()->second.v.z< -2.5f,"standing, a heavy wreck goes over onto a side");
    // T-669: the wreck goes on as the craft did and the blow pushes it. In this fixture a
    // random number is the middle of its range: no kick sideways, 3 up, spin +3.
    {
        const auto Wreck=[]() -> const Body& {return bodies.rbegin()->second;};
        const auto Near=[](float a,float b) {return fabsf(a-b)<0.01f;};
        const auto Craft=[](Vector v,Vector w=Vector()) {Reset();bodies[1]={Vector(0,3,0),v,w,"ivscout"};bodies[50]={Vector(-100,3,0),Vector(),Vector(),"ivtank"};};
        const auto Kill=[](Handle dead,Handle killer) {leaving=dead;SpawnClassicWreck(dead,killer);leaving=0;};
        // The owner's case: a craft coming straight at its killer.
        Craft(Vector(-30,0,0));
        Check(GetVelocity(1).x==-30,"the fixture's craft is moving");
        leaving=1;Check(GetVelocity(1).x==0,"and reads 0 once it is dying, as in the game");leaving=0;
        Kill(1,50);
        Check(Near(Wreck().v.x,-30+kPUSH)&&Near(Wreck().v.y,3)&&Near(Wreck().v.z,0),"it keeps flying at its killer, pushed back");
        Craft(Vector(-30,0,0));
        Kill(1,0);
        Check(Near(Wreck().v.x,-30)&&Near(Wreck().v.y,3),"no killer: the motion stays, no push");
        Craft(Vector(-30,0,0));bodies[50].around=false;
        Kill(1,50);
        Check(Near(Wreck().v.x,-30),"a killer already gone: no push");
        Craft(Vector(-30,0,0));
        Kill(1,1);
        Check(Near(Wreck().v.x,-30)&&Near(Wreck().v.y,3),"its own weapon: no push");
        Craft(Vector());bodies[50].p=Vector(0,103,0);
        Kill(1,50);
        Check(Near(Wreck().v.y,3-kPUSH*kPUSH_MAX_DOWN),"a shot from above does not drive it into the ground");
        Craft(Vector());bodies[50].p=Vector(0,3,-40);
        Kill(1,50);
        Check(Near(Wreck().v.z,kPUSH)&&Near(Wreck().v.x,0),"the side is the killer's");
        Craft(Vector(-30,0,0));bodies[50].p=bodies[1].p;
        Kill(1,50);
        Check(Near(Wreck().v.x,-30)&&Near(Wreck().v.y,3),"a killer on the same spot has no side");
        // The turn goes on as it was.
        Craft(Vector(),Vector(0.5f,2,-1));
        Kill(1,0);
        Check(Near(Wreck().w.x,3.5f)&&Near(Wreck().w.y,5)&&Near(Wreck().w.z,2),"its spin goes on, on top of the tumble");
        // A read that fails leaves what it was before T-669.
        Craft(Vector(-30,0,0),Vector(0,2,0));motionUnread=true;
        Kill(1,0);motionUnread=false;
        Check(Near(Wreck().v.x,0)&&Near(Wreck().v.y,3)&&Near(Wreck().w.y,3),"no fields to read: it tumbles where it died");
        // A heavy hull.
        Craft(Vector());wreckTier=2;integrateSpin=true;
        bodies[1].pose=Matrix(Vector(0,0,-1),Vector(0,1,0),Vector(1,0,0),Vector(0,3,0));
        Kill(1,50);
        Check(Near(Wreck().v.x,kPUSH*kPUSH_HEAVY+3)&&Near(Wreck().v.z,0),"a standing heavy hull: half the push, and it goes over away from the blow");
        {const Handle over=bodies.rbegin()->first;bodies.erase(1);bodies.erase(50);
         for(int i=0;i<tps*3/10;++i)Advance();
         Check(bodies[over].pose.up.x>0.5f,"its top goes over away from the blow");}
        // A craft that dies without ObjectKilled.
        Craft(Vector(-30,0,0));deadHealth=true;
        leaving=1;NoteClassicWreckGone(1);leaving=0;
        Check(Near(Wreck().v.x,-30)&&Near(Wreck().v.y,3),"a wreck made only as the craft is removed keeps its motion too");
        deadHealth=false;
        // The same world on every machine: the same throw, nothing else goes in.
        float first=0;
        for(int run=0;run<2;++run) {
            Craft(Vector(-30,4,2));
            Kill(1,50);
            if(run==0)first=Wreck().v.x;else Check(Wreck().v.x==first,"one throw for one state");
        }
    }
    // A long hull standing on its end tips over; a near cube stays.
    for(float length:{4.0f,2.2f}) {
        Reset();integrateSpin=true;meshHalf=Vector(2,2,length);
        bodies[1]={Vector(0,length,0),Vector(),Vector(),"vrv_wreck_fvtank"};
        bodies[1].pose=Matrix(Vector(1,0,0),Vector(0,0,-1),Vector(0,1,0),Vector(0,length,0));
        for(int i=0;i<tps*3;++i)Advance();
        const float upright=fabsf(bodies[1].pose.front.y);
        Check(length>3?(upright<0.5f):(upright>0.95f),length>3?"a long wreck on its end tips over":"a near cube on a face stays as it is");
    }
    // The callbacks as the game calls them for an object that goes.
    const auto Gone=[](Handle h) {leaving=h;NoteClassicWreckGone(h);leaving=0;bodies.erase(h);};
    const auto Killed=[](Handle h) {leaving=h;NoteExplosionWave(h);leaving=0;bodies.erase(h);};
    {
        // Distant rumble: a wreck that ends 686 m away is heard 2 s later,
        // quiet and from its side; ends right by the camera (their own
        // explosion sound) and beyond hearing add none, nor do live craft or
        // the visual worlds.
        Reset();played.clear();cameraPos=Vector(0,0,0);cameraDir=Vector(0,0,1);
        bodies[1]={Vector(686,0,0),Vector(),Vector(),"vrv_wreck_ivtank"};
        Gone(1);
        for(int i=0;i<tps*19/10;++i)Advance();
        Check(played.empty(),"distant rumble waits for the sound to arrive");
        for(int i=0;i<tps/5;++i)Advance();
        Check(played.size()==1&&played[0].name.find("far_boom")!=std::string::npos&&played[0].pan>0.5f&&played[0].volume>0.05f&&played[0].volume<0.35f&&played[0].rate<44100.0f,
            "distant rumble arrives at the speed of sound, quiet and deeper, from the right");
        bodies[2]={Vector(-20,0,0),Vector(),Vector(),"vrv_wreck_ivtank"};Gone(2);
        bodies[3]={Vector(0,0,5000),Vector(),Vector(),"vrv_wreck_ivtank"};Gone(3);
        bodies[4]={Vector(-600,0,0),Vector(),Vector(),"ivtank"};Gone(4);
        world=1;bodies[5]={Vector(-600,0,0),Vector(),Vector(),"vrv_wreck_ivtank"};Gone(5);world=0;
        for(int i=0;i<4*tps;++i)Advance();
        Check(played.size()==1,"no wave for ends by the camera or unheard, live craft, or visual worlds");
        bodies[6]={Vector(-600,0,0),Vector(),Vector(),"vrv_wreck_ivtank"};Gone(6);
        for(int i=0;i<3*tps;++i)Advance();
        Check(played.size()==2&&played[1].pan< -0.5f&&played[1].name!=played[0].name,"a rumble on the left, the other recording");
    }
    {
        // The pressure wave: a craft killed 127 m ahead on the right, coming
        // at the camera at 42 m/s, is heard when its front arrives (0.37 s),
        // from the right, Doppler shifted up; it stays on its side when the
        // camera turns round. Fallback when classic passage is unprojected.
        Reset();played.clear();logs.clear();cameraPos=Vector(0,0,0);cameraDir=Vector(0,0,1);
        wreckFile=false;
        bodies[7]={Vector(90,0,90),Vector(-30,0,-30),Vector(),"ivtank"};
        Killed(7);
        for(int i=0;i<7;++i)Advance();
        Check(played.empty(),"the pressure wave waits for its front");
        for(int i=0;i<2;++i)Advance();
        Check(played.size()==1&&played[0].name.find("blast_wave")!=std::string::npos&&played[0].time>0.36f&&played[0].time<0.42f,
            "the pressure wave arrives at the speed of sound");
        Check(played[0].pan>0.35f&&played[0].volume>=0.12f&&played[0].volume<=0.32f,"the pressure wave comes from the right, under the explosion's own sound");
        Check(played[0].rate>36000.0f&&played[0].rate<44100.0f,"a source coming closer is heard higher, within the SDK's rates");
        Check(Logged("Wave: ivtank at 127 m right, heard 0.40 s later (sound 0.37 s), wave"),"VRV.log says where the wave came from and when");
        cameraDir=Vector(0,0,-1);Advance();
        Check(played[0].pan< -0.35f,"the wave stays on its side when the camera turns round");
        for(int i=0;i<2*tps;++i)Advance();
        const float pan=played[0].pan;cameraDir=Vector(0,0,1);Advance();
        Check(played[0].pan==pan,"a finished sound is no longer steered");
        wreckFile=true;
    }
    {
        // A camera flying at the explosion at 50 m/s meets the front sooner
        // (0.87 s for 343 m, not 1 s) and hears it higher.
        Reset();played.clear();cameraPos=Vector(0,0,0);cameraDir=Vector(0,0,1);
        bodies[8]={Vector(0,0,343),Vector(),Vector(),"vrv_wreck_ivtank"};
        Gone(8);
        for(int i=0;i<tps&&played.empty();++i) {cameraPos.z=50.0f*now;Advance();}
        Check(played.size()==1&&played[0].time>0.84f&&played[0].time<0.91f,"a camera flying at the explosion meets its front sooner");
        Check(played[0].rate>44000.0f,"and hears it higher (the rumble's rate held at the SDK's top)");
    }
    {
        // A destroyed building blows up as it is removed; a building removed
        // alive, one ObjectKilled already had, a pilot and a piece of scrap
        // (the game calls ObjectKilled for scrap picked up, T-517) add none.
        Reset();played.clear();cameraPos=Vector(0,0,0);cameraDir=Vector(0,0,1);
        deadHealth=true;
        bodies[9]={Vector(-150,0,0),Vector(),Vector(),"ibfact"};Gone(9);
        Check(bodies.empty(),"a building leaves no wreck");
        bodies[10]={Vector(150,0,0),Vector(),Vector(),"ibgtow"};SpawnClassicWreck(10);Gone(10);
        bodies[11]={Vector(0,0,150),Vector(),Vector(),"pilot"};Killed(11);
        bodies[13]={Vector(0,0,600),Vector(),Vector(),"npscrx"};Killed(13);
        const std::string longScrap="np"+std::string(61,'x');
        bodies[14]={Vector(0,0,700),Vector(),Vector(),longScrap};Killed(14);
        deadHealth=false;
        bodies[12]={Vector(0,0,-150),Vector(),Vector(),"ibcbun"};Gone(12);
        for(int i=0;i<2*tps;++i)Advance();
        Check(played.size()==1&&played[0].pan< -0.35f&&played[0].name.find("blast_wave")!=std::string::npos,"a destroyed building's wave, from the left, and nothing for scrap");
        Check(Logged("npscrx makes no explosion wave: CLASS_ID_SCRAP"),"VRV.log says once why scrap makes no wave");
        Check(Logged(longScrap.c_str()),"and a 63-letter kind's line is cut, not the end of the game");
    }
    {
        // A stationary death must still have the requested passing cue:
        // speed/pitch falls as its audible packet crosses a stationary camera.
        Reset();played.clear();cameraPos=Vector();cameraDir=Vector(0,0,1);rngCalls=0;
        bodies[20]={Vector(90,0,90),Vector(),Vector(),"ivtank"};Killed(20);
        for(int i=0;i<7;++i)Advance();
        Check(cues.empty(),"classic destruction cue waits for the actual sound front");
        for(int i=0;i<3;++i)Advance();
        Check(cues.size()==1,"stationary craft death plays the classic ordin_a cue once");
        const float startRate=cues[0].rate;
        Check(startRate>19000.0f&&startRate<=44100.0f,"classic cue starts faster and higher than its pitched base, within SetRate's 44100");
        Check(cues[0].pan>0.2f,"classic cue initially comes from the explosion side");
        // The engine clears a handle it is asked about when it answers "not
        // playing", and it can answer that in the frame right after a sound
        // starts. The cue must survive that one answer: when the engine's
        // clear reaches the handle we keep, SetRate stops arriving and the
        // cue freezes at its first rate instead of continuing to recede. Ask
        // the fixture's own record of the cue, not a fresh handle, or nothing
        // the engine does to the real one is visible here.
        const float beforeEarly=cues[0].rate;
        earlyAudioFalse=1;
        for(int i=0;i<8;++i)Advance();
        Check(cues[0].rate<beforeEarly-1500.0f,"one early not-playing answer does not drop the live classic cue: it keeps being re-steered");
        const float initialVolume=cues[0].volume;
        float minTailRate=1e9f,maxTailRate=0.0f,prevRate=0.0f;int dirSign=0,reversals=0;
        for(int i=0;i<24;++i) {
            Advance();
            if(i>=8) {
                const float r=cues[0].rate;
                if(r<minTailRate) minTailRate=r;
                if(r>maxTailRate) maxTailRate=r;
                if(prevRate>0.0f && fabsf(r-prevRate)>15.0f) {
                    const int s=(r>prevRate)?1:-1;
                    if(dirSign && s!=dirSign) ++reversals;
                    dirSign=s;
                }
                prevRate=r;
            }
        }
        Check(cues[0].rate<0.72f*startRate&&cues[0].rate>=9500.0f,"same stationary death cue recedes lower and slower without player movement");
        Check(maxTailRate-minTailRate>1200.0f&&reversals>=2,"recession tail keeps unclipped wah-wah pitch oscillation instead of clamping flat");
        Check(cues[0].volume<initialVolume,"receding packet fades with its physical distance and tail envelope");
        Check(cues[0].pan<0.0f,"packet crosses the listener instead of staying a fixed stereo sound");
        Check(rngCalls==0,"explosion wave and wah-wah signature never advance simulation RNG");
        const float oldPan=cues[0].pan;cameraDir=Vector(0,0,-1);Advance();
        Check(cues[0].pan*oldPan<0.0f,"classic packet remains in world space when camera turns");
        int active=cues[0].sound;
        Check(Load(true),"reload clears local sound state");
        Check(!IsAudioPlaying(active),"reload stops active destruction audio before dropping its handles");
    }
    {
        // End fade + clean voice release + per-explosion uniqueness (T-525):
        // each explosion receives its own pitch/wah signature, fades smoothly
        // at the end of passage, and stops its voice before lingering silent.
        Reset();played.clear();cues.clear();cameraPos=Vector();cameraDir=Vector(0,0,1);rngCalls=0;
        bodies[40]={Vector(60,0,60),Vector(),Vector(),"ivscout"};
        bodies[41]={Vector(-60,0,60),Vector(),Vector(),"ivscout"};
        Killed(40);Killed(41);
        for(int i=0;i<6;++i)Advance();
        Check(cues.size()==2&&cues[0].name!=cues[1].name,"two explosions at equal distance receive distinct projected aliases");
        Check(fabsf(cues[0].rate-cues[1].rate)>150.0f,"each explosion has its own unique pitch signature");
        float diffSum=0.0f,fadePeak=0.0f,lastVol=1.0f;
        for(int i=0;i<24;++i) {
            Advance();
            diffSum+=fabsf(cues[0].rate-cues[1].rate);
            if(i==20) fadePeak=cues[0].volume;
        }
        Check(diffSum/24.0f>300.0f,"unique wah-wah frequencies and phases keep concurrent explosions distinct over time");
        lastVol=fadePeak;
        for(int i=0;i<20;++i) Advance();
        int h0=cues[0].sound,h1=cues[1].sound;
        Check(fadePeak>0.02f&&cues[0].volume==0.0f&&!IsAudioPlaying(h0)&&!IsAudioPlaying(h1),
            "smooth end fade brings volume cleanly to zero and stops finished cue handles");
        Check(rngCalls==0,"concurrent unique explosions remain lockstep-safe with zero RNG calls");
    }
    {
        Reset();played.clear();cameraPos=Vector();cameraDir=Vector(0,0,1);
        bodies[21]={Vector(0,0,20),Vector(),Vector(),"ivtank"};Killed(21);
        for(int i=0;i<4;++i)Advance();
        Check(cues.size()==1&&played.empty(),"near death gets classic passage without adding a distant pressure/rumble layer");
        bodies[22]={Vector(0,0,100),Vector(),Vector(),"npscrx"};Killed(22);
        bodies[23]={Vector(0,0,100),Vector(),Vector(),"pilot"};Killed(23);
        world=1;bodies[24]={Vector(0,0,100),Vector(),Vector(),"ivtank"};Killed(24);world=0;
        for(int i=0;i<tps;++i)Advance();
        Check(cues.size()==1,"scrap pickup, pilots and visual worlds create no classic destruction cue");
        Reset();played.clear();logs.clear();wreckFile=false;
        bodies[25]={Vector(0,0,100),Vector(),Vector(),"ivtank"};Killed(25);
        for(int i=0;i<tps;++i)Advance();
        wreckFile=true;
        Check(cues.empty()&&!played.empty(),"without the projected copy the cue is skipped and the pressure wave still plays");
        Check(Logged("Blast passage: no vrv_classic_pass.wav"),"VRV.log says why there is no passing cue");
    }
    {
        // Stacking: simultaneous destruction of multiple craft produces stacked
        // classic passing cues on distinct free aliases without cutting off active voices (T-521/T-525).
        Reset();played.clear();cues.clear();cameraPos=Vector();cameraDir=Vector(0,0,1);
        for(int k=0;k<8;++k) {
            const float ang=0.785398f*static_cast<float>(k);
            bodies[30+k]={Vector(70.0f*cosf(ang),0,70.0f*sinf(ang)),Vector(),Vector(),"ivtank"};
            Killed(30+k);
        }
        for(int i=0;i<7;++i)Advance();
        Check(cues.size()==8,"simultaneous craft deaths stack all 8 classic cues without dropping");
        std::set<std::string> usedAliases;int liveCount=0;
        for(size_t k=0;k<cues.size();++k) {
            usedAliases.insert(cues[k].name);
            int probe=cues[k].sound;
            if(IsAudioPlaying(probe)) ++liveCount;
        }
        Check(usedAliases.size()==8&&liveCount==8,"all stacked explosions play concurrently on distinct projected aliases");
        // First explosion only: craft death plays the classic cue, while the
        // wreck's subsequent end creates no passing cue (T-522).
        bodies[39]={Vector(0,0,50),Vector(),Vector(),"vrv_wreck_ivtank"};
        Gone(39);
        for(int i=0;i<7;++i)Advance();
        Check(cues.size()==8,"classic wreck gone creates no classic cue (first explosion only)");
    }
    {
        // The copy of the installed sound: BZ2 1.x's 8-bit 11025 Hz and BZCC's
        // 16-bit 44100 Hz files both become 16-bit mono at kCLASSIC_RATE.
        using vrv::wave::PassageWav;
        const auto wav=[](unsigned format,unsigned channels,unsigned rate,unsigned bits,const std::string& data,unsigned declared) {
            std::string out="RIFF....WAVE";
            const auto put=[&out](unsigned v,int n) {for(int i=0;i<n;++i) out+=static_cast<char>((v>>(8*i))&0xff);};
            out+="LIST";put(4,4);out+="INFO";
            out+="fmt ";put(16,4);put(format,2);put(channels,2);put(rate,4);put(rate*channels*bits/8,4);put(channels*bits/8,2);put(bits,2);
            out+="data";put(declared,4);out+=data;
            return out;
        };
        const auto u32=[](const std::string& s,size_t at) {unsigned v=0;for(int i=0;i<4;++i) v|=static_cast<unsigned>(static_cast<unsigned char>(s[at+i]))<<(8*i);return v;};
        const auto s16=[](const std::string& s,size_t at) {return static_cast<short>(static_cast<unsigned char>(s[at])|(static_cast<unsigned char>(s[at+1])<<8));};
        std::string old8;for(int i=0;i<1000;++i) old8+=static_cast<char>(i%2?228:28);
        const auto low=PassageWav(wav(1,1,11025,8,old8,1000));
        Check(low.size()==44+4000&&low.compare(0,4,"RIFF")==0&&low.compare(36,4,"data")==0,"BZ2 1.x 8-bit 11025 Hz source doubles to 2000 frames");
        Check(u32(low,24)==22050&&u32(low,40)==4000&&u32(low,4)==low.size()-8,"its header says 16-bit mono at kCLASSIC_RATE");
        Check(s16(low,44)==-25600&&s16(low,46)==0&&s16(low,48)==25600,"8-bit samples centre on 128 and are interpolated");
        std::string cc16;for(int i=0;i<1000;++i) {const short l=static_cast<short>(i%2?1000:3000),r=static_cast<short>(-l);
            cc16+=static_cast<char>(l&0xff);cc16+=static_cast<char>((l>>8)&0xff);cc16+=static_cast<char>(r&0xff);cc16+=static_cast<char>((r>>8)&0xff);}
        const auto both=PassageWav(wav(1,2,44100,16,cc16,4000));
        Check(both.size()==44+1000&&s16(both,44)==0,"BZCC's 44100 Hz halves; stereo channels fold to mono");
        std::string mono16;for(int i=0;i<1000;++i) {const short v=static_cast<short>(i%2?1000:3000);mono16+=static_cast<char>(v&0xff);mono16+=static_cast<char>((v>>8)&0xff);}
        const auto half=PassageWav(wav(1,1,44100,16,mono16,2000));
        Check(half.size()==44+1000&&s16(half,44)==2000&&s16(half,1042)==2000,"going down averages each pair of the source");
        Check(PassageWav(wav(1,1,44100,16,mono16,99999)).size()==44+1000,"a data size past the file's end is cut to what is there");
        Check(PassageWav(wav(2,1,22050,4,mono16,2000)).empty(),"a compressed (ADPCM) source makes no copy");
        Check(PassageWav(wav(1,1,44100,24,mono16,2000)).empty(),"24-bit source makes no copy");
        Check(PassageWav(wav(1,1,44100,16,"",0)).empty()&&PassageWav("").empty()&&PassageWav("RIFF\x10\0\0\0WAVEfmt ").empty(),
            "an empty, missing or cut file makes no copy");
        std::string fullSec;fullSec.reserve(44100);
        for(int i=0;i<22050;++i) {const short v=4000;fullSec+=static_cast<char>(v&0xff);fullSec+=static_cast<char>((v>>8)&0xff);}
        const auto faded=PassageWav(wav(1,1,22050,16,fullSec,44100));
        Check(faded.size()==44+44100&&s16(faded,44)==0&&s16(faded,44+2000)==4000&&s16(faded,44+40000)<3500&&s16(faded,44+44098)==0,
            "full-length passage WAV bakes click-free attack and smooth cosine tail fade to zero");
        static std::string installed;static std::string asked;
        const auto read=[](const std::string& name) {asked=name;return installed;};
        std::map<std::string,std::string> files;installed=wav(1,1,44100,16,mono16,2000);logs.clear();
        Check(ProjectClassicPassage(files,read)&&asked=="ordin_a.wav"&&files.count("vrv_classic_pass.wav")&&files.count("vrv_classic_pass_23.wav")&&files["vrv_classic_pass.wav"]==half,
            "the runtime projection reads the installed ordin_a.wav and adds its copy and 24 polyphonic aliases");
        Check(Logged("Native classic passage: ordin_a.wav 2056 bytes -> vrv_classic_pass.wav 1044 bytes at 22050 Hz"),"VRV.log says what it made");
        files.clear();installed.clear();
        Check(!ProjectClassicPassage(files,read)&&files.empty(),"no installed sound, no copy and the projection goes on");
    }
    // An empty MPI world must not enumerate every object every turn. New
    // wrecks get physics on the next update through AddObject notification.
    Reset();
    bodies[1]={Vector(60,8,0),Vector(),Vector(),"ivtank"}; // aside: not touching the wreck below (T-835)
    for(int i=0;i<tps*3;++i) Advance();
    Check(fullScans==3,"empty-world wreck reconciliation scans once per second, including first load");
    bodies[2]={Vector(0,8,0),Vector(),Vector(),"vrv_wreck_ivtank"};
    NoteClassicWreckAdded(2);
    const float firstWreckVy=bodies[2].v.y;
    Advance();
    Check(bodies[2].v.y<firstWreckVy,"AddObject wreck moves on its first turn without a world scan");
    Check(fullScans==4,"event-registered wreck needs only the scheduled full scan");
    NoteClassicWreckGone(2);bodies.erase(2);
    for(int i=0;i<tps;++i) Advance();
    Check(fullScans==5,"deleted wreck stays out of the fast path");
    {
        // Live Doppler tuning and 3D terrain reflection voice:
        Reset();played.clear();cues.clear();cameraPos=Vector(0,10,0);cameraDir=Vector(0,0,1);slope=0.25f;
        SetExplosionWaveTuning(1.25f,1.10f,1.20f,1.15f,1.0f);
        bodies[50]={Vector(80,15,80),Vector(),Vector(),"ivtank"};Killed(50);
        for(int i=0;i<12;++i) Advance();
        Check(cues.size()==2&&cues[0].name!=cues[1].name,"terrain reflection spawns a delayed secondary stereo voice on a free slot");
        Check(cues[0].pan*cues[1].pan<0.0f&&cues[1].rate<cues[0].rate&&cues[1].volume<cues[0].volume,
            "terrain reflection voice sweeps opposite/wider stereo field with deeper low-pass pitch");
        for(int i=0;i<45;++i) Advance();
        int h0=cues[0].sound,h1=cues[1].sound;
        Check(!IsAudioPlaying(h0)&&!IsAudioPlaying(h1),"both primary and terrain reflection voices fade and release cleanly");
    }
    {
        // T-835: units knock wrecks about like balls and never feel them.
        // A wreck at rest on flat ground; a tank drives into it at 15 m/s.
        auto Knock=[](const char* unit,Vector at,Vector speed,int turns,Handle wreck,Handle mover) {
            Reset();
            bodies[wreck]={Vector(0,1,0),Vector(),Vector(),"vrv_wreck_ivtank"};
            bodies[mover]={at,speed,Vector(),unit};
            NoteClassicWreckAdded(wreck);
            for(int i=0;i<turns;++i) Advance();
        };
        Knock("ivtank",Vector(-6,1,0),Vector(15,0,0),20,1,2);
        Check(bodies[1].v.x>10.0f,"a tank driving into a wreck knocks it away faster than a push");
        Check(bodies[1].p.x>bodies[2].p.x+2.0f,"the wreck is ahead of the tank, not under or through it");
        Check(bodies[2].v.x==15.0f&&bodies[2].v.y==0.0f&&bodies[2].v.z==0.0f&&bodies[2].w.x==0.0f&&bodies[2].w.y==0.0f&&bodies[2].w.z==0.0f,
            "the tank keeps its own speed and spin: a wreck weighs nothing to it");
        Check(bodies[1].p.y>=0.99f,"the knocked wreck stays out of the ground");
        const float tankHit=bodies[1].v.x;
        Knock("pilot",Vector(-2.6f,0,0),Vector(2,0,0),20,1,2);
        Check(bodies[1].v.x>0.5f&&bodies[1].v.x<tankHit,"a walking pilot nudges it, more gently than a tank");
        Check(bodies[2].v.x==2.0f,"the pilot walks on at his own pace");
        Knock("ivtank",Vector(-30,1,0),Vector(0,0,0),10,1,2);
        Check(fabsf(bodies[1].v.x)<0.001f&&fabsf(bodies[1].p.x)<0.001f,"a unit that does not touch it leaves it where it lies");
        Reset();deadHealth=true;
        bodies[1]={Vector(0,1,0),Vector(),Vector(),"vrv_wreck_ivtank"};bodies[2]={Vector(-6,1,0),Vector(15,0,0),Vector(),"ivtank"};
        NoteClassicWreckAdded(1);
        for(int i=0;i<20;++i) Advance();
        Check(fabsf(bodies[1].v.x)<0.001f,"a dead craft pushes nothing");
        // Two tanks hit it in the same turn: the same result whatever the
        // handles (they differ after a network join), nearest first.
        auto Pair=[](Handle a,Handle b) {
            Reset();
            bodies[1]={Vector(0,1,0),Vector(),Vector(),"vrv_wreck_ivtank"};
            bodies[a]={Vector(-5,1,0.5f),Vector(15,0,0),Vector(),"ivtank"};
            bodies[b]={Vector(5.5f,1,-0.5f),Vector(-12,0,0),Vector(),"ivtank"};
            NoteClassicWreckAdded(1);
            for(int i=0;i<12;++i) Advance();
            return bodies[1];
        };
        const Body one=Pair(7,9),two=Pair(9,7);
        Check(one.v.x==two.v.x&&one.v.y==two.v.y&&one.v.z==two.v.z&&one.w.x==two.w.x&&one.w.y==two.w.y&&one.w.z==two.w.z&&one.p.x==two.p.x,
            "two units knock it the same way whatever their handle values");
        Check(fullScans==1,"knocking needs no world scan of its own");
    }
    {
        // T-841: a knock never catapults a wreck into the air. The owner saw
        // wrecks thrown up "like Skyrim trolls": fast rams, a pitched or
        // turning hull and a unit sat in a wreck. Worst flight over 2 s.
        using vrv::wreck::kBUMP_SPEED_MAX;using vrv::wreck::kBUMP_SPIN_MAX;
        using vrv::wreck::kBUMP_RISE_MAX;using vrv::wreck::kBUMP_CLIMB_MAX;
        struct Flight { float up, speed, height, spin; };
        auto Ram=[](const char* unit,Vector at,Vector speed,Vector spin,Matrix pose,int turns) {
            Reset();
            bodies[1]={Vector(0,1,0),Vector(),Vector(),"vrv_wreck_ivtank"};
            bodies[2]={at,speed,spin,unit};bodies[2].pose=pose;
            NoteClassicWreckAdded(1);
            Flight worst={0,0,0,0};
            for(int i=0;i<turns;++i) {
                Advance();
                const Body& w=bodies[1];
                worst.up=fmaxf(worst.up,w.v.y);
                worst.speed=fmaxf(worst.speed,sqrtf(w.v.x*w.v.x+w.v.y*w.v.y+w.v.z*w.v.z));
                worst.height=fmaxf(worst.height,w.p.y);
                worst.spin=fmaxf(worst.spin,sqrtf(w.w.x*w.w.x+w.w.y*w.w.y+w.w.z*w.w.z));
            }
            return worst;
        };
        const Matrix level;
        // A boosted craft at 40 m/s straight into it.
        // Before T-841 (same cases): 29 m high, 69 m/s; 53 m; 15 m; 69 m high, 47 m/s up.
        // The wreck rests with its centre 1 m up; a 1.5 m hop is a knock, not a launch.
        Flight f=Ram("ivtank",Vector(-8,1,0),Vector(40,0,0),Vector(),level,40);
        Check(f.speed>10.0f,"a 40 m/s ram still knocks the wreck away");
        Check(f.up<6.0f&&f.height<2.5f,"a 40 m/s ram knocks the wreck along the ground, not into the air");
        Check(f.speed<=kBUMP_SPEED_MAX+0.5f,"a 40 m/s ram throws the wreck no faster than a knock may");
        // A hull pitched up 25 degrees (a hover climbing a rise), climbing 8 m/s and level.
        const float c=cosf(0.436f),s=sinf(0.436f);
        const Matrix pitched(Vector(c,s,0),Vector(-s,c,0),Vector(0,0,1),Vector());
        f=Ram("ivtank",Vector(-8,-0.5f,0),Vector(36,8,0),Vector(),pitched,40);
        Check(f.speed>1.0f,"the climbing hull does hit the wreck");
        Check(f.up<kBUMP_CLIMB_MAX+kBUMP_RISE_MAX+0.5f,"a climbing hull lifts the wreck at most as a knock may");
        f=Ram("ivtank",Vector(-8,1.5f,0),Vector(36,0,0),Vector(),pitched,40);
        Check(f.up<9.0f&&f.height<3.5f,"a pitched hull driving level does not scoop the wreck into the air");
        // A jetting unit under it, climbing at 25 m/s: it pops off, it does not ride up.
        f=Ram("ivtank",Vector(0,1,0),Vector(0,25,0),Vector(),level,40);
        Check(f.speed>1.0f,"the jetting unit does hit the wreck");
        Check(f.height<4.0f,"a jetting unit does not carry the wreck into the air");
        // A hull turning on the spot at 3 rad/s beside it: the far end sweeps fast.
        f=Ram("ivtank",Vector(-3,1,0),Vector(),Vector(0,3,0),level,40);
        Check(f.speed<=kBUMP_SPEED_MAX+0.5f&&f.up<4.0f,"a hull turning on the spot swats it, not launches it");
        Check(f.spin<=kBUMP_SPIN_MAX+0.5f,"a knock spins the wreck no faster than a knock may");
        // A unit sat in the wreck (made inside it): pushed out, at most onto the
        // unit's roof (unit top 2.35 m, wreck half height 1 m), not fired out.
        f=Ram("ivtank",Vector(0.5f,1.2f,0.3f),Vector(),Vector(),level,40);
        Check(f.up<4.0f&&f.height<4.2f,"a unit inside a wreck pushes it out, not up into the air");
    }
    printf("PASS: %d wreck flight, bounce, roll and reload checks\n",checks);
}
