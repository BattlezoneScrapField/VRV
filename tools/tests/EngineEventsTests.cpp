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
struct VtablePatch {void** slot=nullptr;void* original=nullptr;};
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
    std::printf("PASS: %d public-engine event, damage and shot ABI checks.\n",checks);
    return 0;
}
