// Included by the public185 camera fixture after CHECK is defined.
static const vrv::marker::Point *traceFrom=nullptr,*traceDirection=nullptr;
static void* traceExcluded=nullptr;
static unsigned traceMode=0;
__declspec(naked) static void TraceFixture() {
    __asm {
        mov traceFrom,ecx
        mov traceDirection,edx
        mov eax,[esp+16]
        mov traceExcluded,eax
        mov eax,[esp+20]
        mov traceMode,eax
        mov eax,[esp+4]
        mov dword ptr [eax],0x41c80000
        mov eax,[esp+8]
        mov dword ptr [eax],0
        mov dword ptr [eax+4],0x3f800000
        mov dword ptr [eax+8],0
        mov eax,[esp+12]
        test eax,eax
        jz noObject
        mov dword ptr [eax],0x12340000
    noObject:
        mov eax,0xaabbcc01
        ret
    }
}
// The player's camera: 0x335d60 thiscall(camera+0x1a0; out, in) and
// 0x2270b thiscall(camera; out, in), both ret 8 (fastcall with a dummy EDX).
static const void *viewMatrix=nullptr,*screenCamera=nullptr;
static void __fastcall ViewFixture(void* matrix,void*,vrv::marker::Point* out,const vrv::marker::Point* in){viewMatrix=matrix;*out=*in;}
static void __fastcall ScreenFixture(void* camera,void*,vrv::marker::Point* out,const vrv::marker::Point* in){screenCamera=camera;*out={in->x+100,in->y+200,.5f};}
alignas(16) static unsigned char viewCamera[0x400];
__declspec(naked) static void TraceNearFixture() {
    __asm mov eax,[esp+4]
    __asm mov dword ptr [eax],0x3d4ccccd
    __asm mov eax,0xaabbcc01
    __asm ret
}
__declspec(naked) static void TraceMissFixture(){__asm mov eax,0xaabbcc00 __asm ret}
static vrv::marker::Vertex surfaceVertices[280];
static std::uint16_t surfaceIndices[420];
static unsigned char surfaceItem[0x140];
static int surfaceDraws=0,surfaceFollowers=0;
static bool surfaceRoom=true;
static bool __fastcall SurfaceRoom(int,int){return surfaceRoom;}
__declspec(naked) static void SurfaceVertices() {
    __asm {
        mov eax,[esp+8]
        mov dword ptr [eax],0
        mov eax,[esp+12]
        mov dword ptr [eax],1
        lea eax,surfaceVertices
        ret
    }
}
__declspec(naked) static void SurfaceIndices() {
    __asm {
        mov dword ptr [edx],0
        mov eax,[esp+4]
        mov dword ptr [eax],2
        lea eax,surfaceIndices
        ret
    }
}
static void __fastcall SurfaceUnlock(int){}
static void* __stdcall SurfaceAllocate(unsigned){return surfaceItem;}
static void* __fastcall SurfaceConstruct(void* item,void*){return item;}
static void __fastcall SurfaceMaterial(void*,void*,int,int,unsigned,int){}
static void __fastcall SurfaceDraw(void*,void*,int,int,int,int vertices,int,int,int triangles){CHECK(vertices==240 && triangles==120);++surfaceDraws;}
static void __fastcall SurfaceFinish(void*,void*){}
static int __fastcall SurfaceSprite(const char*){return 0;}
static void SurfaceCamera(vrv::marker::Point& camera){camera={0,10,-20};}
static void SurfaceFollower(){++surfaceFollowers;}
static void RunThirdPersonNativeChecks(unsigned char* fake) {
    using vrv::marker::Point;
    const auto close=[](float a,float b){return std::fabs(a-b)<.0001f;};
    float body[16]={0,1,0,0,-1,0,0,0,0,0,1,0,10,20,30,1}; // 90-degree roll
    float pose[16]={1,0,0,0,0,1,0,0,0,0,1,0,10,25,10,1};
    float before[16];memcpy(before,pose,64);
    const float aim[]={0,.6f,.8f};
    CHECK(!AdjustCamera(pose,body,aim,false,false) && !memcmp(before,pose,64));
    CHECK(AdjustCamera(pose,body,aim,true,false));
    CHECK(close(pose[9],.6f) && close(pose[10],.8f) && pose[8]==0);
    CHECK(pose[12]==10 && pose[13]==25 && pose[14]==10); // Y unlock does not move camera or yaw
    for(float yaw:{0.f,.7853982f,1.5707963f}) {
        const float turnedAim[]={std::sin(yaw)*.8660254f,.5f,std::cos(yaw)*.8660254f};
        memcpy(pose,before,64);CHECK(AdjustCamera(pose,body,turnedAim,true,false));
        CHECK(close(pose[9],.5f) && close(pose[10],.8660254f) && close(pose[8],0));
    }
    memcpy(pose,before,64);CHECK(AdjustCamera(pose,body,aim,false,true));
    CHECK(pose[0]==0 && pose[1]==1 && pose[4]==-1 && pose[5]==0); // body roll retained
    CHECK(close(pose[12],5) && close(pose[13],20) && close(pose[14],10)); // rigidly behind
    CHECK(close(Dot({pose[0],pose[1],pose[2]},{pose[8],pose[9],pose[10]}),0));
    body[8]=std::numeric_limits<float>::quiet_NaN();
    CHECK(!AdjustCamera(pose,body,aim,false,true));body[8]=0;
    Point origin{1,2,3},direction{0,0,1},normal{};float distance=100;
    sceneTrace=&TraceFixture;unsigned stackBefore=0,stackAfter=0;
    __asm mov stackBefore,esp
    const bool hit=Trace(origin,direction,distance,normal,reinterpret_cast<void*>(0x12345678));
    __asm mov stackAfter,esp
    CHECK(hit && stackBefore==stackAfter);CHECK(traceFrom==&origin && traceDirection==&direction);
    CHECK(traceExcluded==reinterpret_cast<void*>(0x12345678) && traceMode==1);
    CHECK(distance==25 && normal.x==0 && normal.y==1 && normal.z==0);
    void* surfaceObject=nullptr;
    CHECK(Trace(origin,direction,distance,normal,nullptr,&surfaceObject) && surfaceObject==reinterpret_cast<void*>(0x12340000));
    sceneTrace=&TraceMissFixture;CHECK(!Trace(origin,direction,distance,normal,nullptr));sceneTrace=&TraceFixture;
    // Projection uses the player's view camera (*(image+0x5fc298)), never
    // RadarCam (*(image+0x48ed58)), and refuses points at or behind the eye.
    image=fake;viewTransform=&ViewFixture;screenProject=&ScreenFixture;Point pixel{};
    *reinterpret_cast<float*>(viewCamera+0x18c)=1;*reinterpret_cast<float*>(viewCamera+0x19c)=0;
    *reinterpret_cast<void**>(fake+0x48ed58)=nullptr;*reinterpret_cast<void**>(fake+0x5fc298)=viewCamera;
    CHECK(Project({30,40,50},pixel) && pixel.x==130 && pixel.y==240 && viewMatrix==viewCamera+0x1a0 && screenCamera==viewCamera);
    CHECK(!Project({-200,40,50},pixel));
    CHECK(!Project({30,40,-5},pixel) && !Project({30,40,.005f},pixel));
    *reinterpret_cast<float*>(viewCamera+0x19c)=10;CHECK(Project({30,40,-5},pixel));*reinterpret_cast<float*>(viewCamera+0x19c)=0;
    *reinterpret_cast<void**>(fake+0x5fc298)=nullptr;CHECK(!Project({30,40,50},pixel));
    *reinterpret_cast<void**>(fake+0x5fc298)=viewCamera;
    // Exercise the real observer against a visual-world snapshot and stack
    // layout, ensuring it neither modifies body state nor a disabled view.
    *reinterpret_cast<int*>(fake+0x45d730)=1;
    reinterpret_cast<int*>(fake+0xa87b730)[1]=2;
    unsigned char player[0x150]={};memcpy(player+0x50,body,64);
    *reinterpret_cast<void**>(fake+0x48d8c8)=player;
    memcpy(fake+0x476f00,aim,12);
    alignas(16) unsigned char stack[0x100]={};auto* camera=reinterpret_cast<float*>(stack+0x50);
    memcpy(camera,before,64);vrv::engine185::Registers registers{};
    registers.esp=static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(stack)-4);
    SetValues({});CameraPose(&registers);CHECK(!memcmp(camera,before,64));
    views[1].yUnlock=1;CameraPose(&registers);CHECK(close(camera[9],.6f) && close(camera[10],.8f));
    CHECK(!memcmp(player+0x50,body,64));
    views[1].rigid=1;views[1].yUnlock=0;sceneTrace=TraceNearFixture;memcpy(camera,before,64);CameraPose(&registers);
    CHECK(close(camera[12],body[12]) && close(camera[13],body[13]) && close(camera[14],body[14])); // no crossing a .05m hit
    CHECK(simulationPoses>0); // the quaternion-less body keeps the simulation pose
    {
        // The rigid camera anchors on the craft as drawn this frame: halfway
        // between the turns' positions, not on the 20 Hz simulation matrix.
        unsigned char drawn[0x150]={};const float level[16]={1,0,0,0,0,1,0,0,0,0,1,0,10,20,30,1};
        memcpy(drawn+0x50,level,64);
        const float still[4]={1,0,0,0},previousTurn[3]={8,20,30},currentTurn[3]={10,20,30};
        memcpy(drawn+0xd0,still,16);memcpy(drawn+0xe0,still,16);memcpy(drawn+0x130,previousTurn,12);memcpy(drawn+0x13c,currentTurn,12);
        *reinterpret_cast<unsigned*>(drawn+0xfc)=0x40;*reinterpret_cast<float*>(fake+0x48c8dc)=.5f;
        *reinterpret_cast<void**>(fake+0x48d8c8)=drawn;sceneTrace=TraceMissFixture;smoothers[1]={};lastPose[1]=0;
        // The native anchor is the simulation place (image+0x476f10); Shift+F3
        // orbits it 5 m up and 20 m back at the zoom image+0xa86311c (T-844).
        const float anchor[3]={10,20,30};memcpy(fake+0x476f10,anchor,12);
        *reinterpret_cast<float*>(fake+0xa86311c)=std::hypot(5.f,20.f);
        const unsigned drawnBefore=drawnPoses;memcpy(camera,before,64);CameraPose(&registers);
        CHECK(drawnPoses==drawnBefore+1 && close(camera[12],9) && close(camera[13],25) && close(camera[14],10));
        CHECK(smoothers[1].proven);
        views[1].lift=3;smoothers[1]={};lastPose[1]=0;memcpy(camera,before,64);CameraPose(&registers);
        CHECK(close(camera[13],28));views[1].lift=0;
        // The orbit turned aside, and cut short by the ground: still locked
        // behind the drawn craft at the full zoom.
        const float aside[16]={1,0,0,0,0,1,0,0,0,0,1,0,10-20*.4f,20+5*.4f,30,1}; // orbit 90 degrees aside, 40 % left
        memcpy(camera,aside,64);CameraPose(&registers);
        CHECK(close(camera[12],9) && close(camera[13],25) && close(camera[14],10));
        // Shift+F2: the configured offset (0, 3, -10) at image+0x6d8494 in a
        // pose that carries the look pitch; the camera stays 3 up, 10 back.
        reinterpret_cast<int*>(fake+0xa87b730)[1]=1;views[0].rigid=1;smoothers[0]={};lastPose[0]=0;
        const float offset[3]={0,3,-10};memcpy(fake+0x6d8494,offset,12);
        for(float look:{-.4f,.5f}) {
            const float c=std::cos(look),s=std::sin(look);
            const float chase[16]={1,0,0,0,0,c,-s,0,0,s,c,0,10,20+3*c-10*s,30-3*s-10*c,1};
            memcpy(camera,chase,64);CameraPose(&registers);
            CHECK(close(camera[12],9) && close(camera[13],23) && close(camera[14],20));
        }
        CHECK(smoothers[0].proven);
        reinterpret_cast<int*>(fake+0xa87b730)[1]=2;views[0].rigid=0;
        *reinterpret_cast<void**>(fake+0x48d8c8)=player;
    }
    sceneTrace=TraceFixture;
    vrv::engine185::PublishThirdPersonReticle(20,30,1,2,7,GetTickCount64());
    CHECK(vrv::engine185::reticlePresentation.thirdPerson.valid);
    vrv::marker::markerImage=nullptr;Render();CHECK(!vrv::engine185::reticlePresentation.thirdPerson.valid);
    // Full production Render -> trace -> mesh submission -> projection -> HUD.
    // The actual hit is 25m away; the fallback slider is only 10m.
    SetValues({});views[1].distance=10;
    *reinterpret_cast<int*>(fake+0xa87cbd8)=1;*reinterpret_cast<int*>(fake+0xa8b2ecc)=1;
    auto* sprite=fake+0xa8b5ed0;memset(sprite,0,48);
    for(int offset:{4,12,20,28})*reinterpret_cast<float*>(sprite+offset)=.5f;
    float laser[16]={1,0,0,0,0,1,0,0,0,0,100,0,3,4,5,1};memcpy(fake+0x828160,laser,64);
    vrv::marker::backend={reinterpret_cast<void*>(SurfaceRoom),reinterpret_cast<void*>(SurfaceVertices),reinterpret_cast<void*>(SurfaceUnlock),
        reinterpret_cast<void*>(SurfaceIndices),reinterpret_cast<void*>(SurfaceUnlock),reinterpret_cast<void*>(SurfaceAllocate),
        reinterpret_cast<void*>(SurfaceConstruct),reinterpret_cast<void*>(SurfaceMaterial),reinterpret_cast<void*>(SurfaceDraw),
        reinterpret_cast<void*>(SurfaceFinish),reinterpret_cast<void*>(SurfaceSprite)};
    vrv::marker::markerImage=fake;vrv::marker::cameraPosition=SurfaceCamera;vrv::marker::whiteSprite=0;
    vrv::engine185::reticlePresentation.callback=SurfaceFollower;
    const int follows=surfaceFollowers;Render();
    CHECK(surfaceDraws==1 && surfaceFollowers==follows+1);
    const auto& anchor=vrv::engine185::reticlePresentation.thirdPerson;
    CHECK(anchor.valid && anchor.x==103 && close(anchor.y,204.06f));
    CHECK(vrv::engine185::reticlePresentation.thirdWorld==1 && vrv::engine185::reticlePresentation.thirdMode==2);
    // The ring stands on the eye ray a little before the hit (Pull), so the
    // target's mesh cannot hide it; its screen place stays the hit's.
    for(int i=0;i<240;++i)CHECK(surfaceVertices[i].z>25 && surfaceVertices[i].z<28 && surfaceVertices[i].y>4.4f);
    surfaceRoom=false;Render();CHECK(!anchor.valid);surfaceRoom=true;
    {
        // Two weapons: one merged ring by default, one ring each when One
        // reticle is off. The merged ring sits on the mean laser.
        float left[16]={1,0,0,0,0,1,0,0,0,0,100,0,2,4,5,1},right[16]={1,0,0,0,0,1,0,0,0,0,100,0,4,4,5,1};
        memcpy(fake+0x828160,left,64);memcpy(fake+0x828160+64,right,64);*reinterpret_cast<int*>(fake+0xa87cbd8)=2;
        int draws=surfaceDraws;Render();CHECK(surfaceDraws==draws+1 && anchor.valid && anchor.x==103);
        views[1].single=0;draws=surfaceDraws;Render();CHECK(surfaceDraws==draws+2 && anchor.valid && anchor.x==102);
        views[1].single=1;*reinterpret_cast<int*>(fake+0xa87cbd8)=1;memcpy(fake+0x828160,laser,64);
    }
    const int ringDraws=surfaceDraws;
    views[1].bz1=0;Render();CHECK(anchor.valid && anchor.y==204 && surfaceDraws==ringDraws); // native sight still supports hits
    reinterpret_cast<int*>(fake+0xa87b730)[1]=0;Render();CHECK(!anchor.valid);
    vrv::engine185::reticlePresentation.callback=nullptr;
    vrv::marker::markerImage=nullptr;vrv::marker::cameraPosition=nullptr;
    image=nullptr;sceneTrace=viewTransform=screenProject=nullptr;
}
