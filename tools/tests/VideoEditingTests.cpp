#include "VideoEditing.h"
#include "VideoCaptureSettings.h"
#include "VideoCaptureTake.h"
#include <filesystem>
#include <fstream>
#include "AiScriptPause.h"
#include "VideoEditingUi.h"
#include "EngineVideoEditing.h"
#include <cstdio>
#include <cstdlib>
using namespace vrv::video;
static int checks=0,nativeCalls=0,predicates=0;
static void Check(bool ok,const char* why){++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
__declspec(naked) static bool DirtyFalse(const vrv::engine185::Registers*){__asm {
    mov eax,12345600h
    ret
}}
__declspec(naked) static bool DirtyTrue(const vrv::engine185::Registers*){__asm {
    mov eax,12345601h
    ret
}}
static bool __cdecl DirtyFp(const vrv::engine185::Registers* r) {
    ++predicates;Check(r&&r->ecx==0x1234,"native receiver available to HUD predicate");
    unsigned int changed=0x3f80;__asm {
    ldmxcsr changed
    fldz
}return false;
}
static void Gates() {
    auto* image=static_cast<unsigned char*>(VirtualAlloc(nullptr,vrv::messages::EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));Check(image!=nullptr,"reserve relocated PE");
    Check(VirtualAlloc(image,4096,MEM_COMMIT,PAGE_READWRITE)!=nullptr,"commit headers");
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;
    nt->FileHeader.TimeDateStamp=vrv::messages::EngineTimestamp;nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=vrv::messages::EngineImageSize;
    auto* entry=image+PaintRva;Check(VirtualAlloc(image+(PaintRva&~0xfffU),4096,MEM_COMMIT,PAGE_READWRITE)!=nullptr,"commit paint body");
    memcpy(entry,PaintBytes,sizeof(PaintBytes));unsigned char body[]={0xb8,0,0,0,0,0xff,0,0x5e,0x5d,0xc2,4,0};
    const auto counter=reinterpret_cast<std::uintptr_t>(&nativeCalls);memcpy(body+1,&counter,4);memcpy(entry+6,body,sizeof(body));
    DWORD old=0;Check(VirtualProtect(entry,64,PAGE_EXECUTE_READ,&old)!=FALSE,"protect synthetic paint");
    const auto invoke=reinterpret_cast<void (__thiscall*)(void*,void*)>(entry);invoke(reinterpret_cast<void*>(0x1234),nullptr);Check(nativeCalls==1,"baseline native paint");
    bool enabled=true;Gate gate;
    Check(!gate.Install(nullptr,PaintRva,PaintBytes,6,DirtyFalse,4),"reject missing image");
    ++nt->FileHeader.TimeDateStamp;Check(!gate.Install(reinterpret_cast<HMODULE>(image),PaintRva,PaintBytes,6,DirtyFalse,4),"reject unreviewed engine");--nt->FileHeader.TimeDateStamp;
    for(const auto callback:{DirtyFalse,DirtyTrue,DirtyFp}) {
        const int before=nativeCalls;Check(gate.Install(reinterpret_cast<HMODULE>(image),PaintRva,PaintBytes,6,callback,4,&enabled),"install production gate");
        unsigned mxBefore=0,mxAfter=0;int ebxAfter=0,esiAfter=0,ediAfter=0;
        __asm {
            stmxcsr mxBefore
            push ebx
            push esi
            push edi
            mov ebx,11223344h
            mov esi,22334455h
            mov edi,33445566h
            push 0
            mov ecx,1234h
            call invoke
            mov ebxAfter,ebx
            mov esiAfter,esi
            mov ediAfter,edi
            pop edi
            pop esi
            pop ebx
            stmxcsr mxAfter
        }
        Check(nativeCalls==before+(callback==DirtyTrue?0:1),"AL alone determines skip; native ret4 preserves stack");
        Check(ebxAfter==0x11223344&&esiAfter==0x22334455&&ediAfter==0x33445566&&mxBefore==mxAfter,"native registers and FP control survive both branches");
        enabled=false;const int beforeBypass=nativeCalls,predicatesBefore=predicates;
        invoke(reinterpret_cast<void*>(0x1234),nullptr);Check(nativeCalls==beforeBypass+1&&predicates==predicatesBefore,"inactive HUD bypass never calls observer");enabled=true;
        Check(gate.Remove()&&!memcmp(entry,PaintBytes,6),"restore exact native paint bytes");Check(gate.Remove(),"idempotent removal");
    }
    VirtualFree(image,0,MEM_RELEASE);
}
int main() {
    Check(Freeze==1 && AiPause==11 && Config().Key(AiPause)==Control+0x75,
        "AI pause has its own rebindable Ctrl+F6 without renumbering existing video hotkeys");
    int playerTicks=0;
    Check(vrv::aiscript::Toggle(false) && vrv::aiscript::Hold(false,[&]{++playerTicks;}) && playerTicks==1,
        "solo AI pause holds script decisions while still running player controls");
    Check(!vrv::aiscript::Hold(true,[&]{++playerTicks;}) && playerTicks==1,
        "local AI pause cannot suspend multiplayer script decisions");
    Check(vrv::aiscript::Toggle(false) && !vrv::aiscript::Paused(false),"a second press resumes the AI script");
    Check(!vrv::aiscript::Toggle(true) && !vrv::aiscript::Paused(false),"multiplayer refuses the pause toggle");
    vrv::aiscript::Toggle(false);vrv::aiscript::Reset();
    Check(!vrv::aiscript::Paused(false),"mission exit clears transient AI pause");
    Config depth;std::string depthReason;Check(!depth.DepthOptions().enabled&&depth.DepthOptions().encoding==frames::DepthEncoding::Camera,"depth capture defaults to disabled camera Z");
    Check(depth.ChangeDepth("capture.depth.enabled",1,depthReason)&&depth.ChangeDepth("capture.depth.encoding",2,depthReason)&&depth.ChangeDepth("capture.depth.invert",1,depthReason)&&depth.ChangeDepth("capture.depth.samples",2,depthReason),"depth controls select range inversion and maximum MSAA sample");
    Config restoredDepth;Check(Parse(Save(depth),restoredDepth)&&restoredDepth.DepthOptions().enabled&&restoredDepth.DepthOptions().invert&&restoredDepth.DepthOptions().samples==frames::DepthSamples::Maximum,"depth options persist through the existing video profile");
    const auto beforeDepth=Save(depth);Check(!depth.ChangeDepth("capture.depth.near",2000,depthReason)&&Save(depth)==beforeDepth&&!depthReason.empty(),"invalid near/far edit preserves the entire previous configuration");
    Check(!depth.ChangeDepth("capture.depth.encoding",1,depthReason)&&Save(depth)==beforeDepth,"camera distance mode rejects inversion rather than silently changing another preference");
    Check(!depth.ChangeDepth("capture.depth.unknown",1,depthReason)&&!depth.ChangeDepth("capture.depth.far",(std::numeric_limits<float>::infinity)(),depthReason)&&Save(depth)==beforeDepth,"unknown and nonfinite depth edits cannot corrupt saved settings");
    Config preservedDepth=depth;Check(!Parse("VRV-video 1\ncapture.depth.near 2000\ncapture.depth.far 1000\n",preservedDepth)&&Save(preservedDepth)==beforeDepth,"invalid persisted depth range leaves existing settings intact");
    int depthRows=0;for(const auto& row:Rows())if(row.section==10)++depthRows;Check(SectionCount==12&&std::string(Sections[10])=="Depth"&&depthRows==6,"depth has six controls on a dedicated existing-editor tab");
    const auto depthTab=std::find_if(Buttons().begin(),Buttons().end(),[](const Button& b){return b.name=="Tab10";});Check(depthTab!=Buttons().end()&&HitCode(static_cast<float>(depthTab->x+1),static_cast<float>(depthTab->y+1))==20,"depth tab remains reachable through actual shared hit geometry");
    int captureRows=0;for(const auto& row:Rows())if(row.section==11)++captureRows;
    const auto captureTab=std::find_if(Buttons().begin(),Buttons().end(),[](const Button& b){return b.name=="Tab11";});
    Check(SectionCount==12&&std::string(Sections[11])=="Capture"&&captureRows==14&&captureTab!=Buttons().end()&&HitCode(static_cast<float>(captureTab->x+1),static_cast<float>(captureTab->y+1))==21,"capture controls occupy their own reachable editor tab");
    Config capture;const auto captureDefaults=frames::CaptureSettings(capture);std::string captureReason;
    Check(captureDefaults.fps.numerator==60&&captureDefaults.fps.denominator==1,"default capture rate is exactly sixty fps");
    Check(captureDefaults.layers[frames::Composite]&&captureDefaults.layers[frames::World]&&captureDefaults.layers[frames::Objects]&&captureDefaults.layers[frames::Effects]&&captureDefaults.layers[frames::Other]&&captureDefaults.orderedLayers,"default capture separates every main category in ordered passes so the scene recomposes from layers");
    Check(captureDefaults.audio&&captureDefaults.camera&&captureDefaults.hdrLayers&&!captureDefaults.depth.enabled&&captureDefaults.folder.empty(),"default capture keeps sound, camera and the linear float layers its ordered passes need, without a depth layer or folder");
    Check(!frames::ChangeCapture(capture,"free.speed",2,captureReason)&&!frames::ChangeCapture(capture,"capture.unknown",1,captureReason)&&Save(capture)==Save(Config()),"foreign and unknown keys cannot edit capture settings");
    Check(frames::ChangeCapture(capture,"capture.fps",2,captureReason)&&frames::CaptureRate(capture).numerator==30000&&frames::CaptureRate(capture).denominator==1001,"the 29.97 preset keeps the exact 30000/1001 ratio");
    Check(frames::ChangeCapture(capture,"capture.fps",3,captureReason)&&frames::CaptureRate(capture).numerator==30&&frames::CaptureRate(capture).denominator==1,"the exact 30 fps preset exists beside 29.97");
    Check(frames::ChangeCapture(capture,"capture.fps",5,captureReason)&&frames::CaptureRate(capture).numerator==60&&frames::CaptureRate(capture).denominator==1,"preset five is still the 60 fps default");
    Config custom;std::string customReason;
    Check(frames::ChangeCapture(custom,"capture.fps",-1,customReason)&&frames::CaptureSettings(custom).fps.numerator==60000&&frames::CaptureSettings(custom).fps.denominator==1001,"custom frame rate selection starts from the exact NTSC ratio");
    Check(frames::ChangeCapture(custom,"capture.fps.numerator",60500,customReason),"a custom numerator inside the 1-240 fps limit is accepted");
    Check(frames::CaptureSettings(custom).fps.numerator==60500&&frames::CaptureSettings(custom).fps.denominator==1001,"a custom ratio records at its exact rational rate");
    const auto beforeCustom=Save(custom);
    Check(!frames::ChangeCapture(custom,"capture.fps.numerator",1,customReason)&&Save(custom)==beforeCustom&&!customReason.empty(),"a sub-1 fps custom ratio is refused while the previous configuration is kept");
    Config floats;std::string floatReason;
    Check(frames::CaptureSettings(floats).hdrLayers&&!frames::CaptureSettings(floats).Floating(frames::Composite)&&floats.Get("capture.hdr")==0,"ordered passes force linear floating layers without turning the composite into float");
    Check(!frames::ChangeCapture(floats,"capture.ordered",0,floatReason)||floats.Get("capture.hdr")==0,"dropping ordered passes never invents an HDR setting");
    floats=Config();floats.values["capture.ordered"]=0;
    Check(frames::ChangeCapture(floats,"capture.ordered",1,floatReason)&&floats.Get("capture.hdr")==1,"enabling ordered passes raises the HDR row with it");
    Config layers;std::string layerReason;const auto beforeLayers=Save(layers);
    Check(!frames::ChangeCapture(layers,"capture.ordered",0,layerReason)&&Save(layers)==beforeLayers&&!layerReason.empty(),"separate layers refuse to drop ordered passes instead of flattening categories");
    Check(frames::ChangeCapture(layers,"capture.layer.effects",0,layerReason)&&!frames::CaptureSettings(layers).Selected(frames::Effects)&&frames::CaptureSettings(layers).Selected(frames::Composite),"clearing the effect layer keeps the composite and the other categories");
    Config compositeOnly=layers;
    Check(frames::ChangeCapture(compositeOnly,"capture.layer.world",0,layerReason)&&frames::ChangeCapture(compositeOnly,"capture.layer.objects",0,layerReason)&&frames::ChangeCapture(compositeOnly,"capture.layer.other",0,layerReason)&&frames::ChangeCapture(compositeOnly,"capture.ordered",0,layerReason)&&!frames::CaptureSettings(compositeOnly).orderedLayers,"composite-only capture can drop the ordered passes");
    Config savedPath;std::string pathReason;
    Check(savedPath.ChangePath("E:\\capture\\take two",pathReason)&&frames::CaptureSettings(savedPath).folder==frames::fs::u8path("E:\\capture\\take two"),"an entered absolute take folder becomes the real export folder");
    Config restoredPath;Check(Parse(Save(savedPath),restoredPath)&&restoredPath.path=="E:\\capture\\take two"&&frames::CaptureSettings(restoredPath).folder.filename()==L"take two","the take folder survives a profile round trip");
    Check(!savedPath.ChangePath("capture\\take",pathReason)&&!savedPath.ChangePath("E:take",pathReason)&&!savedPath.ChangePath("E:\\capture\\",pathReason)&&!savedPath.ChangePath("E:\\ta*ke",pathReason)&&savedPath.path=="E:\\capture\\take two","relative, drive-relative, trailing-separator and wildcard paths are refused without replacing the stored folder");
    Config preservedPath=savedPath;Check(!Parse("VRV-video 1\ncapture.path=relative\\take\n",preservedPath)&&preservedPath.path=="E:\\capture\\take two","a persisted relative path cannot replace an existing take folder");
    Check(!savedPath.ChangePath("E:\\cap\\t:ake",pathReason)&&!savedPath.ChangePath("E:\\cap\\..\\take",pathReason)&&!savedPath.ChangePath("E:\\cap\\CON",pathReason)&&!savedPath.ChangePath("E:\\cap\\take.",pathReason)&&!savedPath.ChangePath("E:\\cap\\\\take",pathReason)&&savedPath.path=="E:\\capture\\take two","reserved device names, dot components, empty components and a trailing dot are refused without replacing the stored folder");
    const auto takeRoot=std::filesystem::temp_directory_path()/"VRV-take-folder-checks";std::error_code ignored;std::filesystem::remove_all(takeRoot,ignored);
    std::filesystem::create_directories(takeRoot/"take");
    Check(frames::UniqueTakeFolder(takeRoot/"take")==takeRoot/"take","an existing empty take folder is used as entered");
    {std::ofstream marker(takeRoot/"take"/"composite.png");marker<<"x";}
    Check(frames::UniqueTakeFolder(takeRoot/"take")==takeRoot/"take_001","an existing take is never overwritten and gets the first free suffix");
    std::filesystem::create_directories(takeRoot/"take_001");
    Check(frames::UniqueTakeFolder(takeRoot/"take")==takeRoot/"take_001","an empty suffixed folder is reused rather than skipped");
    {std::ofstream marker(takeRoot/"take_001"/"composite.png");marker<<"x";}
    Check(frames::UniqueTakeFolder(takeRoot/"take")==takeRoot/"take_002","a suffix that already holds a take is skipped");
    bool missingParent=false;try{frames::UniqueTakeFolder(takeRoot/"missing"/"take");}catch(const std::exception&){missingParent=true;}
    Check(missingParent,"a take under a missing parent is refused instead of creating a tree");
    Check(std::string(frames::CaptureStateName(frames::CaptureState::Recording))=="RECORDING"&&frames::CaptureStateActive(frames::CaptureState::Finalizing)&&!frames::CaptureStateActive(frames::CaptureState::Complete),"recording states are named and only live states count as active");
    std::filesystem::remove_all(takeRoot,ignored);
    Config config,loaded;Check(Parse(Save(config),loaded)&&Save(config)==Save(loaded),"profile round trip");
    Check(!Parse("VRV-video 1\nfree.speed nan\n",loaded),"reject invalid float");
    Check(!Parse("other 1\n",loaded),"reject foreign profile");
    Check(config.Keep(Reticle)&&config.Keep(MapRadar)&&!config.Keep(Commands)&&!config.Keep(Killfeed),"default filming mask keeps reticle and map radar");
    for(int h=0;h<HudCount;++h) {
        Check(!config.HudVisible(h,false,true),"clean freeview hides all gameplay HUD groups, including killfeed, without manual filming mode");
        Check(config.HudVisible(h,false,false),"leaving freeview restores every ordinary gameplay HUD group");
    }
    config.values["free.cleanHud"]=0;
    Check(config.HudVisible(Killfeed,false,true)&&config.HudVisible(Reticle,false,true),"clean freeview switch restores normal HUD inside freeview");
    Check(!config.HudVisible(Killfeed,true,true)&&config.HudVisible(Reticle,true,true),"manual filming profile remains independent of automatic freeview cleanup");
    config.values.erase("free.cleanHud");
    for(int i=0;i<ActionCount;++i)for(int j=i+1;j<ActionCount;++j)Check(DefaultKeys[i]!=DefaultKeys[j],"default shortcuts unique");
    Check(Matches(Shift+0x74,0x74,Shift)&&!Matches(Shift+0x74,0x74,Shift+Control),"exact modifier matching");
    const auto cfg=UiCfg();Check(cfg.find("Video editing update")==std::string::npos&&cfg.find("VrvVideoEditor")!=std::string::npos,"own panel generated");
    Check(cfg.find("Size(820,432)")!=std::string::npos,"native video window dimensions remain stable");
    for(const auto& size:{std::pair<int,int>{1920,1080},{1280,720},{2560,1440}})
        for(const float scale:{1.f,1.5f,2.f})for(const auto& b:Buttons())for(const int offset:{1,6,10}) {
            // Independent screen oracle uses the actual native WINDOW dimensions,
            // including points in each half of the 12-unit button.
            const int px=static_cast<int>(std::lround((size.first-820*scale)*.5f+(b.x+b.w*.5f)*scale));
            const int py=static_cast<int>(std::lround((size.second-432*scale)*.5f+(b.y+offset)*scale));
            float x=0,y=0;Check(ToPanel(px,py,size.first,size.second,scale,x,y)&&HitCode(x,y)==b.code,
                "rendered button remains clickable across client sizes, HUD scales and both vertical halves");
        }
    Check(HitCode(825,410)==0&&HitCode(741,425)==0&&HitCode(175,385)==0&&HitCode(TabWidth-1,410)==0,
        "outside panel and visible button gaps do not activate nearby controls");
    float panelX=0,panelY=0;Check(!ToPanel(0,0,0,1080,2,panelX,panelY)&&!ToPanel(0,0,1920,1080,0,panelX,panelY),
        "invalid client size and HUD scale cannot dispatch pointer actions");
    for(int section=0;section<SectionCount;++section){int count=0;for(const auto&r:Rows())if(r.section==section)++count;Check(count<=UiRows,"all section rows fit panel");}
    Check(config.Key(SpeedOne)=='Z' && config.Key(SpeedTwo)=='X' && config.Key(SpeedThree)=='C',"three camera speeds default to Z, X and C");
    Check(config.Key(CaptureStart)==Control+0x7a&&config.Key(CaptureStop)==Control+Shift+0x7a&&config.Key(CaptureToggle)==Alt+0x7a,"frame recording defaults to Ctrl+F11, Ctrl+Shift+F11 and Alt+F11");
    for(int a=CaptureStart;a<ActionCount;++a){const auto key="key."+std::to_string(a);int section=-1;for(const auto& row:Rows())if(row.key==key)section=row.section;Check(section==11,"recording shortcuts are rebindable on the Capture tab beside their settings");}
    config.values["speed.preset.0"]=12.5f;config.values["speed.preset.1"]=75;config.values["speed.preset.2"]=400;
    const float previousPod=config.Get("pod.speed");
    Check(config.SelectSpeed(false,0)&&config.Get("free.speed")==12.5f&&config.Get("pod.speed")==previousPod,
        "a preset changes the free camera's normal speed without modifying its pod profile");
    Check(config.SelectSpeed(true,1)&&config.Get("pod.speed")==75&&config.Get("free.speed")==12.5f,
        "a preset changes the pod camera's normal speed independently");
    Check(config.SelectSpeed(false,2)&&config.Get("free.speed")==400,"third preset directly selects its configured speed");
    Config speedReload;Check(Parse(Save(config),speedReload)&&speedReload.Get("free.speed")==400&&
        speedReload.Get("pod.speed")==75&&speedReload.Get("speed.preset.0")==12.5f,"selected base speeds and preset values survive profile reload");
    Check(!config.SelectSpeed(false,-1)&&!config.SelectSpeed(false,3)&&config.Get("free.speed")==400,"invalid speed preset leaves normal speed intact");
    for(int i=0;i<vrv::podphysics::FieldCount;++i)Check(config.Get(vrv::podphysics::Key(i))==-1,"untouched Pod fields retain their actual native values");
    config.values["physics.setAltitude"]=8;config.values["physics.gravity"]=0;Config physicsReload;
    Check(Parse(Save(config),physicsReload)&&physicsReload.Get("physics.setAltitude")==8&&physicsReload.Get("physics.gravity")==0&&physicsReload.Get("physics.accelThrust")==-1,
        "edited Pod physics survives profile reload without overriding unedited fields");
    config.values.erase("free.speed");
    // Independent clock oracle: simulation is wall-time minus offset. Freeze
    // for ten seconds, resume without a catch-up step, then run at 0.25x/4x.
    double wall=100,previous=100,offset=98,simulation=2;
    for(const double scale:{0.,1.,.25,4.,1.}) {
        const double start=wall-offset;
        for(int frame=0;frame<1000;++frame){wall+=.01;offset+=TimeOffset(wall,previous,scale,false);previous=wall;}
        simulation=wall-offset;Check(std::fabs(simulation-start-10*scale)<1e-8,"clock scale and return preserve continuous simulation time");
    }
    Check(TimeOffset(10,9,0,true)==0&&TimeOffset(9,10,0,false)==0,"native pause and backwards counter protected");
    Check(TimeOffset(10,9,100,false)==0,"invalid scale rejected");
    config.values["free.accel"]=0;config.values["free.brake"]=0;config.values["free.angleSmooth"]=0;
    float pose[16]={1,0,0,0,0,1,0,0,0,0,1,0,10,20,30,1};Rig rig;Input input;input.forward=1;
    for(int frame=0;frame<100;++frame)rig.Step(config,false,input,.01,pose);
    Check(std::fabs(pose[14]-90)<.001&&std::fabs(pose[12]-10)<.001,"instant profile follows specified metres per second");
    const float stop=pose[14];rig.Step(config,false,{},.01,pose);Check(pose[14]==stop,"hard braking stops immediately");
    rig.Home();Check(Length(rig.position-Vec{10,20,30})<1e-6,"camera home restores entry position");
    input={};input.mouseX=10000;input.mouseY=-10000;input.roll=1;rig.Step(config,false,input,.01,pose);
    Vec right{pose[0],pose[1],pose[2]},up{pose[4],pose[5],pose[6]},front{pose[8],pose[9],pose[10]};
    Check(std::fabs(Length(right)-1)<1e-6&&std::fabs(Length(up)-1)<1e-6&&std::fabs(Length(front)-1)<1e-6,"large aim changes retain orthonormal camera basis");
    Check(rig.pitch<=89&&rig.pitch>=-89,"pitch limits hold without the pole option");
    // A flick over half a turn must keep turning the way the mouse moved: the
    // smoothed path used to pick the short way round and spin the camera back.
    config.values["free.angleSmooth"]=.4f;rig.Home();const double before=rig.shownYaw;input={};input.mouseX=3000;
    for(int frame=0;frame<8;++frame)rig.Step(config,false,input,.01,pose);
    Check(rig.shownYaw-before>10,"a flick past half a turn keeps its direction under smoothing");
    config.values["free.angleSmooth"]=0;config.values["free.pitchWrap"]=1;rig.Home();input={};input.mouseY=-4000;
    for(int frame=0;frame<20;++frame)rig.Step(config,false,input,.01,pose);
    Check(rig.pitch>90&&std::fabs(rig.shownPitch-rig.pitch)<1e-9,"the free camera crosses the pole when the option is on");
    config.values["free.pitchWrap"]=0;config.values["free.zoomSmooth"]=.5f;rig.SetFov(75);input={};input.zoom=1;
    rig.Step(config,false,input,.01,pose);
    Check(rig.fov>75&&rig.shownFov>75&&rig.shownFov<rig.fov,"zoom eases the lens instead of snapping");
    for(int frame=0;frame<200;++frame)rig.Step(config,false,input,.01,pose);
    // A held zoom settles at the smoothing time's own lag: rate * seconds.
    Check(rig.shownFov<rig.fov&&std::fabs((rig.fov-rig.shownFov)-25*.5)<1,"zoom smoothing lags a held lens by its own time constant");
    input={};for(int frame=0;frame<300;++frame)rig.Step(config,false,input,.01,pose);
    Check(std::fabs(rig.shownFov-rig.fov)<.1,"released zoom settles exactly on the lens");
    Gates();std::printf("PASS: %d video settings, camera, clock and executed x86 HUD gate checks.\n",checks);
}
