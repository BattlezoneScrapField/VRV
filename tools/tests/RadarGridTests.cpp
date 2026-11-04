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
    for(int density:{Sparse,Dense}){
        Check(BuildCopy(output.data(),output.size(),image.Body(),Address(image.bytes),density,32,1.0f/32),"build native grid operand copy");
        const unsigned char stride=density==Sparse?32:8,shift=density==Sparse?5:3;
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
    Check(adapter.Set(Standard,image.Module())&&!adapter.Installed(),"default profile installs no hook");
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
    Check(adapter.Set(Dense,image.Module()),"install before foreign-patch negative control");
    unsigned char patch[5];std::memcpy(patch,image.bytes+CallRva,5);image.Protect(PAGE_EXECUTE_READWRITE);image.bytes[CallRva]=0x90;image.Protect(PAGE_EXECUTE_READ);
    Check(!adapter.Remove()&&image.bytes[CallRva]==0x90,"cleanup never overwrites a foreign native patch");
    image.Protect(PAGE_EXECUTE_READWRITE);std::memcpy(image.bytes+CallRva,patch,5);image.Protect(PAGE_EXECUTE_READ);
    Check(adapter.Remove(),"cleanup succeeds after ownership is restored");
    image.Protect(PAGE_EXECUTE_READWRITE);image.Body()[0]^=1;image.Protect(PAGE_EXECUTE_READ);
    Check(!adapter.Set(Dense,image.Module())&&!adapter.Installed()&&std::memcmp(image.bytes+CallRva,original.data(),5)==0,"changed actual native body is refused without touching its caller");
    std::puts("PASS: captured native public185 grid identity, ASLR, copies and lifecycle (no gameplay claim)");
}
int main(int argc,char** argv){
    Check(Normalize(-1)==Standard&&Normalize(3)==Standard,"invalid settings fall back to Standard");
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
