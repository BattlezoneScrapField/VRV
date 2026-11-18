#pragma once
#include "VideoFrameAudio.h"
#include <memory>
namespace vrv { namespace video { namespace frames {
enum class Rounding { Down,Up,Nearest };
// Integer arithmetic keeps long fractional-rate recordings on one frame grid.
inline std::uint64_t ScaleTime(std::uint64_t value,std::uint64_t multiplier,std::uint64_t divisor,Rounding rounding=Rounding::Down) {
    const auto limit=(std::numeric_limits<std::uint64_t>::max)();
    if(!divisor||!multiplier||value/divisor>limit/multiplier||value%divisor>limit/multiplier)throw std::runtime_error("Capture timestamp exceeds its integer range.");
    const auto product=(value%divisor)*multiplier,remainder=product%divisor;
    const auto base=(value/divisor)*multiplier,tail=product/divisor;
    const bool increment=rounding==Rounding::Up?remainder!=0:rounding==Rounding::Nearest&&remainder>=divisor-divisor/2;
    if(base>limit-tail||base+tail>limit-static_cast<unsigned>(increment))throw std::runtime_error("Capture timestamp exceeds its integer range.");
    return base+tail+static_cast<unsigned>(increment);
}
inline std::uint64_t CaptureTime100ns() {
    LARGE_INTEGER now{},frequency{};
    if(!QueryPerformanceCounter(&now)||!QueryPerformanceFrequency(&frequency)||now.QuadPart<0||frequency.QuadPart<=0)throw std::runtime_error("Capture performance clock is unavailable.");
    return ScaleTime(static_cast<std::uint64_t>(now.QuadPart),10000000,static_cast<std::uint64_t>(frequency.QuadPart));
}
// Samples the image actually held on screen at each output time. An image at a
// grid boundary is deferred until a later timestamp proves its visible interval.
template<class Source> class FrameTimelineOf {
    Rate rate_;
    std::shared_ptr<Source> held_;
    std::weak_ptr<Source> last_;
    std::uint64_t origin_=0,latest_=0,count_=0;
    bool ended_=false;
    template<class Consumer> void Flush(std::uint64_t count,Consumer consume) {
        if(count>100000000)throw std::runtime_error("Capture exceeds the After Effects import frame limit.");
        while(count_<count){consume(count_,held_,last_.lock()==held_);last_=held_;++count_;}
    }
public:
    explicit FrameTimelineOf(Rate rate):rate_(rate){if(!rate.Valid())throw std::runtime_error("Invalid capture timeline FPS.");}
    bool Started()const{return held_!=nullptr;}
    bool Ended()const{return ended_;}
    std::uint64_t Origin()const{return origin_;}
    std::uint64_t Count()const{return count_;}
    template<class Consumer> void Observe(std::uint64_t time,std::shared_ptr<Source> frame,Consumer consume) {
        if(ended_||!frame||(held_&&time<latest_))throw std::runtime_error("Capture presentation timestamps must be ordered.");
        if(!held_){origin_=latest_=time;held_=std::move(frame);return;}
        Flush(ScaleTime(time-origin_,rate_.numerator,10000000ULL*rate_.denominator,Rounding::Up),consume);
        latest_=time;held_=std::move(frame);
    }
    template<class Consumer> void End(std::uint64_t time,Consumer consume) {
        if(ended_)return;
        if(!held_||time<latest_)throw std::runtime_error("Capture cannot finish before its last presentation.");
        const auto count=ScaleTime(time-origin_,rate_.numerator,10000000ULL*rate_.denominator,Rounding::Up);
        Flush((std::max)(count,1ULL),consume);ended_=true;held_.reset();last_.reset();
    }
};
using FrameTimeline=FrameTimelineOf<const Frame>;
// Process-loopback devicePosition is always zero on the observed Windows build.
// QPC anchors the stream; contiguous native samples retain their exact bytes.
// A drift/gap over 2ms stops the take instead of silently resampling or dropping.
class AudioTimeline {
    AudioFormat format_;
    std::uint64_t origin_=0,anchor_=0,latest_=0,received_=0,skip_=0,written_=0,leadingSilence_=0,leadingTrim_=0;
    bool started_=false;
public:
    AudioTimeline(AudioFormat format,std::uint64_t videoOrigin):format_(format),origin_(videoOrigin){if(!format.Valid())throw std::runtime_error("Invalid capture audio timeline format.");}
    std::uint64_t Written()const{return written_;}
    std::uint64_t LeadingSilence()const{return leadingSilence_;}
    std::uint64_t LeadingTrim()const{return leadingTrim_;}
    template<class Consumer> void Append(const AudioPacket& packet,Consumer consume) {
        if(!packet.frames||packet.bytes.size()!=static_cast<size_t>(packet.frames)*format_.Block()||!packet.qpc100ns||
            (packet.flags&AUDCLNT_BUFFERFLAGS_TIMESTAMP_ERROR)||(started_&&(packet.flags&AUDCLNT_BUFFERFLAGS_DATA_DISCONTINUITY)))throw std::runtime_error("Invalid or discontinuous capture audio packet.");
        if(!started_){anchor_=packet.qpc100ns;started_=true;
            if(anchor_<origin_)skip_=leadingTrim_=ScaleTime(origin_-anchor_,format_.rate,10000000,Rounding::Nearest);
            else leadingSilence_=ScaleTime(anchor_-origin_,format_.rate,10000000,Rounding::Nearest);
        }else{
            const auto delta=ScaleTime(received_,10000000,format_.rate,Rounding::Nearest);
            if(delta>(std::numeric_limits<std::uint64_t>::max)()-anchor_)throw std::runtime_error("Capture audio clock overflow.");
            const auto expected=anchor_+delta,actual=packet.qpc100ns,difference=actual>expected?actual-expected:expected-actual;
            if(actual<=latest_||difference>20000)throw std::runtime_error("Capture audio clock drift or missing packets exceeds two milliseconds.");
        }
        if(!received_&&leadingSilence_){std::array<unsigned char,65536> silence{};if(format_.bits==8)silence.fill(128);
            auto remaining=leadingSilence_;while(remaining){const auto frames=static_cast<size_t>((std::min)(remaining,static_cast<std::uint64_t>(silence.size()/format_.Block())));consume(silence.data(),frames);written_+=frames;remaining-=frames;}}
        const auto skipped=(std::min)(skip_,static_cast<std::uint64_t>(packet.frames));skip_-=skipped;
        const auto frames=packet.frames-static_cast<size_t>(skipped);
        if(frames){consume(packet.bytes.data()+static_cast<size_t>(skipped)*format_.Block(),frames);written_+=frames;}
        received_+=packet.frames;latest_=packet.qpc100ns;
    }
};
} } }
