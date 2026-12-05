#pragma once
#include "HudTuner.h"
#include "VideoFrameTypes.h"
namespace vrv { namespace video {
void Install();
void ArmPerformance();
void End();
void Update();
void Open(float hudScale=1);
bool Shown();
bool FreeCameraActive();
frames::DepthSettings CaptureDepthSettings();
// The craft a Camera Pod was entered from. A save must store that craft, never
// the runtime pod: a pod is created by this DLL and cannot be loaded back.
int CameraPodReturnCraft();
void Hide();
void Click(int,int,int,int);
void Keyboard(const hudtune::Keys&);
bool HudAllows(int group);
} }
