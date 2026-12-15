#include "EngineRadarGrid.h"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <limits>
#include <string>
#include <vector>
using namespace vrv::radargrid;
static int checks=0;
static void Check(bool yes,const char* why){++checks;if(!yes){std::fprintf(stderr,"FAIL radar grid: %s\n",why);std::exit(1);}}
struct Image {
    unsigned char* bytes=nullptr;
    Image(){
        bytes=static_cast<unsigned char*>(VirtualAlloc(nullptr,vrv::messages::EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
        Check(bytes!=nullptr,"reserve relocated image");
        Commit(0,4096);Commit(GridRva,4096);Commit(ScaleRva,4096);Commit(RadiusRva,4096);
        auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(bytes);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
        auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(bytes+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
        nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=vrv::messages::EngineTimestamp;
        nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=vrv::messages::EngineImageSize;
        *reinterpret_cast<float*>(bytes+ScaleRva)=32;*reinterpret_cast<float*>(bytes+InverseRva)=1.0f/32;
        *reinterpret_cast<float*>(bytes+RadiusRva)=128;
    }
    void Commit(DWORD rva,size_t size){Check(VirtualAlloc(bytes+(rva&~0xfffU),size,MEM_COMMIT,PAGE_READWRITE)!=nullptr,"commit selected native image pages");}
    void Protect(DWORD protection){DWORD old=0;Check(VirtualProtect(bytes+(GridRva&~0xfffU),4096,protection,&old)!=FALSE,"change fixture code protection");}
    unsigned char* Body()const{return bytes+GridRva;}
    HMODULE Module()const{return reinterpret_cast<HMODULE>(bytes);}
    ~Image(){VirtualFree(bytes,0,MEM_RELEASE);}
};
// A stand-in for the engine's draw routines at their real offsets, reached through
// the production calling conventions in both Debug and Release.
struct Engine {
    float height=0;int vertexRoom=0,indexRoom=0,format=0,stride=0,vertexCount=0,indexCount=0,zero=-1;int vertexUnlock=0,indexUnlock=0,allocated=0;
    int range[7]={};void* rangeItem=nullptr;void* finished=nullptr;int heightX=0,heightZ=0;bool room=true;
    LineVertex vertices[2]={};std::uint16_t indices[2]={};unsigned char item[0x140]={};
};
static Engine engine;
static void __cdecl SeeHeight(int x,int z){engine.heightX=x;engine.heightZ=z;}
__declspec(naked) static void FakeHeight(){__asm{
    push edx
    push ecx
    call SeeHeight
    add esp,8
    movss xmm0,engine.height
    ret
}}
static bool __fastcall FakeVertexRoom(int n){engine.vertexRoom=n;return engine.room;}
static bool __fastcall FakeIndexRoom(int n){engine.indexRoom=n;return true;}
static LineVertex* __cdecl SeeVertices(int count,int stride,int format,int* first,int* handle,int zero){
    engine.vertexCount=count;engine.stride=stride;engine.format=format;engine.zero=zero;*first=5;*handle=0x1234;return engine.vertices;
}
__declspec(naked) static void FakeVertices(){__asm{
    push ebp
    mov ebp,esp
    push dword ptr [ebp+20]
    push dword ptr [ebp+16]
    push dword ptr [ebp+12]
    push dword ptr [ebp+8]
    push edx
    push ecx
    call SeeVertices
    add esp,24
    pop ebp
    ret
}}
static std::uint16_t* __cdecl SeeIndices(int count,int* first,int* handle){engine.indexCount=count;*first=9;*handle=0x5678;return engine.indices;}
__declspec(naked) static void FakeIndices(){__asm{
    push ebp
    mov ebp,esp
    push dword ptr [ebp+8]
    push edx
    push ecx
    call SeeIndices
    add esp,12
    pop ebp
    ret
}}
static void __fastcall FakeUnlockVertices(int handle){if(handle==0x1234)++engine.vertexUnlock;}
static void __fastcall FakeUnlockIndices(int handle){if(handle==0x5678)++engine.indexUnlock;}
static void* __stdcall FakeAllocate(unsigned size){engine.allocated=static_cast<int>(size);return engine.item;}
struct FakeItem {
    void* __thiscall Construct(){return this;}
    void __thiscall Range(int a,int b,int c,void* d,int e,int f,int g){engine.range[0]=a;engine.range[1]=b;engine.range[2]=c;engine.rangeItem=d;engine.range[4]=e;engine.range[5]=f;engine.range[6]=g;}
    void __thiscall Finish(){engine.finished=this;}
    void __thiscall Colour(unsigned packed){auto* out=reinterpret_cast<float*>(this);out[0]=((packed>>16)&255)/255.0f;out[1]=((packed>>8)&255)/255.0f;out[2]=(packed&255)/255.0f;out[3]=(packed>>24)/255.0f;}
};
template<class T> static const void* CodeOf(T member){const void* code=nullptr;std::memcpy(&code,&member,sizeof(code));return code;}
static void Route(Image& image,DWORD rva,const void* to){
    Check(VirtualAlloc(image.bytes+(rva&~0xfffU),4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit a stand-in routine");
    image.bytes[rva]=0xe9;Word(image.bytes+rva+1,Address(to)-Address(image.bytes+rva+5));
}
static void AirLine(){
    Image image;
    Route(image,HeightRva,reinterpret_cast<const void*>(&FakeHeight));
    Route(image,VertexRoomRva,reinterpret_cast<const void*>(&FakeVertexRoom));
    Route(image,IndexRoomRva,reinterpret_cast<const void*>(&FakeIndexRoom));
    Route(image,VerticesRva,reinterpret_cast<const void*>(&FakeVertices));
    Route(image,UnlockVerticesRva,reinterpret_cast<const void*>(&FakeUnlockVertices));
    Route(image,IndicesRva,reinterpret_cast<const void*>(&FakeIndices));
    Route(image,UnlockIndicesRva,reinterpret_cast<const void*>(&FakeUnlockIndices));
    Route(image,AllocateRva,reinterpret_cast<const void*>(&FakeAllocate));
    Route(image,ConstructRva,CodeOf(&FakeItem::Construct));
    Route(image,RangeRva,CodeOf(&FakeItem::Range));
    Route(image,FinishRva,CodeOf(&FakeItem::Finish));
    Route(image,ColourRva,CodeOf(&FakeItem::Colour));
    for(DWORD rva:{CentreRva,RedRva,GreenRva,BlueRva,LineEffectRva,LineFlagsRva,LineMaskRva})image.Commit(rva,4096);
    auto* centre=reinterpret_cast<float*>(image.bytes+CentreRva);centre[0]=101;centre[1]=60;centre[2]=-33;
    *reinterpret_cast<float*>(image.bytes+ViewScaleRva)=0.5f;
    image.bytes[RedRva]=255;image.bytes[GreenRva]=128;image.bytes[BlueRva]=0;
    *reinterpret_cast<unsigned*>(image.bytes+LineEffectRva)=0xabcd;
    *reinterpret_cast<unsigned*>(image.bytes+LineFlagsRva)=1;
    *reinterpret_cast<unsigned*>(image.bytes+LineMaskRva)=0xffffffffU;
    engine.height=20;
    Check(SubmitAirLine(image.bytes,0.5f),"forty metres of air draws the line");
    Check(engine.heightX==51&&engine.heightZ==-16,"the ground is read at the player's nearest cell");
    Check(engine.vertexRoom==2&&engine.indexRoom==2&&engine.vertexCount==2&&engine.indexCount==2&&engine.stride==28&&engine.format==7&&engine.zero==0,"the grid's vertex format and room checks");
    Check(engine.vertices[0].x==101&&engine.vertices[0].y==60&&engine.vertices[0].z==-33,"the line starts at the player");
    Check(engine.vertices[1].x==101&&engine.vertices[1].y==20&&engine.vertices[1].z==-33,"it ends straight below, on the ground");
    Check(engine.vertices[0].r==1&&engine.vertices[0].g==128/255.0f&&engine.vertices[0].b==0&&engine.vertices[0].a==1&&engine.vertices[1].r==1&&engine.vertices[1].a==1,"both ends carry the radar's line colour at full strength");
    Check(engine.indices[0]==0&&engine.indices[1]==1&&engine.vertexUnlock==1&&engine.indexUnlock==1,"two indices, both buffers unlocked");
    Check(engine.allocated==0x140&&engine.finished==engine.item&&engine.rangeItem==engine.item,"allocated, ranged and finished on one item");
    Check(engine.range[0]==0x1234&&engine.range[1]==0x5678&&engine.range[2]==5&&engine.range[4]==2&&engine.range[5]==9&&engine.range[6]==1,"one line from the buffers' reserved slots");
    Check(*reinterpret_cast<unsigned*>(engine.item+0xac)==0xabcd&&*reinterpret_cast<unsigned*>(engine.item+0x24)==0&&engine.item[0x20]==1&&*reinterpret_cast<unsigned*>(engine.item+0x110)==(0x8065281cU|1),"the grid's material");
    const auto* m=reinterpret_cast<const float*>(engine.item+0xd0);
    Check(m[0]==0.5f&&m[5]==0.5f&&m[10]==0.5f&&m[12]==-50.5f&&m[13]==-30&&m[14]==16.5f&&m[15]==1,"the matrix centres the player and scales metres as the radar does");
    *reinterpret_cast<float*>(image.bytes+RadiusRva)=25;
    Check(SubmitAirLine(image.bytes,0.5f)&&engine.vertices[1].y==60-25*kLineReach,"ground further down than the disc shows ends the line at its rim");
    *reinterpret_cast<float*>(image.bytes+RadiusRva)=128;
    const int allocations=engine.vertexRoom;engine.vertexRoom=0;engine.height=57;
    Check(!SubmitAirLine(image.bytes,0.5f)&&engine.vertexRoom==0,"on the ground nothing is drawn or reserved");
    engine.vertexRoom=allocations;engine.height=20;engine.room=false;engine.finished=nullptr;
    Check(!SubmitAirLine(image.bytes,0.5f)&&!engine.finished,"no room in the buffers: nothing is drawn");
    engine.room=true;centre[1]=std::numeric_limits<float>::quiet_NaN();
    Check(!SubmitAirLine(image.bytes,0.5f),"an invalid position is refused");
}
static void Synthetic(Image& image){
    auto* body=image.Body();std::memset(body,0x90,GridBytes);
    for(unsigned offset:Relocations)Word(body+offset,Address(image.bytes)+0x2000+offset);
    for(const auto& call:Calls){body[call.offset]=0xe8;Word(body+call.offset+1,Address(image.bytes+call.target)-Address(body+call.offset+5));}
    const unsigned reciprocal[]={0x151,0x18d,0x1c9,0x210,0x379,0x3af};
    for(unsigned offset:reciprocal){const unsigned char prefix[]={0xf3,0x0f,0x59,0x05};std::memcpy(body+offset,prefix,4);Word(body+offset+4,Address(image.bytes+InverseRva));}
    const unsigned char row[]={0xf3,0x0f,0x59,0x05},vertex[]={0xf3,0x0f,0x58,0x15};
    std::memcpy(body+0x328,row,4);Word(body+0x32c,Address(image.bytes+ScaleRva));
    std::memcpy(body+0x4d7,vertex,4);Word(body+0x4db,Address(image.bytes+0x41d5ac));
    const unsigned char xShift[]={0xc1,0xe1,4},zShift[]={0xc1,0xe0,4},xAdd[]={0x83,0x45,0xdc,16},zAdd[]={0x83,0xc0,16};
    std::memcpy(body+0x3d1,xShift,3);std::memcpy(body+0x313,zShift,3);
    std::memcpy(body+0x4d2,xAdd,4);std::memcpy(body+0x4fe,zAdd,3);
    image.bytes[CallRva]=0xe8;Word(image.bytes+CallRva+1,Address(body)-Address(image.bytes+CallRva+5));
}
static void Copies(Image& image){
    const std::string original(reinterpret_cast<const char*>(image.Body()),GridBytes);
    std::vector<unsigned char> output(PageBytes);
    const int stops[]={Sparsest,Sparse,Dense,Densest};
    for(int density : stops){
        Check(BuildCopy(output.data(),output.size(),image.Body(),Address(image.bytes),density,32,1.0f/32),"build native grid operand copy");
        // The stops and their cells: 25 % steps 64 cells, 50 % 32, 200 % 8, 400 % 4.
        const unsigned char shift=density==Sparsest?6:density==Sparse?5:density==Dense?3:2;
        const unsigned char stride=static_cast<unsigned char>(1U<<shift);
        Check(output[0x315]==shift&&output[0x3d3]==shift&&output[0x4d5]==stride&&output[0x500]==stride,"both terrain sample axes use the same chosen cell stride");
        float values[3]={};std::memcpy(values,output.data()+ConstantsOffset,sizeof(values));
        Check(values[0]*values[1]==1&&values[1]==stride*2.0f&&values[2]==stride,"allocation, world clipping and vertex spacing preserve two-metre terrain cells");
        for(const auto& call:Calls)Check(Address(output.data()+call.offset+5)+Word(output.data()+call.offset+1)==Address(image.bytes+call.target),"every relocated native external call reaches its original target");
        Check(Word(output.data()+0x155)==Address(output.data()+ConstantsOffset)&&Word(output.data()+0x32c)==Address(output.data()+ConstantsOffset+4)&&Word(output.data()+0x4db)==Address(output.data()+ConstantsOffset+8),"cloned scale operands use private constants, not shared terrain globals");
        Check(std::memcmp(image.Body(),original.data(),GridBytes)==0,"original grid body remains byte-identical");
    }
    Check(!BuildCopy(output.data(),PageBytes-1,image.Body(),Address(image.bytes),Dense,32,1.0f/32),"short executable allocation is refused");
    Check(!BuildCopy(output.data(),PageBytes,image.Body(),Address(image.bytes),Standard,32,1.0f/32),"standard selects the untouched original instead of a private approximation");
    auto* body=image.Body();const unsigned saved=Word(body+Calls[0].offset+1);Word(body+Calls[0].offset+1,saved+1);
    Check(!BuildCopy(output.data(),PageBytes,body,Address(image.bytes),Dense,32,1.0f/32),"changed external call target is refused before executable publication");
    Word(body+Calls[0].offset+1,saved);
    Check(*reinterpret_cast<float*>(image.bytes+ScaleRva)==32&&*reinterpret_cast<float*>(image.bytes+InverseRva)==1.0f/32,"shared terrain scale globals were never written");
}
static std::vector<unsigned char> Read(const char* path){std::ifstream in(path,std::ios::binary);Check(static_cast<bool>(in),"open explicitly supplied native image");return {std::istreambuf_iterator<char>(in),{}};}
static void Native(const char* path){
    const auto file=Read(path);Check(file.size()>0x100,"native PE headers exist");
    const auto* dos=reinterpret_cast<const IMAGE_DOS_HEADER*>(file.data());
    Check(dos->e_magic==IMAGE_DOS_SIGNATURE&&dos->e_lfanew>0&&static_cast<size_t>(dos->e_lfanew)+sizeof(IMAGE_NT_HEADERS32)<file.size(),"native PE header is in bounds");
    const auto* nt=reinterpret_cast<const IMAGE_NT_HEADERS32*>(file.data()+dos->e_lfanew);
    Check(nt->Signature==IMAGE_NT_SIGNATURE&&nt->OptionalHeader.Magic==IMAGE_NT_OPTIONAL_HDR32_MAGIC,"native image is PE32");
    const auto* sections=IMAGE_FIRST_SECTION(nt);
    auto copy=[&](DWORD rva,size_t count,unsigned char* out){
        for(unsigned i=0;i<nt->FileHeader.NumberOfSections;++i){const auto& section=sections[i];
            if(rva>=section.VirtualAddress&&rva-section.VirtualAddress+count<=section.SizeOfRawData){
                const size_t at=section.PointerToRawData+rva-section.VirtualAddress;Check(at+count<=file.size(),"native source range is backed by PE bytes");std::memcpy(out,file.data()+at,count);return;}}
        Check(false,"native source range is available");
    };
    Image image;copy(GridRva,GridBytes,image.Body());copy(CallRva,5,image.bytes+CallRva);
    for(unsigned offset:Relocations)Word(image.Body()+offset,Word(image.Body()+offset)-nt->OptionalHeader.ImageBase+Address(image.bytes));
    Check(Digest(image.Body(),Address(image.bytes))==OriginalDigest,"full captured native grid checksum matches the production profile after ASLR relocation");
    Copies(image);image.Protect(PAGE_EXECUTE_READ);
    Check(VerifiedGrid(image.Module())==image.bytes,"production image verifier accepts actual captured native grid");
    const std::string original(reinterpret_cast<const char*>(image.bytes+CallRva),5);
    Adapter adapter;
    Check(adapter.Set(Standard,image.Module())&&!adapter.Installed(),"standard grid with the line off installs no hook");
    Check(adapter.SetAirLine(true,image.Module())&&adapter.Installed()&&adapter.AirLine()&&adapter.Selected()==Standard,"the airborne line alone installs the adapter over the original grid");
    Check(adapter.Set(Dense,image.Module())&&adapter.AirLine()&&adapter.Selected()==Dense,"density changes keep the line");
    Check(adapter.SetAirLine(false,image.Module())&&!adapter.AirLine()&&adapter.Selected()==Dense,"the line's switch keeps the density");
    Check(adapter.Remove()&&!adapter.Installed()&&!adapter.AirLine()&&std::memcmp(image.bytes+CallRva,original.data(),5)==0,"mission exit clears the line and restores the caller");
    for(int cycle=0;cycle<3;++cycle){
        Check(adapter.Set(Dense,image.Module())&&adapter.Installed()&&adapter.Effective()==Dense,"install actual verified native dense renderer");
        Check(adapter.Set(Sparse,image.Module())&&adapter.Effective()==Sparse,"live density changes select the sparse variant without a second install");
        *reinterpret_cast<float*>(image.bytes+RadiusRva)=1000000;
        Check(adapter.Effective()==Standard,"oversized native extents fall back before 16-bit allocation can overflow");
        *reinterpret_cast<float*>(image.bytes+RadiusRva)=128;
        Check(adapter.Set(Standard,image.Module())&&adapter.Effective()==Standard,"standard uses the actual original native geometry");
        Check(adapter.Remove()&&!adapter.Installed()&&std::memcmp(image.bytes+CallRva,original.data(),5)==0,"mission exit restores the exact original native caller");
        Check(adapter.Remove(),"repeated cleanup is harmless");
    }
    {
        Adapter body;
        image.Protect(PAGE_EXECUTE_READWRITE);image.Body()[0]^=1;image.Protect(PAGE_EXECUTE_READ);
        Check(!body.Set(Dense,image.Module())&&!body.Installed()&&std::memcmp(image.bytes+CallRva,original.data(),5)==0,"changed actual native body is refused without touching its caller");
        image.Protect(PAGE_EXECUTE_READWRITE);image.Body()[0]^=1;image.Protect(PAGE_EXECUTE_READ);
    }
    Check(adapter.Set(Dense,image.Module()),"install before foreign-patch negative control");
    unsigned char patch[5];std::memcpy(patch,image.bytes+CallRva,5);image.Protect(PAGE_EXECUTE_READWRITE);image.bytes[CallRva]=0x90;image.Protect(PAGE_EXECUTE_READ);
    Check(!adapter.Remove()&&image.bytes[CallRva]==0x90,"cleanup never overwrites a foreign native patch");
    image.Protect(PAGE_EXECUTE_READWRITE);std::memcpy(image.bytes+CallRva,patch,5);image.Protect(PAGE_EXECUTE_READ);
    Check(!adapter.Remove(),"a conflict stays after the original bytes come back");
    Check(adapter.Current()==vrv::nativepatch::State::Conflict,"the foreign patch leaves the transaction in Conflict");
    Check(!adapter.Set(Dense,image.Module())&&adapter.Installed()&&std::memcmp(image.bytes+CallRva,patch,5)==0,"a conflicting adapter never writes the site again");

    std::puts("PASS: captured native public185 grid identity, ASLR, copies and lifecycle (no gameplay claim)");
}
int main(int argc,char** argv){
    Check(Normalize(0)==Standard&&Normalize(-1)==Standard&&Normalize(3)==25&&Normalize(401)==400,"a missing density falls back to Standard, a percent past the ends to its stop");
    Check(Airborne(64,60)&&!Airborne(63.9f,60)&&!Airborne(60,60)&&!Airborne(50,60)&&!Airborne(std::numeric_limits<float>::quiet_NaN(),60)&&!Airborne(60,std::numeric_limits<float>::infinity()),"airborne needs four metres of clear air and finite heights");
    Check(LineFoot(100,70,128)==70&&LineFoot(100,20,128)==100-128*kLineReach&&LineFoot(100,20,0)==20&&LineFoot(100,20,std::numeric_limits<float>::quiet_NaN())==20,"the foot is the ground or the disc's rim");
    AirLine();
    Check(Scales(32,1.0f/32)&&!Scales(0,1)&&!Scales(32,1)&&!Scales(std::numeric_limits<float>::infinity(),1),"only finite positive reciprocal terrain scales are admitted");
    Check(Fits(128,1.0f/32,Dense)&&!Fits(1000000,1.0f/32,Dense)&&!Fits(-1,1.0f/32,Dense)&&!Fits(std::numeric_limits<float>::quiet_NaN(),1,Dense),"geometry bound rejects excessive or invalid native ranges");
    Image first,second;Synthetic(first);Synthetic(second);
    Check(Digest(first.Body(),Address(first.bytes))==Digest(second.Body(),Address(second.bytes)),"all recorded absolute operands normalize across distinct image bases");
    const unsigned digest=Digest(first.Body(),Address(first.bytes));first.Body()[0]^=1;
    Check(Digest(first.Body(),Address(first.bytes))!=digest,"a changed non-relocation instruction changes the complete-body checksum");first.Body()[0]^=1;
    Copies(first);first.Protect(PAGE_EXECUTE_READ);
    Adapter unsupported;const std::string call(reinterpret_cast<const char*>(first.bytes+CallRva),5);
    Check(unsupported.Set(Standard,first.Module())&&!unsupported.Installed(),"unchanged default works on an unsupported renderer without installing code");
    Check(!unsupported.Set(Dense,first.Module())&&!unsupported.Installed()&&std::memcmp(first.bytes+CallRva,call.data(),5)==0,"unknown complete native body is rejected without executable mutation");
    if(argc==2)Native(argv[1]);else Check(argc==1,"at most one explicit native image is supplied");
    std::printf("PASS: %d radar grid density/ASLR/operand/lifecycle checks\n",checks);
}
