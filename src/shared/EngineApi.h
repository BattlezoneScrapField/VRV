#pragma once

// Forced include for builds using the public 2.0.185 SDK. Keep the installed
// SDK intact: the extended calls belong to VRV, not to battlezone2.exe's IAT.
#include <ScriptUtils.h>

#if defined(VRV_PUBLIC_185)
enum DAMAGE_TYPE : unsigned char {
    DAMAGE_TYPE_UNKNOWN, DAMAGE_TYPE_ORDNANCE, DAMAGE_TYPE_EXPLOSION,
    DAMAGE_TYPE_COLLISION, DAMAGE_TYPE_WATER, DAMAGE_TYPE_UNDERWATER,
    DAMAGE_TYPE_SCRIPT, DAMAGE_TYPE_LAST
};
struct DAMAGE {
    int owner=0,source=0;
    float base=0,armor=0,shield=0,value=0;
    DAMAGE_TYPE damageType=DAMAGE_TYPE_UNKNOWN;
    bool m_SelfDamage=false,m_FriendlyFireDamage=false;
};
struct VrvVehicleControls {
    float braccel=0,steer=0,pitch=0,strafe=0;
    char jump=0,deploy=0,eject=0,abandon=0,fire=0,next=0,prev=0,special=0;
};
using PreDamageCallback=void (DLLAPI *)(int,Handle,const char*,DAMAGE&);
using PostBulletInitCallback=void (DLLAPI *)(Handle,const Matrix&,const Vector&,int,float,const char*);
// A new round: true sends it off at the velocity in the last argument (T-668).
using BulletAimCallback=bool (*)(Handle,const Vector&,const Vector&,const char*,Vector&);
using PostPickupPowerupCallback=void (DLLAPI *)(int,Handle,Handle);
using ChatMessageSentCallback=void (DLLAPI *)(int,long,const char*);
// Use the public SDK's five-axis controls structure before VehicleControls
// is aliased to the larger compatibility structure below.
inline void Vrv185HoldFire(Handle h) {::VehicleControls controls={};::SetControls(h,controls,1UL<<8);}
// CTRL_PITCH only: the AI keeps steering and throttle.
inline void Vrv185SetPitch(Handle h,float pitch) {::VehicleControls controls={};controls.pitch=pitch;::SetControls(h,controls,1UL<<2);}
// CTRL_DEPLOY only, one turn: the player's Deploy key, the rest stays theirs.
inline void Vrv185PressDeploy(Handle h) {::VehicleControls controls={};controls.deploy=1;::SetControls(h,controls,1UL<<5);}

void Vrv185Damage(Handle,long);
void Vrv185Damage(Handle,Handle,long);
void Vrv185DamageF(Handle,float);
void Vrv185SelfDamage(Handle,float);
void Vrv185RemoveObject(Handle,const char*,int);
inline void Vrv185NativeRemoveObject(Handle h) {::RemoveObject(h);}
inline void Vrv185NativeDamage(Handle h,long amount) {::Damage(h,amount);}
inline void Vrv185NativeDamage(Handle h,Handle owner,long amount) {::Damage(h,owner,amount);}
inline void Vrv185NativeDamageF(Handle h,float amount) {::DamageF(h,amount);}
inline void Vrv185NativeSelfDamage(Handle h,float amount) {::SelfDamage(h,amount);}

