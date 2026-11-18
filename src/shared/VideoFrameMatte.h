#pragma once
#include "VideoFrameTypes.h"
namespace vrv { namespace video { namespace frames {
struct Cutout {
    Image color,emission,transmission;
};
struct FloatCutout {FloatImage color,emission,transmission;};
inline unsigned char Channel(double value){return static_cast<unsigned char>(std::lround((std::max)(0.,(std::min)(1.,value))*255));}
inline void Pixel(Image& image,size_t pixel,const double* rgb,double alpha) {
    image.bgra[pixel]=Channel(rgb[2]);image.bgra[pixel+1]=Channel(rgb[1]);image.bgra[pixel+2]=Channel(rgb[0]);image.bgra[pixel+3]=Channel(alpha);
}
// Positive affine blending: output = emission + transmittance * background.
// Float black/white passes retain additive light above white. Ordinary RGBA,
// masked additive emission and masked multiply transmission recompose it.
// Colors remain in the render target's blend space; no implicit gamma curve.
inline Cutout Decompose(const FloatImage& black,const FloatImage& white) {
    const auto values=FloatValues(black.width,black.height);
    if(black.width!=white.width||black.height!=white.height||black.rgba.size()!=values||white.rgba.size()!=values)throw std::runtime_error("Matte passes must contain the same complete floating frame.");
    Cutout out;for(auto* image:{&out.color,&out.emission,&out.transmission}){image->width=black.width;image->height=black.height;image->bgra.resize(values);}
    for(size_t pixel=0;pixel<values;pixel+=4) {
        double b[3],t[3];
        for(int c=0;c<3;++c){b[c]=black.rgba[pixel+c];t[c]=static_cast<double>(white.rgba[pixel+c])-b[c];
            if(!std::isfinite(b[c])||!std::isfinite(t[c])||b[c]<-.00002||t[c]<-.00002||t[c]>1.00002)throw std::runtime_error("Render blend cannot be represented by positive RGBA cutout passes.");
            b[c]=(std::max)(0.,b[c]);t[c]=(std::max)(0.,(std::min)(1.,t[c]));}
        const double base=(std::max)({t[0],t[1],t[2]}),alpha=1-base;
        double normal[3]={},light[3]={},multiply[3]={1,1,1};
        for(int c=0;c<3;++c){const double covered=(std::min)(b[c],alpha);normal[c]=alpha>1e-12?covered/alpha:0;
            if(b[c]-covered>1.00002)throw std::runtime_error("HDR emission requires floating cutout output.");
            light[c]=(std::min)(1.,b[c]-covered);multiply[c]=base>1e-12?t[c]/base:1;}
        const double glow=(std::max)({light[0],light[1],light[2]}),mask=1-(std::min)({multiply[0],multiply[1],multiply[2]});
        for(int c=0;c<3;++c){light[c]=glow>1e-12?light[c]/glow:0;multiply[c]=mask>1e-12?(multiply[c]-(1-mask))/mask:0;}
        Pixel(out.color,pixel,normal,alpha);Pixel(out.emission,pixel,light,glow);Pixel(out.transmission,pixel,multiply,mask);
    }return out;
}
// The floating path preserves HDR emission and positive amplification. Normal,
// Add and Multiply retain the same ordering as the legacy cutout, while their
// RGB values can exceed display white. Alpha remains bounded and empty pixels
// remain transparent. Consumers must blend these values in linear float space.
inline FloatCutout DecomposeFloat(const FloatImage& black,const FloatImage& white) {
    const auto values=FloatValues(black.width,black.height);
    if(black.width!=white.width||black.height!=white.height||black.rgba.size()!=values||white.rgba.size()!=values)throw std::runtime_error("HDR matte passes must contain the same complete frame.");
    FloatCutout out;for(auto* image:{&out.color,&out.emission,&out.transmission}){image->width=black.width;image->height=black.height;image->rgba.resize(values);}
    for(size_t pixel=0;pixel<values;pixel+=4){double b[3],t[3];for(unsigned c=0;c<3;++c){b[c]=black.rgba[pixel+c];t[c]=static_cast<double>(white.rgba[pixel+c])-b[c];if(!std::isfinite(b[c])||!std::isfinite(t[c])||b[c]<-.00002||t[c]<-.00002)throw std::runtime_error("HDR cutouts require finite positive affine blending.");b[c]=(std::max)(0.,b[c]);t[c]=(std::max)(0.,t[c]);}
        const double base=(std::min)(1.,(std::max)({t[0],t[1],t[2]})),alpha=1-base;double normal[3]{},light[3]{},factor[3]{};
        for(unsigned c=0;c<3;++c){const double covered=(std::min)(b[c],alpha);normal[c]=alpha?covered/alpha:0;light[c]=b[c]-covered;factor[c]=base?t[c]/base:1;}
        const double glow=(std::min)(1.,(std::max)({light[0],light[1],light[2]}));const double tint=(std::min)(1.,(std::max)({std::fabs(factor[0]-1),std::fabs(factor[1]-1),std::fabs(factor[2]-1)}));
        for(unsigned c=0;c<3;++c){out.color.rgba[pixel+c]=static_cast<float>(normal[c]);out.emission.rgba[pixel+c]=static_cast<float>(glow?light[c]/glow:0);out.transmission.rgba[pixel+c]=static_cast<float>(tint?1+(factor[c]-1)/tint:0);}
        out.color.rgba[pixel+3]=static_cast<float>(alpha);out.emission.rgba[pixel+3]=static_cast<float>(glow);out.transmission.rgba[pixel+3]=static_cast<float>(tint);
    }return out;
}
// A float matte alone does not prove the native UNORM pipeline is affine:
// clipping between additive and later multiply/source-over draws is nonlinear.
// Validate independent native-format holdout passes before accepting a take.
inline void ValidateResponse(const FloatImage& black,const FloatImage& white,const Image& background,const Image& observed,unsigned tolerance=3) {
    const auto values=FloatValues(black.width,black.height);
    if(white.width!=black.width||white.height!=black.height||background.width!=black.width||background.height!=black.height||observed.width!=black.width||observed.height!=black.height||
        black.rgba.size()!=values||white.rgba.size()!=values||background.bgra.size()!=values||observed.bgra.size()!=values||tolerance>255)throw std::runtime_error("Matte validation requires complete matching native-format frames.");
    for(size_t pixel=0;pixel<values;pixel+=4)for(unsigned channel=0;channel<3;++channel){const auto bgra=pixel+2-channel;
        const double b=black.rgba[pixel+channel],w=white.rgba[pixel+channel];
        if(!std::isfinite(b)||!std::isfinite(w))throw std::runtime_error("Matte validation contains nonfinite floating colors.");
        const int expected=Channel(b+(w-b)*background.bgra[bgra]/255.);
        if(static_cast<unsigned>(std::abs(expected-static_cast<int>(observed.bgra[bgra])))>tolerance)throw std::runtime_error("Native clipping or nonlinear blending requires ordered passes; an affine cutout would change the effect.");
    }
}
} } }
