#ifndef VRV_CLASSIC_WRECKS_H__
#define VRV_CLASSIC_WRECKS_H__

#include <ScriptUtils.h>

// Classic Battlezone II wrecks: a hover craft that dies leaves its wreck,
// which tumbles, bounces and rolls over the ground for a few seconds before
// it explodes. The engine's own crash model explodes where it first touches
// the ground ([ExplosionClass] ChunkExplodeHeight), so the runtime
// projection turns it off (UseVehicleCrashOnDeath = false) for each hover
// craft it makes a wreck for: vrv_wreck_<odf>, a powerup with the craft's
// model, no lift and no upright tracking, that nobody can pick up and that
// explodes at the end of its lifespan (RuntimeFx.h ProjectWrecks). Here the
// dead craft's wreck is built in its place, thrown with the craft's own
// velocity, a kick up and a spin (the lockstep random numbers, world 0 only).
void SpawnClassicWreck(Handle Dead);

// The first wrecks of a mission report their height above the ground, speed
// and spin to VRV.log twice a second, to show how they bounce and roll.
void UpdateClassicWrecks(void);

#endif
