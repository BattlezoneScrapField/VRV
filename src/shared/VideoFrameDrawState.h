#pragma once
#include "VideoFrameReadback.h"
#include "VideoFrameResources.h"
#include <d3d11_1.h>
namespace vrv { namespace video { namespace frames {
// Capture retains graphics bindings, including D3D11.1 constant-buffer ranges.
// FreezeInputs adds versions of ordinary mutable inputs. Render-generated reads
// still need the command tape's resource graph. GPU side effects refuse capture.
class DrawState {
    template<class Shader> struct Stage {
        ComPtr<Shader> shader;
        std::array<ComPtr<ID3D11ClassInstance>,D3D11_SHADER_MAX_INTERFACES> instances;
        UINT instanceCount=D3D11_SHADER_MAX_INTERFACES;
        std::array<ComPtr<ID3D11Buffer>,D3D11_COMMONSHADER_CONSTANT_BUFFER_API_SLOT_COUNT> constants;
        std::array<UINT,D3D11_COMMONSHADER_CONSTANT_BUFFER_API_SLOT_COUNT> first{},count{};
        std::array<ComPtr<ID3D11ShaderResourceView>,D3D11_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT> resources;
        std::array<ComPtr<ID3D11SamplerState>,D3D11_COMMONSHADER_SAMPLER_SLOT_COUNT> samplers;
    };
    Stage<ID3D11VertexShader> vertex_;
    Stage<ID3D11PixelShader> pixel_;
    Stage<ID3D11GeometryShader> geometry_;
    Stage<ID3D11HullShader> hull_;
    Stage<ID3D11DomainShader> domain_;
    ComPtr<ID3D11Device> device_;
    std::vector<std::shared_ptr<const ResourceVersion>> versions_;
    bool frozen_=false;
    bool ranged_=false;
    UINT uavSlots_=D3D11_PS_CS_UAV_REGISTER_COUNT;
    ComPtr<ID3D11InputLayout> layout_;
    std::array<ComPtr<ID3D11Buffer>,D3D11_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT> vertices_;
    std::array<UINT,D3D11_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT> strides_{},offsets_{};
    ComPtr<ID3D11Buffer> indices_;
    DXGI_FORMAT indexFormat_=DXGI_FORMAT_UNKNOWN;
    UINT indexOffset_=0;
    D3D11_PRIMITIVE_TOPOLOGY topology_=D3D11_PRIMITIVE_TOPOLOGY_UNDEFINED;
    ComPtr<ID3D11RasterizerState> rasterizer_;
    std::array<D3D11_VIEWPORT,D3D11_VIEWPORT_AND_SCISSORRECT_OBJECT_COUNT_PER_PIPELINE> viewports_{};
    std::array<D3D11_RECT,D3D11_VIEWPORT_AND_SCISSORRECT_OBJECT_COUNT_PER_PIPELINE> scissors_{};
    UINT viewportCount_=static_cast<UINT>(viewports_.size()),scissorCount_=static_cast<UINT>(scissors_.size());
    std::array<ComPtr<ID3D11RenderTargetView>,D3D11_SIMULTANEOUS_RENDER_TARGET_COUNT> targets_;
    ComPtr<ID3D11DepthStencilView> depth_;
    ComPtr<ID3D11BlendState> blend_;
    FLOAT blendFactor_[4]={};
    UINT sampleMask_=0xffffffff,stencilRef_=0;
    ComPtr<ID3D11DepthStencilState> depthState_;
    template<class T,size_t N,class Getter> static void Read(std::array<ComPtr<T>,N>& output,Getter get) {
        std::array<T*,N> pointers{};get(pointers.data());for(size_t i=0;i<N;++i)output[i].Attach(pointers[i]);
    }
    template<class T,size_t N> static std::array<T*,N> Raw(const std::array<ComPtr<T>,N>& input) {
        std::array<T*,N> output{};for(size_t i=0;i<N;++i)output[i]=input[i].Get();return output;
    }
    void Hold(const std::shared_ptr<const ResourceVersion>& version){for(const auto& held:versions_)if(held==version)return;versions_.push_back(version);}
    void FreezeBuffer(ComPtr<ID3D11Buffer>& buffer,ResourceVersions& resources) {
        if(!buffer)return;const auto version=resources.Read(buffer.Get());ComPtr<ID3D11Buffer> copy;Require(version->copy.As(&copy),"Use versioned graphics buffer");Hold(version);buffer=copy;
    }
    template<class Shader> void FreezeStage(Stage<Shader>& stage,ResourceVersions& resources) {
        for(auto& buffer:stage.constants)FreezeBuffer(buffer,resources);
        for(auto& view:stage.resources)if(view){ComPtr<ID3D11Resource> source;view->GetResource(&source);const auto version=resources.Read(source.Get());Hold(version);
            if(version->copy==source)continue;D3D11_SHADER_RESOURCE_VIEW_DESC desc{};view->GetDesc(&desc);ComPtr<ID3D11ShaderResourceView> copy;Require(device_->CreateShaderResourceView(version->copy.Get(),&desc,&copy),"Create versioned graphics resource view");view=copy;}
    }
public:
    // Only non-render-generated input resources are handled here. The full tape
    // must remap shader reads of render outputs through its replay resource graph.
    void FreezeInputs(ResourceVersions& resources) {
        if(!device_||frozen_)throw std::runtime_error("Graphics inputs require one unfrozen captured state.");
        for(auto& buffer:vertices_)FreezeBuffer(buffer,resources);FreezeBuffer(indices_,resources);
        FreezeStage(vertex_,resources);FreezeStage(pixel_,resources);FreezeStage(geometry_,resources);FreezeStage(hull_,resources);FreezeStage(domain_,resources);frozen_=true;
    }
    static DrawState Capture(ID3D11DeviceContext* context) {
        if(!context||context->GetType()!=D3D11_DEVICE_CONTEXT_IMMEDIATE)throw std::runtime_error("Graphics state capture requires the immediate context owner.");
        DrawState result;context->GetDevice(&result.device_);ComPtr<ID3D11DeviceContext1> extended;context->QueryInterface(IID_PPV_ARGS(&extended));result.ranged_=extended!=nullptr;
        if(result.device_->GetFeatureLevel()>=D3D_FEATURE_LEVEL_11_1)result.uavSlots_=D3D11_1_UAV_SLOT_COUNT;
        Read(result.targets_,[&](auto p){context->OMGetRenderTargets(static_cast<UINT>(result.targets_.size()),p,&result.depth_);});
        UINT targetCount=0;for(UINT i=0;i<result.targets_.size();++i)if(result.targets_[i])targetCount=i+1;
        std::array<ComPtr<ID3D11Buffer>,D3D11_SO_BUFFER_SLOT_COUNT> stream;
        Read(stream,[&](auto p){context->SOGetTargets(static_cast<UINT>(stream.size()),p);});
        for(const auto& buffer:stream)if(buffer)throw std::runtime_error("Stream-output recording requires resource/counter replay.");
        std::array<ComPtr<ID3D11UnorderedAccessView>,D3D11_1_UAV_SLOT_COUNT> writes;
        if(targetCount<result.uavSlots_)Read(writes,[&](auto p){context->OMGetRenderTargetsAndUnorderedAccessViews(0,nullptr,nullptr,targetCount,result.uavSlots_-targetCount,p+targetCount);});
        for(const auto& view:writes)if(view)throw std::runtime_error("Graphics UAV recording requires resource/counter replay.");
        ComPtr<ID3D11Predicate> predicate;BOOL conditional=FALSE;context->GetPredication(&predicate,&conditional);
        if(predicate)throw std::runtime_error("Predicated recording requires a frozen GPU query result.");
#define VRV_CAPTURE_STAGE(Prefix,Field) {auto& stage=result.Field; \
        Read(stage.instances,[&](auto p){context->Prefix##GetShader(&stage.shader,p,&stage.instanceCount);}); \
        Read(stage.constants,[&](auto p){if(extended)extended->Prefix##GetConstantBuffers1(0,static_cast<UINT>(stage.constants.size()),p,stage.first.data(),stage.count.data());else context->Prefix##GetConstantBuffers(0,static_cast<UINT>(stage.constants.size()),p);}); \
        Read(stage.resources,[&](auto p){context->Prefix##GetShaderResources(0,static_cast<UINT>(stage.resources.size()),p);}); \
        Read(stage.samplers,[&](auto p){context->Prefix##GetSamplers(0,static_cast<UINT>(stage.samplers.size()),p);}); }
        VRV_CAPTURE_STAGE(VS,vertex_);VRV_CAPTURE_STAGE(PS,pixel_);VRV_CAPTURE_STAGE(GS,geometry_);VRV_CAPTURE_STAGE(HS,hull_);VRV_CAPTURE_STAGE(DS,domain_);
#undef VRV_CAPTURE_STAGE
        context->IAGetInputLayout(&result.layout_);context->IAGetPrimitiveTopology(&result.topology_);
        Read(result.vertices_,[&](auto p){context->IAGetVertexBuffers(0,static_cast<UINT>(result.vertices_.size()),p,result.strides_.data(),result.offsets_.data());});
        context->IAGetIndexBuffer(&result.indices_,&result.indexFormat_,&result.indexOffset_);
        context->RSGetState(&result.rasterizer_);context->RSGetViewports(&result.viewportCount_,result.viewports_.data());context->RSGetScissorRects(&result.scissorCount_,result.scissors_.data());
        context->OMGetBlendState(&result.blend_,result.blendFactor_,&result.sampleMask_);context->OMGetDepthStencilState(&result.depthState_,&result.stencilRef_);return result;
    }
    void Apply(ID3D11DeviceContext* context)const {
        if(!context||!device_)throw std::runtime_error("Graphics replay needs a captured pipeline and a valid destination.");
        ComPtr<ID3D11Device> device;context->GetDevice(&device);if(device!=device_)throw std::runtime_error("Graphics replay cannot cross devices.");
        ComPtr<ID3D11DeviceContext1> extended;if(ranged_)Require(context->QueryInterface(IID_PPV_ARGS(&extended)),"Restore constant-buffer ranges");
        std::array<ID3D11UnorderedAccessView*,D3D11_1_UAV_SLOT_COUNT> noWrites{};std::array<UINT,D3D11_1_UAV_SLOT_COUNT> keep{};keep.fill(0xffffffff);
        context->OMSetRenderTargetsAndUnorderedAccessViews(0,nullptr,nullptr,0,uavSlots_,noWrites.data(),keep.data());context->SOSetTargets(0,nullptr,nullptr);context->SetPredication(nullptr,FALSE);
#define VRV_APPLY_STAGE(Prefix,Field) {const auto& stage=Field;auto instances=Raw(stage.instances);context->Prefix##SetShader(stage.shader.Get(),instances.data(),stage.instanceCount); \
        auto constants=Raw(stage.constants);if(ranged_)extended->Prefix##SetConstantBuffers1(0,static_cast<UINT>(constants.size()),constants.data(),stage.first.data(),stage.count.data());else context->Prefix##SetConstantBuffers(0,static_cast<UINT>(constants.size()),constants.data()); \
        auto resources=Raw(stage.resources);context->Prefix##SetShaderResources(0,static_cast<UINT>(resources.size()),resources.data());auto samplers=Raw(stage.samplers);context->Prefix##SetSamplers(0,static_cast<UINT>(samplers.size()),samplers.data()); }
        VRV_APPLY_STAGE(VS,vertex_);VRV_APPLY_STAGE(PS,pixel_);VRV_APPLY_STAGE(GS,geometry_);VRV_APPLY_STAGE(HS,hull_);VRV_APPLY_STAGE(DS,domain_);
#undef VRV_APPLY_STAGE
        context->IASetInputLayout(layout_.Get());context->IASetPrimitiveTopology(topology_);auto vertices=Raw(vertices_);context->IASetVertexBuffers(0,static_cast<UINT>(vertices.size()),vertices.data(),strides_.data(),offsets_.data());context->IASetIndexBuffer(indices_.Get(),indexFormat_,indexOffset_);
        context->RSSetState(rasterizer_.Get());context->RSSetViewports(viewportCount_,viewports_.data());context->RSSetScissorRects(scissorCount_,scissors_.data());
        auto targets=Raw(targets_);context->OMSetRenderTargets(static_cast<UINT>(targets.size()),targets.data(),depth_.Get());context->OMSetBlendState(blend_.Get(),blendFactor_,sampleMask_);context->OMSetDepthStencilState(depthState_.Get(),stencilRef_);
    }
};
} } }
