#include "EngineThirdPerson.h"
#include <cstdio>
#include <fstream>
#include <iterator>
#include <vector>
#include <limits>
using namespace vrv::thirdperson;
static int checks=0,failed=0,laserCalls=0,registryDummy=0;
#define CHECK(x) do{++checks;if(!(x)){++failed;printf("FAIL %d: %s\n",__LINE__,#x);}}while(0)
static float gotWeight=0;static unsigned gotContext=0;
static float spriteX=0,spriteY=0;
static unsigned spriteId=0,spriteColor=0,spriteFlags=0;
__declspec(naked) static void SpriteFixture() {
    __asm {
        mov gotContext,ecx
        mov spriteId,edx
        movss spriteX,xmm3
        mov eax,[esp+4]
        mov spriteColor,eax
        mov eax,[esp+8]
        mov spriteY,eax
        mov eax,[esp+12]
        mov spriteFlags,eax
        ret
    }
}
__declspec(naked) static void SlerpFixture() {
    __asm movss gotWeight,xmm3
    __asm mov gotContext,ecx
    __asm ret 8
}
static void __fastcall LaserFixture(void*,void*){++laserCalls;}
static float committedCockpit[16];
static void* committedCamera=nullptr;
static void __fastcall CockpitCommitFixture(void* camera,void*,const float* pose) {
    committedCamera=camera;
    memcpy(committedCockpit,pose,sizeof(committedCockpit));
}
static bool CallBlend(void* function,float weight) {
    unsigned before=0,after=0;
    __asm {
        mov before,esp
        push 22
        push 11
        mov ecx,0x12345678
        movss xmm3,weight
        call function
        mov after,esp
    }
    return before==after && gotContext==0x12345678;
}
#include "ThirdPersonNativeChecks.h"
static void EmbeddedImage(unsigned char* fake) {
    // Frozen public185 capture preimages. This path tests local hooks and ABI
    // fixtures, not the engine implementation supplied by an external capture.
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(fake);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(fake+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=vrv::messages::EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=vrv::messages::EngineImageSize;
    struct Site {unsigned rva,size;unsigned char bytes[46];};
    const Site frozen[]={
        {0x116017,5,{0xe8,0x84,0x0e,0x22,0x00}},
        {0x112a10,5,{0xe8,0x8b,0x44,0x22,0x00}},
        {0x1b0da4,5,{0xe8,0x2e,0x6e,0x07,0x00}},
        {0x11493c,5,{0xe8,0x6f,0x9c,0x1a,0x00}},
        {0x114bbe,5,{0xe8,0xed,0x99,0x1a,0x00}},
        {0x14f032,9,{0x8b,0xc1,0x8b,0x0d,0x98,0xd8,0x26,0x01,0x85}},
        {0x14f047,9,{0x8b,0xc1,0x8b,0x0d,0x98,0xd8,0x26,0x01,0x85}},
        {0x271d6b,23,{0x6a,0x08,0x68,0xa8,0,0,0,0xb8,0x0a,0xa0,0x12,0x01,0xe8,0xbc,0x6f,0x0c,0,0x89,0x55,0xb4,0x89,0x4d,0xb0}},
        {0x335d60,9,{0x55,0x8b,0xec,0x83,0xe4,0xf0,0x83,0xec,0x28}},
        {0x2270b,10,{0x55,0x8b,0xec,0x56,0x8b,0x75,0x0c,0x57,0x8b,0xf9}},
        {0x28182f,11,{0x55,0x8b,0xec,0x83,0xec,0x48,0xf3,0x0f,0x11,0x5d,0xdc}},
        {0x116228,6,{0x8d,0x44,0x24,0x50,0x8b,0xce}},
        {0x112b80,5,{0x8d,0x44,0x24,0x50,0x50}}
    };
    for(const auto& site:frozen)memcpy(fake+site.rva,site.bytes,site.size);
}
// T-1084: the Archer's folding eye. The gun turns it about the hull's right
// axis; the angles are what the cockpit showed in play (probe archerview-1),
// before the fix, after UprightEye's half turn.
static void EyeOn(const float* body,float degrees,float* pose) {
    const float c=std::cos(degrees/57.29578f),s=std::sin(degrees/57.29578f);
    memcpy(pose,body,64);
    for(int i=0;i<3;++i) {
        pose[8+i]=body[8+i]*c+body[4+i]*s; // pitched up by that much
        pose[4+i]=body[4+i]*c-body[8+i]*s;
        pose[12+i]=body[12+i]+body[4+i]*2;
    }
}
static float PitchOn(const float* body,const float* pose) {
    const auto dot=[](const float* a,const float* b){return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];};
    return std::atan2(dot(pose+8,body+4),dot(pose+8,body+8))*57.29578f;
}
static void FoldingEyeChecks() {
    // A hull that heads away and leans, not the identity.
    const float a=.7f,b=.2f;
    const vrv::marker::Point front{std::sin(a)*std::cos(b),std::sin(b),std::cos(a)*std::cos(b)},right{std::cos(a),0,-std::sin(a)},up=Cross(front,right);
    const float body[16]={right.x,right.y,right.z,0, up.x,up.y,up.z,0, front.x,front.y,front.z,0, 50,10,-70,1};
    int craft=0,other=0;float pose[16],out[16];const float tick=1/60.f;
    struct Key {float t;int state;float pitch;};
    const auto play=[&](EyeFold& fold,const std::vector<Key>& keys,float& worst,float& step,float& last,bool& basis) {
        worst=step=0;basis=true;bool first=true;
        for(float t=keys.front().t;t<=keys.back().t;t+=tick) {
            size_t k=0;while(k+2<keys.size() && keys[k+1].t<=t)++k;
            const float share=(std::min)((t-keys[k].t)/(keys[k+1].t-keys[k].t),1.f);
            // Degrees may pass the vertical: 85 and -84 are one swing over the top.
            EyeOn(body,keys[k].pitch+(keys[k+1].pitch-keys[k].pitch)*share,pose);
            memcpy(out,pose,64);LevelEye(fold,&craft,keys[k].state,tick,body,pose,out);
            const float pitch=PitchOn(body,out);
            if(!first)step=(std::max)(step,std::fabs(pitch-last));
            first=false;last=pitch;worst=(std::max)(worst,std::fabs(pitch));
            const vrv::marker::Point r{out[0],out[1],out[2]},u{out[4],out[5],out[6]},f{out[8],out[9],out[10]},c=Cross(u,f);
            if(!(std::fabs(Dot(u,f))<1e-4f) || !(std::fabs(Dot(f,f)-1)<1e-4f) || !(Dot(c,r)>.9999f) || out[12]!=pose[12] || out[13]!=pose[13] || out[14]!=pose[14])basis=false;
        }
    };
    float worst=0,step=0,last=0;bool basis=false;
    {
        // Down: in flight, Deploy, over the vertical, deployed with the gun at 2 degrees.
        EyeFold fold;
        play(fold,{{0,0,0},{1,1,0},{1.5f,1,-84},{1.51f,1,85},{2.1f,1,2},{9,2,2},{12,2,2}},worst,step,last,basis);
        CHECK(basis && worst<3 && step<1 && std::fabs(last-2)<.01f && !fold.level);
        // A deployed eye is the gun's own, aimed anywhere.
        EyeOn(body,35,pose);CHECK(!LevelEye(fold,&craft,2,tick,body,pose,out));
        // Up: the state is folded at once, the gun needs 3.6 s more.
        play(fold,{{0,2,2},{.5f,0,2},{1.1f,0,85},{1.11f,0,-84},{3.6f,0,-4},{4.4f,0,0},{6,0,0}},worst,step,last,basis);
        CHECK(basis && step<3 && std::fabs(last)<.01f && !fold.level);
        // Settled in flight, the eye's own look is left alone.
        EyeOn(body,8,pose);CHECK(!LevelEye(fold,&craft,0,tick,body,pose,out));
    }
    {
        // Aimed high when it lifts off: the view glides level, no jump.
        EyeFold fold;EyeOn(body,50,pose);CHECK(!LevelEye(fold,&craft,2,tick,body,pose,out));
        play(fold,{{0,2,50},{.5f,0,50},{1.5f,0,120},{4,0,360},{8,0,360}},worst,step,last,basis);
        CHECK(basis && worst<50.1f && step<4 && std::fabs(last)<.01f);
        // Boarded while the gun moves: level from the first tick.
        EyeOn(body,-60,pose);CHECK(LevelEye(fold,&other,0,tick,body,pose,out) && std::fabs(PitchOn(body,out))<.01f);
        EyeFold boarded;CHECK(LevelEye(boarded,&craft,1,tick,body,pose,out) && std::fabs(PitchOn(body,out))<.01f);
        // Boarded deployed: the gun's eye at once.
        EyeFold deployed;CHECK(!LevelEye(deployed,&craft,2,tick,body,pose,out) && !LevelEye(deployed,&craft,2,tick,body,pose,out));
        // A pose that is none passes by.
        pose[8]=std::numeric_limits<float>::quiet_NaN();CHECK(!LevelEye(deployed,&craft,1,tick,body,pose,out) && !deployed.craft);
        EyeOn(body,0,pose);CHECK(!LevelEye(deployed,nullptr,1,tick,body,pose,out));
    }
}
int main(int argc,char**argv) {
    FoldingEyeChecks();
    SetValues({});CHECK(!views[0].bobble && !views[1].bobble && views[0].bz1);
    // T-1061: the cockpit's own switch defaults Off (the eye is held on the
    // hull) and takes the same 0/1 shape as the F2/F3 switches.
    CHECK(cockpitBobble==0);
    SetValues({{"third.f1.bobble",1.f}});
    CHECK(cockpitBobble==1);
    SetValues({{"third.f1.bobble",-3.f}});
    CHECK(cockpitBobble==0);
    SetValues({{"third.f1.bobble",2.f}});
    CHECK(cockpitBobble==1);
    CHECK(!views[0].yUnlock && !views[1].yUnlock && !views[0].rigid && !views[1].rigid);
    CHECK(!views[0].laser && views[1].single==1 && views[0].size==100 && views[1].pitch==30 && !views[0].roll && !views[1].smooth && !views[0].lift);
    SetValues({{"third.f2.size",9999.f},{"third.f3.size",1.f},{"third.f2.smooth",100.f},{"third.f3.lift",-5.f},
        {"third.f2.pitch",250.f},{"third.f3.single",0.f},{"third.f2.laser",1.f},{"third.f3.roll",55.f},{"third.f2.lift",7.f}});
    CHECK(views[0].size==400 && views[1].size==25 && views[0].smooth==95 && !views[1].lift && views[0].lift==7);
    CHECK(views[0].pitch==100 && !views[1].single && views[0].single==1 && views[0].laser==1 && !views[1].laser && views[1].roll==55);
    SetValues({{"third.f2.bobble",1.f},{"third.f3.distance",250.f},{"third.f3.hue",300.f}});
    CHECK(views[0].bobble==1 && views[1].bobble==0 && views[0].distance==150 && views[1].distance==250 && views[1].hue==300);
    CHECK(Index(0)==-1 && Index(1)==0 && Index(2)==1 && Index(4)==-1);
    SetValues({{"third.f2.distance",-4.f},{"third.f3.hue",999.f},{"third.f3.distance",std::numeric_limits<float>::quiet_NaN()}});
    CHECK(views[0].distance==10 && views[1].hue==359 && views[1].distance==150);
    SetValues({{"third.f2.yunlock",1.f},{"third.f3.rigid",1.f}});
    CHECK(views[0].yUnlock==1 && !views[1].yUnlock && !views[0].rigid && views[1].rigid==1);
    SetValues({{"third.f2.yunlock",99.f},{"third.f3.yunlock",-3.f},{"third.f2.rigid",std::numeric_limits<float>::infinity()},{"third.f3.rigid",99.f}});
    CHECK(views[0].yUnlock==1 && !views[1].yUnlock && !views[0].rigid && views[1].rigid==1);
    float transform[16]={1,0,0,0,0,1,0,0,0,0,500,0,0,0,0,1};
    vrv::marker::Mesh mesh;Settings settings;settings.distance=100;
    CHECK(Build(transform,{0,10,-20},settings,.5f,.5f,mesh));CHECK(mesh.vertexCount==84 && mesh.indexCount==126);
    for(int i=0;i<mesh.vertexCount;++i) {
        const auto& v=mesh.vertices[i];CHECK(std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z));
        CHECK(v.r==0 && v.g==1 && v.b==0 && v.a==1);CHECK(v.z<=101.f);
    }
    transform[10]=50;CHECK(Build(transform,{0,10,-20},settings,.5f,.5f,mesh));
    for(int i=0;i<mesh.vertexCount;++i)CHECK(mesh.vertices[i].z<=51.f);
    settings.bz1=0;CHECK(!Build(transform,{0,10,-20},settings,.5f,.5f,mesh));
    settings.bz1=1;transform[10]=std::numeric_limits<float>::infinity();CHECK(!Build(transform,{0,10,-20},settings,.5f,.5f,mesh));
    settings.hue=0;settings.distance=10;
    const vrv::marker::Point hit{35,12,900};
    for(const auto normal:{vrv::marker::Point{0,1,0},vrv::marker::Point{0,0,-1},vrv::marker::Point{0,.6f,.8f}}) {
        const vrv::marker::Point camera{hit.x+normal.x*100,hit.y+normal.y*100,hit.z+normal.z*100};
        vrv::marker::Point visibleCenter{};
        CHECK(BuildSurface(hit,normal,camera,settings,.25f,.75f,mesh,&visibleCenter));
        CHECK(std::fabs(visibleCenter.x-hit.x-normal.x*.06f)<.0001f &&
            std::fabs(visibleCenter.y-hit.y-normal.y*.06f)<.0001f && std::fabs(visibleCenter.z-hit.z-normal.z*.06f)<.0001f);
        CHECK(mesh.vertexCount==240 && mesh.indexCount==360 && mesh.vertexCount<=280 && mesh.indexCount<=420);
        float centerX=0,centerY=0,centerZ=0;
        for(int i=0;i<mesh.vertexCount;++i) {
            const auto& vertex=mesh.vertices[i];
            CHECK(std::isfinite(vertex.x) && std::isfinite(vertex.y) && std::isfinite(vertex.z));
            CHECK(std::fabs((vertex.x-hit.x)*normal.x+(vertex.y-hit.y)*normal.y+(vertex.z-hit.z)*normal.z-(Pull(100)+.04f+(i/80)*.01f))<.0005f);
            CHECK(vertex.a==1 && vertex.u==.25f && vertex.v==.75f);
            CHECK(i<80?(vertex.r==0 && vertex.g==0 && vertex.b==0):i<160?(vertex.r==1 && vertex.g==1 && vertex.b==1):(vertex.r==1 && vertex.g==0 && vertex.b==0));
            centerX+=vertex.x;centerY+=vertex.y;centerZ+=vertex.z;
        }
        const float lifted=Pull(100)+.05f;
        CHECK(std::fabs(centerX/mesh.vertexCount-hit.x-normal.x*lifted)<.001f &&
            std::fabs(centerY/mesh.vertexCount-hit.y-normal.y*lifted)<.001f &&
            std::fabs(centerZ/mesh.vertexCount-hit.z-normal.z*lifted)<.002f);
        for(int i=0;i<mesh.indexCount;++i)CHECK(mesh.indices[i]<mesh.vertexCount);
        for(int i=0;i<mesh.indexCount;i+=3) {
            const auto& a=mesh.vertices[mesh.indices[i]];const auto& b=mesh.vertices[mesh.indices[i+1]];const auto& c=mesh.vertices[mesh.indices[i+2]];
            const float abx=b.x-a.x,aby=b.y-a.y,abz=b.z-a.z,acx=c.x-a.x,acy=c.y-a.y,acz=c.z-a.z;
            CHECK((aby*acz-abz*acy)*normal.x+(abz*acx-abx*acz)*normal.y+(abx*acy-aby*acx)*normal.z>0);
        }
        const auto nearbyRange=mesh;settings.distance=1000;
        CHECK(BuildSurface(hit,normal,camera,settings,.25f,.75f,mesh));
        CHECK(!memcmp(mesh.vertices.data(),nearbyRange.vertices.data(),mesh.vertexCount*sizeof(vrv::marker::Vertex)));
        settings.distance=10;
    }
    {
        // Ring size scales the ring; an oblique eye keeps the ring centre on
        // the eye ray (the screen place of the hit) while it stands off.
        const vrv::marker::Point eye{hit.x+60,hit.y+80,hit.z-20};
        const auto spread=[&](int size) {
            settings.size=size;CHECK(BuildSurface(hit,{0,1,0},eye,settings,.5f,.5f,mesh));
            float x=0,y=0,z=0,widest=0;
            for(int i=160;i<240;++i){x+=mesh.vertices[i].x;y+=mesh.vertices[i].y;z+=mesh.vertices[i].z;}
            x/=80;y/=80;z/=80;
            for(int i=160;i<240;++i)widest=(std::max)(widest,std::hypot(mesh.vertices[i].x-x,mesh.vertices[i].z-z));
            const float ax=x-hit.x,ay=y-.06f-hit.y,az=z-hit.z,bx=eye.x-hit.x,by=eye.y-hit.y,bz=eye.z-hit.z;
            const float offset=std::sqrt(ax*ax+ay*ay+az*az),ray=std::sqrt(bx*bx+by*by+bz*bz);
            CHECK(offset>1.5f && (ax*bx+ay*by+az*bz)/(offset*ray)>.99999f); // on the eye ray
            return widest;
        };
        const float normalSize=spread(100),doubled=spread(200);
        CHECK(normalSize>.5f && std::fabs(doubled/normalSize-2)<.01f);settings.size=100;
    }
    CHECK(BuildSurface(hit,{0,8,0},{35,-88,900},settings,.5f,.5f,mesh));
    for(int i=0;i<mesh.vertexCount;++i)CHECK(mesh.vertices[i].y<hit.y);
    CHECK(!BuildSurface(hit,{0,0,0},{0,0,0},settings,.5f,.5f,mesh) && !mesh.vertexCount && !mesh.indexCount);
    CHECK(!BuildSurface(hit,{0,1,0},hit,settings,.5f,.5f,mesh));
    CHECK(!BuildSurface({NAN,0,0},{0,1,0},{0,0,0},settings,.5f,.5f,mesh));
    CHECK(!BuildSurface(hit,{0,1,0},{INFINITY,0,0},settings,.5f,.5f,mesh));
    CHECK(!BuildSurface(hit,{0,1,0},{0,0,0},settings,NAN,.5f,mesh));
    settings.bz1=0;CHECK(!BuildSurface(hit,{0,1,0},{0,0,0},settings,.5f,.5f,mesh));
    {
        const float body[16]={0,0,-1,0, .6f,.8f,0,0, .8f,-.6f,0,0, 10,20,30,1};
        const float aim[3]={0,.6f,.8f};
        const float origin[3]={0,0,0};
        float pose[16]={0,0,-1,0, 0,1,0,0, 1,0,0,0, -10,4,0,1};
        Follow follow;
        follow.origin=origin;
        follow.orbit=true;
        CHECK(AdjustTrackedCamera(pose,body,aim,follow));
        CHECK(std::fabs(pose[8])<1e-5f && std::fabs(pose[9]-.6f)<1e-5f && std::fabs(pose[10]-.8f)<1e-5f);
        CHECK(std::fabs(pose[12]-10.f)<1e-5f && std::fabs(pose[13]-24.f)<1e-5f && std::fabs(pose[14]-20.f)<1e-5f);

        // A new simulation aim sample must not turn the camera in one render frame.
        Smoother state;
        follow.state=&state;
        follow.seconds=1.f/120.f;
        const float nativePose[16]={0,0,-1,0, 0,1,0,0, 1,0,0,0, -10,4,0,1};
        const float initial[3]={0,0,1},turned[3]={.36f,.48f,.8f};
        memcpy(pose,nativePose,sizeof(pose));
        CHECK(AdjustTrackedCamera(pose,body,initial,follow) && std::fabs(pose[10]-1)<1e-5f);
        memcpy(pose,nativePose,sizeof(pose));
        CHECK(AdjustTrackedCamera(pose,body,turned,follow));
        CHECK(pose[8]>.025f && pose[8]<.15f && pose[9]>.04f && pose[9]<.18f);
        for(int sample=0;sample<40;++sample) {
            memcpy(pose,nativePose,sizeof(pose));
            AdjustTrackedCamera(pose,body,turned,follow);
        }
        CHECK(std::fabs(pose[8]-turned[0])<.001f && std::fabs(pose[9]-turned[1])<.001f);
        follow.seconds=1.f;
        memcpy(pose,nativePose,sizeof(pose));
        CHECK(AdjustTrackedCamera(pose,body,initial,follow) && std::fabs(pose[10]-1)<1e-5f);
    }
    // Complete craft rotations remain orthonormal when rigid camera and
    // vertical aim combine; horizontal aim angle must not change elevation.
    for(float pitch:{-.8f,0.f,.8f})for(float yaw:{-1.1f,.7f})for(float roll:{-.9f,.6f}) {
        using vrv::marker::Point;
        const Point flatRight{std::cos(yaw),0,-std::sin(yaw)},front{std::sin(yaw)*std::cos(pitch),std::sin(pitch),std::cos(yaw)*std::cos(pitch)};
        const Point flatUp=Cross(front,flatRight);
        const Point right{flatRight.x*std::cos(roll)+flatUp.x*std::sin(roll),flatRight.y*std::cos(roll)+flatUp.y*std::sin(roll),flatRight.z*std::cos(roll)+flatUp.z*std::sin(roll)};
        const Point up{flatUp.x*std::cos(roll)-flatRight.x*std::sin(roll),flatUp.y*std::cos(roll)-flatRight.y*std::sin(roll),flatUp.z*std::cos(roll)-flatRight.z*std::sin(roll)};
        const float body[]={right.x,right.y,right.z,0,up.x,up.y,up.z,0,front.x,front.y,front.z,0,10,20,30,1};
        const float aim[]={front.x*.6123724f+right.x*.6123724f+up.x*.5f,front.y*.6123724f+right.y*.6123724f+up.y*.5f,front.z*.6123724f+right.z*.6123724f+up.z*.5f};
        float pose[]={1,0,0,0,0,1,0,0,0,0,1,0,10,25,10,1};
        CHECK(AdjustCamera(pose,body,aim,true,true));
        const Point cameraRight{pose[0],pose[1],pose[2]},cameraUp{pose[4],pose[5],pose[6]},cameraFront{pose[8],pose[9],pose[10]};
        CHECK(std::fabs(Dot(cameraRight,cameraRight)-1)<.00001f && std::fabs(Dot(cameraUp,cameraUp)-1)<.00001f && std::fabs(Dot(cameraFront,cameraFront)-1)<.00001f);
        CHECK(std::fabs(Dot(cameraRight,cameraUp))<.00001f && std::fabs(Dot(cameraRight,cameraFront))<.00001f && std::fabs(Dot(cameraUp,cameraFront))<.00001f);
        CHECK(Dot(Cross(cameraRight,cameraUp),cameraFront)>.99999f);
        CHECK(std::fabs(Dot(cameraFront,up)-.5f)<.00001f && std::fabs(Dot(cameraFront,front)-.8660254f)<.00001f);
        CHECK(std::fabs(pose[12]-(10-front.x*20+up.x*5))<.00001f && std::fabs(pose[13]-(20-front.y*20+up.y*5))<.00001f && std::fabs(pose[14]-(30-front.z*20+up.z*5))<.00001f);
    }
    {
        // Hovering: shares of pitch and roll. 0/0 keeps the yaw only, the
        // horizon level; a pitch share tilts only by that share.
        using vrv::marker::Point;
        const float yaw=.6f,pitch=-.5f,roll=.7f;
        const Point flatRight{std::cos(yaw),0,-std::sin(yaw)},front{std::sin(yaw)*std::cos(pitch),std::sin(pitch),std::cos(yaw)*std::cos(pitch)};
        const Point flatUp=Cross(front,flatRight);
        const Point right{flatRight.x*std::cos(roll)+flatUp.x*std::sin(roll),flatRight.y*std::cos(roll)+flatUp.y*std::sin(roll),flatRight.z*std::cos(roll)+flatUp.z*std::sin(roll)};
        const Point up=Cross(front,right);
        const float body[]={right.x,right.y,right.z,0,up.x,up.y,up.z,0,front.x,front.y,front.z,0,10,20,30,1};
        float pose[]={1,0,0,0,0,1,0,0,0,0,1,0,10,25,10,1};
        Follow level;level.pitch=0;level.roll=0;
        CHECK(AdjustCamera(pose,body,nullptr,false,true,level));
        CHECK(std::fabs(pose[9])<.00001f && std::fabs(pose[5]-1)<.00001f && std::fabs(pose[1])<.00001f);
        CHECK(std::fabs(std::atan2(pose[8],pose[10])-yaw)<.00001f);
        CHECK(std::fabs(pose[13]-25)<.00001f && std::fabs(std::hypot(pose[12]-10,pose[14]-30)-20)<.0001f);
        Follow half;half.pitch=.5f;half.roll=0;float tilted[16]={1,0,0,0,0,1,0,0,0,0,1,0,10,25,10,1};
        CHECK(AdjustCamera(tilted,body,nullptr,false,true,half));
        CHECK(std::fabs(std::asin(tilted[9])-pitch*.5f)<.00001f && std::fabs(tilted[1])<.00001f);
        Follow rolled;rolled.pitch=0;rolled.roll=1;float banked[16]={1,0,0,0,0,1,0,0,0,0,1,0,10,25,10,1};
        CHECK(AdjustCamera(banked,body,nullptr,false,true,rolled));
        CHECK(std::fabs(std::atan2(banked[1],std::hypot(banked[0],banked[2]))-roll)<.0001f && std::fabs(banked[9])<.00001f);
        // Smoothing glides the basis by frame time; the distance behind is
        // steadied against per-turn wobble; Lift raises the eye.
        Smoother state;Follow glide;glide.pitch=0;glide.roll=0;glide.smooth=.5f;glide.seconds=1/60.f;glide.state=&state;
        float first[16]={1,0,0,0,0,1,0,0,0,0,1,0,10,25,10,1};CHECK(AdjustCamera(first,body,nullptr,false,true,glide));
        CHECK(std::fabs(std::atan2(first[8],first[10])-yaw)<.00001f);
        const float turnedBody[16]={0,0,-1,0,0,1,0,0,1,0,0,0,10,20,30,1}; // yaw 90 degrees
        float second[16]={1,0,0,0,0,1,0,0,0,0,1,0,10,25,10,1};
        CHECK(AdjustCamera(second,turnedBody,nullptr,false,true,glide));
        const float glided=std::atan2(second[8],second[10]);
        CHECK(glided>yaw+.05f && glided<1.5707963f-.05f);
        CHECK(std::fabs(std::hypot(second[12]-10,second[14]-30)-20)<.0001f);
        float distant[16]={1,0,0,0,0,1,0,0,0,0,1,0,10,25,-30,1};
        CHECK(AdjustCamera(distant,turnedBody,nullptr,false,true,glide));
        const float steadied=std::hypot(distant[12]-10,distant[14]-30);
        CHECK(steadied>20.5f && steadied<26); // 60 m pulled only partly in one frame
        Follow raised;raised.lift=4;float lifted[16]={1,0,0,0,0,1,0,0,0,0,1,0,10,25,10,1};
        CHECK(AdjustCamera(lifted,body,nullptr,false,true,raised) && std::fabs(lifted[13]-(20+up.y*5+front.y*-20+4))<.0001f);
    }
    {
        // T-844: a hovering craft tumbles nose down. The nose's level line
        // alone turns the camera's heading wildly near vertical; Heading keeps
        // the compass heading through a vertical nose, rolled or not.
        using vrv::marker::Point;
        const auto craft=[](float yaw,float pitch,float roll,Point& right,Point& up,Point& front){
            const Point flatRight{std::cos(yaw),0,-std::sin(yaw)};
            front={std::sin(yaw)*std::cos(pitch),std::sin(pitch),std::cos(yaw)*std::cos(pitch)};
            const Point flatUp=Cross(front,flatRight);
            right={flatRight.x*std::cos(roll)+flatUp.x*std::sin(roll),flatRight.y*std::cos(roll)+flatUp.y*std::sin(roll),flatRight.z*std::cos(roll)+flatUp.z*std::sin(roll)};
            up=Cross(front,right);
        };
        const float yaw=.6f;
        float previous=yaw;bool continuous=true;
        for(float roll:{0.f,.4f,-.7f})for(int i=0;i<=400;++i) {
            const float pitch=-1.2f-.3707963f*i/400.f; // -69 degrees .. straight down
            Point right{},up{},front{};craft(yaw,pitch,roll,right,up,front);
            Point flat{};CHECK(Heading(front,up,flat));
            const float heading=std::atan2(flat.x,flat.z);
            if(i>0 && std::fabs(heading-previous)>.02f)continuous=false;
            previous=heading;
            if(roll==0)CHECK(std::fabs(heading-yaw)<.0001f);
        }
        CHECK(continuous);
        // Near vertical a one-degree wobble about the craft's own up axis
        // (steering, hover sway) swung the nose's level line by tens of
        // degrees; the heading now moves by about as much as the craft.
        float worstNew=0,worstOld=0;
        for(float pitch:{-1.45f,-1.53f,-1.565f})for(float wobble:{-.02f,.02f}) {
            Point right{},up{},front{};craft(yaw,pitch,0,right,up,front);
            const Point turned{front.x*std::cos(wobble)+right.x*std::sin(wobble),front.y*std::cos(wobble)+right.y*std::sin(wobble),front.z*std::cos(wobble)+right.z*std::sin(wobble)};
            Point flat{};CHECK(Heading(turned,up,flat));
            worstNew=(std::max)(worstNew,std::fabs(std::atan2(flat.x,flat.z)-yaw));
            Point old{turned.x,0,turned.z};CHECK(Unit(old));
            worstOld=(std::max)(worstOld,std::fabs(std::atan2(old.x,old.z)-yaw));
        }
        CHECK(worstNew<.05f);
        CHECK(worstOld>.4f); // known bad: the nose alone
        // Away from vertical the heading is the nose's, exactly as before.
        for(float pitch:{-.9f,0.f,.8f})for(float roll:{-.9f,0.f,.6f}) {
            Point right{},up{},front{};craft(yaw,pitch,roll,right,up,front);
            Point flat{};CHECK(Heading(front,up,flat) && std::fabs(std::atan2(flat.x,flat.z)-yaw)<.00001f);
        }
        // Upside down keeps the heading too.
        {Point right{},up{},front{};craft(yaw,.1f,3.1f,right,up,front);Point flat{};
         CHECK(Heading(front,up,flat) && std::fabs(std::atan2(flat.x,flat.z)-yaw)<.00001f);}
    }
    {
        // T-844: the rigid camera keeps the native offset in its own frame,
        // so it stays locked behind whatever the native camera does.
        using vrv::marker::Point;
        const float level[16]={1,0,0,0,0,1,0,0,0,0,1,0,10,20,30,1};
        const float origin[3]={10,20,30};
        // Shift+F2: offset (0, 3, -10) in the aim basis, which carries the look pitch.
        const auto f2Pose=[&](float look,float share,float* pose){
            const Point front{0,std::sin(look),std::cos(look)},up{0,std::cos(look),-std::sin(look)};
            const float set[16]={1,0,0,0,up.x,up.y,up.z,0,front.x,front.y,front.z,0,
                origin[0]+(up.x*3-front.x*10)*share,origin[1]+(up.y*3-front.y*10)*share,origin[2]+(up.z*3-front.z*10)*share,1};
            memcpy(pose,set,64);
        };
        float heights[3]={},legacy[3]={};int n=0;
        for(float look:{-.4f,0.f,.5f}) {
            Smoother state;Follow f;f.pitch=.3f;f.roll=0;f.state=&state;f.origin=origin;f.expect={0,3,-10};
            float pose[16];f2Pose(look,1,pose);
            CHECK(AdjustCamera(pose,level,nullptr,false,true,f));
            CHECK(std::fabs(pose[12]-10)<.0001f && std::fabs(pose[14]-20)<.0001f);
            heights[n]=pose[13];
            Follow old;old.pitch=.3f;old.roll=0;float was[16];f2Pose(look,1,was);
            CHECK(AdjustCamera(was,level,nullptr,false,true,old));legacy[n]=was[13];++n;
        }
        CHECK(std::fabs(heights[0]-23)<.0001f && std::fabs(heights[1]-23)<.0001f && std::fabs(heights[2]-23)<.0001f);
        CHECK(std::fabs(legacy[0]-legacy[2])>3); // known bad: the pose's place rose and fell with the look
        // The ground cuts the native offset short; once a frame matched the
        // configured offset, the rigid camera keeps the full one.
        {
            Smoother state;Follow f;f.pitch=.3f;f.roll=0;f.state=&state;f.origin=origin;f.expect={0,3,-10};f.seconds=1/60.f;
            float pose[16];f2Pose(.2f,1,pose);CHECK(AdjustCamera(pose,level,nullptr,false,true,f) && state.proven);
            for(int i=0;i<30;++i){f2Pose(.2f,.3f,pose);CHECK(AdjustCamera(pose,level,nullptr,false,true,f));}
            CHECK(std::fabs(pose[13]-23)<.0001f && std::fabs(pose[14]-20)<.0001f);
            // A read that does not match is never believed: (5, 0, 0) is not along.
            Smoother other;Follow g=f;g.state=&other;g.expect={5,0,0};
            f2Pose(.2f,1,pose);CHECK(AdjustCamera(pose,level,nullptr,false,true,g) && !other.proven);
            // Unproven, a shorter parallel offset fades in slowly (1.5 s).
            f2Pose(.2f,.5f,pose);CHECK(AdjustCamera(pose,level,nullptr,false,true,g));
            const float behind=30-pose[14];
            CHECK(behind>9.5f && behind<10.f);
            for(int i=0;i<600;++i){f2Pose(.2f,.5f,pose);AdjustCamera(pose,level,nullptr,false,true,g);}
            CHECK(std::fabs(30-pose[14]-5)<.05f);
        }
        // Shift+F3 orbits: wherever the orbit stands, the rigid camera is
        // behind at the orbit's height, at the full zoom.
        for(float orbit:{0.f,1.5707963f,3.f}) {
            Smoother state;Follow f;f.pitch=.3f;f.roll=0;f.state=&state;f.origin=origin;f.orbit=true;f.expectLength=std::hypot(5.f,20.f);
            float pose[16]={1,0,0,0,0,1,0,0,0,0,1,0,origin[0]-std::sin(orbit)*20,origin[1]+5,origin[2]-std::cos(orbit)*20,1};
            CHECK(AdjustCamera(pose,level,nullptr,false,true,f) && state.proven);
            CHECK(std::fabs(pose[12]-10)<.0001f && std::fabs(pose[13]-25)<.0001f && std::fabs(pose[14]-10)<.0001f);
        }
        // A hovering craft that pitches and rolls carries the camera with
        // its heading only (shares 0): same place behind, level horizon.
        {
            Point right{},up{},front{};
            const Point flatRight{1,0,0};front={0,std::sin(-1.4f),std::cos(-1.4f)};
            const Point flatUp=Cross(front,flatRight);
            right={flatRight.x*std::cos(.5f)+flatUp.x*std::sin(.5f),flatRight.y*std::cos(.5f)+flatUp.y*std::sin(.5f),flatRight.z*std::cos(.5f)+flatUp.z*std::sin(.5f)};
            up=Cross(front,right);
            const float tumbling[16]={right.x,right.y,right.z,0,up.x,up.y,up.z,0,front.x,front.y,front.z,0,10,20,30,1};
            Smoother state;Follow f;f.pitch=0;f.roll=0;f.state=&state;f.origin=origin;f.expect={0,3,-10};
            float pose[16];f2Pose(0,1,pose);
            CHECK(AdjustCamera(pose,tumbling,nullptr,false,true,f));
            CHECK(std::fabs(pose[5]-1)<.0001f && std::fabs(pose[9])<.0001f && std::fabs(pose[13]-23)<.0001f);
            CHECK(std::fabs(pose[12]-(10-pose[8]*10))<.0001f && std::fabs(pose[14]-(30-pose[10]*10))<.0001f);
        }
    }
    {
        // The drawn craft: slerp between the turns' quaternions and lerp of
        // positions by the frame share; a mismatch keeps the simulation pose.
        unsigned char object[0x150]={};
        const auto yawQuat=[](float angle){return Quat{std::cos(angle*.5f),0,std::sin(angle*.5f),0};};
        float sim[16]={};CHECK(QuatRows(yawQuat(.4f),sim));sim[12]=10;sim[13]=20;sim[14]=30;sim[15]=1;
        CHECK(std::fabs(sim[8]+std::sin(.4f))<.00001f && std::fabs(sim[10]-std::cos(.4f))<.00001f && std::fabs(sim[0]-std::cos(.4f))<.00001f);
        memcpy(object+0x50,sim,64);
        const Quat before=yawQuat(0),now=yawQuat(.4f);memcpy(object+0xd0,&before,16);memcpy(object+0xe0,&now,16);
        const float from[3]={6,20,30},to[3]={10,20,30};memcpy(object+0x130,from,12);memcpy(object+0x13c,to,12);
        *reinterpret_cast<unsigned*>(object+0xfc)=0x50;float drawn[16];
        CHECK(RenderedBody(object,.25f,drawn));
        CHECK(std::fabs(drawn[8]+std::sin(.1f))<.00001f && std::fabs(drawn[10]-std::cos(.1f))<.00001f && std::fabs(drawn[12]-7)<.00001f && drawn[15]==1);
        *reinterpret_cast<unsigned*>(object+0xfc)=0;CHECK(RenderedBody(object,.25f,drawn) && std::fabs(drawn[8]-sim[8])<.00001f && drawn[12]==10);
        *reinterpret_cast<unsigned*>(object+0xfc)=0x50;
        const Quat negated{-now.w,-now.x,-now.y,-now.z};memcpy(object+0xe0,&negated,16);
        CHECK(RenderedBody(object,.25f,drawn) && std::fabs(drawn[8]+std::sin(.1f))<.0001f); // shortest arc
        const Quat wrong=yawQuat(2.5f);memcpy(object+0xe0,&wrong,16);
        CHECK(!RenderedBody(object,.25f,drawn) && !memcmp(drawn,sim,64));
        memcpy(object+0xe0,&now,16);const float away[3]={40,20,30};memcpy(object+0x13c,away,12);
        CHECK(!RenderedBody(object,.25f,drawn) && !memcmp(drawn,sim,64));
        memcpy(object+0x13c,to,12);CHECK(RenderedBody(object,std::numeric_limits<float>::quiet_NaN(),drawn) && std::fabs(drawn[12]-10)<.00001f);
    }
    slerp=&SlerpFixture;SetValues({});
    CHECK(CallBlend(&ForwardBlend,.15f) && gotWeight==1.f);CHECK(CallBlend(&ChaseBlend,.15f) && gotWeight==1.f);
    views[0].bobble=1;CHECK(CallBlend(&ForwardBlend,.15f) && gotWeight==.15f);CHECK(CallBlend(&ChaseBlend,.15f) && gotWeight==1.f);
    views[1].bobble=1;CHECK(CallBlend(&ChaseBlend,.2f) && gotWeight==.2f);
    auto* fake=static_cast<unsigned char*>(VirtualAlloc(nullptr,vrv::messages::EngineImageSize,MEM_RESERVE|MEM_COMMIT,PAGE_EXECUTE_READWRITE));
    CHECK(fake!=nullptr);if(!fake)return 1;
    if(argc==2) {
        std::ifstream file(argv[1],std::ios::binary);std::vector<char> bytes((std::istreambuf_iterator<char>(file)),{});
        CHECK(bytes.size()>4096);if(bytes.size()<4096)return 1;
        const auto* dos=reinterpret_cast<const IMAGE_DOS_HEADER*>(bytes.data());
        const auto* nt=reinterpret_cast<const IMAGE_NT_HEADERS32*>(bytes.data()+dos->e_lfanew);
        memcpy(fake,bytes.data(),nt->OptionalHeader.SizeOfHeaders);const auto* sections=IMAGE_FIRST_SECTION(nt);
        for(int i=0;i<nt->FileHeader.NumberOfSections;++i)memcpy(fake+sections[i].VirtualAddress,bytes.data()+sections[i].PointerToRawData,sections[i].SizeOfRawData);
        printf("Captured public185 image: native preimages and local ABI/mesh fixtures.\n");
    } else {
        EmbeddedImage(fake);printf("Embedded public185 preimages: local ABI/mesh fixtures; external capture not validated.\n");
    }
    // Keep the registry's checked prefix; isolate its list allocation.
    for(unsigned rva:{0x14f032u,0x14f047u}) {
        CHECK(!memcmp(fake+rva,"\x8b\xc1\x8b\x0d",4));
        const auto address=reinterpret_cast<std::uintptr_t>(&registryDummy);memcpy(fake+rva+4,&address,4);fake[rva+8]=0xc3;
    }
    vrv::marker::markerImage=fake;vrv::marker::cameraPosition=SurfaceCamera;
    vrv::messages::Jump(fake+0x2be5b0,reinterpret_cast<const void*>(&CockpitCommitFixture));
    {
        // The tracked camera uses the rendered translation even when it has
        // no usable chassis quaternion. It gets orientation from the turret.
        image=fake;
        sceneTrace=nullptr;
        alignas(16) unsigned char object[0x150]={};
        alignas(16) unsigned char stack[0x50+64]={};
        vrv::engine185::Registers registers{};
        registers.esp=reinterpret_cast<std::uintptr_t>(stack)-4;
        const float sim[16]={1,0,0,0, 0,1,0,0, 0,0,1,0, 10,20,30,1};
        const float native[16]={1,0,0,0, 0,1,0,0, 0,0,1,0, 0,3,-10,1};
        const float before[3]={6,20,30};
        memcpy(object+0x50,sim,sizeof(sim));
        memcpy(object+0x130,before,sizeof(before));
        memcpy(object+0x13c,sim+12,sizeof(before));
        *reinterpret_cast<unsigned*>(object+0xfc)=0x40;
        *reinterpret_cast<unsigned char**>(fake+0x48d8c8)=object;
        *reinterpret_cast<int*>(fake+0x45d730)=0;
        *reinterpret_cast<int*>(fake+0xa87b730)=1;
        memset(fake+0x476f10,0,3*sizeof(float));
        const float offset[3]={0,3,-10};
        memcpy(fake+0x6d8494,offset,sizeof(offset));
        auto& aim=vrv::trackedturret::aim[0];
        aim.craft=object;aim.hasDirection=true;aim.direction[2]=1;
        auto* pose=reinterpret_cast<float*>(stack+0x50);
        for(float fraction:{0.f,.25f,.75f,1.f}) {
            *reinterpret_cast<float*>(fake+0x48c8dc)=fraction;
            memcpy(pose,native,sizeof(native));
            CameraPose(&registers);
            CHECK(std::fabs(pose[12]-(6+4*fraction))<1e-5f && std::fabs(pose[13]-23)<1e-5f && std::fabs(pose[14]-20)<1e-5f);
        }
        aim={};
        *reinterpret_cast<unsigned char**>(fake+0x48d8c8)=nullptr;
        image=nullptr;
    }
    for(int cycle=0;cycle<2;++cycle) {
        CHECK(Install(reinterpret_cast<HMODULE>(fake)));slerp=&SlerpFixture;nativeLaser=&LaserFixture;
        {
            // Execute both native cockpit call destinations. Bumps perturb
            // the engine's eye and basis, but the craft itself still moves.
            alignas(16) unsigned char object[0x150]={};
            const float level[16]={1,0,0,0, 0,1,0,0, 0,0,1,0, 100,20,300,1};
            memcpy(object+0x50,level,sizeof(level));
            auto* body=reinterpret_cast<float*>(object+0x50);
            *reinterpret_cast<unsigned char**>(fake+0x48d8c8)=object;
            *reinterpret_cast<unsigned char**>(fake+0x5fc298)=fake;
            *reinterpret_cast<int*>(fake+0x45d730)=0;
            *reinterpret_cast<int*>(fake+0xa87b730)=0;
            auto& aim=vrv::trackedturret::aim[0];
            aim.craft=object;aim.hasDirection=true;aim.direction[2]=1;
            const auto commit=[&](unsigned site,const float* pose) {
                auto* target=fake+site+5+*reinterpret_cast<const int*>(fake+site+1);
                reinterpret_cast<void(__thiscall*)(void*,const float*)>(target)(fake,pose);
            };
            float eye[16];memcpy(eye,level,sizeof(eye));eye[13]+=2;eye[14]+=1;
            commit(0x11493c,eye);
            CHECK(committedCamera==fake && committedCockpit[12]==100 && committedCockpit[13]==22);
            body[12]+=3;body[14]+=5;
            const float bumped[16]={.8f,.6f,0,0, -.6f,.8f,0,0, .3f,0,.953939f,0, 101,21,309,1};
            for(unsigned site:{0x11493cu,0x114bbeu}) {
                commit(site,bumped);
                CHECK(committedCockpit[12]==103 && committedCockpit[13]==22 && committedCockpit[14]==306);
                CHECK(committedCockpit[8]==0 && committedCockpit[9]==0 && committedCockpit[10]==1 && committedCockpit[1]==0);
            }
            // T-1061: Cockpit bobble On hands the native pose to the commit
            // untouched, Off keeps the stabilized one above.
            cockpitBobble=1;
            commit(0x11493c,bumped);
            CHECK(!memcmp(committedCockpit,bumped,sizeof(bumped)));
            cockpitBobble=0;
            commit(0x11493c,bumped);
            CHECK(committedCockpit[12]==103 && committedCockpit[13]==22 && committedCockpit[14]==306);
#ifdef VRV_TEST_HOOKS
            // The bump sways the native eye sideways; the stabilized eye
            // keeps its seat against the same rendered pose.
            auto& drift=vrv::thirdperson::cockpit[0];
            CHECK(drift.craft!=nullptr && drift.nativeDrift>1.f && drift.stableDrift<1e-6f);
#endif
            *reinterpret_cast<int*>(fake+0xa87b730)=1;
            commit(0x11493c,bumped);
            CHECK(!memcmp(committedCockpit,bumped,sizeof(bumped)));
            *reinterpret_cast<int*>(fake+0xa87b730)=0;
            aim={};commit(0x114bbe,bumped);
            CHECK(!memcmp(committedCockpit,bumped,sizeof(bumped)));
            {
                // T-1082/T-1084: the eye of a folded gun is turned upright on any
                // craft; only the Archer this player drives is held level while
                // its gun swings, by its handle (+0x2e0) and deploy state (+0x590).
                alignas(16) unsigned char archer[0x600]={};
                memcpy(archer+0x50,level,sizeof(level));
                *reinterpret_cast<int*>(archer+0x2e0)=4711;
                *reinterpret_cast<unsigned char**>(fake+0x48d8c8)=archer;
                const float over[16]={1,0,0,0, 0,-1,0,0, 0,0,-1,0, 100,22,301,1};
                commit(0x11493c,over);
                CHECK(committedCockpit[5]==1 && committedCockpit[10]==1 && committedCockpit[0]==1 && committedCockpit[13]==22);
                float swung[16];EyeOn(level,-60,swung);
                *reinterpret_cast<int*>(archer+0x590)=1;
                foldingEyeCraft=815;commit(0x11493c,swung);
                CHECK(!memcmp(committedCockpit,swung,sizeof(swung)) && !eyeFold.craft);
                foldingEyeCraft=4711;commit(0x11493c,swung);
                CHECK(std::fabs(committedCockpit[10]-1)<1e-5f && std::fabs(committedCockpit[5]-1)<1e-5f && committedCockpit[13]==swung[13] && eyeFold.level);
                foldingEyeCraft=0;commit(0x114bbe,swung);
                CHECK(!memcmp(committedCockpit,swung,sizeof(swung)) && !eyeFold.craft);
            }
            *reinterpret_cast<unsigned char**>(fake+0x48d8c8)=nullptr;
            *reinterpret_cast<unsigned char**>(fake+0x5fc298)=nullptr;
        }
        CHECK(screenSprite==fake+0x28182f);
        screenSprite=&SpriteFixture;
        unsigned char hud[0x400]={};
        *reinterpret_cast<unsigned char**>(fake+0x48d88c)=hud;
        *reinterpret_cast<int*>(fake+0xa8b2ecc)=12;
        *reinterpret_cast<int*>(fake+0x4b0e1c)=7;
        *reinterpret_cast<unsigned*>(fake+0x46a498)=0x7045b2ff;
        CHECK(DrawCockpitReticle({321.7f,202.4f,0}));        CHECK(gotContext==reinterpret_cast<uintptr_t>(hud) && spriteId==7 && spriteColor==0x7045b2ff);
        CHECK(spriteX==322 && spriteY==202 && spriteFlags==0x45);
        *reinterpret_cast<int*>(fake+0x4b0e1c)=12;
        CHECK(!DrawCockpitReticle({321.7f,202.4f,0}));
        for(int i=0;i<2;++i) {
            void* destination=fake+sites[i]+5+*reinterpret_cast<int*>(fake+sites[i]+1);
            SetValues({});CHECK(CallBlend(destination,.1f) && gotWeight==1.f);
        }
        *reinterpret_cast<int*>(fake+0x45d730)=2;reinterpret_cast<int*>(fake+0xa87b730)[2]=1;
        const int before=laserCalls;Laser(nullptr,nullptr);CHECK(laserCalls==before);
        views[0].laser=1;Laser(nullptr,nullptr);CHECK(laserCalls==before+1);views[0].laser=0; // Laser beam brings it back
        views[0].bz1=0;Laser(nullptr,nullptr);CHECK(laserCalls==before+2);
        reinterpret_cast<int*>(fake+0xa87b730)[2]=4;Laser(nullptr,nullptr);CHECK(laserCalls==before+3);
        reinterpret_cast<int*>(fake+0xa87b730)[2]=1;views[0].bz1=1;
        vrv::marker::markerImage=nullptr;Laser(nullptr,nullptr);CHECK(laserCalls==before+4);
        vrv::marker::markerImage=fake;vrv::marker::cameraPosition=nullptr;Laser(nullptr,nullptr);CHECK(laserCalls==before+5);
        vrv::marker::cameraPosition=SurfaceCamera;
        CHECK(Remove());for(int i=0;i<3;++i)CHECK(fake[sites[i]]==0xe8 && fake+sites[i]+5+*reinterpret_cast<int*>(fake+sites[i]+1)==fake+targets[i]);
    }
    {
        // T-959: the cockpit path stands on its own. With the third-person
        // call unreadable the cockpit still installs and stabilizes; with
        // both paths unreadable nothing installs; Remove restores exactly
        // what was installed and never touches the rest.
        unsigned char original[callCount][5];
        for(size_t i=0;i<callCount;++i)memcpy(original[i],fake+sites[i],5);
        const auto callLands=[&](size_t i,const void* target)->bool {
            const auto* call=fake+sites[i];
            return call[0]==0xe8 && static_cast<const void*>(call+5+*reinterpret_cast<const int*>(call+1))==target;
        };
        fake[sites[0]]=0x90;fake[sites[3]]=0x90;
        CHECK(!Install(reinterpret_cast<HMODULE>(fake)) && !image && !vrv::trackedturret::cockpitCameraReady);
        CHECK(fake[sites[0]]==0x90 && fake[sites[3]]==0x90);
        memcpy(fake+sites[3],original[3],5);
        CHECK(Install(reinterpret_cast<HMODULE>(fake)));
        CHECK(vrv::trackedturret::cockpitCameraReady);
        CHECK(!sceneTrace && !viewTransform && !screenProject && !screenSprite && !slerp && !nativeLaser);
        CHECK(fake[sites[0]]==0x90 && !memcmp(fake+sites[1],original[1],5) && !memcmp(fake+sites[2],original[2],5));
        CHECK(callLands(3,static_cast<const void*>(&CommitCockpit)) && callLands(4,static_cast<const void*>(&CommitCockpit)));
        {
            alignas(16) unsigned char object[0x150]={};
            const float level[16]={1,0,0,0, 0,1,0,0, 0,0,1,0, 100,20,300,1};
            memcpy(object+0x50,level,sizeof(level));
            auto* body=reinterpret_cast<float*>(object+0x50);
            *reinterpret_cast<unsigned char**>(fake+0x48d8c8)=object;
            *reinterpret_cast<unsigned char**>(fake+0x5fc298)=fake;
            *reinterpret_cast<int*>(fake+0x45d730)=0;
            *reinterpret_cast<int*>(fake+0xa87b730)=0;
            auto& aim=vrv::trackedturret::aim[0];
            aim.craft=object;aim.hasDirection=true;aim.direction[2]=1;
            const auto commit=[&](unsigned site,const float* pose) {
                auto* target=fake+site+5+*reinterpret_cast<const int*>(fake+site+1);
                reinterpret_cast<void(__thiscall*)(void*,const float*)>(target)(fake,pose);
            };
            float eye[16];memcpy(eye,level,sizeof(eye));eye[13]+=2;eye[14]+=1;
            commit(0x11493c,eye);
            CHECK(committedCamera==fake && committedCockpit[12]==100 && committedCockpit[13]==22);
            body[12]+=3;body[14]+=5;
            const float bumped[16]={.8f,.6f,0,0, -.6f,.8f,0,0, .3f,0,.953939f,0, 101,21,309,1};
            for(unsigned site:{0x11493cu,0x114bbeu}) {
                commit(site,bumped);
                CHECK(committedCockpit[12]==103 && committedCockpit[13]==22 && committedCockpit[14]==306);
                CHECK(committedCockpit[8]==0 && committedCockpit[9]==0 && committedCockpit[10]==1 && committedCockpit[1]==0);
            }
#ifdef VRV_TEST_HOOKS
            auto& drift=vrv::thirdperson::cockpit[0];
            CHECK(drift.craft!=nullptr && drift.nativeDrift>1.f && drift.stableDrift<1e-6f);
#endif
            aim={};
            *reinterpret_cast<unsigned char**>(fake+0x48d8c8)=nullptr;
            *reinterpret_cast<unsigned char**>(fake+0x5fc298)=nullptr;
        }
        CHECK(Remove());
        CHECK(!vrv::trackedturret::cockpitCameraReady && !image);
        CHECK(!memcmp(fake+sites[3],original[3],5) && !memcmp(fake+sites[4],original[4],5));
        CHECK(fake[sites[0]]==0x90 && !memcmp(fake+sites[1],original[1],5) && !memcmp(fake+sites[2],original[2],5));
        memcpy(fake+sites[0],original[0],5);
        CHECK(Install(reinterpret_cast<HMODULE>(fake)) && vrv::trackedturret::cockpitCameraReady);
        CHECK(Remove() && !vrv::trackedturret::cockpitCameraReady);
    }
    vrv::marker::markerImage=nullptr;vrv::marker::cameraPosition=nullptr;
    RunThirdPersonNativeChecks(fake);
    VirtualFree(fake,0,MEM_RELEASE);printf("%s: %d third-person view checks.\n",failed?"FAIL":"PASS",checks);return failed?1:0;
}
