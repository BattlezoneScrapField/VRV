#include "EngineApi.h"
#include "EngineMessages.h"
#include "EngineEvents.h"
#include "EngineReticle.h"
#include "EngineApiProfile.h"
#include "MpiChatEnvelope.h"
#include "EngineObjectTrace.h"
#include "EngineCommandCaption.h"
#include "CombatEvents.h"
#include "VrvLog.h"
#include <algorithm>
#include <cmath>
#include <cstring>

#if defined(VRV_PUBLIC_185)
namespace {
thread_local int scriptDamageDepth=0;
struct ScriptDamage {ScriptDamage(){++scriptDamageDepth;}~ScriptDamage(){--scriptDamageDepth;}};
PreDamageCallback preDamage=nullptr;
PostBulletInitCallback postBullet=nullptr;
BulletAimCallback bulletAim=nullptr;
PostPickupPowerupCallback postPickup=nullptr;
ChatMessageSentCallback chatSent=nullptr;
VrvUnpilotedDeathCallback unpilotedDeath=nullptr;
VrvRagdollDeathCallback ragdollDeath=nullptr;
vrv::engine185::EventHook damageEvent,bulletEvent,pickupEvent,chatSendEvent,chatReceiveEvent,reticleEvent;
vrv::engine185::EventHook unpilotedDeathEvent;
vrv::engine185::EventHook reticleDrawEvent;
auto& reticleAnchor=vrv::engine185::reticlePresentation.native;
auto& reticleDrawCallback=vrv::engine185::reticlePresentation.callback;
struct VtablePatch {void** slot=nullptr;void* original=nullptr;DWORD protect=0;};
VtablePatch recyclerCanSelectPatch[4]={};
// Put the page back after a slot write. A refused return is retried at once
// and, if it still fails, by the next mission's restore; the record keeps the
// original protection so a page left RWX is not mistaken for the original.
static bool LockVtableSlot(void** slot,DWORD protect) {
    for(int attempt=0;attempt<3;++attempt) {
        DWORD ignored=0;
        if(VirtualProtect(slot,sizeof(void*),protect,&ignored)) return true;
    }
    VrvLog("Recycler can-select: vtable page protection return failed; the record keeps the debt for the next restore");
    return false;
}
unsigned char* reviewedImage=nullptr;
bool profileChecked=false;
unsigned char* Image() {
    if(!profileChecked) {
        reviewedImage=vrv::engine185::VerifiedApiImage(GetModuleHandleW(nullptr));
        profileChecked=true;
    }
    return reviewedImage;
}
unsigned char* Object(Handle h) {
    auto* image=Image();
    if(!image || !h) return nullptr;
    using Resolve=unsigned char* (__fastcall*)(int);
    return reinterpret_cast<Resolve>(image+0x156c88)(h);
}
bool Craft(const unsigned char* object) {
    if(!object) return false;
    using Test=bool (__thiscall*)(const void*);
    const auto table=*reinterpret_cast<const void* const* const*>(object);
    return reinterpret_cast<Test>(table[0xcc/4])(object);
}
bool UiFlag(const char* name,unsigned flag) {
    auto* image=Image();
    if(!image || !name || !*name) return false;
    using Find=unsigned char* (__stdcall*)(const char*,void*);
    auto* control=reinterpret_cast<Find>(image+0x326e78)(name,nullptr);
    return control && (*reinterpret_cast<const unsigned*>(control+0x118)&flag)!=0;
}

// The old engine computes damage and friendly-fire policy in one shared
// method used by craft, people, buildings and powerups. Observe its common
// epilogue, after that policy, before its caller applies damage to the hull.
void __cdecl DamageEvent(const vrv::engine185::Registers* registers) {
    using vrv::messages::Readable;
    auto* outcome=vrv::combat::DamageOutcomeHook();
    if((!preDamage && !outcome) || !registers) return;
    const auto* image=Image();
    const bool liveExe=image && image==reinterpret_cast<const unsigned char*>(GetModuleHandleW(nullptr));
    const auto* frame=reinterpret_cast<const unsigned char*>(registers->ebp);
    auto* native=reinterpret_cast<unsigned char*>(registers->esi);
    if(liveExe ? (reinterpret_cast<std::uintptr_t>(frame)<0x10000u || reinterpret_cast<std::uintptr_t>(native)<0x10000u)
               : (!Readable(frame-8,sizeof(void*)) || !Readable(native,32))) return;
    const auto* actor=*reinterpret_cast<const unsigned char* const*>(frame-8);
    if(liveExe ? (reinterpret_cast<std::uintptr_t>(actor)<0x10000u) : !Readable(actor,0x2e4)) return;
    const Handle handle=*reinterpret_cast<const Handle*>(actor+0x2e0);
    DAMAGE value;
    std::memcpy(&value.owner,native,24);
    value.damageType=scriptDamageDepth?DAMAGE_TYPE_SCRIPT:DAMAGE_TYPE_UNKNOWN;
    value.m_SelfDamage=value.owner==handle;
    value.m_FriendlyFireDamage=native[0x1a]!=0;
    const int currentWorld=GetCurWorld();
    if(preDamage) {
        preDamage(currentWorld,handle,"VRV public engine damage",value);
        std::memcpy(native+20,&value.value,sizeof(value.value));
    }
    if(outcome) outcome(currentWorld,value.owner,handle,value.value,value.m_FriendlyFireDamage);
}
void __cdecl UnpilotedDeathEvent(const vrv::engine185::Registers* registers) {
    using vrv::messages::Readable;
    if(!unpilotedDeath && !ragdollDeath) return;
    if(!registers || GetCurWorld()!=0) return;
    const auto* frame=reinterpret_cast<const unsigned char*>(registers->ebp);
    const auto* craft=reinterpret_cast<const unsigned char*>(registers->ecx);
    // Native Craft destruction: 0 killed, 1 sniped, 2 ejected. The mission
    // callback additionally requires pilot +0x7f0. Observe the missing branch
    // before native wreck/deletion work, without changing its return policy.
    if(!Readable(frame+8,4) || !Readable(craft,0x7f4) ||
       *reinterpret_cast<const int*>(frame+8)!=0 ||
       *reinterpret_cast<const int*>(craft+0x7f0)!=0) return;
    const Handle victim=*reinterpret_cast<const Handle*>(craft+0x2e0);
    auto* image=Image();
    if(!victim || !image) return;
    // GetWhoShotMe(handle) first resolves a live GameObject, which already
    // fails for these destroyed support craft. The native Craft dispatcher
    // calls this same reviewed method directly on its still-valid ECX.
    using WhoShot=Handle (__thiscall*)(const void*);
    const Handle killer=reinterpret_cast<WhoShot>(image+0x156ad3)(craft);
    if(ragdollDeath) ragdollDeath(victim,killer,craft);
    if(unpilotedDeath) unpilotedDeath(victim,killer);
}
// The round's own velocity and pose, written when its init is through: the next
// step of the simulation moves it by these. Its speed stays what its ODF says.
void TurnBullet(unsigned char* bullet,const Vector& velocity) {
    const float length=sqrtf(velocity.x*velocity.x+velocity.y*velocity.y+velocity.z*velocity.z);
    if(length<=0.0f) return;
    *reinterpret_cast<Vector*>(bullet+0x320)=velocity;
    auto& pose=*reinterpret_cast<Matrix*>(bullet+0x50);
    const float fx=velocity.x/length,fy=velocity.y/length,fz=velocity.z/length;
    const float flat=sqrtf(fx*fx+fz*fz);
    const float rx=flat>0.001f?fz/flat:1.0f,rz=flat>0.001f?-fx/flat:0.0f;
    pose.front.x=fx;pose.front.y=fy;pose.front.z=fz;
    pose.right.x=rx;pose.right.y=0.0f;pose.right.z=rz;
    pose.up.x=fy*rz;pose.up.y=fz*rx-fx*rz;pose.up.z=-fy*rx;
}
void __cdecl BulletEvent(const vrv::engine185::Registers* registers) {
    using vrv::messages::Readable;
    if((!postBullet && !bulletAim) || !registers) return;
    const auto* image=Image();
    const bool liveExe=image && image==reinterpret_cast<const unsigned char*>(GetModuleHandleW(nullptr));
    auto* bullet=reinterpret_cast<unsigned char*>(registers->esi);
    if(liveExe ? (reinterpret_cast<std::uintptr_t>(bullet)<0x10000u) : !Readable(bullet,0x438)) return;
    const auto* kind=*reinterpret_cast<const unsigned char* const*>(bullet+0x41c);
    if(liveExe ? (reinterpret_cast<std::uintptr_t>(kind)<0x10000u) : !Readable(kind,0xa8)) return;
    // In every world: the one on screen has its own copy of the round.
    if(bulletAim) {
        Vector aimed;
        if(bulletAim(*reinterpret_cast<const Handle*>(bullet+0x2e4),reinterpret_cast<const Matrix*>(bullet+0x50)->posit,
            *reinterpret_cast<const Vector*>(bullet+0x320),reinterpret_cast<const char*>(kind+0x68),aimed)) TurnBullet(bullet,aimed);
    }
    if(!postBullet || GetCurWorld()!=0) return;
    postBullet(*reinterpret_cast<const Handle*>(bullet+0x2e4),
        *reinterpret_cast<const Matrix*>(bullet+0x50),
        *reinterpret_cast<const Vector*>(bullet+0x320),
        *reinterpret_cast<const unsigned*>(bullet+0x2e8)&15,
        *reinterpret_cast<const float*>(bullet+0x404),reinterpret_cast<const char*>(kind+0x68));
}
void __cdecl PickupEvent(const vrv::engine185::Registers* registers) {
    using vrv::messages::Readable;
    // The native pickup's bool result is AL. False, including a false return
    // with dirty upper EAX bits, must not notify a successful pickup.
    if(!postPickup || !registers || !(registers->eax&255)) return;
    const auto* frame=reinterpret_cast<const unsigned char*>(registers->ebp);
    const auto* powerup=reinterpret_cast<const unsigned char*>(registers->ebx);
    if(!Readable(frame+8,sizeof(void*)) || !Readable(powerup,0x2e4)) return;
    const auto* recipient=*reinterpret_cast<const unsigned char* const*>(frame+8);
    if(!Readable(recipient,0x2e4)) return;
    postPickup(GetCurWorld(),*reinterpret_cast<const Handle*>(recipient+0x2e0),
        *reinterpret_cast<const Handle*>(powerup+0x2e0));
}
int ChatTeamAt(int slot) {
    auto* image=Image();
    if(!image || slot<0) return 0;
    const int count=*reinterpret_cast<const int*>(image+0x4baa58);
    const auto* players=*reinterpret_cast<const unsigned char* const*>(image+0x4baa54);
    if(count<0 || count>32 || slot>=count || !vrv::messages::Readable(players,count*0xf70U)) return 0;
    const int team=players[slot*0xf70+0x12];
    return team>0 && team<MAX_TEAMS?team:0;
}
int ChatSenderTeam(unsigned sender) {
    auto* image=Image();
    if(!image) return 0;
    const int local=*reinterpret_cast<const int*>(image+0x45da00);
    if(sender==0xfa) return ChatTeamAt(local);
    const int count=*reinterpret_cast<const int*>(image+0x4baa58);
    const auto* players=*reinterpret_cast<const unsigned char* const*>(image+0x4baa54);
    if(count<0 || count>32 || !vrv::messages::Readable(players,count*0xf70U)) return 0;
    for(int slot=0;slot<count;++slot) if(players[slot*0xf70+0x11]==sender) return ChatTeamAt(slot);
    return 0;
}
void __cdecl ChatSendEvent(const vrv::engine185::Registers* registers) {
    using vrv::messages::Readable;
    if(!chatSent || !registers || !IsNetworkOn() || (registers->edx&255)!=255) return;
    // PUSHAD's saved ESP points at the saved EFLAGS, four bytes below the
    // native return address. The first original argument is therefore +8.
    auto** argument=reinterpret_cast<const char**>(registers->esp+8);
    if(!Readable(argument,sizeof(*argument)) || !Readable(*argument,251) || !std::memchr(*argument,0,251)) return;
    const int team=ChatSenderTeam(registers->ecx&255);
    if(!team) return;
    long encoded=-1;unsigned sequence=0;
    const bool probe=vrv::chat::Decode(*argument,encoded,sequence);
    const long turn=GetLockstepTurn();
    if(team==GetLocalPlayerTeamNumber() && probe && encoded<0 && IFace_GetInteger("vrv.mpi.probe")==1) {
        thread_local char envelope[64];
        if(vrv::chat::Encode(*argument,turn,envelope,sizeof(envelope))) *argument=envelope;
        encoded=turn;
    }
    // An old remote/relayed packet lacks a sender timestamp. Only the local
    // sender's clock or our explicit on-wire probe envelope can provide it.
    const long sent=encoded>=0?encoded:team==GetLocalPlayerTeamNumber()?turn:-1;
    chatSent(team,sent,*argument);
}
void __cdecl ChatReceiveEvent(const vrv::engine185::Registers* registers) {
    using vrv::messages::Readable;
    if(!chatSent || !registers || !IsNetworkOn() || (registers->ecx&255)!=255) return;
    const auto* frame=reinterpret_cast<const unsigned char*>(registers->ebp);
    if(!Readable(frame-0x254,0x254)) return;
    const int sender=*reinterpret_cast<const int*>(frame-0x254);
    const int team=ChatTeamAt(sender);
    const auto* message=reinterpret_cast<const char*>(frame-0x118);
    if(!team || !std::memchr(message,0,251)) return;
    long turn=-1;unsigned sequence=0;
    vrv::chat::Decode(message,turn,sequence);
    chatSent(team,turn,message);
}
bool __fastcall BuildingCanSelect(const unsigned char* self) {
    const auto* image=Image();
    const bool liveExe=image && image==reinterpret_cast<const unsigned char*>(GetModuleHandleW(nullptr));
    if(liveExe ? (reinterpret_cast<std::uintptr_t>(self)<0x10000u) : !vrv::messages::Readable(self,0x480)) return false;
    const unsigned flags=*reinterpret_cast<const unsigned*>(self+0x2e8);
    if(*reinterpret_cast<const unsigned*>(self+0x43c)!=0 || (flags&0x1000)==0) return false;
    if(*reinterpret_cast<const void* const*>(self+0x47c)!=nullptr) return true;
    const auto table=*reinterpret_cast<const void* const* const*>(self);
    if(liveExe ? (reinterpret_cast<std::uintptr_t>(table)<0x10000u) : !vrv::messages::Readable(table,0xd4)) return false;
    using Test=bool (__thiscall*)(const void*);
    return reinterpret_cast<Test>(table[0xd0/4])(self);
}
void PatchRecyclerCanSelect(unsigned char* recyObj,unsigned char* image) {
    if(!recyObj || !image) return;
    const bool liveExe=image==reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
    if(liveExe) {
        if(reinterpret_cast<std::uintptr_t>(recyObj)<0x10000u) return;
        auto** vtable=*reinterpret_cast<void***>(recyObj);
        if(reinterpret_cast<std::uintptr_t>(vtable)>=0x10000u &&
           vtable[0x1d4/4]==reinterpret_cast<void*>(&BuildingCanSelect)) {
            auto* classPtr=*reinterpret_cast<unsigned char* const*>(recyObj+0x478);
            if(reinterpret_cast<std::uintptr_t>(classPtr)>=0x10000u && classPtr[0x16e4]==1) return;
        }
    }
    if(!vrv::messages::Readable(recyObj,0x480)) return;
    auto* classPtr=*reinterpret_cast<unsigned char* const*>(recyObj+0x478);
    if(vrv::messages::Readable(classPtr,0x16e8)) classPtr[0x16e4]=1;
    auto** vtable=*reinterpret_cast<void***>(recyObj);
    if(!vrv::messages::Readable(vtable,0x1d8)) return;
    void** slot=&vtable[0x1d4/4];
    if(*slot==reinterpret_cast<void*>(&BuildingCanSelect)) return;
    if(*slot!=reinterpret_cast<void*>(image+0x156480)) return;
    for(auto& patch:recyclerCanSelectPatch) {
        if(!patch.slot || patch.slot==slot) {
            DWORD oldProtect=0;
            if(VirtualProtect(slot,sizeof(void*),PAGE_EXECUTE_READWRITE,&oldProtect)) {
                if(!patch.slot) {patch.slot=slot;patch.original=*slot;patch.protect=oldProtect;}
                if(*slot!=reinterpret_cast<void*>(image+0x156480)&&*slot!=reinterpret_cast<void*>(&BuildingCanSelect)) {
                    LockVtableSlot(slot,patch.protect?patch.protect:oldProtect);
                    break;
                }
                *slot=reinterpret_cast<void*>(&BuildingCanSelect);
                LockVtableSlot(slot,patch.protect?patch.protect:oldProtect);
            }
            break;
        }
    }
}
bool RestoreRecyclerCanSelect() {
    bool ok=true;
    for(auto& patch:recyclerCanSelectPatch) {
        bool settled=true;
        if(patch.slot && patch.original) {
            if(!vrv::messages::Readable(patch.slot,sizeof(void*))) {
                // The saved slot is unreachable now. Keep the record: dropping
                // it would claim a restore this build did not make (audit D2).
                settled=false;
                VrvLog("Recycler can-select: saved vtable slot is unreadable; the record is kept for a later restore");
            } else if(patch.protect && *patch.slot==patch.original) {
                // VRV-810: an earlier teardown put the original value back and
                // its protection return was refused. That is this guard's own
                // half-finished teardown, not a change under the record: retry
                // the return alone and never treat the restored value as
                // somebody else's write.
                settled=LockVtableSlot(patch.slot,patch.protect);
            } else {
                DWORD oldProtect=0;
                if(VirtualProtect(patch.slot,sizeof(void*),PAGE_EXECUTE_READWRITE,&oldProtect)) {
                    if(*patch.slot==reinterpret_cast<void*>(&BuildingCanSelect)) {
                        *patch.slot=patch.original;
                        settled=LockVtableSlot(patch.slot,patch.protect?patch.protect:oldProtect);
                    } else if(*patch.slot==patch.original) {
                        // Another teardown restored the slot between the read
                        // above and the unlock: only the return is still owed.
                        settled=LockVtableSlot(patch.slot,patch.protect?patch.protect:oldProtect);
                    } else if(LockVtableSlot(patch.slot,patch.protect?patch.protect:oldProtect)) {
                        // A value this guard never wrote owns the slot now. It
                        // is preserved, and with no byte of ours left there is
                        // nothing to restore, so the record settles instead of
                        // reporting the same conflict on every mission forever.
                        VrvLog("Recycler can-select: the slot changed under the record; its value is kept and the record settles");
                    } else {
                        settled=false;
                        VrvLog("Recycler can-select: the slot changed under the record; it is not overwritten and the protection return is retried");
                    }
                } else settled=false;
            }
        }
        // A refused restore keeps the slot and its original so the next
        // mission retries; dropping them here lost the debt (audit D2).
        if(settled) patch={}; else ok=false;
    }
    return ok;
}
bool NavBeacon(const unsigned char* object) {
    const auto* image=Image();
    const bool liveExe=image && image==reinterpret_cast<const unsigned char*>(GetModuleHandleW(nullptr));
    if(liveExe ? (reinterpret_cast<std::uintptr_t>(object)<0x10000u) : !vrv::messages::Readable(object,sizeof(void*))) return false;
    using Test=bool (__thiscall*)(const void*);
    const auto table=*reinterpret_cast<const void* const* const*>(object);
    if(liveExe ? (reinterpret_cast<std::uintptr_t>(table)<0x10000u) : !vrv::messages::Readable(table,0xe0)) return false;
    return reinterpret_cast<Test>(table[0xdc/4])(object);
}
void __cdecl ReticleDrawEvent(const vrv::engine185::Registers* registers) {
    auto* image=Image();
    if(!image) return;
    const bool liveExe=image==reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
    auto& shown=vrv::engine185::reticlePresentation;
    shown.thirdPerson={};
    if(!vrv::engine185::ReadReticleView(image,shown.nativeWorld,shown.nativeMode)) {
        reticleAnchor={};vrv::engine185::NotifyReticleFollower();return;
    }
    reticleAnchor.Read(registers,*reinterpret_cast<const unsigned*>(image+0x4b0e1c),GetTickCount64(),liveExe);
    vrv::engine185::NotifyReticleFollower();
}
void __cdecl ReticleEvent(const vrv::engine185::Registers*) {
    auto* image=Image();
    // Reticle selection is local presentation. Resolve the recycler in the
    // current visual world too; MPI normally renders prediction worlds1/2.
    const int reticleWorld=GetCurWorld();
    if(!image || reticleWorld<0 || reticleWorld>2) return;
    const bool liveExe=image==reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
    const int team=GetLocalPlayerTeamNumber();
    if(team<=0 || team>=MAX_TEAMS) return;
    const Handle recy=GetObjectByTeamSlot(team,DLL_TEAM_SLOT_RECYCLER);
    if(!recy) return;
    auto* recyObj=Object(recy);
    if(liveExe ? (reinterpret_cast<std::uintptr_t>(recyObj)<0x10000u) : !vrv::messages::Readable(recyObj,0x480)) return;
    // 0x80 admits allied selectables in native SelectAction; it is not the
    // Building type. Use the same type query as public IsBuilding (vtable+d0).
    const auto recyTable=*reinterpret_cast<const void* const* const*>(recyObj);
    if(liveExe ? (reinterpret_cast<std::uintptr_t>(recyTable)<0x10000u) : !vrv::messages::Readable(recyTable,0xd4)) return;
    using IsBuildingType=bool (__thiscall*)(const void*);
    if(!reinterpret_cast<IsBuildingType>(recyTable[0xd0/4])(recyObj)) return;
    PatchRecyclerCanSelect(recyObj,image);
    auto* selectSlot=reinterpret_cast<Handle*>(image+0x4b0e0c);
    auto* inspectSlot=reinterpret_cast<Handle*>(image+0x4b0e10);
    const bool hitValid=*reinterpret_cast<const unsigned char*>(image+0x4b0e14)!=0;
    const auto* hitObj=*reinterpret_cast<const unsigned char* const*>(image+0x4b0e18);
    const bool rayHitRecy=hitValid && hitObj==recyObj;
    if(rayHitRecy && (*inspectSlot==0 || NavBeacon(Object(*inspectSlot)))) *inspectSlot=recy;
    if(*inspectSlot!=recy && !rayHitRecy) return;
    if(*selectSlot!=0 && *selectSlot!=recy && !NavBeacon(Object(*selectSlot))) return;
    using SelectAction=int (__thiscall*)(void*);
    const int action=reinterpret_cast<SelectAction>(image+0x1a4844)(recyObj);
    if(action!=0) *selectSlot=recy;
    else *selectSlot=0;
    static Handle observedRecycler[3]={};
    static int observedAction[3]={-1,-1,-1};
    if(observedRecycler[reticleWorld]!=recy || observedAction[reticleWorld]!=action) {
        observedRecycler[reticleWorld]=recy;observedAction[reticleWorld]=action;
        VrvLog("Recycler aim: world %d recycler %08X flags %08X action %d select %08X inspect %08X ray %d",
            reticleWorld,recy,*reinterpret_cast<const unsigned*>(recyObj+0x2e8),action,*selectSlot,*inspectSlot,rayHitRecy?1:0);
    }
}
}

