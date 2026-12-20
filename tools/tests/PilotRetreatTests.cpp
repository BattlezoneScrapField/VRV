#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <cmath>
#include <cstddef>
#include "ThirdPersonCamera.h"
using Handle=int;
struct Vector {float x=0,y=0,z=0;Vector(float X=0,float Y=0,float Z=0):x(X),y(Y),z(Z){}};
struct Matrix {Vector right{1,0,0},up{0,1,0},front{0,0,1},posit{0,1,0};};
enum {CMD_NONE,CMD_RECYCLE,CMD_GO,CMD_ATTACK,CMD_STOP,CMD_GET_IN};
enum ObjectInfoType {Get_GOClass,Get_CFG,Get_Weapon0Config,Get_Weapon1Config,Get_Weapon2Config,Get_Weapon3Config,Get_Weapon4Config,
    Get_Weapon0GOClass,Get_Weapon1GOClass,Get_Weapon2GOClass,Get_Weapon3GOClass,Get_Weapon4GOClass};
static const int DLL_TEAM_SLOT_RECYCLER=1;
static Handle fixturePilot=1,fixtureRecycler=3,fixtureHome=3,fixtureEnemy=6,fixtureEnemy2=0,fixtureSlot=3;
static int fixtureCommand=CMD_NONE,shots=0,checks=0,terrain=0,reads=0;
static bool fixturePlayer=false,person=true,alive=true,homeAlive=true,allied=false,aimed=false;
static bool fixtureWrongSteer=false;
static int enemyTeam=2;static Handle gone=0;
static long mask=1;
static Matrix fixturePose;
static Vector fixtureBase{0,1,200},fixtureTarget{0,1,-40},fixtureTarget2,fixtureVelocity;
static constexpr Handle craftA=10,craftB=11;
static bool offerCraft=false,occupied=false;
static int boardingOrders=0;
static Handle boarded=0;
static Vector craftPos{15,1,0};
static bool IsPlayer(Handle h){return h==fixturePilot && fixturePlayer;}
static bool IsPerson(Handle h){return h==fixturePilot && person;}
static bool IsAlive2(Handle h){return h && h!=gone && h!=craftA && h!=craftB && (h!=fixturePilot || alive) && (h!=fixtureRecycler || homeAlive);}
static bool IsAround(Handle h){return h!=0;}
static int GetTeamNum(Handle h){return h==fixtureEnemy || h==fixtureEnemy2 || h==8?enemyTeam:h==craftA?0:1;}
static int GetCurrentCommand(Handle){return fixtureCommand;}
static Handle GetCurrentWho(Handle){return fixtureHome;}
static Handle GetObjectByTeamSlot(int,int){return fixtureSlot;}
static void GetPosition(Handle,Matrix& out){out=fixturePose;}
static Vector GetPosition(Handle h){
    if(h==craftA)return craftPos;
    if(h==craftB)return Vector(-craftPos.x,craftPos.y,craftPos.z);
    if(h==fixtureEnemy2)return fixtureTarget2;
    return h==fixtureRecycler?fixtureBase:h==8?Vector(fixturePose.posit.x,fixturePose.posit.y,fixturePose.posit.z-5):fixtureTarget;
}
static Vector GetVelocity(Handle){return fixtureVelocity;}
static float TerrainFindFloor(float,float z){return z>4?(terrain==1?20.f:terrain==2?-20.f:0.f):0.f;}
static long GetWeaponMask(Handle){return mask;}
// An enemy team's spawn point (CLASS_SPAWNBUOY, no craft, no building), nearer
// than the enemy: it is never the target (T-839).
static const Handle fixtureBuoy=8;
static bool IsCraftOrPerson(Handle h){return h!=fixtureBuoy && h!=fixtureRecycler;}
static bool IsBuilding(Handle h){return h==fixtureRecycler;}
static bool IsCraftButNotPerson(Handle h){return h==craftA || h==craftB;}
static int GetCurHealth(Handle h){return h==gone?0:100;}
static bool HasPilot(Handle h){return h==craftA && occupied;}
static void GetIn(Handle,Handle target,int){++boardingOrders;boarded=target;}
static bool GetAllGameObjectHandles(size_t& count,Handle* data){
    Handle all[7]={fixturePilot,fixtureRecycler,fixtureBuoy,fixtureEnemy,craftB,craftA,0};
    size_t size=offerCraft?6:4;
    if(fixtureEnemy2){all[size++]=fixtureEnemy2;}
    if(!data){count=size;return true;}
    if(count<size)return false;
    std::memcpy(data,all,size*sizeof(Handle));count=size;return true;
}
static bool IsTeamAllied(int,int){return allied;}
static bool GetObjInfo(Handle h,ObjectInfoType type,char* out){
    const char* text="";
    if(type==Get_GOClass)text=h==fixtureRecycler?"CLASS_RECYCLER":"CLASS_PERSON";
    else if(type==Get_CFG)text="enemy_ship.odf:2";
    else if(type==Get_Weapon0Config)text="rifle.odf:1";
    strcpy_s(out,64,text);return true;
}
static bool GetODFStringInherited(const char* file,const char*,const char* key,char* out,size_t size){
    ++reads;
    if(file && !strncmp(file,"stub",4))return false; // a stub names its body elsewhere
    const char* value=!strcmp(key,"aiRange")?"150":!strcmp(key,"ordName")?"round":
        !strcmp(key,"lifeSpan")?"2":!strcmp(key,"shotSpeed")?"60":nullptr;
    if(!value)return false;
    strcpy_s(out,size,value);return true;
}
static Handle firedAt=0;
static void FireAt(Handle,Handle target,bool aim){++shots;aimed=aim;firedAt=target;}
#include "PilotRetreat.h"
#include "EnginePilotRetreat.h"
#include "EngineMortarBike.h"
#include "EnginePilotSteer.h"
#include "EngineApiProfile.h"
static void Check(bool ok,const char* text){++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",text);std::exit(1);}}
// T-822 stutter: the turn is written in place, never through a teleport.
static void FaceChecks() {
    using namespace vrv::pilotinput;
    alignas(16) unsigned char object[0x8a0]={};
    auto* rows=reinterpret_cast<float*>(object+0x50);
    const auto reset=[&]{
        std::memset(object,0,sizeof(object));
        rows[0]=1;rows[5]=1;rows[10]=1;rows[12]=5;rows[13]=1;rows[14]=7;rows[15]=1;
        *reinterpret_cast<float*>(object+0x350)=5;*reinterpret_cast<unsigned*>(object+0xfc)=0x50;
        // the draw snapshot (+0xd0 previous, +0xe0 current, +0x130/+0x13c) and velocity
        for(int i=0xd0;i<0xf0;++i)object[i]=static_cast<unsigned char>(i);
        for(int i=0x130;i<0x148;++i)object[i]=static_cast<unsigned char>(i);
        *reinterpret_cast<float*>(object+0x320)=3;
    };
    const auto quatMatches=[&]{
        const auto* q=reinterpret_cast<const float*>(object+0x310);
        float m[16]={};
        if(!vrv::thirdperson::QuatRows({q[0],q[1],q[2],q[3]},m))return false;
        for(int i:{0,1,2,4,5,6,8,9,10})if(std::fabs(m[i]-rows[i])>1e-5f)return false;
        return std::fabs(q[0]*q[0]+q[1]*q[1]+q[2]*q[2]+q[3]*q[3]-1)<1e-5f;
    };
    unsigned char snapshot[0x20+0x18];
    const auto keep=[&]{std::memcpy(snapshot,object+0xd0,0x20);std::memcpy(snapshot+0x20,object+0x130,0x18);};
    const auto kept=[&]{return !std::memcmp(snapshot,object+0xd0,0x20) && !std::memcmp(snapshot+0x20,object+0x130,0x18);};
    static const float aims[][2]={{40,0},{-3,-40},{0,-40},{-30,25}};
    for(const auto& aim:aims) {
        reset();keep();
        Check(Face(object,aim[0],aim[1],false),"an unlimited turn is accepted");
        const float n=std::hypot(aim[0],aim[1]);
        Check(std::fabs(rows[8]-aim[0]/n)<1e-5f && std::fabs(rows[10]-aim[1]/n)<1e-5f && rows[9]==0,"the front row faces the enemy level");
        Check(std::fabs(rows[0]-rows[10])<1e-6f && std::fabs(rows[2]+rows[8])<1e-6f && rows[5]==1,"right and up stay the engine's yaw basis");
        Check(quatMatches(),"the physics quaternion is the engine's own rows for the same turn");
        Check(rows[12]==5 && rows[13]==1 && rows[14]==7 && *reinterpret_cast<float*>(object+0x350)==5,"the position is not written");
        Check(kept(),"the draw snapshot keeps interpolating: no teleport commit");
        Check(*reinterpret_cast<unsigned*>(object+0xfc)==0x55 && *reinterpret_cast<float*>(object+0x320)==3,"pose marked changed like Person Sim, velocity kept");
    }
    reset();
    Check(Face(object,0,-40) && std::fabs(rows[10]-kTURN_COS)<1e-5f && std::fabs(std::fabs(rows[8])-kTURN_SIN)<1e-5f,"a target behind turns one limited step");
    const float side=rows[8];
    reset();Face(object,0,-40);Check(rows[8]==side,"straight behind turns the same way every time");
    reset();Check(Face(object,40,0) && rows[8]>0 && std::fabs(rows[10]-kTURN_COS)<1e-5f,"a target right turns right");
    reset();Check(Face(object,-40,0) && rows[8]<0,"a target left turns left");
    reset();int steps=0;
    while(rows[10]>-.9999f && steps<40){Face(object,.001f,-40);++steps;}
    Check(steps>=12 && steps<=14 && quatMatches(),"half a turn takes about 13 writes and stays a valid rotation");
    reset();Check(!Face(object,0,0) && rows[10]==1 && *reinterpret_cast<unsigned*>(object+0xfc)==0x50,"no direction leaves the pose untouched");
    Check(std::fabs(kTURN_COS-std::cos(.25f))<1e-6f && std::fabs(kTURN_SIN-std::sin(.25f))<1e-6f,"the step literals are 0.25 rad");
}
static bool fixtureClear=true;
static bool Clear(const Vector&,const Vector&){return fixtureClear;}
static const float fixtureHalf=.5f;
static void NativeInput(unsigned char* object) {
    vrv::pilotretreat::Motion motion;
    vrv::pilotretreat::Control(fixturePilot,Clear,0,-1,&motion);
    vrv::pilotinput::Apply(object,motion);
    if(fixtureWrongSteer)*reinterpret_cast<float*>(object+0x710)*=-1;
}
// Execute the captured Person Sim input reads through the production bridge.
// The first two MOVSS instructions must see the decision in this same step.
__declspec(naked) static void ReadAxes(void*,void*,float*) {
    __asm {
        push edi
        mov edi,[esp+8]
        call dword ptr [esp+12]
        mov eax,[esp+16]
        movss [eax],xmm0
        movss [eax+4],xmm3
        // Captured Person::Sim RVA16bfcb..16c008: consume native pitch too.
        mov eax,[edi+478h]
        movss xmm0,[eax+26e0h]
        movss xmm1,[eax+26e4h]
        movaps xmm2,xmm0
        addss xmm2,xmm1
        subss xmm1,xmm0
        mulss xmm2,[edi+714h]
        addss xmm2,xmm1
        mulss xmm2,fixtureHalf
        movss [edi+7a0h],xmm2
        pop edi
        ret
    }
}
// Captured exe 2.0.185: the aim 0x1418cb is body x Rx(-look), Person vt+0x220
// 0x16d6bb turns the weapon children by 0.5 x look (float at RVA 0x41d1d4).
// Live rounds left at 1.5 x look (T-825 observer: look -1.000 -> -85.9 deg).
static float WeaponPitch(const unsigned char* object) {
    const float look=*reinterpret_cast<const float*>(object+0x7a0);
    return look+.5f*look;
}
__declspec(naked) static void RunMbikeExit(void*,void*) {
    __asm {
        push ebp
        mov ebp,esp
        mov ecx,[ebp+8]
        mov eax,[ebp+12]
        push ebx
        push esi
        push edi
        mov edi,ecx
        jmp eax
    }
}
static void NativeChecks(bool red) {
    using namespace vrv::pilotinput;
    auto* image=static_cast<unsigned char*>(VirtualAlloc(nullptr,vrv::messages::EngineImageSize,MEM_RESERVE|MEM_COMMIT,PAGE_EXECUTE_READWRITE));
    Check(image!=nullptr,"native input image allocated");
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=vrv::messages::EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=vrv::messages::EngineImageSize;
    const unsigned char inputReads[]={0xf3,0x0f,0x10,0x87,0x10,7,0,0,0xf3,0x0f,0x10,0x9f,0x1c,7,0,0,0xc3};
    memcpy(image+SimRva,inputReads,sizeof(inputReads));
    for(const auto& site:vrv::engine185::ApiSites)
        Check(SimRva+sizeof(SimBytes)<=site.rva || SimRva>=site.rva+site.size,"pilot hook is outside reverified API windows");
    Check(SimRva+sizeof(SimBytes)<=vrv::pilotsteer::SimRva-6,"AI input hook precedes the human steer adapter and its store");
    auto module=reinterpret_cast<HMODULE>(image);
    if(!red) {
        image[SimRva]^=1;Check(!adapter.Install(module,NativeInput),"wrong native signature refuses install");image[SimRva]^=1;
        Check(adapter.Install(module,NativeInput) && adapter.Install(module,NativeInput),"pilot hook installs idempotently");
    }
    unsigned char object[0x8a0]={};*reinterpret_cast<unsigned char**>(object)=image+0x3c260c;
    alignas(16) unsigned char personClass[0x26e8]={};
    *reinterpret_cast<const unsigned char**>(object+0x478)=personClass;
    // Asymmetric native limits; the live pilot class reached look -1.000.
    *reinterpret_cast<float*>(personClass+0x26e0)=1.0f;
    *reinterpret_cast<float*>(personClass+0x26e4)=.8f;
    float axes[2]={};
    fixturePose={};fixtureBase={0,1,200};fixtureTarget={40,1,0};
    ReadAxes(object,image+SimRva,axes);
    Check(axes[0]>.9f,"native Sim sees enemy-facing steering before consuming input");
    Check(axes[1]>.99f && object[0x726]==0,"pilot keeps moving home and withholds shots while turning");
    fixtureTarget={-40,1,0};ReadAxes(object,image+SimRva,axes);
    Check(axes[0]<-.9f,"native positive-right yaw uses negative steer for a target on the left");
    fixtureTarget={2,1,-40};ReadAxes(object,image+SimRva,axes);
    Check(axes[0]>.9f,"a target behind and to the right turns toward it rather than stabilizing away");
    fixtureTarget={40,1,0};
    fixturePose.front={1,0,0};fixturePose.right={0,0,-1};
    ReadAxes(object,image+SimRva,axes);
    Check(std::fabs(axes[0])<.001f && std::fabs(axes[1])<.001f && *reinterpret_cast<float*>(object+0x718)<-.99f && object[0x726],"aimed pilot strafes home while firing");
    fixturePose.front={0,0,-1};fixturePose.right={-1,0,0};fixtureTarget={0,1,-40};
    ReadAxes(object,image+SimRva,axes);
    Check(axes[1]<-.99f && object[0x726],"aimed pilot backs home while firing");
    fixtureTarget.y=21;ReadAxes(object,image+SimRva,axes);
    Check(std::fabs(WeaponPitch(object)-std::atan2(19.5f,40.f))<1e-5f && object[0x726],
          "native Sim aims the weapon up at an elevated enemy through the actual pitch input");
    fixtureTarget.y=-19;ReadAxes(object,image+SimRva,axes);
    Check(std::fabs(WeaponPitch(object)-std::atan2(-20.5f,40.f))<1e-5f && object[0x726],
          "native Sim aims the weapon down at a lower enemy");
    fixtureTarget={0,100,-1};ReadAxes(object,image+SimRva,axes);
    Check(object[0x726]==0,"a target outside the native weapon pitch reach does not authorize blind fire");
    fixtureTarget={0,1,-40};
    fixtureTarget.y=1;fixturePose.posit.y=60;fixtureVelocity.y=-10;
    *reinterpret_cast<float*>(object+0x718)=.25f;*reinterpret_cast<float*>(object+0x71c)=.375f;
    ReadAxes(object,image+SimRva,axes);
    Check(axes[1]==.375f && *reinterpret_cast<float*>(object+0x718)==.25f && object[0x726] &&
          std::fabs(WeaponPitch(object)-std::atan2(-59.5f,40.f))<1e-5f,
          "an airborne pilot aims down and fires without replacing native flight controls");
    // 130 m above, 15 m out: past the look limit (1.0 rad), inside the weapon's 1.5.
    fixturePose.posit.y=131;fixtureTarget={0,1,-15};ReadAxes(object,image+SimRva,axes);
    Check(object[0x726] && std::fabs(WeaponPitch(object)-std::atan2(-130.5f,15.f))<1e-5f,
          "a steep airborne target within the weapon's reach is aimed at and fired on");
    fixtureTarget={0,1,-40};
    fixturePose.posit.y=1;fixtureVelocity.y=0;
    gone=fixtureEnemy;ReadAxes(object,image+SimRva,axes);
    Check(object[0x726]==0,"losing the enemy releases the native trigger");gone=0;
    ReadAxes(object,image+SimRva,axes);Check(object[0x726]!=0,"a valid target can be fired at again");
    fixtureClear=false;ReadAxes(object,image+SimRva,axes);
    Check(object[0x726]==0,"a blocked line releases the native trigger");fixtureClear=true;
    fixtureTarget.z=-240;object[0x726]=1;ReadAxes(object,image+SimRva,axes);
    Check(object[0x726]==0,"no enemy in sight releases a previously held trigger");fixtureTarget.z=-40;
    object[0x2e8]=0x40;*reinterpret_cast<float*>(object+0x710)=.375f;object[0x726]=1;
    ReadAxes(object,image+SimRva,axes);Check(axes[0]==.375f && object[0x726]==1,"player pilot native controls and trigger stay untouched");
    object[0x2e8]=0;*reinterpret_cast<unsigned char**>(object)=image+0x100;
    ReadAxes(object,image+SimRva,axes);Check(axes[0]==.375f,"non-Person native controls stay untouched");
    Check(adapter.Remove() && adapter.Remove(),"pilot hook removal is idempotent");
    Check(!memcmp(image+SimRva,inputReads,sizeof(inputReads)),"removal restores captured native instructions");
    Check(adapter.Install(module,NativeInput) && adapter.Remove(),"pilot hook reinstalls after mission end");
    // AI pilot crouch watchdog & assault-mask un-crouch checks.
    {
        aiCrouch.Reset();
        alignas(16) unsigned char aiPilot[0x8a0]={};
        unsigned char weapons[0xa8]={};
        *reinterpret_cast<unsigned char**>(aiPilot+0x4b8)=weapons;
        *reinterpret_cast<int*>(aiPilot+0x2e0)=42;
        *reinterpret_cast<int*>(aiPilot+0x590)=2; // crouched
        *reinterpret_cast<unsigned*>(weapons+0x98)=0x07;
        *reinterpret_cast<unsigned*>(weapons+0x68)=0x02;
        *reinterpret_cast<unsigned*>(weapons+0x9c)=0x02;
        unsigned long plainMask=0;
        Check(NonAssaultWeaponMask(aiPilot,plainMask) && plainMask==0x01,"assault sniper mask resolves to lowest non-assault weapon bit");
        *reinterpret_cast<unsigned*>(weapons+0x9c)=0x01;
        Check(!NonAssaultWeaponMask(aiPilot,plainMask),"non-assault active mask is left alone");
        Check(NeedsAiStand(aiPilot,0,10,true),"crouched retreating AI pilot stands at once");
        *reinterpret_cast<float*>(aiPilot+0x71c)=0.5f;
        Check(NeedsAiStand(aiPilot,0,10,false),"crouched walking AI pilot stands at once");
        *reinterpret_cast<float*>(aiPilot+0x71c)=0.f;
        Check(!NeedsAiStand(aiPilot,0,10,false),"stationary crouched AI pilot may briefly hold position");
        Check(!NeedsAiStand(aiPilot,0,10+kAI_CROUCH_MAX_TURNS-1,false),"crouch wait allows bounded turns");
        Check(NeedsAiStand(aiPilot,0,10+kAI_CROUCH_MAX_TURNS,false),"stationary crouched AI pilot stands after max crouch wait");
        *reinterpret_cast<int*>(aiPilot+0x590)=0;
        Check(!NeedsAiStand(aiPilot,0,10+kAI_CROUCH_MAX_TURNS+1,false),"standing clears crouch timer");
        *reinterpret_cast<int*>(aiPilot+0x590)=2;
        Check(!NeedsAiStand(aiPilot,0,10+kAI_CROUCH_MAX_TURNS+2,false),"re-crouched pilot starts fresh wait");
        aiPilot[0x2e8]=0x40;
        Check(!NeedsAiStand(aiPilot,0,200,true),"player pilot crouch is never overridden");
        ApplyStand(aiPilot);
        Check(aiPilot[0x721]==1,"ApplyStand writes toggle input");
        aiCrouch.Reset();
    }
    // Native MortarBikeAttack chase recovery checks against simulated image.
    {
        for(const auto& site:vrv::engine185::ApiSites)
            Check(vrv::mortarbike::SimRva+sizeof(vrv::mortarbike::SimBytes)<=site.rva || vrv::mortarbike::SimRva>=site.rva+site.size,
                "mortar bike hook is outside reverified API windows");
        const unsigned char epilogue[]={0x5f,0x5e,0x5b,0x8b,0xe5,0x5d,0xc3};
        memcpy(image+vrv::mortarbike::SimRva,epilogue,sizeof(epilogue));
        unsigned char* clockPtr=image+vrv::mortarbike::ClockPtrRva;
        alignas(16) unsigned char simClock[0x68]={};
        *reinterpret_cast<unsigned char**>(clockPtr)=simClock;
        *reinterpret_cast<int*>(simClock+0x60)=100;
        if(!red) {
            image[vrv::mortarbike::SimRva]^=1;
            Check(!vrv::mortarbike::adapter.Install(module),"wrong mortar bike signature refuses install");
            image[vrv::mortarbike::SimRva]^=1;
            Check(vrv::mortarbike::adapter.Install(module) && vrv::mortarbike::adapter.Install(module),
                "mortar bike hook installs idempotently");
        }
        alignas(16) unsigned char owner[0x2f0]={};
        *reinterpret_cast<int*>(owner+0x2e0)=77;
        alignas(16) unsigned char task[0x160]={};
        *reinterpret_cast<unsigned char**>(task)=image+vrv::mortarbike::VtableAttackRva;
        *reinterpret_cast<unsigned char**>(task+0x14)=owner;
        *reinterpret_cast<void**>(task+0xb4)=owner; // non-null live target
        *reinterpret_cast<float*>(task+0x104)=40000.f; // 200^2 weapon range
        *reinterpret_cast<float*>(task+0x114)=48400.f; // 220^2 > range
        *reinterpret_cast<int*>(task+0x11c)=15; // State 15
        *reinterpret_cast<int*>(task+0x12c)=7;  // State 15 -> 7 loop
        task[0x14c]=0; // cannot fire
        auto runExit=[&]{ RunMbikeExit(task,image+vrv::mortarbike::SimRva); };
        if(!red) {
            runExit();
            Check(*reinterpret_cast<int*>(task+0x12c)==2,"out-of-range MortarBikeAttack recovers to State 2 (Chase)");
            *reinterpret_cast<int*>(task+0x11c)=7;
            *reinterpret_cast<int*>(task+0x12c)=15;
            *reinterpret_cast<float*>(task+0x114)=22500.f; // 150^2 <= range
            task[0x14c]=0;
            *reinterpret_cast<int*>(simClock+0x60)=100;
            runExit();
            Check(*reinterpret_cast<int*>(task+0x12c)==15,"in-range blocked mortar bike maneuvers briefly before forcing chase");
            *reinterpret_cast<int*>(simClock+0x60)=100+vrv::mortarbike::kSTALL_CHASE_TURNS;
            runExit();
            Check(*reinterpret_cast<int*>(task+0x12c)==2,"stalled in-range !canFire MortarBikeAttack returns to State 2 (Chase)");
            *reinterpret_cast<int*>(task+0x12c)=19; // finish order
            *reinterpret_cast<int*>(simClock+0x60)=200;
            runExit();
            Check(*reinterpret_cast<int*>(task+0x12c)==19,"finished task state 19 is never overridden");
        }
        Check(vrv::mortarbike::adapter.Remove() && vrv::mortarbike::adapter.Remove(),"mortar bike hook removal is idempotent");
        Check(!memcmp(image+vrv::mortarbike::SimRva,epilogue,sizeof(epilogue)),"mortar bike removal restores native epilogue");
        *reinterpret_cast<unsigned char**>(clockPtr)=nullptr;
    }
    VirtualFree(image,0,MEM_RELEASE);fixturePose={};
}
int main(int argc,char** argv){
    if(argc>1 && !strcmp(argv[1],"red")){NativeChecks(true);return 0;}
    if(argc>1 && !strcmp(argv[1],"wrong-sign")){fixtureWrongSteer=true;NativeChecks(false);return 0;}
    using namespace vrv::pilotretreat;
    FaceChecks();
    Check(Definition("RIFLE.odf:5")=="rifle","native equipment suffixes share immutable definition cache");
    // The live state of a real ejection: no order, no destination, own team's
    // recycler slot. Combat takes over the shot only; the native walk stays.
    person=true;fixtureCommand=CMD_NONE;fixtureSlot=fixtureRecycler;fixtureHome=fixtureRecycler;
    Check(Control(fixturePilot,Clear) && shots==1 && aimed,"an ejected pilot with no order fires while its native walk goes on");
    Check(firedAt==fixtureEnemy,"the enemy team's spawn point 5 m away is no target; the enemy 40 m away is (T-839)");
    Check(reason==kFIRED,"the accepted case reports its own reason code");
    fixtureSlot=0;Check(!Control(fixturePilot,Clear) && reason==kNO_RECYCLER,"without a live own recycler the pilot stays native");
    fixtureSlot=fixtureRecycler;
    // An explicit native order to the own recycler keeps working the same way.
    for(int command:{CMD_RECYCLE,CMD_GO}){
        fixtureCommand=command;Check(Control(fixturePilot,Clear),"a native recycle or go-to order to the recycler still fires");
    }
    for(int command:{CMD_ATTACK,CMD_STOP}){fixtureCommand=command;Check(!Control(fixturePilot,Clear),"manual and unrelated orders stay native");}
    fixtureCommand=CMD_NONE;
    fixtureCommand=CMD_GO;fixtureHome=fixtureEnemy;Check(!Control(fixturePilot,Clear),"a Go To a non-recycler destination is not a retreat anchor");
    fixtureHome=fixtureRecycler;fixtureCommand=CMD_NONE;
    const int warmed=reads;
    for(int i=0;i<10;++i)Check(Control(fixturePilot,Clear),"the same fight continues without a new order");
    Check(reads==warmed,"repeated native steps do not reopen weapon or missing collision-radius definitions");
    const int before=shots;
    fixturePlayer=true;Check(!Control(fixturePilot,Clear) && reason==kPLAYER,"player pilots keep their input");fixturePlayer=false;
    person=false;Check(!Control(fixturePilot,Clear) && reason==kNOT_PERSON,"craft and workers do not acquire pilot retreat");person=true;
    alive=false;Check(!Control(fixturePilot,Clear) && reason==kNOT_ALIVE,"a dead pilot does not fire");alive=true;
    homeAlive=false;Check(!Control(fixturePilot,Clear) && reason==kNO_RECYCLER,"a destroyed recycler cannot be a retreat anchor");homeAlive=true;
    fixtureBase.z=20;Check(!Control(fixturePilot,Clear) && reason==kARRIVED,"the final recycler approach finishes without combat distraction");fixtureBase.z=200;
    fixtureVelocity.y=-10;{
        Motion airborne;
        Check(Control(fixturePilot,Clear,0,-1,&airborne) && airborne.active,
              "a falling pilot can aim at an enemy independently of ground walking");
    }fixtureVelocity.y=0;
    terrain=1;Check(!Control(fixturePilot,Clear) && reason==kLEG,"a wall returns movement to native pathfinding");
    terrain=2;Check(!Control(fixturePilot,Clear) && reason==kLEG,"a cliff cannot become a shortcut during firing");terrain=0;
    Check(!Control(fixturePilot,[](const Vector&,const Vector&){return false;}) && reason==kBLOCKED,"a blocked local retreat leg is left to the native planner");
    int segments=0;
    Check(!Control(fixturePilot,[&](const Vector&,const Vector&){return ++segments==1;}) && reason==kNO_LINE,"an intervening object prevents friendly or blind fire");
    // The engine's per-team visibility bit read 0 for every enemy in the live
    // probe, so the shot must not depend on it; the line below still can stop it.
    allied=true;Check(!Control(fixturePilot,Clear),"an allied target is not fired on");allied=false;
    enemyTeam=0;Check(!Control(fixturePilot,Clear),"neutral targets are not enemies");enemyTeam=2;
    fixtureTarget.z=-221;Check(!Control(fixturePilot,Clear) && reason==kNO_TARGET,"an enemy beyond the pilot's sight is not scanned");
    fixtureTarget.z=-199;fixtureTarget.y=200;Check(!Control(fixturePilot,Clear) && reason==kTOO_FAR,"a target far above the ground is out of the shot");fixtureTarget.y=1;fixtureTarget.z=-40;
    mask=0;Check(!Control(fixturePilot,Clear) && reason==kNO_WEAPON,"an unarmed pilot continues home");mask=1;
    Check(shots==before+1,"only the accepted airborne fight issued an extra FireAt");
    {
        // A known turn bounds the per-substep physics hook (T-820).
        const int fired=shots;const unsigned scanned=scans;
        Check(Control(fixturePilot,Clear,0,8) && shots==fired+1,"a decision turn fires");
        Check(!Control(fixturePilot,Clear,0,8) && reason==kWAIT && shots==fired+1,"later substeps of the same turn reuse the decision");
        Check(!Control(fixturePilot,Clear,0,9) && reason==kWAIT && scans==scanned+1,"turns between decisions do no work");
        const Handle first=fixturePilot;fixturePilot=2;
        Check(Control(fixturePilot,Clear,0,8) && scans==scanned+1,"every pilot of one world and turn shares one object scan");
        Check(Control(fixturePilot,Clear,1,8) && scans==scanned+2,"another world keeps its own scan");
        fixturePilot=first;
        Check(Control(fixturePilot,Clear,0,12) && scans==scanned+3,"the next decision turn scans again");
        homeAlive=true;const Handle enemy=fixtureEnemy;
        Check(Control(fixturePilot,Clear,0,16),"a scanned enemy is fired on");
        gone=enemy;fixturePilot=4;
        Check(!Control(fixturePilot,Clear,0,16) && reason==kNO_TARGET,"an enemy gone since this turn's scan is not a target");
        gone=0;fixturePilot=first;
        const unsigned uncached=scans;Control(fixturePilot,Clear);Control(fixturePilot,Clear);
        Check(scans==uncached+2,"an unknown turn still decides on every call");
    }
    {
        Motion motion;
        Check(Control(fixturePilot,Clear,2,100,&motion) && motion.active,"accepted decision produces motion");
        Check(motion.target==fixtureEnemy && motion.home==fixtureRecycler,"motion names the plan's enemy and home for the turn");
        const unsigned scanned=scans;
        fixturePose.front={0,0,-1};fixturePose.right={-1,0,0};
        Check(!Control(fixturePilot,Clear,2,101,&motion) && motion.active && motion.throttle<-.99f && motion.fire,"between decisions current facing changes forward travel to backward fire");
        Check(scans==scanned,"continuous aiming does not add scene scans");
        fixtureCommand=CMD_STOP;Control(fixturePilot,Clear,2,102,&motion);Check(!motion.active,"a manual order invalidates cached motion immediately");fixtureCommand=CMD_NONE;
        gone=fixtureEnemy;Control(fixturePilot,Clear,2,102,&motion);Check(!motion.active,"a dead target invalidates cached motion immediately");gone=0;
        Control(fixturePilot,Clear,2,109,&motion);Check(!motion.active,"old plans expire after the decision interval");
        fixturePose={};
    }
    NativeChecks(false);
    offerCraft=true;
    Check(!Control(fixturePilot,Clear) && reason==kBOARD && boardingOrders==0,"boarding is chosen in combat and deferred outside physics");
    BoardOffered();
    Check(boardingOrders==1 && boarded==craftA,"an empty neutral craft is boardable and equal distances use stable object sequence");
    Control(fixturePilot,Clear);
    occupied=true;BoardOffered();
    Check(boardingOrders==1,"a ship occupied before dispatch is left alone");
    Control(fixturePilot,Clear);BoardOffered();
    Check(boardingOrders==2 && boarded==craftB,"the next visible empty craft is picked when the first is occupied");
    Check(Control(fixturePilot,Clear,1,-1) && boarding.empty(),"prediction worlds keep retreat fire without issuing boarding orders");
    enemyTeam=1;
    Check(!Control(fixturePilot,Clear) && boarding.empty(),"a pilot outside combat continues toward base");
    enemyTeam=2;occupied=false;
    Check(Control(fixturePilot,[](const Vector&,const Vector& to){return std::fabs(to.x)<.01f;}) && boarding.empty(),"a blocked craft leaves the native retreat in place");
    craftPos.x=80;
    Check(Control(fixturePilot,Clear) && boarding.empty(),"an empty craft beyond the boarding range does not divert the pilot");
    offerCraft=false;
    fixturePilot=-3;fixtureEnemy=-6;fixtureSlot=-3;fixtureRecycler=-3;fixtureHome=-3;Check(Control(fixturePilot,Clear),"negative native pilot and enemy handles remain valid");
    {
        fixturePilot=1;fixtureRecycler=3;fixtureHome=3;fixtureSlot=3;fixtureEnemy=80;fixtureEnemy2=7;
        fixtureTarget=Vector(0,1,-40);fixtureTarget2=Vector(40,1,0);
        shots=0;firedAt=0;
        Check(Control(fixturePilot,Clear) && firedAt==fixtureEnemy2,
            "equal-distance enemies pick shared sequence order, not object enumeration order");
        fixtureEnemy=6;fixtureEnemy2=0;fixtureTarget=Vector(0,1,-40);fixtureTarget2=Vector(0,1,0);
    }
    std::printf("PASS: %d native pilot retreat/fire policy checks.\n",checks);
}
