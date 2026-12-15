#include "EngineEvents.h"
#include "EngineApiProfile.h"
#include "EngineVideoEditing.h"
#include "EngineFrameCapture.h"
#include "EngineFrameLayers.h"
#include "EnginePilotRetreat.h"
#include "EngineRetreatBoost.h"
#include "EngineReticle.h"
#include "MpiChatEnvelope.h"
#include "EngineCommandCaption.h"
#include "CombatEvents.h"
#include "CombatVisuals.h"
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <vector>
#include <math.h>

using Handle=int;
using ConstName=const char*;
struct alignas(16) Vector {float x=0,y=0,z=0,padding=0;};
struct Matrix {Vector right,up,front,posit;};
static bool IsNetworkOn();
static Handle GetPlayerHandle(){return 7;}
static bool IsPlayer(Handle h){return h==7 || h==8;}
static float GetTime(){return 0;}
#include "EngineExhaust.h"
#include "EngineStabilizedArmament.h"
#include "EngineTurretTarget.h"
#include "EngineRigApproach.h"
enum DAMAGE_TYPE : unsigned char {DAMAGE_TYPE_UNKNOWN,DAMAGE_TYPE_ORDNANCE,DAMAGE_TYPE_EXPLOSION,
    DAMAGE_TYPE_COLLISION,DAMAGE_TYPE_WATER,DAMAGE_TYPE_UNDERWATER,DAMAGE_TYPE_SCRIPT};
struct DAMAGE {int owner=0,source=0;float base=0,armor=0,shield=0,value=0;
    DAMAGE_TYPE damageType=DAMAGE_TYPE_UNKNOWN;bool m_SelfDamage=false,m_FriendlyFireDamage=false;};
