#pragma once
// The editor's brush overlay (EditorPreviewHost.cpp): the stock drawing lifts
// the green preview 0.1 m above the ground, which is below the depth buffer's
// precision from a high camera, so the brush seems to disappear (T-725).
// Keep the lift proportional to the camera height: 1 % of the distance is a
// constant angle on screen and stays above the precision at every zoom.

namespace vrv { namespace editorpreview {

inline float Lift(float cameraHeight)
{
	const float stock = 0.1f;
	if(!(cameraHeight > 0.0f)) return stock; // also NaN
	float lift = cameraHeight * 0.01f;
	if(lift < stock) lift = stock;
	if(lift > 100.0f) lift = 100.0f;
	return lift;
}

} }
