#pragma once
// Shared capture preferences without platform or renderer dependencies.
#include <cmath>
#include <stdexcept>
namespace vrv { namespace video { namespace frames {
enum class DepthEncoding { Device,Camera,Range };
enum class DepthSamples { First,Minimum,Maximum };
struct DepthSettings {
    bool enabled=false,invert=false;
    DepthEncoding encoding=DepthEncoding::Camera;
    DepthSamples samples=DepthSamples::First;
    double nearDistance=.1,farDistance=1000;
    void Validate()const {
        if(samples!=DepthSamples::First&&samples!=DepthSamples::Minimum&&samples!=DepthSamples::Maximum)throw std::runtime_error("Unknown depth sample policy.");
        if(encoding!=DepthEncoding::Device&&encoding!=DepthEncoding::Camera&&encoding!=DepthEncoding::Range)throw std::runtime_error("Unknown depth encoding.");
        if(!std::isfinite(nearDistance)||!std::isfinite(farDistance)||nearDistance<0||farDistance<=nearDistance)throw std::runtime_error("Depth range must be finite and increasing.");
        if(invert&&encoding==DepthEncoding::Camera)throw std::runtime_error("Invert applies to normalized depth, not camera-distance units.");
    }
};
} } }
