#pragma once
#include "VideoFrameSource.h"
#include "VideoFrameContext.h"
#include <condition_variable>
#include <deque>
#include <exception>
#include <mutex>
#include <unordered_map>
namespace vrv { namespace video { namespace frames {
// Construct, Wrap, PumpOne, Close and destroy on the render owner. The host
// keeps pumping during orderly Stop; before an owner-thread Wait/shutdown it
// must Close (failure) or finish pumping the complete take (success).
// The writer sees metadata and request tokens, never immediate contexts or
// GPU-owning objects. Even an unselected/dropped timeline source is disposed
// on the owner at the next PumpOne/Close.
class OwnerReadback {
    struct Token {std::uint64_t id=0;bool cancelled=false,released=false,waiting=false;};
    struct Request {
        std::shared_ptr<Token> token;
        Layer layer=Composite;
        ImagePart part=ImagePart::Color;
        ImagePayload image;
        std::exception_ptr error;
        bool done=false,ordered=false;
        unsigned slot=0;
    };
    struct Shared {
        std::mutex mutex;
        std::condition_variable changed;
        std::deque<std::shared_ptr<Request>> requests;
        DWORD owner=GetCurrentThreadId();
        bool closed=false;
    };
    class Proxy final:public FrameSource {
        std::shared_ptr<Shared> shared_;
        std::shared_ptr<Token> token_;
        std::array<ImageInfo,LayerCount*3> images_{};
        std::array<bool,LayerCount*3> selected_{};
        Camera camera_;
        std::vector<OrderedImage> ordered_;
        std::vector<std::array<ImageInfo,3>> orderedInfo_;
        std::vector<bool> orderedSelected_;
        std::uint64_t bytes_=0;
        unsigned Key(Layer layer,ImagePart part)const {
            if(layer<Composite||layer>=LayerCount||part<ImagePart::Color||part>ImagePart::Transmission)throw std::runtime_error("Invalid owner-readback image key.");
            const auto key=layer*3+static_cast<unsigned>(part);if(!selected_[key])throw std::runtime_error("Owner readback did not retain the requested image.");return key;
        }
    public:
        Proxy(std::shared_ptr<Shared> shared,std::shared_ptr<Token> token,FrameSource& source,const Settings& settings,std::uint64_t bytes):shared_(std::move(shared)),token_(std::move(token)),camera_(source.CameraData()),bytes_(bytes+sizeof(*this)+sizeof(Token)+sizeof(Request)) {
            for(int layer=0;layer<LayerCount;++layer)if(settings.Selected(static_cast<Layer>(layer))&&(!settings.orderedLayers||layer==Composite||layer==Depth))for(unsigned part=0;part<3;++part)if(part==0||settings.cutouts[layer]){
                const auto key=layer*3+part;selected_[key]=true;images_[key]=source.Describe(static_cast<Layer>(layer),static_cast<ImagePart>(part));images_[key].Bytes();
            }
            if(settings.orderedLayers){ordered_=source.OrderedImages();if(ordered_.size()>256)throw std::runtime_error("Owner ordered source exceeds its slot budget.");orderedInfo_.resize(ordered_.size());orderedSelected_.resize(ordered_.size());for(unsigned slot=0;slot<ordered_.size();++slot){const auto layer=ordered_[slot].layer;if(layer<World||layer>Other)throw std::runtime_error("Invalid ordered owner-source category.");if(settings.Selected(layer)){orderedSelected_[slot]=true;for(unsigned part=0;part<3;++part){orderedInfo_[slot][part]=source.DescribeOrdered(slot,static_cast<ImagePart>(part));orderedInfo_[slot][part].Bytes();}}}bytes_+=ordered_.capacity()*sizeof(OrderedImage)+orderedInfo_.capacity()*sizeof(std::array<ImageInfo,3>)+orderedSelected_.capacity()/8+1;}
        }
        ~Proxy(){std::lock_guard<std::mutex> guard(shared_->mutex);token_->cancelled=token_->released=true;shared_->changed.notify_all();}
        ImageInfo Describe(Layer layer,ImagePart part)const override{return images_[Key(layer,part)];}
        Camera CameraData()const override{return camera_;}
        std::uint64_t RetainedBytes()const noexcept override{return bytes_;}
        void Cancel()noexcept override{std::lock_guard<std::mutex> guard(shared_->mutex);token_->cancelled=true;shared_->changed.notify_all();}
        std::vector<OrderedImage> OrderedImages()const override{return ordered_;}
        ImageInfo DescribeOrdered(unsigned slot,ImagePart part)const override{if(slot>=orderedInfo_.size()||!orderedSelected_[slot]||part<ImagePart::Color||part>ImagePart::Transmission)throw std::runtime_error("Ordered owner image was not retained.");return orderedInfo_[slot][static_cast<unsigned>(part)];}
        ImagePayload ReadOrdered(unsigned slot,ImagePart part)override{DescribeOrdered(slot,part);return RequestImage(Composite,part,true,slot);}
        ImagePayload Read(Layer layer,ImagePart part)override{Key(layer,part);return RequestImage(layer,part,false,0);}
        ImagePayload RequestImage(Layer layer,ImagePart part,bool ordered,unsigned slot) {if(GetCurrentThreadId()==shared_->owner)throw std::runtime_error("Owner readback cannot wait for its own render thread.");
            auto request=std::make_shared<Request>();request->token=token_;request->layer=layer;request->part=part;request->ordered=ordered;request->slot=slot;
            std::unique_lock<std::mutex> lock(shared_->mutex);
            if(shared_->closed||token_->cancelled||token_->waiting)throw std::runtime_error("Owner readback is closed, cancelled or already waiting.");
            if(shared_->requests.size()>=256)throw std::runtime_error("Owner readback exceeds its pending request budget.");
            shared_->requests.push_back(request);token_->waiting=true;shared_->changed.notify_all();
            shared_->changed.wait(lock,[&]{return request->done||shared_->closed||token_->cancelled;});token_->waiting=false;
            if(shared_->closed||token_->cancelled)throw std::runtime_error("Owner readback was cancelled before output completed.");
            if(request->error)std::rethrow_exception(request->error);return std::move(request->image);
        }
    };
    struct Job {std::unique_ptr<FrameSource> source;std::shared_ptr<Token> token;std::uint64_t bytes=0;};
    std::shared_ptr<Shared> shared_=std::make_shared<Shared>();
    std::unordered_map<std::uint64_t,Job> jobs_;
    std::uint64_t next_=1,retained_=0;
    const std::uint64_t limit_;
    void Owner()const{if(GetCurrentThreadId()!=shared_->owner)throw std::runtime_error("GPU readback tasks require their render owner.");}
    void CollectReleased() {
        for(auto at=jobs_.begin();at!=jobs_.end();){bool released=false;{std::lock_guard<std::mutex> guard(shared_->mutex);released=at->second.token->released;}
            if(released){retained_-=at->second.bytes;at=jobs_.erase(at);}else ++at;
        }
    }
public:
    explicit OwnerReadback(std::uint64_t retainedLimit=512ULL*1024*1024):limit_(retainedLimit){}
    OwnerReadback(const OwnerReadback&)=delete;OwnerReadback& operator=(const OwnerReadback&)=delete;
    ~OwnerReadback(){Close();}
    std::unique_ptr<FrameSource> Wrap(std::unique_ptr<FrameSource> source,const Settings& settings) {
        Owner();CollectReleased();if(!source)throw std::runtime_error("Owner GPU source is missing.");
        {std::lock_guard<std::mutex> guard(shared_->mutex);if(shared_->closed)throw std::runtime_error("Owner readback has closed.");}
        const auto bytes=source->RetainedBytes();
        if(bytes>limit_||retained_>limit_-bytes||jobs_.size()>=256||!next_)throw std::runtime_error("Owner readback exceeds its retained GPU-source budget.");
        if(bytes>(std::numeric_limits<std::uint64_t>::max)()-sizeof(Proxy)-sizeof(Token)-sizeof(Request))throw std::runtime_error("Owner readback size overflow.");
        auto token=std::make_shared<Token>();token->id=next_++;auto proxy=std::make_unique<Proxy>(shared_,token,*source,settings,bytes);
        const auto id=token->id;jobs_.emplace(id,Job{std::move(source),std::move(token),bytes});retained_+=bytes;return proxy;
    }
    bool Pending()const{std::lock_guard<std::mutex> guard(shared_->mutex);return !shared_->requests.empty();}
    std::uint64_t RetainedBytes()const{Owner();return retained_;}
    size_t RetainedSources()const{Owner();return jobs_.size();}
    bool PumpOne() {
        Owner();CollectReleased();std::shared_ptr<Request> request;
        {std::lock_guard<std::mutex> guard(shared_->mutex);if(shared_->closed||shared_->requests.empty())return false;request=std::move(shared_->requests.front());shared_->requests.pop_front();
            if(request->token->cancelled||request->token->released){request->done=true;shared_->changed.notify_all();return true;}}
        ImagePayload image;std::exception_ptr error;
        try{const auto found=jobs_.find(request->token->id);if(found==jobs_.end())throw std::runtime_error("Owner GPU source was released before readback.");ContextHooks::Bypass bypass;image=request->ordered?found->second.source->ReadOrdered(request->slot,request->part):found->second.source->Read(request->layer,request->part);}
        catch(...){error=std::current_exception();}
        {std::lock_guard<std::mutex> guard(shared_->mutex);if(!request->token->cancelled&&!shared_->closed){request->image=std::move(image);request->error=error;}request->done=true;shared_->changed.notify_all();}
        return true;
    }
    void Close() {
        Owner();std::deque<std::shared_ptr<Request>> discarded;
        {std::lock_guard<std::mutex> guard(shared_->mutex);shared_->closed=true;discarded.swap(shared_->requests);shared_->changed.notify_all();}
        jobs_.clear();retained_=0;
    }
};
} } }
