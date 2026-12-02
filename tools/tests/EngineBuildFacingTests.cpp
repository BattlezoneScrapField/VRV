#include "../../src/shared/EngineBuildFacing.cpp"
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <vector>
#include <limits>
using namespace vrv::buildfacing;
static int checks=0,failed=0;
#define CHECK(x) do{++checks;if(!(x)){++failed;printf("FAIL %d: %s\n",__LINE__,#x);}}while(0)
static const float* gotPlace=nullptr;static float gotFront[3];
static void* __cdecl Note(void* out,const float* place,const float* direction)
{
    gotPlace=place;memcpy(gotFront,direction,12);return out;
}
__declspec(naked) static void MatrixFixture()
{
    __asm {
        push dword ptr [esp+4]
        push edx
        push ecx
        call Note
        add esp,12
        ret
    }
}
static bool Call(void* entry,float* place,float* direction)
{
    float outputMatrix[16]={};void* result=nullptr;unsigned before=0,after=0;
    __asm {
        mov before,esp
        push direction
        mov edx,place
        lea ecx,outputMatrix
        call entry
        add esp,4
        mov result,eax
        mov after,esp
    }
    return before==after && result==outputMatrix;
}
__declspec(naked) static void RotationFixture()
{
    __asm {
        mov eax,ecx
        ret
    }
}
static bool CallRotation(unsigned char* rig,float* base,float* result)
{
    unsigned before=0,after=0;
    float* output=nullptr;
    __asm {
        push esi
        push edi
        mov before,esp
        mov esi,base
        mov edi,rig
        mov ecx,result
        call PreviewRotation
        mov after,esp
        mov output,eax
        pop edi
        pop esi
    }
    return before==after && output==result;
}
// Frozen public 2.0.185 bytes (SHA256 B3F07E6C...EE2C7, raw file, preferred
// base 0xDE0000) at every RVA Install() and this fixture read: both preview
// call sites from their seven argument bytes through the rotation block at
// +0x30, the matrix entry, and both native AI/explicit-direction calls. With a
// capture the fixture proves each window byte-identical before using the full
// mapped image; without one it builds a sparse image from the same windows.
struct Window {unsigned rva,size;unsigned char bytes[71];};
static const Window kProfile185[]={
    {0xba79e,71,{0x52,0x8b,0xd1,0x8d,0x4c,0x24,0x64,0xe8,0x99,0x40,0x16,0x00,0x8d,0xb7,0x30,0x0a,0x00,0x00,0x59,0x0f,0x10,0x00,0x0f,0x11,0x06,0x0f,0x10,0x40,0x10,0x0f,0x11,0x46,0x10,0x0f,0x10,0x40,0x20,0x0f,0x11,0x46,0x20,0x0f,0x10,0x40,0x30,0x32,0xc0,0x0f,0x11,0x46,0x30,0x8b,0x8f,0x9c,0x04,0x00,0x00,0x85,0xc9,0x74,0x03,0x8a,0x41,0x1d,0x0f,0x57,0xc9,0x84,0xc0,0x7e,0x10}},
    {0x13ab32,71,{0x52,0x8b,0xd1,0x8d,0x4c,0x24,0x64,0xe8,0x05,0x3d,0x0e,0x00,0x8d,0xb7,0x60,0x09,0x00,0x00,0x59,0x0f,0x10,0x00,0x0f,0x11,0x06,0x0f,0x10,0x40,0x10,0x0f,0x11,0x46,0x10,0x0f,0x10,0x40,0x20,0x0f,0x11,0x46,0x20,0x0f,0x10,0x40,0x30,0x32,0xc0,0x0f,0x11,0x46,0x30,0x8b,0x8f,0x9c,0x04,0x00,0x00,0x85,0xc9,0x74,0x03,0x8a,0x41,0x1d,0x0f,0x57,0xc9,0x84,0xc0,0x7e,0x10}},
    {0x21e843,5,{0x53,0x8b,0xdc,0x51,0x51}},
    {0xba851,5,{0xe8,0xed,0x3f,0x16,0x00}},
    {0x13abe5,5,{0xe8,0x59,0x3c,0x0e,0x00}},
    {0xba7f5,14,{0x8d,0x4c,0x24,0x60,0xe8,0xa9,0x3f,0x16,0x00,0x0f,0x28,0x44,0x24,0x60}},
    {0x13ab89,14,{0x8d,0x4c,0x24,0x60,0xe8,0x15,0x3c,0x0e,0x00,0x0f,0x28,0x44,0x24,0x60}},
    // T-1015: CheckFlat (0x27191c) prologue and its four preview callers.
    {0x27191c,16,{0x55,0x8b,0xec,0x83,0xec,0x0c,0xa1,0x34,0xc0,0x23,0x01,0x33,0xc5,0x89,0x45,0xfc}},
    {0xb9d5d,12,{0xe8,0xba,0x7b,0x1b,0x00,0x33,0xc9,0x83,0xc4,0x0c,0x84,0xc0}},
    {0xbe4c9,12,{0xe8,0x4e,0x34,0x1b,0x00,0x33,0xc9,0x83,0xc4,0x0c,0x84,0xc0}},
    {0x1398d9,12,{0xe8,0x3e,0x80,0x13,0x00,0x33,0xc9,0x83,0xc4,0x0c,0x84,0xc0}},
    {0x148842,12,{0xe8,0xd5,0x90,0x12,0x00,0x33,0xc9,0x83,0xc4,0x0c,0x84,0xc0}},
    {0x270a63,12,{0x55,0x8b,0xec,0x83,0xe4,0xf8,0x83,0xec,0x44,0x53,0x56,0x57}},
    {0x26a6c6,11,{0x55,0x8b,0xec,0x83,0xec,0x0c,0x56,0x8b,0xf1,0x51,0x51}},
    {0xbab0c,15,{0xff,0xb1,0x10,0x17,0x00,0x00,0x8b,0xd0,0x8b,0xce,0xe8,0x48,0x5f,0x1b,0x00}},
    {0x13aea0,15,{0xff,0xb1,0x10,0x17,0x00,0x00,0x8b,0xd0,0x8b,0xce,0xe8,0xb4,0x5b,0x13,0x00}},
    {0xbe7f4,17,{0xff,0xb0,0x10,0x17,0x00,0x00,0x89,0x4c,0x24,0x6c,0x8b,0xce,0xe8,0x5e,0x22,0x1b,0x00}},
    {0x149289,17,{0xff,0xb0,0x10,0x17,0x00,0x00,0x89,0x4c,0x24,0x6c,0x8b,0xce,0xe8,0xc9,0x77,0x12,0x00}},
    {0xbea33,19,{0xff,0xb2,0x10,0x17,0x00,0x00,0x8b,0x92,0x9c,0x01,0x00,0x00,0x8b,0xcf,0xe8,0x1d,0x20,0x1b,0x00}},
    {0x148ae3,19,{0xff,0xb2,0x10,0x17,0x00,0x00,0x8b,0x92,0x9c,0x01,0x00,0x00,0x8b,0xcf,0xe8,0x6d,0x7f,0x12,0x00}},
    {0x1788cd,23,{0xff,0xb7,0x10,0x17,0x00,0x00,0x8b,0x97,0x9c,0x01,0x00,0x00,0x8d,0x8e,0x10,0x0a,0x00,0x00,0xe8,0x7f,0x81,0x0f,0x00}},
    {0x17a8a2,23,{0xff,0xb7,0x10,0x17,0x00,0x00,0x8b,0x97,0x9c,0x01,0x00,0x00,0x8d,0x8e,0x40,0x09,0x00,0x00,0xe8,0xaa,0x61,0x0f,0x00}},
};

