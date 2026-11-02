#pragma once
#include <string>
#include "HudTuner.h"
namespace vrv { namespace killfeed {
void Begin();void Release();void Update();void Open();void Hide();bool Shown();
void Keyboard(const hudtune::Keys&);void Click(int x,int y,int width,int height);
std::string PanelConfig();
} }
