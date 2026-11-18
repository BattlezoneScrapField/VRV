// Executes the production host with engine-owned fixturePaths and VarSys stand-ins.
#define NOMINMAX
#include <windows.h>
#include "CommandMarker.h"
#include <map>
#include <string>
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>

static int checks = 0;
static void Check(bool ok, const char* msg) {
    ++checks;
    if (!ok) { std::fprintf(stderr, "FAIL: %s\n", msg); std::exit(1); }
}
struct Vector { float x, y, z; Vector(float a=0,float b=0,float c=0):x(a),y(b),z(c){} };
enum PathType { ONE_WAY_PATH, ROUND_TRIP_PATH, LOOP_PATH };
struct FakePath {
    int unknown[2] = {};
    int count = 0;
    float* coordinates = nullptr;
    int type = 0;
    int spare = 0;
    std::vector<float> points;
    void Sync() { count = static_cast<int>(points.size()/2); coordinates = points.data(); }
};
static std::map<std::string, FakePath> fixturePaths;
static std::map<std::string, int> integers;
static std::map<std::string, std::string> strings;
static std::map<std::string, bool> controls;
static unsigned char* fixtureImage = nullptr;
static int registrations=0, removals=0, creates=0;
static Vector camera(0,100,0), direction(0,-1,1);
static float terrainMax=1000;
static int nativeUndos = 0;
static int failResize = 0;
static bool mockMouseDown = false;
static bool mockUndoDown = false;
static SHORT FixtureKeyState(int key) { return (key == VK_LBUTTON && mockMouseDown) || ((key == VK_CONTROL || key == 'Z') && mockUndoDown) ? static_cast<SHORT>(0x8000) : 0; }
static void IFace_ConsoleCmd(const char* command) { Check(std::strcmp(command,"editor.undo")==0,"only native undo delegated");++nativeUndos; }
static const char* ControlName(const char* name) { return *name=='|'?name+1:name; }
static bool IFace_IsActive(const char* name) { return controls[ControlName(name)]; }
static void IFace_Activate(const char* name) { controls[ControlName(name)] = true; }
static void IFace_Deactivate(const char* name) { controls[ControlName(name)] = false; }
static int IFace_GetInteger(const char* name) { Check(integers.count(name)!=0,"read only cfg-owned integer"); return integers[name]; }
static void IFace_SetInteger(const char* name,int value) { Check(integers.count(name)!=0,"write only cfg-owned integer"); integers[name]=value; }
static void IFace_GetString(const char* name,char* out,size_t size) { Check(strings.count(name)!=0,"read only cfg-owned string"); strcpy_s(out,size,strings[name].c_str()); }
static void IFace_SetString(const char* name,const char* value) { Check(strings.count(name)!=0,"write only cfg-owned string"); strings[name]=value; }
static void IFace_CreateInteger(const char* name,int value) { Check(!integers.count(name),"host must not redeclare cfg integer");integers[name]=value; }
static void IFace_CreateString(const char* name,const char* value) { Check(!strings.count(name),"host must not redeclare cfg string");strings[name]=value; }
static unsigned char* Path(const char* name) {
    const auto it=fixturePaths.find(name);return it==fixturePaths.end()?nullptr:reinterpret_cast<unsigned char*>(&it->second);
}
static void GetAiPaths(int& count,char**& names) {
    static std::vector<char*> result;result.clear();
    for(auto& p:fixturePaths)result.push_back(const_cast<char*>(p.first.c_str()));
    count=static_cast<int>(result.size());names=result.data();
}
static bool Vrv185CreatePath(const char* name,float x,float z) {
    if(!*name || fixturePaths.count(name))return false;
    auto& p=fixturePaths[name];p.points={x,z};p.Sync();++creates;return true;
}
static int Vrv185AddPathPoint(const char* name,float x,float z) {
    auto& p=fixturePaths.at(name);p.points.push_back(x);p.points.push_back(z);p.Sync();return p.count;
}
static bool Vrv185SetPathPoint(const char* name,int i,float x,float z) {
    auto& p=fixturePaths.at(name);if(i<0||i>=p.count)return false;p.points[2*i]=x;p.points[2*i+1]=z;return true;
}
static bool Vrv185RemovePathPoint(const char* name,int i) {
    auto& p=fixturePaths.at(name);if(i<0||i>=p.count||p.count<=1)return false;
    p.points.erase(p.points.begin()+2*i,p.points.begin()+2*i+2);p.Sync();return true;
}
static bool Vrv185ResizePath(const char* name,int count) {
    if(failResize){--failResize;return false;}
    if(!fixturePaths.count(name)||count<0||count>65535)return false;
    auto& p=fixturePaths.at(name);p.points.resize(count*2);p.Sync();return true;
}
static bool Vrv185DeletePath(const char* name) { return fixturePaths.erase(name)!=0; }
static void SetPathType(const char* name,PathType type) { if(fixturePaths.count(name))fixturePaths[name].type=type; }
static void GetCameraPosition(Vector& p,Vector& d) { p=camera;d=direction; }
static void SetCameraPosition(Vector p,Vector d) { camera=p;direction=d; }
static float TerrainFindFloor(float,float) { return 0; }
static float Vrv185GetTerrainMinX(){return -1000;}
static float Vrv185GetTerrainMinZ(){return -1000;}
static float Vrv185GetTerrainMaxX(){return terrainMax;}
static float Vrv185GetTerrainMaxZ(){return terrainMax;}
static void VrvLog(const char*,...){}
namespace vrv { namespace messages {
static bool Readable(const void* p,size_t){return p!=nullptr;}
static unsigned char* VerifiedImage(HMODULE){return fixtureImage;}
} namespace marker {
static unsigned char* markerImage=nullptr;
static int whiteSprite=-1;
static struct { void* findSprite=nullptr; } backend;
static bool Submit(const Mesh&,int,unsigned){return true;}
} }
#define GetAsyncKeyState FixtureKeyState
#include "editor_path_host_impl.inc"
#undef GetAsyncKeyState

