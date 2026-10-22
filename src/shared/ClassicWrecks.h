#ifndef VRV_CLASSIC_WRECKS_H__
#define VRV_CLASSIC_WRECKS_H__

#include <ScriptUtils.h>
#include "WreckBox.h"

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
// velocity, a small kick up and a spin (lockstep random numbers, world 0 only).
void SpawnClassicWreck(Handle Dead);

// The kinds of everything in the world before VRV's runtime files are
// mounted (WorkshopBootstrap; a saved game's objects are there, Load builds
// the mission): the game made their classes from the files it had then, its
// crash model on, and keeps them. Such a craft keeps the game's own death in
// a local game, no wreck beside its crash model (the owner's shots,
// 2026-10-22: a scout of the save twice, a tank not in it once). Network
// games build the wreck anyway, the same on every machine.
void NoteKindsBeforeMount(void);

// Every hit on a craft's hull (the PreDamage callback, every mission, after
// the mission's own: Damage is what the hull takes): the lockstep world
// keeps the last one, how hard and where it struck (the side facing Source,
// else Owner), and the craft's wreck may split by its killing blow
// (WreckSplit.h).
void NoteWreckBlow(int World, Handle Victim, Handle Owner, Handle Source, float Damage);

// A craft's hull box from its mesh's bounds (its ODF name, cached): the
// wrecks' contact box, and where a shield's glints go (UnitOrders).
const vrv::wreck::Box &ClassicWreckBox(const char *cfg);

// A wreck that is gone (its end, from the exported DeleteObject): far from
// the camera its explosion is heard later as a soft distant rumble.
void NoteClassicWreckGone(Handle h);

// Apply gravity and box contact impulses to every wreck, including loaded
// objects, and play distant rumbles that have arrived. The first three
// wrecks report their motion twice a second.
void UpdateClassicWrecks(void);

#endif
