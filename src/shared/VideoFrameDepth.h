#pragma once
#include "VideoFrameResources.h"
#include "VideoFrameDepthShaders.h"
#include "VideoFrameDrawState.h"
namespace vrv { namespace video { namespace frames {
// A data pass: RGB contain the same scalar, alpha is one. No color transfer.
// Projection uses the native row-vector convention; preserve it with the frame.
inline FloatImage DepthImage(unsigned width,unsigned height,const std::vector<float>& deviceDepth,const Camera& camera,const DepthSettings& settings) {
    settings.Validate();const auto count=ImageBytes(width,height)/4;if(deviceDepth.size()!=count)throw std::runtime_error("Depth sample count does not match the frame.");
    double inverse[4][8]{};
    if(settings.encoding!=DepthEncoding::Device){
        for(unsigned r=0;r<4;++r)for(unsigned c=0;c<4;++c){const auto value=camera.projection[r*4+c];if(!std::isfinite(value))throw std::runtime_error("Depth projection must be finite.");inverse[r][c]=value;inverse[r][c+4]=r==c?1:0;}
        for(unsigned c=0;c<4;++c){unsigned pivot=c;for(unsigned r=c+1;r<4;++r)if(std::abs(inverse[r][c])>std::abs(inverse[pivot][c]))pivot=r;
            if(std::abs(inverse[pivot][c])<1e-15)throw std::runtime_error("Depth projection is singular.");if(pivot!=c)for(unsigned j=0;j<8;++j)std::swap(inverse[c][j],inverse[pivot][j]);
            const double scale=inverse[c][c];for(auto& value:inverse[c])value/=scale;
            for(unsigned r=0;r<4;++r)if(r!=c){const double scaleRow=inverse[r][c];for(unsigned j=0;j<8;++j)inverse[r][j]-=scaleRow*inverse[c][j];}
        }
    }
    FloatImage image;image.width=width;image.height=height;image.rgba.resize(FloatValues(width,height));
    for(size_t i=0;i<count;++i){double depth=deviceDepth[i];if(!std::isfinite(depth)||depth<0||depth>1)throw std::runtime_error("Device depth must be finite within zero and one.");
        if(settings.encoding!=DepthEncoding::Device){const double clip[]={2*(static_cast<double>(i%width)+.5)/width-1,1-2*(static_cast<double>(i/width)+.5)/height,depth,1};double z=0,w=0;
            for(unsigned r=0;r<4;++r){z+=clip[r]*inverse[r][6];w+=clip[r]*inverse[r][7];}
            // Infinite projection endpoints represent background at the chosen far distance.
            depth=std::abs(w)<1e-15?settings.farDistance:std::abs(z/w);
            if(settings.encoding==DepthEncoding::Range)depth=(std::max)(0.0,(std::min)(1.0,(depth-settings.nearDistance)/(settings.farDistance-settings.nearDistance)));
        }
        if(settings.invert)depth=1-depth;if(!std::isfinite(depth)||depth>(std::numeric_limits<float>::max)())throw std::runtime_error("Depth cannot be represented as float32.");
        const auto value=static_cast<float>(depth);image.rgba[i*4]=image.rgba[i*4+1]=image.rgba[i*4+2]=value;image.rgba[i*4+3]=1;
    }return image;
}
class DepthReadback {
    std::shared_ptr<ResourceBudget> budget_;
    ComPtr<ID3D11Texture2D> Select(ID3D11DeviceContext* context,ID3D11Texture2D* source,D3D11_TEXTURE2D_DESC desc,DXGI_FORMAT viewFormat,DepthSamples samples,ResourceVersions& versions,std::vector<std::shared_ptr<const ResourceVersion>>& storage) {
        ComPtr<ID3D11Device> device;context->GetDevice(&device);desc.BindFlags=D3D11_BIND_DEPTH_STENCIL|D3D11_BIND_SHADER_RESOURCE;desc.MiscFlags=0;
        const auto input=versions.Blank2D(desc);storage.push_back(input);context->CopyResource(input->copy.Get(),source);
        D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc{};srvDesc.Format=viewFormat;srvDesc.ViewDimension=D3D11_SRV_DIMENSION_TEXTURE2DMS;ComPtr<ID3D11ShaderResourceView> srv;Require(device->CreateShaderResourceView(input->copy.Get(),&srvDesc,&srv),"Read owned multisample depth");
        desc.Format=DXGI_FORMAT_R32_FLOAT;desc.SampleDesc.Count=1;desc.SampleDesc.Quality=0;desc.BindFlags=D3D11_BIND_RENDER_TARGET;
        const auto output=versions.Blank2D(desc);storage.push_back(output);ComPtr<ID3D11RenderTargetView> target;Require(device->CreateRenderTargetView(output->copy.Get(),nullptr,&target),"Create selected depth target");
        ComPtr<ID3D11VertexShader> vertex;ComPtr<ID3D11PixelShader> pixel;Require(device->CreateVertexShader(depthshaders::Vertex,sizeof(depthshaders::Vertex),nullptr,&vertex),"Create depth selection vertex shader");Require(device->CreatePixelShader(depthshaders::Pixel,sizeof(depthshaders::Pixel),nullptr,&pixel),"Create depth sample selection shader");
        const UINT policy[]={static_cast<UINT>(samples),0,0,0};D3D11_BUFFER_DESC cbDesc{};cbDesc.ByteWidth=sizeof(policy);cbDesc.Usage=D3D11_USAGE_IMMUTABLE;cbDesc.BindFlags=D3D11_BIND_CONSTANT_BUFFER;D3D11_SUBRESOURCE_DATA initial{};initial.pSysMem=policy;ComPtr<ID3D11Buffer> constant;Require(device->CreateBuffer(&cbDesc,&initial,&constant),"Create depth sample policy");
        const bool immediate=(device->GetCreationFlags()&D3D11_CREATE_DEVICE_SINGLETHREADED)!=0;ComPtr<ID3D11DeviceContext> deferred;
        std::unique_ptr<DrawState> saved;if(immediate){saved=std::make_unique<DrawState>(DrawState::Capture(context));deferred=context;}else{Require(device->CreateDeferredContext(0,&deferred),"Create isolated depth selection context");deferred->ClearState();}
        D3D11_RASTERIZER_DESC rasterDesc{};rasterDesc.FillMode=D3D11_FILL_SOLID;rasterDesc.CullMode=D3D11_CULL_NONE;rasterDesc.DepthClipEnable=TRUE;ComPtr<ID3D11RasterizerState> raster;Require(device->CreateRasterizerState(&rasterDesc,&raster),"Create depth selection rasterizer");
        // The immediate fallback touches graphics bindings only. ClearState
        // would also discard compute bindings that DrawState does not own.
        try{deferred->IASetInputLayout(nullptr);deferred->GSSetShader(nullptr,nullptr,0);deferred->HSSetShader(nullptr,nullptr,0);deferred->DSSetShader(nullptr,nullptr,0);deferred->RSSetState(raster.Get());deferred->OMSetBlendState(nullptr,nullptr,0xffffffff);deferred->OMSetDepthStencilState(nullptr,0);deferred->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);deferred->VSSetShader(vertex.Get(),nullptr,0);deferred->PSSetShader(pixel.Get(),nullptr,0);ID3D11ShaderResourceView* view=srv.Get();deferred->PSSetShaderResources(0,1,&view);ID3D11Buffer* cb=constant.Get();deferred->PSSetConstantBuffers(0,1,&cb);ID3D11RenderTargetView* rtv=target.Get();deferred->OMSetRenderTargets(1,&rtv,nullptr);
        D3D11_VIEWPORT viewport{};viewport.Width=static_cast<float>(desc.Width);viewport.Height=static_cast<float>(desc.Height);viewport.MaxDepth=1;deferred->RSSetViewports(1,&viewport);deferred->Draw(3,0);if(!immediate){ComPtr<ID3D11CommandList> list;Require(deferred->FinishCommandList(FALSE,&list),"Finish isolated depth selection");context->ExecuteCommandList(list.Get(),TRUE);}}
        catch(...){if(saved)saved->Apply(context);throw;}if(saved)saved->Apply(context);
        ComPtr<ID3D11Texture2D> result;Require(output->copy.As(&result),"Read selected sample texture");return result;
    }
public:
    explicit DepthReadback(std::shared_ptr<ResourceBudget> budget=std::make_shared<ResourceBudget>(512ULL*1024*1024)):budget_(std::move(budget)){if(!budget_)throw std::runtime_error("Depth readback requires its GPU working-memory budget.");}
    std::vector<float> Copy(ID3D11DeviceContext* context,ID3D11Texture2D* source,DepthSamples samples=DepthSamples::First) {
        if(samples!=DepthSamples::First&&samples!=DepthSamples::Minimum&&samples!=DepthSamples::Maximum)throw std::runtime_error("Unknown depth sample policy.");
        if(!context||!source||context->GetType()!=D3D11_DEVICE_CONTEXT_IMMEDIATE)throw std::runtime_error("Depth readback requires an immediate context and scene depth texture.");
        ComPtr<ID3D11Device> device,sourceDevice;context->GetDevice(&device);source->GetDevice(&sourceDevice);if(device!=sourceDevice)throw std::runtime_error("Depth cannot cross devices.");
        D3D11_TEXTURE2D_DESC desc{};source->GetDesc(&desc);ImageBytes(desc.Width,desc.Height);if(!desc.SampleDesc.Count||desc.SampleDesc.Count>32||desc.ArraySize!=1||desc.MipLevels!=1)throw std::runtime_error("Depth readback requires an explicit MSAA/subresource policy.");
        DXGI_FORMAT viewFormat=DXGI_FORMAT_R32_FLOAT;unsigned bytes=4;enum Layout{U16,U24,F32} layout=F32;
        switch(desc.Format){case DXGI_FORMAT_D16_UNORM:case DXGI_FORMAT_R16_TYPELESS:desc.Format=DXGI_FORMAT_R16_TYPELESS;viewFormat=DXGI_FORMAT_R16_UNORM;bytes=2;layout=U16;break;
        case DXGI_FORMAT_D24_UNORM_S8_UINT:case DXGI_FORMAT_R24G8_TYPELESS:desc.Format=DXGI_FORMAT_R24G8_TYPELESS;viewFormat=DXGI_FORMAT_R24_UNORM_X8_TYPELESS;layout=U24;break;
        case DXGI_FORMAT_D32_FLOAT:case DXGI_FORMAT_R32_TYPELESS:desc.Format=DXGI_FORMAT_R32_TYPELESS;break;
        case DXGI_FORMAT_D32_FLOAT_S8X24_UINT:case DXGI_FORMAT_R32G8X24_TYPELESS:desc.Format=DXGI_FORMAT_R32G8X24_TYPELESS;viewFormat=DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS;bytes=8;break;
        default:throw std::runtime_error("Unsupported native depth layout.");}
        ResourceVersions versions(context,budget_);std::vector<std::shared_ptr<const ResourceVersion>> storage;ComPtr<ID3D11Texture2D> selected;
        if(desc.SampleDesc.Count>1){selected=Select(context,source,desc,viewFormat,samples,versions,storage);selected->GetDesc(&desc);source=selected.Get();layout=F32;bytes=4;}
        std::vector<float> result(ImageBytes(desc.Width,desc.Height)/4);const auto stage=versions.Staging2D(desc);ComPtr<ID3D11Texture2D> staging;Require(stage->copy.As(&staging),"Read budgeted depth staging");context->CopyResource(staging.Get(),source);
        D3D11_MAPPED_SUBRESOURCE mapped{};Require(context->Map(staging.Get(),0,D3D11_MAP_READ,0,&mapped),"Map scene Z-depth");
        if(!mapped.pData||mapped.RowPitch<desc.Width*bytes){context->Unmap(staging.Get(),0);throw std::runtime_error("Invalid depth row layout.");}
        for(unsigned y=0;y<desc.Height;++y)for(unsigned x=0;x<desc.Width;++x){const auto* from=static_cast<const unsigned char*>(mapped.pData)+static_cast<size_t>(y)*mapped.RowPitch+x*bytes;float depth=0;
            if(layout==F32)memcpy(&depth,from,4);else if(layout==U16){std::uint16_t value=0;memcpy(&value,from,2);depth=static_cast<float>(value)/65535.f;}else{std::uint32_t value=0;memcpy(&value,from,4);depth=static_cast<float>(value&0xffffff)/16777215.f;}result[static_cast<size_t>(y)*desc.Width+x]=depth;}
        context->Unmap(staging.Get(),0);return result;
    }
};
} } }
