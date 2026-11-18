#pragma once
#include "VideoFrameExport.h"
#include <atomic>
#include <mutex>
#include <unordered_map>
namespace vrv { namespace video { namespace frames {
// Source scopes stay active while the native synchronous worker helper joins.
// Workers can enqueue concurrently; only the render owner changes scope/draws.
class RenderCategories {
    struct Event {bool draw=false;Layer layer=Other,previous=Other;std::uintptr_t item=0;};
    std::array<Event,64> stack_{};
    size_t depth_=0;
    const DWORD owner_=GetCurrentThreadId();
    const size_t limit_;
    std::atomic<int> current_{Other};
    std::mutex mutex_;
    std::unordered_map<std::uintptr_t,Layer> items_;
    void Owner()const{if(GetCurrentThreadId()!=owner_)throw std::runtime_error("Only the render owner may change capture scopes.");}
    void Push(bool draw,Layer layer,std::uintptr_t item) {
        Owner();if(layer<World||layer>Other||depth_==stack_.size())throw std::runtime_error("Capture render category scope is invalid or too deep.");
        stack_[depth_++]={draw,layer,Current(),item};current_.store(layer);
    }
    void Pop(bool draw,Layer layer,std::uintptr_t item) {
        Owner();if(!depth_||stack_[depth_-1].draw!=draw||(draw?stack_[depth_-1].item!=item:stack_[depth_-1].layer!=layer))throw std::runtime_error("Native capture render scopes are unbalanced.");
        current_.store(stack_[--depth_].previous);
    }
public:
    explicit RenderCategories(size_t itemLimit=262144):limit_(itemLimit){}
    Layer Current()const{return static_cast<Layer>(current_.load());}
    void Boundary()const{Owner();if(depth_)throw std::runtime_error("A capture frame ended inside a native render scope.");}
    void BeginFrame(){Boundary();std::lock_guard<std::mutex> guard(mutex_);items_.clear();current_.store(Other);}
    void Enter(Layer layer){Push(false,layer,0);}
    void Leave(Layer layer){Pop(false,layer,0);}
    void Enqueue(std::uintptr_t item) {
        if(!item)return;const auto category=Current();std::lock_guard<std::mutex> guard(mutex_);auto found=items_.find(item);
        if(found!=items_.end()){found->second=category;return;}
        if(items_.size()>=limit_)throw std::runtime_error("Capture render-item tags exceeded their bounded frame budget.");items_.emplace(item,category);
    }
    void BeforeDraw(std::uintptr_t item) {
        Owner();Layer category=Other;{std::lock_guard<std::mutex> guard(mutex_);const auto found=items_.find(item);if(found!=items_.end())category=found->second;}
        Push(true,category,item);
    }
    void AfterDraw(std::uintptr_t item){Pop(true,Other,item);}
};
} } }
