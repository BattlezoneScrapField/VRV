#pragma once
#include "VideoDepthSettings.h"
#include <windows.h>
#include <wrl/client.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>
namespace vrv { namespace video { namespace frames {
using Microsoft::WRL::ComPtr;
namespace fs=std::filesystem;
enum Layer { Composite,World,Objects,Effects,Other,Depth,LayerCount };
inline constexpr const char* LayerNames[]={"composite","world","objects","effects","other","depth"};
struct Rate {
    unsigned numerator=30,denominator=1;
    bool Valid()const{return numerator>0&&denominator>0&&numerator<=240000&&denominator<=10000&&
        static_cast<double>(numerator)/denominator>=1&&static_cast<double>(numerator)/denominator<=240;}
    double Seconds(std::uint64_t index)const{return static_cast<double>(index)*denominator/numerator;}
};
struct Settings {
    fs::path folder;
    Rate fps;
    DepthSettings depth;
    bool Selected(Layer layer)const{return layer==Depth?depth.enabled:layers[layer];}
    bool Floating(Layer layer)const{return layer==Depth||(hdrLayers&&layer!=Composite);}
    bool NeedsFloat()const{return hdrLayers||depth.enabled||orderedLayers;}
    std::array<bool,LayerCount> layers{{true,true,true,true,true}};
    std::array<bool,LayerCount> cutouts{};
    bool camera=true,audio=true;
    // Composite always retains the displayed PNG bytes. Separated layers can
    // retain their native linear HDR values in lossless floating EXR files.
    bool hdrLayers=false,orderedLayers=false;
};
// Top-left origin, straight alpha; byte images are BGRA, float images RGBA.
struct Image {unsigned width=0,height=0;std::vector<unsigned char> bgra;};
struct FloatImage {unsigned width=0,height=0;std::vector<float> rgba;};
struct Camera {
    std::array<float,16> transform{};
    // Preserve the actual projection: native FOV may be horizontal or vertical.
    std::array<float,16> projection{};
    double nativeFovRadians=0,simulationSeconds=0;
};
struct Frame {
    std::array<Image,LayerCount> layers,emission,transmission;
    std::array<FloatImage,LayerCount> linearLayers,linearEmission,linearTransmission;
    Camera camera;
};
inline size_t ImageBytes(unsigned width,unsigned height) {
    if(!width||!height||width>16384||height>16384)throw std::runtime_error("Capture dimensions must be between 1 and 16384.");
    const auto size=static_cast<std::uint64_t>(width)*height*4;
    if(size>(std::numeric_limits<UINT>::max)())throw std::runtime_error("Capture image exceeds the PNG encoder limit.");
    return static_cast<size_t>(size);
}
inline size_t FloatValues(unsigned width,unsigned height) {
    const auto values=ImageBytes(width,height);
    if(values>(std::numeric_limits<size_t>::max)()/sizeof(float))throw std::runtime_error("Floating capture image exceeds addressable memory.");return values;
}
inline void ValidateDepthPixels(const FloatImage& image,const DepthSettings& settings) {
    if(image.rgba.size()!=FloatValues(image.width,image.height))throw std::runtime_error("Depth pixels do not match their dimensions.");
    for(size_t i=0;i<image.rgba.size();i+=4){const float value=image.rgba[i];if(!std::isfinite(value)||value<0||(settings.encoding!=DepthEncoding::Camera&&value>1)||image.rgba[i+1]!=value||image.rgba[i+2]!=value||image.rgba[i+3]!=1)throw std::runtime_error("Depth must be finite scalar data with opaque alpha and the selected encoding range.");}
}
inline std::string Number(std::uint64_t index) {
    std::ostringstream out;out.imbue(std::locale::classic());out<<std::setfill('0')<<std::setw(8)<<index;return out.str();
}
inline void Require(HRESULT result,const char* what) {
    if(FAILED(result)){std::ostringstream out;out<<what<<" (HRESULT 0x"<<std::hex<<static_cast<unsigned long>(result)<<").";throw std::runtime_error(out.str());}
}
inline void Little(std::ostream& out,std::uint64_t value,unsigned bytes) {
    for(unsigned i=0;i<bytes;++i)out.put(static_cast<char>((value>>(i*8))&255));
}
} } }
