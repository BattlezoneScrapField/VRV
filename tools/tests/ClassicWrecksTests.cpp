#include "ClassicWrecks.h"
#include "DeathRagdoll.h"
#include "FrameGuard.h"
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <optional>
#include <string>
#include <type_traits>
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
template<class Walker>
static void ApplyWalkerGround(Walker& walker,float clearance,const Matrix* pose,Vector support) {
    // Keep the same terrain fixture usable with older physics subjects.
    if constexpr(std::is_invocable_v<decltype(&Walker::GroundContact),Walker&,float,const Matrix*,Vector>)
        walker.GroundContact(clearance,pose,support);
    else
        walker.GroundContact(clearance);
}
template<class Solver>
static bool StartWalkerBody(Solver& walker,const std::vector<Matrix>& pose,const std::vector<int>& parents,
    const std::vector<vrv::ragdoll::JointRole>& roles,Vector center) {
    // Keep the exact regression oracle usable with the pre-fix solver. The
    // detection is an unevaluated call: is_invocable ignores defaulted
    // trailing parameters, so a longer signature would silently fall back.
    using Weighted=decltype(std::declval<Solver&>().Start(std::declval<const std::vector<Matrix>&>(),
        std::declval<const std::vector<int>&>(),std::declval<Vector>(),std::declval<Vector>(),true,0.0f,
        std::declval<const std::vector<vrv::ragdoll::JointRole>&>(),std::declval<std::optional<Vector>>()));
    if constexpr(std::is_same_v<Weighted,bool>)
        return walker.Start(pose,parents,Vector(0,0,0),Vector(0,0,-0.4f),true,0,roles,center);
    else
        return walker.Start(pose,parents,Vector(0,0,0),Vector(0,0,-0.4f),true,0,roles);
}
template<class Walker>
static auto ApplyWalkerFootLoad(Walker& walker, const Matrix* pose, unsigned foot, int)
    -> decltype(walker.GroundContacts(std::array<typename Walker::Contact, vrv::ragdoll::Body::MaxJoints>{}, pose, foot), void()) {
    std::array<typename Walker::Contact, vrv::ragdoll::Body::MaxJoints> contacts;
    contacts[foot] = {0, pose[foot].posit};
    walker.GroundContacts(contacts, pose, foot);
}
template<class Walker>
static void ApplyWalkerFootLoad(Walker&, const Matrix*, unsigned, long) {}
template<class Walker>
static float LegSag(Walker& walker,size_t index) {
    // Keep the same terrain fixture usable with older physics subjects.
    if constexpr(std::is_invocable_v<decltype(&Walker::LegSag),Walker&,size_t>)
        return walker.LegSag(index);
    else
        return 0.0f;
}
template<class Walker>
static void SetWalkerNormal(Walker& walker,Vector normal) {
    // Keep the same terrain fixture usable with older physics subjects.
    if constexpr(std::is_invocable_v<decltype(&Walker::GroundNormal),Walker&,Vector>)
        walker.GroundNormal(normal);
}
int GetCurWorld() {return world;}
float GetTime() {return now;}
void EnableHighTPS(int& rate) {rate=tps;}
void WantBotKillMessages() {}
static void PrepareNativeJetAttachment() {}
static void PrepareHostPolicy() {}
static void PrepareClassicWreckCrash() {}
static void PrepareChunkBounce() {}
static void PrepareNativeWorldMotion() {}
static void PrepareNativeGroupCapacity() {}
static void PrepareNativeBuildQueue() {}
static void PrepareDyndataGuard() {}
static void PreparePilotFallingPhysics() {}
static bool PreparePilotSteering() {return true;}
static void PrepareLaserRocket() {}
static void PrepareCrosshairSharp() {}
static void PrepareRuntimeBoost() {}
static void PrepareRenderStores() {} // T-1089 render-store patch: own RenderStoresTests
static void PrepareMeshBuildGuard() {} // T-1101 mesh build guard: own EngineMeshBuildGuardTests
static void PrepareMapRoutes() {}
static void PrepareTurretTarget() {}
static void PrepareRigApproach() {}
static void PrepareNativeCommands() {}
static void PrepareNativeCommandMarker() {}
static void PrepareNativeOrderStream() {}
// Reference tracing is independently executed in ObjectTraceTests.
namespace vrv { namespace objects { inline void Initialize() {} } }
// The opt-in checksum hooks have their own executed ChecksumTraceTests.
namespace vrv { namespace checksum { inline void Initialize(bool=false) {} } }
// Satellite RTS hooks are tested in SatelliteRtsTests.
namespace vrv { namespace satrts { inline bool InstallHooks() { return true; } inline void InvalidateRouteCache() {} inline void InvalidateRouteRegion(float, float, float, bool=false) {} } }
namespace vrv { namespace worldindex { inline void Arm(bool) {} inline void SetActiveWorld(int) {} inline void BeginTurn(int) {} inline void OnObjectAdded(int) {} inline void OnObjectDeleted(int) {} inline void InvalidateAll() {} } }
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
void VrvLogSetAsync(bool) {}
static void LogModuleProvenance() {}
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
        Check(BoneRole("hip",false)==JointRole::Core && BoneRole("torso",false)==JointRole::Brace &&
            BoneRole("lthigh",false)==JointRole::Limb && BoneRole("rnkle",false)==JointRole::Hinge &&
            BoneRole("lwrist",false)==JointRole::End && BoneRole("lowerarm",false)==JointRole::Attachment &&
            BoneRole("jnt23_1",false)==JointRole::Limb && BoneRole("jnt19_1",false)==JointRole::Limb &&
            BoneRole("jnt23_2",false)==JointRole::Elbow && BoneRole("jnt19_2",false)==JointRole::Elbow,
            "pilot bones keep their joint roles including Hadean Maya upper arms");
        Check(BoneRole("main_body",true)==JointRole::Core && BoneRole("lquad",true)==JointRole::Limb &&
            BoneRole("rcalf",true)==JointRole::Hinge && BoneRole("rfoot",true)==JointRole::End &&
            BoneRole("leg_l_tip",true)==JointRole::End && BoneRole("lquad",false)==JointRole::Attachment,
            "walker bones keep their joint roles");
        Check(BoneRole("leg_l",true)==JointRole::Limb && BoneRole("thigh_r",true)==JointRole::Limb &&
            BoneRole("knee_l",true)==JointRole::Hinge && BoneRole("ankle_r",true)!=JointRole::Attachment &&
            BoneRole("ankle_r",true)!=JointRole::Hinge &&
            BoneRole("foot_r",true)==JointRole::End && BoneRole("hindleg_btm_tip",true)==JointRole::End,
            "construction rigs and Scion hind legs map to their actual joints");
        Check(BoneRole("mainbody",true)==JointRole::Core && BoneRole("flleg_inner",true)==JointRole::Limb &&
            BoneRole("rrleg_middle",true)==JointRole::Hinge && BoneRole("rrleg_outer",true)==JointRole::End &&
            BoneRole("lthigh",true)==JointRole::Limb && BoneRole("rknee1",true)==JointRole::Hinge &&
            BoneRole("lankle",true)==BoneRole("ankle_r",true) &&
            BoneRole("jnt4_1",true)==JointRole::Limb && BoneRole("jnt4_2",true)==JointRole::Hinge &&
            BoneRole("eff4",true)==JointRole::End && BoneRole("jnt3_1",true)==JointRole::Arm &&
            BoneRole("piston_thigh_1_r",true)==JointRole::Attachment,
            "additional factions fold their legs without treating arms or pistons as hips");
    }
    {
        // T-960: the full walker rig, as production ships it.
        std::vector<Matrix> walker(7, vrv::wreck::Identity());
        walker[0].posit=Vector(0,4.05f,0);
        walker[1].posit=Vector(0.55f,3.45f,0);
        walker[2].posit=Vector(-0.55f,3.45f,0);
        walker[3].posit=Vector(0.62f,2.4f,0);
        walker[4].posit=Vector(-0.62f,2.4f,0);
        walker[5].posit=Vector(0.66f,1.5f,0.1f);
        walker[6].posit=Vector(-0.66f,1.5f,0.1f);
        const std::vector<int> walkerParents{-1,0,0,1,2,3,4};
        const std::vector<vrv::ragdoll::JointRole> walkerRoles{vrv::ragdoll::JointRole::Core,
            vrv::ragdoll::JointRole::Limb,vrv::ragdoll::JointRole::Limb,vrv::ragdoll::JointRole::Hinge,
            vrv::ragdoll::JointRole::Hinge,vrv::ragdoll::JointRole::End,vrv::ragdoll::JointRole::End};
        const std::vector<vrv::ragdoll::JointRole> noCore(7,vrv::ragdoll::JointRole::Hinge);
        const auto floor=[](float,float){return 0.0f;};
        vrv::ragdoll::Body chassis;
        Check(chassis.Start(walker,walkerParents,Vector(2,0,0),Vector(0,0,0),true,0,walkerRoles),
            "walker rig accepts the role-tagged joint hierarchy");
        vrv::ragdoll::Body rejected;
        Check(!rejected.Start(walker,walkerParents,Vector(0,0,0),Vector(0,0,0),true,0,noCore),
            "a walker rig without a Core joint is refused and keeps stock rendering");
        const float walkerApex=walker[0].posit.y+0.6f;
        for(int frame=1;frame<=300;++frame) {
            chassis.Advance(static_cast<float>(frame)/120.0f,12.5f,floor);
            for(size_t i=0;i<walker.size();++i)
                Check(chassis.Pose(i).posit.y<walkerApex,"no walker part jumps above its fall at any frame");
        }
        for(size_t i=0;i<walker.size();++i) {
            const Matrix current=chassis.Pose(i);
            Check(vrv::ragdoll::Finite(current.posit) && current.posit.y>=0.4f,"every walker joint stays above its contact radius");
            if(walkerParents[i]<0) continue;
            const auto parent=static_cast<size_t>(walkerParents[i]);
            const float jointSpan=vrv::ragdoll::Length(vrv::ragdoll::Sub(current.posit,chassis.Pose(parent).posit));
            Check(std::fabs(jointSpan-vrv::ragdoll::Length(vrv::ragdoll::Sub(walker[i].posit,walker[parent].posit)))<0.08f,"walker link preserves limb length");
        }
        Check(chassis.Pose(0).posit.y<3.4f,"walker core settles after ground contact");
        vrv::ragdoll::Body articulated;
        // SRC-843: MSVC's is_invocable misreports this member pointer, so the
        // weighted-center call is detected by an unevaluated call expression.
        Check(StartWalkerBody(articulated,walker,walkerParents,walkerRoles,Vector(0,4.45f,0)),
            "the weighted walker starts from a chassis center offset from its draw pivot");
        Check(vrv::ragdoll::Length(vrv::ragdoll::Sub(articulated.Pose(0).posit,walker[0].posit)) < 0.001f,
            "changing the simulated center does not move the drawn rig at death");
        const auto uneven=[](float x,float){return 0.5f*x;};
        const auto localFoot=[](Matrix foot,Matrix hull){return vrv::ragdoll::ParentLocal(foot,hull).posit;};
        float independentMotion=0;
        for(int frame=1;frame<=300;++frame) {
            articulated.Advance(static_cast<float>(frame)/120.0f,12.5f,uneven);
            const auto hull=articulated.Pose(0);
            const float first=vrv::ragdoll::Length(vrv::ragdoll::Sub(localFoot(articulated.Pose(5),hull),localFoot(walker[5],walker[0])));
            const float second=vrv::ragdoll::Length(vrv::ragdoll::Sub(localFoot(articulated.Pose(6),hull),localFoot(walker[6],walker[0])));
            independentMotion=(std::max)(independentMotion,std::fabs(first-second));
        }
        Check(independentMotion>0.18f,"uneven ground moves the walker's legs independently of each other and the chassis");
        for(size_t i=1;i<walker.size();++i) {
            const auto parent=static_cast<size_t>(walkerParents[i]);
            const float actual=vrv::ragdoll::Length(vrv::ragdoll::Sub(articulated.Pose(i).posit,articulated.Pose(parent).posit));
            const float original=vrv::ragdoll::Length(vrv::ragdoll::Sub(walker[i].posit,walker[parent].posit));
            if(std::fabs(actual-original)>=0.002f) {
                fprintf(stderr,"bone %zu drift %.4f actual %.4f original %.4f\n",i,std::fabs(actual-original),actual,original);
                for(size_t k=0;k<walker.size();++k) {
                    const Matrix p=articulated.Pose(k);
                    fprintf(stderr,"  %zu pos %.3f %.3f %.3f floor %.3f\n",k,p.posit.x,p.posit.y,p.posit.z,uneven(p.posit.x,p.posit.z));
                }
            }
            Check(std::fabs(actual-original)<0.002f,"weighted walker renders without stretching any native bone link");
        }
        // SRC-843: a corpse can die wedged half under the ground (steep
        // gulley, crater lip): the same CONSISTENT rig, merely sunk below the
        // floor -- links and knee limits stay honest, only the terrain cuts
        // through the legs. Climbing back out must never become a jump.
        std::vector<Matrix> buried(walker);
        for(size_t i=0;i<buried.size();++i) buried[i].posit.y-=0.8f;
        vrv::ragdoll::Body sinker;
        Check(sinker.Start(buried,walkerParents,Vector(0,0,0),Vector(0,0,0),true,0,walkerRoles),
            "a slope-buried walker rig is still accepted");
        for(int frame=1;frame<=240;++frame) {
            sinker.Advance(static_cast<float>(frame)/120.0f,12.5f,floor);
            for(size_t i=0;i<buried.size();++i)
                Check(sinker.Pose(i).posit.y<buried[0].posit.y+1.0f,"a buried walker digs out without jumping");
        }
        for(size_t i=0;i<buried.size();++i)
            Check(sinker.Pose(i).posit.y>=0.2f,"the dug-out walker rests on the terrain");
        vrv::ragdoll::WalkerFall fall;
        Check(fall.Start(walker,walkerParents,walkerRoles,Vector(3,1,0),Vector(0,0,-1),0),
            "mechanical walker fall starts");
        // Drive the ground the way the host does: the lowest joint point
        // against a flat floor lifts the chassis, and a touch reports rest.
        const auto drive=[&](vrv::ragdoll::WalkerFall& driven){
            Matrix drove[7];
            driven.Solve(walkerParents,drove);
            Vector support=drove[0].posit;
            for(size_t i=1;i<walker.size();++i)
                if(drove[i].posit.y<support.y) support=drove[i].posit;
            ApplyWalkerGround(driven,-support.y,drove,support);
        };
        Matrix upright[7];
        fall.Solve(walkerParents,upright);
        Check(upright[0].up.y>0.999f && std::fabs(upright[3].up.y-1.0f)<0.001f,
            "a just-started walker fall keeps the native rig pose");
        for(int frame=1;frame<=240;++frame) {
            fall.Advance(static_cast<float>(frame)/120.0f,12.5f);
            drive(fall);
        }
        Matrix tipped[7];
        fall.Solve(walkerParents,tipped);
        for(size_t i=0;i<walker.size();++i) Check(vrv::ragdoll::Finite(tipped[i].posit),"the rolling walker stays finite");
        Check(tipped[0].up.y<0.999f && tipped[0].posit.x>1.0f && tipped[0].posit.y<4.0f,
            "the mechanical walker falls over and keeps its slide");
        Check(vrv::ragdoll::Finite(tipped[3].up) && vrv::wreck::Dot(tipped[3].up,tipped[0].up)<0.999f,
            "walker knees fold while the chassis rolls");
        fall.Impulse(Vector(1,1,0),4,8);
        for(int frame=241;frame<=600;++frame) {
            fall.Advance(static_cast<float>(frame)/120.0f,12.5f);
            drive(fall);
        }
        Matrix shoved[7];
        fall.Solve(walkerParents,shoved);
        Check(vrv::ragdoll::Finite(shoved[0].posit) && shoved[0].up.y>=-0.1f && shoved[0].up.y<=1.0f,
            "a blasted walker keeps a valid chassis orientation");
        // The same knee should bend differently as the terrain shifts the
        // load from one foot to the other, independent of the fall side.
        const auto kneeUnderLoad = [&](unsigned foot) {
            vrv::ragdoll::WalkerFall loaded;
            Check(loaded.Start(walker, walkerParents, walkerRoles, Vector(0,0,0), Vector(0,0,-1), 0),
                "walker with an uneven foot contact starts");
            Matrix pose[7];
            for(int frame=0; frame<=40; ++frame) {
                loaded.Advance(static_cast<float>(frame)/120.0f, 12.5f);
                loaded.Solve(walkerParents, pose);
                ApplyWalkerFootLoad(loaded, pose, foot, 0);
                ApplyWalkerGround(loaded, 0, pose, pose[foot].posit);
            }
            return vrv::ragdoll::ParentLocal(pose[3], pose[1]).up;
        };
        Check(vrv::ragdoll::Length(vrv::ragdoll::Sub(kneeUnderLoad(5), kneeUnderLoad(6))) > 0.2f,
            "a planted walker knee gives way independently of the unloaded knee");
    }
    {
        // SRC-843: a corpse must fall asleep, not jump apart.
        std::vector<Matrix> rig(10, vrv::wreck::Identity());
        rig[0].posit=Vector(0,2.4f,0);
        rig[1].posit=Vector(0,2.9f,0);
        rig[2].posit=Vector(0.25f,2.0f,0);
        rig[3].posit=Vector(0.3f,0.35f,0);
        rig[4].posit=Vector(-0.25f,2.0f,0);
        rig[5].posit=Vector(-0.3f,0.35f,0.1f);
        rig[6].posit=Vector(0.4f,2.5f,0);
        rig[7].posit=Vector(0.5f,1.8f,0.2f);
        rig[8].posit=Vector(-0.4f,2.5f,0);
        rig[9].posit=Vector(-0.5f,1.8f,0.2f);
        const std::vector<int> rigParents{-1,0,1,2,1,4,1,6,1,8};
        const std::vector<vrv::ragdoll::JointRole> rigRoles{vrv::ragdoll::JointRole::Core,
            vrv::ragdoll::JointRole::Brace,vrv::ragdoll::JointRole::Limb,vrv::ragdoll::JointRole::End,
            vrv::ragdoll::JointRole::Limb,vrv::ragdoll::JointRole::End,vrv::ragdoll::JointRole::Limb,
            vrv::ragdoll::JointRole::End,vrv::ragdoll::JointRole::Limb,vrv::ragdoll::JointRole::End};
        const auto floor=[](float,float){return 0.0f;};
        vrv::ragdoll::Body body;
        Check(body.Start(rig,rigParents,Vector(1.5f,0,0.5f),Vector(0,0,0.4f),false,0,rigRoles),
            "pilot corpse starts from a seated rig");
        const float apex=rig[0].posit.y+0.5f;
        for(int frame=1;frame<=720;++frame) {
            body.Advance(static_cast<float>(frame)/120.0f,12.5f,floor);
            bool jumped=false;
            for(size_t i=0;i<rig.size();++i) {
                const Matrix current=body.Pose(i);
                if(current.posit.y>apex) jumped=true;
                const float spread=vrv::ragdoll::Length(vrv::ragdoll::Sub(current.posit,body.Pose(0).posit));
                const float reach=vrv::ragdoll::Length(vrv::ragdoll::Sub(rig[i].posit,rig[0].posit));
                if(spread>reach+0.35f) jumped=true;
            }
            Check(!jumped,"the corpse never jumps or tears itself apart on flat ground");
            if(frame==720) {
                float highest=-1e30f;
                for(size_t i=0;i<rig.size();++i) {
                    const Matrix current=body.Pose(i);
                    highest=(std::max)(highest,current.posit.y);
                    const auto parent=rigParents[i];
                    if(parent<0) continue;
                    const float jointSpan=vrv::ragdoll::Length(vrv::ragdoll::Sub(current.posit,body.Pose(static_cast<size_t>(parent)).posit));
                    const float rest=vrv::ragdoll::Length(vrv::ragdoll::Sub(rig[i].posit,rig[static_cast<size_t>(parent)].posit));
                    Check(std::fabs(jointSpan-rest)<0.04f,"the resting corpse keeps its limb lengths");
                }
                Check(highest<apex,"the resting corpse lies below its start apex");
            }
        }
        Check(body.Pose(0).posit.y>=0.13f,"the resting corpse core stays on the terrain");
        int floorSamples=0;
        body.Advance(6.2f,12.5f,[&](float,float){++floorSamples;return 0.0f;});
        Check(floorSamples==0,"a settled pilot stops resampling the terrain");
        // A close blast must wake a resting pilot and move it along the ground.
        const Vector restingCore=body.Pose(0).posit;
        body.Impulse(vrv::ragdoll::Sub(restingCore,Vector(0.3f,0.6f,0)),Vector(0,1,0),12.0f,5.0f);
        float highestCore=restingCore.y;
        for(int frame=745;frame<=984;++frame) {
            body.Advance(static_cast<float>(frame)/120.0f,12.5f,floor);
            highestCore=(std::max)(highestCore,body.Pose(0).posit.y);
        }
        Check(body.Pose(0).posit.x>restingCore.x+0.1f,"a blast wakes and moves a resting pilot");
        Check(highestCore<restingCore.y+0.8f,"a nearby blast does not catapult the resting pilot");
        // T-966: a limp corpse may straighten a limb away from the body, so
        // the initial core-to-joint spread is no longer its maximum. The
        // physically impossible distance is the sum of the link lengths along
        // the parent chain; beyond that the rig really has come apart.
        std::vector<float> chainReach(rig.size(),0);
        for(size_t i=1;i<rig.size();++i) {
            const auto parent=static_cast<size_t>(rigParents[i]);
            chainReach[i]=chainReach[parent]+vrv::ragdoll::Length(vrv::ragdoll::Sub(rig[i].posit,rig[parent].posit));
        }
        for(size_t i=0;i<rig.size();++i) {
            const Matrix current=body.Pose(i);
            const float spread=vrv::ragdoll::Length(vrv::ragdoll::Sub(current.posit,body.Pose(0).posit));
            Check(spread<chainReach[i]+0.05f,"the blasted corpse stays one body");
        }
        vrv::ragdoll::Body onHillside;
        const auto hillside=[](float x,float z){return 0.24f*x-0.12f*z;};
        Check(onHillside.Start(rig,rigParents,Vector(2,0,-1),Vector(0,0,0.4f),false,0,rigRoles),
            "pilot corpse starts above a slope");
        float clearance=1e30f;
        for(int frame=1;frame<=360;++frame) {
            onHillside.Advance(static_cast<float>(frame)/120.0f,12.5f,hillside);
            for(size_t i=0;i<rig.size();++i) {
                const auto point=onHillside.Pose(i).posit;
                clearance=(std::min)(clearance,point.y-hillside(point.x,point.z));
            }
        }
        // SRC-843: each joint rests on the slope at its own contact radius
        // (0.045 m scaled by the body); it must not cut into the terrain.
        Check(clearance>=0.06f,"pilot joints rest on the slope at their contact radius");
        // T-966: a trooper killed while standing must fall under gravity, not
        // launch itself and freeze balanced upright. The chest cone used to
        // snap the chest half a metre per pass, and the ground clamp turned
        // that into 3 m of lift; then a slow core was put to sleep mid-fall.
        std::vector<Matrix> standing(15, vrv::wreck::Identity());
        standing[0].posit=Vector(0,0.98f,0);       // pelvis
        standing[1].posit=Vector(0,1.50f,0);       // torso
        standing[2].posit=Vector(0,1.70f,0);       // head
        standing[3].posit=Vector(0.14f,1.00f,0);   // lthigh
        standing[4].posit=Vector(0.16f,0.54f,0);   // lknee
        standing[5].posit=Vector(0.17f,0.10f,0);   // lfoot
        standing[6].posit=Vector(-0.14f,1.00f,0);  // rthigh
        standing[7].posit=Vector(-0.16f,0.54f,0);  // rknee
        standing[8].posit=Vector(-0.17f,0.10f,0);  // rfoot
        standing[9].posit=Vector(0.26f,1.50f,0);   // larm
        standing[10].posit=Vector(0.27f,1.18f,0);  // lelbow
        standing[11].posit=Vector(0.28f,0.86f,0);  // lhand
        standing[12].posit=Vector(-0.26f,1.50f,0); // rarm
        standing[13].posit=Vector(-0.27f,1.18f,0); // relbow
        standing[14].posit=Vector(-0.28f,0.86f,0); // rhand
        const std::vector<int> standingParents{-1,0,1,0,3,4,0,6,7,1,9,10,1,12,13};
        const std::vector<vrv::ragdoll::JointRole> standingRoles{vrv::ragdoll::JointRole::Core,
            vrv::ragdoll::JointRole::Brace,vrv::ragdoll::JointRole::Brace,
            vrv::ragdoll::JointRole::Limb,vrv::ragdoll::JointRole::Knee,vrv::ragdoll::JointRole::End,
            vrv::ragdoll::JointRole::Limb,vrv::ragdoll::JointRole::Knee,vrv::ragdoll::JointRole::End,
            vrv::ragdoll::JointRole::Limb,vrv::ragdoll::JointRole::Elbow,vrv::ragdoll::JointRole::End,
            vrv::ragdoll::JointRole::Limb,vrv::ragdoll::JointRole::Elbow,vrv::ragdoll::JointRole::End};
        vrv::ragdoll::Body standingBody;
        Check(standingBody.Start(standing,standingParents,Vector(0,0,0),Vector(0,0,0),false,0,standingRoles),
            "a standing death pose is accepted");
        float highest=0;
        for(int frame=1;frame<=1200;++frame) {
            standingBody.Advance(static_cast<float>(frame)/120.0f,12.5f,floor);
            for(size_t i=0;i<standing.size();++i)
                highest=(std::max)(highest,standingBody.Pose(i).posit.y);
        }
        Check(highest<2.0f,"a standing corpse never launches itself off the ground");
        const Vector trunk=vrv::ragdoll::Sub(standingBody.Pose(1).posit,standingBody.Pose(0).posit);
        std::printf("standing corpse: peak %.2f m, trunk up %.2f, asleep %d\n",
            highest,trunk.y/vrv::ragdoll::Length(trunk),standingBody.Asleep()?1:0);
        Check(std::fabs(trunk.y)<0.45f*vrv::ragdoll::Length(trunk),
            "a standing corpse finishes lying down, not balanced upright");
        Check(standingBody.Asleep(),"a corpse that has lain down is put to sleep");
        // Natural collapse with live facing + HitUpper: knees buckle forward cleanly,
        // and a corpse lying flat along a steep 40-deg hillside still settles asleep!
        {
            vrv::ragdoll::Body shotStanding;
            Check(shotStanding.Start(standing,standingParents,Vector(0,0,0),Vector(0,0,0),false,0,standingRoles,{},Vector(0,0,1)),
                "standing pilot with facing starts with anatomical bends");
            shotStanding.HitUpper(Vector(0,0,-1),2.1f);
            float peakY=0;
            for(int frame=1;frame<=1000;++frame) {
                shotStanding.Advance(static_cast<float>(frame)/120.0f,12.5f,floor);
                for(size_t i=0;i<standing.size();++i) {
                    const Matrix p=shotStanding.Pose(i);
                    Check(vrv::ragdoll::Finite(p.posit)&&vrv::ragdoll::Finite(p.right)&&vrv::ragdoll::Finite(p.up)&&vrv::ragdoll::Finite(p.front),
                        "shot pilot poses stay finite every frame");
                    peakY=(std::max)(peakY,p.posit.y);
                }
            }
            Check(peakY<2.05f,"HitUpper collapse never launches pilot upward");
            Check(shotStanding.Asleep(),"shot standing pilot settles cleanly asleep");
            // Steep 40-degree slope (tan 40 deg ~ 0.84): lying flat along the slope has
            // |trunk.y/reach| ~ 0.64 > 0.45, yet must still settle asleep without sliding forever.
            const auto steepSlope=[](float x,float){return 0.84f*x;};
            std::vector<Matrix> onSteep=standing;
            for(auto& m:onSteep) m.posit.y+=steepSlope(m.posit.x,m.posit.z);
            vrv::ragdoll::Body steepPilot;
            Check(steepPilot.Start(onSteep,standingParents,Vector(0.5f,0,0),Vector(0,0,0),false,0,standingRoles,{},Vector(1,0,0)),
                "pilot starts on steep 40-degree hillside");
            steepPilot.HitUpper(Vector(1,0,0),1.8f);
            for(int frame=1;frame<=1200;++frame) {
                steepPilot.Advance(static_cast<float>(frame)/120.0f,12.5f,steepSlope);
            }
            Check(steepPilot.Asleep(),"pilot lying on steep 40-degree hillside settles asleep instead of twitching forever");
            for(size_t i=0;i<onSteep.size();++i) {
                const auto pt=steepPilot.Pose(i).posit;
                Check(vrv::ragdoll::Finite(pt)&&pt.y>=steepSlope(pt.x,pt.z)+0.03f,
                    "steep-slope resting pilot stays above terrain at every joint");
            }
            // T-1026: a moderate grazing impulse waking a sleeping pilot must
            // reset supportedAt_/stuckAt_ rather than re-freezing on frame 1.
            const Vector beforeNudge=shotStanding.Pose(0).posit;
            shotStanding.Impulse(vrv::ragdoll::Sub(beforeNudge,Vector(0.5f,0.1f,0)),Vector(1,0,0),0.40f,4.0f);
            shotStanding.Advance(10.0f+1.0f/120.0f,12.5f,floor);
            Check(!shotStanding.Asleep(),"T-1026: moderate grazing blast wakes sleeping pilot without frame-1 re-freeze");
            for(int frame=1202;frame<=1800;++frame)
                shotStanding.Advance(static_cast<float>(frame)/120.0f,12.5f,floor);
            Check(shotStanding.Asleep(),"T-1026: woken pilot settles cleanly back asleep");
            // T-1026: non-finite blast impulses must be ignored without corrupting poses.
            shotStanding.Impulse(Vector(std::nanf(""),0,0),Vector(1,0,0),5.0f,5.0f);
            shotStanding.Advance(16.0f,12.5f,floor);
            Check(vrv::ragdoll::Finite(shotStanding.Pose(0).posit),"T-1026: non-finite pilot blast impulse stays finite");
            // T-1026: a pilot killed perfectly upright with zero velocity and zero kick
            // must topple naturally and NEVER freeze upright via stuckAt_.
            vrv::ragdoll::Body zeroKick;
            Check(zeroKick.Start(standing,standingParents,Vector(0,0,0),Vector(0,0,0),false,0,standingRoles,{},Vector(0,0,1)),
                "T-1026: zero-kick upright pilot starts");
            for(int frame=1;frame<=1440;++frame)
                zeroKick.Advance(static_cast<float>(frame)/120.0f,12.5f,floor);
            Check(zeroKick.Asleep() && std::fabs(zeroKick.Upright())<0.45f,
                "T-1026: zero-kick upright pilot topples flat instead of freezing upright");
        }
        vrv::ragdoll::WalkerFall settle;
        std::vector<Matrix> walker(7, vrv::wreck::Identity());
        walker[0].posit=Vector(0,4.05f,0);
        walker[1].posit=Vector(0.55f,3.45f,0);
        walker[2].posit=Vector(-0.55f,3.45f,0);
        walker[3].posit=Vector(0.62f,2.4f,0);
        walker[4].posit=Vector(-0.62f,2.4f,0);
        walker[5].posit=Vector(0.66f,1.5f,0.1f);
        walker[6].posit=Vector(-0.66f,1.5f,0.1f);
        const std::vector<int> walkerParents{-1,0,0,1,2,3,4};
        const std::vector<vrv::ragdoll::JointRole> walkerRoles{vrv::ragdoll::JointRole::Core,
            vrv::ragdoll::JointRole::Limb,vrv::ragdoll::JointRole::Limb,vrv::ragdoll::JointRole::Hinge,
            vrv::ragdoll::JointRole::Hinge,vrv::ragdoll::JointRole::End,vrv::ragdoll::JointRole::End};
        Check(settle.Start(walker,walkerParents,walkerRoles,Vector(2,0,0),Vector(0,0,-1),0),
            "walker corpse starts a mechanical fall");
        vrv::ragdoll::WalkerFall slopeFall=settle;
        const auto drive=[&](vrv::ragdoll::WalkerFall& driven,float grade){
            Matrix drove[7];
            driven.Solve(walkerParents,drove);
            Vector support=drove[0].posit;
            const auto clearance=[&](Vector point){return grade*point.x-point.y;};
            for(size_t i=1;i<walker.size();++i)
                if(clearance(drove[i].posit)>clearance(support)) support=drove[i].posit;
            ApplyWalkerGround(driven,clearance(support),drove,support);
        };
        float peakSlopeLead=0.0f;
        for(int frame=1;frame<=720;++frame) {
            const float elapsed=static_cast<float>(frame)/120.0f;
            settle.Advance(elapsed,12.5f);
            drive(settle,0.0f);
            slopeFall.Advance(elapsed,12.5f);
            drive(slopeFall,-0.7f);
            Matrix here[7], onSlope[7];
            settle.Solve(walkerParents,here);
            slopeFall.Solve(walkerParents,onSlope);
            peakSlopeLead=(std::max)(peakSlopeLead,onSlope[0].up.x-here[0].up.x);
            if(here[0].posit.y>walker[0].posit.y+0.6f && frame>60) {
                Check(false,"the walker corpse never bounces upward after its fall");
            }
        }
        Matrix here[7];
        settle.Solve(walkerParents,here);
        Check(here[0].up.y>=-0.05f && here[0].up.y<=1.001f,
            "the walker never rolls past its side");
        Check(peakSlopeLead>0.10f,
            "the walker leans downhill when one foot meets a slope first");
        Matrix later[7];
        for(int frame=721;frame<=960;++frame) {
            settle.Advance(static_cast<float>(frame)/120.0f,12.5f);
            drive(settle,0.0f);
        }
        settle.Solve(walkerParents,later);
        Check(std::fabs(later[0].up.y-here[0].up.y)<0.05f,
            "the grounded walker stops rolling instead of shivering");
        const float loadedKnee=vrv::wreck::Dot(later[3].up,later[1].up);
        const float otherKnee=vrv::wreck::Dot(later[4].up,later[2].up);
        Check(loadedKnee>=0.35f && otherKnee<=1.0f,
            "walker knee flex stays within its mechanical travel");
        Check(loadedKnee<otherKnee-0.08f,
            "the loaded knee buckles farther than the opposite knee");

        // SRC-843: a walker corpse on a grade lies on the slope. A fixed
        // world roll left the hull at a constant angle that floats one end
        // of the machine above the hill.
        {
            const auto hillside=[](float x,float){return -0.7f*x;};
            const Vector slopeNormal=vrv::ragdoll::Unit(Vector(0.7f,1,0),Vector(0,1,0));
            vrv::ragdoll::WalkerFall onGrade;
            Check(onGrade.Start(walker,walkerParents,walkerRoles,Vector(0,0,0),Vector(0,0,-1),0),
                "a walker on a grade starts its fall");
            for(int frame=1;frame<=960;++frame) {
                onGrade.Advance(static_cast<float>(frame)/120.0f,12.5f);
                Matrix posed[7];
                onGrade.Solve(walkerParents,posed);
                Vector support=posed[0].posit;
                const auto clearance=[&](Vector point){return hillside(point.x,point.z)-point.y;};
                for(size_t i=1;i<walker.size();++i)
                    if(clearance(posed[i].posit)>clearance(support)) support=posed[i].posit;
                SetWalkerNormal(onGrade,slopeNormal);
                ApplyWalkerGround(onGrade,clearance(support),posed,support);
            }
            Matrix resting[7];
            onGrade.Solve(walkerParents,resting);
            const float against=vrv::wreck::Dot(resting[0].up,slopeNormal);
            fprintf(stderr,"slope rest: up.normal %.3f up.y %.3f\n",against,resting[0].up.y);
            Check(std::fabs(against)<0.25f,"a walker resting on a grade lies along the slope");
        }

        // SRC-843: once the hull stops rolling the dead hips give way, so
        // the legs settle onto the terrain instead of staying in the air.
        {
            // The hull rolls onto its side while the thin legs hang: the live
            // mesh carries the weight there, so the dead hips must give way.
            vrv::ragdoll::WalkerFall hanging;
            // Roll toward the side the offset support makes unstable.
            Check(hanging.Start(walker,walkerParents,walkerRoles,Vector(0,0,0),Vector(0,0,1),0),
                "a walker settles to check the dead leg hang");
            const auto settleDrive=[&](vrv::ragdoll::WalkerFall& driven){
                Matrix posed[7];
                driven.Solve(walkerParents,posed);
                std::array<vrv::ragdoll::WalkerFall::Contact,vrv::ragdoll::Body::MaxJoints> contacts;
                for(auto& contact:contacts) contact.clearance=-1e30f;
                // Only the hull is supported; the legs hang free.
                for(size_t i=1;i<walker.size();++i) contacts[i].point=posed[i].posit;
                const float clearance=1.2f-posed[0].posit.y;
                contacts[0]={clearance,posed[0].posit};
                // The hull rests on its flank: the support is offset from the
                // chassis centre, so gravity keeps tipping it onto its side.
                Vector support=posed[0].posit;
                support.y-=1.2f;
                support.x+=1.0f;
                driven.GroundContacts(contacts,posed,0);
                SetWalkerNormal(driven,Vector(0,1,0));
                ApplyWalkerGround(driven,clearance,posed,support);
            };
            const auto legLow=[&](vrv::ragdoll::WalkerFall& driven) {
                Matrix posed[7];
                driven.Solve(walkerParents,posed);
                float low=1e30f;
                for(size_t i=1;i<walker.size();++i) low=(std::min)(low,posed[i].posit.y);
                return low;
            };
            const auto hullHeight=[&](vrv::ragdoll::WalkerFall& driven) {
                Matrix posed[7];
                driven.Solve(walkerParents,posed);
                return posed[0].posit.y;
            };
            for(int frame=1;frame<=240;++frame) {
                hanging.Advance(static_cast<float>(frame)/120.0f,12.5f);
                settleDrive(hanging);
            }
            const float legsBefore=legLow(hanging), hullBefore=hullHeight(hanging);
            for(int frame=241;frame<=960;++frame) {
                hanging.Advance(static_cast<float>(frame)/120.0f,12.5f);
                settleDrive(hanging);
            }
            const float legsAfter=legLow(hanging), hullAfter=hullHeight(hanging);
            fprintf(stderr,"leg settle: legs %.3f -> %.3f hull %.3f -> %.3f\n",
                legsBefore,legsAfter,hullBefore,hullAfter);
            fprintf(stderr,"leg sag: %.3f tilt %.2f resting %d after the hull rests\n",LegSag(hanging,0),hanging.HullTilt(),(int)hanging.HullResting());
            Check(hanging.HullTilt()>1.50f,"a resting hull lies on its flank, never balanced at a middle angle");
            Check(LegSag(hanging,0)>0.8f,"dead hips give way while the hull lies on its side");
            Check(std::fabs(hullAfter-hullBefore)<0.2f,"hanging legs do not lift the resting hull");
            // SRC-843: the owner saw the corpses twitch at the end. A settled
            // body stops simulating, so two later samples are identical.
            for(int frame=961;frame<=1320;++frame) { hanging.Advance(static_cast<float>(frame)/120.0f,12.5f); settleDrive(hanging); }
            Matrix settled[7];
            hanging.Solve(walkerParents,settled);
            Check(hanging.Frozen(),"a settled walker stops simulating so it cannot twitch");
            for(int frame=1321;frame<=1680;++frame) { hanging.Advance(static_cast<float>(frame)/120.0f,12.5f); settleDrive(hanging); }
            Matrix later[7];
            hanging.Solve(walkerParents,later);
            float twitch=0;
            for(size_t i=0;i<walker.size();++i) {
                twitch=(std::max)(twitch,vrv::ragdoll::Length(vrv::ragdoll::Sub(later[i].posit,settled[i].posit)));
                twitch=(std::max)(twitch,vrv::ragdoll::Length(vrv::ragdoll::Sub(later[i].up,settled[i].up)));
            }
            fprintf(stderr,"rest twitch after settle: %.6f\n",twitch);
            Check(twitch==0.0f,"a frozen corpse never twitches again");
            // T-1026: a walker wedged at mid-tilt with near-zero spin/velocity
            // on a slope must still settle and freeze via the stuckAt_ fallback
            // rather than never freezing.
            vrv::ragdoll::WalkerFall wedged;
            Check(wedged.Start(walker,walkerParents,walkerRoles,Vector(0,0,0),Vector(0,0,1),0),
                "T-1026: wedged walker starts");
            for(int frame=1;frame<=960;++frame) {
                wedged.Advance(static_cast<float>(frame)/120.0f,12.5f);
                Matrix posed[7];
                wedged.Solve(walkerParents,posed);
                // Hold the walker wedged at an intermediate angle where support
                // sits directly under chassis center (zero torque, mid-tilt).
                Vector support=wedged.ChassisCenter(posed);
                support.y-=0.5f;
                SetWalkerNormal(wedged,Vector(0,1,0));
                ApplyWalkerGround(wedged,0.0f,posed,support);
            }
            Check(wedged.HullResting()&&wedged.Frozen(),
                "T-1026: wedged mid-tilt walker settles and freezes cleanly without infinite jitter");
            // T-1026: walker with manipulator arm/head must ease droop smoothly at
            // 20 TPS with zero discontinuous 0/1 snap when rollResting_ engages,
            // and never bob inside the contact deadband.
            std::vector<Matrix> armed=walker;
            armed.resize(9, vrv::wreck::Identity());
            armed[7].posit=Vector(0.8f,4.1f,0.4f); // arm_l
            armed[8].posit=Vector(1.4f,3.7f,0.8f); // forearm_l
            const std::vector<int> armedParents{-1,0,0,1,2,3,4,0,7};
            const std::vector<vrv::ragdoll::JointRole> armedRoles{vrv::ragdoll::JointRole::Core,
                vrv::ragdoll::JointRole::Limb,vrv::ragdoll::JointRole::Limb,vrv::ragdoll::JointRole::Hinge,
                vrv::ragdoll::JointRole::Hinge,vrv::ragdoll::JointRole::End,vrv::ragdoll::JointRole::End,
                vrv::ragdoll::JointRole::Arm,vrv::ragdoll::JointRole::ArmEnd};
            vrv::ragdoll::WalkerFall armedFall;
            Check(armedFall.Start(armed,armedParents,armedRoles,Vector(0,0,0),Vector(0,0,1),0),
                "T-1026: walker with manipulator arm starts");
            Matrix prevArmed[9]{};
            armedFall.Solve(armedParents,prevArmed);
            float maxArmJumpAfterRest=0.0f;
            bool wasResting=false;
            for(int tick=1;tick<=240;++tick) { // 20 TPS (0.05s steps, 12 seconds)
                armedFall.Advance(static_cast<float>(tick)*0.05f,12.5f);
                Matrix cur[9]{};
                armedFall.Solve(armedParents,cur);
                std::array<vrv::ragdoll::WalkerFall::Contact,vrv::ragdoll::Body::MaxJoints> c{};
                for(auto& item:c) item.clearance=-1e30f;
                const float hullClr=1.2f-cur[0].posit.y;
                c[0]={hullClr,cur[0].posit};
                // Arm hovers gently in the contact band (-0.04 m) once drooping.
                c[8]={-cur[8].posit.y,cur[8].posit};
                Vector sup=cur[0].posit; sup.y-=1.2f; sup.x+=1.0f;
                armedFall.GroundContacts(c,cur,0);
                SetWalkerNormal(armedFall,Vector(0,1,0));
                ApplyWalkerGround(armedFall,hullClr,cur,sup);
                if(wasResting) {
                    const float jump=vrv::ragdoll::Length(vrv::ragdoll::Sub(cur[8].posit,prevArmed[8].posit));
                    maxArmJumpAfterRest=(std::max)(maxArmJumpAfterRest,jump);
                }
                if(armedFall.HullResting()) wasResting=true;
                for(int k=0;k<9;++k) prevArmed[k]=cur[k];
            }
            Check(armedFall.Frozen(),"T-1026: armed walker settles and freezes cleanly at 20 TPS");
            Check(maxArmJumpAfterRest<0.35f,"T-1026: manipulator arm never snaps discontinuously when hull rests");
            // Non-finite inputs must be rejected safely.
            std::vector<Matrix> badWalker=walker;
            badWalker[0].posit.y=std::nanf("");
            vrv::ragdoll::WalkerFall badFall;
            Check(!badFall.Start(badWalker,walkerParents,walkerRoles,Vector(0,0,0),Vector(0,0,1),0),
                "T-1026: WalkerFall rejects non-finite joint poses");
        }

        walker[5].posit.z=0.5f;
        vrv::ragdoll::WalkerFall bentLeg;
        Check(bentLeg.Start(walker,walkerParents,walkerRoles,Vector(0,0,0),Vector(0,0,-1),0),
            "a pre-bent walker knee starts in the native pose");
        const float beforeReach=vrv::ragdoll::Length(vrv::ragdoll::Sub(walker[5].posit,walker[1].posit));
        for(int frame=1;frame<=120;++frame) bentLeg.Advance(static_cast<float>(frame)/120.0f,12.5f);
        Matrix folded[7];
        bentLeg.Solve(walkerParents,folded);
        const float afterReach=vrv::ragdoll::Length(vrv::ragdoll::Sub(folded[5].posit,folded[1].posit));
        Check(afterReach<beforeReach-0.1f,"the knee flexes farther in its native direction instead of straightening");
        Check(vrv::wreck::Dot(folded[5].up,folded[0].up)>0.995f,
            "a folding knee lets the foot retain its own contact orientation");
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
    printf("PASS: %d wreck flight, bounce, roll and death ragdoll checks\n",checks);
}
