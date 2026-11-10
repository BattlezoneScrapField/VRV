// The keyboard in the game's menus (T-680): the arrows and Enter work on every
// page the mouse works on, through the engine's own control tree. A gold frame
// marks the control the keys are on. See docs/CONTROLS.md, "Menu keys".
#pragma once
#include <windows.h>

namespace vrv { namespace menukeys {

// Once per process. Patches two calls in the exe; another build of the game
// only loses the keys. logPath is where the keys say what they found.
bool Install(HMODULE exe, const wchar_t *logPath);
// Reuse the verified UI paint boundary for the shell's colour swatches.
void SetPreviewPaint(void (*paint)());
bool PreviewVisible();
void PaintPreview(int row, unsigned foreground, unsigned background);

} }
