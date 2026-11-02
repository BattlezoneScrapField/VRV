#pragma once
#include "DamageDirection.h"
namespace vrv { namespace damagedirection {
void Begin();
void SetSettings(const Settings& settings);
const Settings& CurrentSettings();
void Release();
void Update();
// Called after native/mission damage policy, before shields consume damage.
// Presentation only; prediction worlds and other players are ignored.
void ObserveDamage(int world,int victim,int owner,int source,float amount);
bool ReplacesNativeFlash();
} }
