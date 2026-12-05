#include "VideoFrameExport.h"
#include "VideoFrameReadback.h"
#include "VideoFrameAudio.h"
#include "VideoFrameTimeline.h"
#include "VideoFrameRecorder.h"
#include "EngineFrameCapture.h"
#include "PerformanceCapture.h"
#include "VideoFrameDrawState.h"
#include "VideoFrameResources.h"
#include "VideoFrameCategories.h"
#include "EngineFrameLayers.h"
#include "VideoFrameContext.h"
#include "EngineFrameCamera.h"
#include "VideoFrameInputs.h"
#include "VideoFrameChanges.h"
#include "VideoFrameGraph.h"
#include "VideoFramePass.h"
#include "VideoFrameExr.h"
#include "VideoFrameOwner.h"
#include "VideoFrameDepth.h"
#include "VideoFrameScene.h"
#include "VideoFrameTape.h"
#include "VideoFrameCapture.h"
#include "EngineFrameTargets.h"
#include "VideoFrameSession.h"
#include <cstdio>
#include <cstdlib>
#include <iterator>
#include <d3dcompiler.h>
#pragma comment(lib,"d3dcompiler.lib")
using namespace vrv::video::frames;
static unsigned checks=0;
static void Check(bool ok,const char* why){++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
template<class F> static void Reject(F action,const char* why){bool rejected=false;try{action();}catch(const std::exception&){rejected=true;}Check(rejected,why);}
static std::string Read(const fs::path& path){std::ifstream in(path,std::ios::binary);Check(!!in,"read output artifact");return {std::istreambuf_iterator<char>(in),{}};}
static std::uint64_t Unsigned(const std::string& text,size_t offset,unsigned bytes){std::uint64_t value=0;for(unsigned i=0;i<bytes;++i)value|=static_cast<std::uint64_t>(static_cast<unsigned char>(text.at(offset+i)))<<(8*i);return value;}
static Image Decode(const fs::path& path) {
    const HRESULT initialized=CoInitializeEx(nullptr,COINIT_MULTITHREADED);if(FAILED(initialized)&&initialized!=RPC_E_CHANGED_MODE)Require(initialized,"Initialize independent PNG decoder apartment");
    struct Apartment {HRESULT initialized;~Apartment(){if(SUCCEEDED(initialized))CoUninitialize();}} apartment{initialized};
    ComPtr<IWICImagingFactory> factory;ComPtr<IWICBitmapDecoder> decoder;ComPtr<IWICBitmapFrameDecode> frame;ComPtr<IWICFormatConverter> convert;
    Require(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&factory)),"Test decoder");
    Require(factory->CreateDecoderFromFilename(path.c_str(),nullptr,GENERIC_READ,WICDecodeMetadataCacheOnLoad,&decoder),"Read produced PNG");
    Require(decoder->GetFrame(0,&frame),"Read produced PNG frame");Image result;Require(frame->GetSize(&result.width,&result.height),"Read PNG size");
    Require(factory->CreateFormatConverter(&convert),"Create PNG decode converter");
    Require(convert->Initialize(frame.Get(),GUID_WICPixelFormat32bppBGRA,WICBitmapDitherTypeNone,nullptr,0,WICBitmapPaletteTypeCustom),"Decode straight BGRA");
    result.bgra.resize(ImageBytes(result.width,result.height));
    Require(convert->CopyPixels(nullptr,result.width*4,static_cast<UINT>(result.bgra.size()),result.bgra.data()),"Decode PNG pixels");return result;
}
static void DepthCaptureTests() {
    ComPtr<ID3D11Device> device;ComPtr<ID3D11DeviceContext> context;D3D_FEATURE_LEVEL level{};Require(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&device,&level,&context),"Create real depth oracle");
    DepthReadback readback;Camera camera;camera.projection[0]=camera.projection[5]=1;camera.projection[10]=1.1f;camera.projection[11]=1;camera.projection[14]=-1.1f;
    DepthSettings settings;settings.nearDistance=1;settings.farDistance=11;
    for(auto format:{DXGI_FORMAT_D16_UNORM,DXGI_FORMAT_D24_UNORM_S8_UINT,DXGI_FORMAT_D32_FLOAT,DXGI_FORMAT_D32_FLOAT_S8X24_UINT}){
        D3D11_TEXTURE2D_DESC desc{};desc.Width=7;desc.Height=3;desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;desc.Format=format;desc.BindFlags=D3D11_BIND_DEPTH_STENCIL;ComPtr<ID3D11Texture2D> depth;ComPtr<ID3D11DepthStencilView> view;
        Require(device->CreateTexture2D(&desc,nullptr,&depth),"Create actual scene depth texture");Require(device->CreateDepthStencilView(depth.Get(),nullptr,&view),"Create actual depth view");context->ClearDepthStencilView(view.Get(),D3D11_CLEAR_DEPTH,.5f,0);const auto raw=readback.Copy(context.Get(),depth.Get());
        for(auto value:raw)Check(std::abs(value-.5f)<.00002f,"actual padded depth readback retains depth across four native formats");
        settings.encoding=DepthEncoding::Camera;settings.invert=false;const auto image=DepthImage(7,3,raw,camera,settings);for(size_t i=0;i<raw.size();++i)Check(std::abs(image.rgba[i*4]-1.8333333f)<.0001f&&image.rgba[i*4+1]==image.rgba[i*4]&&image.rgba[i*4+3]==1,"Z pass reconstructs axial scene distance from actual projection and native GPU depth");
    }
    settings.encoding=DepthEncoding::Range;settings.invert=true;auto range=DepthImage(3,1,{0,.55f,1},camera,settings);Check(std::abs(range.rgba[0]-1)<1e-6&&std::abs(range.rgba[4]-.9f)<1e-6&&std::abs(range.rgba[8])<1e-6,"near/far normalization and inversion retain expected depth ramp");
    settings.encoding=DepthEncoding::Device;auto raw=DepthImage(3,1,{0,.25f,1},Camera{},settings);Check(raw.rgba[0]==1&&raw.rgba[4]==.75f&&raw.rgba[8]==0,"raw device Z and inversion do not require a camera projection");
    settings.encoding=DepthEncoding::Camera;Reject([&]{DepthImage(1,1,{.5f},camera,settings);},"distance inversion refuses ambiguous units");settings.invert=false;Reject([&]{DepthImage(1,1,{.5f},Camera{},settings);},"singular depth projection refuses");settings.farDistance=settings.nearDistance;Reject([&]{settings.Validate();},"depth range must increase");
    settings.farDistance=11;settings.nearDistance=1;
    Camera reverse=camera;reverse.projection[10]=-.1f;reverse.projection[14]=1.1f;auto reversed=DepthImage(3,1,{1,.45f,0},reverse,settings);Check(std::abs(reversed.rgba[0]-1)<1e-6&&std::abs(reversed.rgba[4]-2)<1e-6&&std::abs(reversed.rgba[8]-11)<.00001f,"reverse-Z uses the actual projection instead of assuming a forward depth formula");
    Camera ortho;ortho.projection[0]=ortho.projection[5]=ortho.projection[15]=1;ortho.projection[10]=.1f;ortho.projection[14]=-.1f;auto orthographic=DepthImage(1,1,{.5f},ortho,settings);Check(std::abs(orthographic.rgba[0]-6)<.00001f,"orthographic camera depth reconstruction retains distance units");
    Reject([&]{DepthImage(1,1,{-1},camera,settings);},"negative hardware depth refuses");Reject([&]{DepthImage(1,1,{(std::numeric_limits<float>::quiet_NaN)()},camera,settings);},"nonfinite depth refuses");Reject([&]{DepthImage(2,1,{.5f},camera,settings);},"depth shape mismatch refuses");
    settings.samples=static_cast<DepthSamples>(-1);Reject([&]{settings.Validate();},"unknown depth sample policy refuses");
    std::printf("Z depth: actual D16/D24/D32/D32S8 GPU readback, camera reconstruction, range/invert and data-pass alpha PASS\n");
}
static void DepthMultisampleTests() {
    for(UINT creationFlags:{0U,static_cast<UINT>(D3D11_CREATE_DEVICE_SINGLETHREADED)}) {
    ComPtr<ID3D11Device> device;ComPtr<ID3D11DeviceContext> context;D3D_FEATURE_LEVEL level{};Require(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,creationFlags,nullptr,0,D3D11_SDK_VERSION,&device,&level,&context),"Create multisample Z oracle");
    const char* vertex="float4 main(uint id:SV_VertexID):SV_Position {float2 p=float2((id<<1)&2,id&2);return float4(p*float2(2,-2)+float2(-1,1),0,1);}";
    const char* pixel="cbuffer Depth:register(b0){float4 z;}float main():SV_Depth{return z.x;}";ComPtr<ID3DBlob> vs,ps,error;Require(D3DCompile(vertex,strlen(vertex),nullptr,nullptr,nullptr,"main","vs_4_0",0,0,&vs,&error),"Compile independent depth VS");Require(D3DCompile(pixel,strlen(pixel),nullptr,nullptr,nullptr,"main","ps_4_0",0,0,&ps,&error),"Compile independent depth PS");ComPtr<ID3D11VertexShader> vertexShader;ComPtr<ID3D11PixelShader> pixelShader;Require(device->CreateVertexShader(vs->GetBufferPointer(),vs->GetBufferSize(),nullptr,&vertexShader),"Create depth oracle VS");Require(device->CreatePixelShader(ps->GetBufferPointer(),ps->GetBufferSize(),nullptr,&pixelShader),"Create depth oracle PS");
    D3D11_BUFFER_DESC cbDesc{};cbDesc.ByteWidth=16;cbDesc.BindFlags=D3D11_BIND_CONSTANT_BUFFER;ComPtr<ID3D11Buffer> constant;Require(device->CreateBuffer(&cbDesc,nullptr,&constant),"Create independent per-sample Z constant");D3D11_DEPTH_STENCIL_DESC stateDesc{};stateDesc.DepthEnable=TRUE;stateDesc.DepthWriteMask=D3D11_DEPTH_WRITE_MASK_ALL;stateDesc.DepthFunc=D3D11_COMPARISON_ALWAYS;ComPtr<ID3D11DepthStencilState> state;Require(device->CreateDepthStencilState(&stateDesc,&state),"Create actual sample writer depth state");
    D3D11_RASTERIZER_DESC rasterDesc{};rasterDesc.FillMode=D3D11_FILL_SOLID;rasterDesc.CullMode=D3D11_CULL_NONE;rasterDesc.DepthClipEnable=TRUE;rasterDesc.MultisampleEnable=TRUE;ComPtr<ID3D11RasterizerState> raster;Require(device->CreateRasterizerState(&rasterDesc,&raster),"Create multisample depth rasterizer");
    for(auto format:{DXGI_FORMAT_D16_UNORM,DXGI_FORMAT_D24_UNORM_S8_UINT,DXGI_FORMAT_D32_FLOAT,DXGI_FORMAT_D32_FLOAT_S8X24_UINT})for(UINT samples:{2U,4U,8U}) {
        context->ClearState();D3D11_TEXTURE2D_DESC desc{};desc.Width=7;desc.Height=3;desc.MipLevels=desc.ArraySize=1;desc.SampleDesc.Count=samples;desc.Format=format;desc.BindFlags=D3D11_BIND_DEPTH_STENCIL;ComPtr<ID3D11Texture2D> depth;ComPtr<ID3D11DepthStencilView> view;Require(device->CreateTexture2D(&desc,nullptr,&depth),"Create actual 4x scene Z buffer");Require(device->CreateDepthStencilView(depth.Get(),nullptr,&view),"Create multisampled depth DSV");context->ClearDepthStencilView(view.Get(),D3D11_CLEAR_DEPTH,1,0);context->OMSetRenderTargets(0,nullptr,view.Get());context->OMSetDepthStencilState(state.Get(),0x51);context->VSSetShader(vertexShader.Get(),nullptr,0);context->PSSetShader(pixelShader.Get(),nullptr,0);context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);context->RSSetState(raster.Get());ID3D11Buffer* cb=constant.Get();context->PSSetConstantBuffers(0,1,&cb);D3D11_VIEWPORT viewport{};viewport.Width=7;viewport.Height=3;viewport.MaxDepth=1;context->RSSetViewports(1,&viewport);
        const float values[]={.75f,.25f,.5f,1};for(UINT i=0;i<samples;++i){const float z[]={values[i%4],0,0,0};context->UpdateSubresource(constant.Get(),0,nullptr,z,0,0);context->OMSetBlendState(nullptr,nullptr,1U<<i);context->Draw(3,0);}
        context->CSSetConstantBuffers(3,1,&cb);const float factors[]={.1f,.2f,.3f,.4f};context->OMSetBlendState(nullptr,factors,5);
        auto budget=std::make_shared<ResourceBudget>(2048);DepthReadback readback(budget);
        for(auto selection:{DepthSamples::First,DepthSamples::Minimum,DepthSamples::Maximum}){const auto pixels=readback.Copy(context.Get(),depth.Get(),selection);const float expected=selection==DepthSamples::First?.75f:selection==DepthSamples::Minimum?.25f:samples==2?.75f:1;for(float actual:pixels)Check(std::abs(actual-expected)<.00002f,"actual per-sample writes prove first/minimum/maximum Z selection without depth averaging");Check(budget->used.load()==0,"sample-selection scratch and staging release every shared GPU budget lease");}
        ComPtr<ID3D11DepthStencilView> restoredDepth;context->OMGetRenderTargets(0,nullptr,&restoredDepth);ComPtr<ID3D11PixelShader> restoredShader;context->PSGetShader(&restoredShader,nullptr,nullptr);UINT mask=0;float restoredFactors[4]{};context->OMGetBlendState(nullptr,restoredFactors,&mask);Check(restoredDepth==view&&restoredShader==pixelShader&&mask==5&&!memcmp(factors,restoredFactors,sizeof(factors)),"isolated depth selection restores native DSV, shader, sample mask and blend factors");
        ComPtr<ID3D11Buffer> computeConstant;context->CSGetConstantBuffers(3,1,&computeConstant);Check(computeConstant==constant,"single-threaded depth selection preserves untouched compute bindings outside the graphics snapshot");
        const auto repeated=readback.Copy(context.Get(),depth.Get(),DepthSamples::First);for(float actual:repeated)Check(std::abs(actual-.75f)<.00002f,"repeated depth selection leaves native first-sample bytes unchanged");
        auto limited=std::make_shared<ResourceBudget>(1);DepthReadback bounded(limited);Reject([&]{bounded.Copy(context.Get(),depth.Get());},"oversized MSAA scratch refuses before native depth mutation");Check(limited->used.load()==0,"failed sample-selection allocation releases all reservations");
        const auto textureBytes=TextureBytes(format,7,3,1,1,1,samples);auto almost=std::make_shared<ResourceBudget>(textureBytes+84);DepthReadback lateFailure(almost);Reject([&]{lateFailure.Copy(context.Get(),depth.Get());},"staging allocation refuses when copied MSAA source and selected output exhaust the shared budget");Check(almost->used.load()==0,"late staging failure releases both earlier GPU allocations");
        context->ClearDepthStencilView(view.Get(),D3D11_CLEAR_DEPTH,.375f,0);for(auto selection:{DepthSamples::Minimum,DepthSamples::Maximum})for(float actual:readback.Copy(context.Get(),depth.Get(),selection))Check(std::abs(actual-.375f)<.00002f,"new native depth generation replaces all earlier sample selections");
    }
    }
    std::printf("Multisample Z: real four-format per-sample writes, explicit first/min/max, unchanged native bindings and bounded GPU scratch PASS\n");
}
struct TapeTrace {
    SemanticTape& tape;Layer category=World;std::exception_ptr error;
    static void Before(void* user,ID3D11DeviceContext*,const GpuCommand& command)noexcept{auto& self=*static_cast<TapeTrace*>(user);if(self.error)return;try{self.tape.Before(command,self.category);}catch(...){self.error=std::current_exception();}}
    static void After(void* user,ID3D11DeviceContext*,const GpuCommand& command,HRESULT result)noexcept{auto& self=*static_cast<TapeTrace*>(user);if(self.error)return;try{self.tape.After(command,result);}catch(...){self.error=std::current_exception();}}
};
static void SemanticTapeTests(const fs::path& root,const fs::path& fixture) {
    ComPtr<ID3D11Device> device;ComPtr<ID3D11DeviceContext> context;D3D_FEATURE_LEVEL level{};Require(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&device,&level,&context),"Create actual semantic tape oracle");
    const char* vertex="float4 main(uint id:SV_VertexID):SV_Position{float2 p=float2((id<<1)&2,id&2);return float4(p*float2(2,-2)+float2(-1,1),0,1);}";
    const char* pixel="cbuffer Material:register(b0){float4 color;float4 distance;}Texture2D dependency:register(t7);struct Output{float4 color:SV_Target;float depth:SV_Depth;};Output main(){Output o;o.color=color+dependency.Load(int3(0,0,0))*distance.y;o.depth=distance.x;return o;}";ComPtr<ID3DBlob> vs,ps,error;Require(D3DCompile(vertex,strlen(vertex),nullptr,nullptr,nullptr,"main","vs_4_0",0,0,&vs,&error),"Compile semantic oracle VS");Require(D3DCompile(pixel,strlen(pixel),nullptr,nullptr,nullptr,"main","ps_4_0",0,0,&ps,&error),"Compile semantic oracle PS");ComPtr<ID3D11VertexShader> vertexShader;ComPtr<ID3D11PixelShader> pixelShader;Require(device->CreateVertexShader(vs->GetBufferPointer(),vs->GetBufferSize(),nullptr,&vertexShader),"Create semantic VS");Require(device->CreatePixelShader(ps->GetBufferPointer(),ps->GetBufferSize(),nullptr,&pixelShader),"Create semantic PS");
    D3D11_TEXTURE2D_DESC desc{};desc.Width=8;desc.Height=4;desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;desc.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;desc.BindFlags=D3D11_BIND_RENDER_TARGET;ComPtr<ID3D11Texture2D> color,depth;ComPtr<ID3D11RenderTargetView> rtv;ComPtr<ID3D11DepthStencilView> dsv;Require(device->CreateTexture2D(&desc,nullptr,&color),"Create native HDR main color");Require(device->CreateRenderTargetView(color.Get(),nullptr,&rtv),"Create semantic main RTV");desc.Format=DXGI_FORMAT_D32_FLOAT;desc.BindFlags=D3D11_BIND_DEPTH_STENCIL;Require(device->CreateTexture2D(&desc,nullptr,&depth),"Create semantic final depth");Require(device->CreateDepthStencilView(depth.Get(),nullptr,&dsv),"Create semantic main DSV");D3D11_BUFFER_DESC cbDesc{};cbDesc.ByteWidth=32;cbDesc.BindFlags=D3D11_BIND_CONSTANT_BUFFER;ComPtr<ID3D11Buffer> cb;Require(device->CreateBuffer(&cbDesc,nullptr,&cb),"Create mutable material source");
    auto auxDesc=desc;auxDesc.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;auxDesc.BindFlags=D3D11_BIND_RENDER_TARGET|D3D11_BIND_SHADER_RESOURCE;ComPtr<ID3D11Texture2D> aux;ComPtr<ID3D11RenderTargetView> auxView;ComPtr<ID3D11ShaderResourceView> auxRead;Require(device->CreateTexture2D(&auxDesc,nullptr,&aux),"Create incremental generated auxiliary target");Require(device->CreateRenderTargetView(aux.Get(),nullptr,&auxView),"Create generated dependency RTV");Require(device->CreateShaderResourceView(aux.Get(),nullptr,&auxRead),"Create generated dependency SRV");const float seed[]={0,0,.125f,0};context->ClearRenderTargetView(auxView.Get(),seed);
    auto budget=std::make_shared<ResourceBudget>(1024*1024);auto producer=std::make_unique<SemanticTape>(context.Get(),color.Get(),depth.Get(),1,budget);auto& tape=*producer;Reject([&]{tape.CameraData();},"unfinished semantic sources cannot enter the writer bridge");TapeTrace trace{tape};ContextHooks hooks;Check(hooks.Install(context.Get(),{&trace,TapeTrace::Before,TapeTrace::After}),"observe actual native semantic commands");hooks.Enable(true);
    const float black[]={0,0,0,1};context->ClearRenderTargetView(rtv.Get(),black);context->ClearDepthStencilView(dsv.Get(),D3D11_CLEAR_DEPTH,1,0);ID3D11RenderTargetView* target=rtv.Get();context->OMSetRenderTargets(1,&target,dsv.Get());context->VSSetShader(vertexShader.Get(),nullptr,0);context->PSSetShader(pixelShader.Get(),nullptr,0);context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);ID3D11Buffer* constant=cb.Get();context->PSSetConstantBuffers(0,1,&constant);D3D11_VIEWPORT viewport{};viewport.Width=8;viewport.Height=4;viewport.MaxDepth=1;context->RSSetViewports(1,&viewport);
    D3D11_RASTERIZER_DESC rd{};rd.FillMode=D3D11_FILL_SOLID;rd.CullMode=D3D11_CULL_NONE;rd.DepthClipEnable=rd.ScissorEnable=TRUE;ComPtr<ID3D11RasterizerState> raster;Require(device->CreateRasterizerState(&rd,&raster),"Create per-object scissor");context->RSSetState(raster.Get());const D3D11_RECT full={0,0,8,4},left={0,0,4,4},right={4,0,8,4};context->RSSetScissorRects(1,&full);
    D3D11_BLEND_DESC bd{};auto& blend=bd.RenderTarget[0];blend.BlendEnable=TRUE;blend.SrcBlend=blend.DestBlend=blend.SrcBlendAlpha=blend.DestBlendAlpha=D3D11_BLEND_ONE;blend.BlendOp=blend.BlendOpAlpha=D3D11_BLEND_OP_ADD;blend.RenderTargetWriteMask=15;ComPtr<ID3D11BlendState> additive;Require(device->CreateBlendState(&bd,&additive),"Create additive effect oracle");ID3D11RenderTargetView* auxTarget=auxView.Get();context->OMSetRenderTargets(1,&auxTarget,nullptr);context->OMSetBlendState(additive.Get(),nullptr,0xffffffff);const float increment[]={0,0,.125f,0,.5f,0,0,0};context->UpdateSubresource(cb.Get(),0,nullptr,increment,0,0);context->Draw(3,0);context->OMSetRenderTargets(1,&target,dsv.Get());context->OMSetBlendState(nullptr,nullptr,0xffffffff);ID3D11ShaderResourceView* dependency=auxRead.Get();context->PSSetShaderResources(7,1,&dependency);
    const float world[]={0,0,.25f,1,.75f,1,0,0};context->UpdateSubresource(cb.Get(),0,nullptr,world,0,0);context->Draw(3,0);
    trace.category=Objects;context->RSSetScissorRects(1,&left);const float object[]={.5f,0,0,1,.5f,0,0,0};context->UpdateSubresource(cb.Get(),0,nullptr,object,0,0);context->Draw(3,0);
    trace.category=Effects;context->OMSetBlendState(additive.Get(),nullptr,0xffffffff);D3D11_DEPTH_STENCIL_DESC zd{};zd.DepthEnable=TRUE;zd.DepthWriteMask=D3D11_DEPTH_WRITE_MASK_ZERO;zd.DepthFunc=D3D11_COMPARISON_LESS;ComPtr<ID3D11DepthStencilState> noWrite;Require(device->CreateDepthStencilState(&zd,&noWrite),"Create transparent effect depth state");context->OMSetDepthStencilState(noWrite.Get(),0);context->RSSetScissorRects(1,&full);const float hidden[]={0,0,4,1,.75f,0,0,0};context->UpdateSubresource(cb.Get(),0,nullptr,hidden,0,0);context->Draw(3,0);context->RSSetScissorRects(1,&right);const float visible[]={0,.25f,0,1,.25f,0,0,0};context->UpdateSubresource(cb.Get(),0,nullptr,visible,0,0);context->Draw(3,0);
    trace.category=Objects;auto sourceOverDesc=bd;sourceOverDesc.RenderTarget[0].SrcBlend=D3D11_BLEND_SRC_ALPHA;sourceOverDesc.RenderTarget[0].DestBlend=D3D11_BLEND_INV_SRC_ALPHA;sourceOverDesc.RenderTarget[0].SrcBlendAlpha=D3D11_BLEND_ONE;sourceOverDesc.RenderTarget[0].DestBlendAlpha=D3D11_BLEND_INV_SRC_ALPHA;ComPtr<ID3D11BlendState> sourceOver;Require(device->CreateBlendState(&sourceOverDesc,&sourceOver),"Create later interleaved transparent object");context->OMSetBlendState(sourceOver.Get(),nullptr,0xffffffff);const float overlay[]={0,0,1,.5f,.25f,0,0,0};context->UpdateSubresource(cb.Get(),0,nullptr,overlay,0,0);context->Draw(3,0);
    Check(hooks.Remove(),"remove native semantic observation");if(trace.error)std::rethrow_exception(trace.error);ResourceVersions snapshots(context.Get(),budget);SceneCapture scene(context.Get(),snapshots);scene.Begin(1);Camera camera;for(unsigned i=0;i<4;++i)camera.transform[i*5]=1;camera.projection[0]=1;camera.projection[5]=2;camera.projection[10]=1.1f;camera.projection[11]=1;camera.projection[14]=-1.1f;camera.nativeFovRadians=1.2;const auto snapshot=scene.Scene(camera);tape.Finish(snapshot);
    const float erased[8]={};context->UpdateSubresource(cb.Get(),0,nullptr,erased,0,0);context->ClearState();const auto worldImage=tape.Replay(World),objectImage=tape.Replay(Objects),effectBlack=tape.Replay(Effects),effectWhite=tape.Replay(Effects,{{1,1,1,1}}),objectAgain=tape.Replay(Objects),worldAgain=tape.Replay(World);
    for(unsigned y=0;y<4;++y)for(unsigned x=0;x<8;++x){const auto i=(y*8+x)*4;Check(worldImage.rgba[i]==0&&worldImage.rgba[i+2]==.5f,"world backplate retains world pixels behind foreground objects");Check(objectImage.rgba[i]==(x<4?.5f:0)&&objectImage.rgba[i+2]==(x<4?0:.5f),"object selection uses equality against final scene depth and excludes world color");Check(effectBlack.rgba[i+1]==(x>=4?.25f:0)&&effectBlack.rgba[i+2]==0,"occluded effects stay hidden while visible effects retain selected emission");Check(effectWhite.rgba[i]==1&&effectWhite.rgba[i+1]==(x>=4?1.25f:1),"white matte replay retains HDR emission rather than clamping it");}Check(worldAgain.rgba==worldImage.rgba,"generated auxiliary accumulation is reset between reordered layer/black-white queries");Check(objectAgain.rgba==objectImage.rgba,"reordered repeated semantic replay resets generated resource seeds and mutable uploads");Readback reader;const auto native=reader.CopyFloat(context.Get(),color.Get());for(unsigned y=0;y<4;++y)for(unsigned x=0;x<8;++x){const auto i=(y*8+x)*4;Check(native.rgba[i]==(x<4?.5f:0)&&native.rgba[i+1]==(x<4?0:.125f)&&native.rgba[i+2]==(x<4?0:.75f),"semantic replay preserves native full composite pixels");}
    Check(tape.NeedsOrderedRuns()&&tape.Runs().size()==4&&tape.Runs()[0].layer==World&&tape.Runs()[1].layer==Objects&&tape.Runs()[2].layer==Effects&&tape.Runs()[3].layer==Objects,"semantic run order preserves objects on both sides of an effects pass");
    auto over=[](double destination,const FloatCutout& cutout,size_t i,unsigned channel){const auto a=cutout.color.rgba[i+3],t=cutout.transmission.rgba[i+3],e=cutout.emission.rgba[i+3];return destination*(1-t+t*cutout.transmission.rgba[i+channel])*(1-a)+a*cutout.color.rgba[i+channel]+e*cutout.emission.rgba[i+channel];};
    const auto objectsCutout=DecomposeFloat(objectImage,tape.Replay(Objects,{{1,1,1,1}})),effectsCutout=DecomposeFloat(effectBlack,effectWhite);bool groupedMismatch=false;for(size_t i=0;i<native.rgba.size();i+=4)for(unsigned channel=0;channel<3;++channel)if(std::abs(over(over(worldImage.rgba[i+channel],objectsCutout,i,channel),effectsCutout,i,channel)-native.rgba[i+channel])>1e-6)groupedMismatch=true;Check(groupedMismatch,"independent native fixture exposes why one flattened image per category cannot preserve interleaved transparency");
    auto ordered=tape.ReplayRun(0);for(size_t run=1;run<tape.Runs().size();++run){const auto blackPart=tape.ReplayRun(run),whitePart=tape.ReplayRun(run,{{1,1,1,1}});const auto cutout=DecomposeFloat(blackPart,whitePart);if(run==1)for(unsigned y=0;y<4;++y)for(unsigned x=4;x<8;++x)Check(blackPart.rgba[(y*8+x)*4+2]==0,"earlier object run excludes later transparent object pixels");for(size_t i=0;i<ordered.rgba.size();i+=4)for(unsigned channel=0;channel<3;++channel)ordered.rgba[i+channel]=static_cast<float>(over(ordered.rgba[i+channel],cutout,i,channel));}for(size_t i=0;i<native.rgba.size();i+=4)for(unsigned channel=0;channel<3;++channel)Check(std::abs(ordered.rgba[i+channel]-native.rgba[i+channel])<1e-6,"ordered smart masks rebuild actual native composition across interleaved object/effect/object draws without a raw replacement");
    Reject([&]{tape.Describe(Objects,ImagePart::Color);},"ordered semantic source never silently flattens a category");Check(tape.OrderedImages().size()==4&&tape.CameraData().projection==camera.projection,"sealed native tape exposes its actual run grid and matching camera");const auto retained=budget->used.load();
    const auto glow=std::get<FloatImage>(tape.ReadOrdered(2,ImagePart::Emission)),normal=std::get<FloatImage>(tape.ReadOrdered(2,ImagePart::Color)),tint=std::get<FloatImage>(tape.ReadOrdered(2,ImagePart::Transmission));const auto again=std::get<FloatImage>(tape.ReadOrdered(2,ImagePart::Emission));Check(glow.rgba==again.rgba&&normal.rgba.size()==128&&tint.rgba.size()==128,"native producer supports noncanonical helper read order and repeated consumption without stale moved images");Check(budget->used.load()==retained&&tape.RetainedBytes()>=retained+128*sizeof(float)*7,"native matte staging releases shared GPU leases and reserves peak single-run scratch");
    FloatImage produced{8,4,std::vector<float>(128)};for(unsigned slot=0;slot<tape.OrderedImages().size();++slot){FloatCutout masks;masks.color=std::get<FloatImage>(tape.ReadOrdered(slot,ImagePart::Color));masks.emission=std::get<FloatImage>(tape.ReadOrdered(slot,ImagePart::Emission));masks.transmission=std::get<FloatImage>(tape.ReadOrdered(slot,ImagePart::Transmission));for(size_t i=0;i<128;i+=4)for(unsigned c=0;c<3;++c)produced.rgba[i+c]=static_cast<float>(over(produced.rgba[i+c],masks,i,c));}for(size_t i=0;i<128;i+=4)for(unsigned c=0;c<3;++c)Check(std::abs(produced.rgba[i+c]-native.rgba[i+c])<1e-6,"actual streaming producer masks recompose the independent native GPU reference without category flattening");
    // Build the independent displayed reference with a real linear-to-sRGB
    // GPU presentation pass. It is exported only as Composite, never fed into
    // the semantic producer or used to repair its masks.
    auto sampledDesc=desc;sampledDesc.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;sampledDesc.BindFlags=D3D11_BIND_SHADER_RESOURCE;ComPtr<ID3D11Texture2D> sampled;ComPtr<ID3D11ShaderResourceView> sourceView;Require(device->CreateTexture2D(&sampledDesc,nullptr,&sampled),"Create independent presentation scene input");context->CopyResource(sampled.Get(),color.Get());Require(device->CreateShaderResourceView(sampled.Get(),nullptr,&sourceView),"Read native scene for presentation");
    auto screenDesc=desc;screenDesc.Format=DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;screenDesc.BindFlags=D3D11_BIND_RENDER_TARGET;ComPtr<ID3D11Texture2D> screen;ComPtr<ID3D11RenderTargetView> screenView;Require(device->CreateTexture2D(&screenDesc,nullptr,&screen),"Create independent displayed raw screen");D3D11_RENDER_TARGET_VIEW_DESC screenRtv{};screenRtv.Format=DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;screenRtv.ViewDimension=D3D11_RTV_DIMENSION_TEXTURE2D;Require(device->CreateRenderTargetView(screen.Get(),&screenRtv,&screenView),"Create actual sRGB presentation target");
    const char* presentPixel="Texture2D scene:register(t0);float4 main(float4 position:SV_Position):SV_Target{return float4(scene.Load(int3(position.xy,0)).rgb,1);}";ComPtr<ID3DBlob> presentCode;Require(D3DCompile(presentPixel,strlen(presentPixel),nullptr,nullptr,nullptr,"main","ps_4_0",0,0,&presentCode,&error),"Compile independent presentation oracle");ComPtr<ID3D11PixelShader> presentShader;Require(device->CreatePixelShader(presentCode->GetBufferPointer(),presentCode->GetBufferSize(),nullptr,&presentShader),"Create independent presentation shader");context->ClearState();ID3D11RenderTargetView* screenTarget=screenView.Get();context->OMSetRenderTargets(1,&screenTarget,nullptr);context->VSSetShader(vertexShader.Get(),nullptr,0);context->PSSetShader(presentShader.Get(),nullptr,0);ID3D11ShaderResourceView* sceneInput=sourceView.Get();context->PSSetShaderResources(0,1,&sceneInput);context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);context->RSSetViewports(1,&viewport);context->Draw(3,0);
    const auto raw=reader.Copy(context.Get(),screen.Get());for(unsigned y=0;y<4;++y)for(unsigned x=0;x<8;++x){const auto i=(y*8+x)*4;Check(raw.bgra[i+2]==(x<4?188:0)&&raw.bgra[i+1]==(x<4?0:99)&&raw.bgra[i]==(x<4?0:225)&&raw.bgra[i+3]==255,"independent native presentation fixes the displayed raw RGB reference");}
    Settings settings;settings.folder=fixture.empty()?root/L"native-semantic-output":fs::path(fixture.wstring()+L"-Semantic");settings.hdrLayers=settings.orderedLayers=settings.depth.enabled=true;settings.audio=false;settings.fps={10,1};auto source=scene.Present(1,screen.Get(),settings,std::move(producer));Reject([&]{source->Describe(Objects,ImagePart::Color);},"presented ordered sources reject a misleading legacy flattened read");OwnerReadback owner;auto proxy=owner.Wrap(std::move(source),settings);
    std::atomic<bool> done{false};std::exception_ptr failure;std::thread writer([&]{try{PngWriter png;ExrWriter exr(ExrWriter::Compression::None);Session session;session.Start(settings,8,4);session.AppendSource(png,*proxy,&exr);session.Repeat();session.Finish();}catch(...){failure=std::current_exception();}proxy.reset();done.store(true);});const auto start=GetTickCount64();while(!done.load()&&GetTickCount64()-start<10000){if(!owner.PumpOne())Sleep(1);}if(!done.load())owner.Close();writer.join();owner.PumpOne();if(failure)std::rethrow_exception(failure);Check(owner.RetainedSources()==0,"actual semantic tape and all request tasks release on the render owner after output");Check(Read(settings.folder/L"ordered.csv")=="frame,slot,layer\n0,0,world\n0,1,objects\n0,2,effects\n0,3,objects\n1,0,world\n1,1,objects\n1,2,effects\n1,3,objects\n","actual native tape reaches synchronized ordered output, including repeated frame roles");
    // A scene may contain only its clear, or begin with an object. Its opaque
    // clear still belongs to World rather than silently disappearing.
    context->OMSetRenderTargets(1,&target,dsv.Get());GpuCommand clearColor;clearColor.slot=contextslots::ClearRenderTargetView;clearColor.name="ClearRenderTargetView";clearColor.view=rtv.Get();clearColor.values={{.125f,.25f,.5f,1}};GpuCommand clearDepth;clearDepth.slot=contextslots::ClearDepthStencilView;clearDepth.name="ClearDepthStencilView";clearDepth.view=dsv.Get();clearDepth.numbers[0]=D3D11_CLEAR_DEPTH;clearDepth.values[0]=1;
    const auto notifyClear=[&](SemanticTape& capture,const GpuCommand& command){capture.Before(command,World);if(command.slot==contextslots::ClearRenderTargetView)context->ClearRenderTargetView(rtv.Get(),command.values.data());else context->ClearDepthStencilView(dsv.Get(),command.numbers[0],command.values[0],0);capture.After(command,S_OK);};
    {SemanticTape clearTape(context.Get(),color.Get(),depth.Get(),2,budget);notifyClear(clearTape,clearColor);notifyClear(clearTape,clearDepth);scene.Begin(2);clearTape.Finish(scene.Scene(camera));Check(clearTape.Runs().size()==1&&clearTape.OrderedImages()[0].layer==World,"a clear-only native scene retains its explicit world backplate");FloatCutout masks;masks.color=std::get<FloatImage>(clearTape.ReadOrdered(0,ImagePart::Color));masks.emission=std::get<FloatImage>(clearTape.ReadOrdered(0,ImagePart::Emission));masks.transmission=std::get<FloatImage>(clearTape.ReadOrdered(0,ImagePart::Transmission));for(size_t i=0;i<128;i+=4)for(unsigned c=0;c<3;++c)Check(std::abs(over(0,masks,i,c)-clearColor.values[c])<1e-6,"streamed clear-only masks retain the original opaque RGB background");clearTape.Cancel();Reject([&]{clearTape.ReadOrdered(0,ImagePart::Color);},"cancelled semantic producer refuses cached and fresh owner readback");}
    for(unsigned kind=0;kind<2;++kind){SemanticTape late(context.Get(),color.Get(),depth.Get(),3+kind,budget);SemanticTape plain(context.Get(),color.Get(),depth.Get(),8+kind,budget);notifyClear(late,clearColor);notifyClear(late,clearDepth);notifyClear(plain,clearColor);notifyClear(plain,clearDepth);GpuCommand draw;draw.slot=contextslots::Draw;draw.name="Draw";draw.numbers[0]=3;late.Before(draw,Objects);plain.Before(draw,Objects);context->Draw(3,0);late.After(draw,S_OK);plain.After(draw,S_OK);const auto& command=kind?clearDepth:clearColor;if(kind){late.Before(command,World);context->ClearDepthStencilView(dsv.Get(),D3D11_CLEAR_DEPTH,.875f,0);late.After(command,S_OK);DepthReadback depthReader(budget);for(float value:depthReader.Copy(context.Get(),depth.Get()))Check(value==.875f,"a mid-frame main depth reset still reaches the native game target");scene.Begin(3+kind);late.Finish(scene.Scene(camera));scene.Begin(8+kind);plain.Finish(scene.Scene(camera));Check(late.Runs().size()==2&&late.Runs()[0].layer==World&&late.Runs()[1].layer==Objects&&late.OrderedImages().size()==plain.OrderedImages().size(),"a mid-frame main depth reset keeps the streamed layer runs and their slots");const auto resetMasks=std::get<FloatImage>(late.ReadOrdered(1,ImagePart::Color)),plainMasks=std::get<FloatImage>(plain.ReadOrdered(1,ImagePart::Color));Check(resetMasks.rgba==plainMasks.rgba,"an accepted depth reset replays inside the segment order without changing the mattes");}else{Reject([&]{late.Before(command,World);},"a later main color clear refuses before publishing misleading masks");context->ClearRenderTargetView(rtv.Get(),clearColor.values.data());const auto clearedPixels=reader.CopyFloat(context.Get(),color.Get());for(size_t i=0;i<128;i+=4)Check(clearedPixels.rgba[i]==.125f&&clearedPixels.rgba[i+2]==.5f,"capture refusal does not suppress the native game color clear");}}
    std::printf("Semantic tape: actual native draws -> owner-only ordered source -> paired raw/depth/camera -> EXR session, final-depth smart masks, clear-only background, mid-frame depth reset, cancellation and unsafe color-reset refusal PASS\n");
}
static void GpuReadback() {
    ComPtr<ID3D11Device> device;ComPtr<ID3D11DeviceContext> context;D3D_FEATURE_LEVEL level{};
    Require(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&device,&level,&context),"Create actual WARP D3D11 device");
    Readback readback;Reject([&]{readback.Copy(nullptr,nullptr);},"missing GPU context/target refused");
    for(const auto format:{DXGI_FORMAT_R8G8B8A8_UNORM,DXGI_FORMAT_B8G8R8A8_UNORM,DXGI_FORMAT_R8G8B8A8_UNORM_SRGB,DXGI_FORMAT_B8G8R8X8_UNORM}) {
        // Width 7 forces padded GPU rows. Channels/rows must never be swapped.
        D3D11_TEXTURE2D_DESC desc{};desc.Width=7;desc.Height=3;desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;
        desc.Format=format;desc.Usage=D3D11_USAGE_DEFAULT;desc.BindFlags=D3D11_BIND_RENDER_TARGET;
        std::vector<unsigned char> bytes(7*3*4);for(size_t i=0;i<bytes.size();++i)bytes[i]=static_cast<unsigned char>((i*31)%256);
        D3D11_SUBRESOURCE_DATA initial{};initial.pSysMem=bytes.data();initial.SysMemPitch=7*4;
        ComPtr<ID3D11Texture2D> source;Require(device->CreateTexture2D(&desc,&initial,&source),"Create real GPU pixel fixture");
        for(int repeat=0;repeat<2;++repeat) {
            const auto image=readback.Copy(context.Get(),source.Get());Check(image.width==7&&image.height==3,"GPU readback keeps dimensions");
            auto expected=bytes;
            for(size_t i=0;i<expected.size();i+=4) {
                if(format==DXGI_FORMAT_R8G8B8A8_UNORM||format==DXGI_FORMAT_R8G8B8A8_UNORM_SRGB)std::swap(expected[i],expected[i+2]);
                if(format==DXGI_FORMAT_B8G8R8X8_UNORM)expected[i+3]=255;
            }
            Check(image.bgra==expected,"real GPU readback preserves row order, channels, sRGB bytes and alpha across staging reuse");
        }
    }
    D3D11_TEXTURE2D_DESC desc{};desc.Width=5;desc.Height=2;desc.MipLevels=desc.ArraySize=1;desc.SampleDesc.Count=4;
    desc.Format=DXGI_FORMAT_R8G8B8A8_UNORM;desc.Usage=D3D11_USAGE_DEFAULT;desc.BindFlags=D3D11_BIND_RENDER_TARGET;
    ComPtr<ID3D11Texture2D> multisample;Require(device->CreateTexture2D(&desc,nullptr,&multisample),"Create real multisample target");
    ComPtr<ID3D11RenderTargetView> target;Require(device->CreateRenderTargetView(multisample.Get(),nullptr,&target),"Create multisample RTV");
    const float clear[]={1,0,.5f,.25f};context->ClearRenderTargetView(target.Get(),clear);
    const auto resolved=readback.Copy(context.Get(),multisample.Get());
    for(size_t i=0;i<resolved.bgra.size();i+=4)Check(resolved.bgra[i]==128&&resolved.bgra[i+1]==0&&resolved.bgra[i+2]==255&&resolved.bgra[i+3]==64,"multisample resolve reads actual cleared color and alpha");
    ComPtr<ID3D11DeviceContext> deferred;Require(device->CreateDeferredContext(0,&deferred),"Create deferred context control");
    Reject([&]{readback.Copy(deferred.Get(),multisample.Get());},"deferred context cannot be mapped as if immediate");
    desc.SampleDesc.Count=1;desc.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;
    ComPtr<ID3D11Texture2D> hdr;Require(device->CreateTexture2D(&desc,nullptr,&hdr),"Create HDR rejection control");
    Reject([&]{readback.Copy(context.Get(),hdr.Get());},"unimplemented HDR conversion refuses instead of losing precision");
    const std::array<std::uint16_t,8> halfBits{{0x0000,0x8000,0x3c00,0xc000,0x3800,0x7bff,0x0001,0x8001}};const std::array<float,8> halfExpected{{0,-0.f,1,-2,.5f,65504,0x1p-24f,-0x1p-24f}};std::array<std::uint16_t,84> halfPixels{};for(size_t i=0;i<halfPixels.size();++i)halfPixels[i]=halfBits[i%halfBits.size()];
    desc.Width=7;desc.Height=3;D3D11_SUBRESOURCE_DATA halfInitial{};halfInitial.pSysMem=halfPixels.data();halfInitial.SysMemPitch=7*8;ComPtr<ID3D11Texture2D> halfImage;Require(device->CreateTexture2D(&desc,&halfInitial,&halfImage),"Create actual native FP16 HDR pixels");const auto floated=readback.CopyFloat(context.Get(),halfImage.Get());for(size_t i=0;i<floated.rgba.size();++i){const auto expected=halfExpected[i%halfExpected.size()];Check(!memcmp(&floated.rgba[i],&expected,sizeof(float)),"FP16 GPU readback preserves signed zero, HDR range and subnormal values exactly in float32");}
    Check(std::isinf(CaptureHalf(0x7c00))&&CaptureHalf(0xfc00)<0&&std::isnan(CaptureHalf(0x7e01)),"FP16 nonfinite values remain explicit rather than being clamped to display white");
    desc.Width=5;desc.Height=2;desc.SampleDesc.Count=4;ComPtr<ID3D11Texture2D> halfMsaa;ComPtr<ID3D11RenderTargetView> halfTarget;Require(device->CreateTexture2D(&desc,nullptr,&halfMsaa),"Create actual FP16 multisample scene target");Require(device->CreateRenderTargetView(halfMsaa.Get(),nullptr,&halfTarget),"Create HDR multisample RTV");const float hdrClear[]={1.75f,-.5f,.25f,.5f};context->ClearRenderTargetView(halfTarget.Get(),hdrClear);const auto halfResolved=readback.CopyFloat(context.Get(),halfMsaa.Get());for(size_t i=0;i<halfResolved.rgba.size();++i)Check(halfResolved.rgba[i]==hdrClear[i%4],"FP16 scene MSAA resolve retains actual HDR color, negative light and alpha");
    readback.Reset();
}
static std::vector<unsigned char> BufferBytes(ID3D11Device* device,ID3D11DeviceContext* context,ID3D11Resource* resource) {
    ComPtr<ID3D11Buffer> source;Require(resource->QueryInterface(IID_PPV_ARGS(&source)),"Read actual version buffer");D3D11_BUFFER_DESC desc{};source->GetDesc(&desc);const auto size=desc.ByteWidth;desc.Usage=D3D11_USAGE_STAGING;desc.BindFlags=desc.MiscFlags=desc.StructureByteStride=0;desc.CPUAccessFlags=D3D11_CPU_ACCESS_READ;ComPtr<ID3D11Buffer> staging;Require(device->CreateBuffer(&desc,nullptr,&staging),"Create independent version decoder");context->CopyResource(staging.Get(),source.Get());D3D11_MAPPED_SUBRESOURCE mapped{};Require(context->Map(staging.Get(),0,D3D11_MAP_READ,0,&mapped),"Read actual copied buffer bytes");const auto* begin=static_cast<const unsigned char*>(mapped.pData);std::vector<unsigned char> bytes(begin,begin+size);context->Unmap(staging.Get(),0);return bytes;
}
static void GpuResourceVersions() {
    ComPtr<ID3D11Device> device;ComPtr<ID3D11DeviceContext> context;D3D_FEATURE_LEVEL feature{};Require(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&device,&feature,&context),"Create resource version GPU oracle");
    const std::array<unsigned,4> first{{0x11223344,0x55667788,0x1234ffff,0x98765432}},second{{42,91,73,61}};
    D3D11_BUFFER_DESC desc{};desc.ByteWidth=sizeof(first);desc.Usage=D3D11_USAGE_DEFAULT;desc.BindFlags=D3D11_BIND_VERTEX_BUFFER;D3D11_SUBRESOURCE_DATA initial{};initial.pSysMem=first.data();ComPtr<ID3D11Buffer> source;Require(device->CreateBuffer(&desc,&initial,&source),"Create mutable native input buffer");
    ResourceVersions versions(context.Get());auto old=versions.Read(source.Get());Check(old==versions.Read(source.Get())&&versions.Used()==16,"unchanged resource version is copied once and reused");
    context->UpdateSubresource(source.Get(),0,nullptr,second.data(),0,0);versions.Modified(source.Get());auto next=versions.Read(source.Get());
    const auto a=BufferBytes(device.Get(),context.Get(),old->copy.Get()),b=BufferBytes(device.Get(),context.Get(),next->copy.Get());
    Check(!memcmp(a.data(),first.data(),16)&&!memcmp(b.data(),second.data(),16)&&old->generation==0&&next->generation==1,"actual GPU versions retain distinct before/after update bytes for later replay");
    Check(versions.Used()==32,"live older draw versions remain inside the resource-copy budget");old.reset();Check(versions.Used()==16,"releasing an old version returns its byte reservation");versions.Clear();Check(versions.Used()==16,"clearing the frame cache does not undercount an externally retained command version");next.reset();Check(versions.Used()==0,"the last retained copy releases the final reservation");
    ResourceVersions tight(context.Get(),15);Reject([&]{tight.Read(source.Get());},"GPU clone budget refuses before an oversized allocation");Check(tight.Used()==0,"failed allocation leaves budget accounting unchanged");
    desc.Usage=D3D11_USAGE_IMMUTABLE;ComPtr<ID3D11Buffer> immutable;Require(device->CreateBuffer(&desc,&initial,&immutable),"Create immutable native input");ResourceVersions zero(context.Get(),0);auto retained=zero.Read(immutable.Get());Check(retained->copy.Get()==immutable.Get()&&zero.Used()==0,"immutable inputs retain their original COM resource without a duplicate GPU allocation");
    bool wrongThread=false;std::thread foreign([&]{try{versions.Read(source.Get());}catch(const std::exception&){wrongThread=true;}});foreign.join();Check(wrongThread,"resource snapshots reject use outside the immediate-context owner thread");
    desc.Usage=D3D11_USAGE_DEFAULT;desc.BindFlags=D3D11_BIND_UNORDERED_ACCESS;desc.MiscFlags=D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;desc.StructureByteStride=4;ComPtr<ID3D11Buffer> generated;Require(device->CreateBuffer(&desc,&initial,&generated),"Create generated resource graph control");Reject([&]{versions.Read(generated.Get());},"generated input cannot bake an original composite into a separated layer");auto seed=versions.Read(generated.Get(),true);Check(seed->generated&&seed->copy.Get()!=generated.Get(),"explicit graph seed owns independent current bytes");Reject([&]{versions.Read(generated.Get());},"cached graph seed cannot bypass the generated-input guard");
    D3D11_TEXTURE2D_DESC texture{};texture.Width=7;texture.Height=3;texture.MipLevels=texture.ArraySize=texture.SampleDesc.Count=1;texture.Format=DXGI_FORMAT_R8G8B8A8_UNORM;texture.Usage=D3D11_USAGE_DEFAULT;texture.BindFlags=D3D11_BIND_SHADER_RESOURCE;
    std::array<unsigned char,84> pixels{};for(size_t i=0;i<pixels.size();++i)pixels[i]=static_cast<unsigned char>(i*17);initial.pSysMem=pixels.data();initial.SysMemPitch=28;ComPtr<ID3D11Texture2D> image;Require(device->CreateTexture2D(&texture,&initial,&image),"Create mutable padded-row texture");Readback readback;const auto before=readback.Copy(context.Get(),image.Get());auto oldImage=versions.Read(image.Get());pixels.fill(71);context->UpdateSubresource(image.Get(),0,nullptr,pixels.data(),28,0);versions.Modified(image.Get());auto newImage=versions.Read(image.Get());
    ComPtr<ID3D11Texture2D> oldTexture,newTexture;Require(oldImage->copy.As(&oldTexture),"Query old copied texture");Require(newImage->copy.As(&newTexture),"Query new copied texture");Check(readback.Copy(context.Get(),oldTexture.Get()).bgra==before.bgra&&readback.Copy(context.Get(),newTexture.Get()).bgra==std::vector<unsigned char>(84,71),"GPU texture versions preserve old/new row and channel bytes independently");
    D3D11_TEXTURE1D_DESC line{};line.Width=4;line.MipLevels=line.ArraySize=1;line.Format=DXGI_FORMAT_R32_UINT;line.Usage=D3D11_USAGE_DEFAULT;line.BindFlags=D3D11_BIND_SHADER_RESOURCE;initial.pSysMem=first.data();ComPtr<ID3D11Texture1D> lineSource;Require(device->CreateTexture1D(&line,&initial,&lineSource),"Create actual 1D texture");auto lineVersion=versions.Read(lineSource.Get());ComPtr<ID3D11Texture1D> lineCopy;Require(lineVersion->copy.As(&lineCopy),"Query copied 1D texture");line.Usage=D3D11_USAGE_STAGING;line.BindFlags=0;line.CPUAccessFlags=D3D11_CPU_ACCESS_READ;ComPtr<ID3D11Texture1D> lineStage;Require(device->CreateTexture1D(&line,nullptr,&lineStage),"Create 1D decoder");context->CopyResource(lineStage.Get(),lineCopy.Get());D3D11_MAPPED_SUBRESOURCE mapped{};Require(context->Map(lineStage.Get(),0,D3D11_MAP_READ,0,&mapped),"Map copied 1D data");Check(!memcmp(mapped.pData,first.data(),16),"1D GPU version copies actual native texels");context->Unmap(lineStage.Get(),0);
    const std::array<unsigned,8> voxels{{1,2,3,4,5,6,7,8}};D3D11_TEXTURE3D_DESC volume{};volume.Width=volume.Height=volume.Depth=2;volume.MipLevels=1;volume.Format=DXGI_FORMAT_R32_UINT;volume.Usage=D3D11_USAGE_DEFAULT;volume.BindFlags=D3D11_BIND_SHADER_RESOURCE;initial.pSysMem=voxels.data();initial.SysMemPitch=8;initial.SysMemSlicePitch=16;ComPtr<ID3D11Texture3D> volumeSource;Require(device->CreateTexture3D(&volume,&initial,&volumeSource),"Create actual volume texture");auto volumeVersion=versions.Read(volumeSource.Get());ComPtr<ID3D11Texture3D> volumeCopy;Require(volumeVersion->copy.As(&volumeCopy),"Query copied volume");volume.Usage=D3D11_USAGE_STAGING;volume.BindFlags=0;volume.CPUAccessFlags=D3D11_CPU_ACCESS_READ;ComPtr<ID3D11Texture3D> volumeStage;Require(device->CreateTexture3D(&volume,nullptr,&volumeStage),"Create volume decoder");context->CopyResource(volumeStage.Get(),volumeCopy.Get());Require(context->Map(volumeStage.Get(),0,D3D11_MAP_READ,0,&mapped),"Map actual versioned volume");for(unsigned z=0;z<2;++z)for(unsigned y=0;y<2;++y)Check(!memcmp(static_cast<const unsigned char*>(mapped.pData)+z*mapped.DepthPitch+y*mapped.RowPitch,voxels.data()+z*4+y*2,8),"3D copies retain native rows and depth slices");context->Unmap(volumeStage.Get(),0);
    texture.Width=texture.Height=8;texture.MipLevels=4;texture.ArraySize=2;texture.Format=DXGI_FORMAT_BC1_UNORM;std::array<std::array<unsigned char,32>,8> blocks{};std::array<D3D11_SUBRESOURCE_DATA,8> blockData{};
    for(unsigned i=0;i<8;++i){blocks[i].fill(static_cast<unsigned char>(i*23));blockData[i].pSysMem=blocks[i].data();blockData[i].SysMemPitch=i%4?8:16;}
    ComPtr<ID3D11Texture2D> compressed;Require(device->CreateTexture2D(&texture,blockData.data(),&compressed),"Create compressed mip/array texture");auto compressedVersion=versions.Read(compressed.Get());Check(compressedVersion->bytes==112,"BC1 tail mips and array slices each retain their full compressed blocks");texture.Usage=D3D11_USAGE_STAGING;texture.BindFlags=0;texture.CPUAccessFlags=D3D11_CPU_ACCESS_READ;ComPtr<ID3D11Texture2D> compressedStage;Require(device->CreateTexture2D(&texture,nullptr,&compressedStage),"Create compressed byte decoder");context->CopyResource(compressedStage.Get(),compressedVersion->copy.Get());
    for(unsigned i=0;i<8;++i){Require(context->Map(compressedStage.Get(),i,D3D11_MAP_READ,0,&mapped),"Map compressed mip slice");const unsigned rows=i%4?1:2,pitch=i%4?8:16;bool equal=true;for(unsigned row=0;row<rows;++row)equal=equal&&!memcmp(static_cast<const unsigned char*>(mapped.pData)+row*mapped.RowPitch,blocks[i].data()+row*pitch,pitch);Check(equal,"every BC mip/array version retains exact compressed bytes");context->Unmap(compressedStage.Get(),i);}
    Check(TextureBytes(DXGI_FORMAT_R32G32B32A32_FLOAT,8,4,1,1,1,4)==2048,"multisample float storage accounting retains every sample");Reject([]{TextureBytes(DXGI_FORMAT_R8_UNORM,0,1,1,1,1,1);},"invalid texture dimensions are refused before arithmetic");Reject([]{CaptureBlock(DXGI_FORMAT_NV12);},"unimplemented planar formats refuse instead of using incorrect byte counts");
    line.Usage=D3D11_USAGE_IMMUTABLE;line.BindFlags=D3D11_BIND_SHADER_RESOURCE;line.CPUAccessFlags=0;line.MiscFlags=D3D11_RESOURCE_MISC_RESOURCE_CLAMP;line.MipLevels=3;std::array<D3D11_SUBRESOURCE_DATA,3> lineMips{};for(auto& mip:lineMips)mip.pSysMem=first.data();ComPtr<ID3D11Texture1D> clamped;Require(device->CreateTexture1D(&line,lineMips.data(),&clamped),"Create immutable data with mutable minimum LOD");auto lod0=versions.Read(clamped.Get());context->SetResourceMinLOD(clamped.Get(),2);versions.Modified(clamped.Get());auto lod2=versions.Read(clamped.Get());
    Check(lod0->copy.Get()!=clamped.Get()&&context->GetResourceMinLOD(lod0->copy.Get())==0&&context->GetResourceMinLOD(lod2->copy.Get())==2,"mutable resource LOD is frozen even when texture pixels are immutable");
    std::printf("GPU resource versions: real mutable buffers, 1D/2D/3D textures, BC1 mips/arrays, retained generations and live-copy budget PASS\n");
}
struct ContextTrace {
    struct Event {GpuCommand command;bool after;HRESULT result;};
    std::vector<Event> events;
    ID3D11Resource* target=nullptr;
    ID3D11Resource* scratch=nullptr;
    ID3D11DeviceContext* deferred=nullptr;
    GraphicsInputs* inputs=nullptr;
    ResourceChanges* changes=nullptr;
    std::exception_ptr mirrorError;
    static void Before(void* user,ID3D11DeviceContext* context,const GpuCommand& command)noexcept {auto& trace=*static_cast<ContextTrace*>(user);trace.events.push_back({command,false,S_OK});if(trace.scratch&&command.slot==contextslots::ClearRenderTargetView)context->CopyResource(trace.scratch,trace.target);if(trace.deferred&&command.mirror)try{command.MirrorState(trace.deferred);}catch(...){trace.mirrorError=std::current_exception();}}
    static void After(void* user,ID3D11DeviceContext*,const GpuCommand& command,HRESULT result)noexcept {auto& trace=*static_cast<ContextTrace*>(user);trace.events.push_back({command,true,result});try{if(trace.inputs)trace.inputs->Changed(command);if(trace.changes)trace.changes->After(command,result);}catch(...){trace.mirrorError=std::current_exception();}}
    ContextHooks::Observers Observer(){events.reserve(256);return {this,Before,After};}
};
struct PassTrace {
    GraphicsInputs& inputs;
    ResourceChanges& changes;
    std::array<GraphicsPass*,2> passes;
    std::array<bool,2> include{{true,true}};
    std::exception_ptr error;
    static void Before(void* user,ID3D11DeviceContext*,const GpuCommand& command)noexcept {auto& trace=*static_cast<PassTrace*>(user);if(trace.error)return;try{for(size_t i=0;i<trace.passes.size();++i)if(trace.passes[i])trace.passes[i]->Before(command,trace.include[i]);}catch(...){trace.error=std::current_exception();}}
    static void After(void* user,ID3D11DeviceContext*,const GpuCommand& command,HRESULT result)noexcept {auto& trace=*static_cast<PassTrace*>(user);if(trace.error)return;try{const bool wrote=trace.changes.After(command,result);trace.inputs.Changed(command);for(auto* pass:trace.passes)if(pass)pass->After(command,wrote);}catch(...){trace.error=std::current_exception();}}
    ContextHooks::Observers Observer(){return {this,Before,After};}
};
static void GpuContextHooks() {
    ComPtr<ID3D11Device> device;ComPtr<ID3D11DeviceContext> context;D3D_FEATURE_LEVEL feature{};Require(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&device,&feature,&context),"Create actual COM interception oracle");auto** original=*reinterpret_cast<void***>(context.Get());
    D3D11_TEXTURE2D_DESC desc{};desc.Width=desc.Height=4;desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;desc.Format=DXGI_FORMAT_R8G8B8A8_UNORM;desc.Usage=D3D11_USAGE_DEFAULT;desc.BindFlags=D3D11_BIND_RENDER_TARGET;ComPtr<ID3D11Texture2D> target,scratch;ComPtr<ID3D11RenderTargetView> view;Require(device->CreateTexture2D(&desc,nullptr,&target),"Create observed clear target");Require(device->CreateRenderTargetView(target.Get(),nullptr,&view),"Create observed RTV");desc.BindFlags=0;Require(device->CreateTexture2D(&desc,nullptr,&scratch),"Create observer-owned copy target");
    ResourceVersions versions(context.Get());ResourceChanges changes(versions);ContextTrace trace;trace.target=target.Get();trace.scratch=scratch.Get();trace.changes=&changes;ContextHooks hooks,competitor;Check(hooks.Install(context.Get(),trace.Observer())&&!competitor.Install(context.Get(),trace.Observer()),"one owned COM tap captures the context and all supported interface aliases");
    const float red[]={1,0,0,1},blue[]={0,0,1,1};context->ClearRenderTargetView(view.Get(),red);Check(trace.events.empty(),"disabled context capture forwards native commands without events");hooks.Enable(true);context->ClearRenderTargetView(view.Get(),blue);
    Check(trace.events.size()==2&&trace.events[0].command.slot==contextslots::ClearRenderTargetView&&!trace.events[0].after&&trace.events[1].after&&trace.events[0].command.view==view.Get()&&trace.events[0].command.values[2]==1,"real clear emits one ordered before/after pair with exact operands; observer GPU copy does not recurse");
    {ContextHooks::Bypass bypass;Readback readback;const auto image=readback.Copy(context.Get(),target.Get());Check(image.bgra[0]==255&&image.bgra[2]==0,"original native clear still executes with its original color");}
    D3D11_BUFFER_DESC buffer{};buffer.ByteWidth=16;buffer.Usage=D3D11_USAGE_DYNAMIC;buffer.BindFlags=D3D11_BIND_VERTEX_BUFFER;buffer.CPUAccessFlags=D3D11_CPU_ACCESS_WRITE;ComPtr<ID3D11Buffer> dynamic;Require(device->CreateBuffer(&buffer,nullptr,&dynamic),"Create native mapped buffer");D3D11_MAPPED_SUBRESOURCE mapped{};Require(context->Map(dynamic.Get(),0,D3D11_MAP_WRITE_DISCARD,0,&mapped),"Map through the real shadow vtable");memset(mapped.pData,0,16);*static_cast<unsigned*>(mapped.pData)=0x12345678;context->Unmap(dynamic.Get(),0);
    Check(trace.events.size()==6&&trace.events[2].command.slot==contextslots::Map&&trace.events[3].result==S_OK&&trace.events[2].command.numbers[1]==D3D11_MAP_WRITE_DISCARD&&trace.events[5].command.slot==contextslots::Unmap,"Map HRESULT/type and later Unmap survive native method interception");
    buffer.Usage=D3D11_USAGE_DEFAULT;buffer.CPUAccessFlags=0;ComPtr<ID3D11Buffer> copied;Require(device->CreateBuffer(&buffer,nullptr,&copied),"Create native copy destination");context->CopyResource(copied.Get(),dynamic.Get());Check(trace.events.back().command.source==dynamic.Get()&&trace.events.back().command.destination==copied.Get(),"native resource copy preserves both COM operands");
    {ContextHooks::Bypass bypass;Check(Unsigned(std::string(reinterpret_cast<const char*>(BufferBytes(device.Get(),context.Get(),copied.Get()).data()),16),0,4)==0x12345678,"intercepted native Map/write/Unmap/copy retains the actual GPU bytes");}
    mapped={};const HRESULT failedMap=context->Map(copied.Get(),0,D3D11_MAP_READ,0,&mapped);Check(FAILED(failedMap)&&trace.events.back().result==failedMap,"a real native Map failure keeps its exact HRESULT through the typed COM wrapper");
    std::shared_ptr<const ResourceVersion> firstMapped,firstCopy;{ContextHooks::Bypass bypass;firstMapped=versions.Read(dynamic.Get());firstCopy=versions.Read(copied.Get());}
    Require(context->Map(dynamic.Get(),0,D3D11_MAP_WRITE_DISCARD,0,&mapped),"Map a later captured write");memset(mapped.pData,0x6b,16);context->Unmap(dynamic.Get(),0);context->CopyResource(copied.Get(),dynamic.Get());
    {ContextHooks::Bypass bypass;const auto laterMapped=versions.Read(dynamic.Get()),laterCopy=versions.Read(copied.Get());Check(laterMapped->generation==firstMapped->generation+1&&laterCopy->generation==firstCopy->generation+1,"native write-Unmap and resource copy automatically invalidate their prior input versions");const auto oldBytes=BufferBytes(device.Get(),context.Get(),firstCopy->copy.Get()),newBytes=BufferBytes(device.Get(),context.Get(),laterCopy->copy.Get());Check(Unsigned(std::string(reinterpret_cast<const char*>(oldBytes.data()),16),0,4)==0x12345678&&newBytes==std::vector<unsigned char>(16,0x6b),"automatically invalidated GPU versions preserve actual before/after bytes independently");}
    buffer.Usage=D3D11_USAGE_STAGING;buffer.BindFlags=0;buffer.CPUAccessFlags=D3D11_CPU_ACCESS_READ|D3D11_CPU_ACCESS_WRITE;ComPtr<ID3D11Buffer> readable;Require(device->CreateBuffer(&buffer,nullptr,&readable),"Create read-only-map control");context->CopyResource(readable.Get(),copied.Get());std::shared_ptr<const ResourceVersion> readVersion;{ContextHooks::Bypass bypass;readVersion=versions.Read(readable.Get());}Require(context->Map(readable.Get(),0,D3D11_MAP_READ,0,&mapped),"Capture native read-only Map");context->Unmap(readable.Get(),0);{ContextHooks::Bypass bypass;Check(readVersion==versions.Read(readable.Get()),"read-only Map/Unmap does not invent a native resource write");}
    ComPtr<ID3D11DeviceContext1> one;context.As(&one);if(one){const unsigned values[]={11,22,33,44};one->UpdateSubresource1(copied.Get(),0,nullptr,values,0,0,0);Check(trace.events.back().command.slot==contextslots::UpdateSubresource1,"D3D11.1 aliases use the same captured native stream");const D3D11_RECT rectangle={1,1,3,3};one->ClearView(view.Get(),red,&rectangle,1);Check(trace.events.back().command.slot==contextslots::ClearView,"extended ClearView is observed instead of silently omitted");ContextHooks::Bypass bypass;Readback readback;const auto image=readback.Copy(context.Get(),target.Get());Check(image.bgra[(1*4+1)*4+2]==255&&image.bgra[0]==255&&image.bgra[2]==0,"native ClearView retains its rectangle and color across extended-interface forwarding");}
    {ContextHooks::Bypass bypass;Check(!hooks.Remove(),"a callback/replay bypass cannot free a vtable while it is executing");}hooks.Enable(true);
    unsigned count=contextslots::BaseCount;ComPtr<ID3D11DeviceContext2> two;ComPtr<ID3D11DeviceContext3> three;ComPtr<ID3D11DeviceContext4> four;context.As(&two);context.As(&three);context.As(&four);if(one.Get()==context.Get())count=contextslots::Context1Count;if(two.Get()==context.Get())count=contextslots::Context2Count;if(three.Get()==context.Get())count=contextslots::Context3Count;if(four.Get()==context.Get())count=contextslots::Context4Count;
    auto** shadow=*reinterpret_cast<void***>(context.Get());std::vector<void*> foreign(shadow,shadow+count);InterlockedExchangePointer(reinterpret_cast<PVOID volatile*>(context.Get()),foreign.data());Check(!hooks.Remove()&&*reinterpret_cast<void***>(context.Get())==foreign.data(),"removal preserves a foreign replacement vtable");InterlockedExchangePointer(reinterpret_cast<PVOID volatile*>(context.Get()),shadow);
    Check(hooks.Remove()&&hooks.Remove()&&!trace.mirrorError&&*reinterpret_cast<void***>(context.Get())==original,"normal removal restores the exact original COM vtable and releases ownership without observer errors");const auto observed=trace.events.size();context->ClearRenderTargetView(view.Get(),red);Check(trace.events.size()==observed,"removed context interception leaves native commands independent of the observer");
    std::printf("D3D11 context interception: %u root slots, %zu before/after observations, real Map success/failure and extended clear/copy PASS\n",count,observed);
}
static void GpuGeneratedGraph() {
    ComPtr<ID3D11Device> device;ComPtr<ID3D11DeviceContext> context;D3D_FEATURE_LEVEL feature{};Require(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&device,&feature,&context),"Create generated graph oracle");
    const char* vertex="float4 main(uint id:SV_VertexID):SV_Position{float2 p=float2((id<<1)&2,id&2);return float4(p*float2(2,-2)+float2(-1,1),0,1);}";
    const char* pixel="Texture2D image:register(t127);float4 main():SV_Target{return image.Load(int3(0,0,0));}";
    ComPtr<ID3DBlob> vs,ps,error;Require(D3DCompile(vertex,strlen(vertex),nullptr,nullptr,nullptr,"main","vs_4_0",0,0,&vs,&error),"Compile graph VS");Require(D3DCompile(pixel,strlen(pixel),nullptr,nullptr,nullptr,"main","ps_4_0",0,0,&ps,&error),"Compile graph PS");ComPtr<ID3D11VertexShader> vertexShader;ComPtr<ID3D11PixelShader> pixelShader;Require(device->CreateVertexShader(vs->GetBufferPointer(),vs->GetBufferSize(),nullptr,&vertexShader),"Create graph VS");Require(device->CreatePixelShader(ps->GetBufferPointer(),ps->GetBufferSize(),nullptr,&pixelShader),"Create graph PS");
    D3D11_TEXTURE2D_DESC desc{};desc.Width=desc.Height=4;desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;desc.Format=DXGI_FORMAT_R8G8B8A8_UNORM;desc.Usage=D3D11_USAGE_DEFAULT;desc.BindFlags=D3D11_BIND_RENDER_TARGET|D3D11_BIND_SHADER_RESOURCE;ComPtr<ID3D11Texture2D> source,output;ComPtr<ID3D11RenderTargetView> sourceView,outputView;ComPtr<ID3D11ShaderResourceView> sourceRead;
    Require(device->CreateTexture2D(&desc,nullptr,&source),"Create native generated source");Require(device->CreateTexture2D(&desc,nullptr,&output),"Create native generated output");Require(device->CreateRenderTargetView(source.Get(),nullptr,&sourceView),"Create native graph source RTV");Require(device->CreateRenderTargetView(output.Get(),nullptr,&outputView),"Create native graph output RTV");Require(device->CreateShaderResourceView(source.Get(),nullptr,&sourceRead),"Create native generated SRV");
    const float red[]={1,0,0,1},green[]={0,1,0,1},blue[]={0,0,1,1},yellow[]={1,1,0,1},black[]={0,0,0,1};context->ClearRenderTargetView(sourceView.Get(),red);context->ClearRenderTargetView(outputView.Get(),black);
    ID3D11ShaderResourceView* srv=sourceRead.Get();context->PSSetShaderResources(127,1,&srv);GraphicsInputs inputs(context.Get());ResourceVersions versions(context.Get());ContextTrace trace;trace.inputs=&inputs;ContextHooks hooks;Check(hooks.Install(context.Get(),trace.Observer()),"observe actual native binding hazards");hooks.Enable(true);
    ComPtr<ID3D11DeviceContext> firstContext,secondContext;Require(device->CreateDeferredContext(0,&firstContext),"Create graph A recording context");Require(device->CreateDeferredContext(0,&secondContext),"Create graph B recording context");ID3D11RenderTargetView* target=sourceView.Get();context->OMSetRenderTargets(1,&target,nullptr);context->OMSetRenderTargets(0,nullptr,nullptr);inputs.Bind(firstContext.Get(),versions);Check(versions.Used()==0,"an output binding's automatic SRV null is retained after that output is unbound");
    context->OMSetRenderTargets(1,&target,nullptr);context->PSSetShaderResources(127,1,&srv);context->OMSetRenderTargets(0,nullptr,nullptr);inputs.Bind(firstContext.Get(),versions);Check(versions.Used()==0,"a conflicting native SRV setter is tracked as null rather than revived in replay");
    target=outputView.Get();context->OMSetRenderTargets(1,&target,nullptr);context->PSSetShaderResources(127,1,&srv);Check(hooks.Remove()&&!trace.mirrorError,"binding hazard observation finishes without callback errors");Reject([&]{inputs.Bind(firstContext.Get(),versions);},"generated shader inputs require an explicit replay graph");
    RenderResources first(versions,device.Get()),second(versions,device.Get());const auto firstSource=first.Target(sourceView.Get()),secondSource=second.Target(sourceView.Get()),firstOutput=first.Target(outputView.Get()),secondOutput=second.Target(outputView.Get());
    Check(firstSource!=secondSource&&firstOutput!=secondOutput&&versions.Used()==256,"each semantic graph owns independently budgeted copies of the same native generated resources");Check(first.Target(sourceView.Get())==firstSource&&versions.Used()==256,"an unchanged graph view reuses its owned resource without another allocation");
    auto record=[&](ID3D11DeviceContext* deferred,RenderResources& graph,ID3D11RenderTargetView* generated,ID3D11RenderTargetView* result,const float* color){deferred->ClearState();deferred->ClearRenderTargetView(generated,color);deferred->ClearRenderTargetView(result,black);deferred->VSSetShader(vertexShader.Get(),nullptr,0);deferred->PSSetShader(pixelShader.Get(),nullptr,0);deferred->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);deferred->OMSetRenderTargets(1,&result,nullptr);D3D11_VIEWPORT viewport{};viewport.Width=viewport.Height=4;viewport.MaxDepth=1;deferred->RSSetViewports(1,&viewport);inputs.Bind(deferred,versions,graph.Mapper());deferred->Draw(3,0);ComPtr<ID3D11CommandList> list;Require(deferred->FinishCommandList(FALSE,&list),"Finish generated dependency list");return list;};
    auto firstList=record(firstContext.Get(),first,firstSource.Get(),firstOutput.Get(),green),secondList=record(secondContext.Get(),second,secondSource.Get(),secondOutput.Get(),blue);context->ClearRenderTargetView(sourceView.Get(),yellow);context->ExecuteCommandList(firstList.Get(),FALSE);context->ExecuteCommandList(secondList.Get(),FALSE);
    auto pixels=[&](ID3D11RenderTargetView* view){ComPtr<ID3D11Resource> resource;view->GetResource(&resource);ComPtr<ID3D11Texture2D> texture;Require(resource.As(&texture),"Read actual graph target");Readback readback;return readback.Copy(context.Get(),texture.Get()).bgra;};
    std::vector<unsigned char> expectedGreen(64),expectedBlue(64),expectedYellow(64),expectedBlack(64);for(size_t i=0;i<64;i+=4){expectedGreen[i+1]=expectedGreen[i+3]=255;expectedBlue[i]=expectedBlue[i+3]=255;expectedYellow[i+1]=expectedYellow[i+2]=expectedYellow[i+3]=255;expectedBlack[i+3]=255;}
    Check(pixels(firstOutput.Get())==expectedGreen&&pixels(secondOutput.Get())==expectedBlue,"two deferred semantic graphs sample their own ordered generated colors rather than the later native composite or each other's pass");Check(pixels(sourceView.Get())==expectedYellow&&pixels(outputView.Get())==expectedBlack,"owned graph replay preserves both original native source and output pixels");
    desc.Format=DXGI_FORMAT_R24G8_TYPELESS;desc.BindFlags=D3D11_BIND_DEPTH_STENCIL|D3D11_BIND_SHADER_RESOURCE;ComPtr<ID3D11Texture2D> depth;Require(device->CreateTexture2D(&desc,nullptr,&depth),"Create original typeless native depth/stencil");D3D11_DEPTH_STENCIL_VIEW_DESC depthDesc{};depthDesc.Format=DXGI_FORMAT_D24_UNORM_S8_UINT;depthDesc.ViewDimension=D3D11_DSV_DIMENSION_TEXTURE2D;ComPtr<ID3D11DepthStencilView> depthView;Require(device->CreateDepthStencilView(depth.Get(),&depthDesc,&depthView),"Create original depth view");context->ClearDepthStencilView(depthView.Get(),D3D11_CLEAR_DEPTH|D3D11_CLEAR_STENCIL,.25f,0x31);const auto firstDepth=first.Depth(depthView.Get()),secondDepth=second.Depth(depthView.Get());
    firstContext->ClearDepthStencilView(firstDepth.Get(),D3D11_CLEAR_DEPTH|D3D11_CLEAR_STENCIL,.5f,0x5a);secondContext->ClearDepthStencilView(secondDepth.Get(),D3D11_CLEAR_DEPTH|D3D11_CLEAR_STENCIL,.75f,0x67);Require(firstContext->FinishCommandList(FALSE,&firstList),"Finish owned graph depth A");Require(secondContext->FinishCommandList(FALSE,&secondList),"Finish owned graph depth B");context->ExecuteCommandList(firstList.Get(),FALSE);context->ExecuteCommandList(secondList.Get(),FALSE);
    auto depthPixels=[&](ID3D11Resource* resource){auto stagingDesc=desc;stagingDesc.Usage=D3D11_USAGE_STAGING;stagingDesc.BindFlags=0;stagingDesc.CPUAccessFlags=D3D11_CPU_ACCESS_READ;ComPtr<ID3D11Texture2D> staging;Require(device->CreateTexture2D(&stagingDesc,nullptr,&staging),"Create independent depth decoder");context->CopyResource(staging.Get(),resource);D3D11_MAPPED_SUBRESOURCE mapped{};Require(context->Map(staging.Get(),0,D3D11_MAP_READ,0,&mapped),"Read actual native depth bytes");std::array<UINT,16> result{};for(unsigned y=0;y<4;++y)memcpy(result.data()+y*4,static_cast<const unsigned char*>(mapped.pData)+y*mapped.RowPitch,16);context->Unmap(staging.Get(),0);return result;};
    ComPtr<ID3D11Resource> firstDepthResource,secondDepthResource;firstDepth->GetResource(&firstDepthResource);secondDepth->GetResource(&secondDepthResource);const auto nativeDepth=depthPixels(depth.Get()),ownedDepthA=depthPixels(firstDepthResource.Get()),ownedDepthB=depthPixels(secondDepthResource.Get());for(size_t i=0;i<nativeDepth.size();++i)Check((nativeDepth[i]>>24)==0x31&&(ownedDepthA[i]>>24)==0x5a&&(ownedDepthB[i]>>24)==0x67&&std::abs(static_cast<int>(nativeDepth[i]&0xffffff)-0x400000)<=1&&std::abs(static_cast<int>(ownedDepthA[i]&0xffffff)-0x800000)<=1&&std::abs(static_cast<int>(ownedDepthB[i]&0xffffff)-0xbfffff)<=1,"separate graph DSVs preserve independent actual depth/stencil bytes and leave native depth unchanged");
    std::printf("Generated GPU graph: actual output-to-SRV dependencies, separate passes, native hazard nulls and original target preservation PASS\n");
}
static void GpuFloatRouting() {
    ComPtr<ID3D11Device> device;ComPtr<ID3D11DeviceContext> context;D3D_FEATURE_LEVEL feature{};
    Require(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&device,&feature,&context),"Create HDR routing WARP oracle");
    const char* vertex="float4 main(uint id:SV_VertexID):SV_Position{float2 p=float2((id<<1)&2,id&2);return float4(p*float2(2,-2)+float2(-1,1),0,1);}";
    const char* pixel="Texture2D image:register(t0);float4 main():SV_Target{return image.Load(int3(0,0,0))*2;}";
    ComPtr<ID3DBlob> vs,ps,error;Require(D3DCompile(vertex,strlen(vertex),nullptr,nullptr,nullptr,"main","vs_4_0",0,0,&vs,&error),"Compile HDR route VS");Require(D3DCompile(pixel,strlen(pixel),nullptr,nullptr,nullptr,"main","ps_4_0",0,0,&ps,&error),"Compile HDR route PS");
    ComPtr<ID3D11VertexShader> vertexShader;ComPtr<ID3D11PixelShader> pixelShader;Require(device->CreateVertexShader(vs->GetBufferPointer(),vs->GetBufferSize(),nullptr,&vertexShader),"Create HDR route VS");Require(device->CreatePixelShader(ps->GetBufferPointer(),ps->GetBufferSize(),nullptr,&pixelShader),"Create HDR route PS");
    for(auto format:{DXGI_FORMAT_R8G8B8A8_UNORM,DXGI_FORMAT_R8G8B8A8_UNORM_SRGB,DXGI_FORMAT_R16G16B16A16_FLOAT}) {
        context->ClearState();D3D11_TEXTURE2D_DESC desc{};desc.Width=desc.Height=4;desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;desc.Format=format;desc.BindFlags=D3D11_BIND_RENDER_TARGET|D3D11_BIND_SHADER_RESOURCE;
        ComPtr<ID3D11Texture2D> source,output;ComPtr<ID3D11RenderTargetView> sourceView,outputView;ComPtr<ID3D11ShaderResourceView> sourceRead;
        Require(device->CreateTexture2D(&desc,nullptr,&source),"Create routed native source");Require(device->CreateTexture2D(&desc,nullptr,&output),"Create routed native output");Require(device->CreateRenderTargetView(source.Get(),nullptr,&sourceView),"Create routed source RTV");Require(device->CreateRenderTargetView(output.Get(),nullptr,&outputView),"Create routed output RTV");Require(device->CreateShaderResourceView(source.Get(),nullptr,&sourceRead),"Create routed source SRV");
        auto budget=std::make_shared<ResourceBudget>(512);ResourceVersions versions(context.Get(),budget),nextFrame(context.Get(),budget);desc.Format=DXGI_FORMAT_R32G32B32A32_FLOAT;
        auto sourceScratch=versions.Blank2D(desc),outputScratch=versions.Blank2D(desc);Check(versions.Used()==512&&nextFrame.Used()==512,"pending frames share the exact same GPU scratch budget");Reject([&]{nextFrame.Blank2D(desc);},"another frame cannot exceed live shared GPU retention");
        GraphicsInputs inputs(context.Get());ResourceChanges changes(versions);GraphicsPass first(context.Get(),versions,inputs),second(context.Get(),versions,inputs);
        for(auto* pass:{&first,&second}){pass->Replace(source.Get(),sourceScratch);pass->Replace(output.Get(),outputScratch);}
        Reject([&]{first.Replace(source.Get(),sourceScratch);},"duplicate routing cannot invalidate already cached views");
        PassTrace capture{inputs,changes,{{&first,&second}}};ContextHooks hooks;Check(hooks.Install(context.Get(),capture.Observer()),"install routed command recorder");hooks.Enable(true);
        const float light[]={.75f,.25f,.125f,1},black[]={0,0,0,0};context->ClearRenderTargetView(sourceView.Get(),light);context->ClearRenderTargetView(outputView.Get(),black);
        context->VSSetShader(vertexShader.Get(),nullptr,0);context->PSSetShader(pixelShader.Get(),nullptr,0);context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);ID3D11RenderTargetView* target=outputView.Get();context->OMSetRenderTargets(1,&target,nullptr);ID3D11ShaderResourceView* srv=sourceRead.Get();context->PSSetShaderResources(0,1,&srv);D3D11_VIEWPORT viewport{};viewport.Width=viewport.Height=4;viewport.MaxDepth=1;context->RSSetViewports(1,&viewport);
        context->Draw(3,0);Check(hooks.Remove()&&!capture.error,"float RTV and SRV routing records native clears/setters/draws");first.Finish();second.Finish();
        Readback readback;const auto native= format==DXGI_FORMAT_R16G16B16A16_FLOAT?Image():readback.Copy(context.Get(),output.Get());
        for(auto* pass:{&first,&second}) {
            pass->Execute();ComPtr<ID3D11Texture2D> result;Require(pass->Result(output.Get()).As(&result),"Read routed float output");const auto pixels=readback.CopyFloat(context.Get(),result.Get());
            for(size_t i=0;i<pixels.rgba.size();++i)Check(pixels.rgba[i]==light[i%4]*2,"actual float shader sampling preserves HDR and linear channels without native UNORM clamping or sRGB reinterpretation");
        }
        Check(versions.Used()==512,"two completed lists reuse two shared scratch targets without per-pass clones");
        if(format!=DXGI_FORMAT_R16G16B16A16_FLOAT)Check(readback.Copy(context.Get(),output.Get()).bgra==native.bgra,"executing HDR passes preserves original native UNORM/sRGB output bytes");
        // A segment ending before the consumer draw must retain its generated
        // source in the same graph. An independent second graph would seed the
        // subsequently changed native source instead and return the wrong pixels.
        context->ClearState();inputs.Capture();ResourceVersions segmentedVersions(context.Get());
        auto sharedGraph=std::make_shared<RenderResources>(segmentedVersions,device.Get());
        sharedGraph->Replace(source.Get(),sourceScratch);sharedGraph->Replace(output.Get(),outputScratch);
        auto segmentA=std::make_unique<GraphicsPass>(context.Get(),segmentedVersions,inputs,sharedGraph);
        ResourceChanges segmentChanges(segmentedVersions);PassTrace segmentTrace{inputs,segmentChanges,{{segmentA.get(),nullptr}}};ContextHooks segmentHooks;
        Check(segmentHooks.Install(context.Get(),segmentTrace.Observer()),"record first shared-graph segment");segmentHooks.Enable(true);
        const float segmentColor[]={.5f,.125f,.25f,1};context->ClearRenderTargetView(sourceView.Get(),segmentColor);Check(segmentHooks.Remove()&&!segmentTrace.error,"record generated source before segment boundary");segmentA->Finish();
        {ContextHooks::Bypass bypass;context->ClearRenderTargetView(sourceView.Get(),black);}
        auto segmentB=std::make_unique<GraphicsPass>(context.Get(),segmentedVersions,inputs,sharedGraph);segmentTrace.passes={{segmentB.get(),nullptr}};
        Check(segmentHooks.Install(context.Get(),segmentTrace.Observer()),"record second shared-graph segment");segmentHooks.Enable(true);
        context->VSSetShader(vertexShader.Get(),nullptr,0);context->PSSetShader(pixelShader.Get(),nullptr,0);context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);context->OMSetRenderTargets(1,&target,nullptr);context->PSSetShaderResources(0,1,&srv);context->RSSetViewports(1,&viewport);context->Draw(3,0);
        Check(segmentHooks.Remove()&&!segmentTrace.error,"record consumer draw after segment boundary");segmentB->Finish();sharedGraph.reset();segmentA->Execute();segmentA.reset();segmentB->Execute();
        ComPtr<ID3D11Texture2D> segmentedOutput;Require(segmentB->Result(output.Get()).As(&segmentedOutput),"Read shared segmented output");const auto segmentedPixels=readback.CopyFloat(context.Get(),segmentedOutput.Get());
        for(size_t i=0;i<segmentedPixels.rgba.size();++i)Check(segmentedPixels.rgba[i]==segmentColor[i%4]*2,"successive segments sample generated HDR bytes from the first segment after the native source changed and the first recorder was destroyed");
        Check(segmentedVersions.Used()==0,"explicit shared scratch prevents per-segment generated resource allocations");
        Reject([&]{GraphicsPass mismatched(context.Get(),versions,inputs,std::make_shared<RenderResources>(segmentedVersions,device.Get()));},"shared graph rejects a different version tracker");
        ResourceVersions validationVersions(context.Get());GraphicsPass invalid(context.Get(),validationVersions,inputs);invalid.Replace(output.Get(),outputScratch);
        for(auto slot:{contextslots::CopyResource,contextslots::CopySubresourceRegion,contextslots::ResolveSubresource,contextslots::UpdateSubresource}){GpuCommand command{};command.slot=slot;command.destination=output.Get();command.source=source.Get();Reject([&]{invalid.Before(command);},"converted output refuses unsafe native-format byte upload/copy/resolve");}
        GpuCommand copy{};copy.slot=contextslots::CopyResource;copy.source=output.Get();copy.destination=source.Get();Reject([&]{invalid.Before(copy);},"converted source cannot enter an incompatible native-format copy");
        Reject([&]{invalid.Replace(source.Get(),sourceScratch);},"routing changes refuse after recording begins");
        RenderResources graph(versions,device.Get());auto wrong=desc;wrong.Width=2;auto wrongScratch=std::make_shared<ResourceVersion>();ComPtr<ID3D11Texture2D> wrongTexture;Require(device->CreateTexture2D(&wrong,nullptr,&wrongTexture),"Create bad-dimension route control");wrongScratch->copy=wrongTexture;Reject([&]{graph.Replace(source.Get(),wrongScratch);},"mismatched route dimensions refuse before graph mutation");
    }
    std::printf("Shared HDR routing: actual UNORM/sRGB/FP16 shader-to-float passes, unclipped linear pixels, shared live budget and unsafe-copy refusal PASS\n");
}
static void GpuStateRoundTrip(bool srgb=false) {
    ComPtr<ID3D11Device> device;ComPtr<ID3D11DeviceContext> context;D3D_FEATURE_LEVEL feature{};
    Require(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&device,&feature,&context),"Create graphics-state GPU oracle");
    Reject([]{DrawState::Capture(nullptr);},"missing native GPU context cannot be snapshotted");
    ComPtr<ID3D11DeviceContext> deferred;Require(device->CreateDeferredContext(0,&deferred),"Create deferred replay destination");Reject([&]{DrawState::Capture(deferred.Get());},"unsupported deferred-context getters cannot masquerade as valid state");
    GraphicsInputs inputs(context.Get());ResourceVersions versions(context.Get());ContextTrace mirrored;mirrored.deferred=deferred.Get();mirrored.inputs=&inputs;ContextHooks setupHooks;Check(setupHooks.Install(context.Get(),mirrored.Observer()),"observe original pipeline setters for owned deferred command-list recording");setupHooks.Enable(true);context->ClearState();
    context->GSSetShader(nullptr,nullptr,0);context->HSSetShader(nullptr,nullptr,0);context->DSSetShader(nullptr,nullptr,0);context->CSSetShader(nullptr,nullptr,0);
    const char* vertex="float4 main(float2 position:POSITION):SV_Position{return float4(position,0,1);}";
    const char* pixel="cbuffer Color:register(b0){float4 color;} Texture2D image:register(t0);SamplerState pointSampler:register(s0);float4 main():SV_Target{return color*image.Sample(pointSampler,float2(.5,.5));}";
    ComPtr<ID3DBlob> vs,ps,error;Require(D3DCompile(vertex,strlen(vertex),nullptr,nullptr,nullptr,"main","vs_4_0",D3DCOMPILE_ENABLE_STRICTNESS,0,&vs,&error),"Compile state oracle VS");Require(D3DCompile(pixel,strlen(pixel),nullptr,nullptr,nullptr,"main","ps_4_0",D3DCOMPILE_ENABLE_STRICTNESS,0,&ps,&error),"Compile state oracle PS");
    ComPtr<ID3D11VertexShader> vertexShader;ComPtr<ID3D11PixelShader> pixelShader;Require(device->CreateVertexShader(vs->GetBufferPointer(),vs->GetBufferSize(),nullptr,&vertexShader),"Create state VS");Require(device->CreatePixelShader(ps->GetBufferPointer(),ps->GetBufferSize(),nullptr,&pixelShader),"Create state PS");context->VSSetShader(vertexShader.Get(),nullptr,0);context->PSSetShader(pixelShader.Get(),nullptr,0);
    const D3D11_INPUT_ELEMENT_DESC input={"POSITION",0,DXGI_FORMAT_R32G32_FLOAT,0,0,D3D11_INPUT_PER_VERTEX_DATA,0};ComPtr<ID3D11InputLayout> layout;Require(device->CreateInputLayout(&input,1,vs->GetBufferPointer(),vs->GetBufferSize(),&layout),"Create real input layout");context->IASetInputLayout(layout.Get());context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    const float positions[]={123,456,-1,-1,-1,3,3,-1};const unsigned short indices[]={65535,0,1,2,65535};
    D3D11_BUFFER_DESC desc{};desc.ByteWidth=sizeof(positions);desc.Usage=D3D11_USAGE_DEFAULT;desc.BindFlags=D3D11_BIND_VERTEX_BUFFER;D3D11_SUBRESOURCE_DATA initial{};initial.pSysMem=positions;
    ComPtr<ID3D11Buffer> vertices,indexBuffer,constant;Require(device->CreateBuffer(&desc,&initial,&vertices),"Create offset vertex buffer");desc.ByteWidth=sizeof(indices);desc.BindFlags=D3D11_BIND_INDEX_BUFFER;initial.pSysMem=indices;Require(device->CreateBuffer(&desc,&initial,&indexBuffer),"Create offset index buffer");
    UINT stride=8,offset=8;ID3D11Buffer* vb=vertices.Get();context->IASetVertexBuffers(0,1,&vb,&stride,&offset);context->IASetIndexBuffer(indexBuffer.Get(),DXGI_FORMAT_R16_UINT,2);
    std::array<float,256> constants{};const float color[]={.2f,.4f,.8f,.5f};std::copy(color,color+4,constants.begin());std::copy(color,color+4,constants.begin()+64);desc.ByteWidth=static_cast<UINT>(sizeof(constants));desc.BindFlags=D3D11_BIND_CONSTANT_BUFFER;initial.pSysMem=constants.data();Require(device->CreateBuffer(&desc,&initial,&constant),"Create ranged constant buffer");ID3D11Buffer* cb=constant.Get();context->PSSetConstantBuffers(0,1,&cb);
    ComPtr<ID3D11DeviceContext1> extended;context.As(&extended);D3D11_FEATURE_DATA_D3D11_OPTIONS options{};const bool ranged=extended&&SUCCEEDED(device->CheckFeatureSupport(D3D11_FEATURE_D3D11_OPTIONS,&options,sizeof(options)))&&options.ConstantBufferOffsetting;
    if(ranged){const UINT first=16,count=16;extended->PSSetConstantBuffers1(0,1,&cb,&first,&count);}
    D3D11_TEXTURE2D_DESC texture{};texture.Width=3;texture.Height=texture.MipLevels=texture.ArraySize=texture.SampleDesc.Count=1;texture.Format=DXGI_FORMAT_R32G32B32A32_FLOAT;texture.Usage=D3D11_USAGE_DEFAULT;texture.BindFlags=D3D11_BIND_SHADER_RESOURCE;const std::array<float,12> texels{{.8f,.3f,.1f,1,.5f,.7f,.2f,1,.1f,.6f,.9f,1}};initial.pSysMem=texels.data();initial.SysMemPitch=sizeof(texels);
    ComPtr<ID3D11Texture2D> source;ComPtr<ID3D11ShaderResourceView> resource;Require(device->CreateTexture2D(&texture,&initial,&source),"Create independently sampled source texture");Require(device->CreateShaderResourceView(source.Get(),nullptr,&resource),"Create texture SRV");ID3D11ShaderResourceView* srv=resource.Get();context->PSSetShaderResources(0,1,&srv);
    D3D11_SAMPLER_DESC samplerDesc{};samplerDesc.Filter=D3D11_FILTER_MIN_MAG_MIP_POINT;samplerDesc.AddressU=samplerDesc.AddressV=samplerDesc.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP;samplerDesc.MaxLOD=D3D11_FLOAT32_MAX;ComPtr<ID3D11SamplerState> sampler;Require(device->CreateSamplerState(&samplerDesc,&sampler),"Create point sampler");ID3D11SamplerState* sample=sampler.Get();context->PSSetSamplers(0,1,&sample);
