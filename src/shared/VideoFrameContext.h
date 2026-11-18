#pragma once
#include "VideoFrameReadback.h"
#include "VideoFrameContextSlots.h"
#include <d3d11_3.h>
#include <atomic>
#include <memory>
#include <tuple>
#include <type_traits>
namespace vrv { namespace video { namespace frames {
// Borrowed operands are valid during the observer call. Persisted commands must
// retain their resources/views and copy any pointed arrays before returning.
struct GpuCommand {
    unsigned slot=0;
    const char* name="";
    ID3D11Resource* destination=nullptr;
    ID3D11Resource* source=nullptr;
    ID3D11View* view=nullptr;
    std::array<UINT,6> numbers{};
    std::array<FLOAT,4> values{};
    D3D11_BOX box{};
    bool hasBox=false;
    void* data=nullptr;
    // Only state setters can be mirrored directly. Draws and writes require
    // explicit destination/input graph mapping before they may be replayed.
    ID3D11DeviceContext* nativeContext=nullptr;
    const void* operands=nullptr;
    void (*mirror)(const void*,ID3D11DeviceContext*)=nullptr;
    void MirrorState(ID3D11DeviceContext* destinationContext)const {
        if(!mirror||!nativeContext||!destinationContext||destinationContext->GetType()!=D3D11_DEVICE_CONTEXT_DEFERRED)
            throw std::runtime_error("Pipeline state mirroring requires live operands and an owned deferred context.");
        ComPtr<ID3D11Device> sourceDevice,destinationDevice;nativeContext->GetDevice(&sourceDevice);destinationContext->GetDevice(&destinationDevice);
        if(sourceDevice!=destinationDevice)throw std::runtime_error("Pipeline state mirroring cannot cross devices.");
        mirror(operands,destinationContext);
    }
};
class ContextHooks {
public:
    struct Observers {
        void* user=nullptr;
        void (*before)(void*,ID3D11DeviceContext*,const GpuCommand&) noexcept=nullptr;
        void (*after)(void*,ID3D11DeviceContext*,const GpuCommand&,HRESULT) noexcept=nullptr;
    };
    // Recorder replay/copies never become another captured native command.
    class Bypass {
    public:Bypass(){++bypass_;}~Bypass(){--bypass_;}Bypass(const Bypass&)=delete;Bypass& operator=(const Bypass&)=delete;
    };
private:
    struct Binding {
        void* context=nullptr;
        ComPtr<IUnknown> keep;
        void** original=nullptr;
        std::vector<void*> shadow;
        bool installed=false;
    };
    struct State {
        std::vector<Binding> bindings;
        Observers observers;
        std::atomic<bool> enabled{false};
    };
    std::unique_ptr<State> state_;
    inline static State* live_=nullptr;
    inline static thread_local unsigned bypass_=0;
    template<unsigned Slot,class Method> struct Thunk;
    static Binding* Find(State* state,void* context){if(state)for(auto& binding:state->bindings)if(binding.context==context)return &binding;return nullptr;}
    static bool Exchange(Binding& binding,void** expected,void** replacement) {
        DWORD old=0;if(!VirtualProtect(binding.context,sizeof(void*),PAGE_READWRITE,&old))return false;
        const auto previous=InterlockedCompareExchangePointer(static_cast<PVOID volatile*>(binding.context),replacement,expected);DWORD ignored=0;
        const bool restored=VirtualProtect(binding.context,sizeof(void*),old,&ignored)!=FALSE;return previous==expected&&restored;
    }
    template<class Interface> void Add(Interface* context,unsigned count) {
        if(auto* existing=Find(state_.get(),context)){if(existing->shadow.size()<count)existing->shadow.assign(existing->original,existing->original+count);return;}
        Binding binding;binding.context=context;binding.keep=context;binding.original=*reinterpret_cast<void***>(context);binding.shadow.assign(binding.original,binding.original+count);state_->bindings.push_back(std::move(binding));
    }
    template<unsigned Slot,class Method> static void Patch(Binding& binding,const char* name) {
        if(Slot<binding.shadow.size()){Thunk<Slot,Method>::name=name;binding.shadow[Slot]=reinterpret_cast<void*>(&Thunk<Slot,Method>::Call);}
    }
    static void Patch(Binding& binding) {
#define VRV_CONTEXT_HOOK(Interface,Method) Patch<contextslots::Method,decltype(&Interface::Method)>(binding,#Method)
        VRV_CONTEXT_HOOK(ID3D11DeviceContext,VSSetConstantBuffers);VRV_CONTEXT_HOOK(ID3D11DeviceContext,PSSetShaderResources);VRV_CONTEXT_HOOK(ID3D11DeviceContext,PSSetShader);VRV_CONTEXT_HOOK(ID3D11DeviceContext,PSSetSamplers);VRV_CONTEXT_HOOK(ID3D11DeviceContext,VSSetShader);
        VRV_CONTEXT_HOOK(ID3D11DeviceContext,PSSetConstantBuffers);VRV_CONTEXT_HOOK(ID3D11DeviceContext,IASetInputLayout);VRV_CONTEXT_HOOK(ID3D11DeviceContext,IASetVertexBuffers);VRV_CONTEXT_HOOK(ID3D11DeviceContext,IASetIndexBuffer);
        VRV_CONTEXT_HOOK(ID3D11DeviceContext,GSSetConstantBuffers);VRV_CONTEXT_HOOK(ID3D11DeviceContext,GSSetShader);VRV_CONTEXT_HOOK(ID3D11DeviceContext,IASetPrimitiveTopology);VRV_CONTEXT_HOOK(ID3D11DeviceContext,VSSetShaderResources);VRV_CONTEXT_HOOK(ID3D11DeviceContext,VSSetSamplers);
        VRV_CONTEXT_HOOK(ID3D11DeviceContext,SetPredication);VRV_CONTEXT_HOOK(ID3D11DeviceContext,GSSetShaderResources);VRV_CONTEXT_HOOK(ID3D11DeviceContext,GSSetSamplers);VRV_CONTEXT_HOOK(ID3D11DeviceContext,OMSetRenderTargets);VRV_CONTEXT_HOOK(ID3D11DeviceContext,OMSetRenderTargetsAndUnorderedAccessViews);VRV_CONTEXT_HOOK(ID3D11DeviceContext,OMSetBlendState);VRV_CONTEXT_HOOK(ID3D11DeviceContext,OMSetDepthStencilState);VRV_CONTEXT_HOOK(ID3D11DeviceContext,SOSetTargets);
        VRV_CONTEXT_HOOK(ID3D11DeviceContext,RSSetState);VRV_CONTEXT_HOOK(ID3D11DeviceContext,RSSetViewports);VRV_CONTEXT_HOOK(ID3D11DeviceContext,RSSetScissorRects);
#define VRV_STAGE_HOOK(Prefix) VRV_CONTEXT_HOOK(ID3D11DeviceContext,Prefix##SetShaderResources);VRV_CONTEXT_HOOK(ID3D11DeviceContext,Prefix##SetShader);VRV_CONTEXT_HOOK(ID3D11DeviceContext,Prefix##SetSamplers);VRV_CONTEXT_HOOK(ID3D11DeviceContext,Prefix##SetConstantBuffers)
        VRV_STAGE_HOOK(HS);VRV_STAGE_HOOK(DS);VRV_STAGE_HOOK(CS);
#undef VRV_STAGE_HOOK
        VRV_CONTEXT_HOOK(ID3D11DeviceContext,CSSetUnorderedAccessViews);VRV_CONTEXT_HOOK(ID3D11DeviceContext,ClearState);
        VRV_CONTEXT_HOOK(ID3D11DeviceContext1,VSSetConstantBuffers1);VRV_CONTEXT_HOOK(ID3D11DeviceContext1,HSSetConstantBuffers1);VRV_CONTEXT_HOOK(ID3D11DeviceContext1,DSSetConstantBuffers1);VRV_CONTEXT_HOOK(ID3D11DeviceContext1,GSSetConstantBuffers1);VRV_CONTEXT_HOOK(ID3D11DeviceContext1,PSSetConstantBuffers1);VRV_CONTEXT_HOOK(ID3D11DeviceContext1,CSSetConstantBuffers1);VRV_CONTEXT_HOOK(ID3D11DeviceContext1,SwapDeviceContextState);
        VRV_CONTEXT_HOOK(ID3D11DeviceContext,DrawIndexed);VRV_CONTEXT_HOOK(ID3D11DeviceContext,Draw);VRV_CONTEXT_HOOK(ID3D11DeviceContext,Map);VRV_CONTEXT_HOOK(ID3D11DeviceContext,Unmap);
        VRV_CONTEXT_HOOK(ID3D11DeviceContext,DrawIndexedInstanced);VRV_CONTEXT_HOOK(ID3D11DeviceContext,DrawInstanced);VRV_CONTEXT_HOOK(ID3D11DeviceContext,DrawAuto);VRV_CONTEXT_HOOK(ID3D11DeviceContext,DrawIndexedInstancedIndirect);VRV_CONTEXT_HOOK(ID3D11DeviceContext,DrawInstancedIndirect);
        VRV_CONTEXT_HOOK(ID3D11DeviceContext,Dispatch);VRV_CONTEXT_HOOK(ID3D11DeviceContext,DispatchIndirect);VRV_CONTEXT_HOOK(ID3D11DeviceContext,CopySubresourceRegion);VRV_CONTEXT_HOOK(ID3D11DeviceContext,CopyResource);VRV_CONTEXT_HOOK(ID3D11DeviceContext,UpdateSubresource);VRV_CONTEXT_HOOK(ID3D11DeviceContext,CopyStructureCount);
        VRV_CONTEXT_HOOK(ID3D11DeviceContext,ClearRenderTargetView);VRV_CONTEXT_HOOK(ID3D11DeviceContext,ClearUnorderedAccessViewUint);VRV_CONTEXT_HOOK(ID3D11DeviceContext,ClearUnorderedAccessViewFloat);VRV_CONTEXT_HOOK(ID3D11DeviceContext,ClearDepthStencilView);VRV_CONTEXT_HOOK(ID3D11DeviceContext,GenerateMips);VRV_CONTEXT_HOOK(ID3D11DeviceContext,SetResourceMinLOD);VRV_CONTEXT_HOOK(ID3D11DeviceContext,ResolveSubresource);VRV_CONTEXT_HOOK(ID3D11DeviceContext,ExecuteCommandList);
        VRV_CONTEXT_HOOK(ID3D11DeviceContext1,CopySubresourceRegion1);VRV_CONTEXT_HOOK(ID3D11DeviceContext1,UpdateSubresource1);VRV_CONTEXT_HOOK(ID3D11DeviceContext1,DiscardResource);VRV_CONTEXT_HOOK(ID3D11DeviceContext1,DiscardView);VRV_CONTEXT_HOOK(ID3D11DeviceContext1,ClearView);VRV_CONTEXT_HOOK(ID3D11DeviceContext1,DiscardView1);
        VRV_CONTEXT_HOOK(ID3D11DeviceContext2,UpdateTileMappings);VRV_CONTEXT_HOOK(ID3D11DeviceContext2,CopyTileMappings);VRV_CONTEXT_HOOK(ID3D11DeviceContext2,CopyTiles);VRV_CONTEXT_HOOK(ID3D11DeviceContext2,UpdateTiles);VRV_CONTEXT_HOOK(ID3D11DeviceContext2,ResizeTilePool);VRV_CONTEXT_HOOK(ID3D11DeviceContext2,TiledResourceBarrier);
        VRV_CONTEXT_HOOK(ID3D11DeviceContext3,SetHardwareProtectionState);VRV_CONTEXT_HOOK(ID3D11DeviceContext4,Signal);VRV_CONTEXT_HOOK(ID3D11DeviceContext4,Wait);
#undef VRV_CONTEXT_HOOK
    }
    template<unsigned Slot,class... Args> static GpuCommand Describe(const char* name,Args... args) {
        using namespace contextslots;const auto a=std::make_tuple(args...);GpuCommand command;command.slot=Slot;command.name=name;
        if constexpr(Slot==Draw||Slot==DrawInstanced){command.numbers[0]=std::get<0>(a);command.numbers[1]=std::get<1>(a);if constexpr(Slot==DrawInstanced){command.numbers[2]=std::get<2>(a);command.numbers[3]=std::get<3>(a);}}
        else if constexpr(Slot==DrawIndexed||Slot==DrawIndexedInstanced){command.numbers[0]=std::get<0>(a);command.numbers[1]=std::get<1>(a);command.numbers[2]=static_cast<UINT>(std::get<2>(a));if constexpr(Slot==DrawIndexedInstanced){command.numbers[3]=static_cast<UINT>(std::get<3>(a));command.numbers[4]=std::get<4>(a);}}
        else if constexpr(Slot==DrawInstancedIndirect||Slot==DrawIndexedInstancedIndirect||Slot==DispatchIndirect){command.source=std::get<0>(a);command.numbers[0]=std::get<1>(a);}
        else if constexpr(Slot==Dispatch){command.numbers[0]=std::get<0>(a);command.numbers[1]=std::get<1>(a);command.numbers[2]=std::get<2>(a);}
        else if constexpr(Slot==Map||Slot==Unmap){command.destination=std::get<0>(a);command.numbers[0]=std::get<1>(a);if constexpr(Slot==Map){command.numbers[1]=std::get<2>(a);command.numbers[2]=std::get<3>(a);command.data=std::get<4>(a);}}
        else if constexpr(Slot==CopyResource){command.destination=std::get<0>(a);command.source=std::get<1>(a);}
        else if constexpr(Slot==CopyStructureCount){command.destination=std::get<0>(a);command.numbers[0]=std::get<1>(a);command.view=std::get<2>(a);}
        else if constexpr(Slot==CopySubresourceRegion||Slot==CopySubresourceRegion1){command.destination=std::get<0>(a);command.numbers[0]=std::get<1>(a);command.numbers[1]=std::get<2>(a);command.numbers[2]=std::get<3>(a);command.numbers[3]=std::get<4>(a);command.source=std::get<5>(a);command.numbers[4]=std::get<6>(a);if(std::get<7>(a)){command.box=*std::get<7>(a);command.hasBox=true;}if constexpr(Slot==CopySubresourceRegion1)command.numbers[5]=std::get<8>(a);}
        else if constexpr(Slot==UpdateSubresource||Slot==UpdateSubresource1){command.destination=std::get<0>(a);command.numbers[0]=std::get<1>(a);if(std::get<2>(a)){command.box=*std::get<2>(a);command.hasBox=true;}command.numbers[1]=std::get<4>(a);command.numbers[2]=std::get<5>(a);if constexpr(Slot==UpdateSubresource1)command.numbers[3]=std::get<6>(a);}
        else if constexpr(Slot==ClearRenderTargetView||Slot==ClearUnorderedAccessViewFloat){command.view=std::get<0>(a);if(std::get<1>(a))std::copy(std::get<1>(a),std::get<1>(a)+4,command.values.begin());}
        else if constexpr(Slot==ClearUnorderedAccessViewUint){command.view=std::get<0>(a);if(std::get<1>(a))std::copy(std::get<1>(a),std::get<1>(a)+4,command.numbers.begin());}
        else if constexpr(Slot==ClearDepthStencilView){command.view=std::get<0>(a);command.numbers[0]=std::get<1>(a);command.values[0]=std::get<2>(a);command.numbers[1]=std::get<3>(a);}
        else if constexpr(Slot==GenerateMips||Slot==DiscardView||Slot==DiscardView1||Slot==ClearView){command.view=std::get<0>(a);}
        else if constexpr(Slot==DiscardResource||Slot==SetResourceMinLOD){command.destination=std::get<0>(a);if constexpr(Slot==SetResourceMinLOD)command.values[0]=std::get<1>(a);}
        else if constexpr(Slot==ResolveSubresource){command.destination=std::get<0>(a);command.numbers[0]=std::get<1>(a);command.source=std::get<2>(a);command.numbers[1]=std::get<3>(a);command.numbers[2]=std::get<4>(a);}
        else if constexpr(InputRange(Slot)){command.numbers[0]=std::get<0>(a);command.numbers[1]=std::get<1>(a);}
        return command;
    }
    template<unsigned Slot,class Interface,class... Args> static void Mirror(const void* operands,ID3D11DeviceContext* context) {
        ComPtr<Interface> destination;Require(context->QueryInterface(IID_PPV_ARGS(&destination)),"Query mirrored pipeline interface");
        const auto method=reinterpret_cast<void(STDMETHODCALLTYPE*)(Interface*,Args...)>((*reinterpret_cast<void***>(destination.Get()))[Slot]);
        std::apply([&](auto... args){method(destination.Get(),args...);},*static_cast<const std::tuple<Args...>*>(operands));
    }
    template<unsigned Slot,class Result,class Interface,class... Args> static Result Forward(const char* name,Interface* context,Args... args) {
        auto* state=live_;auto* binding=Find(state,context);if(!binding)std::terminate();
        const auto native=reinterpret_cast<Result(STDMETHODCALLTYPE*)(Interface*,Args...)>(binding->original[Slot]);
        const bool observe=state->enabled.load()&&!bypass_;if(!observe)return native(context,args...);Bypass bypass;
        const auto operands=std::make_tuple(args...);auto command=Describe<Slot>(name,args...);
        auto* base=reinterpret_cast<ID3D11DeviceContext*>(context);
        command.nativeContext=base;
        if constexpr(contextslots::PipelineState(Slot)){command.operands=&operands;command.mirror=&Mirror<Slot,Interface,Args...>;}
        if(observe&&state->observers.before)state->observers.before(state->observers.user,base,command);
        if constexpr(std::is_void_v<Result>){native(context,args...);if(observe&&state->enabled.load()&&state->observers.after)state->observers.after(state->observers.user,base,command,S_OK);}
        else{const Result result=native(context,args...);if(observe&&state->enabled.load()&&state->observers.after)state->observers.after(state->observers.user,base,command,static_cast<HRESULT>(result));return result;}
    }
public:
    ContextHooks()=default;
    ContextHooks(const ContextHooks&)=delete;
    ContextHooks& operator=(const ContextHooks&)=delete;
    ~ContextHooks(){if(state_&&!Remove()){state_->enabled.store(false);state_->observers={};state_.release();}}
    bool Install(ID3D11DeviceContext* context,Observers observers) {
        if(!context||context->GetType()!=D3D11_DEVICE_CONTEXT_IMMEDIATE||live_||state_)return false;
        HMODULE module=nullptr;if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,reinterpret_cast<LPCWSTR>(&Forward<contextslots::Draw,void,ID3D11DeviceContext,UINT,UINT>),&module))return false;
        try{state_=std::make_unique<State>();state_->observers=observers;Add(context,contextslots::BaseCount);
            ComPtr<ID3D11DeviceContext1> one;if(SUCCEEDED(context->QueryInterface(IID_PPV_ARGS(&one))))Add(one.Get(),contextslots::Context1Count);
            ComPtr<ID3D11DeviceContext2> two;if(SUCCEEDED(context->QueryInterface(IID_PPV_ARGS(&two))))Add(two.Get(),contextslots::Context2Count);
            ComPtr<ID3D11DeviceContext3> three;if(SUCCEEDED(context->QueryInterface(IID_PPV_ARGS(&three))))Add(three.Get(),contextslots::Context3Count);
            ComPtr<ID3D11DeviceContext4> four;if(SUCCEEDED(context->QueryInterface(IID_PPV_ARGS(&four))))Add(four.Get(),contextslots::Context4Count);
            for(auto& binding:state_->bindings)Patch(binding);live_=state_.get();
            for(auto& binding:state_->bindings){binding.installed=true;if(!Exchange(binding,binding.original,binding.shadow.data())){Remove();return false;}}return true;
        }catch(...){Remove();return false;}
    }
    void Enable(bool enabled){if(state_)state_->enabled.store(enabled);}
    bool Remove() {
        if(!state_)return true;state_->enabled.store(false);if(bypass_)return false;bool removed=true;
        for(auto& binding:state_->bindings)if(binding.installed){if(*static_cast<void***>(binding.context)==binding.original)binding.installed=false;else if(Exchange(binding,binding.shadow.data(),binding.original))binding.installed=false;else removed=false;}
        if(removed){if(live_==state_.get())live_=nullptr;state_.reset();}return removed;
    }
};
template<unsigned Slot,class Result,class Interface,class... Args>
struct ContextHooks::Thunk<Slot,Result(STDMETHODCALLTYPE Interface::*)(Args...)> {
    inline static const char* name="";
    static Result STDMETHODCALLTYPE Call(Interface* context,Args... args){return Forward<Slot,Result>(name,context,args...);}
};
} } }
