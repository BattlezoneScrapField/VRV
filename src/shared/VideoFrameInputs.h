#pragma once
#include "VideoFrameContext.h"
#include "VideoFrameResources.h"
#include <unordered_set>
namespace vrv { namespace video { namespace frames {
// The owner calls Changed AFTER native setters. Getters preserve the runtime's
// null-on-hazard behavior; replay never revives an input the native API removed.
// Keep this object alive with every recorded list: COM references alone do not
// preserve ResourceVersion's logical-byte budget reservation.
class GraphicsInputs {
    struct Stage {
        std::array<ComPtr<ID3D11Buffer>,D3D11_COMMONSHADER_CONSTANT_BUFFER_API_SLOT_COUNT> constants;
        std::array<UINT,D3D11_COMMONSHADER_CONSTANT_BUFFER_API_SLOT_COUNT> first{},count{};
        std::array<ComPtr<ID3D11ShaderResourceView>,D3D11_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT> views;
    };
    struct CachedView {ComPtr<ID3D11ShaderResourceView> original,copy;ComPtr<ID3D11Resource> resource;};
    std::array<Stage,5> stages_;
    std::array<ComPtr<ID3D11Buffer>,D3D11_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT> vertices_;
    std::array<UINT,D3D11_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT> strides_{},offsets_{};
    ComPtr<ID3D11Buffer> indices_;
    DXGI_FORMAT indexFormat_=DXGI_FORMAT_UNKNOWN;
    UINT indexOffset_=0;
    ComPtr<ID3D11DeviceContext> native_;
    ComPtr<ID3D11DeviceContext1> ranged_;
    ComPtr<ID3D11Device> device_;
    const DWORD owner_=GetCurrentThreadId();
    std::unordered_map<ID3D11ShaderResourceView*,CachedView> views_;
    std::unordered_set<const ResourceVersion*> retained_;
    std::vector<std::shared_ptr<const ResourceVersion>> versions_;
    void Owner()const{if(GetCurrentThreadId()!=owner_)throw std::runtime_error("Graphics input tracking belongs to the immediate-context owner.");}
    template<class T,size_t N,class Getter> static void Read(std::array<ComPtr<T>,N>& output,UINT start,UINT count,Getter get) {
        if(start>=N)return;count=(std::min)(count,static_cast<UINT>(N)-start);std::array<T*,N> pointers{};get(count,pointers.data());for(UINT i=0;i<count;++i)output[start+i].Attach(pointers[i]);
    }
    void Constants(unsigned stage,UINT start,UINT count) {
        auto& input=stages_.at(stage);if(start>=input.constants.size())return;
#define VRV_INPUT_CONSTANTS(Prefix) Read(input.constants,start,count,[&](UINT n,auto p){if(ranged_)ranged_->Prefix##GetConstantBuffers1(start,n,p,input.first.data()+start,input.count.data()+start);else native_->Prefix##GetConstantBuffers(start,n,p);})
        switch(stage){case 0:VRV_INPUT_CONSTANTS(VS);break;case 1:VRV_INPUT_CONSTANTS(PS);break;case 2:VRV_INPUT_CONSTANTS(GS);break;case 3:VRV_INPUT_CONSTANTS(HS);break;case 4:VRV_INPUT_CONSTANTS(DS);break;}
#undef VRV_INPUT_CONSTANTS
    }
    void Views(unsigned stage,UINT start=0,UINT count=D3D11_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT) {
        auto& input=stages_.at(stage);
#define VRV_INPUT_VIEWS(Prefix) Read(input.views,start,count,[&](UINT n,auto p){native_->Prefix##GetShaderResources(start,n,p);})
        switch(stage){case 0:VRV_INPUT_VIEWS(VS);break;case 1:VRV_INPUT_VIEWS(PS);break;case 2:VRV_INPUT_VIEWS(GS);break;case 3:VRV_INPUT_VIEWS(HS);break;case 4:VRV_INPUT_VIEWS(DS);break;}
#undef VRV_INPUT_VIEWS
    }
    void Vertices(UINT start=0,UINT count=D3D11_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT) {
        Read(vertices_,start,count,[&](UINT n,auto p){native_->IAGetVertexBuffers(start,n,p,strides_.data()+start,offsets_.data()+start);});
    }
public:
    struct Mapper {
        void* user=nullptr;
        ComPtr<ID3D11Resource> (*resource)(void*,ID3D11Resource*)=nullptr;
        DXGI_FORMAT (*viewFormat)(void*,ID3D11Resource*,DXGI_FORMAT)=nullptr;
    };
private:
    ComPtr<ID3D11Resource> Resource(ID3D11Resource* source,ResourceVersions& versions,Mapper mapper) {
        if(!source)return {};if(mapper.resource){auto mapped=mapper.resource(mapper.user,source);if(mapped){ComPtr<ID3D11Device> device;mapped->GetDevice(&device);if(device!=device_)throw std::runtime_error("Capture graph input cannot cross devices.");return mapped;}}
        auto version=versions.Read(source);if(retained_.insert(version.get()).second)versions_.push_back(version);return version->copy;
    }
    ComPtr<ID3D11Buffer> Buffer(ID3D11Buffer* source,ResourceVersions& versions,Mapper mapper) {
        ComPtr<ID3D11Buffer> result;if(source)Require(Resource(source,versions,mapper).As(&result),"Bind frozen graphics buffer");return result;
    }
    ComPtr<ID3D11ShaderResourceView> View(ID3D11ShaderResourceView* source,ResourceVersions& versions,Mapper mapper) {
        if(!source)return {};ComPtr<ID3D11Resource> resource;source->GetResource(&resource);auto mapped=Resource(resource.Get(),versions,mapper);if(mapped==resource)return source;
        // A graph owns the budget lease for generated storage. Do not leave a
        // strong mapped SRV in this longer-lived input tracker after that graph
        // and its command lists are gone: it would retain unbudgeted GPU bytes.
        if(mapper.resource&&mapper.resource(mapper.user,resource.Get())){D3D11_SHADER_RESOURCE_VIEW_DESC desc{};source->GetDesc(&desc);if(mapper.viewFormat)desc.Format=mapper.viewFormat(mapper.user,resource.Get(),desc.Format);ComPtr<ID3D11ShaderResourceView> copy;Require(device_->CreateShaderResourceView(mapped.Get(),&desc,&copy),"Create graph-owned input SRV");return copy;}
        if(views_.find(source)==views_.end()&&views_.size()>=262144)throw std::runtime_error("Capture exceeds its input-view budget.");
        auto& cached=views_[source];if(cached.original.Get()!=source||cached.resource!=mapped){D3D11_SHADER_RESOURCE_VIEW_DESC desc{};source->GetDesc(&desc);if(mapper.viewFormat)desc.Format=mapper.viewFormat(mapper.user,resource.Get(),desc.Format);ComPtr<ID3D11ShaderResourceView> copy;Require(device_->CreateShaderResourceView(mapped.Get(),&desc,&copy),"Create frozen input SRV");cached={source,copy,mapped};}return cached.copy;
    }
public:
    explicit GraphicsInputs(ID3D11DeviceContext* context):native_(context) {
        if(!context||context->GetType()!=D3D11_DEVICE_CONTEXT_IMMEDIATE)throw std::runtime_error("Graphics inputs require a native immediate context.");
        context->GetDevice(&device_);context->QueryInterface(IID_PPV_ARGS(&ranged_));Capture();
    }
    void Capture() {
        Owner();for(unsigned i=0;i<stages_.size();++i){Constants(i,0,D3D11_COMMONSHADER_CONSTANT_BUFFER_API_SLOT_COUNT);Views(i);}Vertices();native_->IAGetIndexBuffer(&indices_,&indexFormat_,&indexOffset_);
    }
    void Changed(const GpuCommand& command) {
        Owner();using namespace contextslots;const UINT start=command.numbers[0],count=command.numbers[1];
        switch(command.slot){
        case VSSetConstantBuffers:case VSSetConstantBuffers1:Constants(0,start,count);break;
        case PSSetConstantBuffers:case PSSetConstantBuffers1:Constants(1,start,count);break;
        case GSSetConstantBuffers:case GSSetConstantBuffers1:Constants(2,start,count);break;
        case HSSetConstantBuffers:case HSSetConstantBuffers1:Constants(3,start,count);break;
        case DSSetConstantBuffers:case DSSetConstantBuffers1:Constants(4,start,count);break;
        case VSSetShaderResources:Views(0,start,count);break;case PSSetShaderResources:Views(1,start,count);break;case GSSetShaderResources:Views(2,start,count);break;case HSSetShaderResources:Views(3,start,count);break;case DSSetShaderResources:Views(4,start,count);break;
        case IASetVertexBuffers:Vertices(start,count);break;case IASetIndexBuffer:native_->IAGetIndexBuffer(&indices_,&indexFormat_,&indexOffset_);break;
        case OMSetRenderTargets:case OMSetRenderTargetsAndUnorderedAccessViews:case CSSetUnorderedAccessViews:for(unsigned i=0;i<stages_.size();++i)Views(i);break;
        case ClearState:case SwapDeviceContextState:case ExecuteCommandList:Capture();break;
        }
    }
    ComPtr<ID3D11Resource> Resolve(ID3D11Resource* source,ResourceVersions& versions,Mapper mapper={}){Owner();return Resource(source,versions,mapper);}
    void Bind(ID3D11DeviceContext* destination,ResourceVersions& versions,Mapper mapper={}) {
        Owner();if(!destination||destination->GetType()!=D3D11_DEVICE_CONTEXT_DEFERRED)throw std::runtime_error("Frozen inputs bind only to an owned deferred context.");
        ComPtr<ID3D11Device> device;destination->GetDevice(&device);if(device!=device_)throw std::runtime_error("Frozen inputs cannot cross devices.");
        ComPtr<ID3D11DeviceContext1> extended;if(ranged_)Require(destination->QueryInterface(IID_PPV_ARGS(&extended)),"Bind frozen constant-buffer ranges");
        std::array<ComPtr<ID3D11Buffer>,D3D11_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT> heldVertices;std::array<ID3D11Buffer*,D3D11_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT> vertices{};
        for(size_t i=0;i<vertices.size();++i){heldVertices[i]=Buffer(vertices_[i].Get(),versions,mapper);vertices[i]=heldVertices[i].Get();}
        destination->IASetVertexBuffers(0,static_cast<UINT>(vertices.size()),vertices.data(),strides_.data(),offsets_.data());auto indices=Buffer(indices_.Get(),versions,mapper);destination->IASetIndexBuffer(indices.Get(),indexFormat_,indexOffset_);
        for(unsigned i=0;i<stages_.size();++i){const auto& input=stages_[i];std::array<ComPtr<ID3D11Buffer>,D3D11_COMMONSHADER_CONSTANT_BUFFER_API_SLOT_COUNT> heldConstants;std::array<ID3D11Buffer*,D3D11_COMMONSHADER_CONSTANT_BUFFER_API_SLOT_COUNT> constants{};
            std::array<ComPtr<ID3D11ShaderResourceView>,D3D11_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT> heldViews;std::array<ID3D11ShaderResourceView*,D3D11_COMMONSHADER_INPUT_RESOURCE_SLOT_COUNT> views{};
            for(size_t j=0;j<constants.size();++j){heldConstants[j]=Buffer(input.constants[j].Get(),versions,mapper);constants[j]=heldConstants[j].Get();}
            for(size_t j=0;j<views.size();++j){heldViews[j]=View(input.views[j].Get(),versions,mapper);views[j]=heldViews[j].Get();}
#define VRV_BIND_INPUTS(Prefix) if(extended)extended->Prefix##SetConstantBuffers1(0,static_cast<UINT>(constants.size()),constants.data(),input.first.data(),input.count.data());else destination->Prefix##SetConstantBuffers(0,static_cast<UINT>(constants.size()),constants.data());destination->Prefix##SetShaderResources(0,static_cast<UINT>(views.size()),views.data())
            switch(i){case 0:VRV_BIND_INPUTS(VS);break;case 1:VRV_BIND_INPUTS(PS);break;case 2:VRV_BIND_INPUTS(GS);break;case 3:VRV_BIND_INPUTS(HS);break;case 4:VRV_BIND_INPUTS(DS);break;}
#undef VRV_BIND_INPUTS
        }
    }
};
} } }