#define VRV_BIND_SPARSE(Prefix) context->Prefix##SetConstantBuffers(13,1,&cb);context->Prefix##SetShaderResources(127,1,&srv);context->Prefix##SetSamplers(15,1,&sample)
    VRV_BIND_SPARSE(VS);VRV_BIND_SPARSE(PS);VRV_BIND_SPARSE(GS);VRV_BIND_SPARSE(HS);VRV_BIND_SPARSE(DS);
#undef VRV_BIND_SPARSE
    texture.Width=8;texture.Height=6;texture.Format=srgb?DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:DXGI_FORMAT_R8G8B8A8_UNORM;texture.Usage=D3D11_USAGE_DEFAULT;texture.BindFlags=D3D11_BIND_RENDER_TARGET;ComPtr<ID3D11Texture2D> target;ComPtr<ID3D11RenderTargetView> view;Require(device->CreateTexture2D(&texture,nullptr,&target),"Create state oracle color target");Require(device->CreateRenderTargetView(target.Get(),nullptr,&view),"Create state oracle RTV");ID3D11RenderTargetView* rtv=view.Get();context->OMSetRenderTargets(1,&rtv,nullptr);
    D3D11_RASTERIZER_DESC raster{};raster.FillMode=D3D11_FILL_SOLID;raster.CullMode=D3D11_CULL_NONE;raster.DepthClipEnable=raster.ScissorEnable=TRUE;ComPtr<ID3D11RasterizerState> rasterizer;Require(device->CreateRasterizerState(&raster,&rasterizer),"Create scissored rasterizer");context->RSSetState(rasterizer.Get());D3D11_VIEWPORT viewport{};viewport.Width=8;viewport.Height=6;viewport.MaxDepth=1;context->RSSetViewports(1,&viewport);const D3D11_RECT scissor={1,2,7,5};context->RSSetScissorRects(1,&scissor);
    D3D11_BLEND_DESC blendDesc{};auto& rt=blendDesc.RenderTarget[0];rt.BlendEnable=TRUE;rt.SrcBlend=D3D11_BLEND_SRC_ALPHA;rt.DestBlend=D3D11_BLEND_INV_SRC_ALPHA;rt.BlendOp=rt.BlendOpAlpha=D3D11_BLEND_OP_ADD;rt.SrcBlendAlpha=D3D11_BLEND_ONE;rt.DestBlendAlpha=D3D11_BLEND_ZERO;rt.RenderTargetWriteMask=D3D11_COLOR_WRITE_ENABLE_ALL;
    ComPtr<ID3D11BlendState> blend;Require(device->CreateBlendState(&blendDesc,&blend),"Create source-alpha blend state");const float factors[]={.13f,.27f,.39f,.51f};context->OMSetBlendState(blend.Get(),factors,0x12345679);
    D3D11_DEPTH_STENCIL_DESC depthDesc{};depthDesc.DepthFunc=D3D11_COMPARISON_ALWAYS;ComPtr<ID3D11DepthStencilState> depth;Require(device->CreateDepthStencilState(&depthDesc,&depth),"Create disabled depth state");context->OMSetDepthStencilState(depth.Get(),0x5a);
    Check(setupHooks.Remove()&&!mirrored.mirrorError,"all observed setters forward and mirror without callback failure");inputs.Bind(deferred.Get(),versions);deferred->DrawIndexed(3,0,0);ComPtr<ID3D11CommandList> pipeline;Require(deferred->FinishCommandList(FALSE,&pipeline),"Finish owned pipeline command list");viewport.Width=viewport.Height=1;
    const float background[]={.03f,.07f,.11f,.8f};Readback readback;context->ClearRenderTargetView(view.Get(),background);const auto empty=readback.Copy(context.Get(),target.Get());auto state=DrawState::Capture(context.Get());ContextTrace trace;ContextHooks hooks;Check(hooks.Install(context.Get(),trace.Observer()),"install actual draw observer on the independent GPU oracle");hooks.Enable(true);context->DrawIndexed(3,0,0);hooks.Enable(false);Check(trace.events.size()==2&&trace.events[0].command.slot==contextslots::DrawIndexed&&trace.events[0].command.numbers[0]==3&&trace.events[0].command.numbers[2]==0,"real indexed drawing keeps native arguments and one observer pair");Check(hooks.Remove(),"remove actual draw observation before state replay");const auto reference=readback.Copy(context.Get(),target.Get());Check(reference.bgra!=empty.bgra,"independent indexed textured draw actually changes the scissored pixels");
    context->ClearState();context->ClearRenderTargetView(view.Get(),background);state.Apply(context.Get());context->DrawIndexed(3,0,0);Check(readback.Copy(context.Get(),target.Get()).bgra==reference.bgra,"graphics state round trip reproduces every real GPU pixel after ClearState");
    context->ClearState();context->ClearRenderTargetView(view.Get(),background);context->ExecuteCommandList(pipeline.Get(),FALSE);Check(readback.Copy(context.Get(),target.Get()).bgra==reference.bgra,"mirrored native state setters reproduce real indexed textured pixels through a deferred command list");state.Apply(context.Get());
