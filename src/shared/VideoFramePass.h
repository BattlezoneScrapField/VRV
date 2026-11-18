#pragma once
#include "VideoFrameGraph.h"
#include "VideoFrameDrawState.h"
namespace vrv { namespace video { namespace frames {
// One same-frame GPU pass. The owner forwards every native command, applies
// ResourceChanges and GraphicsInputs::Changed, then calls After in that order.
// No native destination is ever used for a recorded GPU write. Unsupported
// side effects throw; the host must fail capture while still forwarding game work.
class GraphicsPass {
    ComPtr<ID3D11DeviceContext> native_,deferred_;
    ComPtr<ID3D11Device> device_;
    ResourceVersions& versions_;
    GraphicsInputs& inputs_;
    std::shared_ptr<RenderResources> graph_;
    std::vector<std::shared_ptr<const ResourceVersion>> uploads_;
    ComPtr<ID3D11CommandList> list_;
    const DWORD owner_=GetCurrentThreadId();
    ComPtr<ID3D11Resource> readOnlyDepth_;
    struct ReadOnlyState {ComPtr<ID3D11DepthStencilState> original,mapped;};
    std::unordered_map<ID3D11DepthStencilState*,ReadOnlyState> depthStates_;
    bool finished_=false;
    std::uint64_t commands_=0;
    void Owner()const{if(GetCurrentThreadId()!=owner_||finished_)throw std::runtime_error("GPU pass commands require their active immediate-context owner.");}
    static ID3D11Device* Device(ID3D11DeviceContext* context){if(!context)throw std::runtime_error("GPU pass requires a native context.");ComPtr<ID3D11Device> device;context->GetDevice(&device);return device.Get();}
    ComPtr<ID3D11Resource> Input(ID3D11Resource* source){return inputs_.Resolve(source,versions_,graph_->Mapper());}
    void CopyCompatible(const GpuCommand& command) {
        if(graph_->Converted(command.destination)||graph_->Converted(command.source))throw std::runtime_error("Converted capture targets require an explicit shader conversion instead of a byte copy or resolve.");
    }
    void Outputs() {
        std::array<ComPtr<ID3D11RenderTargetView>,D3D11_SIMULTANEOUS_RENDER_TARGET_COUNT> targets;std::array<ID3D11RenderTargetView*,D3D11_SIMULTANEOUS_RENDER_TARGET_COUNT> original{},mapped{};ComPtr<ID3D11DepthStencilView> depth;
        native_->OMGetRenderTargets(static_cast<UINT>(original.size()),original.data(),&depth);for(size_t i=0;i<original.size();++i){targets[i].Attach(original[i]);targets[i]=graph_->Target(targets[i].Get());mapped[i]=targets[i].Get();}
        const auto mappedDepth=graph_->Depth(depth.Get());deferred_->OMSetRenderTargets(static_cast<UINT>(mapped.size()),mapped.data(),mappedDepth.Get());
    }
    void Draw(const GpuCommand& command) {
        Outputs();
        if(readOnlyDepth_){ComPtr<ID3D11DepthStencilView> view;native_->OMGetRenderTargets(0,nullptr,&view);ComPtr<ID3D11Resource> resource;if(view)view->GetResource(&resource);if(resource==readOnlyDepth_){
            ComPtr<ID3D11DepthStencilState> state;UINT reference=0;native_->OMGetDepthStencilState(&state,&reference);auto found=depthStates_.find(state.Get());if(found==depthStates_.end()){D3D11_DEPTH_STENCIL_DESC desc{};if(state)state->GetDesc(&desc);else{desc.DepthEnable=TRUE;desc.DepthWriteMask=D3D11_DEPTH_WRITE_MASK_ALL;desc.DepthFunc=D3D11_COMPARISON_LESS;desc.StencilReadMask=0xff;desc.FrontFace.StencilFailOp=desc.FrontFace.StencilDepthFailOp=desc.FrontFace.StencilPassOp=D3D11_STENCIL_OP_KEEP;desc.FrontFace.StencilFunc=D3D11_COMPARISON_ALWAYS;desc.BackFace=desc.FrontFace;}
                const auto writes=[](const D3D11_DEPTH_STENCILOP_DESC& face){return face.StencilFailOp!=D3D11_STENCIL_OP_KEEP||face.StencilDepthFailOp!=D3D11_STENCIL_OP_KEEP||face.StencilPassOp!=D3D11_STENCIL_OP_KEEP;};
                if(desc.StencilEnable&&desc.StencilWriteMask&&(writes(desc.FrontFace)||writes(desc.BackFace)))throw std::runtime_error("Stencil-modifying foreground materials require ordered stencil replay.");
                const bool wroteDepth=desc.DepthWriteMask==D3D11_DEPTH_WRITE_MASK_ALL;desc.DepthWriteMask=D3D11_DEPTH_WRITE_MASK_ZERO;desc.StencilWriteMask=0;if(wroteDepth&&desc.DepthFunc==D3D11_COMPARISON_LESS)desc.DepthFunc=D3D11_COMPARISON_LESS_EQUAL;if(wroteDepth&&desc.DepthFunc==D3D11_COMPARISON_GREATER)desc.DepthFunc=D3D11_COMPARISON_GREATER_EQUAL;
                if(depthStates_.size()>=65536)throw std::runtime_error("Final-depth state cache exceeds its budget.");ReadOnlyState mapped;mapped.original=state;Require(device_->CreateDepthStencilState(&desc,&mapped.mapped),"Create immutable final-depth test state");found=depthStates_.emplace(state.Get(),std::move(mapped)).first;}deferred_->OMSetDepthStencilState(found->second.mapped.Get(),reference);
        }else{ComPtr<ID3D11DepthStencilState> state;UINT reference=0;native_->OMGetDepthStencilState(&state,&reference);deferred_->OMSetDepthStencilState(state.Get(),reference);}}
        inputs_.Bind(deferred_.Get(),versions_,graph_->Mapper());using namespace contextslots;const auto& n=command.numbers;
        switch(command.slot){
        case DrawIndexed:deferred_->DrawIndexed(n[0],n[1],static_cast<INT>(n[2]));break;case contextslots::Draw:deferred_->Draw(n[0],n[1]);break;
        case DrawIndexedInstanced:deferred_->DrawIndexedInstanced(n[0],n[1],n[2],static_cast<INT>(n[3]),n[4]);break;case DrawInstanced:deferred_->DrawInstanced(n[0],n[1],n[2],n[3]);break;
        case DrawIndexedInstancedIndirect:case DrawInstancedIndirect:{auto resource=Input(command.source);ComPtr<ID3D11Buffer> arguments;Require(resource.As(&arguments),"Freeze indirect draw arguments");if(command.slot==DrawIndexedInstancedIndirect)deferred_->DrawIndexedInstancedIndirect(arguments.Get(),n[0]);else deferred_->DrawInstancedIndirect(arguments.Get(),n[0]);break;}
        }
    }
    void Upload(const GpuCommand& command) {
        if(graph_->Converted(command.destination))throw std::runtime_error("Native uploads cannot reinterpret a converted capture target.");
        if(command.slot==contextslots::UpdateSubresource1&&command.numbers[3])throw std::runtime_error("Flagged native uploads require explicit discard/range replay.");
        // Snapshot AFTER native upload, then copy its exact changed region. This
        // avoids the documented software-deferred UpdateSubresource box-offset bug.
        const auto snapshot=versions_.Read(command.destination,true);uploads_.push_back(snapshot);auto destination=graph_->Destination(command.destination);
        const auto* box=command.hasBox?&command.box:nullptr;deferred_->CopySubresourceRegion(destination.Get(),command.numbers[0],box?box->left:0,box?box->top:0,box?box->front:0,snapshot->copy.Get(),command.numbers[0],box);
    }
public:
    GraphicsPass(ID3D11DeviceContext* context,ResourceVersions& versions,GraphicsInputs& inputs,std::shared_ptr<RenderResources> graph={}):native_(context),versions_(versions),inputs_(inputs),graph_(graph?std::move(graph):std::make_shared<RenderResources>(versions,Device(context))) {
        if(context->GetType()!=D3D11_DEVICE_CONTEXT_IMMEDIATE)throw std::runtime_error("GPU pass requires the native immediate context.");context->GetDevice(&device_);if(graph_->Device()!=device_.Get()||!graph_->Uses(versions))throw std::runtime_error("Shared command segments require the same device and resource-version tracker.");Require(device_->CreateDeferredContext(0,&deferred_),"Create owned GPU pass context");DrawState::Capture(context).Apply(deferred_.Get());
    }
    void ReadOnlyDepth(ID3D11Resource* source){Owner();if(commands_)throw std::runtime_error("Depth replay policy must precede commands.");readOnlyDepth_=source;}
    void Replace(ID3D11Resource* source,std::shared_ptr<const ResourceVersion> replacement){Owner();if(commands_)throw std::runtime_error("Capture target routing must precede recording commands.");graph_->Replace(source,std::move(replacement));}
    void Before(const GpuCommand& command,bool includeDraw=true) {
        Owner();if(++commands_>2000000)throw std::runtime_error("Capture pass exceeds its GPU-command budget.");using namespace contextslots;const auto& n=command.numbers;
        if(command.mirror)return;
        switch(command.slot){
        case DrawIndexed:case contextslots::Draw:case DrawIndexedInstanced:case DrawInstanced:case DrawIndexedInstancedIndirect:case DrawInstancedIndirect:if(includeDraw)Draw(command);return;
        case Map:if(graph_->Contains(command.destination)&&n[1]!=D3D11_MAP_READ)throw std::runtime_error("Mapped generated input writes require explicit byte-range replay.");return;
        case Unmap:return;
        case ClearRenderTargetView:{ComPtr<ID3D11RenderTargetView> view;Require(command.view->QueryInterface(IID_PPV_ARGS(&view)),"Read native clear RTV");const auto target=graph_->Target(view.Get());deferred_->ClearRenderTargetView(target.Get(),command.values.data());return;}
        case ClearDepthStencilView:{ComPtr<ID3D11DepthStencilView> view;Require(command.view->QueryInterface(IID_PPV_ARGS(&view)),"Read native clear DSV");const auto target=graph_->Depth(view.Get());deferred_->ClearDepthStencilView(target.Get(),n[0],command.values[0],static_cast<UINT8>(n[1]));return;}
        case CopyResource:{CopyCompatible(command);const auto destination=graph_->Destination(command.destination),source=Input(command.source);deferred_->CopyResource(destination.Get(),source.Get());return;}
        case CopySubresourceRegion:case CopySubresourceRegion1:{CopyCompatible(command);const auto destination=graph_->Destination(command.destination),source=Input(command.source);const auto* box=command.hasBox?&command.box:nullptr;
            if(command.slot==CopySubresourceRegion1){ComPtr<ID3D11DeviceContext1> extended;Require(deferred_.As(&extended),"Record extended GPU copy");extended->CopySubresourceRegion1(destination.Get(),n[0],n[1],n[2],n[3],source.Get(),n[4],box,n[5]);}else deferred_->CopySubresourceRegion(destination.Get(),n[0],n[1],n[2],n[3],source.Get(),n[4],box);return;}
        case UpdateSubresource:case UpdateSubresource1:if(graph_->Converted(command.destination))throw std::runtime_error("Native uploads cannot reinterpret a converted capture target.");graph_->Destination(command.destination);return;
        case ResolveSubresource:{CopyCompatible(command);const auto destination=graph_->Destination(command.destination),source=Input(command.source);deferred_->ResolveSubresource(destination.Get(),n[0],source.Get(),n[1],static_cast<DXGI_FORMAT>(n[2]));return;}
        case GenerateMips:{ComPtr<ID3D11ShaderResourceView> source;Require(command.view->QueryInterface(IID_PPV_ARGS(&source)),"Read generated mip view");ComPtr<ID3D11Resource> resource;source->GetResource(&resource);D3D11_SHADER_RESOURCE_VIEW_DESC desc{};source->GetDesc(&desc);desc.Format=graph_->ViewFormat(resource.Get(),desc.Format);auto mapped=graph_->Destination(resource.Get());ComPtr<ID3D11ShaderResourceView> view;Require(device_->CreateShaderResourceView(mapped.Get(),&desc,&view),"Map generated mip view");deferred_->GenerateMips(view.Get());return;}
        case SetResourceMinLOD:if(graph_->Contains(command.destination)){graph_->TrackMinimumLod(command.destination);deferred_->SetResourceMinLOD(graph_->Destination(command.destination).Get(),command.values[0]);}return;
        default:throw std::runtime_error(std::string("Capture GPU command requires explicit replay support: ")+command.name);
        }
    }
    void After(const GpuCommand& command,bool wrote) {
        Owner();if(command.mirror){command.MirrorState(deferred_.Get());if(command.slot==contextslots::SOSetTargets||command.slot==contextslots::SetPredication||command.slot==contextslots::OMSetRenderTargetsAndUnorderedAccessViews)DrawState::Capture(native_.Get());return;}
        if(command.slot==contextslots::UpdateSubresource||command.slot==contextslots::UpdateSubresource1)Upload(command);
        if(command.slot==contextslots::Unmap&&wrote&&graph_->Contains(command.destination))throw std::runtime_error("A mapped graph input changed without an explicit recorded upload.");
    }
    void Finish(){Owner();Require(deferred_->FinishCommandList(FALSE,&list_),"Finish owned GPU pass");finished_=true;}
    void Execute() {
        if(GetCurrentThreadId()!=owner_||!finished_||!list_)throw std::runtime_error("GPU pass execution requires its completed list and owner.");ContextHooks::Bypass bypass;native_->ExecuteCommandList(list_.Get(),TRUE);
    }
    ComPtr<ID3D11Resource> Result(ID3D11Resource* nativeResource){if(GetCurrentThreadId()!=owner_||!finished_||!graph_->Contains(nativeResource))throw std::runtime_error("GPU output must already belong to the completed pass graph.");return graph_->Input(nativeResource);}
};
} } }
