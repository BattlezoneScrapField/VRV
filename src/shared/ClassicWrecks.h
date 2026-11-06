#ifndef VRV_CLASSIC_WRECKS_H__
#define VRV_CLASSIC_WRECKS_H__

#include <ScriptUtils.h>
#include "WreckBox.h"
#include <map>
#include <string>

// Rebuild timing/gravity from the current mission; no trajectory state needs
// saving. Deathmatch routes its custom world gravity through the same helper.
void InitClassicWrecks(void);
void SetWorldAndWreckGravity(float Gravity);

// Classic Battlezone II wrecks: a hover craft that dies leaves its wreck,
// which tumbles, bounces and rolls over the ground for a few seconds before
// it explodes. The engine's own crash model explodes where it first touches
// the ground ([ExplosionClass] ChunkExplodeHeight), so the runtime
// projection turns it off (UseVehicleCrashOnDeath = false) for each hover
// craft it makes a wreck for: vrv_wreck_<odf>, a powerup with the craft's
// model, no lift and no upright tracking, that nobody can pick up and that
// explodes at the end of its lifespan (RuntimeFx.h ProjectWrecks). The
// craft's ODF names its wreck ([VrvWreck] odf); a craft without the line
// dies as the game makes it. Here the
// dead craft's wreck is built in its place, thrown with the craft's own
// velocity and turn, a small kick up, a spin (lockstep random numbers, world 0
// only) and a push away from its killer, when it has one (T-669).
void SpawnClassicWreck(Handle Dead, Handle Killer = 0);
// Track newly created wrecks without scanning the whole world each turn.
void NoteClassicWreckAdded(Handle h);
// Native crash decision: craft with an existing custom wreck when nativeWreckCrash or MPI owns it.
bool ClassicWreckReplacesCrash(Handle Dead);
void SetClassicWreckCrashOwned(bool Owned);

// The kinds of everything in the world before VRV's runtime files are
// mounted (WorkshopBootstrap; a saved game's objects are there, Load builds
// the mission): the game made their classes from the files it had then, its
// crash model on, and keeps them. Such a craft keeps the game's own death in
// a local game, no wreck beside its crash model (the owner's shots,
// 2026-10-22: a scout of the save twice, a tank not in it once). Network
// games build the wreck anyway, the same on every machine; a guarded native
// crash decision prevents the cached class from adding a stock hull beside it.
void NoteKindsBeforeMount(void);

// A craft's hull box from its mesh's bounds (its ODF name, cached): the
// wrecks' contact box, and where a shield's glints go (UnitOrders).
const vrv::wreck::Box &ClassicWreckBox(const char *cfg);

// An object that is gone (from the exported DeleteObject): a wreck's end
// and a destroyed building send out their explosion's sound wave.
void NoteClassicWreckGone(Handle h);
// The explosion of h, now (a killed craft from the exported ObjectKilled):
// its sound wave reaches the camera at the speed of sound (ExplosionWave.h).
void NoteExplosionWave(Handle h);
// The runtime projection's copy of the installed classic destruction sound
// (ExplosionWave.h PassageWav, T-519), added to Files under its own name when
// Read (an installed file's bytes, empty for none) finds it as plain PCM.
bool ProjectClassicPassage(std::map<std::string, std::string> &Files, std::string (*Read)(const std::string &));
void SetExplosionWaveTuning(float Volume, float Pitch, float Shift, float Wah, float Reflection, float Speed = 1.0f);

// Apply gravity and box contact impulses to every wreck, including loaded
// objects, and play the explosion waves that have arrived. The first three
// wrecks report their motion twice a second.
void UpdateClassicWrecks(void);
// Predict the existing hulls with current-world handles; never spawn, remove,
// consume random input, change the authoritative registry or play audio.
void UpdatePredictedClassicWrecks(void);

#endif
