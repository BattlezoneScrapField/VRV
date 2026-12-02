#include "EnginePhysics.h"
#include "EngineJet.h"
#include "EngineWorldMotion.h"
#include "NativeJet.h"
#include "AiScriptPause.h"
#include "CameraPodPhysics.h"
#include "HostPolicy.h"
#include "Untouchable.h"
#include "NativeOrderStream.h"
#include <cstdio>
#include <cstdlib>
#include <limits>

using namespace vrv::messages;
static int checks=0;
static void Check(bool ok,const char* text) {++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",text);std::exit(1);}}
using Handle=int;
enum ObjectInfoType {Get_Weapon0ODF,Get_Weapon1ODF,Get_Weapon2ODF,Get_Weapon3ODF,Get_Weapon4ODF,Get_GOClass};
static bool fixturePlayer=true,alive=true,hoverCraft=true,realSpecial=false;
static bool fixturePilot=false;
static bool fixtureNetwork=true;
static const char* cameraPodClass=nullptr;
static bool IsPerson(Handle) {return fixturePilot;}
static bool deployed=false;
struct VehicleControls {bool jump=false,special=false;};
static VehicleControls fixtureControls;
static const char* weaponNames[5]={"gun","","","","vrv_nativejet.odf"};
static bool GetObjInfo(Handle,ObjectInfoType slot,char* name) {
    const char* value=slot==Get_GOClass?(cameraPodClass?cameraPodClass:hoverCraft?"CLASS_HOVER":"CLASS_BUILDING"):weaponNames[slot];
    strcpy_s(name,64,value);return true;
}
static bool IsPlayer(Handle) {return fixturePlayer;}
static bool IsAlive2(Handle) {return alive;}
static bool IsDeployed(Handle) {return deployed;}
static bool IsNetworkOn() {return fixtureNetwork;}
namespace vrv {namespace aijet {
inline JetBoost::Rules localRules=JetBoost::DefaultRules();inline bool localEnabled=true;
inline int eligibleCalls=0;
inline bool requestJet=false;
inline bool Eligible(Handle) {++eligibleCalls;return true;}
inline bool Control(Handle,std::uintptr_t,JetBoost::State,const JetBoost::Rules&,bool enabled,int) {return enabled && requestJet;}
}}
[[maybe_unused]] static VehicleControls GetControls(Handle) {return fixtureControls;}
[[maybe_unused]] static bool HasSpecialWeapon(Handle) {return realSpecial;}
static int fixtureWorld=0;
static int GetCurWorld() {return fixtureWorld;}
static float TerrainFindFloor(float,float) {return 0.0f;}
static void VrvLog(const char*,...) {}
[[maybe_unused]] static void NativePilotRetreatForImage(Handle,unsigned char*,unsigned char*) {}
static vrv::airroll::Input LocalAirRollInput(Handle) {
    Check(false,"a synthetic engine image must not sample the live Air Roll input");
    return vrv::airroll::Input::Idle;
}
static void ApplyAirRoll(Handle,vrv::airroll::Input,float,bool) {
    Check(false,"a synthetic engine image must not run the live Air Roll controller");
}
#include "RetreatBoost.h"
#include "native_input.inc"
static int nativeFires=0,dispatchCallbacks=0;
static bool fixtureJet=false;
static unsigned char decodedInput[40]={};
static unsigned char* __fastcall ReadFixtureInput(int,int) {decodedInput[37]=fixtureJet?1:0;return decodedInput;}
static bool SampleJet() {return fixtureJet;}
static unsigned char* codecDecoded=nullptr;
static std::uintptr_t __fastcall DecodeFixture(unsigned char* wire,void*) {
    std::memset(codecDecoded,0,37);
    codecDecoded[0x1c]=(wire[8]&0x10)?1:0; // native Jump
    codecDecoded[0x1b]=(wire[8]&8)?1:0; // native Special
    return 0x12345678;
}
static unsigned char* bindingImage=nullptr;
static int impulses=0,legacyBurns=0;
static void __fastcall NativeImpulse(void* actor,void*,const float* value) {
    auto* velocity=reinterpret_cast<float*>(static_cast<unsigned char*>(actor)+0x320);
    for(int i=0;i<3;++i) velocity[i]+=value[i];
    ++impulses;
}
static void PhysicsDispatch(unsigned char* actor,const unsigned char* time) {
    NativeJetPhysicsForImage(actor,time,bindingImage);
}
static std::uintptr_t __fastcall NativeWeaponListUpdate(unsigned char* list,void*,const unsigned char*) {
    auto* weapon=*reinterpret_cast<unsigned char**>(list+0x80);
    if(weapon && (weapon[0x444] || weapon[0x4c8] || weapon[0x4c9])) ++legacyBurns;
    ++list[0x14];
    return 0;
}
static std::uintptr_t __fastcall NativeOuterPhysics(unsigned char* object,void*,const unsigned char* outer) {
    unsigned char inner[48]={};
    std::memcpy(inner,outer,4);
    inner[0x22]=outer[0x23];
    auto* list=*reinterpret_cast<unsigned char**>(object+0x4b8);
    using ListUpdate=std::uintptr_t (__thiscall*)(void*,const void*);
    reinterpret_cast<ListUpdate>(bindingImage+0x133833)(list,inner);
    return 0x12abcdef;
}
static std::uintptr_t __fastcall NativeCraftCopy(unsigned char* target,void*,const unsigned char* source) {
    if(target && source && target[0x382]>=source[0x382]) {
        std::memcpy(target+0x60,source+0x60,12);std::memcpy(target+0x320,source+0x320,12);
    }
    return 0x87654321;
}
static void* counterpartAddress=nullptr;
static int hoverSnapshots=0,hoverSequence=0,hoverWorld=0;
static void ObserveHoverSnapshot(void*,int sequence,int world) {++hoverSnapshots;hoverSequence=sequence;hoverWorld=world;}
static int nativeWorldCalls=0,observedWorldCalls=0,worldCallsSeen=0;
static float worldNativeFloat=1.25f;
static __declspec(naked) void WorldOriginal() {
    __asm {
        inc dword ptr [nativeWorldCalls]
        mov eax,13579bdfh
        mov ecx,22334455h
        mov edx,33445566h
        movss xmm0,dword ptr [worldNativeFloat]
        ret
    }
}
static void ObserveWorld() {
    ++observedWorldCalls;worldCallsSeen=nativeWorldCalls;
    __asm {xor eax,eax}
    __asm {xor ecx,ecx}
    __asm {xor edx,edx}
    __asm {xorps xmm0,xmm0}
}
// Mode-3 branch of the real engine caller at RVA23e9f4: the second
// setter consumes ECX preserved by the first. Ordinary thiscall permits
// clobbering ECX, but this LTCG caller requires the stronger contract.
static __declspec(naked) void __fastcall LinkCounterparts(unsigned char*,unsigned char*) {
    __asm {
        push esi
        mov esi,edx
        push esi
        call dword ptr [counterpartAddress]
        push ecx
        mov ecx,esi
        call dword ptr [counterpartAddress]
        pop esi
        ret
    }
}
static int bindingReads=0;
static bool __cdecl BindingRead(const char* file,void* callback,bool fatal) {
    ++bindingReads;
    Check(!std::strcmp(file,"vrv_nativejet_keys.cfg"),"native input reader receives owned binding leaf");
    Check(callback==bindingImage+0x195135 && !fatal,"native input callback replaces UI callback without fatal missing-file handling");
    return true;
}
static void __fastcall Fire(void* weapon,void*) {++nativeFires;static_cast<unsigned char*>(weapon)[0x444]=1;}
static void Dispatch(unsigned char* object) {
    ++dispatchCallbacks;Check(object[0x10] || object[0x14],"original native input executes before extension");
    NativeJetInputForImage(object,bindingImage);
}
int main()
{
    vrv::jet::Trace disabled(false);
    disabled.Encode(true);disabled.Physics(0,true,true,true,true);
    const auto inert=disabled.Take();
    Check(!inert.encoded && !inert.world[0].pushed,"Jet trace changes nothing unless explicitly enabled");
    vrv::jet::Trace observed(true);
    observed.Encode(true);observed.Decode(true);
    observed.Physics(0,true,true,true,true);observed.Physics(1,false,false,false,true);
    observed.Copy(2,true);observed.Physics(3,true,true,true,false);
    observed.Event(0,100,true,true,550000);
    observed.Event(0,100,true,true,540000);
    observed.Event(1,100,true,false,0);
    observed.Event(0,101,true,false,0);
    const auto sample=observed.Take();
    Check(sample.encodedHeld==1 && sample.decodedHeld==1 && sample.world[0].pushed==1 &&
        sample.world[1].skipped==1 && sample.world[2].copies==1 && sample.world[2].jetCopies==1,
        "Jet trace keeps input, physics and copy observations separate by world");
    Check(sample.eventCount==3 && sample.events[0].turn==100 && sample.events[0].world==0 &&
        sample.events[1].turn==100 && sample.events[1].world==1 && sample.events[2].turn==101 &&
        !sample.events[2].pushed,
        "Jet transition trace aligns different worlds by the native input turn");
    const auto drained=observed.Take();
    Check(!drained.encoded && !drained.world[0].pushed,
        "Jet trace drains each observation before the next interval");
    auto* image=static_cast<unsigned char*>(VirtualAlloc(nullptr,EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(image!=nullptr,"reserve relocated engine");
    for(DWORD page:{0x0U,0xb000U,0x1d000U,0x70000U,0x11b000U,0x133000U,0x13d000U,0x141000U,0x156000U,0x15f000U,0x160000U,0x177000U,0x182000U,0x194000U,0x195000U,0x1d5000U,0x1ef000U,0x213000U,0x228000U,0x2e2000U,0x340000U,0x3d8000U,0x4c8000U,0xa8fa000U})
        Check(VirtualAlloc(image+page,4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit native proof pages");
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);
    nt->Signature=IMAGE_NT_SIGNATURE;nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;
    nt->FileHeader.TimeDateStamp=EngineTimestamp;nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;
    nt->OptionalHeader.SizeOfImage=EngineImageSize;
    const unsigned char resolve[]={0xe8,0x06,0xb9,0x14,0,0x85,0xc0,0x74,0x0c,0xf7,0x80,0xe8,2,0,0,0,4,0,0,0x74,2,0x33,0xc0,0xc3};
    const unsigned char solver[]={0xf3,0x0f,0x10,0x8e,0x50,8,0,0};
    const unsigned char serial[]={0x8d,0x9f,0x50,8,0,0};
    std::memcpy(image+0xb37d,resolve,sizeof(resolve));std::memcpy(image+0x15f435,solver,sizeof(solver));
    std::memcpy(image+0x160384,serial,sizeof(serial));std::memcpy(image+0x160566,serial,sizeof(serial));
    auto* object=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    Check(object!=nullptr,"allocate native craft instance");
    // Actual x86 resolver ABI: handle in ECX, object in EAX. The production
    // wrapper retains its real deleted-object flag test at object+2e8.
    unsigned char stub[]={0x83,0xf9,7,0x75,6,0xb8,0,0,0,0,0xc3,0x33,0xc0,0xc3};
    const auto pointer=reinterpret_cast<std::uintptr_t>(object);std::memcpy(stub+6,&pointer,4);
    std::memcpy(image+0x156c88,stub,sizeof(stub));FlushInstructionCache(GetCurrentProcess(),image,EngineImageSize);
    auto module=reinterpret_cast<HMODULE>(image);
    *reinterpret_cast<unsigned char**>(image+0x4c8e18)=object;
    Jump(image+0x1d5cb0,reinterpret_cast<void*>(&ReadFixtureInput));
    const unsigned char inputCallback[]={0x55,0x8b,0xec,0x83,0xe4,0xf8,0x83,0xec,0x14};
    std::memcpy(image+0x195135,inputCallback,sizeof(inputCallback));
    const unsigned char bindingReader[]={0x68,0x7c,2,0,0,0x83,0xc4,4};
    std::memcpy(image+0x70dd8,bindingReader,sizeof(bindingReader));
    Jump(image+0x70dd8+sizeof(bindingReader),reinterpret_cast<void*>(&BindingRead));bindingImage=image;
    FlushInstructionCache(GetCurrentProcess(),image+0x70dd8,16);
    Check(vrv::physics::LoadJetBindings(module,"vrv_nativejet_keys.cfg") && bindingReads==1,"load only Jet bindings through relocated native Input parser");
    image[0x195135]^=1;
    Check(!vrv::physics::LoadJetBindings(module,"vrv_nativejet_keys.cfg") && bindingReads==1,"wrong input parser signature refuses before calling native code");
    image[0x195135]^=1;
    ++nt->FileHeader.TimeDateStamp;
    Check(!vrv::physics::LoadJetBindings(module,"vrv_nativejet_keys.cfg"),"unknown engine cannot load native Jet keys");
    --nt->FileHeader.TimeDateStamp;
    auto* field=reinterpret_cast<float*>(object+0x850);*field=2.5f;
    Check(vrv::physics::HoverAltitude(module,7)==field,"resolve exact native field with relocated engine and actual register ABI");
    Check(!vrv::physics::HoverAltitude(module,8),"invalid handle cannot resolve another object");
    Check(!vrv::physics::HoverAltitude(module,0),"zero handle is rejected");
    Check(!vrv::physics::HoverAltitude(nullptr,7),"missing engine fails closed");
    *reinterpret_cast<DWORD*>(object+0x2e8)=0x400;
    Check(!vrv::physics::HoverAltitude(module,7),"engine deleted-object filter remains authoritative");
    *reinterpret_cast<DWORD*>(object+0x2e8)=0;
    ++nt->FileHeader.TimeDateStamp;Check(!vrv::physics::HoverAltitude(module,7),"other engine version rejected");--nt->FileHeader.TimeDateStamp;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_AMD64;Check(!vrv::physics::HoverAltitude(module,7),"x64 engine rejected");nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;
    for(DWORD offset:{0xb37dU,0x15f435U,0x160384U,0x160566U}) {
        const auto byte=image[offset];image[offset]^=1;
        Check(!vrv::physics::HoverAltitude(module,7),"resolver, solver and both serialization signatures required");image[offset]=byte;
    }
    *field=std::numeric_limits<float>::quiet_NaN();Check(!vrv::physics::HoverAltitude(module,7),"NaN field rejected");
    *field=1001;Check(!vrv::physics::HoverAltitude(module,7),"implausible altitude rejected");*field=2.5f;
    DWORD old=0;VirtualProtect(object,4096,PAGE_READONLY,&old);
    Check(!vrv::physics::HoverAltitude(module,7),"read-only object cannot expose a writable field");VirtualProtect(object,4096,old,&old);
    Check(*field==2.5f,"validation never changes native state");
    Check(vrv::physics::HoverParameters(module,7)==field,"guarded complete per-instance hover block resolves");
    field[17]=std::numeric_limits<float>::quiet_NaN();Check(!vrv::physics::HoverParameters(module,7),"invalid last physics field rejects the block");field[17]=18;
    {
        vrv::podphysics::Overrides overrides;std::array<float,vrv::podphysics::FieldCount> desired;desired.fill(-1);
        const float initialHeight=field[0],initialDrag=field[1];desired[0]=9;desired[17]=40;
        overrides.Apply(field,desired);
        Check(field[0]==9&&field[17]==40&&field[1]==initialDrag,"live tuning changes edited native instance fields immediately, retaining unedited values");
        desired[0]=11;overrides.Apply(field,desired);overrides.Restore(field);
        Check(field[0]==initialHeight&&field[17]==18,"reset restores pre-edit instance values after repeated edits");
        desired[0]=9;overrides.Apply(field,desired);field[0]=12;overrides.Restore(field);
        Check(field[0]==12,"reset preserves a field changed by another owner after the override");field[0]=initialHeight;
    }
    // The engine's forced weapon creation takes the per-slot node from
    // [craft+0x4b8]+0x18+4*slot and hands it to RVA2e2690 as ECX. A null there
    // is the reproduced crash, so the slot reader must report the live nodes.
    auto* nodesList=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    Check(nodesList!=nullptr,"allocate native craft slot record");
    *reinterpret_cast<void**>(object+0x4b8)=nodesList;
    void* node2=object+0x600;void* node3=object+0x700;
    for(int slot=0;slot<5;++slot) *reinterpret_cast<void**>(nodesList+0x18+4*slot)=nullptr;
    *reinterpret_cast<void**>(nodesList+0x18+4*2)=node2;
    *reinterpret_cast<void**>(nodesList+0x18+4*3)=node3;
    void* nodes[5]={reinterpret_cast<void*>(1),reinterpret_cast<void*>(1),reinterpret_cast<void*>(1),
        reinterpret_cast<void*>(1),reinterpret_cast<void*>(1)};
    Check(vrv::physics::CraftSlotNodes(module,7,nodes),"live craft slot record resolves for the engine build");
    Check(nodes[0]==nullptr && nodes[1]==nullptr && nodes[4]==nullptr,"undeclared slots report no node");
    Check(nodes[2]==node2 && nodes[3]==node3,"declared slots report their exact native node");
    Check(!vrv::physics::CraftSlotNodes(module,8,nodes) && nodes[2]==nullptr && nodes[3]==nullptr,
        "invalid handle never reports another craft's nodes");
    *reinterpret_cast<void**>(object+0x4b8)=nullptr;
    Check(!vrv::physics::CraftSlotNodes(module,7,nodes),"missing slot record fails closed");
    Check(nodes[0]==nullptr && nodes[4]==nullptr,"failed read clears every previously reported node");
    *reinterpret_cast<void**>(object+0x4b8)=nodesList;
    VirtualFree(nodesList,0,MEM_RELEASE);
    const unsigned char generic[]={0x56,0x8b,0xf1,0x80,0xbe,0x26,7,0,0,0};
    std::memcpy(image+0x141cce,generic,sizeof(generic));
    const unsigned char genericBody[]={0xff,0x46,0x10,0xb8,0xef,0xbe,0xad,0xde,0x5e,0xc3};
    std::memcpy(image+0x141cce+sizeof(generic),genericBody,sizeof(genericBody));
    const unsigned char encoder[]={0x66,0x8b,1,0x66,0x89,0x42,4,0xc3};
    std::memcpy(image+0x194c8d,encoder,sizeof(encoder));
    unsigned char decoder[]={0x8b,0xd1,0xb9,0,0,0,0,0x53,0x5b,0x8b,0xca};
    codecDecoded=image+0xa8fa3a4;
    const auto decodedAddress=reinterpret_cast<std::uintptr_t>(codecDecoded);
    std::memcpy(decoder+3,&decodedAddress,4);
    std::memcpy(image+0x194b9b,decoder,sizeof(decoder));
    Jump(image+0x194b9b+sizeof(decoder),reinterpret_cast<void*>(&DecodeFixture));
    vrv::physics::JetInputHook hook;
    Check(hook.Install(module,Dispatch,SampleJet),"install relocated native input detour and both codec boundaries");
    Check(hook.Install(module,Dispatch,SampleJet),"native input installation is idempotent");
    for(int flags=0;flags<8192;++flags) for(bool held:{false,true}) {
        unsigned char raw[40]={0x34,0x12},wire[10]={1,2,3,4,5,6,7,8,static_cast<unsigned char>(flags),static_cast<unsigned char>(flags>>8)};
        fixtureJet=held;
        using Encoder=void (__fastcall*)(unsigned char*,unsigned char*);
        reinterpret_cast<Encoder>(image+0x194c8d)(raw,wire);
        Check(wire[4]==0x34 && wire[5]==0x12 && wire[0]==1 && wire[7]==8,"Jet extension preserves native encoder and analog bytes");
        Check(wire[8]==static_cast<unsigned char>(flags) && (wire[9]&0x1f)==(flags>>8),"every native Jump/Special/button combination is preserved");
        using Decoder=std::uintptr_t (__thiscall*)(void*);
        Check(reinterpret_cast<Decoder>(image+0x194b9b)(wire)==0x12345678,"decoder extension preserves native return ABI");
        Check((codecDecoded[37]!=0)==held && codecDecoded[0x1c]==((flags&0x10)?1:0) && codecDecoded[0x1b]==((flags&8)?1:0),
            "dedicated Jet decodes separately from E Jump and Special for every native button combination");
    }
    fixtureJet=false;
    using NativeDispatch=std::uintptr_t (__thiscall*)(void*);
    Check(reinterpret_cast<NativeDispatch>(image+0x141cce)(object)==0xdeadbeefU,"input extension preserves native return register");
    Check(object[0x10]==1 && dispatchCallbacks==1,"native craft input preserves original call and object ABI");
    Check(hook.Remove(),"restore engine input function");
    Check(!std::memcmp(image+0x141cce,generic,sizeof(generic)),"restore exact native code bytes");
    reinterpret_cast<NativeDispatch>(image+0x141cce)(object);
    Check(object[0x10]==2 && dispatchCallbacks==1,"mission end removes the extension while native input continues");
    auto* list=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    auto* weapon=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    Check(list && weapon,"allocate independent native weapon records");
    *reinterpret_cast<int*>(object+0x2e0)=7;
    *reinterpret_cast<unsigned char**>(object+0x4b8)=list;
    *reinterpret_cast<unsigned char**>(list+0x70+4*4)=weapon;
    auto** table=reinterpret_cast<void**>(image+0x3d82e4);
    table[0x130/4]=reinterpret_cast<void*>(&Fire);*reinterpret_cast<void***>(weapon)=table;
    weapon[0x444]=weapon[0x4c8]=weapon[0x4c9]=1;
    *reinterpret_cast<float*>(weapon+0x4cc)=0.5f;
    NativeJetInputForImage(object,image);
    Check(!weapon[0x444] && !weapon[0x4c8] && !weapon[0x4c9] && nativeFires==0,"legacy saved Jet weapons cannot add a duplicate impulse");
    weaponNames[4]="stockjet";weapon[0x444]=1;NativeJetInputForImage(object,image);
    Check(weapon[0x444]==1,"ordinary Special and stock JetPack inputs stay untouched");
    weaponNames[4]="mine";
    // No free slots or Jet object: the component must still run on the craft.
    // The outer Generic entry clones Time and recomputes physical flag before
    // forwarding to WeaponList update (0x133833); prove the inner Time wins.
    unsigned char physicsEntry[]={0x6a,0x68,0xb8,0,0,0,0};
    const auto handler=reinterpret_cast<std::uintptr_t>(image+0x340ffc);std::memcpy(physicsEntry+3,&handler,4);
    std::memcpy(image+0x13d211,physicsEntry,sizeof(physicsEntry));
    const unsigned char listEntry[]={0x55,0x8b,0xec,0x56,0x57,0x5f,0x5e,0x5d};
    std::memcpy(image+0x133833,listEntry,sizeof(listEntry));
    Jump(image+0x133833+sizeof(listEntry),reinterpret_cast<void*>(&NativeWeaponListUpdate));
    list[0x14]=1;
    const unsigned char physicsBody[]={0x83,0xc4,4};
    std::memcpy(image+0x13d211+sizeof(physicsEntry),physicsBody,sizeof(physicsBody));
    Jump(image+0x13d211+sizeof(physicsEntry)+sizeof(physicsBody),reinterpret_cast<void*>(&NativeOuterPhysics));
    const unsigned char copyEntry[]={0x55,0x8b,0xec,0x8b,0x55,0x08,0x89,0x91,0x84,0x03,0x00,0x00,0x5d};
    std::memcpy(image+0x1ef5f2,copyEntry,sizeof(copyEntry));
    Jump(image+0x1ef5f2+sizeof(copyEntry),reinterpret_cast<void*>(&NativeCraftCopy));
    const unsigned char impulseEntry[]={0x55,0x8b,0xec,0x8b,0x45,8,0xf3,0x0f,0x10,0x81,0x20,3,0,0,0x5d};
    std::memcpy(image+0x1d2d8,impulseEntry,sizeof(impulseEntry));
    Jump(image+0x1d2d8+sizeof(impulseEntry),reinterpret_cast<void*>(&NativeImpulse));
    FlushInstructionCache(GetCurrentProcess(),image,EngineImageSize);
    for(DWORD offset:{0x13d211U,0x133833U,0x1ef5f2U,0x1d2d8U}) {
        image[offset]^=1;
        Check(!hook.Install(module,Dispatch,SampleJet,PhysicsDispatch,NativeJetCopy),"unsupported physics/copy/impulse signature refuses the whole extension");
        Check(image[0x194c8d]==encoder[0] && image[0x194b9b]==decoder[0],"failed physics validation leaves the input codec unchanged");
        image[offset]^=1;
    }
    Check(hook.Install(module,Dispatch,SampleJet,PhysicsDispatch,NativeJetCopy),"install actual physics-Time and craft-copy boundaries together");
    Check(hook.Install(module,Dispatch,SampleJet,PhysicsDispatch,NativeJetCopy),"complete physics extension installation is idempotent");
    unsigned char time[48]={};*reinterpret_cast<float*>(time)=0.05f;time[0x22]=0;time[0x23]=1;
    auto* up=reinterpret_cast<float*>(object+0x60);up[0]=0.6f;up[1]=0.8f;up[2]=0;
    auto* velocity=reinterpret_cast<float*>(object+0x320);velocity[0]=velocity[1]=velocity[2]=0;
    using PhysicsFunction=std::uintptr_t (__thiscall*)(void*,const void*);
    fixtureControls.jump=fixtureControls.special=true;fixtureJet=false;realSpecial=true;
    weaponNames[4]="vrv_nativejet.odf";weapon[0x444]=weapon[0x4c8]=weapon[0x4c9]=1;
    Check(reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time)==0x12abcdef,"native physics return ABI survives extension");
    Check(legacyBurns==0 && !weapon[0x444] && !weapon[0x4c8] && !weapon[0x4c9],"old saved Jet is muted before native weapon physics can apply a duplicate impulse");
    weaponNames[4]="mine";
    Check(impulses==0 && fixtureControls.jump && fixtureControls.special,"E and Special remain ordinary native controls without Jet");
    fixtureJet=true;
    for(int step=0;step<3;++step) reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
    Check(std::fabs(velocity[0]-5.4f)<0.0001f && std::fabs(velocity[1]-7.2f)<0.0001f,"slot-free native impulse follows the craft own up using recomputed inner Time");
    JetBoost::State authority;
    Check(vrv::jet::physicsStates.Read(reinterpret_cast<std::uintptr_t>(object),7,authority) && authority.burnLeft==450000,
        "canonical microsecond clock follows actual native physics steps");
    auto* prediction=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    auto* predictionList=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    Check(prediction!=nullptr && predictionList!=nullptr,"allocate prediction world craft");
    prediction[0x10]=1;predictionList[0x14]=1;
    object[0x382]=0;prediction[0x382]=1;
    *reinterpret_cast<int*>(prediction+0x2e0)=(1<<20)|7;
    *reinterpret_cast<unsigned char**>(prediction+0x4b8)=predictionList;
    using CopyFunction=std::uintptr_t (__thiscall*)(void*,const void*);
    Check(reinterpret_cast<CopyFunction>(image+0x1ef5f2)(object,nullptr)==0x87654321 &&
        *reinterpret_cast<unsigned char**>(object+0x384)==nullptr &&
        vrv::jet::physicsStates.Read(reinterpret_cast<std::uintptr_t>(object),7,authority) && authority.burnLeft==450000,
        "null counterpart clear preserves authoritative Jet state");
    Check(reinterpret_cast<CopyFunction>(image+0x1ef5f2)(object,prediction)==0x87654321 &&
        *reinterpret_cast<unsigned char**>(object+0x384)==prediction &&
        vrv::jet::physicsStates.Read(reinterpret_cast<std::uintptr_t>(object),7,authority) && authority.burnLeft==450000,
        "reciprocal authority-to-prediction link never overwrites authoritative Jet state");
    Check(reinterpret_cast<CopyFunction>(image+0x1ef5f2)(prediction,object)==0x87654321 &&
        *reinterpret_cast<unsigned char**>(prediction+0x384)==object,"native craft-copy return ABI survives extension");
    *reinterpret_cast<int*>(prediction+0x2e0)=(1<<20)|7; // outer clone publishes its world-local id after base-copy
    JetBoost::State predicted;
    Check(vrv::jet::physicsStates.Read(reinterpret_cast<std::uintptr_t>(prediction),(1<<20)|7,predicted) &&
        predicted.burnLeft==authority.burnLeft && predicted.burnUsed==authority.burnUsed && predicted.coolLeft==authority.coolLeft,
        "prediction clone receives exact Jet state with its own native handle");
    fixtureWorld=1;reinterpret_cast<PhysicsFunction>(image+0x13d211)(prediction,time);
    fixtureWorld=0;reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
    Check(!std::memcmp(prediction+0x320,object+0x320,12),"authoritative and predicted craft apply identical impulse after snapshot copying");
    fixtureWorld=1;reinterpret_cast<PhysicsFunction>(image+0x13d211)(prediction,time);fixtureWorld=0;
    Check(std::memcmp(prediction+0x320,object+0x320,12)!=0,"prediction can advance independently of authority");
    reinterpret_cast<CopyFunction>(image+0x1ef5f2)(prediction,object);
    Check(vrv::jet::physicsStates.Read(reinterpret_cast<std::uintptr_t>(prediction),(1<<20)|7,predicted) &&
        vrv::jet::physicsStates.Read(reinterpret_cast<std::uintptr_t>(object),7,authority) && predicted.burnUsed==authority.burnUsed &&
        !std::memcmp(prediction+0x320,object+0x320,12),"repeated snapshot copy rolls back both predicted velocity and Jet clock");
    fixtureJet=false;reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
    Check(vrv::jet::physicsStates.Read(reinterpret_cast<std::uintptr_t>(object),7,authority) &&
        !authority.burnLeft && authority.coolTotal==3333334,"release stops ability and retains its proportional cooldown");
    const int savedWorld=fixtureWorld;
    for(int world:{0,1,2}) {
        fixtureWorld=world;fixtureControls.jump=fixtureControls.special=true;
        realSpecial=true;fixtureJet=false;vrv::jet::physicsStates.Clear();
        int baseline=impulses;
        reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
        Check(impulses==baseline,"an occupied native Special never triggers Jet in any world");
        realSpecial=false;vrv::jet::physicsStates.Clear();
        reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
        Check(impulses==baseline+1,"native Special triggers Jet when no Special weapon is fitted in every world");
        Check(fixtureControls.jump && fixtureControls.special,"empty-Special fallback preserves native control flags");
        realSpecial=true;fixtureJet=true;vrv::jet::physicsStates.Clear();baseline=impulses;
        reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
        Check(impulses==baseline+1,"the independent Jet key still works with an occupied Special in every world");
        realSpecial=false;vrv::jet::physicsStates.Clear();baseline=impulses;
        reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
        Check(impulses==baseline+1,"simultaneous empty-Special and independent Jet input apply one impulse");
        fixtureControls.special=false;fixtureJet=false;vrv::jet::physicsStates.Clear();baseline=impulses;
        reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
        Check(impulses==baseline,"native Jump alone never becomes the empty-Special Jet fallback");
    }
    fixtureWorld=savedWorld;realSpecial=true;fixtureControls.special=true;fixtureJet=false;
    const int before=impulses;time[0x22]=1;time[0x23]=0;fixtureJet=true;
    reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
    Check(impulses==before,"cosmetic interpolation cannot inject another physics impulse");time[0x22]=0;time[0x23]=1;
    vrv::jet::physicsStates.Clear();fixturePlayer=false;
    reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
    Check(impulses==before,"AI receives no player-key thrust");fixturePlayer=true;
    alive=false;reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);alive=true;
    hoverCraft=false;reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);hoverCraft=true;
    const int eligibleBefore=vrv::aijet::eligibleCalls;
    deployed=true;reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
    Check(vrv::aijet::eligibleCalls==eligibleBefore,"a deployed non-morph player craft never reaches the Jet rules");
    fixturePlayer=false;reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);fixturePlayer=true;deployed=false;
    Check(vrv::aijet::eligibleCalls>eligibleBefore,"a computer Scion in its morphed form still reaches the AI Jet rules (T-814)");
    Check(impulses==before,"dead, unsupported non-hover and deployed non-morph player actors cannot burn");
    // T-1029 (SRC-902): a player's morphed Scion (CLASS_MORPHTANK with
    // IsDeployed == true) keeps native Jet thrust in every world and preserves
    // its burn/cooldown state when morphing in either direction.
    cameraPodClass="CLASS_MORPHTANK";
    for(int world:{0,1,2}) {
        fixtureWorld=world;deployed=true;fixtureJet=true;vrv::jet::physicsStates.Clear();
        const int initial=impulses;
        reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
        Check(impulses==initial+1,"T-1029: a player's morphed Scion applies native Jet thrust in every world");
        deployed=false;reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
        deployed=true;reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
        JetBoost::State morphed;
        Check(impulses==initial+3 && vrv::jet::physicsStates.Read(reinterpret_cast<std::uintptr_t>(object),7,morphed) &&
            morphed.burnLeft==450000 && morphed.burnUsed==150000 && morphed.coolTotal==2500000,
            "T-1029: morphing in either direction preserves the player Scion's active burn and cooldown");
    }
    cameraPodClass=nullptr;deployed=false;fixtureWorld=savedWorld;
    // Exercise the actual native impulse and fuel clock, beyond admission to
    // the planner. Morph changes must not reset a computer Scion's Jet fuel.
    unsigned char aiClock[0x64]={};
    *reinterpret_cast<unsigned char**>(image+0x4c8e18)=aiClock;
    fixturePlayer=false;vrv::aijet::requestJet=true;
    for(int world:{0,1,2}) {
        fixtureWorld=world;deployed=true;vrv::jet::physicsStates.Clear();
        const int initial=impulses;
        reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
        Check(impulses==initial+1,"a morphed computer Scion applies native Jet thrust in every world");
        deployed=false;reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
        deployed=true;reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
        JetBoost::State scion;
        Check(impulses==initial+3 && vrv::jet::physicsStates.Read(reinterpret_cast<std::uintptr_t>(object),7,scion) &&
            scion.burnLeft==450000 && scion.burnUsed==150000 && scion.coolLeft==2500000,
            "morphing in either direction preserves the computer Scion's active burn and fuel debt");
        for(int step=0;step<9;++step)reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
        Check(impulses==initial+12 && vrv::jet::physicsStates.Read(reinterpret_cast<std::uintptr_t>(object),7,scion) &&
            scion.burnLeft==0 && scion.coolLeft==10000000,"a morphed computer Scion exhausts the configured burn");
        reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
        Check(impulses==initial+12,"a repeated computer Jet request cannot bypass cooldown");
    }
    vrv::aijet::requestJet=false;fixturePlayer=true;deployed=false;fixtureWorld=savedWorld;
    *reinterpret_cast<unsigned char**>(image+0x4c8e18)=object;
    fixturePilot=true;fixtureJet=true;vrv::jet::physicsStates.Clear();
    auto* front=reinterpret_cast<float*>(object+0x70);front[0]=3;front[1]=-9;front[2]=4;
    velocity[0]=velocity[1]=velocity[2]=0;
    for(int step=0;step<3;++step)reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
    Check(std::fabs(std::sqrt(velocity[0]*velocity[0]+velocity[2]*velocity[2])-velocity[1])<0.0001f && velocity[1]>0,
        "native pilot Jet catapults at 45 degrees regardless of look pitch or hull up");
    Check(std::fabs(velocity[0]/velocity[2]-0.75f)<0.0001f &&
        std::fabs(std::sqrt(velocity[0]*velocity[0]+velocity[1]*velocity[1]+velocity[2]*velocity[2])-9.f)<0.0001f,
        "pilot catapult preserves horizontal heading and the craft impulse magnitude");
    JetBoost::State pilotState;
    Check(vrv::jet::physicsStates.Read(reinterpret_cast<std::uintptr_t>(object),7,pilotState) &&
        pilotState.burnLeft==450000 && pilotState.coolTotal==2500000,"pilot and craft share exact native burn/cooldown timing");
    fixturePilot=false;
    // Exercise Camera Pods through the actual production classifier and
    // native physics boundary, with Blink/Special still occupying its input.
    for(const char* kind:{"CLASS_COMMVEHICLE","CLASS_COMMVEHICLEH"}) for(int world:{0,1,2}) {
        cameraPodClass=kind;fixtureWorld=world;fixtureJet=true;
        realSpecial=true;fixtureControls.special=true;vrv::jet::physicsStates.Clear();
        velocity[0]=velocity[1]=velocity[2]=0;const int initial=impulses;
        for(int step=0;step<3;++step)reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
        Check(impulses==initial+3 && std::fabs(velocity[0]-5.4f)<0.0001f && std::fabs(velocity[1]-7.2f)<0.0001f,
            "both Camera Pod classes get own-up Jet thrust in authoritative and prediction worlds");
        JetBoost::State pod;
        Check(vrv::jet::physicsStates.Read(reinterpret_cast<std::uintptr_t>(object),7,pod) &&
            pod.burnLeft==450000 && pod.coolTotal==2500000,
            "Camera Pods use the same native burn and proportional cooldown clock");
        Check(fixtureControls.special && !std::strcmp(weaponNames[4],"mine"),
            "Camera Pod Jet preserves the existing Special input and weapon slot");
        deployed=true;reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
        Check(impulses==initial+3,"a deployed Camera Pod cannot apply Jet thrust");
        deployed=false;fixtureJet=false;reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
        Check(impulses==initial+3 && vrv::jet::physicsStates.Read(reinterpret_cast<std::uintptr_t>(object),7,pod) &&
            pod.burnLeft==0 && pod.coolLeft>0,"releasing a Camera Pod Jet stops thrust and retains cooldown");
    }
    cameraPodClass=nullptr;fixtureWorld=savedWorld;
    Check(VirtualAlloc(image+0x465000,4096,MEM_COMMIT,PAGE_READWRITE)!=nullptr,"commit native world gravity page");
    *reinterpret_cast<float*>(image+0x465ce8)=12.5f;
    fixtureNetwork=false;vrv::podphysics::gravity=0;cameraPodClass="CLASS_COMMVEHICLE";
    velocity[0]=velocity[1]=velocity[2]=0;int beforeGravity=impulses;
    reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
    Check(impulses==beforeGravity+1&&std::fabs(velocity[1]-.625f)<.0001f&&velocity[0]==0&&velocity[2]==0,
        "zero Pod gravity cancels only its native downward acceleration through a world-up substep impulse");
    Check(*reinterpret_cast<float*>(image+0x465ce8)==12.5f,"Pod gravity leaves the world's gravity untouched");
    fixtureNetwork=true;fixtureJet=false;beforeGravity=impulses;
    reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
    Check(impulses==beforeGravity,"local gravity tuning cannot alter multiplayer physics");
    fixtureNetwork=false;cameraPodClass=nullptr;
    reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
    Check(impulses==beforeGravity,"local Pod gravity never affects ordinary player craft");
    vrv::podphysics::gravity=-1;
    fixtureNetwork=false;fixturePlayer=false;vrv::aijet::requestJet=true;fixtureJet=true;
    *reinterpret_cast<unsigned char**>(image+0x4c8e18)=aiClock;
    vrv::aiscript::Toggle(false);vrv::jet::physicsStates.Clear();const int beforePause=impulses;
    reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
    Check(impulses==beforePause,"solo AI script pause also suspends native AI Jet decisions");
    vrv::aiscript::Toggle(false);
    reinterpret_cast<PhysicsFunction>(image+0x13d211)(object,time);
    Check(impulses==beforePause+1,"resuming AI scripting restores native AI Jet decisions");
    vrv::aiscript::Reset();fixtureNetwork=true;fixturePlayer=true;vrv::aijet::requestJet=false;
    *reinterpret_cast<unsigned char**>(image+0x4c8e18)=object;
    Check(hook.Remove(),"restore all native physics and codec boundaries");
    Check(!std::memcmp(image+0x13d211,physicsEntry,sizeof(physicsEntry)) &&
        !std::memcmp(image+0x133833,listEntry,5) &&
        !std::memcmp(image+0x1ef5f2,copyEntry,12),"mission exit restores exact native Time/copy code");
    // Execute the complete native setter, rather than the synthetic velocity
    // copy above. SetPredictionCounterpart links identities; snapshot loading
    // owns the actual velocity copy.
    const unsigned char nativeSetter[]={
        0x55,0x8b,0xec,0x8b,0x55,0x08,0x89,0x91,0x84,0x03,0x00,0x00,
        0x85,0xd2,0x74,0x2b,0x8b,0x82,0xe0,0x02,0x00,0x00,0x89,0x81,
        0x88,0x03,0x00,0x00,0x8a,0x82,0x82,0x03,0x00,0x00,0x88,0x81,
        0x83,0x03,0x00,0x00,0x8b,0x82,0xcc,0x03,0x00,0x00,0x85,0xc0,
        0x74,0x05,0x8b,0x40,0x1c,0xeb,0x12,0x33,0xc0,0xeb,0x0e,0x33,
        0xc0,0x89,0x81,0x88,0x03,0x00,0x00,0x88,0x81,0x83,0x03,0x00,
        0x00,0x89,0x81,0x8c,0x03,0x00,0x00,0x5d,0xc2,0x04,0x00};
    std::memcpy(image+0x1ef5f2,nativeSetter,sizeof(nativeSetter));
    FlushInstructionCache(GetCurrentProcess(),image+0x1ef5f2,sizeof(nativeSetter));
    Check(hook.Install(module,Dispatch,SampleJet,PhysicsDispatch,NativeJetCopy),
        "install detour over authentic counterpart setter");
    counterpartAddress=image+0x1ef5f2;
    vrv::hover::RegisterPrediction(&checks,nullptr,ObserveHoverSnapshot);
    unsigned char* afterThis=nullptr;
    __asm {
        mov ecx,object
        push prediction
        call dword ptr [counterpartAddress]
        mov afterThis,ecx
    }
    Check(afterThis==object,"counterpart detour preserves ECX for native reciprocal-link caller");
    LinkCounterparts(object,prediction);
    Check(*reinterpret_cast<unsigned char**>(object+0x384)==prediction &&
        *reinterpret_cast<unsigned char**>(prediction+0x384)==object,
        "mode-3 snapshot caller establishes both reciprocal counterpart pointers");
    Check(*reinterpret_cast<int*>(object+0x388)==((1<<20)|7) &&
        *reinterpret_cast<int*>(prediction+0x388)==7 && object[0x383]==1 && prediction[0x383]==0,
        "native counterpart identities and worlds survive the observer");
    Check(hoverSnapshots==1 && hoverSequence==7 && hoverWorld==1,
        "native counterpart cloning captures ace metadata only from authority into its target world");
    reinterpret_cast<CopyFunction>(counterpartAddress)(prediction,object);
    Check(hoverSnapshots==2,"a repeated native snapshot refreshes its own ace prediction metadata");
    reinterpret_cast<CopyFunction>(counterpartAddress)(object,nullptr);
    Check(*reinterpret_cast<unsigned char**>(object+0x384)==nullptr &&
        *reinterpret_cast<int*>(object+0x388)==0 && object[0x383]==0,
        "native null counterpart clears its complete identity");
    Check(hook.Remove() && !std::memcmp(image+0x1ef5f2,nativeSetter,sizeof(nativeSetter)),
        "counterpart observer restores the complete native setter");
    vrv::hover::ClearPrediction();
    const unsigned char worldSite[]={0xe8,0xef,0xc4,0x05,0,0x8d,0x4d,0xd0,0xc3};
    std::memcpy(image+0x11b528,worldSite,sizeof(worldSite));
    Jump(image+0x177a1c,reinterpret_cast<void*>(&WorldOriginal));
    FlushInstructionCache(GetCurrentProcess(),image+0x11b528,sizeof(worldSite));
    FlushInstructionCache(GetCurrentProcess(),image+0x177a1c,5);
    vrv::physics::WorldMotionHook worldHook;
    image[0x11b528]^=1;
    Check(!worldHook.Install(module,ObserveWorld),"unknown per-world callsite refuses before patching");
    image[0x11b528]^=1;
    Check(worldHook.Install(module,ObserveWorld) && worldHook.Install(module,ObserveWorld),
        "per-world motion observer installs idempotently at the native callsite");
    auto* worldEntry=image+0x11b528;
    unsigned result=0,afterEdx=0;float afterXmm=0;
    __asm {
        call dword ptr [worldEntry]
        mov result,eax
        mov afterEdx,edx
        movss afterXmm,xmm0
    }
    Check(nativeWorldCalls==1 && observedWorldCalls==1 && worldCallsSeen==1,
        "per-world observer executes once after the original mission boundary");
    Check(result==0x13579bdf && afterEdx==0x33445566 && afterXmm==1.25f,
        "per-world observer preserves native return registers and floating-point state");
    Check(worldHook.Remove() && !worldHook.Active() && !std::memcmp(image+0x11b528,worldSite,8),
        "mission exit restores the exact world callsite");
    VirtualFree(predictionList,0,MEM_RELEASE);
    VirtualFree(prediction,0,MEM_RELEASE);
    VirtualFree(list,0,MEM_RELEASE);VirtualFree(weapon,0,MEM_RELEASE);
    VirtualFree(object,0,MEM_RELEASE);VirtualFree(image,0,MEM_RELEASE);
    std::printf("PASS: %d native physics ABI, independent input and prediction-copy checks.\n",checks);
    return 0;
}
