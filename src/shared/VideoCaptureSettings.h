#pragma once
// Bridge from the Windows-free editor preferences to the capture Settings.
// The frame layer enum, rational rate and depth options come from the capture
// core; nothing here touches the engine, a device or the render thread.
#include "VideoDepthSettings.h"
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include "VideoEditing.h"
#include "VideoFrameTypes.h"
#pragma pop_macro("max")
#pragma pop_macro("min")
namespace vrv { namespace video { namespace frames {
// Exact rational presets: 24, 25, 29.97 (30000/1001), 30, 50, 60, 120 and 240.
// No float rate is stored, so the recorded grid is exactly what the player
// selected and the image files keep their rational timing.
inline constexpr Rate CapturePresets[]={{24,1},{25,1},{30000,1001},{30,1},{50,1},{60,1},{120,1},{240,1}};
inline constexpr int CapturePresetCount=static_cast<int>(sizeof(CapturePresets)/sizeof(CapturePresets[0]));
inline constexpr int CaptureCustomPreset=-1;
inline Rate CaptureRate(const Config& c) {
    const auto preset=static_cast<int>(std::lround(c.Get("capture.fps")));
    if(preset==CaptureCustomPreset) {
        const auto numerator=static_cast<unsigned>(std::lround(c.Get("capture.fps.numerator")));
        const auto denominator=static_cast<unsigned>(std::lround(c.Get("capture.fps.denominator")));
        const Rate custom{numerator,denominator};
        if(!custom.Valid())throw std::runtime_error("The custom frame rate must be a finite 1 to 240 fps ratio.");
        return custom;
    }
    if(preset<0||preset>=CapturePresetCount)throw std::runtime_error("Unknown frame rate preset.");
    return CapturePresets[preset];
}
// Default behaviour is every main category separated and ordered, so the main
// scene can be recomposed from the layer files; Composite always retains the
// displayed screen bytes whatever the player selects.
inline Settings CaptureSettings(const Config& c) {
    Settings settings;
    settings.fps=CaptureRate(c);
    settings.depth=c.DepthOptions();
    settings.layers[Composite]=true;
    settings.layers[World]=c.Get("capture.layer.world")!=0;
    settings.layers[Objects]=c.Get("capture.layer.objects")!=0;
    settings.layers[Effects]=c.Get("capture.layer.effects")!=0;
    settings.layers[Other]=c.Get("capture.layer.other")!=0;
    const bool separated=settings.layers[World]||settings.layers[Objects]||settings.layers[Effects]||settings.layers[Other];
    settings.orderedLayers=c.Get("capture.ordered")!=0;
    // Ordered passes are always linear float images, so the HDR row cannot
    // switch them off: a saved profile with ordered on and HDR off would
    // otherwise fail only when the take starts (T-897).
    settings.hdrLayers=(c.Get("capture.hdr")!=0)||settings.orderedLayers;
    settings.audio=c.Get("capture.audio")!=0;
    settings.camera=c.Get("capture.camera")!=0;
    // A flattened category image cannot stand in for interleaved native
    // passes, so separate layers without ordered output is refused rather
    // than silently downgraded.
    if(separated&&!settings.orderedLayers)throw std::runtime_error("Separate capture layers need ordered semantic passes; enable ordered output or clear the layer rows.");
    if(!c.path.empty()) {
        if(!Config::ValidPath(c.path))throw std::runtime_error("The output folder must be an absolute path ending with the take folder name.");
        settings.folder=fs::u8path(c.path);
        if(settings.folder.filename().empty())throw std::runtime_error("The output path must end with the take folder name.");
    }
    return settings;
}
// Any capture row is validated through the complete Settings, so an edit that
// would contradict another row is refused and the previous configuration is
// preserved exactly.
inline bool ChangeCapture(Config& c,const std::string& key,float value,std::string& reason) {
    if(key.compare(0,8,"capture.")!=0)return false;
    bool known=false;for(const auto& row:Rows())if(row.key==key)known=true;
    if(!known||!std::isfinite(value)){reason="Invalid capture setting or value.";return false;}
    const auto previous=c;c.values[key]=value;
    try{CaptureSettings(c);}catch(const std::exception& error){c=previous;reason=error.what();return false;}
    // Keep the visible rows consistent with what ordered passes imply.
    if(key=="capture.ordered"&&value!=0)c.values["capture.hdr"]=1;
    reason.clear();return true;
}
} } }