static void __fastcall RegisterOverlay(void(__cdecl*)()){++registrations;}
static void __fastcall RemoveOverlay(void(__cdecl*)()){++removals;}
static void RegistryCode(unsigned char* at,void* fn) {
    // Real registry signature, followed by a fixture tail jump. Restore ECX.
    unsigned char code[]={0x8b,0xc1,0x8b,0x0d,0,0,0,0,0x8b,0xc8,0xb8,0,0,0,0,0xff,0xe0};
    const auto data=reinterpret_cast<std::uintptr_t>(fixtureImage);
    std::memcpy(code+4,&data,4);std::memcpy(code+11,&fn,4);std::memcpy(at,code,sizeof(code));
}
int main() {
    using namespace vrv::editorpath;
    for(const char* key:{"point","count","type","score","action","preset","pick"})integers[std::string("vrv.editor.path.")+key]=0;
    for(const char* key:{"active","score_text","help_title","help_desc","status_p1","status_e11","status_edge","status_attack","status_patrol","status_mlay","status_hold","delete_name","status"})strings[std::string("vrv.editor.path.")+key]="";
    for(int i=0;i<8;++i)strings["vrv.editor.path.help_line"+std::to_string(i)]="";
    for(int i=0;i<12;++i)strings["vrv.editor.path.row"+std::to_string(i)]="";
    strings["vrv.editor.path.list_page"]="";
    integers["editor.page"]=6;
    strings["vrv.editor.path.active"]="Player_1";
    controls["VrvPathVars"]=true;
    Update(true);Check(!creates,"missing cfg marker cannot initialize or mutate anything");
    Check(registrations==0&&!s_Host.editing,"legacy cfg marker cannot enable reads of new path variables");
    fixtureImage=static_cast<unsigned char*>(VirtualAlloc(nullptr,0xa997000,MEM_COMMIT|MEM_RESERVE,PAGE_EXECUTE_READWRITE));
    Check(fixtureImage!=nullptr,"allocate registry fixture");
    RegistryCode(fixtureImage+0x14f032,reinterpret_cast<void*>(RegisterOverlay));
    RegistryCode(fixtureImage+0x14f047,reinterpret_cast<void*>(RemoveOverlay));
    controls["VrvPathVars2"]=controls["EditPath"]=true;
    Update(true);Check(registrations==1,"register overlay once after cfg exists");
    Check(integers["editor.page"]==17,"previous native path page is neutralized before UI interaction");
    Check(!strings["vrv.editor.path.help_line0"].empty(),"initial guide is populated before any preset selection");
    Update(true);Check(registrations==1,"repeated update does not register twice");
    integers["vrv.editor.path.preset"]=2;ExecuteAction(1);
    Check(fixturePaths.empty()&&strings["vrv.editor.path.active"]=="edge_path","selecting a preset never changes map");
    ExecuteAction(2);Check(fixturePaths.at("edge_path").count==1&&fixturePaths.at("edge_path").type==2,"Add creates preset with Loop type");
    ExecuteAction(16);Check(fixturePaths.empty(),"undo creation removes the complete new path");
    ExecuteAction(2);Check(fixturePaths.at("edge_path").type==2,"creation works again after undo");
    const int before=creates;integers["vrv.editor.path.preset"]=1;ExecuteAction(14);
    Check(creates==before&&strings["vrv.editor.path.active"]=="edge_path","guide neither creates nor changes selection");
    const auto guide=strings["vrv.editor.path.help_desc"];Update(true);
    Check(strings["vrv.editor.path.help_desc"]==guide,"guide remains readable on following frame");
    Vrv185CreatePath("custom",1,2);strings["vrv.editor.path.active"]="custom";Update(true);
    ExecuteAction(4);Check(fixturePaths.at("custom").points[1]>99,"typed path selects mutation target");
    Check(fixturePaths.at("edge_path").points[1]>99,"previous path remains unchanged");
    ExecuteAction(16);Check(fixturePaths.at("custom").points[0]==1&&fixturePaths.at("custom").points[1]==2,"undo restores exact point coordinates");
    ExecuteAction(9);Check(fixturePaths.at("custom").type==1,"cycle includes RoundTrip");
    ExecuteAction(9);Check(fixturePaths.at("custom").type==2,"cycle includes Loop");
    ExecuteAction(9);Check(fixturePaths.at("custom").type==0,"cycle returns to OneWay");
    ExecuteAction(16);Check(fixturePaths.at("custom").type==2,"undo restores path type");
    ExecuteAction(15);strings["vrv.editor.path.active"]="edge_path";ExecuteAction(6);
    Check(!fixturePaths.count("custom")&&fixturePaths.count("edge_path"),"delete confirmation keeps captured target");
    const auto failedUndoState=CapturePaths();failResize=1;ExecuteAction(16);
    Check(CapturePaths()==failedUndoState,"failed undo rolls back partial path creation and retains current state");
    ExecuteAction(16);Check(fixturePaths.count("custom")&&fixturePaths.at("custom").type==2,"undo recreates deleted path and type");
    const auto count=fixturePaths.size();terrainMax=std::numeric_limits<float>::quiet_NaN();ExecuteAction(11);
    Check(fixturePaths.size()==count,"invalid terrain bounds cannot generate fixturePaths");terrainMax=1000;
    direction=Vector(0,1,0);const int points=fixturePaths.at("edge_path").count;ExecuteAction(2);
    Check(fixturePaths.at("edge_path").count==points,"sky aim cannot add a point beneath camera");direction=Vector(0,-1,1);
    controls["EditPath"]=false;integers["vrv.editor.path.action"]=11;Update(true);
    Check(fixturePaths.size()==count&&integers["vrv.editor.path.action"]==0,"hidden page discards stale actions");
    integers["vrv.editor.path.action"]=16;Update(true);Check(nativeUndos==1,"the Undo button outside Paths delegates to stock editor undo");
    mockUndoDown = true;
    for(int repeat=0;repeat<8;++repeat) { integers["vrv.editor.path.action"]=16;Update(true); }
    Check(nativeUndos==1,"a held Ctrl+Z chord leaves its one undo to the game's own binding, never stacking a second");
    mockUndoDown = false;Update(true);
    mockUndoDown = true;integers["vrv.editor.path.action"]=16;Update(true);
    Check(nativeUndos==1,"pressing the Ctrl+Z chord again still delegates no undo");
    mockUndoDown = false;Update(true);
    integers["vrv.editor.path.action"]=16;Update(true);
    Check(nativeUndos==2,"the Undo button works independently after the shortcut is released");
    nativeUndos = 1; // The remaining delegation checks use their original baseline.
    // Schematic view (Shift+F9, viewMode == 8u) handles Ctrl+Z for paths even when EditPath is inactive:
    *reinterpret_cast<std::uint32_t*>(fixtureImage + 0xa87b730) = 8u; // SCHEMATIC view mode
    Vrv185CreatePath("schematic_path", 10, 20);
    Update(true); // snapshots state
    integers["vrv.editor.path.action"] = 16;
    Update(true);
    Check(!fixturePaths.count("schematic_path") && nativeUndos == 1, "Ctrl+Z in Shift+F9 schematic view undos path edit directly");
    *reinterpret_cast<std::uint32_t*>(fixtureImage + 0xa87b730) = 0u; // restore
    controls["EditPath"]=true;
    const auto beforeHeldPathUndo=CapturePaths();
    ExecuteAction(9);const auto afterFirstPathEdit=CapturePaths();
    ExecuteAction(9);
    mockUndoDown=true;
    for(int repeat=0;repeat<8;++repeat) { integers["vrv.editor.path.action"]=16;Update(true); }
    Check(CapturePaths()==afterFirstPathEdit,"held Ctrl+Z undoes one path transaction, not the full path history");
    mockUndoDown=false;Update(true);
    mockUndoDown=true;integers["vrv.editor.path.action"]=16;Update(true);
    Check(CapturePaths()==beforeHeldPathUndo,"second physical Ctrl+Z press undoes the preceding path transaction");
    mockUndoDown=false;Update(true);
    for(int i=0;i<45;++i)Vrv185CreatePath(("custom_"+std::to_string(i)).c_str(),1,2);
    ExecuteAction(20);std::vector<std::string> listed;
    for(int page=0;page<4;++page){for(const auto& name:s_Host.listNames)if(!name.empty())listed.push_back(name);ExecuteAction(19);}
    Check(listed.size()==fixturePaths.size(),"map list paginates every path without a fixed prefix filter");
    Check(std::find(listed.begin(),listed.end(),"custom_44")!=listed.end(),"map list includes arbitrary custom paths");
    ExecuteAction(21);Check(strings["vrv.editor.path.list_page"].find("139")!=std::string::npos,"all 139 presets available in list");
    for(int p=0;p<11;++p)ExecuteAction(19);
    integers["vrv.editor.path.pick"]=6;ExecuteAction(17);
    Check(strings["vrv.editor.path.active"]=="capturegoal16","last preset is selectable without changing map");
    const auto beforeSetup=CapturePaths();ExecuteAction(11);ExecuteAction(16);
    Check(CapturePaths()==beforeSetup,"Auto-Setup is one complete undo transaction");
    Update(true);const auto nativeBefore=CapturePaths();
    mockMouseDown=true;Vrv185SetPathPoint("custom",0,50,60);Update(true);
    Vrv185SetPathPoint("custom",0,70,80);Update(true);mockMouseDown=false;Update(true);
    ExecuteAction(16);Check(CapturePaths()==nativeBefore,"native multi-frame point drag is one undo transaction");
    Vrv185CreatePath("empty",0,0);Vrv185ResizePath("empty",0);
    const auto emptyState=CapturePaths();strings["vrv.editor.path.active"]="empty";ExecuteAction(15);ExecuteAction(6);ExecuteAction(16);
    Check(CapturePaths()==emptyState,"undo deletion preserves an unfinished zero-point path");
    Update(false);Check(removals==1,"editor exit unregisters overlay");
    Update(false);Shutdown();Check(removals==1,"teardown is idempotent");
    controls["EditPath"]=true;Update(true);Check(registrations==2,"editor reopen registers again");
    Shutdown();Check(removals==2,"reopened editor releases callback");
    VirtualFree(fixtureImage,0,MEM_RELEASE);fixtureImage=nullptr;
    std::printf("PASS: EditorPath host (%d checks).\n",checks);
}
