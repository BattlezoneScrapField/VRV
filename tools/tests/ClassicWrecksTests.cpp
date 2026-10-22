#include "ClassicWrecks.h"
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
static int world=0,tps=20,checks=0,writes=0;
static float now=0,slope=0,mapGravity=12.5f;
static Vector meshHalf(2,1,3),meshCentre;
static float modelScale=1,collisionScale=1;
static bool explicitCollision=false,badMesh=false;
static bool integrateSpin=false;
static void Check(bool ok,const char* text) {++checks;if(!ok){fprintf(stderr,"FAIL: %s\n",text);exit(1);}}
int GetCurWorld() {return world;}
float GetTime() {return now;}
void EnableHighTPS(int& rate) {rate=tps;}
void WantBotKillMessages() {}
const char* GetMapTRNFilename() {return "fixture.trn";}
bool OpenODF(const char*) {return true;}
void CloseODF(const char*) {}
int GetODFFloat(const char*,const char*,const char* key,float* value,float) {
    *value=!_stricmp(key,"Gravity")?mapGravity:(!_stricmp(key,"collisionScale")?collisionScale:modelScale);return 1;
}
static int wreckTier=1;
int GetODFInt(const char*,const char* block,const char* key,int* value,int fallback) {
    *value=(!_stricmp(block,"VrvWreck")&&!_stricmp(key,"tier"))?wreckTier:fallback;return 1;
}
static bool wreckLine=true,wreckFile=true;
// Split wrecks: the wreck's pieces' stem (none: it has no pieces), and the
// bounds a piece names.
static std::string pieceStem,pieceBox;
int GetODFString(const char* file,const char* block,const char* key,size_t size,char* value,const char*) {
    if(!_stricmp(block,"VrvWreck")&&!_stricmp(key,"odf")) {
        // The craft's own line names its wreck: "ivscout.odf" -> vrv_wreck_ivscout.
        const std::string name(file);
        strcpy_s(value,size,wreckLine?("vrv_wreck_"+name.substr(0,name.size()-4)).c_str():"");return wreckLine?1:0;
    }
    if(!_stricmp(block,"VrvWreck")&&!_stricmp(key,"pieces")) {strcpy_s(value,size,pieceStem.c_str());return 1;}
    if(!_stricmp(block,"VrvWreck")&&!_stricmp(key,"box")) {
        const std::string name(file);
        strcpy_s(value,size,name.find("_f")!=std::string::npos||name.find("_b")!=std::string::npos?pieceBox.c_str():"");return 1;
    }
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
bool GetObjInfo(Handle h,int,char out[64]) {
    const auto it=bodies.find(h);if(it==bodies.end()||!it->second.around){out[0]=0;return false;}
    strcpy_s(out,64,it->second.cfg.c_str());return true;
}
bool DoesFileExist(const char*) {return wreckFile;}
bool IsCraftButNotPerson(Handle) {return true;}
static bool network=false;
bool IsNetworkOn() {return network;}
long GetCurHealth(Handle) {return 1;}
static long maxHull=1000;
long GetMaxHealth(Handle) {return maxHull;}
bool IsAround(Handle h) {return bodies.count(h)&&bodies.at(h).around;}
void GetPosition(Handle h,Vector& p) {p=bodies.at(h).p;}
void GetPosition(Handle h,Matrix& m) {m=bodies.at(h).pose;m.posit=bodies.at(h).p;}
void GetPosition2(Handle h,Vector& p) {GetPosition(h,p);}
void GetPosition2(Handle h,Matrix& m) {GetPosition(h,m);}
Vector GetVelocity(Handle h) {return bodies.at(h).v;}
Vector GetOmega(Handle h) {return bodies.at(h).w;}
void SetVelocity(Handle h,const Vector& v) {bodies.at(h).v=v;++writes;}
void SetOmega(Handle h,const Vector& w) {bodies.at(h).w=w;++writes;}
void SetPosition(Handle h,Matrix& m) {bodies.at(h).p=m.posit;bodies.at(h).pose=m;++writes;}
void SetVectorPosition(Handle h,Vector p) {bodies.at(h).p=p;++writes;}
int GetTeamNum(Handle) {return 1;}
int GetPerceivedTeam(Handle) {return 1;}
float GetRandomFloat(float extent) {return extent*0.5f;}
Handle BuildObject(const char* odf,int,Vector p) {const int h=100+static_cast<int>(bodies.size());bodies[h]={p,Vector(),Vector(),odf};return h;}
float TerrainFindFloor(float x,float) {return slope*x;}
bool TerrainGetHeightAndNormal(const Vector& p,float& height,Vector& normal,bool) {
    height=TerrainFindFloor(p.x,p.z);const float len=sqrtf(1+slope*slope);normal=Vector(-slope/len,1/len,0);return true;
}
bool GetAllGameObjectHandles(size_t& count,Handle* out) {
    std::vector<Handle> handles;for(const auto& b:bodies) if(b.second.around) handles.push_back(b.first);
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
struct Played {std::string name;float volume,pan,rate,time;};
static std::vector<Played> played;
void GetCameraPosition(Vector& p,Vector& d) {p=cameraPos;d=cameraDir;}
int StartAudio2D2(const char* name,float volume,float pan,float rate,bool,bool,bool,bool) {played.push_back({name,volume,pan,rate,now});return 1;}
struct FixtureMission {bool Load(bool){return true;}};
static FixtureMission fixtureMission;
static FixtureMission* Mission=&fixtureMission;
FixtureMission* BuildMission() {return &fixtureMission;}
#include "wreck_impl.inc"
#include "wreck_load.inc"

static void Reset(int rate=20) {
    bodies.clear();world=0;now=0;slope=0;mapGravity=12.5f;tps=rate;writes=0;
    meshHalf=Vector(2,1,3);meshCentre=Vector();modelScale=collisionScale=1;explicitCollision=badMesh=false;
    integrateSpin=false;wreckTier=1;
    Check(Load(true),"new mission setup succeeds");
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
    Reset();bodies[1]={Vector(10,3,10),Vector(25,0,0),Vector(),"ivscout"};
    SpawnClassicWreck(1);Check(bodies.size()==2,"death creates replacement model");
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
    SpawnClassicWreck(1);Check(bodies.size()==2,"a network game builds the wreck on every machine");
    network=false;
    Reset();logs.clear();NoteKindsBeforeMount();Check(Logged("mounted: none"),"an empty world before the mount leaves no kind");
    // Heavy hulls go over: a tracked one moving +x flips end over end that
    // way (its top turns toward +x), thrown up harder.
    {
        Reset();wreckTier=2;integrateSpin=true;
        bodies[1]={Vector(10,3,10),Vector(8,0,0),Vector(),"ivatank"};
        bodies[1].pose=Matrix(Vector(1,0,0),Vector(0,1,0),Vector(0,0,1),Vector(10,3,10));
        SpawnClassicWreck(1);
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
    // A long hull standing on its end tips over; a near cube stays.
    for(float length:{4.0f,2.2f}) {
        Reset();integrateSpin=true;meshHalf=Vector(2,2,length);
        bodies[1]={Vector(0,length,0),Vector(),Vector(),"vrv_wreck_fvtank"};
        bodies[1].pose=Matrix(Vector(1,0,0),Vector(0,0,-1),Vector(0,1,0),Vector(0,length,0));
        for(int i=0;i<tps*3;++i)Advance();
        const float upright=fabsf(bodies[1].pose.front.y);
        Check(length>3?(upright<0.5f):(upright>0.95f),length>3?"a long wreck on its end tips over":"a near cube on a face stays as it is");
    }
    {
        // Distant rumble: a wreck that ends 686 m away is heard 2 s later,
        // quiet and from its side; near ends (their own explosion sound) and
        // ends beyond hearing add none, nor do the visual worlds.
        Reset();played.clear();cameraPos=Vector(0,0,0);cameraDir=Vector(0,0,1);
        bodies[1]={Vector(686,0,0),Vector(),Vector(),"vrv_wreck_ivtank"};
        NoteClassicWreckGone(1);bodies.erase(1);
        for(int i=0;i<tps*19/10;++i)Advance();
        Check(played.empty(),"distant rumble waits for the sound to arrive");
        for(int i=0;i<tps/5;++i)Advance();
        Check(played.size()==1&&played[0].pan>0.5f&&played[0].volume>0.05f&&played[0].volume<0.35f&&played[0].rate<44100.0f,
            "distant rumble arrives at the speed of sound, quiet and deeper, from the right");
        bodies[2]={Vector(-50,0,0),Vector(),Vector(),"vrv_wreck_ivtank"};NoteClassicWreckGone(2);bodies.erase(2);
        bodies[3]={Vector(0,0,5000),Vector(),Vector(),"vrv_wreck_ivtank"};NoteClassicWreckGone(3);bodies.erase(3);
        bodies[4]={Vector(-600,0,0),Vector(),Vector(),"ivtank"};NoteClassicWreckGone(4);bodies.erase(4);
        world=1;bodies[5]={Vector(-600,0,0),Vector(),Vector(),"vrv_wreck_ivtank"};NoteClassicWreckGone(5);bodies.erase(5);world=0;
        for(int i=0;i<4*tps;++i)Advance();
        Check(played.size()==1,"no rumble for near or unheard ends, live craft, or visual worlds");
        bodies[6]={Vector(-600,0,0),Vector(),Vector(),"vrv_wreck_ivtank"};NoteClassicWreckGone(6);bodies.erase(6);
        for(int i=0;i<3*tps;++i)Advance();
        Check(played.size()==2&&played[1].pan< -0.5f&&played[1].name!=played[0].name,"a rumble on the left, the other recording");
    }
    {
        // Split wrecks (WreckSplit.h), the owner's rules: a quarter of the
        // wrecks split in two; a harder killing blow splits more of them and
        // the heaviest into three; the piece struck breaks off, a quarter of
        // the hull from a light blow up to half from a heavy one; now and then
        // straight through the middle; the pieces fly apart harder after a
        // harder blow.
        using namespace vrv::split;
        const Rules rules=DefaultRules();
        const float half[3]={2,1,3};
        const Blow none={0,{0,0,0},false};
        const auto blow=[](float power,float x,float y,float z){Blow b={power,{x,y,z},true};return b;};
        const auto splits=[&](float power,int& three) {
            int count=0;three=0;
            for(int i=0;i<1000;++i) {
                const Plan p=Decide(blow(power,0,0,1),half,(i+0.5f)/1000,((i*7)%1000+0.5f)/1000,0.5f,rules);
                if(p.kind!=WHOLE) ++count;
                if(p.kind==THIRDS) ++three;
            }
            return count;
        };
        int three=0,last=0;
        Check(splits(0,three)==250&&three==0,"a weak killing blow splits a quarter of the wrecks, all in two");
        for(float power:{0.15f,0.3f,0.45f,0.6f}) {
            const int count=splits(power,three);
            Check(count>last,"the harder the killing blow, the more wrecks split");
            last=count;
        }
        Check(last==850&&splits(1.2f,three)==850&&three>350&&three<500,"a heavy blow splits most wrecks, about half of them in three");
        Check(splits(0.45f,three)>0&&three==0,"three pieces only from a heavy blow");
        Plan p=Decide(blow(0.05f,0,0,1),half,0.2f,0.9f,0.5f,rules);
        Check(p.kind==LONG&&kLongCuts[p.cut]==0.75f&&p.broken==1,"a light blow from the front breaks a quarter off the front");
        p=Decide(blow(0.05f,0.3f,0.2f,-1),half,0.2f,0.9f,0.5f,rules);
        Check(p.kind==LONG&&kLongCuts[p.cut]==0.25f&&p.broken==0,"from the back, a quarter off the back");
        p=Decide(blow(0.3f,0,0,1),half,0.2f,0.9f,0.5f,rules);
        Check(p.kind==LONG&&kLongCuts[p.cut]==0.5f&&p.broken==1,"a harder blow breaks a bigger piece off");
        p=Decide(blow(0.6f,0,0,1),half,0.2f,0.9f,0.5f,rules);
        Check(p.kind==LONG&&kLongCuts[p.cut]==0.5f&&p.broken==1,"a heavy blow in two breaks half off");
        p=Decide(blow(0.6f,0,0,0.9f),half,0.2f,0.1f,0.5f,rules);
        Check(p.kind==THIRDS&&p.broken==2,"three pieces: the struck third is the front one");
        p=Decide(blow(0.9f,1,0,0.1f),half,0.2f,0.1f,0.5f,rules);
        Check(p.kind==THIRDS&&p.broken==1,"three pieces: struck in the side, the middle third");
        p=Decide(blow(0.05f,1,0,0.1f),half,0.2f,0.9f,0.5f,rules);
        int byEnd[2]={0,0};
        for(int i=0;i<10;++i) {
            p=Decide(blow(0.05f,1,0,0.1f),half,0.2f,0.9f,0.15f+0.085f*i,rules);
            if(p.kind==LONG&&kLongCuts[p.cut]!=0.5f) ++byEnd[p.broken];
        }
        Check(byEnd[0]>0&&byEnd[1]>0,"struck in the side's middle: either end breaks off");
        p=Decide(blow(0.05f,1,0,0.667f),half,0.2f,0.9f,0.5f,rules);
        Check(p.kind==LONG&&p.broken==1,"struck in the side near the nose, the nose breaks off");
        p=Decide(blow(0.05f,0,0,1),half,0.2f,0.9f,0.05f,rules);
        Check(p.kind==LONG&&kLongCuts[p.cut]==0.5f,"now and then straight through the middle");
        int ends[3]={0,0,0};
        for(int i=0;i<1000;++i) {
            p=Decide(none,half,0.1f,0.9f,(i+0.5f)/1000,rules);
            ++ends[(kLongCuts[p.cut]==0.5f)?2:p.broken];
        }
        Check(ends[2]==100&&ends[0]==450&&ends[1]==450,"without the blow's place: either end, a tenth through the middle");
        Check(Decide(none,half,0.1f,0.9f,0.5f,rules).kick==2.0f&&Decide(blow(1,0,0,1),half,0.1f,0.9f,0.5f,rules).kick==6.0f&&
            Decide(blow(5,0,0,1),half,0.1f,0.9f,0.5f,rules).kick==6.0f,"the pieces fly apart at 2 .. 6 m/s by the blow");
        const float wide[3]={3,1,2};
        p=Decide(blow(0.05f,1,0,0),wide,0.2f,0.9f,0.5f,rules);
        Check(LongAxis(wide)==0&&p.kind==LONG&&p.broken==1,"a hull wider than long splits along its width");
        float at[3];
        const float ahead[3]={0,0,100},diagonal[3]={100,0,100},centre[3]={0,0,0};
        Check(StruckAt(ahead,half,at)&&at[0]==0&&at[1]==0&&at[2]==1,"a blow from ahead struck the front face");
        Check(StruckAt(diagonal,half,at)&&at[0]==1&&fabsf(at[2]-0.6667f)<0.001f,"a blow from ahead right struck the right side near the nose");
        Check(!StruckAt(centre,half,at),"a blow from the centre has no place");
    }
    {
        // The killing blow comes from the mission's damage callback: the
        // lockstep world keeps each craft's last hit on its hull and where it
        // struck (the side facing what dealt it); its wreck's plan is written
        // to VRV.log. Fixture random numbers are all 0.5.
        Reset();maxHull=1000;
        bodies[1]={Vector(0,5,0),Vector(),Vector(),"ivscout"};
        bodies[2]={Vector(0,5,60),Vector(),Vector(),"ivtank"};
        bodies[3]={Vector(0,5,-60),Vector(),Vector(),"ivtank"};
        logs.clear();NoteWreckBlow(0,1,2,0,1000.0f);SpawnClassicWreck(1);
        Check(Logged("Wreck split: vrv_wreck_ivscout two, cut at 0.50, the front broken off, kick 6.0 m/s (blow 1.00 of the hull, place from owner"),
            "a heavy killing blow from the front breaks the front half off");
        bodies[1]={Vector(0,5,0),Vector(),Vector(),"ivscout"};
        logs.clear();NoteWreckBlow(0,1,2,3,1000.0f);SpawnClassicWreck(1);
        Check(Logged("the back broken off")&&Logged("place from source"),"the damaging object tells where, before its owner");
        bodies[1]={Vector(0,5,0),Vector(),Vector(),"ivscout"};
        logs.clear();NoteWreckBlow(1,1,2,0,1000.0f);SpawnClassicWreck(1);
        Check(Logged("stays whole")&&Logged("from no blow"),"a visual world's hit is not kept");
        bodies[1]={Vector(0,5,0),Vector(),Vector(),"ivscout"};
        logs.clear();NoteWreckBlow(0,1,2,0,1000.0f);now+=3;SpawnClassicWreck(1);
        Check(Logged("stays whole")&&Logged("from an old blow"),"an old hit is not the killing blow");
        bodies[1]={Vector(0,5,0),Vector(),Vector(),"ivscout"};
        NoteWreckBlow(0,1,2,0,1000.0f);now+=3;Advance();
        Check(g_Blows.empty(),"old hits drop out");
        // The killing blow is the damage of its last second: a burst counts
        // whole, a hit a second and a half before does not.
        bodies[1]={Vector(0,5,0),Vector(),Vector(),"ivscout"};
        logs.clear();NoteWreckBlow(0,1,2,0,300.0f);now+=0.5f;NoteWreckBlow(0,1,2,0,300.0f);SpawnClassicWreck(1);
        Check(Logged("blow 0.60 of the hull"),"a burst's hits add up");
        bodies[1]={Vector(0,5,0),Vector(),Vector(),"ivscout"};
        logs.clear();NoteWreckBlow(0,1,2,0,300.0f);now+=1.5f;NoteWreckBlow(0,1,2,0,300.0f);SpawnClassicWreck(1);
        Check(Logged("blow 0.30 of the hull"),"an earlier hit is not part of the killing blow");
    }
    {
        // A wreck with pieces splits into them: built where the craft was,
        // pushed apart along its length (the front piece, broken off by a
        // blow from ahead, hardest), each with the bounds its ODF names.
        Reset();maxHull=1000;pieceStem="vrv_wreck_ivscout_";pieceBox="0 0 1.5 1 0.5 1.5";
        bodies[1]={Vector(0,5,0),Vector(),Vector(),"ivscout"};
        bodies[2]={Vector(0,5,60),Vector(),Vector(),"ivtank"};
        NoteWreckBlow(0,1,2,0,1000.0f);SpawnClassicWreck(1);
        const Body *back=nullptr,*front=nullptr,*whole=nullptr;
        for(const auto& b:bodies) {
            if(b.second.cfg=="vrv_wreck_ivscout_b50") back=&b.second;
            if(b.second.cfg=="vrv_wreck_ivscout_f50") front=&b.second;
            if(b.second.cfg=="vrv_wreck_ivscout") whole=&b.second;
        }
        Check(back&&front&&!whole,"a heavy blow from ahead splits the wreck into its back and front halves");
        Check(front->v.z>back->v.z+8.0f&&front->v.z>4.0f,"the halves fly apart, the front one (broken off) hardest");
        Check(front->p.y==5.0f&&back->p.y==5.0f,"both where the craft was");
        Check(WreckBox("vrv_wreck_ivscout_f50").half.z==1.5f&&WreckBox("vrv_wreck_ivscout_f50").frame.posit.z==1.5f,"a piece's box from its ODF");
        pieceStem.clear();
    }
    printf("PASS: %d wreck flight, bounce, roll, reload and split checks\n",checks);
}
