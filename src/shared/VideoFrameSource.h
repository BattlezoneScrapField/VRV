#pragma once
#include "VideoFrameTypes.h"
#include <memory>
#include <variant>
namespace vrv { namespace video { namespace frames {
enum class ImagePart {Color,Emission,Transmission};
enum class ImageFormat {Bgra8,Rgba32Float};
struct ImageInfo {
    unsigned width=0,height=0;
    ImageFormat format=ImageFormat::Bgra8;
    std::uint64_t Bytes()const{return format==ImageFormat::Rgba32Float?static_cast<std::uint64_t>(FloatValues(width,height))*sizeof(float):ImageBytes(width,height);}
};
using ImagePayload=std::variant<Image,FloatImage>;
inline ImageInfo DescribeImage(const Image& image){return {image.width,image.height,ImageFormat::Bgra8};}
inline ImageInfo DescribeImage(const FloatImage& image){return {image.width,image.height,ImageFormat::Rgba32Float};}
// Exclusive ownership transfers to Recorder. Describe/CameraData/Read run on
// its writer thread. A GPU implementation must dispatch immediate-context work
// to the render owner; it must not access that context from the writer thread.
// Each selected image is read once. Repeated frames reuse the encoded files.
struct OrderedImage {Layer layer=Other;};
class FrameSource {
public:
    virtual ~FrameSource()=default;
    virtual ImageInfo Describe(Layer layer,ImagePart part)const=0;
    virtual Camera CameraData()const=0;
    virtual std::vector<OrderedImage> OrderedImages()const{return {};}
    virtual ImageInfo DescribeOrdered(unsigned,ImagePart)const{throw std::runtime_error("This frame source has no ordered semantic images.");}
    virtual ImagePayload ReadOrdered(unsigned,ImagePart){throw std::runtime_error("This frame source has no ordered semantic images.");}
    virtual ImagePayload Read(Layer layer,ImagePart part)=0;
    // Any blocking Read must wake on this thread-safe, nonblocking signal.
    // Destruction may occur on the writer or the submitting thread.
    virtual void Cancel()noexcept{}
    // Include all CPU/GPU storage retained by this source, even unused images.
    // The host must also account shared GPU versions in their global budget.
    virtual std::uint64_t RetainedBytes()const noexcept=0;
};
class MemoryFrameSource final:public FrameSource {
    Frame frame_;
    bool hdr_;
    std::uint64_t bytes_=0;
    Image& Byte(Layer layer,ImagePart part){return (part==ImagePart::Color?frame_.layers:part==ImagePart::Emission?frame_.emission:frame_.transmission)[layer];}
    FloatImage& Float(Layer layer,ImagePart part){return (part==ImagePart::Color?frame_.linearLayers:part==ImagePart::Emission?frame_.linearEmission:frame_.linearTransmission)[layer];}
    void ValidKey(Layer layer,ImagePart part)const{if(layer<Composite||layer>=LayerCount||part<ImagePart::Color||part>ImagePart::Transmission||(layer==Depth&&part!=ImagePart::Color))throw std::runtime_error("Invalid capture image key.");}
public:
    MemoryFrameSource(Frame frame,bool hdr):frame_(std::move(frame)),hdr_(hdr),bytes_(sizeof(*this)){
        for(const auto* group:{&frame_.layers,&frame_.emission,&frame_.transmission})for(const auto& image:*group)bytes_+=image.bgra.capacity();
        for(const auto* group:{&frame_.linearLayers,&frame_.linearEmission,&frame_.linearTransmission})for(const auto& image:*group)bytes_+=static_cast<std::uint64_t>(image.rgba.capacity())*sizeof(float);
    }
    ImageInfo Describe(Layer layer,ImagePart part)const override {
        ValidKey(layer,part);const auto& self=*this;
        if(layer==Depth||(hdr_&&layer!=Composite)){const auto& group=part==ImagePart::Color?self.frame_.linearLayers:part==ImagePart::Emission?self.frame_.linearEmission:self.frame_.linearTransmission;return DescribeImage(group[layer]);}
        const auto& group=part==ImagePart::Color?self.frame_.layers:part==ImagePart::Emission?self.frame_.emission:self.frame_.transmission;return DescribeImage(group[layer]);
    }
    Camera CameraData()const override{return frame_.camera;}
    ImagePayload Read(Layer layer,ImagePart part)override{ValidKey(layer,part);if(layer==Depth||(hdr_&&layer!=Composite))return std::move(Float(layer,part));return std::move(Byte(layer,part));}
    std::uint64_t RetainedBytes()const noexcept override{return bytes_;}
};
} } }
