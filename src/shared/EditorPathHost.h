#pragma once
// ============================================================================
// VRV 3D PATH EDITOR HOST: Editor integration, 3D overlay callback, and UI
// ============================================================================

namespace vrv { namespace editorpath {

// Called from UnitOrders::UpdateUiTimer() each frame
void Update(bool editing);

// Called when mission ends or editor exits
void Shutdown();

} } // namespace vrv::editorpath