static void __fastcall OrientFixture(float* pose) { pose[0] = 1.0f; pose[13] = 0.0f; }
static void __fastcall SnapFixture(float* pose) { pose[12] = 16.0f; pose[14] = 32.0f; }
static bool CallSnap(void* entry, float* pose, const void* product, const void* rig, const void* ediArg)
{
    unsigned before = 0, after = 0;
    __asm {
        push edi
        push esi
        mov before,esp
        mov ecx,pose
        mov esi,rig
        mov edi,ediArg
        mov eax,product
        call entry
        mov after,esp
        pop esi
        pop edi
    }
    return before == after;
}

static void TestScoutPlacement(unsigned char* fake)
{
    HMODULE module = reinterpret_cast<HMODULE>(fake);
    fake[kSNAP_SITES[1].rva-1] ^= 1;
    CHECK(strstr(InstallScoutPlacement(module),"unavailable") != nullptr && !scoutImage);
    fake[kSNAP_SITES[1].rva-1] ^= 1;
    CHECK(!strcmp(InstallScoutPlacement(module),"active"));
    orient = OrientFixture;
    snapToGrid = SnapFixture;

    unsigned char rig[0xa70] = {}, product[0x80] = {};
    for(unsigned offset : {0x934u,0x93cu,0xa04u,0xa0cu})
        *reinterpret_cast<unsigned char**>(rig+offset) = product;
    for(const auto& site : kSNAP_SITES) {
        auto* call = fake + site.rva;
        CHECK(call + 5 + *reinterpret_cast<const int*>(call + 1) == reinterpret_cast<unsigned char*>(&SnapScout));
        call[5] = 0xc3;
        const auto* ediArg = site.target == BuildClass::Edi ? product : rig;
        float pose[16] = {};
        pose[12] = 17.5f;
        pose[14] = 29.25f;
        strcpy_s(reinterpret_cast<char*>(product+0x68),16,"evscout_vsr");
        CHECK(CallSnap(call,pose,product,rig,ediArg));
        CHECK(pose[0] == 1.0f && pose[12] == 17.5f && pose[14] == 29.25f);
        strcpy_s(reinterpret_cast<char*>(product+0x68),16,"evrvscoutv");
        pose[8]=0.0f; pose[9]=-0.6f; pose[10]=0.8f; pose[13]=0.0f;
        CHECK(CallSnap(call,pose,product,rig,ediArg));
        CHECK(pose[5]==1.0f && pose[9]==0.0f && pose[10]==1.0f &&
              std::fabs(pose[13] - vrv::constructorscout::kBuildClearance) < 0.001f);
        // Repeated call on already-lifted build pose must be idempotent (no double-lift).
        CHECK(CallSnap(call,pose,product,rig,ediArg));
        CHECK(std::fabs(pose[13] - vrv::constructorscout::kBuildClearance) < 0.001f);
        // Elevated surface higher than ground+clearance stays preserved.
        pose[13]=3.25f;
        CHECK(CallSnap(call,pose,product,rig,ediArg));
        CHECK(pose[13]==3.25f);
        strcpy_s(reinterpret_cast<char*>(product+0x68),16,"ebgt2g_vsr");
        CHECK(CallSnap(call,pose,product,rig,ediArg));
        CHECK(pose[12] == 16.0f && pose[14] == 32.0f);
    }
}
static bool LoadCapture(const char* path,unsigned char* fake)
{
    std::ifstream file(path,std::ios::binary);std::vector<char> bytes((std::istreambuf_iterator<char>(file)),{});
    CHECK(bytes.size()>4096);if(bytes.size()<4096)return false;
    const auto* dos=reinterpret_cast<const IMAGE_DOS_HEADER*>(bytes.data());
    const auto* nt=reinterpret_cast<const IMAGE_NT_HEADERS32*>(bytes.data()+dos->e_lfanew);
    CHECK(dos->e_magic==IMAGE_DOS_SIGNATURE && nt->FileHeader.TimeDateStamp==vrv::messages::EngineTimestamp &&
        nt->OptionalHeader.SizeOfImage==vrv::messages::EngineImageSize);
    memcpy(fake,bytes.data(),nt->OptionalHeader.SizeOfHeaders);
    const auto* sections=IMAGE_FIRST_SECTION(nt);
    for(int i=0;i<nt->FileHeader.NumberOfSections;++i)
        memcpy(fake+sections[i].VirtualAddress,bytes.data()+sections[i].PointerToRawData,sections[i].SizeOfRawData);
    for(const auto& window:kProfile185)CHECK(!memcmp(fake+window.rva,window.bytes,window.size)); // embedded == capture
    return true;
}
static void LoadEmbedded(unsigned char* fake)
{
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(fake);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(fake+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=vrv::messages::EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.ImageBase=0x00de0000;nt->OptionalHeader.SizeOfImage=vrv::messages::EngineImageSize;
    for(const auto& window:kProfile185)memcpy(fake+window.rva,window.bytes,window.size);
}
int main(int argc,char**argv)
{
    float place[]={20,10,30},player[]={0,100,0},result[3]={};
    for(int i=0;i<360;i+=5) {
        const float angle=i*3.14159265f/180.f;
        player[0]=place[0]+10.f*std::sin(angle);player[2]=place[2]+10.f*std::cos(angle);
        CHECK(Front(place,player,result));
        CHECK(std::fabs(result[0]-std::sin(angle))<1.e-5f && result[1]==0 && std::fabs(result[2]-std::cos(angle))<1.e-5f);
    }
    player[0]=place[0];player[2]=place[2];CHECK(!Front(place,player,result));
    player[0]=std::numeric_limits<float>::infinity();CHECK(!Front(place,player,result));
    auto* fake=static_cast<unsigned char*>(VirtualAlloc(nullptr,vrv::messages::EngineImageSize,MEM_RESERVE|MEM_COMMIT,PAGE_EXECUTE_READWRITE));
    CHECK(fake!=nullptr);if(!fake)return 1;
    if(argc!=2){printf("A public185 capture path or 'embedded' is required for preview call-site verification.\n");return 1;}
    const bool embedded=!strcmp(argv[1],"embedded");
    if(embedded)LoadEmbedded(fake);else if(!LoadCapture(argv[1],fake))return 1;
    fake[kCALLS[1]-1]^=1;CHECK(strstr(Install(reinterpret_cast<HMODULE>(fake)),"unavailable")!=nullptr);
    CHECK(image==nullptr && fake[kCALLS[0]]==0xe8);fake[kCALLS[1]-1]^=1;
    unsigned char rotations[2][16];
    for(int i=0;i<2;++i)memcpy(rotations[i],fake+kCALLS[i]+0x30,16);
    CHECK(!strcmp(Install(reinterpret_cast<HMODULE>(fake)),"active"));
    matrix=&MatrixFixture;
    rotation=&RotationFixture;
    unsigned char actor[0x90]={};*reinterpret_cast<unsigned char**>(fake+kPLAYER)=actor;
    float original[]={0,0,1};player[0]=place[0]-30;player[1]=1000;player[2]=place[2];
    memcpy(actor+0x80,player,12);
    for(int i=0;i<2;++i) {
        void* destination=fake+kCALLS[i]+5+*reinterpret_cast<int*>(fake+kCALLS[i]+1);
        CHECK(destination==&BuildMatrix);
        CHECK(Call(destination,place,original));
        CHECK(gotPlace==place && gotFront[0]==-1 && gotFront[1]==0 && gotFront[2]==0);
        CHECK(original[0]==0 && original[1]==0 && original[2]==1);
        CHECK(!memcmp(rotations[i],fake+kCALLS[i]+0x30,16));
        CHECK(fake+kROTATE_CALLS[i]+5+*reinterpret_cast<const int*>(fake+kROTATE_CALLS[i]+1)==
            reinterpret_cast<unsigned char*>(&PreviewRotation));
        unsigned char rig[0xa70]={},building[0x80]={};
        const unsigned at=i==0?0xa30:0x960,target=i==0?0xa04:0x934;
        *reinterpret_cast<unsigned char**>(rig+target)=building;
        auto* base=reinterpret_cast<float*>(rig+at);
        base[8]=gotFront[0];base[10]=gotFront[2];
        float rotated[16]={};rotated[10]=1.0f;
        CHECK(CallRotation(rig,base,rotated));
        CHECK(rotated[8]==-1.0f && rotated[10]==0.0f && rotated[2]==1.0f);
        memcpy(building+0x68,"ibfact",7);
        rotated[8]=0.0f;rotated[10]=1.0f;facePlayer=true;
        CHECK(CallRotation(rig,base,rotated));
        CHECK(rotated[8]==1.0f && rotated[10]==0.0f);
        rotated[8]=1.0f;rotated[10]=0.0f;facePlayer=true;
        CHECK(CallRotation(rig,base,rotated));
        CHECK(rotated[8]==0.0f && rotated[10]==-1.0f && rotated[0]==-1.0f);
    }
    // Native AI/explicit-direction paths remain separate from both previews.
    for(const unsigned site:{0xba851u,0x13abe5u}) {
        CHECK(fake[site]==0xe8 && fake+site+5+*reinterpret_cast<int*>(fake+site+1)==fake+kMATRIX);
    }
    *reinterpret_cast<unsigned char**>(fake+kPLAYER)=nullptr;
    CHECK(Call(&BuildMatrix,place,original));CHECK(gotFront[2]==1 && gotFront[0]==0);
    // T-1015: green build-zone CheckFlat adapter verifies signature, patches to mov al, 1; ret, and is idempotent.
    fake[0x27191c]^=1;CHECK(strstr(InstallGreenBuildZones(reinterpret_cast<HMODULE>(fake)),"unavailable")!=nullptr);
    fake[0x27191c]^=1;
    CHECK(!strcmp(InstallGreenBuildZones(reinterpret_cast<HMODULE>(fake)),"active"));
    TestScoutPlacement(fake);
    CHECK(fake[0x27191c]==0xb0 && fake[0x27191d]==0x01 && fake[0x27191e]==0xc3);
    CHECK(!strcmp(InstallGreenBuildZones(reinterpret_cast<HMODULE>(fake)),"active"));
    image=nullptr;VirtualFree(fake,0,MEM_RELEASE);
    printf("%s: %d native building-facing checks (%s).\n",failed?"FAIL":"PASS",checks,embedded?"embedded public185 profile":"public185 capture");return failed?1:0;
}
