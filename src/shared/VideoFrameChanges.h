#pragma once
#include "VideoFrameContext.h"
#include "VideoFrameResources.h"
namespace vrv { namespace video { namespace frames {
// Explicit native writes invalidate ordinary input versions after they execute.
// Draw/compute output dependencies belong to the separate generated-resource
// graph; this helper does not certify that a command is supported for replay.
class ResourceChanges {
    struct Mapping {ComPtr<ID3D11Resource> resource;UINT subresource;D3D11_MAP mode;};
    ResourceVersions& versions_;
    std::vector<Mapping> mapped_;
    const DWORD owner_=GetCurrentThreadId();
    void ModifiedView(ID3D11View* view) {
        if(!view)return;ComPtr<ID3D11Resource> resource;view->GetResource(&resource);versions_.Modified(resource.Get());
    }
public:
    explicit ResourceChanges(ResourceVersions& versions):versions_(versions){}
    bool After(const GpuCommand& command,HRESULT result) {
        if(GetCurrentThreadId()!=owner_)throw std::runtime_error("Native resource changes belong to the immediate-context owner.");
        using namespace contextslots;
        if(command.slot==Map){if(FAILED(result))return false;for(const auto& entry:mapped_)if(entry.resource.Get()==command.destination&&entry.subresource==command.numbers[0])throw std::runtime_error("A capture resource was mapped twice before Unmap.");
            if(mapped_.size()>=65536)throw std::runtime_error("Capture exceeds the outstanding-map budget.");mapped_.push_back({command.destination,command.numbers[0],static_cast<D3D11_MAP>(command.numbers[1])});return false;}
        if(command.slot==Unmap){bool write=true;for(auto it=mapped_.begin();it!=mapped_.end();++it)if(it->resource.Get()==command.destination&&it->subresource==command.numbers[0]){write=it->mode!=D3D11_MAP_READ;mapped_.erase(it);break;}
            // A map begun before capture may end inside this frame. Invalidating
            // it conservatively also avoids reusing bytes from before that map.
            if(write)versions_.Modified(command.destination);return write;}
        switch(command.slot){
        case CopyResource:case CopySubresourceRegion:case CopySubresourceRegion1:case UpdateSubresource:case UpdateSubresource1:case ResolveSubresource:case CopyStructureCount:case SetResourceMinLOD:case DiscardResource:versions_.Modified(command.destination);return true;
        case ClearRenderTargetView:case ClearDepthStencilView:case ClearUnorderedAccessViewUint:case ClearUnorderedAccessViewFloat:case GenerateMips:case DiscardView:case DiscardView1:case ClearView:ModifiedView(command.view);return true;
        }
        return false;
    }
};
} } }