namespace vrv { namespace engine185 {
bool Install() {
    const auto module=GetModuleHandleW(nullptr);
    profileChecked=false;
    if(!Image()) {Remove();return false;}
    const unsigned char damageExit[]={0x5f,0x5e,0x5b,0xc9,0xc2,4,0};
    const unsigned char bulletReady[]={0x83,0xa6,0x34,4,0,0,0};
    const unsigned char craftDeath[]={0x8b,0xd9,0x83,0xbb,0x7c,4,0,0,0};
    const unsigned char pickupResult[]={0xf6,0xd8,0x8b,0xfe,0x1a,0xc0};
    const unsigned char chatSend[]={0x55,0x8b,0xec,0x81,0xec,0x48,2,0,0};
    const unsigned char chatReceive[]={0x8b,0x95,0xac,0xfd,0xff,0xff};
    const unsigned char reticleExit[]={0x8b,0x4c,0x24,0x7c,0x5f,0x5e};
    if(!damageEvent.Install(module,0x152f5f,damageExit,sizeof(damageExit),DamageEvent) ||
       !bulletEvent.Install(module,0x23b0be,bulletReady,sizeof(bulletReady),BulletEvent) ||
       !unpilotedDeathEvent.Install(module,0x13cdc7,craftDeath,sizeof(craftDeath),UnpilotedDeathEvent) ||
       !pickupEvent.Install(module,0x1745ed,pickupResult,sizeof(pickupResult),PickupEvent) ||
       !chatSendEvent.Install(module,0x1bcc5f,chatSend,sizeof(chatSend),ChatSendEvent) ||
       !chatReceiveEvent.Install(module,0x1c3f85,chatReceive,sizeof(chatReceive),ChatReceiveEvent) ||
       !reticleEvent.Install(module,0x1b1cf8,reticleExit,sizeof(reticleExit),ReticleEvent) ||
       !reticleDrawEvent.Install(module,ReticleDrawRva,ReticleDrawBytes,sizeof(ReticleDrawBytes),ReticleDrawEvent)) {
        Remove();return false;
    }
    return true;
}
bool Remove() {
    preDamage=nullptr;postBullet=nullptr;bulletAim=nullptr;postPickup=nullptr;chatSent=nullptr;
    unpilotedDeath=nullptr;
    ResetReticlePresentation();
    vrv::caption::RemoveAll();
    bool ok=RestoreRecyclerCanSelect();
    ok=damageEvent.Remove()&&ok;
    ok=bulletEvent.Remove() && ok;
    ok=unpilotedDeathEvent.Remove() && ok;
    ok=pickupEvent.Remove() && ok;
    ok=chatSendEvent.Remove() && ok;
    ok=chatReceiveEvent.Remove() && ok;
    ok=reticleEvent.Remove() && ok;
    ok=reticleDrawEvent.Remove() && ok;
    reviewedImage=nullptr;profileChecked=false;
    return ok;
}
} }

