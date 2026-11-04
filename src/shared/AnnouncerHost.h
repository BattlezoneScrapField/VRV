#pragma once
#include "Announcer.h"
#include "HudTuner.h"
namespace vrv { namespace announcer {
void Begin();
void Release();
void Update();
void ObserveKill(int victim,int killer,bool sniped=false);
void ObserveBail(int victim);
void ObserveResult(bool won);
void ObjectAdded(int handle);
void ObjectRemoved(int handle);
void PlayerAdded(unsigned long id,int team);
void PlayerRemoved(unsigned long id);
void ResetSession();
void Open();
std::string PanelConfig();
bool Shown();
void Hide();
void Keyboard(const hudtune::Keys &keys);
void Click(int x,int y,int width,int height);
} }