VrvVehicleControls Vrv185GetControls(Handle);
int Vrv185GetSelectedWeaponMask(Handle);
long Vrv185GetLockstepTurn();
float Vrv185GetTerrainMinX();
float Vrv185GetTerrainMaxX();
float Vrv185GetTerrainMinZ();
float Vrv185GetTerrainMaxZ();
bool Vrv185IsDeploying(Handle);
bool Vrv185IsUnDeploying(Handle);
// The quarter turn (0 = +z, 1 = +x, 2 = -z, 3 = -x) a recycler vehicle will
// deploy facing, before its team's Rotate Buildings; false leaves it as is.
bool Vrv185SetDeployQuarter(Handle,int);
#ifdef VRV_TEST_HOOKS
void Vrv185TestSnipe(Handle victim,Handle shooter);
#endif
bool Vrv185GetDyingMotion(Handle,Vector&,Vector&);
float Vrv185GetGravity();
void Vrv185SetSelected(Handle,bool);
bool Vrv185IsObjectiveOn(Handle,int);
void Vrv185SetObjectiveOn(Handle,int);
void Vrv185SetObjectiveOff(Handle,int);
inline void Vrv185SetObjectiveOn(Handle h) {::SetObjectiveOn(h);}
inline void Vrv185SetObjectiveOff(Handle h) {::SetObjectiveOff(h);}
bool Vrv185IsVisibleTo(Handle,int);
void Vrv185SetVisibleTo(Handle,int,bool);
bool Vrv185IFaceIsActive(ConstName);
bool Vrv185IFaceIsVisible(ConstName);
float Vrv185SetAnimationFrame(Handle,ConstName,int=0);
bool Vrv185CreatePath(ConstName,float,float);
bool Vrv185SetPathPoint(ConstName,int,float,float);
int Vrv185AddPathPoint(ConstName,float,float);
bool Vrv185ResizePath(ConstName,int);
bool Vrv185RemovePathPoint(ConstName,int);
bool Vrv185DeletePath(ConstName);
unsigned char* Vrv185GetPath(ConstName);
void Vrv185BuildExplosion(ConstName,const Vector&,Handle=0);
void Vrv185BuildExplosion(ConstName,const Matrix&,Handle=0);
void Vrv185BuildExplosion(ConstName,Handle,Handle=0);
DLLAudioHandle Vrv185StartAudio2D(ConstName,float,float,float,bool=false,bool=false,bool=false,bool=false);
void Vrv185SetPreDamageCallback(PreDamageCallback);
void Vrv185SetPostBulletInitCallback(PostBulletInitCallback);
void Vrv185SetBulletAimCallback(BulletAimCallback);
void Vrv185SetPostPickupPowerupCallback(PostPickupPowerupCallback);
void Vrv185SetChatMessageSentCallback(ChatMessageSentCallback);
// Native185 skips mission ObjectKilled for craft without a pilot.
using VrvUnpilotedDeathCallback=void (*)(Handle,Handle);
void Vrv185SetUnpilotedDeathCallback(VrvUnpilotedDeathCallback);
using VrvRagdollDeathCallback=void (*)(Handle,Handle,const unsigned char*);
void Vrv185SetRagdollDeathCallback(VrvRagdollDeathCallback);
bool Vrv185GetEntityOdf(Handle,char*,size_t);
// Local presentation: physical pixels from the native main-reticle draw.
using VrvReticleDrawCallback=void (__cdecl*)();
void Vrv185SetReticleDrawCallback(VrvReticleDrawCallback);
void Vrv185AddReticleDrawCallback(VrvReticleDrawCallback);
void Vrv185RemoveReticleDrawCallback(VrvReticleDrawCallback);
bool Vrv185GetReticleScreenPosition(float&,float&);
bool Vrv185IFaceSetPosition(ConstName,int,int);
bool Vrv185PlaceSatelliteButton();
bool Vrv185GetHudViewport(int& left,int& top,int& right,int& bottom);

namespace vrv { namespace engine185 {
bool Install();
bool Remove();
} }
#if defined(VRV_TEST_HOOKS)
void Vrv185RunApiProbe();
#endif

#define VehicleControls VrvVehicleControls
#define Damage Vrv185Damage
#define DamageF Vrv185DamageF
#define SelfDamage Vrv185SelfDamage
#define RemoveObject(h) Vrv185RemoveObject((h),__FILE__,__LINE__)
#define GetControls Vrv185GetControls
#define GetLockstepTurn Vrv185GetLockstepTurn
#define GetTerrainMinX Vrv185GetTerrainMinX
#define GetTerrainMaxX Vrv185GetTerrainMaxX
#define GetTerrainMinZ Vrv185GetTerrainMinZ
#define GetTerrainMaxZ Vrv185GetTerrainMaxZ
#define IsDeploying Vrv185IsDeploying
#define IsUnDeploying Vrv185IsUnDeploying
#define SetSelected Vrv185SetSelected
#define IsObjectiveOn Vrv185IsObjectiveOn
#define SetObjectiveOn Vrv185SetObjectiveOn
#define SetObjectiveOff Vrv185SetObjectiveOff
#define IsVisibleTo Vrv185IsVisibleTo
#define SetVisibleTo Vrv185SetVisibleTo
#define IFace_IsActive Vrv185IFaceIsActive
#define IFace_IsVisible Vrv185IFaceIsVisible
#define SetAnimationFrame Vrv185SetAnimationFrame
#define CreatePath Vrv185CreatePath
#define SetPathPoint Vrv185SetPathPoint
#define AddPathPoint Vrv185AddPathPoint
#define RemovePathPoint Vrv185RemovePathPoint
#define DeletePath Vrv185DeletePath
#define Path Vrv185GetPath
#define BuildExplosion Vrv185BuildExplosion
#define StartAudio2D2 Vrv185StartAudio2D
#define SetPreDamageCallback Vrv185SetPreDamageCallback
#define SetPostBulletInitCallback Vrv185SetPostBulletInitCallback
#define SetPostPickupPowerupCallback Vrv185SetPostPickupPowerupCallback
#define SetChatMessageSentCallback Vrv185SetChatMessageSentCallback
#endif