#define VRV_CHECK_SPARSE(Prefix) {ComPtr<ID3D11Buffer> restoredCb;ComPtr<ID3D11ShaderResourceView> restoredSrv;ComPtr<ID3D11SamplerState> restoredSample;context->Prefix##GetConstantBuffers(13,1,&restoredCb);context->Prefix##GetShaderResources(127,1,&restoredSrv);context->Prefix##GetSamplers(15,1,&restoredSample);Check(restoredCb==constant&&restoredSrv==resource&&restoredSample==sampler,"all five graphics stages retain their highest legal constant/resource/sampler slots");}
    VRV_CHECK_SPARSE(VS);VRV_CHECK_SPARSE(PS);VRV_CHECK_SPARSE(GS);VRV_CHECK_SPARSE(HS);VRV_CHECK_SPARSE(DS);
#undef VRV_CHECK_SPARSE
    if(ranged){UINT first=0,count=0;ComPtr<ID3D11Buffer> restored;extended->PSGetConstantBuffers1(0,1,&restored,&first,&count);Check(first==16&&count==16&&restored==constant,"D3D11.1 constant-buffer range survives actual GPU restoration");}
    {
        GraphicsPass full(context.Get(),versions,inputs),selected(context.Get(),versions,inputs);ResourceChanges changes(versions);PassTrace capture{inputs,changes,{{&full,&selected}}};ContextHooks recording;Check(recording.Install(context.Get(),capture.Observer()),"install complete graphics pass command observers");recording.Enable(true);
        context->ClearRenderTargetView(view.Get(),background);context->DrawIndexed(3,0,0);const float changedColor[]={.9f,.1f,.3f,.25f};std::copy(changedColor,changedColor+4,constants.begin());std::copy(changedColor,changedColor+4,constants.begin()+64);context->UpdateSubresource(constant.Get(),0,nullptr,constants.data(),0,0);const D3D11_BOX uploadBox={1,0,0,2,1,1};const float changedTexel[]={.25f,.5f,.9f,1};context->UpdateSubresource(source.Get(),0,&uploadBox,changedTexel,sizeof(changedTexel),0);capture.include[1]=false;context->DrawIndexed(3,0,0);
        Check(recording.Remove()&&!capture.error,"native clear, indexed draws and intervening constant upload record without replay errors");const auto nativeFull=readback.Copy(context.Get(),target.Get());Check(nativeFull.bgra!=reference.bgra,"independent native reference observes both real differently colored draws");full.Finish();selected.Finish();full.Execute();selected.Execute();
        ComPtr<ID3D11Texture2D> fullImage,selectedImage;Require(full.Result(target.Get()).As(&fullImage),"Read full recorded output");Require(selected.Result(target.Get()).As(&selectedImage),"Read filtered recorded output");Check(readback.Copy(context.Get(),fullImage.Get()).bgra==nativeFull.bgra&&readback.Copy(context.Get(),selectedImage.Get()).bgra==reference.bgra,"automatic same-frame GPU recording reproduces the full native result and independently selected first draw across a native constant-buffer upload");Check(readback.Copy(context.Get(),target.Get()).bgra==nativeFull.bgra,"recorded full/selected pass execution never changes the original native output");
        if(extended){GraphicsPass unsupported(context.Get(),versions,inputs);PassTrace failing{inputs,changes,{{&unsupported,nullptr}}};ContextHooks refusing;Check(refusing.Install(context.Get(),failing.Observer()),"observe an intentionally unsupported capture command");refusing.Enable(true);const float red[]={1,0,0,1};const D3D11_RECT rectangle={0,0,1,1};extended->ClearView(view.Get(),red,&rectangle,1);Check(refusing.Remove()&&failing.error,"unsupported GPU recording reports an explicit failure");const auto actual=readback.Copy(context.Get(),target.Get());Check(actual.bgra[0]==0&&actual.bgra[1]==0&&actual.bgra[2]==255&&actual.bgra[3]==255,"capture failure still forwards the unsupported native operation exactly once");}
        std::copy(color,color+4,constants.begin());std::copy(color,color+4,constants.begin()+64);context->UpdateSubresource(constant.Get(),0,nullptr,constants.data(),0,0);versions.Modified(constant.Get());context->UpdateSubresource(source.Get(),0,nullptr,texels.data(),sizeof(texels),0);versions.Modified(source.Get());
    }
    state.FreezeInputs(versions);Reject([&]{state.FreezeInputs(versions);},"the same graphics snapshot cannot accidentally freeze its already-versioned inputs again");
    constants.fill(0);context->UpdateSubresource(constant.Get(),0,nullptr,constants.data(),0,0);versions.Modified(constant.Get());std::array<float,8> erasedPositions{};context->UpdateSubresource(vertices.Get(),0,nullptr,erasedPositions.data(),0,0);versions.Modified(vertices.Get());std::array<unsigned short,5> erasedIndices{};context->UpdateSubresource(indexBuffer.Get(),0,nullptr,erasedIndices.data(),0,0);versions.Modified(indexBuffer.Get());
    const std::array<float,12> erasedTexels{};context->UpdateSubresource(source.Get(),0,nullptr,erasedTexels.data(),sizeof(erasedTexels),0);versions.Modified(source.Get());
    context->ClearRenderTargetView(view.Get(),background);context->DrawIndexed(3,0,0);Check(readback.Copy(context.Get(),target.Get()).bgra==empty.bgra,"the original GPU input mutation really removes the native test triangle");
    context->ClearState();state.Apply(context.Get());context->DrawIndexed(3,0,0);Check(readback.Copy(context.Get(),target.Get()).bgra==reference.bgra,"frozen pipeline plus real GPU versions replays old geometry/constants/texture after every original input changed");
    context->ClearState();context->ClearRenderTargetView(view.Get(),background);context->ExecuteCommandList(pipeline.Get(),FALSE);Check(readback.Copy(context.Get(),target.Get()).bgra==reference.bgra,"mirrored command list plus tracked input versions survives later original geometry/index/constants/texture writes");
    Reject([&]{inputs.Bind(context.Get(),versions);},"input version binding refuses the original immediate context before mutation");Reject([&]{GraphicsInputs invalid(deferred.Get());},"input getters refuse unsupported deferred contexts");
    ComPtr<ID3D11Device> otherDevice;ComPtr<ID3D11DeviceContext> other;Require(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&otherDevice,&feature,&other),"Create cross-device negative control");Reject([&]{state.Apply(other.Get());},"cross-device bindings are refused before destination mutation");
    desc.ByteWidth=64;desc.BindFlags=D3D11_BIND_STREAM_OUTPUT;ComPtr<ID3D11Buffer> stream;Require(device->CreateBuffer(&desc,nullptr,&stream),"Create stream-output negative control");ID3D11Buffer* so=stream.Get();UINT start=0;context->SOSetTargets(1,&so,&start);Reject([&]{DrawState::Capture(context.Get());},"stream-output side effects cannot silently reuse a graphics-only snapshot");context->SOSetTargets(0,nullptr,nullptr);
    D3D11_QUERY_DESC query{};query.Query=D3D11_QUERY_OCCLUSION_PREDICATE;ComPtr<ID3D11Predicate> predicate;Require(device->CreatePredicate(&query,&predicate),"Create native predicate negative control");context->SetPredication(predicate.Get(),TRUE);Reject([&]{DrawState::Capture(context.Get());},"mutable GPU predicate results require explicit recording support");context->SetPredication(nullptr,FALSE);
    desc.BindFlags=D3D11_BIND_UNORDERED_ACCESS;desc.MiscFlags=D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;desc.StructureByteStride=4;ComPtr<ID3D11Buffer> writable;ComPtr<ID3D11UnorderedAccessView> uav;Require(device->CreateBuffer(&desc,nullptr,&writable),"Create GPU write negative control");Require(device->CreateUnorderedAccessView(writable.Get(),nullptr,&uav),"Create bound graphics UAV");ID3D11UnorderedAccessView* write=uav.Get();const UINT keep=0xffffffff;context->OMSetRenderTargetsAndUnorderedAccessViews(1,&rtv,nullptr,1,1,&write,&keep);Reject([&]{DrawState::Capture(context.Get());},"nonzero UAV slot after a bound RTV is detected before unsupported replay");
    context->ClearState();std::printf("GPU graphics-state round trip (%s): actual indexed/scissored/textured blend, five sparse stages, constant-buffer ranges %s\n",srgb?"sRGB":"UNORM",ranged?"exercised":"not supported by fixture device");
}
static void GpuMattes(const fs::path& fixture={},const fs::path& hdrFixture={}) {
    ComPtr<ID3D11Device> device;ComPtr<ID3D11DeviceContext> context;D3D_FEATURE_LEVEL feature{};
    Require(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&device,&feature,&context),"Create matte GPU oracle");
    const char* vertex="float4 main(uint id:SV_VertexID):SV_Position {float2 p=float2((id<<1)&2,id&2);return float4(p*float2(2,-2)+float2(-1,1),0,1);}";
    const char* pixel="cbuffer Color:register(b0){float4 color;} float4 main():SV_Target{return color;}";
    ComPtr<ID3DBlob> vs,ps,error;Require(D3DCompile(vertex,strlen(vertex),nullptr,nullptr,nullptr,"main","vs_4_0",D3DCOMPILE_ENABLE_STRICTNESS,0,&vs,&error),"Compile independent matte VS");
    Require(D3DCompile(pixel,strlen(pixel),nullptr,nullptr,nullptr,"main","ps_4_0",D3DCOMPILE_ENABLE_STRICTNESS,0,&ps,&error),"Compile independent matte PS");
    ComPtr<ID3D11VertexShader> vertexShader;ComPtr<ID3D11PixelShader> pixelShader;
    Require(device->CreateVertexShader(vs->GetBufferPointer(),vs->GetBufferSize(),nullptr,&vertexShader),"Create matte VS");
    Require(device->CreatePixelShader(ps->GetBufferPointer(),ps->GetBufferSize(),nullptr,&pixelShader),"Create matte PS");
    D3D11_BUFFER_DESC cb{};cb.ByteWidth=16;cb.Usage=D3D11_USAGE_DEFAULT;cb.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
    ComPtr<ID3D11Buffer> constant;Require(device->CreateBuffer(&cb,nullptr,&constant),"Create matte color buffer");
    context->VSSetShader(vertexShader.Get(),nullptr,0);context->PSSetShader(pixelShader.Get(),nullptr,0);ID3D11Buffer* binding=constant.Get();context->PSSetConstantBuffers(0,1,&binding);context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    D3D11_RASTERIZER_DESC raster{};raster.FillMode=D3D11_FILL_SOLID;raster.CullMode=D3D11_CULL_NONE;raster.DepthClipEnable=TRUE;
    ComPtr<ID3D11RasterizerState> rasterizer;Require(device->CreateRasterizerState(&raster,&rasterizer),"Create matte rasterizer");context->RSSetState(rasterizer.Get());
    D3D11_DEPTH_STENCIL_DESC depth{};depth.DepthEnable=FALSE;depth.DepthFunc=D3D11_COMPARISON_ALWAYS;
    ComPtr<ID3D11DepthStencilState> depthState;Require(device->CreateDepthStencilState(&depth,&depthState),"Create matte depth state");context->OMSetDepthStencilState(depthState.Get(),0);
    D3D11_VIEWPORT viewport{};viewport.Width=5;viewport.Height=3;viewport.MaxDepth=1;context->RSSetViewports(1,&viewport);
    // The fourth row lies outside the viewport: it remains an empty cutout.
    D3D11_TEXTURE2D_DESC desc{};desc.Width=5;desc.Height=4;desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;desc.Format=DXGI_FORMAT_R32G32B32A32_FLOAT;desc.Usage=D3D11_USAGE_DEFAULT;desc.BindFlags=D3D11_BIND_RENDER_TARGET;
    ComPtr<ID3D11Texture2D> target;ComPtr<ID3D11RenderTargetView> view;Require(device->CreateTexture2D(&desc,nullptr,&target),"Create unclipped floating matte target");Require(device->CreateRenderTargetView(target.Get(),nullptr,&view),"Create floating matte RTV");
    ID3D11RenderTargetView* render=view.Get();context->OMSetRenderTargets(1,&render,nullptr);
    std::array<ComPtr<ID3D11BlendState>,3> blends;
    for(int mode=0;mode<3;++mode){D3D11_BLEND_DESC blend{};auto& rt=blend.RenderTarget[0];rt.BlendEnable=TRUE;rt.RenderTargetWriteMask=D3D11_COLOR_WRITE_ENABLE_ALL;rt.BlendOp=rt.BlendOpAlpha=D3D11_BLEND_OP_ADD;
        rt.SrcBlend=mode==2?D3D11_BLEND_ZERO:D3D11_BLEND_ONE;rt.DestBlend=mode==0?D3D11_BLEND_INV_SRC_ALPHA:mode==1?D3D11_BLEND_ONE:D3D11_BLEND_SRC_COLOR;
        rt.SrcBlendAlpha=D3D11_BLEND_ONE;rt.DestBlendAlpha=D3D11_BLEND_INV_SRC_ALPHA;Require(device->CreateBlendState(&blend,&blends[mode]),"Create independent source-over/add/multiply GPU blend");}
    float colors[][4]={{.2f,.04f,.32f,.4f},{.1f,.45f,.8f,0},{.65f,.85f,.5f,1}};
    Readback readback;
    const auto draw=[&](unsigned scene,const float* background){context->ClearRenderTargetView(view.Get(),background);
        for(unsigned mode=0;mode<3;++mode)if(scene&(1U<<mode)){context->UpdateSubresource(constant.Get(),0,nullptr,colors[mode],0,0);context->OMSetBlendState(blends[mode].Get(),nullptr,0xffffffff);context->Draw(3,0);}
        return readback.CopyFloat(context.Get(),target.Get());};
    const float blackClear[]={0,0,0,1},whiteClear[]={1,1,1,1};const double backgrounds[]={0,.11,.73,1};
    std::unique_ptr<Session> take;std::unique_ptr<PngWriter> png;
    if(!fixture.empty()){Settings settings;settings.folder=fixture;settings.fps={24,1};settings.layers={{true,true,false,true,false}};settings.cutouts[Effects]=true;settings.camera=settings.audio=false;
        take=std::make_unique<Session>();png=std::make_unique<PngWriter>();take->Start(settings,desc.Width,desc.Height);}
    for(unsigned scene=0;scene<8;++scene){const auto black=draw(scene,blackClear),white=draw(scene,whiteClear);const auto cutout=Decompose(black,white);
        if(!scene)for(size_t i=3;i<cutout.color.bgra.size();i+=4)Check(cutout.color.bgra[i]==0&&cutout.emission.bgra[i]==0&&cutout.transmission.bgra[i]==0,"empty matte has genuinely transparent cutouts, never a raw black rectangle");
        if(scene==2){Check(white.rgba[2]>1.79f&&cutout.color.bgra[3]==0&&cutout.emission.bgra[3]>0,"float white pass retains additive light and identifies glow independently of opacity");
            auto clippedBlack=black,clippedWhite=white;for(auto* image:{&clippedBlack,&clippedWhite})for(float& value:image->rgba)value=(std::max)(0.f,(std::min)(1.f,value));
            Check(Decompose(clippedBlack,clippedWhite).color.bgra[3]>0,"UNORM clipping control proves ordinary black/white screenshots would misclassify additive glow");}
        for(unsigned background=0;background<4;++background){const float clear[]={static_cast<float>(backgrounds[background]),static_cast<float>(backgrounds[(background+1)%4]),static_cast<float>(backgrounds[(background+2)%4]),1};const auto actual=draw(scene,clear);
            for(size_t i=0;i<actual.rgba.size();i+=4)for(unsigned channel=0;channel<3;++channel){const auto slot=i+2-channel;
                const double mask=cutout.transmission.bgra[i+3]/255.,a=cutout.color.bgra[i+3]/255.,light=cutout.emission.bgra[i+3]/255.;
                double value=clear[channel]*(1-mask+mask*cutout.transmission.bgra[slot]/255.);value=value*(1-a)+a*cutout.color.bgra[slot]/255.+light*cutout.emission.bgra[slot]/255.;
                const double expected=(std::max)(0.,(std::min)(1.,static_cast<double>(actual.rgba[i+channel])));
                Check(std::fabs((std::min)(1.,value)-expected)<.012,"RGBA cutout, additive and colored-transmission passes recompose independent GPU rendering within8-bit quantization");}
            if(take){Frame frame;frame.layers[Effects]=cutout.color;frame.emission[Effects]=cutout.emission;frame.transmission[Effects]=cutout.transmission;
                for(int layer:{Composite,World}){auto& image=frame.layers[layer];image.width=desc.Width;image.height=desc.Height;image.bgra.resize(actual.rgba.size());
                    for(size_t i=0;i<image.bgra.size();i+=4){const float* color=layer==Composite?actual.rgba.data()+i:clear;image.bgra[i]=Channel(color[2]);image.bgra[i+1]=Channel(color[1]);image.bgra[i+2]=Channel(color[0]);image.bgra[i+3]=255;}}
                take->Append(*png,frame);}
        }
    }
    if(take)take->Finish();
    // Independent native UNORM control: intermediate clipping changes the
    // result even when the float black/white pair looks perfectly affine.
    desc.Format=DXGI_FORMAT_R8G8B8A8_UNORM;ComPtr<ID3D11Texture2D> nativeTarget;ComPtr<ID3D11RenderTargetView> nativeView;
    Require(device->CreateTexture2D(&desc,nullptr,&nativeTarget),"Create actual LDR clipping control");Require(device->CreateRenderTargetView(nativeTarget.Get(),nullptr,&nativeView),"Create LDR clipping RTV");
    const float holdout[]={.21f,.73f,.61f,1};
    for(unsigned scene:{1U,2U,7U}){
        context->OMSetRenderTargets(1,&render,nullptr);const auto black=draw(scene,blackClear),white=draw(scene,whiteClear);
        ID3D11RenderTargetView* native=nativeView.Get();context->OMSetRenderTargets(1,&native,nullptr);context->ClearRenderTargetView(nativeView.Get(),holdout);const auto background=readback.Copy(context.Get(),nativeTarget.Get());
        for(unsigned mode=0;mode<3;++mode)if(scene&(1U<<mode)){context->UpdateSubresource(constant.Get(),0,nullptr,colors[mode],0,0);context->OMSetBlendState(blends[mode].Get(),nullptr,0xffffffff);context->Draw(3,0);}
        const auto actual=readback.Copy(context.Get(),nativeTarget.Get());
        if(scene==7)Reject([&]{ValidateResponse(black,white,background,actual);},"real intermediate UNORM clipping is detected rather than falsely claiming lossless affine effects");
        else{ValidateResponse(black,white,background,actual);Check(true,"ordinary source-over and final additive clipping validate against independent native-format GPU passes");}
    }
    FloatImage a;a.width=a.height=1;a.rgba={0,0,0,1};auto b=a;b.rgba={1,1,1,1};
    auto broken=b;broken.rgba[0]=-1;Reject([&]{Decompose(a,broken);},"negative/non-affine transmittance is not silently presented as a valid cutout");
    broken=b;broken.rgba[2]=(std::numeric_limits<float>::quiet_NaN)();Reject([&]{Decompose(a,broken);},"nonfinite GPU color is rejected");
    broken=b;broken.width=2;Reject([&]{Decompose(a,broken);},"mismatched matte frames are rejected");
    const float hdrColors[][4]={{2,.6f,.1f,.4f},{3,.75f,1.5f,0},{1.5f,.8f,2,1}};memcpy(colors,hdrColors,sizeof(colors));context->OMSetRenderTargets(1,&render,nullptr);ExrWriter exr(ExrWriter::Compression::None);
    if(!hdrFixture.empty())for(const char* layer:{"normal","emission","transmission","background","reference"})fs::create_directories(hdrFixture/layer);
    for(unsigned scene=0;scene<8;++scene){const auto black=draw(scene,blackClear),white=draw(scene,whiteClear);const auto cutout=DecomposeFloat(black,white);
        for(unsigned background=0;background<4;++background){const float clear[]={static_cast<float>(backgrounds[background]*3),static_cast<float>(backgrounds[(background+1)%4]*2),static_cast<float>(backgrounds[(background+2)%4]*4),1};const auto actual=draw(scene,clear);FloatImage world;world.width=actual.width;world.height=actual.height;world.rgba.resize(actual.rgba.size());
            for(size_t i=0;i<actual.rgba.size();i+=4){for(unsigned c=0;c<4;++c)world.rgba[i+c]=clear[c];for(unsigned c=0;c<3;++c){const double tint=cutout.transmission.rgba[i+3],alpha=cutout.color.rgba[i+3],glow=cutout.emission.rgba[i+3];const double composed=clear[c]*(1-tint+tint*cutout.transmission.rgba[i+c])*(1-alpha)+alpha*cutout.color.rgba[i+c]+glow*cutout.emission.rgba[i+c];Check(std::fabs(composed-actual.rgba[i+c])<.00001,"floating HDR cutouts match independent real GPU source-over/add/amplifying multiply without display clipping");}}
            if(!hdrFixture.empty()){const auto frame=Number(scene*4+background);auto write=[&](const char* layer,const FloatImage& image){exr.Write(hdrFixture/layer/(std::string(layer)+"_"+frame+".exr"),image);};write("normal",cutout.color);write("emission",cutout.emission);write("transmission",cutout.transmission);write("background",world);write("reference",actual);}
        }
    }
}
static unsigned beforePresent=0,afterPresent=0,nativePresent=0,seenSync=0,seenFlags=0;
static IDXGISwapChain* seenChain=nullptr;
static HRESULT seenResult=S_OK,presentResult=static_cast<HRESULT>(0x887a0005);
static void CaptureBefore(IDXGISwapChain* chain,UINT sync,UINT flags)noexcept{++beforePresent;seenChain=chain;seenSync=sync;seenFlags=flags;__asm {xorps xmm0,xmm0}}
static void CaptureAfter(HRESULT result)noexcept{++afterPresent;seenResult=result;__asm {xorps xmm0,xmm0}}
static HRESULT __stdcall NativePresent(IDXGISwapChain* chain,UINT sync,UINT flags){++nativePresent;Check(chain==seenChain||!beforePresent,"native Present keeps its exact chain argument");Check(sync==2&&flags==0x345,"native Present keeps its sync interval and flag stack arguments");return presentResult;}
static unsigned itemEvents=0,itemDraws=0;
static std::array<ItemEvent,8> capturedItemEvents;
static std::uintptr_t expectedItem=0;
static void ItemObserved(ItemEvent event,std::uintptr_t item)noexcept{Check(item==expectedItem,"enqueue and deferred native dispatch identify the same original render item");Check(itemEvents<capturedItemEvents.size(),"render item event log stays bounded");capturedItemEvents[itemEvents++]=event;__asm {xorps xmm0,xmm0}}
static void __fastcall DrawItem(void* item,void*){Check(reinterpret_cast<std::uintptr_t>(item)==expectedItem,"native item virtual method retains its original this pointer");++itemDraws;}
__declspec(naked) static void RunItem(void*,void*) {
    __asm {
        push esi
        mov esi,[esp+8]
        mov eax,[esp+12]
        call eax
        pop esi
        ret
    }
}
__declspec(naked) static HRESULT RunPresent(IDXGISwapChain*,UINT,UINT,void*) {
    __asm {
        push ebp
        mov ebp,esp
        sub esp,068h
        mov edx,[ebp+8]
        mov ecx,[ebp+12]
        mov eax,[ebp+16]
        mov [esp+060h],eax
        call dword ptr[ebp+20]
        mov esp,ebp
        pop ebp
        ret
    }
}
static void NativeSourceHooks(unsigned char* image,HMODULE module);
static void NativeCameraSnapshot(unsigned char* image,HMODULE module);
static void NativeCaptureTargets(unsigned char* image,HMODULE module);
static void NativePerformanceTrace(const fs::path& root) {
    vrv::performance::PresentTrace trace;
    vrv::performance::PresentTrace::Output output;
    const auto path = root / L"performance.csv";
    trace.Configure(path, 120);
    trace.Begin(false);
    trace.End(true);
    Check(trace.Arm() && !trace.Arm(), "only the first active mission update arms the presentation trace");
    trace.Begin(false);
    trace.End(true);
    trace.Begin(true);
    trace.End(true);
    trace.Begin(false);
    trace.End(false);
    trace.Begin(false);
    trace.End(true);
    Check(!trace.Take(output, false), "an unfinished trace is kept until the window ends or the mission exits");
    Check(trace.Take(output, true) && output.samples.size() == 1 && !output.complete && !output.capped,
          "test and failed presents are excluded from the saved cadence");
    Check(output.Save() && !output.Save() && !trace.Take(output, true), "a trace saves once without replacing evidence");
}
static void NativePresentationHooks() {
    using namespace vrv::messages;
    auto* image=static_cast<unsigned char*>(VirtualAlloc(nullptr,EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));Check(image!=nullptr,"reserve relocated native presentation fixture");
    for(DWORD rva:std::array<DWORD,5>{{0,PresentBeforeRva&~4095U,PresentResultRva&~4095U,ItemEnqueueRva&~4095U,ItemBeforeRva&~4095U}})Check(VirtualAlloc(image+rva,4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit isolated native code/result pages");
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=EngineTimestamp;nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=EngineImageSize;
    auto* before=image+PresentBeforeRva;memcpy(before,PresentBeforeBytes,sizeof(PresentBeforeBytes));
    const unsigned char dispatch[]={0x8b,0x02,0x52,0xff,0x50,0x20};memcpy(before+sizeof(PresentBeforeBytes),dispatch,sizeof(dispatch));
    unsigned char post[PresentAfterSize]={0xa3};const auto result=reinterpret_cast<std::uintptr_t>(image+PresentResultRva);memcpy(post+1,&result,4);memcpy(image+PresentAfterRva,post,sizeof(post));image[PresentAfterRva+sizeof(post)]=0xc3;
    void* table[9]={};table[8]=reinterpret_cast<void*>(&NativePresent);void** chain=table;
    auto* swap=reinterpret_cast<IDXGISwapChain*>(&chain);auto module=reinterpret_cast<HMODULE>(image);
    PresentationHooks hook,other;before[0]^=1;Check(!hook.Install(module,CaptureBefore,CaptureAfter),"unrecognized native instruction bytes refuse hooks");before[0]^=1;
    Check(hook.Install(module,CaptureBefore,CaptureAfter)&&hook.Install(module,CaptureBefore,CaptureAfter),"reviewed relocated presentation hooks install idempotently");
    Check(!other.Install(module,CaptureBefore,CaptureAfter),"a second observer cannot steal active presentation hooks");
    const auto baselineBefore=beforePresent,baselineAfter=afterPresent;
    Check(RunPresent(swap,2,0x345,before)==presentResult&&beforePresent==baselineBefore&&afterPresent==baselineAfter,"disabled native capture bypasses observers and preserves original Present");
    hook.Enable(true);Check(RunPresent(swap,2,0x345,before)==presentResult&&beforePresent==baselineBefore+1&&afterPresent==baselineAfter+1,"actual x86 Present dispatch invokes both observers once and preserves full HRESULT");
    Check(seenChain==swap&&seenSync==2&&seenFlags==0x345&&seenResult==presentResult&&*reinterpret_cast<HRESULT*>(image+PresentResultRva)==presentResult,"pre/post observers see the original arguments/result and preserve the relocated native store");
    presentResult=S_OK;Check(RunPresent(swap,2,0x345,before)==S_OK&&seenResult==S_OK,"a later successful Present replaces the prior error result");
    hook.Enable(false);Check(RunPresent(swap,2,0x345,before)==S_OK&&afterPresent==baselineAfter+2,"turning capture off restores the fast native bypass");
    Check(hook.Remove()&&hook.Remove()&&!memcmp(before,PresentBeforeBytes,sizeof(PresentBeforeBytes))&&!memcmp(image+PresentAfterRva,post,sizeof(post)),"removal restores both original instruction windows exactly");
    Check(RunPresent(swap,2,0x345,before)==S_OK&&nativePresent==5,"removed hooks leave native dispatch fully functional");
    memcpy(image+ItemEnqueueRva,ItemEnqueueBytes,sizeof(ItemEnqueueBytes));const unsigned char enqueueReturn[]={0xc9,0x8b,0xc1,0xc3};memcpy(image+ItemEnqueueRva+sizeof(ItemEnqueueBytes),enqueueReturn,sizeof(enqueueReturn));
    memcpy(image+ItemBeforeRva,ItemBeforeBytes,sizeof(ItemBeforeBytes));unsigned char itemPost[ItemAfterSize]={0xff,0x05};const auto counter=reinterpret_cast<std::uintptr_t>(image+ItemCounterRva);memcpy(itemPost+2,&counter,4);memcpy(image+ItemAfterRva,itemPost,sizeof(itemPost));image[ItemAfterRva+sizeof(itemPost)]=0xc3;
    void* itemTable[2]={nullptr,reinterpret_cast<void*>(&DrawItem)};void** item=itemTable;expectedItem=reinterpret_cast<std::uintptr_t>(&item);
    const auto enqueue=reinterpret_cast<void* (__fastcall*)(void*,void*)>(image+ItemEnqueueRva);
    RenderItemHooks itemHook,competitor;Check(itemHook.Install(module,ItemObserved)&&itemHook.Install(module,ItemObserved)&&!competitor.Install(module,ItemObserved),"render item hooks install once with one observer owner");
    Check(enqueue(&item,nullptr)==&item&&itemEvents==0,"disabled enqueue preserves its native input/result without observing");RunItem(&item,image+ItemBeforeRva);Check(itemEvents==0&&itemDraws==1,"disabled render-item hooks preserve native virtual dispatch");
    itemHook.Enable(true);Check(enqueue(&item,nullptr)==&item,"enabled enqueue preserves the native item result");RunItem(&item,image+ItemBeforeRva);
    Check(itemEvents==3&&capturedItemEvents[0]==ItemEvent::Enqueue&&capturedItemEvents[1]==ItemEvent::BeforeDraw&&capturedItemEvents[2]==ItemEvent::AfterDraw&&itemDraws==2,"enqueue and later sorted draw produce exactly one ordered before/after event around the native call");
    Check(*reinterpret_cast<unsigned*>(image+ItemCounterRva)==2,"item observation preserves the relocated native draw counter");
    Check(itemHook.Remove()&&itemHook.Remove()&&!memcmp(image+ItemEnqueueRva,ItemEnqueueBytes,sizeof(ItemEnqueueBytes))&&!memcmp(image+ItemBeforeRva,ItemBeforeBytes,sizeof(ItemBeforeBytes))&&!memcmp(image+ItemAfterRva,itemPost,sizeof(itemPost)),"all three render-item windows restore their exact original bytes");
    RunItem(&item,image+ItemBeforeRva);Check(itemDraws==3&&itemEvents==3,"removed item hooks leave native virtual draw running without callbacks");
    NativeSourceHooks(image,module);
    NativeCameraSnapshot(image,module);
    NativeCaptureTargets(image,module);
    Check(VirtualFree(image,0,MEM_RELEASE)!=FALSE,"release only the owned native presentation fixture");
}
static void CategoryTests() {
    RenderCategories tags;tags.BeginFrame();Check(tags.Current()==Other,"unscoped graphics use the configurable Other layer");tags.Enter(World);tags.Enqueue(10);tags.Enter(Objects);
    std::thread worker([&]{tags.Enqueue(20);});worker.join();tags.Leave(Objects);tags.Leave(World);tags.BeforeDraw(20);Check(tags.Current()==Objects,"a sorted deferred draw keeps the category captured on its worker enqueue");
    tags.Enter(Effects);tags.Enqueue(30);tags.Leave(Effects);tags.BeforeDraw(10);Check(tags.Current()==World,"nested native draw temporarily restores its own original category");tags.AfterDraw(10);Check(tags.Current()==Objects,"nested draw exit restores the outer category");tags.AfterDraw(20);Check(tags.Current()==Other,"last draw exit restores the original source category");
    tags.BeforeDraw(30);Check(tags.Current()==Effects,"an effect queued inside an object draw remains a separate effect");Reject([&]{tags.AfterDraw(31);},"mismatched item completion refuses category corruption");tags.AfterDraw(30);
    tags.Enqueue(30);tags.BeforeDraw(30);Check(tags.Current()==Other,"reused native item pointers receive their new enqueue category");tags.AfterDraw(30);tags.BeginFrame();tags.BeforeDraw(20);Check(tags.Current()==Other,"a new frame cannot inherit a stale pointer tag");tags.AfterDraw(20);
    tags.Enter(World);Reject([&]{tags.BeginFrame();},"unbalanced native scope cannot be erased by a new frame");Reject([&]{tags.Leave(Effects);},"mismatched source leave refuses incorrect stack restoration");tags.Leave(World);
    for(unsigned i=0;i<64;++i)tags.Enter(World);Reject([&]{tags.Enter(World);},"native category nesting has a fixed memory bound");for(unsigned i=0;i<64;++i)tags.Leave(World);
    bool foreignRejected=false;std::thread foreign([&]{try{tags.Enter(World);}catch(const std::exception&){foreignRejected=true;}});foreign.join();Check(foreignRejected,"only the immediate render owner may change source scopes");
    tags.Enter(Effects);std::array<std::thread,4> workers;for(unsigned t=0;t<workers.size();++t)workers[t]=std::thread([&,t]{for(unsigned i=0;i<64;++i)tags.Enqueue(1000+t*64+i);});for(auto& thread:workers)thread.join();tags.Leave(Effects);
    for(unsigned t=0;t<workers.size();++t){const auto item=1000+t*64+63;tags.BeforeDraw(item);Check(tags.Current()==Effects,"concurrent native worker batches retain synchronized source labels");tags.AfterDraw(item);}
    RenderCategories bounded(1);bounded.Enqueue(1);bounded.Enter(World);bounded.Enqueue(1);bounded.Leave(World);Reject([&]{bounded.Enqueue(2);},"unique frame item tags obey their bounded budget while pointer reuse is allowed");bounded.BeginFrame();bounded.Enqueue(2);
}
static RenderCategories* sourceTags=nullptr;
static Layer expectedSource=Other;
static unsigned sourcePayloads=0;
static bool pendingSourceExpected=false;
static unsigned sourceSceneEnds=0;
static unsigned sourceFramesReady=0;
static void __cdecl PendingSourcePresentation(){if(!pendingSourceExpected)return;sourceTags->BeforeDraw(1006);Check(sourceTags->Current()==Effects,"pending previous-frame Present retains its semantic tags until after presentation");sourceTags->AfterDraw(1006);}
static void SourceObserved(SourceEvent event,Layer layer)noexcept {
    try{if(event==SourceEvent::FrameBegin)sourceTags->BeginFrame();else if(event==SourceEvent::Enter)sourceTags->Enter(layer);else if(event==SourceEvent::Leave)sourceTags->Leave(layer);else if(event==SourceEvent::FrameReady)++sourceFramesReady;else ++sourceSceneEnds;}catch(const std::exception& error){std::fprintf(stderr,"Native source observer: %s\n",error.what());Check(false,"reviewed source hook events stay balanced");}
}
static void __cdecl SourcePayload(){++sourcePayloads;Check(sourceTags->Current()==expectedSource,"actual native body runs inside the expected semantic source scope");sourceTags->Enqueue(1000+sourcePayloads);}
__declspec(naked) static void RunSky(void*,void*) {
    __asm {
        push ebp
        mov ebp,esp
        sub esp,094h
        mov eax,[ebp+8]
        call dword ptr[ebp+12]
        mov esp,ebp
        pop ebp
        ret
    }
}
static void NativeSourceHooks(unsigned char* image,HMODULE module) {
    for(const auto& site:SourceSites){Check(VirtualAlloc(image+(site.rva&~4095U),4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit reviewed source instruction page");if(site.absoluteRva)Check(VirtualAlloc(image+(site.absoluteRva&~4095U),4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit relocated source data page");}
    const auto writeSite=[&](const SourceSite& site){unsigned char bytes[9];memcpy(bytes,site.bytes,sizeof(bytes));if(site.absoluteRva){const auto address=reinterpret_cast<std::uintptr_t>(image+site.absoluteRva);memcpy(bytes+site.absoluteOffset,&address,4);}memcpy(image+site.rva,bytes,site.size);};
    for(const auto& site:SourceSites)writeSite(site);
    const auto payload=[](unsigned char*& at){at[0]=0xe8;const auto delta=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&SourcePayload)-reinterpret_cast<std::uintptr_t>(at+5));memcpy(at+1,&delta,4);at+=5;};
    auto* at=image+SourceSites[0].rva+SourceSites[0].size;at[0]=0xc3;
    // Model the actual BeginFrame order: old function entry, pending Present,
    // then the reviewed reset boundary. An entry hook loses the previous tags.
    Check(VirtualAlloc(image+0x2c4000,4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit native delayed-Present regression fixture");
    at=image+0x2c4d80;const unsigned char legacyBegin[]={0x53,0x8b,0xdc,0x83,0xec,0x08};memcpy(at,legacyBegin,sizeof(legacyBegin));at+=sizeof(legacyBegin);at[0]=0xe8;const auto pendingDelta=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&PendingSourcePresentation)-reinterpret_cast<std::uintptr_t>(at+5));memcpy(at+1,&pendingDelta,4);at+=5;const unsigned char unwind[]={0x8b,0xe3,0x5b};memcpy(at,unwind,sizeof(unwind));at+=sizeof(unwind);vrv::messages::Jump(at,image+0x2c4f7b);
    Check(VirtualAlloc(image+0x483000,4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit the native post-Present frame counter");at=image+0x2c4f7b;at[0]=0xa1;const auto frameCounter=reinterpret_cast<std::uintptr_t>(image+0x48350c);memcpy(at+1,&frameCounter,4);at[5]=0xc3;
    at=image+SourceSites[1].rva+SourceSites[1].size;const unsigned char groundBody[]={0x56,0x57,0x83,0xec,0x20};memcpy(at,groundBody,sizeof(groundBody));at+=sizeof(groundBody);payload(at);vrv::messages::Jump(at,image+SourceSites[2].rva);at=image+SourceSites[2].rva+SourceSites[2].size;at[0]=0xc9;at[1]=0xc3;
    for(const auto pair:std::array<std::pair<unsigned,unsigned>,3>{{{3,4},{7,8},{9,10}}}){at=image+SourceSites[pair.first].rva+SourceSites[pair.first].size;const unsigned char save[]={0x53,0x56,0x57};memcpy(at,save,sizeof(save));at+=sizeof(save);payload(at);vrv::messages::Jump(at,image+SourceSites[pair.second].rva);}
    at=image+SourceSites[8].rva+SourceSites[8].size;const unsigned char objectReturn[]={0x5f,0x5e,0x5b,0xc9,0xc2,0x10,0};memcpy(at,objectReturn,sizeof(objectReturn));
    at=image+SourceSites[5].rva+SourceSites[5].size;payload(at);image[SourceSites[6].rva+SourceSites[6].size]=0xc3;
    image[SourceSites.back().rva+SourceSites.back().size]=0xc3;
    const unsigned char readyReturn[]={0x8b,0xc2,0xc3};memcpy(image+SourceSites[11].rva+SourceSites[11].size,readyReturn,sizeof(readyReturn));
    *reinterpret_cast<DWORD*>(image+0x5fc298)=0x7345ab21;
    Check(FlushInstructionCache(GetCurrentProcess(),nullptr,0)!=FALSE,"flush isolated semantic source fixture code");
    RenderCategories tags;sourceTags=&tags;SourceHooks hook,competitor;image[SourceSites.back().rva]^=1;Check(!hook.Install(module,SourceObserved),"unrecognized late source window rolls back earlier hook installations");image[SourceSites.back().rva]^=1;
    Check(hook.Install(module,SourceObserved)&&hook.Install(module,SourceObserved)&&!competitor.Install(module,SourceObserved),"semantic source hooks install idempotently under one owner");
    const auto ground=reinterpret_cast<void(__cdecl*)()>(image+SourceSites[1].rva),water=reinterpret_cast<void(__cdecl*)()>(image+SourceSites[3].rva),effects=reinterpret_cast<void(__cdecl*)()>(image+SourceSites[9].rva);
    expectedSource=Other;ground();Check(tags.Current()==Other,"disabled source scopes preserve the native body and fast bypass");hook.Enable(true);reinterpret_cast<void(__cdecl*)()>(image+SourceSites[0].rva)();
    expectedSource=World;ground();water();std::array<unsigned char,0x20b9> skyData{};RunSky(skyData.data(),image+SourceSites[5].rva);expectedSource=Objects;reinterpret_cast<void(__stdcall*)(int,int,int,int)>(image+SourceSites[7].rva)(1,2,3,4);expectedSource=Effects;effects();
    Check(sourcePayloads==6&&tags.Current()==Other,"all five reviewed native source paths restore the outer layer after their real epilogues");
    for(unsigned i=2;i<=6;++i){tags.BeforeDraw(1000+i);Check(tags.Current()==(i<5?World:i==5?Objects:Effects),"later sorted draws retain each actually observed native semantic category");tags.AfterDraw(1000+i);}
    reinterpret_cast<void(__cdecl*)()>(image+SourceSites.back().rva)();Check(sourceSceneEnds==1&&tags.Current()==Other,"the native scene-end observer preserves the queue flush boundary without resetting pending tags");
    Check(reinterpret_cast<DWORD(__cdecl*)()>(image+SourceSites[11].rva)()==0x7345ab21&&sourceFramesReady==1&&sourceSceneEnds==1,"post-HUD frame-ready observation preserves the actual relocated load and the earlier 3D scene boundary");
    pendingSourceExpected=true;reinterpret_cast<void(__cdecl*)()>(image+0x2c4d80)();pendingSourceExpected=false;tags.BeforeDraw(1006);Check(tags.Current()==Other,"native frame tags reset only after the pending previous Present");tags.AfterDraw(1006);
    Check(hook.Remove()&&hook.Remove(),"all semantic source hooks remove idempotently");for(const auto& site:SourceSites){std::array<unsigned char,9> expected{};memcpy(expected.data(),site.bytes,9);if(site.absoluteRva){const auto address=reinterpret_cast<std::uintptr_t>(image+site.absoluteRva);memcpy(expected.data()+site.absoluteOffset,&address,4);}Check(!memcmp(image+site.rva,expected.data(),site.size),"source hook removal restores each relocated instruction window exactly");}
    expectedSource=Other;ground();Check(sourcePayloads==7&&tags.Current()==Other,"removed source hooks leave original terrain dispatch intact");sourceTags=nullptr;
}
static void NativeCameraSnapshot(unsigned char* image,HMODULE module) {
    Check(VirtualAlloc(image+(CaptureClockRva&~4095U),4096,MEM_COMMIT,PAGE_READWRITE)!=nullptr,"commit owned camera clock fixture page");
    std::array<unsigned char,0x3cc> camera{};std::array<unsigned char,0xa0> clock{};std::array<float,16> pose{},projection{};pose[0]=pose[5]=pose[10]=pose[15]=1;pose[12]=12.5f;pose[13]=3.25f;pose[14]=-7;
    std::array<float,16> input{},inverse{};input.fill(777);inverse.fill(-111);memcpy(camera.data()+0x50,input.data(),sizeof(input));memcpy(camera.data()+0x90,pose.data(),sizeof(pose));memcpy(camera.data()+0x1a0,inverse.data(),sizeof(inverse));
    projection[0]=1.4f;projection[5]=2.8f;projection[10]=1.0001f;projection[11]=1;projection[14]=-.10001f;memcpy(camera.data()+0x160,projection.data(),sizeof(projection));const float fov=1.2f;memcpy(camera.data()+0x3c8,&fov,sizeof(fov));const double realTime=100.875,offset=.125;memcpy(clock.data()+0x80,&realTime,8);memcpy(clock.data()+0x98,&offset,8);
    *reinterpret_cast<const unsigned char**>(image+CurrentCaptureCameraRva)=camera.data();*reinterpret_cast<const unsigned char**>(image+CaptureClockRva)=clock.data();
    const auto captured=CaptureCamera(module);Check(captured.transform==pose&&captured.projection==projection&&captured.nativeFovRadians==fov&&captured.simulationSeconds==100.75,"native snapshot exports the actual interpolated world pose/projection and double presentation time, not input pose or inverse view");
    pose[12]=999;memcpy(camera.data()+0x90,pose.data(),sizeof(pose));Check(captured.transform[12]==12.5f&&CaptureCamera(module).transform[12]==999,"each camera snapshot owns its original frame and refreshes the current render pose");
    projection[11]=0;projection[15]=1;memcpy(camera.data()+0x160,projection.data(),sizeof(projection));Reject([&]{CaptureCamera(module);},"orthographic auxiliary camera cannot masquerade as the perspective scene");projection[11]=1;projection[15]=0;memcpy(camera.data()+0x160,projection.data(),sizeof(projection));
    pose[0]=(std::numeric_limits<float>::quiet_NaN)();memcpy(camera.data()+0x90,pose.data(),sizeof(pose));Reject([&]{CaptureCamera(module);},"nonfinite native render pose is refused before export");pose[0]=1;memcpy(camera.data()+0x90,pose.data(),sizeof(pose));
    *reinterpret_cast<const unsigned char**>(image+CurrentCaptureCameraRva)=nullptr;Reject([&]{CaptureCamera(module);},"missing current render camera is refused without invalid memory access");*reinterpret_cast<const unsigned char**>(image+CurrentCaptureCameraRva)=camera.data();
    const double invalid=(std::numeric_limits<double>::infinity)();memcpy(clock.data()+0x98,&invalid,8);Reject([&]{CaptureCamera(module);},"native clock corruption cannot produce apparently valid camera metadata");
    *reinterpret_cast<const unsigned char**>(image+CurrentCaptureCameraRva)=nullptr;*reinterpret_cast<const unsigned char**>(image+CaptureClockRva)=nullptr;
}
static void Ready(Recorder& recorder) {
    const auto start=GetTickCount64();while(recorder.Status().stage==RecordingStage::Starting&&GetTickCount64()-start<5000)Sleep(1);
    Check(recorder.Status().stage==RecordingStage::Recording,"real writer thread creates its encoder/session before accepting frames");
}
static Frame TinyFrame(unsigned char red) {Frame frame;auto& image=frame.layers[Composite];image.width=image.height=1;image.bgra={0,0,red,255};return frame;}
struct SourceTrace {
    std::atomic<unsigned> described{0},reads{0},destroyed{0};
    std::atomic<bool> entered{false},cancelled{false};
    std::mutex mutex;std::condition_variable changed;
    bool hdr=false,badMetadata=false,badPayload=false,block=false;
    unsigned failRead=0;
    DWORD writer=0;
    std::vector<unsigned> keys;
};
// Generates the selected passes only when requested; there is no Frame holding
// their combined pixels. 11 images total more than the tested single-image cap.
class GeneratedFrameSource final:public FrameSource {
    std::shared_ptr<SourceTrace> trace_;
public:
    explicit GeneratedFrameSource(std::shared_ptr<SourceTrace> trace):trace_(std::move(trace)){}
    ~GeneratedFrameSource(){++trace_->destroyed;}
    ImageInfo Describe(Layer layer,ImagePart part)const override {
        ++trace_->described;return {32,16,(trace_->hdr&&layer!=Composite)||(trace_->badMetadata&&layer==Effects&&part==ImagePart::Color)?ImageFormat::Rgba32Float:ImageFormat::Bgra8};
    }
    Camera CameraData()const override{return {};}
    ImagePayload Read(Layer layer,ImagePart part)override {
        {std::lock_guard<std::mutex> lock(trace_->mutex);trace_->entered=true;}trace_->changed.notify_all();
        if(trace_->block){std::unique_lock<std::mutex> lock(trace_->mutex);if(!trace_->changed.wait_for(lock,std::chrono::seconds(5),[&]{return trace_->cancelled.load();}))throw std::runtime_error("Test readback was not cancelled within five seconds.");throw std::runtime_error("Test readback cancelled.");}
        const auto read=++trace_->reads;if(trace_->described<11)throw std::runtime_error("Read started before all source metadata was validated.");
        if(!trace_->writer)trace_->writer=GetCurrentThreadId();if(trace_->writer!=GetCurrentThreadId())throw std::runtime_error("Read changed worker thread.");
        const unsigned key=layer*3+static_cast<unsigned>(part);if(std::find(trace_->keys.begin(),trace_->keys.end(),key)!=trace_->keys.end())throw std::runtime_error("Repeated frame read its source twice.");trace_->keys.push_back(key);
        if(trace_->failRead==read)throw std::runtime_error("Deliberate later readback failure.");
        if(trace_->hdr&&layer!=Composite){FloatImage image{32,16,{}};image.rgba.resize(FloatValues(32,16));const float values[]={1.75f,-.25f,static_cast<float>(key),.5f};for(size_t i=0;i<image.rgba.size();++i)image.rgba[i]=values[i%4];return image;}
        Image image{32,16,{}};image.bgra.resize(ImageBytes(32,16));for(size_t i=0;i<image.bgra.size();i+=4){image.bgra[i]=static_cast<unsigned char>(key);image.bgra[i+1]=47;image.bgra[i+2]=93;image.bgra[i+3]=static_cast<unsigned char>(i%256);}if(trace_->badPayload)image.height=15;return image;
    }
    void Cancel()noexcept override{std::lock_guard<std::mutex> lock(trace_->mutex);trace_->cancelled=true;trace_->changed.notify_all();}
    std::uint64_t RetainedBytes()const noexcept override{return sizeof(*this)+sizeof(SourceTrace);}
};
static Settings StreamingSettings(const fs::path& folder,bool hdr=false) {
    Settings settings;settings.folder=folder;settings.camera=settings.audio=false;settings.fps={10,1};settings.cutouts={{false,false,true,true,true}};settings.hdrLayers=hdr;return settings;
}
static void StreamingSources(const fs::path& root,PngWriter& png) {
    auto settings=StreamingSettings(root/L"streamed-source");auto trace=std::make_shared<SourceTrace>();GeneratedFrameSource source(trace);Session session;session.Start(settings,32,16);
    session.AppendSource(png,source,nullptr,8192);session.Repeat();session.Finish();
    Check(trace->described==11&&trace->reads==11&&trace->keys.size()==11,"all selected metadata is checked before any on-demand read and repeats never read pixels again");
    for(int layer=0;layer<Depth;++layer)for(unsigned part=0;part<3;++part)if(part==0||settings.cutouts[layer]){
        const std::string base=LayerNames[layer],label=base+(part==0?"":part==1?"_emission":"_transmission");auto folder=settings.folder/base;if(part)folder/=part==1?"emission":"transmission";
        const auto first=folder/(label+"_00000000.png"),second=folder/(label+"_00000001.png");const auto decoded=Decode(first);Check(decoded.width==32&&decoded.height==16,"streamed PNG dimensions survive independent WIC decoding");bool exact=true;for(size_t i=0;i<decoded.bgra.size();i+=4)exact=exact&&decoded.bgra[i]==layer*3+part&&decoded.bgra[i+1]==47&&decoded.bgra[i+2]==93&&decoded.bgra[i+3]==i%256;Check(exact,"every lazily generated layer/helper pixel remains exact");Check(Read(first)==Read(second),"repeated streamed images retain exact encoded bytes");
    }
    settings=StreamingSettings(root/L"streamed-hdr-source",true);auto floating=std::make_shared<SourceTrace>();floating->hdr=true;GeneratedFrameSource hdrSource(floating);ExrWriter exr(ExrWriter::Compression::None);Session hdrSession;hdrSession.Start(settings,32,16);hdrSession.AppendSource(png,hdrSource,&exr,8192);hdrSession.Repeat();hdrSession.Finish();Check(floating->reads==11&&floating->keys.size()==11,"all ten float layer/helper images plus raw PNG stream under a cap smaller than their combined pixels");Check(Unsigned(Read(settings.folder/L"other"/L"transmission"/L"other_transmission_00000000.exr"),0,4)==20000630&&Read(settings.folder/L"other"/L"transmission"/L"other_transmission_00000000.exr")==Read(settings.folder/L"other"/L"transmission"/L"other_transmission_00000001.exr"),"last streamed HDR helper is an actual lossless EXR and repeats byte exactly");
    settings.hdrLayers=false;
    settings.folder=root/L"streamed-invalid-metadata";auto invalid=std::make_shared<SourceTrace>();invalid->badMetadata=true;GeneratedFrameSource bad(invalid);Session invalidSession;invalidSession.Start(settings,32,16);Reject([&]{invalidSession.AppendSource(png,bad,nullptr,8192);},"a mismatched later layer format is refused before acquisition");Check(invalid->reads==0&&invalidSession.Count()==0&&fs::is_empty(settings.folder/L"composite"),"metadata failure reads and publishes no earlier layer");
    settings.folder=root/L"streamed-invalid-budget";auto budget=std::make_shared<SourceTrace>();GeneratedFrameSource over(budget);Session budgetSession;budgetSession.Start(settings,32,16);Reject([&]{budgetSession.AppendSource(png,over,nullptr,2047);},"single-image budget is checked using metadata before allocating pixels");Check(budget->reads==0,"oversized readback performs no image acquisition");
    settings.folder=root/L"streamed-late-read-failure";auto later=std::make_shared<SourceTrace>();later->failRead=5;GeneratedFrameSource late(later);{Session broken;broken.Start(settings,32,16);Reject([&]{broken.AppendSource(png,late,nullptr,8192);},"later on-demand readback failure aborts the frame transaction");Check(broken.Count()==0,"later readback failure commits no frame or camera row");Reject([&]{broken.Finish();},"failed streamed frame cannot be finalized as a complete take");}
    bool leftover=false;for(const auto& entry:fs::recursive_directory_iterator(settings.folder))if(entry.path().extension()==L".png"||entry.path().extension()==L".tmp")leftover=true;Check(!leftover&&Read(settings.folder/L"capture.json").find("\"complete\": false")!=std::string::npos,"failed streamed frame removes every partial PNG/temp and leaves an incomplete manifest");
    settings.folder=root/L"streamed-changed-payload";auto changed=std::make_shared<SourceTrace>();changed->badPayload=true;GeneratedFrameSource altered(changed);Session changedSession;changedSession.Start(settings,32,16);Reject([&]{changedSession.AppendSource(png,altered,nullptr,8192);},"a readback cannot change its prevalidated dimensions");Check(changedSession.Count()==0&&fs::is_empty(settings.folder/L"composite"),"changed readback cannot publish an image");
    settings.folder=root/L"streamed-threaded";Recorder recorder(8192);recorder.Start(settings,32,16);Ready(recorder);auto threaded=std::make_shared<SourceTrace>();Check(recorder.SubmitSource(10000000,std::make_unique<GeneratedFrameSource>(threaded)),"lazy source ownership enters the real writer queue without its aggregate pixel allocation");recorder.Stop(13000000);recorder.Wait();const auto status=recorder.Status();Check(status.stage==RecordingStage::Complete&&status.frames==3&&status.queuedImageBytes==0&&threaded->reads==11&&threaded->destroyed==1&&threaded->writer!=GetCurrentThreadId(),"actual writer samples once, repeats twice, releases source ownership and retains only one streamed image at a time");
    settings.folder=root/L"streamed-cancel-blocked";auto blocked=std::make_shared<SourceTrace>();blocked->block=true;auto pending=std::make_unique<GeneratedFrameSource>(blocked);const auto retained=pending->RetainedBytes();Recorder bounded(8192);bounded.Start(settings,32,16);Ready(bounded);Check(bounded.SubmitSource(10000000,std::move(pending)),"submit source for a deliberately blocked owner readback");auto following=std::make_shared<SourceTrace>();Check(bounded.SubmitSource(11000000,std::make_unique<GeneratedFrameSource>(following)),"following timestamp starts the first held image on the writer");
    {std::unique_lock<std::mutex> lock(blocked->mutex);Check(blocked->changed.wait_for(lock,std::chrono::seconds(5),[&]{return blocked->entered.load();}),"actual writer enters its cancellable source readback");}
    Check(bounded.Status().queuedImageBytes>=retained*2,"budget retains both the currently encoding source and the next presentation outside the queue");auto overflow=TinyFrame(1);overflow.layers[Composite].bgra.reserve(8192);Check(!bounded.Submit(12000000,std::move(overflow)),"new CPU capacity exceeding the budget aborts even while a source is being encoded");
    bounded.Wait();Check(blocked->cancelled&&blocked->destroyed==1&&following->destroyed==1&&bounded.Status().stage==RecordingStage::Failed&&!bounded.Status().busy&&bounded.Status().queuedImageBytes==0,"failure cancels the active blocked read, joins the worker and releases every retained source");Check(Read(settings.folder/L"capture.json").find("\"complete\": false")!=std::string::npos,"cancelled acquisition cannot publish a complete take");
}
struct GpuSourceTrace {unsigned reads=0,descriptions=0,destroyed=0;bool wrongThread=false;DWORD owner=GetCurrentThreadId();};
class FrozenGpuSource final:public FrameSource {
    ComPtr<ID3D11DeviceContext> context_;
    std::shared_ptr<const ResourceVersion> version_;
    ComPtr<ID3D11Texture2D> texture_;
    std::shared_ptr<GpuSourceTrace> trace_;
    D3D11_TEXTURE2D_DESC desc_{};
    Readback readback_;
    void Owner()const{if(GetCurrentThreadId()!=trace_->owner){trace_->wrongThread=true;throw std::runtime_error("GPU source used away from its owner.");}}
public:
    FrozenGpuSource(ID3D11DeviceContext* context,std::shared_ptr<const ResourceVersion> version,std::shared_ptr<GpuSourceTrace> trace):context_(context),version_(std::move(version)),trace_(std::move(trace)){Require(version_->copy.As(&texture_),"Retain frozen GPU source");texture_->GetDesc(&desc_);}
    ~FrozenGpuSource(){++trace_->destroyed;if(GetCurrentThreadId()!=trace_->owner)trace_->wrongThread=true;}
    ImageInfo Describe(Layer,ImagePart)const override{Owner();++trace_->descriptions;return {desc_.Width,desc_.Height,desc_.Format==DXGI_FORMAT_R16G16B16A16_FLOAT||desc_.Format==DXGI_FORMAT_R32G32B32A32_FLOAT?ImageFormat::Rgba32Float:ImageFormat::Bgra8};}
    Camera CameraData()const override{Owner();return {};}
    ImagePayload Read(Layer,ImagePart)override{Owner();++trace_->reads;if(desc_.Format==DXGI_FORMAT_R16G16B16A16_FLOAT||desc_.Format==DXGI_FORMAT_R32G32B32A32_FLOAT)return readback_.CopyFloat(context_.Get(),texture_.Get());return readback_.Copy(context_.Get(),texture_.Get());}
    std::uint64_t RetainedBytes()const noexcept override{return sizeof(*this)+version_->bytes*2;}
};
static bool WaitOwnerRequest(OwnerReadback& owner) {
    const auto start=GetTickCount64();while(!owner.Pending()&&GetTickCount64()-start<5000)Sleep(1);return owner.Pending();
}
static void OwnerReadbackTests(const fs::path& root) {
    ComPtr<ID3D11Device> device;ComPtr<ID3D11DeviceContext> context;D3D_FEATURE_LEVEL feature{};
    Require(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,D3D11_CREATE_DEVICE_SINGLETHREADED,nullptr,0,D3D11_SDK_VERSION,&device,&feature,&context),"Create explicitly single-threaded owner GPU oracle");
    D3D11_TEXTURE2D_DESC desc{};desc.Width=7;desc.Height=3;desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;desc.Format=DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;desc.Usage=D3D11_USAGE_DEFAULT;desc.BindFlags=D3D11_BIND_RENDER_TARGET;
    ComPtr<ID3D11Texture2D> native;Require(device->CreateTexture2D(&desc,nullptr,&native),"Create native owner GPU target");ResourceVersions versions(context.Get());
    Settings settings;settings.folder=root/L"owner-gpu-threaded";settings.layers={{true,false,false,false,false}};settings.camera=settings.audio=false;settings.fps={10,1};
    OwnerReadback owner(65536);Recorder recorder(65536);recorder.Start(settings,7,3);Ready(recorder);
    std::array<std::shared_ptr<GpuSourceTrace>,4> traces;const std::uint64_t times[]={10000000,10500000,10800000,11500000};
    for(unsigned frame=0;frame<4;++frame){std::array<unsigned char,84> pixels{};for(size_t i=0;i<pixels.size();i+=4){pixels[i]=static_cast<unsigned char>(20+frame);pixels[i+1]=static_cast<unsigned char>(i);pixels[i+2]=57;pixels[i+3]=static_cast<unsigned char>(i*3);}context->UpdateSubresource(native.Get(),0,nullptr,pixels.data(),7*4,0);traces[frame]=std::make_shared<GpuSourceTrace>();auto proxy=owner.Wrap(std::make_unique<FrozenGpuSource>(context.Get(),versions.Fork(native.Get()),traces[frame]),settings);Check(recorder.SubmitSource(times[frame],std::move(proxy)),"frozen GPU source transfers a token to the real writer without calling its immediate context");}
    Check(owner.RetainedSources()==4&&owner.RetainedBytes()>0&&versions.Used()==84*4,"owner registry retains all four independently budgeted GPU snapshots before acquisition");
    const std::array<unsigned char,84> replacement{};context->UpdateSubresource(native.Get(),0,nullptr,replacement.data(),7*4,0);
    ContextTrace commands;ContextHooks hooks;Check(hooks.Install(context.Get(),{&commands,ContextTrace::Before,ContextTrace::After}),"install actual context observer around owner readback");hooks.Enable(true);recorder.Stop(14000000);
    const auto start=GetTickCount64();while(recorder.Status().busy&&GetTickCount64()-start<5000){if(!owner.PumpOne())Sleep(1);}if(recorder.Status().busy)owner.Close();recorder.Wait();owner.PumpOne();
    Check(recorder.Status().stage==RecordingStage::Complete&&recorder.Status().frames==4&&recorder.Status().queuedImageBytes==0,"owner pumps actual GPU pixels while writer finishes four rational samples without a cross-thread immediate-context call");
    Check(traces[0]->reads==1&&traces[1]->reads==0&&traces[2]->reads==1&&traces[3]->reads==1,"native presentations invisible on the selected FPS grid perform no GPU readback, and held frames are not read again");
    bool ownerOnly=true;for(const auto& trace:traces)ownerOnly=ownerOnly&&!trace->wrongThread&&trace->descriptions==1&&trace->destroyed==1;Check(ownerOnly&&owner.RetainedSources()==0&&owner.RetainedBytes()==0&&versions.Used()==0,"even a skipped source releases every GPU lease and object on its render owner");
    Check(commands.events.empty(),"owner copies/maps use the actual capture bypass and cannot recursively enter native command capture");Check(hooks.Remove(),"owner readback removes only its actual observer lease");
    const unsigned selected[]={0,2,3,3};for(unsigned frame=0;frame<4;++frame){const auto image=Decode(settings.folder/L"composite"/("composite_"+Number(frame)+".png"));bool exact=true;for(size_t i=0;i<image.bgra.size();i+=4)exact=exact&&image.bgra[i]==57&&image.bgra[i+1]==i&&image.bgra[i+2]==20+selected[frame]&&image.bgra[i+3]==static_cast<unsigned char>(i*3);Check(exact,"independent PNG decode matches the earlier native GPU snapshot after the original target was overwritten");}
    Readback independent;Check(independent.Copy(context.Get(),native.Get()).bgra==std::vector<unsigned char>(84,0),"capture owner pumping preserves the current native target bytes");
    // A genuine HDR source crosses the same request bridge without converting
    // its float data, although no context/device ever leaves this owner.
    desc.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;ComPtr<ID3D11Texture2D> hdr;ComPtr<ID3D11RenderTargetView> view;Require(device->CreateTexture2D(&desc,nullptr,&hdr),"Create owner HDR texture");Require(device->CreateRenderTargetView(hdr.Get(),nullptr,&view),"Create owner HDR RTV");const float clear[]={1.75f,-.5f,.25f,.5f};context->ClearRenderTargetView(view.Get(),clear);Settings hdrSettings=settings;hdrSettings.layers={{false,true,false,false,false}};hdrSettings.hdrLayers=true;
    auto hdrTrace=std::make_shared<GpuSourceTrace>();auto hdrProxy=owner.Wrap(std::make_unique<FrozenGpuSource>(context.Get(),versions.Fork(hdr.Get()),hdrTrace),hdrSettings);ImagePayload floated;std::exception_ptr readError;std::thread writer([&]{try{floated=hdrProxy->Read(World,ImagePart::Color);}catch(...){readError=std::current_exception();}});const bool hdrPending=WaitOwnerRequest(owner);if(hdrPending)owner.PumpOne();else owner.Close();writer.join();Check(hdrPending&&!readError&&std::holds_alternative<FloatImage>(floated),"actual writer request returns float HDR pixels through render-owner pumping");const auto& image=std::get<FloatImage>(floated);bool hdrExact=true;for(size_t i=0;i<image.rgba.size();++i)hdrExact=hdrExact&&image.rgba[i]==clear[i%4];Check(hdrExact&&hdrTrace->reads==1&&!hdrTrace->wrongThread,"owner HDR readback preserves exact binary half expansion and negative/HDR range across threads");hdrProxy.reset();owner.PumpOne();Check(hdrTrace->destroyed==1&&versions.Used()==0,"HDR GPU object is released by owner collection after its writer proxy ends");
    auto cancelledTrace=std::make_shared<GpuSourceTrace>();auto cancelled=owner.Wrap(std::make_unique<FrozenGpuSource>(context.Get(),versions.Fork(native.Get()),cancelledTrace),settings);bool cancelledRead=false;std::thread waiter([&]{try{cancelled->Read(Composite,ImagePart::Color);}catch(const std::exception&){cancelledRead=true;}});const bool cancelPending=WaitOwnerRequest(owner);cancelled->Cancel();waiter.join();Check(cancelPending&&cancelledRead&&cancelledTrace->reads==0,"cancelling a queued owner read wakes its writer without executing any GPU operation");cancelled.reset();owner.PumpOne();Check(cancelledTrace->destroyed==1&&versions.Used()==0,"cancelled owner job is collected without running its cancelled request");
    auto closedTrace=std::make_shared<GpuSourceTrace>();auto closed=owner.Wrap(std::make_unique<FrozenGpuSource>(context.Get(),versions.Fork(native.Get()),closedTrace),settings);Reject([&]{closed->Read(Composite,ImagePart::Color);},"render owner cannot synchronously wait for its own readback queue");unsigned foreignRejected=0;std::thread foreign([&]{try{owner.PumpOne();}catch(const std::exception&){++foreignRejected;}try{owner.Close();}catch(const std::exception&){++foreignRejected;}});foreign.join();Check(foreignRejected==2&&owner.RetainedSources()==1,"foreign pumping/closure is refused before touching any owner GPU job");bool closedRead=false;std::thread closingWriter([&]{try{closed->Read(Composite,ImagePart::Color);}catch(const std::exception&){closedRead=true;}});const bool closePending=WaitOwnerRequest(owner);owner.Close();closingWriter.join();Check(closePending&&closedRead&&closedTrace->reads==0&&closedTrace->destroyed==1&&versions.Used()==0,"owner shutdown wakes its pending writer and destroys GPU resources on the owner before Wait");closed.reset();Reject([&]{owner.Wrap(std::make_unique<MemoryFrameSource>(TinyFrame(3),false),settings);},"closed owner registry cannot accept another valid source");
    OwnerReadback bounded(1);auto budgetTrace=std::make_shared<GpuSourceTrace>();Reject([&]{bounded.Wrap(std::make_unique<FrozenGpuSource>(context.Get(),versions.Fork(native.Get()),budgetTrace),settings);},"owner registry rejects retained GPU storage beyond its independent memory bound");Check(budgetTrace->destroyed==1&&!budgetTrace->wrongThread&&versions.Used()==0&&bounded.RetainedBytes()==0,"failed owner admission releases its exact GPU snapshot without leaking or crossing threads");
    OwnerReadback interrupted;settings.folder=root/L"owner-gpu-interrupted";auto unfinished=std::make_unique<Recorder>();unfinished->Start(settings,7,3);Ready(*unfinished);auto abandonedTrace=std::make_shared<GpuSourceTrace>();Check(unfinished->SubmitSource(10000000,interrupted.Wrap(std::make_unique<FrozenGpuSource>(context.Get(),versions.Fork(native.Get()),abandonedTrace),settings)),"submit GPU source for actual interrupted-recorder shutdown");unfinished->Stop(11000000);const bool abandonedPending=WaitOwnerRequest(interrupted);unfinished.reset();Check(abandonedPending&&abandonedTrace->reads==0&&abandonedTrace->destroyed==0&&interrupted.RetainedSources()==1,"recorder destruction cancels a waiting proxy and joins its writer while leaving GPU destruction to the owner");interrupted.PumpOne();Check(abandonedTrace->destroyed==1&&!abandonedTrace->wrongThread&&versions.Used()==0&&Read(settings.folder/L"capture.json").find("\"complete\": false")!=std::string::npos,"owner collects interrupted GPU resources and the take remains incomplete");
    std::printf("Render-owner readback: actual single-threaded WARP device, frozen LDR/HDR pixels, FPS skips/repeats, cancellation and owner-only GPU release PASS\n");
}
static void ScenePresentationTests(const fs::path& root,const fs::path& fixture) {
    ComPtr<ID3D11Device> device;ComPtr<ID3D11DeviceContext> context;D3D_FEATURE_LEVEL level{};Require(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_WARP,nullptr,D3D11_CREATE_DEVICE_SINGLETHREADED,nullptr,0,D3D11_SDK_VERSION,&device,&level,&context),"Create single-threaded scene/presentation oracle");
    D3D11_TEXTURE2D_DESC desc{};desc.Width=16;desc.Height=8;desc.MipLevels=desc.ArraySize=1;desc.SampleDesc.Count=4;desc.Format=DXGI_FORMAT_R16G16B16A16_FLOAT;desc.BindFlags=D3D11_BIND_RENDER_TARGET;
    ComPtr<ID3D11Texture2D> sceneColor,sceneDepth,screen;ComPtr<ID3D11RenderTargetView> colorView;ComPtr<ID3D11DepthStencilView> depthView;Require(device->CreateTexture2D(&desc,nullptr,&sceneColor),"Create actual HDR MSAA scene target");Require(device->CreateRenderTargetView(sceneColor.Get(),nullptr,&colorView),"Create actual main scene RTV");desc.Format=DXGI_FORMAT_D32_FLOAT;desc.BindFlags=D3D11_BIND_DEPTH_STENCIL;Require(device->CreateTexture2D(&desc,nullptr,&sceneDepth),"Create actual main final-depth buffer");Require(device->CreateDepthStencilView(sceneDepth.Get(),nullptr,&depthView),"Create actual final-depth DSV");desc.SampleDesc.Count=1;desc.Format=DXGI_FORMAT_R8G8B8A8_UNORM;desc.BindFlags=D3D11_BIND_RENDER_TARGET;Require(device->CreateTexture2D(&desc,nullptr,&screen),"Create actual presented byte target");
    const float hdr[]={2,.5f,.25f,1},changed[]={0,0,0,0};context->ClearRenderTargetView(colorView.Get(),hdr);context->ClearDepthStencilView(depthView.Get(),D3D11_CLEAR_DEPTH,.5f,0);ID3D11RenderTargetView* rtv=colorView.Get();context->OMSetRenderTargets(1,&rtv,depthView.Get());
    Camera camera;for(unsigned i=0;i<4;++i)camera.transform[i*5]=1;camera.projection[0]=1.4f;camera.projection[5]=2.8f;camera.projection[10]=1.1f;camera.projection[11]=1;camera.projection[14]=-1.1f;camera.nativeFovRadians=1.2;camera.simulationSeconds=12;
    auto budget=std::make_shared<ResourceBudget>(1024*1024);ResourceVersions versions(context.Get(),budget);SceneCapture capture(context.Get(),versions);Settings settings;settings.layers={{true,false,false,false,false}};settings.depth.enabled=true;settings.depth.samples=DepthSamples::Minimum;settings.camera=true;settings.audio=false;settings.fps={10,1};settings.folder=fixture.empty()?root/L"scene-presentation":fs::path(fixture.wstring()+L"-Scene");
    Reject([&]{capture.Present(1,screen.Get(),settings);},"presentation cannot borrow the previous frame's missing scene");capture.Begin(1);Reject([&]{capture.Begin(1);},"frame epoch cannot repeat");const auto snapshot=capture.Scene(camera);Check(snapshot->epoch==1&&snapshot->camera.simulationSeconds==12&&snapshot->width==16&&snapshot->height==8,"main SceneEnd snapshots camera, epoch and dimensions together");Reject([&]{capture.Scene(camera);},"duplicate main SceneEnd cannot replace the first snapshot");
    context->ClearRenderTargetView(colorView.Get(),changed);context->ClearDepthStencilView(depthView.Get(),D3D11_CLEAR_DEPTH,.9f,0);std::array<unsigned char,512> pixels{};for(size_t i=0;i<pixels.size();i+=4){pixels[i]=17;pixels[i+1]=static_cast<unsigned char>(i);pixels[i+2]=81;pixels[i+3]=255;}context->UpdateSubresource(screen.Get(),0,nullptr,pixels.data(),64,0);
    Reject([&]{capture.Present(2,screen.Get(),settings);},"another epoch's presentation cannot use this main depth/camera");auto missing=settings;missing.layers[World]=true;Reject([&]{capture.Present(1,screen.Get(),missing);},"selected semantic layers cannot silently fall back to composite/depth only");
    Frame mismatch;mismatch.camera=camera;mismatch.camera.simulationSeconds=99;Reject([&]{capture.Present(1,screen.Get(),settings,std::make_unique<MemoryFrameSource>(mismatch,false));},"separated footage from a different camera timestamp refuses");
    auto source=capture.Present(1,screen.Get(),settings);Reject([&]{capture.Present(1,screen.Get(),settings);},"one scene/presentation pair cannot be consumed twice");const auto bytes=source->RetainedBytes();Check(bytes>=snapshot->color->bytes+snapshot->depth->bytes+512,"pending source counts retained scene, depth and screen GPU bytes");std::array<unsigned char,512> erased{};context->UpdateSubresource(screen.Get(),0,nullptr,erased.data(),64,0);
    Readback reader;ComPtr<ID3D11Texture2D> frozenColor;Require(snapshot->color->copy.As(&frozenColor),"Read frozen scene HDR reference");const auto frozenColorPixels=reader.CopyFloat(context.Get(),frozenColor.Get());for(size_t i=0;i<512;++i)Check(frozenColorPixels.rgba[i]==hdr[i%4],"main scene HDR reference survives subsequent native overwrite");
    const auto retainedBeforeDepth=budget->used.load();const auto frozenDepth=std::get<FloatImage>(source->Read(Depth,ImagePart::Color));for(size_t i=0;i<frozenDepth.rgba.size();i+=4)Check(std::abs(frozenDepth.rgba[i]-1.8333333f)<1e-6f&&frozenDepth.rgba[i+3]==1,"depth readback uses the frozen main SceneEnd rather than the later overwritten native depth");Check(budget->used.load()==retainedBeforeDepth,"same-frame MSAA working storage returns to the shared retained-scene budget");
    bool foreign=false;std::thread wrongOwner([&]{try{source->Read(Depth,ImagePart::Color);}catch(const std::exception&){foreign=true;}});wrongOwner.join();Check(foreign,"GPU scene task refuses direct writer-thread acquisition without the request bridge");
    OwnerReadback owner;auto proxy=owner.Wrap(std::move(source),settings);ContextTrace commands;ContextHooks hooks;Check(hooks.Install(context.Get(),commands.Observer()),"observe native commands during actual paired scene readback");hooks.Enable(true);std::atomic<bool> done{false};std::exception_ptr failure;
    std::thread writer([&]{try{PngWriter png;ExrWriter exr(ExrWriter::Compression::None);Session session;session.Start(settings,16,8);session.AppendSource(png,*proxy,&exr);session.Repeat();session.Finish();}catch(...){failure=std::current_exception();}proxy.reset();done.store(true);});
    const auto start=GetTickCount64();while(!done.load()&&GetTickCount64()-start<10000){if(!owner.PumpOne())Sleep(1);}if(!done.load())owner.Close();writer.join();owner.PumpOne();if(failure)std::rethrow_exception(failure);
    Check(done.load()&&commands.events.empty()&&hooks.Remove(),"paired screen/MSAA depth crosses the actual owner bridge without recursive native capture");auto expected=pixels;for(size_t i=0;i<expected.size();i+=4)std::swap(expected[i],expected[i+2]);const auto decoded=Decode(settings.folder/L"composite"/L"composite_00000000.png");Check(decoded.bgra==std::vector<unsigned char>(expected.begin(),expected.end()),"writer PNG exactly preserves the pre-Present source after the original target was overwritten");Check(Read(settings.folder/L"depth"/L"depth_00000000.exr")==Read(settings.folder/L"depth"/L"depth_00000001.exr"),"same-frame native depth repeats by exact file bytes on the video grid");const auto csv=Read(settings.folder/L"camera.csv");Check(csv.find("\n0,0,12,")!=std::string::npos&&csv.find("\n1,0.10000000000000001,12,")!=std::string::npos,"presented image and repeated depth retain the scene camera timestamp, not a later native camera");
    const auto expectedDepth=DepthImage(16,8,std::vector<float>(128,.5f),camera,settings.depth);{std::ofstream expectedFile(settings.folder/L"depth.expected.rgba",std::ios::binary);expectedFile.write(reinterpret_cast<const char*>(expectedDepth.rgba.data()),static_cast<std::streamsize>(expectedDepth.rgba.size()*sizeof(float)));}
    Check(reader.Copy(context.Get(),screen.Get()).bgra==std::vector<unsigned char>(512,0),"paired owner acquisition leaves the current native presented target untouched");capture.Begin(2);Reject([&]{capture.Present(2,screen.Get(),settings);},"new epoch cannot use an earlier SceneEnd snapshot");
    auto nextCamera=camera;nextCamera.simulationSeconds=13;auto orthographic=nextCamera;orthographic.projection[11]=0;orthographic.projection[15]=1;Reject([&]{capture.Scene(orthographic);},"auxiliary orthographic camera cannot replace the main scene");capture.Scene(nextCamera);
    auto selected=settings;selected.layers[World]=true;Frame semantic;semantic.camera=nextCamera;semantic.layers[World]={16,8,std::vector<unsigned char>(512,64)};auto combined=capture.Present(2,screen.Get(),selected,std::make_unique<MemoryFrameSource>(semantic,false));const auto world=std::get<Image>(combined->Read(World,ImagePart::Color));Check(world.bgra==semantic.layers[World].bgra&&combined->CameraData().simulationSeconds==13,"real supplied semantic source stays on the matching scene camera and selected image path");Reject([&]{combined->Read(Effects,ImagePart::Color);},"unselected semantic layer cannot be read accidentally");combined->Cancel();Reject([&]{combined->Read(Composite,ImagePart::Color);},"cancellation prevents further presented image acquisition");
    std::printf("Main scene/presentation pairing: frozen HDR/final MSAA depth, epoch/camera consistency, actual PNG/EXR writer bridge and no semantic downgrade PASS\n");
}
#include "VideoFrameCaptureTests.h"
static void RecorderTests(const fs::path& root) {
    Settings settings;settings.folder=root/L"threaded-take";settings.fps={10,1};settings.layers={{true,false,false,false,false}};settings.camera=settings.audio=false;
    Recorder recorder;Check(recorder.Status().stage==RecordingStage::Idle&&!recorder.Status().busy,"recorder construction starts no threads or devices");
    Check(recorder.Start(settings,1,1),"recording starts its owned writer");Ready(recorder);
    Check(!recorder.Start(settings,1,1),"a second start cannot replace an active take");
    const std::uint64_t times[]={10000000,10500000,10800000,11500000,13000000};
    for(unsigned char index=0;index<5;++index)Check(recorder.Submit(times[index],TinyFrame(index)),"renderer transfers owned pixels into the writer queue");
    recorder.Stop(15000000);Check(!recorder.Submit(16000000,TinyFrame(9)),"stop closes the producer before any later presentation can enter");recorder.Wait();
    const auto status=recorder.Status();Check(status.stage==RecordingStage::Complete&&!status.busy&&status.error.empty()&&status.frames==5&&status.queuedImageBytes==0,"writer drains queued frames and closes all output before reporting completion");
    const unsigned char reds[]={0,2,3,4,4};for(unsigned i=0;i<5;++i)Check(Decode(settings.folder/L"composite"/("composite_"+Number(i)+".png")).bgra[2]==reds[i],"real threaded output agrees with the independent displayed-frame sequence");
    const auto manifest=Read(settings.folder/L"capture.json");Check(manifest.find("\"complete\": true")!=std::string::npos&&manifest.find("\"repeated_frames\": 1")!=std::string::npos,"threaded completion records held frames in the actual take manifest");
    settings.folder=root/L"threaded-restart";Check(recorder.Start(settings,1,1),"a completed recorder can start a fresh take");Ready(recorder);recorder.Submit(100,TinyFrame(8));recorder.Stop(100);recorder.Wait();Check(recorder.Status().stage==RecordingStage::Complete&&recorder.Status().frames==1,"restart resets the timeline and prior take state");
    Check(recorder.Start(settings,1,1),"nonempty target rejection runs on the output worker");recorder.Wait();Check(recorder.Status().stage==RecordingStage::Failed&&!recorder.Status().error.empty()&&Decode(settings.folder/L"composite"/L"composite_00000000.png").bgra[2]==8,"asynchronous path failure preserves the completed prior take");
    settings.folder=root/L"threaded-no-frame";Check(recorder.Start(settings,1,1),"empty take fixture starts");Ready(recorder);recorder.Stop(100);recorder.Wait();Check(recorder.Status().stage==RecordingStage::Failed&&Read(settings.folder/L"capture.json").find("\"complete\": false")!=std::string::npos,"stopping without a rendered frame terminates with an incomplete take rather than hanging");
    settings.folder=root/L"threaded-invalid-image";recorder.Start(settings,1,1);Ready(recorder);recorder.Submit(100,Frame{});recorder.Stop(200);recorder.Wait();Check(recorder.Status().stage==RecordingStage::Failed&&Read(settings.folder/L"capture.json").find("\"frame_count\": 0")!=std::string::npos,"writer validates every enabled pass before publishing a frame");
    settings.folder=root/L"threaded-overflow";Recorder bounded(3);bounded.Start(settings,1,1);Ready(bounded);Check(!bounded.Submit(100,TinyFrame(1)),"a single image beyond the configured budget is rejected without unbounded allocation");bounded.Wait();Check(bounded.Status().stage==RecordingStage::Failed&&bounded.Status().queuedImageBytes==0&&Read(settings.folder/L"capture.json").find("\"complete\": false")!=std::string::npos,"queue overflow drains ownership and cannot report successful output");
    settings.folder=root/L"threaded-float-overflow";Recorder floatBounded(16);floatBounded.Start(settings,1,1);Ready(floatBounded);auto withFloat=TinyFrame(1);withFloat.linearLayers[World]={1,1,{2,.5f,-1,1}};Check(!floatBounded.Submit(100,std::move(withFloat)),"float payload bytes count against the worker queue even when its byte image alone would fit");floatBounded.Wait();Check(floatBounded.Status().stage==RecordingStage::Failed&&!floatBounded.Status().busy,"HDR payload overflow cannot report a successful recording");
    settings.folder=root/L"threaded-abandoned";{Recorder interrupted;interrupted.Start(settings,1,1);Ready(interrupted);interrupted.Submit(100,TinyFrame(1));}
    Check(Read(settings.folder/L"capture.json").find("\"complete\": false")!=std::string::npos,"destruction joins owned workers and preserves an interrupted manifest");
}
static void RecorderAudioProbe(const fs::path& root) {
    Settings settings;settings.folder=root/L"threaded-own-process-audio";settings.layers={{true,false,false,false,false}};settings.camera=false;
    Recorder recorder;Check(recorder.Start(settings,1,1),"own-process integration starts both real worker threads");Ready(recorder);
    const auto start=GetTickCount64();while(GetTickCount64()-start<200){Check(recorder.Submit(CaptureTime100ns(),TinyFrame(1)),"own-process audio integration accepts actual presentation-clock timestamps");Sleep(16);}
    recorder.Stop(CaptureTime100ns());recorder.Wait();const auto status=recorder.Status();if(!status.error.empty())std::fprintf(stderr,"Own-process recording error: %s\n",status.error.c_str());
    Check(status.stage==RecordingStage::Complete&&status.frames>1,"real WASAPI audio and video writer finish on the same QPC grid");
    const auto manifest=Read(settings.folder/L"capture.json"),wave=Read(settings.folder/L"audio.wav");
    Check(manifest.find("\"complete\": true")!=std::string::npos&&Unsigned(wave,104,4)==ScaleTime(status.frames,48000,30,Rounding::Nearest),"integrated own-process WAV sample count matches the actual finished video frames");
    settings.folder=root/L"threaded-audio-no-frame";recorder.Start(settings,1,1);Ready(recorder);recorder.Stop(CaptureTime100ns());recorder.Wait();Check(recorder.Status().stage==RecordingStage::Failed&&!recorder.Status().busy,"audio-active stop before any video frame also joins both workers without a deadlock");
}
static void TimelineTests(const fs::path& root,PngWriter& png) {
    Check(ScaleTime(100100000,30000,10000000ULL*1001,Rounding::Up)==300,"fractional presentation grid has an exact ten-second boundary");
    Check(ScaleTime(100100001,30000,10000000ULL*1001,Rounding::Up)==301,"first tick beyond a rational frame boundary selects the next sample");
    Check(ScaleTime(100000000000000ULL,240000,10000000ULL*1001)==2397602397ULL,"large timestamp multiplication avoids intermediate overflow");
    Check(ScaleTime(1,1,2,Rounding::Nearest)==1&&ScaleTime(1,1,3,Rounding::Nearest)==0,"audio boundary rounding resolves half samples consistently");
    Reject([]{ScaleTime(1,1,0);},"invalid integer clock divisor is refused");
    Reject([]{ScaleTime((std::numeric_limits<std::uint64_t>::max)(),2,1);},"clock overflow is refused before wrapping");
    Check(CaptureTime100ns()>0,"video timestamps use the actual system performance clock in WASAPI units");
    std::array<std::shared_ptr<Frame>,5> images;for(unsigned i=0;i<images.size();++i){images[i]=std::make_shared<Frame>();images[i]->camera.simulationSeconds=i;}
    std::vector<unsigned> sampled;std::vector<bool> held;
    const auto record=[&](std::uint64_t index,const std::shared_ptr<const Frame>& frame,bool repeat){Check(index==sampled.size(),"presentation samples have consecutive output indices");sampled.push_back(static_cast<unsigned>(frame->camera.simulationSeconds));held.push_back(repeat);};
    FrameTimeline timeline({10,1});timeline.Observe(10000000,images[0],record);timeline.Observe(10500000,images[1],record);timeline.Observe(10800000,images[2],record);timeline.Observe(11500000,images[3],record);timeline.Observe(13000000,images[4],record);timeline.End(15000000,record);timeline.End(15000000,record);
    Check(sampled==std::vector<unsigned>({0,2,3,4,4})&&held==std::vector<bool>({false,false,false,false,true}),"sampling retains the actually displayed image, skips unseen grid intervals and repeats held frames");
    Reject([&]{timeline.Observe(16000000,images[0],record);},"finished timeline cannot accept later presentations");
    FrameTimeline fractional({30000,1001});unsigned actual=0,repeated=0;
    const auto count=[&](std::uint64_t,const std::shared_ptr<const Frame>&,bool repeat){++actual;if(repeat)++repeated;};
    fractional.Observe(1,images[0],count);fractional.Observe(100100001,images[1],count);fractional.End(100100001,count);
    Check(actual==300&&repeated==299,"presentation exactly at stop has no positive display interval and is excluded without fractional drift");
    FrameTimeline invalid({30,1});Reject([&]{invalid.End(1,count);},"stopping before any presentation is refused");invalid.Observe(10,images[0],count);
    Reject([&]{invalid.Observe(9,images[0],count);},"backward presentation clock is refused");Reject([&]{invalid.Observe(11,nullptr,count);},"missing captured image cannot advance the timeline");
    invalid.End(10,count);Check(invalid.Count()==1,"an immediate stop after one actual presentation retains a minimum one-frame take");
    AudioFormat format;format.bits=format.validBits=32;format.floating=true;
    const auto packet=[&](std::uint64_t stamp,unsigned seed){AudioPacket p;p.frames=480;p.qpc100ns=stamp;p.bytes.resize(p.frames*format.Block());for(size_t i=0;i<p.bytes.size();++i)p.bytes[i]=static_cast<unsigned char>((i*31+seed)%256);return p;};
    std::vector<unsigned char> output;const auto sound=[&](const void* bytes,size_t frames){const auto* p=static_cast<const unsigned char*>(bytes);output.insert(output.end(),p,p+frames*format.Block());};
    AudioTimeline audio(format,10000000);auto a=packet(9980000,1),b=packet(10080000,2),c=packet(10180000,3);
    audio.Append(a,sound);audio.Append(b,sound);audio.Append(c,sound);
    std::vector<unsigned char> expected(a.bytes.begin()+96*format.Block(),a.bytes.end());expected.insert(expected.end(),b.bytes.begin(),b.bytes.end());expected.insert(expected.end(),c.bytes.begin(),c.bytes.end());
    Check(output==expected&&audio.Written()==1344&&audio.LeadingTrim()==96&&audio.LeadingSilence()==0,"QPC trims pre-video samples across constant-zero device positions and keeps retained sound byte exact");
    output.clear();AudioTimeline late(format,10000000);a=packet(10020000,4);late.Append(a,sound);
    Check(late.LeadingSilence()==96&&late.Written()==576&&std::all_of(output.begin(),output.begin()+96*format.Block(),[](unsigned char v){return v==0;})&&std::equal(a.bytes.begin(),a.bytes.end(),output.begin()+96*format.Block()),"late first audio packet receives exact leading silence without shifting its real samples");
    auto discontinuity=packet(10140001,5);Reject([&]{late.Append(discontinuity,sound);},"unflagged packet timing drift beyond two milliseconds is refused");
    discontinuity=packet(10120000,5);discontinuity.flags=AUDCLNT_BUFFERFLAGS_DATA_DISCONTINUITY;Reject([&]{late.Append(discontinuity,sound);},"explicit audio discontinuity cannot be hidden by plausible timestamps");
    AudioFormat byteFormat;byteFormat.rate=8000;byteFormat.channels=1;byteFormat.bits=byteFormat.validBits=8;AudioTimeline byteAudio(byteFormat,10000000);
    AudioPacket bytePacket;bytePacket.qpc100ns=10001250;bytePacket.frames=2;bytePacket.bytes={10,230};std::vector<unsigned char> bytes;
    byteAudio.Append(bytePacket,[&](const void* data,size_t frames){const auto* p=static_cast<const unsigned char*>(data);bytes.insert(bytes.end(),p,p+frames);});
    Check(bytes==std::vector<unsigned char>({128,10,230}),"PCM8 uses unsigned midpoint silence rather than a negative DC pulse");
    {WaveWriter wave;wave.Open(root/L"fit8.wav",byteFormat);wave.AppendRaw(bytePacket.bytes.data(),2);wave.FitFrames(5);Reject([&]{wave.AppendRaw(bytePacket.bytes.data(),2);},"fitted WAV cannot accept a late audio packet");wave.Close();Check(wave.Padded()==3&&wave.Trimmed()==0,"final padding accounting remains available after closing");}
    const auto fitted8=Read(root/L"fit8.wav");Check(fitted8.size()==86&&Unsigned(fitted8,76,4)==5&&static_cast<unsigned char>(fitted8[82])==128&&fitted8[85]==0,"odd padded PCM8 WAV has correct data length and RIFF padding");
    {WaveWriter wave;wave.Open(root/L"trim.wav",format);wave.AppendRaw(a.bytes.data(),a.frames);wave.FitFrames(2);wave.Close();Check(wave.Trimmed()==478&&wave.Frames()==2,"final trim accounting uses sample frames");}
    const auto trimmed=Read(root/L"trim.wav");Check(trimmed.size()==132&&Unsigned(trimmed,112,4)==16&&Unsigned(trimmed,104,4)==2&&!std::memcmp(trimmed.data()+116,a.bytes.data(),16),"trim physically removes the audio tail and retains initial float samples byte exact");
    Settings settings;settings.folder=root/L"aligned-session";settings.fps={30000,1001};settings.layers={{true,false,false,false,false}};settings.camera=false;
    Frame frame;frame.layers[Composite].width=frame.layers[Composite].height=1;frame.layers[Composite].bgra={1,2,3,255};
    Session session;session.Start(settings,1,1,format);session.Append(png,frame);session.Repeat();session.Repeat();session.Finish(true);
    const auto manifest=Read(settings.folder/L"capture.json"),wave=Read(settings.folder/L"audio.wav");
    Check(manifest.find("\"audio_sample_frames\": 4805")!=std::string::npos&&manifest.find("\"audio_padding_frames\": 4805")!=std::string::npos&&wave.size()==116+4805*8,"final sound length matches the rational video grid to the nearest native sample");
}
static void CutoutSequences(const fs::path& root,PngWriter& png) {
    Settings options;options.folder=root/L"cutout-repeat";options.layers={{false,false,false,true,false}};
    options.cutouts[Effects]=true;options.audio=false;options.fps={30000,1001};
    Frame frame;frame.camera.nativeFovRadians=1;frame.camera.simulationSeconds=7;
    for(auto* image:{&frame.layers[Effects],&frame.emission[Effects],&frame.transmission[Effects]}){
        image->width=3;image->height=2;image->bgra.resize(24);
        for(size_t i=0;i<image->bgra.size();++i)image->bgra[i]=static_cast<unsigned char>((i*53+image->bgra.size())%256);
    }
    frame.emission[Effects].bgra[3]=0;frame.transmission[Effects].bgra[7]=128;
    Session session;session.Start(options,3,2);
    Reject([&]{session.Repeat();},"repeat cannot create a frame before the first actual image");
    auto missing=frame;missing.transmission[Effects]={};
    Reject([&]{session.Append(png,missing);},"selected helper passes are mandatory in every frame");
    Check(session.Count()==0&&!fs::exists(options.folder/L"effects"/L"effects_00000000.png"),"helper validation precedes any PNG publication");
    session.Append(png,frame);session.Repeat();session.Repeat();
    frame.camera.simulationSeconds=9;session.Append(png,frame);session.Repeat();session.Finish();
    const auto manifest=Read(options.folder/L"capture.json");
    Check(manifest.find("\"cutout_layers\": [\"effects\"]")!=std::string::npos&&manifest.find("\"repeated_frames\": 3")!=std::string::npos&&manifest.find("\"frame_count\": 5")!=std::string::npos,"manifest counts actual frames and held samples with enabled helpers");
    unsigned kind=0;
    for(const auto* name:{"","emission","transmission"}){
        const auto folder=options.folder/L"effects"/name;const std::string label=std::string("effects")+(*name?std::string("_")+name:"");
        const Image& expected=kind==0?frame.layers[Effects]:kind==1?frame.emission[Effects]:frame.transmission[Effects];++kind;
        const auto original=Read(folder/(label+"_00000000.png"));
        for(unsigned index=0;index<5;++index){const auto path=folder/(label+"_"+Number(index)+".png");
            Check(Decode(path).bgra==expected.bgra,"normal/glow/tint PNGs preserve all straight-alpha bytes for real and repeated frames");
            if(index<3)Check(Read(path)==original,"holding a displayed frame repeats its exact encoded PNG bytes");
        }
    }
    std::istringstream csv(Read(options.folder/L"camera.csv"));std::string row;std::getline(csv,row);
    for(unsigned index=0;index<5;++index){Check(!!std::getline(csv,row),"held frames each have a camera row");std::istringstream fields(row);std::string field;
        std::getline(fields,field,',');Check(std::stoul(field)==index,"held camera row has the next frame index");
        std::getline(fields,field,',');Check(std::fabs(std::stod(field)-options.fps.Seconds(index))<1e-14,"held camera advances only the output frame grid");
        std::getline(fields,field,',');Check(std::stod(field)==(index<3?7:9),"held camera keeps the last actually displayed simulation pose");
    }
    Check(!std::getline(csv,row),"camera has exactly the published number of frames");
    options.folder=root/L"repeat-collision";
    {Session collision;collision.Start(options,3,2);collision.Append(png,frame);
        const auto foreign=options.folder/L"effects"/L"transmission"/L"effects_transmission_00000001.png";{std::ofstream out(foreign);out<<"foreign PNG";}
        Reject([&]{collision.Repeat();},"a late helper collision stops repetition");
        Check(collision.Count()==1&&Read(foreign)=="foreign PNG"&&!fs::exists(options.folder/L"effects"/L"effects_00000001.png")&&!fs::exists(options.folder/L"effects"/L"emission"/L"effects_emission_00000001.png"),"failed repeated frame rolls back only its own earlier links");
        Check(Read(options.folder/L"effects"/L"effects_00000000.png").size()>8,"rolling back a repeated hardlink leaves the source frame intact");
        Reject([&]{collision.Finish();},"failed repeated output cannot claim completion");}
    options.folder=root/L"temporary-collision";
    {Session collision;collision.Start(options,3,2);const auto foreign=options.folder/L"effects"/L"effects_00000000.png.tmp";{std::ofstream out(foreign);out<<"foreign temporary";}
        Reject([&]{collision.Append(png,frame);},"encoder refuses an existing temporary file");Check(Read(foreign)=="foreign temporary","failure does not delete a foreign temporary file");}
    options.folder=root/L"invalid-helper";options.cutouts[Composite]=true;
    {Session invalid;Reject([&]{invalid.Start(options,3,2);},"composite cannot be mislabeled as a cutout helper set");Check(!fs::exists(options.folder),"invalid helpers create no output folder");}
}
static void AudioFormats(const fs::path& root) {
    Reject([]{CaptureAudioFormat(nullptr);},"missing native mix format refused");
    WAVEFORMATEXTENSIBLE native{};native.Format.wFormatTag=WAVE_FORMAT_EXTENSIBLE;native.Format.nChannels=6;
    native.Format.nSamplesPerSec=48000;native.Format.wBitsPerSample=32;native.Format.nBlockAlign=24;native.Format.nAvgBytesPerSec=48000*24;
    native.Format.cbSize=22;native.Samples.wValidBitsPerSample=32;native.dwChannelMask=0x3f;
    native.SubFormat={3,0,0x10,{0x80,0,0,0xaa,0,0x38,0x9b,0x71}};
    const auto format=CaptureAudioFormat(&native.Format);
    Check(format.floating&&format.bits==32&&format.channels==6&&format.channelMask==0x3f&&format.Block()==24,"native float multichannel format retains precision and channel mask");
    native.Format.cbSize=1;Reject([&]{CaptureAudioFormat(&native.Format);},"truncated native mix extension refused");native.Format.cbSize=22;
    native.Format.nBlockAlign=4;Reject([&]{CaptureAudioFormat(&native.Format);},"corrupt native sample layout refused");native.Format.nBlockAlign=24;
    native.SubFormat.Data1=0x9876;Reject([&]{CaptureAudioFormat(&native.Format);},"unknown compressed audio subtype refused");
    const float samples[]={-.75f,0,.125f,1,-1,.000000123f};
    {WaveWriter wave;wave.Open(root/L"float.wav",format);wave.AppendRaw(samples,1);wave.Close();}
    const auto wave=Read(root/L"float.wav");
    Check(wave.size()==140&&Unsigned(wave,4,4)==132&&Unsigned(wave,52,4)==40&&Unsigned(wave,56,2)==0xfffe,"float WAV uses valid extensible format and actual RIFF length");
    Check(Unsigned(wave,58,2)==6&&Unsigned(wave,70,2)==32&&Unsigned(wave,74,2)==32&&Unsigned(wave,76,4)==0x3f&&Unsigned(wave,80,4)==3,"float WAV retains native channels, valid bits, mask and IEEE subtype");
    Check(wave.substr(96,4)=="fact"&&Unsigned(wave,104,4)==1&&wave.substr(108,4)=="data"&&Unsigned(wave,112,4)==24,"float WAV fact count and data size describe real frames");
    Check(!std::memcmp(wave.data()+116,samples,sizeof(samples)),"float audio samples are preserved byte exact without PCM16 quantization");
    AudioFormat pcm;pcm.channels=1;pcm.bits=pcm.validBits=24;
    const unsigned char packed[]={0x12,0x34,0x56};
    {WaveWriter writer;writer.Open(root/L"pcm24.wav",pcm);writer.AppendRaw(packed,1);writer.Close();}
    const auto packedWave=Read(root/L"pcm24.wav");
    Check(packedWave.size()==84&&Unsigned(packedWave,4,4)==76&&Unsigned(packedWave,76,4)==3&&packedWave[83]==0,"odd PCM24 payload is padded without counting padding as sound");
    Check(!std::memcmp(packedWave.data()+80,packed,sizeof(packed)),"packed PCM24 samples remain byte exact");
    {WaveWriter writer;Reject([&]{writer.Open(root/L"no-parent"/L"failed.wav",48000,2);},"unwritable WAV path refused");writer.Open(root/L"retry.wav",48000,2);writer.Close();}
    Check(Read(root/L"retry.wav").size()==80,"a failed open does not poison the next audio recording");
    auto activation=Microsoft::WRL::Make<AudioActivation>();Check(activation&&activation->done,"audio activation owns its completion event");
    Check(SUCCEEDED(activation->ActivateCompleted(nullptr))&&WaitForSingleObject(activation->done,0)==WAIT_OBJECT_0&&activation->result==E_POINTER,"activation failure always signals completion without a dangling caller reference");
    ProcessAudio audio;Check(!audio.Opened()&&!audio.ReadyEvent(),"audio constructor does not activate or record any process");
    Reject([&]{audio.Start();},"audio cannot start before opening its owning worker");
    Reject([&]{audio.Drain([](AudioPacket){});},"audio cannot consume packets before opening its owning worker");audio.Close();audio.Close();
}
static void AudioProbe() {
    // This executable creates no sound and has no children. Only its own
    // process tree is selected: no endpoint/system-mix capture fallback.
    ProcessAudio audio;audio.Open();Check(audio.Opened()&&audio.Format().Valid(),"actual own-process audio API opens with a valid uncompressed format");
    audio.Start();unsigned packets=0,frames=0;std::vector<AudioPacket> timing;
    const auto begin=GetTickCount64();
    while(GetTickCount64()-begin<350){const DWORD wait=WaitForSingleObject(audio.ReadyEvent(),100);
        Check(wait==WAIT_OBJECT_0||wait==WAIT_TIMEOUT,"actual own-process buffer event remains valid");
        audio.Drain([&](AudioPacket packet){++packets;frames+=packet.frames;Check(packet.bytes.size()==static_cast<size_t>(packet.frames)*audio.Format().Block(),"actual audio packet byte count matches native format");
            packet.bytes.clear();timing.push_back(std::move(packet));});
    }
    const auto format=audio.Format();audio.Close();Check(!audio.Opened(),"actual audio stream stops and releases its activation");
    std::printf("Own-process audio API probe: %u Hz, %u channels, %u bits, %s, %u packets / %u frames (silent test process; no game-audio claim)\n",format.rate,format.channels,format.bits,format.floating?"float":"PCM",packets,frames);
    Check(timing.size()>10,"actual timestamp probe spans multiple packets rather than one initial buffer");
    for(size_t i=0;i<timing.size();++i){
        if(i<6||i+1==timing.size())std::printf("Audio timing[%zu]: position=%llu, qpc100ns=%llu, frames=%u, flags=%lu\n",i,timing[i].devicePosition,timing[i].qpc100ns,timing[i].frames,timing[i].flags);
        if(i)Check(timing[i].qpc100ns>timing[i-1].qpc100ns,"actual audio packet QPC timestamps increase");}
}
static void AeFixture(const fs::path& folder,PngWriter& png) {
    Settings options;options.folder=folder;options.fps={30000,1001};options.cutouts[Effects]=true;AudioFormat sound;sound.bits=sound.validBits=32;sound.floating=true;sound.channelMask=3;
    Session session;session.Start(options,64,32,sound);
    const double angles[][3]={{0,0,0},{45,30,25},{90,-20,-45}};Frame first;
    for(int index=0;index<3;++index) {
        Frame frame;for(int layer=0;layer<LayerCount;++layer){auto& image=frame.layers[layer];image.width=64;image.height=32;image.bgra.resize(64*32*4);
            for(size_t i=0;i<image.bgra.size();i+=4){image.bgra[i]=static_cast<unsigned char>(30+layer*10);image.bgra[i+1]=60;image.bgra[i+2]=90;image.bgra[i+3]=layer<2?255:layer==Other?0:128;}}
        frame.emission[Effects]=frame.transmission[Effects]=frame.layers[Effects];
        const double yaw=angles[index][0]*3.14159265358979323846/180,pitch=angles[index][1]*3.14159265358979323846/180,roll=angles[index][2]*3.14159265358979323846/180;
        const double right[]={cos(yaw),0,-sin(yaw)},up[]={-sin(yaw)*sin(pitch),cos(pitch),-cos(yaw)*sin(pitch)},front[]={sin(yaw)*cos(pitch),sin(pitch),cos(yaw)*cos(pitch)};
        for(int axis=0;axis<3;++axis){frame.camera.transform[axis]=static_cast<float>(right[axis]*cos(roll)+up[axis]*sin(roll));frame.camera.transform[4+axis]=static_cast<float>(up[axis]*cos(roll)-right[axis]*sin(roll));frame.camera.transform[8+axis]=static_cast<float>(front[axis]);}
        frame.camera.transform[12]=static_cast<float>(10+index);frame.camera.transform[13]=3;frame.camera.transform[14]=-5;frame.camera.transform[15]=1;
        frame.camera.nativeFovRadians=1.2;frame.camera.simulationSeconds=12+options.fps.Seconds(index);
        frame.camera.projection[0]=1.4f;frame.camera.projection[5]=2.8f;frame.camera.projection[10]=1.0001f;frame.camera.projection[11]=1;frame.camera.projection[14]=-.10001f;
        session.Append(png,frame);
        if(!index)first=frame;
    }
    std::vector<float> silence(4805*2);session.AudioRaw(silence.data(),4805);session.Finish();
    Check(fs::exists(folder/L"import_after_effects.jsx"),"actual export carries its own After Effects importer");
    Settings only;only.folder=folder.parent_path()/(folder.filename().wstring()+L"-CompositeOnly");only.layers={{true,false,false,false,false}};only.camera=only.audio=false;only.fps={24,1};
    Session single;single.Start(only,64,32);single.Append(png,first);single.Finish();
    const auto gap=folder.parent_path()/(folder.filename().wstring()+L"-Gap"),broken=folder.parent_path()/(folder.filename().wstring()+L"-BadPng");
    fs::copy(folder,gap,fs::copy_options::recursive);fs::remove(gap/L"world"/L"world_00000001.png");
    fs::copy(folder,broken,fs::copy_options::recursive);{std::ofstream corrupt(broken/L"world"/L"world_00000000.png",std::ios::binary|std::ios::trunc);corrupt<<"invalid PNG fixture";}
    const auto helperGap=folder.parent_path()/(folder.filename().wstring()+L"-HelperGap");
    fs::copy(folder,helperGap,fs::copy_options::recursive);fs::remove(helperGap/L"effects"/L"emission"/L"effects_emission_00000001.png");
    std::printf("AE fixture: 64x32, three frames at30000/1001, native camera matrices and float32 stereo WAV\n");
}
class OrderedFixtureSource final:public FrameSource {
    MemoryFrameSource primary_;
    std::vector<OrderedImage> order_;
    std::vector<FloatCutout> parts_;
    DWORD owner_=GetCurrentThreadId();
    bool fail_=false;
public:
    OrderedFixtureSource(std::vector<Layer> order,unsigned phase,bool fail=false):primary_([&]{Frame frame;frame.layers[Composite]={8,4,std::vector<unsigned char>(128,255)};for(unsigned i=0;i<4;++i)frame.camera.transform[i*5]=1;frame.camera.projection[0]=1;frame.camera.projection[5]=2;frame.camera.projection[10]=1.1f;frame.camera.projection[11]=1;frame.camera.projection[14]=-1.1f;frame.camera.nativeFovRadians=1.2;frame.camera.simulationSeconds=phase;return frame;}(),false),fail_(fail){
        for(auto layer:order){order_.push_back({layer});FloatCutout part;for(auto* image:{&part.color,&part.emission,&part.transmission}){image->width=8;image->height=4;image->rgba.resize(128);}for(unsigned i=0;i<128;i+=4){part.transmission.rgba[i]=part.transmission.rgba[i+1]=part.transmission.rgba[i+2]=1;if(layer==World){part.color.rgba[i+2]=.5f;part.color.rgba[i+3]=1;}else if(layer==Objects){part.color.rgba[i]=.5f;part.color.rgba[i+3]=.5f;}else if(layer==Effects){part.emission.rgba[i+1]=.25f;part.emission.rgba[i+3]=1;}}parts_.push_back(std::move(part));}
    }
    void Owner()const{if(GetCurrentThreadId()!=owner_)throw std::runtime_error("Ordered fixture source requires its owner bridge.");}
    ImageInfo Describe(Layer layer,ImagePart part)const override{Owner();return primary_.Describe(layer,part);}
    Camera CameraData()const override{Owner();return primary_.CameraData();}
    ImagePayload Read(Layer layer,ImagePart part)override{Owner();return primary_.Read(layer,part);}
    std::vector<OrderedImage> OrderedImages()const override{Owner();return order_;}
    ImageInfo DescribeOrdered(unsigned slot,ImagePart part)const override{Owner();if(slot>=parts_.size()||part<ImagePart::Color||part>ImagePart::Transmission)throw std::runtime_error("Invalid ordered test key.");return {8,4,ImageFormat::Rgba32Float};}
    ImagePayload ReadOrdered(unsigned slot,ImagePart part)override{DescribeOrdered(slot,part);if(fail_&&slot==1)throw std::runtime_error("Deliberate later ordered readback failure.");auto& p=parts_[slot];return std::move(part==ImagePart::Color?p.color:part==ImagePart::Emission?p.emission:p.transmission);}
    std::uint64_t RetainedBytes()const noexcept override{return sizeof(*this)+primary_.RetainedBytes()+parts_.size()*3*512+order_.capacity()*sizeof(OrderedImage)+parts_.capacity()*sizeof(FloatCutout);}
};
static void OrderedOutputTests(const fs::path& root,const fs::path& fixture) {
    Settings settings;settings.folder=fixture.empty()?root/L"ordered-slots":fs::path(fixture.wstring()+L"-Ordered");settings.orderedLayers=settings.hdrLayers=true;settings.camera=settings.audio=false;settings.fps={10,1};
    OwnerReadback owner(1024*1024);std::vector<std::unique_ptr<FrameSource>> proxies;proxies.push_back(owner.Wrap(std::make_unique<OrderedFixtureSource>(std::vector<Layer>{World,Objects},0),settings));proxies.push_back(owner.Wrap(std::make_unique<OrderedFixtureSource>(std::vector<Layer>{World,Effects,Objects},1),settings));proxies.push_back(owner.Wrap(std::make_unique<OrderedFixtureSource>(std::vector<Layer>{World,Objects,Effects},2),settings));proxies.push_back(owner.Wrap(std::make_unique<OrderedFixtureSource>(std::vector<Layer>{World},3),settings));
    std::atomic<bool> done{false};std::exception_ptr failure;std::thread writer([&]{try{PngWriter png;ExrWriter exr(ExrWriter::Compression::None);Session session;session.Start(settings,8,4);for(unsigned i=0;i<proxies.size();++i){session.AppendSource(png,*proxies[i],&exr);if(i==1)session.Repeat();proxies[i].reset();}session.Finish();}catch(...){failure=std::current_exception();}proxies.clear();done.store(true);});const auto start=GetTickCount64();while(!done.load()&&GetTickCount64()-start<10000){if(!owner.PumpOne())Sleep(1);}if(!done.load())owner.Close();writer.join();owner.PumpOne();if(failure)std::rethrow_exception(failure);
    const auto metadata=Read(settings.folder/L"capture.json");Check(metadata.find("\"schema_version\": 4")!=std::string::npos&&metadata.find("\"slots\": 3")!=std::string::npos&&metadata.find("\"frame_count\": 5")!=std::string::npos,"ordered manifest records the maximum slot count and actual repeated timeline");const auto roles=Read(settings.folder/L"ordered.csv");Check(roles=="frame,slot,layer\n0,0,world\n0,1,objects\n1,0,world\n1,1,effects\n1,2,objects\n2,0,world\n2,1,effects\n2,2,objects\n3,0,world\n3,1,objects\n3,2,effects\n4,0,world\n","per-frame roles preserve category swaps, file repeats and inactive slots");
    unsigned count=0;for(const auto& file:fs::recursive_directory_iterator(settings.folder/L"ordered"))if(file.path().extension()==L".exr")++count;Check(count==45,"all ordered normal/add/multiply sequences are complete, including older-frame backfill");const auto path=[&](unsigned slot,unsigned frame,const char* kind){const auto name="slot_"+Number(slot);return settings.folder/L"ordered"/name/(name+"_"+kind+"_"+Number(frame)+".exr");};Check(Read(path(2,0,"color"))==Read(path(2,4,"color")),"new slots backfill earlier frames with the same empty normal mask as later inactive frames");for(const char* part:{"color","emission","transmission"})Check(Read(path(1,1,part))==Read(path(1,2,part)),"ordered repeated frames retain exact encoded helper bytes");Check(!fs::exists(settings.folder/L"world")&&owner.RetainedSources()==0,"ordered output does not publish misleading flattened category sequences or retain owner tasks");
    PngWriter png;ExrWriter exr(ExrWriter::Compression::None);auto broken=settings;broken.folder=root/L"ordered-failed-read";{Session session;session.Start(broken,8,4);OrderedFixtureSource source({World,Objects},0,true);Reject([&]{session.AppendSource(png,source,&exr);},"a later ordered readback failure aborts the complete frame transaction");Check(session.Count()==0&&fs::is_empty(broken.folder/L"composite"),"ordered failure publishes no earlier raw frame");}bool leftover=false;for(const auto& file:fs::recursive_directory_iterator(broken.folder))if(file.path().extension()==L".exr"||file.path().extension()==L".tmp")leftover=true;Check(!leftover,"failed ordered read removes every temporary part");
    auto collision=settings;collision.folder=root/L"ordered-foreign-file";{Session session;session.Start(collision,8,4);const auto folder=collision.folder/L"ordered"/L"slot_00000001";fs::create_directory(folder);const auto foreign=folder/L"slot_00000001_transmission_00000000.exr";{std::ofstream out(foreign);out<<"foreign";}OrderedFixtureSource source({World,Objects},0);Reject([&]{session.AppendSource(png,source,&exr);},"a foreign ordered helper prevents publication");Check(Read(foreign)=="foreign"&&fs::is_empty(collision.folder/L"composite"),"ordered collision preserves foreign data and rolls back earlier raw publication");}
    std::printf("Ordered output: actual writer/owner bridge, changing roles/slot counts, backfill/repeats and complete-frame rollback PASS\n");
}
static void DepthSessions(const fs::path& root,const fs::path& fixture) {
    PngWriter png;ExrWriter exr(ExrWriter::Compression::None);Settings settings;settings.folder=fixture.empty()?root/L"depth-session":fs::path(fixture.wstring()+L"-Depth");settings.layers={{true,false,false,false,false}};settings.depth.enabled=true;settings.depth.nearDistance=.1;settings.depth.farDistance=2000;settings.audio=settings.camera=false;settings.fps={10,1};
    Frame frame;frame.layers[Composite]={16,8,{}};frame.layers[Composite].bgra.resize(512,93);frame.linearLayers[Depth]={16,8,{}};for(unsigned i=0;i<128;++i){const float value=i%16<4?.125f:i%16<8?2.f:1000.f;frame.linearLayers[Depth].rgba.insert(frame.linearLayers[Depth].rgba.end(),{value,value,value,1});}
    Session session;session.Start(settings,16,8);Reject([&]{session.Append(png,frame);},"depth EXR requires a float encoder even with PNG color layers");auto missing=frame;missing.linearLayers[Depth].rgba.clear();Reject([&]{session.Append(png,missing,&exr);},"missing Z-depth prevents any part of a same-frame transaction");Check(fs::is_empty(settings.folder/L"composite"),"invalid depth cannot publish an earlier beauty image");
    MemoryFrameSource source(frame,false);Check(source.Describe(Depth,ImagePart::Color).format==ImageFormat::Rgba32Float,"depth retains float pixels independently of color-layer HDR setting");session.AppendSource(png,source,&exr);session.Repeat();session.Append(png,frame,&exr);session.Finish();
    const auto path=settings.folder/L"depth"/L"depth_00000000.exr",manifest= settings.folder/L"capture.json";Check(Unsigned(Read(path),0,4)==20000630&&Read(path)==Read(settings.folder/L"depth"/L"depth_00000001.exr"),"depth streams into actual EXR and repeats the exact encoded file");const auto metadata=Read(manifest);Check(metadata.find("\"schema_version\": 3")!=std::string::npos&&metadata.find("\"depth\": \"exr_rgba32f_data\"")!=std::string::npos&&metadata.find("\"encoding\": \"camera\"")!=std::string::npos&&metadata.find("\"hdr_layers\": false")!=std::string::npos,"depth metadata distinguishes data from LDR color and preserves the encoding contract");
    {std::ofstream expected(settings.folder/L"depth.expected.rgba",std::ios::binary);expected.write(reinterpret_cast<const char*>(frame.linearLayers[Depth].rgba.data()),static_cast<std::streamsize>(frame.linearLayers[Depth].rgba.size()*sizeof(float)));}
    auto only=settings;only.folder=fixture.empty()?root/L"depth-only":fs::path(fixture.wstring()+L"-DepthOnly");only.layers={};only.depth.encoding=DepthEncoding::Range;only.depth.invert=true;only.depth.samples=DepthSamples::Minimum;Session data;data.Start(only,16,8);auto normalized=frame;for(size_t i=0;i<normalized.linearLayers[Depth].rgba.size();i+=4)normalized.linearLayers[Depth].rgba[i]=normalized.linearLayers[Depth].rgba[i+1]=normalized.linearLayers[Depth].rgba[i+2]=.5f;data.Append(png,normalized,&exr);data.Finish();Check(!fs::exists(only.folder/L"composite")&&fs::exists(only.folder/L"depth"/L"depth_00000000.exr"),"depth-only capture needs no unused color layer or PNG");
    Check(Read(only.folder/L"capture.json").find("\"sample_selection\": \"minimum\"")!=std::string::npos,"depth manifest preserves explicit minimum-sample policy");
    auto invalid=only;invalid.folder=root/L"invalid-depth-cutout";invalid.cutouts[Depth]=true;Session rejected;Reject([&]{rejected.Start(invalid,16,8);},"Z data cannot be treated as a masked color helper");
    auto malformed=frame;malformed.linearLayers[Depth].rgba[0]=(std::numeric_limits<float>::quiet_NaN)();Reject([&]{ValidateDepthPixels(malformed.linearLayers[Depth],settings.depth);},"nonfinite Z values cannot be exported as valid data");malformed=frame;malformed.linearLayers[Depth].rgba[3]=.5f;Reject([&]{ValidateDepthPixels(malformed.linearLayers[Depth],settings.depth);},"depth alpha cannot attenuate numeric data");Reject([&]{ValidateDepthPixels(frame.linearLayers[Depth],only.depth);},"normalized depth refuses values above one");
    auto rollback=settings;rollback.folder=root/L"depth-rollback";{Session failing;failing.Start(rollback,16,8);const auto foreign=rollback.folder/L"depth"/L"depth_00000000.exr";{std::ofstream file(foreign);file<<"foreign depth";}Reject([&]{failing.Append(png,frame,&exr);},"foreign Z frame prevents same-frame commit");Check(Read(foreign)=="foreign depth"&&fs::is_empty(rollback.folder/L"composite"),"late depth collision rolls back owned beauty files and preserves foreign Z");}
}
static void HdrSessions(const fs::path& root,const fs::path& fixture) {
    PngWriter png;ExrWriter exr(ExrWriter::Compression::None);Settings settings;settings.folder=fixture.empty()?root/L"hdr-session":fixture;settings.fps={30000,1001};settings.layers={{true,true,false,true,false}};settings.cutouts[Effects]=true;settings.hdrLayers=true;
    Frame frame;auto& screen=frame.layers[Composite];screen.width=5;screen.height=4;screen.bgra.resize(80);for(size_t i=0;i<80;++i)screen.bgra[i]=static_cast<unsigned char>(i*17);FloatImage black,white;black.width=white.width=5;black.height=white.height=4;black.rgba.resize(80);white.rgba.resize(80);auto& world=frame.linearLayers[World];world.width=5;world.height=4;world.rgba.resize(80);
    for(size_t i=0;i<80;i+=4){const float b[]={2,.8f,.1f},t[]={.6f,.4f,.8f};for(unsigned c=0;c<3;++c){black.rgba[i+c]=b[c];white.rgba[i+c]=b[c]+t[c];world.rgba[i+c]=c==0?.21f:c==1?.73f:.61f;}world.rgba[i+3]=black.rgba[i+3]=white.rgba[i+3]=1;}
    const auto cutout=DecomposeFloat(black,white);frame.linearLayers[Effects]=cutout.color;frame.linearEmission[Effects]=cutout.emission;frame.linearTransmission[Effects]=cutout.transmission;for(unsigned i=0;i<4;++i)frame.camera.transform[i*5]=1;frame.camera.projection[0]=1.4f;frame.camera.projection[5]=1.75f;frame.camera.projection[10]=1.0001f;frame.camera.projection[11]=1;frame.camera.projection[14]=-.10001f;frame.camera.nativeFovRadians=1.2;frame.camera.simulationSeconds=12;
    Session session;session.Start(settings,5,4);Reject([&]{session.Append(png,frame);},"mixed HDR take requires an explicit lossless float encoder before writing any layer");auto malformed=frame;malformed.linearEmission[Effects].rgba.pop_back();Reject([&]{session.Append(png,malformed,&exr);},"an incomplete HDR helper is refused before publishing the composite");Check(!fs::exists(settings.folder/L"composite"/L"composite_00000000.png"),"invalid mixed frame validation publishes no raw composite");session.Append(png,frame,&exr);session.Repeat();session.Append(png,frame,&exr);std::vector<std::int16_t> sound(4805*2);for(size_t i=0;i<sound.size();++i)sound[i]=static_cast<std::int16_t>(i*31);session.Audio(sound.data(),4805);session.Finish(true);
    Check(Decode(settings.folder/L"composite"/L"composite_00000000.png").bgra==screen.bgra,"mixed HDR recording retains the raw composite PNG pixels exactly");Check(Read(settings.folder/L"world"/L"world_00000000.exr")==Read(settings.folder/L"world"/L"world_00000001.exr")&&Read(settings.folder/L"effects"/L"emission"/L"effects_emission_00000000.exr")==Read(settings.folder/L"effects"/L"emission"/L"effects_emission_00000001.exr"),"repeating a mixed frame retains exact EXR and helper file bytes");const auto manifest=Read(settings.folder/L"capture.json");Check(manifest.find("\"schema_version\": 2")!=std::string::npos&&manifest.find("\"composite\": \"png_bgra8\"")!=std::string::npos&&manifest.find("\"effects\": \"exr_rgba32f_linear\"")!=std::string::npos&&manifest.find("\"requires_linear_32bpc\": true")!=std::string::npos,"mixed manifest declares each layer format and exact linear project requirement");Check(fs::exists(settings.folder/L"open_new_after_effects_project.jsx")&&Read(settings.folder/L"READ_ME.txt").find("32-bit linear sRGB")!=std::string::npos,"mixed take carries a concrete separate-project entry and color instructions");
    auto collision=settings;collision.folder=root/L"hdr-collision";collision.camera=collision.audio=false;{Session failing;failing.Start(collision,5,4);failing.Append(png,frame,&exr);const auto foreign=collision.folder/L"effects"/L"transmission"/L"effects_transmission_00000001.exr";{std::ofstream file(foreign,std::ios::binary);file<<"foreign HDR file";}Reject([&]{failing.Repeat();},"a foreign last HDR helper prevents publication of a repeated mixed frame");Check(Read(foreign)=="foreign HDR file"&&!fs::exists(collision.folder/L"composite"/L"composite_00000001.png")&&!fs::exists(collision.folder/L"world"/L"world_00000001.exr"),"mixed-frame rollback preserves the foreign EXR and removes only newly published raw/HDR images");}
    auto only=settings;only.folder=root/L"hdr-composite-only";only.layers={{true,false,false,false,false}};only.cutouts={};only.camera=only.audio=false;Session composite;composite.Start(only,5,4);Check(!composite.Options().hdrLayers,"composite-only recording needs no unused HDR codec or linear project");composite.Append(png,frame);composite.Finish();Check(Read(only.folder/L"capture.json").find("\"schema_version\": 1")!=std::string::npos,"raw-only takes retain their normal PNG import format");
}
static void RecorderHdrProbe(const fs::path& root,const fs::path& zlibPath) {
    ComPtr<IWICImagingFactory> noApartment;const HRESULT uninitialized=CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&noApartment));Check(uninitialized==CO_E_NOTINITIALIZED,"isolated HDR-worker oracle begins without borrowing another test's main-thread COM apartment");
    const HMODULE module=LoadLibraryExW(zlibPath.c_str(),nullptr,LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR|LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);Check(module!=nullptr,"retain existing engine codec for actual HDR worker integration");Settings settings;settings.folder=root/L"threaded-hdr";settings.layers={{true,false,false,true,false}};settings.hdrLayers=true;settings.camera=settings.audio=false;settings.fps={10,1};Recorder recorder;Check(recorder.Start(settings,1,1),"start actual mixed PNG/EXR output worker");Ready(recorder);auto first=TinyFrame(37);first.linearLayers[Effects]={1,1,{2,.25f,-.5f,.75f}};Check(recorder.Submit(10000000,first),"owned float pixels enter the mixed writer queue");first.linearLayers[Effects].rgba[0]=4;Check(recorder.Submit(11000000,std::move(first)),"a later float frame retains separate ownership");recorder.Stop(12000000);recorder.Wait();const auto status=recorder.Status();Check(status.stage==RecordingStage::Complete&&!status.busy&&status.frames==2&&status.queuedImageBytes==0,"actual worker finalizes the mixed float take on the rational frame grid");const auto encoded=Read(settings.folder/L"effects"/L"effects_00000000.exr");Check(Unsigned(encoded,0,4)==20000630&&Read(settings.folder/L"capture.json").find("\"schema_version\": 2")!=std::string::npos&&Decode(settings.folder/L"composite"/L"composite_00000000.png").bgra[2]==37,"actual HDR worker writes EXR alongside byte-exact PNG composite and mixed-format metadata");
    settings=StreamingSettings(root/L"threaded-hdr-stream",true);Recorder streamed(8192);streamed.Start(settings,32,16);Ready(streamed);auto lazy=std::make_shared<SourceTrace>();lazy->hdr=true;Check(streamed.SubmitSource(10000000,std::make_unique<GeneratedFrameSource>(lazy)),"actual ZIP worker accepts all HDR passes without their aggregate CPU pixel buffers");streamed.Stop(13000000);streamed.Wait();Check(streamed.Status().stage==RecordingStage::Complete&&streamed.Status().frames==3&&streamed.Status().queuedImageBytes==0&&lazy->reads==11&&lazy->destroyed==1,"all-layer ZIP worker streams each image once, repeats files and releases source memory");const auto helper=settings.folder/L"other"/L"transmission";Check(Unsigned(Read(helper/L"other_transmission_00000000.exr"),0,4)==20000630&&Read(helper/L"other_transmission_00000000.exr")==Read(helper/L"other_transmission_00000002.exr"),"last actual streamed ZIP helper is present and repeats without another GPU/CPU acquisition");settings=Settings{};settings.folder=root/L"threaded-depth-only";settings.layers={};settings.depth.enabled=true;settings.camera=settings.audio=false;settings.fps={10,1};Recorder depthWorker;Check(depthWorker.Start(settings,1,1),"start depth-only worker without HDR beauty layers");Ready(depthWorker);Frame depthFrame;depthFrame.linearLayers[Depth]={1,1,{123.5f,123.5f,123.5f,1}};Check(depthWorker.Submit(10000000,std::move(depthFrame)),"submit owned depth-only float frame");depthWorker.Stop(13000000);depthWorker.Wait();Check(depthWorker.Status().stage==RecordingStage::Complete&&depthWorker.Status().frames==3&&depthWorker.Status().queuedImageBytes==0,"depth-only worker creates its ZIP encoder, samples once and finalizes repeats");const auto depthFolder=settings.folder/L"depth";Check(Read(depthFolder/L"depth_00000000.exr")==Read(depthFolder/L"depth_00000002.exr")&&!fs::exists(settings.folder/L"composite"),"depth-only worker retains exact compressed data and creates no unused beauty sequence");FreeLibrary(module);
}
static void FloatCutoutTests() {
    FloatImage black,white;black.width=white.width=5;black.height=white.height=1;black.rgba={2,.8f,.1f,0,4,.5f,2,0,.2f,.4f,.6f,0,0,0,0,0,6,2,.5f,0};const std::array<float,15> transmission{{.6f,.6f,.6f,1,1,1,1.5f,.8f,2,1,1,1,0,0,0}};white.rgba=black.rgba;
    for(size_t p=0;p<5;++p)for(unsigned c=0;c<3;++c)white.rgba[p*4+c]+=transmission[p*3+c];const auto cutout=DecomposeFloat(black,white);
    for(unsigned background=0;background<4;++background)for(size_t p=0;p<5;++p){const auto i=p*4;for(const auto* image:{&cutout.color,&cutout.emission,&cutout.transmission})Check(image->rgba[i+3]>=0&&image->rgba[i+3]<=1,"HDR cutout alpha remains bounded for opaque/glow/amplifying blends");for(unsigned c=0;c<3;++c){const double bg=(background+.25)*(c+1),tint=cutout.transmission.rgba[i+3],alpha=cutout.color.rgba[i+3],glow=cutout.emission.rgba[i+3];const double actual=bg*(1-tint+tint*cutout.transmission.rgba[i+c])*(1-alpha)+alpha*cutout.color.rgba[i+c]+glow*cutout.emission.rgba[i+c],expected=black.rgba[i+c]+transmission[p*3+c]*bg;Check(std::fabs(actual-expected)<.00001,"floating Normal/Add/Multiply helpers reproduce HDR emission and colored positive amplification on independent backgrounds");}}
    Check(cutout.emission.rgba[4]>1&&cutout.transmission.rgba[10]>1,"HDR helper colors retain light and transmission above display white");for(const auto* image:{&cutout.color,&cutout.emission,&cutout.transmission})Check(image->rgba[15]==0,"an empty HDR cutout pixel stays transparent in all helper passes");
    auto nonfinite=white;nonfinite.rgba[0]=(std::numeric_limits<float>::infinity)();Reject([&]{DecomposeFloat(black,nonfinite);},"nonfinite HDR response cannot become a valid cutout");auto negative=black;negative.rgba[0]=-1;Reject([&]{DecomposeFloat(negative,white);},"negative HDR response requires ordered material handling");FloatImage hotBlack{1,1,{2,2,2,0}},hotWhite{1,1,{3,3,3,0}};Reject([&]{Decompose(hotBlack,hotWhite);},"legacy8-bit helper encoding refuses HDR emission instead of silently clamping it");
}
static void ExrFiles(const fs::path& folder,const fs::path& zlibPath) {
    fs::create_directories(folder);FloatImage image;image.width=7;image.height=19;image.rgba.resize(FloatValues(image.width,image.height));const std::array<float,8> values{{0,-0.f,.125f,-2.f,1.75f,65504.f,0x1p-24f,-0x1p-24f}};
    for(size_t i=0;i<image.rgba.size();++i)image.rgba[i]=values[(i+i/28)%values.size()];
    auto expected=[&](const fs::path& path,const FloatImage& pixels){std::ofstream out(path,std::ios::binary);for(unsigned channel:{1U,2U,0U,3U})for(unsigned y=0;y<pixels.height;++y)for(unsigned x=0;x<pixels.width;++x){const float& value=pixels.rgba[(static_cast<size_t>(y)*pixels.width+x)*4+channel];out.write(reinterpret_cast<const char*>(&value),sizeof(value));}Check(!!out,"write independent planar HDR oracle");};
    ExrWriter plain(ExrWriter::Compression::None);const auto path=folder/L"plain.exr";plain.Write(path,image);expected(folder/L"plain.expected",image);FloatImage solid;solid.width=solid.height=16;solid.rgba.resize(FloatValues(16,16));for(size_t i=0;i<solid.rgba.size();i+=4){solid.rgba[i]=1.75f;solid.rgba[i+1]=.125f;solid.rgba[i+2]=-2;solid.rgba[i+3]=1;}plain.Write(folder/L"solidPlain.exr",solid);expected(folder/L"solidPlain.expected",solid);const auto original=Read(path);Check(Unsigned(original,0,4)==20000630,"actual HDR file has the OpenEXR magic");Reject([&]{plain.Write(path,image);},"HDR output cannot overwrite an existing frame");Check(Read(path)==original,"HDR collision preserves every existing frame byte");
    auto malformed=image;malformed.rgba.pop_back();Reject([&]{plain.Write(folder/L"bad.exr",malformed);},"HDR encoding rejects incomplete floating frames before file creation");Check(!fs::exists(folder/L"bad.exr"),"invalid HDR pixels leave no partial frame");bool wrongThread=false;std::thread foreign([&]{try{plain.Write(folder/L"foreign.exr",image);}catch(const std::exception&){wrongThread=true;}});foreign.join();Check(wrongThread&&!fs::exists(folder/L"foreign.exr"),"HDR worker ownership is checked before output mutation");Reject([&]{ExrWriter invalid(ExrWriter::Compression::Zip16,GetModuleHandleW(L"kernel32.dll"));},"an unrelated loaded module cannot masquerade as the engine HDR codec");
    if(!zlibPath.empty()){const HMODULE module=LoadLibraryExW(zlibPath.c_str(),nullptr,LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR|LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);Check(module!=nullptr,"load the explicitly supplied existing engine zlib for the owned codec probe");{ExrWriter zip(ExrWriter::Compression::Zip16,module);FreeLibrary(module);zip.Write(folder/L"zip.exr",image);expected(folder/L"zip.expected",image);zip.Write(folder/L"solidZip.exr",solid);expected(folder/L"solidZip.expected",solid);
        FloatImage noise;noise.width=3;noise.height=33;noise.rgba.resize(FloatValues(noise.width,noise.height));std::uint32_t random=0x7325ab91;for(auto& value:noise.rgba){random^=random<<13;random^=random>>17;random^=random<<5;const std::uint32_t bits=(random&0x807fffff)|(((random>>23)%250+1)<<23);memcpy(&value,&bits,sizeof(value));}zip.Write(folder/L"noise.exr",noise);expected(folder/L"noise.expected",noise);Check(fs::file_size(folder/L"zip.exr")<fs::file_size(path),"ZIP16 actually compresses the repeated HDR fixture without reducing precision");}
    }
}
static int RunFixture(int argc,wchar_t** argv) {
    Check(argc>=2,"explicit scratch directory supplied");bool audioProbe=false;fs::path aeFixture,zlibPath,exrFixture,hdrFixture,hdrSessionFixture;
    for(int argument=2;argument<argc;++argument){if(!wcscmp(argv[argument],L"--probe-audio"))audioProbe=true;else if(!wcscmp(argv[argument],L"--ae-fixture")&&argument+1<argc)aeFixture=argv[++argument];else if(!wcscmp(argv[argument],L"--zlib")&&argument+1<argc)zlibPath=argv[++argument];else if(!wcscmp(argv[argument],L"--exr-fixture")&&argument+1<argc)exrFixture=argv[++argument];else if(!wcscmp(argv[argument],L"--hdr-fixture")&&argument+1<argc)hdrFixture=argv[++argument];else if(!wcscmp(argv[argument],L"--hdr-session-fixture")&&argument+1<argc)hdrSessionFixture=argv[++argument];else Check(false,"unknown fixture option");}
    const fs::path root=argv[1];fs::create_directories(root);
    NativePerformanceTrace(root);
    RenderCaptureTests(root);
    RenderSessionTests(root);
    ExrFiles(exrFixture.empty()?root/L"exr":exrFixture,zlibPath);
    FloatCutoutTests();
    OrderedOutputTests(root,hdrSessionFixture);DepthSessions(root,hdrSessionFixture);HdrSessions(root,hdrSessionFixture);
    if(!zlibPath.empty())RecorderHdrProbe(root,zlibPath);
    NativePresentationHooks();CategoryTests();DepthCaptureTests();DepthMultisampleTests();SemanticTapeTests(root,hdrSessionFixture);GpuReadback();GpuResourceVersions();GpuContextHooks();GpuGeneratedGraph();GpuFloatRouting();GpuStateRoundTrip();GpuStateRoundTrip(true);GpuMattes(aeFixture.empty()?fs::path():aeFixture.parent_path()/(aeFixture.filename().wstring()+L"-Matte"),hdrFixture);PngWriter png;StreamingSources(root,png);OwnerReadbackTests(root);ScenePresentationTests(root,hdrSessionFixture);RecorderTests(root);TimelineTests(root,png);CutoutSequences(root,png);AudioFormats(root);Settings settings;settings.folder=root/L"nested"/L"take-\x00e4\x044f";settings.fps={30000,1001};
    Frame frame;for(int i=0;i<LayerCount;++i) {
        auto& image=frame.layers[i];image.width=7;image.height=3;image.bgra.resize(7*3*4);
        for(size_t p=0;p<image.bgra.size();++p)image.bgra[p]=static_cast<unsigned char>((p*29+i*17)%256);
    }
    frame.camera.nativeFovRadians=1.25;frame.camera.simulationSeconds=12.5;
    for(int i=0;i<16;++i)frame.camera.transform[i]=static_cast<float>(i)*.125f;
    for(int i=0;i<16;++i)frame.camera.projection[i]=static_cast<float>(i)*.25f;
    Check(Rate{24000,1001}.Valid()&&!Rate{0,1}.Valid()&&!Rate{30,0}.Valid()&&!Rate{241,1}.Valid(),"rational FPS validates without division by zero");
    Check(std::fabs(settings.fps.Seconds(30000)-1001)<1e-10,"fractional FPS uses frame index without accumulated drift");
    Reject([]{ImageBytes(0,1080);},"zero width refused");Reject([]{ImageBytes(16385,1);},"oversized width refused");
    {
        Session session;session.Start(settings,7,3);Check(fs::exists(settings.folder/L"capture.lock"),"capture owns new Unicode folder and parents");
        Session duplicate;Reject([&]{duplicate.Start(settings,7,3);},"second capture cannot overwrite a recording");
        Frame missing=frame;missing.layers[Effects].bgra.clear();Reject([&]{session.Append(png,missing);},"missing enabled layer is refused before any frame output");
        Check(session.Count()==0&&fs::is_empty(settings.folder/L"composite"),"missing pass cannot make an apparently synchronized frame");
        Frame invalid=frame;invalid.camera.transform[3]=(std::numeric_limits<float>::quiet_NaN)();
        Reject([&]{session.Append(png,invalid);},"nonfinite camera refused before output");
        invalid=frame;invalid.camera.projection[2]=(std::numeric_limits<float>::infinity)();
        Reject([&]{session.Append(png,invalid);},"nonfinite native projection refused before output");
        session.Append(png,frame);frame.camera.simulationSeconds=13;session.Append(png,frame);
        const std::int16_t samples[]={-32768,32767,0,-1,1234,-2345};session.Audio(samples,3);session.Finish();session.Finish();
        Check(session.Count()==2&&!session.Opened()&&!fs::exists(settings.folder/L"capture.lock"),"finish is idempotent and releases folder lock");
        for(int i=0;i<Depth;++i)for(int n=0;n<2;++n) {
            const auto path=settings.folder/LayerNames[i]/(std::string(LayerNames[i])+(n?"_00000001.png":"_00000000.png"));
            const auto decoded=Decode(path);Check(decoded.width==7&&decoded.height==3&&decoded.bgra==frame.layers[i].bgra,"PNG round trip retains every RGB/alpha byte including alpha zero and partial coverage");
        }
        const auto manifest=Read(settings.folder/L"capture.json");
        Check(manifest.find("\"complete\": true")!=std::string::npos&&manifest.find("\"frame_count\": 2")!=std::string::npos&&manifest.find("\"fps_denominator\": 1001")!=std::string::npos,"manifest describes actual complete frame count and rational rate");
        const auto camera=Read(settings.folder/L"camera.csv");
        Check(camera.find("frame,time_seconds,simulation_seconds,native_fov_radians,m0,m1") == 0&&camera.find("\n0,0,12.5,1.25,")!=std::string::npos&&camera.find("\n1,0.033366666666666669,13,1.25,")!=std::string::npos,"camera rows retain native matrices and exact frame timeline");
        Check(camera.find(",m15,p0,p1,p2,p3")!=std::string::npos&&camera.find(",0,0.25,0.5,0.75,1,1.25,1.5,1.75,2,2.25,2.5,2.75,3,3.25,3.5,3.75\n")!=std::string::npos,"native projection is exported without guessing FOV convention or losing lens data");
        const auto wave=Read(settings.folder/L"audio.wav");
        Check(wave.size()==92&&wave.substr(0,4)=="RIFF"&&wave.substr(8,8)=="WAVEJUNK"&&wave.substr(48,4)=="fmt "&&wave.substr(72,4)=="data","ordinary WAV remains AE compatible with reserved RF64 capacity");
        Check(Unsigned(wave,4,4)==84&&Unsigned(wave,60,4)==48000&&Unsigned(wave,58,2)==2&&Unsigned(wave,70,2)==16&&Unsigned(wave,76,4)==12,"WAV lengths and PCM format match actual audio packets");
        Check(!std::memcmp(wave.data()+80,samples,sizeof(samples)),"separate WAV keeps interleaved PCM samples byte exact");
    }
    const auto preserved=Read(settings.folder/L"capture.json");
    {Session session;Reject([&]{session.Start(settings,7,3);},"completed capture cannot be overwritten");}
    Check(Read(settings.folder/L"capture.json")==preserved,"refusal preserves completed capture bytes");
    settings.folder=root/L"selection";settings.layers={{true,false,false,true,false}};settings.camera=false;settings.audio=false;
    {Session session;session.Start(settings,7,3);session.Append(png,frame);session.Finish();}
    Check(!fs::exists(settings.folder/L"world")&&!fs::exists(settings.folder/L"objects")&&!fs::exists(settings.folder/L"other")&&!fs::exists(settings.folder/L"audio.wav")&&!fs::exists(settings.folder/L"camera.csv"),"disabled layers, camera and audio create no payloads");
    settings.folder=root/L"interrupted";
    {Session session;session.Start(settings,7,3);session.Append(png,frame);}
    Check(Read(settings.folder/L"capture.json").find("\"complete\": false")!=std::string::npos,"interrupted session cannot claim complete output");
    settings.folder=root/L"collision";
    {
        Session session;session.Start(settings,7,3);
        const auto existing=settings.folder/L"effects"/L"effects_00000000.png";{std::ofstream out(existing);out<<"user bytes";}
        Reject([&]{session.Append(png,frame);},"frame publication refuses a concurrent filename collision");
        Check(Read(existing)=="user bytes"&&fs::is_empty(settings.folder/L"composite")&&session.Count()==0,"failed later pass rolls back its earlier PNG without removing foreign file");
        Reject([&]{session.Finish();},"failed output cannot be labeled complete");
    }
    Check(Read(settings.folder/L"capture.json").find("\"complete\": false")!=std::string::npos,"I/O failure keeps an incomplete manifest");
    settings.folder=root/L"empty-selection";settings.layers.fill(false);
    {Session session;Reject([&]{session.Start(settings,7,3);},"empty layer selection is refused");Check(!fs::exists(settings.folder),"invalid selection creates no output folder");}
    if(audioProbe){try{AudioProbe();RecorderAudioProbe(root);}catch(const std::exception& error){std::fprintf(stderr,"FAIL: own-process audio API probe: %s\n",error.what());return 1;}}
    if(!aeFixture.empty()){try{AeFixture(aeFixture,png);}catch(const std::exception& error){std::fprintf(stderr,"FAIL: AE fixture export: %s\n",error.what());return 1;}}
    std::printf("Video frame export: %u checks PASS\n",checks);return 0;
}
int wmain(int argc,wchar_t** argv) {
    _set_error_mode(_OUT_TO_STDERR);_set_abort_behavior(0,_WRITE_ABORT_MSG|_CALL_REPORTFAULT);
    SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX|SEM_NOOPENFILEERRORBOX);
    try{return RunFixture(argc,argv);}catch(const std::exception& error){std::fprintf(stderr,"FAIL: unhandled fixture exception: %s\n",error.what());return 1;}
}
