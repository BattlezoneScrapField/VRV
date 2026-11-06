// Reuse the production adapter's existing SDK/OS boundary and input controls.
#define main LegacyInputMain
#include "SatelliteInputHostTests.cpp"
#undef main
#include "SatelliteCameraNative.h"

static float pose[16], projection=0;
static int poses=0, projections=0, finalized=0;
static LONG CALLBACK NativeCrash(EXCEPTION_POINTERS *exception){
    std::fprintf(stderr,"Native fixture exception %08lx at RVA %08lx, operand %p\n",exception->ExceptionRecord->ExceptionCode,
        exception->ContextRecord->Eip-static_cast<DWORD>(reinterpret_cast<std::uintptr_t>(Host().image)),
        reinterpret_cast<void*>(exception->ExceptionRecord->ExceptionInformation[1]));
    return EXCEPTION_CONTINUE_SEARCH;
}
static unsigned char cameraOwner[0xd20], nativeView[0x400];
static double __cdecl NativeSin(double x){return std::sin(x);}
static double __cdecl NativeCos(double x){return std::cos(x);}
static double __cdecl NativeAbs(double x){return std::fabs(x);}
static void __fastcall CapturePose(void*,void*,const float *matrix){std::memcpy(pose,matrix,sizeof(pose));++poses;}
static void __fastcall CaptureProjection(void*,void*){projection=At<float>(0xa87b96c);++projections;}
static void __fastcall Finalize(void*,void*){++finalized;}
static void __fastcall UnexpectedFloor(void*,void*){Check(false,"controlled native camera never enters native terrain query");}
static void Jump(unsigned char *image,unsigned rva,const void *to){
    image[rva]=0xe9;
    *reinterpret_cast<std::int32_t*>(image+rva+1)=static_cast<std::int32_t>(reinterpret_cast<std::intptr_t>(to)-reinterpret_cast<std::intptr_t>(image+rva+5));
}
static void InstallCamera(unsigned char *image){
    using namespace native_camera_fixture;
    for(const auto &constant:Constants)std::memcpy(image+constant.rva,constant.bytes,16);
    const auto delta=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image)-0xde0000u);
    for(const auto &block:Blocks){
        std::memcpy(image+block.rva,block.bytes,block.size);
        for(unsigned i=0;i<block.count;++i)*reinterpret_cast<std::uint32_t*>(image+block.rva+block.relocs[i])+=delta;
    }
    At<void*>(0x3537bc)=reinterpret_cast<void*>(&NativeSin);At<void*>(0x3537c4)=reinterpret_cast<void*>(&NativeCos);
    At<void*>(0x3537dc)=reinterpret_cast<void*>(&NativeAbs);
    Jump(image,0x2be180,reinterpret_cast<void*>(&CaptureProjection));
    Jump(image,0x2be5b0,reinterpret_cast<void*>(&CapturePose));
    Jump(image,0xfb2ef,reinterpret_cast<void*>(&Finalize));
    Jump(image,0x26fd31,reinterpret_cast<void*>(&UnexpectedFloor));
    FlushInstructionCache(GetCurrentProcess(),image,0x350000);
}
static void CameraReset(unsigned char *image,int profile=PROFILE_WASD){
    Reset(image,profile);
    InstallCamera(image);
    At<void*>(0x4c2ec0)=cameraOwner;cameraOwner[0xd16]=75;
    At<void*>(0x5fc298)=nativeView;
    At<float>(0xa87b944)=At<float>(0xa87b948)=0.785398163f;
    At<float>(0xa87b94c)=0;
    At<float>(0x467e68)=1.570796327f;At<float>(0x46760c)=0.785398163f;
    At<float>(0xa87b950)=At<float>(0xa87b954)=At<float>(0xa87b958)=0;
    At<float>(0x467e6c)=-std::numeric_limits<float>::max();At<float>(0x467eb0)=std::numeric_limits<float>::max();
    At<float>(0xa87b970)=-1;
    std::memset(image+0x48e1cc,0,9);
    At<short>(0x8062d8)=At<short>(0x8062dc)=0;
    std::memset(pose,0,sizeof(pose));projection=0;poses=projections=finalized=0;
    Host().satUpdateHook.bridge=image+0x117c7b;
}
static float Radians(float degrees){return degrees*0.017453292519943295f;}
int main(){
    AddVectoredExceptionHandler(1,NativeCrash);
    auto *image=static_cast<unsigned char*>(VirtualAlloc(nullptr,0xa997000,MEM_RESERVE|MEM_COMMIT,PAGE_EXECUTE_READWRITE));
    Check(image!=nullptr,"native camera image allocated");
    // T-676: the view draws the whole map, whatever the game's ODF says (500 m), on the
    // first frame and again if something sets the far plane back; each change rebuilds.
    CameraReset(image);*reinterpret_cast<float*>(nativeView+0x3c4)=500.f;Frame();
    const float wantedFar=SatelliteFarPlane(At<float>(kRvaTerrainMaxX)-At<float>(kRvaTerrainMinX),At<float>(kRvaTerrainMaxZ)-At<float>(kRvaTerrainMinZ));
    Check(*reinterpret_cast<float*>(nativeView+0x3c4)==wantedFar && wantedFar>=3000.f,"Satellite's far plane reaches the whole map");
    const int rebuilt=projections;
    Check(rebuilt>=1,"a new far plane reaches the projection");
    Frame();Check(projections==rebuilt,"an unchanged far plane rebuilds nothing");
    *reinterpret_cast<float*>(nativeView+0x3c4)=500.f;Frame();
    Check(*reinterpret_cast<float*>(nativeView+0x3c4)==wantedFar && projections==rebuilt+1,"a far plane set back is raised again");
    CameraReset(image);Frame();
    Check(poses==1&&finalized==1&&projections==1,"complete original native Update and angle matrix execute");
    Check(Near(projection,Radians(75)),"Game view uses native unsigned-byte FOV");
    CameraReset(image);livePrefs["sat.view"]=1;Frame();
    Check(Near(pose[12],At<Vec3>(kRvaFocusSmooth).x)&&Near(pose[14],At<Vec3>(kRvaFocusSmooth).z),"Top view is vertically above native focus");
    Check(Near(pose[13]-At<Vec3>(kRvaFocusSmooth).y,400),"Top view renders the requested 400m altitude");
    Check(Near(projection,Radians(60)),"Top view uses actual native 60-degree projection");
    Check(cameraOwner[0xd16]==75,"temporary Satellite FOV restores shared FPS owner byte");
    Check(Near(At<float>(0x467eb8),40)&&Near(At<float>(0x467ebc),260),"temporary native height bounds restored");
    CameraReset(image);livePrefs["sat.view"]=2;Frame();
    Check(Near(pose[12]-At<Vec3>(kRvaFocusSmooth).x,-200)&&Near(pose[14]-At<Vec3>(kRvaFocusSmooth).z,-200),"45-degree diagonal view has independently expected horizontal pose");
    Check(Near(pose[13]-At<Vec3>(kRvaFocusSmooth).y,400*std::sqrt(0.5f)),"45-degree native pose has expected vertical component");
    CameraReset(image);livePrefs["sat.view"]=3;livePrefs["sat.pitch"]=90;livePrefs["sat.zoom"]=200;livePrefs["sat.fov"]=80;livePrefs["sat.height"]=700;Frame();
    Check(Near(projection,Radians(40)),"native effective projection is base FOV divided by zoom");
    Check(Near(pose[13]-At<Vec3>(kRvaFocusSmooth).y,700),"custom height exceeds old native default maximum without clipping");
    // Settings keep rendering behind their modal panel; control input is muted.
    controls={"VrvGamePrefs"};livePrefs["sat.fov"]=100;keys={'W',VK_OEM_PLUS};Frame();
    Check(Near(projection,Radians(50)),"FOV edit previews while settings own input");
    Check(Near(Host().camera.target.z,0),"modal settings do not accept camera movement");
    Check(cameraOwner[0xd16]==75,"modal projection also restores FPS FOV");
    At<short>(0x8062d8)=23000;At<short>(0x8062dc)=-23000;Frame();
    Check(At<short>(0x8062d8)==23000&&At<short>(0x8062dc)==-23000,"modal native pan axes are suppressed during Update and restored afterward");
    controls.clear();Frame();
    Check(Near(Host().camera.target.z,0),"native pan held across menu return stays blocked");
    At<short>(0x8062d8)=At<short>(0x8062dc)=0;Frame();
    // Same preset is an explicit re-apply; opening a menu alone is not.
    controls.clear();keys.clear();livePrefs["sat.view"]=2;Frame();
    At<float>(0xa87b950)=At<float>(0xa87b954)=0.2f;Frame();
    Check(Near(At<float>(0xa87b950),0.2f),"ordinary frame preserves player orbit after preset selection");
    livePrefs["sat.viewstamp"]=1;livePrefs["sat.viewcommand"]=1;Frame();
    Check(Near(At<float>(0xa87b950),Radians(45)),"reselecting same preset resets current orbit");
    for(int smooth:{0,40,200}){
        CameraReset(image);livePrefs["sat.view"]=3;Frame();
        livePrefs["sat.pitch"]=90;livePrefs["sat.smoothon"]=smooth?1.0f:0.0f;livePrefs["sat.anglesmooth"]=static_cast<float>(smooth);Frame();
        const float p=At<float>(0xa87b948);
        Check(smooth? p>Radians(45)&&p<Radians(90):Near(p,Radians(90)),"angle smoothing Off and slider amount feed actual native pose");
    }
    CameraReset(image);livePrefs["sat.smooth"]=200;livePrefs["sat.smoothon"]=0;keys={'W'};Frame();
    Check(Near(At<Vec3>(kRvaFocusSmooth).z,Host().camera.target.z),"movement smoothing Off overrides nonzero amount");
    CameraReset(image);livePrefs["sat.view"]=3;livePrefs["sat.smoothon"]=0;Frame();
    At<unsigned char>(0x48e1d0)=1;Frame();
    Check(Near(At<float>(0xa87b950),1.0f/60)&&At<unsigned char>(0x48e1d0)==1,"native orbit command executes once and raw input is restored");
    focused=false;Frame();focused=true;Frame();
    Check(Near(At<float>(0xa87b950),1.0f/60),"orbit held across focus return stays blocked");
    At<unsigned char>(0x48e1d0)=0;Frame();At<unsigned char>(0x48e1d0)=1;Frame();
    Check(Near(At<float>(0xa87b950),2.0f/60),"fresh native orbit command resumes after release");
    At<unsigned char>(0x48e1d0)=0;At<unsigned char>(0x48e1d1)=1;Frame();
    Check(Near(At<float>(0xa87b950),0),"native yaw reset remains functional");
    for(int profile:{PROFILE_CLASSIC,PROFILE_WASD,PROFILE_EDGE}) {
        CameraReset(image,profile);livePrefs["sat.view"]=1;livePrefs["sat.smoothon"]=0;Frame();
        Check(Near(pose[13]-At<Vec3>(kRvaFocusSmooth).y,400),"custom Top pose works in all input profiles");
        livePrefs["sat.view"]=3;livePrefs["sat.height"]=650;Frame();
        Check(Near(At<float>(0xa87b960),650),"custom height Off is immediate in every input profile");
        At<unsigned char>(0x48e1d2)=1;Frame();
        Check(At<float>(0xa87b964)>1&&At<float>(0xa87b95c)<650,"native zoom command changes custom view in every profile");
        Check(At<unsigned char>(0x48e1d2)==1,"custom view restores native zoom byte in every profile");
        At<unsigned char>(0x48e1d2)=0;At<unsigned char>(0x48e1d4)=1;Frame();
        Check(Near(At<float>(0xa87b964),1)&&Near(At<float>(0xa87b95c),650),"native zoom reset uses current custom defaults");
    }
    float smoothed[2]={};
    for(int i=0;i<2;++i){
        CameraReset(image);livePrefs["sat.view"]=3;livePrefs["sat.anglesmooth"]=i?200.0f:40.0f;Frame();
        livePrefs["sat.pitch"]=90;Frame();smoothed[i]=At<float>(0xa87b948);
    }
    Check(smoothed[0]>smoothed[1],"larger smoothing amount creates measurably more angle lag");
    CameraReset(image);livePrefs["sat.view"]=3;livePrefs["sat.minheight"]=300;livePrefs["sat.maxheight"]=500;
    livePrefs["sat.minzoom"]=80;livePrefs["sat.maxzoom"]=120;livePrefs["sat.smoothon"]=0;Frame();
    At<unsigned char>(0x48e1d2)=1;for(int i=0;i<500;++i)Frame();
    Check(Near(At<float>(0xa87b95c),300)&&Near(At<float>(0xa87b964),1.2f),"sustained zoom clamps to custom height/zoom limits");
    At<unsigned char>(0x48e1d2)=0;At<unsigned char>(0x48e1d3)=1;for(int i=0;i<500;++i)Frame();
    Check(Near(At<float>(0xa87b95c),500)&&Near(At<float>(0xa87b964),0.8f),"reverse zoom clamps to the opposite custom bounds");
    CameraReset(image);livePrefs["sat.view"]=1;Frame();
    At<unsigned>(kRvaViewModeTable)=1;OnBeforePlayerWasd();
    Check(cameraOwner[0xd16]==75,"leaving Satellite never leaves a global FOV override");
    livePrefs["sat.view"]=0;At<unsigned>(kRvaViewModeTable)=4;Frame();
    Check(Near(At<float>(0xa87b944),Radians(45))&&Near(At<float>(0xa87b950),0),"Game selected in FPS restores native angles upon Satellite entry");
    Check(Near(projection,Radians(75)),"Game preset restores native FOV after custom view");
    CameraReset(image);keys={VK_OEM_PLUS};Frame();
    const float beforeFocus=Host().camera.zoomTarget;focused=false;Frame();focused=true;Frame();
    Check(Near(Host().camera.zoomTarget,beforeFocus),"fallback zoom key held across focus return stays blocked");
    keys.clear();Frame();keys={VK_OEM_PLUS};Frame();
    Check(Host().camera.zoomTarget>beforeFocus,"fresh fallback zoom key resumes after release");
    CameraReset(image);livePrefs["sat.view"]=3;livePrefs["sat.smoothon"]=0;Frame();
    At<unsigned char>(0x48e1cc)=At<unsigned char>(0x48e1cd)=1;
    At<unsigned char>(0x48e1cf)=At<unsigned char>(0x48e1d0)=1;Frame();
    Check(Near(At<float>(0xa87b944),Radians(45)+0.5f/60)&&Near(At<float>(0xa87b950),-1.0f/60),"opposing orbit commands retain original native priority");
    std::memset(image+0x48e1cc,0,6);
    At<unsigned char>(0x48e1d2)=At<unsigned char>(0x48e1d3)=1;Frame();
    Check(At<float>(0xa87b964)<1,"opposing native zoom commands retain zoom-out priority");
    At<unsigned char>(0x48e1d4)=1;Frame();
    Check(Near(At<float>(0xa87b964),1)&&Near(At<float>(0xa87b95c),400),"native reset overrides opposing held zoom commands");
    CameraReset(image);livePrefs["sat.view"]=3;livePrefs["sat.smoothon"]=0;livePrefs["sat.orbitspd"]=200;Frame();
    At<unsigned char>(0x48e1d0)=1;Frame();
    Check(Near(At<float>(0xa87b950),2.0f/60),"orbit speed slider scales native yaw rate");
    VirtualFree(image,0,MEM_RELEASE);
    std::printf("PASS: %d actual-native Satellite view checks\n",checks);
}
