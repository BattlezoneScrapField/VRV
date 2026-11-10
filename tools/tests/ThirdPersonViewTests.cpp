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
__declspec(naked) static void SlerpFixture() {
    __asm movss gotWeight,xmm3
    __asm mov gotContext,ecx
    __asm ret 8
}
static void __fastcall LaserFixture(void*,void*){++laserCalls;}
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
        {0x14f032,9,{0x8b,0xc1,0x8b,0x0d,0x98,0xd8,0x26,0x01,0x85}},
        {0x14f047,9,{0x8b,0xc1,0x8b,0x0d,0x98,0xd8,0x26,0x01,0x85}},
        {0x271d6b,23,{0x6a,0x08,0x68,0xa8,0,0,0,0xb8,0x0a,0xa0,0x12,0x01,0xe8,0xbc,0x6f,0x0c,0,0x89,0x55,0xb4,0x89,0x4d,0xb0}},
        {0x22783,46,{0x55,0x8b,0xec,0x51,0x56,0x8b,0x35,0x58,0xed,0x26,0x01,0xff,0x75,0x0c,0xff,0x75,0x08,0x8d,0x8e,0xa0,0x01,0,0,0xe8,0xc1,0x35,0x31,0,0xff,0x75,0x08,0x8b,0xce,0xff,0x75,0x08,0xe8,0x5f,0xff,0xff,0xff,0x5e,0xc9,0xc2,0x08,0}},
        {0x116228,6,{0x8d,0x44,0x24,0x50,0x8b,0xce}},
        {0x112b80,5,{0x8d,0x44,0x24,0x50,0x50}}
    };
    for(const auto& site:frozen)memcpy(fake+site.rva,site.bytes,site.size);
}
int main(int argc,char**argv) {
    SetValues({});CHECK(!views[0].bobble && !views[1].bobble && views[0].bz1);
    CHECK(!views[0].yUnlock && !views[1].yUnlock && !views[0].rigid && !views[1].rigid);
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
            CHECK(std::fabs((vertex.x-hit.x)*normal.x+(vertex.y-hit.y)*normal.y+(vertex.z-hit.z)*normal.z-(.04f+(i/80)*.01f))<.0002f);
            CHECK(vertex.a==1 && vertex.u==.25f && vertex.v==.75f);
            CHECK(i<80?(vertex.r==0 && vertex.g==0 && vertex.b==0):i<160?(vertex.r==1 && vertex.g==1 && vertex.b==1):(vertex.r==1 && vertex.g==0 && vertex.b==0));
            centerX+=vertex.x;centerY+=vertex.y;centerZ+=vertex.z;
        }
        CHECK(std::fabs(centerX/mesh.vertexCount-hit.x-normal.x*.05f)<.001f &&
            std::fabs(centerY/mesh.vertexCount-hit.y-normal.y*.05f)<.001f &&
            std::fabs(centerZ/mesh.vertexCount-hit.z-normal.z*.05f)<.002f);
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
    CHECK(BuildSurface(hit,{0,8,0},{35,-88,900},settings,.5f,.5f,mesh));
    for(int i=0;i<mesh.vertexCount;++i)CHECK(mesh.vertices[i].y<hit.y);
    CHECK(!BuildSurface(hit,{0,0,0},{0,0,0},settings,.5f,.5f,mesh) && !mesh.vertexCount && !mesh.indexCount);
    CHECK(!BuildSurface(hit,{0,1,0},hit,settings,.5f,.5f,mesh));
    CHECK(!BuildSurface({NAN,0,0},{0,1,0},{0,0,0},settings,.5f,.5f,mesh));
    CHECK(!BuildSurface(hit,{0,1,0},{INFINITY,0,0},settings,.5f,.5f,mesh));
    CHECK(!BuildSurface(hit,{0,1,0},{0,0,0},settings,NAN,.5f,mesh));
    settings.bz1=0;CHECK(!BuildSurface(hit,{0,1,0},{0,0,0},settings,.5f,.5f,mesh));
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
    for(int cycle=0;cycle<2;++cycle) {
        CHECK(Install(reinterpret_cast<HMODULE>(fake)));slerp=&SlerpFixture;nativeLaser=&LaserFixture;
        for(int i=0;i<2;++i) {
            void* destination=fake+sites[i]+5+*reinterpret_cast<int*>(fake+sites[i]+1);
            SetValues({});CHECK(CallBlend(destination,.1f) && gotWeight==1.f);
        }
        *reinterpret_cast<int*>(fake+0x45d730)=2;reinterpret_cast<int*>(fake+0xa87b730)[2]=1;
        const int before=laserCalls;Laser(nullptr,nullptr);CHECK(laserCalls==before);
        views[0].bz1=0;Laser(nullptr,nullptr);CHECK(laserCalls==before+1);
        reinterpret_cast<int*>(fake+0xa87b730)[2]=4;Laser(nullptr,nullptr);CHECK(laserCalls==before+2);
        reinterpret_cast<int*>(fake+0xa87b730)[2]=1;views[0].bz1=1;
        vrv::marker::markerImage=nullptr;Laser(nullptr,nullptr);CHECK(laserCalls==before+3);
        vrv::marker::markerImage=fake;vrv::marker::cameraPosition=nullptr;Laser(nullptr,nullptr);CHECK(laserCalls==before+4);
        vrv::marker::cameraPosition=SurfaceCamera;
        CHECK(Remove());for(int i=0;i<3;++i)CHECK(fake[sites[i]]==0xe8 && fake+sites[i]+5+*reinterpret_cast<int*>(fake+sites[i]+1)==fake+targets[i]);
    }
    vrv::marker::markerImage=nullptr;vrv::marker::cameraPosition=nullptr;
    RunThirdPersonNativeChecks(fake);
    VirtualFree(fake,0,MEM_RELEASE);printf("%s: %d third-person view checks.\n",failed?"FAIL":"PASS",checks);return failed?1:0;
}