using PreDamageCallback=void (*)(int,Handle,const char*,DAMAGE&);
using PostBulletInitCallback=void (*)(Handle,const Matrix&,const Vector&,int,float,const char*);
using BulletAimCallback=bool (*)(Handle,const Vector&,const Vector&,const char*,Vector&);
using PostPickupPowerupCallback=void (*)(int,Handle,Handle);
using ChatMessageSentCallback=void (*)(int,long,const char*);
using VrvUnpilotedDeathCallback=void (*)(Handle,Handle);
// The impact observer's view of ExplosionClass::Build after its prologue.
static unsigned impactCalls=0,impactKind=0,impactPose=0,impactOwner=0;
static void __cdecl ImpactSeen(const vrv::engine185::Registers* r) {
    ++impactCalls;impactKind=r->ecx;
    const auto* args=reinterpret_cast<const unsigned*>(r->ebp+4);impactPose=args[1];impactOwner=args[2];
}
static void __cdecl ImpactIgnored(const vrv::engine185::Registers*) {}
static VrvUnpilotedDeathCallback unpilotedDeath=nullptr;
static void (*ragdollDeath)(Handle,Handle,const unsigned char*)=nullptr;
static int deathCalls=0,deathVictim=0,deathKiller=0;
static int ragdollDeathCalls=0;
static const unsigned char* ragdollDeathEntity=nullptr;
static const unsigned char* sourceEntity=nullptr;
static const unsigned char* __fastcall ResolveSource(Handle h){return h==99?sourceEntity:nullptr;}
// The public handle resolver rejects a destroyed craft before the native
// destruction dispatcher has finished reading its kill credit.
[[maybe_unused]] static int GetWhoShotMe(Handle){return 0;}
static const void* deathCreditObject=nullptr;
static int __fastcall NativeWhoShotMe(const unsigned char* craft,void*) {
    deathCreditObject=craft;return *reinterpret_cast<const int*>(craft+0x550);
}
static void Death(Handle victim,Handle killer){++deathCalls;deathVictim=victim;deathKiller=killer;__asm {xorps xmm0,xmm0}}
static void RagdollDeath(Handle victim,Handle killer,const unsigned char* entity) {
    if(victim==71 && killer==37) ++ragdollDeathCalls;
    ragdollDeathEntity=entity;
}
enum {MAX_TEAMS=16,DLL_TEAM_SLOT_RECYCLER=1};
struct VtablePatch {void** slot=nullptr;void* original=nullptr;DWORD protect=0;};
static VtablePatch recyclerCanSelectPatch[4]={};
static Handle fixtureRecy=0,fixtureNav=0;
static unsigned char* fixtureRecyObj=nullptr;
static unsigned char* fixtureNavObj=nullptr;
static Handle GetObjectByTeamSlot(int,int) {return fixtureRecy;}
static unsigned char* Object(Handle h) {return h==fixtureRecy?fixtureRecyObj:h==fixtureNav?fixtureNavObj:nullptr;}
static PreDamageCallback preDamage=nullptr;
static PostBulletInitCallback postBullet=nullptr;
static BulletAimCallback bulletAim=nullptr;
static int aimCalls=0,aimHandle=0;
static float aimFromX=0,aimLaunchedZ=0;
static char aimOdf[64]={};
static bool aimAnswer=false;
static bool AimFake(Handle h,const Vector& from,const Vector& launched,const char* odf,Vector& out) {
    ++aimCalls;aimHandle=h;aimFromX=from.x;aimLaunchedZ=launched.z;strcpy_s(aimOdf,odf);
    out.x=30;out.y=40;out.z=0;
    return aimAnswer;
}
static PostPickupPowerupCallback postPickup=nullptr;
static ChatMessageSentCallback chatSent=nullptr;
static int chatCalls=0,probeEnabled=1;
static long chatTurn=-1;
static char chatText[251]={};
static unsigned char* eventImage=nullptr;
using VrvReticleDrawCallback=void(*)();
static auto& reticleAnchor=vrv::engine185::reticlePresentation.native;
static auto& reticleDrawCallback=vrv::engine185::reticlePresentation.callback;
static unsigned char* Image() {return eventImage;}
static bool networkOn=true;
static bool IsNetworkOn() {return networkOn;}
static int GetLocalPlayerTeamNumber() {return 2;}
static long GetLockstepTurn() {return 120;}
static int IFace_GetInteger(const char*) {return probeEnabled;}
static int pickupCalls=0,seenPowerup=0;
static int scriptDamageDepth=0,world=0,checks=0,damageCalls=0,bulletCalls=0;
static int seenWorld=-1,seenHandle=0,seenOwner=0,seenTeam=0;
static DAMAGE_TYPE seenType=DAMAGE_TYPE_UNKNOWN;
static Vector seenVelocity,seenPosition;
static float seenLifetime=0;
static char seenOdf[64]={};
static int nativePaints=0;
static void* paintedControl=nullptr;
static unsigned char* fixtureCaption=nullptr;
static unsigned char* fixtureHitmark=nullptr;
static void* __stdcall FindCaption(const char* name,void*) {
    if(!strcmp(name,"|VrvHitmark")||!strncmp(name,"|VrvMortarLadderMark",20)||!strncmp(name,"|VrvAvionicsApd",15)||
        !strncmp(name,"|VrvAvionicsWarn",16)||!strncmp(name,"|VrvAvionicsTad",15)||
        (!strncmp(name,"|VrvDamageDirection",19)||!strncmp(name,"|VrvDamageShade",15)||!strncmp(name,"|VrvDamageAim",13))) return fixtureHitmark;
    return !strcmp(name,"|CommandPanel.Command6.Item.Text")?fixtureCaption:nullptr;
}
static void __fastcall PaintCaption(void* self,void*,void*) {++nativePaints;paintedControl=self;}
static int __fastcall SelectableBuilding(const unsigned char* self) {
    // Native185 SelectAction's empty-selection branch: live commandable flag,
    // class opt-in, owning team and CanSelect/NavBeacon virtual queries.
    const unsigned flags=*reinterpret_cast<const unsigned*>(self+0x2e8);
    const auto* cls=*reinterpret_cast<const unsigned char* const*>(self+0x478);
    if(!(flags&0x4000) || (flags&15)!=2 || !cls[0x16e4]) return 0;
    auto** table=*reinterpret_cast<void***>(const_cast<unsigned char*>(self));
    using Test=bool (__thiscall*)(const void*);
    return reinterpret_cast<Test>(table[0x1d4/4])(self) || reinterpret_cast<Test>(table[0xdc/4])(self);
}
static int GetCurWorld() {return world;}
[[maybe_unused]] static void VrvLog(const char*,...) {}
static void Check(bool ok,const char* why) {++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
static void Damage(int w,Handle h,const char*,DAMAGE& damage) {
    ++damageCalls;seenWorld=w;seenHandle=h;seenOwner=damage.owner;seenType=damage.damageType;
    if(damage.damageType!=DAMAGE_TYPE_SCRIPT) damage.value*=0.5f;
    __asm {fninit}
    __asm {xorps xmm0,xmm0}
}
static void Bullet(Handle h,const Matrix& pose,const Vector& velocity,int team,float lifetime,const char* odf) {
    ++bulletCalls;seenHandle=h;seenPosition=pose.posit;seenVelocity=velocity;
    seenTeam=team;seenLifetime=lifetime;strcpy_s(seenOdf,odf);
}
static void Pickup(int w,Handle recipient,Handle powerup) {
    ++pickupCalls;seenWorld=w;seenHandle=recipient;seenPowerup=powerup;
}
static void Chat(int team,long turn,const char* text) {
    ++chatCalls;seenTeam=team;chatTurn=turn;strcpy_s(chatText,text);
}
#include "events_impl.inc"
static int reticleNotifications=0;
static bool followerVisible=false;
static float followerX=0,followerY=0;
static void FollowReticle() {
    ++reticleNotifications;
    followerVisible=Vrv185GetReticleScreenPosition(followerX,followerY);
}
#define DLLAPI
enum EjectKillRetCodes {DoEjectPilot,DoRespawnSafest,DLLHandled,DoGameOver};
struct BailMission {EjectKillRetCodes result=DoEjectPilot;int calls=0;EjectKillRetCodes PlayerEjected(int){++calls;return result;}};
static BailMission* Mission=nullptr;
static int bailCalls=0,bailVictim=0;
#include "bail_impl.inc"
using Native=unsigned (__thiscall*)(void*,void*);

namespace mocktarget {
struct World {
    unsigned char* objs[8]={};
    int count=0;
    uint32_t whoShotHandle=0;
    unsigned char* stockNearest=nullptr;
    unsigned char* stockPerson=nullptr;
    unsigned char* stockGech=nullptr;
    unsigned char* assaultList[8]={};
    int assaultCount=0;
    int stockNearestCalls=0;
    int stockPersonCalls=0;
};
static World mw;
static unsigned char wpnInfoBuf[0x20]={};

static unsigned char __fastcall IsCraft(unsigned char* o)    { return o[0x500]; }
static unsigned char __fastcall IsBuilding(unsigned char* o) { return o[0x501]; }
static unsigned char __fastcall IsPerson(unsigned char* o)   { return o[0x502]; }
static unsigned char __fastcall IsPowerup(unsigned char*)    { return 0; }
static unsigned char __fastcall IsVisible(unsigned char*,void*,int) { return 1; }
static const unsigned char* __fastcall GetMat(unsigned char* o) { return o+0x50; }
static unsigned char __fastcall IsAlly(unsigned char* u,void*,int team) {
    const int ut=static_cast<int>(*reinterpret_cast<const uint32_t*>(u+0x2e8)&0xfu);
    return ut==team?1:0;
}
static unsigned char __fastcall HasPilot(unsigned char* o) { return o[0x503]; }
static unsigned char __fastcall IsMine(unsigned char*)     { return 0; }
static unsigned char __fastcall IsCloaked(unsigned char,unsigned char*) { return 0; }
static unsigned char* __fastcall FindHandle(uint32_t h) {
    for(int i=0;i<mw.count;++i)
        if(mw.objs[i] && *reinterpret_cast<const uint32_t*>(mw.objs[i]+0x2e0)==h) return mw.objs[i];
    return nullptr;
}
static uint32_t __fastcall GetWhoShotMe(unsigned char*) { return mw.whoShotHandle; }
static const unsigned char* __fastcall GetWpnInfo(unsigned char*) { return wpnInfoBuf; }
static void __cdecl SpatialImpl(unsigned char** outObjs,int* outCount) {
    int n=mw.count; if(n>*outCount) n=*outCount;
    for(int i=0;i<n;++i) outObjs[i]=mw.objs[i];
    *outCount=n;
}
__declspec(naked) static void SpatialStub() {
    __asm {
        push dword ptr [esp+4]
        push edx
        call SpatialImpl
        add esp,8
        ret
    }
}
static unsigned char* __cdecl StockNearestImpl() { ++mw.stockNearestCalls; return mw.stockNearest; }
__declspec(naked) static void StockNearestStub() {
    __asm {
        call StockNearestImpl
        ret
    }
}
static unsigned char* __fastcall StockPersonStub(unsigned char*,float*) { ++mw.stockPersonCalls; return mw.stockPerson; }
static unsigned char* __cdecl StockGechImpl() { return mw.stockGech; }
__declspec(naked) static void StockGechStub() {
    __asm {
        call StockGechImpl
        ret
    }
}
static uint32_t __cdecl StockAllImpl(unsigned char** outArr,int* inOut) {
    int n=mw.assaultCount; if(n>*inOut) n=*inOut;
    for(int i=0;i<n;++i) outArr[i]=mw.assaultList[i];
    *inOut=n;
    return static_cast<uint32_t>(n);
}
__declspec(naked) static void StockAllStub() {
    __asm {
        push dword ptr [esp+4]
        push edx
        call StockAllImpl
        add esp,8
        ret
    }
}
__declspec(naked) static unsigned char* __cdecl CallWithEbx(const void*,void*,uint32_t) {
    __asm {
        push ebx
        mov eax,dword ptr [esp+8]
        mov ebx,dword ptr [esp+12]
        mov ecx,dword ptr [esp+16]
        call eax
        pop ebx
        ret
    }
}
} // namespace mocktarget

int main() {
    {
        const float pitch=.44f,roll=-.31f;
        const float c=std::cos(pitch),s=std::sin(pitch),r=std::cos(roll),t=std::sin(roll);
        const Matrix hull{{r,t*c,-t*s},{-t,r*c,-r*s},{0,s,c},{}};
        const auto toWorld=[&](const Vector& p) {
            return Vector{p.x*hull.right.x+p.y*hull.up.x+p.z*hull.front.x,
                p.x*hull.right.y+p.y*hull.up.y+p.z*hull.front.y,
                p.x*hull.right.z+p.y*hull.up.z+p.z*hull.front.z};
        };
        const Matrix aim{{1,0,0},{0,.8f,-.6f},{0,.6f,.8f},{3,4,5}};
        Matrix barrel=aim;
        Check(std::fabs(toWorld(aim.front).y-aim.front.y)>.1f,"uncompensated turret follows hull pitch");
        vrv::stabilizedarmament::Stabilize(hull,barrel,0.f,1.f);
        for(const auto& axes:{std::pair{barrel.right,aim.right},std::pair{barrel.up,aim.up},std::pair{barrel.front,aim.front}}) {
            const auto v=toWorld(axes.first);
            Check(std::fabs(v.x-axes.second.x)<1e-5f && std::fabs(v.y-axes.second.y)<1e-5f &&
                std::fabs(v.z-axes.second.z)<1e-5f,"compensated barrel keeps its heading and elevation across pitch and roll");
        }
        Check(!memcmp(&barrel.posit,&aim.posit,sizeof(Vector)),"stabilization preserves physical barrel position");
        {
            vrv::trackedturret::Aim reference;
            reference.Update(&hull,1.f,0.f,1.f);
            reference.Update(&hull,1.1f,1.f,0.f);
            const Matrix turned{{0,0,-1},{0,1,0},{1,0,0},{}};
            Matrix turnedBarrel=aim;
            vrv::stabilizedarmament::Stabilize(turned,turnedBarrel,reference.x,reference.z);
            Check(std::fabs(turnedBarrel.front.x+.8f)<1e-5f && std::fabs(turnedBarrel.front.y-.6f)<1e-5f
                && std::fabs(turnedBarrel.front.z)<1e-5f,"steering the chassis does not steer the turret");
            turnedBarrel.front={.8f,.6f,0};
            const auto direction=vrv::stabilizedarmament::InWorld(turnedBarrel.front,reference.x,reference.z);
            Check(direction.x==.8f && direction.y==.6f && direction.z==0,"turret input still rotates the aim in world space");
            reference.Update(&turned,1.2f,1.f,0.f);
            Check(reference.x==1.f && reference.z==0 && !reference.Direction(&hull),"vehicle switch takes a fresh heading");
            reference.Update(&turned,0.f,0.f,1.f);
            Check(reference.x==0 && reference.z==1.f,"restored simulation time takes a fresh heading");
        }
        {
            alignas(16) unsigned char craft[0xa10]{},turntable[0x100]{},gun[0x100]{};
            alignas(16) unsigned char yawController[0x90]{},pitchController[0x90]{};
            *reinterpret_cast<Handle*>(craft+0x2e0)=GetPlayerHandle();
            *reinterpret_cast<int*>(craft+0x524)=2;
            auto** slots=reinterpret_cast<unsigned char**>(craft+0x9f0);
            slots[0]=yawController;
            slots[1]=pitchController;
            *reinterpret_cast<unsigned char**>(yawController+0x10)=turntable;
            *reinterpret_cast<unsigned char**>(pitchController+0x10)=gun;
            *reinterpret_cast<unsigned char**>(turntable+0xf0)=craft;
            *reinterpret_cast<unsigned char**>(gun+0xf0)=turntable;
            *reinterpret_cast<Matrix*>(craft+0x50)=hull;
            auto& yaw=*reinterpret_cast<Matrix*>(turntable+0x50);
            yaw={{1,0,0},{0,1,0},{0,0,1},{}};
            auto& elevation=*reinterpret_cast<Matrix*>(gun+0x50);
            elevation=aim;
            vrv::engine185::Registers regs{};
            regs.esi=reinterpret_cast<std::uintptr_t>(craft);
            networkOn=false;
            vrv::stabilizedarmament::AfterUpdate(&regs);
            networkOn=true;
            using vrv::stabilizedarmament::Rotate;
            const auto ray=Rotate(hull,Rotate(yaw,elevation.front));
            Check(!memcmp(&elevation,&aim,sizeof(Matrix)) && std::fabs(ray.x)<1e-5f &&
                std::fabs(ray.y-.6f)<1e-5f && std::fabs(ray.z-.8f)<1e-5f,
                "the barrel inherits stabilization from its parent exactly once");
            // T-1025: MPI stabilizes both local and remote player tracked craft deterministically
            // from synchronized chassis heading alone, leaving AI tracked craft untouched.
            yaw={{1,0,0},{0,1,0},{0,0,1},{}};
            elevation=aim;
            *reinterpret_cast<Handle*>(craft+0x2e0)=8; // remote human player craft
            networkOn=true;
            vrv::stabilizedarmament::AfterUpdate(&regs);
            const auto mpiRay=Rotate(hull,Rotate(yaw,elevation.front));
            Check(std::fabs(mpiRay.x)<1e-5f && std::fabs(mpiRay.y-.6f)<1e-5f && std::fabs(mpiRay.z-.8f)<1e-5f,
                "MPI stabilizes remote human tracked craft deterministically from chassis heading");
            yaw={{1,0,0},{0,1,0},{0,0,1},{}};
            elevation=aim;
            *reinterpret_cast<Handle*>(craft+0x2e0)=99; // AI craft
            vrv::stabilizedarmament::AfterUpdate(&regs);
            Check(yaw.right.x==1.f && yaw.up.y==1.f && yaw.front.z==1.f,
                "MPI leaves non-player tracked craft untouched");
        }
        float nozzle[16]={1,0,0,0,0,1,0,0,0,0.6f,0.8f,0,7,8,9,1};
        vrv::engine185::Registers before{};
        before.esi=reinterpret_cast<uintptr_t>(nozzle);
        vrv::exhaust::Shorten(&before);
        const auto* shortened=reinterpret_cast<const float*>(before.esi);
        Check(shortened!=nozzle && shortened[9]<nozzle[9] && shortened[10]<nozzle[10],"native exhaust shortens along its own axis");
        Check(!memcmp(shortened,nozzle,8*sizeof(float)) && !memcmp(shortened+12,nozzle+12,4*sizeof(float)),
            "exhaust leaves nozzle placement and plume width intact");
    }
    vrv::combat::BailHook()=[](int victim){++bailCalls;bailVictim=victim;};
    BailMission bailMission;Mission=&bailMission;
    for(auto result:{DoEjectPilot,DoRespawnSafest,DLLHandled,DoGameOver}){
        bailMission.result=result;const int before=bailCalls;
        Check(PlayerEjected(77)==result,"native bailout callback preserves every mission return code");
        Check(bailCalls==before+(result==DoEjectPilot?1:0),"only accepted native ejection publishes cosmetic bailout");
    }
    Check(bailMission.calls==4&&bailVictim==77,"mission callback executes exactly once with its original victim");
    world=1;bailMission.result=DoEjectPilot;const int beforeReplay=bailCalls;
    Check(PlayerEjected(88)==DoEjectPilot&&bailCalls==beforeReplay,"prediction replay preserves native return without publishing bailout");
    world=0;Mission=nullptr;Check(PlayerEjected(89)==DoEjectPilot&&bailVictim==89,"default native ejection policy also reaches its cosmetic observer");
    vrv::combat::BailHook()=nullptr;Check(PlayerEjected(90)==DoEjectPilot,"no subscriber leaves native ejection functional");
    using namespace vrv::messages;
    auto* image=static_cast<unsigned char*>(VirtualAlloc(nullptr,EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    eventImage=image;
    Check(image!=nullptr,"reserve relocated image");
    for(DWORD page:{0U,0x1f0000U,0x13c000U,0x152000U,0x156000U,0x174000U,0x1a4000U,0x1b1000U,0x23b000U,0x1bc000U,0x1c3000U,0x4b0000U,0x4ba000U,0x45d000U,0xa87b000U})
        Check(VirtualAlloc(image+page,4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit event fixture pages");
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=EngineImageSize;
    for(const auto& site:vrv::engine185::ApiSites) {
        const auto page=site.rva&~4095U;
        Check(VirtualAlloc(image+page,4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit reviewed API page");
        std::memcpy(image+site.rva,site.bytes,site.size);
    }
    Check(vrv::engine185::VerifiedApiImage(reinterpret_cast<HMODULE>(image))==image,"accept relocated public API signatures");
    for(const auto& site:vrv::engine185::ApiSites)
        Check(vrv::pilotinput::SimRva+sizeof(vrv::pilotinput::SimBytes)<=site.rva ||
              vrv::pilotinput::SimRva>=site.rva+site.size,"pilot retreat input stays outside every verified API site");
    for(const auto& site:vrv::engine185::ApiSites) {
        Check(vrv::retreatboost::MoveRva+sizeof(vrv::retreatboost::MoveBytes)<=site.rva ||
              vrv::retreatboost::MoveRva>=site.rva+site.size,"retreat boost pathfinder hook stays outside every verified API site");
        Check(vrv::retreatboost::SimRva+sizeof(vrv::retreatboost::SimBytes)<=site.rva ||
              vrv::retreatboost::SimRva>=site.rva+site.size,"retreat boost HoverCraft::Simulate hook stays outside every verified API site");
    }
    for(const auto& site:vrv::engine185::ApiSites)
        for(const auto range:{std::pair<DWORD,size_t>{vrv::video::ClockRva,sizeof(vrv::video::ClockBytes)}, {vrv::video::PoseRva,sizeof(vrv::video::PoseBytes)}, {vrv::video::PaintRva,sizeof(vrv::video::PaintBytes)}, {vrv::video::frames::PresentBeforeRva,sizeof(vrv::video::frames::PresentBeforeBytes)}, {vrv::video::frames::PresentAfterRva,vrv::video::frames::PresentAfterSize}, {vrv::video::frames::ItemEnqueueRva,sizeof(vrv::video::frames::ItemEnqueueBytes)}, {vrv::video::frames::ItemBeforeRva,sizeof(vrv::video::frames::ItemBeforeBytes)}, {vrv::video::frames::ItemAfterRva,vrv::video::frames::ItemAfterSize}, {0x1b0eb8,6}, {0x1a96fc,6}, {0x1a8e08,6}, {0x199729,6}, {0x1b9e70,6}, {0x1ba92e,6}, {0x1b58e4,6}})
            Check(range.first+range.second<=site.rva || range.first>=site.rva+site.size,"video native hooks stay outside every verified API site");
    for(const auto& api:vrv::engine185::ApiSites)
        for(const auto& source:vrv::video::frames::SourceSites)
            Check(source.rva+source.size<=api.rva||source.rva>=api.rva+api.size,"frame semantic source hooks stay outside every verified API site");
    for(const auto& api:vrv::engine185::ApiSites)
        for(const auto range:{std::pair<DWORD,size_t>{0x1a8e54,5}, {0xe031e,5}, {0xe01b4,5}, {0xe0279,5}, {0xc4a39,5}, {0xc499a,5}})
            Check(range.first+range.second<=api.rva||range.first>=api.rva+api.size,"map-route and turret-target native hooks stay outside every verified API site");
    // Execute the production per-instance render guard against real x86
    // vtable dispatch, including native reactivation between timer ticks.
    for(DWORD page:{0x320000U,0x59000U})
        Check(VirtualAlloc(image+page,4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit native STATIC fixture pages");
    auto* caption=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    auto* replacement=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    void* captionTable[17]={};captionTable[0]=reinterpret_cast<void*>(0x1234);
    captionTable[2]=image+0x32099c;captionTable[9]=image+0x59fae;
    *reinterpret_cast<void***>(caption)=captionTable+1;fixtureCaption=caption;
    *reinterpret_cast<void***>(replacement)=captionTable+1;
    vrv::messages::Jump(image+0x32099c,reinterpret_cast<void*>(&PaintCaption));
    // Keep the reviewed nine-byte lookup prologue intact, then unwind that
    // frame before entering the deterministic stdcall lookup fixture.
    image[0x326e78+9]=0xc9;
    vrv::messages::Jump(image+0x326e78+10,reinterpret_cast<void*>(&FindCaption));
    const auto paint=[](void* control) {
        using Draw=void (__thiscall*)(void*,void*);
        reinterpret_cast<Draw>((*reinterpret_cast<void***>(control))[1])(control,nullptr);
    };
    paint(caption);Check(nativePaints==1,"known-bad native renderer draws a caption when no guard exists");
    Check(vrv::caption::nativeSix.SetHidden(true,reinterpret_cast<HMODULE>(image)),"guard installs on the reviewed native STATIC instance");
    *reinterpret_cast<unsigned*>(caption+0x118)=0x70; // Native parent recursively activates it again.
    paint(caption);Check(nativePaints==1,"native reactivation cannot redraw the caption under a custom6 row");
    paint(replacement);Check(nativePaints==2 && paintedControl==replacement,"other STATIC instances retain native rendering");
    vrv::caption::nativeSix.SetHidden(false,reinterpret_cast<HMODULE>(image));paint(caption);
    Check(nativePaints==3 && paintedControl==caption,"native submenu rendering resumes without touching its variable or dispatch");
    Check((*reinterpret_cast<void***>(caption))[-1]==captionTable[0],"instance vtable guard retains native RTTI");
    fixtureCaption=replacement;vrv::caption::nativeSix.SetHidden(true,reinterpret_cast<HMODULE>(image));paint(replacement);
    Check(nativePaints==3,"a rebuilt command panel receives the same render guard");
    vrv::caption::nativeSix.Remove();paint(replacement);
    Check(nativePaints==4 && *reinterpret_cast<void***>(replacement)==captionTable+1,"guard removal restores the live control table");
    fixtureCaption=nullptr;VirtualFree(caption,0,MEM_RELEASE);VirtualFree(replacement,0,MEM_RELEASE);
    // Restore the reviewed lookup prologue for the subsequent profile tests.
    for(const auto& site:vrv::engine185::ApiSites) std::memcpy(image+site.rva,site.bytes,site.size);
    for(const auto& site:vrv::engine185::ApiSites) {
        image[site.rva]^=1;
        Check(!vrv::engine185::VerifiedApiImage(reinterpret_cast<HMODULE>(image)),"reject every mismatched extended API site before native calls");
        image[site.rva]^=1;
    }
    {
        // T-818: Load after InitialSetup (a .bzn with mission data) runs
        // engine185::Install again, which re-verifies every API site while the
        // combat-visuals impact hook is live. Real 2.0.185 ExplosionClass::Build
        // bytes: prologue, cookie load (operand pointed at a fixture cookie),
        // the observed pair, then a fixture epilogue.
        using namespace vrv::combatvisuals;
        for(const auto& site:vrv::engine185::ApiSites)
            Check(kImpactObserved>=site.rva+site.size || kImpactObserved+kImpactObservedSize<=site.rva,"impact observer stays outside every verified API site");
        static unsigned cookie=0x5a5a1234;
        unsigned char* build=image+kImpactEntry;
        const unsigned char body[]={0x55,0x8b,0xec,0x83,0xe4,0xf0,0x83,0xec,0x58,0xa1,0,0,0,0,
            0x33,0xc4,0x89,0x44,0x24,0x54,0x8b,0xe5,0x5d,0xc2,0x0c,0};
        std::memcpy(build,body,sizeof(body));
        const auto cookieAddress=reinterpret_cast<std::uintptr_t>(&cookie);std::memcpy(build+10,&cookieAddress,4);
        Check(build+14==image+kImpactObserved,"observed pair follows the prologue and the cookie load");
        const unsigned char observed[]={0x33,0xc4,0x89,0x44,0x24,0x54};
        vrv::engine185::EventHook hook;
        Check(hook.Install(reinterpret_cast<HMODULE>(image),kImpactObserved,observed,sizeof(observed),&ImpactSeen),"impact observer installs after the prologue");
        Check(vrv::engine185::VerifiedApiImage(reinterpret_cast<HMODULE>(image))==image,"API sites still verify while the impact observer is live");
        using Build=void* (__fastcall*)(void* kind,void*,void* pose,void* owner,void* zero);
        reinterpret_cast<Build>(build)(reinterpret_cast<void*>(0x1111),nullptr,reinterpret_cast<void*>(0x2222),reinterpret_cast<void*>(0x3333),nullptr);
        Check(impactCalls==1 && impactKind==0x1111 && impactPose==0x2222 && impactOwner==0x3333,"observer reads kind from ECX and pose/owner from the frame");
        Check(hook.Remove(),"impact observer restores the engine bytes");
        // Red control: the former entry placement breaks re-verification.
        vrv::engine185::EventHook entryHook;
        Check(entryHook.Install(reinterpret_cast<HMODULE>(image),kImpactEntry,body,6,&ImpactIgnored),"former entry placement installs");
        Check(!vrv::engine185::VerifiedApiImage(reinterpret_cast<HMODULE>(image)),"former entry placement fails API re-verification (the T-818 defect)");
        Check(entryHook.Remove(),"former entry placement removed");
        for(const auto& site:vrv::engine185::ApiSites) std::memcpy(image+site.rva,site.bytes,site.size);
    }
    auto* actor=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    auto* kind=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    Check(actor && kind,"allocate native object and class");
    *reinterpret_cast<Handle*>(actor+0x2e0)=71;
    // Real native damage-policy frame: the target at EBP-8, DAMAGE in ESI,
    // saved nonvolatile registers and a ret 4 epilogue. Every callback must
    // preserve the engine's FP return state while editing the damage record.
    auto* damageStart=image+0x152f20;
    std::memset(damageStart,0x90,80);
    const unsigned char damageBody[]={0x55,0x8b,0xec,0x83,0xec,8,0x89,0x4d,0xf8,0x53,0x56,0x57,
        0x8b,0x75,8,0xb8,0xef,0xbe,0xad,0xde};
    std::memcpy(damageStart,damageBody,sizeof(damageBody));
    const unsigned char damageExit[]={0x5f,0x5e,0x5b,0xc9,0xc2,4,0};
    std::memcpy(image+0x152f5f,damageExit,sizeof(damageExit));
    vrv::engine185::EventHook damageHook;
    const auto module=reinterpret_cast<HMODULE>(image);
    ++nt->FileHeader.TimeDateStamp;
    Check(!damageHook.Install(module,0x152f5f,damageExit,sizeof(damageExit),DamageEvent),"reject unreviewed engine version");
    --nt->FileHeader.TimeDateStamp;
    image[0x152f5f]^=1;
    Check(!damageHook.Install(module,0x152f5f,damageExit,sizeof(damageExit),DamageEvent),"reject mismatched native epilogue");
    image[0x152f5f]^=1;
    Check(damageHook.Install(module,0x152f5f,damageExit,sizeof(damageExit),DamageEvent),"install real damage epilogue observer");
    Check(damageHook.Install(module,0x152f5f,damageExit,sizeof(damageExit),DamageEvent),"damage event install is idempotent");
    preDamage=Damage;
    auto native=reinterpret_cast<Native>(damageStart);
    alignas(16) unsigned char record[32]={};
    *reinterpret_cast<int*>(record)=37;
    const float sentinel=3.25f;
    for(world=0;world<3;++world) {
        *reinterpret_cast<float*>(record+20)=100;
        unsigned result=0;float popped=0,xmm=0;
        __asm {
            mov ecx,actor
            lea eax,record
            push eax
            movss xmm0,sentinel
            fld1
            call native
            mov result,eax
            fstp popped
            movss xmm,xmm0
        }
        Check(result==0xdeadbeef && popped==1 && xmm==sentinel,"observer preserves native integer and x87/XMM return values");
        Check(*reinterpret_cast<float*>(record+20)==50,"damage callback edits native damage before hull application");
        Check(seenWorld==world && seenHandle==71 && seenOwner==37,"damage receives this world's victim and actual damage owner");
    }
    scriptDamageDepth=1;*reinterpret_cast<float*>(record+20)=100;
    native(actor,record);
    Check(seenType==DAMAGE_TYPE_SCRIPT && *reinterpret_cast<float*>(record+20)==100,"script damage remains distinct from combat damage");
    scriptDamageDepth=0;preDamage=nullptr;
    native(actor,record);
    Check(*reinterpret_cast<float*>(record+20)==100 && damageCalls==4,"unsubscribed damage is untouched");
    static int outcomeCalls=0,outcomeOwner=0,outcomeVictim=0;static float outcomeValue=-1;static bool outcomeFf=false;
    vrv::combat::DamageOutcomeHook()=[](int,int owner,int victim,float finalDamage,bool friendlyFire){
        ++outcomeCalls;outcomeOwner=owner;outcomeVictim=victim;outcomeValue=finalDamage;outcomeFf=friendlyFire;
    };
    world=0;*reinterpret_cast<float*>(record+20)=100;record[0x1a]=1;
    native(actor,record);
    Check(outcomeCalls==1 && outcomeOwner==37 && outcomeVictim==71 && outcomeValue==100 && outcomeFf && *reinterpret_cast<float*>(record+20)==100,
        "damage outcome observer sees unsubscribed native damage without altering hull loss");
    preDamage=Damage;*reinterpret_cast<float*>(record+20)=100;record[0x1a]=0;
    native(actor,record);
    Check(outcomeCalls==2 && outcomeValue==50 && !outcomeFf && *reinterpret_cast<float*>(record+20)==50,
        "damage outcome observer sees final post-PreDamage damage");
    preDamage=nullptr;vrv::combat::DamageOutcomeHook()=nullptr;record[0x1a]=0;
    Check(damageHook.Remove() && !std::memcmp(image+0x152f5f,damageExit,sizeof(damageExit)),"restore exact damage-policy epilogue");
    // Bullet initialization has already populated position, velocity, owner,
    // team and life before the final native AND at the observed boundary.
    auto* bulletStart=image+0x23b080;
    std::memset(bulletStart,0x90,80);
    const unsigned char bulletBody[]={0x55,0x8b,0xec,0x56,0x8b,0xf1};
    std::memcpy(bulletStart,bulletBody,sizeof(bulletBody));
    const unsigned char bulletReady[]={0x83,0xa6,0x34,4,0,0,0};
    std::memcpy(image+0x23b0be,bulletReady,sizeof(bulletReady));
    const unsigned char bulletExit[]={0x5e,0x5d,0xc2,4,0};
    std::memcpy(image+0x23b0c5,bulletExit,sizeof(bulletExit));
    *reinterpret_cast<Handle*>(actor+0x2e4)=37;*reinterpret_cast<unsigned*>(actor+0x2e8)=3;
    *reinterpret_cast<float*>(actor+0x404)=8;
    *reinterpret_cast<unsigned char**>(actor+0x41c)=kind;strcpy_s(reinterpret_cast<char*>(kind+0x68),64,"bullet_test");
    reinterpret_cast<Matrix*>(actor+0x50)->posit.x=12;
    reinterpret_cast<Vector*>(actor+0x320)->z=200;
    vrv::engine185::EventHook bulletHook;
    Check(bulletHook.Install(module,0x23b0be,bulletReady,sizeof(bulletReady),BulletEvent),"install native bullet-ready event");
    postBullet=Bullet;native=reinterpret_cast<Native>(bulletStart);
    for(world=0;world<3;++world) native(actor,nullptr);
    Check(bulletCalls==1 && seenHandle==37 && seenTeam==3,"firing notifies exactly the lockstep world with the real shooter");
    Check(seenPosition.x==12 && seenVelocity.z==200 && seenLifetime==8 && !std::strcmp(seenOdf,"bullet_test"),"bullet callback retains native shot context");
    // T-668: a round can be sent off another way. In every world, with the world's
    // own round; what the mission hears is the round as it now flies.
    bulletAim=AimFake;aimAnswer=false;bulletCalls=0;
    for(world=0;world<3;++world) native(actor,nullptr);
    Check(aimCalls==3 && aimHandle==37 && aimFromX==12 && aimLaunchedZ==200 && !std::strcmp(aimOdf,"bullet_test"),"the aim is asked in every world with the round's shooter, place, velocity and ordnance");
    Check(reinterpret_cast<Vector*>(actor+0x320)->z==200 && reinterpret_cast<Vector*>(actor+0x320)->x==0,"a round the aim leaves alone keeps its velocity");
    Check(bulletCalls==1,"the mission still hears of it once");
    aimAnswer=true;bulletCalls=0;world=0;
    reinterpret_cast<Matrix*>(actor+0x50)->up.y=1;
    native(actor,nullptr);
    {
        const auto* flying=reinterpret_cast<Vector*>(actor+0x320);
        const auto* pose=reinterpret_cast<Matrix*>(actor+0x50);
        Check(flying->x==30 && flying->y==40 && flying->z==0,"the aim's velocity is the round's");
        Check(fabsf(pose->front.x-0.6f)<1e-5f && fabsf(pose->front.y-0.8f)<1e-5f && fabsf(pose->front.z)<1e-5f,"the round faces where it flies");
        const float rr=pose->right.x*pose->right.x+pose->right.y*pose->right.y+pose->right.z*pose->right.z;
        const float uu=pose->up.x*pose->up.x+pose->up.y*pose->up.y+pose->up.z*pose->up.z;
        const float rf=pose->right.x*pose->front.x+pose->right.y*pose->front.y+pose->right.z*pose->front.z;
        const float uf=pose->up.x*pose->front.x+pose->up.y*pose->front.y+pose->up.z*pose->front.z;
        const float ru=pose->right.x*pose->up.x+pose->right.y*pose->up.y+pose->right.z*pose->up.z;
        Check(fabsf(rr-1)<1e-4f && fabsf(uu-1)<1e-4f && fabsf(rf)<1e-4f && fabsf(uf)<1e-4f && fabsf(ru)<1e-4f,"its pose stays a rotation");
        Check(pose->up.y>0,"and upright");
        Check(pose->posit.x==12,"its place stays");
        Check(bulletCalls==1 && seenVelocity.x==30 && seenVelocity.y==40,"the mission hears the velocity it flies at");
    }
    bulletAim=nullptr;
    Check(bulletHook.Remove(),"remove bullet observer");
    auto* deathStart=image+0x13cdb0;
    std::memset(deathStart,0x90,64);
    const unsigned char deathBody[]={0x55,0x8b,0xec,0x53,0xb8,0xef,0xbe,0xad,0xde};
    const unsigned char deathSite[]={0x8b,0xd9,0x83,0xbb,0x7c,4,0,0,0};
    const unsigned char deathExit[]={0x5b,0x5d,0xc2,4,0};
    std::memcpy(deathStart,deathBody,sizeof(deathBody));
    std::memcpy(image+0x13cdc7,deathSite,sizeof(deathSite));
    std::memcpy(image+0x13cdd0,deathExit,sizeof(deathExit));
    vrv::engine185::EventHook deathHook;
    Check(deathHook.Install(module,0x13cdc7,deathSite,sizeof(deathSite),UnpilotedDeathEvent),"install reviewed native unpiloted destruction boundary");
    using NativeDeath=unsigned (__thiscall*)(void*,int);
    const auto nativeDeath=reinterpret_cast<NativeDeath>(deathStart);unpilotedDeath=Death;ragdollDeath=RagdollDeath;
    vrv::messages::Jump(image+0x156ad3,reinterpret_cast<void*>(&NativeWhoShotMe));
    *reinterpret_cast<int*>(actor+0x550)=37;
    for(world=0;world<3;++world){
        const int before=deathCalls;
        Check(nativeDeath(actor,0)==0xdeadbeef,"destruction observer preserves native integer return");
        Check(deathCalls==before+(world==0?1:0),"unpiloted death is observed only in world zero");
    }
    Check(deathVictim==71&&deathKiller==37,"missing pilot branch supplies actual victim and native killer");
    Check(deathCreditObject==actor,"native killer lookup receives the dying craft directly, without resolving its dead handle");
    world=0;nativeDeath(actor,1);nativeDeath(actor,2);
    Check(deathCalls==1,"snipe and ejection do not become an extra destruction");
    *reinterpret_cast<int*>(actor+0x7f0)=1;nativeDeath(actor,0);
    Check(deathCalls==1,"occupied craft keeps its existing native mission callback only");
    *reinterpret_cast<int*>(actor+0x7f0)=0;unpilotedDeath=nullptr;nativeDeath(actor,0);
    Check(deathCalls==1,"unsubscribed death observer is inert");
    Check(ragdollDeathCalls==2 && ragdollDeathEntity==actor,"ragdoll receives the original dying craft independently of the announcer");
    ragdollDeath=nullptr;nativeDeath(actor,0);
    Check(ragdollDeathCalls==2,"unsubscribed ragdoll observer is inert");
    Check(deathHook.Remove()&&!std::memcmp(image+0x13cdc7,deathSite,sizeof(deathSite)),"death observer removal restores reviewed native bytes");
    // Generic Entity handles include explosions which GetObjInfo excludes.
    vrv::messages::Jump(image+0x1f0eb1,reinterpret_cast<void*>(&ResolveSource));
    sourceEntity=actor;*reinterpret_cast<unsigned char**>(actor+0x400)=kind;
    strcpy_s(reinterpret_cast<char*>(kind+0x68),64,"xbmbxpl");char sourceName[64]={};
    Check(Vrv185GetEntityOdf(99,sourceName,sizeof(sourceName))&&!strcmp(sourceName,"xbmbxpl"),"native generic damage Entity supplies the explosion ODF");
    Check(!Vrv185GetEntityOdf(98,sourceName,sizeof(sourceName))&&!sourceName[0],"invalid source handle yields no stale ODF");
    std::memset(kind+0x68,'x',64);
    Check(!Vrv185GetEntityOdf(99,sourceName,sizeof(sourceName)),"unterminated source ODF is rejected");
    strcpy_s(reinterpret_cast<char*>(kind+0x68),64,"xbmbxpl");
    Check(!Vrv185GetEntityOdf(99,sourceName,4),"short source output buffer cannot truncate into a different ODF");
    void* inaccessible=VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_NOACCESS);
    Check(inaccessible!=nullptr,"allocate an inaccessible class page");
    if(inaccessible) {
        *reinterpret_cast<void**>(actor+0x400)=inaccessible;
        sourceName[0]='x';
        Check(!Vrv185GetEntityOdf(99,sourceName,sizeof(sourceName))&&!sourceName[0],
              "an inaccessible damage class yields no ODF without crashing");
        *reinterpret_cast<unsigned char**>(actor+0x400)=kind;
        VirtualFree(inaccessible,0,MEM_RELEASE);
    }
    auto* pickupStart=image+0x1745c0;
    std::memset(pickupStart,0x90,80);
    // EBP+8 is the recipient, EBX is the powerup, EAX is the virtual
    // pickup's result. The native continuation converts AL to a byte mask.
    const unsigned char pickupBody[]={0x55,0x8b,0xec,0x53,0x57,0x8b,0xd9,0x8b,0x45,0x0c};
    std::memcpy(pickupStart,pickupBody,sizeof(pickupBody));
    const unsigned char pickupResult[]={0xf6,0xd8,0x8b,0xfe,0x1a,0xc0};
    std::memcpy(image+0x1745ed,pickupResult,sizeof(pickupResult));
    const unsigned char pickupExit[]={0x5f,0x5b,0x5d,0xc2,8,0};
    std::memcpy(image+0x1745f3,pickupExit,sizeof(pickupExit));
    vrv::engine185::EventHook pickupHook;
    Check(pickupHook.Install(module,0x1745ed,pickupResult,sizeof(pickupResult),PickupEvent),"install successful-pickup observer");
    using NativePickup=unsigned (__thiscall*)(void*,void*,unsigned);
    auto pickupNative=reinterpret_cast<NativePickup>(pickupStart);
    *reinterpret_cast<Handle*>(kind+0x2e0)=29;postPickup=Pickup;
    for(world=0;world<3;++world) {
        const auto before=pickupCalls;
        const unsigned result=pickupNative(kind,actor,0xdeadbe00);
        Check(pickupCalls==before && !(result&255),"dirty upper EAX false does not notify or alter native pickup result");
        const unsigned accepted=pickupNative(kind,actor,0xdeadbe01);
        Check(pickupCalls==before+1 && (accepted&255)==255,"successful AL result notifies and preserves native continuation");
        Check(seenWorld==world && seenHandle==71 && seenPowerup==29,"pickup routes actual recipient and powerup in each world");
    }
    postPickup=nullptr;pickupNative(kind,actor,1);
    Check(pickupCalls==3,"unsubscribed successful pickup does not notify");
    Check(pickupHook.Remove() && !std::memcmp(image+0x1745ed,pickupResult,sizeof(pickupResult)),"pickup removal restores native bytes");
    auto* players=static_cast<unsigned char*>(VirtualAlloc(nullptr,8192,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    Check(players!=nullptr,"allocate native chat player records");
    *reinterpret_cast<unsigned char**>(image+0x4baa54)=players;
    *reinterpret_cast<int*>(image+0x4baa58)=2;*reinterpret_cast<int*>(image+0x45da00)=0;
    players[0x11]=37;players[0x12]=2;players[0xf70+0x11]=52;players[0xf70+0x12]=3;
    const unsigned char chatSend[]={0x55,0x8b,0xec,0x81,0xec,0x48,2,0,0};
    const unsigned char chatExit[]={0x8b,0x45,8,0xc9,0xc3};
    std::memcpy(image+0x1bcc5f,chatSend,sizeof(chatSend));
    std::memcpy(image+0x1bcc68,chatExit,sizeof(chatExit));
    vrv::engine185::EventHook sendHook;
    Check(sendHook.Install(module,0x1bcc5f,chatSend,sizeof(chatSend),ChatSendEvent),"install native send observer with original cdecl stack");
    auto* sendNative=image+0x1bcc5f;
    const char* message="!VRV-PROBE/1:7";
    const char* wire=nullptr;chatSent=Chat;
    __asm {
        push message
        mov ecx,37
        mov edx,255
        call sendNative
        add esp,4
        mov wire,eax
    }
    Check(chatCalls==1 && seenTeam==2 && chatTurn==120,"local probe records the actual sender and send turn");
    Check(!std::strcmp(wire,"!VRV-PROBE/2:120:7") && !std::strcmp(message,"!VRV-PROBE/1:7"),"probe timestamp travels on wire without editing caller input");
    message="ordinary chat";
    __asm {
        push message
        mov ecx,37
        mov edx,255
        call sendNative
        add esp,4
        mov wire,eax
    }
    Check(wire==message && !std::strcmp(chatText,message),"ordinary chat keeps its original pointer and text");
    probeEnabled=0;message="!VRV-PROBE/1:8";
    __asm {
        push message
        mov ecx,37
        mov edx,255
        call sendNative
        add esp,4
        mov wire,eax
    }
    Check(wire==message,"disabled probe adds no metadata to native chat");
    const unsigned char chatReceive[]={0x8b,0x95,0xac,0xfd,0xff,0xff};
    std::memcpy(image+0x1c3f85,chatReceive,sizeof(chatReceive));
    vrv::engine185::EventHook receiveHook;
    Check(receiveHook.Install(module,0x1c3f85,chatReceive,sizeof(chatReceive),ChatReceiveEvent),"install independently reviewed receive boundary");
    alignas(16) unsigned char chatFrame[0x300]={};
    auto* frame=chatFrame+sizeof(chatFrame);
    *reinterpret_cast<int*>(frame-0x254)=1;
    strcpy_s(reinterpret_cast<char*>(frame-0x118),251,"!VRV-PROBE/2:99:7");
    vrv::engine185::Registers received={};received.ebp=reinterpret_cast<unsigned>(frame);received.ecx=255;
    ChatReceiveEvent(&received);
    Check(seenTeam==3 && chatTurn==99,"remote callback preserves the original on-wire sender turn rather than substituting receive time");
    strcpy_s(reinterpret_cast<char*>(frame-0x118),251,"ordinary remote chat");ChatReceiveEvent(&received);
    Check(chatTurn==-1,"old ordinary chat has an explicit unknown sender turn");
    const int beforePrivate=chatCalls;received.ecx=254;ChatReceiveEvent(&received);
    Check(chatCalls==beforePrivate,"nonbroadcast chat is outside the callback contract");
    Check(sendHook.Remove() && receiveHook.Remove(),"remove chat observers and restore original send/receive instructions");
    VirtualFree(players,0,MEM_RELEASE);
    Check(damageHook.Install(module,0x152f5f,damageExit,sizeof(damageExit),DamageEvent) && damageHook.Remove(),"a later mission can reinstall event adapters");
    // Deployed recycler hover selection (RVA 0x1b1cf8): BuildingClass clears
    // classPtr[0x16e4] and Craft::CanSelect requires a pilot (+0x47c). Verify
    // ReticleEvent enables deployed Recycler selection and overrides internal Base NavBeacon.
    auto* recyVtable=static_cast<void**>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    auto* navVtable=static_cast<void**>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    auto* recyClass=static_cast<unsigned char*>(VirtualAlloc(nullptr,0x2000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    fixtureRecyObj=actor;fixtureNavObj=kind;fixtureRecy=101;fixtureNav=202;
    std::memset(fixtureRecyObj,0,4096);std::memset(fixtureNavObj,0,4096);
    recyVtable[0x1d4/4]=image+0x156480;
    const unsigned char falseFn[]={0x32,0xc0,0xc3};
    const unsigned char trueFn[]={0xb0,1,0xc3};
    std::memcpy(image+0x156480,falseFn,sizeof(falseFn));
    recyVtable[0xdc/4]=image+0x156480;
    std::memcpy(image+0x156490,trueFn,sizeof(trueFn));
    navVtable[0xdc/4]=image+0x156490;
    recyVtable[0xd0/4]=image+0x156490; // IsBuilding, as queried by the native public SDK.
    // IsSelectable stub at image+0x1a4844: checks classPtr[0x16e4] and calls vtable[0x1d4/4].
    const unsigned char isSelectableStub[]={
        0x8b,0x81,0x78,0x04,0x00,0x00,             // mov eax,[ecx+478h]
        0x80,0xb8,0xe4,0x16,0x00,0x00,0x00,        // cmp byte ptr [eax+16e4h],0
        0x75,0x03,                                  // jne +3
        0x33,0xc0,0xc3,                             // xor eax,eax; ret
        0x8b,0x01,                                  // mov eax,[ecx]
        0xff,0x90,0xd4,0x01,0x00,0x00,             // call dword ptr [eax+1d4h]
        0x0f,0xb6,0xc0,                             // movzx eax,al
        0xc3                                        // ret
    };
    std::memcpy(image+0x1a4844,isSelectableStub,sizeof(isSelectableStub));
    vrv::messages::Jump(image+0x1a4844,reinterpret_cast<void*>(&SelectableBuilding));
    *reinterpret_cast<void***>(fixtureRecyObj)=recyVtable;
    *reinterpret_cast<void***>(fixtureNavObj)=navVtable;
    *reinterpret_cast<unsigned char**>(fixtureRecyObj+0x478)=recyClass;
    *reinterpret_cast<unsigned*>(fixtureRecyObj+0x2e8)=0x5002; // live, commandable, own team2; no allied-selection flag0x80.
    recyClass[0x16e4]=0;
    const unsigned char reticleExit[]={0x8b,0x4c,0x24,0x7c,0x5f,0x5e};
    std::memcpy(image+0x1b1cf8,reticleExit,sizeof(reticleExit));
    vrv::engine185::EventHook reticleHook;
    Check(reticleHook.Install(module,0x1b1cf8,reticleExit,sizeof(reticleExit),ReticleEvent),"install reticle selection observer");
    for(world=0;world<3;++world) {
        *reinterpret_cast<Handle*>(image+0x4b0e0c)=fixtureNav; // Base nav inside recycler
        *reinterpret_cast<Handle*>(image+0x4b0e10)=fixtureNav;
        image[0x4b0e14]=1;
        *reinterpret_cast<unsigned char**>(image+0x4b0e18)=fixtureRecyObj;
        ReticleEvent(nullptr);
        Check(recyClass[0x16e4]==1 && recyVtable[0x1d4/4]==reinterpret_cast<void*>(&BuildingCanSelect),"deployed recycler class and vtable patched for selection");
        Check(*reinterpret_cast<Handle*>(image+0x4b0e10)==fixtureRecy && *reinterpret_cast<Handle*>(image+0x4b0e0c)==fixtureRecy,
            "hovering deployed recycler promotes inspect and select handles over internal Base nav");
    }
    world=0;
    *reinterpret_cast<unsigned*>(fixtureRecyObj+0x2e8)=0x5003;
    ReticleEvent(nullptr);
    Check(*reinterpret_cast<Handle*>(image+0x4b0e0c)==0,"native ownership gate still refuses another team's recycler");
    *reinterpret_cast<unsigned*>(fixtureRecyObj+0x2e8)=0x4002;
    ReticleEvent(nullptr);
    Check(*reinterpret_cast<Handle*>(image+0x4b0e0c)==0,"dead or inactive recycler cannot become selectable");
    *reinterpret_cast<unsigned*>(fixtureRecyObj+0x2e8)=0x5002;
    *reinterpret_cast<unsigned*>(fixtureRecyObj+0x43c)=1;
    ReticleEvent(nullptr);
    Check(*reinterpret_cast<Handle*>(image+0x4b0e0c)==0,"native removal state still refuses recycler selection");
    *reinterpret_cast<unsigned*>(fixtureRecyObj+0x43c)=0;
    ReticleEvent(nullptr);
    Check(*reinterpret_cast<Handle*>(image+0x4b0e0c)==fixtureRecy,"recycler selection recovers when its native state permits it");
    RestoreRecyclerCanSelect();
    Check(recyVtable[0x1d4/4]==image+0x156480 && reticleHook.Remove(),"restore recycler vtable and reticle observer");
    VirtualFree(recyVtable,0,MEM_RELEASE);VirtualFree(navVtable,0,MEM_RELEASE);VirtualFree(recyClass,0,MEM_RELEASE);
    // The exact native renderer stack, including pushfd's four-byte shift.
    unsigned char reticleStack[0x90]={};
    vrv::engine185::Registers drawn={};
    drawn.esp=static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(reticleStack)-4);
    *reinterpret_cast<float*>(reticleStack+0x78)=976.0f;
    *reinterpret_cast<float*>(reticleStack+0x14)=716.0f;
    *reinterpret_cast<float*>(reticleStack+0x80)=50.0f;
    *reinterpret_cast<unsigned*>(image+0x4b0e1c)=1;
    ReticleDrawEvent(&drawn);
    Check(reticleAnchor.valid && reticleAnchor.x==976 && reticleAnchor.y==716,
        "native reticle uses rendered coordinates, including the owner's off-centre example");
    float anchorX=-321,anchorY=-654;
    Check(Vrv185GetReticleScreenPosition(anchorX,anchorY) && anchorX==976 && anchorY==716,
        "actual API getter returns the current native first-person draw");
    auto* nativeView=reinterpret_cast<int*>(image+0xa87b730);
    auto& visualWorld=*reinterpret_cast<int*>(image+0x45d730);
    nativeView[0]=1;anchorX=-321;anchorY=-654;
    Check(!Vrv185GetReticleScreenPosition(anchorX,anchorY) && anchorX==-321 && anchorY==-654,
        "entering third person rejects a recent first-person anchor without inventing screen centre");
    nativeView[0]=0;
    Check(!Vrv185GetReticleScreenPosition(anchorX,anchorY),"returning to first person waits for its next native draw");
    *reinterpret_cast<float*>(reticleStack+0x78)=320.0f;
    *reinterpret_cast<float*>(reticleStack+0x14)=240.0f;
    ReticleDrawEvent(&drawn);
    Check(reticleAnchor.x==320 && reticleAnchor.y==240,"a moving reticle updates on each draw");
    *reinterpret_cast<float*>(reticleStack+0x80)=-1.0f;ReticleDrawEvent(&drawn);
    Check(!reticleAnchor.valid,"behind-camera reticle is hidden");
    *reinterpret_cast<float*>(reticleStack+0x80)=50.0f;
    *reinterpret_cast<unsigned*>(image+0x4b0e1c)=1024;ReticleDrawEvent(&drawn);
    Check(!reticleAnchor.valid,"missing sprite never falls back to screen centre");
    reticleAnchor.Read(&drawn,1,100);
    Check(reticleAnchor.Recent(250) && !reticleAnchor.Recent(251) && !reticleAnchor.Recent(99),
        "stale or reversed-clock reticle sample is not reused");
    reticleAnchor.Read(nullptr,1,100);
    Check(!reticleAnchor.valid,"absent render registers are rejected");
    // The actual getter/setter and the renderer's shared publication contract:
    // callbacks query the position immediately, as HitmarkerHost does on draw.
    Vrv185SetReticleDrawCallback(FollowReticle);
    Check(reticleDrawCallback==FollowReticle,"actual API setter subscribes the shared render follower");
    nativeView[0]=1;
    vrv::engine185::PublishThirdPersonReticle(710,413,0,1,9,GetTickCount64());
    Check(reticleNotifications==1 && followerVisible && followerX==710 && followerY==413 &&
        vrv::engine185::reticlePresentation.thirdFrame==9,
        "surface draw immediately moves its follower to the exact projected point with renderer frame metadata");
    vrv::engine185::PublishThirdPersonReticle(725,401,0,1,10,GetTickCount64());
    Check(reticleNotifications==2 && followerVisible && followerX==725 && followerY==401,
        "each surface render refreshes a moving hitmark without waiting for a timer");
    nativeView[0]=2;
    Check(!Vrv185GetReticleScreenPosition(anchorX,anchorY),"F3 cannot consume the recent F2 surface sample");
    vrv::engine185::PublishThirdPersonReticle(480,290,0,2,11,GetTickCount64());
    Check(followerVisible && followerX==480 && followerY==290,"F3 follows its own successfully drawn surface point");
    nativeView[0]=1;
    Check(!Vrv185GetReticleScreenPosition(anchorX,anchorY),"switching back to F2 invalidates the F3 sample");
    nativeView[0]=2;
    Check(!Vrv185GetReticleScreenPosition(anchorX,anchorY),"a discarded view sample cannot reappear on another quick switch");
    visualWorld=1;nativeView[1]=1;nativeView[2]=1;
    vrv::engine185::PublishThirdPersonReticle(610,325,1,1,12,GetTickCount64());
    Check(followerVisible && followerX==610 && followerY==325,"prediction world has its own rendered surface anchor");
    visualWorld=2;
    Check(!Vrv185GetReticleScreenPosition(anchorX,anchorY),"a different visual world cannot consume a recent surface anchor");
    visualWorld=1;
    Check(!Vrv185GetReticleScreenPosition(anchorX,anchorY),"returning to a world waits for a fresh draw after mismatch");
    vrv::engine185::PublishThirdPersonReticle(610,325,1,1,13,GetTickCount64()-151);
    Check(!followerVisible,"actual API getter rejects an expired surface anchor");
    vrv::engine185::PublishThirdPersonReticle(610,325,1,1,14,GetTickCount64()+1000);
    Check(!followerVisible,"actual API getter rejects a surface timestamp ahead of its clock");
    vrv::engine185::PublishThirdPersonReticle(NAN,325,1,1,15,GetTickCount64());
    Check(!followerVisible,"nonfinite projection hides the follower");
    vrv::engine185::PublishThirdPersonReticle(-1,325,1,1,16,GetTickCount64());
    Check(!followerVisible,"offscreen surface projection supplies no fallback anchor");
    vrv::engine185::PublishThirdPersonReticle(610,325,3,1,17,GetTickCount64());
    Check(!followerVisible,"publication outside the three visual worlds is rejected");
    vrv::engine185::PublishThirdPersonReticle(610,325,1,0,18,GetTickCount64());
    Check(!followerVisible,"surface publication cannot impersonate a native first-person draw");
    vrv::engine185::PublishThirdPersonReticle(610,325,1,1,19,GetTickCount64());
    const int beforeInvalidation=reticleNotifications;
    vrv::engine185::InvalidateThirdPersonReticle();
    Check(reticleNotifications==beforeInvalidation+1 && !followerVisible,
        "failed surface submission immediately notifies and hides the existing hitmark");
    nativeView[1]=0;*reinterpret_cast<unsigned*>(image+0x4b0e1c)=1;
    ReticleDrawEvent(&drawn);
    Check(followerVisible && followerX==320 && followerY==240,"first-person draw restores the native path in the current visual world");
    vrv::engine185::InvalidateThirdPersonReticle();
    Check(followerVisible,"third-person render early return preserves a same-frame native first-person draw");
    eventImage=nullptr;
    Check(!Vrv185GetReticleScreenPosition(anchorX,anchorY),"an unavailable engine image exposes no retained anchor");
    eventImage=image;
    Check(!Vrv185GetReticleScreenPosition(anchorX,anchorY),"recovering the image also waits for a fresh native draw");
    ReticleDrawEvent(&drawn);visualWorld=-1;
    Check(!Vrv185GetReticleScreenPosition(anchorX,anchorY),"invalid current world is rejected before indexing its view");
    visualWorld=1;nativeView[1]=-1;
    Check(!Vrv185GetReticleScreenPosition(anchorX,anchorY),"invalid current view cannot expose either presentation source");
    nativeView[1]=1;
    Vrv185SetReticleDrawCallback(nullptr);
    const int beforeUnsubscribe=reticleNotifications;
    vrv::engine185::PublishThirdPersonReticle(610,325,1,1,20,GetTickCount64());
    Check(reticleNotifications==beforeUnsubscribe && !reticleDrawCallback,"actual API unsubscribe prevents later renderer notifications");
    Vrv185SetReticleDrawCallback(FollowReticle);
    vrv::engine185::ResetReticlePresentation();
    Check(!reticleDrawCallback && !vrv::engine185::reticlePresentation.native.valid &&
        !vrv::engine185::reticlePresentation.thirdPerson.valid &&
        !Vrv185GetReticleScreenPosition(anchorX,anchorY),"adapter reset removes the follower and both retained anchor sources");
    visualWorld=0;nativeView[0]=0;
    vrv::engine185::EventHook anchorHook;
    std::memcpy(image+vrv::engine185::ReticleDrawRva,vrv::engine185::ReticleDrawBytes,sizeof(vrv::engine185::ReticleDrawBytes));
    Check(anchorHook.Install(module,vrv::engine185::ReticleDrawRva,vrv::engine185::ReticleDrawBytes,
        sizeof(vrv::engine185::ReticleDrawBytes),ReticleDrawEvent) && anchorHook.Remove(),
        "reticle draw observer installs reversibly at the reviewed instruction boundary");
    fixtureHitmark=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    image[0x326e78+9]=0xc9;
    vrv::messages::Jump(image+0x326e78+10,reinterpret_cast<void*>(&FindCaption));
    Check(Vrv185IFaceSetPosition("|VrvHitmark",900,640),"production adapter moves only its own hitmarker control");
    Check(*reinterpret_cast<int*>(fixtureHitmark+0x12c)==900 && *reinterpret_cast<int*>(fixtureHitmark+0x130)==640 &&
        *reinterpret_cast<int*>(fixtureHitmark+0x14c)==900 && *reinterpret_cast<int*>(fixtureHitmark+0x150)==640,
        "actual reviewed native SetPosition updates current/default physical pixels with the x86 thiscall ABI");
    for(const char* root:{"|VrvAvionicsApd1","|VrvAvionicsWarn1","|VrvAvionicsTad1"})
        Check(Vrv185IFaceSetPosition(root,0,0),"production adapter locates every avionics overlay root, including the TAD");
    Check(!Vrv185IFaceSetPosition("|CommandPanel",900,640),"reticle position adapter cannot move unrelated HUD controls");
    for(const char* edge:{"|VrvDamageDirection1T","|VrvDamageDirection12R","|VrvDamageDirection3B","|VrvDamageDirection4L","|VrvDamageShade1T","|VrvDamageShade12R","|VrvDamageShade3B","|VrvDamageShade4L","|VrvDamageAim1T","|VrvDamageAim12R","|VrvDamageAim3B","|VrvDamageAim4L"})
        Check(Vrv185IFaceSetPosition(edge,900,640),"production adapter moves each generated incoming-damage edge");
    for(const char* rung:{"|VrvMortarLadderMark0L","|VrvMortarLadderMark0R","|VrvMortarLadderMark9L","|VrvMortarLadderMark9R",
        "|VrvMortarLadderMark10L","|VrvMortarLadderMark10R","|VrvMortarLadderMark19L","|VrvMortarLadderMark19R"})
        Check(Vrv185IFaceSetPosition(rung,900,640),"production adapter moves each generated mortar-ladder pip");
    for(const char* invalid:{"|VrvMortarLadderMark","|VrvMortarLadderMarkL","|VrvMortarLadderMark0","|VrvMortarLadderMark0X",
        "|VrvMortarLadderMark123L","|VrvMortarLadderMark0LL","|VrvMortarLadderMark0L.F1"})
        Check(!Vrv185IFaceSetPosition(invalid,900,640),"mortar-ladder adapter rejects unrelated or malformed names");
    for(const char* invalid:{"|VrvDamageDirection","|VrvDamageDirectionT","|VrvDamageDirection0T","|VrvDamageDirection1T.F0",
        "|VrvDamageDirection1TExtra","|VrvDamageDirection1X","|VrvDamageDirection12345678901T","|VrvDamageShade","|VrvDamageShade0T","|VrvDamageShade1T.F0","|VrvDamageShade1X",
        "|VrvDamageAim","|VrvDamageAim0T","|VrvDamageAim1T.F0","|VrvDamageAim1X","|VrvDamageAim12345678901T"})
        Check(!Vrv185IFaceSetPosition(invalid,900,640),"incoming-damage adapter rejects unrelated or malformed names");
    VirtualFree(fixtureHitmark,0,MEM_RELEASE);fixtureHitmark=nullptr;
    VirtualFree(actor,0,MEM_RELEASE);VirtualFree(kind,0,MEM_RELEASE);VirtualFree(image,0,MEM_RELEASE);

    // Verify all 32 EngineTurretTarget pilot-last hook sites have zero ApiSites overlap,
    // install/remove cleanly, and execute x86 naked thunks with intact registers & XMM state.
    {
        for(const auto& spec : vrv::turrettarget::kHookSiteSpecs) {
            for(const auto& api : vrv::engine185::ApiSites) {
                const bool overlaps = (spec.rva < api.rva + api.size) && (spec.rva + 5u > api.rva);
                Check(!overlaps,"EngineTurretTarget call site does not overlap any EngineApiProfile ApiSite");
            }
        }

        auto* timg=static_cast<unsigned char*>(VirtualAlloc(nullptr,vrv::messages::EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
        Check(timg!=nullptr,"reserve mock 2.0.185 image for EngineTurretTarget");
        auto commitPage=[&](DWORD rva,size_t len=64) {
            const DWORD first=rva&~0xfffu,last=(rva+static_cast<DWORD>(len))&~0xfffu;
            for(DWORD p=first;p<=last;p+=0x1000u)
                Check(VirtualAlloc(timg+p,0x1000,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit mock EngineTurretTarget page");
        };
        commitPage(0,0x1000);
        for(const auto& api : vrv::engine185::ApiSites) commitPage(api.rva,api.size+32);
        for(const auto& spec : vrv::turrettarget::kHookSiteSpecs) commitPage(spec.rva,16);
        for(DWORD rva : {
            vrv::turrettarget::detail::kFindNearestEnemyRva, vrv::turrettarget::detail::kFindNearestPersonRva,
            vrv::turrettarget::detail::kFindAllEnemiesRva,   vrv::turrettarget::detail::kGechConeScanRva,
            vrv::turrettarget::detail::kFindHandleRva,       vrv::turrettarget::detail::kFindHandleRawRva,
            vrv::turrettarget::detail::kGetWhoShotMeRva,     vrv::turrettarget::detail::kGetWeaponInfoRva,
            vrv::turrettarget::detail::kGetPosMatrixRva,     vrv::turrettarget::detail::kIsAllyRva,
            vrv::turrettarget::detail::kSpatialQueryRva,     vrv::turrettarget::detail::kIsCloakedRva,
            vrv::turrettarget::detail::kHasPilotRva,         vrv::turrettarget::detail::kIsMineRva
        }) commitPage(rva,64);

        auto* tdos=reinterpret_cast<IMAGE_DOS_HEADER*>(timg);
        tdos->e_magic=IMAGE_DOS_SIGNATURE;tdos->e_lfanew=0x100;
        auto* tnt=reinterpret_cast<IMAGE_NT_HEADERS32*>(timg+0x100);
        tnt->Signature=IMAGE_NT_SIGNATURE;
        tnt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;
        tnt->FileHeader.TimeDateStamp=vrv::messages::EngineTimestamp;
        tnt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;
        tnt->OptionalHeader.SizeOfImage=vrv::messages::EngineImageSize;
        for(const auto& api : vrv::engine185::ApiSites) std::memcpy(timg+api.rva,api.bytes,api.size);

        static const unsigned char kScanSig[]   = { 0x55, 0x8b, 0xec, 0x81, 0xec, 0x5c, 0x08, 0x00, 0x00 };
        static const unsigned char kPilotSig[]  = { 0xf6, 0x81, 0xe8, 0x02, 0x00, 0x00, 0xc0 };
        static const unsigned char kWeaponSig[] = { 0x56, 0x8b, 0xf1, 0xe8, 0x87, 0x3f, 0x14, 0x00, 0x84 };
        static const unsigned char kPersonSig[] = { 0x55, 0x8b, 0xec, 0x83, 0xec, 0x14, 0x53, 0x56, 0x8b };
        static const unsigned char kAllEnSig[]  = { 0x55, 0x8b, 0xec, 0x81, 0xec, 0x44, 0x08, 0x00, 0x00 };
        static const unsigned char kGechSig[]   = { 0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x81, 0xec, 0x44 };
        std::memcpy(timg+vrv::turrettarget::detail::kFindNearestEnemyRva,  kScanSig,   sizeof(kScanSig));
        std::memcpy(timg+vrv::turrettarget::detail::kHasPilotRva,          kPilotSig,  sizeof(kPilotSig));
        std::memcpy(timg+vrv::turrettarget::detail::kGetWeaponInfoRva,     kWeaponSig, sizeof(kWeaponSig));
        std::memcpy(timg+vrv::turrettarget::detail::kFindNearestPersonRva, kPersonSig, sizeof(kPersonSig));
        std::memcpy(timg+vrv::turrettarget::detail::kFindAllEnemiesRva,    kAllEnSig,  sizeof(kAllEnSig));
        std::memcpy(timg+vrv::turrettarget::detail::kGechConeScanRva,      kGechSig,   sizeof(kGechSig));

        auto writeOrigCall=[&](DWORD siteRva,DWORD targetRva) {
            const uint32_t rel=static_cast<uint32_t>(targetRva-(siteRva+5u));
            timg[siteRva]=0xe8;std::memcpy(timg+siteRva+1,&rel,4);
        };
        for(const auto& spec : vrv::turrettarget::kHookSiteSpecs) writeOrigCall(spec.rva,spec.originalTarget);

        vrv::turrettarget::Adapter mockTarget;
        Check(mockTarget.Install(reinterpret_cast<HMODULE>(timg)),"EngineTurretTarget installs all 32 hooks on mock 2.0.185 image");
        for(const auto& spec : vrv::turrettarget::kHookSiteSpecs)
            Check(timg[spec.rva]==0xe8,"each patched EngineTurretTarget call site remains a 5-byte relative call");

        // Wire mock native helper implementations after Install so calling patched sites executes real thunks.
        auto& mw=mocktarget::mw;
        mw={};
        *reinterpret_cast<float*>(mocktarget::wpnInfoBuf+0x10)=180.0f;

        auto installJump=[&](DWORD rva,const void* fn) {
            const uint32_t rel=static_cast<uint32_t>(reinterpret_cast<std::uintptr_t>(fn)-reinterpret_cast<std::uintptr_t>(timg+rva+5u));
            timg[rva]=0xe9;std::memcpy(timg+rva+1,&rel,4);
        };
        installJump(vrv::turrettarget::detail::kGetPosMatrixRva,     &mocktarget::GetMat);
        installJump(vrv::turrettarget::detail::kIsAllyRva,           &mocktarget::IsAlly);
        installJump(vrv::turrettarget::detail::kHasPilotRva,         &mocktarget::HasPilot);
        installJump(vrv::turrettarget::detail::kIsMineRva,           &mocktarget::IsMine);
        installJump(vrv::turrettarget::detail::kIsCloakedRva,        &mocktarget::IsCloaked);
        installJump(vrv::turrettarget::detail::kFindHandleRva,       &mocktarget::FindHandle);
        installJump(vrv::turrettarget::detail::kFindHandleRawRva,    &mocktarget::FindHandle);
        installJump(vrv::turrettarget::detail::kGetWhoShotMeRva,     &mocktarget::GetWhoShotMe);
        installJump(vrv::turrettarget::detail::kGetWeaponInfoRva,    &mocktarget::GetWpnInfo);
        installJump(vrv::turrettarget::detail::kSpatialQueryRva,     &mocktarget::SpatialStub);
        installJump(vrv::turrettarget::detail::kFindNearestEnemyRva, &mocktarget::StockNearestStub);
        installJump(vrv::turrettarget::detail::kFindNearestPersonRva,&mocktarget::StockPersonStub);
        installJump(vrv::turrettarget::detail::kGechConeScanRva,     &mocktarget::StockGechStub);
        installJump(vrv::turrettarget::detail::kFindAllEnemiesRva,   &mocktarget::StockAllStub);
        FlushInstructionCache(GetCurrentProcess(),timg,vrv::messages::EngineImageSize);

        void* vtbl[0x150/4]={};
        vtbl[0xcc/4]=reinterpret_cast<void*>(&mocktarget::IsCraft);
        vtbl[0xd0/4]=reinterpret_cast<void*>(&mocktarget::IsBuilding);
        vtbl[0xd4/4]=reinterpret_cast<void*>(&mocktarget::IsPerson);
        vtbl[0xd8/4]=reinterpret_cast<void*>(&mocktarget::IsPowerup);
        vtbl[0x138/4]=reinterpret_cast<void*>(&mocktarget::IsVisible);

        std::vector<unsigned char> clsUnit(0x3400,0),clsTank(0x3400,0),clsScav(0x3400,0),clsPilot(0x3400,0),clsBldg(0x3400,0);
        *reinterpret_cast<float*>(clsUnit.data()+0x32ac)=200.0f;
        *reinterpret_cast<uint32_t*>(clsTank.data()+0x20)=0x57494e47u; // 'WING'
        *reinterpret_cast<uint32_t*>(clsScav.data()+0x20)=vrv::turretprio::kFourccScavenger;
        *reinterpret_cast<uint32_t*>(clsPilot.data()+0x20)=0x50455253u; // 'PERS'
        *reinterpret_cast<uint32_t*>(clsBldg.data()+0x20)=0x5047454eu; // 'PGEN' (factory)

        auto makeObj=[&](std::vector<unsigned char>& buf,uint32_t handle,int team,float x,uint32_t classId,
                         unsigned char* clsPtr,bool isCraft,bool isBldg,bool isPerson,bool hasPilot) {
            buf.assign(0x600,0);
            *reinterpret_cast<void***>(buf.data())=vtbl;
            *reinterpret_cast<float*>(buf.data()+0x80)=x;
            *reinterpret_cast<uint32_t*>(buf.data()+0x2e0)=handle;
            *reinterpret_cast<uint32_t*>(buf.data()+0x2e8)=static_cast<uint32_t>(team)|0x4000u;
            *reinterpret_cast<uint32_t*>(buf.data()+0x2ec)=classId;
            *reinterpret_cast<uint32_t*>(buf.data()+0x46c)=static_cast<uint32_t>(team)<<10;
            *reinterpret_cast<unsigned char**>(buf.data()+0x478)=clsPtr;
            *reinterpret_cast<uint16_t*>(buf.data()+0x4a0)=0xffffu;
            buf[0x500]=isCraft?1:0; buf[0x501]=isBldg?1:0; buf[0x502]=isPerson?1:0; buf[0x503]=hasPilot?1:0;
        };
        std::vector<unsigned char> ally,enemyPilot,enemyScav,enemyTank,enemyBuild;
        makeObj(ally,      100,1,  0.0f,1u,clsUnit.data(), true, false,false,true);
        makeObj(enemyPilot,201,2, 20.0f,5u,clsPilot.data(),false,false,true, false);
        makeObj(enemyScav, 202,2, 90.0f,1u,clsScav.data(), true, false,false,true);
        makeObj(enemyTank, 203,2,140.0f,1u,clsTank.data(), true, false,false,true);
        makeObj(enemyBuild,204,2, 30.0f,8u,clsBldg.data(),false,true, false,false);

        // 1. ThunkScanPriority: Combat (140m) > NonCombat (90m) > Pilot (20m), and lone Pilot falls back to stock.
        mw.objs[0]=ally.data(); mw.objs[1]=enemyPilot.data(); mw.objs[2]=enemyScav.data(); mw.objs[3]=enemyTank.data(); mw.count=4;
        mw.stockNearest=enemyPilot.data();
        float rSq=40000.0f;
        unsigned char* scanRes=nullptr;
        float xmmGuard=123.5f,xmmAfter=0.0f;
        void* scanThunk=reinterpret_cast<void*>(&vrv::turrettarget::detail::ThunkScanPriority);
        unsigned char* allyPtr=ally.data();
        __asm {
            movss xmm3,xmmGuard
            push 0
            push 0
            lea edx,rSq
            mov ecx,allyPtr
            call scanThunk
            add esp,8
            mov scanRes,eax
            movss xmmAfter,xmm3
        }
        Check(scanRes==enemyTank.data() && xmmAfter==xmmGuard,"ThunkScanPriority selects Combat tank over closer Scavenger & Pilot and preserves XMM");
        mw.count=3; rSq=40000.0f; // ally, enemyPilot (20m), enemyScav (90m)
        __asm {
            push 0
            push 0
            lea edx,rSq
            mov ecx,allyPtr
            call scanThunk
            add esp,8
            mov scanRes,eax
        }
        Check(scanRes==enemyScav.data(),"ThunkScanPriority selects NonCombat scavenger (90m) over much closer Pilot (20m)");
        mw.count=2; rSq=40000.0f; mw.stockNearestCalls=0; // ally, enemyPilot only
        __asm {
            push 0
            push 0
            lea edx,rSq
            mov ecx,allyPtr
            call scanThunk
            add esp,8
            mov scanRes,eax
        }
        Check(scanRes==enemyPilot.data() && mw.stockNearestCalls==1,"ThunkScanPriority falls back to stock FindNearestEnemy when only a Pilot is in range");

        // T-1079: the native hook order is Combat > Service > Building > Pilot.
        // A building loses to a farther service craft, and outranks a pilot.
        mw.objs[0]=ally.data(); mw.objs[1]=enemyPilot.data(); mw.objs[2]=enemyBuild.data(); mw.objs[3]=enemyScav.data(); mw.count=4;
        rSq=40000.0f;
        __asm {
            push 0
            push 0
            lea edx,rSq
            mov ecx,allyPtr
            call scanThunk
            add esp,8
            mov scanRes,eax
        }
        Check(scanRes==enemyScav.data(),"ThunkScanPriority selects Service scavenger over a much closer Building");
        mw.count=3; rSq=40000.0f; mw.stockNearestCalls=0; // ally, pilot (20m), building (30m)
        __asm {
            push 0
            push 0
            lea edx,rSq
            mov ecx,allyPtr
            call scanThunk
            add esp,8
            mov scanRes,eax
        }
        Check(scanRes==enemyBuild.data() && mw.stockNearestCalls==0,"ThunkScanPriority selects Building over a much closer Pilot without the stock fallback");

        // 2. ThunkWhoShotMeNoPilot: returns 0 for Pilot shooter, returns handle for Combat shooter.
        mw.objs[0]=ally.data(); mw.objs[1]=enemyPilot.data(); mw.objs[2]=enemyScav.data(); mw.objs[3]=enemyTank.data(); mw.count=4;
        void* whoThunk=reinterpret_cast<void*>(&vrv::turrettarget::detail::ThunkWhoShotMeNoPilot);
        uint32_t whoRes=0;
        mw.whoShotHandle=201; // enemyPilot
        __asm {
            mov ecx,allyPtr
            call whoThunk
            mov whoRes,eax
        }
        Check(whoRes==0u,"ThunkWhoShotMeNoPilot suppresses pilot retaliation fast-path");
        mw.whoShotHandle=203; // enemyTank
        __asm {
            mov ecx,allyPtr
            call whoThunk
            mov whoRes,eax
        }
        Check(whoRes==203u,"ThunkWhoShotMeNoPilot preserves combat vehicle retaliation fast-path");

        // 3. ThunkSitTaskWhoShotMe: substitutes Combat/NonCombat enemy when Pilot shoots sitting unit, else returns Pilot handle.
        void* sitWhoThunk=reinterpret_cast<void*>(&vrv::turrettarget::detail::ThunkSitTaskWhoShotMe);
        mw.whoShotHandle=201; mw.count=3; // ally + pilot + scav
        __asm {
            mov ecx,allyPtr
            call sitWhoThunk
            mov whoRes,eax
        }
        Check(whoRes==202u,"ThunkSitTaskWhoShotMe substitutes NonCombat enemy handle when pilot shoots sitting unit");
        mw.count=2; // ally + pilot only
        __asm {
            mov ecx,allyPtr
            call sitWhoThunk
            mov whoRes,eax
        }
        Check(whoRes==201u,"ThunkSitTaskWhoShotMe returns pilot handle when no other enemy is in range");

        // 4. ThunkOffensivePreempt: preempts auto-attack pilot when NonCombat enters range, respects explicit CMD_ATTACK.
        std::vector<unsigned char> proc(0x100,0);
        *reinterpret_cast<uint32_t*>(proc.data()+0x20)=0x11u; // auto-attack
        *reinterpret_cast<uint32_t*>(proc.data()+0x28)=3u;    // savedCmd != 0
        *reinterpret_cast<int*>(proc.data()+0x30)=999;        // scan cooldown
        *reinterpret_cast<unsigned char**>(proc.data()+0x34)=ally.data();
        *reinterpret_cast<float*>(proc.data()+0x60)=40000.0f;
        unsigned char* procPtr=proc.data();
        void* offPreemptThunk=reinterpret_cast<void*>(&vrv::turrettarget::detail::ThunkOffensivePreempt);
        unsigned char* preemptRes=nullptr;
        mw.count=3; // ally, pilot (201), scav (202)
        __asm {
            push edi
            mov edi,procPtr
            mov ecx,201
            call offPreemptThunk
            mov preemptRes,eax
            pop edi
        }
        Check(preemptRes==nullptr && *reinterpret_cast<int*>(proc.data()+0x30)==0,
            "ThunkOffensivePreempt preempts locked pilot for NonCombat enemy and clears cooldown");
        // Explicit player CMD_ATTACK (curCmd == 7 && savedCmd == 0) must NOT be preempted:
        *reinterpret_cast<uint32_t*>(proc.data()+0x20)=7u;
        *reinterpret_cast<uint32_t*>(proc.data()+0x28)=0u;
        __asm {
            push edi
            mov edi,procPtr
            mov ecx,201
            call offPreemptThunk
            mov preemptRes,eax
            pop edi
        }
        Check(preemptRes==enemyPilot.data(),"ThunkOffensivePreempt honors explicit player CMD_ATTACK on a pilot");

        // 5. ThunkSitAttackPreempt: preempts locked pilot on a GunTower / auto-attacking turret, honors explicit craft CMD_ATTACK.
        std::vector<unsigned char> task(0x160,0);
        *reinterpret_cast<unsigned char**>(task.data()+0x14)=ally.data();
        *reinterpret_cast<int*>(task.data()+0xd4)=555;
        *reinterpret_cast<unsigned char**>(ally.data()+0x47c)=proc.data();
        *reinterpret_cast<uint32_t*>(proc.data()+0x20)=0x11u;
        *reinterpret_cast<uint32_t*>(proc.data()+0x28)=3u;
        unsigned char* taskPtr=task.data();
        const void* sitPreemptThunk=reinterpret_cast<const void*>(&vrv::turrettarget::detail::ThunkSitAttackPreempt);
        preemptRes=mocktarget::CallWithEbx(sitPreemptThunk,taskPtr,201u);
        Check(preemptRes==nullptr && *reinterpret_cast<int*>(task.data()+0xd4)==0,
            "ThunkSitAttackPreempt preempts locked pilot and clears sit cooldown");
        *reinterpret_cast<uint32_t*>(proc.data()+0x20)=7u;
        *reinterpret_cast<uint32_t*>(proc.data()+0x28)=0u;
        preemptRes=mocktarget::CallWithEbx(sitPreemptThunk,taskPtr,201u);
        Check(preemptRes==enemyPilot.data(),"ThunkSitAttackPreempt honors explicit craft CMD_ATTACK on a pilot");

        // 6. ThunkAssaultEnemies: strips pilots & keeps highest-priority tier in outArray.
        unsigned char* assaultOut[8]={};
        int assaultCnt=8;
        float assaultRad=200.0f;
        mw.assaultList[0]=enemyPilot.data(); mw.assaultList[1]=enemyScav.data(); mw.assaultList[2]=enemyTank.data(); mw.assaultCount=3;
        void* assaultThunk=reinterpret_cast<void*>(&vrv::turrettarget::detail::ThunkAssaultEnemies);
        unsigned char** outPtr=assaultOut;
        int* cntPtr=&assaultCnt;
        __asm {
            movss xmm1,assaultRad
            push cntPtr
            mov edx,outPtr
            mov ecx,allyPtr
            call assaultThunk
            add esp,4
        }
        Check(assaultCnt==1 && assaultOut[0]==enemyTank.data(),"ThunkAssaultEnemies keeps Combat tank over Scavenger and Pilot");
        assaultCnt=8; mw.assaultCount=2; // pilot + scav only
        __asm {
            movss xmm1,assaultRad
            push cntPtr
            mov edx,outPtr
            mov ecx,allyPtr
            call assaultThunk
            add esp,4
        }
        Check(assaultCnt==1 && assaultOut[0]==enemyScav.data(),"ThunkAssaultEnemies strips Pilot when NonCombat enemy exists");
        assaultCnt=8; mw.assaultCount=1; // pilot only
        __asm {
            movss xmm1,assaultRad
            push cntPtr
            mov edx,outPtr
            mov ecx,allyPtr
            call assaultThunk
            add esp,4
        }
        Check(assaultCnt==1 && assaultOut[0]==enemyPilot.data(),"ThunkAssaultEnemies preserves Pilot when no other enemy exists");

        // 7. ThunkGechCone: upgrades cone-detected Pilot to NonCombat/Combat enemy in range.
        mw.count=4; mw.stockGech=enemyPilot.data();
        void* gechThunk=reinterpret_cast<void*>(&vrv::turrettarget::detail::ThunkGechCone);
        unsigned char* gechRes=nullptr;
        __asm {
            movss xmm1,assaultRad
            mov ecx,allyPtr
            call gechThunk
            mov gechRes,eax
        }
        Check(gechRes==enemyTank.data(),"ThunkGechCone upgrades cone-detected Pilot to Combat tank in range");

        // 8. ThunkSavPersonScan & ThunkSavPreempt: blocks SAV pilot hunt when non-pilot exists, allows lone pilot.
        std::vector<unsigned char> savProc(0x100,0);
        *reinterpret_cast<uint32_t*>(savProc.data()+0x20)=0u;
        *reinterpret_cast<uint32_t*>(savProc.data()+0x28)=0u;
        *reinterpret_cast<unsigned char**>(savProc.data()+0x34)=ally.data();
        *reinterpret_cast<uint32_t*>(savProc.data()+0x3c)=201u;
        unsigned char* savPtr=savProc.data();
        void* savPersonThunk=reinterpret_cast<void*>(&vrv::turrettarget::detail::ThunkSavPersonScan);
        void* savPreemptThunk=reinterpret_cast<void*>(&vrv::turrettarget::detail::ThunkSavPreempt);
        mw.count=3; mw.stockPerson=enemyPilot.data(); mw.stockPersonCalls=0;
        float savRSq=10000.0f;
        unsigned char* savRes=nullptr;
        __asm {
            push esi
            mov esi,savPtr
            lea edx,savRSq
            mov ecx,allyPtr
            call savPersonThunk
            mov savRes,eax
            pop esi
        }
        Check(savRes==nullptr && mw.stockPersonCalls==0,"ThunkSavPersonScan suppresses SAV pilot hunt when NonCombat enemy is within 200m");
        // SAV auto-attacking a pilot (state 7, savedCmd != 0): SavPreempt drops lock, SavPersonScan returns non-null to abort state 7.
        *reinterpret_cast<uint32_t*>(savProc.data()+0x20)=7u;
        *reinterpret_cast<uint32_t*>(savProc.data()+0x28)=3u;
        __asm {
            push esi
            mov esi,savPtr
            mov ecx,201
            call savPreemptThunk
            mov savRes,eax
            pop esi
        }
        Check(savRes==nullptr,"ThunkSavPreempt drops SAV auto-attack pilot lock when NonCombat/Combat enemy enters 200m");
        __asm {
            push esi
            mov esi,savPtr
            lea edx,savRSq
            mov ecx,allyPtr
            call savPersonThunk
            mov savRes,eax
            pop esi
        }
        Check(savRes==enemyScav.data(),"ThunkSavPersonScan signals SAV state-7 abort when auto-attacking pilot while non-pilot exists");
        // Lone pilot (no Combat/NonCombat): SAV still hunts pilots.
        mw.count=2; *reinterpret_cast<uint32_t*>(savProc.data()+0x20)=0u; *reinterpret_cast<uint32_t*>(savProc.data()+0x28)=0u;
        __asm {
            push esi
            mov esi,savPtr
            lea edx,savRSq
            mov ecx,allyPtr
            call savPersonThunk
            mov savRes,eax
            pop esi
        }
        Check(savRes==enemyPilot.data() && mw.stockPersonCalls==1,"ThunkSavPersonScan falls back to stock pilot hunt when zero other enemies exist");

        // Remove restores all 32 call sites cleanly.
        Check(mockTarget.Remove(),"EngineTurretTarget removes all 32 hooks cleanly");
        for(const auto& spec : vrv::turrettarget::kHookSiteSpecs) {
            int32_t rel=0; std::memcpy(&rel,timg+spec.rva+1,4);
            Check(timg[spec.rva]==0xe8 && static_cast<DWORD>(spec.rva+5u+rel)==spec.originalTarget,
                "EngineTurretTarget Remove restores original 5-byte call target");
        }
        // Corrupted signature rejects Install cleanly without patching any site.
        std::memcpy(timg+vrv::turrettarget::detail::kFindNearestEnemyRva,kScanSig,sizeof(kScanSig));
        timg[vrv::turrettarget::detail::kFindNearestEnemyRva]=0x90;
        Check(!mockTarget.Install(reinterpret_cast<HMODULE>(timg)),"EngineTurretTarget rejects mismatched signature cleanly");
        VirtualFree(timg,0,MEM_RELEASE);
    }

    // EngineRigApproach: native BZCC 2.0.185 Builder near-side approach hook
    // (RigBuild, RigTBuild, Upgrade, UpgradeT).
    {
        // 1. Patch site 0x0e7b17 (5 bytes) must not overlap any ApiSites window or EngineTurretTarget site.
        const DWORD rigSite = vrv::rigapproach::detail::kRvaGotoPlanPathCall;
        for(const auto& api : vrv::engine185::ApiSites) {
            const bool overlaps = (rigSite < api.rva + api.size) && (api.rva < rigSite + 5u);
            Check(!overlaps, "EngineRigApproach patch site never overlaps EngineApiProfile::ApiSites");
        }
        for(const auto& ts : vrv::turrettarget::kHookSiteSpecs) {
            const bool overlaps = (rigSite < ts.rva + 5u) && (ts.rva < rigSite + 5u);
            Check(!overlaps, "EngineRigApproach patch site never overlaps EngineTurretTarget hooks");
        }

        // 2. PickNearBuildApproach chooses near-side passable cell inside build range
        //    around an Extractor backed against a north cliff (far side blocked).
        {
            // Extractor at (100, 100), building blocks r <= 13m, cliff blocks z > 106m.
            // Builder approaches from South (100, 20), buildRadius = 22m.
            auto passable = [](float x, float z) {
                if(z > 106.0f) return false; // cliff behind Extractor
                const float dx = x - 100.0f, dz = z - 100.0f;
                return (dx * dx + dz * dz) > (13.0f * 13.0f);
            };
            float nx = 0.0f, nz = 0.0f;
            const bool ok = vrv::rigapproach::PickNearBuildApproach(
                100.0f, 20.0f, 100.0f, 100.0f, 22.0f, false, 0, 0, 0, 0, passable, nx, nz);
            const float distToCenter = std::hypot(nx - 100.0f, nz - 100.0f);
            Check(ok && nz < 90.0f && distToCenter < 22.0f && passable(nx, nz),
                "PickNearBuildApproach picks near-side south cell inside build range for cliff-backed Extractor");
        }
        // 3. PickNearBuildApproach stays outside RigBuild footprint AABB and inside buildRadius.
        {
            // New build site at (200, 200), footprint [190..210] x [190..210], buildRadius = 26m, builder at (120, 200).
            auto allOpen = [](float, float) { return true; };
            float nx = 0.0f, nz = 0.0f;
            const bool ok = vrv::rigapproach::PickNearBuildApproach(
                120.0f, 200.0f, 200.0f, 200.0f, 26.0f, true, 190.0f, 190.0f, 210.0f, 210.0f, allOpen, nx, nz);
            const float distToCenter = std::hypot(nx - 200.0f, nz - 200.0f);
            const bool outsideFp = (nx < 188.6f || nx > 211.4f || nz < 188.6f || nz > 211.4f);
            Check(ok && nx < 190.0f && outsideFp && distToCenter < 26.0f,
                "PickNearBuildApproach stays outside RigBuild footprint AABB on the approaching face");
        }

        // 4. Mock 2.0.185 PE Install/Remove + live x86 ThunkRigPlanPath execution.
        auto* rimg = static_cast<unsigned char*>(VirtualAlloc(nullptr, vrv::messages::EngineImageSize, MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE));
        Check(rimg != nullptr, "allocated mock 2.0.185 image for EngineRigApproach");
        if(rimg) {
            auto* rdos = reinterpret_cast<IMAGE_DOS_HEADER*>(rimg);
            rdos->e_magic = IMAGE_DOS_SIGNATURE;
            rdos->e_lfanew = sizeof(IMAGE_DOS_HEADER);
            auto* rnt = reinterpret_cast<IMAGE_NT_HEADERS32*>(rimg + rdos->e_lfanew);
            rnt->Signature = IMAGE_NT_SIGNATURE;
            rnt->FileHeader.Machine = IMAGE_FILE_MACHINE_I386;
            rnt->FileHeader.TimeDateStamp = vrv::messages::EngineTimestamp;
            rnt->OptionalHeader.Magic = IMAGE_NT_OPTIONAL_HDR32_MAGIC;
            rnt->OptionalHeader.SizeOfImage = vrv::messages::EngineImageSize;
            for(const auto& api : vrv::engine185::ApiSites)
                std::memcpy(rimg + api.rva, api.bytes, api.size);

            static const unsigned char kGotoPlanSig[]  = { 0x55, 0x8b, 0xec, 0x83, 0xec, 0x10, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x4f, 0x14 };
            static const unsigned char kCallCtxSig[]   = { 0x8d, 0x57, 0x1c, 0x8d, 0x4d, 0xf4 };
            static const unsigned char kPlanPathHead[] = { 0x6a, 0x54, 0xb8 };
            static const unsigned char kPlanPathTail[] = { 0xe8, 0xea, 0x73, 0xe1, 0xff, 0x8b, 0xf2, 0x8b, 0xf9 };
            static const unsigned char kLookupHead[]   = { 0x55, 0x8b, 0xec, 0x83, 0xec, 0x1c, 0xf3, 0x0f, 0x2c, 0x05 };
            static const unsigned char kLookupTail[]   = { 0x53, 0x56 };

            std::memcpy(rimg + vrv::rigapproach::detail::kRvaGotoPlanPathEntry, kGotoPlanSig, sizeof(kGotoPlanSig));
            std::memcpy(rimg + vrv::rigapproach::detail::kRvaGotoPlanPathLoad,  kCallCtxSig,  sizeof(kCallCtxSig));
            std::memcpy(rimg + vrv::rigapproach::detail::kRvaPlanPath,          kPlanPathHead, sizeof(kPlanPathHead));
            std::memcpy(rimg + vrv::rigapproach::detail::kRvaPlanPath + 7,      kPlanPathTail, sizeof(kPlanPathTail));
            std::memcpy(rimg + vrv::rigapproach::detail::kRvaLookupNode,        kLookupHead,   sizeof(kLookupHead));
            std::memcpy(rimg + vrv::rigapproach::detail::kRvaLookupNode + 14,   kLookupTail,   sizeof(kLookupTail));

            // Write original 5-byte call at 0x0e7b17 -> 0x25c5ff.
            rimg[rigSite] = 0xe8;
            const int32_t origRel = static_cast<int32_t>(vrv::rigapproach::detail::kRvaPlanPath - (rigSite + 5u));
            std::memcpy(rimg + rigSite + 1, &origRel, 4);

            vrv::rigapproach::Adapter rigAdapter;
            Check(rigAdapter.Install(reinterpret_cast<HMODULE>(rimg)), "EngineRigApproach installs cleanly on valid 2.0.185 mock");

            // Install a capture stub at PlanPath (0x25c5ff) after Install() checked signatures.
            struct RigCapture {
                vrv::rigapproach::Vec3 seenFrom{};
                vrv::rigapproach::Vec3 seenDest{};
                int calls = 0;
            };
            static RigCapture rigCap;
            rigCap = {};
            struct Stubs {
                static void* __fastcall FakePlanPath(const vrv::rigapproach::Vec3* from, const vrv::rigapproach::Vec3* dest) {
                    rigCap.seenFrom = *from;
                    rigCap.seenDest = *dest;
                    ++rigCap.calls;
                    return reinterpret_cast<void*>(0x12345678u);
                }
            };
            rimg[vrv::rigapproach::detail::kRvaPlanPath] = 0xe9;
            const int32_t jmpRel = static_cast<int32_t>(
                reinterpret_cast<std::uintptr_t>(&Stubs::FakePlanPath) -
                reinterpret_cast<std::uintptr_t>(rimg + vrv::rigapproach::detail::kRvaPlanPath + 5u));
            std::memcpy(rimg + vrv::rigapproach::detail::kRvaPlanPath + 1, &jmpRel, 4);
            FlushInstructionCache(GetCurrentProcess(), rimg, vrv::messages::EngineImageSize);

            // Set up a simple 32x32 cell grid (cellSize = 8m -> invCellSize = 0.125f, origin 0..256)
            // where the building center around (100,100) [cells 11..13, 11..13] is blocked (cell=1).
            std::vector<uint8_t> cellGrid(32 * 32, 0u);
            for(int gz = 11; gz <= 13; ++gz)
                for(int gx = 11; gx <= 13; ++gx)
                    cellGrid[gz * 32 + gx] = 1u;
            *reinterpret_cast<float*>(rimg + vrv::rigapproach::detail::kRvaInvCellSize) = 0.125f;
            *reinterpret_cast<const uint8_t**>(rimg + vrv::rigapproach::detail::kRvaCellGridPtr) = cellGrid.data();
            *reinterpret_cast<int32_t*>(rimg + vrv::rigapproach::detail::kRvaCellMinX) = 0;
            *reinterpret_cast<int32_t*>(rimg + vrv::rigapproach::detail::kRvaCellWidth) = 32;
            *reinterpret_cast<int32_t*>(rimg + vrv::rigapproach::detail::kRvaCellMinZ) = 0;
            *reinterpret_cast<int32_t*>(rimg + vrv::rigapproach::detail::kRvaCellHeight) = 32;

            // Invoke ThunkRigPlanPath via the patched call site for all 4 Builder task vtables + 1 non-builder task.
            struct RigInvoke {
                static void* Call(unsigned char* taskPtr, const vrv::rigapproach::Vec3* fromPtr,
                                  const vrv::rigapproach::Vec3* destPtr, float& xmmAfter) {
                    void* thunk = reinterpret_cast<void*>(&vrv::rigapproach::detail::ThunkRigPlanPath);
                    void* res = nullptr;
                    float xmmGuard = 77.25f;
                    float after = 0.0f;
                    __asm {
                        push edi
                        movss xmm4, xmmGuard
                        mov edi, taskPtr
                        mov ecx, fromPtr
                        mov edx, destPtr
                        call thunk
                        mov res, eax
                        movss after, xmm4
                        pop edi
                    }
                    xmmAfter = after;
                    return res;
                }
            };
            auto invokePlan = [&](unsigned char* taskPtr, const vrv::rigapproach::Vec3* fromPtr, const vrv::rigapproach::Vec3* destPtr) -> void* {
                float xmmAfter = 0.0f;
                void* ret = RigInvoke::Call(taskPtr, fromPtr, destPtr, xmmAfter);
                Check(std::fabs(xmmAfter - 77.25f) < 1e-5f, "ThunkRigPlanPath preserves XMM registers across call");
                return ret;
            };

            const vrv::rigapproach::Vec3 fromPt{ 100.0f, 5.0f, 30.0f };
            const vrv::rigapproach::Vec3 centerPt{ 100.0f, 5.0f, 100.0f };

            // Reset stats before exercising the 4 builder tasks + 1 non-builder task.
            (void)vrv::rigapproach::TakeStats();

            // Test Upgrade & UpgradeT vtables.
            for(DWORD vtRva : { vrv::rigapproach::detail::kRvaVtblUpgrade, vrv::rigapproach::detail::kRvaVtblUpgradeT }) {
                std::vector<unsigned char> task(0x200, 0);
                *reinterpret_cast<std::uintptr_t*>(task.data()) = reinterpret_cast<std::uintptr_t>(rimg + vtRva);
                *reinterpret_cast<float*>(task.data() + 0x164) = 100.0f;
                *reinterpret_cast<float*>(task.data() + 0x16c) = 100.0f;
                *reinterpret_cast<float*>(task.data() + 0x170) = 22.0f * 22.0f;
                rigCap = {};
                void* res = invokePlan(task.data(), &fromPt, &centerPt);
                const float d = std::hypot(rigCap.seenDest.x - 100.0f, rigCap.seenDest.z - 100.0f);
                Check(res == reinterpret_cast<void*>(0x12345678u) && rigCap.calls == 1 &&
                      rigCap.seenDest.z < 90.0f && d < 22.0f &&
                      vrv::rigapproach::CellPassable(rimg, rigCap.seenDest.x, rigCap.seenDest.z),
                    "ThunkRigPlanPath redirects Upgrade/UpgradeT to near-side passable cell inside build range");
            }

            // Test RigBuild & RigTBuild vtables.
            for(DWORD vtRva : { vrv::rigapproach::detail::kRvaVtblRigBuild, vrv::rigapproach::detail::kRvaVtblRigTBuild }) {
                std::vector<unsigned char> task(0x200, 0);
                *reinterpret_cast<std::uintptr_t*>(task.data()) = reinterpret_cast<std::uintptr_t>(rimg + vtRva);
                *reinterpret_cast<float*>(task.data() + 0x158) = 100.0f;
                *reinterpret_cast<float*>(task.data() + 0x160) = 100.0f;
                *reinterpret_cast<float*>(task.data() + 0x164) = 90.0f;
                *reinterpret_cast<float*>(task.data() + 0x16c) = 90.0f;
                *reinterpret_cast<float*>(task.data() + 0x170) = 110.0f;
                *reinterpret_cast<float*>(task.data() + 0x178) = 110.0f;
                *reinterpret_cast<float*>(task.data() + 0x184) = 24.0f * 24.0f;
                rigCap = {};
                void* res = invokePlan(task.data(), &fromPt, &centerPt);
                const float d = std::hypot(rigCap.seenDest.x - 100.0f, rigCap.seenDest.z - 100.0f);
                Check(res == reinterpret_cast<void*>(0x12345678u) && rigCap.calls == 1 &&
                      rigCap.seenDest.z < 88.6f && d < 24.0f &&
                      vrv::rigapproach::CellPassable(rimg, rigCap.seenDest.x, rigCap.seenDest.z),
                    "ThunkRigPlanPath redirects RigBuild/RigTBuild to near-side passable cell outside footprint");
            }

            // Test non-builder GotoTask: passes dest through unchanged!
            {
                std::vector<unsigned char> task(0x200, 0);
                *reinterpret_cast<std::uintptr_t*>(task.data()) = reinterpret_cast<std::uintptr_t>(rimg + 0x123456u);
                rigCap = {};
                void* res = invokePlan(task.data(), &fromPt, &centerPt);
                Check(res == reinterpret_cast<void*>(0x12345678u) && rigCap.calls == 1 &&
                      rigCap.seenDest.x == centerPt.x && rigCap.seenDest.z == centerPt.z,
                    "ThunkRigPlanPath passes non-builder GotoTask destinations through untouched");
            }

            // P0-03: verify independent PlanRigPath & ResolveRigPlanDest stats (zero overhead on non-builder tasks).
            {
                const auto st = vrv::rigapproach::TakeStats();
                Check(st.resolveCalls == 4 && st.resolveSubstituted == 4 &&
                      st.resolveBackoffs == 0 && st.resolveFails == 0 && st.planCalls == 4,
                    "EngineRigApproach instruments builder ResolveRigPlanDest and PlanRigPath independently");
                const auto zeroed = vrv::rigapproach::TakeStats();
                Check(zeroed.resolveCalls == 0 && zeroed.planCalls == 0,
                    "EngineRigApproach TakeStats resets counters after snapshot");

                // Repeated replans for the same stationary task must back off on the 3rd attempt.
                alignas(16) unsigned char stuckTask[0x200]{};
                *reinterpret_cast<std::uintptr_t*>(stuckTask) =
                    reinterpret_cast<std::uintptr_t>(rimg + vrv::rigapproach::detail::kRvaVtblUpgrade);
                *reinterpret_cast<float*>(stuckTask + 0x164) = 100.0f;
                *reinterpret_cast<float*>(stuckTask + 0x16c) = 100.0f;
                *reinterpret_cast<float*>(stuckTask + 0x170) = 22.0f * 22.0f;
                for(int i = 0; i < 3; ++i) (void)invokePlan(stuckTask, &fromPt, &centerPt);
                const auto st2 = vrv::rigapproach::TakeStats();
                Check(st2.resolveCalls == 3 && st2.resolveSubstituted == 2 &&
                      st2.resolveBackoffs == 1 && st2.planCalls == 3 &&
                      rigCap.seenDest.x == centerPt.x && rigCap.seenDest.z == centerPt.z,
                    "EngineRigApproach records stationary replan backoff while preserving fallback destination");
            }

            Check(rigAdapter.Remove(), "EngineRigApproach removes hook cleanly");
            int32_t restoredRel = 0;
            std::memcpy(&restoredRel, rimg + rigSite + 1, 4);
            Check(rimg[rigSite] == 0xe8 && static_cast<DWORD>(rigSite + 5u + restoredRel) == vrv::rigapproach::detail::kRvaPlanPath,
                "EngineRigApproach Remove restores original 5-byte PlanPath call");

            // Corrupted signature must refuse Install cleanly.
            rimg[vrv::rigapproach::detail::kRvaGotoPlanPathEntry] = 0x90;
            Check(!rigAdapter.Install(reinterpret_cast<HMODULE>(rimg)), "EngineRigApproach rejects mismatched signature cleanly");
            VirtualFree(rimg, 0, MEM_RELEASE);
        }
    }

    std::printf("PASS: %d public-engine event, damage and shot ABI checks.\n",checks);
    return 0;
}
