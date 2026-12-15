// The green brush overlay's lift in the running editor (EditorPreview.h,
// T-725). The engine's height, colour and texture overlays all use the float
// at RVA 0x41d15c as the height above the terrain (Ghidra 0x11fd15c, base
// 0xde0000; the three draw bodies 0x10557e, 0x109158, 0x10d716 share it).
// At a high camera the stock 0.1 m falls below the depth buffer's precision
// and the brush disappears, so the value follows the camera height.
//
// Its own TU: ScriptUtils.h must come before Windows.h for the SDK's macros.
#include <ScriptUtils.h>
#include <cmath>
#include <cstring>
#include "EditorPreview.h"
#include "EditorPreviewHost.h"
#include "EngineMessages.h"
#include "EngineLodGate.h"
#include "VrvLog.h"

namespace vrv { namespace editorpreview {

namespace {

// Ghidra virtual address 0x11fd15c minus the port's image base 0xde0000.
constexpr DWORD kLiftRva = 0x41d15c;
constexpr float kStockLift = 0.1f;

bool changed = false;
bool buried = false;
float written = kStockLift;
constexpr float kBuriedLift = -1000.0f;

// The editor's own draw reads this datum every frame. It lives in read-only
// data; the persistent protector keeps the original page protection and holds
// a refused restore for the next frame (T-1109 D1/D3).
vrv::lodgate::Protector liftWriter;

bool Put(unsigned char *image, float value)
{
	if(!image || !vrv::messages::Readable(image + kLiftRva, sizeof(value))) return false;
	return liftWriter.Write(image + kLiftRva, &value, sizeof(value), PAGE_READWRITE, false);
}

} // namespace

void Bury(bool on)
{
	liftWriter.SettleAll();
	unsigned char *image = vrv::messages::VerifiedImage(GetModuleHandleW(nullptr));
	if(on)
	{
		if(!Put(image, kBuriedLift)) return;
		buried = changed = true;
		written = kBuriedLift;
		return;
	}
	if(!buried) return;
	buried = false;
	if(Put(image, kStockLift)) { changed = false; written = kStockLift; }
}

void Update(bool editorOpen)
{
	liftWriter.SettleAll();
	if(buried) return;
	if(!editorOpen)
	{
		if(!changed) return;
		unsigned char *image = vrv::messages::VerifiedImage(GetModuleHandleW(nullptr));
		if(Put(image, kStockLift))
		{
			changed = false;
			written = kStockLift;
			VrvLog("Editor preview: brush lift back to %.2f m", kStockLift);
		}
		return;
	}

	unsigned char *image = vrv::messages::VerifiedImage(GetModuleHandleW(nullptr));
	if(!image) return;
	Vector position, direction;
	GetCameraPosition(position, direction);
	const float height = position.y - TerrainFindFloor(position.x, position.z);
	const float lift = Lift(height);
	if((!changed && lift <= kStockLift) || (changed && std::fabs(lift - written) < 0.01f)) return;
	if(!Put(image, lift)) return;
	changed = true;
	written = lift;
	VrvLog("Editor preview: brush lift %.2f m at camera height %.0f m", lift, height);
}

} }
