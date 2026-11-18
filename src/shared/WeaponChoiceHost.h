#pragma once
// Engine side of WeaponChoice.h (T-648): once a second, in the lockstep
// world, every computer-driven craft gets the weapon mask that suits its
// current target. CpuDirector::Execute calls it.
#include <ScriptUtils.h>

namespace vrv { namespace weaponchoice {

// The hardpoints a craft may fire at most (bit 0 = hardpoint 1), on top of
// its ODF weaponMask: AiDispatch::WeaponCap gives a computer team's
// difficulty, everyone else gets all five.
typedef int (*CapFn)(void *Context, Handle h);

void Update(CapFn Cap, void *Context);
void GateMines(CapFn Cap, void *Context);

// Every turn: the craft whose target stands lob their mortar (WantLob), all
// together at kLOB_CYCLE of the director's turn count, so nothing is kept.
void Lob(int Turn, int TPS, CapFn Cap, void *Context);

// A new round (EngineApi's BulletEvent, in every world): true and `aimed` when it
// is the mortar round of a computer-driven craft that has an enemy to land on.
bool AimRound(Handle Shooter, const Vector &From, const Vector &Velocity, const char *Odf, Vector &Aimed);

// T-335: the first hardpoint of h in `allowed` that lays combat mines, with
// the mines' spacing and ammo cost; false when it has none.
bool MineSlot(Handle h, int allowed, int &slot, float &spacing, float &cost);
// The spacing of the combat mine h is, 0 for anything else.
float MineSpacingOf(Handle h);

} } // namespace vrv::weaponchoice
