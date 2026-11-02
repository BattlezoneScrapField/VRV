#include "EngineHostCommands.h"
#include <cstdio>
#include <cstdlib>
#include <map>
#include <memory>
#include <string>
#include <vector>
using namespace vrv::hostcommands;
static int checks=0;
static void Check(bool value,int line,const char* expression) {
    ++checks;if(!value) {std::fprintf(stderr,"FAIL line %d: %s\n",line,expression);std::exit(1);}
}
#define CHECK(x) Check((x),__LINE__,#x)
static unsigned long observed=0;
static void __cdecl Callback(unsigned long crc) {observed=crc;}
static void __cdecl Foreign(unsigned long) {}

// Independent captured bodies, not the production verifier's expected arrays.
// Dependencies use controlled ABI stubs; this executes the actual public185
// creation/name-lookup/hash-lookup wrappers, not a live game or MPI session.
static constexpr char CreateHex[]="558bec516a00ff7508e88a3b290059598b4d08e8a23b29008b4040c74028d8fbe700595dc3";
static constexpr char LookupHex[]="558bec5151a134c0230133c58945fc8365f8008d4508508d45f8b9b032640b50e8eca6cdff8b45f83b05b432640b750433c0eb038b400c8b4dfc33cde8c1f9d3ffc9c3";
static constexpr char MakeHex[]="558bec8b4d08e827fcffff8b4840c7401c050000008b090b4d0c83c9018948185dc3";
static constexpr char FindHex[]="6a0051e8c3a7ffff50e886feffff83c40cc3";
struct Item {unsigned char bytes[0x5c]{};};
struct Node {DWORD links[3]{};Item* item=nullptr;};
struct Context {DWORD flags=0;Item* root=nullptr;DWORD map[8]{};Handler callback=nullptr;};
static_assert(offsetof(Context,callback)==0x28,"Captured scope handler offset");
struct Engine;
static Engine* active=nullptr;
static DWORD __cdecl Hash(const char* name,DWORD seed) {
    // Controlled case-folded hash: the captured name wrapper must pass seed 0
    // and use its returned key in the captured registry lookup.
    DWORD value=seed;
    for(;*name;++name) {const unsigned char c=static_cast<unsigned char>(*name);value=value*33+(c>='A'&&c<='Z'?c+32:c);}
    return value;
}
static void __fastcall LookupStub(void*,void*,Node** out,const DWORD* key);
static Item* __fastcall MakeStub(const char* name);
struct Engine {
    unsigned char* image=nullptr;
    IMAGE_NT_HEADERS32* nt=nullptr;
    std::map<DWORD,std::unique_ptr<Node>> nodes;
    std::vector<std::unique_ptr<Item>> items;
    Context context;
    Node sentinel;
    int creates=0;
    bool badOwner=false,badRoot=false;
    Engine() {
        CHECK(!active);active=this;
        image=static_cast<unsigned char*>(VirtualAlloc(nullptr,vrv::messages::EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
        CHECK(image);
        Page(0);auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);
        dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
        nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);
        nt->Signature=IMAGE_NT_SIGNATURE;nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;
        nt->FileHeader.TimeDateStamp=vrv::messages::EngineTimestamp;
        nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;
        nt->OptionalHeader.SizeOfImage=vrv::messages::EngineImageSize;
        Hex(0x9f9fc,CreateHex);Hex(0x33344a,LookupHex);Hex(0x333594,MakeHex);Hex(0x3335b6,FindHex);
        Relocate(0x9f9fc+30);Relocate(0x33344a+6);Relocate(0x33344a+27);Relocate(0x33344a+42);
        Stub(0x3331c6,reinterpret_cast<void*>(&MakeStub));
        Stub(0x32dd81,reinterpret_cast<void*>(&Hash));
        Stub(0xdb5b,reinterpret_cast<void*>(&LookupStub));
        Page(0x72e4c);image[0x72e4c]=0xc3; // cookie checker, no retained fixture stack
        Page(0x9fbd8);image[0x9fbd8]=0xc3;
        Page(0x45c034);*reinterpret_cast<DWORD*>(image+0x45c034)=0x12345678;
        Page(0xa8632b0);*reinterpret_cast<Node**>(image+0xa8632b4)=&sentinel;
        CHECK(FlushInstructionCache(GetCurrentProcess(),nullptr,0));
    }
    ~Engine() {active=nullptr;CHECK(VirtualFree(image,0,MEM_RELEASE));}
    void Page(DWORD rva) {
        CHECK(VirtualAlloc(image+(rva&~0xfffU),4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE));
    }
    void Hex(DWORD rva,const char* text) {
        Page(rva);const size_t size=std::strlen(text)/2;
        for(size_t i=0;i<size;++i) {char byte[3]={text[2*i],text[2*i+1],0};image[rva+i]=static_cast<unsigned char>(std::strtoul(byte,nullptr,16));}
    }
    void Relocate(DWORD rva) {
        DWORD absolute=0;std::memcpy(&absolute,image+rva,4);
        absolute=absolute-0xde0000+static_cast<DWORD>(reinterpret_cast<std::uintptr_t>(image));
        std::memcpy(image+rva,&absolute,4);
    }
    void Stub(DWORD rva,void* target) {Page(rva);vrv::messages::Jump(image+rva,target);}
    HMODULE Module() const {return reinterpret_cast<HMODULE>(image);}
    Item* Existing(const char* name) const {
        const auto found=nodes.find(Hash(name,0));return found==nodes.end()?nullptr:found->second->item;
    }
    Item* Add(const char* name,DWORD type,Context* owner) {
        CHECK(!Existing(name));auto item=std::make_unique<Item>();auto* address=item.get();
        *reinterpret_cast<DWORD*>(address->bytes+0x1c)=type;
        *reinterpret_cast<Context**>(address->bytes+0x40)=owner;
        auto node=std::make_unique<Node>();node->item=address;nodes.emplace(Hash(name,0),std::move(node));
        items.push_back(std::move(item));return address;
    }
    void Emit(const char* name) {
        auto* item=Existing(name);CHECK(item);
        auto* owner=*reinterpret_cast<Context**>(item->bytes+0x40);CHECK(owner && owner->callback);
        owner->callback(Hash(name,0));
    }
};
static void __fastcall LookupStub(void* registry,void*,Node** out,const DWORD* key) {
    CHECK(registry==active->image+0xa8632b0);
    const auto found=active->nodes.find(*key);
    *out=found==active->nodes.end()?&active->sentinel:found->second.get();
}
static Item* __fastcall MakeStub(const char* name) {
    ++active->creates;
    if(!active->context.root) {
        auto* root=active->Add("vrvhostpolicy",active->badRoot?5:6,nullptr);
        *reinterpret_cast<Context**>(root->bytes+0xc)=&active->context;
        active->context.root=active->badOwner?nullptr:root;
    }
    return active->Add(name,0,&active->context);
}
int main() {
    CHECK(!VerifiedRegistry(nullptr));CHECK(!VerifiedRegistry(reinterpret_cast<HMODULE>(1)));
    {
        Engine engine;CommandScope scope;
        CHECK(VerifiedRegistry(engine.Module())==engine.image);
        CHECK(!scope.Active());CHECK(scope.Remove());CHECK(!scope.Install(engine.Module(),nullptr));
        const DWORD timestamp=engine.nt->FileHeader.TimeDateStamp;
        ++engine.nt->FileHeader.TimeDateStamp;CHECK(!scope.Install(engine.Module(),Callback));
        engine.nt->FileHeader.TimeDateStamp=timestamp;
        for(const DWORD rva:{0x9f9fcU,0x33344aU,0x333594U,0x3335b6U,0x9f9fcU+30,0x33344aU+6,0x33344aU+27,0x33344aU+42}) {
            engine.image[rva]^=1;CHECK(!scope.Install(engine.Module(),Callback));CHECK(engine.creates==0);engine.image[rva]^=1;
        }
        CHECK(scope.Install(engine.Module(),Callback));CHECK(scope.Active());
        CHECK(engine.creates==CommandCount);
        CHECK(scope.Install(engine.Module(),Callback));CHECK(engine.creates==CommandCount);
        CHECK(!scope.Install(engine.Module(),Foreign));
        CHECK(!scope.Install(reinterpret_cast<HMODULE>(engine.image+1),Callback));
        CommandScope second;CHECK(!second.Install(engine.Module(),Foreign));CHECK(engine.context.callback==Callback);
        // No current mission exists in this process. The owned scope callback
        // still receives each command's CRC synchronously, without a timer.
        for(const auto* name:Names) {observed=0;engine.Emit(name);CHECK(observed==Hash(name,0));}
        engine.context.callback=Foreign;CHECK(!scope.Active());CHECK(!scope.Remove());
        CHECK(!scope.Install(engine.Module(),Callback));CHECK(engine.context.callback==Foreign);
        engine.context.callback=Callback;
        auto* root=engine.context.root;
        *reinterpret_cast<DWORD*>(root->bytes+0x1c)=5;CHECK(!scope.Active());CHECK(!scope.Remove());
        *reinterpret_cast<DWORD*>(root->bytes+0x1c)=6;
        engine.context.root=nullptr;CHECK(!scope.Remove());engine.context.root=root;
        auto* first=engine.Existing(Names[0]);auto saved=std::move(engine.nodes[Hash(Names[0],0)]);
        engine.nodes.erase(Hash(Names[0],0));CHECK(!scope.Active());CHECK(!scope.Remove());
        engine.nodes.emplace(Hash(Names[0],0),std::move(saved));
        Context foreignContext;
        *reinterpret_cast<Context**>(first->bytes+0x40)=&foreignContext;
        CHECK(!scope.Active());CHECK(!scope.Remove());CHECK(foreignContext.callback==nullptr);
        *reinterpret_cast<Context**>(first->bytes+0x40)=&engine.context;
        *reinterpret_cast<DWORD*>(first->bytes+0x1c)=2;CHECK(!scope.Remove());
        *reinterpret_cast<DWORD*>(first->bytes+0x1c)=5;
        CHECK(scope.Remove());CHECK(!scope.Active());
        CHECK(engine.context.callback==reinterpret_cast<Handler>(engine.image+0x9fbd8));
        CHECK(scope.Remove());CHECK(!scope.Install(engine.Module(),Callback));CHECK(engine.creates==CommandCount);
    }
    for(int collision=-1;collision<static_cast<int>(CommandCount);++collision) {
        Engine engine;CommandScope scope;
        engine.Add(collision<0?ScopeName:Names[collision],6,&engine.context);
        engine.context.callback=Foreign;
        CHECK(!scope.Install(engine.Module(),Callback));CHECK(engine.creates==0);CHECK(engine.context.callback==Foreign);
    }
    for(int failure=0;failure<2;++failure) {
        Engine engine;CommandScope scope;engine.badOwner=failure==0;engine.badRoot=failure==1;
        CHECK(!scope.Install(engine.Module(),Callback));CHECK(!scope.Active());CHECK(engine.creates==1);
        CHECK(!scope.Install(engine.Module(),Callback));CHECK(engine.creates==1);CHECK(scope.Remove());
    }
    std::printf("PASS: %d native host-command checks (controlled x86 fixture; no live MPI)\n",checks);
}