void Vrv185Damage(Handle h,long amount) {ScriptDamage scope;Vrv185NativeDamage(h,amount);}
void Vrv185Damage(Handle h,Handle owner,long amount) {ScriptDamage scope;Vrv185NativeDamage(h,owner,amount);}
void Vrv185DamageF(Handle h,float amount) {ScriptDamage scope;Vrv185NativeDamageF(h,amount);}
void Vrv185SelfDamage(Handle h,float amount) {ScriptDamage scope;Vrv185NativeSelfDamage(h,amount);}
void Vrv185RemoveObject(Handle h,const char* file,int line) {
    if(vrv::objects::enabled) {
        const char* name=std::strrchr(file,'\\');name=name?name+1:file;
        const char* slash=std::strrchr(name,'/');if(slash) name=slash+1;
        char reason[32];std::snprintf(reason,sizeof(reason),"%.20s:%d",name,line);
        vrv::objects::Lifecycle("remove",h,reason);
    }
    Vrv185NativeRemoveObject(h);
}
void Vrv185SetPreDamageCallback(PreDamageCallback callback) {preDamage=callback;}
void Vrv185SetPostBulletInitCallback(PostBulletInitCallback callback) {postBullet=callback;}
void Vrv185SetBulletAimCallback(BulletAimCallback callback) {bulletAim=callback;}
void Vrv185SetPostPickupPowerupCallback(PostPickupPowerupCallback callback) {postPickup=callback;}
void Vrv185SetReticleDrawCallback(VrvReticleDrawCallback callback) {
    reticleDrawCallback=callback;
}
void Vrv185AddReticleDrawCallback(VrvReticleDrawCallback callback) {
    vrv::engine185::AddReticleFollower(callback);
}
void Vrv185RemoveReticleDrawCallback(VrvReticleDrawCallback callback) {
    vrv::engine185::RemoveReticleFollower(callback);
}
bool Vrv185GetReticleScreenPosition(float& x,float& y) {
    auto& shown=vrv::engine185::reticlePresentation;
    int reticleWorld=-1,mode=-1;
    if(!vrv::engine185::ReadReticleView(Image(),reticleWorld,mode)) {
        shown.native={};shown.thirdPerson={};return false;
    }
    const bool third=mode==1 || mode==2;
    if(third) shown.native={};else shown.thirdPerson={};
    auto& anchor=third?shown.thirdPerson:shown.native;
    const int anchorWorld=third?shown.thirdWorld:shown.nativeWorld;
    const int anchorMode=third?shown.thirdMode:shown.nativeMode;
    if(reticleWorld!=anchorWorld || mode!=anchorMode || !anchor.Recent(GetTickCount64())) {
        anchor.valid=false;return false;
    }
    x=anchor.x;y=anchor.y;return true;
}
bool Vrv185IFaceSetPosition(ConstName name,int x,int y) {
    auto* image=Image();
    const bool damageEdge=[name]() {
        if(!name)return false;
        const char* edge=!std::strncmp(name,"|VrvDamageDirection",19)?name+19:
            !std::strncmp(name,"|VrvDamageShade",15)?name+15:
            !std::strncmp(name,"|VrvDamageAim",13)?name+13:nullptr;
        if(!edge)return false;
        if(*edge<'1'||*edge>'9')return false;
        int digits=0;while(*edge>='0'&&*edge<='9'&&digits<10){++edge;++digits;}
        return (*edge=='T'||*edge=='R'||*edge=='B'||*edge=='L')&&edge[1]=='\0';
    }();
    const bool ladderMark=[name]() {
        if(!name)return false;
        const char* mark=!std::strncmp(name,"|VrvMortarLadderMark",20)?name+20:nullptr;
        if(!mark)return false;
        const char* digits=mark;while(*digits>='0'&&*digits<='9')++digits;
        return digits!=mark && digits-mark<=2 && (*digits=='L'||*digits=='R') && digits[1]=='\0';
    }();
    const bool owned=name && (!std::strncmp(name,"|VrvHitmark",11) ||
        (!std::strncmp(name,"|VrvKillfeed",12) && (name[12]=='\0'||name[12]=='.')) ||
        !std::strncmp(name,"|VrvAvionicsApd",15) || !std::strncmp(name,"|VrvAvionicsWarn",16) ||
        !std::strncmp(name,"|VrvAvionicsTad",15) || !std::strncmp(name,"|VrvAvionicsBox",15) ||
        damageEdge || ladderMark);
    if(!image || !owned || x<-32768 || y<-32768 || x>32768 || y>32768) return false;
    using Find=void* (__stdcall*)(const char*,void*);
    void* control=reinterpret_cast<Find>(image+0x326e78)(name,nullptr);
    const bool liveExe=image==reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
    if(liveExe ? (reinterpret_cast<std::uintptr_t>(control)<0x10000u) : (!control || !vrv::messages::Readable(control,0x154))) return false;
    using SetPosition=void (__thiscall*)(void*,int,int);
    reinterpret_cast<SetPosition>(image+0x32033f)(control,x,y);
    return true;
}
bool Vrv185PlaceSatelliteButton() {
    using vrv::messages::Readable;
    auto* image=Image();
    constexpr auto layoutRva=0x320364;
    constexpr unsigned char layoutBytes[]{0x55,0x8b,0xec,0x83,0xec,0x10,0x56,0x8b,0xf1,0x8b,0x86,0x54,0x01,0,0};
    if(!image || !Readable(image+layoutRva,sizeof(layoutBytes)) ||
       std::memcmp(image+layoutRva,layoutBytes,sizeof(layoutBytes)))return false;
    using Find=unsigned char* (__stdcall*)(const char*,void*);
    const auto find=reinterpret_cast<Find>(image+0x326e78);
    const auto layout=reinterpret_cast<void (__thiscall*)(void*)>(image+layoutRva);
    const auto position=reinterpret_cast<void (__thiscall*)(void*,int,int)>(image+0x32033f);
    auto* bar=find("|BasePanel",nullptr);
    auto* button=find("|VrvSatellite",nullptr);
    auto* second=find("|BasePanel.Base2",nullptr);
    auto* third=find("|BasePanel.Base3",nullptr);
    if(!Readable(bar,0x154) || !Readable(button,0x154) || !Readable(second,0x154) || !Readable(third,0x154))return false;
    // VSR aligns the slots to each other. An unbuilt factory or armory has an
    // inactive control, so calculate those rectangles before using the pitch.
    for(const auto* path:{"|BasePanel.Power","|BasePanel.Nav","|BasePanel.Base1","|BasePanel.Base2","|BasePanel.Base3"}) {
        auto* slot=find(path,nullptr);
        if(Readable(slot,0x15c))layout(slot);
    }
    const auto value=[](const unsigned char* control,int offset){return *reinterpret_cast<const int*>(control+offset);};
    const int dx=value(third,0x14c)-value(second,0x14c);
    const int dy=value(third,0x150)-value(second,0x150);
    if((dx==0 && dy==0) || std::abs(dx)>1024 || std::abs(dy)>1024)return false;
    const int x=value(bar,0x14c)+value(third,0x14c)+dx;
    const int y=value(bar,0x150)+value(third,0x150)+dy;
    position(button,x,y);
    auto* groups=find("|GroupPanel",nullptr);
    if(dx>0 && Readable(groups,0x15c)) {
        const int gx=value(groups,0x14c),gy=value(groups,0x150);
        if(gx>=x && gx<x+value(button,0x144) && gy<y+value(button,0x148) && gy+value(groups,0x148)>y) {
            *reinterpret_cast<int*>(groups+0x12c)+=dx;
            layout(groups);
        }
    }
    return true;
}
bool Vrv185GetHudViewport(int& left,int& top,int& right,int& bottom) {
    auto* image=Image();if(!image)return false;
    const auto* rect=reinterpret_cast<const int*>(image+0x5fc270);
    if(rect[0]<0 || rect[1]<0 || rect[2]<=rect[0] || rect[3]<=rect[1] || rect[2]>32768 || rect[3]>32768)return false;
    left=rect[0];top=rect[1];right=rect[2];bottom=rect[3];return true;
}
void Vrv185SetChatMessageSentCallback(ChatMessageSentCallback callback) {chatSent=callback;}
void Vrv185SetUnpilotedDeathCallback(VrvUnpilotedDeathCallback callback) {unpilotedDeath=callback;}
void Vrv185SetRagdollDeathCallback(VrvRagdollDeathCallback callback) {ragdollDeath=callback;}
bool Vrv185GetEntityOdf(Handle h,char* out,size_t capacity) {
    if(!out || !capacity)return false;out[0]=0;
    auto* image=Image();if(!image || !h)return false;
    // Entity::GetEntity validates the full handle. GameObject::GetGameObject
    // (used by GetObjInfo) rejects bullets and explosions before reading ODF.
    using Resolve=const unsigned char* (__fastcall*)(Handle);
    const auto* entity=reinterpret_cast<Resolve>(image+0x1f0eb1)(h);
    using vrv::messages::Readable;
    if(!entity || !Readable(entity,0x400+sizeof(const void*)))return false;
    const auto kind=reinterpret_cast<std::uintptr_t>(*reinterpret_cast<const void* const*>(entity+0x400));
    constexpr std::uintptr_t nameOffset=0x68;
    if(kind<0x10000u || kind>UINTPTR_MAX-nameOffset)return false;
    const char* name=reinterpret_cast<const char*>(kind+nameOffset);
    // Not every native damage Entity has a usable class pointer at +0x400.
    if(!Readable(name,64))return false;
    const auto* end=static_cast<const char*>(std::memchr(name,0,64));
    if(!end || end==name || static_cast<size_t>(end-name)>=capacity)return false;
    for(const char* p=name;p!=end;++p) {
        const unsigned char c=static_cast<unsigned char>(*p);
        if(!(c>='a'&&c<='z') && !(c>='A'&&c<='Z') && !(c>='0'&&c<='9') &&
            c!='_'&&c!='-'&&c!='.'&&c!=' '&&c!='~')return false;
    }
    std::memcpy(out,name,end-name+1);return true;
}

