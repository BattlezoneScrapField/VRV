#pragma once
#include "VideoFrameTimeline.h"
#include <atomic>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <thread>
namespace vrv { namespace video { namespace frames {
enum class RecordingStage { Idle,Starting,Recording,Stopping,Complete,Failed };
struct RecordingStatus {
    RecordingStage stage=RecordingStage::Idle;
    bool busy=false;
    std::uint64_t frames=0,queuedImageBytes=0;
    fs::path folder;
    std::string error;
};
// Start/Stop/Wait belong to one host control thread. Submit can run on the
// renderer. The writer owns Session/WIC; a separate MTA owns WASAPI throughout.
// Queue overflow stops with an incomplete manifest, never a dropped image/sound.
class Recorder {
    struct PendingFrame {
        std::shared_ptr<FrameSource> source;
        std::atomic<std::uint64_t>* retained=nullptr;
        std::atomic<unsigned>* count=nullptr;
        std::uint64_t bytes=0;
        void ReleaseBytes(){if(retained){retained->fetch_sub(bytes);bytes=0;}}
        ~PendingFrame(){source.reset();ReleaseBytes();if(count)count->fetch_sub(1);}
    };
    struct Presentation {std::uint64_t time=0;std::shared_ptr<PendingFrame> frame;};
    mutable std::mutex mutex_;
    std::condition_variable changed_;
    std::thread writer_;
    RecordingStatus status_;
    Settings settings_;
    unsigned width_=0,height_=0;
    std::deque<Presentation> images_;
    std::deque<AudioPacket> sound_;
    const std::uint64_t imageLimit_;
    std::atomic<std::uint64_t> retainedBytes_{0};
    std::atomic<unsigned> retainedCount_{0};
    std::shared_ptr<PendingFrame> activeFrame_;
    std::uint64_t soundBytes_=0,stopTime_=0;
    AudioFormat format_;
    bool abort_=false,stop_=false,audioReady_=false,writerReady_=false,audioFinished_=false,imageSeen_=false;
    static bool Active(RecordingStage stage){return stage==RecordingStage::Starting||stage==RecordingStage::Recording||stage==RecordingStage::Stopping;}
    void Fail(const std::string& error,bool activeOnly=false) {
        std::shared_ptr<FrameSource> active;
        {std::lock_guard<std::mutex> guard(mutex_);if(activeOnly&&!status_.busy)return;abort_=true;status_.stage=RecordingStage::Failed;if(status_.error.empty())status_.error=error;if(activeFrame_)active=activeFrame_->source;changed_.notify_all();}
        if(active)active->Cancel();
    }
    void AudioWorker()noexcept {
        try{
            ProcessAudio audio;audio.Open();
            {std::unique_lock<std::mutex> lock(mutex_);format_=audio.Format();audioReady_=true;changed_.notify_all();changed_.wait(lock,[&]{return writerReady_||abort_;});if(abort_){lock.unlock();audio.Close();MarkAudioFinished();return;}}
            // The take begins with its first presented frame: sound captured while the
            // take is still preparing has no frame to be paired with, and holding it
            // filled the four-second queue and failed the take before it started. The
            // audio stream is started by that first frame instead.
            {std::unique_lock<std::mutex> lock(mutex_);changed_.wait(lock,[&]{return imageSeen_||abort_;});if(abort_){lock.unlock();audio.Close();MarkAudioFinished();return;}}
            audio.Start();std::uint64_t lastEnd=0;
            for(;;){bool stopping=false;std::uint64_t stopTime=0;
                {std::lock_guard<std::mutex> guard(mutex_);if(abort_)break;stopping=stop_;stopTime=stopTime_;}
                if(stopping&&lastEnd>=stopTime)break;
                const DWORD wait=WaitForSingleObject(audio.ReadyEvent(),50);
                if(wait!=WAIT_OBJECT_0&&wait!=WAIT_TIMEOUT)throw std::runtime_error("Game audio buffer event failed.");
                audio.Drain([&](AudioPacket packet){
                    lastEnd=packet.qpc100ns+ScaleTime(packet.frames,10000000,audio.Format().rate,Rounding::Up);
                    std::lock_guard<std::mutex> guard(mutex_);if(abort_)return;
                    const std::uint64_t bytes=packet.bytes.size(),limit=static_cast<std::uint64_t>(format_.rate)*format_.Block()*4;
                    // Before the first image there is nothing for the sound to be paired with: the queue is
                    // the take's failure to reach the writer, not a slow disk, so it names that instead.
                    if(bytes>limit||soundBytes_>limit-bytes)throw std::runtime_error(imageSeen_?
                        "Capture audio queue exceeded four seconds; disk output is too slow.":
                        "No captured frame reached the recorder before the take filled four seconds of sound; the render path produced no image.");
                    soundBytes_+=bytes;sound_.push_back(std::move(packet));changed_.notify_all();
                });
                if(stopping&&CaptureTime100ns()>stopTime&&CaptureTime100ns()-stopTime>5000000&&lastEnd<stopTime)throw std::runtime_error("Game audio did not reach the recording stop timestamp.");
            }
            audio.Close();
        }catch(const std::exception& error){Fail(error.what());}catch(...){Fail("Unexpected game audio worker failure.");}
        MarkAudioFinished();
    }
    void MarkAudioFinished(){std::lock_guard<std::mutex> guard(mutex_);audioFinished_=true;changed_.notify_all();}
    bool Enqueue(std::uint64_t time,std::unique_ptr<FrameSource> source,std::unique_lock<std::mutex>& lock) {
        if(status_.stage!=RecordingStage::Recording)return false;
        if(!source){lock.unlock();Fail("Capture frame source is missing.");return false;}
        const auto bytes=source->RetainedBytes(),retained=retainedBytes_.load();
        if(bytes>imageLimit_||retained>imageLimit_-bytes){lock.unlock();Fail("Capture image queue exceeded its memory budget; disk output is too slow.");return false;}
        if(retainedCount_.load()>=256){lock.unlock();Fail("Capture exceeded 256 pending presentations; output is too slow.");return false;}
        try{auto owned=std::make_shared<PendingFrame>();owned->source=std::move(source);retainedBytes_.fetch_add(bytes);owned->retained=&retainedBytes_;owned->bytes=bytes;
            retainedCount_.fetch_add(1);owned->count=&retainedCount_;
            images_.push_back({time,std::move(owned)});changed_.notify_all();return true;}
        catch(const std::exception& error){lock.unlock();Fail(error.what());return false;}
    }
    void Writer()noexcept {
        std::thread audio;
        try{
            AudioFormat format;
            if(settings_.audio){audio=std::thread([this]{AudioWorker();});std::unique_lock<std::mutex> lock(mutex_);changed_.wait(lock,[&]{return audioReady_||abort_;});if(abort_)throw std::runtime_error(status_.error);format=format_;}
            Session session;PngWriter png;session.Start(settings_,width_,height_,format);std::unique_ptr<ExrWriter> hdr;if(session.Options().NeedsFloat())hdr=std::make_unique<ExrWriter>();FrameTimelineOf<PendingFrame> timeline(settings_.fps);std::unique_ptr<AudioTimeline> audioTimeline;
            {std::lock_guard<std::mutex> guard(mutex_);writerReady_=true;if(!stop_&&!abort_)status_.stage=RecordingStage::Recording;changed_.notify_all();}
            const auto emit=[&](std::uint64_t,const std::shared_ptr<PendingFrame>& frame,bool repeat){
                {std::lock_guard<std::mutex> guard(mutex_);if(abort_)throw std::runtime_error(status_.error);activeFrame_=frame;}
                if(repeat)session.Repeat();else session.AppendSource(png,*frame->source,hdr.get(),imageLimit_);
                std::shared_ptr<FrameSource> finished;
                {std::lock_guard<std::mutex> guard(mutex_);activeFrame_.reset();finished=std::move(frame->source);if(abort_)throw std::runtime_error(status_.error);status_.frames=session.Count();}
                // The timeline retains only identity for a possible repeat,
                // never an already encoded source's images or GPU tape.
                finished.reset();frame->ReleaseBytes();
            };
            for(;;){Presentation image{};AudioPacket packet;bool haveImage=false,haveAudio=false,finished=false;std::uint64_t stopTime=0;
                {std::unique_lock<std::mutex> lock(mutex_);changed_.wait(lock,[&]{return abort_||!images_.empty()||(timeline.Started()&&!sound_.empty())||(stop_&&audioFinished_);});
                    if(abort_)throw std::runtime_error(status_.error);
                    if(stop_&&audioFinished_&&images_.empty()&&!timeline.Started())throw std::runtime_error("Recording stopped before any captured presentation.");
                    if(!images_.empty()){image=std::move(images_.front());images_.pop_front();haveImage=true;imageSeen_=true;changed_.notify_all();}
                    if((timeline.Started()||haveImage)&&!sound_.empty()){packet=std::move(sound_.front());sound_.pop_front();soundBytes_-=packet.bytes.size();haveAudio=true;}
                    finished=stop_&&audioFinished_&&images_.empty()&&sound_.empty();stopTime=stopTime_;
                }
                if(haveImage){timeline.Observe(image.time,std::move(image.frame),emit);if(settings_.audio&&!audioTimeline)audioTimeline=std::make_unique<AudioTimeline>(format,timeline.Origin());}
                if(haveAudio)audioTimeline->Append(packet,[&](const void* data,size_t frames){session.AudioRaw(data,frames);});
                if(finished){if(!timeline.Started())throw std::runtime_error("Recording stopped before any captured presentation.");timeline.End(stopTime,emit);session.Finish(true);break;}
            }
            if(audio.joinable())audio.join();
            {std::lock_guard<std::mutex> guard(mutex_);if(!abort_)status_.stage=RecordingStage::Complete;changed_.notify_all();}
        }catch(const std::exception& error){Fail(error.what());}catch(...){Fail("Unexpected frame output worker failure.");}
        if(audio.joinable())audio.join();
        std::deque<Presentation> discarded;std::shared_ptr<PendingFrame> active;
        {std::lock_guard<std::mutex> guard(mutex_);discarded.swap(images_);active.swap(activeFrame_);sound_.clear();soundBytes_=status_.queuedImageBytes=0;}
        discarded.clear();active.reset();
        {std::lock_guard<std::mutex> guard(mutex_);status_.busy=false;changed_.notify_all();}
    }
public:
    explicit Recorder(std::uint64_t queuedImageLimit=256ULL*1024*1024):imageLimit_(queuedImageLimit){}
    Recorder(const Recorder&)=delete;
    Recorder& operator=(const Recorder&)=delete;
    ~Recorder(){if(writer_.joinable()){if(Active(Status().stage))Fail("Recording interrupted before the host completed stop.");writer_.join();}}
    RecordingStatus Status()const{std::lock_guard<std::mutex> guard(mutex_);auto result=status_;result.queuedImageBytes=retainedBytes_.load();return result;}
    bool Start(Settings settings,unsigned width,unsigned height) {
        {std::lock_guard<std::mutex> guard(mutex_);if(status_.busy)return false;}
        if(writer_.joinable())writer_.join();
        {std::lock_guard<std::mutex> guard(mutex_);status_={};status_.stage=RecordingStage::Starting;status_.busy=true;status_.folder=settings.folder;settings_=std::move(settings);width_=width;height_=height;
            abort_=stop_=audioReady_=writerReady_=false;audioFinished_=!settings_.audio;stopTime_=soundBytes_=0;imageSeen_=false;images_.clear();sound_.clear();}
        try{writer_=std::thread([this]{Writer();});return true;}catch(const std::exception& error){Fail(error.what());std::lock_guard<std::mutex> guard(mutex_);status_.busy=false;return false;}
    }
    // Taking the frame by value transfers exclusive pixel ownership to the queue.
    bool Submit(std::uint64_t time,Frame frame) {
        std::unique_lock<std::mutex> lock(mutex_);if(status_.stage!=RecordingStage::Recording)return false;
        try{return Enqueue(time,std::make_unique<MemoryFrameSource>(std::move(frame),settings_.hdrLayers),lock);}
        catch(const std::exception& error){lock.unlock();Fail(error.what());return false;}
    }
    // A lazy source retains only its bounded tape/resources. The writer requests
    // one selected image at a time, with an independent imageLimit_ readback cap.
    // Status includes queued, currently held and currently encoding sources.
    bool SubmitSource(std::uint64_t time,std::unique_ptr<FrameSource> source) {
        std::unique_lock<std::mutex> lock(mutex_);return Enqueue(time,std::move(source),lock);
    }
    void Stop(std::uint64_t time) {
        std::lock_guard<std::mutex> guard(mutex_);if(!Active(status_.stage)||stop_)return;stop_=true;stopTime_=time;status_.stage=RecordingStage::Stopping;changed_.notify_all();
    }
    // For orderly host shutdown/tests. The UI polls Status after nonblocking Stop.
    void Abort(const std::string& error){Fail(error,true);}
    void Wait(){if(writer_.joinable())writer_.join();}
};
} } }