namespace {
float TerrainBound(DWORD rva) {
    const auto* image=Image();
    return image?*reinterpret_cast<const float*>(image+rva):0;
}
}
float Vrv185GetTerrainMinX() {return TerrainBound(0x51acc0);}
float Vrv185GetTerrainMaxX() {return TerrainBound(0x51acbc);}
float Vrv185GetTerrainMinZ() {return TerrainBound(0x51acb8);}
float Vrv185GetTerrainMaxZ() {return TerrainBound(0x51acb4);}

VrvVehicleControls Vrv185GetControls(Handle h) {
    VrvVehicleControls value;
    auto* object=Object(h);
    if(!object) return value;
    using Test=bool (__thiscall*)(const void*);
    const auto table=*reinterpret_cast<const void* const* const*>(object);
    if(!Craft(object) && !reinterpret_cast<Test>(table[0xd4/4])(object)) return value;
    std::memcpy(&value.steer,object+0x710,12);
    std::memcpy(&value.braccel,object+0x71c,4);
    std::memcpy(&value.jump,object+0x720,4);
    value.fire=object[0x726];value.next=object[0x724];
    value.prev=object[0x725];value.special=object[0x727];
    return value;
}
// Live player-selected weapon bitmask (WeaponHolder+0x9c, read by the HUD
// WeaponPanel at RVA 0x1b85ff). GetWeaponMask reads craft+0x820, which stays
// on the ODF/AI mask when a human switches slots (T-1017).
int Vrv185GetSelectedWeaponMask(Handle h) {
    auto* object=Object(h);
    if(reinterpret_cast<std::uintptr_t>(object)>=0x10000u) {
        const auto table=*reinterpret_cast<const void* const* const*>(object);
        using Test=bool (__thiscall*)(const void*);
        if(reinterpret_cast<std::uintptr_t>(table)>=0x10000u && (Craft(object) || reinterpret_cast<Test>(table[0xd4/4])(object))) {
            const auto* weapons=*reinterpret_cast<const unsigned char* const*>(object+0x4b8);
            if(reinterpret_cast<std::uintptr_t>(weapons)>=0x10000u && *reinterpret_cast<const unsigned*>(weapons+0x98)!=0)
                return static_cast<int>(*reinterpret_cast<const unsigned*>(weapons+0x9c));
        }
    }
    return static_cast<int>(GetWeaponMask(h));
}
long Vrv185GetLockstepTurn() {
    auto* image=Image();
    if(!image) return -1;
    auto* clock=*reinterpret_cast<const unsigned char* const*>(image+0x4c8e18);
    return clock?*reinterpret_cast<const long*>(clock+0x64):-1;
}
bool Vrv185IsDeploying(Handle h) {
    const auto* object=Object(h);
    return Craft(object) && *reinterpret_cast<const int*>(object+0x590)==1;
}
bool Vrv185IsUnDeploying(Handle h) {
    const auto* object=Object(h);
    return Craft(object) && *reinterpret_cast<const int*>(object+0x590)==3;
}
// GetVelocity and GetOmega read 0 for an object in ObjectKilled or DeleteObject:
// both refuse object flag 0x400 (docs/engine/OBJECT-MOTION.md), as GetPosition
// does. The fields are still the craft's (T-669: every wreck read "craft 0.0 m/s").
// The world's gravity, as the export SetGravity (0xd3654) stores it: the map's
// [World] Gravity, 12.5 by default. Ordnance that arcs falls by it (T-668).
float Vrv185GetGravity() {
    const auto* image=Image();
    if(!image) return 12.5f;
    static const unsigned char* verifiedGravity=nullptr;
    if(verifiedGravity!=image) {
        if(!vrv::messages::Readable(image+0x465ce8,sizeof(float))) return 12.5f;
        verifiedGravity=image;
    }
    const float gravity=*reinterpret_cast<const float*>(image+0x465ce8);
    return (gravity>0.0f && gravity<=1000.0f)?gravity:12.5f;
}
bool Vrv185GetDyingMotion(Handle h,Vector& velocity,Vector& omega) {
    const auto* object=Object(h);
    if(reinterpret_cast<std::uintptr_t>(object)<0x10000u) return false;
    velocity=*reinterpret_cast<const Vector*>(object+0x320);
    omega=*reinterpret_cast<const Vector*>(object+0x32c);
    return true;
}
#ifdef VRV_TEST_HOOKS
void Vrv185TestSnipe(Handle victim,Handle shooter) {
    auto* object=Object(victim);
    if(Craft(object)) reinterpret_cast<void (__thiscall*)(void*,Handle,bool)>(Image()+0x1400f9)(object,shooter,false);
}
#endif
// The native morph uses +0xa20 on tracked recyclers and +0x950 on hover
// recyclers. At the start of deployment each class composes this heading
// with Rotate Buildings (tracked 0x1489d0, hover 0x0be920).
bool Vrv185SetDeployQuarter(Handle h,int quarter) {
    auto* object=Object(h);
    auto* image=Image();
    if(!object || !image || quarter<0 || quarter>3) return false;
    const auto* table=*reinterpret_cast<const void* const* const*>(object);
    const bool tracked=table==reinterpret_cast<const void* const*>(image+0x3c3b48);
    const bool hover=table==reinterpret_cast<const void* const*>(image+0x3abba4);
    if(!tracked && !hover) return false;
    const unsigned poseOffset=tracked?0xa20:0x950;
    auto* rows=reinterpret_cast<float*>(object+poseOffset);
    if(!vrv::messages::Readable(rows,sizeof(Matrix))) return false;
    const auto same=[](float a,float b) {return std::fabs(a-b)<1e-3f;};
    const bool upright=same(rows[1],0) && same(rows[4],0) && same(rows[5],1) && same(rows[6],0) && same(rows[9],0);
    const bool quarterTurn=(same(std::fabs(rows[8]),1) && same(rows[10],0)) || (same(rows[8],0) && same(std::fabs(rows[10]),1));
    if(!upright || !quarterTurn || !same(rows[0],rows[10]) || !same(rows[2],-rows[8])) return false;
    const auto* building=*reinterpret_cast<const unsigned char* const*>(object+poseOffset-0x14);
    if(vrv::messages::Readable(building,0x6e)) {
        const auto* name=reinterpret_cast<const char*>(building+0x68);
        // The stock ISDF and Scion recycler meshes point hp_vehicle down
        // their local -Z axis. Face that exit toward the terrain centre.
        if(!_strnicmp(name,"ibrecy",6) || !_strnicmp(name,"fbrecy",6)) quarter=(quarter+2)%4;
    }
    const auto* team=*reinterpret_cast<const signed char* const*>(object+0x49c);
    if(vrv::messages::Readable(team,0x1e) && team[0x1d]>0)
        quarter=(quarter+4-(team[0x1d]%4))%4;
    static const float kSin[4]={0,1,0,-1},kCos[4]={1,0,-1,0};
    rows[0]=kCos[quarter];rows[2]=-kSin[quarter];
    rows[8]=kSin[quarter];rows[10]=kCos[quarter];
    return true;
}
void Vrv185SetSelected(Handle h,bool selected) {
    auto* object=Object(h);auto* image=Image();
    if(!object || !image) return;
    using Set=void (__thiscall*)(void*,bool);
    reinterpret_cast<Set>(image+0x15694b)(object,selected);
}
bool Vrv185IsObjectiveOn(Handle h,int team) {
    const auto* object=team>=0 && team<MAX_TEAMS?Object(h):nullptr;
    return object && (*reinterpret_cast<const unsigned short*>(object+0x4a8)&(1U<<team))!=0;
}
namespace {
void Objective(Handle h,int team,bool on) {
    if(team<0 || team>=MAX_TEAMS) return;
    auto* object=Object(h);auto* image=Image();
    if(!object || !image) return;
    const unsigned bit=1U<<team,mask=*reinterpret_cast<const unsigned short*>(object+0x4a8);
    using Set=void (__thiscall*)(void*,unsigned);
    reinterpret_cast<Set>(image+0x155399)(object,on?mask|bit:mask&~bit);
}
}
void Vrv185SetObjectiveOn(Handle h,int team) {Objective(h,team,true);}
void Vrv185SetObjectiveOff(Handle h,int team) {Objective(h,team,false);}
bool Vrv185IsVisibleTo(Handle h,int team) {
    const auto* object=team>=0 && team<MAX_TEAMS?Object(h):nullptr;
    return object && (*reinterpret_cast<const unsigned short*>(object+0x4a0)&(1U<<team))!=0;
}
void Vrv185SetVisibleTo(Handle h,int team,bool on) {
    auto* object=team>=0 && team<MAX_TEAMS?Object(h):nullptr;
    if(!object) return;
    const unsigned bit=1U<<team;
    for(unsigned at:{0x4a0U,0x4a2U}) {
        auto* mask=reinterpret_cast<unsigned short*>(object+at);
        *mask=static_cast<unsigned short>(on?*mask|bit:*mask&~bit);
    }
}
bool Vrv185IFaceIsActive(ConstName name) {return UiFlag(name,0x10);}
bool Vrv185IFaceIsVisible(ConstName name) {return UiFlag(name,0x20);}
float Vrv185SetAnimationFrame(Handle h,ConstName,int frame) {
    auto* object=Object(h);
    if(!object || frame<0) return 0;
    const auto* animation=*reinterpret_cast<const unsigned char* const*>(object+0x250);
    if(!animation) return 0;
    const float count=*reinterpret_cast<const float*>(animation+0x24);
    if(!std::isfinite(count) || count<frame) return 0;
    *reinterpret_cast<float*>(object+0x284)=static_cast<float>(frame);
    return count;
}
bool Vrv185SetPathPoint(ConstName name,int index,float x,float z) {
    auto* path=Path(name);
    if(!path || index<0 || index>=*reinterpret_cast<const int*>(path+8) ||
        !std::isfinite(x) || !std::isfinite(z)) return false;
    auto* coordinates=*reinterpret_cast<float**>(path+12);
    coordinates[2*index]=x;coordinates[2*index+1]=z;
    return true;
}
int Vrv185AddPathPoint(ConstName name,float x,float z) {
    auto* path=Path(name);auto* image=Image();
    if(!path || !image || !std::isfinite(x) || !std::isfinite(z)) return -1;
    const int size=*reinterpret_cast<const int*>(path+8);
    if(size<0 || size>=65535) return -1;
    using Resize=void (__thiscall*)(void*,int);
    reinterpret_cast<Resize>(image+0xa0d93)(path,size+1);
    return Vrv185SetPathPoint(name,size,x,z)?size+1:-1;
}
bool Vrv185ResizePath(ConstName name,int size) {
    auto* path=Path(name);auto* image=Image();
    if(!path || !image || size<0 || size>65535) return false;
    // Same engine-owned allocator as AddPathPoint; zero points are valid for
    // an unfinished native path and must survive an undo transaction.
    using Resize=void (__thiscall*)(void*,int);
    reinterpret_cast<Resize>(image+0xa0d93)(path,size);
    return *reinterpret_cast<const int*>(path+8)==size;
}
bool Vrv185CreatePath(ConstName name,float x,float z) {
    auto* image=Image();
    if(!image || !name || !*name || std::strlen(name)>127 || Path(name) ||
       !std::isfinite(x) || !std::isfinite(z)) return false;
    // The engine owns both the allocation and the registered AiPath. A host
    // CRT allocation would be freed by a different heap at mission teardown.
    using Allocate=void* (__cdecl*)(size_t);
    auto* memory=reinterpret_cast<Allocate>(image+0x72e9b)(24);
    if(!memory) return false;
    std::memset(memory,0,24);
    using Construct=void* (__thiscall*)(void*,const char*,int);
    reinterpret_cast<Construct>(image+0xa12fd)(memory,name,1);
    return Vrv185SetPathPoint(name,0,x,z);
}
bool Vrv185RemovePathPoint(ConstName name,int index) {
    auto* path=Path(name);auto* image=Image();
    if(!path || !image || index<0) return false;
    const int size=*reinterpret_cast<const int*>(path+8);
    if(index>=size || size<=1) return false;
    auto* coordinates=*reinterpret_cast<float**>(path+12);
    if(!coordinates) return false;
    for(int i=index; i<size-1; ++i) {
        coordinates[2*i]=coordinates[2*(i+1)];
        coordinates[2*i+1]=coordinates[2*(i+1)+1];
    }
    using Resize=void (__thiscall*)(void*,int);
    reinterpret_cast<Resize>(image+0xa0d93)(path,size-1);
    return true;
}
bool Vrv185DeletePath(ConstName name) {
    auto* path=Path(name);
    if(!path) return false;
    using FreeAiPathFn=void (__cdecl*)(void*);
    static FreeAiPathFn release=nullptr;
    if(!release) {
        release=reinterpret_cast<FreeAiPathFn>(GetProcAddress(GetModuleHandleW(nullptr),"?FreeAiPath@@YAXPAVAiPath@@@Z"));
    }
    if(release) {
        release(path);
        return true;
    }
    return false;
}
unsigned char* Vrv185GetPath(ConstName name) {
    auto* image=Image();
    if(!image || !name || !*name) return nullptr;
    using Find=unsigned char* (__fastcall*)(const char*);
    return reinterpret_cast<Find>(image+0xa0d22)(name);
}
void Vrv185BuildExplosion(ConstName name,const Vector& position,Handle owner) {
    Matrix pose;
    std::memset(&pose,0,sizeof(pose));
    pose.right.x=pose.up.y=pose.front.z=1;pose.posit=position;
    Vrv185BuildExplosion(name,pose,owner);
}
void Vrv185BuildExplosion(ConstName name,const Matrix& pose,Handle owner) {
    auto* image=Image();
    if(!image || !name || !*name) return;
    using Find=void* (__fastcall*)(const char*);
    auto* kind=reinterpret_cast<Find>(image+0x238a36)(name);
    if(!kind) return;
    using Build=void* (__thiscall*)(void*,const Matrix&,void*,void*);
    reinterpret_cast<Build>(image+0x238dd1)(kind,pose,Object(owner),nullptr);
}
void Vrv185BuildExplosion(ConstName name,Handle at,Handle owner) {
    if(!at || !IsAround(at)) return;
    Vector position;GetPosition(at,position);
    Vrv185BuildExplosion(name,position,owner);
}
DLLAudioHandle Vrv185StartAudio2D(ConstName name,float volume,float pan,float rate,
    bool loop,bool music,bool voice,bool effects) {
    auto* image=Image();
    if(!image || !name || !*name) return 0;
    // The public engine already has these categories internally. Its exported
    // wrapper exposes two flags; retain the native seven-stack-argument ABI,
    // ECX/EDX name and CRC, and XMM3 pan when exposing all four flags in VRV.
    const auto create=reinterpret_cast<std::uintptr_t>(image+0xf3426);
    const unsigned long crc=CalcCRC(name);
    const int looping=loop?1:0,isMusic=music?1:0,isVoice=voice?1:0,isEffects=effects?1:0;
    float duration=0;DLLAudioHandle handle=0;
    __asm {
        lea eax,handle
        push eax
        push isEffects
        push isVoice
        push isMusic
        push looping
        lea eax,duration
        push eax
        push rate
        movss xmm3,pan
        mov ecx,name
        mov edx,crc
        call create
        add esp,28
    }
    if(handle && std::isfinite(volume) && volume>=0) SetVolume(handle,volume,true);
    return handle;
}
#if defined(VRV_TEST_HOOKS)
#undef VehicleControls
namespace {
int probeDamageCalls=0;
void DLLAPI ProbeDamage(int,Handle,const char*,DAMAGE& value) {
    ++probeDamageCalls;value.value=50;
}
}
void Vrv185RunApiProbe() {
    int checks=0,failures=0;
    const auto check=[&](bool ok,const char* label) {
        ++checks;if(!ok) ++failures;
        VrvLog("TEST public185: %s %s",ok?"PASS":"FAIL",label);
    };
    check(Image()!=nullptr,"reviewed native API signatures");
    const float minX=Vrv185GetTerrainMinX(),maxX=Vrv185GetTerrainMaxX();
    const float minZ=Vrv185GetTerrainMinZ(),maxZ=Vrv185GetTerrainMaxZ();
    check(std::isfinite(minX) && std::isfinite(maxX) && minX<maxX &&
          std::isfinite(minZ) && std::isfinite(maxZ) && minZ<maxZ,"finite ordered terrain bounds");
    const char* path="vrv185_api_probe";
    check(Vrv185CreatePath(path,11,22),"engine-owned path construction");
    check(Vrv185AddPathPoint(path,33,44)==2,"engine path resize");
    check(Vrv185SetPathPoint(path,0,55,66),"path point update");
    size_t count=2;float points[4]={};
    check(GetPathPoints(path,count,points) && count==2 && points[0]==55 && points[1]==66 &&
          points[2]==33 && points[3]==44,"path coordinates verified through public SDK reader");
    check(Vrv185RemovePathPoint(path,1),"path point removal");
    check(Vrv185ResizePath(path,0),"unfinished zero-point path resize");
    check(Vrv185AddPathPoint(path,77,88)==1,"restore point after zero-point resize");
    check(Vrv185DeletePath(path),"path deletion");
    const int team=GetLocalPlayerTeamNumber();
    Vector at=GetPosition(GetPlayerHandle(team));at.x+=30;at.y=TerrainFindFloor(at.x,at.z)+2;
    const Handle actor=BuildObject("ivscout",team,at);
    check(actor && IsAround(actor),"isolated probe craft created");
    if(actor && IsAround(actor)) {
        Vrv185SetSelected(actor,true);check(IsSelected(actor),"selection verified through native SDK reader");
        Vrv185SetSelected(actor,false);check(!IsSelected(actor),"native deselection");
        VehicleControls controls={};controls.braccel=0.25f;controls.steer=-0.125f;
        controls.pitch=0.375f;controls.strafe=-0.5f;
        SetControls(actor,controls);
        const auto read=Vrv185GetControls(actor);
        check(read.braccel==controls.braccel && read.steer==controls.steer &&
              read.pitch==controls.pitch && read.strafe==controls.strafe,"controls agree with native SDK setter");
        Vrv185SetObjectiveOn(actor,team);
        check(Vrv185IsObjectiveOn(actor,team),"team objective enabled");
        Vrv185SetObjectiveOff(actor,team);
        check(!Vrv185IsObjectiveOn(actor,team),"team objective disabled");
        Vrv185SetVisibleTo(actor,team,true);
        check(Vrv185IsVisibleTo(actor,team),"team visibility enabled");
        Vrv185SetVisibleTo(actor,team,false);
        check(!Vrv185IsVisibleTo(actor,team),"team visibility disabled");
        const long before=GetCurHealth(actor);const auto previous=preDamage;
        probeDamageCalls=0;preDamage=ProbeDamage;
        Vrv185Damage(actor,100L);
        preDamage=previous;
        const long after=GetCurHealth(actor);
        VrvLog("TEST public185: damage before=%ld after=%ld callbacks=%d",before,after,probeDamageCalls);
        check(probeDamageCalls==1 && before-after==50,"native combat boundary applies callback damage before hull");
        Vrv185BuildExplosion("vrv_shieldglint",at,actor);
        check(IsAround(actor),"native explosion construction returned safely");
        RemoveObject(actor);
    }
    const auto audio=Vrv185StartAudio2D("jet_isdf.wav",0.01f,0.0f,22050,false,false,false,true);
    check(audio!=0,"native categorized audio returns a live handle");
    if(audio) StopAudio(audio);
    VrvLog("TEST public185 RESULT: %d checks, %d failures",checks,failures);
}
#endif
#endif
